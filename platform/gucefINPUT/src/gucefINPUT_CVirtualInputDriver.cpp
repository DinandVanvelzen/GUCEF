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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#include "gucefINPUT_CVirtualInputDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 CVirtualInputDriver::FirstVirtualDeviceId = 0x10000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVirtualInputDriver::CVirtualInputDriver( void )
    : CInputDriver()
    , m_keyboards()
    , m_gamepads()
    , m_rawDevices()
    , m_touchSurfaces()
    , m_rumbles()
    , m_rumbleRequestCount( 0 )
    , m_deviceChangeNotificationCount( 0 )
    , m_hasDeviceHaptics( false )
    , m_playedDeviceHaptics()
    , m_manualClock()
    , m_usesManualClock( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVirtualInputDriver::~CVirtualInputDriver()
{GUCEF_TRACE;

    // a copy: every removal changes the list
    TDeviceIdVector keyboards = m_keyboards;
    for ( TDeviceIdVector::iterator i=keyboards.begin(); i!=keyboards.end(); ++i )
        DestroyKeyboard( *i );
    TDeviceIdVector gamepads = m_gamepads;
    for ( TDeviceIdVector::iterator i=gamepads.begin(); i!=gamepads.end(); ++i )
        DestroyGamepad( *i );
    TDeviceIdVector rawDevices = m_rawDevices;
    for ( TDeviceIdVector::iterator i=rawDevices.begin(); i!=rawDevices.end(); ++i )
        DestroyRawDevice( *i );
    TDeviceIdVector touchSurfaces = m_touchSurfaces;
    for ( TDeviceIdVector::iterator i=touchSurfaces.begin(); i!=touchSurfaces.end(); ++i )
        DestroyTouchSurface( *i );
    UseManualClock( false );
}

/*-------------------------------------------------------------------------*/

const CORE::TVersion*
CVirtualInputDriver::GetVersion( void )
{GUCEF_TRACE;

    static CORE::TVersion version = { 1, 0, 0, 0 };
    return &version;
}

/*-------------------------------------------------------------------------*/

CString
CVirtualInputDriver::GetName( void ) const
{GUCEF_TRACE;

    return "Virtual";
}

/*-------------------------------------------------------------------------*/

Int32
CVirtualInputDriver::CreateKeyboard( void )
{GUCEF_TRACE;

    // the first id from the base that no device of the controller has, whichever driver made it
    CInputController& controller = CInputGlobal::Instance()->GetInputController();
    const CInputController::TKeyboardMap& keyboards = controller.GetKeyboardMap();
    Int32 deviceId = FirstVirtualDeviceId;
    while ( keyboards.find( deviceId ) != keyboards.end() )
        ++deviceId;

    AddKeyboard( deviceId );
    if ( keyboards.find( deviceId ) == keyboards.end() )
        return -1;
    m_keyboards.push_back( deviceId );
    return deviceId;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::DestroyKeyboard( Int32 deviceId )
{GUCEF_TRACE;

    TDeviceIdVector::iterator i = std::find( m_keyboards.begin(), m_keyboards.end(), deviceId );
    if ( i == m_keyboards.end() )
        return false;
    m_keyboards.erase( i );
    RemoveKeyboard( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CVirtualInputDriver::GetKeyboardCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_keyboards.size();
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::IsKeyboardOfThisDriver( Int32 deviceId ) const
{GUCEF_TRACE;

    return std::find( m_keyboards.begin(), m_keyboards.end(), deviceId ) != m_keyboards.end();
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendKey( Int32 inputContextId, Int32 deviceId, KeyCode keyCode, bool pressed )
{GUCEF_TRACE;

    if ( !IsKeyboardOfThisDriver( deviceId ) )
        return false;
    InjectKeyboardKeyChange( inputContextId, deviceId, keyCode, pressed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendText( Int32 inputContextId, Int32 deviceId, const CString& utf8Text )
{GUCEF_TRACE;

    if ( !IsKeyboardOfThisDriver( deviceId ) )
        return false;
    InjectKeyboardText( inputContextId, deviceId, utf8Text );
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The first id from the base that the map does not hold */
template < class TMap >
Int32
FirstFreeVirtualId( const TMap& devices, Int32 base )
{GUCEF_TRACE;

    Int32 deviceId = base;
    while ( devices.find( deviceId ) != devices.end() )
        ++deviceId;
    return deviceId;
}

bool
Contains( const GUCEF::vector< Int32 >& ids, Int32 id )
{GUCEF_TRACE;

    return std::find( ids.begin(), ids.end(), id ) != ids.end();
}

bool
Erase( GUCEF::vector< Int32 >& ids, Int32 id )
{GUCEF_TRACE;

    GUCEF::vector< Int32 >::iterator i = std::find( ids.begin(), ids.end(), id );
    if ( i == ids.end() )
        return false;
    ids.erase( i );
    return true;
}

}

/*-------------------------------------------------------------------------*/

Int32
CVirtualInputDriver::CreateGamepad( const CGamepadDescriptor& descriptor )
{GUCEF_TRACE;

    CInputController& controller = CInputGlobal::Instance()->GetInputController();
    const Int32 deviceId = FirstFreeVirtualId( controller.GetGamepadMap(), FirstVirtualDeviceId );
    AddGamepad( deviceId, descriptor );
    if ( GUCEF_NULL == controller.GetGamepad( deviceId ) )
        return -1;
    m_gamepads.push_back( deviceId );
    return deviceId;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::DestroyGamepad( Int32 deviceId )
{GUCEF_TRACE;

    if ( !Erase( m_gamepads, deviceId ) )
        return false;
    RemoveGamepad( deviceId );
    m_rumbles.erase( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CVirtualInputDriver::GetGamepadCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_gamepads.size();
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::IsGamepadOfThisDriver( Int32 deviceId ) const
{GUCEF_TRACE;

    return Contains( m_gamepads, deviceId );
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendGamepadButton( Int32 deviceId, EGamepadButton button, bool pressed, UInt64 timestamp )
{GUCEF_TRACE;

    if ( !IsGamepadOfThisDriver( deviceId ) )
        return false;
    InjectGamepadButtonChange( deviceId, button, pressed, timestamp );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendGamepadAxis( Int32 deviceId, EGamepadAxis axis, Float32 value, UInt64 timestamp )
{GUCEF_TRACE;

    if ( !IsGamepadOfThisDriver( deviceId ) )
        return false;
    InjectGamepadAxisChange( deviceId, axis, value, timestamp );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SetGamepadRumble( const Int32 deviceID        ,
                                       const Float32 lowFrequency  ,
                                       const Float32 highFrequency ,
                                       const Float32 leftTrigger   ,
                                       const Float32 rightTrigger  ,
                                       const UInt32 durationInMs   )
{GUCEF_TRACE;

    if ( !IsGamepadOfThisDriver( deviceID ) )
        return false;
    CGamepad* gamepad = CInputGlobal::Instance()->GetInputController().GetGamepad( deviceID );
    if ( GUCEF_NULL == gamepad || !gamepad->GetDescriptor().HasCapability( GAMEPADCAPABILITY_RUMBLE ) )
        return false;
    CHapticEffect rumble( lowFrequency, highFrequency, durationInMs, DEVICEHAPTICPATTERN_TICK );
    rumble.SetLeftTrigger( leftTrigger );
    rumble.SetRightTrigger( rightTrigger );
    m_rumbles[ deviceID ] = rumble;
    ++m_rumbleRequestCount;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::GetLastRumble( Int32 deviceId, CHapticEffect& rumble ) const
{GUCEF_TRACE;

    TRumbleMap::const_iterator i = m_rumbles.find( deviceId );
    if ( i == m_rumbles.end() )
        return false;
    rumble = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CVirtualInputDriver::GetRumbleRequestCount( void ) const
{GUCEF_TRACE;

    return m_rumbleRequestCount;
}

/*-------------------------------------------------------------------------*/

Int32
CVirtualInputDriver::CreateRawDevice( void )
{GUCEF_TRACE;

    CInputController& controller = CInputGlobal::Instance()->GetInputController();
    const Int32 deviceId = FirstFreeVirtualId( controller.GetDeviceMap(), FirstVirtualDeviceId );
    AddDevice( deviceId );
    if ( GUCEF_NULL == controller.GetDevice( deviceId ) )
        return -1;
    m_rawDevices.push_back( deviceId );
    return deviceId;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::DestroyRawDevice( Int32 deviceId )
{GUCEF_TRACE;

    if ( !Erase( m_rawDevices, deviceId ) )
        return false;
    RemoveDevice( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendDeviceBoolean( Int32 deviceId, UInt32 index, bool state )
{GUCEF_TRACE;

    if ( !Contains( m_rawDevices, deviceId ) )
        return false;
    InjectDeviceBooleanChange( deviceId, index, state );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendDeviceVariable( Int32 deviceId, UInt32 index, Float32 value )
{GUCEF_TRACE;

    if ( !Contains( m_rawDevices, deviceId ) )
        return false;
    InjectDeviceVariableChange( deviceId, index, value );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CVirtualInputDriver::CreateTouchSurface( Int32 inputContextId )
{GUCEF_TRACE;

    CInputController& controller = CInputGlobal::Instance()->GetInputController();
    const Int32 deviceId = FirstFreeVirtualId( controller.GetTouchSurfaceMap(), FirstVirtualDeviceId );
    AddTouchSurface( deviceId, inputContextId );
    if ( GUCEF_NULL == controller.GetTouchSurface( deviceId ) )
        return -1;
    m_touchSurfaces.push_back( deviceId );
    return deviceId;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::DestroyTouchSurface( Int32 deviceId )
{GUCEF_TRACE;

    if ( !Erase( m_touchSurfaces, deviceId ) )
        return false;
    RemoveTouchSurface( deviceId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendTouchPoint( Int32 deviceId, const CTouchPoint& point )
{GUCEF_TRACE;

    if ( !Contains( m_touchSurfaces, deviceId ) )
        return false;
    InjectTouchPoint( deviceId, point, point.GetTimestampInMicroseconds() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendTouchFrameEnd( Int32 deviceId )
{GUCEF_TRACE;

    if ( !Contains( m_touchSurfaces, deviceId ) )
        return false;
    InjectTouchFrameEnd( deviceId, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::SendTouchFrame( Int32 deviceId, const CTouchFrame& frame )
{GUCEF_TRACE;

    if ( !Contains( m_touchSurfaces, deviceId ) )
        return false;
    for ( UInt32 i=0; i<frame.GetPointCount(); ++i )
        InjectTouchPoint( deviceId, frame.GetPoint( i ), frame.GetPoint( i ).GetTimestampInMicroseconds() );
    InjectTouchFrameEnd( deviceId, frame.GetTimestampInMicroseconds() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CVirtualInputDriver::SetHasDeviceHaptics( bool hasDeviceHaptics )
{GUCEF_TRACE;

    m_hasDeviceHaptics = hasDeviceHaptics;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< EDeviceHapticPattern >&
CVirtualInputDriver::GetPlayedDeviceHaptics( void ) const
{GUCEF_TRACE;

    return m_playedDeviceHaptics;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::PlayDeviceHaptic( const EDeviceHapticPattern pattern )
{GUCEF_TRACE;

    if ( !m_hasDeviceHaptics )
        return false;
    m_playedDeviceHaptics.push_back( pattern );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::NotifyDeviceChange( void )
{GUCEF_TRACE;

    ++m_deviceChangeNotificationCount;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CVirtualInputDriver::GetDeviceChangeNotificationCount( void ) const
{GUCEF_TRACE;

    return m_deviceChangeNotificationCount;
}

/*-------------------------------------------------------------------------*/

CInputManualClock&
CVirtualInputDriver::GetManualClock( void )
{GUCEF_TRACE;

    return m_manualClock;
}

/*-------------------------------------------------------------------------*/

void
CVirtualInputDriver::UseManualClock( bool useManualClock )
{GUCEF_TRACE;

    if ( useManualClock == m_usesManualClock )
        return;
    CInputController& controller = CInputGlobal::Instance()->GetInputController();
    controller.SetClock( useManualClock ? &m_manualClock : GUCEF_NULL );
    m_usesManualClock = useManualClock;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualInputDriver::OnUpdate( const UInt64 tickcount               ,
                               const Float64 updateDeltaInMilliSecs ,
                               CInputContext* context               )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CInputContext*
CVirtualInputDriver::CreateContext( const CORE::CValueList& params )
{GUCEF_TRACE;

    // no window: the devices send for the input context of the sender
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CVirtualInputDriver::DeleteContext( CInputContext* context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
