/*
 *  devicecontrolpluginHOMEASSISTANT: Device control backend compatible with Home Assistant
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

#ifndef GUCEF_WEB_CWEBJSON_H
#include "gucefWEB_CWebJson.h"
#define GUCEF_WEB_CWEBJSON_H
#endif /* GUCEF_WEB_CWEBJSON_H ? */

#include "devicecontrolpluginHOMEASSISTANT_CHomeAssistantBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace HOMEASSISTANT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CHomeAssistantBackend::TypeName = "homeassistant";
const char* CHomeAssistantBackend::DefaultIgnoredDomains = "automation,script,scene,zone,person,sun,update,tts,stt,conversation,"
                                                           "event,todo,weather,timer,counter,schedule,input_boolean,input_number,"
                                                           "input_text,input_select,input_datetime,input_button,device_tracker";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using namespace DEVICECONTROL;

CORE::CString
Text( const CORE::CDataNode& object, const char* name )
{GUCEF_TRACE;
    const CORE::CVariant& value = object.GetAttributeValue( name );
    if ( value.IsNULLOrEmpty() || value.IsNULL() )
        return CORE::CString::Empty;
    return value.AsString();
}

/*-------------------------------------------------------------------------*/

/** The text without the white space around it, line ends included: a token file usually ends with a line end */
CORE::CString
TrimWhiteSpace( const CORE::CString& text )
{GUCEF_TRACE;
    std::string value( text.C_String() );
    std::string::size_type first = value.find_first_not_of( " \t\r\n" );
    if ( std::string::npos == first )
        return CORE::CString::Empty;
    std::string::size_type last = value.find_last_not_of( " \t\r\n" );
    return CORE::CString( value.substr( first, last - first + 1 ).c_str() );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
ParseDomains( const CORE::CString& list )
{GUCEF_TRACE;
    CORE::CString::StringSet domains;
    CORE::CString::StringVector items = list.ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString item = TrimWhiteSpace( items[ i ] );
        if ( !item.IsNULLOrEmpty() )
            domains.insert( item );
    }
    return domains;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHomeAssistantBackend::CHomeAssistantBackend( void )
    : DEVICECONTROL::CDeviceBackendBase()
    , CORE::CObserver()
    , m_url()
    , m_tokenFile()
    , m_caBundlePath()
    , m_reconnectMinMs( 1000 )
    , m_reconnectMaxMs( 30000 )
    , m_pingIntervalMs( 30000 )
    , m_pongTimeoutMs( 10000 )
    , m_refreshDelayMs( 500 )
    , m_socket( GUCEF_NULL )
    , m_mirror()
    , m_capabilities()
    , m_entityToCapability()
    , m_calls()
    , m_fetching( false )
    , m_authenticated( false )
    , m_authRefused( false )
    , m_mirrored( false )
    , m_nextId( 1 )
    , m_reconnectDelayMs( 1000 )
    , m_reconnectAtMs( 0 )
    , m_nextPingAtMs( 0 )
    , m_pongDueAtMs( 0 )
    , m_pingId( 0 )
    , m_refreshAtMs( 0 )
{GUCEF_TRACE;
    for ( UInt32 i=0; i<FETCH_COUNT; ++i )
    {
        m_fetchIds[ i ] = 0;
        m_fetchDone[ i ] = false;
    }
}

/*-------------------------------------------------------------------------*/

CHomeAssistantBackend::~CHomeAssistantBackend()
{GUCEF_TRACE;
    Stop();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHomeAssistantBackend::GetType( void ) const
{GUCEF_TRACE;
    return TypeName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHomeAssistantBackend::GetClassTypeName( void ) const
{GUCEF_TRACE;
    static const CORE::CString typeName = "GUCEF::DEVICECONTROLPLUGIN::HOMEASSISTANT::CHomeAssistantBackend";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CHomeAssistantBackend::AsLockable( void ) const
{GUCEF_TRACE;
    return CORE::CObserver::AsLockable();
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CHomeAssistantBackend::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;
    return CORE::CObserver::Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CHomeAssistantBackend::Unlock( void ) const
{GUCEF_TRACE;
    return CORE::CObserver::Unlock();
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantBackend::OnConfigure( const DEVICECONTROL::CDeviceBackendSettings& settings, CORE::CString& error )
{GUCEF_TRACE;
    if ( SettingsVersion != settings.settingsVersion )
    {
        error = "settingsVersion " + CORE::UInt32ToString( settings.settingsVersion ) + " is not known, this backend takes version " + CORE::UInt32ToString( SettingsVersion );
        return false;
    }
    CORE::CString url = settings.GetSetting( "url" );
    if ( 0 != url.HasSubstr( "ws://" ) && 0 != url.HasSubstr( "wss://" ) )
    {
        error = "the setting url is to be a ws:// or wss:// address, such as ws://homeassistant.local:8123/api/websocket";
        return false;
    }
    CORE::CString tokenFile = settings.GetSetting( "tokenFile" );
    if ( tokenFile.IsNULLOrEmpty() )
    {
        error = "the setting tokenFile is needed: a file with a long-lived access token";
        return false;
    }
    m_url = url;
    m_tokenFile = tokenFile;
    m_caBundlePath = settings.GetSetting( "caBundlePath" );
    m_reconnectMinMs = settings.GetSettingAsUInt32( "reconnectMinMs", 1000 );
    m_reconnectMaxMs = settings.GetSettingAsUInt32( "reconnectMaxMs", 30000 );
    if ( m_reconnectMaxMs < m_reconnectMinMs )
        m_reconnectMaxMs = m_reconnectMinMs;
    m_pingIntervalMs = settings.GetSettingAsUInt32( "pingIntervalMs", 30000 );
    m_pongTimeoutMs = settings.GetSettingAsUInt32( "pongTimeoutMs", 10000 );
    m_refreshDelayMs = settings.GetSettingAsUInt32( "refreshDelayMs", 500 );
    m_mirror.SetBackendName( settings.name );
    m_mirror.SetIgnoredDomains( ParseDomains( settings.GetSetting( "ignoreDomains", DefaultIgnoredDomains ) ) );
    m_mirror.SetIgnoredEntities( ParseDomains( settings.GetSetting( "ignoreEntities" ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantBackend::OnBackendThreadStart( void )
{GUCEF_TRACE;
    m_socket = GUCEF_NEW WEB::CWebSocketClient( GetPulseGenerator() );
    m_socket->SetMaxMessageSize( 64 * 1024 * 1024 );
    if ( !m_caBundlePath.IsNULLOrEmpty() )
    {
        COMCORE::CTlsSettings tls = m_socket->GetTlsSettings();
        tls.SetCaBundlePath( m_caBundlePath );
        m_socket->SetTlsSettings( tls );
    }
    SubscribeTo( m_socket );
    m_reconnectDelayMs = m_reconnectMinMs;
    Connect();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnBackendThreadStop( void )
{GUCEF_TRACE;
    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_socket )
    {
        m_socket->Disconnect();
        GUCEF_DELETE m_socket;
        m_socket = GUCEF_NULL;
    }
    std::map< UInt32, DEVICECONTROL::CDeviceCommandHandlePtr >::iterator i = m_calls.begin();
    while ( i != m_calls.end() )
    {
        (*i).second->Fail( "the backend stopped" );
        ++i;
    }
    m_calls.clear();
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::Connect( void )
{GUCEF_TRACE;
    m_authenticated = false;
    m_fetching = false;
    m_reconnectAtMs = 0;
    m_pongDueAtMs = 0;
    if ( m_authRefused )
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_FAILED, "Home Assistant refused the access token; trying again" );
    else
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, m_url );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": connecting to " + m_url );
    if ( !m_socket->Connect( m_url ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": cannot connect to " + m_url );
        ScheduleReconnect();
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::ScheduleReconnect( void )
{GUCEF_TRACE;
    UInt32 delay = m_authRefused ? m_reconnectMaxMs : m_reconnectDelayMs;
    m_reconnectAtMs = DEVICECONTROL::GetDeviceControlTickInMs() + delay;
    m_reconnectDelayMs = m_reconnectDelayMs * 2 > m_reconnectMaxMs ? m_reconnectMaxMs : m_reconnectDelayMs * 2;
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantBackend::Send( CORE::CDataNode& message )
{GUCEF_TRACE;
    CORE::CString text;
    if ( GUCEF_NULL == m_socket || !WEB::CWebJson::ToText( message, text ) )
        return false;
    return m_socket->SendText( text );
}

/*-------------------------------------------------------------------------*/

UInt32
CHomeAssistantBackend::SendCommand( const char* type )
{GUCEF_TRACE;
    CORE::CDataNode message( GUCEF_DATATYPE_OBJECT );
    UInt32 id = m_nextId++;
    message.SetAttribute( "id", id );
    message.SetAttribute( "type", CORE::CString( type ) );
    return Send( message ) ? id : 0;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::StartFetch( void )
{GUCEF_TRACE;
    static const char* const commands[ FETCH_COUNT ] = { "config/area_registry/list", "config/floor_registry/list",
                                                         "config/device_registry/list", "config/entity_registry/list",
                                                         "get_states" };
    m_fetching = true;
    m_refreshAtMs = 0;
    for ( UInt32 i=0; i<FETCH_COUNT; ++i )
    {
        m_fetchDone[ i ] = false;
        m_fetchIds[ i ] = SendCommand( commands[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;
    if ( notifier != m_socket )
        return;
    if ( WEB::CWebSocketClient::TextMessageEvent == eventId && GUCEF_NULL != eventData )
    {
        OnMessage( static_cast< WEB::TWebSocketTextMessageEventData* >( eventData )->GetData().text );
    }
    else
    if ( WEB::CWebSocketClient::ErrorEvent == eventId && GUCEF_NULL != eventData )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": " + static_cast< CORE::TCloneableString* >( eventData )->GetData() );
    }
    else
    if ( WEB::CWebSocketClient::ClosedEvent == eventId )
    {
        OnConnectionLost( "the connection to Home Assistant closed" );
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnConnectionLost( const CORE::CString& reason )
{GUCEF_TRACE;
    m_authenticated = false;
    m_fetching = false;
    m_pongDueAtMs = 0;
    std::map< UInt32, DEVICECONTROL::CDeviceCommandHandlePtr >::iterator i = m_calls.begin();
    while ( i != m_calls.end() )
    {
        (*i).second->Fail( reason + " before it answered" );
        ++i;
    }
    m_calls.clear();
    m_heldEvents.clear();
    SetAllAvailability( DEVICECONTROL::CDeviceAvailability( DEVICECONTROL::DEVICE_AVAILABILITY_UNAVAILABLE, "no connection to Home Assistant" ) );
    if ( !m_authRefused )
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, reason + "; connecting again" );
    ScheduleReconnect();
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnMessage( const CORE::CString& text )
{GUCEF_TRACE;
    CORE::CDataNode message;
    if ( !WEB::CWebJson::FromText( text, message ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": a message that is no JSON was ignored" );
        return;
    }
    // a server may batch messages in an array
    if ( GUCEF_DATATYPE_ARRAY == message.GetNodeType() )
    {
        const CORE::CDataNode* entry = message.GetFirstChild();
        while ( GUCEF_NULL != entry )
        {
            CORE::CString entryText;
            if ( WEB::CWebJson::ToText( *entry, entryText ) )
                OnMessage( entryText );
            entry = entry->GetNext();
        }
        return;
    }

    CORE::CString type = Text( message, "type" );
    if ( "auth_required" == type )
    {
        CORE::CString token;
        if ( CORE::LoadTextFileAsString( m_tokenFile, token ) )
            token = TrimWhiteSpace( token );
        if ( token.IsNULLOrEmpty() )
        {
            m_authRefused = true;
            SetStatus( DEVICECONTROL::DEVICE_BACKEND_FAILED, "the token file " + m_tokenFile + " cannot be read or is empty" );
            m_socket->Close();
            return;
        }
        CORE::CDataNode auth( GUCEF_DATATYPE_OBJECT );
        auth.SetAttribute( "type", CORE::CString( "auth" ) );
        auth.SetAttribute( "access_token", token );
        Send( auth );
        return;
    }
    if ( "auth_ok" == type )
    {
        m_authenticated = true;
        m_authRefused = false;
        m_reconnectDelayMs = m_reconnectMinMs;
        m_nextPingAtMs = DEVICECONTROL::GetDeviceControlTickInMs() + m_pingIntervalMs;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": signed in to Home Assistant " + Text( message, "ha_version" ) );

        static const char* const events[] = { "state_changed", "device_registry_updated", "entity_registry_updated",
                                              "area_registry_updated", "floor_registry_updated", GUCEF_NULL };
        for ( UInt32 i=0; GUCEF_NULL != events[ i ]; ++i )
        {
            CORE::CDataNode subscribe( GUCEF_DATATYPE_OBJECT );
            subscribe.SetAttribute( "id", m_nextId++ );
            subscribe.SetAttribute( "type", CORE::CString( "subscribe_events" ) );
            subscribe.SetAttribute( "event_type", CORE::CString( events[ i ] ) );
            Send( subscribe );
        }
        StartFetch();
        return;
    }
    if ( "auth_invalid" == type )
    {
        m_authRefused = true;
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_FAILED, "Home Assistant refused the access token: " + Text( message, "message" ) );
        m_socket->Close();
        return;
    }
    if ( "result" == type )
    {
        OnResult( message.GetAttributeValue( "id" ).AsUInt32( 0 ), message );
        return;
    }
    if ( "event" == type )
    {
        const CORE::CDataNode* event = message.FindChild( "event" );
        if ( GUCEF_NULL != event )
            OnEvent( *event );
        return;
    }
    if ( "pong" == type )
    {
        if ( message.GetAttributeValue( "id" ).AsUInt32( 0 ) == m_pingId )
            m_pongDueAtMs = 0;
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnResult( UInt32 id, const CORE::CDataNode& message )
{GUCEF_TRACE;
    bool success = message.GetAttributeValue( "success" ).AsBool( false );
    const CORE::CDataNode* result = message.FindChild( "result" );

    std::map< UInt32, DEVICECONTROL::CDeviceCommandHandlePtr >::iterator call = m_calls.find( id );
    if ( call != m_calls.end() )
    {
        DEVICECONTROL::CDeviceCommandHandlePtr handle = (*call).second;
        m_calls.erase( call );
        if ( !success )
        {
            CORE::CString error = "Home Assistant refused it";
            const CORE::CDataNode* errorNode = message.FindChild( "error" );
            if ( GUCEF_NULL != errorNode )
                error += ": " + Text( *errorNode, "message" );
            handle->Fail( error );
            ReleaseHeldEvents( handle->GetCommand().capabilityId );
            return;
        }
        CORE::CString contextId;
        const CORE::CDataNode* context = GUCEF_NULL != result ? result->FindChild( "context" ) : GUCEF_NULL;
        if ( GUCEF_NULL != context )
            contextId = Text( *context, "id" );
        TCapabilityMap::iterator entry = m_capabilities.find( handle->GetCommand().capabilityId );
        DEVICECONTROL::CIBackendCapability* capability = entry != m_capabilities.end() ? ToBackendCapability( (*entry).second.capability ) : GUCEF_NULL;
        if ( GUCEF_NULL != capability )
            capability->OnCommandAccepted( handle, contextId );
        else
            handle->Confirm( "backend" );
        ReleaseHeldEvents( handle->GetCommand().capabilityId );
        return;
    }

    for ( UInt32 i=0; i<FETCH_COUNT; ++i )
    {
        if ( !m_fetching || m_fetchIds[ i ] != id || m_fetchDone[ i ] )
            continue;
        m_fetchDone[ i ] = true;
        if ( success && GUCEF_NULL != result )
        {
            switch ( i )
            {
                case FETCH_AREAS: m_mirror.TakeAreas( *result ); break;
                case FETCH_FLOORS: m_mirror.TakeFloors( *result ); break;
                case FETCH_DEVICES: m_mirror.TakeDevices( *result ); break;
                case FETCH_ENTITIES: m_mirror.TakeEntities( *result ); break;
                default: m_mirror.TakeStates( *result ); break;
            }
        }
        else
        if ( FETCH_FLOORS != i )
        {
            // floors exist only in newer versions of Home Assistant; the rest is needed
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": a registry list failed, the mirror may be incomplete" );
        }

        bool all = true;
        for ( UInt32 f=0; f<FETCH_COUNT; ++f )
            all = all && m_fetchDone[ f ];
        if ( all )
        {
            m_fetching = false;
            Reconcile();
            m_mirrored = true;
            SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTED, m_url );
        }
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnEvent( const CORE::CDataNode& event )
{GUCEF_TRACE;
    CORE::CString eventType = Text( event, "event_type" );
    if ( "state_changed" != eventType )
    {
        // a registry changed: read the registries again once the changes settle
        if ( 0 == m_refreshAtMs )
            m_refreshAtMs = DEVICECONTROL::GetDeviceControlTickInMs() + m_refreshDelayMs;
        return;
    }

    const CORE::CDataNode* data = event.FindChild( "data" );
    if ( GUCEF_NULL == data )
        return;
    CORE::CString entityId = Text( *data, "entity_id" );
    const CORE::CDataNode* newState = data->FindChild( "new_state" );
    if ( GUCEF_NULL != newState && GUCEF_DATATYPE_OBJECT != newState->GetNodeType() )
        newState = GUCEF_NULL;
    bool wasKnown = GUCEF_NULL != m_mirror.GetState( entityId );
    m_mirror.TakeState( entityId, newState );

    std::map< CORE::CString, CORE::CString >::iterator capabilityId = m_entityToCapability.find( entityId );
    if ( GUCEF_NULL == newState || ( capabilityId == m_entityToCapability.end() && !wasKnown ) )
    {
        // an entity came or went: the device tree changes. A registry change that is still to be read (an entity id
        // that changed, for one) shows as an entity that goes and one that comes: the refresh sorts that out
        if ( m_fetching || 0 != m_refreshAtMs || !m_mirrored )
            return;
        if ( m_mirror.IsMirrored( entityId ) || capabilityId != m_entityToCapability.end() )
            Reconcile();
        return;
    }
    if ( capabilityId == m_entityToCapability.end() )
        return;
    TCapabilityMap::iterator entry = m_capabilities.find( (*capabilityId).second );
    if ( entry == m_capabilities.end() )
        return;

    // Home Assistant sends the state changes a service call makes before the result that names its context: held
    // until the result is in, the change is attributed to the command that made it
    if ( IsCallInFlight( (*capabilityId).second ) )
    {
        m_heldEvents.push_back( std::pair< CORE::CString, CORE::CDataNode >( (*capabilityId).second, event ) );
        return;
    }

    DEVICECONTROL::CDeviceStateCause cause;
    const CORE::CDataNode* context = event.FindChild( "context" );
    if ( GUCEF_NULL == context )
        context = newState->FindChild( "context" );
    if ( GUCEF_NULL != context )
    {
        cause.backendContextId = Text( *context, "id" );
        cause.backendParentContextId = Text( *context, "parent_id" );
        cause.backendUserId = Text( *context, "user_id" );
    }
    ApplyState( (*entry).second, true, cause );
}

/*-------------------------------------------------------------------------*/

DEVICECONTROL::CICapabilityPtr
CHomeAssistantBackend::CreateCapability( const CHomeAssistantMirror::CCapabilityPlan& plan )
{GUCEF_TRACE;
    const CORE::CString& type = plan.description.type;
    if ( DEVICECONTROL::CCapabilityTypeNames::MediaPlayer == type )
        return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CMediaPlayerCapability( plan.description ) );
    if ( DEVICECONTROL::CCapabilityTypeNames::Light == type )
        return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CLightCapability( plan.description ) );
    if ( DEVICECONTROL::CCapabilityTypeNames::Switch == type )
        return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CSwitchCapability( plan.description ) );
    if ( DEVICECONTROL::CCapabilityTypeNames::Sensor == type )
        return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CSensorCapability( plan.description ) );
    if ( DEVICECONTROL::CCapabilityTypeNames::BinarySensor == type )
        return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CBinarySensorCapability( plan.description ) );
    return DEVICECONTROL::CICapabilityPtr( GUCEF_NEW DEVICECONTROL::CRawCapability( plan.description ) );
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::Reconcile( void )
{GUCEF_TRACE;
    CHomeAssistantMirror::TDevicePlanMap plan;
    m_mirror.BuildPlan( plan );

    // devices that are gone
    CORE::CString::StringVector deviceIds;
    GetDeviceIds( deviceIds );
    for ( size_t i=0; i<deviceIds.size(); ++i )
    {
        if ( plan.find( deviceIds[ i ] ) == plan.end() )
            UnregisterDevice( deviceIds[ i ] );
    }

    TCapabilityMap capabilities;
    m_entityToCapability.clear();
    CHomeAssistantMirror::TDevicePlanMap::iterator p = plan.begin();
    while ( p != plan.end() )
    {
        CHomeAssistantMirror::CDevicePlan& devicePlan = (*p).second;
        DEVICECONTROL::CDevicePtr device = GetOwnDevice( devicePlan.info.deviceId );
        bool isNew = device.IsNULL();
        if ( isNew )
            device = DEVICECONTROL::CDevicePtr( GUCEF_NEW DEVICECONTROL::CDevice( devicePlan.info ) );
        else
            UpdateDeviceInfo( device, devicePlan.info );

        // capabilities of the device that are gone
        DEVICECONTROL::TCapabilityVector current;
        device->GetCapabilities( current );
        for ( size_t c=0; c<current.size(); ++c )
        {
            bool planned = false;
            for ( size_t n=0; n<devicePlan.capabilities.size() && !planned; ++n )
                planned = devicePlan.capabilities[ n ].description.capabilityId == current[ c ]->GetCapabilityId();
            if ( !planned )
                RemoveDeviceCapability( device, current[ c ]->GetCapabilityId() );
        }

        for ( size_t n=0; n<devicePlan.capabilities.size(); ++n )
        {
            const CHomeAssistantMirror::CCapabilityPlan& capabilityPlan = devicePlan.capabilities[ n ];
            DEVICECONTROL::CICapabilityPtr capability = device->GetCapability( capabilityPlan.description.capabilityId );
            if ( capability.IsNULL() || capability->GetType() != capabilityPlan.description.type )
            {
                capability = CreateCapability( capabilityPlan );
                if ( isNew )
                    device->SetCapability( capability );
                else
                    SetDeviceCapability( device, capability );
            }
            else
            {
                // renamed, another entity id, another device class: the permanent id stays
                if ( ToBackendCapability( capability )->SetDescription( capabilityPlan.description ) )
                    SetDeviceCapability( device, capability );
            }
            CCapabilityEntry entry;
            entry.capability = capability;
            entry.deviceId = devicePlan.info.deviceId;
            entry.entityId = capabilityPlan.entityId;
            entry.domain = capabilityPlan.description.type;
            capabilities[ capabilityPlan.description.capabilityId ] = entry;
            m_entityToCapability[ capabilityPlan.entityId ] = capabilityPlan.description.capabilityId;
        }

        if ( isNew )
        {
            // the state goes in before the device is seen
            for ( size_t n=0; n<devicePlan.capabilities.size(); ++n )
                ApplyState( capabilities[ devicePlan.capabilities[ n ].description.capabilityId ], false, DEVICECONTROL::CDeviceStateCause() );
            RegisterDevice( device );
        }
        ++p;
    }
    m_capabilities = capabilities;
    ApplyAllStates();
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::ApplyAllStates( void )
{GUCEF_TRACE;
    TCapabilityMap::iterator i = m_capabilities.begin();
    while ( i != m_capabilities.end() )
    {
        ApplyState( (*i).second, true, DEVICECONTROL::CDeviceStateCause() );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::ApplyState( const CCapabilityEntry& entry, bool notify, const DEVICECONTROL::CDeviceStateCause& givenCause )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    const CHomeAssistantMirror::CEntityState* state = m_mirror.GetState( entry.entityId );
    if ( GUCEF_NULL == state )
    {
        SetCapabilityAvailability( entry.capability, CDeviceAvailability( DEVICE_AVAILABILITY_UNAVAILABLE, "Home Assistant has no state for it" ) );
        return;
    }

    CDeviceStateChange change;
    change.deviceId = entry.deviceId;
    change.capabilityId = entry.capability->GetCapabilityId();
    change.capabilityType = entry.domain;
    change.cause = givenCause;
    change.changedAt = state->lastChanged;
    entry.capability->GetStateAsDataNode( change.oldState );

    CICapability* capability = const_cast< CICapability* >( entry.capability.GetPointerAlways() );
    bool changed = false;
    if ( CCapabilityTypeNames::MediaPlayer == entry.domain )
    {
        CMediaPlayerState typed;
        CHomeAssistantMirror::ToMediaPlayerState( *state, typed );
        changed = static_cast< CMediaPlayerCapability* >( capability )->UpdateState( typed, state->state, state->attributes, state->lastChanged, change.cause );
    }
    else
    if ( CCapabilityTypeNames::Light == entry.domain )
    {
        CLightState typed;
        CHomeAssistantMirror::ToLightState( *state, typed );
        changed = static_cast< CLightCapability* >( capability )->UpdateState( typed, state->state, state->attributes, state->lastChanged, change.cause );
    }
    else
    if ( CCapabilityTypeNames::Switch == entry.domain )
    {
        CSwitchState typed;
        CHomeAssistantMirror::ToSwitchState( *state, typed );
        changed = static_cast< CSwitchCapability* >( capability )->UpdateState( typed, state->state, state->attributes, state->lastChanged, change.cause );
    }
    else
    if ( CCapabilityTypeNames::Sensor == entry.domain )
    {
        CSensorState typed;
        CHomeAssistantMirror::ToSensorState( *state, typed );
        changed = static_cast< CSensorCapability* >( capability )->UpdateState( typed, state->state, state->attributes, state->lastChanged, change.cause );
    }
    else
    if ( CCapabilityTypeNames::BinarySensor == entry.domain )
    {
        CBinarySensorState typed;
        CHomeAssistantMirror::ToBinarySensorState( *state, typed );
        changed = static_cast< CBinarySensorCapability* >( capability )->UpdateState( typed, state->state, state->attributes, state->lastChanged, change.cause );
    }
    else
    {
        changed = ToBackendCapability( entry.capability )->SetRawState( state->state, state->attributes, state->lastChanged );
    }

    SetCapabilityAvailability( entry.capability, CHomeAssistantMirror::ToAvailability( *state ) );

    if ( changed && notify )
    {
        entry.capability->GetStateAsDataNode( change.newState );
        NotifyStateChanged( change );
    }
}

/*-------------------------------------------------------------------------*/

bool
CHomeAssistantBackend::IsCallInFlight( const CORE::CString& capabilityId ) const
{GUCEF_TRACE;
    std::map< UInt32, DEVICECONTROL::CDeviceCommandHandlePtr >::const_iterator i = m_calls.begin();
    while ( i != m_calls.end() )
    {
        if ( (*i).second->GetCommand().capabilityId == capabilityId )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::ReleaseHeldEvents( const CORE::CString& capabilityId )
{GUCEF_TRACE;
    if ( IsCallInFlight( capabilityId ) )
        return;
    std::vector< CORE::CDataNode > events;
    std::vector< std::pair< CORE::CString, CORE::CDataNode > >::iterator i = m_heldEvents.begin();
    while ( i != m_heldEvents.end() )
    {
        if ( (*i).first == capabilityId )
        {
            events.push_back( (*i).second );
            i = m_heldEvents.erase( i );
        }
        else
            ++i;
    }
    for ( size_t e=0; e<events.size(); ++e )
        OnEvent( events[ e ] );
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnCommand( const DEVICECONTROL::CDeviceCommandHandlePtr& command )
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceCommandHandlePtr handle( command );
    const DEVICECONTROL::CDeviceCommand& details = handle->GetCommand();
    TCapabilityMap::iterator entry = m_capabilities.find( details.capabilityId );
    if ( entry == m_capabilities.end() )
    {
        handle->Fail( "Home Assistant no longer has this device" );
        return;
    }
    if ( !m_authenticated )
    {
        handle->Fail( "there is no connection to Home Assistant" );
        return;
    }

    CORE::CDataNode message( GUCEF_DATATYPE_OBJECT );
    UInt32 id = m_nextId++;
    message.SetAttribute( "id", id );
    message.SetAttribute( "type", CORE::CString( "call_service" ) );
    message.SetAttribute( "domain", (*entry).second.domain );
    message.SetAttribute( "service", details.command );
    CORE::CDataNode serviceData( details.params );
    serviceData.SetName( "service_data" );
    serviceData.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( "volume_mute" == details.command )
    {
        const CORE::CVariant& muted = details.params.GetAttributeValue( "is_volume_muted" );
        serviceData.SetAttribute( "is_volume_muted", muted.IsBoolean() ? muted.AsBool() : "true" == muted.AsString() );
    }
    message.AddChild( serviceData );
    CORE::CDataNode* target = message.AddChild( "target", GUCEF_DATATYPE_OBJECT );
    target->SetAttribute( "entity_id", (*entry).second.entityId );

    if ( !Send( message ) )
    {
        handle->Fail( "the command could not be sent to Home Assistant" );
        return;
    }
    m_calls[ id ] = handle;
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnHousekeeping( void )
{GUCEF_TRACE;
    UInt64 now = DEVICECONTROL::GetDeviceControlTickInMs();
    if ( 0 != m_reconnectAtMs && now >= m_reconnectAtMs && GUCEF_NULL != m_socket )
    {
        if ( WEB::CWebSocketClient::STATE_DISCONNECTED == m_socket->GetState() )
            Connect();
        return;
    }
    if ( !m_authenticated )
        return;
    if ( 0 != m_pongDueAtMs && now >= m_pongDueAtMs )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "HomeAssistantBackend " + GetName() + ": no answer to a ping, connecting again" );
        m_pongDueAtMs = 0;
        m_socket->Disconnect();
        OnConnectionLost( "Home Assistant did not answer a ping" );
        return;
    }
    if ( 0 != m_pingIntervalMs && now >= m_nextPingAtMs && 0 == m_pongDueAtMs )
    {
        m_pingId = SendCommand( "ping" );
        m_pongDueAtMs = now + m_pongTimeoutMs;
        m_nextPingAtMs = now + m_pingIntervalMs;
    }
    if ( 0 != m_refreshAtMs && now >= m_refreshAtMs && !m_fetching )
        StartFetch();
}

/*-------------------------------------------------------------------------*/

void
CHomeAssistantBackend::OnRecoveredFromStall( void )
{GUCEF_TRACE;
    if ( m_authenticated && m_mirrored )
        ApplyAllStates();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace HOMEASSISTANT */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
