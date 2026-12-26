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
#include <new>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNOUTGOINGMESSAGE_H
#include "gucefDRN_CDRNOutgoingMessage.h"
#define GUCEF_DRN_CDRNOUTGOINGMESSAGE_H
#endif /* GUCEF_DRN_CDRNOUTGOINGMESSAGE_H ? */

#ifndef GUCEF_DRN_CDRNPLANBUILDER_H
#include "gucefDRN_CDRNPlanBuilder.h"
#define GUCEF_DRN_CDRNPLANBUILDER_H
#endif /* GUCEF_DRN_CDRNPLANBUILDER_H ? */

#ifndef GUCEF_DRN_CDRNMODELCONTROLLER_H
#include "gucefDRN_CDRNModelController.h"
#define GUCEF_DRN_CDRNMODELCONTROLLER_H
#endif /* GUCEF_DRN_CDRNMODELCONTROLLER_H ? */

#ifndef GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H
#include "gucefDRN_CDRNTransportController.h"
#define GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H
#endif /* GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H ? */

#ifndef GUCEF_DRN_CIDRNMACHINERY_H
#include "gucefDRN_CIDRNMachinery.h"
#define GUCEF_DRN_CIDRNMACHINERY_H
#endif /* GUCEF_DRN_CIDRNMACHINERY_H ? */

#ifndef GUCEF_DRN_CIDRNBANLIST_H
#include "gucefDRN_CIDRNBanList.h"
#define GUCEF_DRN_CIDRNBANLIST_H
#endif /* GUCEF_DRN_CIDRNBANLIST_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNPeerLink.h"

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

const CORE::CEvent CDRNPeerLink::LinkOperationalEvent = "GUCEF::DRN::CDRNPeerLink::LinkOperationalEvent";
const CORE::CEvent CDRNPeerLink::LinkClosedEvent = "GUCEF::DRN::CDRNPeerLink::LinkClosedEvent";
const CORE::CEvent CDRNPeerLink::LinkRefusedEvent = "GUCEF::DRN::CDRNPeerLink::LinkRefusedEvent";
const CORE::CEvent CDRNPeerLink::MessageReceivedEvent = "GUCEF::DRN::CDRNPeerLink::MessageReceivedEvent";
const CORE::CEvent CDRNPeerLink::LatencyUpdateEvent = "GUCEF::DRN::CDRNPeerLink::LatencyUpdateEvent";
const CORE::CEvent CDRNPeerLink::PeerLimitExceededEvent = "GUCEF::DRN::CDRNPeerLink::PeerLimitExceededEvent";
const CORE::CEvent CDRNPeerLink::ClockAnomalyEvent = "GUCEF::DRN::CDRNPeerLink::ClockAnomalyEvent";
const CORE::CEvent CDRNPeerLink::TrafficAnomalyEvent = "GUCEF::DRN::CDRNPeerLink::TrafficAnomalyEvent";
const CORE::CEvent CDRNPeerLink::ProtectionAnomalyEvent = "GUCEF::DRN::CDRNPeerLink::ProtectionAnomalyEvent";

static const UInt32 MaxChannelMessagesPerTick = 8;

/** The headers of UDP and IPv4 */
static const UInt32 DatagramHeaderSize = 28;

/** The least room of a buffer for a packet: takes the packets of a handshake */
static const UInt32 LeastPacketRoom = 256;

/** Passes this close together are asked for while the sender has something to do sooner than QuickPulseHorizonUs, and for a while after */
static const UInt32 QuickPulseMs = 1;
static const UInt64 QuickPulseHorizonUs = 4000;
static const UInt64 QuickPulseHoldUs = 200000;

/** Packets held back whose entries are used are taken out of the vector from this many on */
static const UInt32 MinUsedDeferredEntries = 64;

/** CDRNLinkSettings::maxSendBacklogBytes */
static const UInt32 DefaultMaxSendBacklogBytes = 64 * 1024 * 1024;

/** What the transcript hash and the keys of handshake 2 are labelled with */
static const char TranscriptLabel[] = "DRN handshake 2";
static const char KeysLabel[] = "DRN 2 keys ";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLinkSettings::CDRNLinkSettings( void )
    : m_nodeId()
    , m_serviceName( "drn" )
    , m_handshakeTimeoutMs( 5000 )
    , m_linkTimeoutMs( 10000 )
    , m_echoIntervalMs( 250 )
    , m_latencyUpdateIntervalMs( 1000 )
    , m_ackDelayMs( 2 )
    , m_ackEveryPackets( 16 )
    , m_minRetransmitTimeoutMs( 50 )
    , m_maxSendBacklogBytes( DefaultMaxSendBacklogBytes )
    , m_closeGraceMs( 100 )
    , m_firstSequence( 1 )
    , m_linkId( 0 )
    , m_limits()
    , m_anomalies()
    , m_banList( GUCEF_NULL )
    , m_requireEncryption( false )
    , m_requireTokenPolicyHash( false )
    , m_ciphers()
    , m_haveStaticKey( false )
    , m_rekeyPackets( 0 )
    , m_rekeyBytes( 0 )
    , m_allowPublicItems( false )
    , m_publicItemProtection( DRN_PUBLICPROTECTION_MAC )
    , m_protocolMinor( DRN_PROTOCOL_VERSION_MINOR )
    , m_plan()
{GUCEF_TRACE;

    memset( m_policyHash, 0, sizeof( m_policyHash ) );
    memset( m_staticPrivateKey, 0, sizeof( m_staticPrivateKey ) );
    memset( m_staticPublicKey, 0, sizeof( m_staticPublicKey ) );
}

/*-------------------------------------------------------------------------*/

CDRNLinkClosedInfo::CDRNLinkClosedInfo( void )
    : m_reason( DRN_LINKREASON_NONE )
    , m_text()
    , m_wasOperational( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLinkMessage::CDRNLinkMessage( void )
    : m_lane( 0 )
    , m_msgClass( 0 )
    , m_opcode( 0 )
    , m_packetKind( DRN_PACKETKIND_AEAD )
    , m_payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::CReceiveSlot::CReceiveSlot( void )
    : decrypted()
    , message()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::CReceiveScope::CReceiveScope( CDRNPeerLink& link )
    : m_link( link )
    , m_outerProtected( link.m_currentPacketProtected )
{GUCEF_TRACE;

    if ( link.m_receiveDepth >= link.m_receiveSlots.size() )
        link.m_receiveSlots.push_back( GUCEF_NEW CReceiveSlot() );
    ++link.m_receiveDepth;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::CReceiveScope::~CReceiveScope()
{GUCEF_TRACE;

    --m_link.m_receiveDepth;
    m_link.m_currentPacketProtected = m_outerProtected;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::CProbe::CProbe( void )
    : isUnderWay( false )
    , sendTime( 0 )
{GUCEF_TRACE;

    memset( random, 0, sizeof( random ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::RegisterEvents( void )
{GUCEF_TRACE;

    LinkOperationalEvent.Initialize();
    LinkClosedEvent.Initialize();
    LinkRefusedEvent.Initialize();
    MessageReceivedEvent.Initialize();
    LatencyUpdateEvent.Initialize();
    PeerLimitExceededEvent.Initialize();
    ClockAnomalyEvent.Initialize();
    TrafficAnomalyEvent.Initialize();
    ProtectionAnomalyEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::CDRNPeerLink( void )
    : CORE::CObservingNotifier()
    , CORE::CTSharedObjCreator< CDRNPeerLink, MT::CMutex >( this )
    , CIDRNLinkMessageSink()
    , m_state( LINKSTATE_IDLE )
    , m_initiator( false )
    , m_channel()
    , m_channelReaper()
    , m_authenticator()
    , m_settings()
    , m_sender()
    , m_receiver()
    , m_transportIsReliable( true )
    , m_plan()
    , m_deliveredMessages( 0 )
    , m_deliveredPlainMessages( 0 )
    , m_chargedMessages( 0 )
    , m_chargedPlainMessages( 0 )
    , m_rateLimitedPackets( 0 )
    , m_ownMeter()
    , m_meter( &m_ownMeter )
    , m_remoteEndpoint()
    , m_linkEpoch( CDRNClock::NowInMicroseconds() )
    , m_remoteLinkEpoch( 0 )
    , m_stateDeadline( 0 )
    , m_closeDeadline( 0 )
    , m_lastReceiveTime( 0 )
    , m_lastSentThatArrived( 0 )
    , m_lastSendTime( 0 )
    , m_lastLatencyEventTime( 0 )
    , m_closeReason( DRN_LINKREASON_NONE )
    , m_closeText()
    , m_wasOperational( false )
    , m_remoteNodeId()
    , m_remoteProtocolMinor( 0 )
    , m_linkId( 0 )
    , m_authResult()
    , m_session( GUCEF_NULL )
    , m_sessionPeerId( 0 )
    , m_txScratch()
    , m_receiveSlots()
    , m_receiveDepth( 0 )
    , m_monitor()
    , m_plainMonitor()
    , m_plainPacketsOverLimit( 0 )
    , m_deferred()
    , m_deferredHead( 0 )
    , m_deferredBytes( 0 )
    , m_deferredScratch()
    , m_deferredProtected()
    , m_isProcessingDeferred( false )
    , m_protection()
    , m_haveEphemeral( false )
    , m_helloPayload()
    , m_challengePayload()
    , m_havePinnedKey( false )
    , m_havePeerStaticKey( false )
    , m_offeredCiphers()
    , m_currentPacketProtected( false )
    , m_isPeerProtected( false )
    , m_downgradedPackets( 0 )
    , m_protectionDowngrades( 0 )
    , m_lastDowngradeReport( 0 )
    , m_protectBuffer()
    , m_packetRoom( 0 )
    , m_authFailures( 0 )
    , m_droppedPlainPackets( 0 )
    , m_isBacklogOverLimit( false )
    , m_sendFailure( DRN_LINKREASON_NONE )
    , m_hasQuickPulse( false )
    , m_quickPulseTime( 0 )
    , m_probeIntervalMs( 0 )
    , m_lastProbeTime( 0 )
    , m_nextProbe( 0 )
    , m_probeAnswers( 0 )
    , m_probeRoute( 0 )
    , m_probeSamples( 0 )
    , m_probeRttUs( 0 )
    , m_probeVarianceUs( 0 )
    , m_hasGivenProbe( false )
    , m_givenProbeRttUs( 0 )
    , m_givenProbeVarianceUs( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    memset( m_nonce, 0, sizeof( m_nonce ) );
    memset( m_ephemeralPrivate, 0, sizeof( m_ephemeralPrivate ) );
    memset( m_ephemeralPublic, 0, sizeof( m_ephemeralPublic ) );
    memset( m_transcriptHash, 0, sizeof( m_transcriptHash ) );
    memset( m_pinnedKey, 0, sizeof( m_pinnedKey ) );
    memset( m_peerStaticKey, 0, sizeof( m_peerStaticKey ) );
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::~CDRNPeerLink()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
    WipeHandshakeSecrets();
    m_protection.Clear();
    memset( m_settings.m_staticPrivateKey, 0, sizeof( m_settings.m_staticPrivateKey ) );
    if ( !m_channel.IsNULL() )
    {
        RequestQuickPulse( false );
        UnsubscribeFrom( m_channel.GetPointerAlways() );
        if ( !m_channelReaper.IsNULL() )
        {
            // the channel is closed and destroyed on the thread that runs it
            m_channelReaper->Release( m_channel );
        }
        else
        {
            m_channel->Close();
            m_channel.Unlink();
        }
    }
    for ( size_t i=0; i<m_receiveSlots.size(); ++i )
        GUCEF_DELETE m_receiveSlots[ i ];
}

/*-------------------------------------------------------------------------*/

/** A time of the settings, of which 0xFFFFFFFF microseconds are the most a plan takes */
static UInt32
MsToUs( UInt32 ms )
{GUCEF_TRACE;

    return ms > GUCEF_UINT32MAX / 1000 ? GUCEF_UINT32MAX : ms * 1000;
}

/*-------------------------------------------------------------------------*/

/** Whether the application set a value of a plan, as opposed to what its machinery or preset proposes */
static bool
IsSetByApplication( const CDRNLinkPlan& plan, TDRNPlanValue id )
{GUCEF_TRACE;

    return plan.m_values.GetOrigin( id ) >= DRN_PLANORIGIN_BASE_SETTING;
}

/*-------------------------------------------------------------------------*/

/** The TDRNSendClass of the messages of a class on a lane */
static inline UInt8
GetSendClass( UInt8 lane, UInt8 msgClass )
{GUCEF_TRACE;

    switch ( msgClass )
    {
        case DRN_MSGCLASS_LINK:
        case DRN_MSGCLASS_SESSION:
        case DRN_MSGCLASS_LOCKSTEP:
            return DRN_SENDCLASS_CONTROL;
        case DRN_MSGCLASS_REPL:
        case DRN_MSGCLASS_STREAM:
            return DRNIsReliableLane( lane ) ? (UInt8) DRN_SENDCLASS_INTERACTIVE : (UInt8) DRN_SENDCLASS_STATE;
        case DRN_MSGCLASS_BULK:
        case DRN_MSGCLASS_RESOURCE:
            return DRN_SENDCLASS_BACKGROUND;
        default:
            return DRN_SENDCLASS_INTERACTIVE;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::CreateHalves( const CDRNLinkSettings& settings, const CDRNChannelCapabilities& capabilities, CDRNLinkPlan& plan )
{GUCEF_TRACE;

    plan = settings.m_plan;
    plan.m_transportIsReliable = capabilities.m_isReliable;
    plan.m_maxPacketSize = GetDatagramBudget( capabilities );
    plan.m_firstSequence = settings.m_firstSequence;

    // a reliable transport controls congestion itself and is not acknowledged: the controller that a machinery proposes
    // has nothing to measure there. What the application or a preset names stays, and so does a name without an origin,
    // which is written in code
    const TDRNPlanValueOrigin controllerOrigin = plan.m_values.GetOrigin( DRN_PLANVALUE_CONTROLLER );
    if ( capabilities.m_isReliable && controllerOrigin < DRN_PLANORIGIN_PRESET &&
         ( DRN_PLANORIGIN_NONE != controllerOrigin || plan.m_controller == CDRNModelController::ControllerName ) )
        plan.m_controller = CDRNTransportController::ControllerName;

    plan.m_packetOverhead = DRN_PACKET_PROTECTION_OVERHEAD + ( capabilities.m_isDatagram ? DatagramHeaderSize : 0 );
    plan.m_peerMessagesPerSecond = settings.m_limits.m_maxMessagesPerSecond;
    plan.m_peerBytesPerSecond = settings.m_limits.m_maxBytesPerSecond;
    plan.m_peerFragmentGroups = settings.m_limits.GetPeerFragmentGroups( false );
    plan.m_peerFragmentBytes = settings.m_limits.m_maxFragmentBytes;
    plan.m_ackDelayUs = (UInt32) ( IsSetByApplication( plan, DRN_PLANVALUE_ACK_DELAY_US ) ? plan.m_values.GetNumber( DRN_PLANVALUE_ACK_DELAY_US, 0 ) : MsToUs( settings.m_ackDelayMs ) );
    plan.m_ackEveryPackets = (UInt32) ( IsSetByApplication( plan, DRN_PLANVALUE_ACK_EVERY_PACKETS ) ? plan.m_values.GetNumber( DRN_PLANVALUE_ACK_EVERY_PACKETS, 0 ) : settings.m_ackEveryPackets );
    plan.m_minRetransmitTimeoutUs = (UInt32) ( IsSetByApplication( plan, DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US ) ? plan.m_values.GetNumber( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, 0 ) : MsToUs( settings.m_minRetransmitTimeoutMs ) );

    CIDRNMachineryPtr machinery( CDRNGlobal::Instance()->GetMachineryFactory().Create( plan.m_machinery ) );
    if ( machinery.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPeerLink(" << CORE::PointerToString( this ) << "): There is no machinery \"" << plan.m_machinery << "\"" );
        return false;
    }
    m_sender = machinery->CreateLinkSender( plan );
    m_receiver = machinery->CreateLinkReceiver( plan );
    if ( m_sender.IsNULL() || m_receiver.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPeerLink(" << CORE::PointerToString( this ) << "): The machinery \"" << plan.m_machinery << "\" cannot carry out the plan of the link" );
        m_sender.Unlink();
        m_receiver.Unlink();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::Start( const CIDRNChannelPtr& channel, const CDRNEndpoint& remote, bool isInitiator, const CDRNLinkSettings& settings, const CIDRNAuthenticatorPtr& authenticator )
{GUCEF_TRACE;

    if ( LINKSTATE_IDLE != m_state )
        return false;

    // what a link is known by is set first: a start that fails closes the link, and its observers ask
    m_initiator = isInitiator;
    m_remoteEndpoint = remote;
    if ( !isInitiator )
        m_linkId = settings.m_linkId;
    m_channel = channel;
    m_settings = settings;
    m_authenticator = authenticator;
    if ( m_channel.IsNULL() )
    {
        CloseNow( DRN_LINKREASON_LOCAL_ERROR, "the link has no channel" );
        return false;
    }

    CDRNLinkPlan plan;
    if ( !CreateHalves( settings, m_channel->GetCapabilities(), plan ) )
    {
        CloseNow( DRN_LINKREASON_LOCAL_ERROR, "the machinery \"" + settings.m_plan.m_machinery + "\" cannot carry the link" );
        return false;
    }

    UInt64 now = CDRNClock::NowInMicroseconds();
    CIDRNLatencyMeter* channelMeter = m_channel->GetLatencyMeter();
    CIDRNLatencyMeter* meter = GUCEF_NULL != channelMeter ? channelMeter : &m_ownMeter;
    m_receiver->Reset( now, plan, *m_sender );
    if ( !m_sender->Reset( now, now, plan, *m_receiver, *meter ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNPeerLink(" << CORE::PointerToString( this ) << "): The sender of the machinery \"" << plan.m_machinery << "\" cannot carry out the plan of the link" );
        m_sender.Unlink();
        m_receiver.Unlink();
        CloseNow( DRN_LINKREASON_LOCAL_ERROR, "the machinery \"" + settings.m_plan.m_machinery + "\" cannot carry the link" );
        return false;
    }
    m_plan = plan;
    m_transportIsReliable = plan.m_transportIsReliable;
    m_deliveredMessages = 0;
    m_deliveredPlainMessages = 0;
    m_chargedMessages = 0;
    m_chargedPlainMessages = 0;
    m_rateLimitedPackets = 0;

    m_protection.Clear();
    m_protection.SetRekeyLimits( m_settings.m_rekeyPackets, m_settings.m_rekeyBytes );
    WipeHandshakeSecrets();
    m_havePeerStaticKey = false;
    m_currentPacketProtected = false;
    m_isPeerProtected = false;
    m_packetRoom = 0;

    // until the handshake is done the peer gets nothing but the handshake: no fragments, no reliable lane state,
    // small packets on stream channels
    m_receiver->SetPreAuthRestricted( true );
    m_receiver->SetReceiveLimits( m_settings.m_limits.m_maxMessageSize, m_settings.m_limits.m_maxFragmentGroups, m_settings.m_limits.m_maxFragmentBytes );
    if ( 0 != m_settings.m_limits.m_maxPreAuthPacketSize )
        m_channel->SetMaxReceivePacketSize( m_settings.m_limits.m_maxPreAuthPacketSize );

    m_meter = meter;
    m_meter->Reset();
    m_ownMeter.Reset();     // it counts the lost packets also when the channel has a meter
    m_probeRoute = m_channel->GetRouteNumber();

    m_linkEpoch = now;
    m_lastReceiveTime = now;
    m_lastSentThatArrived = now;
    m_lastSendTime = now;
    m_lastLatencyEventTime = now;
    m_stateDeadline = now + (UInt64) m_settings.m_handshakeTimeoutMs * 1000;
    m_monitor.Reset( m_settings.m_limits, m_settings.m_anomalies, now );
    m_plainMonitor.Reset( m_settings.m_limits, m_settings.m_anomalies, now );
    m_plainPacketsOverLimit = 0;
    m_deferred.clear();
    m_deferredProtected.clear();
    m_deferredHead = 0;
    m_deferredBytes = 0;

    TEventCallback packetCallback( this, &CDRNPeerLink::OnChannelPacketReceived );
    TEventCallback connectedCallback( this, &CDRNPeerLink::OnChannelConnectedEvent );
    TEventCallback disconnectedCallback( this, &CDRNPeerLink::OnChannelDisconnectedEvent );
    TEventCallback errorCallback( this, &CDRNPeerLink::OnChannelErrorEvent );
    SubscribeTo( m_channel.GetPointerAlways(), CIDRNChannel::PacketReceivedEvent, packetCallback );
    SubscribeTo( m_channel.GetPointerAlways(), CIDRNChannel::ChannelConnectedEvent, connectedCallback );
    SubscribeTo( m_channel.GetPointerAlways(), CIDRNChannel::ChannelDisconnectedEvent, disconnectedCallback );
    SubscribeTo( m_channel.GetPointerAlways(), CIDRNChannel::ChannelErrorEvent, errorCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::StartConnect( const CIDRNChannelPtr& channel              ,
                            const CDRNEndpoint& remote                  ,
                            const CDRNLinkSettings& settings            ,
                            const CIDRNAuthenticatorPtr& authenticator  )
{GUCEF_TRACE;

    if ( !Start( channel, remote, true, settings, authenticator ) )
        return false;

    SetState( LINKSTATE_CONNECTING );

    // a "key" parameter of the endpoint pins the acceptor's static key
    m_havePinnedKey = false;
    const CORE::CVariant& pinned = remote.GetParams().GetValueAlways( "key" );
    if ( pinned.IsInitialized() && !pinned.AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
    {
        if ( !CDRNCrypto::FromHex( pinned.AsString( CORE::CString::Empty, true ), m_pinnedKey, DRN_HANDSHAKE_KEY_SIZE ) )
        {
            CloseNow( DRN_LINKREASON_KEY_MISMATCH, "the pinned key of " + remote.ToString() + " is not a key" );
            return false;
        }
        m_havePinnedKey = true;
    }
    if ( m_settings.m_requireEncryption && !CanEncrypt() )
    {
        CloseNow( DRN_LINKREASON_POLICY, "the security policy requires encryption and none of its ciphers or no key agreement is available" );
        return false;
    }

    if ( m_channel->IsConnected() )
    {
        OnChannelConnected();
        return true;
    }
    if ( !m_channel->Connect( remote ) )
    {
        CloseNow( DRN_LINKREASON_CONNECT_FAILED, "the channel could not connect to " + remote.ToString() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Makes room for the packet, and once the link is operational for the largest one of the channel: a codec gives a buffer
 *  the exact size of the packet, so that each packet that is a little larger than all before it would allocate
 */
bool
CDRNPeerLink::MakePacketRoom( CORE::CDynamicBuffer& buffer, UInt32 size ) const
{GUCEF_TRACE;

    const UInt32 bufferSize = buffer.GetBufferSize();
    if ( bufferSize >= size && bufferSize >= m_packetRoom )
        return true;
    UInt32 room = m_packetRoom > LeastPacketRoom ? m_packetRoom : LeastPacketRoom;
    while ( room < size )
        room = room < 0x80000000 ? room * 2 : size;
    return buffer.SetBufferSize( room );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetDatagramBudget( const CDRNChannelCapabilities& capabilities )
{GUCEF_TRACE;

    if ( !capabilities.m_isDatagram )
        return 0;
    return capabilities.m_maxPacketSize > DRN_PACKET_PROTECTION_OVERHEAD ? capabilities.m_maxPacketSize - DRN_PACKET_PROTECTION_OVERHEAD : capabilities.m_maxPacketSize;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::StartAccept( const CIDRNChannelPtr& channel              ,
                           const CDRNLinkSettings& settings            ,
                           const CIDRNAuthenticatorPtr& authenticator  )
{GUCEF_TRACE;

    if ( !Start( channel, channel.IsNULL() ? CDRNEndpoint() : channel->GetRemoteEndpoint(), false, settings, authenticator ) )
        return false;

    SetState( LINKSTATE_AWAITING_HELLO );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetState( TLinkState state )
{GUCEF_TRACE;
    m_state = state;
    if ( !m_sender.IsNULL() )
    {
        m_sender->SetOperational( LINKSTATE_OPERATIONAL == state );

        // only what a key of the link protects is certain to come from the peer
        m_sender->SetAcksAuthenticated( LINKSTATE_OPERATIONAL == state && m_protection.IsSendEnabled() );
    }
    if ( LINKSTATE_OPERATIONAL == state && !m_wasOperational )
    {
        m_wasOperational = true;

        // the peer authenticated, and with it what it announced: the features of both sides, the full receive side and the
        // stream packet size of an operational link
        if ( DRN_FEATURE_NONE != m_plan.m_features )
        {
            m_plan.m_peerFragmentGroups = m_settings.m_limits.GetPeerFragmentGroups( true );
            m_receiver->ApplyPlan( m_plan );
            m_sender->ApplyPlan( m_plan );
        }
        m_receiver->SetPreAuthRestricted( false );
        if ( !m_channel.IsNULL() && m_channel->GetCapabilities().m_isDatagram )
            m_packetRoom = m_channel->GetCapabilities().m_maxPacketSize;
        if ( !m_channel.IsNULL() )
            m_channel->SetMaxReceivePacketSize( DRN_MAX_STREAM_PACKET_SIZE );
    }
}

/*-------------------------------------------------------------------------*/

/** The features this side announces: none to a peer that takes it for an older node */
UInt32
CDRNPeerLink::GetLocalFeatures( void ) const
{GUCEF_TRACE;

    return m_settings.m_protocolMinor >= DRN_PROTOCOL_MINOR_LINK_FEATURES ? DRN_FEATURE_ACK_RANGES | DRN_FEATURE_GRID_RUNS | DRN_FEATURE_COMMIT_NUMBERS : DRN_FEATURE_NONE;
}

/*-------------------------------------------------------------------------*/

/** Keeps what both sides have. The halves get it when the peer has authenticated: HELLO and CHALLENGE are not protected */
void
CDRNPeerLink::NegotiateFeatures( UInt32 remoteFeatures )
{GUCEF_TRACE;

    CDRNPlanBuilder::Negotiate( GetLocalFeatures(), m_remoteProtocolMinor, remoteFeatures, m_plan );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SendHello( void )
{GUCEF_TRACE;

    // an ephemeral key and the ciphers on offer when this side can encrypt
    m_offeredCiphers.clear();
    WipeHandshakeSecrets();
    if ( CanEncrypt() && CDRNCrypto::GenerateKeyAgreementKeyPair( m_ephemeralPrivate, m_ephemeralPublic ) )
    {
        m_haveEphemeral = true;
        for ( UInt32 i=0; i<m_settings.m_ciphers.size(); ++i )
        {
            CORE::CString cipher = m_settings.m_ciphers[ i ].Lowercase();
            if ( CDRNCrypto::IsCipherAvailable( cipher ) )
                m_offeredCiphers.push_back( cipher );
        }
    }

    m_helloPayload.SetDataSize( 0 );
    CDRNWireWriter writer( m_helloPayload );
    writer.WriteUInt8( DRN_PROTOCOL_VERSION_MAJOR );
    writer.WriteUInt8( m_settings.m_protocolMinor );
    writer.WriteVarUInt32( GetLocalFeatures() );
    writer.WriteString( m_settings.m_nodeId );
    writer.WriteString( m_settings.m_serviceName );
    writer.WriteVarUInt64( m_linkEpoch );
    writer.WriteSizedBytes( m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE );
    writer.WriteSizedBytes( m_ephemeralPublic, m_haveEphemeral ? DRN_HANDSHAKE_KEY_SIZE : 0 );
    writer.WriteVarUInt32( (UInt32) m_offeredCiphers.size() );
    for ( UInt32 i=0; i<m_offeredCiphers.size(); ++i )
        writer.WriteString( m_offeredCiphers[ i ] );
    QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_HELLO, m_helloPayload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::CanEncrypt( void ) const
{GUCEF_TRACE;

    if ( !CDRNCrypto::IsKeyAgreementAvailable() )
        return false;
    for ( UInt32 i=0; i<m_settings.m_ciphers.size(); ++i )
    {
        if ( CDRNCrypto::IsCipherAvailable( m_settings.m_ciphers[ i ] ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::WipeHandshakeSecrets( void )
{GUCEF_TRACE;

    memset( m_ephemeralPrivate, 0, sizeof( m_ephemeralPrivate ) );
    memset( m_ephemeralPublic, 0, sizeof( m_ephemeralPublic ) );
    m_haveEphemeral = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ComputeTranscriptHash( void )
{GUCEF_TRACE;

    // the label, then HELLO and CHALLENGE as they were sent, each with its size in front
    CORE::CSha256 sha;
    sha.Update( TranscriptLabel, (UInt32) sizeof( TranscriptLabel ) - 1 );
    UInt32 sizes[ 2 ] = { m_helloPayload.GetDataSize(), m_challengePayload.GetDataSize() };
    const CORE::CDynamicBuffer* parts[ 2 ] = { &m_helloPayload, &m_challengePayload };
    for ( UInt32 i=0; i<2; ++i )
    {
        #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
        sha.Update( &sizes[ i ], 4 );
        #else
        UInt8 sizeBytes[ 4 ] = { (UInt8) sizes[ i ], (UInt8) ( sizes[ i ] >> 8 ), (UInt8) ( sizes[ i ] >> 16 ), (UInt8) ( sizes[ i ] >> 24 ) };
        sha.Update( sizeBytes, 4 );
        #endif
        sha.Update( parts[ i ]->GetConstBufferPtr(), sizes[ i ] );
    }
    sha.Final( m_transcriptHash );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::DeriveKeys( const UInt8* sharedEphemeral, const UInt8* sharedStatic, const CORE::CString& cipher )
{GUCEF_TRACE;

    // keys = HKDF( salt = transcript hash, DH(e,e) || DH(e,s), "DRN 2 keys <cipher>" ): the cipher, the policy and
    // every byte of HELLO and CHALLENGE are bound in, so anything changed on the way gives other keys
    UInt8 ikm[ 2 * DRN_HANDSHAKE_KEY_SIZE ];
    memcpy( ikm, sharedEphemeral, DRN_HANDSHAKE_KEY_SIZE );
    memcpy( ikm + DRN_HANDSHAKE_KEY_SIZE, sharedStatic, DRN_HANDSHAKE_KEY_SIZE );
    CORE::CString info = CORE::CString( KeysLabel ) + cipher;
    UInt32 infoSize = info.ByteSize() > 0 ? info.ByteSize() - 1 : 0;
    UInt8 okm[ 2 * CDRNPacketProtection::KeySize ];
    bool ok = CDRNCrypto::Hkdf( m_transcriptHash, DRN_HANDSHAKE_HASH_SIZE, ikm, sizeof( ikm ), info.C_String(), infoSize, okm, sizeof( okm ) );
    if ( ok )
    {
        const UInt8* initiatorToAcceptor = okm;
        const UInt8* acceptorToInitiator = okm + CDRNPacketProtection::KeySize;
        ok = m_initiator ? m_protection.Setup( cipher, initiatorToAcceptor, acceptorToInitiator, 0 )
                         : m_protection.Setup( cipher, acceptorToInitiator, initiatorToAcceptor, 1 );
    }
    memset( ikm, 0, sizeof( ikm ) );
    memset( okm, 0, sizeof( okm ) );
    if ( ok )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Protected with " << cipher );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelConnected( void )
{GUCEF_TRACE;

    if ( !m_initiator || LINKSTATE_CONNECTING != m_state )
        return;

    // a channel may know only now what its datagrams hold: a relay channel has it from the way it got
    m_sender->SetMaxPacketSize( GetDatagramBudget( m_channel->GetCapabilities() ) );
    SendHello();
    SetState( LINKSTATE_HELLO_SENT );
    m_stateDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_handshakeTimeoutMs * 1000;
    FlushImp( false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::Send( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* payload, UInt32 payloadSize, UInt8 packetKind )
{GUCEF_TRACE;

    return SendGather( lane, msgClass, opcode, payload, payloadSize, GUCEF_NULL, 0, packetKind );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::Send( UInt8 lane, UInt8 msgClass, UInt32 opcode, const CORE::CDynamicBuffer& payload, UInt8 packetKind )
{GUCEF_TRACE;

    return SendGather( lane, msgClass, opcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0, packetKind );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::SendAsPacketKind( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* payload, UInt32 payloadSize, UInt8 packetKind )
{GUCEF_TRACE;

    if ( LINKSTATE_OPERATIONAL != m_state || DRN_LINKREASON_NONE != m_sendFailure || !m_protection.IsSendEnabled() || DRN_MSGCLASS_LINK == msgClass || packetKind >= DRN_PACKETKIND_COUNT )
        return false;
    CDRNOutgoingMessage message( lane, msgClass, opcode, GetSendClass( lane, msgClass ), payload, payloadSize );
    message.m_packetKind = packetKind;
    return m_sender->QueueMessage( message );
}

/*-------------------------------------------------------------------------*/

/** A message of the link itself */
bool
CDRNPeerLink::QueueLinkMessage( UInt8 lane, UInt32 opcode, const void* payload, UInt32 payloadSize )
{GUCEF_TRACE;

    return m_sender->QueueMessage( CDRNOutgoingMessage( lane, DRN_MSGCLASS_LINK, opcode, DRN_SENDCLASS_CONTROL, payload, payloadSize ) );
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNPeerLink::ResolvePacketKind( UInt8 lane, UInt8 msgClass, UInt8 packetKind ) const
{GUCEF_TRACE;

    // only the classes the receiver takes in MAC packets (REPL, STREAM, RPC) and in PLAIN packets (REPL and STREAM on
    // lane 3) go in them; everything else is sealed, and nothing is anything but plain on a link without protection
    if ( DRN_PACKETKIND_AEAD == packetKind || !m_settings.m_allowPublicItems || !m_protection.IsSendEnabled() )
        return DRN_PACKETKIND_AEAD;
    if ( DRN_MSGCLASS_REPL != msgClass && DRN_MSGCLASS_STREAM != msgClass && DRN_MSGCLASS_RPC != msgClass )
        return DRN_PACKETKIND_AEAD;
    if ( DRN_PACKETKIND_PLAIN == packetKind && ( DRN_PUBLICPROTECTION_NONE != m_settings.m_publicItemProtection || DRN_LANE_UNRELIABLE != lane || DRN_MSGCLASS_RPC == msgClass ) )
        return DRN_PACKETKIND_MAC;
    return packetKind < DRN_PACKETKIND_COUNT ? packetKind : (UInt8) DRN_PACKETKIND_AEAD;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::SendGather( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2, UInt32 size2, UInt8 packetKind )
{GUCEF_TRACE;

    if ( LINKSTATE_OPERATIONAL != m_state || DRN_LINKREASON_NONE != m_sendFailure )
        return false;
    if ( DRN_MSGCLASS_LINK == msgClass )
        return false;   // the link's own messages are not for others to send
    if ( 0 != m_settings.m_limits.m_maxMessageSize && (UInt64) size1 + size2 > (UInt64) m_settings.m_limits.m_maxMessageSize )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): A message of " << ( (UInt64) size1 + size2 ) <<
            " bytes is larger than the security policy allows (" << m_settings.m_limits.m_maxMessageSize << ")" );
        return false;
    }
    UInt64 backlogLimit = GetSendBacklogLimit();
    if ( 0 != backlogLimit && ( m_isBacklogOverLimit || m_sender->GetKeptBytes() + size1 + size2 > backlogLimit ) )
    {
        // what never goes is refused as it is without a backlog
        UInt32 maxPayload = m_sender->GetMaxPayload( lane );
        if ( (UInt64) size1 + size2 > maxPayload )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Refused a message of " << ( (UInt64) size1 + size2 ) <<
                " bytes on lane " << (UInt32) lane << ", the most is " << maxPayload );
            return false;
        }

        // the sender may be going through its links: the next tick closes this one
        m_isBacklogOverLimit = true;
        return false;
    }
    UInt8 kind = ResolvePacketKind( lane, msgClass, packetKind );
    CDRNOutgoingMessage message( lane, msgClass, opcode, GetSendClass( lane, msgClass ), part1, size1 );
    message.m_packetKind = kind;
    message.m_part2 = part2;
    message.m_size2 = size2;
    if ( !m_sender->QueueMessage( message ) )
        return false;
    if ( GUCEF_NULL != m_session )
    {
        // the message is accepted, whether there is memory to record it or not
        try
        {
            m_session->OnLinkTraffic( *this, true, lane, msgClass, opcode, part1, size1, part2, size2, kind );
        }
        catch( const std::bad_alloc& )
        {
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::Flush( void )
{GUCEF_TRACE;

    FlushImp( false );
}

/*-------------------------------------------------------------------------*/

/**
 *  Messages that were accepted cannot be sent any more: the next tick closes the link. The caller may be going through its links,
 *  so not here. Nothing is logged before that either: there may be no memory for it
 */
void
CDRNPeerLink::OnSendFailure( TDRNLinkReason reason )
{GUCEF_TRACE;

    m_sendFailure = reason;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::FlushImp( bool forceAck )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSED == m_state || DRN_LINKREASON_NONE != m_sendFailure || m_channel.IsNULL() || !m_channel->IsConnected() )
        return;
    try
    {
        SendPackets( forceAck );
    }
    catch( const std::bad_alloc& )
    {
        // messages may be in a packet that did not get ready
        if ( LINKSTATE_CLOSED != m_state )
            OnSendFailure( DRN_LINKREASON_LOCAL_ERROR );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SendPackets( bool forceAck )
{GUCEF_TRACE;

    UInt64 now = CDRNClock::NowInMicroseconds();
    bool force = forceAck;
    const UInt8* packet = GUCEF_NULL;
    UInt32 packetSize = 0;
    UInt8 packetKind = DRN_PACKETKIND_AEAD;
    while ( m_sender->BuildPacket( now, force, packet, packetSize, packetKind ) )
    {

        // with ranges an acknowledgement that is due waits for no other packet. A PLAIN packet has none, a MAC packet no ranges
        force = forceAck && DRN_PACKETKIND_AEAD != packetKind && m_plan.HasFeature( DRN_FEATURE_ACK_RANGES ) && m_receiver->IsAckDue( now );
        if ( DRN_PACKETKIND_PLAIN != packetKind )
            m_meter->OnPacketSent( m_sender->GetLastSequence(), now - m_linkEpoch, packetSize );

        // AEAD and MAC packets take the link's keys, a PLAIN packet goes as it is
        const void* toSend = packet;
        UInt32 toSendSize = packetSize;
        if ( DRN_PACKETKIND_PLAIN != packetKind && m_protection.IsSendEnabled() )
        {
            const bool hasRoom = MakePacketRoom( m_protectBuffer, packetSize + DRN_PACKET_PROTECTION_OVERHEAD );
            if ( !hasRoom || !m_protection.Protect( packet, packetSize, m_protectBuffer, packetKind ) )
            {
                if ( hasRoom )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Failed to protect a packet" );
                if ( m_transportIsReliable )
                    OnSendFailure( DRN_LINKREASON_LOCAL_ERROR );        // nothing goes twice on a stream
                else
                    m_sender->OnPacketNotSent( now, 0 );
                return;
            }
            toSend = m_protectBuffer.GetConstBufferPtr();
            toSendSize = m_protectBuffer.GetDataSize();
        }
        if ( !m_channel->SendPacket( toSend, toSendSize ) )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): The channel did not take a packet of " << toSendSize << " bytes" );
            if ( LINKSTATE_CLOSED == m_state || m_channel.IsNULL() )
                return;
            if ( m_transportIsReliable )
            {
                // nothing goes twice on a stream. One that is disconnected says so itself
                if ( m_channel->IsConnected() )
                    OnSendFailure( DRN_LINKREASON_CHANNEL_ERROR );
                return;
            }
            const CDRNChannelCapabilities capabilities = m_channel->GetCapabilities();
            const bool isTooLarge = capabilities.m_isDatagram && 0 != capabilities.m_maxPacketSize && toSendSize > capabilities.m_maxPacketSize;
            if ( m_sender->OnPacketNotSent( now, isTooLarge ? GetDatagramBudget( capabilities ) : 0 ) )
                continue;
            return;
        }
        m_lastSendTime = now;
        if ( LINKSTATE_CLOSED == m_state || m_channel.IsNULL() )
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::Close( TDRNLinkReason reason, const CORE::CString& text )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSED == m_state || LINKSTATE_CLOSING == m_state )
        return;

    if ( m_channel.IsNULL() || !m_channel->IsConnected() || LINKSTATE_IDLE == m_state || LINKSTATE_CONNECTING == m_state )
    {
        CloseNow( reason, text );
        return;
    }

    m_txScratch.SetDataSize( 0 );
    CDRNWireWriter writer( m_txScratch );
    writer.WriteVarUInt32( (UInt32) reason );
    writer.WriteString( text );
    QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_CLOSE, m_txScratch.GetConstBufferPtr(), writer.GetOffset() );

    m_closeReason = reason;
    m_closeText = text;
    SetState( LINKSTATE_CLOSING );
    m_closeDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_closeGraceMs * 1000;
    FlushImp( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::Refuse( TDRNLinkReason reason, const CORE::CString& text )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Refusing " << m_remoteEndpoint.ToString() << ": " << text );

    m_txScratch.SetDataSize( 0 );
    CDRNWireWriter writer( m_txScratch );
    writer.WriteVarUInt32( (UInt32) reason );
    writer.WriteString( text );
    QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_REFUSE, m_txScratch.GetConstBufferPtr(), writer.GetOffset() );

    m_closeReason = reason;
    m_closeText = text;
    SetState( LINKSTATE_CLOSING );
    m_closeDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_closeGraceMs * 1000;
    FlushImp( false );

    CDRNLinkClosedEventData eventData;
    eventData.GetData().m_reason = reason;
    eventData.GetData().m_text = text;
    eventData.GetData().m_wasOperational = false;
    NotifyObservers( LinkRefusedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::CloseNow( TDRNLinkReason reason, const CORE::CString& text )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSED == m_state )
        return;

    bool wasOperational = m_wasOperational;
    SetState( LINKSTATE_CLOSED );
    m_closeReason = reason;
    m_closeText = text;
    m_deferred.clear();
    m_deferredProtected.clear();
    m_deferredHead = 0;
    m_deferredBytes = 0;

    if ( !m_channel.IsNULL() )
    {
        RequestQuickPulse( false );
        UnsubscribeFrom( m_channel.GetPointerAlways() );
        m_channel->Close();
    }

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Closed, reason " << (UInt32) reason << " " << text );

    CDRNLinkClosedEventData eventData;
    eventData.GetData().m_reason = reason;
    eventData.GetData().m_text = text;
    eventData.GetData().m_wasOperational = wasOperational;
    NotifyObservers( LinkClosedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::Tick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSED == m_state || LINKSTATE_IDLE == m_state )
        return;

    if ( DRN_LINKREASON_NONE != m_sendFailure )
    {
        if ( LINKSTATE_CLOSING == m_state )
            CloseNow( m_closeReason, m_closeText );
        else
            CloseNow( m_sendFailure, "messages cannot be sent any more" );
        return;
    }

    if ( LINKSTATE_CLOSING == m_state )
    {
        if ( nodeNow >= m_closeDeadline )
        {
            CloseNow( m_closeReason, m_closeText );
            return;
        }
        if ( !EndReceivePass( nodeNow ) )
            return;
        if ( !m_sender->Tick( nodeNow ) )
        {
            CloseNow( m_closeReason, m_closeText );
            return;
        }
        FlushImp( false );
        return;
    }

    if ( m_deferredHead < m_deferred.size() )
    {
        ProcessDeferredPackets( nodeNow );
        if ( LINKSTATE_CLOSED == m_state || LINKSTATE_CLOSING == m_state )
            return;
    }
    if ( m_monitor.IsOverLimitsSustained( nodeNow ) )
    {
        Close( DRN_LINKREASON_LIMIT_EXCEEDED, "over the receive limits for " + CORE::UInt32ToString( m_settings.m_limits.m_sustainedLimitSeconds ) + " seconds" );
        return;
    }

    if ( LINKSTATE_OPERATIONAL == m_state && 0 != GetSendBacklogLimit() && ( m_isBacklogOverLimit || GetKeptSendBytes() > GetSendBacklogLimit() ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Peer " << m_remoteEndpoint.ToString() << " takes too little of what is sent to it, " << GetKeptSendBytes() << " bytes wait" );
        Close( DRN_LINKREASON_LIMIT_EXCEEDED, "too much waits to be sent to the peer" );
        return;
    }

    if ( LINKSTATE_OPERATIONAL != m_state )
    {
        if ( nodeNow >= m_stateDeadline )
        {
            CloseNow( LINKSTATE_CONNECTING == m_state ? DRN_LINKREASON_CONNECT_FAILED : DRN_LINKREASON_HANDSHAKE_TIMEOUT, "handshake timeout" );
            return;
        }
    }
    else
    if ( nodeNow > m_lastReceiveTime && nodeNow - m_lastReceiveTime > (UInt64) m_settings.m_linkTimeoutMs * 1000 )
    {
        CloseNow( DRN_LINKREASON_LINK_TIMEOUT, "nothing received for too long" );
        return;
    }

    // the packets of this pass were given to the receiver when they arrived
    if ( !EndReceivePass( nodeNow ) || LINKSTATE_CLOSING == m_state )
        return;
    if ( !m_channel.IsNULL() )
        m_sender->OnTransportQueue( nodeNow, m_channel->GetQueuedSendBytes() );
    if ( !m_sender->Tick( nodeNow ) )
    {
        CloseNow( DRN_LINKREASON_LINK_TIMEOUT, "the sender gave the link up" );
        return;
    }

    if ( LINKSTATE_OPERATIONAL == m_state )
    {
        if ( CDRNLinkReliability::GetElapsed( nodeNow, m_lastSendTime ) >= (UInt64) m_settings.m_echoIntervalMs * 1000 && !m_sender->HasQueuedOutput() )
            QueueLinkMessage( DRN_LANE_UNRELIABLE, DRN_LINK_ECHO, GUCEF_NULL, 0 );

        UInt32 ackWaitUs = 0;
        if ( m_receiver->TakeAckWait( nodeNow, ackWaitUs ) )
        {
            UInt8 ackWait[ 10 ];
            QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, CDRNLinkReliability::AckWaitOpcode, ackWait, CDRNWireWriter::EncodeVarUInt64( ackWaitUs, ackWait ) );
        }

        CheckRoute();
        ExchangeChannelMessages();
        SendProbe( nodeNow );

        if ( CDRNLinkReliability::GetElapsed( nodeNow, m_lastLatencyEventTime ) >= (UInt64) m_settings.m_latencyUpdateIntervalMs * 1000 )
        {
            m_lastLatencyEventTime = nodeNow;
            CDRNLatencyInfoEventData eventData;
            m_meter->GetLatencyInfo( eventData.GetData() );
            if ( eventData.GetData().sampleCount > 0 )
            {
                NotifyObservers( LatencyUpdateEvent, &eventData );
                if ( LINKSTATE_CLOSED == m_state )
                    return;
            }
        }
    }

    // a peer hears from this end also while nothing that waits may leave
    const bool isSilent = LINKSTATE_OPERATIONAL == m_state && CDRNLinkReliability::GetElapsed( nodeNow, m_lastSendTime ) >= (UInt64) m_settings.m_echoIntervalMs * 1000;
    FlushImp( isSilent || m_receiver->IsAckDue( nodeNow ) );
    CheckPulse( nodeNow );
}

/*-------------------------------------------------------------------------*/

/** Asks for passes that are closer together while messages wait for less than the usual time between two */
void
CDRNPeerLink::CheckPulse( UInt64 now )
{GUCEF_TRACE;

    if ( LINKSTATE_OPERATIONAL != m_state )
        return;
    if ( m_sender->HasQueuedOutput() && m_sender->GetNextTime( now ) < now + QuickPulseHorizonUs )
    {
        m_quickPulseTime = now;
        RequestQuickPulse( true );
    }
    else
    if ( m_hasQuickPulse && now > m_quickPulseTime + QuickPulseHoldUs )
        RequestQuickPulse( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::RequestQuickPulse( bool isWanted )
{GUCEF_TRACE;

    if ( isWanted == m_hasQuickPulse || m_channel.IsNULL() )
        return;
    CORE::PulseGeneratorPtr pulseGenerator = m_channel->GetPulseGenerator();
    if ( pulseGenerator.IsNULL() )
        return;
    m_hasQuickPulse = isWanted;
    if ( isWanted )
        pulseGenerator->RequestPeriodicPulses( this, QuickPulseMs );
    else
        pulseGenerator->RequestStopOfPeriodicUpdates( this );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetPathBudget( CDRNPathBudget* budget, UInt32 connection )
{GUCEF_TRACE;

    if ( !m_sender.IsNULL() )
        m_sender->SetPathBudget( budget, connection );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetMaxSendRate( UInt64 maxBytesPerSecond )
{GUCEF_TRACE;

    if ( !m_sender.IsNULL() )
        m_sender->SetMaxSendRate( maxBytesPerSecond );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetSendRate( void ) const
{GUCEF_TRACE;

    return m_sender.IsNULL() ? DRN_UNLIMITED : m_sender->GetSendRate( CDRNClock::NowInMicroseconds() );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetSendAllowance( UInt8 lane, UInt8 msgClass )
{GUCEF_TRACE;

    if ( m_sender.IsNULL() || LINKSTATE_OPERATIONAL != m_state )
        return 0;
    return m_sender->GetSendAllowance( CDRNClock::NowInMicroseconds(), GetSendClass( lane, msgClass ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::Commit( void )
{GUCEF_TRACE;

    if ( m_sender.IsNULL() )
        return;
    m_sender->Commit( CDRNClock::NowInMicroseconds() );
    FlushImp( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ExchangeChannelMessages( void )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() )
        return;
    m_channel->SetPeerLinkState( m_initiator, m_lastReceiveTime, GetLossPermille() );
    if ( m_settings.m_protocolMinor < DRN_PROTOCOL_MINOR_LEADER_ELECTION || m_remoteProtocolMinor < DRN_PROTOCOL_MINOR_LEADER_ELECTION )
        return;
    CORE::CDynamicBuffer payload;
    UInt32 opcode = 0;
    for ( UInt32 i=0; i<MaxChannelMessagesPerTick && m_channel->TakePeerMessage( opcode, payload ); ++i )
    {
        if ( DRN_LINK_RELAY_PATHS == opcode || DRN_LINK_RELAY_ROUTE == opcode )
            QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, opcode, payload.GetConstBufferPtr(), payload.GetDataSize() );
        payload.SetDataSize( 0 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::GetProbeRtt( UInt32& rttUs, UInt32& varianceUs ) const
{GUCEF_TRACE;

    rttUs = m_givenProbeRttUs;
    varianceUs = m_givenProbeVarianceUs;
    return m_hasGivenProbe;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetProbeInterval( UInt32 probeIntervalMs )
{GUCEF_TRACE;

    m_probeIntervalMs = probeIntervalMs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::IsProbePeer( void ) const
{GUCEF_TRACE;

    return LINKSTATE_OPERATIONAL == m_state && m_settings.m_protocolMinor >= DRN_PROTOCOL_MINOR_LEADER_ELECTION && m_remoteProtocolMinor >= DRN_PROTOCOL_MINOR_LEADER_ELECTION;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::CheckRoute( void )
{GUCEF_TRACE;

    UInt32 route = m_channel.IsNULL() ? m_probeRoute : m_channel->GetRouteNumber();
    if ( route == m_probeRoute )
        return;

    m_probeRoute = route;
    m_ownMeter.RestartLoss();
    m_sender->OnPathChanged( CDRNClock::NowInMicroseconds() );

    // an answer to a probe that went the old way says nothing of the new one
    m_probeSamples = 0;
    m_lastProbeTime = 0;
    for ( UInt32 i=0; i<MaxProbesUnderWay; ++i )
        m_probes[ i ].isUnderWay = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SendProbe( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( 0 == m_probeIntervalMs || !IsProbePeer() )
        return;
    CheckRoute();
    if ( 0 != m_lastProbeTime && nodeNow < m_lastProbeTime + (UInt64) m_probeIntervalMs * 1000 )
        return;
    m_lastProbeTime = nodeNow;

    // the peer cannot answer what it did not get
    CProbe& probe = m_probes[ m_nextProbe ];
    probe.isUnderWay = CDRNCrypto::RandomBytes( probe.random, DRN_PROBE_SIZE );
    if ( !probe.isUnderWay )
        return;
    m_nextProbe = ( m_nextProbe + 1 ) % MaxProbesUnderWay;
    probe.sendTime = CDRNClock::NowInMicroseconds();
    QueueLinkMessage( DRN_LANE_UNRELIABLE, DRN_LINK_PROBE, probe.random, DRN_PROBE_SIZE );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnProbe( const CDRNMessageView& message )
{GUCEF_TRACE;

    // the answer goes out with the flush after the packet
    if ( !IsProbePeer() || DRN_PROBE_SIZE != message.payloadSize || m_probeAnswers >= MaxProbeAnswersPerPacket )
        return;
    if ( QueueLinkMessage( DRN_LANE_UNRELIABLE, DRN_LINK_PROBE_REPLY, message.payload, message.payloadSize ) )
        ++m_probeAnswers;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnProbeReply( const CDRNMessageView& message )
{GUCEF_TRACE;

    if ( !IsProbePeer() || DRN_PROBE_SIZE != message.payloadSize )
        return;
    CheckRoute();
    for ( UInt32 i=0; i<MaxProbesUnderWay; ++i )
    {
        CProbe& probe = m_probes[ i ];
        if ( !probe.isUnderWay || 0 != memcmp( probe.random, message.payload, DRN_PROBE_SIZE ) )
            continue;

        probe.isUnderWay = false;
        UInt64 now = CDRNClock::NowInMicroseconds();
        UInt64 elapsed = now > probe.sendTime ? now - probe.sendTime : 0;
        UInt32 rtt = elapsed > 0xFFFFFFFF ? 0xFFFFFFFF : (UInt32) elapsed;
        if ( 0 == m_probeSamples )
        {
            m_probeRttUs = rtt;
            m_probeVarianceUs = rtt / 2;
        }
        else
        {
            UInt32 deviation = rtt > m_probeRttUs ? rtt - m_probeRttUs : m_probeRttUs - rtt;
            m_probeVarianceUs = (UInt32) ( ( 3 * (UInt64) m_probeVarianceUs + deviation ) / 4 );
            m_probeRttUs = (UInt32) ( ( 7 * (UInt64) m_probeRttUs + rtt ) / 8 );
        }
        ++m_probeSamples;
        if ( !m_hasGivenProbe || m_probeSamples >= ProbeSamplesOfNewRoute )
        {
            m_hasGivenProbe = true;
            m_givenProbeRttUs = m_probeRttUs;
            m_givenProbeVarianceUs = m_probeVarianceUs;
        }
        return;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetLossPermille( void ) const
{GUCEF_TRACE;

    return m_ownMeter.GetLossPermille();
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetEchoInterval( UInt32 echoIntervalMs )
{GUCEF_TRACE;

    m_settings.m_echoIntervalMs = echoIntervalMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetEchoInterval( void ) const
{GUCEF_TRACE;

    return m_settings.m_echoIntervalMs;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnPacket( const CORE::CDynamicBuffer& packetBuffer )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSED == m_state || LINKSTATE_IDLE == m_state )
        return;

    CReceiveScope scope( *this );
    const UInt8* data = static_cast< const UInt8* >( packetBuffer.GetConstBufferPtr() );
    UInt32 size = packetBuffer.GetDataSize();
    bool wasProtected = false;
    UInt8 packetKind = DRN_PACKETKIND_AEAD;
    bool isMac = CDRNPacketProtection::IsMacPacket( data, size );
    if ( isMac && ( !m_settings.m_allowPublicItems || !m_protection.IsReady() || LINKSTATE_OPERATIONAL != m_state ) )
    {
        // MAC packets only on an operational protected link whose policy allows public items
        RefuseDowngradedPacket( DRN_PACKETKIND_MAC, "MAC packets are not allowed on this link" );
        return;
    }
    if ( CDRNPacketProtection::IsPublicPlainPacket( data, size ) )
    {
        if ( !m_settings.m_allowPublicItems || DRN_PUBLICPROTECTION_NONE != m_settings.m_publicItemProtection || !m_protection.IsReady() || LINKSTATE_OPERATIONAL != m_state )
        {
            RefuseDowngradedPacket( DRN_PACKETKIND_PLAIN, "PLAIN packets are not allowed on this link" );
            return;
        }
        packetKind = DRN_PACKETKIND_PLAIN;
    }
    else
    if ( isMac || CDRNPacketProtection::IsProtectedPacket( data, size ) )
    {
        CORE::CDynamicBuffer& decrypted = m_receiveSlots[ m_receiveDepth - 1 ]->decrypted;
        if ( m_protection.IsReady() )
            MakePacketRoom( decrypted, size );
        if ( !m_protection.IsReady() || !m_protection.Unprotect( data, size, decrypted, packetKind ) )
        {
            // forged, changed or of another connection: dropped; a stream that carries one is broken
            ++m_authFailures;
            if ( m_transportIsReliable && m_protection.IsReady() )
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "a packet failed authentication" );
            return;
        }
        data = static_cast< const UInt8* >( decrypted.GetConstBufferPtr() );
        size = decrypted.GetDataSize();
        wasProtected = true;
        if ( !m_isPeerProtected )
        {
            m_isPeerProtected = true;
            ForgetUnprotected( CDRNClock::NowInMicroseconds() );
        }

        // the acceptor protects what it sends once the initiator showed that it has the keys
        if ( !m_initiator && !m_protection.IsSendEnabled() )
            m_protection.SetSendEnabled( true );
    }
    else
    if ( m_protection.IsReady() && ( LINKSTATE_OPERATIONAL == m_state || m_isPeerProtected ) )
    {
        // once protected, a plain packet can only be forged
        ++m_droppedPlainPackets;
        RefuseDowngradedPacket( DRN_PACKETKIND_PLAIN, "a plain packet on a protected link" );
        return;
    }

    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( DRN_PACKETKIND_PLAIN == packetKind )
    {
        // no integrity: it does not show that the peer is alive, it is not part of the traffic statistics and it takes
        // nothing of the receive limits of the authenticated traffic. It has limits of its own and is dropped, never
        // held back, above them.
        TDRNLinkAnomalyKind exceeded = DRN_ANOMALY_NONE;
        if ( !m_plainMonitor.MayReceive( now, exceeded ) )
        {
            ++m_plainPacketsOverLimit;
            m_plainMonitor.OnPacketDropped();
            return;
        }
        m_currentPacketProtected = false;
        ProcessReceivedPacket( data, size, now, DRN_PACKETKIND_PLAIN );
        return;
    }
    m_lastReceiveTime = now;

    CDRNLinkAnomaly traffic;
    if ( m_monitor.OnPacketArrival( now, size, traffic ) )
    {
        ReportAnomaly( TrafficAnomalyEvent, traffic );
        if ( LINKSTATE_CLOSED == m_state )
            return;
    }

    // packets held back for the receive limits go first, in the order they came
    if ( m_deferredHead < m_deferred.size() )
    {
        DeferPacket( data, size, wasProtected, packetKind );
        return;
    }

    TDRNLinkAnomalyKind exceeded = DRN_ANOMALY_NONE;
    if ( !m_monitor.MayReceive( now, exceeded ) )
    {
        // datagram channels: dropped, the reliable messages come again as nothing of the packet is acknowledged;
        // stream channels: held back until the peer is within its limits again
        ++m_rateLimitedPackets;
        Float64 threshold = DRN_LIMIT_MESSAGES_PER_SECOND == exceeded ? (Float64) m_settings.m_limits.m_maxMessagesPerSecond : (Float64) m_settings.m_limits.m_maxBytesPerSecond;
        ReportLimit( exceeded, threshold, threshold, CDRNLinkAnomaly::KindToString( exceeded ) + " limit reached", now );
        if ( LINKSTATE_CLOSED == m_state )
            return;
        if ( m_transportIsReliable )
        {
            DeferPacket( data, size, wasProtected, packetKind );
        }
        else
        {
            m_monitor.OnPacketDropped();
        }
        return;
    }

    m_currentPacketProtected = wasProtected;
    ProcessReceivedPacket( data, size, now, packetKind );
}

/*-------------------------------------------------------------------------*/

/**
 *  The peer has the keys. Everything before could come from anybody: what it left behind would work on in the protected link.
 *  The measurements start again, as do the receive limits. A packet held back for them has nothing the handshake waits for
 */
void
CDRNPeerLink::ForgetUnprotected( UInt64 now )
{GUCEF_TRACE;

    m_receiver->ForgetUnprotected( now );
    m_meter->Reset();
    m_ownMeter.Reset();
    m_monitor.Reset( m_settings.m_limits, m_settings.m_anomalies, now );
    m_deferred.clear();
    m_deferredProtected.clear();
    m_deferredHead = 0;
    m_deferredBytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::RefuseDowngradedPacket( UInt8 packetKind, const CORE::CString& why )
{GUCEF_TRACE;

    ++m_downgradedPackets;
    RefuseDowngrade( 0, 0, packetKind, why );

    // a peer with the same policy never sends it: on a stream it is an attack or a broken peer
    if ( LINKSTATE_CLOSED != m_state && m_transportIsReliable )
        CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, why );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::RefuseDowngrade( UInt8 msgClass, UInt32 opcode, UInt8 packetKind, const CORE::CString& why )
{GUCEF_TRACE;

    ++m_protectionDowngrades;
    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( 0 != m_lastDowngradeReport && CDRNLinkReliability::GetElapsed( now, m_lastDowngradeReport ) < 1000000 )
        return;
    m_lastDowngradeReport = now;

    // the class and opcode, never the payload
    static const char* kindNames[] = { "AEAD", "MAC", "PLAIN" };
    CDRNLinkAnomaly anomaly;
    anomaly.m_kind = DRN_ANOMALY_PROTECTION_DOWNGRADE;
    anomaly.m_measured = (Float64) packetKind;
    anomaly.m_threshold = 0;
    anomaly.m_nodeTime = now;
    anomaly.m_text = CORE::CString( "protection downgrade: class " ) + CORE::ToString( (UInt32) msgClass ) + " opcode " + CORE::ToString( opcode ) + " in a " +
                   ( packetKind < DRN_PACKETKIND_COUNT ? kindNames[ packetKind ] : "unknown" ) + " packet, " + why;
    ReportAnomaly( ProtectionAnomalyEvent, anomaly );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::DeferPacket( const UInt8* data, UInt32 size, bool wasProtected, UInt8 packetKind )
{GUCEF_TRACE;

    // at most a second's worth, and at least room for the largest message
    UInt64 cap = 0 != m_settings.m_limits.m_maxBytesPerSecond ? (UInt64) m_settings.m_limits.m_maxBytesPerSecond : (UInt64) DRN_MAX_STREAM_PACKET_SIZE;
    UInt64 minimumCap = (UInt64) m_settings.m_limits.m_maxMessageSize + DRN_MAX_PACKET_HEADER_SIZE + DRN_MAX_MESSAGE_HEADER_SIZE;
    if ( cap < minimumCap )
        cap = minimumCap;
    if ( m_deferredBytes + size > cap )
    {
        UInt64 now = CDRNClock::NowInMicroseconds();
        ReportLimit( DRN_LIMIT_DEFERRED_BYTES, (Float64) ( m_deferredBytes + size ), (Float64) cap, "more held back for the receive limits than allowed", now );
        if ( LINKSTATE_CLOSED != m_state )
            Close( DRN_LINKREASON_LIMIT_EXCEEDED, "the peer sends far over its receive limits" );
        return;
    }

    if ( m_deferredHead > 0 && m_deferredHead >= m_deferred.size() )
    {
        m_deferred.clear();
        m_deferredProtected.clear();
        m_deferredHead = 0;
    }
    m_deferred.push_back( CORE::CDynamicBuffer() );
    m_deferred.back().CopyFrom( 0, size, data );
    m_deferredProtected.push_back( wasProtected ? (UInt8) ( 1 + packetKind ) : ( DRN_PACKETKIND_PLAIN == packetKind ? (UInt8) 0x80 : (UInt8) 0 ) );
    m_deferredBytes += size;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ProcessDeferredPackets( UInt64 now )
{GUCEF_TRACE;

    // an observer of a message can tick the link: the packet its message is in goes on first, then those behind it
    if ( m_isProcessingDeferred )
        return;
    while ( m_deferredHead < m_deferred.size() && LINKSTATE_CLOSED != m_state )
    {
        TDRNLinkAnomalyKind exceeded = DRN_ANOMALY_NONE;
        if ( !m_monitor.MayReceive( now, exceeded ) )
            return;

        m_deferredScratch.Swap( m_deferred[ m_deferredHead ] );
        UInt8 deferredFlags = m_deferredHead < m_deferredProtected.size() ? m_deferredProtected[ m_deferredHead ] : (UInt8) 0;
        bool wasProtected = 0 != deferredFlags && 0x80 != deferredFlags;
        UInt8 packetKind = 0x80 == deferredFlags ? (UInt8) DRN_PACKETKIND_PLAIN : ( wasProtected ? (UInt8) ( deferredFlags - 1 ) : (UInt8) DRN_PACKETKIND_AEAD );
        ++m_deferredHead;
        m_deferredBytes -= m_deferredScratch.GetDataSize();

        // the queue can stay in use for long: neither the memory of a used entry nor the entry itself waits for its end
        m_deferred[ m_deferredHead - 1 ].Clear( false );
        if ( m_deferredHead >= MinUsedDeferredEntries && m_deferredHead >= m_deferred.size() / 2 )
        {
            UInt32 left = (UInt32) m_deferred.size() - m_deferredHead;
            for ( UInt32 i=0; i<left; ++i )
            {
                m_deferred[ i ].Swap( m_deferred[ m_deferredHead + i ] );
                m_deferredProtected[ i ] = m_deferredProtected[ m_deferredHead + i ];
            }
            m_deferred.resize( left );
            m_deferredProtected.resize( left );
            m_deferredHead = 0;
        }
        m_isProcessingDeferred = true;
        {
            CReceiveScope scope( *this );
            m_currentPacketProtected = wasProtected;
            ProcessReceivedPacket( static_cast< const UInt8* >( m_deferredScratch.GetConstBufferPtr() ), m_deferredScratch.GetDataSize(), now, packetKind );
        }
        m_isProcessingDeferred = false;
    }
    if ( m_deferredHead >= m_deferred.size() )
    {
        m_deferred.clear();
        m_deferredProtected.clear();
        m_deferredHead = 0;
        m_deferredBytes = 0;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Has the receiver hand over what it collected. Not from within a message: the receiver is at work then, its pass ends with
 *  a later tick
 *  @return false when the link is closed after it
 */
bool
CDRNPeerLink::EndReceivePass( UInt64 now )
{GUCEF_TRACE;

    if ( 0 != m_receiveDepth )
        return LINKSTATE_CLOSED != m_state;

    // the receiver collects over an operational link only, which takes nothing unprotected once it has keys
    CReceiveScope scope( *this );
    m_currentPacketProtected = m_protection.IsReady();
    m_receiver->EndPass( now, *this );
    if ( LINKSTATE_CLOSED == m_state )
        return false;
    ChargeMessages( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Charges the messages that came since the last call against the receive limits, those of PLAIN packets against theirs
 *  @param bytes of the packet they came in when it is not PLAIN
 */
void
CDRNPeerLink::ChargeMessages( UInt32 bytes )
{GUCEF_TRACE;

    if ( 0 != bytes || m_deliveredMessages != m_chargedMessages )
        m_monitor.OnReceived( bytes, (UInt32) ( m_deliveredMessages - m_chargedMessages ) );
    m_chargedMessages = m_deliveredMessages;
    if ( m_deliveredPlainMessages != m_chargedPlainMessages )
        m_plainMonitor.OnReceived( 0, (UInt32) ( m_deliveredPlainMessages - m_chargedPlainMessages ) );
    m_chargedPlainMessages = m_deliveredPlainMessages;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ProcessReceivedPacket( const UInt8* data, UInt32 size, UInt64 now, UInt8 packetKind )
{GUCEF_TRACE;

    UInt64 linkNow = CDRNLinkReliability::GetElapsed( now, m_linkEpoch );

    if ( DRN_PACKETKIND_PLAIN == packetKind )
    {
        // its own sequence space: nothing of it acknowledges, measures or advances the link's state
        CDRNPacketHeader notRead;
        UInt32 noLoss = 0;
        UInt32 refused = 0;
        CDRNLinkReliability::TPacketResult plainResult = m_receiver->ProcessPacket( now, data, size, DRN_PACKETKIND_PLAIN, *this, notRead, noLoss, refused );
        if ( LINKSTATE_CLOSED == m_state )
            return;
        m_plainMonitor.OnReceived( size, 0 );
        ChargeMessages( 0 );
        if ( refused > 0 )
            RefuseDowngrade( 0, 0, DRN_PACKETKIND_PLAIN, "a PLAIN packet carried messages that are not public lane 3 messages" );
        if ( CDRNLinkReliability::PACKET_TOO_FAR_AHEAD == plainResult )
            RefuseDowngrade( 0, 0, DRN_PACKETKIND_PLAIN, "a PLAIN packet with a sequence far ahead of the newest one" );
        if ( CDRNLinkReliability::PACKET_MALFORMED == plainResult && m_transportIsReliable )
            CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "malformed packet" );
        return;
    }

    m_probeAnswers = 0;
    CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    UInt32 noneRefused = 0;
    CDRNLinkReliability::TPacketResult result = m_receiver->ProcessPacket( now, data, size, packetKind, *this, header, lostBefore, noneRefused );
    if ( LINKSTATE_CLOSED == m_state )
        return;
    ChargeMessages( size );

    switch ( result )
    {
        case CDRNLinkReliability::PACKET_MALFORMED:
        {
            if ( m_transportIsReliable )
            {
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "malformed packet" );
                return;
            }
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Dropped a malformed packet" );
            return;
        }
        case CDRNLinkReliability::PACKET_PROTOCOL_ERROR:
        {
            CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "an acknowledgement of a packet that was never sent or a fragment that contradicts its message" );
            return;
        }
        case CDRNLinkReliability::PACKET_REFUSED:
        {
            // a stream does not send it again: a peer that sends more than the handshake before it authenticated is done
            if ( m_transportIsReliable )
            {
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "more than the handshake before the link was operational" );
                return;
            }
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Dropped a packet with more than the handshake before the link is operational" );
            return;
        }
        case CDRNLinkReliability::PACKET_WINDOW_FULL:
        {
            // a datagram channel only: dropped unacknowledged, its messages come again once the lane's window moved
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Dropped a packet with a reliable message beyond the window of its lane" );
            return;
        }
        case CDRNLinkReliability::PACKET_LIMIT_EXCEEDED:
        {
            TDRNLinkAnomalyKind kind = DRN_LIMIT_MESSAGE_SIZE;
            Float64 threshold = (Float64) CDRNLinkReliability::GetMessageSizeLimit( m_settings.m_limits.m_maxMessageSize );
            switch ( m_receiver->GetLimitViolation() )
            {
                case CDRNLinkReliability::LIMIT_FRAGMENT_GROUPS:
                {
                    kind = DRN_LIMIT_FRAGMENT_GROUPS;
                    threshold = (Float64) m_settings.m_limits.m_maxFragmentGroups;
                    break;
                }
                case CDRNLinkReliability::LIMIT_FRAGMENT_BYTES:
                {
                    kind = DRN_LIMIT_FRAGMENT_BYTES;
                    threshold = (Float64) m_settings.m_limits.m_maxFragmentBytes;
                    break;
                }
                default:
                    break;
            }
            CORE::CString text = CDRNLinkAnomaly::KindToString( kind ) + " limit exceeded";
            ReportLimit( kind, threshold, threshold, text, now );
            if ( LINKSTATE_CLOSED != m_state )
                Close( DRN_LINKREASON_LIMIT_EXCEEDED, text );
            return;
        }
        case CDRNLinkReliability::PACKET_ACCEPTED:
        {
            CheckRoute();
            m_meter->OnPacketReceived( header, linkNow, lostBefore );
            if ( m_meter != &m_ownMeter )
                m_ownMeter.OnPacketReceived( header, linkNow, lostBefore );
            if ( DRN_PACKETKIND_PLAIN != packetKind && 0 != header.ackSequence && header.echoTime <= linkNow && m_linkEpoch + header.echoTime > m_lastSentThatArrived )
                m_lastSentThatArrived = m_linkEpoch + header.echoTime;
            CDRNLinkAnomaly clock;
            if ( m_monitor.OnPacketTimed( now, linkNow, header.sendTime, clock ) )
                ReportAnomaly( ClockAnomalyEvent, clock );

            // a probe is answered at once: what the answer waits here counts as time of the way
            if ( m_probeAnswers > 0 && LINKSTATE_OPERATIONAL == m_state )
                FlushImp( false );

            // an acknowledgement covers a limited number of packets: within a burst it cannot wait for the tick
            if ( LINKSTATE_OPERATIONAL == m_state && m_receiver->IsAckDueWithinPass( now ) )
                FlushImp( true );
            return;
        }
        default:
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ReportLimit( TDRNLinkAnomalyKind kind, Float64 measured, Float64 threshold, const CORE::CString& text, UInt64 now )
{GUCEF_TRACE;

    if ( !m_monitor.OnLimitHit( kind, now ) )
        return;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Peer " << m_remoteEndpoint.ToString() << ": " << text );
    CDRNLinkAnomalyEventData eventData;
    CDRNLinkAnomaly& anomaly = eventData.GetData();
    anomaly.m_kind = kind;
    anomaly.m_measured = measured;
    anomaly.m_threshold = threshold;
    anomaly.m_nodeTime = now;
    anomaly.m_text = text;
    NotifyObservers( PeerLimitExceededEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::ReportAnomaly( const CORE::CEvent& eventid, const CDRNLinkAnomaly& anomaly )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Peer " << m_remoteEndpoint.ToString() << ": " << anomaly.m_text );
    CDRNLinkAnomalyEventData eventData( anomaly );
    NotifyObservers( eventid, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::OnLinkMessage( const CDRNMessageView& message )
{GUCEF_TRACE;

    ++( DRN_PACKETKIND_PLAIN == message.packetKind ? m_deliveredPlainMessages : m_deliveredMessages );

    // what a MAC or PLAIN packet may carry: public item data (and RPC frames in MAC packets); the rest is refused
    if ( DRN_PACKETKIND_AEAD != message.packetKind )
    {
        bool allowed = false;
        if ( DRN_PACKETKIND_MAC == message.packetKind )
            allowed = DRN_MSGCLASS_REPL == message.msgClass || DRN_MSGCLASS_STREAM == message.msgClass || DRN_MSGCLASS_RPC == message.msgClass;
        else
            allowed = ( DRN_MSGCLASS_REPL == message.msgClass || DRN_MSGCLASS_STREAM == message.msgClass ) && DRN_LANE_UNRELIABLE == message.lane;
        if ( !allowed || LINKSTATE_OPERATIONAL != m_state )
        {
            RefuseDowngrade( message.msgClass, message.opcode, message.packetKind, "the message class may not travel in this packet kind" );
            return LINKSTATE_CLOSED != m_state;
        }
    }

    if ( DRN_MSGCLASS_LINK == message.msgClass )
        return HandleLinkMessage( message );

    if ( LINKSTATE_OPERATIONAL != m_state )
        return LINKSTATE_CLOSED != m_state;

    if ( GUCEF_NULL != m_session )
        m_session->OnLinkTraffic( *this, false, message.lane, message.msgClass, message.opcode, message.payload, message.payloadSize, GUCEF_NULL, 0, message.packetKind );

    // the slot of the packet: the message stays as it is when an observer causes another one to arrive
    CDRNLinkMessageEventData& rxMessage = m_receiveSlots[ m_receiveDepth - 1 ]->message;
    CDRNLinkMessage& rx = rxMessage.GetData();
    rx.m_lane = message.lane;
    rx.m_msgClass = message.msgClass;
    rx.m_opcode = message.opcode;
    rx.m_packetKind = message.packetKind;
    rx.m_payload.LinkTo( message.payload, message.payloadSize );
    NotifyObservers( MessageReceivedEvent, &rxMessage );
    return LINKSTATE_CLOSED != m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::HandleLinkMessage( const CDRNMessageView& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.payload, message.payloadSize );
    switch ( message.opcode )
    {
        case DRN_LINK_RELAY_PATHS:
        case DRN_LINK_RELAY_ROUTE:
        {
            if ( LINKSTATE_OPERATIONAL == m_state && !m_channel.IsNULL() )
                m_channel->OnPeerMessage( message.opcode, reader );
            return true;
        }
        case DRN_LINK_HELLO:
        {
            if ( m_initiator || LINKSTATE_AWAITING_HELLO != m_state )
                return true;

            UInt8 major = 0, minor = 0;
            UInt32 features = 0;
            CORE::CString service;
            const UInt8* policyHash = GUCEF_NULL;
            UInt32 policyHashSize = 0;
            const UInt8* peerEphemeral = GUCEF_NULL;
            UInt32 peerEphemeralSize = 0;
            UInt32 offerCount = 0;
            if ( !reader.ReadUInt8( major ) || !reader.ReadUInt8( minor ) || !reader.ReadVarUInt32( features ) )
            {
                Refuse( DRN_LINKREASON_PROTOCOL_ERROR, "malformed HELLO" );
                return false;
            }
            if ( DRN_PROTOCOL_VERSION_MAJOR != major )
            {
                Refuse( DRN_LINKREASON_PROTOCOL_VERSION, "protocol version " + CORE::UInt32ToString( major ) + " is not supported" );
                return false;
            }
            m_remoteProtocolMinor = minor;
            if ( !reader.ReadString( m_remoteNodeId ) || !reader.ReadString( service ) || !reader.ReadVarUInt64( m_remoteLinkEpoch ) ||
                 !reader.ReadSizedBytes( policyHash, policyHashSize ) || !reader.ReadSizedBytes( peerEphemeral, peerEphemeralSize ) ||
                 !reader.ReadVarUInt32( offerCount ) || offerCount > 32 || m_remoteLinkEpoch > CDRNLatencyMeter::MaxStatedTime )
            {
                Refuse( DRN_LINKREASON_PROTOCOL_ERROR, "malformed HELLO" );
                return false;
            }
            CORE::CString::StringVector offer;
            for ( UInt32 i=0; i<offerCount; ++i )
            {
                CORE::CString cipher;
                if ( !reader.ReadString( cipher ) )
                {
                    Refuse( DRN_LINKREASON_PROTOCOL_ERROR, "malformed HELLO" );
                    return false;
                }
                offer.push_back( cipher.Lowercase() );
            }
            if ( service != m_settings.m_serviceName )
            {
                Refuse( DRN_LINKREASON_SERVICE_MISMATCH, "service \"" + service + "\" is not offered here" );
                return false;
            }
            if ( DRN_HANDSHAKE_HASH_SIZE != policyHashSize || !CDRNCrypto::ConstantTimeEquals( policyHash, m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE ) )
            {
                Refuse( DRN_LINKREASON_POLICY, "the security policies differ" );
                return false;
            }
            m_helloPayload.SetDataSize( 0 );
            m_helloPayload.CopyFrom( 0, message.payloadSize, message.payload );
            NegotiateFeatures( features );

            // the first of our ciphers the peer offers too and that we have a codec for
            CORE::CString chosen;
            if ( m_settings.m_haveStaticKey && DRN_HANDSHAKE_KEY_SIZE == peerEphemeralSize && CDRNCrypto::IsKeyAgreementAvailable() )
            {
                for ( UInt32 i=0; i<m_settings.m_ciphers.size() && chosen.IsNULLOrEmpty(); ++i )
                {
                    CORE::CString cipher = m_settings.m_ciphers[ i ].Lowercase();
                    for ( UInt32 n=0; n<offer.size(); ++n )
                    {
                        if ( offer[ n ] == cipher && CDRNCrypto::IsCipherAvailable( cipher ) )
                        {
                            chosen = cipher;
                            break;
                        }
                    }
                }
            }
            if ( chosen.IsNULLOrEmpty() && m_settings.m_requireEncryption )
            {
                Refuse( DRN_LINKREASON_POLICY, 0 == peerEphemeralSize ? CORE::CString( "the security policy requires encryption and the peer offers none" )
                                                                      : CORE::CString( "no cipher in common" ) );
                return false;
            }

            if ( !CDRNCrypto::RandomBytes( m_nonce, DRN_CHALLENGE_NONCE_SIZE ) ||
                 ( !chosen.IsNULLOrEmpty() && !CDRNCrypto::GenerateKeyAgreementKeyPair( m_ephemeralPrivate, m_ephemeralPublic ) ) )
            {
                // a predictable challenge or key would make every proof replayable: no link without randomness
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): No randomness or key agreement for the challenge, refusing the link" );
                WipeHandshakeSecrets();
                Refuse( DRN_LINKREASON_LOCAL_ERROR, "the accepting side cannot make a challenge" );
                return false;
            }
            m_haveEphemeral = !chosen.IsNULLOrEmpty();
            CORE::CString method = m_authenticator.IsNULL() ? CORE::CString( "anonymous" ) : m_authenticator->GetMethodName();

            m_challengePayload.SetDataSize( 0 );
            CDRNWireWriter writer( m_challengePayload );
            writer.WriteSizedBytes( m_nonce, DRN_CHALLENGE_NONCE_SIZE );
            writer.WriteString( m_settings.m_nodeId );
            writer.WriteUInt8( m_settings.m_protocolMinor );
            writer.WriteString( method );
            writer.WriteSizedBytes( m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE );
            writer.WriteSizedBytes( m_ephemeralPublic, m_haveEphemeral ? DRN_HANDSHAKE_KEY_SIZE : 0 );
            writer.WriteSizedBytes( m_settings.m_staticPublicKey, m_haveEphemeral ? DRN_HANDSHAKE_KEY_SIZE : 0 );
            writer.WriteString( chosen );

            // a peer that announces features is answered with those of this side, inside the transcript as its own are
            if ( m_settings.m_protocolMinor >= DRN_PROTOCOL_MINOR_LINK_FEATURES && minor >= DRN_PROTOCOL_MINOR_LINK_FEATURES )
                writer.WriteVarUInt32( GetLocalFeatures() );
            ComputeTranscriptHash();

            if ( m_haveEphemeral )
            {
                // DH(e,e) and DH(s,e): only the holder of the static key gets these keys
                UInt8 sharedEphemeral[ DRN_HANDSHAKE_KEY_SIZE ];
                UInt8 sharedStatic[ DRN_HANDSHAKE_KEY_SIZE ];
                bool ok = CDRNCrypto::ComputeSharedSecret( m_ephemeralPrivate, peerEphemeral, sharedEphemeral ) &&
                          CDRNCrypto::ComputeSharedSecret( m_settings.m_staticPrivateKey, peerEphemeral, sharedStatic ) &&
                          DeriveKeys( sharedEphemeral, sharedStatic, chosen );
                memset( sharedEphemeral, 0, sizeof( sharedEphemeral ) );
                memset( sharedStatic, 0, sizeof( sharedStatic ) );
                memset( m_ephemeralPrivate, 0, sizeof( m_ephemeralPrivate ) );
                if ( !ok )
                {
                    Refuse( DRN_LINKREASON_KEY_MISMATCH, "the keys could not be agreed" );
                    return false;
                }
            }

            // CHALLENGE goes out in the clear; this side protects what it sends once a protected packet came in
            QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_CHALLENGE, m_challengePayload.GetConstBufferPtr(), writer.GetOffset() );
            SetState( LINKSTATE_CHALLENGE_SENT );
            m_stateDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_handshakeTimeoutMs * 1000;
            FlushImp( false );
            return LINKSTATE_CLOSED != m_state;
        }
        case DRN_LINK_CHALLENGE:
        {
            if ( !m_initiator || LINKSTATE_HELLO_SENT != m_state )
                return true;

            const UInt8* nonce = GUCEF_NULL;
            UInt32 nonceSize = 0;
            UInt8 minor = 0;
            CORE::CString method;
            const UInt8* policyHash = GUCEF_NULL;
            UInt32 policyHashSize = 0;
            const UInt8* peerEphemeral = GUCEF_NULL;
            UInt32 peerEphemeralSize = 0;
            const UInt8* peerStatic = GUCEF_NULL;
            UInt32 peerStaticSize = 0;
            CORE::CString chosen;
            if ( !reader.ReadSizedBytes( nonce, nonceSize ) || DRN_CHALLENGE_NONCE_SIZE != nonceSize ||
                 !reader.ReadString( m_remoteNodeId ) || !reader.ReadUInt8( minor ) || !reader.ReadString( method ) ||
                 !reader.ReadSizedBytes( policyHash, policyHashSize ) || !reader.ReadSizedBytes( peerEphemeral, peerEphemeralSize ) ||
                 !reader.ReadSizedBytes( peerStatic, peerStaticSize ) || !reader.ReadString( chosen ) )
            {
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "malformed CHALLENGE" );
                return false;
            }
            UInt32 features = DRN_FEATURE_NONE;
            if ( m_settings.m_protocolMinor >= DRN_PROTOCOL_MINOR_LINK_FEATURES && minor >= DRN_PROTOCOL_MINOR_LINK_FEATURES && !reader.ReadVarUInt32( features ) )
            {
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "malformed CHALLENGE" );
                return false;
            }
            m_remoteProtocolMinor = minor;
            NegotiateFeatures( features );
            memcpy( m_nonce, nonce, DRN_CHALLENGE_NONCE_SIZE );
            if ( DRN_HANDSHAKE_HASH_SIZE != policyHashSize || !CDRNCrypto::ConstantTimeEquals( policyHash, m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE ) )
            {
                CloseNow( DRN_LINKREASON_POLICY, "the security policies differ" );
                return false;
            }
            m_challengePayload.SetDataSize( 0 );
            m_challengePayload.CopyFrom( 0, message.payloadSize, message.payload );
            ComputeTranscriptHash();

            if ( chosen.IsNULLOrEmpty() )
            {
                WipeHandshakeSecrets();
                if ( m_settings.m_requireEncryption )
                {
                    CloseNow( DRN_LINKREASON_POLICY, "the security policy requires encryption and the acceptor offers none" );
                    return false;
                }
                if ( m_havePinnedKey )
                {
                    CloseNow( DRN_LINKREASON_KEY_MISMATCH, "the acceptor does not prove the pinned key" );
                    return false;
                }
            }
            else
            {
                // a cipher we did not offer means HELLO was changed on the way
                bool offered = false;
                for ( UInt32 i=0; i<m_offeredCiphers.size() && !offered; ++i )
                    offered = m_offeredCiphers[ i ] == chosen;
                if ( !offered || !m_haveEphemeral || DRN_HANDSHAKE_KEY_SIZE != peerEphemeralSize || DRN_HANDSHAKE_KEY_SIZE != peerStaticSize )
                {
                    WipeHandshakeSecrets();
                    CloseNow( DRN_LINKREASON_POLICY, "the acceptor chose a cipher that was not offered" );
                    return false;
                }
                if ( m_havePinnedKey && !CDRNCrypto::ConstantTimeEquals( peerStatic, m_pinnedKey, DRN_HANDSHAKE_KEY_SIZE ) )
                {
                    WipeHandshakeSecrets();
                    CloseNow( DRN_LINKREASON_KEY_MISMATCH, "the acceptor's key is not the pinned key" );
                    return false;
                }
                memcpy( m_peerStaticKey, peerStatic, DRN_HANDSHAKE_KEY_SIZE );
                m_havePeerStaticKey = true;

                UInt8 sharedEphemeral[ DRN_HANDSHAKE_KEY_SIZE ];
                UInt8 sharedStatic[ DRN_HANDSHAKE_KEY_SIZE ];
                bool ok = CDRNCrypto::ComputeSharedSecret( m_ephemeralPrivate, peerEphemeral, sharedEphemeral ) &&
                          CDRNCrypto::ComputeSharedSecret( m_ephemeralPrivate, peerStatic, sharedStatic ) &&
                          DeriveKeys( sharedEphemeral, sharedStatic, chosen );
                memset( sharedEphemeral, 0, sizeof( sharedEphemeral ) );
                memset( sharedStatic, 0, sizeof( sharedStatic ) );
                WipeHandshakeSecrets();
                if ( !ok )
                {
                    CloseNow( DRN_LINKREASON_KEY_MISMATCH, "the keys could not be agreed" );
                    return false;
                }
                // from AUTH on everything this side sends is protected
                m_protection.SetSendEnabled( true );
            }

            CDRNAuthContext context;
            context.serviceName = m_settings.m_serviceName;
            context.initiatorNodeId = m_settings.m_nodeId;
            context.acceptorNodeId = m_remoteNodeId;
            memcpy( context.nonce, m_nonce, DRN_CHALLENGE_NONCE_SIZE );
            memcpy( context.transcriptHash, m_transcriptHash, DRN_HANDSHAKE_HASH_SIZE );
            memcpy( context.policyHash, m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE );
            context.requirePolicyHash = m_settings.m_requireTokenPolicyHash;

            CORE::CString ourMethod = m_authenticator.IsNULL() ? CORE::CString( "anonymous" ) : m_authenticator->GetMethodName();
            CORE::CDynamicBuffer proof;
            if ( !m_authenticator.IsNULL() && !m_authenticator->CreateProof( context, proof ) )
                proof.SetDataSize( 0 );

            m_txScratch.SetDataSize( 0 );
            CDRNWireWriter writer( m_txScratch );
            writer.WriteString( ourMethod );
            writer.WriteSizedBytes( proof.GetConstBufferPtr(), proof.GetDataSize() );
            QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_AUTH, m_txScratch.GetConstBufferPtr(), writer.GetOffset() );

            if ( m_protection.IsReady() )
                m_receiver->AwaitProtected();
            SetState( LINKSTATE_AUTH_SENT );
            m_stateDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_handshakeTimeoutMs * 1000;
            FlushImp( false );
            return LINKSTATE_CLOSED != m_state;
        }
        case DRN_LINK_AUTH:
        {
            if ( m_initiator || LINKSTATE_CHALLENGE_SENT != m_state )
                return true;
            if ( m_protection.IsReady() && !m_currentPacketProtected )
                return true;    // with agreed keys AUTH only counts protected: a plain one was not made with them

            CORE::CString method;
            const UInt8* proof = GUCEF_NULL;
            UInt32 proofSize = 0;
            if ( !reader.ReadString( method ) || !reader.ReadSizedBytes( proof, proofSize ) )
            {
                Refuse( DRN_LINKREASON_PROTOCOL_ERROR, "malformed AUTH" );
                return false;
            }

            CORE::CString ourMethod = m_authenticator.IsNULL() ? CORE::CString( "anonymous" ) : m_authenticator->GetMethodName();
            if ( method != ourMethod )
            {
                Refuse( DRN_LINKREASON_AUTH_METHOD, "authentication method \"" + ourMethod + "\" is required" );
                return false;
            }

            CDRNAuthContext context;
            context.serviceName = m_settings.m_serviceName;
            context.initiatorNodeId = m_remoteNodeId;
            context.acceptorNodeId = m_settings.m_nodeId;
            memcpy( context.nonce, m_nonce, DRN_CHALLENGE_NONCE_SIZE );
            memcpy( context.transcriptHash, m_transcriptHash, DRN_HANDSHAKE_HASH_SIZE );
            memcpy( context.policyHash, m_settings.m_policyHash, DRN_HANDSHAKE_HASH_SIZE );
            context.requirePolicyHash = m_settings.m_requireTokenPolicyHash;

            m_authResult = CDRNAuthResult();
            if ( !m_authenticator.IsNULL() && !m_authenticator->VerifyProof( context, proof, proofSize, m_authResult ) )
            {
                Refuse( DRN_LINKREASON_AUTH_FAILED, m_authResult.refusalText.IsNULLOrEmpty() ? CORE::CString( "authentication failed" ) : m_authResult.refusalText );
                return false;
            }

            CDRNBanEntry ban;
            bool banned = false;
            if ( GUCEF_NULL != m_settings.m_banList )
            {
                banned = m_settings.m_banList->IsUserBanned( m_authResult.userId, &ban );
                if ( !banned && m_authResult.publicKey.GetDataSize() > 0 )
                    banned = m_settings.m_banList->IsPublicKeyBanned( static_cast< const UInt8* >( m_authResult.publicKey.GetConstBufferPtr() ), m_authResult.publicKey.GetDataSize(), &ban );
                for ( size_t a=0; !banned && a<m_authResult.accounts.size(); ++a )
                    banned = m_settings.m_banList->IsAccountBanned( m_authResult.accounts[ a ], &ban );
            }
            if ( banned )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): User \"" << m_authResult.userId << "\" is banned" );
                Refuse( DRN_LINKREASON_BANNED, ban.m_reason.IsNULLOrEmpty() ? CORE::CString( "banned" ) : "banned: " + ban.m_reason );
                return false;
            }

            // WELCOME is the first message this side protects
            m_txScratch.SetDataSize( 0 );
            CDRNWireWriter writer( m_txScratch );
            writer.WriteVarUInt32( m_linkId );
            writer.WriteVarUInt64( m_linkEpoch );
            QueueLinkMessage( DRN_LANE_RELIABLE_ORDERED, DRN_LINK_WELCOME, m_txScratch.GetConstBufferPtr(), writer.GetOffset() );
            SetState( LINKSTATE_OPERATIONAL );
            FlushImp( false );
            if ( LINKSTATE_CLOSED == m_state )
                return false;

            NotifyObservers( LinkOperationalEvent );
            return LINKSTATE_CLOSED != m_state;
        }
        case DRN_LINK_WELCOME:
        {
            if ( !m_initiator || LINKSTATE_AUTH_SENT != m_state )
                return true;
            if ( m_protection.IsReady() && !m_currentPacketProtected )
                return true;    // only the acceptor that holds the keys can send WELCOME

            if ( !reader.ReadVarUInt32( m_linkId ) || !reader.ReadVarUInt64( m_remoteLinkEpoch ) || m_remoteLinkEpoch > CDRNLatencyMeter::MaxStatedTime )
            {
                CloseNow( DRN_LINKREASON_PROTOCOL_ERROR, "malformed WELCOME" );
                return false;
            }
            SetState( LINKSTATE_OPERATIONAL );
            NotifyObservers( LinkOperationalEvent );
            return LINKSTATE_CLOSED != m_state;
        }
        case DRN_LINK_REFUSE:
        {
            CORE::CString text;
            TDRNLinkReason reason = ReadRefuseReason( reader, text );

            CDRNLinkClosedEventData eventData;
            eventData.GetData().m_reason = reason;
            eventData.GetData().m_text = text;
            eventData.GetData().m_wasOperational = false;
            NotifyObservers( LinkRefusedEvent, &eventData );
            CloseNow( DRN_LINKREASON_REFUSED_BY_PEER, text );
            return false;
        }
        case DRN_LINK_CLOSE:
        {
            CORE::CString text;
            ReadRefuseReason( reader, text );
            CloseNow( DRN_LINKREASON_REMOTE_CLOSED, text );
            return false;
        }
        case DRN_LINK_PROBE:
        {
            OnProbe( message );
            return true;
        }
        case DRN_LINK_PROBE_REPLY:
        {
            OnProbeReply( message );
            return true;
        }
        case DRN_LINK_ECHO:
        default:
        {
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnNotify( CORE::CNotifier* notifier                 ,
                        const CORE::CEvent& eventid               ,
                        CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() || notifier != m_channel.GetPointerAlways() )
        return;

    if ( CORE::CNotifier::DestructionEvent == eventid )
        OnChannelLost();
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelPacketReceived( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() || notifier != m_channel.GetPointerAlways() )
        return;
    if ( GUCEF_NULL != eventData )
        OnPacket( static_cast< const CDRNPacketEventData* >( eventData )->GetData() );     // const: no private copy
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelConnectedEvent( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() || notifier != m_channel.GetPointerAlways() )
        return;
    OnChannelConnected();
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelDisconnectedEvent( CORE::CNotifier* notifier    ,
                                          const CORE::CEvent& eventId  ,
                                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() || notifier != m_channel.GetPointerAlways() )
        return;

    // what came before the end is handed over
    if ( LINKSTATE_OPERATIONAL == m_state && !EndReceivePass( CDRNClock::NowInMicroseconds() ) )
        return;
    OnChannelLost();
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelErrorEvent( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_channel.IsNULL() || notifier != m_channel.GetPointerAlways() )
        return;

    CORE::CString text = GUCEF_NULL != eventData ? static_cast< CDRNChannelErrorEventData* >( eventData )->GetData() : CORE::CString( "channel error" );
    if ( LINKSTATE_CONNECTING == m_state )
        CloseNow( DRN_LINKREASON_CONNECT_FAILED, text );
    else
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "DRNPeerLink(" << CORE::PointerToString( this ) << "): Channel error: " << text );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::OnChannelLost( void )
{GUCEF_TRACE;

    if ( LINKSTATE_CLOSING == m_state )
        CloseNow( m_closeReason, m_closeText );
    else
    if ( LINKSTATE_CONNECTING == m_state )
        CloseNow( DRN_LINKREASON_CONNECT_FAILED, "the channel did not connect" );
    else
        CloseNow( DRN_LINKREASON_CHANNEL_LOST, "the channel was disconnected" );
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink::TLinkState
CDRNPeerLink::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::IsOperational( void ) const
{GUCEF_TRACE;

    return LINKSTATE_OPERATIONAL == m_state;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetFeatures( void ) const
{GUCEF_TRACE;

    return IsOperational() ? m_plan.m_features : DRN_FEATURE_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::IsClosed( void ) const
{GUCEF_TRACE;

    return LINKSTATE_CLOSED == m_state;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetLastReceiveTime( void ) const
{GUCEF_TRACE;

    return m_lastReceiveTime;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetLastSentThatArrived( void ) const
{GUCEF_TRACE;

    return m_lastSentThatArrived;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::IsInitiator( void ) const
{GUCEF_TRACE;

    return m_initiator;
}

/*-------------------------------------------------------------------------*/

TDRNLinkReason
CDRNPeerLink::GetCloseReason( void ) const
{GUCEF_TRACE;

    return m_closeReason;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::GetLatencyInfo( CDRNLatencyInfo& info ) const
{GUCEF_TRACE;

    m_meter->GetLatencyInfo( info );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetLinkTime( void ) const
{GUCEF_TRACE;

    return CDRNClock::NowInMicroseconds() - m_linkEpoch;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetLocalLinkEpoch( void ) const
{GUCEF_TRACE;

    return m_linkEpoch;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetRemoteLinkEpoch( void ) const
{GUCEF_TRACE;

    return m_remoteLinkEpoch;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetEstimatedRemoteTime( UInt64 localNodeTime ) const
{GUCEF_TRACE;

    CDRNLatencyInfo info;
    m_meter->GetLatencyInfo( info );
    Int64 remoteLinkTime = (Int64) localNodeTime - (Int64) m_linkEpoch + info.clockOffset;
    Int64 remoteNodeTime = remoteLinkTime + (Int64) m_remoteLinkEpoch;
    return remoteNodeTime > 0 ? (UInt64) remoteNodeTime : 0;
}

/*-------------------------------------------------------------------------*/

CDRNLinkStats
CDRNPeerLink::GetStats( void ) const
{GUCEF_TRACE;

    CDRNLinkStats stats;
    if ( !m_sender.IsNULL() )
        m_sender->AddStats( stats );
    if ( !m_receiver.IsNULL() )
        m_receiver->AddStats( stats );
    stats.m_rateLimitedPackets += m_rateLimitedPackets;
    return stats;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetNextSequence( void ) const
{GUCEF_TRACE;

    return m_sender.IsNULL() ? 1 : m_sender->GetNextSequence();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetUnackedCount( void ) const
{GUCEF_TRACE;

    return m_sender.IsNULL() ? 0 : m_sender->GetUnackedCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetSendBacklogBytes( void ) const
{GUCEF_TRACE;

    UInt64 backlog = 0;
    if ( !m_sender.IsNULL() )
    {
        if ( m_transportIsReliable )
            backlog = m_sender->GetKeptBytes();
        else
            for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
                backlog += m_sender->GetQueuedBytes( i );
    }
    if ( !m_channel.IsNULL() )
        backlog += m_channel->GetQueuedSendBytes();
    return backlog < GUCEF_UINT32MAX ? (UInt32) backlog : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetKeptSendBytes( void ) const
{GUCEF_TRACE;

    UInt64 kept = m_sender.IsNULL() ? 0 : m_sender->GetKeptBytes();
    return m_channel.IsNULL() ? kept : kept + m_channel->GetQueuedSendBytes();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetFileAllowance( void ) const
{GUCEF_TRACE;

    const UInt64 allowance = m_sender.IsNULL() ? 0 : m_sender->GetFileAllowance( CDRNClock::NowInMicroseconds() );
    const UInt64 most = GetSendBacklogLimit() / 2;
    return 0 == most || allowance < most ? allowance : most;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetSendBacklogLimit( void ) const
{GUCEF_TRACE;

    if ( 0 == m_settings.m_maxSendBacklogBytes || 0 == m_settings.m_limits.m_maxMessageSize )
        return 0;
    UInt64 minimum = 2 * (UInt64) m_settings.m_limits.m_maxMessageSize;
    return m_settings.m_maxSendBacklogBytes > minimum ? (UInt64) m_settings.m_maxSendBacklogBytes : minimum;
}

/*-------------------------------------------------------------------------*/

TDRNLinkReason
CDRNPeerLink::ReadRefuseReason( CDRNWireReader& reader, CORE::CString& text )
{GUCEF_TRACE;

    // what cannot be read, and a number this version does not know, is that the peer refused and no more
    UInt32 reason = 0;
    if ( !reader.ReadVarUInt32( reason ) || !reader.ReadString( text ) )
    {
        text.Clear();
        return DRN_LINKREASON_REFUSED_BY_PEER;
    }
    return DRN_LINKREASON_NONE == reason || reason > DRN_LINKREASON_KEY_MISMATCH ? DRN_LINKREASON_REFUSED_BY_PEER : (TDRNLinkReason) reason;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetMaxUnfragmentedPayload( void ) const
{GUCEF_TRACE;

    if ( m_sender.IsNULL() )
        return DRN_MAX_STREAM_PACKET_SIZE - DRN_MAX_PACKET_HEADER_SIZE - DRN_PACKET_PROTECTION_OVERHEAD - DRN_MAX_MESSAGE_HEADER_SIZE;
    UInt32 most = m_sender->GetMaxUnfragmentedPayload();
    if ( m_transportIsReliable && 0 != m_settings.m_limits.m_maxMessageSize && m_settings.m_limits.m_maxMessageSize < most )
        most = m_settings.m_limits.m_maxMessageSize;
    return most;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNPeerLink::GetRemoteNodeId( void ) const
{GUCEF_TRACE;

    return m_remoteNodeId;
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNPeerLink::GetRemoteProtocolMinor( void ) const
{GUCEF_TRACE;

    return m_remoteProtocolMinor;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetLinkId( void ) const
{GUCEF_TRACE;

    return m_linkId;
}

/*-------------------------------------------------------------------------*/

const CDRNAuthResult&
CDRNPeerLink::GetAuthResult( void ) const
{GUCEF_TRACE;

    return m_authResult;
}

/*-------------------------------------------------------------------------*/

CIDRNChannelPtr
CDRNPeerLink::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNPeerLink::GetRemoteEndpoint( void ) const
{GUCEF_TRACE;

    return m_remoteEndpoint;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::GetTelemetry( CORE::CDataNode& telemetry ) const
{GUCEF_TRACE;

    telemetry.SetAttribute( "linkId", m_linkId );
    telemetry.SetAttribute( "remoteNodeId", m_remoteNodeId );
    telemetry.SetAttribute( "remoteEndpoint", m_remoteEndpoint.ToString() );
    telemetry.SetAttribute( "userId", m_authResult.userId );
    telemetry.SetAttribute( "operational", LINKSTATE_OPERATIONAL == m_state );

    const CDRNLinkStats stats = GetStats();
    telemetry.SetAttribute( "packetsSent", stats.m_packetsSent );
    telemetry.SetAttribute( "packetsReceived", stats.m_packetsReceived );
    telemetry.SetAttribute( "bytesSent", stats.m_bytesSent );
    telemetry.SetAttribute( "bytesReceived", stats.m_bytesReceived );
    telemetry.SetAttribute( "messagesSent", stats.m_messagesSent );
    telemetry.SetAttribute( "messagesReceived", stats.m_messagesReceived );
    telemetry.SetAttribute( "packetsLost", stats.m_packetsLost );
    telemetry.SetAttribute( "duplicatePackets", stats.m_duplicatePackets );
    telemetry.SetAttribute( "tooOldPackets", stats.m_tooOldPackets );
    telemetry.SetAttribute( "staleMessages", stats.m_staleMessages );
    telemetry.SetAttribute( "duplicateMessages", stats.m_duplicateMessages );
    telemetry.SetAttribute( "messagesResent", stats.m_messagesResent );
    telemetry.SetAttribute( "preAuthRefusedPackets", stats.m_preAuthRefusedPackets );
    telemetry.SetAttribute( "rateLimitedPackets", stats.m_rateLimitedPackets );
    telemetry.SetAttribute( "windowRefusedPackets", stats.m_windowRefusedPackets );
    telemetry.SetAttribute( "plainTooFarPackets", stats.m_plainTooFarPackets );
    telemetry.SetAttribute( "plainPacketsOverLimit", m_plainPacketsOverLimit );
    telemetry.SetAttribute( "openFragmentGroups", m_receiver.IsNULL() ? (UInt32) 0 : m_receiver->GetOpenFragmentGroups() );
    telemetry.SetAttribute( "openFragmentBytes", m_receiver.IsNULL() ? (UInt32) 0 : m_receiver->GetOpenFragmentBytes() );
    telemetry.SetAttribute( "deferredPackets", (UInt32) ( m_deferred.size() - m_deferredHead ) );
    telemetry.SetAttribute( "deferredBytes", m_deferredBytes );
    UInt64 deferredMemory = (UInt64) m_deferred.size() * sizeof( CORE::CDynamicBuffer );
    for ( UInt32 i=0; i<m_deferred.size(); ++i )
        deferredMemory += m_deferred[ i ].GetBufferSize();
    telemetry.SetAttribute( "deferredMemoryBytes", deferredMemory );
    telemetry.SetAttribute( "keptSendBytes", GetKeptSendBytes() );
    if ( !m_sender.IsNULL() )
    {
        telemetry.SetAttribute( "sendBytesPerSecond", GetSendRate() );
        telemetry.SetAttribute( "bytesInFlight", m_sender->GetBytesInFlight() );
        telemetry.SetAttribute( "expiredMessages", m_sender->GetExpiredMessageCount() );
    }

    CDRNLatencyInfo info;
    m_meter->GetLatencyInfo( info );
    telemetry.SetAttribute( "rttUs", info.smoothedRtt );
    telemetry.SetAttribute( "rttJitterUs", info.rttVariance );
    telemetry.SetAttribute( "minRttUs", info.minRtt );
    telemetry.SetAttribute( "lossRatio", CORE::CVariant( info.lossRatio ) );
    telemetry.SetAttribute( "clockOffsetUs", info.clockOffset );

    m_monitor.GetTelemetry( telemetry );
    CORE::CDataNode* limitHits = telemetry.FindOrAddChild( "limitHits" );
    if ( GUCEF_NULL != limitHits )
        limitHits->SetAttribute( "protectionDowngrade", m_protectionDowngrades );
}

/*-------------------------------------------------------------------------*/

const CDRNLinkMonitor&
CDRNPeerLink::GetMonitor( void ) const
{GUCEF_TRACE;

    return m_monitor;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetDeferredPacketCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_deferred.size() - m_deferredHead );
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetChannelReaper( const CDRNChannelReaperPtr& reaper )
{GUCEF_TRACE;

    m_channelReaper = reaper;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::IsProtected( void ) const
{GUCEF_TRACE;

    return m_protection.IsReady();
}

/*-------------------------------------------------------------------------*/

const CDRNPacketProtection&
CDRNPeerLink::GetProtection( void ) const
{GUCEF_TRACE;

    return m_protection;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerLink::HasPinnedKey( void ) const
{GUCEF_TRACE;

    return m_havePinnedKey;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNPeerLink::GetPeerStaticKey( void ) const
{GUCEF_TRACE;

    return m_havePeerStaticKey ? m_peerStaticKey : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNPeerLink::GetTranscriptHash( void ) const
{GUCEF_TRACE;

    return m_transcriptHash;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetAuthenticationFailureCount( void ) const
{GUCEF_TRACE;

    return m_authFailures;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetDroppedPlainPacketCount( void ) const
{GUCEF_TRACE;

    return m_droppedPlainPackets;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetDowngradedPacketCount( void ) const
{GUCEF_TRACE;

    return m_downgradedPackets;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerLink::GetProtectionDowngradeCount( void ) const
{GUCEF_TRACE;

    return m_protectionDowngrades;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerLink::SetSessionBinding( CDRNSession* session, UInt32 peerId )
{GUCEF_TRACE;

    m_session = session;
    m_sessionPeerId = peerId;
}

/*-------------------------------------------------------------------------*/

CDRNSession*
CDRNPeerLink::GetSession( void ) const
{GUCEF_TRACE;

    return m_session;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPeerLink::GetSessionPeerId( void ) const
{GUCEF_TRACE;

    return m_sessionPeerId;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNPeerLink::GetSharedPtr( void ) const
{GUCEF_TRACE;

    return CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNPeerLink::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNPeerLink";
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
