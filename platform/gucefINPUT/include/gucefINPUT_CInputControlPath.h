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

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#define GUCEF_INPUT_CINPUTCONTROLPATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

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
 *  The part of a multi dimensional control that a control path addresses
 */
enum EInputControlComponent
{
    INPUTCONTROLCOMPONENT_NONE = 0 ,    /**< the control as a whole */
    INPUTCONTROLCOMPONENT_X        ,
    INPUTCONTROLCOMPONENT_Y        ,
    INPUTCONTROLCOMPONENT_Z        ,
    INPUTCONTROLCOMPONENT_UP       ,    /**< the positive part of y */
    INPUTCONTROLCOMPONENT_DOWN     ,    /**< the negative part of y, as a positive value */
    INPUTCONTROLCOMPONENT_LEFT     ,    /**< the negative part of x, as a positive value */
    INPUTCONTROLCOMPONENT_RIGHT         /**< the positive part of x */
};
typedef enum EInputControlComponent TInputControlComponent;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Names one control of one input device in text: "<device>/<control>[/<component>]".
 *
 *  The names are the ones of the Unity Input System layouts, so assets of several engines
 *  map to one vocabulary:
 *    keyboard/w, keyboard/space, keyboard/leftShift, keyboard/upArrow, keyboard/numpad1
 *    mouse/leftButton, mouse/rightButton, mouse/middleButton, mouse/forwardButton, mouse/backButton
 *    mouse/delta (2D), mouse/position (2D), mouse/scroll (2D), and their components .../x and .../y
 *    gamepad/buttonSouth, buttonEast, buttonWest, buttonNorth, leftShoulder, rightShoulder, leftStickPress,
 *    rightStickPress, select, start, leftTrigger, rightTrigger, leftStick (2D), rightStick (2D), dpad (2D),
 *    and the components .../x, .../y, .../up, .../down, .../left, .../right of the 2D controls
 *    touch/<n>/position (2D), touch/<n>/delta (2D), touch/<n>/press
 *    xr/<hand>/trigger, xr/<hand>/grip, xr/<hand>/thumbstick (2D), ...
 *  Names of other devices and controls are kept as given, they have one dimension unless the control
 *  name says otherwise (position, delta, scroll, stick, dpad, trackpad: two; accelerometer, gravity,
 *  gyroscope, acceleration: three).
 *
 *  Matching of known names is not case sensitive and the path is stored in canonical form. These aliases are
 *  accepted: mouse/left, right, middle, forward, back for the buttons, mouse/x and mouse/y for mouse/delta/x
 *  and mouse/delta/y, mouse/wheel for mouse/scroll/y, gamepad/a, b, x, y for the buttons south, east, west
 *  and north, gamepad/back for select, keyboard/return for enter.
 *
 *  A delta control (mouse/delta, mouse/scroll, touch/<n>/delta) reports the change since the last evaluation.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputControlPath
{
    public:

    CInputControlPath( void );

    /** Parses the text, IsValid() tells whether it was a usable path */
    explicit CInputControlPath( const CString& path );

    /**
     *  Parses the text into this path
     *  @return false when the text is not a path, the path is then invalid
     */
    bool Parse( const CString& path );

    bool IsValid( void ) const;

    /** The canonical text form */
    const CString& GetPath( void ) const;

    /** The device part, for example "keyboard" */
    const CString& GetDevice( void ) const;

    /** Everything after the device, for example "leftStick/x" */
    const CString& GetControl( void ) const;

    /** The number of dimensions of the value of this path, 1 for components */
    UInt32 GetValueDimension( void ) const;

    /** The number of dimensions of the control that this path addresses a part of, equals GetValueDimension() for a whole control */
    UInt32 GetBaseValueDimension( void ) const;

    /** Whether the control reports a change since the last evaluation instead of a state */
    bool IsDeltaControl( void ) const;

    TInputControlComponent GetComponent( void ) const;

    bool IsComponent( void ) const;

    /** The path of the whole control, the path itself when it is not a component */
    CInputControlPath GetBasePath( void ) const;

    /** The text of GetBasePath(), without making a path */
    const CString& GetBasePathText( void ) const;

    /** Whether the device and control name are part of the known vocabulary */
    bool IsKnownControl( void ) const;

    bool operator==( const CInputControlPath& other ) const;

    bool operator!=( const CInputControlPath& other ) const;

    bool operator<( const CInputControlPath& other ) const;

    /** The path of a keyboard key, false for key codes without a name */
    static bool FromKeyCode( const KeyCode keyCode, CInputControlPath& path );

    /** The key code of a keyboard path, false when the path is no keyboard key */
    bool ToKeyCode( KeyCode& keyCode ) const;

    /** The path of a mouse button by its index: 0 left, 1 right, 2 middle, 3 back, 4 forward (the index order of CMouse) */
    static CInputControlPath FromMouseButton( const UInt32 buttonIndex );

    private:

    void Reset( void );

    private:

    CString m_path;
    CString m_device;
    CString m_control;
    CString m_basePath;
    UInt32 m_dimension;
    UInt32 m_baseDimension;
    bool m_isDelta;
    bool m_isKnown;
    bool m_isValid;
    TInputControlComponent m_component;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */
