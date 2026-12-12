/*
 *  gucefMcpDevices: MCP server with tools that list and control the devices of a home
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

#ifndef GUCEF_MCPDEVICES_CDEVICESSERVICE_H
#define GUCEF_MCPDEVICES_CDEVICESSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpDevices {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the service runs: where it listens, who it lets in, which Home Assistant it mirrors, which WiiM streamers it controls and which Russound controller */
struct SDevicesServiceSettings
{
    typedef GUCEF::CORE::CString CString;

    static const char* DefaultListen;           /**< "127.0.0.1:38795" */
    static const char* DefaultCommandTypes;     /**< "light,switch,media_player" */
    static const char* TokenLabel;              /**< "devices": the principal of the token is "bearer:devices" */
    static const char* BackendName;             /**< "ha": the prefix of the ids of the devices of Home Assistant */
    static const char* WiimBackendName;         /**< "wiim": the prefix of the ids of the WiiM streamers */
    static const char* RussoundBackendName;     /**< "russound": the prefix of the ids of the zones of the Russound controller */

    CString listen;                             /**< ADDRESS:PORT; port 0 takes a free one */
    bool allowNonLoopback;                      /**< plain HTTP on an address other machines reach */
    CString::StringVector allowedHosts;         /**< host names clients reach the server by, besides localhost */
    CString tokenFile;                          /**< the bearer token clients present */
    CString tokenFileMode;                      /**< owner-only (made when missing) or mounted-secret */
    CString tlsCert;
    CString tlsKey;
    CString homeAssistantUrl;                   /**< ws:// or wss:// address of its WebSocket API; empty: no Home Assistant */
    CString homeAssistantTokenFile;             /**< a long-lived access token of Home Assistant */
    CString homeAssistantCaFile;                /**< for wss://: the authorities to trust; empty: those of the system */
    CString homeAssistantIgnore;                /**< entities Home Assistant leaves to another backend, see the setting ignoreEntities */
    CString wiimHosts;                          /**< comma separated host[:port] of WiiM streamers controlled directly; empty: none */
    CString wiimScheme;                         /**< https (default) or http */
    CString wiimCaFile;                         /**< the certificate of the streamers or its authority, PEM */
    CString wiimTlsServerName;                  /**< the name their certificate is verified for; the hosts are then IPv4 addresses */
    bool wiimAllowUnverifiedTls;                /**< HTTPS to the streamers without verifying their self-signed certificate */
    CString russoundHost;                       /**< host name or IPv4 address of the serial-to-TCP bridge of the Russound controller; empty: none */
    GUCEF::UInt16 russoundPort;                        /**< the TCP port of that bridge */
    GUCEF::UInt16 russoundControllers;                 /**< controllers chained on the RNET bus, 1 to 6 */
    GUCEF::UInt16 russoundZonesPerController;          /**< zones of a controller, 1 to 8 */
    CString russoundZoneNames;                  /**< comma separated zone names, controller 1 first; empty: the defaults of the backend */
    CString russoundSourceNames;                /**< comma separated source names in the order of the source numbers; empty: the defaults */
    CString::StringSet commandTypes;            /**< the capability types that take commands; the others can only be looked at */

    SDevicesServiceSettings( void );

    /** Sets commandTypes from a comma separated list; false when it names nothing */
    bool SetCommandTypes( const CString& list );

    /** Whether the settings can work; the reason when not */
    bool IsUsable( CString& problem ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  The device tools (devices_list, device_get, device_command of gucefDEVICECONTROL) over streamable HTTP with a
 *  bearer token, for the devices of one Home Assistant, WiiM streamers and a Russound controller that are controlled directly. A streamer both
 *  know is one device when Home Assistant is told to leave it to the WiiM backend (homeAssistantIgnore, such as
 *  "linkplay").
 *
 *  Every client with the token is one caller to the device access policy: it may see every device and command the
 *  capabilities of commandTypes. Who of the people behind a client may use the tools is up to that client.
 *  The service starts also when Home Assistant cannot be reached; the backend keeps trying, and the devices appear
 *  when it gets in.
 */
class CDevicesService
{
    public:

    explicit CDevicesService( GUCEF::CORE::PulseGeneratorPtr pulseGenerator = GUCEF::CORE::PulseGeneratorPtr() );

    ~CDevicesService();

    /** Loads the JSON codec, the sha1 codec of the WebSocket handshake, the Home Assistant backend plugin and, when they are there, the WiiM and Russound backend plugins */
    static bool LoadPlugins( GUCEF::CORE::CString& problem );

    /** Plugins, backend, access policy, tools and transport; false with the reason when something does not work */
    bool Start( const SDevicesServiceSettings& settings, GUCEF::CORE::CString& problem );

    void Stop( void );

    /** The port the transport listens on, 0 when it does not */
    GUCEF::UInt16 GetBoundPort( void ) const;

    GUCEF::COM::CMcpServer& GetServer( void );

    private:

    CDevicesService( const CDevicesService& src );                 /**< not implemented */
    CDevicesService& operator=( const CDevicesService& src );      /**< not implemented */

    bool MakeTransport( const SDevicesServiceSettings& settings, GUCEF::CORE::CString& problem );

    GUCEF::COM::CMcpServer m_server;
    GUCEF::COM::CIMcpTransportPtr m_transport;
    bool m_backendAdded;
    bool m_wiimBackendAdded;
    bool m_russoundBackendAdded;
    bool m_toolsRegistered;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpDevices */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPDEVICES_CDEVICESSERVICE_H ? */
