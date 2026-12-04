#include <chrono>
#include <cstring>
#include "DetectionManager.h"
#include "V80Controller.h"
#include "RGBController_V80.h"
#include "RGBController.h"
#include <hidapi.h>

#define V80_VID 0x258A
#define V80_PID 0x0027

/* Ask the mouse for its config the same way the vendor software does.      */
/* Only the right HID collection answers, so this picks the correct one.    */
static bool V80Responds(hid_device* dev)
{
    unsigned char cmd[6] = { 0x05, 0x11, 0x00, 0x00, 0x00, 0x00 };
    /* report 05 lives on a different HID collection and fails here; the config */
    /* can be read without it, so ignore the result */
    hid_send_feature_report(dev, cmd, sizeof(cmd));

    unsigned char buf[V80_CFG_LEN];
    memset(buf, 0, sizeof(buf));
    buf[0] = 0x04;
    int n = hid_get_feature_report(dev, buf, sizeof(buf));

    return (n > V80_COLOR_OFFSET + 3) && (buf[0] == 0x04) && (buf[1] == 0x11);
}

DetectedControllers DetectV80(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;

    /* several HID collections match; only add the mouse once per scan */
    static std::chrono::steady_clock::time_point last_added = std::chrono::steady_clock::now() - std::chrono::seconds(60);
    if(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - last_added).count() < 3)
    {
        return(detected_controllers);
    }

    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        if(V80Responds(dev))
        {
            V80Controller*     controller     = new V80Controller(dev, info->path, name);
            RGBController_V80* rgb_controller = new RGBController_V80(controller);
            detected_controllers.push_back(rgb_controller);
            last_added = std::chrono::steady_clock::now();
        }
        else
        {
            hid_close(dev);
        }
    }

    return(detected_controllers);
}

/* match the mouse by VID/PID only, then test each HID collection above */
REGISTER_HID_DETECTOR("Technozone V80", DetectV80, V80_VID, V80_PID);
