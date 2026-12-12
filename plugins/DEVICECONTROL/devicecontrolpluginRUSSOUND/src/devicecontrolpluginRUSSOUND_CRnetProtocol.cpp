/*
 *  devicecontrolpluginRUSSOUND: Device control backend for Russound CAM6.6 multi-zone controllers (RNET)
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

#include "devicecontrolpluginRUSSOUND_CRnetProtocol.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace RUSSOUND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt8 CRnetProtocol::StartByte;
const UInt8 CRnetProtocol::EndByte;
const UInt8 CRnetProtocol::InvertByte;
const UInt8 CRnetProtocol::MessageSetData;
const UInt8 CRnetProtocol::MessageRequestData;
const UInt8 CRnetProtocol::MessageHandshake;
const UInt8 CRnetProtocol::MessageEvent;
const UInt8 CRnetProtocol::KeypadController;
const UInt8 CRnetProtocol::KeypadExternal;
const UInt8 CRnetProtocol::MaxVolume;
const UInt8 CRnetProtocol::MaxTone;
const size_t CRnetProtocol::MaxFrameBytes;
const UInt8 CRnetZoneUpdate::PARAMETER_BASS;
const UInt8 CRnetZoneUpdate::PARAMETER_TREBLE;
const UInt8 CRnetZoneUpdate::PARAMETER_LOUDNESS;
const UInt8 CRnetZoneUpdate::PARAMETER_BALANCE;

namespace {

const UInt8 PathRoot = 0x02;                /**< root menu */
const UInt8 PathRunMode = 0x00;
const UInt8 DataZoneInfo = 0x07;
const UInt8 DataPower = 0x06;
const UInt8 DataSource = 0x02;
const UInt8 DataVolume = 0x01;
const UInt16 EventPower = 0x00DC;
const UInt16 EventVolume = 0x00DE;
const UInt16 EventSource = 0x00C1;
const UInt8 PriorityNormal = 1;

/*-------------------------------------------------------------------------*/

void
AppendEvent( TRnetBytes& body, UInt8 pathFirst, UInt8 pathSecond, UInt16 eventId, UInt16 timestamp, UInt16 data )
{GUCEF_TRACE;

    body.push_back( 2 );                    // target path
    body.push_back( pathFirst );
    body.push_back( pathSecond );
    body.push_back( 0 );                    // source path
    body.push_back( (UInt8) ( eventId & 0xFF ) );
    body.push_back( (UInt8) ( eventId >> 8 ) );
    body.push_back( (UInt8) ( timestamp & 0xFF ) );
    body.push_back( (UInt8) ( timestamp >> 8 ) );
    body.push_back( (UInt8) ( data & 0xFF ) );
    body.push_back( (UInt8) ( data >> 8 ) );
    body.push_back( PriorityNormal );
}

}

/*-------------------------------------------------------------------------*/

CRnetFrame::CRnetFrame( void )
    : targetController( 0 )
    , targetZone( 0 )
    , targetKeypad( CRnetProtocol::KeypadController )
    , sourceController( 0 )
    , sourceZone( 0 )
    , sourceKeypad( CRnetProtocol::KeypadExternal )
    , messageType( 0 )
    , body()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRnetZoneUpdate::CRnetZoneUpdate( void )
    : kind( KIND_NONE )
    , controller( 0 )
    , zone( 0 )
    , power( false )
    , source( 0 )
    , volume( 0 )
    , bass( 10 )
    , treble( 10 )
    , loudness( false )
    , balance( 10 )
    , parameterId( 0 )
    , parameterValue( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt8
CRnetProtocol::Checksum( const UInt8* data, size_t size )
{GUCEF_TRACE;

    UInt32 sum = (UInt32) size;
    for ( size_t i=0; i<size; ++i )
        sum += data[ i ];
    return (UInt8) ( sum & 0x7F );
}

/*-------------------------------------------------------------------------*/

CRnetFrame
CRnetProtocol::NewFrame( UInt8 controller, UInt8 messageType )
{GUCEF_TRACE;

    CRnetFrame frame;
    frame.targetController = controller;
    frame.messageType = messageType;
    return frame;
}

/*-------------------------------------------------------------------------*/

void
CRnetProtocol::BuildFrame( const CRnetFrame& frame, TRnetBytes& wire )
{GUCEF_TRACE;

    wire.clear();
    wire.push_back( StartByte );
    wire.push_back( frame.targetController );
    wire.push_back( frame.targetZone );
    wire.push_back( frame.targetKeypad );
    wire.push_back( frame.sourceController );
    wire.push_back( frame.sourceZone );
    wire.push_back( frame.sourceKeypad );
    wire.push_back( frame.messageType );
    for ( size_t i=0; i<frame.body.size(); ++i )
    {
        UInt8 value = frame.body[ i ];
        if ( value > 0x7F )
        {
            wire.push_back( InvertByte );
            wire.push_back( (UInt8) ~value );
        }
        else
            wire.push_back( value );
    }
    wire.push_back( Checksum( &wire[ 0 ], wire.size() ) );
    wire.push_back( EndByte );
}

/*-------------------------------------------------------------------------*/

void
CRnetProtocol::BuildSetPower( UInt8 controller, UInt8 zone, bool on, TRnetBytes& wire )
{GUCEF_TRACE;

    CRnetFrame frame = NewFrame( controller, MessageEvent );
    AppendEvent( frame.body, PathRoot, PathRunMode, EventPower, on ? 1 : 0, zone );
    BuildFrame( frame, wire );
}

/*-------------------------------------------------------------------------*/

void
CRnetProtocol::BuildSetVolume( UInt8 controller, UInt8 zone, UInt8 volume, TRnetBytes& wire )
{GUCEF_TRACE;

    if ( volume > MaxVolume )
        volume = MaxVolume;
    CRnetFrame frame = NewFrame( controller, MessageEvent );
    AppendEvent( frame.body, PathRoot, PathRunMode, EventVolume, volume, zone );
    BuildFrame( frame, wire );
}

/*-------------------------------------------------------------------------*/

void
CRnetProtocol::BuildSetSource( UInt8 controller, UInt8 zone, UInt8 source, TRnetBytes& wire )
{GUCEF_TRACE;

    CRnetFrame frame = NewFrame( controller, MessageEvent );
    frame.sourceZone = zone;
    AppendEvent( frame.body, 0x00, 0x00, EventSource, 0, source );
    BuildFrame( frame, wire );
}

/*-------------------------------------------------------------------------*/

void
CRnetProtocol::BuildRequestZoneInfo( UInt8 controller, UInt8 zone, TRnetBytes& wire )
{GUCEF_TRACE;

    CRnetFrame frame = NewFrame( controller, MessageRequestData );
    frame.body.push_back( 4 );              // target path
    frame.body.push_back( PathRoot );
    frame.body.push_back( PathRunMode );
    frame.body.push_back( zone );
    frame.body.push_back( DataZoneInfo );
    frame.body.push_back( 0 );              // source path
    frame.body.push_back( 0 );              // request data type
    BuildFrame( frame, wire );
}

/*-------------------------------------------------------------------------*/

bool
CRnetProtocol::InterpretZoneData( const CRnetFrame& frame, CRnetZoneUpdate& update )
{GUCEF_TRACE;

    update = CRnetZoneUpdate();
    if ( MessageSetData != frame.messageType )
        return false;

    // target path, source path, packet number, packet count, data length, data
    const TRnetBytes& body = frame.body;
    size_t at = 0;
    if ( body.size() < 1 )
        return false;
    size_t targetPathSize = body[ at++ ];
    at += targetPathSize;
    if ( at >= body.size() )
        return false;
    size_t sourcePathSize = body[ at++ ];
    if ( at + sourcePathSize + 6 > body.size() )
        return false;
    const UInt8* path = &body[ at ];
    at += sourcePathSize + 4;               // packet number and count
    size_t dataSize = (size_t) body[ at ] | ( (size_t) body[ at+1 ] << 8 );
    at += 2;
    if ( at + dataSize != body.size() || dataSize < 1 )
        return false;
    const UInt8* data = &body[ at ];

    if ( sourcePathSize < 4 || PathRoot != path[ 0 ] || PathRunMode != path[ 1 ] )
        return false;
    update.controller = frame.sourceController;
    update.zone = path[ 2 ];

    if ( 4 == sourcePathSize )
    {
        switch ( path[ 3 ] )
        {
            case DataZoneInfo:
            {
                if ( dataSize < 7 || data[ 0 ] > 1 || data[ 2 ] > CRnetProtocol::MaxVolume ||
                     data[ 3 ] > CRnetProtocol::MaxTone || data[ 4 ] > CRnetProtocol::MaxTone || data[ 6 ] > CRnetProtocol::MaxTone )
                    return false;
                update.kind = CRnetZoneUpdate::KIND_ZONE_INFO;
                update.power = 1 == data[ 0 ];
                update.source = data[ 1 ];
                update.volume = data[ 2 ];
                update.bass = data[ 3 ];
                update.treble = data[ 4 ];
                update.loudness = 1 == data[ 5 ];
                update.balance = data[ 6 ];
                return true;
            }
            case DataPower:
                if ( data[ 0 ] > 1 )
                    return false;
                update.kind = CRnetZoneUpdate::KIND_POWER;
                update.power = 1 == data[ 0 ];
                return true;
            case DataSource:
                update.kind = CRnetZoneUpdate::KIND_SOURCE;
                update.source = data[ 0 ];
                return true;
            case DataVolume:
                if ( data[ 0 ] > CRnetProtocol::MaxVolume )
                    return false;
                update.kind = CRnetZoneUpdate::KIND_VOLUME;
                update.volume = data[ 0 ];
                return true;
            default:
                return false;
        }
    }

    if ( 5 == sourcePathSize && 0x00 == path[ 3 ] )
    {
        update.parameterId = path[ 4 ];
        update.parameterValue = data[ 0 ];
        switch ( update.parameterId )
        {
            case CRnetZoneUpdate::PARAMETER_BASS:
            case CRnetZoneUpdate::PARAMETER_TREBLE:
            case CRnetZoneUpdate::PARAMETER_BALANCE:
                if ( data[ 0 ] > CRnetProtocol::MaxTone )
                    return false;
                break;
            case CRnetZoneUpdate::PARAMETER_LOUDNESS:
                if ( data[ 0 ] > 1 )
                    return false;
                break;
            default:
                return false;
        }
        update.kind = CRnetZoneUpdate::KIND_PARAMETER;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CRnetFrameParser::CRnetFrameParser( void )
    : m_raw()
    , m_inFrame( false )
    , m_malformed( 0 )
    , m_skipped( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CRnetFrameParser::Reset( void )
{GUCEF_TRACE;

    m_raw.clear();
    m_inFrame = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CRnetFrameParser::GetMalformedCount( void ) const
{GUCEF_TRACE;

    return m_malformed;
}

/*-------------------------------------------------------------------------*/

UInt32
CRnetFrameParser::GetSkippedByteCount( void ) const
{GUCEF_TRACE;

    return m_skipped;
}

/*-------------------------------------------------------------------------*/

void
CRnetFrameParser::Feed( const void* data, size_t size, std::vector< CRnetFrame >& frames )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    for ( size_t i=0; i<size; ++i )
    {
        UInt8 value = bytes[ i ];
        if ( CRnetProtocol::StartByte == value )
        {
            // a start byte inside a message: the rest of that message was lost
            if ( m_inFrame )
                ++m_malformed;
            m_raw.clear();
            m_raw.push_back( value );
            m_inFrame = true;
            continue;
        }
        if ( !m_inFrame )
        {
            ++m_skipped;
            continue;
        }
        if ( CRnetProtocol::EndByte == value )
        {
            m_inFrame = false;
            if ( !Finish( frames ) )
                ++m_malformed;
            m_raw.clear();
            continue;
        }
        m_raw.push_back( value );
        if ( m_raw.size() > CRnetProtocol::MaxFrameBytes )
        {
            ++m_malformed;
            m_inFrame = false;
            m_raw.clear();
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CRnetFrameParser::Finish( std::vector< CRnetFrame >& frames )
{GUCEF_TRACE;

    // start byte, six ids and the type, then the body and the checksum
    const size_t headerSize = 8;
    if ( m_raw.size() < headerSize + 1 )
        return false;
    const size_t checksumAt = m_raw.size() - 1;
    if ( CRnetProtocol::Checksum( &m_raw[ 0 ], checksumAt ) != m_raw[ checksumAt ] )
        return false;

    CRnetFrame frame;
    frame.targetController = m_raw[ 1 ];
    frame.targetZone = m_raw[ 2 ];
    frame.targetKeypad = m_raw[ 3 ];
    frame.sourceController = m_raw[ 4 ];
    frame.sourceZone = m_raw[ 5 ];
    frame.sourceKeypad = m_raw[ 6 ];
    frame.messageType = m_raw[ 7 ];
    for ( size_t i=headerSize; i<checksumAt; ++i )
    {
        UInt8 value = m_raw[ i ];
        if ( CRnetProtocol::InvertByte == value )
        {
            if ( i + 1 >= checksumAt )
                return false;
            value = (UInt8) ~m_raw[ ++i ];
        }
        frame.body.push_back( value );
    }
    frames.push_back( frame );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RUSSOUND */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
