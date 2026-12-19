/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#include <errno.h>
#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#include "inputdriverEVDEV_CEvdevDevice.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace EVDEV {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

EGamepadBus
BusOfLinuxBus( const UInt16 bus )
{GUCEF_TRACE;

    switch ( bus )
    {
        case BUS_USB : return GAMEPADBUS_USB;
        case BUS_BLUETOOTH : return GAMEPADBUS_BLUETOOTH;
        case BUS_VIRTUAL : return GAMEPADBUS_VIRTUAL;
        default : return GAMEPADBUS_UNKNOWN;
    }
}

/*-------------------------------------------------------------------------*/

void
CopyText( char* target, const UInt32 capacity, const CString& text )
{GUCEF_TRACE;

    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const UInt32 count = length < capacity - 1 ? length : capacity - 1;
    if ( count > 0 )
        memcpy( target, text.C_String(), count );
    target[ count ] = '\0';
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevDevice::CEvdevDevice( CIEvdevSystem& system                         ,
                            const CString& path                           ,
                            const Int32 fd                                ,
                            const bool isWritable                         ,
                            const Int32 deviceId                          ,
                            const CEvdevDeviceCapabilities& capabilities  ,
                            const bool hasMonotonicTime                   )
    : m_system( &system )
    , m_path( path )
    , m_fd( fd )
    , m_isWritable( isWritable )
    , m_deviceId( deviceId )
    , m_capabilities( capabilities )
    , m_index()
    , m_hasMonotonicTime( hasMonotonicTime )
    , m_layoutSource( GAMEPADLAYOUTSOURCE_RAW )
    , m_guid()
    , m_isDropping( false )
    , m_rumbleEffectId( -1 )
    , m_reporter()
{GUCEF_TRACE;

    m_index.Build( m_capabilities );
    m_guid = CGamepadMappingDatabase::BuildGuid( m_capabilities.GetBus(), m_capabilities.GetVendorId(), m_capabilities.GetProductId(),
                                                 m_capabilities.GetVersion(), m_capabilities.GetName() );
    memset( m_hatValues, 0, sizeof( m_hatValues ) );
    m_reporter.SetDevice( deviceId, m_index.GetButtonCount(), m_index.GetAxisCount(), m_index.GetHatCount() );
    LoadRawFromCapabilities();
}

/*-------------------------------------------------------------------------*/

CEvdevDevice::~CEvdevDevice()
{GUCEF_TRACE;

    if ( m_rumbleEffectId >= 0 )
        m_system->Ioctl( m_fd, EVIOCRMFF, reinterpret_cast< void* >( (size_t) m_rumbleEffectId ) );
    m_system->Close( m_fd );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::SetMapping( const CGamepadMapping& mapping, const EGamepadLayoutSource layoutSource )
{GUCEF_TRACE;

    m_layoutSource = layoutSource;
    // the descriptor tells what the mapping maps, so the mapping is set before the descriptor is filled
    TGamepadDescriptorC descriptor;
    memset( &descriptor, 0, sizeof( descriptor ) );
    m_reporter.SetMapping( mapping, descriptor );
    FillDescriptor( descriptor );
    m_reporter.SetMapping( mapping, descriptor );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDevice::IsGamepad( void ) const
{GUCEF_TRACE;

    return m_reporter.IsGamepad();
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevDevice::GetDeviceId( void ) const
{GUCEF_TRACE;

    return m_deviceId;
}

/*-------------------------------------------------------------------------*/

const CString&
CEvdevDevice::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

const CString&
CEvdevDevice::GetGuid( void ) const
{GUCEF_TRACE;

    return m_guid;
}

/*-------------------------------------------------------------------------*/

const CEvdevDeviceCapabilities&
CEvdevDevice::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::FillDescriptor( TGamepadDescriptorC& descriptor ) const
{GUCEF_TRACE;

    memset( &descriptor, 0, sizeof( descriptor ) );
    descriptor.structSize = sizeof( TGamepadDescriptorC );
    descriptor.bus = (UInt16) BusOfLinuxBus( m_capabilities.GetBus() );
    descriptor.vendorId = m_capabilities.GetVendorId();
    descriptor.productId = m_capabilities.GetProductId();
    descriptor.version = m_capabilities.GetVersion();
    descriptor.family = (UInt32) GetGamepadFamilyOfVendor( m_capabilities.GetVendorId() );
    descriptor.layoutSource = (UInt32) m_layoutSource;

    const CGamepadMapping& mapping = m_reporter.GetMapping();
    UInt32 capabilities = 0;
    if ( mapping.MapsAxis( GAMEPADAXIS_TRIGGER_LEFT ) || mapping.MapsAxis( GAMEPADAXIS_TRIGGER_RIGHT ) )
        capabilities |= GAMEPADCAPABILITY_ANALOG_TRIGGERS;
    if ( m_capabilities.HasRumble() && m_isWritable )
        capabilities |= GAMEPADCAPABILITY_RUMBLE;
    descriptor.capabilities = capabilities;

    UInt32 paddles = 0;
    for ( UInt32 b=GAMEPADBUTTON_PADDLE1; b<=GAMEPADBUTTON_PADDLE4; ++b )
        if ( mapping.MapsButton( (EGamepadButton) b ) )
            ++paddles;
    descriptor.paddleCount = paddles;

    CopyText( descriptor.displayName, sizeof( descriptor.displayName ), m_capabilities.GetName() );
    CopyText( descriptor.mappingGuid, sizeof( descriptor.mappingGuid ), m_guid );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::LoadRawFromCapabilities( void )
{GUCEF_TRACE;

    for ( UInt32 code=0; code<KEY_CNT; ++code )
    {
        const Int32 index = m_index.GetButtonIndex( code );
        if ( index >= 0 )
            m_reporter.SetButton( (UInt32) index, m_capabilities.IsKeyDown( code ) );
    }
    for ( UInt32 code=0; code<ABS_CNT; ++code )
        if ( m_capabilities.HasAbs( code ) )
            SetRawAbs( code, m_capabilities.GetAbsValue( code ) );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::SetRawAbs( const UInt32 code, const Int32 value )
{GUCEF_TRACE;

    const Int32 hat = m_index.GetHatIndex( code );
    if ( hat >= 0 )
    {
        // a hat axis is -1, 0 or 1 (up and left are negative)
        const UInt32 component = ( code - ABS_HAT0X ) % 2;
        m_hatValues[ hat ][ component ] = value < 0 ? -1 : ( value > 0 ? 1 : 0 );
        m_reporter.SetHat( (UInt32) hat, CRawJoystickReporter::HatMaskFromXY( m_hatValues[ hat ][ 0 ], m_hatValues[ hat ][ 1 ] ) );
        return;
    }
    const Int32 axis = m_index.GetAxisIndex( code );
    if ( axis >= 0 )
        m_reporter.SetAxis( (UInt32) axis, m_capabilities.NormaliseAbs( code, value ) );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::Attach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    m_reporter.Attach( callbacks );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDevice::Detach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    // the input controller releases what a gamepad holds when it goes
    m_reporter.Detach( callbacks );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDevice::ReadEvents( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    struct input_event events[ 64 ];
    while ( true )
    {
        const Int32 result = m_system->Read( m_fd, events, sizeof( events ) );
        if ( -EAGAIN == result || -EWOULDBLOCK == result || 0 == result )
            return true;
        if ( -EINTR == result )
            continue;
        if ( result < 0 )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: " << m_path << " is gone: " << m_system->DescribeError( result ) );
            return false;
        }

        const UInt32 count = (UInt32) result / sizeof( struct input_event );
        for ( UInt32 i=0; i<count; ++i )
        {
            const struct input_event& event = events[ i ];
            if ( EV_SYN == event.type )
            {
                if ( SYN_DROPPED == event.code )
                {
                    // the kernel lost events: everything up to the next report is incomplete
                    m_isDropping = true;
                    continue;
                }
                if ( SYN_REPORT != event.code )
                    continue;
                if ( m_isDropping )
                {
                    m_isDropping = false;
                    m_capabilities.QueryState( *m_system, m_fd );
                    LoadRawFromCapabilities();
                }
                const UInt64 time = m_hasMonotonicTime ? (UInt64) event.input_event_sec * 1000000 + (UInt64) event.input_event_usec : 0;
                m_reporter.Report( callbacks, time );
                continue;
            }
            if ( m_isDropping )
                continue;
            if ( EV_KEY == event.type )
            {
                const Int32 index = m_index.GetButtonIndex( event.code );
                if ( index >= 0 )
                    m_reporter.SetButton( (UInt32) index, 0 != event.value );
            }
            else
            if ( EV_ABS == event.type )
                SetRawAbs( event.code, event.value );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDevice::SetRumble( const Float32 lowFrequency, const Float32 highFrequency, const UInt32 durationInMilliseconds )
{GUCEF_TRACE;

    if ( !m_isWritable || !m_capabilities.HasRumble() )
        return false;

    const bool stop = ( lowFrequency <= 0.0f && highFrequency <= 0.0f ) || 0 == durationInMilliseconds;
    if ( stop )
    {
        if ( m_rumbleEffectId < 0 )
            return true;
        struct input_event play;
        memset( &play, 0, sizeof( play ) );
        play.type = EV_FF;
        play.code = (UInt16) m_rumbleEffectId;
        play.value = 0;
        return m_system->Write( m_fd, &play, sizeof( play ) ) == (Int32) sizeof( play );
    }

    struct ff_effect effect;
    memset( &effect, 0, sizeof( effect ) );
    effect.type = FF_RUMBLE;
    effect.id = (Int16) m_rumbleEffectId;
    const Float32 low = lowFrequency > 1.0f ? 1.0f : lowFrequency;
    const Float32 high = highFrequency > 1.0f ? 1.0f : highFrequency;
    effect.u.rumble.strong_magnitude = (UInt16) ( ( low > 0.0f ? low : 0.0f ) * 65535.0f );
    effect.u.rumble.weak_magnitude = (UInt16) ( ( high > 0.0f ? high : 0.0f ) * 65535.0f );
    effect.replay.length = (UInt16) ( durationInMilliseconds > 0xFFFF ? 0xFFFF : durationInMilliseconds );
    effect.replay.delay = 0;

    const Int32 result = m_system->Ioctl( m_fd, EVIOCSFF, &effect );
    if ( result < 0 )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverEVDEV: the rumble effect of " << m_path << " cannot be uploaded: " << m_system->DescribeError( result ) );
        return false;
    }
    m_rumbleEffectId = effect.id;

    struct input_event play;
    memset( &play, 0, sizeof( play ) );
    play.type = EV_FF;
    play.code = (UInt16) m_rumbleEffectId;
    play.value = 1;
    return m_system->Write( m_fd, &play, sizeof( play ) ) == (Int32) sizeof( play );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
