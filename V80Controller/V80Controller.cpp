#include <cstring>
#include "V80Controller.h"

V80Controller::V80Controller(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev       = dev_handle;
    location  = path;
    name      = dev_name;
    have_last = false;
    last_mode = last_r = last_g = last_b = 0;
    last_write = std::chrono::steady_clock::now() - std::chrono::seconds(10);
}

V80Controller::~V80Controller()
{
    hid_close(dev);
}

std::string V80Controller::GetDeviceName()     { return name; }
std::string V80Controller::GetDeviceLocation() { return "HID: " + location; }

bool V80Controller::ReadConfig(unsigned char* cfg)
{
    unsigned char cmd[6] = { 0x05, 0x11, 0x00, 0x00, 0x00, 0x00 };
    /* report 05 lives on a different HID collection and fails here; the config */
    /* can be read without it, so ignore the result */
    hid_send_feature_report(dev, cmd, sizeof(cmd));

    memset(cfg, 0, V80_CFG_LEN);
    cfg[0] = 0x04;
    int n = hid_get_feature_report(dev, cfg, V80_CFG_LEN);

    /* the mouse answers with a 131-byte block that starts 04 11 */
    return (n > V80_COLOR_OFFSET + 3) && (cfg[0] == 0x04) && (cfg[1] == 0x11);
}

void V80Controller::WriteConfig(unsigned char* cfg)
{
    cfg[3] = 0x7B;      /* length marker the vendor software sets on writes */
    hid_send_feature_report(dev, cfg, V80_CFG_LEN);
}

void V80Controller::SetModeAndColor(unsigned char mode, unsigned char r, unsigned char g, unsigned char b)
{
    /* skip repeats, and never write faster than V80_MIN_WRITE_MS */
    if(have_last && mode == last_mode && r == last_r && g == last_g && b == last_b)
    {
        return;
    }

    auto now = std::chrono::steady_clock::now();
    if(std::chrono::duration_cast<std::chrono::milliseconds>(now - last_write).count() < V80_MIN_WRITE_MS)
    {
        return;
    }

    unsigned char cfg[V80_CFG_LEN];
    if(!ReadConfig(cfg))
    {
        return;
    }

    cfg[V80_MODE_OFFSET]      = mode;
    cfg[V80_COLOR_OFFSET]     = r;
    cfg[V80_COLOR_OFFSET + 1] = g;
    cfg[V80_COLOR_OFFSET + 2] = b;
    WriteConfig(cfg);

    have_last  = true;
    last_mode  = mode;
    last_r = r; last_g = g; last_b = b;
    last_write = now;
}
