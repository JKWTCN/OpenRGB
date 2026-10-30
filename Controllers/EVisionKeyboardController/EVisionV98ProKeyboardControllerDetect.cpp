/*---------------------------------------------------------*\
| EVisionV98ProKeyboardControllerDetect.cpp                 |
|                                                           |
|   Detector for the custom EVision V98 Pro keyboard         |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "EVisionV98ProKeyboardController.h"
#include "RGBController_EVisionV98ProKeyboard.h"

#define EVISION_KEYBOARD2_VID       0x320F
#define EVISION_KEYBOARD_USAGE_PAGE 0xFF1C
#define V98PRO_PID                  0x5055

DetectedControllers DetectEVisionV98ProKeyboards(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev = hid_open_path(info->path);

    if(dev)
    {
        EVisionV98ProKeyboardController*     controller     = new EVisionV98ProKeyboardController(dev, info->path, name);
        RGBController_EVisionV98ProKeyboard* rgb_controller = new RGBController_EVisionV98ProKeyboard(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IPU("EVision V98PRO Keyboard", DetectEVisionV98ProKeyboards, EVISION_KEYBOARD2_VID, V98PRO_PID, 1, EVISION_KEYBOARD_USAGE_PAGE, 0x92);
