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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_INPUT_CKEYBOARD_H
#include "gucefINPUT_CKeyboard.h"
#define GUCEF_INPUT_CKEYBOARD_H
#endif /* GUCEF_INPUT_CKEYBOARD_H ? */

#ifndef GUCEF_INPUT_CMOUSE_H
#include "gucefINPUT_CMouse.h"
#define GUCEF_INPUT_CMOUSE_H
#endif /* GUCEF_INPUT_CMOUSE_H ? */

#ifndef GUCEF_INPUT_CGAMEPAD_H
#include "gucefINPUT_CGamepad.h"
#define GUCEF_INPUT_CGAMEPAD_H
#endif /* GUCEF_INPUT_CGAMEPAD_H ? */

#ifndef GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#include "gucefINPUT_CGamepadButtonEventData.h"
#define GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#include "gucefINPUT_CGamepadAxisEventData.h"
#define GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#include "gucefINPUT_CGamepadConnectionEventData.h"
#define GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CTOUCHSURFACE_H
#include "gucefINPUT_CTouchSurface.h"
#define GUCEF_INPUT_CTOUCHSURFACE_H
#endif /* GUCEF_INPUT_CTOUCHSURFACE_H ? */

#ifndef GUCEF_INPUT_CTOUCHFRAME_H
#include "gucefINPUT_CTouchFrame.h"
#define GUCEF_INPUT_CTOUCHFRAME_H
#endif /* GUCEF_INPUT_CTOUCHFRAME_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICE_H
#include "gucefINPUT_CInputDevice.h"
#define GUCEF_INPUT_CINPUTDEVICE_H
#endif /* GUCEF_INPUT_CINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceBoolStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceVarStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#ifndef GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#include "gucefINPUT_CMouseVariableChangedEventData.h"
#define GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#include "gucefINPUT_CIInputControlListener.h"
#define GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#endif /* GUCEF_INPUT_CIINPUTCONTROLLISTENER_H ? */

#include "gucefINPUT_CInputControllerBridge.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/
const UInt32 CInputControllerBridge::TouchSlotCount;

/*-------------------------------------------------------------------------*/


CInputControllerBridge::CInputControllerBridge( CInputActionEvaluator& evaluator, CInputController& controller )
    : CORE::CObserver()
    , m_evaluator( &evaluator )
    , m_controller( &controller )
    , m_pressed()
    , m_layouts()
    , m_defaultLayout( CGamepadLayout::CreateDefault() )
    , m_isAttached( false )
    , m_deviceClasses( INPUTBRIDGEDEVICECLASS_ALL )
    , m_gamepadPlayerIndex( -1 )
    , m_updateOnInputFrame( false )
    , m_lastFrameTime( 0 )
    , m_hasLastFrameTime( false )
    , m_gamepads()
    , m_dpadPath( "gamepad/dpad" )
    , m_mouseDeltaPath( "mouse/delta" )
    , m_mousePositionPath( "mouse/position" )
    , m_mouseScrollPath( "mouse/scroll" )
    , m_lastActiveDeviceClass( INPUTBRIDGEDEVICECLASS_NONE )
    , m_lastActiveGamepadFamily( GAMEPADFAMILY_GENERIC )
    , m_lastActiveSerial( 0 )
    , m_mouseMoveThreshold( 12.0f )
    , m_analogActivityThreshold( 0.32f )
    , m_mouseMoveAccumulated( 0.0f )
    , m_controlListener( GUCEF_NULL )
    , m_dpadDown( 0 )
{GUCEF_TRACE;

    for ( UInt32 b=0; b<(UInt32)GAMEPADBUTTON_COUNT; ++b )
        m_buttonDown[ b ] = false;
    m_stickDirection[ 0 ] = m_stickDirection[ 1 ] = 0;
    m_triggerDown[ 0 ] = m_triggerDown[ 1 ] = false;

    static const char* const buttonPaths[ GAMEPADBUTTON_COUNT ] =
    {
        "gamepad/buttonSouth", "gamepad/buttonEast", "gamepad/buttonWest", "gamepad/buttonNorth",
        "gamepad/leftShoulder", "gamepad/rightShoulder",
        "", "",                                             // the triggers as buttons: the triggers are analog controls
        "gamepad/leftStickPress", "gamepad/rightStickPress",
        "", "", "", "",                                     // the D-pad buttons: gamepad/dpad
        "gamepad/select", "gamepad/start", "gamepad/guide", "gamepad/misc1",
        "gamepad/paddle1", "gamepad/paddle2", "gamepad/paddle3", "gamepad/paddle4"
    };
    for ( UInt32 b=0; b<(UInt32)GAMEPADBUTTON_COUNT; ++b )
        if ( '\0' != buttonPaths[ b ][ 0 ] )
            m_buttonPaths[ b ].Parse( buttonPaths[ b ] );
    m_stickPaths[ 0 ].Parse( "gamepad/leftStick" );
    m_stickPaths[ 1 ].Parse( "gamepad/rightStick" );
    m_triggerPaths[ 0 ].Parse( "gamepad/leftTrigger" );
    m_triggerPaths[ 1 ].Parse( "gamepad/rightTrigger" );
    for ( UInt32 s=0; s<TouchSlotCount; ++s )
    {
        const CString slot = "touch/" + CORE::UInt32ToString( s ) + "/";
        m_touchPressPaths[ s ].Parse( slot + "press" );
        m_touchPositionPaths[ s ].Parse( slot + "position" );
        m_touchDeltaPaths[ s ].Parse( slot + "delta" );
        m_touchSlotIds[ s ] = -1;
        m_touchSlotSurfaces[ s ] = -1;
    }

}

/*-------------------------------------------------------------------------*/

CInputControllerBridge::~CInputControllerBridge()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::Attach( void )
{GUCEF_TRACE;

    if ( m_isAttached )
        return;
    m_isAttached = true;

    SubscribeTo( m_controller );

    const CInputController::TKeyboardMap& keyboards = m_controller->GetKeyboardMap();
    for ( CInputController::TKeyboardMap::const_iterator i = keyboards.begin(); i != keyboards.end(); ++i )
        SubscribeTo( i->second );

    const CInputController::TMouseMap& mice = m_controller->GetMouseMap();
    for ( CInputController::TMouseMap::const_iterator i = mice.begin(); i != mice.end(); ++i )
        SubscribeTo( i->second );

    const CInputController::TGamepadMap& gamepads = m_controller->GetGamepadMap();
    for ( CInputController::TGamepadMap::const_iterator i = gamepads.begin(); i != gamepads.end(); ++i )
        FollowGamepad( i->first );

    const CInputController::TTouchSurfaceMap& surfaces = m_controller->GetTouchSurfaceMap();
    for ( CInputController::TTouchSurfaceMap::const_iterator i = surfaces.begin(); i != surfaces.end(); ++i )
        SubscribeTo( i->second );

    const CInputController::TInputDeviceMap& devices = m_controller->GetDeviceMap();
    for ( CInputController::TInputDeviceMap::const_iterator i = devices.begin(); i != devices.end(); ++i )
        SubscribeTo( i->second );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::Detach( void )
{GUCEF_TRACE;

    if ( !m_isAttached )
        return;
    ReleaseTouchSlotsOfSurface( -1 );
    m_gamepads.clear();
    UpdateAllGamepadControls();
    m_isAttached = false;
    m_hasLastFrameTime = false;

    UnsubscribeAllFromObserver();

    // everything that is held is let go
    TPressedMap pressed;
    pressed.swap( m_pressed );
    for ( TPressedMap::const_iterator i = pressed.begin(); i != pressed.end(); ++i )
        for ( TStringSet::const_iterator p = i->second.begin(); p != i->second.end(); ++p )
            m_evaluator->SetControlValue( CInputControlPath( *p ), CInputValue( 0.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
CInputControllerBridge::IsAttached( void ) const
{GUCEF_TRACE;

    return m_isAttached;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetGamepadLayout( const CString& deviceTypeName, const CGamepadLayout& layout )
{GUCEF_TRACE;

    if ( deviceTypeName.IsNULLOrEmpty() )
        m_defaultLayout = layout;
    else
        m_layouts[ deviceTypeName ] = layout;
}

/*-------------------------------------------------------------------------*/

const CGamepadLayout&
CInputControllerBridge::GetGamepadLayout( const CString& deviceTypeName ) const
{GUCEF_TRACE;

    TLayoutMap::const_iterator i = m_layouts.find( deviceTypeName );
    return i == m_layouts.end() ? m_defaultLayout : i->second;
}

/*-------------------------------------------------------------------------*/

CString
CInputControllerBridge::MakeDeviceKey( const CString& kind, const Int32 deviceId )
{GUCEF_TRACE;

    return kind + '#' + CORE::Int32ToString( deviceId );
}

/*-------------------------------------------------------------------------*/

bool
CInputControllerBridge::IsPressedOnAnyDevice( const CInputControlPath& path ) const
{GUCEF_TRACE;

    for ( TPressedMap::const_iterator i = m_pressed.begin(); i != m_pressed.end(); ++i )
        if ( i->second.end() != i->second.find( path.GetPath() ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetPressed( const CString& deviceKey, const CInputControlPath& path, const bool isPressed )
{GUCEF_TRACE;

    if ( !path.IsValid() )
        return;

    if ( isPressed )
    {
        if ( GUCEF_NULL != m_controlListener && !IsPressedOnAnyDevice( path ) )
            ReportControl( path );
        m_pressed[ deviceKey ].insert( path.GetPath() );
    }
    else
    {
        TPressedMap::iterator i = m_pressed.find( deviceKey );
        if ( i != m_pressed.end() )
        {
            i->second.erase( path.GetPath() );
            if ( i->second.empty() )
                m_pressed.erase( i );
        }
    }
    m_evaluator->SetControlValue( path, CInputValue( IsPressedOnAnyDevice( path ) ? 1.0f : 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::ReleaseDevice( const CString& deviceKey )
{GUCEF_TRACE;

    TPressedMap::iterator i = m_pressed.find( deviceKey );
    if ( i == m_pressed.end() )
        return;

    const TStringSet held = i->second;
    m_pressed.erase( i );
    for ( TStringSet::const_iterator p = held.begin(); p != held.end(); ++p )
    {
        const CInputControlPath path( *p );
        m_evaluator->SetControlValue( path, CInputValue( IsPressedOnAnyDevice( path ) ? 1.0f : 0.0f ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::OnDeviceButton( const CString& deviceTypeName, const Int32 deviceId, const UInt32 buttonIndex, const bool isPressed )
{GUCEF_TRACE;

    TGamepadControl control = GAMEPADCONTROL_NONE;
    if ( !GetGamepadLayout( deviceTypeName ).MapButton( buttonIndex, control ) )
        return;
    SetPressed( MakeDeviceKey( deviceTypeName, deviceId ), CGamepadLayout::GetControlPath( control ), isPressed );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::OnDeviceVariable( const CString& deviceTypeName, const Int32 deviceId, const UInt32 variableIndex, const Float32 rawValue )
{GUCEF_TRACE;

    TGamepadControl control = GAMEPADCONTROL_NONE;
    Float32 value = 0.0f;
    if ( !GetGamepadLayout( deviceTypeName ).MapAxis( variableIndex, rawValue, control, value ) )
        return;
    m_evaluator->SetControlValue( CGamepadLayout::GetControlPath( control ), CInputValue( value ) );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::OnNotify( CORE::CNotifier* notifier   ,
                                  const CORE::CEvent& eventId ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CInputController::InputFrameEvent == eventId )
    {
        if ( !m_updateOnInputFrame )
            return;
        const UInt64 now = m_controller->GetClock().GetTimeInMicroseconds();
        const Float64 seconds = ( m_hasLastFrameTime && now > m_lastFrameTime ) ? (Float64) ( now - m_lastFrameTime ) / 1000000.0 : 0.0;
        m_lastFrameTime = now;
        m_hasLastFrameTime = true;
        m_evaluator->Update( seconds );
        return;
    }

    if ( GUCEF_NULL == eventData )
        return;

    if ( CKeyboard::KeyStateChangedEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_KEYBOARD ) )
            return;
        const CKeyStateChangedEventData* data = static_cast< const CKeyStateChangedEventData* >( eventData );
        CInputControlPath path;
        if ( CInputControlPath::FromKeyCode( data->GetKeyCode(), path ) )
            SetPressed( MakeDeviceKey( "keyboard", (Int32) data->GetDeviceID() ), path, data->GetKeyPressedState() );
        if ( data->GetKeyPressedState() )
            SetLastActive( INPUTBRIDGEDEVICECLASS_KEYBOARD, GUCEF_NULL );
    }
    else
    if ( CMouse::MouseButtonEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_MOUSE ) )
            return;
        const CMouseButtonEventData* data = static_cast< const CMouseButtonEventData* >( eventData );
        SetPressed( MakeDeviceKey( "mouse", (Int32) data->GetDeviceID() ), CInputControlPath::FromMouseButton( data->GetButtonIndex() ), data->GetPressedState() );
        if ( data->GetPressedState() )
            SetLastActive( INPUTBRIDGEDEVICECLASS_MOUSE, GUCEF_NULL );
    }
    else
    if ( CMouse::MouseMovedEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_MOUSE ) )
            return;
        const CMouseMovedEventData* data = static_cast< const CMouseMovedEventData* >( eventData );
        const Float32 deltaX = (Float32) ( data->GetXPos() - data->GetPrevXPos() );
        const Float32 deltaY = (Float32) ( data->GetPrevYPos() - data->GetYPos() );
        m_evaluator->AddControlDelta( m_mouseDeltaPath, CInputValue( deltaX, deltaY ) );
        m_evaluator->SetControlValue( m_mousePositionPath, CInputValue( (Float32) data->GetXPos(), (Float32) data->GetYPos() ) );
        m_mouseMoveAccumulated += sqrtf( deltaX * deltaX + deltaY * deltaY );
        if ( m_mouseMoveAccumulated > m_mouseMoveThreshold )
        {
            m_mouseMoveAccumulated = 0.0f;
            SetLastActive( INPUTBRIDGEDEVICECLASS_MOUSE, GUCEF_NULL );
        }
    }
    else
    if ( CMouse::MouseVariableChangedEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_MOUSE ) )
            return;
        const CMouseVariableChangedEventData* data = static_cast< const CMouseVariableChangedEventData* >( eventData );
        const Float32 delta = (Float32) data->GetValueDelta();
        if ( CMouse::MOUSEVARIABLE_WHEEL == data->GetVariableIndex() )
            m_evaluator->AddControlDelta( m_mouseScrollPath, CInputValue( 0.0f, delta ) );
        else
        if ( CMouse::MOUSEVARIABLE_HORIZONTAL_WHEEL == data->GetVariableIndex() )
            m_evaluator->AddControlDelta( m_mouseScrollPath, CInputValue( delta, 0.0f ) );
    }
    else
    if ( CGamepad::GamepadButtonEvent == eventId )
    {
        const CGamepadButtonEventData* data = static_cast< const CGamepadButtonEventData* >( eventData );
        UpdateGamepadButton( data->GetButton() );
        const CGamepad* gamepad = static_cast< const CGamepad* >( notifier );
        if ( data->GetPressedState() && IsFollowedGamepad( *gamepad ) )
            SetLastActive( INPUTBRIDGEDEVICECLASS_GAMEPAD, gamepad );
    }
    else
    if ( CGamepad::GamepadAxisEvent == eventId )
    {
        const CGamepadAxisEventData* data = static_cast< const CGamepadAxisEventData* >( eventData );
        const EGamepadAxis axis = data->GetAxis();
        if ( GAMEPADAXIS_LEFT_X == axis || GAMEPADAXIS_LEFT_Y == axis )
            UpdateGamepadStick( 0 );
        else
        if ( GAMEPADAXIS_RIGHT_X == axis || GAMEPADAXIS_RIGHT_Y == axis )
            UpdateGamepadStick( 1 );
        else
        if ( GAMEPADAXIS_TRIGGER_LEFT == axis )
            UpdateGamepadTrigger( 0 );
        else
        if ( GAMEPADAXIS_TRIGGER_RIGHT == axis )
            UpdateGamepadTrigger( 1 );

        const CGamepad* gamepad = static_cast< const CGamepad* >( notifier );
        if ( IsFollowedGamepad( *gamepad ) )
        {
            const Float32 value = gamepad->GetCalibratedAxis( axis );
            Float32 deflection = value < 0.0f ? -value : value;
            if ( GAMEPADAXIS_LEFT_X == axis || GAMEPADAXIS_LEFT_Y == axis || GAMEPADAXIS_RIGHT_X == axis || GAMEPADAXIS_RIGHT_Y == axis )
            {
                const EGamepadAxis otherAxis = (EGamepadAxis) ( ( (UInt32) axis ) ^ 1u );
                const Float32 other = gamepad->GetCalibratedAxis( otherAxis );
                deflection = sqrtf( value * value + other * other );
            }
            if ( deflection > m_analogActivityThreshold )
                SetLastActive( INPUTBRIDGEDEVICECLASS_GAMEPAD, gamepad );
        }
    }
    else
    if ( CTouchSurface::TouchFrameEvent == eventId )
    {
        if ( IsFollowed( INPUTBRIDGEDEVICECLASS_TOUCH ) )
            OnTouchFrame( *static_cast< const CTouchFrame* >( eventData ) );
    }
    else
    if ( CInputDevice::BoolStateChangedEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_RAW_DEVICE ) )
            return;
        const CInputDeviceBoolStateChangedEventData* data = static_cast< const CInputDeviceBoolStateChangedEventData* >( eventData );
        CInputDevice* device = static_cast< CInputDevice* >( notifier );
        const CString typeName = GUCEF_NULL != device->GetInputDriver() ? device->GetInputDriver()->GetName() : CString::Empty;
        OnDeviceButton( typeName, data->GetDeviceID(), data->GetIndex(), data->GetState() );
        if ( data->GetState() )
            SetLastActive( INPUTBRIDGEDEVICECLASS_RAW_DEVICE, GUCEF_NULL );
    }
    else
    if ( CInputDevice::VarStateChangedEvent == eventId )
    {
        if ( !IsFollowed( INPUTBRIDGEDEVICECLASS_RAW_DEVICE ) )
            return;
        const CInputDeviceVarStateChangedEventData* data = static_cast< const CInputDeviceVarStateChangedEventData* >( eventData );
        CInputDevice* device = static_cast< CInputDevice* >( notifier );
        const CString typeName = GUCEF_NULL != device->GetInputDriver() ? device->GetInputDriver()->GetName() : CString::Empty;
        OnDeviceVariable( typeName, data->GetDeviceID(), data->GetIndex(), data->GetValue() );
    }
    else
    if ( CInputController::KeyboardAttachedEvent == eventId )
    {
        const Int32 deviceId = static_cast< CInputController::TKeyboardAttachedEventData* >( eventData )->GetData();
        const CInputController::TKeyboardMap& keyboards = m_controller->GetKeyboardMap();
        CInputController::TKeyboardMap::const_iterator i = keyboards.find( deviceId );
        if ( i != keyboards.end() )
            SubscribeTo( i->second );
    }
    else
    if ( CInputController::MouseAttachedEvent == eventId )
    {
        const Int32 deviceId = static_cast< CInputController::TMouseAttachedEventData* >( eventData )->GetData();
        const CInputController::TMouseMap& mice = m_controller->GetMouseMap();
        CInputController::TMouseMap::const_iterator i = mice.find( deviceId );
        if ( i != mice.end() )
            SubscribeTo( i->second );
    }
    else
    if ( CInputController::GamepadAttachedEvent == eventId )
    {
        FollowGamepad( static_cast< CGamepadConnectionEventData* >( eventData )->GetDeviceId() );
    }
    else
    if ( CInputController::GamepadDetachedEvent == eventId )
    {
        ForgetGamepad( static_cast< CGamepadConnectionEventData* >( eventData )->GetDeviceId() );
    }
    else
    if ( CInputController::GamepadPlayerIndexChangedEvent == eventId )
    {
        UpdateAllGamepadControls();
    }
    else
    if ( CInputController::TouchSurfaceAttachedEvent == eventId )
    {
        CTouchSurface* surface = m_controller->GetTouchSurface( static_cast< CInputController::TTouchSurfaceAttachedEventData* >( eventData )->GetData() );
        if ( GUCEF_NULL != surface )
            SubscribeTo( surface );
    }
    else
    if ( CInputController::TouchSurfaceDetachedEvent == eventId )
    {
        ReleaseTouchSlotsOfSurface( static_cast< CInputController::TTouchSurfaceDetachedEventData* >( eventData )->GetData() );
    }
    else
    if ( CInputController::JoystickAttachedEvent == eventId )
    {
        const Int32 deviceId = static_cast< CInputController::TJoystickAttachedEventData* >( eventData )->GetData();
        const CInputController::TInputDeviceMap& devices = m_controller->GetDeviceMap();
        CInputController::TInputDeviceMap::const_iterator i = devices.find( deviceId );
        if ( i != devices.end() )
            SubscribeTo( i->second );
    }
    else
    if ( CInputController::KeyboardDetachedEvent == eventId )
    {
        ReleaseDevice( MakeDeviceKey( "keyboard", static_cast< CInputController::TKeyboardDetachedEventData* >( eventData )->GetData() ) );
    }
    else
    if ( CInputController::MouseDetachedEvent == eventId )
    {
        ReleaseDevice( MakeDeviceKey( "mouse", static_cast< CInputController::TMouseDetachedEventData* >( eventData )->GetData() ) );
    }
}

void
CInputControllerBridge::SetDeviceClasses( const UInt32 deviceClasses )
{GUCEF_TRACE;

    m_deviceClasses = deviceClasses & INPUTBRIDGEDEVICECLASS_ALL;
    UpdateAllGamepadControls();
}

/*-------------------------------------------------------------------------*/

UInt32
CInputControllerBridge::GetDeviceClasses( void ) const
{GUCEF_TRACE;

    return m_deviceClasses;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetGamepadPlayerIndex( const Int32 playerIndex )
{GUCEF_TRACE;

    m_gamepadPlayerIndex = playerIndex < 0 ? -1 : playerIndex;
    UpdateAllGamepadControls();
}

/*-------------------------------------------------------------------------*/

Int32
CInputControllerBridge::GetGamepadPlayerIndex( void ) const
{GUCEF_TRACE;

    return m_gamepadPlayerIndex;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetUpdateOnInputFrame( const bool updateOnInputFrame )
{GUCEF_TRACE;

    m_updateOnInputFrame = updateOnInputFrame;
    m_hasLastFrameTime = false;
}

/*-------------------------------------------------------------------------*/

bool
CInputControllerBridge::GetUpdateOnInputFrame( void ) const
{GUCEF_TRACE;

    return m_updateOnInputFrame;
}

/*-------------------------------------------------------------------------*/

TInputBridgeDeviceClass
CInputControllerBridge::GetLastActiveDeviceClass( void ) const
{GUCEF_TRACE;

    return m_lastActiveDeviceClass;
}

/*-------------------------------------------------------------------------*/

EGamepadFamily
CInputControllerBridge::GetLastActiveGamepadFamily( void ) const
{GUCEF_TRACE;

    return m_lastActiveGamepadFamily;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetMouseMoveThreshold( const Float32 pixels )
{GUCEF_TRACE;

    m_mouseMoveThreshold = pixels < 0.0f ? 0.0f : pixels;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetAnalogActivityThreshold( const Float32 deflection )
{GUCEF_TRACE;

    m_analogActivityThreshold = deflection < 0.0f ? 0.0f : deflection;
}

/*-------------------------------------------------------------------------*/

UInt64
CInputControllerBridge::GetLastActiveSerial( void ) const
{GUCEF_TRACE;

    return m_lastActiveSerial;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetControlListener( CIInputControlListener* listener )
{GUCEF_TRACE;

    m_controlListener = listener;
}

/*-------------------------------------------------------------------------*/

CIInputControlListener*
CInputControllerBridge::GetControlListener( void ) const
{GUCEF_TRACE;

    return m_controlListener;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::ReportControl( const CInputControlPath& control ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_controlListener && control.IsValid() )
        m_controlListener->OnInputControlUsed( control );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::SetLastActive( const TInputBridgeDeviceClass deviceClass, const CGamepad* gamepad )
{GUCEF_TRACE;

    m_lastActiveDeviceClass = deviceClass;
    ++m_lastActiveSerial;
    if ( GUCEF_NULL != gamepad )
        m_lastActiveGamepadFamily = gamepad->GetDescriptor().GetFamily();
}

/*-------------------------------------------------------------------------*/

bool
CInputControllerBridge::IsFollowed( const UInt32 deviceClass ) const
{GUCEF_TRACE;

    return 0 != ( m_deviceClasses & deviceClass );
}

/*-------------------------------------------------------------------------*/

bool
CInputControllerBridge::IsFollowedGamepad( const CGamepad& gamepad ) const
{GUCEF_TRACE;

    return IsFollowed( INPUTBRIDGEDEVICECLASS_GAMEPAD ) && ( m_gamepadPlayerIndex < 0 || gamepad.GetPlayerIndex() == m_gamepadPlayerIndex );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::FollowGamepad( const Int32 deviceId )
{GUCEF_TRACE;

    CGamepad* gamepad = m_controller->GetGamepad( deviceId );
    if ( GUCEF_NULL == gamepad )
        return;
    for ( UInt32 i=0; i<(UInt32)m_gamepads.size(); ++i )
        if ( m_gamepads[ i ] == gamepad )
            return;
    m_gamepads.push_back( gamepad );
    SubscribeTo( gamepad );
    UpdateAllGamepadControls();
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::ForgetGamepad( const Int32 deviceId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_gamepads.size(); ++i )
    {
        if ( m_gamepads[ i ]->GetDeviceId() == deviceId )
        {
            UnsubscribeFrom( *m_gamepads[ i ] );
            m_gamepads.erase( m_gamepads.begin() + i );
            UpdateAllGamepadControls();
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::UpdateGamepadButton( const EGamepadButton button )
{GUCEF_TRACE;

    if ( GAMEPADBUTTON_DPAD_UP == button || GAMEPADBUTTON_DPAD_DOWN == button || GAMEPADBUTTON_DPAD_LEFT == button || GAMEPADBUTTON_DPAD_RIGHT == button )
    {
        UpdateGamepadDpad();
        return;
    }
    if ( button < 0 || button >= GAMEPADBUTTON_COUNT || !m_buttonPaths[ button ].IsValid() )
        return;

    bool isPressed = false;
    for ( UInt32 i=0; i<(UInt32)m_gamepads.size() && !isPressed; ++i )
        isPressed = IsFollowedGamepad( *m_gamepads[ i ] ) && m_gamepads[ i ]->IsButtonPressed( button );
    const bool wasPressed = m_buttonDown[ button ];
    m_buttonDown[ button ] = isPressed;
    m_evaluator->SetControlValue( m_buttonPaths[ button ], CInputValue( isPressed ? 1.0f : 0.0f ) );
    if ( isPressed && !wasPressed )
        ReportControl( m_buttonPaths[ button ] );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::UpdateGamepadDpad( void )
{GUCEF_TRACE;

    bool up = false, down = false, left = false, right = false;
    for ( UInt32 i=0; i<(UInt32)m_gamepads.size(); ++i )
    {
        const CGamepad& gamepad = *m_gamepads[ i ];
        if ( !IsFollowedGamepad( gamepad ) )
            continue;
        up = up || gamepad.IsButtonPressed( GAMEPADBUTTON_DPAD_UP );
        down = down || gamepad.IsButtonPressed( GAMEPADBUTTON_DPAD_DOWN );
        left = left || gamepad.IsButtonPressed( GAMEPADBUTTON_DPAD_LEFT );
        right = right || gamepad.IsButtonPressed( GAMEPADBUTTON_DPAD_RIGHT );
    }
    const Float32 x = ( right ? 1.0f : 0.0f ) - ( left ? 1.0f : 0.0f );
    const Float32 y = ( up ? 1.0f : 0.0f ) - ( down ? 1.0f : 0.0f );
    m_evaluator->SetControlValue( m_dpadPath, CInputValue( x, y ) );

    if ( GUCEF_NULL != m_controlListener )
    {
        static const char* const directionPaths[ 4 ] = { "gamepad/dpad/up", "gamepad/dpad/down", "gamepad/dpad/left", "gamepad/dpad/right" };
        const bool states[ 4 ] = { up, down, left, right };
        for ( UInt32 d=0; d<4; ++d )
        {
            const bool wasDown = 0 != ( m_dpadDown & ( 1u << d ) );
            if ( states[ d ] && !wasDown )
                ReportControl( CInputControlPath( directionPaths[ d ] ) );
        }
    }
    m_dpadDown = ( up ? 1u : 0u ) | ( down ? 2u : 0u ) | ( left ? 4u : 0u ) | ( right ? 8u : 0u );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::UpdateGamepadStick( const UInt32 stick )
{GUCEF_TRACE;

    const EGamepadAxis axisX = 0 == stick ? GAMEPADAXIS_LEFT_X : GAMEPADAXIS_RIGHT_X;
    const EGamepadAxis axisY = 0 == stick ? GAMEPADAXIS_LEFT_Y : GAMEPADAXIS_RIGHT_Y;
    Float32 bestX = 0.0f;
    Float32 bestY = 0.0f;
    Float32 bestSquared = -1.0f;
    for ( UInt32 i=0; i<(UInt32)m_gamepads.size(); ++i )
    {
        const CGamepad& gamepad = *m_gamepads[ i ];
        if ( !IsFollowedGamepad( gamepad ) )
            continue;
        const Float32 x = gamepad.GetCalibratedAxis( axisX );
        const Float32 y = -gamepad.GetCalibratedAxis( axisY );   // the pad's y grows downwards, the control's upwards
        const Float32 squared = x * x + y * y;
        if ( squared > bestSquared )
        {
            bestSquared = squared;
            bestX = x;
            bestY = y;
        }
    }
    m_evaluator->SetControlValue( m_stickPaths[ stick ], CInputValue( bestX, bestY ) );

    // a use is the throw past 0.6 in the direction of the larger component
    static const Float32 useThreshold = 0.6f;
    const Float32 absX = bestX < 0.0f ? -bestX : bestX;
    const Float32 absY = bestY < 0.0f ? -bestY : bestY;
    Int32 direction = 0;
    if ( absX >= absY && absX >= useThreshold )
        direction = bestX > 0.0f ? 4 : 3;
    else
    if ( absY > absX && absY >= useThreshold )
        direction = bestY > 0.0f ? 1 : 2;
    if ( 0 != direction && direction != m_stickDirection[ stick ] && GUCEF_NULL != m_controlListener )
    {
        static const char* const directionNames[ 5 ] = { "", "/up", "/down", "/left", "/right" };
        ReportControl( CInputControlPath( m_stickPaths[ stick ].GetPath() + directionNames[ direction ] ) );
    }
    m_stickDirection[ stick ] = direction;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::UpdateGamepadTrigger( const UInt32 trigger )
{GUCEF_TRACE;

    const EGamepadAxis axis = 0 == trigger ? GAMEPADAXIS_TRIGGER_LEFT : GAMEPADAXIS_TRIGGER_RIGHT;
    Float32 best = 0.0f;
    for ( UInt32 i=0; i<(UInt32)m_gamepads.size(); ++i )
    {
        const CGamepad& gamepad = *m_gamepads[ i ];
        if ( !IsFollowedGamepad( gamepad ) )
            continue;
        const Float32 value = gamepad.GetCalibratedAxis( axis );
        if ( value > best )
            best = value;
    }
    m_evaluator->SetControlValue( m_triggerPaths[ trigger ], CInputValue( best ) );

    const bool isDown = best >= 0.6f;
    if ( isDown && !m_triggerDown[ trigger ] )
        ReportControl( m_triggerPaths[ trigger ] );
    m_triggerDown[ trigger ] = isDown;
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::UpdateAllGamepadControls( void )
{GUCEF_TRACE;

    if ( !m_isAttached )
        return;
    for ( UInt32 b=0; b<(UInt32)GAMEPADBUTTON_COUNT; ++b )
        UpdateGamepadButton( (EGamepadButton) b );
    UpdateGamepadStick( 0 );
    UpdateGamepadStick( 1 );
    UpdateGamepadTrigger( 0 );
    UpdateGamepadTrigger( 1 );
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::OnTouchFrame( const CTouchFrame& frame )
{GUCEF_TRACE;

    const Int32 surface = frame.GetDeviceId();
    for ( UInt32 p=0; p<frame.GetPointCount(); ++p )
    {
        const CTouchPoint& point = frame.GetPoint( p );

        // the slot of the contact, a new contact takes the lowest free slot
        Int32 slot = -1;
        for ( UInt32 s=0; s<TouchSlotCount && slot < 0; ++s )
            if ( m_touchSlotIds[ s ] == point.GetTouchId() && m_touchSlotSurfaces[ s ] == surface )
                slot = (Int32) s;
        if ( slot < 0 )
        {
            if ( TOUCHPHASE_BEGAN != point.GetPhase() )
                continue;
            for ( UInt32 s=0; s<TouchSlotCount && slot < 0; ++s )
                if ( m_touchSlotIds[ s ] < 0 )
                    slot = (Int32) s;
            if ( slot < 0 )
                continue;
            m_touchSlotIds[ slot ] = point.GetTouchId();
            m_touchSlotSurfaces[ slot ] = surface;
            SetLastActive( INPUTBRIDGEDEVICECLASS_TOUCH, GUCEF_NULL );
        }

        const ETouchPhase phase = point.GetPhase();
        const bool isDown = TOUCHPHASE_ENDED != phase && TOUCHPHASE_CANCELLED != phase;
        m_evaluator->SetControlValue( m_touchPositionPaths[ slot ], CInputValue( point.GetX(), point.GetY() ) );
        if ( TOUCHPHASE_BEGAN != phase && TOUCHPHASE_CANCELLED != phase )
            m_evaluator->AddControlDelta( m_touchDeltaPaths[ slot ], CInputValue( point.GetX() - point.GetPreviousX(), point.GetPreviousY() - point.GetY() ) );
        m_evaluator->SetControlValue( m_touchPressPaths[ slot ], CInputValue( isDown ? 1.0f : 0.0f ) );
        if ( !isDown )
        {
            m_touchSlotIds[ slot ] = -1;
            m_touchSlotSurfaces[ slot ] = -1;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::ReleaseTouchSlotsOfSurface( const Int32 deviceId )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<TouchSlotCount; ++s )
    {
        if ( m_touchSlotIds[ s ] < 0 || ( deviceId >= 0 && m_touchSlotSurfaces[ s ] != deviceId ) )
            continue;
        m_evaluator->SetControlValue( m_touchPressPaths[ s ], CInputValue( 0.0f ) );
        m_touchSlotIds[ s ] = -1;
        m_touchSlotSurfaces[ s ] = -1;
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
