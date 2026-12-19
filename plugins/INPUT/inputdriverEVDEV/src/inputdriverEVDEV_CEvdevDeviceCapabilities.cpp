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

#include <string.h>

#include "inputdriverEVDEV_CEvdevDeviceCapabilities.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevDeviceCapabilities::CEvdevDeviceCapabilities( void )
    : m_name()
    , m_bus( 0 )
    , m_vendorId( 0 )
    , m_productId( 0 )
    , m_version( 0 )
{GUCEF_TRACE;

    memset( m_eventBits, 0, sizeof( m_eventBits ) );
    memset( m_keyBits, 0, sizeof( m_keyBits ) );
    memset( m_keyState, 0, sizeof( m_keyState ) );
    memset( m_absBits, 0, sizeof( m_absBits ) );
    memset( m_ffBits, 0, sizeof( m_ffBits ) );
    memset( m_absMinimum, 0, sizeof( m_absMinimum ) );
    memset( m_absMaximum, 0, sizeof( m_absMaximum ) );
    memset( m_absValue, 0, sizeof( m_absValue ) );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::TestBit( const UInt8* bits, const UInt32 bit )
{GUCEF_TRACE;

    return 0 != ( bits[ bit / 8 ] & ( 1 << ( bit % 8 ) ) );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceCapabilities::SetBit( UInt8* bits, const UInt32 bit, const bool value )
{GUCEF_TRACE;

    if ( value )
        bits[ bit / 8 ] |= (UInt8) ( 1 << ( bit % 8 ) );
    else
        bits[ bit / 8 ] &= (UInt8) ~( 1 << ( bit % 8 ) );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::Query( CIEvdevSystem& system, const Int32 fd, CString& problem )
{GUCEF_TRACE;

    struct input_id id;
    memset( &id, 0, sizeof( id ) );
    Int32 result = system.Ioctl( fd, EVIOCGID, &id );
    if ( result < 0 )
    {
        problem = "EVIOCGID: " + system.DescribeError( result );
        return false;
    }
    m_bus = id.bustype;
    m_vendorId = id.vendor;
    m_productId = id.product;
    m_version = id.version;

    char name[ 256 ];
    memset( name, 0, sizeof( name ) );
    if ( system.Ioctl( fd, EVIOCGNAME( sizeof( name ) - 1 ), name ) >= 0 )
        m_name = name;
    else
        m_name.Clear();

    memset( m_eventBits, 0, sizeof( m_eventBits ) );
    memset( m_keyBits, 0, sizeof( m_keyBits ) );
    memset( m_absBits, 0, sizeof( m_absBits ) );
    memset( m_ffBits, 0, sizeof( m_ffBits ) );
    result = system.Ioctl( fd, EVIOCGBIT( 0, sizeof( m_eventBits ) ), m_eventBits );
    if ( result < 0 )
    {
        problem = "EVIOCGBIT: " + system.DescribeError( result );
        return false;
    }
    if ( HasEventType( EV_KEY ) )
        system.Ioctl( fd, EVIOCGBIT( EV_KEY, sizeof( m_keyBits ) ), m_keyBits );
    if ( HasEventType( EV_ABS ) )
        system.Ioctl( fd, EVIOCGBIT( EV_ABS, sizeof( m_absBits ) ), m_absBits );
    if ( HasEventType( EV_FF ) )
        system.Ioctl( fd, EVIOCGBIT( EV_FF, sizeof( m_ffBits ) ), m_ffBits );

    return QueryState( system, fd );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::QueryState( CIEvdevSystem& system, const Int32 fd )
{GUCEF_TRACE;

    memset( m_keyState, 0, sizeof( m_keyState ) );
    if ( HasEventType( EV_KEY ) )
        system.Ioctl( fd, EVIOCGKEY( sizeof( m_keyState ) ), m_keyState );

    for ( UInt32 code=0; code<ABS_CNT; ++code )
    {
        if ( !HasAbs( code ) )
            continue;
        struct input_absinfo info;
        memset( &info, 0, sizeof( info ) );
        if ( system.Ioctl( fd, EVIOCGABS( code ), &info ) < 0 )
            continue;
        m_absMinimum[ code ] = info.minimum;
        m_absMaximum[ code ] = info.maximum;
        m_absValue[ code ] = info.value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CEvdevDeviceCapabilities::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

UInt16
CEvdevDeviceCapabilities::GetBus( void ) const
{GUCEF_TRACE;

    return m_bus;
}

/*-------------------------------------------------------------------------*/

UInt16
CEvdevDeviceCapabilities::GetVendorId( void ) const
{GUCEF_TRACE;

    return m_vendorId;
}

/*-------------------------------------------------------------------------*/

UInt16
CEvdevDeviceCapabilities::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

UInt16
CEvdevDeviceCapabilities::GetVersion( void ) const
{GUCEF_TRACE;

    return m_version;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::HasEventType( const UInt32 type ) const
{GUCEF_TRACE;

    return type < EV_CNT && TestBit( m_eventBits, type );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::HasKey( const UInt32 code ) const
{GUCEF_TRACE;

    return code < KEY_CNT && TestBit( m_keyBits, code );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::HasAbs( const UInt32 code ) const
{GUCEF_TRACE;

    return code < ABS_CNT && TestBit( m_absBits, code );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::HasRumble( void ) const
{GUCEF_TRACE;

    return HasEventType( EV_FF ) && TestBit( m_ffBits, FF_RUMBLE );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::IsKeyDown( const UInt32 code ) const
{GUCEF_TRACE;

    return code < KEY_CNT && TestBit( m_keyState, code );
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevDeviceCapabilities::GetAbsMinimum( const UInt32 code ) const
{GUCEF_TRACE;

    return code < ABS_CNT ? m_absMinimum[ code ] : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevDeviceCapabilities::GetAbsMaximum( const UInt32 code ) const
{GUCEF_TRACE;

    return code < ABS_CNT ? m_absMaximum[ code ] : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CEvdevDeviceCapabilities::GetAbsValue( const UInt32 code ) const
{GUCEF_TRACE;

    return code < ABS_CNT ? m_absValue[ code ] : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CEvdevDeviceCapabilities::NormaliseAbs( const UInt32 code, const Int32 value ) const
{GUCEF_TRACE;

    if ( code >= ABS_CNT )
        return 0.0f;
    const Int32 minimum = m_absMinimum[ code ];
    const Int32 maximum = m_absMaximum[ code ];
    if ( maximum <= minimum )
        return 0.0f;
    Float32 normalised = 2.0f * (Float32) ( (Float64) value - minimum ) / (Float32) ( (Float64) maximum - minimum ) - 1.0f;
    if ( normalised < -1.0f )
        normalised = -1.0f;
    if ( normalised > 1.0f )
        normalised = 1.0f;
    return normalised;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::IsKernelGamepad( void ) const
{GUCEF_TRACE;

    return HasKey( BTN_GAMEPAD );
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceCapabilities::IsJoystick( void ) const
{GUCEF_TRACE;

    if ( IsKernelGamepad() )
        return true;
    bool hasJoystickButton = false;
    for ( UInt32 code=BTN_JOYSTICK; code<BTN_DIGI && !hasJoystickButton; ++code )
        hasJoystickButton = HasKey( code );
    if ( hasJoystickButton )
        return true;

    // a device with axes and buttons that is no touch pad, tablet or mouse
    if ( !HasAbs( ABS_X ) || !HasAbs( ABS_Y ) || HasKey( BTN_TOUCH ) || HasKey( BTN_TOOL_FINGER ) || HasKey( BTN_TOOL_PEN ) ||
         HasKey( BTN_LEFT ) )
        return false;
    for ( UInt32 code=BTN_TRIGGER_HAPPY; code<KEY_CNT; ++code )
        if ( HasKey( code ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceCapabilities::SetIdentity( const CString& name, const UInt16 bus, const UInt16 vendorId, const UInt16 productId, const UInt16 version )
{GUCEF_TRACE;

    m_name = name;
    m_bus = bus;
    m_vendorId = vendorId;
    m_productId = productId;
    m_version = version;
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceCapabilities::SetKey( const UInt32 code, const bool present )
{GUCEF_TRACE;

    if ( code >= KEY_CNT )
        return;
    SetBit( m_keyBits, code, present );
    if ( present )
        SetBit( m_eventBits, EV_KEY, true );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceCapabilities::SetAbs( const UInt32 code, const Int32 minimum, const Int32 maximum, const Int32 value )
{GUCEF_TRACE;

    if ( code >= ABS_CNT )
        return;
    SetBit( m_absBits, code, true );
    SetBit( m_eventBits, EV_ABS, true );
    m_absMinimum[ code ] = minimum;
    m_absMaximum[ code ] = maximum;
    m_absValue[ code ] = value;
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceCapabilities::SetRumble( const bool hasRumble )
{GUCEF_TRACE;

    SetBit( m_ffBits, FF_RUMBLE, hasRumble );
    if ( hasRumble )
        SetBit( m_eventBits, EV_FF, true );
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
