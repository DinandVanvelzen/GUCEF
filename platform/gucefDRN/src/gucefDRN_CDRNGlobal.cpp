/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include <stdlib.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEP_H
#include "gucefDRN_CDRNLockstep.h"
#define GUCEF_DRN_CDRNLOCKSTEP_H
#endif /* GUCEF_DRN_CDRNLOCKSTEP_H ? */

#ifndef GUCEF_DRN_CDRNTCPCHANNEL_H
#include "gucefDRN_CDRNTcpChannel.h"
#define GUCEF_DRN_CDRNTCPCHANNEL_H
#endif /* GUCEF_DRN_CDRNTCPCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNTCPCHANNELLISTENER_H
#include "gucefDRN_CDRNTcpChannelListener.h"
#define GUCEF_DRN_CDRNTCPCHANNELLISTENER_H
#endif /* GUCEF_DRN_CDRNTCPCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNUDPCHANNEL_H
#include "gucefDRN_CDRNUdpChannel.h"
#define GUCEF_DRN_CDRNUDPCHANNEL_H
#endif /* GUCEF_DRN_CDRNUDPCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNUDPCHANNELLISTENER_H
#include "gucefDRN_CDRNUdpChannelListener.h"
#define GUCEF_DRN_CDRNUDPCHANNELLISTENER_H
#endif /* GUCEF_DRN_CDRNUDPCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNWEBSOCKETCHANNEL_H
#include "gucefDRN_CDRNWebSocketChannel.h"
#define GUCEF_DRN_CDRNWEBSOCKETCHANNEL_H
#endif /* GUCEF_DRN_CDRNWEBSOCKETCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNWEBSOCKETCHANNELLISTENER_H
#include "gucefDRN_CDRNWebSocketChannelListener.h"
#define GUCEF_DRN_CDRNWEBSOCKETCHANNELLISTENER_H
#endif /* GUCEF_DRN_CDRNWEBSOCKETCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNANONYMOUSAUTHENTICATOR_H
#include "gucefDRN_CDRNAnonymousAuthenticator.h"
#define GUCEF_DRN_CDRNANONYMOUSAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNANONYMOUSAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNSHAREDSECRETAUTHENTICATOR_H
#include "gucefDRN_CDRNSharedSecretAuthenticator.h"
#define GUCEF_DRN_CDRNSHAREDSECRETAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNSHAREDSECRETAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#include "gucefDRN_CDRNTokenAuthenticator.h"
#define GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#include "gucefDRN_CDRNBulkTransfer.h"
#define GUCEF_DRN_CDRNBULKTRANSFER_H
#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCETRANSFER_H
#include "gucefDRN_CDRNResourceTransfer.h"
#define GUCEF_DRN_CDRNRESOURCETRANSFER_H
#endif /* GUCEF_DRN_CDRNRESOURCETRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCEIOTASKCONSUMER_H
#include "gucefDRN_CDRNResourceIoTaskConsumer.h"
#define GUCEF_DRN_CDRNRESOURCEIOTASKCONSUMER_H
#endif /* GUCEF_DRN_CDRNRESOURCEIOTASKCONSUMER_H ? */

#ifndef GUCEF_DRN_CDRNDATABASECLIENT_H
#include "gucefDRN_CDRNDatabaseClient.h"
#define GUCEF_DRN_CDRNDATABASECLIENT_H
#endif /* GUCEF_DRN_CDRNDATABASECLIENT_H ? */

#ifndef GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H
#include "gucefDRN_CDRNRpcTransportListener.h"
#define GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H
#endif /* GUCEF_DRN_CDRNRPCTRANSPORTLISTENER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONREGISTRY_H
#include "gucefDRN_CDRNSessionRegistry.h"
#define GUCEF_DRN_CDRNSESSIONREGISTRY_H
#endif /* GUCEF_DRN_CDRNSESSIONREGISTRY_H ? */

#ifndef GUCEF_DRN_CDRNBALANCEDMACHINERY_H
#include "gucefDRN_CDRNBalancedMachinery.h"
#define GUCEF_DRN_CDRNBALANCEDMACHINERY_H
#endif /* GUCEF_DRN_CDRNBALANCEDMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNLATENCYMACHINERY_H
#include "gucefDRN_CDRNLatencyMachinery.h"
#define GUCEF_DRN_CDRNLATENCYMACHINERY_H
#endif /* GUCEF_DRN_CDRNLATENCYMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#include "gucefDRN_CDRNThroughputMachinery.h"
#define GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#endif /* GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNMODELCONTROLLER_H
#include "gucefDRN_CDRNModelController.h"
#define GUCEF_DRN_CDRNMODELCONTROLLER_H
#endif /* GUCEF_DRN_CDRNMODELCONTROLLER_H ? */

#ifndef GUCEF_DRN_CDRNFIXEDCONTROLLER_H
#include "gucefDRN_CDRNFixedController.h"
#define GUCEF_DRN_CDRNFIXEDCONTROLLER_H
#endif /* GUCEF_DRN_CDRNFIXEDCONTROLLER_H ? */

#ifndef GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H
#include "gucefDRN_CDRNTransportController.h"
#define GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H
#endif /* GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H ? */

#ifndef GUCEF_DRN_CDRNNOCONTROLLER_H
#include "gucefDRN_CDRNNoController.h"
#define GUCEF_DRN_CDRNNOCONTROLLER_H
#endif /* GUCEF_DRN_CDRNNOCONTROLLER_H ? */

#include "gucefDRN_CDRNGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

MT::CMutex CDRNGlobal::g_dataLock;
CDRNGlobal* CDRNGlobal::g_instance = GUCEF_NULL;

typedef CORE::CTFactory< CIDRNChannel, CDRNTcpChannel, MT::CMutex >                                 TTcpChannelFactory;
typedef CORE::CTFactory< CIDRNChannel, CDRNUdpChannel, MT::CMutex >                                 TUdpChannelFactory;
typedef CORE::CTFactory< CIDRNChannel, CDRNWebSocketChannel, MT::CMutex >                           TWebSocketChannelFactory;
typedef CORE::CTFactory< CIDRNChannelListener, CDRNTcpChannelListener, MT::CMutex >                 TTcpChannelListenerFactory;
typedef CORE::CTFactory< CIDRNChannelListener, CDRNUdpChannelListener, MT::CMutex >                 TUdpChannelListenerFactory;
typedef CORE::CTFactory< CIDRNChannelListener, CDRNWebSocketChannelListener, MT::CMutex >           TWebSocketChannelListenerFactory;
typedef CORE::CTFactory< CIDRNAuthenticator, CDRNAnonymousAuthenticator, MT::CMutex >               TAnonymousAuthenticatorFactory;
typedef CORE::CTFactory< CIDRNAuthenticator, CDRNSharedSecretAuthenticator, MT::CMutex >            TSharedSecretAuthenticatorFactory;
typedef CORE::CTFactory< CIDRNAuthenticator, CDRNTokenAuthenticator, MT::CMutex >                   TTokenAuthenticatorFactory;

static TTcpChannelFactory g_tcpChannelFactory;
static TUdpChannelFactory g_udpChannelFactory;
static TWebSocketChannelFactory g_webSocketChannelFactory;
static TTcpChannelListenerFactory g_tcpChannelListenerFactory;
static TUdpChannelListenerFactory g_udpChannelListenerFactory;
static TWebSocketChannelListenerFactory g_webSocketChannelListenerFactory;
static TAnonymousAuthenticatorFactory g_anonymousAuthenticatorFactory;
static TSharedSecretAuthenticatorFactory g_sharedSecretAuthenticatorFactory;
static TTokenAuthenticatorFactory g_tokenAuthenticatorFactory;
static CORE::CTFactory< CORE::CTaskConsumer, CDRNHashTaskConsumer, MT::CMutex > g_hashTaskConsumerFactory;
static CORE::CTFactory< CORE::CTaskConsumer, CDRNResourceIoTaskConsumer, MT::CMutex > g_resourceIoTaskConsumerFactory;
static TDRNDatabaseClientFactory g_databaseClientFactory;
static CORE::CTFactory< COMCORE::CIRpcTransport, CDRNRpcTransport, MT::CMutex > g_rpcTransportFactory;
static CORE::CTFactory< COMCORE::CIRpcTransportListener, CDRNRpcTransportListener, MT::CMutex > g_rpcTransportListenerFactory;
static CORE::CTFactory< CIDRNMachinery, CDRNBalancedMachinery, MT::CMutex > g_balancedMachineryFactory;
static CORE::CTFactory< CIDRNMachinery, CDRNLatencyMachinery, MT::CMutex > g_latencyMachineryFactory;
static CORE::CTFactory< CIDRNMachinery, CDRNThroughputMachinery, MT::CMutex > g_throughputMachineryFactory;
static CORE::CTFactory< CIDRNCongestionController, CDRNModelController, MT::CMutex > g_modelControllerFactory;
static CORE::CTFactory< CIDRNCongestionController, CDRNFixedController, MT::CMutex > g_fixedControllerFactory;
static CORE::CTFactory< CIDRNCongestionController, CDRNTransportController, MT::CMutex > g_transportControllerFactory;
static CORE::CTFactory< CIDRNCongestionController, CDRNNoController, MT::CMutex > g_noControllerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNGlobal::CDRNGlobal( void )
    : m_channelFactory( GUCEF_NULL )
    , m_channelListenerFactory( GUCEF_NULL )
    , m_authenticatorFactory( GUCEF_NULL )
    , m_machineryFactory( GUCEF_NULL )
    , m_congestionControllerFactory( GUCEF_NULL )
    , m_sessionRegistry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNGlobal::Initialize( void )
{GUCEF_TRACE;

    // the modules we depend on come first
    CORE::CCoreGlobal::Instance();
    COMCORE::CComCoreGlobal::Instance();
    COM::CComGlobal::Instance();
    WEB::CWebGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefDRN Global systems initializing" );

    CIDRNChannel::RegisterEvents();
    CIDRNChannelListener::RegisterEvents();
    CDRNPeerLink::RegisterEvents();
    CDRNConnector::RegisterEvents();
    CDRNNode::RegisterEvents();
    CDRNSession::RegisterEvents();
    CDRNDataItem::RegisterEvents();
    CDRNDataGrid::RegisterEvents();
    CDRNDataStream::RegisterEvents();
    CDRNBulkTransfer::RegisterEvents();
    CDRNBulkTransferManager::RegisterEvents();
    CDRNResourceTransfer::RegisterEvents();
    CDRNLockstep::RegisterEvents();

    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CDRNHashTaskConsumer::TaskType, &g_hashTaskConsumerFactory );
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CDRNResourceIoTaskConsumer::TaskType, &g_resourceIoTaskConsumerFactory );

    m_channelFactory = GUCEF_NEW CDRNChannelFactory();
    m_channelFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeTcp, &g_tcpChannelFactory );
    m_channelFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeUdp, &g_udpChannelFactory );
    m_channelFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeWebSocket, &g_webSocketChannelFactory );

    m_channelListenerFactory = GUCEF_NEW CDRNChannelListenerFactory();
    m_channelListenerFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeTcp, &g_tcpChannelListenerFactory );
    m_channelListenerFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeUdp, &g_udpChannelListenerFactory );
    m_channelListenerFactory->RegisterConcreteFactory( CDRNEndpoint::ChannelTypeWebSocket, &g_webSocketChannelListenerFactory );

    m_authenticatorFactory = GUCEF_NEW CDRNAuthenticatorFactory();
    m_authenticatorFactory->RegisterConcreteFactory( CDRNAnonymousAuthenticator::MethodName, &g_anonymousAuthenticatorFactory );
    m_authenticatorFactory->RegisterConcreteFactory( CDRNSharedSecretAuthenticator::MethodName, &g_sharedSecretAuthenticatorFactory );
    m_authenticatorFactory->RegisterConcreteFactory( CDRNTokenAuthenticator::MethodName, &g_tokenAuthenticatorFactory );

    m_machineryFactory = GUCEF_NEW CDRNMachineryFactory();
    m_machineryFactory->RegisterConcreteFactory( CDRNBalancedMachinery::MachineryName, &g_balancedMachineryFactory );
    m_machineryFactory->RegisterConcreteFactory( CDRNLatencyMachinery::MachineryName, &g_latencyMachineryFactory );
    m_machineryFactory->RegisterConcreteFactory( CDRNThroughputMachinery::MachineryName, &g_throughputMachineryFactory );

    m_congestionControllerFactory = GUCEF_NEW CDRNCongestionControllerFactory();
    m_congestionControllerFactory->RegisterConcreteFactory( CDRNModelController::ControllerName, &g_modelControllerFactory );
    m_congestionControllerFactory->RegisterConcreteFactory( CDRNFixedController::ControllerName, &g_fixedControllerFactory );
    m_congestionControllerFactory->RegisterConcreteFactory( CDRNTransportController::ControllerName, &g_transportControllerFactory );
    m_congestionControllerFactory->RegisterConcreteFactory( CDRNNoController::ControllerName, &g_noControllerFactory );

    m_sessionRegistry = GUCEF_NEW CDRNSessionRegistry();

    // the grids of a session as the tables of a database
    COMCORE::CComCoreGlobal::Instance()->GetDatabaseClientFactory().RegisterConcreteFactory( CDRNDatabaseClient::BackendName, &g_databaseClientFactory );

    // the members of a session as RPC peers: transport and listener "drn"
    COMCORE::CComCoreGlobal::Instance()->GetRpcTransportFactory().RegisterConcreteFactory( CDRNRpcTransport::TransportType, &g_rpcTransportFactory );
    COMCORE::CComCoreGlobal::Instance()->GetRpcTransportListenerFactory().RegisterConcreteFactory( CDRNRpcTransport::TransportType, &g_rpcTransportListenerFactory );

    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefDRN" );
}

/*-------------------------------------------------------------------------*/

CDRNGlobal::~CDRNGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefDRN Global systems shutting down" );

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefDRN" );
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CDRNHashTaskConsumer::TaskType );
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CDRNResourceIoTaskConsumer::TaskType );

    COMCORE::CComCoreGlobal* comCoreGlobal = COMCORE::CComCoreGlobal::Instance();
    if ( GUCEF_NULL != comCoreGlobal && comCoreGlobal->GetDatabaseClientFactory().IsConstructible( CDRNDatabaseClient::BackendName ) )
        comCoreGlobal->GetDatabaseClientFactory().UnregisterConcreteFactory( CDRNDatabaseClient::BackendName );
    if ( GUCEF_NULL != comCoreGlobal && comCoreGlobal->GetRpcTransportFactory().IsConstructible( CDRNRpcTransport::TransportType ) )
        comCoreGlobal->GetRpcTransportFactory().UnregisterConcreteFactory( CDRNRpcTransport::TransportType );
    if ( GUCEF_NULL != comCoreGlobal && comCoreGlobal->GetRpcTransportListenerFactory().IsConstructible( CDRNRpcTransport::TransportType ) )
        comCoreGlobal->GetRpcTransportListenerFactory().UnregisterConcreteFactory( CDRNRpcTransport::TransportType );

    GUCEF_DELETE m_sessionRegistry;
    m_sessionRegistry = GUCEF_NULL;

    m_channelFactory->UnregisterAllConcreteFactories();
    GUCEF_DELETE m_channelFactory;
    m_channelFactory = GUCEF_NULL;

    m_channelListenerFactory->UnregisterAllConcreteFactories();
    GUCEF_DELETE m_channelListenerFactory;
    m_channelListenerFactory = GUCEF_NULL;

    m_authenticatorFactory->UnregisterAllConcreteFactories();
    GUCEF_DELETE m_authenticatorFactory;
    m_authenticatorFactory = GUCEF_NULL;

    m_machineryFactory->UnregisterAllConcreteFactories();
    GUCEF_DELETE m_machineryFactory;
    m_machineryFactory = GUCEF_NULL;

    m_congestionControllerFactory->UnregisterAllConcreteFactories();
    GUCEF_DELETE m_congestionControllerFactory;
    m_congestionControllerFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNGlobal*
CDRNGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        MT::CScopeMutex scopeLock( g_dataLock );
        if ( GUCEF_NULL == g_instance )
        {
            g_instance = GUCEF_NEW CDRNGlobal();
            if ( GUCEF_NULL != g_instance )
            {
                g_instance->Initialize();
                atexit( CDRNGlobal::Deinstance );
            }
        }
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CDRNGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex scopeLock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNChannelFactory&
CDRNGlobal::GetChannelFactory( void )
{GUCEF_TRACE;

    return *m_channelFactory;
}

/*-------------------------------------------------------------------------*/

CDRNChannelListenerFactory&
CDRNGlobal::GetChannelListenerFactory( void )
{GUCEF_TRACE;

    return *m_channelListenerFactory;
}

/*-------------------------------------------------------------------------*/

CDRNAuthenticatorFactory&
CDRNGlobal::GetAuthenticatorFactory( void )
{GUCEF_TRACE;

    return *m_authenticatorFactory;
}

/*-------------------------------------------------------------------------*/

CDRNMachineryFactory&
CDRNGlobal::GetMachineryFactory( void )
{GUCEF_TRACE;

    return *m_machineryFactory;
}

/*-------------------------------------------------------------------------*/

CDRNCongestionControllerFactory&
CDRNGlobal::GetCongestionControllerFactory( void )
{GUCEF_TRACE;

    return *m_congestionControllerFactory;
}

/*-------------------------------------------------------------------------*/

CDRNSessionRegistry&
CDRNGlobal::GetSessionRegistry( void )
{GUCEF_TRACE;

    return *m_sessionRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
