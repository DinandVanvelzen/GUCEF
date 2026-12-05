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

#ifndef GUCEF_DEVICECONTROLPLUGIN_WIIM_CWIIMBACKEND_H
#define GUCEF_DEVICECONTROLPLUGIN_WIIM_CWIIMBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>
#include <vector>

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#include "gucefDEVICECONTROL_CDeviceBackendBase.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H
#include "devicecontrolpluginWIIM_CLinkPlayProtocol.h"
#define GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_WIIM_CLINKPLAYPROTOCOL_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A device backend for WiiM (LinkPlay) streamers, reached directly over their local HTTP API; no Home Assistant in
 *  between. Every configured host is one device with one media_player capability: play, pause, stop, next, previous,
 *  volume, mute and the source, where the sources are the inputs of the device and its presets (selecting a preset
 *  plays it). Backend type "wiim". Settings (settingsVersion 1):
 *
 *    hosts               comma separated host or host:port of the streamers                        required
 *    scheme              https (current firmware) or http                                          https
 *    caBundlePath        a PEM file with the certificate of a streamer, or the authority that      optional
 *                        signed it: the certificate is verified against it
 *    tlsServerName       the name the certificate is verified for; the hosts are then IPv4         optional
 *                        addresses the connection is made to
 *    allowUnverifiedTls  true: HTTPS without verifying the certificate. A WiiM presents a          false
 *                        self-signed certificate that names no host of the network, so this is
 *                        what works without caBundlePath; for a closed network only. Every
 *                        connection logs a warning then
 *    pollIntervalMs      how often the playback state is asked                                     3000
 *    infoIntervalMs      how often the name, inputs and presets are asked                          60000
 *    requestTimeoutMs    the longest a request may take                                            5000
 *
 *  A device registers once it has answered, with the id "<name>:<uuid of the device>", so it keeps its id when its
 *  address changes. It stays registered while it does not answer and reads as unavailable then. One request per device
 *  is outstanding at a time; commands go before the polling. A command is confirmed by the state the next poll shows.
 */
class CWiimBackend : public DEVICECONTROL::CDeviceBackendBase
{
    public:

    static const char* TypeName;                    /**< "wiim" */
    static const UInt32 SettingsVersion = 1;

    CWiimBackend( void );

    virtual ~CWiimBackend();

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnConfigure( const DEVICECONTROL::CDeviceBackendSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnBackendThreadStart( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnBackendThreadStop( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnCommand( const DEVICECONTROL::CDeviceCommandHandlePtr& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnHousekeeping( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnRecoveredFromStall( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum ERequest
    {
        REQUEST_NONE = 0    ,
        REQUEST_DEVICE      ,       /**< getStatusEx */
        REQUEST_PRESETS     ,       /**< getPresetInfo */
        REQUEST_PLAYER      ,       /**< getPlayerStatusEx */
        REQUEST_META        ,       /**< getMetaInfo */
        REQUEST_COMMAND
    };

    /** One configured streamer; only the backend thread uses it */
    class CHost
    {
        public:

        CORE::CString address;                          /**< host or host:port as configured */
        CLinkPlayProtocol::CDeviceStatus device;
        CLinkPlayProtocol::TPresetVector presets;
        CLinkPlayProtocol::CPlayerStatus player;
        bool haveDevice;
        bool havePlayer;
        CORE::CString activePreset;                     /**< the preset selected last, while the device plays over the network */

        DEVICECONTROL::CDevicePtr registered;
        DEVICECONTROL::CICapabilityPtr capability;
        CORE::CString deviceId;
        CORE::CString capabilityId;

        ERequest request;
        CORE::CFutureResult* inFlight;
        DEVICECONTROL::CDeviceCommandHandlePtr command;     /**< of a REQUEST_COMMAND */
        CORE::CString presetSource;                         /**< of a REQUEST_COMMAND that plays a preset */
        std::deque< DEVICECONTROL::CDeviceCommandHandlePtr > commands;
        bool answered;                                  /**< whether the last request got an answer */
        bool tried;                                     /**< whether it was asked at least once */
        CORE::CString lastError;
        bool presetsDue;
        bool metaDue;
        UInt64 nextPlayerAtMs;
        UInt64 nextDeviceAtMs;
        CORE::CString pendingContextId;                 /**< of the command the next change of state comes from */

        CHost( void );
    };
    typedef std::vector< CHost* > THostVector;

    void Clear( void );
    void Drive( CHost& host, UInt64 now );
    bool Send( CHost& host, ERequest request, const CORE::CString& command );
    void OnAnswer( CHost& host, bool answered, int statusCode, const CORE::CString& body, const CORE::CString& error );
    void OnCommandAnswer( CHost& host, bool accepted, const CORE::CString& error );
    void OnUnreachable( CHost& host, const CORE::CString& error );
    void ApplyState( CHost& host );
    void RegisterHost( CHost& host );
    void UnregisterHost( CHost& host );
    void UpdateBackendStatus( void );
    CHost* FindHost( const CORE::CString& capabilityId );
    bool ToDeviceCommand( const CHost& host, const DEVICECONTROL::CDeviceCommand& command, CORE::CString& deviceCommand,
                          CORE::CString& presetSource, CORE::CString& error ) const;

    // settings
    CORE::CString::StringVector m_addresses;
    CORE::CString m_scheme;
    CORE::CString m_caBundlePath;
    CORE::CString m_tlsServerName;
    bool m_allowUnverifiedTls;
    UInt32 m_pollIntervalMs;
    UInt32 m_infoIntervalMs;
    UInt32 m_requestTimeoutMs;

    // the backend thread only
    WEB::CHTTPClient* m_client;
    THostVector m_hosts;
    UInt32 m_nextContext;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WIIM */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROLPLUGIN_WIIM_CWIIMBACKEND_H ? */
