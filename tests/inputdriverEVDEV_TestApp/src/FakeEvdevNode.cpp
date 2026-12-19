/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#include "FakeEvdevNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFakeEvdevNode::CFakeEvdevNode( const CORE::CString& name, const CORE::CString& deviceName, UInt16 bus, UInt16 vendorId, UInt16 productId, UInt16 version )
    : m_name( name )
    , m_deviceName( deviceName )
    , m_bus( bus )
    , m_vendorId( vendorId )
    , m_productId( productId )
    , m_version( version )
    , m_hasKeys( false )
    , m_hasAbs( false )
    , m_hasRumble( false )
    , m_openError( 0 )
    , m_writeDenied( false )
    , m_clockIdSupported( true )
    , m_gone( false )
    , m_queue()
    , m_readPosition( 0 )
    , m_uploadCount( 0 )
    , m_removeCount( 0 )
    , m_nextEffectId( 0 )
    , m_lastEffectId( -1 )
    , m_lastStrong( 0 )
    , m_lastWeak( 0 )
    , m_lastLength( 0 )
    , m_playCount( 0 )
    , m_lastPlayValue( -1 )
    , m_clockId( -1 )
{GUCEF_TRACE;

    memset( m_keyBits, 0, sizeof( m_keyBits ) );
    memset( m_keyState, 0, sizeof( m_keyState ) );
    memset( m_absBits, 0, sizeof( m_absBits ) );
    memset( m_absInfo, 0, sizeof( m_absInfo ) );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFakeEvdevNode::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetBit( UInt8* bits, UInt32 bit, bool value )
{GUCEF_TRACE;

    if ( value )
        bits[ bit / 8 ] |= (UInt8) ( 1 << ( bit % 8 ) );
    else
        bits[ bit / 8 ] &= (UInt8) ~( 1 << ( bit % 8 ) );
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::CopyBits( const UInt8* bits, UInt32 bitsSize, void* argument, UInt32 size )
{GUCEF_TRACE;

    const UInt32 count = size < bitsSize ? size : bitsSize;
    memset( argument, 0, size );
    memcpy( argument, bits, count );
    return (Int32) count;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::AddKey( UInt32 code )
{GUCEF_TRACE;

    SetBit( m_keyBits, code, true );
    m_hasKeys = true;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::AddAbs( UInt32 code, Int32 minimum, Int32 maximum, Int32 value )
{GUCEF_TRACE;

    SetBit( m_absBits, code, true );
    m_absInfo[ code ].minimum = minimum;
    m_absInfo[ code ].maximum = maximum;
    m_absInfo[ code ].value = value;
    m_hasAbs = true;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetRumble( bool hasRumble )
{GUCEF_TRACE;

    m_hasRumble = hasRumble;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetKeyDown( UInt32 code, bool down )
{GUCEF_TRACE;

    SetBit( m_keyState, code, down );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetAbsValue( UInt32 code, Int32 value )
{GUCEF_TRACE;

    m_absInfo[ code ].value = value;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetOpenError( Int32 errorNumber )
{GUCEF_TRACE;

    m_openError = errorNumber;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::GetOpenError( void ) const
{GUCEF_TRACE;

    return m_openError;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetWriteDenied( bool writeDenied )
{GUCEF_TRACE;

    m_writeDenied = writeDenied;
}

/*-------------------------------------------------------------------------*/

bool
CFakeEvdevNode::IsWriteDenied( void ) const
{GUCEF_TRACE;

    return m_writeDenied;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetClockIdSupported( bool supported )
{GUCEF_TRACE;

    m_clockIdSupported = supported;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::SetGone( bool gone )
{GUCEF_TRACE;

    m_gone = gone;
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::QueueEvent( UInt16 type, UInt16 code, Int32 value, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    struct input_event event;
    memset( &event, 0, sizeof( event ) );
    event.input_event_sec = (time_t) ( timeInMicroseconds / 1000000 );
    event.input_event_usec = (suseconds_t) ( timeInMicroseconds % 1000000 );
    event.type = type;
    event.code = code;
    event.value = value;
    m_queue.push_back( event );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::QueueKey( UInt32 code, bool down, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    QueueEvent( EV_KEY, (UInt16) code, down ? 1 : 0, timeInMicroseconds );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::QueueAbs( UInt32 code, Int32 value, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    QueueEvent( EV_ABS, (UInt16) code, value, timeInMicroseconds );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::QueueReport( UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    QueueEvent( EV_SYN, SYN_REPORT, 0, timeInMicroseconds );
}

/*-------------------------------------------------------------------------*/

void
CFakeEvdevNode::QueueDropped( UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    QueueEvent( EV_SYN, SYN_DROPPED, 0, timeInMicroseconds );
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::Read( void* buffer, UInt32 size )
{GUCEF_TRACE;

    if ( m_gone )
        return -ENODEV;
    if ( m_readPosition >= (UInt32) m_queue.size() )
    {
        m_queue.clear();
        m_readPosition = 0;
        return -EAGAIN;
    }
    const UInt32 capacity = size / sizeof( struct input_event );
    const UInt32 available = (UInt32) m_queue.size() - m_readPosition;
    const UInt32 count = capacity < available ? capacity : available;
    memcpy( buffer, &m_queue[ m_readPosition ], count * sizeof( struct input_event ) );
    m_readPosition += count;
    return (Int32) ( count * sizeof( struct input_event ) );
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::Write( const void* buffer, UInt32 size )
{GUCEF_TRACE;

    if ( m_gone )
        return -ENODEV;
    if ( size != sizeof( struct input_event ) )
        return -EINVAL;
    const struct input_event* event = static_cast< const struct input_event* >( buffer );
    if ( EV_FF == event->type && (Int32) event->code == m_lastEffectId )
    {
        ++m_playCount;
        m_lastPlayValue = event->value;
    }
    return (Int32) size;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::Ioctl( UInt64 request, void* argument )
{GUCEF_TRACE;

    if ( 'E' != _IOC_TYPE( request ) )
        return -ENOTTY;
    const UInt32 number = _IOC_NR( request );
    const UInt32 size = _IOC_SIZE( request );

    if ( number == _IOC_NR( EVIOCGID ) )
    {
        struct input_id* id = static_cast< struct input_id* >( argument );
        id->bustype = m_bus;
        id->vendor = m_vendorId;
        id->product = m_productId;
        id->version = m_version;
        return 0;
    }
    if ( number == _IOC_NR( EVIOCGNAME( 0 ) ) )
    {
        const UInt32 length = m_deviceName.ByteSize() > 0 ? m_deviceName.ByteSize() - 1 : 0;
        const UInt32 count = length < size ? length : size;
        memset( argument, 0, size );
        memcpy( argument, m_deviceName.C_String(), count );
        return (Int32) count;
    }
    if ( number == _IOC_NR( EVIOCGKEY( 0 ) ) )
        return CopyBits( m_keyState, sizeof( m_keyState ), argument, size );
    if ( number >= _IOC_NR( EVIOCGBIT( 0, 0 ) ) && number < _IOC_NR( EVIOCGBIT( EV_MAX + 1, 0 ) ) )
    {
        const UInt32 type = number - _IOC_NR( EVIOCGBIT( 0, 0 ) );
        if ( 0 == type )
        {
            UInt8 eventBits[ EV_CNT / 8 + 1 ];
            memset( eventBits, 0, sizeof( eventBits ) );
            SetBit( eventBits, EV_SYN, true );
            SetBit( eventBits, EV_KEY, m_hasKeys );
            SetBit( eventBits, EV_ABS, m_hasAbs );
            SetBit( eventBits, EV_FF, m_hasRumble );
            return CopyBits( eventBits, sizeof( eventBits ), argument, size );
        }
        if ( EV_KEY == type )
            return CopyBits( m_keyBits, sizeof( m_keyBits ), argument, size );
        if ( EV_ABS == type )
            return CopyBits( m_absBits, sizeof( m_absBits ), argument, size );
        if ( EV_FF == type )
        {
            UInt8 ffBits[ FF_CNT / 8 + 1 ];
            memset( ffBits, 0, sizeof( ffBits ) );
            SetBit( ffBits, FF_RUMBLE, m_hasRumble );
            return CopyBits( ffBits, sizeof( ffBits ), argument, size );
        }
        memset( argument, 0, size );
        return 0;
    }
    if ( _IOC_READ == _IOC_DIR( request ) && number >= _IOC_NR( EVIOCGABS( 0 ) ) && number < _IOC_NR( EVIOCGABS( 0 ) ) + ABS_CNT )
    {
        const UInt32 code = number - _IOC_NR( EVIOCGABS( 0 ) );
        memcpy( argument, &m_absInfo[ code ], sizeof( struct input_absinfo ) );
        return 0;
    }
    if ( request == (UInt64) EVIOCSFF )
    {
        if ( !m_hasRumble )
            return -EINVAL;
        struct ff_effect* effect = static_cast< struct ff_effect* >( argument );
        if ( FF_RUMBLE != effect->type )
            return -EINVAL;
        if ( effect->id < 0 )
        {
            effect->id = (Int16) m_nextEffectId;
            ++m_nextEffectId;
        }
        m_lastEffectId = effect->id;
        m_lastStrong = effect->u.rumble.strong_magnitude;
        m_lastWeak = effect->u.rumble.weak_magnitude;
        m_lastLength = effect->replay.length;
        ++m_uploadCount;
        return 0;
    }
    if ( request == (UInt64) EVIOCRMFF )
    {
        if ( (Int32) (size_t) argument != m_lastEffectId )
            return -EINVAL;
        ++m_removeCount;
        return 0;
    }
    if ( request == (UInt64) EVIOCSCLOCKID )
    {
        if ( !m_clockIdSupported )
            return -EINVAL;
        m_clockId = *static_cast< int* >( argument );
        return 0;
    }
    return -ENOTTY;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeEvdevNode::GetUploadCount( void ) const
{GUCEF_TRACE;

    return m_uploadCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeEvdevNode::GetRemoveCount( void ) const
{GUCEF_TRACE;

    return m_removeCount;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::GetLastEffectId( void ) const
{GUCEF_TRACE;

    return m_lastEffectId;
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeEvdevNode::GetLastStrongMagnitude( void ) const
{GUCEF_TRACE;

    return m_lastStrong;
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeEvdevNode::GetLastWeakMagnitude( void ) const
{GUCEF_TRACE;

    return m_lastWeak;
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeEvdevNode::GetLastLength( void ) const
{GUCEF_TRACE;

    return m_lastLength;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeEvdevNode::GetPlayCount( void ) const
{GUCEF_TRACE;

    return m_playCount;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::GetLastPlayValue( void ) const
{GUCEF_TRACE;

    return m_lastPlayValue;
}

/*-------------------------------------------------------------------------*/

Int32
CFakeEvdevNode::GetClockId( void ) const
{GUCEF_TRACE;

    return m_clockId;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
