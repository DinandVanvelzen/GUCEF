/*
 *  AssetWorkbenchLib: the MCP host of a workbench that runs without a window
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#define ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H
#include "AssetWorkbenchLib_CWorkbenchToolRoots.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H
#include "AssetWorkbenchLib_CWorkbenchMcpHost.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchShell;
class CWorkbenchAutomation;
class CWorkbenchAutomationInbox;

/**
 *  Serves the session of a workbench without a window to one agent: owns the facade (CWorkbenchAutomation) and its inbox on the
 *  pulse generator of the main thread, and a CWorkbenchMcpHost with one transport: stdio, TCP on loopback with a token file, or
 *  streamable HTTP with TLS and a bearer token (https).
 *  The host follows the store of the workbench: the remote service of its store connection while one is connected, the service
 *  of this process otherwise. A run that was asked to work on a remote store (SSettings::remoteStore) never uses the service of
 *  this process: while the remote one is not connected the asset tools are not offered.
 *
 *  What the agent may do comes from an exposure file (SSettings::tools.exposureFile, format GUCEF.AssetTools.McpExposure),
 *  or, without one, from the groups of SSettings::groups with the closed defaults for everything else. The tool roots of
 *  SSettings::tools (upload folders with their licence class) are mounted while the host runs.
 *
 *  For TCP and HTTPS an endpoint file (<stateDir>/mcp-endpoint.json: transport, host, port, tokenFile; for HTTPS also url and
 *  caFile) tells the launcher of the agent where to connect; it is removed when the host stops.
 *
 *  HTTPS needs a certificate and its private key and is bound to 127.0.0.1 unless another address is asked for, which needs the
 *  host names clients use. There is no variant without TLS.
 *  The token file stays for the owner only and the token is never logged.
 * The requests are audited to <stateDir>/audit/mcp/audit.jsonl (ASSETSTORE::CAssetToolsAuditAnnotator,
 *  host "headless") while the asset tools are registered. For stdio the standard output carries MCP only, from the start of the transport.
 *
 *  Pacing: Update() on every pulse says whether the session is active (a call in flight, a command run by the inbox, the shell
 *  busy with an asset) or was so within idleAfterMs. GetPulseIntervalMs() is what the main loop waits between pulses: the
 *  normal interval while active, 1000 / idlePulseHz while idle, so a process that serves no one costs next to no processor
 *  time. IsShutdownRequested() turns true when the server asks to stop (standard input closed, a transport that cannot go on).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchHeadlessHost : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchHeadlessHost > TEventCallback;

    static const CORE::CString TransportStdio;     /**< "stdio" */
    static const CORE::CString TransportTcp;       /**< "tcp" */
    static const CORE::CString TransportHttps;     /**< "https" */
    static const CORE::CString EndpointFileName;   /**< "mcp-endpoint.json" */

    class ASSETWORKBENCHLIB_PUBLIC_CPP SSettings
    {
        public:

        CORE::CString transport;                /**< TransportStdio, TransportTcp or TransportHttps */
        UInt16 port;                            /**< TCP and HTTPS: 0 picks a free port */
        CORE::CString tokenFile;                /**< TCP and HTTPS: empty is <stateDir>/mcp-token */
        CORE::CString tlsCertificateFile;       /**< HTTPS: the certificate chain (PEM) */
        CORE::CString tlsKeyFile;               /**< HTTPS: the private key of the certificate (PEM) */
        CORE::CString tlsCaFile;                /**< HTTPS: the CA certificate clients trust, named in the endpoint file */
        CORE::CString bindAddress;              /**< HTTPS: the IPv4 address served, empty is 127.0.0.1 */
        CORE::CString::StringVector allowedHosts; /**< HTTPS: the host names a request may name; empty: those of loopback */
        CORE::CString stateDir;                 /**< the endpoint file and the default token file: $APPDATADIR$/AssetWorkbench/headless */
        CORE::CString::StringSet groups;        /**< without an exposure file: the write groups enabled (session, rig, anim, publish, store, catalog, convert, author) */
        CORE::CString profile;                  /**< the tool profile (ASSETSTORE::CAssetToolsProfile); empty: that of the exposure file */
        ASSETSTORE::CAssetToolSetSettings tools; /**< the exposure file, the roots and the limits of the section "AssetToolSet" */
        bool remoteStore;                       /**< the run works on a remote store only */
        UInt32 idlePulseHz;                     /**< the pulses per second while idle: 10 */
        UInt32 activePulseIntervalMs;           /**< the wait between pulses while active: 4 */
        UInt32 idleAfterMs;                     /**< idle once nothing happened for this long: 2000 */

        SSettings( void );
    };

    /** Parses "stdio", "tcp", "tcp:<port>", "https" or "https:<port>"; false for anything else */
    static bool ParseTransport( const CORE::CString& spec, CORE::CString& transport, UInt16& port );

    /** Parses a list of groups separated by commas ("session,rig,anim"; "none" for none); false for an unknown group */
    static bool ParseGroups( const CORE::CString& list, CORE::CString::StringSet& groups );

    /**
     *  Whether the transport settings go together (a usage error otherwise, with the reason): HTTPS has a certificate and
     *  a key; the TLS, address and host settings go with HTTPS only; another address than a loopback one needs allowed
     *  host names
     */
    static bool CheckTransportSettings( const SSettings& settings, CORE::CString& problem );

    /** The exposure of a run without an exposure file: the groups, the profile, the closed defaults for the rest */
    static ASSETSTORE::CAssetToolsExposure MakeExposure( const CORE::CString::StringSet& groups );

    /** 'shell' is not owned and has to be there until Stop() */
    CWorkbenchHeadlessHost( CWorkbenchShell& shell, const SSettings& settings );

    virtual ~CWorkbenchHeadlessHost() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the facade, the inbox and the MCP host and starts the transport; false with the reason */
    bool Start( CORE::CString& error );

    /** Stops the transport, takes the tools out and removes the endpoint file */
    void Stop( void );

    bool IsStarted( void ) const;

    bool IsShutdownRequested( void ) const;

    /** On every pulse of the main thread: true while the session is active */
    bool Update( void );

    bool IsActive( void ) const;

    UInt32 GetPulseIntervalMs( void ) const;

    /** The port the TCP transport listens on, 0 without one */
    UInt16 GetTcpPort( void ) const;

    /** The port the HTTPS transport listens on, 0 without one */
    UInt16 GetHttpsPort( void ) const;

    /** The URL the HTTPS transport is reached at by the name clients use, empty without one */
    CORE::CString GetHttpsUrl( void ) const;

    /** The agent task profile written, empty without one */

    /** The endpoint file written for TCP and HTTPS, empty without one */
    const CORE::CString& GetEndpointFile( void ) const;

    CWorkbenchMcpHost* GetMcpHost( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchHeadlessHost( const CWorkbenchHeadlessHost& src );
    CWorkbenchHeadlessHost& operator=( const CWorkbenchHeadlessHost& src );

    void OnShutdownRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool AddHttpsTransport( CORE::CString& error );
    bool WriteEndpointFile( CORE::CString& error );

    CWorkbenchShell& m_shell;
    SSettings m_settings;
    CWorkbenchToolRoots m_roots;
    CWorkbenchAutomation* m_automation;
    CWorkbenchAutomationInbox* m_inbox;
    CWorkbenchMcpHost* m_host;
    CORE::CString m_endpointFile;
    bool m_started;
    bool m_shutdownRequested;
    bool m_active;
    UInt32 m_lastExecuted;
    UInt64 m_lastActivityMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H ? */
