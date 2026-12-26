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

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#define GUCEF_DRN_CDRNGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_DRN_CIDRNCHANNELLISTENER_H
#include "gucefDRN_CIDRNChannelListener.h"
#define GUCEF_DRN_CIDRNCHANNELLISTENER_H
#endif /* GUCEF_DRN_CIDRNCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CIDRNAUTHENTICATOR_H
#include "gucefDRN_CIDRNAuthenticator.h"
#define GUCEF_DRN_CIDRNAUTHENTICATOR_H
#endif /* GUCEF_DRN_CIDRNAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#include "gucefDRN_CIDRNCongestionController.h"
#define GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#endif /* GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H ? */

#ifndef GUCEF_DRN_CIDRNMACHINERY_H
#include "gucefDRN_CIDRNMachinery.h"
#define GUCEF_DRN_CIDRNMACHINERY_H
#endif /* GUCEF_DRN_CIDRNMACHINERY_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNSessionRegistry;

/**
 *  Global facilities of DRN: the factories of channels, channel listeners and authenticators, keyed by type name,
 *  and the registry of the sessions an application makes known by name.
 *  The built in "tcp", "udp" and "websocket" channels and the "anonymous", "shared-secret" and "token"
 *  authenticators are registered here, plugins register more. The "drn" database backend (CDRNDatabaseClient) is
 *  registered with the database client factory of gucefCOMCORE, the "drn" RPC transport and listener
 *  (CDRNRpcTransport, CDRNRpcTransportListener) with its RPC transport and listener factories.
 *  The machineries "balanced", "latency" and "throughput" and the congestion controllers "model", "fixed", "transport"
 *  and "none" are registered here as well, under their static names.
 */
class GUCEF_DRN_EXPORT_CPP CDRNGlobal
{
    public:

    static CDRNGlobal* Instance( void );

    CDRNChannelFactory& GetChannelFactory( void );

    CDRNChannelListenerFactory& GetChannelListenerFactory( void );

    CDRNAuthenticatorFactory& GetAuthenticatorFactory( void );

    /** What makes the sending and receiving half of a link, by the name in its CDRNLinkPlan */
    CDRNMachineryFactory& GetMachineryFactory( void );

    CDRNCongestionControllerFactory& GetCongestionControllerFactory( void );

    CDRNSessionRegistry& GetSessionRegistry( void );

    private:

    friend class CGUCEFDRNModule;

    static void Deinstance( void );

    void Initialize( void );

    CDRNGlobal( void );
    ~CDRNGlobal();
    CDRNGlobal( const CDRNGlobal& src );            /**< not implemented */
    CDRNGlobal& operator=( const CDRNGlobal& src ); /**< not implemented */

    private:

    static MT::CMutex g_dataLock;
    static CDRNGlobal* g_instance;

    CDRNChannelFactory* m_channelFactory;
    CDRNChannelListenerFactory* m_channelListenerFactory;
    CDRNAuthenticatorFactory* m_authenticatorFactory;
    CDRNMachineryFactory* m_machineryFactory;
    CDRNCongestionControllerFactory* m_congestionControllerFactory;
    CDRNSessionRegistry* m_sessionRegistry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */
