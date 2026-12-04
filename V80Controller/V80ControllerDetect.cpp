#include "DetectionManager.h"
#include "V80Controller.h"
#include "RGBController_V80.h"
#include "RGBController.h"
#include <hidapi.h>

#define V80_VID 0x258A
#define V80_PID 0x0027

DetectedControllers DetectV80(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;

    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        V80Controller*     controller     = new V80Controller(dev, info->path, name);
        RGBController_V80* rgb_controller = new RGBController_V80(controller);
        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

/* interface 1, vendor usage page 0xFF00, usage 1: the collection with feature reports 04 and 05 */
REGISTER_HID_DETECTOR_IPU("Technozone V80", DetectV80, V80_VID, V80_PID, 1, 0xFF00, 1);
