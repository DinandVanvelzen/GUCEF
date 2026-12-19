/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#define GUCEF_INPUT_GAMEPADTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of player slots gamepads are given */
#define GUCEF_INPUT_MAX_GAMEPAD_PLAYERS     8

/** The seconds a detached gamepad keeps its player index for its return */
#define GUCEF_INPUT_GAMEPAD_RECONNECT_GRACE_SECONDS     30

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The buttons of the standard gamepad, by position. The numbers are part of the plugin API (TInputCallbacks) and of
 *  saved profiles by name: new buttons are added before GAMEPADBUTTON_COUNT only.
 */
enum EGamepadButton
{
    GAMEPADBUTTON_FACE_SOUTH = 0    ,   /**< the bottom face button */
    GAMEPADBUTTON_FACE_EAST         ,   /**< the right face button */
    GAMEPADBUTTON_FACE_WEST         ,   /**< the left face button */
    GAMEPADBUTTON_FACE_NORTH        ,   /**< the top face button */
    GAMEPADBUTTON_SHOULDER_LEFT     ,
    GAMEPADBUTTON_SHOULDER_RIGHT    ,
    GAMEPADBUTTON_TRIGGER_LEFT      ,   /**< the trigger past its button threshold */
    GAMEPADBUTTON_TRIGGER_RIGHT     ,
    GAMEPADBUTTON_STICK_LEFT        ,   /**< a click of the stick */
    GAMEPADBUTTON_STICK_RIGHT       ,
    GAMEPADBUTTON_DPAD_UP           ,
    GAMEPADBUTTON_DPAD_DOWN         ,
    GAMEPADBUTTON_DPAD_LEFT         ,
    GAMEPADBUTTON_DPAD_RIGHT        ,
    GAMEPADBUTTON_BACK              ,   /**< the left centre button */
    GAMEPADBUTTON_START             ,   /**< the right centre button */
    GAMEPADBUTTON_GUIDE             ,   /**< the system button, often taken by the system */
    GAMEPADBUTTON_MISC1             ,   /**< an extra centre button */
    GAMEPADBUTTON_PADDLE1           ,   /**< the back grips */
    GAMEPADBUTTON_PADDLE2           ,
    GAMEPADBUTTON_PADDLE3           ,
    GAMEPADBUTTON_PADDLE4           ,

    GAMEPADBUTTON_COUNT
};
typedef enum EGamepadButton EGamepadButton;

/**
 *  The axes of the standard gamepad. Sticks give -1 .. 1 with Y positive down; triggers give 0 .. 1.
 *  The numbers are part of the plugin API: new axes are added before GAMEPADAXIS_COUNT only.
 */
enum EGamepadAxis
{
    GAMEPADAXIS_LEFT_X = 0      ,
    GAMEPADAXIS_LEFT_Y          ,
    GAMEPADAXIS_RIGHT_X         ,
    GAMEPADAXIS_RIGHT_Y         ,
    GAMEPADAXIS_TRIGGER_LEFT    ,
    GAMEPADAXIS_TRIGGER_RIGHT   ,

    GAMEPADAXIS_COUNT
};
typedef enum EGamepadAxis EGamepadAxis;

/** The two sticks of the standard gamepad */
enum EGamepadStick
{
    GAMEPADSTICK_LEFT = 0   ,
    GAMEPADSTICK_RIGHT      ,

    GAMEPADSTICK_COUNT
};
typedef enum EGamepadStick EGamepadStick;

/** The family of a gamepad: which labels its buttons carry and which glyphs fit it */
enum EGamepadFamily
{
    GAMEPADFAMILY_GENERIC = 0       ,
    GAMEPADFAMILY_XBOX_STYLE        ,
    GAMEPADFAMILY_PLAYSTATION_STYLE ,
    GAMEPADFAMILY_NINTENDO_STYLE    ,
    GAMEPADFAMILY_HANDHELD_PC       ,
    GAMEPADFAMILY_VIRTUAL_STEAM     ,   /**< the virtual pad Steam Input presents */

    GAMEPADFAMILY_COUNT
};
typedef enum EGamepadFamily EGamepadFamily;

/** How a gamepad is connected */
enum EGamepadBus
{
    GAMEPADBUS_UNKNOWN = 0  ,
    GAMEPADBUS_USB          ,
    GAMEPADBUS_BLUETOOTH    ,
    GAMEPADBUS_VIRTUAL      ,

    GAMEPADBUS_COUNT
};
typedef enum EGamepadBus EGamepadBus;

/** Where the standard layout of a gamepad came from */
enum EGamepadLayoutSource
{
    GAMEPADLAYOUTSOURCE_DRIVER = 0  ,   /**< the driver placed the controls (kernel gamepad, XInput, a standard web pad) */
    GAMEPADLAYOUTSOURCE_DATABASE    ,   /**< a mapping of the gamepad mapping database */
    GAMEPADLAYOUTSOURCE_RAW         ,   /**< not placed: a raw joystick */

    GAMEPADLAYOUTSOURCE_COUNT
};
typedef enum EGamepadLayoutSource EGamepadLayoutSource;

/** Capability flags of a gamepad, see CGamepadDescriptor */
enum EGamepadCapability
{
    GAMEPADCAPABILITY_ANALOG_TRIGGERS   = 0x01 ,
    GAMEPADCAPABILITY_RUMBLE            = 0x02 ,
    GAMEPADCAPABILITY_TRIGGER_RUMBLE    = 0x04 ,
    GAMEPADCAPABILITY_TOUCH_PAD         = 0x08 ,
    GAMEPADCAPABILITY_MOTION_SENSORS    = 0x10
};
typedef enum EGamepadCapability EGamepadCapability;

/** Haptic patterns of a device without motors (the vibrator of a phone), see CInputDriver::PlayDeviceHaptic */
enum EDeviceHapticPattern
{
    DEVICEHAPTICPATTERN_TICK = 0    ,   /**< a light short tick */
    DEVICEHAPTICPATTERN_PULSE       ,   /**< a firm pulse: a confirmation */
    DEVICEHAPTICPATTERN_REFUSE      ,   /**< two short ticks: a refusal */

    DEVICEHAPTICPATTERN_COUNT
};
typedef enum EDeviceHapticPattern EDeviceHapticPattern;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name of a button as profiles write it ("FaceSouth", "ShoulderLeft", "DPadUp", ...) */
GUCEF_INPUT_PUBLIC_CPP const char* GamepadButtonToString( EGamepadButton button );

/** The button of a name as GamepadButtonToString() gives it; false for an unknown name */
GUCEF_INPUT_PUBLIC_CPP bool StringToGamepadButton( const CString& name, EGamepadButton& button );

/** The name of an axis as profiles write it ("LeftX", "TriggerRight", ...) */
GUCEF_INPUT_PUBLIC_CPP const char* GamepadAxisToString( EGamepadAxis axis );

GUCEF_INPUT_PUBLIC_CPP bool StringToGamepadAxis( const CString& name, EGamepadAxis& axis );

/** "Left" or "Right" */
GUCEF_INPUT_PUBLIC_CPP const char* GamepadStickToString( EGamepadStick stick );

GUCEF_INPUT_PUBLIC_CPP bool StringToGamepadStick( const CString& name, EGamepadStick& stick );

/** "generic", "xbox-style", "playstation-style", "nintendo-style", "handheld-pc", "virtual-steam" */
GUCEF_INPUT_PUBLIC_CPP const char* GamepadFamilyToString( EGamepadFamily family );

GUCEF_INPUT_PUBLIC_CPP bool StringToGamepadFamily( const CString& name, EGamepadFamily& family );

/** The X and Y axes of a stick */
GUCEF_INPUT_PUBLIC_CPP void GetGamepadStickAxes( EGamepadStick stick, EGamepadAxis& xAxis, EGamepadAxis& yAxis );

/** Whether an axis rests at 0 and goes to 1 (a trigger) rather than centred at 0 (a stick) */
GUCEF_INPUT_PUBLIC_CPP bool IsGamepadTriggerAxis( EGamepadAxis axis );

/** The family of a pad by its USB vendor id (Microsoft, Sony, Nintendo, Valve), generic for others */
GUCEF_INPUT_PUBLIC_CPP EGamepadFamily GetGamepadFamilyOfVendor( UInt16 vendorId );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */
