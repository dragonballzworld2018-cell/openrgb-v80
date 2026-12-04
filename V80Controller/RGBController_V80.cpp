#include "RGBController_V80.h"

/* Mode numbers: 0, 2, 3, 5 confirmed on a real mouse. 1, 4, 6, 7, 8, 9 follow */
/* the order of the vendor software's effect list and are NOT yet tested.      */
struct V80ModeDef { const char* name; int value; bool uses_color; };

static const V80ModeDef v80_modes[] =
{
    { "Direct",             2, true  },   /* Steady, rewritten on every colour change */
    { "Off",                0, false },
    { "Colorful Streaming", 1, false },
    { "Breathing",          3, true  },
    { "Colorful Tail",      4, false },
    { "Neon",               5, false },
    { "Colorful Steady",    6, false },
    { "Flicker",            7, false },
    { "Stars Twinkle",      8, false },
    { "Wave",               9, false },
};

RGBController_V80::RGBController_V80(V80Controller* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetDeviceName();
    vendor      = "Technozone";
    type        = DEVICE_TYPE_MOUSE;
    description = "Technozone V80 Gaming Mouse";
    location    = controller->GetDeviceLocation();
    serial      = "";

    for(unsigned int i = 0; i < sizeof(v80_modes) / sizeof(v80_modes[0]); i++)
    {
        mode m;
        m.name  = v80_modes[i].name;
        m.value = v80_modes[i].value;

        if(i == 0)
        {
            m.flags      = MODE_FLAG_HAS_PER_LED_COLOR;
            m.color_mode = MODE_COLORS_PER_LED;
        }
        else if(v80_modes[i].uses_color)
        {
            m.flags       = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR;
            m.color_mode  = MODE_COLORS_MODE_SPECIFIC;
            m.colors_min  = 1;
            m.colors_max  = 1;
            m.colors.resize(1);
        }
        else
        {
            m.flags      = 0;
            m.color_mode = MODE_COLORS_NONE;
        }
        modes.push_back(m);
    }

    SetupZones();
}

RGBController_V80::~RGBController_V80()
{
    delete controller;
}

void RGBController_V80::SetupZones()
{
    zone mouse_zone;
    mouse_zone.name       = "Mouse";
    mouse_zone.type       = ZONE_TYPE_SINGLE;
    mouse_zone.leds_min   = 1;
    mouse_zone.leds_max   = 1;
    mouse_zone.leds_count = 1;
    zones.push_back(mouse_zone);

    led mouse_led;
    mouse_led.name = "Mouse";
    leds.push_back(mouse_led);

    SetupColors();
}

void RGBController_V80::ResizeZone(int /*zone*/, int /*new_size*/)
{
}

void RGBController_V80::DeviceUpdateLEDs()
{
    DeviceUpdateMode();
}

void RGBController_V80::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_V80::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_V80::DeviceUpdateMode()
{
    RGBColor c = colors[0];

    if(modes[active_mode].color_mode == MODE_COLORS_MODE_SPECIFIC && !modes[active_mode].colors.empty())
    {
        c = modes[active_mode].colors[0];
    }

    controller->SetModeAndColor((unsigned char)modes[active_mode].value,
                                RGBGetRValue(c), RGBGetGValue(c), RGBGetBValue(c));
}
