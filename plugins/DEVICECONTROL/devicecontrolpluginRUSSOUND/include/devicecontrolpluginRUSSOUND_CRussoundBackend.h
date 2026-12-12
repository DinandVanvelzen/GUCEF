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

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>
#include <vector>

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"
#define GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#endif /* GUCEF_COMCORE_CTCPCLIENTSOCKET_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#include "gucefDEVICECONTROL_CDeviceBackendBase.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H
#include "devicecontrolpluginRUSSOUND_CRnetProtocol.h"
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRNETPROTOCOL_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A device backend for Russound multi-zone controllers (CAM6.6 and relatives) that speaks RNET over a TCP connection
 *  to a serial-to-TCP bridge that passes the bytes of the controller's RS-232 port (19200 8N1) through. Backend type
 *  "russound". Settings (settingsVersion 1):
 *
 *    host                 host name or IPv4 address of the bridge                                    required
 *    port                 TCP port of the bridge                                                     required
 *    controllers          number of controllers chained on the RNET bus, 1..6                        1
 *    zonesPerController   zones of a controller, 1..8                                                6
 *    zoneNames            comma separated names of the zones, controller 1 first; the zones          "Zone <n>"
 *                         beyond the list are called "Zone <n>"
 *    sourceNames          comma separated names of the sources, in the order of the source           "Source 1".."Source 6"
 *                         numbers of the controller, 1..8 of them
 *    model                the model reported for the devices                                         CAM6.6
 *    reconnectMinMs, reconnectMaxMs   the back-off between connection attempts                       1000, 30000
 *    connectTimeoutMs     the longest a connection attempt may take                                  5000
 *    pollIntervalMs       how often every zone is asked for its state, besides the status messages   10000
 *                         the controller sends by itself; 0 asks at connect only
 *    responseTimeoutMs    a connection whose controller has not answered a request in this time      5000
 *                         is dropped and made again
 *
 *  Every controller is a device with a connectivity binary sensor; every zone is a device of its own, a sub-device of
 *  its controller, with a media_player capability that takes turn_on, turn_off, volume_set, volume_mute and
 *  select_source. The zone devices exist once the controller has answered for the zone, so a zone the controller does
 *  not have never shows. Bass, treble, balance and loudness are in the raw state attributes of the media player
 *  (read only). RNET has no mute state: the mute of this backend is volume 0, and unmuting restores the volume from
 *  before the mute. A command is confirmed by the status message that shows the new state; the zone is asked for its
 *  state shortly after a command, for a controller that does not report changes unasked. The devices stay registered
 *  while the connection is down and read as unavailable then.
 */
class GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_EXPORT_CPP CRussoundBackend : public DEVICECONTROL::CDeviceBackendBase ,
                                                                    public CORE::CObserver
{
    public:

    static const char* TypeName;                    /**< "russound" */
    static const UInt32 SettingsVersion = 1;

    CRussoundBackend( void );

    virtual ~CRussoundBackend();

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

    enum EConnection
    {
        CONNECTION_IDLE = 0 ,       /**< not connected, a new attempt is scheduled */
        CONNECTION_CONNECTING   ,
        CONNECTION_CONNECTED
    };

    /** The controller side of a zone; only the backend thread uses it */
    class CZone
    {
        public:

        UInt8 controller;                               /**< 0 based */
        UInt8 zone;                                     /**< 0 based */
        CORE::CString name;
        bool haveInfo;                                  /**< the controller has told the full state at least once */
        bool power;
        UInt8 source;
        UInt8 volume;                                   /**< 0..50 */
        UInt8 bass;
        UInt8 treble;
        UInt8 balance;
        bool loudness;
        UInt8 volumeBeforeMute;                         /**< 0 when there is none */

        DEVICECONTROL::CDevicePtr registered;
        DEVICECONTROL::CICapabilityPtr capability;
        CORE::CString deviceId;
        CORE::CString capabilityId;
        CORE::CString pendingContextId;                 /**< of the command the next change of state comes from */
        std::vector< DEVICECONTROL::CDeviceCommandHandlePtr > pending;
        UInt64 refreshAtMs;                             /**< when the zone is asked for its state after a command, 0 for none */
        bool queued;                                    /**< a request for its state waits to be sent */
        bool answered;                                  /**< the controller has sent a status of it on this connection */

        CZone( void );
    };

    class CController
    {
        public:

        UInt8 index;                                    /**< 0 based */
        DEVICECONTROL::CDevicePtr registered;
        DEVICECONTROL::CICapabilityPtr sensor;
        CORE::CString deviceId;
        CORE::CString sensorId;

        CController( void );
    };

    void Clear( void );
    void Connect( void );
    void ScheduleReconnect( void );
    void OnConnected( void );
    void OnConnectionLost( const CORE::CString& reason );
    void OnData( const void* data, size_t size );
    void OnFrame( const CRnetFrame& frame );
    void ApplyUpdate( CZone& zone, const CRnetZoneUpdate& update );
    void ApplyState( CZone& zone );
    void ToMediaPlayerState( const CZone& zone, DEVICECONTROL::CMediaPlayerState& typed, CORE::CString& rawState, CORE::CDataNode& rawAttributes ) const;
    void RegisterController( CController& controller );
    void RegisterZone( CZone& zone );
    void SetControllerOnline( CController& controller, bool online );
    void QueueRequest( CZone& zone );
    void QueuePollRound( void );
    bool Send( const TRnetBytes& wire );
    void UpdateBackendStatus( void );
    CZone* FindZone( const CORE::CString& capabilityId );
    CZone* GetZone( UInt8 controller, UInt8 zone );
    bool ToWire( CZone& zone, const DEVICECONTROL::CDeviceCommand& command, TRnetBytes& wire, CORE::CString& error );

    // settings
    CORE::CString m_host;
    UInt16 m_port;
    UInt32 m_controllerCount;
    UInt32 m_zonesPerController;
    CORE::CString::StringVector m_zoneNames;
    CORE::CString::StringVector m_sourceNames;
    CORE::CString m_model;
    UInt32 m_reconnectMinMs;
    UInt32 m_reconnectMaxMs;
    UInt32 m_connectTimeoutMs;
    UInt32 m_pollIntervalMs;
    UInt32 m_responseTimeoutMs;

    // the backend thread only
    COMCORE::CTCPClientSocket* m_socket;
    EConnection m_connection;
    CRnetFrameParser m_parser;
    std::vector< CZone* > m_zones;
    std::vector< CController* > m_controllers;
    std::deque< CZone* > m_requests;
    UInt32 m_reconnectDelayMs;
    UInt64 m_reconnectAtMs;
    UInt64 m_connectStartedAtMs;
    UInt64 m_nextPollAtMs;
    UInt64 m_nextRequestAtMs;
    UInt64 m_waitingSinceMs;                            /**< a request is out that the controller has not answered with anything; 0 for none */
    UInt32 m_answeredZones;
    UInt32 m_nextContext;
    CORE::CString m_lastError;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RUSSOUND */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H ? */
