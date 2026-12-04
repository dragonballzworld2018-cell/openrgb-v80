/*---------------------------------------------------------*\
| V80Controller.h                                           |
|   Technozone V80 (VID 258A, PID 0027), SinoWealth-style   |
|   config block, written via HID feature reports 05 / 04   |
\*---------------------------------------------------------*/
#pragma once

#include <chrono>
#include <string>
#include <hidapi.h>

#define V80_CFG_LEN        520
#define V80_MODE_OFFSET    0x35
#define V80_COLOR_OFFSET   0x39    /* R, G, B */

/* Every write rewrites the mouse's whole config block. Keep this low:    */
/* it is not known whether the mouse stores each write in flash memory.   */
#define V80_MIN_WRITE_MS   250

class V80Controller
{
public:
    V80Controller(hid_device* dev_handle, const char* path, std::string dev_name);
    ~V80Controller();

    std::string GetDeviceName();
    std::string GetDeviceLocation();

    /* mode: 0 = off, 1..9 = device effects (see RGBController_V80.cpp) */
    void        SetModeAndColor(unsigned char mode, unsigned char r, unsigned char g, unsigned char b);

private:
    hid_device* dev;
    std::string location;
    std::string name;

    bool        have_last;
    unsigned char last_mode, last_r, last_g, last_b;
    std::chrono::steady_clock::time_point last_write;

    bool        ReadConfig(unsigned char* cfg);
    void        WriteConfig(unsigned char* cfg);
};
