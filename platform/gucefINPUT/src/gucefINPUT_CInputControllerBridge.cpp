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

#ifndef GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#include "gucefINPUT_CMouseVariableChangedEventData.h"
#define GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H ? */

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

CInputControllerBridge::CInputControllerBridge( CInputActionEvaluator& evaluator, CInputController& controller )
    : CORE::CObserver()
    , m_evaluator( &evaluator )
    , m_controller( &controller )
    , m_pressed()
    , m_layouts()
    , m_defaultLayout( CGamepadLayout::CreateDefault() )
    , m_isAttached( false )
{GUCEF_TRACE;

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
}

/*-------------------------------------------------------------------------*/

void
CInputControllerBridge::Detach( void )
{GUCEF_TRACE;

    if ( !m_isAttached )
        return;
    m_isAttached = false;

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
        m_pressed[ deviceKey ].insert( path.GetPath() );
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

    if ( GUCEF_NULL == eventData )
        return;

    if ( CKeyboard::KeyStateChangedEvent == eventId )
    {
        const CKeyStateChangedEventData* data = static_cast< const CKeyStateChangedEventData* >( eventData );
        CInputControlPath path;
        if ( CInputControlPath::FromKeyCode( data->GetKeyCode(), path ) )
            SetPressed( MakeDeviceKey( "keyboard", (Int32) data->GetDeviceID() ), path, data->GetKeyPressedState() );
    }
    else
    if ( CMouse::MouseButtonEvent == eventId )
    {
        const CMouseButtonEventData* data = static_cast< const CMouseButtonEventData* >( eventData );
        SetPressed( MakeDeviceKey( "mouse", (Int32) data->GetDeviceID() ), CInputControlPath::FromMouseButton( data->GetButtonIndex() ), data->GetPressedState() );
    }
    else
    if ( CMouse::MouseMovedEvent == eventId )
    {
        const CMouseMovedEventData* data = static_cast< const CMouseMovedEventData* >( eventData );
        const Float32 deltaX = (Float32) ( data->GetXPos() - data->GetPrevXPos() );
        const Float32 deltaY = (Float32) ( data->GetPrevYPos() - data->GetYPos() );
        m_evaluator->AddControlDelta( CInputControlPath( "mouse/delta" ), CInputValue( deltaX, deltaY ) );
        m_evaluator->SetControlValue( CInputControlPath( "mouse/position" ), CInputValue( (Float32) data->GetXPos(), (Float32) data->GetYPos() ) );
    }
    else
    if ( CMouse::MouseVariableChangedEvent == eventId )
    {
        const CMouseVariableChangedEventData* data = static_cast< const CMouseVariableChangedEventData* >( eventData );
        const Float32 delta = (Float32) data->GetValueDelta();
        if ( CMouse::MOUSEVARIABLE_WHEEL == data->GetVariableIndex() )
            m_evaluator->AddControlDelta( CInputControlPath( "mouse/scroll" ), CInputValue( 0.0f, delta ) );
        else
        if ( CMouse::MOUSEVARIABLE_HORIZONTAL_WHEEL == data->GetVariableIndex() )
            m_evaluator->AddControlDelta( CInputControlPath( "mouse/scroll" ), CInputValue( delta, 0.0f ) );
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
