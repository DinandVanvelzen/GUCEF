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

#ifndef GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H
#define GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_WEB_CWEBSOCKETCLIENT_H
#include "gucefWEB_CWebSocketClient.h"
#define GUCEF_WEB_CWEBSOCKETCLIENT_H
#endif /* GUCEF_WEB_CWEBSOCKETCLIENT_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#include "gucefDEVICECONTROL_CDeviceBackendBase.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H
#include "devicecontrolpluginHOMEASSISTANT_CHomeAssistantMirror.h"
#define GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTMIRROR_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A device backend that mirrors the devices of a Home Assistant instance over its WebSocket API and carries out
 *  their commands as service calls. Backend type "homeassistant". Settings (settingsVersion 1):
 *
 *    url              ws://host:8123/api/websocket or wss://...                     required
 *    tokenFile        file holding a long-lived access token, read at every connect required
 *    caBundlePath     CA certificates (PEM) for a wss:// server with its own CA        optional
 *    ignoreDomains    comma separated entity domains not to mirror                     optional, see DefaultIgnoredDomains
 *    ignoreEntities   comma separated entities not to mirror, for devices another      optional
 *                     backend serves: entity ids, <integration>:<unique id> or a whole
 *                     integration (see CHomeAssistantMirror::SetIgnoredEntities())
 *    reconnectMinMs, reconnectMaxMs   the back-off between connection attempts         1000, 30000
 *    pingIntervalMs, pongTimeoutMs    liveness of the connection                       30000, 10000
 *    refreshDelayMs   wait after a registry change before the registries are read again 500
 *
 *  The devices stay registered while the connection is down; they read as unavailable until it is back.
 */
class CHomeAssistantBackend : public DEVICECONTROL::CDeviceBackendBase ,
                              public CORE::CObserver
{
    public:

    static const char* TypeName;                    /**< "homeassistant" */
    static const char* DefaultIgnoredDomains;
    static const UInt32 SettingsVersion = 1;

    CHomeAssistantBackend( void );

    virtual ~CHomeAssistantBackend();

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Both the thread and the observer bring a lock: the observer lock guards the events */
    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnConfigure( const DEVICECONTROL::CDeviceBackendSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnBackendThreadStart( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnBackendThreadStop( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnCommand( const DEVICECONTROL::CDeviceCommandHandlePtr& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnHousekeeping( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnRecoveredFromStall( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EFetch
    {
        FETCH_AREAS = 0 ,
        FETCH_FLOORS    ,
        FETCH_DEVICES   ,
        FETCH_ENTITIES  ,
        FETCH_STATES    ,
        FETCH_COUNT
    };

    class CCapabilityEntry
    {
        public:

        DEVICECONTROL::CICapabilityPtr capability;
        CORE::CString deviceId;
        CORE::CString entityId;
        CORE::CString domain;
    };
    typedef std::map< CORE::CString, CCapabilityEntry > TCapabilityMap;      /**< by capability id */

    void Connect( void );
    void ScheduleReconnect( void );
    void OnMessage( const CORE::CString& text );
    void OnConnectionLost( const CORE::CString& reason );
    bool Send( CORE::CDataNode& message );
    UInt32 SendCommand( const char* type );
    void StartFetch( void );
    void OnResult( UInt32 id, const CORE::CDataNode& message );
    void OnEvent( const CORE::CDataNode& event );
    void Reconcile( void );
    DEVICECONTROL::CICapabilityPtr CreateCapability( const CHomeAssistantMirror::CCapabilityPlan& plan );
    void ApplyState( const CCapabilityEntry& entry, bool notify, const DEVICECONTROL::CDeviceStateCause& cause );
    void ApplyAllStates( void );

    /** Whether a call_service for the capability waits for its result */
    bool IsCallInFlight( const CORE::CString& capabilityId ) const;

    /** Handles the state changes held for the capability while its call was in flight */
    void ReleaseHeldEvents( const CORE::CString& capabilityId );

    // settings
    CORE::CString m_url;
    CORE::CString m_tokenFile;
    CORE::CString m_caBundlePath;
    UInt32 m_reconnectMinMs;
    UInt32 m_reconnectMaxMs;
    UInt32 m_pingIntervalMs;
    UInt32 m_pongTimeoutMs;
    UInt32 m_refreshDelayMs;

    // the backend thread only
    WEB::CWebSocketClient* m_socket;
    CHomeAssistantMirror m_mirror;
    TCapabilityMap m_capabilities;
    std::map< CORE::CString, CORE::CString > m_entityToCapability;
    std::map< UInt32, DEVICECONTROL::CDeviceCommandHandlePtr > m_calls;
    std::vector< std::pair< CORE::CString, CORE::CDataNode > > m_heldEvents;    /**< capability id, event */
    UInt32 m_fetchIds[ FETCH_COUNT ];
    bool m_fetchDone[ FETCH_COUNT ];
    bool m_fetching;
    bool m_authenticated;
    bool m_authRefused;
    bool m_mirrored;
    UInt32 m_nextId;
    UInt32 m_reconnectDelayMs;
    UInt64 m_reconnectAtMs;
    UInt64 m_nextPingAtMs;
    UInt64 m_pongDueAtMs;
    UInt32 m_pingId;
    UInt64 m_refreshAtMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace HOMEASSISTANT */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H ? */
