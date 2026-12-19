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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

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

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#include "inputdriverDIRECTINPUT8_CDI8JoystickConverter.h"
#define GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H ? */

#include "inputdriverDIRECTINPUT8_CDI8GamepadManager.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDI8GamepadManager::CDI8GamepadManager( void )
    : m_directInput( GUCEF_NULL )
    , m_xinputLibrary()
    , m_xinputGamepads()
    , m_xinputEnabled( true )
    , m_joysticksEnabled( true )
    , m_rescanInterval( DefaultRescanIntervalInMilliseconds )
    , m_nextRescanCheck( 0 )
    , m_isRescanRequested( false )
    , m_rawDeviceCount( 0 )
    , m_nextJoystickId( FirstJoystickDeviceId )
    , m_database( GUCEF_NULL )
    , m_joysticks()
    , m_enumerated()
    , m_contexts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDI8GamepadManager::~CDI8GamepadManager()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::SetXInputEnabled( bool xinputEnabled )
{GUCEF_TRACE;

    m_xinputEnabled = xinputEnabled;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::SetJoysticksEnabled( bool joysticksEnabled )
{GUCEF_TRACE;

    m_joysticksEnabled = joysticksEnabled;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::SetRescanInterval( UInt32 milliseconds )
{GUCEF_TRACE;

    m_rescanInterval = milliseconds;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::SetMappingDatabase( const CGamepadMappingDatabase* database )
{GUCEF_TRACE;

    m_database = database;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::Start( IDirectInput8A* directInput )
{GUCEF_TRACE;

    m_directInput = directInput;
    if ( m_xinputEnabled && m_xinputLibrary.Load() )
    {
        m_xinputGamepads.SetFunctions( m_xinputLibrary.GetFunctions() );
        // a read of an empty slot is slow: without a rescan interval the slots keep their own
        if ( m_rescanInterval > 0 )
            m_xinputGamepads.SetEmptySlotInterval( m_rescanInterval );
    }
    m_isRescanRequested = true;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::Stop( void )
{GUCEF_TRACE;

    const TInputCallbacks* reporting = GetReportingContext();
    if ( GUCEF_NULL != reporting )
        m_xinputGamepads.DetachAll( *reporting );
    m_xinputGamepads.StopAllRumble();
    while ( !m_joysticks.empty() )
        RemoveJoystick( (UInt32) m_joysticks.size() - 1 );

    TXInputFunctions none;
    memset( &none, 0, sizeof( none ) );
    m_xinputGamepads.SetFunctions( none );
    m_xinputLibrary.Unload();
    m_directInput = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::NotifyDeviceChange( void )
{GUCEF_TRACE;

    m_isRescanRequested = true;
}

/*-------------------------------------------------------------------------*/

const TInputCallbacks*
CDI8GamepadManager::GetReportingContext( void ) const
{GUCEF_TRACE;

    return m_contexts.empty() ? GUCEF_NULL : m_contexts.front();
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::AddContext( const TInputCallbacks* callbacks )
{GUCEF_TRACE;

    if ( GUCEF_NULL == callbacks )
        return;
    m_contexts.push_back( callbacks );
    if ( callbacks != GetReportingContext() )
        return;

    m_xinputGamepads.AttachAll( *callbacks );
    for ( UInt32 i=0; i<m_joysticks.size(); ++i )
        m_joysticks[ i ]->Attach( *callbacks );
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::RemoveContext( const TInputCallbacks* callbacks )
{GUCEF_TRACE;

    const bool wasReporting = callbacks == GetReportingContext();
    for ( TContextVector::iterator i=m_contexts.begin(); i!=m_contexts.end(); ++i )
    {
        if ( (*i) == callbacks )
        {
            m_contexts.erase( i );
            break;
        }
    }
    if ( !wasReporting || GUCEF_NULL == callbacks )
        return;

    // the devices move to the next context
    m_xinputGamepads.DetachAll( *callbacks );
    for ( UInt32 i=0; i<m_joysticks.size(); ++i )
        m_joysticks[ i ]->Detach( *callbacks );

    const TInputCallbacks* next = GetReportingContext();
    if ( GUCEF_NULL != next )
    {
        m_xinputGamepads.AttachAll( *next );
        for ( UInt32 i=0; i<m_joysticks.size(); ++i )
            m_joysticks[ i ]->Attach( *next );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDI8GamepadManager::GetNowInMicroseconds( void ) const
{GUCEF_TRACE;

    return CInputGlobal::Instance()->GetInputController().GetClock().GetTimeInMicroseconds();
}

/*-------------------------------------------------------------------------*/

UInt64
CDI8GamepadManager::GetNowInMilliseconds( void ) const
{GUCEF_TRACE;

    return GetNowInMicroseconds() / 1000;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::Update( const TInputCallbacks* callbacks )
{GUCEF_TRACE;

    if ( GUCEF_NULL == callbacks || callbacks != GetReportingContext() )
        return;

    const UInt64 nowInMicroseconds = GetNowInMicroseconds();
    const UInt64 nowInMilliseconds = nowInMicroseconds / 1000;

    m_xinputGamepads.Update( callbacks, nowInMilliseconds, nowInMicroseconds );

    for ( UInt32 i=(UInt32) m_joysticks.size(); i>0; --i )
    {
        CDI8Joystick* joystick = m_joysticks[ i-1 ];
        if ( joystick->Poll() )
            joystick->Report( *callbacks, nowInMicroseconds );
        else
            RemoveJoystick( i-1 );
    }

    if ( IsRescanDue( nowInMilliseconds ) )
        Rescan();
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::IsRescanDue( UInt64 nowInMilliseconds )
{GUCEF_TRACE;

    if ( m_isRescanRequested )
        return true;
    if ( 0 == m_rescanInterval || nowInMilliseconds < m_nextRescanCheck )
        return false;
    m_nextRescanCheck = nowInMilliseconds + m_rescanInterval;

    // the count of the raw input devices of the system changes with every device that comes or goes
    UINT count = 0;
    if ( 0 != ::GetRawInputDeviceList( GUCEF_NULL, &count, sizeof( RAWINPUTDEVICELIST ) ) )
        return false;
    if ( (UInt32) count == m_rawDeviceCount )
        return false;
    m_rawDeviceCount = (UInt32) count;
    return true;
}

/*-------------------------------------------------------------------------*/

BOOL CALLBACK
CDI8GamepadManager::OnEnumDevice( LPCDIDEVICEINSTANCEA instance, LPVOID userData )
{GUCEF_TRACE;

    CDI8GamepadManager* manager = static_cast< CDI8GamepadManager* >( userData );
    manager->m_enumerated.push_back( *instance );
    return DIENUM_CONTINUE;
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::WasEnumerated( const GUID& instanceGuid ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_enumerated.size(); ++i )
        if ( IsEqualGUID( m_enumerated[ i ].guidInstance, instanceGuid ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::IsOpen( const GUID& instanceGuid ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_joysticks.size(); ++i )
        if ( IsEqualGUID( m_joysticks[ i ]->GetInstanceGuid(), instanceGuid ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::IsReadByXInput( const DIDEVICEINSTANCEA& instance ) const
{GUCEF_TRACE;

    if ( !m_xinputGamepads.HasFunctions() )
        return false;

    IDirectInputDevice8A* device = GUCEF_NULL;
    if ( FAILED( m_directInput->CreateDevice( instance.guidInstance, &device, GUCEF_NULL ) ) )
        return false;

    DIPROPGUIDANDPATH guidAndPath;
    memset( &guidAndPath, 0, sizeof( guidAndPath ) );
    guidAndPath.diph.dwSize = sizeof( DIPROPGUIDANDPATH );
    guidAndPath.diph.dwHeaderSize = sizeof( DIPROPHEADER );
    guidAndPath.diph.dwObj = 0;
    guidAndPath.diph.dwHow = DIPH_DEVICE;
    const HRESULT result = device->GetProperty( DIPROP_GUIDANDPATH, &guidAndPath.diph );
    device->Release();
    if ( FAILED( result ) )
        return false;

    // the device path is plain ASCII: the characters are taken as they are
    char path[ MAX_PATH ];
    UInt32 n = 0;
    for ( ; n<MAX_PATH-1 && 0 != guidAndPath.wszPath[ n ]; ++n )
        path[ n ] = guidAndPath.wszPath[ n ] < 128 ? (char) guidAndPath.wszPath[ n ] : '?';
    path[ n ] = '\0';
    return CDI8JoystickConverter::IsXInputDevicePath( path );
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::RemoveJoystick( UInt32 index )
{GUCEF_TRACE;

    CDI8Joystick* joystick = m_joysticks[ index ];
    const TInputCallbacks* reporting = GetReportingContext();
    if ( GUCEF_NULL != reporting )
        joystick->Detach( *reporting );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: Joystick \"" << joystick->GetName() << "\" (device " << joystick->GetDeviceId() << ") is gone" );
    m_joysticks.erase( m_joysticks.begin() + index );
    delete joystick;
}

/*-------------------------------------------------------------------------*/

void
CDI8GamepadManager::Rescan( void )
{GUCEF_TRACE;

    m_isRescanRequested = false;
    if ( !m_joysticksEnabled || GUCEF_NULL == m_directInput )
        return;

    m_enumerated.clear();
    const HRESULT result = m_directInput->EnumDevices( DI8DEVCLASS_GAMECTRL, OnEnumDevice, this, DIEDFL_ATTACHEDONLY );
    if ( FAILED( result ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The game controllers cannot be listed: error " << (UInt32) result );
        return;
    }

    for ( UInt32 i=(UInt32) m_joysticks.size(); i>0; --i )
        if ( !WasEnumerated( m_joysticks[ i-1 ]->GetInstanceGuid() ) )
            RemoveJoystick( i-1 );

    const TInputCallbacks* reporting = GetReportingContext();
    for ( UInt32 i=0; i<m_enumerated.size(); ++i )
    {
        const DIDEVICEINSTANCEA& instance = m_enumerated[ i ];
        if ( IsOpen( instance.guidInstance ) || IsReadByXInput( instance ) )
            continue;

        CDI8Joystick* joystick = new CDI8Joystick( m_nextJoystickId );
        if ( !joystick->Open( m_directInput, instance, m_database ) )
        {
            delete joystick;
            continue;
        }
        ++m_nextJoystickId;
        m_joysticks.push_back( joystick );
        if ( GUCEF_NULL != reporting )
            joystick->Attach( *reporting );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::SetRumble( Int32 deviceId, Float32 lowFrequency, Float32 highFrequency, UInt32 durationInMilliseconds )
{GUCEF_TRACE;

    // DirectInput force feedback is not used: the motors of XInput pads only
    return m_xinputGamepads.SetRumble( deviceId, lowFrequency, highFrequency, durationInMilliseconds, GetNowInMilliseconds() );
}

/*-------------------------------------------------------------------------*/

UInt32
CDI8GamepadManager::GetJoystickCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_joysticks.size();
}

/*-------------------------------------------------------------------------*/

bool
CDI8GamepadManager::IsXInputLoaded( void ) const
{GUCEF_TRACE;

    return m_xinputLibrary.IsLoaded();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
