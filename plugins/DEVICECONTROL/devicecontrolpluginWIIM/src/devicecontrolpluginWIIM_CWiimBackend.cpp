/*
 *  devicecontrolpluginWIIM: Device control backend for WiiM (LinkPlay) streamers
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

#include <string>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#include "devicecontrolpluginWIIM_CWiimBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace WIIM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CWiimBackend::TypeName = "wiim";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Trimmed( const CORE::CString& text )
{GUCEF_TRACE;
    std::string value( text.C_String() );
    std::string::size_type first = value.find_first_not_of( " \t\r\n" );
    if ( std::string::npos == first )
        return CORE::CString::Empty;
    std::string::size_type last = value.find_last_not_of( " \t\r\n" );
    return CORE::CString( value.substr( first, last - first + 1 ).c_str() );
}

/*-------------------------------------------------------------------------*/

/** host or host:port with a host name or IPv4 address */
bool
IsValidAddress( const CORE::CString& address )
{GUCEF_TRACE;
    std::string text( address.C_String() );
    if ( text.empty() || text.size() > 253 + 6 )
        return false;
    std::string::size_type colon = text.find( ':' );
    std::string host = text.substr( 0, colon );
    if ( host.empty() || '-' == host[ 0 ] || '.' == host[ 0 ] )
        return false;
    for ( size_t i=0; i<host.size(); ++i )
    {
        char c = host[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '.' == c ) )
            return false;
    }
    if ( std::string::npos == colon )
        return true;
    std::string port = text.substr( colon + 1 );
    if ( port.empty() || port.size() > 5 || std::string::npos != port.find_first_not_of( "0123456789" ) )
        return false;
    Int32 number = CORE::StringToInt32( port.c_str(), 0 );
    return number >= 1 && number <= 65535;
}

/*-------------------------------------------------------------------------*/

CORE::CString
HostOf( const CORE::CString& address )
{GUCEF_TRACE;
    std::string text( address.C_String() );
    return CORE::CString( text.substr( 0, text.find( ':' ) ).c_str() );
}

/*-------------------------------------------------------------------------*/

/** ":port" of host:port, empty without one */
CORE::CString
PortSuffixOf( const CORE::CString& address )
{GUCEF_TRACE;
    std::string text( address.C_String() );
    std::string::size_type colon = text.find( ':' );
    return std::string::npos == colon ? CORE::CString::Empty : CORE::CString( text.substr( colon ).c_str() );
}

/*-------------------------------------------------------------------------*/

bool
IsIPv4( const CORE::CString& host )
{GUCEF_TRACE;
    CORE::CString::StringVector parts = host.ParseElements( '.', true );
    if ( 4 != parts.size() )
        return false;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        std::string part( parts[ i ].C_String() );
        if ( part.empty() || part.size() > 3 || std::string::npos != part.find_first_not_of( "0123456789" ) )
            return false;
        if ( CORE::StringToInt32( parts[ i ], 256 ) > 255 )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsTrue( const CORE::CString& value )
{GUCEF_TRACE;
    const CORE::CString lower = value.Lowercase();
    return "true" == lower || "1" == lower || "yes" == lower;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWiimBackend::CHost::CHost( void )
    : address()
    , device()
    , presets()
    , player()
    , haveDevice( false )
    , havePlayer( false )
    , activePreset()
    , registered()
    , capability()
    , deviceId()
    , capabilityId()
    , request( REQUEST_NONE )
    , inFlight( GUCEF_NULL )
    , command()
    , presetSource()
    , commands()
    , answered( false )
    , tried( false )
    , lastError()
    , presetsDue( false )
    , metaDue( false )
    , nextPlayerAtMs( 0 )
    , nextDeviceAtMs( 0 )
    , pendingContextId()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CWiimBackend::CWiimBackend( void )
    : DEVICECONTROL::CDeviceBackendBase()
    , m_addresses()
    , m_scheme( "https" )
    , m_caBundlePath()
    , m_tlsServerName()
    , m_allowUnverifiedTls( false )
    , m_pollIntervalMs( 3000 )
    , m_infoIntervalMs( 60000 )
    , m_requestTimeoutMs( 5000 )
    , m_client( GUCEF_NULL )
    , m_hosts()
    , m_nextContext( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CWiimBackend::~CWiimBackend()
{GUCEF_TRACE;
    Stop();
    Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWiimBackend::GetType( void ) const
{GUCEF_TRACE;
    return TypeName;
}

/*-------------------------------------------------------------------------*/

bool
CWiimBackend::OnConfigure( const DEVICECONTROL::CDeviceBackendSettings& settings, CORE::CString& error )
{GUCEF_TRACE;
    if ( SettingsVersion != settings.settingsVersion )
    {
        error = "settingsVersion " + CORE::UInt32ToString( settings.settingsVersion ) + " is not known, this backend takes version " + CORE::UInt32ToString( SettingsVersion );
        return false;
    }

    CORE::CString::StringVector addresses;
    CORE::CString::StringVector items = settings.GetSetting( "hosts" ).ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString address = Trimmed( items[ i ] ).Lowercase();
        if ( address.IsNULLOrEmpty() )
            continue;
        if ( !IsValidAddress( address ) )
        {
            error = "\"" + address + "\" in the setting hosts is not a host or host:port";
            return false;
        }
        for ( size_t a=0; a<addresses.size(); ++a )
        {
            if ( addresses[ a ] == address )
            {
                error = "the setting hosts names " + address + " twice";
                return false;
            }
        }
        addresses.push_back( address );
    }
    if ( addresses.empty() )
    {
        error = "the setting hosts is needed: the addresses of the streamers, separated by commas";
        return false;
    }

    CORE::CString scheme = settings.GetSetting( "scheme", "https" ).Lowercase();
    if ( "https" != scheme && "http" != scheme )
    {
        error = "the setting scheme is https or http";
        return false;
    }
    CORE::CString caBundlePath = settings.GetSetting( "caBundlePath" );
    CORE::CString tlsServerName = settings.GetSetting( "tlsServerName" );
    bool allowUnverifiedTls = IsTrue( settings.GetSetting( "allowUnverifiedTls", "false" ) );
    if ( "https" == scheme && caBundlePath.IsNULLOrEmpty() && !allowUnverifiedTls )
    {
        error = "a WiiM presents a self-signed certificate: give caBundlePath (its certificate, with tlsServerName when it does "
                "not name the address) to verify it, or allowUnverifiedTls=true on a closed network";
        return false;
    }
    if ( !tlsServerName.IsNULLOrEmpty() )
    {
        if ( "https" != scheme || caBundlePath.IsNULLOrEmpty() )
        {
            error = "the setting tlsServerName goes with scheme https and caBundlePath";
            return false;
        }
        if ( !IsValidAddress( tlsServerName ) || !PortSuffixOf( tlsServerName ).IsNULLOrEmpty() )
        {
            error = "the setting tlsServerName is to be a host name";
            return false;
        }
        for ( size_t a=0; a<addresses.size(); ++a )
        {
            if ( !IsIPv4( HostOf( addresses[ a ] ) ) )
            {
                error = "with tlsServerName the hosts are to be IPv4 addresses; " + addresses[ a ] + " is not";
                return false;
            }
        }
    }

    m_addresses = addresses;
    m_scheme = scheme;
    m_caBundlePath = caBundlePath;
    m_tlsServerName = tlsServerName;
    m_allowUnverifiedTls = allowUnverifiedTls && caBundlePath.IsNULLOrEmpty();
    m_pollIntervalMs = settings.GetSettingAsUInt32( "pollIntervalMs", 3000 );
    if ( m_pollIntervalMs < 100 )
        m_pollIntervalMs = 100;
    m_infoIntervalMs = settings.GetSettingAsUInt32( "infoIntervalMs", 60000 );
    if ( m_infoIntervalMs < m_pollIntervalMs )
        m_infoIntervalMs = m_pollIntervalMs;
    m_requestTimeoutMs = settings.GetSettingAsUInt32( "requestTimeoutMs", 5000 );
    if ( m_requestTimeoutMs < 100 )
        m_requestTimeoutMs = 100;
    if ( "https" == m_scheme && m_allowUnverifiedTls )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend " + settings.name + ": the certificates of the streamers are not verified (allowUnverifiedTls)" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::Clear( void )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_hosts.size(); ++i )
    {
        CHost* host = m_hosts[ i ];
        if ( GUCEF_NULL != host->inFlight )
        {
            host->inFlight->RequestCancellation();
            try
            {
                host->inFlight->Await( (Int32) m_requestTimeoutMs );
            }
            catch ( const timeout_exception& )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend: the request to " + host->address + " did not end within " +
                                   CORE::UInt32ToString( m_requestTimeoutMs ) + " ms of its cancellation" );
            }
            GUCEF_DELETE host->inFlight;
            host->inFlight = GUCEF_NULL;
        }
        if ( !host->command.IsNULL() )
            host->command->Fail( "the backend stopped" );
        for ( size_t c=0; c<host->commands.size(); ++c )
            host->commands[ c ]->Fail( "the backend stopped" );
        GUCEF_DELETE host;
    }
    m_hosts.clear();
    if ( GUCEF_NULL != m_client )
    {
        GUCEF_DELETE m_client;
        m_client = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWiimBackend::OnBackendThreadStart( void )
{GUCEF_TRACE;
    Clear();
    m_client = GUCEF_NEW WEB::CHTTPClient();
    for ( size_t i=0; i<m_addresses.size(); ++i )
    {
        CHost* host = GUCEF_NEW CHost();
        host->address = m_addresses[ i ];
        m_hosts.push_back( host );
    }
    UpdateBackendStatus();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnBackendThreadStop( void )
{GUCEF_TRACE;
    Clear();
}

/*-------------------------------------------------------------------------*/

CWiimBackend::CHost*
CWiimBackend::FindHost( const CORE::CString& capabilityId )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_hosts.size(); ++i )
        if ( m_hosts[ i ]->capabilityId == capabilityId )
            return m_hosts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWiimBackend::ToDeviceCommand( const CHost& host                            ,
                               const DEVICECONTROL::CDeviceCommand& command ,
                               CORE::CString& deviceCommand                 ,
                               CORE::CString& presetSource                  ,
                               CORE::CString& error                         ) const
{GUCEF_TRACE;
    typedef DEVICECONTROL::CMediaPlayerState TState;
    presetSource.Clear();
    const CORE::CString& name = command.command;
    if ( TState::CommandPlay == name )
        deviceCommand = "setPlayerCmd:resume";
    else
    if ( TState::CommandPause == name )
        deviceCommand = "setPlayerCmd:pause";
    else
    if ( TState::CommandStop == name )
        deviceCommand = "setPlayerCmd:stop";
    else
    if ( TState::CommandNextTrack == name )
        deviceCommand = "setPlayerCmd:next";
    else
    if ( TState::CommandPreviousTrack == name )
        deviceCommand = "setPlayerCmd:prev";
    else
    if ( TState::CommandVolumeSet == name )
    {
        Float64 level = command.params.GetAttributeValue( "volume_level" ).AsFloat64( -1.0 );
        if ( level < 0.0 || level > 1.0 )
        {
            error = "\"volume_set\" needs \"volume_level\" from 0 to 1";
            return false;
        }
        deviceCommand = "setPlayerCmd:vol:" + CORE::Int32ToString( (Int32) ( level * 100.0 + 0.5 ) );
    }
    else
    if ( TState::CommandVolumeMute == name )
    {
        const CORE::CVariant& muted = command.params.GetAttributeValue( "is_volume_muted" );
        bool mute = muted.IsBoolean() ? muted.AsBool() : "true" == muted.AsString();
        deviceCommand = mute ? "setPlayerCmd:mute:1" : "setPlayerCmd:mute:0";
    }
    else
    if ( TState::CommandSelectSource == name )
    {
        const CORE::CString source = command.params.GetAttributeValue( "source" ).AsString();
        for ( size_t i=0; i<host.device.inputs.size(); ++i )
        {
            if ( host.device.inputs[ i ].name.Equals( source, false ) )
            {
                deviceCommand = "setPlayerCmd:switchmode:" + host.device.inputs[ i ].switchMode;
                return true;
            }
        }
        for ( size_t i=0; i<host.presets.size(); ++i )
        {
            if ( host.presets[ i ].name.Equals( source, false ) )
            {
                deviceCommand = "MCUKeyShortClick:" + CORE::UInt32ToString( host.presets[ i ].number );
                presetSource = host.presets[ i ].name;
                return true;
            }
        }
        error = "\"" + source + "\" is not an input or preset of this streamer";
        return false;
    }
    else
    {
        error = "a WiiM does not take \"" + name + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnCommand( const DEVICECONTROL::CDeviceCommandHandlePtr& command )
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceCommandHandlePtr handle( command );
    CHost* host = FindHost( handle->GetCommand().capabilityId );
    if ( GUCEF_NULL == host || host->registered.IsNULL() )
    {
        handle->Fail( "this backend no longer has the device" );
        return;
    }
    if ( !host->answered )
    {
        handle->Fail( "the streamer at " + host->address + " does not answer" );
        return;
    }
    CORE::CString deviceCommand, presetSource, error;
    if ( !ToDeviceCommand( *host, handle->GetCommand(), deviceCommand, presetSource, error ) )
    {
        handle->Fail( error );
        return;
    }
    host->commands.push_back( handle );
    Drive( *host, DEVICECONTROL::GetDeviceControlTickInMs() );
}

/*-------------------------------------------------------------------------*/

bool
CWiimBackend::Send( CHost& host, ERequest request, const CORE::CString& command )
{GUCEF_TRACE;
    CORE::CString urlHost = host.address;
    WEB::CHttpClientRequestOptions options;
    if ( !m_tlsServerName.IsNULLOrEmpty() )
    {
        // the certificate names tlsServerName; the connection goes to the configured address
        urlHost = m_tlsServerName + PortSuffixOf( host.address );
        options.connectAddress = HostOf( host.address );
    }
    WEB::CHttpRequestData httpRequest;
    if ( !httpRequest.SetUrl( m_scheme + "://" + urlHost + "/httpapi.asp?" + CLinkPlayProtocol::BuildQuery( command ) ) )
        return false;
    httpRequest.requestType = "GET";
    options.verifyPeer = !( "https" == m_scheme && m_allowUnverifiedTls );
    options.caBundlePath = m_caBundlePath;
    options.followRedirects = false;
    options.useEnvironmentProxy = false;
    options.totalTimeoutInMs = m_requestTimeoutMs;
    options.connectTimeoutInMs = m_requestTimeoutMs;
    options.maxResponseBodySize = 256 * 1024;

    host.request = request;
    host.tried = true;
    host.inFlight = GUCEF_NEW CORE::CFutureResult( m_client->ExecuteAsync( httpRequest, options ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::Drive( CHost& host, UInt64 now )
{GUCEF_TRACE;
    if ( GUCEF_NULL != host.inFlight )
    {
        if ( !host.inFlight->IsReady() )
            return;
        CORE::CTaskPtr task;
        try
        {
            task = host.inFlight->GetResult( 0 );
        }
        catch ( const timeout_exception& )
        {
            // the task is in its end state: a busy task lock is the only cause, the next tick takes the result
            return;
        }
        GUCEF_DELETE host.inFlight;
        host.inFlight = GUCEF_NULL;

        WEB::CHttpClientRequestTaskData* data = WEB::CHTTPClient::GetRequestTaskData( task );
        bool answered = GUCEF_NULL != data && data->transferInfo.success;
        int statusCode = GUCEF_NULL != data ? data->response.statusCode : 0;
        CORE::CString body;
        CORE::CString error;
        if ( GUCEF_NULL == data )
            error = "the request could not be made";
        else
        if ( !answered )
            error = data->transferInfo.errorDescription.IsNULLOrEmpty() ? CORE::CString( WEB::HttpTransferErrorClassToString( data->transferInfo.errorClass ) )
                                                                       : data->transferInfo.errorDescription;
        else
        {
            const CORE::CDynamicBuffer& content = data->response.content;
            std::string text( content.GetDataSize() > 0 ? (const char*) content.GetConstBufferPtr() : "", content.GetDataSize() );
            body = CORE::CString( text.c_str() );
            if ( 200 != statusCode )
                error = "HTTP status " + CORE::Int32ToString( statusCode );
        }
        OnAnswer( host, answered, statusCode, body, error );
        if ( GUCEF_NULL != host.inFlight )
            return;
    }

    while ( !host.commands.empty() )
    {
        DEVICECONTROL::CDeviceCommandHandlePtr handle = host.commands.front();
        host.commands.pop_front();
        handle->TimeOutIfDue();
        if ( handle->IsDone() )
            continue;
        CORE::CString deviceCommand, presetSource, error;
        if ( !ToDeviceCommand( host, handle->GetCommand(), deviceCommand, presetSource, error ) )
        {
            handle->Fail( error );
            continue;
        }
        host.command = handle;
        host.presetSource = presetSource;
        if ( !Send( host, REQUEST_COMMAND, deviceCommand ) )
        {
            host.command = DEVICECONTROL::CDeviceCommandHandlePtr();
            handle->Fail( "the request to " + host.address + " could not be made" );
            continue;
        }
        return;
    }

    if ( now >= host.nextDeviceAtMs )
        Send( host, REQUEST_DEVICE, "getStatusEx" );
    else
    if ( !host.haveDevice )
        return;
    else
    if ( host.presetsDue )
        Send( host, REQUEST_PRESETS, "getPresetInfo" );
    else
    if ( now >= host.nextPlayerAtMs )
        Send( host, REQUEST_PLAYER, "getPlayerStatusEx" );
    else
    if ( host.metaDue )
        Send( host, REQUEST_META, "getMetaInfo" );
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnAnswer( CHost& host, bool answered, int statusCode, const CORE::CString& body, const CORE::CString& error )
{GUCEF_TRACE;
    const UInt64 now = DEVICECONTROL::GetDeviceControlTickInMs();
    const ERequest request = host.request;
    host.request = REQUEST_NONE;

    if ( REQUEST_COMMAND == request )
    {
        if ( !answered )
        {
            OnCommandAnswer( host, false, error );
            OnUnreachable( host, error );
            return;
        }
        const bool accepted = 200 == statusCode && CLinkPlayProtocol::IsCommandAccepted( body );
        CORE::CString refusal = error;
        if ( !accepted && refusal.IsNULLOrEmpty() )
            refusal = Trimmed( body ).IsNULLOrEmpty() ? CORE::CString( "no answer" ) : Trimmed( body ).SubstrToIndex( 200, true );
        OnCommandAnswer( host, accepted, refusal );
        return;
    }

    if ( !answered || 200 != statusCode )
    {
        // presets and track information are optional: a device without them answers with an error status
        if ( answered && ( REQUEST_PRESETS == request || REQUEST_META == request ) )
        {
            if ( REQUEST_PRESETS == request )
            {
                host.presetsDue = false;
                host.presets.clear();
            }
            else
                host.metaDue = false;
            ApplyState( host );
            return;
        }
        if ( REQUEST_DEVICE == request )
            host.nextDeviceAtMs = now + m_pollIntervalMs;
        else
            host.nextPlayerAtMs = now + m_pollIntervalMs;
        host.metaDue = false;
        OnUnreachable( host, error );
        return;
    }

    switch ( request )
    {
        case REQUEST_DEVICE:
        {
            CLinkPlayProtocol::CDeviceStatus device;
            if ( !CLinkPlayProtocol::ParseDeviceStatus( body, device ) )
            {
                host.nextDeviceAtMs = now + m_pollIntervalMs;
                OnUnreachable( host, "the answer to getStatusEx is not the status of a LinkPlay device" );
                return;
            }
            if ( !host.registered.IsNULL() && device.uuid != host.device.uuid )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend " + GetName() + ": another streamer answers at " + host.address + " (" + device.uuid + ")" );
                UnregisterHost( host );
                host.havePlayer = false;
            }
            if ( !host.haveDevice || !host.answered )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend " + GetName() + ": " + host.address + " is \"" + device.name + "\" (" + device.model + ", firmware " + device.firmware + ")" );
            host.device = device;
            host.haveDevice = true;
            host.answered = true;
            host.lastError.Clear();
            host.presetsDue = true;
            host.nextDeviceAtMs = now + m_infoIntervalMs;
            if ( !host.registered.IsNULL() )
            {
                DEVICECONTROL::CDeviceInfo info = host.registered->GetInfo();
                info.name = device.name;
                info.manufacturer = device.manufacturer;
                info.model = device.model;
                info.swVersion = device.firmware;
                UpdateDeviceInfo( host.registered, info );
                DEVICECONTROL::CCapabilityDescription description = ToBackendCapability( host.capability )->GetDescription();
                description.name = device.name;
                description.backendCapabilityId = host.address;
                if ( ToBackendCapability( host.capability )->SetDescription( description ) )
                    SetDeviceCapability( host.registered, host.capability );
            }
            break;
        }
        case REQUEST_PRESETS:
        {
            CLinkPlayProtocol::ParsePresets( body, host.device.inputs, host.presets );
            host.presetsDue = false;
            bool stillThere = host.activePreset.IsNULLOrEmpty();
            for ( size_t i=0; i<host.presets.size() && !stillThere; ++i )
                stillThere = host.presets[ i ].name == host.activePreset;
            if ( !stillThere )
                host.activePreset.Clear();
            ApplyState( host );
            break;
        }
        case REQUEST_PLAYER:
        {
            CLinkPlayProtocol::CPlayerStatus player;
            host.nextPlayerAtMs = now + m_pollIntervalMs;
            if ( !CLinkPlayProtocol::ParsePlayerStatus( body, player ) )
            {
                OnUnreachable( host, "the answer to getPlayerStatusEx is not a player status" );
                return;
            }
            host.answered = true;
            host.lastError.Clear();
            host.player = player;
            host.havePlayer = true;
            // a preset plays over the network; an input that is selected ends it
            if ( CLinkPlayProtocol::IsInputMode( player.mode ) )
                host.activePreset.Clear();
            if ( DEVICECONTROL::MEDIAPLAYER_STATE_PLAYING == player.state || DEVICECONTROL::MEDIAPLAYER_STATE_PAUSED == player.state ||
                 DEVICECONTROL::MEDIAPLAYER_STATE_BUFFERING == player.state )
                host.metaDue = true;
            else
                ApplyState( host );
            break;
        }
        case REQUEST_META:
        {
            CLinkPlayProtocol::ParseMetaInfo( body, host.player );
            host.metaDue = false;
            ApplyState( host );
            break;
        }
        default:
            break;
    }
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnCommandAnswer( CHost& host, bool accepted, const CORE::CString& error )
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceCommandHandlePtr handle = host.command;
    const CORE::CString presetSource = host.presetSource;
    host.command = DEVICECONTROL::CDeviceCommandHandlePtr();
    host.presetSource.Clear();
    if ( handle.IsNULL() )
        return;
    if ( !accepted )
    {
        handle->Fail( "the streamer did not take it: " + error );
        return;
    }
    if ( DEVICECONTROL::CMediaPlayerState::CommandSelectSource == handle->GetCommand().command )
        host.activePreset = presetSource;
    const CORE::CString contextId = GetName() + "-" + CORE::UInt32ToString( ++m_nextContext );
    host.pendingContextId = contextId;
    DEVICECONTROL::CIBackendCapability* capability = host.capability.IsNULL() ? GUCEF_NULL : ToBackendCapability( host.capability );
    if ( GUCEF_NULL != capability )
        capability->OnCommandAccepted( handle, contextId );
    else
        handle->Confirm( "backend" );
    // the state shows a selected preset at once; the rest shows with the next poll, which is due now
    if ( !presetSource.IsNULLOrEmpty() )
        ApplyState( host );
    host.nextPlayerAtMs = 0;
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnUnreachable( CHost& host, const CORE::CString& error )
{GUCEF_TRACE;
    const CORE::CString reason = "the streamer at " + host.address + " does not answer: " + error;
    if ( host.answered || host.lastError.IsNULLOrEmpty() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend " + GetName() + ": " + reason );
    host.answered = false;
    host.lastError = error.IsNULLOrEmpty() ? CORE::CString( "no answer" ) : error;
    while ( !host.commands.empty() )
    {
        host.commands.front()->Fail( reason );
        host.commands.pop_front();
    }
    if ( !host.capability.IsNULL() )
        SetCapabilityAvailability( host.capability, DEVICECONTROL::CDeviceAvailability( DEVICECONTROL::DEVICE_AVAILABILITY_UNAVAILABLE, reason ) );
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::ApplyState( CHost& host )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    if ( !host.haveDevice || !host.havePlayer || host.presetsDue || host.metaDue )
        return;
    if ( host.registered.IsNULL() )
    {
        RegisterHost( host );
        return;
    }

    CMediaPlayerState typed;
    CLinkPlayProtocol::ToMediaPlayerState( host.player, host.device.inputs, host.presets, host.activePreset, typed );
    CORE::CString rawState;
    CORE::CDataNode rawAttributes;
    CLinkPlayProtocol::ToRawState( host.player, rawState, rawAttributes );

    CDeviceStateChange change;
    change.deviceId = host.deviceId;
    change.capabilityId = host.capabilityId;
    change.capabilityType = CCapabilityTypeNames::MediaPlayer;
    change.changedAt = CORE::CDateTime::NowUTCDateTime();
    change.cause.backendContextId = host.pendingContextId;
    host.capability->GetStateAsDataNode( change.oldState );

    CMediaPlayerCapability* capability = static_cast< CMediaPlayerCapability* >( const_cast< CICapability* >( host.capability.GetPointerAlways() ) );
    bool changed = capability->UpdateState( typed, rawState, rawAttributes, change.changedAt, change.cause );
    SetCapabilityAvailability( host.capability, CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
    if ( changed )
    {
        host.pendingContextId.Clear();
        host.capability->GetStateAsDataNode( change.newState );
        NotifyStateChanged( change );
    }
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::RegisterHost( CHost& host )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    CDeviceInfo info;
    info.deviceId = MakeDeviceId( host.device.uuid );
    info.name = host.device.name;
    info.manufacturer = host.device.manufacturer;
    info.model = host.device.model;
    info.swVersion = host.device.firmware;
    info.backendName = GetName();
    info.backendDeviceId = host.device.uuid;

    CCapabilityDescription description;
    description.capabilityId = info.deviceId + ":" + CCapabilityTypeNames::MediaPlayer;
    description.deviceId = info.deviceId;
    description.type = CCapabilityTypeNames::MediaPlayer;
    description.backendCapabilityId = host.address;
    description.name = host.device.name;
    description.deviceClass = "speaker";

    CMediaPlayerCapability* capability = GUCEF_NEW CMediaPlayerCapability( description );
    CICapabilityPtr capabilityPtr( capability );
    CMediaPlayerState typed;
    CLinkPlayProtocol::ToMediaPlayerState( host.player, host.device.inputs, host.presets, host.activePreset, typed );
    CORE::CString rawState;
    CORE::CDataNode rawAttributes;
    CLinkPlayProtocol::ToRawState( host.player, rawState, rawAttributes );
    CDeviceStateCause cause;
    capability->UpdateState( typed, rawState, rawAttributes, CORE::CDateTime::NowUTCDateTime(), cause );
    capability->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );

    CDevicePtr device( GUCEF_NEW CDevice( info ) );
    device->SetCapability( capabilityPtr );
    if ( !RegisterDevice( device ) )
    {
        host.lastError = "its device id " + info.deviceId + " is taken";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WiimBackend " + GetName() + ": " + host.address + " cannot be registered: " + host.lastError );
        return;
    }
    host.registered = device;
    host.capability = capabilityPtr;
    host.deviceId = info.deviceId;
    host.capabilityId = description.capabilityId;
    host.pendingContextId.Clear();
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::UnregisterHost( CHost& host )
{GUCEF_TRACE;
    if ( !host.deviceId.IsNULLOrEmpty() )
        UnregisterDevice( host.deviceId );
    host.registered = DEVICECONTROL::CDevicePtr();
    host.capability = DEVICECONTROL::CICapabilityPtr();
    host.deviceId.Clear();
    host.capabilityId.Clear();
    host.activePreset.Clear();
    host.pendingContextId.Clear();
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::UpdateBackendStatus( void )
{GUCEF_TRACE;
    UInt32 tried = 0;
    UInt32 answering = 0;
    CORE::CString silent;
    for ( size_t i=0; i<m_hosts.size(); ++i )
    {
        const CHost& host = *m_hosts[ i ];
        if ( host.tried && ( host.answered || !host.lastError.IsNULLOrEmpty() ) )
            ++tried;
        if ( host.answered && !host.registered.IsNULL() )
            ++answering;
        else
        if ( !host.lastError.IsNULLOrEmpty() )
            silent += ( silent.IsNULLOrEmpty() ? "" : "; " ) + host.address + ": " + host.lastError;
    }
    const CORE::CString count = CORE::UInt32ToString( answering ) + " of " + CORE::UInt32ToString( (UInt32) m_hosts.size() ) + " streamers answer";
    if ( 0 == answering )
    {
        if ( tried < m_hosts.size() )
            SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, "asking the streamers" );
        else
            SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, count + "; " + silent );
        return;
    }
    SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTED, silent.IsNULLOrEmpty() ? count : count + "; " + silent );
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnHousekeeping( void )
{GUCEF_TRACE;
    const UInt64 now = DEVICECONTROL::GetDeviceControlTickInMs();
    for ( size_t i=0; i<m_hosts.size(); ++i )
        Drive( *m_hosts[ i ], now );
}

/*-------------------------------------------------------------------------*/

void
CWiimBackend::OnRecoveredFromStall( void )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_hosts.size(); ++i )
    {
        CHost& host = *m_hosts[ i ];
        if ( host.answered && !host.capability.IsNULL() )
            SetCapabilityAvailability( host.capability, DEVICECONTROL::CDeviceAvailability( DEVICECONTROL::DEVICE_AVAILABILITY_AVAILABLE ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WIIM */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
