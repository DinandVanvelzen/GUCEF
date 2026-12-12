/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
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
#include <exception>
#include <stdlib.h>
#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H
#include "TestFakeRussound.h"
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H
#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H
#include "devicecontrolpluginRUSSOUND_CRnetProtocol.h"
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H
#include "devicecontrolpluginRUSSOUND_CRussoundBackend.h"
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#include "TestDeviceControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::DEVICECONTROL;
using namespace GUCEF::DEVICECONTROLPLUGIN::RUSSOUND;

namespace {

const char* RsController = "russound:c1";
const char* RsZone2 = "russound:c1z2";
const char* RsPlayer1 = "russound:c1z1:media_player";
const char* RsPlayer2 = "russound:c1z2:media_player";

/*-------------------------------------------------------------------------*/

/** Keeps the state changes the registry tells its listeners */
class CRsChangeRecorder : public CIDeviceEventListener
{
    public:

    virtual void OnStateChanged( const CDeviceStateChange& change ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        m_changes.push_back( change );
    }

    UInt32 CountChanges( const CORE::CString& capabilityId ) const
    {
        MT::CScopeMutex lock( m_lock );
        UInt32 count = 0;
        for ( size_t i=0; i<m_changes.size(); ++i )
            if ( m_changes[ i ].capabilityId == capabilityId )
                ++count;
        return count;
    }

    bool SawChangeBy( const CORE::CString& capabilityId, const CORE::CString& subject ) const
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_changes.size(); ++i )
            if ( m_changes[ i ].capabilityId == capabilityId && m_changes[ i ].cause.subject == subject )
                return true;
        return false;
    }

    private:

    mutable MT::CMutex m_lock;
    std::vector< CDeviceStateChange > m_changes;
};

/*-------------------------------------------------------------------------*/

/** What CRsDataFirstBackend saw, for the test thread */
MT::CMutex g_dataFirstLock;
bool g_dataFirstSawData = false;
bool g_dataFirstHeldConnect = false;

bool
RsDataFirstDone( void )
{
    MT::CScopeMutex lock( g_dataFirstLock );
    return g_dataFirstSawData && g_dataFirstHeldConnect;
}

/** The Russound backend, but the socket reports data before it reports the connection: the ConnectedEvent of the first
 *  connection is held back until data has arrived, and is passed on after that data */
class CRsDataFirstBackend : public CRussoundBackend
{
    public:

    CRsDataFirstBackend( void )
        : CRussoundBackend()
        , m_heldNotifier( GUCEF_NULL )
        , m_sawData( false )
    {
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_sawData && COMCORE::CTCPClientSocket::ConnectedEvent == eventId )
        {
            m_heldNotifier = notifier;
            return;
        }
        if ( !m_sawData && COMCORE::CTCPClientSocket::DataRecievedEvent == eventId )
        {
            m_sawData = true;
            CRussoundBackend::OnNotify( notifier, eventId, eventData );
            bool held = GUCEF_NULL != m_heldNotifier;
            if ( held )
                CRussoundBackend::OnNotify( m_heldNotifier, COMCORE::CTCPClientSocket::ConnectedEvent );
            m_heldNotifier = GUCEF_NULL;
            MT::CScopeMutex lock( g_dataFirstLock );
            g_dataFirstSawData = true;
            g_dataFirstHeldConnect = held;
            return;
        }
        CRussoundBackend::OnNotify( notifier, eventId, eventData );
    }

    private:

    CORE::CNotifier* m_heldNotifier;
    bool m_sawData;
};

typedef CORE::CTFactory< CIDeviceBackend, CRsDataFirstBackend, MT::CMutex > TRsDataFirstBackendFactory;

CICapabilityPtr
FindRsCapability( const CORE::CString& capabilityId )
{
    CIDevicePtr device;
    CICapabilityPtr capability;
    CDeviceControlGlobal::Instance()->GetDeviceRegistry().FindCapability( capabilityId, device, capability );
    return capability;
}

CMediaPlayerState
RsState( const char* capabilityId )
{
    CICapabilityPtr capability = FindRsCapability( capabilityId );
    const CIMediaPlayer* player = capability.IsNULL() ? GUCEF_NULL : dynamic_cast< const CIMediaPlayer* >( capability.GetPointerAlways() );
    return GUCEF_NULL != player ? player->GetMediaPlayerState() : CMediaPlayerState();
}

bool
RsAvailable( const char* capabilityId )
{
    CICapabilityPtr capability = FindRsCapability( capabilityId );
    return !capability.IsNULL() && capability->GetAvailability().IsAvailable();
}

EDeviceBackendStatus
RsBackendStatus( void )
{
    CIDeviceBackendPtr backend = CDeviceControlGlobal::Instance()->GetBackend( "russound" );
    return backend.IsNULL() ? DEVICE_BACKEND_STOPPED : backend->GetStatus();
}

CDeviceCommandHandlePtr
RsCommand( const char* capabilityId, const CORE::CString& command, const CORE::CDataNode& params, const CORE::CString& subject, UInt32 timeoutInMs = 5000 )
{
    CICapabilityPtr capability = FindRsCapability( capabilityId );
    if ( capability.IsNULL() )
    {
        CDeviceCommand missing;
        missing.capabilityId = capabilityId;
        missing.command = command;
        return CCapabilityCommandSupport::CreateFailed( missing, "no capability" );
    }
    return capability->Execute( command, params, CDeviceCaller( subject, true ), timeoutInMs );
}

CORE::CDataNode
RsParams( const char* name, const CORE::CVariant& value )
{
    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != name )
        params.SetAttribute( name, value );
    return params;
}

CDeviceBackendSettings
RsSettings( const CORE::CString& host, UInt32 port )
{
    CDeviceBackendSettings settings;
    settings.backendType = "russound";
    settings.name = "russound";
    settings.settingsVersion = 1;
    settings.settings.SetAttribute( "host", host );
    settings.settings.SetAttribute( "port", port );
    settings.settings.SetAttribute( "controllers", (UInt32) 1 );
    settings.settings.SetAttribute( "zonesPerController", (UInt32) 6 );
    settings.settings.SetAttribute( "zoneNames", "Kitchen, Living Room, Bedroom, Patio" );
    settings.settings.SetAttribute( "sourceNames", "Streamer, Tuner, TV, Aux, Phono, Cast" );
    settings.settings.SetAttribute( "reconnectMinMs", (UInt32) 100 );
    settings.settings.SetAttribute( "reconnectMaxMs", (UInt32) 300 );
    settings.settings.SetAttribute( "connectTimeoutMs", (UInt32) 1000 );
    settings.settings.SetAttribute( "pollIntervalMs", (UInt32) 300 );
    settings.settings.SetAttribute( "responseTimeoutMs", (UInt32) 800 );
    return settings;
}

CFakeRussound::TBytes
Bytes( const unsigned char* data, size_t size )
{
    return CFakeRussound::TBytes( data, data + size );
}

/** The bytes of a text of hexadecimal bytes, "F0 00 7F" */
TRnetBytes
Hex( const char* text )
{
    TRnetBytes bytes;
    const char* at = text;
    while ( '\0' != *at )
    {
        if ( ' ' == *at )
        {
            ++at;
            continue;
        }
        char* end = GUCEF_NULL;
        bytes.push_back( (UInt8) strtoul( at, &end, 16 ) );
        at = end;
    }
    return bytes;
}

bool
SameBytes( const TRnetBytes& left, const TRnetBytes& right )
{
    return left == right;
}

/** The frames of a byte vector as the parser cuts them */
std::vector< CRnetFrame >
Parse( const TRnetBytes& bytes )
{
    CRnetFrameParser parser;
    std::vector< CRnetFrame > frames;
    parser.Feed( &bytes[ 0 ], bytes.size(), frames );
    return frames;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRussoundBackendTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.Russound" );

    GUCEF_TESTFW_TESTCASE( "Russound: checksum and framing match the vectors of the RNET document" )
        try
        {
            // the worked example of the checksum: F0 00 67 7C F1 0F -> 0x59
            const TRnetBytes example = Hex( "F0 00 67 7C F1 0F" );
            ASSERT_TRUE( 0x59 == CRnetProtocol::Checksum( &example[ 0 ], example.size() ) );

            // the example messages of the document: keypad events of zone 1 (volume up), zone 2 (play), zone 3
            // (favorite 1), the source control event zone 1 menu, and the mute key of zone 2
            const TRnetBytes up = Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 7F 00 00 00 00 00 01 7B F7" );
            const TRnetBytes play = Hex( "F0 00 00 7F 00 01 70 05 02 02 00 00 73 00 00 00 00 00 01 70 F7" );
            const TRnetBytes favorite = Hex( "F0 00 00 7F 00 02 70 05 02 02 00 00 6F 00 00 00 00 00 01 6D F7" );
            const TRnetBytes menu = Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 F1 40 00 00 00 20 00 01 4E F7" );
            const TRnetBytes mute = Hex( "F0 00 00 7F 00 01 70 05 02 02 00 00 F1 40 00 00 00 0D 00 01 3C F7" );
            // a message of a controller seen in the field: a rendered display message, handshake of the document
            const TRnetBytes display = Hex( "F0 00 05 7D 00 00 7F 06 04 00 90 01 10 29 F7" );
            const TRnetBytes handshake = Hex( "F0 00 00 60 00 7D 00 02 06 5E F7" );
            const TRnetBytes* documented[] = { &up, &play, &favorite, &menu, &mute, &display, &handshake };
            for ( size_t i=0; i<sizeof( documented ) / sizeof( documented[ 0 ] ); ++i )
            {
                const TRnetBytes& message = *documented[ i ];
                ASSERT_TRUE( message[ message.size() - 2 ] == CRnetProtocol::Checksum( &message[ 0 ], message.size() - 2 ) );
                std::vector< CRnetFrame > frames = Parse( message );
                ASSERT_TRUE( 1 == frames.size() );
            }
            // the escape of the document: F1 followed by the inverse of the byte
            std::vector< CRnetFrame > frames = Parse( menu );
            ASSERT_TRUE( 1 == frames.size() && 5 == frames[ 0 ].messageType );
            ASSERT_TRUE( 0xBF == frames[ 0 ].body[ 4 ] && 0x20 == frames[ 0 ].body[ 8 ] );
            frames = Parse( play );
            ASSERT_TRUE( 1 == frames.size() && 1 == frames[ 0 ].sourceZone && 0x70 == frames[ 0 ].sourceKeypad && 0x7F == frames[ 0 ].targetKeypad );
            frames = Parse( handshake );
            ASSERT_TRUE( 1 == frames.size() && 2 == frames[ 0 ].messageType && 1 == frames[ 0 ].body.size() && 0x06 == frames[ 0 ].body[ 0 ] );

            // messages built after the templates of the document
            TRnetBytes wire;
            CRnetProtocol::BuildSetPower( 0, 2, true, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 F1 23 00 01 00 02 00 01 14 F7" ) ) );
            CRnetProtocol::BuildSetPower( 1, 5, false, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 01 00 7F 00 00 70 05 02 02 00 00 F1 23 00 00 00 05 00 01 17 F7" ) ) );
            CRnetProtocol::BuildSetVolume( 0, 0, 25, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 F1 21 00 19 00 00 00 01 28 F7" ) ) );
            // the top of the scale is 0x32; more is cut to it
            CRnetProtocol::BuildSetVolume( 0, 3, 50, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 F1 21 00 32 00 03 00 01 44 F7" ) ) );
            TRnetBytes cut;
            CRnetProtocol::BuildSetVolume( 0, 3, 99, cut );
            ASSERT_TRUE( SameBytes( wire, cut ) );
            CRnetProtocol::BuildSetSource( 0, 1, 3, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 00 00 7F 00 01 70 05 02 00 00 00 F1 3E 00 00 00 03 00 01 2E F7" ) ) );
            CRnetProtocol::BuildRequestZoneInfo( 0, 2, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 00 00 7F 00 00 70 01 04 02 00 02 07 00 00 7E F7" ) ) );
            CRnetProtocol::BuildRequestZoneInfo( 2, 5, wire );
            ASSERT_TRUE( SameBytes( wire, Hex( "F0 02 00 7F 00 00 70 01 04 02 00 05 07 00 00 03 F7" ) ) );

            // what is built is read back by the parser, and a byte above 0x7F never goes out as it is
            CRnetProtocol::BuildSetVolume( 1, 4, 37, wire );
            frames = Parse( wire );
            ASSERT_TRUE( 1 == frames.size() && 1 == frames[ 0 ].targetController && 5 == frames[ 0 ].messageType );
            for ( size_t i=1; i+1<wire.size(); ++i )
                ASSERT_TRUE( wire[ i ] < 0x80 || CRnetProtocol::InvertByte == wire[ i ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: messages are cut from a stream; damaged input is dropped and counted, the next message is not lost" )
        try
        {
            const TRnetBytes good = Hex( "F0 00 00 7F 00 00 70 05 02 02 00 00 7F 00 00 00 00 00 01 7B F7" );

            // garbage before and between, and the message cut in two reads
            CRnetFrameParser parser;
            std::vector< CRnetFrame > frames;
            const TRnetBytes noise = Hex( "12 00 FF 34" );
            parser.Feed( &noise[ 0 ], noise.size(), frames );
            ASSERT_TRUE( frames.empty() && 4 == parser.GetSkippedByteCount() );
            parser.Feed( &good[ 0 ], 9, frames );
            ASSERT_TRUE( frames.empty() );
            parser.Feed( &good[ 9 ], good.size() - 9, frames );
            ASSERT_TRUE( 1 == frames.size() && 0 == parser.GetMalformedCount() );

            // two messages in one read
            frames.clear();
            TRnetBytes twice( good );
            twice.insert( twice.end(), good.begin(), good.end() );
            parser.Feed( &twice[ 0 ], twice.size(), frames );
            ASSERT_TRUE( 2 == frames.size() );

            // a wrong checksum
            frames.clear();
            TRnetBytes bad( good );
            bad[ bad.size() - 2 ] = 0x7A;
            parser.Feed( &bad[ 0 ], bad.size(), frames );
            ASSERT_TRUE( frames.empty() && 1 == parser.GetMalformedCount() );

            // a message cut short by the start of the next one
            TRnetBytes cutShort( good.begin(), good.begin() + 12 );
            cutShort.insert( cutShort.end(), good.begin(), good.end() );
            parser.Feed( &cutShort[ 0 ], cutShort.size(), frames );
            ASSERT_TRUE( 1 == frames.size() && 2 == parser.GetMalformedCount() );

            // an escape without its byte, an empty message, a message that is far too long
            frames.clear();
            const TRnetBytes badEscape = Hex( "F0 00 00 7F 00 00 70 05 F1" );
            TRnetBytes escaped( badEscape );
            escaped.push_back( CRnetProtocol::Checksum( &badEscape[ 0 ], badEscape.size() ) );
            escaped.push_back( CRnetProtocol::EndByte );
            parser.Feed( &escaped[ 0 ], escaped.size(), frames );
            const TRnetBytes empty = Hex( "F0 F7" );
            parser.Feed( &empty[ 0 ], empty.size(), frames );
            TRnetBytes endless( 1, CRnetProtocol::StartByte );
            endless.insert( endless.end(), 400, 0x11 );
            endless.push_back( CRnetProtocol::EndByte );
            parser.Feed( &endless[ 0 ], endless.size(), frames );
            ASSERT_TRUE( frames.empty() );
            ASSERT_TRUE( 5 <= parser.GetMalformedCount() );

            // and the stream goes on
            parser.Feed( &good[ 0 ], good.size(), frames );
            ASSERT_TRUE( 1 == frames.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: the status messages of a controller are interpreted, impossible values are refused" )
        try
        {
            // zone 2 of controller 1: on, source 3, volume 30, bass 12, treble 8, loudness on, balance center
            const TRnetBytes info = Hex( "F0 00 00 70 00 00 7F 00 00 04 02 00 01 07 00 00 01 00 0B 00 01 02 1E 0C 08 01 0A 01 00 00 00 59 F7" );
            std::vector< CRnetFrame > frames = Parse( info );
            ASSERT_TRUE( 1 == frames.size() );
            CRnetZoneUpdate update;
            ASSERT_TRUE( CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_ZONE_INFO == update.kind && 0 == update.controller && 1 == update.zone );
            ASSERT_TRUE( update.power && 2 == update.source && 30 == update.volume && 12 == update.bass && 8 == update.treble );
            ASSERT_TRUE( update.loudness && 10 == update.balance );

            // the controller number is the source controller of the message
            frames = Parse( Hex( "F0 00 00 70 01 00 7F 00 00 04 02 00 00 01 00 00 01 00 01 00 07 05 F7" ) );
            ASSERT_TRUE( 1 == frames.size() && CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_VOLUME == update.kind && 1 == update.controller && 0 == update.zone && 7 == update.volume );
            frames = Parse( Hex( "F0 00 00 70 00 00 7F 00 00 04 02 00 04 06 00 00 01 00 01 00 01 07 F7" ) );
            ASSERT_TRUE( 1 == frames.size() && CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_POWER == update.kind && 4 == update.zone && update.power );
            frames = Parse( Hex( "F0 00 00 70 00 00 7F 00 00 04 02 00 02 02 00 00 01 00 01 00 03 03 F7" ) );
            ASSERT_TRUE( 1 == frames.size() && CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_SOURCE == update.kind && 2 == update.zone && 3 == update.source );
            frames = Parse( Hex( "F0 00 00 70 00 00 7F 00 00 05 02 00 01 00 00 00 00 01 00 01 00 0F 0E F7" ) );
            ASSERT_TRUE( 1 == frames.size() && CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_PARAMETER == update.kind && CRnetZoneUpdate::PARAMETER_BASS == update.parameterId && 15 == update.parameterValue );

            // not a status: an event, a handshake
            frames = Parse( Hex( "F0 00 00 7F 00 01 70 05 02 02 00 00 73 00 00 00 00 00 01 70 F7" ) );
            ASSERT_TRUE( 1 == frames.size() && !CRnetProtocol::InterpretZoneData( frames[ 0 ], update ) );
            ASSERT_TRUE( CRnetZoneUpdate::KIND_NONE == update.kind );

            // volume 51 does not exist, nor do 21 steps of bass
            CRnetFrame tooLoud = frames[ 0 ];
            tooLoud.messageType = CRnetProtocol::MessageSetData;
            tooLoud.body = TRnetBytes( Hex( "00 04 02 00 00 01 00 00 01 00 01 00 33" ) );
            ASSERT_TRUE( !CRnetProtocol::InterpretZoneData( tooLoud, update ) );
            tooLoud.body = TRnetBytes( Hex( "00 05 02 00 00 00 00 00 00 01 00 01 00 15" ) );
            ASSERT_TRUE( !CRnetProtocol::InterpretZoneData( tooLoud, update ) );
            // a data length that is not what follows, a path that stops short
            tooLoud.body = TRnetBytes( Hex( "00 04 02 00 00 01 00 00 01 00 05 00 07" ) );
            ASSERT_TRUE( !CRnetProtocol::InterpretZoneData( tooLoud, update ) );
            tooLoud.body = TRnetBytes( Hex( "00 04 02 00" ) );
            ASSERT_TRUE( !CRnetProtocol::InterpretZoneData( tooLoud, update ) );
            tooLoud.body.clear();
            ASSERT_TRUE( !CRnetProtocol::InterpretZoneData( tooLoud, update ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
    CDeviceRegistry& registry = global->GetDeviceRegistry();
    CFakeRussound fake;
    CRsChangeRecorder recorder;
    registry.AddListener( &recorder );
    bool running = false;

    GUCEF_TESTFW_TESTCASE( "Russound: the plugin registers the backend type; settings that cannot work are refused" )
        try
        {
            if ( !global->GetBackendFactory().IsConstructible( "russound" ) )
                DcTestLoadPlugin( "devicecontrolpluginRUSSOUND" );
            ASSERT_TRUE( DcTestEnsurePlugins() );
            ASSERT_TRUE( global->GetBackendFactory().IsConstructible( "russound" ) );

            CORE::CString error;
            CDeviceBackendSettings settings = RsSettings( "", 4999 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "host" ) );
            settings = RsSettings( "bridge.example:99", 4999 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            settings = RsSettings( "192.0.2.10", 0 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "port" ) );
            settings = RsSettings( "192.0.2.10", 70000 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            settings = RsSettings( "192.0.2.10", 4999 );
            settings.settings.SetAttribute( "controllers", (UInt32) 9 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            settings = RsSettings( "192.0.2.10", 4999 );
            settings.settings.SetAttribute( "zonesPerController", (UInt32) 0 );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            settings = RsSettings( "192.0.2.10", 4999 );
            settings.settings.SetAttribute( "zoneNames", "a,b,c,d,e,f,g" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "zoneNames" ) );
            settings = RsSettings( "192.0.2.10", 4999 );
            settings.settings.SetAttribute( "sourceNames", "Tuner, TV, Tuner" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "twice" ) );
            ASSERT_TRUE( global->GetBackend( "russound" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: the zones that answer become devices of their controller, with their state; zones that do not answer do not show" )
        try
        {
            ASSERT_TRUE( fake.Start() );
            fake.SetZonesAnswering( 4 );
            fake.SetZone( 0, 1, true, 1, 30 );
            fake.SetZone( 0, 3, false, 5, 0 );
            CORE::CString error;
            running = global->AddBackend( RsSettings( "127.0.0.1", fake.GetPort() ), error );
            ASSERT_TRUE( running );
            DC_WAIT_UNTIL( RsAvailable( RsPlayer2 ), 5000 );
            ASSERT_TRUE( RsAvailable( RsPlayer2 ) );
            if ( !RsAvailable( RsPlayer2 ) )
                throw std::exception();
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == RsBackendStatus() && RsAvailable( "russound:c1z4:media_player" ), 5000 );

            CIDevicePtr controller = registry.GetDevice( RsController );
            ASSERT_FALSE( controller.IsNULL() );
            ASSERT_TRUE( "Russound" == controller->GetInfo().manufacturer && "CAM6.6" == controller->GetInfo().model );
            ASSERT_TRUE( controller->GetInfo().parentDeviceId.IsNULLOrEmpty() );
            CICapabilityPtr online = controller->GetCapabilityOfType( CCapabilityTypeNames::BinarySensor );
            ASSERT_FALSE( online.IsNULL() );
            CORE::CString rawState;
            CORE::CDataNode rawAttributes;
            online->GetRawState( rawState, rawAttributes );
            ASSERT_TRUE( "on" == rawState );

            CIDevicePtr zone = registry.GetDevice( RsZone2 );
            ASSERT_FALSE( zone.IsNULL() );
            CDeviceInfo info = zone->GetInfo();
            ASSERT_TRUE( "Living Room" == info.name && RsController == info.parentDeviceId && "russound" == info.backendName );
            ASSERT_TRUE( "c1z2" == info.backendDeviceId );

            CMediaPlayerState state = RsState( RsPlayer2 );
            ASSERT_TRUE( MEDIAPLAYER_STATE_ON == state.state );
            ASSERT_TRUE( state.hasVolume && fabs( state.volume - 0.6f ) < 0.001f );
            ASSERT_TRUE( state.hasMuted && !state.isMuted );
            ASSERT_TRUE( "Tuner" == state.source && 6 == state.sources.size() && "Streamer" == state.sources[ 0 ] );
            ASSERT_TRUE( state.supportedCommands.find( CMediaPlayerState::CommandSelectSource ) != state.supportedCommands.end() );
            ASSERT_TRUE( state.supportedCommands.find( CMediaPlayerState::CommandPlay ) == state.supportedCommands.end() );

            state = RsState( RsPlayer1 );
            ASSERT_TRUE( MEDIAPLAYER_STATE_OFF == state.state && fabs( state.volume - 0.4f ) < 0.001f && "Streamer" == state.source );
            ASSERT_TRUE( "Kitchen" == registry.GetDevice( "russound:c1z1" )->GetInfo().name );
            state = RsState( "russound:c1z4:media_player" );
            ASSERT_TRUE( "Patio" == registry.GetDevice( "russound:c1z4" )->GetInfo().name && "Cast" == state.source && state.isMuted );

            // zones 5 and 6 do not answer: no device, the status says how many do
            ASSERT_TRUE( registry.GetDevice( "russound:c1z5" ).IsNULL() && registry.GetDevice( "russound:c1z6" ).IsNULL() );
            ASSERT_TRUE( 0 <= global->GetBackend( "russound" )->GetStatusDetail().HasSubstr( "4 of 6" ) );
            TDeviceVector devices;
            registry.GetDevices( devices );
            UInt32 count = 0;
            for ( size_t i=0; i<devices.size(); ++i )
                if ( "russound" == devices[ i ]->GetInfo().backendName )
                    ++count;
            ASSERT_TRUE( 5 == count );

            // tone settings are in the raw state
            CICapabilityPtr player = FindRsCapability( RsPlayer2 );
            player->GetRawState( rawState, rawAttributes );
            ASSERT_TRUE( 0 == rawAttributes.GetAttributeValue( "bass" ).AsInt32( 99 ) && 0 == rawAttributes.GetAttributeValue( "balance" ).AsInt32( 99 ) );
            ASSERT_TRUE( 60 == rawAttributes.GetAttributeValue( "volume_displayed" ).AsInt32( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( !running || !RsAvailable( RsPlayer2 ) )
    {
        registry.RemoveListener( &recorder );
        global->RemoveBackend( "russound" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Russound: commands go to the controller and are confirmed by the status it reports, with their caller" )
        try
        {
            CDeviceCommandHandlePtr volume = RsCommand( RsPlayer2, "volume_set", RsParams( "volume_level", CORE::CVariant( 0.5 ) ), "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == volume->Wait( 5000 ) );
            ASSERT_TRUE( "state" == volume->GetConfirmedBy() );
            ASSERT_TRUE( 25 == fake.GetVolume( 0, 1 ) );
            ASSERT_TRUE( fabs( RsState( RsPlayer2 ).volume - 0.5f ) < 0.001f );
            DC_WAIT_UNTIL( recorder.SawChangeBy( RsPlayer2, "test:alice" ), 2000 );
            ASSERT_TRUE( recorder.SawChangeBy( RsPlayer2, "test:alice" ) );

            CDeviceCommandHandlePtr off = RsCommand( RsPlayer2, "turn_off", RsParams( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == off->Wait( 5000 ) );
            ASSERT_FALSE( fake.GetPower( 0, 1 ) );
            ASSERT_TRUE( MEDIAPLAYER_STATE_OFF == RsState( RsPlayer2 ).state );
            CDeviceCommandHandlePtr on = RsCommand( RsPlayer2, "turn_on", RsParams( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == on->Wait( 5000 ) );
            ASSERT_TRUE( fake.GetPower( 0, 1 ) && MEDIAPLAYER_STATE_ON == RsState( RsPlayer2 ).state );

            CDeviceCommandHandlePtr source = RsCommand( RsPlayer2, "select_source", RsParams( "source", "TV" ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == source->Wait( 5000 ) );
            ASSERT_TRUE( 2 == fake.GetSource( 0, 1 ) && "TV" == RsState( RsPlayer2 ).source );
            // another zone is not touched
            ASSERT_TRUE( 0 == fake.GetSource( 0, 0 ) && 20 == fake.GetVolume( 0, 0 ) );

            // no mute in RNET: volume 0, and the volume from before comes back
            CDeviceCommandHandlePtr mute = RsCommand( RsPlayer2, "volume_mute", RsParams( "is_volume_muted", true ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == mute->Wait( 5000 ) );
            ASSERT_TRUE( 0 == fake.GetVolume( 0, 1 ) && RsState( RsPlayer2 ).isMuted );
            CDeviceCommandHandlePtr unmute = RsCommand( RsPlayer2, "volume_mute", RsParams( "is_volume_muted", false ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == unmute->Wait( 5000 ) );
            ASSERT_TRUE( 25 == fake.GetVolume( 0, 1 ) && !RsState( RsPlayer2 ).isMuted );

            // refused before anything is sent: not a source, not a command of the zone, out of range
            UInt32 events = fake.GetEventCount();
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == RsCommand( RsPlayer2, "select_source", RsParams( "source", "Turntable" ), "test:bob" )->Wait( 1000 ) );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == RsCommand( RsPlayer2, "media_play", RsParams( GUCEF_NULL, CORE::CVariant() ), "test:bob" )->Wait( 1000 ) );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == RsCommand( RsPlayer2, "volume_set", RsParams( "volume_level", CORE::CVariant( 1.5 ) ), "test:bob" )->Wait( 1000 ) );
            ASSERT_TRUE( events == fake.GetEventCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: a controller that reports no changes unasked still confirms, because the zone is asked after the command" )
        try
        {
            fake.SetReportChanges( false );
            CDeviceCommandHandlePtr volume = RsCommand( RsPlayer1, "volume_set", RsParams( "volume_level", CORE::CVariant( 0.3 ) ), "test:carol" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == volume->Wait( 5000 ) );
            ASSERT_TRUE( 15 == fake.GetVolume( 0, 0 ) );
            fake.SetReportChanges( true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: a command the controller does not carry out times out and changes nothing" )
        try
        {
            fake.SetApplyCommands( false );
            UInt32 events = fake.GetEventCount();
            CDeviceCommandHandlePtr volume = RsCommand( RsPlayer1, "volume_set", RsParams( "volume_level", CORE::CVariant( 1.0 ) ), "test:dave", 800 );
            ASSERT_TRUE( DEVICE_COMMAND_TIMED_OUT == volume->Wait( 5000 ) );
            ASSERT_TRUE( fake.GetEventCount() > events );
            ASSERT_TRUE( 15 == fake.GetVolume( 0, 0 ) && fabs( RsState( RsPlayer1 ).volume - 0.3f ) < 0.001f );
            fake.SetApplyCommands( true );
            // the next command is not held up by the one that timed out
            CDeviceCommandHandlePtr again = RsCommand( RsPlayer1, "volume_set", RsParams( "volume_level", CORE::CVariant( 0.4 ) ), "test:dave" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == again->Wait( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: a change made at a keypad is mirrored without a command, tone settings included" )
        try
        {
            const UInt32 before = recorder.CountChanges( RsPlayer2 );
            fake.KeypadChange( 0, 1, true, 3, 12 );
            DC_WAIT_UNTIL( "Aux" == RsState( RsPlayer2 ).source, 3000 );
            ASSERT_TRUE( "Aux" == RsState( RsPlayer2 ).source && fabs( RsState( RsPlayer2 ).volume - 0.24f ) < 0.001f );
            ASSERT_TRUE( recorder.CountChanges( RsPlayer2 ) > before );
            fake.KeypadChange( 0, 1, false, 3, 12 );
            DC_WAIT_UNTIL( MEDIAPLAYER_STATE_OFF == RsState( RsPlayer2 ).state, 3000 );
            ASSERT_TRUE( MEDIAPLAYER_STATE_OFF == RsState( RsPlayer2 ).state );

            fake.KeypadSetTone( 0, 1, 14, 6, 3 );
            CICapabilityPtr player = FindRsCapability( RsPlayer2 );
            CORE::CString rawState;
            CORE::CDataNode rawAttributes;
            for ( UInt32 i=0; i<300; ++i )
            {
                player->GetRawState( rawState, rawAttributes );
                if ( 4 == rawAttributes.GetAttributeValue( "bass" ).AsInt32( 0 ) )
                    break;
                MT::PrecisionDelay( 10 );
            }
            ASSERT_TRUE( 4 == rawAttributes.GetAttributeValue( "bass" ).AsInt32( 0 ) );
            ASSERT_TRUE( -4 == rawAttributes.GetAttributeValue( "treble" ).AsInt32( 0 ) && -7 == rawAttributes.GetAttributeValue( "balance" ).AsInt32( 0 ) );

            // a zone the setup does not have is ignored
            fake.SetZonesAnswering( 6 );
            fake.KeypadChange( 0, 5, true, 0, 10 );
            fake.KeypadChange( 0, 7, true, 0, 10 );
            fake.KeypadChange( 0, 0, true, 5, 44 );
            DC_WAIT_UNTIL( "Cast" == RsState( RsPlayer1 ).source, 3000 );
            ASSERT_TRUE( "Cast" == RsState( RsPlayer1 ).source );
            // zone 6 does exist now and is found by the poll, zone 8 is not configured
            DC_WAIT_UNTIL( RsAvailable( "russound:c1z6:media_player" ), 3000 );
            ASSERT_TRUE( RsAvailable( "russound:c1z6:media_player" ) );
            ASSERT_TRUE( registry.GetDevice( "russound:c1z8" ).IsNULL() );
            fake.SetZonesAnswering( 4 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: damaged and unknown input from the bridge is ignored, the connection and the devices stay" )
        try
        {
            const UInt32 accepted = fake.GetAcceptedConnections();
            // noise, a wrong checksum, a truncated message, a display message, a status of a controller that is not configured, a long run of bytes
            CFakeRussound::TBytes noise;
            const unsigned char junk[] = { 0x00, 0xFF, 0x13, 0xF1, 0xF1, 0x7F };
            noise = Bytes( junk, sizeof( junk ) );
            fake.SendRaw( noise );
            const unsigned char wrongSum[] = { 0xF0,0x00,0x00,0x70,0x00,0x00,0x7F,0x00,0x00,0x04,0x02,0x00,0x01,0x01,0x00,0x00,0x01,0x00,0x01,0x00,0x07,0x00,0xF7 };
            fake.SendRaw( Bytes( wrongSum, sizeof( wrongSum ) ) );
            const unsigned char truncated[] = { 0xF0,0x00,0x00,0x70,0x00,0x00,0x7F,0x00,0x00,0x04,0x02,0x00 };
            fake.SendRaw( Bytes( truncated, sizeof( truncated ) ) );
            const unsigned char display[] = { 0xF0,0x00,0x05,0x7D,0x00,0x00,0x7F,0x06,0x04,0x00,0x90,0x01,0x10,0x29,0xF7 };
            fake.SendRaw( Bytes( display, sizeof( display ) ) );
            // volume 7 for zone 1 of controller 2, which is not configured
            const unsigned char otherController[] = { 0xF0,0x00,0x00,0x70,0x01,0x00,0x7F,0x00,0x00,0x04,0x02,0x00,0x00,0x01,0x00,0x00,0x01,0x00,0x01,0x00,0x07,0x05,0xF7 };
            fake.SendRaw( Bytes( otherController, sizeof( otherController ) ) );
            CFakeRussound::TBytes endless( 1, 0xF0 );
            endless.insert( endless.end(), 600, 0x21 );
            fake.SendRaw( endless );
            // a good message right behind them all is not lost
            fake.KeypadChange( 0, 2, true, 4, 9 );
            DC_WAIT_UNTIL( "Phono" == RsState( "russound:c1z3:media_player" ).source, 3000 );
            ASSERT_TRUE( "Phono" == RsState( "russound:c1z3:media_player" ).source );
            ASSERT_TRUE( RsAvailable( RsPlayer1 ) && RsAvailable( RsPlayer2 ) );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == RsBackendStatus() );
            ASSERT_TRUE( accepted == fake.GetAcceptedConnections() );
            ASSERT_TRUE( registry.GetDevice( "russound:c2" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: a dropped connection makes the zones unavailable, then it is made again and the state is read again" )
        try
        {
            const UInt32 accepted = fake.GetAcceptedConnections();
            fake.SetZone( 0, 1, true, 0, 41 );
            fake.DropConnections();
            DC_WAIT_UNTIL( !RsAvailable( RsPlayer2 ) || accepted < fake.GetAcceptedConnections(), 3000 );
            DC_WAIT_UNTIL( accepted < fake.GetAcceptedConnections() && RsAvailable( RsPlayer2 ) && DEVICE_BACKEND_CONNECTED == RsBackendStatus(), 5000 );
            ASSERT_TRUE( accepted < fake.GetAcceptedConnections() );
            ASSERT_TRUE( RsAvailable( RsPlayer2 ) );
            ASSERT_FALSE( registry.GetDevice( RsZone2 ).IsNULL() );
            DC_WAIT_UNTIL( fabs( RsState( RsPlayer2 ).volume - 0.82f ) < 0.001f, 3000 );
            ASSERT_TRUE( fabs( RsState( RsPlayer2 ).volume - 0.82f ) < 0.001f );

            // nobody listens: unavailable, commands fail, the backend keeps trying
            fake.CloseListener();
            DC_WAIT_UNTIL( !RsAvailable( RsPlayer2 ), 5000 );
            ASSERT_FALSE( RsAvailable( RsPlayer2 ) );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == RsCommand( RsPlayer2, "turn_on", RsParams( GUCEF_NULL, CORE::CVariant() ), "test:erin" )->Wait( 2000 ) );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTING == RsBackendStatus() );
            CICapabilityPtr online = registry.GetDevice( RsController )->GetCapabilityOfType( CCapabilityTypeNames::BinarySensor );
            CORE::CString rawState;
            CORE::CDataNode rawAttributes;
            online->GetRawState( rawState, rawAttributes );
            ASSERT_TRUE( "off" == rawState );
            MT::PrecisionDelay( 600 );
            ASSERT_FALSE( RsAvailable( RsPlayer2 ) );

            fake.OpenListener();
            DC_WAIT_UNTIL( RsAvailable( RsPlayer2 ) && DEVICE_BACKEND_CONNECTED == RsBackendStatus(), 8000 );
            ASSERT_TRUE( RsAvailable( RsPlayer2 ) && DEVICE_BACKEND_CONNECTED == RsBackendStatus() );
            online->GetRawState( rawState, rawAttributes );
            ASSERT_TRUE( "on" == rawState );
            CDeviceCommandHandlePtr on = RsCommand( RsPlayer2, "turn_on", RsParams( GUCEF_NULL, CORE::CVariant() ), "test:erin" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == on->Wait( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Russound: a bridge that is up with a controller that says nothing is dropped by the watchdog and comes back when it answers" )
        try
        {
            const UInt32 accepted = fake.GetAcceptedConnections();
            fake.SetSilent( true );
            DC_WAIT_UNTIL( !RsAvailable( RsPlayer2 ), 5000 );
            ASSERT_FALSE( RsAvailable( RsPlayer2 ) );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED != RsBackendStatus() );
            // it keeps trying: new connections
            DC_WAIT_UNTIL( accepted + 1 < fake.GetAcceptedConnections(), 8000 );
            ASSERT_TRUE( accepted + 1 < fake.GetAcceptedConnections() );
            ASSERT_FALSE( registry.GetDevice( RsZone2 ).IsNULL() );

            fake.SetSilent( false );
            DC_WAIT_UNTIL( RsAvailable( RsPlayer2 ) && DEVICE_BACKEND_CONNECTED == RsBackendStatus(), 8000 );
            ASSERT_TRUE( RsAvailable( RsPlayer2 ) && DEVICE_BACKEND_CONNECTED == RsBackendStatus() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    registry.RemoveListener( &recorder );
    global->RemoveBackend( "russound" );
    fake.Stop();

    GUCEF_TESTFW_TESTCASE( "Russound: data that comes before the connect event starts the polling all the same" )
        TRsDataFirstBackendFactory dataFirstFactory;
        CFakeRussound early;
        bool registered = false;
        try
        {
            global->GetBackendFactory().RegisterConcreteFactory( "russound-data-first", &dataFirstFactory );
            registered = true;
            ASSERT_TRUE( early.Start() );
            early.SetZonesAnswering( 4 );
            CDeviceBackendSettings settings = RsSettings( "127.0.0.1", early.GetPort() );
            settings.backendType = "russound-data-first";
            CORE::CString error;
            ASSERT_TRUE( global->AddBackend( settings, error ) );

            // the backend sends nothing before it knows of the connection: the controller talks first, as a keypad does
            DC_WAIT_UNTIL( 1 <= early.GetAcceptedConnections(), 5000 );
            ASSERT_TRUE( 1 <= early.GetAcceptedConnections() );
            for ( UInt32 attempt=0; attempt<50 && !RsDataFirstDone(); ++attempt )
            {
                early.KeypadChange( 0, 1, true, 2, 25 );
                DC_WAIT_UNTIL( RsDataFirstDone(), 100 );
            }
            ASSERT_TRUE( RsDataFirstDone() );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == RsBackendStatus() && RsAvailable( RsPlayer2 ), 5000 );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == RsBackendStatus() && RsAvailable( RsPlayer2 ) );

            // the zones are asked again every poll interval (300 ms), not only at the connect
            const UInt32 afterFirstRound = early.GetRequestCount();
            DC_WAIT_UNTIL( afterFirstRound + 8 <= early.GetRequestCount(), 5000 );
            ASSERT_TRUE( afterFirstRound + 8 <= early.GetRequestCount() );
            ASSERT_TRUE( 1 == early.GetAcceptedConnections() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        global->RemoveBackend( "russound" );
        if ( registered )
            global->GetBackendFactory().UnregisterConcreteFactory( "russound-data-first" );
        early.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
