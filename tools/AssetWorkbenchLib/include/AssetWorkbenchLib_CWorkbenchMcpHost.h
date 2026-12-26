/*
 *  AssetWorkbenchLib: the MCP server of the workbench with its transports, the session tools and the asset tools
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H
#define ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSET_H
#include "gucefASSETSTORE_CAssetToolSet.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSET_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H
#include "gucefASSETSTORE_CAssetToolsAuditAnnotator.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H
#include "AssetWorkbenchLib_CWorkbenchToolSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM { class CMcpTcpTransport; }
namespace WEB { class CMcpStreamableHttpTransport; class CMcpHttpTransportSettings; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchAutomationInbox;
class CWorkbenchStoreConnection;
class CIWorkbenchSessionHost;

/**
 *  The MCP server of a workbench: owns the COM::CMcpServer (on the pulse generator of the main thread, tools on its pool), its
 *  transports (stdio, TCP and streamable HTTP on loopback with a token file), the session tools (CWorkbenchToolSet) and, while an asset store service
 *  is there, the asset tools of that service (ASSETSTORE::CAssetToolSet) in the same server, with one access policy over both
 *  (CWorkbenchToolsAccessPolicy). Both hosts of the workbench use it: the GUI with Agent access and the headless host.
 *
 *  The service: SetService() names it (the local one, or the remote one a CWorkbenchStoreConnection gives); with a connection
 *  attached, ServiceReadyEvent switches to the remote service and ServiceLostEvent back to the local one. A switch takes both
 *  tool sets out (the calls inside end, those waiting in the inbox answer backend-unavailable) and registers them again on the new
 *  service; clients are told that the list of tools changed. A channel that closes gives up the seat of the session.
 *
 *  A host with a person at the workbench gives the person's decisions with SetSessionHost(): they hold for every tool set
 *  this registers. ToolSetsReleasingEvent is raised before the tool sets are taken out, so that whoever holds calls of them
 *  lets go first.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchMcpHost : public CORE::CObservingNotifier
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchMcpHost > TEventCallback;

    static const CORE::CEvent ToolSetsReleasingEvent;      /**< no data */

    static void RegisterEvents( void );

    class ASSETWORKBENCHLIB_PUBLIC_CPP SSettings
    {
        public:

        CORE::CString serverName;                       /**< "gucef-asset-workbench" */
        CWorkbenchToolRuntime::SSettings session;
        ASSETSTORE::CAssetToolSetSettings tools;
        bool fixedExposure;                             /**< 'exposure' is in force instead of an exposure file */
        ASSETSTORE::CAssetToolsExposure exposure;
        CORE::CString threadPoolName;                   /**< "AssetWorkbench.Mcp": the pool the server runs the calls on */
        UInt32 workerThreads;                           /**< 4: a call that is not answered yet keeps its thread, the others need one of their own */

        SSettings( void );
    };

    /** 'inbox' runs on the main thread and is not owned; empty pulse generator: that of CCoreGlobal */
    CWorkbenchMcpHost( CWorkbenchAutomationInbox& inbox, const SSettings& settings, CORE::PulseGeneratorPtr pulseGenerator = CORE::PulseGeneratorPtr() );

    virtual ~CWorkbenchMcpHost() GUCEF_VIRTUAL_OVERRIDE;

    /** Standard input and output carry MCP; before Start() */
    bool AddStdioTransport( CORE::CString& error );

    /** TCP on 127.0.0.1, 'port' 0 picks a free one, a token from the owner-only token file is required; before Start() */
    bool AddTcpTransport( UInt16 port, const CORE::CString& tokenFile, CORE::CString& error );

    /** The port the TCP transport listens on, 0 without one */
    UInt16 GetTcpPort( void ) const;

    /**
     *  Streamable HTTP on 127.0.0.1 at "/mcp" with the bearer token of the owner-only token file (made at the first start),
     *  'port' 0 picks a free one; before Start()
     */
    bool AddHttpTransport( UInt16 port, const CORE::CString& tokenFile, CORE::CString& error );

    /**
     *  Streamable HTTP with the settings given: the address, the path, the Host names accepted and, with a certificate
     *  and key, TLS. Another address than a loopback one is served with TLS only. The bearer token is that of the
     *  owner-only token file (made at the first start), 'tokenLabel' names the principal; before Start()
     */
    bool AddHttpTransport( const WEB::CMcpHttpTransportSettings& settings, const CORE::CString& tokenFile,
                           const CORE::CString& tokenLabel, CORE::CString& error );

    /** The port the HTTP transport listens on, 0 without one */
    UInt16 GetHttpPort( void ) const;

    /** The person at the workbench (not owned, GUCEF_NULL for none): the turn rules and the confirmations */
    void SetSessionHost( CIWorkbenchSessionHost* host, ASSETSTORE::CIAssetToolConfirmation* confirmation );

    /** Reads the exposure file again and tells the clients that the list of tools changed */
    void ReloadExposure( void );

    /** Registers the tool sets and starts the transports; false with the reason */
    bool Start( CORE::CString& error );

    void Stop( void );

    bool IsStarted( void ) const;

    /** The asset store service the tools work on; null for none (the session tools stay, asset_open answers backend-unavailable) */
    void SetService( const ASSETSTORE::TAssetStoreServicePtr& service );

    /** The tool roots in force, mounted by the host of the workbench; the tool sets of a started server are registered again */
    void SetToolRoots( const ASSETSTORE::TAssetToolRootVector& roots );

    const ASSETSTORE::TAssetStoreServicePtr& GetService( void ) const;

    /** Follows the remote service of the connection (not owned, GUCEF_NULL detaches); 'localService' is used while it has none */
    void AttachStoreConnection( CWorkbenchStoreConnection* connection, const ASSETSTORE::TAssetStoreServicePtr& localService );

    COM::CMcpServer& GetServer( void );

    CWorkbenchToolSet* GetToolSet( void ) const;

    ASSETSTORE::CAssetToolSet* GetAssetToolSet( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchMcpHost( const CWorkbenchMcpHost& src );
    CWorkbenchMcpHost& operator=( const CWorkbenchMcpHost& src );

    bool RegisterToolSets( CORE::CString& error );
    void ApplySessionHost( void );
    void UnregisterToolSets( void );

    void OnServiceReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnServiceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChannelClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnExposureTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void AnnounceSessionToolsChanged( void );

    CWorkbenchAutomationInbox& m_inbox;
    SSettings m_settings;
    COM::CMcpServer m_server;
    ASSETSTORE::TAssetStoreServicePtr m_service;
    ASSETSTORE::TAssetStoreServicePtr m_localService;
    CWorkbenchStoreConnection* m_connection;
    CWorkbenchToolSet* m_toolSet;
    ASSETSTORE::CAssetToolSet* m_assetToolSet;
    ASSETSTORE::CAssetToolsAuditAnnotator* m_audit;     /**< with the asset tools when the settings name an audit file */
    COM::CMcpTcpTransport* m_tcp;
    WEB::CMcpStreamableHttpTransport* m_http;
    CIWorkbenchSessionHost* m_sessionHost;
    ASSETSTORE::CIAssetToolConfirmation* m_confirmation;
    bool m_started;
    CORE::CTimer m_exposureTimer;                       /**< the session tools read the exposure file again when it changed */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H ? */
