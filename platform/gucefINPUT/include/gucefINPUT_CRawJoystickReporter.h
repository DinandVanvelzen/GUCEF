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

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#include "gucefINPUT_CGamepadMapping.h"
#define GUCEF_INPUT_CGAMEPADMAPPING_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */

#ifndef GUCEF_INPUT_CGAMEPADSTATE_H
#include "gucefINPUT_CGamepadState.h"
#define GUCEF_INPUT_CGAMEPADSTATE_H
#endif /* GUCEF_INPUT_CGAMEPADSTATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The reports of one joystick of an input driver: the driver writes the raw controls (buttons, axes normalised to
 *  -1..1, hats as direction masks: 1 up, 2 right, 4 down, 8 left) and Report() sends what changed since the last report
 *  through the callbacks of the input context.
 *
 *  With a mapping the joystick is a gamepad (onGamepadAttached with the descriptor, onGamepadButton, onGamepadAxis);
 *  without one it is a raw device (onDeviceAttached, onDeviceBooleanOn/Off with the button numbers, onDeviceVarChanged
 *  with the axes first and then two variables per hat, x and y as -1, 0 or 1).
 *
 *  Allocates nothing after construction: drivers call it for every event.
 */
class GUCEF_INPUT_PUBLIC_CPP CRawJoystickReporter
{
    public:

    static const UInt32 MaximumButtonCount = 256;
    static const UInt32 MaximumAxisCount = 64;
    static const UInt32 MaximumHatCount = 8;

    CRawJoystickReporter( void );

    /** The device id and the number of controls of each kind (limited to the maxima) */
    void SetDevice( Int32 deviceId, UInt32 buttonCount, UInt32 axisCount, UInt32 hatCount );
    Int32 GetDeviceId( void ) const;
    UInt32 GetButtonCount( void ) const;
    UInt32 GetAxisCount( void ) const;
    UInt32 GetHatCount( void ) const;

    /** Makes the joystick a gamepad with the mapping and the descriptor its attach announces */
    void SetMapping( const CGamepadMapping& mapping, const TGamepadDescriptorC& descriptor );

    /** Makes the joystick a raw device */
    void ClearMapping( void );

    bool IsGamepad( void ) const;
    const CGamepadMapping& GetMapping( void ) const;
    const TGamepadDescriptorC& GetDescriptor( void ) const;

    void SetButton( UInt32 index, bool pressed );
    void SetAxis( UInt32 index, Float32 value );
    void SetHat( UInt32 index, UInt32 directionMask );

    bool IsButtonPressed( UInt32 index ) const;
    Float32 GetAxis( UInt32 index ) const;
    UInt32 GetHat( UInt32 index ) const;

    /** Sets every control to rest without reporting */
    void ResetControls( void );

    /** Announces the device and reports every control that is not at rest */
    void Attach( const TInputCallbacks& callbacks );

    /** Releases the buttons of a raw device and announces that the device is gone; a gamepad is released by the controller */
    void Detach( const TInputCallbacks& callbacks );

    /** Reports what changed since the last report; timeInMicroseconds 0 lets the controller stamp the events */
    void Report( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds );

    /** The direction mask of a hat from its x and y (-1 left or up, 0, 1 right or down) */
    static UInt32 HatMaskFromXY( Int32 x, Int32 y );

    /** The direction mask of a hat from an angle in hundredths of degrees clockwise from up; outside 0..35999 is centred */
    static UInt32 HatMaskFromAngle( Int32 hundredthsOfDegrees );

    /** Normalises a value of the range minimum..maximum to -1..1 */
    static Float32 NormaliseAxis( Int32 value, Int32 minimum, Int32 maximum );

    private:

    void ReportGamepad( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds );
    void ReportRaw( const TInputCallbacks& callbacks );
    void ForgetReported( void );

    Int32 m_deviceId;
    UInt32 m_buttonCount;
    UInt32 m_axisCount;
    UInt32 m_hatCount;
    bool m_isGamepad;
    CGamepadMapping m_mapping;
    TGamepadDescriptorC m_descriptor;
    bool m_buttons[ MaximumButtonCount ];
    Float32 m_axes[ MaximumAxisCount ];
    UInt32 m_hats[ MaximumHatCount ];
    bool m_reportedButtons[ MaximumButtonCount ];
    Float32 m_reportedVariables[ MaximumAxisCount + 2 * MaximumHatCount ];
    CGamepadState m_state;
    CGamepadState m_reportedState;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */
