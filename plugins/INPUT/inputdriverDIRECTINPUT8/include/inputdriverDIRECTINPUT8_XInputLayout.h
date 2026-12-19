/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_INPUT_DI8_XINPUTLAYOUT_H
#define GUCEF_INPUT_DI8_XINPUTLAYOUT_H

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
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A memory layout: the layout of XINPUT_GAMEPAD of the XInput headers, so the XInput calls fill it as it is */
struct SXInputGamepadLayout
{
    UInt16 buttons;
    UInt8 leftTrigger;
    UInt8 rightTrigger;
    Int16 thumbLX;
    Int16 thumbLY;
    Int16 thumbRX;
    Int16 thumbRY;
};
typedef struct SXInputGamepadLayout TXInputGamepadLayout;

/** A memory layout: the layout of XINPUT_STATE of the XInput headers */
struct SXInputStateLayout
{
    UInt32 packetNumber;
    TXInputGamepadLayout gamepad;
};
typedef struct SXInputStateLayout TXInputStateLayout;

/** A memory layout: the layout of XINPUT_VIBRATION of the XInput headers */
struct SXInputVibrationLayout
{
    UInt16 leftMotorSpeed;
    UInt16 rightMotorSpeed;
};
typedef struct SXInputVibrationLayout TXInputVibrationLayout;

/* the sizes of XINPUT_STATE and XINPUT_VIBRATION: a different size does not compile */
typedef char TXInputStateLayoutSizeCheck[ sizeof( TXInputStateLayout ) == 16 ? 1 : -1 ];
typedef char TXInputVibrationLayoutSizeCheck[ sizeof( TXInputVibrationLayout ) == 4 ? 1 : -1 ];

typedef UInt32 ( *TXInputGetStateFunction )( void* userData, UInt32 slot, TXInputStateLayout* state );
typedef UInt32 ( *TXInputSetStateFunction )( void* userData, UInt32 slot, UInt16 leftMotorSpeed, UInt16 rightMotorSpeed );

/**
 *  A table of C function pointers: the XInput calls the gamepad slots use. The driver fills it with the functions of
 *  the XInput library; tests fill it with recorded pads. The functions return 0 (ERROR_SUCCESS) or a Windows error code
 *  (1167, ERROR_DEVICE_NOT_CONNECTED, for an empty slot).
 */
struct SXInputFunctions
{
    void* userData;
    TXInputGetStateFunction getState;
    TXInputSetStateFunction setState;
};
typedef struct SXInputFunctions TXInputFunctions;

/** The Windows error code of an empty XInput slot */
static const UInt32 XInputErrorDeviceNotConnected = 1167;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_XINPUTLAYOUT_H ? */
