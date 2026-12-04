#pragma once

#include "RGBController.h"
#include "V80Controller.h"

class RGBController_V80 : public RGBController
{
public:
    RGBController_V80(V80Controller* controller_ptr);
    ~RGBController_V80();

    void SetupZones();
    void ResizeZone(int zone, int new_size);

    void DeviceUpdateLEDs();
    void UpdateZoneLEDs(int zone);
    void UpdateSingleLED(int led);

    void DeviceUpdateMode();

private:
    V80Controller* controller;
};
