/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CCOM_H
#include "CCom.h"      /* header for the main communication manager */
#define GUCEF_COMCORE_CCOM_H
#endif /* GUCEF_COMCORE_CCOM_H ? */

#ifndef CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"
#define CTCPCLIENTSOCKET_H
#endif /* CTCPCLIENTSOCKET_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#include "CTCPServerSocket.h"
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H
#endif /* GUCEF_COMCORE_CTCPSERVERSOCKET_H ? */

#ifndef GUCEF_COMCORE_CPING_H
#include "CPing.h"
#define GUCEF_COMCORE_CPING_H
#endif /* GUCEF_COMCORE_CPING_H ? */

#ifndef GUCEF_COMCORE_CUDPMASTERSOCKET_H
#include "CUDPMasterSocket.h"
#define GUCEF_COMCORE_CUDPMASTERSOCKET_H
#endif /* GUCEF_COMCORE_CUDPMASTERSOCKET_H ? */

#ifndef GUCEF_COMCORE_CUDPCHANNEL_H
#include "CUDPChannel.h"
#define GUCEF_COMCORE_CUDPCHANNEL_H
#endif /* GUCEF_COMCORE_CUDPCHANNEL_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H */

#ifndef GUCEF_COMCORE_CPINGTASKCONSUMER_H
#include "gucefCOMCORE_CPingTaskConsumer.h"
#define GUCEF_COMCORE_CPINGTASKCONSUMER_H
#endif /* GUCEF_COMCORE_CPINGTASKCONSUMER_H ? */

#ifndef GUCEF_COMCORE_CDNSCACHEREFRESHTASKCONSUMER_H
#include "gucefCOMCORE_CDnsCacheRefreshTaskConsumer.h"
#define GUCEF_COMCORE_CDNSCACHEREFRESHTASKCONSUMER_H
#endif /* GUCEF_COMCORE_CDNSCACHEREFRESHTASKCONSUMER_H ? */

#ifndef GUCEF_COMCORE_CDISCOVERYMANAGER_H
#include "gucefCOMCORE_CDiscoveryManager.h"
#define GUCEF_COMCORE_CDISCOVERYMANAGER_H
#endif /* GUCEF_COMCORE_CDISCOVERYMANAGER_H ? */

#ifndef GUCEF_COMCORE_CGEOLOCATIONLOOKUPSERVICE_H
#include "gucefCOMCORE_CGeoLocationLookupService.h"
#define GUCEF_COMCORE_CGEOLOCATIONLOOKUPSERVICE_H
#endif /* GUCEF_COMCORE_CGEOLOCATIONLOOKUPSERVICE_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_COMCORE_CTLSCLIENTCONNECTION_H
#include "gucefCOMCORE_CTlsClientConnection.h"
#define GUCEF_COMCORE_CTLSCLIENTCONNECTION_H
#endif /* GUCEF_COMCORE_CTLSCLIENTCONNECTION_H ? */

#ifndef GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#include "gucefCOMCORE_COpenSslTlsProvider.h"
#define GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#endif /* GUCEF_COMCORE_COPENSSLTLSPROVIDER_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
#ifndef GUCEF_COMCORE_CSECURETRANSPORTTLSPROVIDER_H
#include "osx/gucefCOMCORE_CSecureTransportTlsProvider.h"
#define GUCEF_COMCORE_CSECURETRANSPORTTLSPROVIDER_H
#endif /* GUCEF_COMCORE_CSECURETRANSPORTTLSPROVIDER_H ? */
#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ? */

#ifndef GUCEF_COMCORE_CDATABASECLIENTOPERATION_H
#include "gucefCOMCORE_CDatabaseClientOperation.h"
#define GUCEF_COMCORE_CDATABASECLIENTOPERATION_H
#endif /* GUCEF_COMCORE_CDATABASECLIENTOPERATION_H ? */

#ifndef GUCEF_COMCORE_CSERVICEFINDER_H
#include "gucefCOMCORE_CServiceFinder.h"
#define GUCEF_COMCORE_CSERVICEFINDER_H
#endif /* GUCEF_COMCORE_CSERVICEFINDER_H ? */

#ifndef GUCEF_COMCORE_CSERVICEDISCOVERYTASKCONSUMER_H
#include "gucefCOMCORE_CServiceDiscoveryTaskConsumer.h"
#define GUCEF_COMCORE_CSERVICEDISCOVERYTASKCONSUMER_H
#endif /* GUCEF_COMCORE_CSERVICEDISCOVERYTASKCONSUMER_H ? */

#ifndef GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#include "gucefCOMCORE_CRpcContractRegistry.h"
#define GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#endif /* GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H ? */

#ifndef GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H
#include "gucefCOMCORE_CRpcLoopbackTransport.h"
#define GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H
#endif /* GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H ? */

#ifndef GUCEF_COMCORE_CRPCLOOPBACKTRANSPORTLISTENER_H
#include "gucefCOMCORE_CRpcLoopbackTransportListener.h"
#define GUCEF_COMCORE_CRPCLOOPBACKTRANSPORTLISTENER_H
#endif /* GUCEF_COMCORE_CRPCLOOPBACKTRANSPORTLISTENER_H ? */

#ifndef GUCEF_COMCORE_CRPCCALLTASK_H
#include "gucefCOMCORE_CRpcCallTask.h"
#define GUCEF_COMCORE_CRPCCALLTASK_H
#endif /* GUCEF_COMCORE_CRPCCALLTASK_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_COMCORE_CRPCENDPOINT_H
#endif /* GUCEF_COMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H
#include "gucefCOMCORE_CRpcBuiltInContracts.h"
#define GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H
#endif /* GUCEF_COMCORE_CRPCBUILTINCONTRACTS_H ? */

#ifndef GUCEF_COMCORE_CRPCRELEASECOURIERREGISTRY_H
#include "gucefCOMCORE_CRpcReleaseCourierRegistry.h"
#define GUCEF_COMCORE_CRPCRELEASECOURIERREGISTRY_H
#endif /* GUCEF_COMCORE_CRPCRELEASECOURIERREGISTRY_H ? */

#ifndef GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H
#include "gucefCOMCORE_CTlsProviderRegistry.h"
#define GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H
#endif /* GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H ? */

#ifndef GUCEF_COMCORE_CDATABASECLIENTFACTORY_H
#include "gucefCOMCORE_CDatabaseClientFactory.h"
#define GUCEF_COMCORE_CDATABASECLIENTFACTORY_H
#endif /* GUCEF_COMCORE_CDATABASECLIENTFACTORY_H ? */

#include "gucefCOMCORE_CComCoreGlobal.h"  /* definition of the class implemented here */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    #ifndef GUCEF_COMCORE_IPHLPAPI_H
    #include "gucefCOMCORE_IphlpapiApi.h"
    #define GUCEF_COMCORE_IPHLPAPI_H
    #endif /* GUCEF_COMCORE_IPHLPAPI_H ? */

    #ifndef GUCEF_COMCORE_ICMPAPI_H
    #include "gucefCOMCORE_icmpApi.h"
    #define GUCEF_COMCORE_ICMPAPI_H
    #endif /* GUCEF_COMCORE_ICMPAPI_H ? */

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Int32 DnsRefreshTaskStopTimeoutInMs = 30000;
MT::CMutex CComCoreGlobal::g_dataLock;
CComCoreGlobal* CComCoreGlobal::g_instance = GUCEF_NULL;
TPingTaskConsumerFactory g_pingTaskConsumerFactory;
TDnsCacheRefreshTaskConsumerFactory g_dnsCacheRefreshTaskConsumerFactory;
TDatabaseClientOperationTaskFactory g_databaseClientOperationTaskFactory;
TServiceDiscoveryTaskConsumerFactory g_serviceDiscoveryTaskConsumerFactory;
CORE::CTFactory< CORE::CTaskConsumer, CRpcCallTaskConsumer, MT::CMutex > g_rpcCallTaskConsumerFactory;
CORE::CTFactory< CIRpcTransport, CRpcLoopbackTransport, MT::CMutex > g_rpcLoopbackTransportFactory;
CORE::CTFactory< CIRpcTransportListener, CRpcLoopbackTransportListener, MT::CMutex > g_rpcLoopbackTransportListenerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CComCoreGlobal::CComCoreGlobal( void )
    : m_com( GUCEF_NULL )
    , m_dnsCache()
    , m_discoveryManager( GUCEF_NULL )
    , m_discoveryClientFactory( GUCEF_NULL )
    , m_rttProbeFactory( GUCEF_NULL )
    , m_portMapperFactory( GUCEF_NULL )
    , m_databaseClientFactory( GUCEF_NULL )
    , m_rpcTransportFactory( GUCEF_NULL )
    , m_rpcTransportListenerFactory( GUCEF_NULL )
    , m_rpcContractRegistry( GUCEF_NULL )
    , m_geoLocationLookupService( GUCEF_NULL )
    , m_tlsProviderRegistry( GUCEF_NULL )
    , m_socketReadinessWaiter()
    , m_rpcReleaseCourierRegistry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CComCoreGlobal::Initialize( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefCOMCORE Global systems initializing" );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    InitWinsock( 1 );
    LinkICMP();
    LinkLPHLPAPI();
    #endif

    CTCPConnection::RegisterEvents();
    CTCPServerSocket::RegisterEvents();
    CTCPClientSocket::RegisterEvents();
    CUDPSocket::RegisterEvents();
    CPing::RegisterEvents();
    CPingTaskConsumer::RegisterEvents();
    CUDPMasterSocket::RegisterEvents();
    CUDPChannel::RegisterEvents();
    CDnsCache::RegisterEvents();
    CDnsCacheEntry::RegisterEvents();
    CIDiscoveryClient::RegisterEvents();
    CServiceFinder::RegisterEvents();
    CIRttProbe::RegisterEvents();
    CIPortMapper::RegisterEvents();
    CIDatabaseClient::RegisterEvents();
    CTlsClientConnection::RegisterEvents();
    CIRpcTransport::RegisterEvents();
    CIRpcTransportListener::RegisterEvents();
    CRpcContractRegistry::RegisterEvents();
    CRpcEndpoint::RegisterEvents();
    CRpcServerCall::RegisterEvents();
    CIRpcStream::RegisterEvents();
    CRpcHost::RegisterEvents();
    
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();

    // Make the task manager capable of handling ping tasks
    taskManager.RegisterTaskConsumerFactory( CPingTaskConsumer::TaskType, &g_pingTaskConsumerFactory  );

    // Make the task manager capable of handling dns cache refresh tasks
    taskManager.RegisterTaskConsumerFactory( CDnsCacheRefreshTaskConsumer::TaskType, &g_dnsCacheRefreshTaskConsumerFactory  );

    // Make the task manager capable of carrying out the async calls of database clients
    taskManager.RegisterTaskConsumerFactory( CDatabaseClientOperation::TaskType, &g_databaseClientOperationTaskFactory );

    // CServiceFinder::FindOnceAsync() runs as this task
    taskManager.RegisterTaskConsumerFactory( CServiceDiscoveryTaskConsumer::TaskType, &g_serviceDiscoveryTaskConsumerFactory );

    // RPC handlers in the RPC_EXECUTION_THREAD_POOL mode run as these tasks
    taskManager.RegisterTaskConsumerFactory( CRpcCallTaskConsumer::TaskType, &g_rpcCallTaskConsumerFactory );

    m_com = GUCEF_NEW CCom();
    m_socketReadinessWaiter = CSocketReadinessWaiter::CreateSharedObj();
    m_rpcReleaseCourierRegistry = GUCEF_NEW CRpcReleaseCourierRegistry();
    m_dnsCache = ( GUCEF_NEW CGlobalDnsCache() )->CreateSharedPtr();
    m_discoveryClientFactory = GUCEF_NEW CDiscoveryClientFactory();
    m_rttProbeFactory = GUCEF_NEW CRttProbeFactory();
    m_portMapperFactory = GUCEF_NEW CPortMapperFactory();
    m_databaseClientFactory = GUCEF_NEW CDatabaseClientFactory();
    m_rpcTransportFactory = GUCEF_NEW CRpcTransportFactory();
    m_rpcTransportListenerFactory = GUCEF_NEW CRpcTransportListenerFactory();
    m_rpcTransportFactory->RegisterConcreteFactory( CRpcLoopbackTransport::TransportType, &g_rpcLoopbackTransportFactory );
    m_rpcTransportListenerFactory->RegisterConcreteFactory( CRpcLoopbackTransport::TransportType, &g_rpcLoopbackTransportListenerFactory );
    m_rpcContractRegistry = GUCEF_NEW CRpcContractRegistry();
    m_discoveryManager = GUCEF_NEW CDiscoveryManager();
    m_geoLocationLookupService = GUCEF_NEW CGeoLocationLookupService();

    // Registering probes nothing: the libraries of the system are only looked for when TLS is first used
    m_tlsProviderRegistry = GUCEF_NEW CTlsProviderRegistry();
    m_tlsProviderRegistry->RegisterProvider( TITlsProviderPtr( GUCEF_NEW COpenSslTlsProvider() ), CTlsProviderRegistry::SystemLibraryTlsProviderPriority );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    // The TLS of the operating system itself: always there, TLS 1.2 at most. Behind OpenSSL, which has TLS 1.3 and resumption where it is installed
    m_tlsProviderRegistry->RegisterProvider( TITlsProviderPtr( GUCEF_NEW CSecureTransportTlsProvider() ), CTlsProviderRegistry::SystemLibraryTlsProviderPriority - 10 );
    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ? */

    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefCOMCORE" );
}

/*-------------------------------------------------------------------------*/

CComCoreGlobal::~CComCoreGlobal()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CComCoreGlobal::Shutdown( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefCOMCORE Global systems shutting down" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefCOMCORE" );

    // sockets that still hold the waiter find it shut down: their unregistrations do nothing
    if ( !m_socketReadinessWaiter.IsNULL() )
        m_socketReadinessWaiter->Shutdown();
    m_socketReadinessWaiter.Unlink();

    // the last references the couriers still hold go here, before the task manager and the pulse generators
    GUCEF_DELETE m_rpcReleaseCourierRegistry;
    m_rpcReleaseCourierRegistry = GUCEF_NULL;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();

    // The DNS cache refresh runs for as long as it is not stopped. Its consumer is made and destroyed by a factory of this
    // library, so it has to end while the factory exists: the pool would otherwise destroy it at the exit of the process,
    // after the statics of a library that was loaded at run time are gone
    CORE::ThreadPoolPtr threadPool = taskManager.GetThreadPool();
    UInt32 dnsRefreshTaskId = 0;
    if ( !threadPool.IsNULL() && threadPool->TaskOfTypeExists( CDnsCacheRefreshTaskConsumer::TaskType, &dnsRefreshTaskId ) )
    {
        threadPool->RequestTaskToStop( dnsRefreshTaskId, true );
        threadPool->WaitForTaskToFinish( dnsRefreshTaskId, DnsRefreshTaskStopTimeoutInMs );
    }

    taskManager.UnregisterTaskConsumerFactory( CPingTaskConsumer::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CDnsCacheRefreshTaskConsumer::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CDatabaseClientOperation::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CServiceDiscoveryTaskConsumer::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CRpcCallTaskConsumer::TaskType );
    
    GUCEF_DELETE m_tlsProviderRegistry;
    m_tlsProviderRegistry = GUCEF_NULL;
    GUCEF_DELETE m_geoLocationLookupService;
    m_geoLocationLookupService = GUCEF_NULL;
    GUCEF_DELETE m_discoveryManager;
    m_discoveryManager = GUCEF_NULL;
    GUCEF_DELETE m_databaseClientFactory;
    m_databaseClientFactory = GUCEF_NULL;
    GUCEF_DELETE m_rpcContractRegistry;
    m_rpcContractRegistry = GUCEF_NULL;
    if ( GUCEF_NULL != m_rpcTransportFactory )
        m_rpcTransportFactory->UnregisterConcreteFactory( CRpcLoopbackTransport::TransportType );
    if ( GUCEF_NULL != m_rpcTransportListenerFactory )
        m_rpcTransportListenerFactory->UnregisterConcreteFactory( CRpcLoopbackTransport::TransportType );
    GUCEF_DELETE m_rpcTransportFactory;
    m_rpcTransportFactory = GUCEF_NULL;
    GUCEF_DELETE m_rpcTransportListenerFactory;
    m_rpcTransportListenerFactory = GUCEF_NULL;
    GUCEF_DELETE m_portMapperFactory;
    m_portMapperFactory = GUCEF_NULL;
    GUCEF_DELETE m_rttProbeFactory;
    m_rttProbeFactory = GUCEF_NULL;
    GUCEF_DELETE m_discoveryClientFactory;
    m_discoveryClientFactory = GUCEF_NULL;
    m_dnsCache.Unlink();
    GUCEF_DELETE m_com;
    m_com = GUCEF_NULL;


    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    UnlinkLPHLPAPI();
    UnlinkICMP();    
    ShutdownWinsock();
    #endif
}

/*-------------------------------------------------------------------------*/

CComCoreGlobal*
CComCoreGlobal::Instance()
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        MT::CScopeMutex lock( g_dataLock );
        if ( GUCEF_NULL == g_instance )
        {
            g_instance = GUCEF_NEW CComCoreGlobal();
            if ( GUCEF_NULL != g_instance )
            {
                g_instance->Initialize();
                atexit( CComCoreGlobal::Deinstance );
            }
        }
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CComCoreGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    if ( GUCEF_NULL != g_instance )
    {
        g_instance->Shutdown();
        GUCEF_DELETE g_instance;
        g_instance = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

CCom&
CComCoreGlobal::GetCom( void )
{GUCEF_TRACE;

    return *m_com;
}

/*-------------------------------------------------------------------------*/

CSocketReadinessWaiterPtr
CComCoreGlobal::GetSocketReadinessWaiter( void )
{GUCEF_TRACE;

    return m_socketReadinessWaiter;
}

/*-------------------------------------------------------------------------*/

CRpcReleaseCourierPtr
CComCoreGlobal::GetRpcReleaseCourier( const CORE::PulseGeneratorPtr& pulseGenerator )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_rpcReleaseCourierRegistry )
        return CRpcReleaseCourierPtr();
    return m_rpcReleaseCourierRegistry->GetCourier( pulseGenerator );
}

/*-------------------------------------------------------------------------*/

CDnsCache&
CComCoreGlobal::GetDnsCache( void )
{GUCEF_TRACE;

    return *m_dnsCache;
}

/*-------------------------------------------------------------------------*/

CDiscoveryManager&
CComCoreGlobal::GetDiscoveryManager( void )
{GUCEF_TRACE;

    return *m_discoveryManager;
}

/*-------------------------------------------------------------------------*/

CDiscoveryClientFactory&
CComCoreGlobal::GetDiscoveryClientFactory( void )
{GUCEF_TRACE;

    return *m_discoveryClientFactory;
}

/*-------------------------------------------------------------------------*/

CRttProbeFactory&
CComCoreGlobal::GetRttProbeFactory( void )
{GUCEF_TRACE;

    return *m_rttProbeFactory;
}

/*-------------------------------------------------------------------------*/

CPortMapperFactory&
CComCoreGlobal::GetPortMapperFactory( void )
{GUCEF_TRACE;

    return *m_portMapperFactory;
}

/*-------------------------------------------------------------------------*/

CDatabaseClientFactory&
CComCoreGlobal::GetDatabaseClientFactory( void )
{GUCEF_TRACE;

    return *m_databaseClientFactory;
}

/*-------------------------------------------------------------------------*/

CRpcTransportFactory&
CComCoreGlobal::GetRpcTransportFactory( void )
{GUCEF_TRACE;

    return *m_rpcTransportFactory;
}

/*-------------------------------------------------------------------------*/

CRpcTransportListenerFactory&
CComCoreGlobal::GetRpcTransportListenerFactory( void )
{GUCEF_TRACE;

    return *m_rpcTransportListenerFactory;
}

/*-------------------------------------------------------------------------*/

CRpcContractRegistry&
CComCoreGlobal::GetRpcContractRegistry( void )
{GUCEF_TRACE;

    return *m_rpcContractRegistry;
}

/*-------------------------------------------------------------------------*/

CGeoLocationLookupService& 
CComCoreGlobal::GetGeoLocationLookupService( void )
{GUCEF_TRACE;

    return *m_geoLocationLookupService;
}

/*-------------------------------------------------------------------------*/

CTlsProviderRegistry&
CComCoreGlobal::GetTlsProviderRegistry( void )
{GUCEF_TRACE;

    return *m_tlsProviderRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
