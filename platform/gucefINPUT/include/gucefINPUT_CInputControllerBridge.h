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

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef GUCEF_INPUT_CGAMEPADLAYOUT_H
#include "gucefINPUT_CGamepadLayout.h"
#define GUCEF_INPUT_CGAMEPADLAYOUT_H
#endif /* GUCEF_INPUT_CGAMEPADLAYOUT_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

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

/** The classes of devices a bridge follows, as flags */
enum EInputBridgeDeviceClass
{
    INPUTBRIDGEDEVICECLASS_NONE         = 0  ,
    INPUTBRIDGEDEVICECLASS_KEYBOARD     = 1  ,
    INPUTBRIDGEDEVICECLASS_MOUSE        = 2  ,
    INPUTBRIDGEDEVICECLASS_GAMEPAD      = 4  ,
    INPUTBRIDGEDEVICECLASS_TOUCH        = 8  ,
    INPUTBRIDGEDEVICECLASS_RAW_DEVICE   = 16 ,
    INPUTBRIDGEDEVICECLASS_ALL          = 31
};
typedef enum EInputBridgeDeviceClass TInputBridgeDeviceClass;

class CGamepad;
class CTouchFrame;
class CIInputControlListener;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Feeds an action evaluator with what the devices of the input controller report.
 *
 *  Keyboards and mice are followed as they come and go: keys become keyboard/... controls, mouse buttons
 *  mouse/...Button controls, the movement mouse/delta (x to the right, y upwards) and mouse/position (as the
 *  driver reports it), the wheels mouse/scroll (y the wheel, x the horizontal wheel). A control is down while
 *  any device holds it. When a device goes away its held controls are released.
 *
 *  Gamepads (CGamepad, in the standard layout) are followed as they come and go: their buttons become the gamepad/...
 *  controls of the vocabulary (the face buttons buttonSouth .. buttonNorth, leftShoulder, rightShoulder,
 *  leftStickPress, rightStickPress, select, start) and gamepad/guide, gamepad/misc1, gamepad/paddle1 .. paddle4; the
 *  D-pad is gamepad/dpad (2D), the sticks gamepad/leftStick and gamepad/rightStick (2D, y upwards, after the rest
 *  offset of the pad), the triggers gamepad/leftTrigger and gamepad/rightTrigger. With several pads a button is down
 *  while any pad holds it and a stick or trigger takes the pad with the largest deflection. SetGamepadPlayerIndex()
 *  limits the bridge to the pads of one player.
 *
 *  Touch surfaces are followed as they come and go: each contact gets the lowest free slot n while it lasts and sets
 *  touch/<n>/press, touch/<n>/position (as the driver reports it) and touch/<n>/delta (y upwards).
 *
 *  Raw devices (CInputDevice) and devices of other code reach the controls through OnDeviceButton() and
 *  OnDeviceVariable(): the gamepad layout registered for the type name of the device maps the button and variable
 *  indices to gamepad/... controls. The bridge passes the raw devices of the controller with the name of their
 *  driver as the type name.
 *
 *  SetDeviceClasses() selects the classes of devices that are followed, all by default. With SetUpdateOnInputFrame()
 *  the bridge runs the evaluator's Update() at the end of every input pulse of the controller, with the time of the
 *  controller's clock.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputControllerBridge : public CORE::CObserver
{
    public:

    /** The bridge does not own either, both have to outlive it */
    CInputControllerBridge( CInputActionEvaluator& evaluator, CInputController& controller );

    virtual ~CInputControllerBridge();

    /** Starts following the controller and the keyboards and mice that are attached */
    void Attach( void );

    /** Stops following, releases the controls that are held */
    void Detach( void );

    bool IsAttached( void ) const;

    /** Sets the layout for the generic devices of the given type name, an empty name sets the layout for all other types */
    void SetGamepadLayout( const CString& deviceTypeName, const CGamepadLayout& layout );

    /** The layout for the device type, the default layout when the type has none */
    const CGamepadLayout& GetGamepadLayout( const CString& deviceTypeName ) const;

    /** A button of a generic device changed, mapped through the layout of the device type */
    void OnDeviceButton( const CString& deviceTypeName, const Int32 deviceId, const UInt32 buttonIndex, const bool isPressed );

    /** A variable of a generic device changed to the raw value, mapped through the layout of the device type */
    void OnDeviceVariable( const CString& deviceTypeName, const Int32 deviceId, const UInt32 variableIndex, const Float32 rawValue );

    /** The classes of devices that are followed, flags of TInputBridgeDeviceClass, all by default */
    void SetDeviceClasses( const UInt32 deviceClasses );

    UInt32 GetDeviceClasses( void ) const;

    /** Only the pads with this player index are followed, -1 (the default) follows every pad */
    void SetGamepadPlayerIndex( const Int32 playerIndex );

    Int32 GetGamepadPlayerIndex( void ) const;

    /** Whether the bridge updates the evaluator at the end of every input pulse, off by default */
    void SetUpdateOnInputFrame( const bool updateOnInputFrame );

    bool GetUpdateOnInputFrame( void ) const;

    /**
     *  The class of the device that made the last deliberate input: a key or button press, a mouse move of more than
     *  the mouse move threshold, a stick or trigger beyond the deflection threshold, a touch
     */
    TInputBridgeDeviceClass GetLastActiveDeviceClass( void ) const;

    /** Counts the deliberate inputs: it changes with every one, also when the class is the same as before */
    UInt64 GetLastActiveSerial( void ) const;

    /** The family of the pad of the last deliberate gamepad input */
    EGamepadFamily GetLastActiveGamepadFamily( void ) const;

    /**
     *  The listener that is told about every control that is used deliberately, NULL for none (the default). Not owned,
     *  it has to outlive its use by the bridge.
     */
    void SetControlListener( CIInputControlListener* listener );

    CIInputControlListener* GetControlListener( void ) const;

    /** Pixels a mouse has to move to count as deliberate input, 12 */
    void SetMouseMoveThreshold( const Float32 pixels );

    /** The deflection of a stick or trigger that counts as deliberate input, 0.32 */
    void SetAnalogActivityThreshold( const Float32 deflection );

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventId         ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::set< CString >                   TStringSet;
    typedef GUCEF::map< CString, TStringSet >       TPressedMap;
    typedef GUCEF::map< CString, CGamepadLayout >   TLayoutMap;

    private:

    CInputControllerBridge( const CInputControllerBridge& src );                /**< not implemented */
    CInputControllerBridge& operator=( const CInputControllerBridge& src );     /**< not implemented */

    static CString MakeDeviceKey( const CString& kind, const Int32 deviceId );

    void SetPressed( const CString& deviceKey, const CInputControlPath& path, const bool isPressed );

    void ReleaseDevice( const CString& deviceKey );

    bool IsPressedOnAnyDevice( const CInputControlPath& path ) const;

    bool IsFollowed( const UInt32 deviceClass ) const;

    bool IsFollowedGamepad( const CGamepad& gamepad ) const;

    void FollowGamepad( const Int32 deviceId );

    void ForgetGamepad( const Int32 deviceId );

    void UpdateGamepadButton( const EGamepadButton button );

    void UpdateGamepadDpad( void );

    void UpdateGamepadStick( const UInt32 stick );

    void UpdateGamepadTrigger( const UInt32 trigger );

    void UpdateAllGamepadControls( void );

    void OnTouchFrame( const CTouchFrame& frame );

    void ReleaseTouchSlotsOfSurface( const Int32 deviceId );

    void SetLastActive( const TInputBridgeDeviceClass deviceClass, const CGamepad* gamepad );
    void ReportControl( const CInputControlPath& control ) const;

    private:

    typedef GUCEF::vector< CGamepad* > TGamepadVector;

    static const UInt32 TouchSlotCount = 10;

    CInputActionEvaluator* m_evaluator;
    CInputController* m_controller;
    TPressedMap m_pressed;
    TLayoutMap m_layouts;
    CGamepadLayout m_defaultLayout;
    bool m_isAttached;
    UInt32 m_deviceClasses;
    Int32 m_gamepadPlayerIndex;
    bool m_updateOnInputFrame;
    UInt64 m_lastFrameTime;
    bool m_hasLastFrameTime;
    TGamepadVector m_gamepads;
    CInputControlPath m_buttonPaths[ GAMEPADBUTTON_COUNT ];
    CInputControlPath m_dpadPath;
    CInputControlPath m_stickPaths[ 2 ];
    CInputControlPath m_triggerPaths[ 2 ];
    CInputControlPath m_touchPressPaths[ TouchSlotCount ];
    CInputControlPath m_touchPositionPaths[ TouchSlotCount ];
    CInputControlPath m_touchDeltaPaths[ TouchSlotCount ];
    Int32 m_touchSlotSurfaces[ TouchSlotCount ];    /**< the surface of the contact in the slot */
    Int32 m_touchSlotIds[ TouchSlotCount ];         /**< the touch id of the contact in the slot, -1 for a free slot */
    CInputControlPath m_mouseDeltaPath;
    CInputControlPath m_mousePositionPath;
    CInputControlPath m_mouseScrollPath;
    TInputBridgeDeviceClass m_lastActiveDeviceClass;
    EGamepadFamily m_lastActiveGamepadFamily;
    UInt64 m_lastActiveSerial;
    Float32 m_mouseMoveThreshold;
    Float32 m_analogActivityThreshold;
    Float32 m_mouseMoveAccumulated;
    CIInputControlListener* m_controlListener;
    bool m_buttonDown[ GAMEPADBUTTON_COUNT ];       /**< the pad buttons as last seen, for the report of a press */
    UInt32 m_dpadDown;                              /**< the D-pad directions as last seen, one bit each: up, down, left, right */
    Int32 m_stickDirection[ 2 ];                    /**< the direction a stick is reported in: 0 none, 1 up, 2 down, 3 left, 4 right */
    bool m_triggerDown[ 2 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */
