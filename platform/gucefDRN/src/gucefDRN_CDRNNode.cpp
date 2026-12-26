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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#include "gucefDRN_CDRNReconnector.h"
#define GUCEF_DRN_CDRNRECONNECTOR_H
#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */

#ifndef GUCEF_DRN_CIDRNACCESSPOLICY_H
#include "gucefDRN_CIDRNAccessPolicy.h"
#define GUCEF_DRN_CIDRNACCESSPOLICY_H
#endif /* GUCEF_DRN_CIDRNACCESSPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#include "gucefDRN_CDRNApplicationNotifier.h"
#define GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#endif /* GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNPLANBUILDER_H
#include "gucefDRN_CDRNPlanBuilder.h"
#define GUCEF_DRN_CDRNPLANBUILDER_H
#endif /* GUCEF_DRN_CDRNPLANBUILDER_H ? */

#ifndef GUCEF_DRN_CDRNRELAYSERVICE_H
#include "gucefDRN_CDRNRelayService.h"
#define GUCEF_DRN_CDRNRELAYSERVICE_H
#endif /* GUCEF_DRN_CDRNRELAYSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CIDRNBANLIST_H
#include "gucefDRN_CIDRNBanList.h"
#define GUCEF_DRN_CIDRNBANLIST_H
#endif /* GUCEF_DRN_CIDRNBANLIST_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#include "gucefDRN_CDRNTokenAuthenticator.h"
#define GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H
#endif /* GUCEF_DRN_CDRNTOKENAUTHENTICATOR_H ? */

#include "gucefDRN_CDRNNode.h"

#include <algorithm>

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

const CORE::CEvent CDRNNode::LinkOperationalEvent = "GUCEF::DRN::CDRNNode::LinkOperationalEvent";
const CORE::CEvent CDRNNode::LinkClosedEvent = "GUCEF::DRN::CDRNNode::LinkClosedEvent";
const CORE::CEvent CDRNNode::LinkRefusedEvent = "GUCEF::DRN::CDRNNode::LinkRefusedEvent";
const CORE::CEvent CDRNNode::LatencyUpdateEvent = "GUCEF::DRN::CDRNNode::LatencyUpdateEvent";
const CORE::CEvent CDRNNode::RelayBoundEvent = "GUCEF::DRN::CDRNNode::RelayBoundEvent";
const CORE::CEvent CDRNNode::RelayBindingLostEvent = "GUCEF::DRN::CDRNNode::RelayBindingLostEvent";
const CORE::CEvent CDRNNode::PeerLimitExceededEvent = "GUCEF::DRN::CDRNNode::PeerLimitExceededEvent";
const CORE::CEvent CDRNNode::ClockAnomalyEvent = "GUCEF::DRN::CDRNNode::ClockAnomalyEvent";
const CORE::CEvent CDRNNode::TrafficAnomalyEvent = "GUCEF::DRN::CDRNNode::TrafficAnomalyEvent";
const CORE::CEvent CDRNNode::ProtectionAnomalyEvent = "GUCEF::DRN::CDRNNode::ProtectionAnomalyEvent";

/** The window of the handshakes per address */
static const UInt64 HandshakeWindowUs = 60000000;

/** At most this many addresses of each family are tracked for the handshake rate */
static const UInt32 MaxTrackedAddresses = 65536;

/** A /48 of IPv6 has this many times the handshakes of one address of it */
static const UInt32 WideHandshakeFactor = 8;

/** How long starting the node's own thread may take */
static const UInt32 OwnThreadStartTimeoutMs = 10000;

/** How long stopping waits for the node's own thread before it reports it (and waits again where it has to) */
static const UInt32 OwnThreadStopTimeoutMs = 10000;

typedef GUCEF::map< CORE::CString, bool > TPlatformRelayMap;

/** CDRNNode::SetPlatformRelay(): the channel type in lower case, and whether all its links are relayed */
static TPlatformRelayMap PlatformRelays;
static UInt32 PlatformRelaysVersion = 0;
static MT::CMutex PlatformRelaysLock;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNNodeLinkInfo::CDRNNodeLinkInfo( void )
    : m_link()
    , m_closedInfo()
    , m_latencyInfo()
    , m_anomaly()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNode::CInternalObserver::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_node )
        m_node->OnInternalNotify( notifier, eventid, eventdata );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::CAppPulseObserver::OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ )
{GUCEF_TRACE;

    if ( CORE::CPulseGenerator::PulseEvent == eventid && GUCEF_NULL != m_node )
        m_node->OnAppPulse();
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::RegisterEvents( void )
{GUCEF_TRACE;

    LinkOperationalEvent.Initialize();
    LinkClosedEvent.Initialize();
    LinkRefusedEvent.Initialize();
    LatencyUpdateEvent.Initialize();
    RelayBoundEvent.Initialize();
    RelayBindingLostEvent.Initialize();
    PeerLimitExceededEvent.Initialize();
    ClockAnomalyEvent.Initialize();
    TrafficAnomalyEvent.Initialize();
    ProtectionAnomalyEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNNode::CDRNNode( void )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, true )
    , m_settings()
    , m_linkSettings()
    , m_planDescription()
    , m_planRefusal()
    , m_planDirty( true )
    , m_planLogged( false )
    , m_authenticator()
    , m_channelReaper( CDRNChannelReaper::CreateSharedObj() )
    , m_appPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_pulseGenerator()
    , m_nodePulseDriver( GUCEF_NULL )
    , m_task()
    , m_hasOwnThread( 0 )
    , m_relayClient( GUCEF_NULL )
    , m_relayService( GUCEF_NULL )
    , m_advertisedEndpoints()
    , m_ownRelays()
    , m_toldRelays()
    , m_advertisesRelaysOnly( false )
    , m_endpointsVersion( 1 )
    , m_observer()
    , m_appPulseObserver()
    , m_listeners()
    , m_links()
    , m_closedLinks()
    , m_connectors()
    , m_sessions()
    , m_accessPolicy( GUCEF_NULL )
    , m_defaultAccessPolicy( GUCEF_NULL )
    , m_nextLinkId( 1 )
    , m_stopping( false )
    , m_banList( GUCEF_NULL )
    , m_haveStaticKey( false )
    , m_handshakeWindows()
    , m_handshakeWindows6()
    , m_handshakeWindowsWide()
    , m_nextWindowPurge( 0 )
    , m_refusedForPolicy( 0 )
    , m_refusedForBan( 0 )
    , m_refusedForPending( 0 )
    , m_refusedForRate( 0 )
    , m_unhandledMessages( 0 )
    , m_lastUnhandledLog( 0 )
    , m_nodeLock()
    , m_threadWake( 0 )
    , m_threadWakePending( 0 )
    , m_workingThreadId( 0 )
    GUCEF_SYSTEM_THREAD_ID_MEMBER_INIT( m_workingSystemThreadId, 0 )
    , m_pulseIntervalInEffectMs( 0 )
{GUCEF_TRACE;

    Construct();
}

/*-------------------------------------------------------------------------*/

CDRNNode::CDRNNode( const CORE::PulseGeneratorPtr& appPulseGenerator )
    : CORE::CTSGNotifier( appPulseGenerator, true, true )
    , m_settings()
    , m_linkSettings()
    , m_planDescription()
    , m_planRefusal()
    , m_planDirty( true )
    , m_planLogged( false )
    , m_authenticator()
    , m_channelReaper( CDRNChannelReaper::CreateSharedObj() )
    , m_appPulseGenerator( appPulseGenerator )
    , m_pulseGenerator()
    , m_nodePulseDriver( GUCEF_NULL )
    , m_task()
    , m_hasOwnThread( 0 )
    , m_relayClient( GUCEF_NULL )
    , m_relayService( GUCEF_NULL )
    , m_advertisedEndpoints()
    , m_ownRelays()
    , m_toldRelays()
    , m_advertisesRelaysOnly( false )
    , m_endpointsVersion( 1 )
    , m_observer()
    , m_appPulseObserver()
    , m_listeners()
    , m_links()
    , m_closedLinks()
    , m_connectors()
    , m_sessions()
    , m_accessPolicy( GUCEF_NULL )
    , m_defaultAccessPolicy( GUCEF_NULL )
    , m_nextLinkId( 1 )
    , m_stopping( false )
    , m_banList( GUCEF_NULL )
    , m_haveStaticKey( false )
    , m_handshakeWindows()
    , m_handshakeWindows6()
    , m_handshakeWindowsWide()
    , m_nextWindowPurge( 0 )
    , m_refusedForPolicy( 0 )
    , m_refusedForBan( 0 )
    , m_refusedForPending( 0 )
    , m_refusedForRate( 0 )
    , m_unhandledMessages( 0 )
    , m_lastUnhandledLog( 0 )
    , m_nodeLock()
    , m_threadWake( 0 )
    , m_threadWakePending( 0 )
    , m_workingThreadId( 0 )
    GUCEF_SYSTEM_THREAD_ID_MEMBER_INIT( m_workingSystemThreadId, 0 )
    , m_pulseIntervalInEffectMs( 0 )
{GUCEF_TRACE;

    Construct();
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::Construct( void )
{GUCEF_TRACE;

    CDRNGlobal::Instance();
    RegisterEvents();
    memset( m_staticPrivateKey, 0, sizeof( m_staticPrivateKey ) );
    memset( m_staticPublicKey, 0, sizeof( m_staticPublicKey ) );
    m_observer.m_node = this;
    m_appPulseObserver.m_node = this;

    // The node works on a pulse generator of its own, which it pulses under the node lock (RunThreadCycle()) when the
    // application's pulse generator pulses, or its own thread cycles: the channels, listeners and connectors of the
    // node are pulsed under the node lock only. What they ask of their pulse generator goes to its
    // driver: the application's pulse generator through CDRNNodePulseDriver, or the node's task while it runs.
    m_nodePulseDriver = GUCEF_NEW CDRNNodePulseDriver( m_appPulseGenerator, this );
    m_pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
    m_pulseGenerator->SetPulseGeneratorDriver( m_nodePulseDriver );

    m_defaultAccessPolicy = GUCEF_NEW CDRNDefaultAccessPolicy();
    m_accessPolicy = m_defaultAccessPolicy;
    m_authenticator = m_settings.m_auth.CreateAuthenticator();
    RefreshLinkSettings();
    m_relayClient = GUCEF_NEW CDRNRelayClient( *this );
    if ( m_settings.m_relayEnabled )
        m_relayService = GUCEF_NEW CDRNRelayService( *this );
    m_observer.SubscribeTo( m_pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
    UpdatePulseInterval( true );
    m_appPulseObserver.SubscribeTo( m_appPulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::UpdatePulseInterval( bool force )
{GUCEF_TRACE;

    // Under the node lock. The node's timers (retransmits, acknowledgements, echoes, link and handshake timeouts,
    // connector attempts) belong to its links and connectors: with none of them the node asks its pulse generator for
    // the idle interval only, so that the thread that drives it sleeps. Traffic does not wait for it: an accepted
    // channel, a socket that becomes ready and work left by another thread wake the node at once, and a new link or
    // connector asks for the pulse interval again (CreateLink(), Connect()).
    UInt32 interval = m_settings.m_pulseIntervalMs;
    if ( m_links.empty() && m_connectors.empty() && m_closedLinks.empty() && 0 != m_settings.m_idlePulseIntervalMs &&
         m_settings.m_idlePulseIntervalMs > m_settings.m_pulseIntervalMs )
        interval = m_settings.m_idlePulseIntervalMs;
    if ( !force && interval == m_pulseIntervalInEffectMs )
        return;
    m_pulseIntervalInEffectMs = interval;
    if ( !m_pulseGenerator.IsNULL() )
        m_pulseGenerator->RequestPeriodicPulses( this, interval );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetPulseIntervalInEffect( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    return m_pulseIntervalInEffectMs;
}

/*-------------------------------------------------------------------------*/

CDRNNode::~CDRNNode()
{GUCEF_TRACE;

    Stop();

    // the node's thread works on this node: it goes only after that thread is done with it
    while ( !StopOwnThread() ) {}

    // no pulse of the application reaches the node any more: the unsubscription waits for one under way
    m_appPulseObserver.UnsubscribeAllFromObserver();
    m_appPulseObserver.m_node = GUCEF_NULL;

    // the sessions go without the node lock: a session lets go of its mail, which waits for a delivery under way on
    // the thread of the application's pulse generator, whose handlers may take the node lock
    TSessionVector sessions;
    {
        MT::CScopeMutex lock( m_nodeLock );
        sessions.swap( m_sessions );
    }
    for ( UInt32 i=0; i<sessions.size(); ++i )
        GUCEF_DELETE sessions[ i ];

    MT::CScopeMutex lock( m_nodeLock );
    m_observer.m_node = GUCEF_NULL;
    m_observer.UnsubscribeAllFromObserver();
    if ( !m_pulseGenerator.IsNULL() )
        m_pulseGenerator->RequestStopOfPeriodicUpdates( this );

    GUCEF_DELETE m_defaultAccessPolicy;
    m_defaultAccessPolicy = GUCEF_NULL;
    m_accessPolicy = GUCEF_NULL;
    GUCEF_DELETE m_relayService;
    m_relayService = GUCEF_NULL;
    GUCEF_DELETE m_relayClient;
    m_relayClient = GUCEF_NULL;
    memset( m_staticPrivateKey, 0, sizeof( m_staticPrivateKey ) );
    memset( m_linkSettings.m_staticPrivateKey, 0, sizeof( m_linkSettings.m_staticPrivateKey ) );
    lock.EarlyUnlock();

    // what is left of the node's pulse generator (a reference somewhere) no longer reaches the application's
    if ( !m_pulseGenerator.IsNULL() )
        m_pulseGenerator->SetPulseGeneratorDriver( GUCEF_NULL );
    m_pulseGenerator.Unlink();
    GUCEF_DELETE m_nodePulseDriver;
    m_nodePulseDriver = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Rounded up, so that a time that is set does not become none */
static UInt32
UsToMs( UInt64 microseconds )
{GUCEF_TRACE;

    const UInt64 milliseconds = ( microseconds + 999 ) / 1000;
    return milliseconds > GUCEF_UINT32MAX ? GUCEF_UINT32MAX : (UInt32) milliseconds;
}

/*-------------------------------------------------------------------------*/

/** Where neither machinery, preset nor application say anything the link takes the node settings: the plan says the same */
static void
TakeNodeValue( CDRNLinkPlan& plan, TDRNPlanValue id, UInt64 value )
{GUCEF_TRACE;

    if ( plan.m_values.GetOrigin( id ) < DRN_PLANORIGIN_MACHINERY )
        plan.m_values.Set( id, (UInt32) ( value > GUCEF_UINT32MAX ? GUCEF_UINT32MAX : value ), DRN_PLANORIGIN_DEFAULT );
}

/*-------------------------------------------------------------------------*/

/**
 *  The plan of the links of a node: that of the connection "main"
 *  @return false when there is none, refusal says why
 */
static bool
BuildNodeLinkPlan( const CDRNNodeSettings& settings ,
                   CDRNLinkPlan& plan               ,
                   CORE::CString& description       ,
                   CORE::CString& refusal           )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<settings.m_plan.m_connections.size(); ++i )
    {
        const CDRNConnectionSettings& connection = settings.m_plan.m_connections[ i ];
        if ( !connection.IsMain() )
        {
            refusal = "The node settings declare the connection \"" + connection.m_name + "\": the links of a node have the one connection \"main\"";
            return false;
        }
        if ( !connection.m_channel.IsNULLOrEmpty() )
        {
            refusal = "The node settings give the connection \"main\" the channel \"" + connection.m_channel + "\": the endpoint of a link says its channel";
            return false;
        }
    }

    CDRNSessionSettings session;
    session.m_securityPolicy = settings.m_securityPolicy;
    TDRNLinkPlanVector links;
    if ( !CDRNPlanBuilder::BuildLinks( session, settings.m_plan, links, refusal, &settings ) )
        return false;
    CDRNLinkPlan& main = links[ 0 ];

    TakeNodeValue( main, DRN_PLANVALUE_ACK_DELAY_US, (UInt64) settings.m_ackDelayMs * 1000 );
    TakeNodeValue( main, DRN_PLANVALUE_ACK_EVERY_PACKETS, settings.m_ackEveryPackets );
    TakeNodeValue( main, DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, (UInt64) settings.m_minRetransmitTimeoutMs * 1000 );
    main.ApplyValues();

    description = CDRNPlanBuilder::DescribePlan( links, TDRNGridPlanVector() );
    plan = main;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::UpdateLinkPlan( void )
{GUCEF_TRACE;

    CDRNLinkPlan plan;
    CORE::CString description;
    CORE::CString refusal;
    if ( !BuildNodeLinkPlan( m_settings, plan, description, refusal ) )
    {
        // a link without a machinery closes at its start: nothing links with another one than the settings ask for
        plan = CDRNLinkPlan();
        plan.m_machinery.Clear();
        description.Clear();
    }
    if ( description != m_planDescription )
        m_planLogged = false;
    m_linkSettings.m_plan = plan;
    m_planDescription = description;
    m_planRefusal = refusal;
    m_planDirty = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::PrepareLinkPlan( const CORE::CString& action )
{GUCEF_TRACE;

    // a machinery, preset or controller can have been registered since
    if ( !m_planRefusal.IsNULLOrEmpty() )
    {
        m_planDirty = true;
        UpdateLinkSettings();
    }
    if ( !m_planRefusal.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Cannot " << action << ": " << m_planRefusal );
        return false;
    }
    if ( !m_planLogged )
    {
        m_planLogged = true;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode(" << m_settings.m_nodeId << "): The links of this node:\n" << m_planDescription );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::UpdateLinkSettings( void )
{GUCEF_TRACE;

    m_linkSettings.m_nodeId = m_settings.m_nodeId;
    m_linkSettings.m_serviceName = m_settings.m_serviceName;
    m_linkSettings.m_handshakeTimeoutMs = m_settings.m_handshakeTimeoutMs;
    m_linkSettings.m_linkTimeoutMs = m_settings.m_linkTimeoutMs;
    m_linkSettings.m_echoIntervalMs = m_settings.m_echoIntervalMs;
    m_linkSettings.m_latencyUpdateIntervalMs = m_settings.m_latencyUpdateIntervalMs;
    m_linkSettings.m_ackDelayMs = m_settings.m_ackDelayMs;
    m_linkSettings.m_ackEveryPackets = m_settings.m_ackEveryPackets;
    m_linkSettings.m_minRetransmitTimeoutMs = m_settings.m_minRetransmitTimeoutMs;
    m_linkSettings.m_firstSequence = 0 != m_settings.m_firstSequence ? m_settings.m_firstSequence : 1;
    m_linkSettings.m_protocolMinor = m_settings.m_protocolMinor;
    m_linkSettings.m_limits = m_settings.m_securityPolicy.m_limits;
    m_linkSettings.m_anomalies = m_settings.m_securityPolicy.m_anomalies;
    m_linkSettings.m_banList = m_banList;
    m_settings.m_securityPolicy.GetPolicyHash( m_linkSettings.m_policyHash );
    m_linkSettings.m_requireEncryption = m_settings.m_securityPolicy.m_requireEncryption;
    m_linkSettings.m_requireTokenPolicyHash = m_settings.m_securityPolicy.m_requireTokenPolicyHash;
    m_linkSettings.m_ciphers = m_settings.m_securityPolicy.GetEffectiveCiphers();
    m_linkSettings.m_allowPublicItems = m_settings.m_securityPolicy.m_allowPublicItems;
    m_linkSettings.m_publicItemProtection = m_settings.m_securityPolicy.m_publicItemProtection;

    // the static key, when there is key agreement; it may have come with a plugin since the last call
    EnsureStaticKey();
    m_linkSettings.m_haveStaticKey = m_haveStaticKey;
    memcpy( m_linkSettings.m_staticPrivateKey, m_staticPrivateKey, DRN_HANDSHAKE_KEY_SIZE );
    memcpy( m_linkSettings.m_staticPublicKey, m_staticPublicKey, DRN_HANDSHAKE_KEY_SIZE );

    // this runs for accepted channels too: the plan is made only when the settings changed
    if ( m_planDirty )
        UpdateLinkPlan();
    if ( m_planRefusal.IsNULLOrEmpty() )
    {
        const CDRNLinkPlan& plan = m_linkSettings.m_plan;
        m_linkSettings.m_ackDelayMs = UsToMs( plan.m_ackDelayUs );
        m_linkSettings.m_ackEveryPackets = plan.m_ackEveryPackets;
        m_linkSettings.m_minRetransmitTimeoutMs = UsToMs( plan.m_minRetransmitTimeoutUs );
        m_linkSettings.m_linkTimeoutMs = UsToMs( plan.m_linkTimeoutUs );
        m_linkSettings.m_echoIntervalMs = UsToMs( plan.m_echoIntervalUs );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::RefreshLinkSettings( void )
{GUCEF_TRACE;

    UpdateLinkSettings();
    m_linkSettings.m_maxSendBacklogBytes = m_settings.m_securityPolicy.m_limits.m_maxSendBacklogBytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::EnsureStaticKey( void )
{GUCEF_TRACE;

    if ( m_haveStaticKey )
        return true;
    if ( !CDRNCrypto::IsKeyAgreementAvailable() )
        return false;

    bool haveKey = false;
    if ( !m_settings.m_staticPrivateKey.IsNULLOrEmpty() )
    {
        haveKey = CDRNCrypto::FromHex( m_settings.m_staticPrivateKey.Trim( true ).Trim( false ), m_staticPrivateKey, DRN_HANDSHAKE_KEY_SIZE );
        if ( !haveKey )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: staticPrivateKey is not a key of 32 bytes in hex" );
    }
    else
    if ( !m_settings.m_staticKeyFile.IsNULLOrEmpty() )
    {
        if ( CORE::FileExists( m_settings.m_staticKeyFile ) )
        {
            CORE::CString content;
            haveKey = CORE::LoadTextFileAsString( m_settings.m_staticKeyFile, content ) &&
                      CDRNCrypto::FromHex( content.RemoveChar( '\r' ).RemoveChar( '\n' ).Trim( true ).Trim( false ), m_staticPrivateKey, DRN_HANDSHAKE_KEY_SIZE );
            if ( !haveKey )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: " << m_settings.m_staticKeyFile << " holds no static key" );
        }
        else
        {
            UInt8 publicKey[ DRN_HANDSHAKE_KEY_SIZE ];
            haveKey = CDRNCrypto::GenerateKeyAgreementKeyPair( m_staticPrivateKey, publicKey ) &&
                      CORE::WriteStringAsTextFile( m_settings.m_staticKeyFile, CORE::ConvertBytesToLowerHexString( m_staticPrivateKey, DRN_HANDSHAKE_KEY_SIZE ) + "\n" );
            if ( haveKey )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Made a new static key in " << m_settings.m_staticKeyFile );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Cannot make the static key file " << m_settings.m_staticKeyFile );
            }
        }
    }
    else
    {
        UInt8 publicKey[ DRN_HANDSHAKE_KEY_SIZE ];
        haveKey = CDRNCrypto::GenerateKeyAgreementKeyPair( m_staticPrivateKey, publicKey );
    }

    if ( haveKey )
        haveKey = CDRNCrypto::GetKeyAgreementPublicKey( m_staticPrivateKey, m_staticPublicKey );
    if ( !haveKey )
    {
        memset( m_staticPrivateKey, 0, sizeof( m_staticPrivateKey ) );
        memset( m_staticPublicKey, 0, sizeof( m_staticPublicKey ) );
    }
    m_haveStaticKey = haveKey;
    return haveKey;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::GetPublicKey( UInt8* publicKey ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    if ( !m_haveStaticKey )
        return false;
    memcpy( publicKey, m_staticPublicKey, DRN_HANDSHAKE_KEY_SIZE );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNode::GetPublicKeyString( void ) const
{GUCEF_TRACE;

    UInt8 publicKey[ DRN_HANDSHAKE_KEY_SIZE ];
    if ( !GetPublicKey( publicKey ) )
        return CORE::CString::Empty;
    return CORE::ConvertBytesToLowerHexString( publicKey, DRN_HANDSHAKE_KEY_SIZE );
}

/*-------------------------------------------------------------------------*/

CDRNEndpointList
CDRNNode::GetPublishedEndpoints( void ) const
{GUCEF_TRACE;

    CDRNEndpointList advertised = GetAdvertisedEndpoints();
    CORE::CString key = GetPublicKeyString();
    if ( key.IsNULLOrEmpty() )
        return advertised;
    CDRNEndpointList published;
    for ( UInt32 i=0; i<advertised.GetCount(); ++i )
    {
        CDRNEndpoint endpoint = advertised.Get( i );
        if ( endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
        {
            // the relay endpoints carry what the relay advertised, these what this node does
            endpoint.GetParams().Set( "key", CORE::CVariant( key ) );
            endpoint.GetParams().Set( "policy", CORE::CVariant( m_settings.m_securityPolicy.GetPolicyHashString() ) );
        }
        else
        {
            endpoint.GetParams().Set( "key", CORE::CVariant( key ) );
        }
        published.Add( endpoint );
    }
    return published;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::SetSettings( const CDRNNodeSettings& settings )
{GUCEF_TRACE;

    if ( settings.m_nodeId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: A node needs a node id" );
        return false;
    }
    if ( !settings.m_securityPolicy.IsAuthenticatorAllowed( settings.m_auth.authenticatorType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: The security policy does not allow the authenticator \"" << settings.m_auth.authenticatorType << "\"" );
        return false;
    }

    bool threadingChange = settings.m_ownThread != m_settings.m_ownThread;
    if ( threadingChange )
    {
        MT::CScopeMutex lock( m_nodeLock );
        if ( !m_links.empty() || !m_listeners.empty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: The threading of a node cannot change while it has listeners or links" );
            return false;
        }
    }

    if ( threadingChange && !settings.m_ownThread && !StopOwnThread() )
        return false;

    {
        MT::CScopeMutex lock( m_nodeLock );
        CIDRNAuthenticatorPtr authenticator = settings.m_auth.CreateAuthenticator();
        if ( authenticator.IsNULL() )
            return false;
        if ( settings.m_securityPolicy.m_requireSignedTokens && settings.m_auth.authenticatorType == CDRNTokenAuthenticator::MethodName &&
             !static_cast< CDRNTokenAuthenticator* >( authenticator.GetPointerAlways() )->IsVerifyingSignedTokens() &&
             !settings.m_auth.authenticatorConfig.GetAttributeValueOrChildValueByName( "token" ).IsInitialized() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: The security policy requires signed tokens and the token authenticator has no \"issuerPublicKey\"" );
            return false;
        }

        if ( !m_listeners.empty() || !m_links.empty() || !m_connectors.empty() )
        {
            CDRNLinkPlan plan;
            CORE::CString description;
            CORE::CString refusal;
            if ( !BuildNodeLinkPlan( settings, plan, description, refusal ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Kept the settings of the running node: " << refusal );
                return false;
            }
        }

        bool keyChange = settings.m_staticPrivateKey != m_settings.m_staticPrivateKey || settings.m_staticKeyFile != m_settings.m_staticKeyFile;
        m_settings = settings;
        m_planDirty = true;
        if ( keyChange )
        {
            m_haveStaticKey = false;
            memset( m_staticPrivateKey, 0, sizeof( m_staticPrivateKey ) );
            memset( m_staticPublicKey, 0, sizeof( m_staticPublicKey ) );
        }
        m_authenticator = authenticator;
        RefreshLinkSettings();
        if ( m_settings.m_relayEnabled && GUCEF_NULL == m_relayService )
            m_relayService = GUCEF_NEW CDRNRelayService( *this );
        else
        if ( !m_settings.m_relayEnabled && GUCEF_NULL != m_relayService )
        {
            m_relayService->UnbindAllButMembers();
            if ( 0 == m_relayService->GetBindingCount() )
            {
                GUCEF_DELETE m_relayService;
                m_relayService = GUCEF_NULL;
            }
        }
        UpdatePulseInterval( true );
    }

    if ( threadingChange && settings.m_ownThread )
        return StartOwnThread();
    return true;
}

/*-------------------------------------------------------------------------*/

const CDRNNodeSettings&
CDRNNode::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::StartOwnThread( void )
{GUCEF_TRACE;

    if ( !m_task.IsNULL() )
        return true;

    // the thread of the node is a dedicated task of the task manager, so that every thread of the process is known there
    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_settings.m_threadPoolName );
    if ( threadPool.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: No thread pool \"" << m_settings.m_threadPoolName << "\" for the thread of the node" );
        return false;
    }

    // from now on the application's pulses no longer have the node work: its own thread does. Without the node lock:
    // the unsubscription waits for a pulse under way, which takes the node lock
    m_appPulseObserver.UnsubscribeAllFromObserver();
    m_nodePulseDriver->Shutdown();

    CDRNNodeTaskPtr task( GUCEF_NEW CDRNNodeTask( *this ) );
    m_task = task;
    m_hasOwnThread.Store( 1 );
    CORE::CFutureResult started = threadPool->StartTaskWithConsumer( task );
    if ( started.HasNoFuture() || !task->WaitUntilStarted( OwnThreadStartTimeoutMs ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Failed to start the thread of the node on the thread pool \"" << m_settings.m_threadPoolName << "\"" );
        if ( !started.HasNoFuture() )
            task->RequestTaskToStop( true );
        m_hasOwnThread.Store( 0 );
        m_task.Unlink();
        m_appPulseObserver.SubscribeTo( m_appPulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
        {
            MT::CScopeMutex lock( m_nodeLock );
            UpdatePulseInterval( true );
        }
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNNode: Running on a dedicated task of the thread pool \"" << m_settings.m_threadPoolName << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnOwnThreadStarted( void )
{GUCEF_TRACE;

    // called on the node's own thread when it starts, which drives the node's pulse generator from now on
    MT::CScopeMutex lock( m_nodeLock );
    m_channelReaper->SetOwnerThreadId( MT::GetCurrentThreadID() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::StopOwnThread( void )
{GUCEF_TRACE;

    if ( m_task.IsNULL() )
        return true;

    // waits until the task's thread is done with the node: it takes the node lock in its cycles. A thread that does not
    // end in time keeps its task (and so the node's knowledge of it): it is never left running on a node that goes.
    // The wake ends the wait between its cycles, which lasts up to the idle interval of a node without links
    m_task->RequestTaskToStop( false );
    WakeOwnThread();
    if ( !m_task->WaitUntilEnded( OwnThreadStopTimeoutMs ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNNode: The thread of the node did not end within " << OwnThreadStopTimeoutMs <<
                         " ms (is the node lock held while stopping it?); the node keeps it until it ended" );
        return false;
    }
    m_hasOwnThread.Store( 0 );
    m_task.Unlink();

    // the channels let go of on other threads are destroyed now, from now on wherever they are let go of
    m_channelReaper->SetOwnerThreadId( 0 );
    m_channelReaper->Reap();

    // from now on the application's pulses have the node work again (the task gave the node's pulse generator back to
    // its driver, CDRNNodePulseDriver, which asks the application's for the pulses again)
    m_appPulseObserver.SubscribeTo( m_appPulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::RunThreadCycle( void )
{GUCEF_TRACE;

    // every pulse of the node's pulse generator happens here, under the node lock: the node lock is the first lock the
    // thread that works on the node takes for it (lock order)
    MT::CScopeMutex lock( m_nodeLock );
    const TThreadId previousWorkingThreadId = m_workingThreadId.Load();
    GUCEF_SYSTEM_THREAD_ID_CODE( const TSystemThreadId previousWorkingSystemThreadId = m_workingSystemThreadId.Load(); )
    MT::SThreadIds ownerIds;
    MT::GetCurrentThreadIds( &ownerIds );
    m_workingThreadId.Store( ownerIds.threadId );
    GUCEF_SYSTEM_THREAD_ID_CODE( m_workingSystemThreadId.Store( ownerIds.systemThreadId ); )
    if ( !m_pulseGenerator.IsNULL() )
        m_pulseGenerator->ForceDirectPulse();
    m_workingThreadId.Store( previousWorkingThreadId );
    GUCEF_SYSTEM_THREAD_ID_CODE( m_workingSystemThreadId.Store( previousWorkingSystemThreadId ); )
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnAppPulse( void )
{GUCEF_TRACE;

    // without a thread of its own the node works when the application's pulse generator pulses
    RunThreadCycle();
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsWorkingOnThisThread( void ) const
{GUCEF_TRACE;

    return m_workingThreadId.Load() == MT::GetCurrentThreadID();
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsPumpThread( void ) const
{GUCEF_TRACE;

    // With a thread of its own the node works on that thread, whoever waits for it waits for another thread. Inside work
    // of the node the node lock is held and the work waits for this thread: that is a refusal, not a pump
    if ( IsRunningOwnThread() || IsWorkingOnThisThread() || m_appPulseGenerator.IsNULL() )
        return false;

    // the thread that drives the pulse generator that pulses the node, as the other users of a pulse generator compare
    // it (GetPulseDriverThreadId() against MT::GetCurrentThreadID()); 0 is no thread at all
    const TThreadId driverThreadId = m_appPulseGenerator->GetPulseDriverThreadId();
    return 0 != driverThreadId && driverThreadId == MT::GetCurrentThreadID();
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::PumpOnce( void )
{GUCEF_TRACE;

    if ( !IsPumpThread() )
        return;

    // the cycle the application's pulse makes (OnAppPulse()), on the thread that is the pump: the node's own pulse
    // generator is pulsed under the node lock, nothing foreign is pumped
    RunThreadCycle();

    // the yield ends at once when another thread left work for the node meanwhile (WakeOwnThread(): a job of the pool that
    // ended, a request through the node's pulse generator), else after a millisecond
    WaitForThreadWork( 1 );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::PumpUntil( CIDRNWaitCondition& condition, UInt32 timeoutInMs )
{GUCEF_TRACE;

    const bool pump = IsPumpThread();
    const UInt64 deadline = CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( true )
    {
        if ( condition.IsMet() )
            return true;
        if ( !pump || CDRNClock::NowInMilliseconds() >= deadline )
            return false;
        PumpOnce();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::PostApplicationEvent( CDRNApplicationNotifier& source, const CORE::CEvent& eventid, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // into the mail of the node, which the application's pulse generator delivers (OnPumpedNotify()): the mailbox lock
    // is a leaf, it may be taken under the node lock
    static_cast< CORE::CPumpedObserver& >( AsObserver() ).AddEventToMailbox( &source, eventid, eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::DiscardApplicationEvents( CDRNApplicationNotifier& source )
{GUCEF_TRACE;

    static_cast< CORE::CPumpedObserver& >( AsObserver() ).DiscardMailOf( &source );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnPumpedNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    // the mail of the node carries the node's own events, which do not come here, and those of its objects, which
    // PostApplicationEvent() put there: the node observes no other notifier through its mailbox
    if ( GUCEF_NULL != notifier )
        static_cast< CDRNApplicationNotifier* >( notifier )->DeliverApplicationEvent( eventid, eventdata );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::WakeOwnThread( void )
{GUCEF_TRACE;

    // one post covers every wake until the thread took it: a cycle always follows the wait that takes it
    UInt32 expected = 0;
    if ( m_threadWakePending.CompareExchangeStrong( expected, 1 ) )
        m_threadWake.Post();
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::WaitForThreadWork( UInt32 timeoutInMs )
{GUCEF_TRACE;

    // returns at once when a wake is pending; the flag is cleared after the post is taken, so that a wake that comes
    // later posts again, and one that comes in between is served by the cycle that follows this wait
    if ( 0 == m_threadWake.WaitOrTimeout( timeoutInMs ) )
        m_threadWakePending.Store( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::Start( void )
{GUCEF_TRACE;

    CORE::CString whyNot;
    if ( !m_settings.m_securityPolicy.CanBeHonoured( whyNot ) || m_settings.m_nodeId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Cannot start: " << ( whyNot.IsNULLOrEmpty() ? CORE::CString( "no node id" ) : whyNot ) );
        return false;
    }

    {
        MT::CScopeMutex lock( m_nodeLock );
        m_planDirty = true;
        m_planLogged = false;
        UpdateLinkSettings();
        if ( !PrepareLinkPlan( "start" ) )
            return false;
    }

    if ( m_settings.m_ownThread && m_task.IsNULL() )
    {
        if ( !StartOwnThread() )
            return false;
    }

    bool totalSuccess = true;
    const CDRNEndpointList::TEndpointVector& endpoints = m_settings.m_listenEndpoints.GetEndpoints();
    for ( UInt32 i=0; i<endpoints.size(); ++i )
        totalSuccess = Listen( endpoints[ i ] ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::Stop( void )
{GUCEF_TRACE;

    // the thread takes the node lock, it has to end before the clean up
    StopOwnThread();

    MT::CScopeMutex lock( m_nodeLock );
    m_stopping = true;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
        m_sessions[ i ]->Shutdown();

    if ( GUCEF_NULL != m_relayClient )
        m_relayClient->Shutdown();
    m_ownRelays.Clear();
    m_toldRelays.Clear();
    ++m_endpointsVersion;

    for ( UInt32 i=0; i<m_connectors.size(); ++i )
    {
        m_observer.UnsubscribeFrom( *m_connectors[ i ].GetPointerAlways() );
        m_connectors[ i ]->Cancel();
    }
    m_connectors.clear();

    TDRNPeerLinkVector links;
    links.swap( m_links );
    for ( UInt32 i=0; i<links.size(); ++i )
    {
        CDRNPeerLinkPtr& link = links[ i ];
        m_observer.UnsubscribeFrom( *link.GetPointerAlways() );
        if ( !link->IsClosed() )
        {
            link->Close( DRN_LINKREASON_SHUTDOWN, "the node is shutting down" );
            link->Flush();
        }
        link->SetSessionBinding( GUCEF_NULL, 0 );
    }
    links.clear();
    m_closedLinks.clear();

    TListenerVector listeners;
    listeners.swap( m_listeners );
    for ( UInt32 i=0; i<listeners.size(); ++i )
    {
        m_observer.UnsubscribeFrom( *listeners[ i ].GetPointerAlways() );
        listeners[ i ]->StopListening();
    }
    listeners.clear();

    m_stopping = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::Listen( const CDRNEndpoint& local )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );

    CORE::CString whyNot;
    if ( !m_settings.m_securityPolicy.CanBeHonoured( whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Cannot listen on " << local.ToString() << ": " << whyNot );
        return false;
    }
    if ( !PrepareLinkPlan( "listen on " + local.ToString() ) )
        return false;
    if ( !m_settings.m_securityPolicy.IsChannelTypeAllowed( local.GetChannelType() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: The security policy does not allow channel type \"" << local.GetChannelType() << "\"" );
        return false;
    }

    CIDRNChannelListenerPtr listener( CDRNGlobal::Instance()->GetChannelListenerFactory().Create( local.GetChannelType() ) );
    if ( listener.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: No listener for channel type \"" << local.GetChannelType() << "\"" );
        return false;
    }
    listener->SetPulseGenerator( m_pulseGenerator );
    listener->SetDrivingPulseGenerator( GetPulseGenerator() );
    listener->ApplySecurityPolicy( m_settings.m_securityPolicy );
    m_observer.SubscribeTo( listener.GetPointerAlways(), CIDRNChannelListener::ChannelAcceptedEvent );
    if ( !listener->Listen( local ) )
    {
        m_observer.UnsubscribeFrom( *listener.GetPointerAlways() );
        return false;
    }
    m_listeners.push_back( listener );
    ++m_endpointsVersion;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::StopListening( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    ++m_endpointsVersion;
    for ( UInt32 i=0; i<m_listeners.size(); ++i )
        m_listeners[ i ]->StopListening();
}

/*-------------------------------------------------------------------------*/

CDRNEndpointList
CDRNNode::GetListenEndpoints( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    CDRNEndpointList endpoints;
    for ( UInt32 i=0; i<m_listeners.size(); ++i )
    {
        if ( m_listeners[ i ]->IsListening() )
            endpoints.Add( m_listeners[ i ]->GetListenEndpoint() );
    }
    // the relay comes last: a peer that can reach the node directly does so
    if ( GUCEF_NULL != m_relayClient )
        m_relayClient->GetBoundEndpoints( endpoints );
    return endpoints;
}

/*-------------------------------------------------------------------------*/

CDRNConnectorPtr
CDRNNode::Connect( const CDRNEndpointList& remote, const CDRNAuthSettings* credentials )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    for ( UInt32 i=0; i<remote.GetCount(); ++i )
        AddToldRelay( remote.Get( i ) );
    return StartConnector( remote, GUCEF_NULL != credentials ? *credentials : m_settings.m_auth, false );
}

/*-------------------------------------------------------------------------*/

CDRNConnectorPtr
CDRNNode::ConnectToNamedEndpoints( const CDRNEndpointList& remote, bool triesAllWays )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    return StartConnector( remote, m_settings.m_auth, triesAllWays );
}

/*-------------------------------------------------------------------------*/

CDRNConnectorPtr
CDRNNode::StartConnector( const CDRNEndpointList& remote, const CDRNAuthSettings& credentials, bool triesAllWays )
{GUCEF_TRACE;

    // of a relay reached under several addresses the one this node knows, see CreateChannel()
    CDRNEndpointList reachable;
    bool isRelayOnly = HasRelayOnlySession();
    for ( UInt32 i=0; i<remote.GetCount(); ++i )
    {
        CDRNEndpoint resolved;
        reachable.Add( isRelayOnly && ResolveOwnRelay( remote.Get( i ), resolved ) ? resolved : remote.Get( i ) );
    }

    // without a plan the links of the connector close at their start and it reports the failure
    PrepareLinkPlan( "connect" );

    CDRNConnectorPtr connector = CDRNConnector::CreateSharedObj();
    connector->Initialize( this, reachable, credentials, m_settings.m_connectTimeoutMs, m_settings.m_connectAttemptDelayMs );
    connector->SetTriesAllWays( triesAllWays );
    m_connectors.push_back( connector );
    UpdatePulseInterval( false );
    connector->Start();
    return connector;
}

/*-------------------------------------------------------------------------*/

CDRNConnectorPtr
CDRNNode::ConnectToService( const CDRNEndpointList& remote, const UInt8* servicePolicyHash )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );

    PrepareLinkPlan( "connect to a service" );

    CDRNConnectorPtr connector = CDRNConnector::CreateSharedObj();
    connector->Initialize( this, remote, m_settings.m_auth, m_settings.m_connectTimeoutMs, m_settings.m_connectAttemptDelayMs );
    connector->SetServicePolicyHash( servicePolicyHash );
    m_connectors.push_back( connector );
    UpdatePulseInterval( false );
    connector->Start();
    return connector;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNNode::CreateLink( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );

    CDRNPeerLinkPtr link = CDRNPeerLink::CreateSharedObj();
    link->SetChannelReaper( m_channelReaper );
    m_observer.SubscribeTo( link.GetPointerAlways() );
    m_links.push_back( link );
    UpdatePulseInterval( false );
    return link;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::GetLinks( TDRNPeerLinkVector& links ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    links.clear();
    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        if ( !m_links[ i ]->IsClosed() )
            links.push_back( m_links[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetLinkCount( bool operationalOnly ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        if ( operationalOnly ? m_links[ i ]->IsOperational() : !m_links[ i ]->IsClosed() )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

CDRNSession*
CDRNNode::CreateSession( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    CDRNSession* session = GUCEF_NEW CDRNSession( *this );
    m_sessions.push_back( session );
    return session;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::DestroySession( CDRNSession* session )
{GUCEF_TRACE;

    bool found = false;
    {
        MT::CScopeMutex lock( m_nodeLock );
        for ( UInt32 i=0; i<m_sessions.size(); ++i )
        {
            if ( m_sessions[ i ] == session )
            {
                m_sessions.erase( m_sessions.begin() + i );
                session->Shutdown();
                found = true;
                break;
            }
        }
    }

    // without the node lock: the session lets go of its mail, which waits for a delivery under way on the thread of the
    // application's pulse generator, whose handlers may take the node lock
    if ( found )
        GUCEF_DELETE session;
}

/*-------------------------------------------------------------------------*/

const CDRNNode::TSessionVector&
CDRNNode::GetSessions( void ) const
{GUCEF_TRACE;

    return m_sessions;
}

/*-------------------------------------------------------------------------*/

CDRNSession*
CDRNNode::FindSession( const CORE::CString& sessionName ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        CDRNSession* session = m_sessions[ i ];
        if ( session->GetName() == sessionName && session->IsActive() )
            return session;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::SetAccessPolicy( CIDRNAccessPolicy* policy )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    m_accessPolicy = GUCEF_NULL != policy ? policy : m_defaultAccessPolicy;
}

/*-------------------------------------------------------------------------*/

CIDRNAccessPolicy&
CDRNNode::GetAccessPolicy( void )
{GUCEF_TRACE;

    return *m_accessPolicy;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::SetBanList( CIDRNBanList* banList )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    m_banList = banList;
    m_linkSettings.m_banList = banList;
}

/*-------------------------------------------------------------------------*/

CIDRNBanList*
CDRNNode::GetBanList( void ) const
{GUCEF_TRACE;

    return m_banList;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetUnhandledMessageCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    return m_unhandledMessages;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnUnhandledMessage( const CDRNPeerLink& link, const CDRNLinkMessage& message, const char* why )
{GUCEF_TRACE;

    // a newer peer may use a class this node does not know: counted, logged at most once per second, never the payload
    ++m_unhandledMessages;
    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( 0 != m_lastUnhandledLog && now - m_lastUnhandledLog < 1000000 )
        return;
    m_lastUnhandledLog = now;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Dropped a message of class " << (UInt32) message.m_msgClass << " opcode " << message.m_opcode <<
                       " from node \"" << link.GetRemoteNodeId() << "\" (protocol 2." << (UInt32) link.GetRemoteProtocolMinor() << "): " << why <<
                       "; " << m_unhandledMessages << " so far" );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetPendingHandshakeCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        const CDRNPeerLink& link = *m_links[ i ];
        if ( !link.IsInitiator() && !link.IsClosed() && !link.IsOperational() && CDRNPeerLink::LINKSTATE_CLOSING != link.GetState() )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetRefusedAcceptCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    return m_refusedForPolicy + m_refusedForBan + m_refusedForPending + m_refusedForRate;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::GetTelemetry( CORE::CDataNode& telemetry ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    telemetry.SetName( "DRNNodeTelemetry" );
    telemetry.SetAttribute( "nodeId", m_settings.m_nodeId );
    telemetry.SetAttribute( "policyHash", m_settings.m_securityPolicy.GetPolicyHashString() );
    telemetry.SetAttribute( "links", (UInt32) m_links.size() );
    telemetry.SetAttribute( "pendingHandshakes", GetPendingHandshakeCount() );
    telemetry.SetAttribute( "refusedForPolicy", m_refusedForPolicy );
    telemetry.SetAttribute( "refusedForBan", m_refusedForBan );
    telemetry.SetAttribute( "refusedForPendingHandshakes", m_refusedForPending );
    telemetry.SetAttribute( "refusedForHandshakeRate", m_refusedForRate );
    telemetry.SetAttribute( "unhandledMessages", m_unhandledMessages );
    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        CORE::CDataNode* linkNode = telemetry.AddChild( "Link" );
        if ( GUCEF_NULL != linkNode )
            m_links[ i ]->GetTelemetry( *linkNode );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNode::GetAddressKey( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    // the host without the port; a relayed peer is known by its relay address only
    if ( remote.GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) )
        return remote.GetAddress();
    CORE::CString host = remote.GetHost();
    return host.IsNULLOrEmpty() ? remote.GetAddress() : CDRNEndpoint::GetAddressKey( host );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNode::GetPeerHost( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    if ( remote.GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) )
        return remote.GetAddress();
    CORE::CString host = remote.GetHost();
    return host.IsNULLOrEmpty() ? remote.GetAddress() : host;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsCountedAsIPv6( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    // an address which carries an IPv4 address has that one as its key, and counts as IPv4
    if ( remote.GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) )
        return false;
    return GetAddressKey( remote ).HasChar( ':', true ) >= 0;
}

/*-------------------------------------------------------------------------*/

CDRNNode::CHandshakeWindow*
CDRNNode::FindRoomForWindow( THandshakeWindowMap& windows, const CORE::CString& key, UInt64 nodeNow )
{GUCEF_TRACE;

    THandshakeWindowMap::iterator found = windows.find( key );
    if ( found != windows.end() )
        return &(*found).second;

    if ( windows.size() >= MaxTrackedAddresses )
    {
        PurgeHandshakeWindows( windows, nodeNow );

        // IPv4 addresses are hard to come by: no new ones until the windows run out. Those of IPv6 are not, the oldest
        // eighth goes, so that the passes over the table stay rare
        if ( windows.size() >= MaxTrackedAddresses && &windows == &m_handshakeWindows )
            return GUCEF_NULL;
        if ( windows.size() >= MaxTrackedAddresses )
        {
            GUCEF::vector< UInt64 > starts;
            starts.reserve( windows.size() );
            for ( THandshakeWindowMap::iterator i=windows.begin(); i!=windows.end(); ++i )
                starts.push_back( (*i).second.windowStart );
            std::nth_element( starts.begin(), starts.begin() + starts.size() / 8, starts.end() );
            const UInt64 oldest = starts[ starts.size() / 8 ];

            UInt32 toRemove = (UInt32) starts.size() / 8;
            THandshakeWindowMap::iterator i = windows.begin();
            while ( i != windows.end() && toRemove > 0 )
            {
                // of a banned address too: the ban refuses it before its rate is looked at
                if ( (*i).second.windowStart <= oldest )
                {
                    windows.erase( i++ );
                    --toRemove;
                }
                else
                    ++i;
            }
            if ( windows.size() >= MaxTrackedAddresses )
                return GUCEF_NULL;
        }
    }
    return &windows[ key ];
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::TakeHandshakeSlot( const CORE::CString& address, UInt64 nodeNow )
{GUCEF_TRACE;

    UInt32 maxPerMinute = m_settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute;
    if ( 0 == maxPerMinute )
        return true;

    CHandshakeWindow* wide = GUCEF_NULL;
    const CORE::CString wideKey = CDRNEndpoint::GetWideAddressKey( address );
    if ( !wideKey.IsNULLOrEmpty() )
    {
        wide = FindRoomForWindow( m_handshakeWindowsWide, wideKey, nodeNow );
        if ( GUCEF_NULL == wide )
            return false;
        if ( 0 == wide->count || nodeNow >= wide->windowStart + HandshakeWindowUs )
        {
            wide->windowStart = nodeNow;
            wide->count = 0;
        }
        if ( wide->count >= maxPerMinute * WideHandshakeFactor )
            return false;
    }

    THandshakeWindowMap& windows = address.HasChar( ':', true ) >= 0 ? m_handshakeWindows6 : m_handshakeWindows;
    CHandshakeWindow* window = FindRoomForWindow( windows, address, nodeNow );
    if ( GUCEF_NULL == window )
        return false;
    if ( 0 == window->count || nodeNow >= window->windowStart + HandshakeWindowUs )
    {
        window->windowStart = nodeNow;
        window->count = 0;
    }
    if ( window->count >= maxPerMinute )
        return false;
    ++window->count;
    if ( GUCEF_NULL != wide )
        ++wide->count;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::PurgeHandshakeWindows( UInt64 nodeNow )
{GUCEF_TRACE;

    PurgeHandshakeWindows( m_handshakeWindows, nodeNow );
    PurgeHandshakeWindows( m_handshakeWindows6, nodeNow );
    PurgeHandshakeWindows( m_handshakeWindowsWide, nodeNow );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::PurgeHandshakeWindows( THandshakeWindowMap& windows, UInt64 nodeNow )
{GUCEF_TRACE;

    THandshakeWindowMap::iterator i = windows.begin();
    while ( i != windows.end() )
    {
        if ( nodeNow >= (*i).second.windowStart + HandshakeWindowUs )
            windows.erase( i++ );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::MayAccept( const CIDRNChannelPtr& channel, UInt64 nodeNow )
{GUCEF_TRACE;

    const CDRNSecurityPolicy& policy = m_settings.m_securityPolicy;
    CDRNEndpoint remote = channel->GetRemoteEndpoint();
    if ( !policy.IsChannelTypeAllowed( channel->GetChannelType() ) )
    {
        ++m_refusedForPolicy;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNNode: Refused a channel of type \"" << channel->GetChannelType() << "\" from " << remote.ToString() << ": not allowed by the security policy" );
        return false;
    }

    // the answer to a HELLO has the node id and the public key, by which who finds this address knows whose it is
    if ( !channel->IsRelayed() && !IsAlwaysRelayed( channel->GetChannelType() ) && HasRelayOnlySession() )
    {
        ++m_refusedForPolicy;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNNode: Refused a channel from " << remote.ToString() << ": a session of this node links through relays only" );
        return false;
    }

    CORE::CString address = GetAddressKey( remote );
    const CORE::CString peerHost = GetPeerHost( remote );
    CDRNBanEntry ban;
    if ( GUCEF_NULL != m_banList && m_banList->IsAddressBanned( peerHost, &ban ) )
    {
        ++m_refusedForBan;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Refused a channel from banned address " << peerHost << ": " << ban.m_reason );
        return false;
    }

    UInt32 maxPending = policy.m_limits.m_maxPendingHandshakes;
    // each family has the limit to itself, so that the one cannot lock out the other
    UInt32 pending = 0;
    if ( 0 != maxPending && GetPendingHandshakeCount() >= maxPending )
    {
        const bool isIPv6 = IsCountedAsIPv6( remote );
        for ( UInt32 i=0; i<m_links.size(); ++i )
        {
            const CDRNPeerLink& link = *m_links[ i ];
            if ( !link.IsInitiator() && !link.IsClosed() && !link.IsOperational() && CDRNPeerLink::LINKSTATE_CLOSING != link.GetState() &&
                 IsCountedAsIPv6( link.GetRemoteEndpoint() ) == isIPv6 )
            {
                ++pending;
            }
        }
    }
    if ( 0 != maxPending && pending >= maxPending )
    {
        ++m_refusedForPending;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Refused a channel from " << remote.ToString() << ": " << maxPending << " handshakes are pending already" );
        return false;
    }

    if ( !TakeHandshakeSlot( address, nodeNow ) )
    {
        ++m_refusedForRate;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Refused a channel from " << address << ": too many handshakes from that address" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNNode::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    // the node's own pulse generator is driven by the application's, or by the node's task
    if ( IsRunningOwnThread() )
        return m_pulseGenerator;
    return m_appPulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNNode::GetWorkPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNNode::GetAppPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_appPulseGenerator;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsRunningOwnThread( void ) const
{GUCEF_TRACE;

    // asked for by any thread, also while the node starts or stops its thread
    return 0 != m_hasOwnThread.Load();
}

/*-------------------------------------------------------------------------*/

MT::CMutex&
CDRNNode::GetLock( void ) const
{GUCEF_TRACE;

    return m_nodeLock;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNNode::GetNodeTime( void ) const
{GUCEF_TRACE;

    return CDRNClock::NowInMicroseconds();
}

/*-------------------------------------------------------------------------*/

const CDRNLinkSettings&
CDRNNode::GetLinkSettings( void ) const
{GUCEF_TRACE;

    return m_linkSettings;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnChannelAccepted( const CIDRNChannelPtr& channel )
{GUCEF_TRACE;

    if ( m_stopping || channel.IsNULL() )
        return;

    // nothing of a peer is kept before it passes the policy, the ban list and the handshake limits
    if ( !MayAccept( channel, CDRNClock::NowInMicroseconds() ) )
    {
        CIDRNChannelPtr refused = channel;
        refused->Close();
        return;
    }

    if ( !m_haveStaticKey )
        RefreshLinkSettings();
    CDRNPeerLinkPtr link = CreateLink();
    CDRNLinkSettings settings = m_linkSettings;
    settings.m_linkId = m_nextLinkId++;
    link->StartAccept( channel, settings, m_authenticator );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    switch ( message.m_msgClass )
    {
        case DRN_MSGCLASS_SESSION:
        case DRN_MSGCLASS_APP:
        case DRN_MSGCLASS_REPL:
        case DRN_MSGCLASS_STREAM:
        case DRN_MSGCLASS_BULK:
        case DRN_MSGCLASS_RPC:
        case DRN_MSGCLASS_RESOURCE:
        case DRN_MSGCLASS_LOCKSTEP:
        {
            CDRNSession* session = link->GetSession();
            if ( GUCEF_NULL != session )
            {
                session->OnLinkMessage( link, message );
                return;
            }

            if ( DRN_MSGCLASS_SESSION == message.m_msgClass && DRN_SESSION_JOIN == message.m_opcode )
            {
                CDRNWireReader reader( message.m_payload );
                CORE::CString sessionName;
                reader.ReadString( sessionName );
                session = FindSession( sessionName );
                // a member that links through relays only is not found at its address: the answer is the same as for any other name
                if ( GUCEF_NULL != session && !session->m_meshLinks->IsHiddenFrom( *link ) )
                {
                    session->OnJoinRequest( link, message );
                    return;
                }

                CORE::CDynamicBuffer reply;
                CDRNWireWriter writer( reply );
                writer.WriteVarUInt32( DRN_JOIN_NO_SUCH_SESSION );
                writer.WriteString( "no session \"" + sessionName + "\" here" );
                link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_JOINED, reply );
                link->Flush();
                return;
            }
            if ( DRN_MSGCLASS_SESSION == message.m_msgClass && DRN_SESSION_JOINED == message.m_opcode )
            {
                for ( UInt32 i=0; i<m_sessions.size(); ++i )
                    if ( m_sessions[ i ]->m_reconnector->OnMeetingAnswer( *link, message ) )
                        return;
            }
            OnUnhandledMessage( *link, message, "the link belongs to no session" );
            return;
        }
        case DRN_MSGCLASS_RELAY:
        {
            if ( GUCEF_NULL != m_relayClient && m_relayClient->OnLinkMessage( link, message ) )
                return;
            if ( GUCEF_NULL == m_relayService && DRN_RELAY_BIND == message.m_opcode )
            {
                CDRNWireReader reader( message.m_payload );
                CORE::CString realm;
                if ( reader.ReadString( realm ) && PassesOnFor( *link, realm ) )
                    m_relayService = GUCEF_NEW CDRNRelayService( *this );
            }
            if ( GUCEF_NULL != m_relayService && m_relayService->OnLinkMessage( link, message ) )
                return;
            if ( DRN_RELAY_BIND == message.m_opcode )
            {
                // an answer to a binding that ended here has the same opcode: to answer that too would go on without end
                CDRNWireReader reader( message.m_payload );
                CORE::CString realm;
                UInt32 requestedId = 0;
                CORE::CString token;
                if ( !reader.ReadString( realm ) || !reader.ReadVarUInt32( requestedId ) || !reader.ReadString( token ) )
                    return;
                CORE::CDynamicBuffer reply;
                CDRNWireWriter writer( reply );
                writer.WriteVarUInt32( DRN_RELAY_BIND_NO_SERVICE );
                writer.WriteVarUInt32( 0 );
                writer.WriteString( CORE::CString::Empty );
                link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_RELAY, DRN_RELAY_BIND, reply );
            }
            return;
        }
        default:
        {
            OnUnhandledMessage( *link, message, "unknown message class" );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnRelayBindingChanged( const CDRNEndpoint& endpoint, bool bound, const CORE::CString& reason )
{GUCEF_TRACE;

    ++m_endpointsVersion;
    CORE::TCloneableString eventData( bound ? endpoint.ToString() : reason );
    if ( IsRunningOwnThread() )
        NotifyObserversFromThread( bound ? RelayBoundEvent : RelayBindingLostEvent, &eventData );
    else
        NotifyObservers( bound ? RelayBoundEvent : RelayBindingLostEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::BindAtRelay( const CDRNEndpoint& relayService, const CORE::CString& realm, UInt32 requestedId, const CORE::CString* token )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    if ( !m_relayClient->Bind( relayService, realm, requestedId, GUCEF_NULL != token ? *token : m_settings.m_relayToken ) )
        return false;

    CDRNEndpoint relay( CDRNEndpoint::ChannelTypeRelay, CDRNEndpoint::MakeHostAndPort( relayService.GetHost(), relayService.GetPort() ) + "/" + realm + "/0" );
    relay.GetParams().Set( "via", CORE::CVariant( relayService.GetChannelType() ) );
    CORE::CString policy = relayService.GetParams().GetValueAlways( "policy" ).AsString( CORE::CString::Empty, true );
    CORE::CString key = relayService.GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
    if ( !policy.IsNULLOrEmpty() )
        relay.GetParams().Set( "relayPolicy", CORE::CVariant( policy ) );
    if ( !key.IsNULLOrEmpty() )
        relay.GetParams().Set( "relayKey", CORE::CVariant( key ) );
    AddToldRelay( relay );
    for ( UInt32 i=0; i<m_ownRelays.GetCount(); ++i )
        if ( m_ownRelays.Get( i ).GetAddress() == relay.GetAddress() && GetRelayVia( m_ownRelays.Get( i ) ) == GetRelayVia( relay ) )
            return true;
    m_ownRelays.Add( relay );
    ++m_endpointsVersion;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::AddToldRelay( const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    if ( endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay || 0 == endpoint.GetPort() )
        return;
    for ( UInt32 i=0; i<m_toldRelays.GetCount(); ++i )
    {
        const CDRNEndpoint& told = m_toldRelays.Get( i );
        if ( told.GetPort() != endpoint.GetPort() || !told.GetHost().Equals( endpoint.GetHost(), false ) || GetRelayVia( told ) != GetRelayVia( endpoint ) )
            continue;
        // the key and the policy given last, one that is left out takes nothing back
        CORE::CString relayPolicy = endpoint.GetParams().GetValueAlways( "relayPolicy" ).AsString( CORE::CString::Empty, true );
        CORE::CString relayKey = GetRelayKey( endpoint );
        CDRNEndpointList relays;
        for ( UInt32 n=0; n<m_toldRelays.GetCount(); ++n )
        {
            CDRNEndpoint relay = m_toldRelays.Get( n );
            // Set() adds to the values that are there
            if ( n == i && !relayPolicy.IsNULLOrEmpty() )
            {
                relay.GetParams().Delete( CORE::CString( "relayPolicy" ) );
                relay.GetParams().Set( "relayPolicy", CORE::CVariant( relayPolicy ) );
            }
            if ( n == i && !relayKey.IsNULLOrEmpty() )
            {
                relay.GetParams().Delete( CORE::CString( "relayKey" ) );
                relay.GetParams().Set( "relayKey", CORE::CVariant( relayKey ) );
            }
            relays.Add( relay );
        }
        m_toldRelays = relays;
        return;
    }
    m_toldRelays.Add( endpoint );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsToldRelay( const CDRNEndpoint& endpoint, CORE::CString& relayPolicy, CORE::CString& relayKey ) const
{GUCEF_TRACE;

    relayPolicy = endpoint.GetParams().GetValueAlways( "relayPolicy" ).AsString( CORE::CString::Empty, true );
    relayKey = GetRelayKey( endpoint );
    for ( UInt32 i=0; i<m_toldRelays.GetCount(); ++i )
    {
        // whoever has the key proves it in the handshake, so the address may be any
        const CDRNEndpoint& told = m_toldRelays.Get( i );
        CORE::CString toldKey = GetRelayKey( told );
        bool isSameAddress = told.GetPort() == endpoint.GetPort() && told.GetHost().Equals( endpoint.GetHost(), false ) && GetRelayVia( told ) == GetRelayVia( endpoint );
        if ( !isSameAddress && ( toldKey.IsNULLOrEmpty() || !toldKey.Equals( relayKey, false ) ) )
            continue;
        CORE::CString toldPolicy = told.GetParams().GetValueAlways( "relayPolicy" ).AsString( CORE::CString::Empty, true );
        if ( !toldPolicy.IsNULLOrEmpty() )
            relayPolicy = toldPolicy;
        if ( !toldKey.IsNULLOrEmpty() )
            relayKey = toldKey;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsUnproven( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    const CDRNSession* session = link.GetSession();
    return GUCEF_NULL != session && session->m_meshLinks->IsPendingLink( link );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::PassesOnFor( const CDRNPeerLink& link, const CORE::CString& realm ) const
{GUCEF_TRACE;

    const CDRNSession* session = link.GetSession();
    if ( GUCEF_NULL == session || !session->IsElectionOn() )
        return false;
    const CDRNSession::CMember* member = session->GetMember( link.GetSessionPeerId() );
    return GUCEF_NULL != member && !member->isLocal && member->known && session->GetAnyLink( *member ) == &link &&
           realm == CDRNRelayService::GetMemberRealm( session->GetSettings().m_sessionName );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::HasOwnRelay( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    CORE::CString ownKey = GetPublicKeyString();
    for ( UInt32 i=0; i<m_ownRelays.GetCount(); ++i )
    {
        // at the relay service of this very node others would find it by its address
        CORE::CString relayKey = GetRelayKey( m_ownRelays.Get( i ) );
        if ( relayKey.IsNULLOrEmpty() || !relayKey.Equals( ownKey, false ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::SplitRelayPath( const CDRNEndpoint& endpoint, CORE::CString& realm, CORE::CString& peerId )
{GUCEF_TRACE;

    CORE::CString path = endpoint.GetPath();
    if ( path.Length() < 4 || '/' != path[ 0 ] )
        return false;
    CORE::CString rest = path.SubstrFromRange( 1, path.Length() );
    Int32 slash = rest.HasChar( '/', false );
    if ( slash <= 0 || (UInt32) slash + 1 >= rest.Length() )
        return false;
    realm = rest.SubstrToIndex( (UInt32) slash, true );
    peerId = rest.SubstrFromRange( (UInt32) slash + 1, rest.Length() );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNode::GetRelayVia( const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    return endpoint.GetParams().GetValueAlways( "via", CORE::CVariant( CDRNEndpoint::ChannelTypeUdp ) ).AsString( CDRNEndpoint::ChannelTypeUdp, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNNode::GetRelayKey( const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    return endpoint.GetParams().GetValueAlways( "relayKey" ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::AreAtSameRelay( const CDRNEndpoint& endpoint, const CDRNEndpoint& other )
{GUCEF_TRACE;

    CORE::CString realm;
    CORE::CString otherRealm;
    CORE::CString peerId;
    if ( endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay || other.GetChannelType() != CDRNEndpoint::ChannelTypeRelay ||
         0 == endpoint.GetPort() || !SplitRelayPath( endpoint, realm, peerId ) || !SplitRelayPath( other, otherRealm, peerId ) || realm != otherRealm )
        return false;
    if ( endpoint.GetPort() == other.GetPort() && endpoint.GetHost().Equals( other.GetHost(), false ) && GetRelayVia( endpoint ) == GetRelayVia( other ) )
        return true;
    CORE::CString key = GetRelayKey( endpoint );
    return !key.IsNULLOrEmpty() && key.Equals( GetRelayKey( other ), false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::ResolveOwnRelay( const CDRNEndpoint& endpoint, CDRNEndpoint& resolved ) const
{GUCEF_TRACE;

    if ( IsAlwaysRelayed( endpoint.GetChannelType() ) )
    {
        CORE::CString key = endpoint.GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
        CDRNEndpoint result( endpoint.GetChannelType(), endpoint.GetAddress() );
        if ( !key.IsNULLOrEmpty() )
            result.GetParams().Set( "key", CORE::CVariant( key ) );
        resolved = result;
        return true;
    }

    MT::CScopeMutex lock( m_nodeLock );
    for ( UInt32 i=0; i<m_ownRelays.GetCount(); ++i )
        if ( ResolveAtRelay( endpoint, m_ownRelays.Get( i ), resolved ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::SetPlatformRelay( const CORE::CString& channelType, bool isAlwaysRelayed )
{GUCEF_TRACE;

    CORE::CString type = channelType.Lowercase();
    if ( type.IsNULLOrEmpty() || type == CDRNEndpoint::ChannelTypeUdp || type == CDRNEndpoint::ChannelTypeTcp ||
         type == CDRNEndpoint::ChannelTypeWebSocket || type == CDRNEndpoint::ChannelTypeRelay )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: \"" << channelType << "\" is not a channel type of a platform with relays of its own" );
        return false;
    }
    MT::CScopeMutex lock( PlatformRelaysLock );
    PlatformRelays[ type ] = isAlwaysRelayed;
    ++PlatformRelaysVersion;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsPlatformRelay( const CORE::CString& channelType )
{GUCEF_TRACE;

    MT::CScopeMutex lock( PlatformRelaysLock );
    return PlatformRelays.end() != PlatformRelays.find( channelType.Lowercase() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsAlwaysRelayed( const CORE::CString& channelType )
{GUCEF_TRACE;

    MT::CScopeMutex lock( PlatformRelaysLock );
    TPlatformRelayMap::const_iterator found = PlatformRelays.find( channelType.Lowercase() );
    return PlatformRelays.end() != found && (*found).second;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::HasAlwaysRelayedPlatform( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( PlatformRelaysLock );
    for ( TPlatformRelayMap::const_iterator i=PlatformRelays.begin(); i!=PlatformRelays.end(); ++i )
        if ( (*i).second )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::ResolveAtRelay( const CDRNEndpoint& endpoint, const CDRNEndpoint& relay, CDRNEndpoint& resolved )
{GUCEF_TRACE;

    CORE::CString realm;
    CORE::CString peerId;
    if ( !AreAtSameRelay( endpoint, relay ) || !SplitRelayPath( endpoint, realm, peerId ) )
        return false;
    CORE::CString policy = relay.GetParams().GetValueAlways( "relayPolicy" ).AsString( CORE::CString::Empty, true );
    CORE::CString relayKey = GetRelayKey( relay );
    CORE::CString key = endpoint.GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
    CDRNEndpoint result( CDRNEndpoint::ChannelTypeRelay, CDRNEndpoint::MakeHostAndPort( relay.GetHost(), relay.GetPort() ) + "/" + realm + "/" + peerId );
    result.GetParams().Set( "via", CORE::CVariant( GetRelayVia( relay ) ) );
    if ( !policy.IsNULLOrEmpty() )
        result.GetParams().Set( "relayPolicy", CORE::CVariant( policy ) );
    if ( !relayKey.IsNULLOrEmpty() )
        result.GetParams().Set( "relayKey", CORE::CVariant( relayKey ) );
    if ( !key.IsNULLOrEmpty() )
        result.GetParams().Set( "key", CORE::CVariant( key ) );
    resolved = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::HasRelayOnlySession( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        CDRNSession::TSessionState state = m_sessions[ i ]->GetState();
        if ( CDRNSession::SESSIONSTATE_IDLE != state && CDRNSession::SESSIONSTATE_CLOSED != state && m_sessions[ i ]->GetSettings().m_relayOnly )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNNode::IsBoundAtRelay( const CDRNEndpoint& relayService, const CORE::CString& realm ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    return m_relayClient->IsBound( relayService, realm );
}

/*-------------------------------------------------------------------------*/

CDRNEndpointList
CDRNNode::GetRelayEndpoints( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    CDRNEndpointList endpoints;
    m_relayClient->GetBoundEndpoints( endpoints );
    return endpoints;
}

/*-------------------------------------------------------------------------*/

CDRNRelayService*
CDRNNode::GetRelayService( void ) const
{GUCEF_TRACE;

    return m_relayService;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::SetAdvertisedEndpoints( const CDRNEndpointList& endpoints )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    m_advertisedEndpoints = endpoints;
    ++m_endpointsVersion;
}

/*-------------------------------------------------------------------------*/

CDRNEndpointList
CDRNNode::GetAdvertisedEndpoints( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    CDRNEndpointList endpoints = m_advertisedEndpoints.IsEmpty() ? GetListenEndpoints() : m_advertisedEndpoints;
    if ( !m_advertisesRelaysOnly )
        return endpoints;
    CDRNEndpointList relayed;
    for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
    {
        CDRNEndpoint resolved;
        if ( endpoints.Get( i ).GetChannelType() == CDRNEndpoint::ChannelTypeRelay )
            relayed.Add( endpoints.Get( i ) );
        else
        if ( IsAlwaysRelayed( endpoints.Get( i ).GetChannelType() ) && ResolveOwnRelay( endpoints.Get( i ), resolved ) )
            relayed.Add( resolved );
    }
    return relayed;
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::SetAdvertisesRelaysOnly( bool relaysOnly )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    m_advertisesRelaysOnly = relaysOnly;
    ++m_endpointsVersion;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNode::GetEndpointsVersion( void ) const
{GUCEF_TRACE;

    // both only rise
    MT::CScopeMutex lock( m_nodeLock );
    MT::CScopeMutex platformLock( PlatformRelaysLock );
    return m_endpointsVersion + PlatformRelaysVersion;
}

/*-------------------------------------------------------------------------*/

CIDRNChannelPtr
CDRNNode::CreateChannel( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    if ( remote.GetChannelType() == CDRNEndpoint::ChannelTypeRelay )
    {
        if ( !HasRelayOnlySession() )
            return m_relayClient->CreateChannel( remote );

        // whoever runs the relay of the endpoint would learn the address this node hides. The key of a relay is no secret,
        // so an endpoint with the key of an own relay and another address is refused too
        CDRNEndpoint resolved;
        if ( m_relayClient->IsEndpointOverLink( remote ) )
            return m_relayClient->CreateChannel( remote );
        if ( ResolveOwnRelay( remote, resolved ) && resolved.GetAddress().Equals( remote.GetAddress(), false ) && GetRelayVia( resolved ) == GetRelayVia( remote ) )
            return m_relayClient->CreateChannel( remote );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Not connecting to " << remote.ToString() << ": a session of this node links through relays only, and this is not a relay it was told to bind at" );
        return CIDRNChannelPtr();
    }
    if ( IsPlatformRelay( remote.GetChannelType() ) && !IsAlwaysRelayed( remote.GetChannelType() ) && HasRelayOnlySession() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNNode: Not connecting to " << remote.ToString() << ": a session of this node links through relays only, and the platform is not set to relay every link" );
        return CIDRNChannelPtr();
    }
    return CIDRNChannelPtr( CDRNGlobal::Instance()->GetChannelFactory().Create( remote.GetChannelType() ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnLinkClosed( CDRNPeerLink* link, const CDRNLinkClosedInfo& info )
{GUCEF_TRACE;

    CDRNPeerLinkPtr linkPtr = link->GetSharedPtr();
    CDRNSession* session = link->GetSession();
    if ( GUCEF_NULL != session )
        session->OnLinkClosed( link );
    if ( GUCEF_NULL != m_relayService )
        m_relayService->OnLinkClosed( link );
    if ( GUCEF_NULL != m_relayClient )
        m_relayClient->OnLinkClosed( link );

    CDRNNodeLinkEventData eventData;
    eventData.GetData().m_link = linkPtr;
    eventData.GetData().m_closedInfo = info;
    if ( IsRunningOwnThread() )
        NotifyObserversFromThread( LinkClosedEvent, &eventData );
    else
        NotifyObservers( LinkClosedEvent, &eventData );

    // let go of the link at the next pulse, not from within its own notification
    m_closedLinks.push_back( linkPtr );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnPulse( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_nodeLock );
    UInt64 now = CDRNClock::NowInMicroseconds();

    m_channelReaper->Reap();

    if ( now >= m_nextWindowPurge )
    {
        m_nextWindowPurge = now + 10000000;
        PurgeHandshakeWindows( now );
    }

    if ( GUCEF_NULL != m_relayService )
        m_relayService->Tick( now );
    if ( GUCEF_NULL != m_relayClient )
        m_relayClient->Tick( now );

    // links that closed since the last pulse go now
    if ( !m_closedLinks.empty() )
    {
        TDRNPeerLinkVector closedLinks;
        closedLinks.swap( m_closedLinks );
        for ( UInt32 i=0; i<closedLinks.size(); ++i )
        {
            for ( UInt32 n=0; n<m_links.size(); ++n )
            {
                if ( m_links[ n ] == closedLinks[ i ] )
                {
                    m_observer.UnsubscribeFrom( *m_links[ n ].GetPointerAlways() );
                    m_links.erase( m_links.begin() + n );
                    break;
                }
            }
        }
        closedLinks.clear();
    }

    for ( UInt32 i=0; i<m_connectors.size(); )
    {
        CDRNConnectorPtr connector = m_connectors[ i ];
        connector->Tick( now );
        if ( connector->IsDone() )
        {
            if ( i < m_connectors.size() && m_connectors[ i ] == connector )
                m_connectors.erase( m_connectors.begin() + i );
        }
        else
        {
            ++i;
        }
    }

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
        m_sessions[ i ]->Tick( now );

    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        CDRNPeerLinkPtr link = m_links[ i ];
        link->Tick( now );
    }

    // the last link or connector went: the idle interval from now on
    UpdatePulseInterval( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::OnInternalNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( CORE::CPulseGenerator::PulseEvent == eventid )
    {
        OnPulse();
        return;
    }

    // The standard events of the notifiers the node observes come under the lock of the notifier, also when the node
    // subscribes or unsubscribes (the subscribe event), which it does under the node lock. They need nothing of the node,
    // and taking the node lock for them would make that lock wait under the notifier's lock
    if ( CORE::CNotifier::SubscribeEvent == eventid || CORE::CNotifier::UnsubscribeEvent == eventid ||
         CORE::CNotifier::ModifyEvent == eventid || CORE::CNotifier::DestructionEvent == eventid )
        return;

    MT::CScopeMutex lock( m_nodeLock );

    if ( CDRNPeerLink::MessageReceivedEvent == eventid )
    {
        if ( GUCEF_NULL != eventdata )
            OnLinkMessage( static_cast< CDRNPeerLink* >( notifier ), static_cast< CDRNLinkMessageEventData* >( eventdata )->GetData() );
    }
    else
    if ( CDRNPeerLink::LinkOperationalEvent == eventid )
    {
        CDRNNodeLinkEventData eventData;
        eventData.GetData().m_link = static_cast< CDRNPeerLink* >( notifier )->GetSharedPtr();
        if ( IsRunningOwnThread() )
            NotifyObserversFromThread( LinkOperationalEvent, &eventData );
        else
            NotifyObservers( LinkOperationalEvent, &eventData );
    }
    else
    if ( CDRNPeerLink::LinkClosedEvent == eventid )
    {
        if ( GUCEF_NULL != eventdata )
            OnLinkClosed( static_cast< CDRNPeerLink* >( notifier ), static_cast< CDRNLinkClosedEventData* >( eventdata )->GetData() );
    }
    else
    if ( CDRNPeerLink::LinkRefusedEvent == eventid )
    {
        CDRNNodeLinkEventData eventData;
        eventData.GetData().m_link = static_cast< CDRNPeerLink* >( notifier )->GetSharedPtr();
        if ( GUCEF_NULL != eventdata )
            eventData.GetData().m_closedInfo = static_cast< CDRNLinkClosedEventData* >( eventdata )->GetData();
        if ( IsRunningOwnThread() )
            NotifyObserversFromThread( LinkRefusedEvent, &eventData );
        else
            NotifyObservers( LinkRefusedEvent, &eventData );
    }
    else
    if ( CDRNPeerLink::LatencyUpdateEvent == eventid )
    {
        CDRNNodeLinkEventData eventData;
        eventData.GetData().m_link = static_cast< CDRNPeerLink* >( notifier )->GetSharedPtr();
        if ( GUCEF_NULL != eventdata )
            eventData.GetData().m_latencyInfo = static_cast< CDRNLatencyInfoEventData* >( eventdata )->GetData();
        if ( IsRunningOwnThread() )
            NotifyObserversFromThread( LatencyUpdateEvent, &eventData );
        else
            NotifyObservers( LatencyUpdateEvent, &eventData );
    }
    else
    if ( CDRNPeerLink::PeerLimitExceededEvent == eventid )
    {
        ForwardLinkEvent( PeerLimitExceededEvent, static_cast< CDRNPeerLink* >( notifier ), eventdata );
    }
    else
    if ( CDRNPeerLink::ClockAnomalyEvent == eventid )
    {
        ForwardLinkEvent( ClockAnomalyEvent, static_cast< CDRNPeerLink* >( notifier ), eventdata );
    }
    else
    if ( CDRNPeerLink::TrafficAnomalyEvent == eventid )
    {
        ForwardLinkEvent( TrafficAnomalyEvent, static_cast< CDRNPeerLink* >( notifier ), eventdata );
    }
    else
    if ( CDRNPeerLink::ProtectionAnomalyEvent == eventid )
    {
        ForwardLinkEvent( ProtectionAnomalyEvent, static_cast< CDRNPeerLink* >( notifier ), eventdata );
    }
    else
    if ( CIDRNChannelListener::ChannelAcceptedEvent == eventid )
    {
        if ( GUCEF_NULL != eventdata )
            OnChannelAccepted( static_cast< CDRNChannelEventData* >( eventdata )->GetData() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNNode::ForwardLinkEvent( const CORE::CEvent& nodeEvent, CDRNPeerLink* link, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    CDRNNodeLinkEventData eventData;
    eventData.GetData().m_link = link->GetSharedPtr();
    if ( GUCEF_NULL != eventdata )
        eventData.GetData().m_anomaly = static_cast< CDRNLinkAnomalyEventData* >( eventdata )->GetData();
    if ( IsRunningOwnThread() )
        NotifyObserversFromThread( nodeEvent, &eventData );
    else
        NotifyObservers( nodeEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNNode::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNNode";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
