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

#ifndef GUCEF_INPUT_CGAMEPADLAYOUT_H
#define GUCEF_INPUT_CGAMEPADLAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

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
 *  The controls of the standard gamepad
 */
enum EGamepadControl
{
    GAMEPADCONTROL_NONE = 0     ,
    GAMEPADCONTROL_BUTTON_SOUTH ,   /**< gamepad/buttonSouth: A on an Xbox pad, cross on a PlayStation pad */
    GAMEPADCONTROL_BUTTON_EAST  ,
    GAMEPADCONTROL_BUTTON_WEST  ,
    GAMEPADCONTROL_BUTTON_NORTH ,
    GAMEPADCONTROL_LEFT_SHOULDER  ,
    GAMEPADCONTROL_RIGHT_SHOULDER ,
    GAMEPADCONTROL_LEFT_STICK_PRESS  ,
    GAMEPADCONTROL_RIGHT_STICK_PRESS ,
    GAMEPADCONTROL_SELECT ,
    GAMEPADCONTROL_START  ,
    GAMEPADCONTROL_DPAD_UP    ,
    GAMEPADCONTROL_DPAD_DOWN  ,
    GAMEPADCONTROL_DPAD_LEFT  ,
    GAMEPADCONTROL_DPAD_RIGHT ,
    GAMEPADCONTROL_LEFT_TRIGGER  ,  /**< analog, 0 to 1 */
    GAMEPADCONTROL_RIGHT_TRIGGER ,
    GAMEPADCONTROL_LEFT_STICK_X  ,  /**< analog, -1 to 1 */
    GAMEPADCONTROL_LEFT_STICK_Y  ,
    GAMEPADCONTROL_RIGHT_STICK_X ,
    GAMEPADCONTROL_RIGHT_STICK_Y ,

    GAMEPADCONTROL_COUNT            /**< not a control, the number of entries */
};
typedef enum EGamepadControl TGamepadControl;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Maps the buttons and variables of a generic input device to the controls of the standard gamepad,
 *  so every pad ends up as gamepad/... control paths.
 *
 *  A layout is per type of device: the same pad shows different button and axis indices
 *  through different drivers. The default layout follows the order of an XInput style pad:
 *  buttons 0 to 3 are south, east, west and north, 4 and 5 the shoulders, 6 select, 7 start, 8 and 9 the stick
 *  presses and 10 to 13 the dpad up, down, left and right; variables 0 to 3 are the left stick x and y and the
 *  right stick x and y, 4 and 5 the left and right trigger. Sticks report -32768 to 32767 with y growing downwards,
 *  triggers report 0 to 32767. A driver with another order registers its own layout.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadLayout
{
    public:

    /** What a variable of the device means and how its raw range maps to the control */
    struct SAxisMapping
    {
        TGamepadControl control;
        Float32 rawMin;         /**< raw value that maps to the low end of the control range */
        Float32 rawMax;         /**< raw value that maps to the high end of the control range */
        bool invert;            /**< whether the control range is flipped */

        SAxisMapping( void );
    };

    typedef GUCEF::map< UInt32, TGamepadControl >   TButtonMap;
    typedef GUCEF::map< UInt32, SAxisMapping >      TAxisMap;

    CGamepadLayout( void );

    /** The layout of an XInput style pad, see the class description */
    static CGamepadLayout CreateDefault( void );

    void Clear( void );

    void SetButtonMapping( const UInt32 buttonIndex, const TGamepadControl control );

    void SetAxisMapping( const UInt32 axisIndex, const TGamepadControl control, const Float32 rawMin, const Float32 rawMax, const bool invert );

    /** The control of a device button, false when the button is not part of the layout */
    bool MapButton( const UInt32 buttonIndex, TGamepadControl& control ) const;

    /**
     *  The control of a device variable and its value in the range of the control:
     *  -1 to 1 for the stick axes, 0 to 1 for the triggers
     *  @return false when the variable is not part of the layout
     */
    bool MapAxis( const UInt32 axisIndex, const Float32 rawValue, TGamepadControl& control, Float32& value ) const;

    const TButtonMap& GetButtonMap( void ) const;

    const TAxisMap& GetAxisMap( void ) const;

    /** The path of a gamepad control, analog axes of a stick are the x and y components of the stick */
    static CInputControlPath GetControlPath( const TGamepadControl control );

    /** The name of a gamepad control, the last part of its path, empty for none */
    static CString GetControlName( const TGamepadControl control );

    /** The control with the given name, GAMEPADCONTROL_NONE when there is none */
    static TGamepadControl GetControlByName( const CString& name );

    /** Whether the control has a range instead of being a button */
    static bool IsAnalogControl( const TGamepadControl control );

    /** Whether the range of the control starts at zero, as the triggers do */
    static bool IsTriggerControl( const TGamepadControl control );

    private:

    TButtonMap m_buttons;
    TAxisMap m_axes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADLAYOUT_H ? */
