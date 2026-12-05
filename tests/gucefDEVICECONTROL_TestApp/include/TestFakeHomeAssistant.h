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

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#include <set>

#include <vector>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_WEB_CWEBSOCKETSERVER_H
#include "gucefWEB_CWebSocketServer.h"
#define GUCEF_WEB_CWEBSOCKETSERVER_H
#endif /* GUCEF_WEB_CWEBSOCKETSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Home Assistant for the tests: its WebSocket API on 127.0.0.1 with the parts the device control backend uses.
 *  Sign in with a token; the area, floor, device and entity registries and the states can be listed; events can be
 *  subscribed to; call_service changes the state the way the real services do and sends state_changed with the
 *  context of the call before the result, as Home Assistant does. The server runs on a thread of its own, so a test
 *  may wait for a command that the server answers; every method may be called from the test thread.
 */
class CFakeHomeAssistant : public GUCEF::CORE::CObserver
{
    public:

    typedef GUCEF::CORE::CString CString;
    typedef GUCEF::CORE::CDataNode CDataNode;

    static const char* Token;               /**< the token the server takes unless SetToken() says otherwise */

    CFakeHomeAssistant( void );

    virtual ~CFakeHomeAssistant();

    bool Start( void );

    void Stop( void );

    /** ws://127.0.0.1:<port>/api/websocket */
    CString GetUrl( void ) const;

    void SetToken( const CString& token );

    /** Whether config/floor_registry/list exists, as in versions of Home Assistant that know floors */
    void SetFloorsSupported( bool supported );

    /** Whether pings are answered */
    void SetAnswerPings( bool answer );

    /**
     *  The home of the tests:
     *    floor "Ground floor" with the areas "Living room" and "Kitchen"
     *    device "Living room streamer" with media_player.living_room_streamer (unique id)
     *    device "Kitchen ceiling" with light.kitchen_ceiling (unique id, dimmable, color temperature)
     *    device "Coffee plug" with switch.coffee_machine, sensor.coffee_machine_power and a diagnostic sensor
     *    device "Front door sensor" with binary_sensor.front_door
     *    a disabled device with sensor.old_thing, automation.morning (an ignored domain)
     *    the zones of a Russound multi-room amplifier as configured in YAML (russound_rnet): media_player.zone_1
     *    and media_player.zone_2, without unique id, registry entry or device
     *    sensor.outside_temperature, a template sensor without unique id
     */
    void SeedHome( void );

    void AddFloor( const CString& floorId, const CString& name );
    void AddArea( const CString& areaId, const CString& name, const CString& floorId );
    void AddDevice( const CString& deviceId, const CString& name, const CString& manufacturer, const CString& model,
                    const CString& areaId, const CString& disabledBy = CString::Empty );

    /** An entity of the entity registry; its state is set with SetState() */
    void AddRegistryEntity( const CString& entityId, const CString& uniqueId, const CString& platform, const CString& deviceId,
                            const CString& name = CString::Empty, const CString& entityCategory = CString::Empty );

    /**
     *  Sets the state of an entity as an integration does: with push, subscribers get state_changed with a context
     *  of its own (no user), as for a change made outside of the API. The attributes are an object node
     */
    void SetState( const CString& entityId, const CString& state, const CDataNode& attributes, bool push = true );

    /** Takes the entity away: its registry entry with entity_registry_updated, its state with state_changed */
    void RemoveEntity( const CString& entityId );

    /** Gives an entity another entity id, as a rename in the user interface does */
    void RenameEntity( const CString& entityId, const CString& newEntityId );

    /** Renames a device (name_by_user) with device_registry_updated */
    void RenameDevice( const CString& deviceId, const CString& name );

    /** A service call for the entity fails with an error of Home Assistant */
    void SetFailing( const CString& entityId, bool failing );

    /** A service call for the entity succeeds but the state does not change, as for a device that does not respond */
    void SetSilent( const CString& entityId, bool silent );

    /** Closes the connections of the clients */
    void DropConnections( void );

    GUCEF::UInt32 GetSignedInCount( void ) const;
    GUCEF::UInt32 GetAuthFailureCount( void ) const;
    GUCEF::UInt32 GetServiceCallCount( void ) const;
    GUCEF::UInt32 GetPingCount( void ) const;
    GUCEF::UInt32 GetFetchCount( void ) const;            /**< how often get_states was asked */

    /** The last call_service: domain, service, target entity, service data and the context id of the answer */
    bool GetLastServiceCall( CString& domain, CString& service, CString& entityId, CDataNode& serviceData, CString& contextId ) const;

    CString GetStateText( const CString& entityId ) const;

    /** The user id of the token, as Home Assistant puts it in the context of a call */
    static const char* UserId;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier                 ,
                           const GUCEF::CORE::CEvent& eventId               ,
                           GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CRunner : public GUCEF::MT::CActiveObject
    {
        public:

        CRunner( CFakeHomeAssistant& owner );
        virtual ~CRunner();
        virtual const GUCEF::MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

        protected:

        virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

        private:

        CFakeHomeAssistant& m_owner;
    };

    struct SFloor { CString floorId; CString name; };
    struct SArea { CString areaId; CString name; CString floorId; };
    struct SDevice { CString deviceId; CString name; CString nameByUser; CString manufacturer; CString model; CString areaId; CString disabledBy; };
    struct SEntity { CString entityId; CString uniqueId; CString platform; CString deviceId; CString name; CString entityCategory; };
    struct SState { CString state; CDataNode attributes; CString lastChanged; CString contextId; CString parentId; CString userId; };
    struct SConnection { bool authenticated; std::map< CString, GUCEF::UInt32 > subscriptions; };
    struct SOutbound { GUCEF::WEB::TWebSocketConnectionPtr connection; CString eventType; CString text; bool close; };

    typedef std::map< GUCEF::WEB::TWebSocketConnectionPtr, SConnection > TConnectionMap;

    void Process( void );
    void OnText( const GUCEF::WEB::TWebSocketConnectionPtr& connection, const CString& text );
    void HandleCommand( const GUCEF::WEB::TWebSocketConnectionPtr& connection, SConnection& state, const CDataNode& message );
    void CallService( const GUCEF::WEB::TWebSocketConnectionPtr& connection, GUCEF::UInt32 id, const CDataNode& message );
    bool ApplyService( const CString& domain, const CString& service, const CDataNode& data, SState& state, CString& error );

    void Reply( const GUCEF::WEB::TWebSocketConnectionPtr& connection, const CDataNode& message );
    void ReplyResult( const GUCEF::WEB::TWebSocketConnectionPtr& connection, GUCEF::UInt32 id, const CDataNode* result );
    void ReplyError( const GUCEF::WEB::TWebSocketConnectionPtr& connection, GUCEF::UInt32 id, const CString& code, const CString& text );
    void QueueEvent( const CString& eventType, const CDataNode& event );
    void QueueStateChanged( const CString& entityId, const SState* oldState, const SState* newState );
    void StateToNode( const CString& entityId, const SState& state, CDataNode& node ) const;
    CString NewContextId( void );

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::WEB::CWebSocketServer* m_server;
    CRunner* m_runner;
    GUCEF::UInt16 m_port;

    CString m_token;
    bool m_floorsSupported;
    bool m_answerPings;
    std::vector< SFloor > m_floors;
    std::vector< SArea > m_areas;
    std::vector< SDevice > m_devices;
    std::map< CString, SEntity > m_entities;
    std::map< CString, SState > m_states;
    std::set< CString > m_failing;
    std::set< CString > m_silent;
    TConnectionMap m_connections;
    std::vector< SOutbound > m_outbound;
    bool m_dropRequested;

    GUCEF::UInt32 m_signedIn;
    GUCEF::UInt32 m_authFailures;
    GUCEF::UInt32 m_serviceCalls;
    GUCEF::UInt32 m_pings;
    GUCEF::UInt32 m_fetches;
    GUCEF::UInt32 m_nextContext;
    CString m_lastDomain;
    CString m_lastService;
    CString m_lastEntityId;
    CDataNode m_lastServiceData;
    CString m_lastContextId;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H ? */
