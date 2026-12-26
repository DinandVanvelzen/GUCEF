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

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#include "gucefDRN_CDRNConnectivityChecker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** probe := u8 kind, u8 flags, u32 number, u64 id of the sender, u64 random value, 16 bytes tag. An answer returns number and value */
static const UInt8 ProbeRequest = 1;
static const UInt8 ProbeAnswer = 2;
static const UInt8 ProbeFlagControlling = 0x01;     /**< the sender chooses */
static const UInt8 ProbeFlagChosen = 0x02;          /**< request: this pair is chosen, answer: it is chosen here as well */
static const UInt32 ProbeTagSize = 16;
static const UInt32 ProbeBodySize = CDRNConnectivityChecker::ProbeSize - ProbeTagSize;
static const char ProbeKeyInfo[] = "DRN path probe";
static const UInt32 MaxAddressSize = 128;

// In probe intervals
static const UInt32 FirstRepeat = 5;                /**< of a pair */
static const UInt32 LongestRepeat = 10;             /**< from the second one on */
static const UInt32 LongestSettle = 10;             /**< after the first answer, for a better pair */
static const UInt32 ChoiceRepeat = 2;
static const UInt32 ConfirmWait = 25;               /**< besides three round trips */
static const UInt32 ConfirmReserve = 50;            /**< at the end of the time no other pair is chosen */
static const UInt32 StaleDiscovered = 25;           /**< from then on another address can take the place, at the earliest */
static const UInt32 MaxCatchUp = 4;                 /**< what rare calls missed */
static const UInt32 PlacesPerKind = CDRNConnectivityChecker::MaxLocalCandidates;
static const UInt32 LateAnswer = 5;

static const UInt32 TranslatedPenaltyUs = 10000;    /**< what a path on the local network may be slower */
static const UInt32 UnconfirmedPenaltyUs = 1000000; /**< each time: any other pair goes first */
static const UInt32 ProbesToSilentHostAtOnce = 72;  /**< the others are spread over the time. More than all pairs with 8 addresses of one host */
static const UInt32 AnswersPerInterval = 4;
static const UInt32 NumberWindowSize = 64;

/*-------------------------------------------------------------------------*/

static UInt64
Earlier( UInt64 a, UInt64 b )
{GUCEF_TRACE;

    return a < b ? a : b;
}

/*-------------------------------------------------------------------------*/

static UInt64
Later( UInt64 a, UInt64 b )
{GUCEF_TRACE;

    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::CCandidate::CCandidate( void )
    : endpoint()
    , type( DRN_CANDIDATE_LOCAL )
    , used( false )
    , isIp( false )
    , address()
    , zone()
    , port( 0 )
    , scope( SCOPE_NONE )
    , answered( false )
    , order( 0 )
    , probed( 0 )
    , repeated( false )
    , answerCopy( false )
    , highestNumber( 0 )
    , numberWindow( 0 )
    , discoverTime( 0 )
    , receiveTime( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::CPair::CPair( void )
    : used( false )
    , local( 0 )
    , remote( 0 )
    , order( 0 )
    , nearby( false )
    , answered( false )
    , rttUs( 0 )
    , lastRttUs( 0 )
    , probeCount( 0 )
    , firstProbeTime( 0 )
    , nextTime( 0 )
    , sortTime( 0 )
    , triggered( false )
    , unconfirmedCount( 0 )
    , chosenNumber( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::COpenProbe::COpenProbe( void )
    : number( 0 )
    , value( 0 )
    , pair( 0 )
    , time( 0 )
    , chosen( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::CAnswer::CAnswer( void )
    : local( 0 )
    , remote( DRN_INVALID_INDEX )
    , endpoint()
    , number( 0 )
    , value( 0 )
    , accepted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::CDRNConnectivityChecker( void )
    : m_mac()
    , m_valueMac()
    , m_hasKey( false )
    , m_controlling( false )
    , m_state( STATE_IDLE )
    , m_ownId( 0 )
    , m_peerId( 0 )
    , m_highestNumber( 0 )
    , m_numberWindow( 0 )
    , m_localCount( 0 )
    , m_firstAnswer( 0 )
    , m_answerCount( 0 )
    , m_answerPaceTime( 0 )
    , m_bestPair( DRN_INVALID_INDEX )
    , m_bestNumber( 0 )
    , m_choiceTime( 0 )
    , m_nextChoiceProbeTime( 0 )
    , m_choiceClosed( false )
    , m_choiceReturned( false )
    , m_firstAnswerTime( DRN_TIME_NEVER )
    , m_nextNumber( 1 )
    , m_nextProbeTime( 0 )
    , m_startTime( 0 )
    , m_endTime( 0 )
    , m_probeIntervalUs( DefaultProbeIntervalUs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::~CDRNConnectivityChecker()
{GUCEF_TRACE;

    m_mac.SetKey( GUCEF_NULL, 0 );
    m_valueMac.SetKey( GUCEF_NULL, 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::Reset( const UInt8* key, UInt32 keySize, bool controlling, UInt64 searchId )
{GUCEF_TRACE;

    UInt8 probeKey[ CORE::CHmacSha256::MacSize ];
    UInt8 valueKey[ CORE::CHmacSha256::MacSize ];
    UInt8 salt[ sizeof( searchId ) ];
    memset( probeKey, 0, sizeof( probeKey ) );
    memset( valueKey, 0, sizeof( valueKey ) );
    for ( UInt32 i=0; i<sizeof( salt ); ++i )
        salt[ i ] = (UInt8) ( searchId >> ( 56 - 8 * i ) );
    m_ownId = 0;
    m_hasKey = GUCEF_NULL != key && keySize >= MinKeySize &&
               CDRNCrypto::Hkdf( salt, sizeof( salt ), key, keySize, ProbeKeyInfo, sizeof( ProbeKeyInfo ) - 1, probeKey, sizeof( probeKey ) ) &&
               CDRNCrypto::RandomBytes( valueKey, sizeof( valueKey ) ) && CDRNCrypto::RandomBytes( &m_ownId, sizeof( m_ownId ) ) && 0 != m_ownId;
    m_mac.SetKey( probeKey, sizeof( probeKey ) );
    m_valueMac.SetKey( valueKey, sizeof( valueKey ) );
    memset( probeKey, 0, sizeof( probeKey ) );
    memset( valueKey, 0, sizeof( valueKey ) );

    m_controlling = controlling;
    m_state = STATE_IDLE;
    m_peerId = 0;
    m_highestNumber = 0;
    m_numberWindow = 0;
    m_localCount = 0;
    for ( UInt32 i=0; i<MaxRemoteCandidates; ++i )
        m_remotes[ i ].used = false;
    for ( UInt32 i=0; i<MaxPairs; ++i )
        m_pairs[ i ].used = false;
    for ( UInt32 i=0; i<MaxOpenProbes; ++i )
        m_openProbes[ i ].number = 0;
    m_firstAnswer = 0;
    m_answerCount = 0;
    m_answerPaceTime = 0;
    m_bestPair = DRN_INVALID_INDEX;
    m_bestNumber = 0;
    m_choiceClosed = false;
    m_choiceReturned = false;
    m_firstAnswerTime = DRN_TIME_NEVER;
    m_nextNumber = 1;
    m_nextProbeTime = 0;
    m_startTime = 0;
    m_endTime = 0;
}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::TScope
CDRNConnectivityChecker::GetScope( const COMCORE::CIPv6Address& address )
{GUCEF_TRACE;

    class CRange
    {
        public:
        UInt8 prefix[ 16 ];
        Int32 bits;
        TScope scope;
    };

    // a table, set up with aggregate initialisation; the first match counts
    static const CRange ranges[] =
    {
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,0,0,0,0 }         , 128, SCOPE_ANY },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,0,0,0,0 }         , 104, SCOPE_NONE },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,127,0,0,0 }       , 104, SCOPE_LOOPBACK },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,169,254,0,0 }     , 112, SCOPE_SEGMENT },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,10,0,0,0 }        , 104, SCOPE_PRIVATE },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,172,16,0,0 }      , 108, SCOPE_PRIVATE },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,192,168,0,0 }     , 112, SCOPE_PRIVATE },
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,224,0,0,0 }       , 99 , SCOPE_NONE },         // multicast, reserved and broadcast
        { { 0,0,0,0,0,0,0,0,0,0,0xFF,0xFF,0,0,0,0 }         , 96 , SCOPE_GLOBAL },
        { { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }               , 128, SCOPE_ANY },
        { { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 }               , 128, SCOPE_LOOPBACK },
        { { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }               , 96 , SCOPE_NONE },
        { { 0xFE,0x80,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }         , 10 , SCOPE_SEGMENT },
        { { 0xFC,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }            , 7  , SCOPE_PRIVATE },
        { { 0xFF,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }            , 8  , SCOPE_NONE }
    };

    for ( UInt32 i=0; i<sizeof( ranges ) / sizeof( ranges[ 0 ] ); ++i )
        if ( address.IsInSameSubnet( COMCORE::CIPv6Address( ranges[ i ].prefix ), ranges[ i ].bits ) )
            return ranges[ i ].scope;
    return SCOPE_GLOBAL;
}

/*-------------------------------------------------------------------------*/

/** Fills in the address. False when no datagram can be sent to it */
bool
CDRNConnectivityChecker::Parse( const CDRNEndpoint& endpoint, CCandidate& candidate )
{GUCEF_TRACE;

    const CORE::CString& text = endpoint.GetAddress();
    if ( !endpoint.IsValid() || text.ByteSize() > MaxAddressSize )
        return false;
    candidate.endpoint = CDRNEndpoint( endpoint.GetChannelType(), text );
    candidate.isIp = false;
    candidate.scope = SCOPE_UNKNOWN;
    candidate.zone.Clear();
    candidate.port = 0;

    // <IPv4>:<port> or [<IPv6>%<zone>]:<port>
    const char* host = text.C_String();
    bool isIPv6 = '[' == host[ 0 ];
    const char* hostEnd = GUCEF_NULL;
    const char* portText = GUCEF_NULL;
    if ( isIPv6 )
    {
        ++host;
        hostEnd = strchr( host, ']' );
        if ( GUCEF_NULL != hostEnd && ':' == hostEnd[ 1 ] )
            portText = hostEnd + 2;
    }
    else
    {
        hostEnd = strchr( host, ':' );
        if ( GUCEF_NULL != hostEnd )
            portText = hostEnd + 1;
    }
    UInt32 port = 0;
    if ( GUCEF_NULL != portText )
    {
        while ( *portText >= '0' && *portText <= '9' && port <= 0xFFFF )
            port = port * 10 + (UInt32) ( *portText++ - '0' );
        if ( '\0' == *portText && port > 0 && port <= 0xFFFF )
        {
            const char* zone = isIPv6 ? static_cast< const char* >( memchr( host, '%', hostEnd - host ) ) : GUCEF_NULL;
            CORE::CString number( host, (UInt32) ( ( GUCEF_NULL != zone ? zone : hostEnd ) - host ) );
            if ( candidate.address.FromIPv6String( isIPv6 ? number : "::ffff:" + number ) )
            {
                if ( GUCEF_NULL != zone )
                    candidate.zone.Set( zone, (UInt32) ( hostEnd - zone ) );
                candidate.port = (UInt16) port;
                candidate.scope = GetScope( candidate.address );
                candidate.isIp = true;
            }
        }
    }
    if ( candidate.isIp )
        return SCOPE_NONE != candidate.scope;
    return CDRNEndpoint::ChannelTypeUdp != endpoint.GetChannelType();       // others have addresses of their own
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::IsSameAddress( const CCandidate& a, const CCandidate& b )
{GUCEF_TRACE;

    if ( a.isIp != b.isIp || a.endpoint.GetChannelType() != b.endpoint.GetChannelType() )
        return false;
    if ( a.isIp )
        return a.port == b.port && a.address == b.address && a.zone == b.zone;
    return a.endpoint.GetAddress() == b.endpoint.GetAddress();
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::IsSameHost( const CCandidate& a, const CCandidate& b )
{GUCEF_TRACE;

    if ( a.isIp && b.isIp )
        return a.address == b.address;
    return IsSameAddress( a, b );
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::IsOnLocalNetwork( const CCandidate& remote )
{GUCEF_TRACE;

    return DRN_CANDIDATE_LOCAL == remote.type || SCOPE_PRIVATE == remote.scope || SCOPE_SEGMENT == remote.scope || SCOPE_LOOPBACK == remote.scope;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNConnectivityChecker::FindCandidate( CCandidate* candidates, UInt32 count, const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( candidates[ i ].used && candidates[ i ].endpoint.GetAddress() == endpoint.GetAddress() &&
             candidates[ i ].endpoint.GetChannelType() == endpoint.GetChannelType() )
            return i;

    // the same address can be written in several ways
    CCandidate other;
    if ( !Parse( endpoint, other ) || !other.isIp )
        return DRN_INVALID_INDEX;
    for ( UInt32 i=0; i<count; ++i )
        if ( candidates[ i ].used && IsSameAddress( candidates[ i ], other ) )
        {
            candidates[ i ].endpoint = other.endpoint;
            return i;
        }
    return DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNConnectivityChecker::FindPair( UInt32 local, UInt32 remote ) const
{GUCEF_TRACE;

    UInt32 index = local * MaxRemoteCandidates + remote;
    return m_pairs[ index ].used ? index : DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::RemovePair( UInt32 index )
{GUCEF_TRACE;

    m_pairs[ index ].used = false;
    for ( UInt32 i=0; i<MaxOpenProbes; ++i )
        if ( m_openProbes[ i ].pair == index )
            m_openProbes[ i ].number = 0;
}

/*-------------------------------------------------------------------------*/

/** Whether an answer can be expected without address translation */
bool
CDRNConnectivityChecker::IsNearby( const CCandidate& local, const CCandidate& remote )
{GUCEF_TRACE;

    if ( DRN_CANDIDATE_LOCAL != remote.type )
        return false;
    if ( SCOPE_PRIVATE != remote.scope || SCOPE_ANY == local.scope )
        return true;
    return local.address.IsInSameSubnet( remote.address, remote.address.IsIPv4Mapped() ? 120 : 64 );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::AddPair( UInt64 now, UInt32 local, UInt32 remote )
{GUCEF_TRACE;

    const CCandidate& from = m_locals[ local ];
    const CCandidate& to = m_remotes[ remote ];
    if ( from.endpoint.GetChannelType() != to.endpoint.GetChannelType() || from.isIp != to.isIp || IsSameAddress( from, to ) )
        return;
    if ( from.isIp )
    {
        if ( from.address.IsIPv4Mapped() != to.address.IsIPv4Mapped() )
            return;
        if ( ( SCOPE_LOOPBACK == from.scope ) != ( SCOPE_LOOPBACK == to.scope ) )
            return;
        if ( SCOPE_ANY != from.scope && ( SCOPE_SEGMENT == from.scope ) != ( SCOPE_SEGMENT == to.scope ) )
            return;
    }

    CPair pair;
    pair.used = true;
    pair.local = local;
    pair.remote = remote;
    pair.nearby = IsNearby( from, to );
    pair.nextTime = now;
    pair.sortTime = now;

    // Both sides come to the same pair at about the same time, since the sum of the two places is the same for both
    UInt32 place = from.order + to.order;
    if ( DRN_CANDIDATE_DISCOVERED == to.type )
        place += 6 * PlacesPerKind;
    else
    if ( DRN_CANDIDATE_LOCAL == to.type && !pair.nearby )
        place += 4 * PlacesPerKind;
    else
    if ( !pair.nearby )
        place += PlacesPerKind;

    UInt32 rank = 3;
    switch ( to.type )
    {
        case DRN_CANDIDATE_LOCAL: rank = 0; break;
        case DRN_CANDIDATE_DISCOVERED: rank = 1; break;
        case DRN_CANDIDATE_MAPPED: rank = 2; break;
        default: break;
    }
    pair.order = ( place << 16 ) | ( rank << 12 ) | ( to.isIp && !to.address.IsIPv4Mapped() ? 0 : 1 << 11 ) | ( remote << 4 ) | local;
    m_pairs[ local * MaxRemoteCandidates + remote ] = pair;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::PairRemote( UInt64 now, UInt32 remote )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_localCount; ++i )
        AddPair( now, i, remote );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::AddLocalCandidate( const CDRNEndpoint& endpoint, TDRNCandidateType type )
{GUCEF_TRACE;

    if ( DRN_CANDIDATE_LOCAL != type || m_localCount >= MaxLocalCandidates || DRN_INVALID_INDEX != FindCandidate( m_locals, m_localCount, endpoint ) )
        return;
    CCandidate candidate;
    if ( !Parse( endpoint, candidate ) )
        return;
    candidate.used = true;
    for ( UInt32 n=0; n<m_localCount; ++n )
        if ( m_locals[ n ].isIp == candidate.isIp && m_locals[ n ].address.IsIPv4Mapped() == candidate.address.IsIPv4Mapped() )
            ++candidate.order;
    m_locals[ m_localCount++ ] = candidate;
    for ( UInt32 i=0; i<MaxRemoteCandidates; ++i )
        if ( m_remotes[ i ].used )
            AddPair( m_nextProbeTime, m_localCount - 1, i );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::AddRemoteCandidate( const CDRNEndpoint& endpoint, TDRNCandidateType type )
{GUCEF_TRACE;

    CCandidate candidate;
    if ( !Parse( endpoint, candidate ) || SCOPE_ANY == candidate.scope || !candidate.zone.IsNULLOrEmpty() )
        return;         // a zone has a meaning only on the machine that named it
    if ( DRN_CANDIDATE_DISCOVERED == type )
        type = DRN_CANDIDATE_REFLEXIVE;
    UInt32 known = FindCandidate( m_remotes, MaxRemoteCandidates, endpoint );
    if ( DRN_INVALID_INDEX != known )
    {
        if ( DRN_CANDIDATE_DISCOVERED == m_remotes[ known ].type )
            m_remotes[ known ].type = type;
        return;
    }
    for ( UInt32 i=0; i<MaxNamedCandidates; ++i )
    {
        if ( m_remotes[ i ].used )
            continue;
        candidate.used = true;
        candidate.type = type;
        for ( UInt32 n=0; n<MaxNamedCandidates; ++n )
            if ( m_remotes[ n ].used && m_remotes[ n ].type == type && m_remotes[ n ].isIp == candidate.isIp &&
                 m_remotes[ n ].address.IsIPv4Mapped() == candidate.address.IsIPv4Mapped() )
                ++candidate.order;
        m_remotes[ i ] = candidate;
        PairRemote( m_nextProbeTime, i );
        return;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  An address the other member turned out to have. Takes the place of the one that was silent the longest when there are
 *  too many, but not while its answer can still be under way. What comes from copies only takes the place of its like
 */
UInt32
CDRNConnectivityChecker::AddDiscovered( UInt64 now, const CDRNEndpoint& endpoint, bool repeated )
{GUCEF_TRACE;

    CCandidate candidate;
    if ( !Parse( endpoint, candidate ) || SCOPE_ANY == candidate.scope )
        return DRN_INVALID_INDEX;
    // The longer nothing answers the longer the round trip can be
    UInt64 stale = Later( (UInt64) StaleDiscovered * m_probeIntervalUs, ( now - m_startTime ) / 3 );
    UInt32 index = DRN_INVALID_INDEX;
    for ( UInt32 i=MaxNamedCandidates; i<MaxRemoteCandidates; ++i )
    {
        const CCandidate& remote = m_remotes[ i ];
        if ( !remote.used )
        {
            index = i;
            break;
        }
        if ( ( DRN_INVALID_INDEX != m_bestPair && m_pairs[ m_bestPair ].remote == i ) ||
             DRN_CANDIDATE_DISCOVERED != remote.type ||
             ( !remote.repeated && ( repeated || now < ( remote.answered ? remote.receiveTime : remote.discoverTime ) + stale ) ) )
            continue;
        if ( DRN_INVALID_INDEX == index || ( remote.repeated && !m_remotes[ index ].repeated ) ||
             ( remote.repeated == m_remotes[ index ].repeated && remote.receiveTime < m_remotes[ index ].receiveTime ) )
            index = i;
    }
    if ( DRN_INVALID_INDEX == index )
        return index;
    if ( m_remotes[ index ].used )
    {
        for ( UInt32 i=0; i<MaxPairs; ++i )
            if ( m_pairs[ i ].used && m_pairs[ i ].remote == index )
                RemovePair( i );
        for ( UInt32 i=0; i<MaxQueuedAnswers; ++i )
        {
            CAnswer& answer = m_answers[ i ];
            if ( answer.remote == index )
            {
                answer.endpoint = m_remotes[ index ].endpoint;
                answer.remote = DRN_INVALID_INDEX;
            }
        }
    }
    candidate.used = true;
    candidate.type = DRN_CANDIDATE_DISCOVERED;
    candidate.repeated = repeated;
    candidate.discoverTime = now;
    candidate.receiveTime = now;
    m_remotes[ index ] = candidate;
    PairRemote( now, index );
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::Start( UInt64 now, UInt32 probeIntervalUs, UInt32 durationUs )
{GUCEF_TRACE;

    if ( STATE_IDLE != m_state )
        return;
    m_state = m_hasKey ? STATE_CHECKING : STATE_FAILED;
    m_probeIntervalUs = probeIntervalUs > MinProbeIntervalUs ? probeIntervalUs : MinProbeIntervalUs;
    m_startTime = now;
    m_nextProbeTime = now;
    m_endTime = now + durationUs;
    for ( UInt32 i=0; i<MaxPairs; ++i )
    {
        m_pairs[ i ].nextTime = now;
        m_pairs[ i ].sortTime = now;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::Sign( const UInt8* body, UInt8* tag )
{GUCEF_TRACE;

    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    m_mac.Reset();
    m_mac.Update( body, ProbeBodySize );
    m_mac.Final( mac );
    memcpy( tag, mac, ProbeTagSize );
}

/*-------------------------------------------------------------------------*/

/** The value of a probe of ours: nobody can know it who did not get that probe */
UInt64
CDRNConnectivityChecker::GetProbeValue( UInt32 number )
{GUCEF_TRACE;

    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    m_valueMac.Reset();
    m_valueMac.Update( &number, sizeof( number ) );
    m_valueMac.Final( mac );
    UInt64 value = 0;
    memcpy( &value, mac, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::WriteProbe( UInt8 kind, UInt8 flags, UInt32 number, UInt64 value, CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    payload.SetDataSize( 0 );
    CDRNWireWriter writer( payload );
    writer.WriteUInt8( kind );
    writer.WriteUInt8( (UInt8) ( flags | ( m_controlling ? ProbeFlagControlling : 0 ) ) );
    writer.WriteUInt32( number );
    writer.WriteUInt64( m_ownId );
    writer.WriteUInt64( value );
    UInt8 tag[ ProbeTagSize ];
    Sign( static_cast< const UInt8* >( payload.GetConstBufferPtr() ), tag );
    writer.WriteBytes( tag, ProbeTagSize );
}

/*-------------------------------------------------------------------------*/

/** Of the pairs that answered the one to use */
UInt32
CDRNConnectivityChecker::FindBestAnswered( UInt32 except ) const
{GUCEF_TRACE;

    UInt32 best = DRN_INVALID_INDEX;
    UInt64 bestCost = 0;
    for ( UInt32 i=0; i<MaxPairs; ++i )
    {
        const CPair& pair = m_pairs[ i ];
        if ( !pair.used || !pair.answered || i == except )
            continue;
        UInt64 cost = (UInt64) pair.rttUs + ( IsOnLocalNetwork( m_remotes[ pair.remote ] ) ? 0 : TranslatedPenaltyUs ) +
                      (UInt64) pair.unconfirmedCount * UnconfirmedPenaltyUs;
        if ( DRN_INVALID_INDEX == best || cost < bestCost || ( cost == bestCost && pair.order < m_pairs[ best ].order ) )
        {
            best = i;
            bestCost = cost;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** When the controlling side stops waiting for a better pair, DRN_TIME_NEVER = none answered */
UInt64
CDRNConnectivityChecker::GetChoiceTime( void ) const
{GUCEF_TRACE;

    UInt32 best = FindBestAnswered( DRN_INVALID_INDEX );
    if ( DRN_INVALID_INDEX == best )
        return DRN_TIME_NEVER;

    // A faster pair that was probed at the same time answers within the round trip time of this one
    UInt64 longest = m_firstAnswerTime + (UInt64) LongestSettle * m_probeIntervalUs;
    UInt64 time = m_firstAnswerTime + Later( (UInt64) m_probeIntervalUs, (UInt64) m_pairs[ best ].rttUs * 2 );
    if ( !IsOnLocalNetwork( m_remotes[ m_pairs[ best ].remote ] ) )
    {
        // the local network gets the time for a second probe
        for ( UInt32 i=0; i<MaxPairs; ++i )
        {
            const CPair& pair = m_pairs[ i ];
            if ( !pair.used || pair.answered || !pair.nearby )
                continue;
            UInt64 pairTime = 0 == pair.probeCount ? longest : pair.firstProbeTime + (UInt64) LongestSettle * m_probeIntervalUs;
            time = Later( time, pairTime );
        }
    }
    return Earlier( time, longest );
}

/*-------------------------------------------------------------------------*/

/** The part at the end of the time that is kept for telling the other side */
UInt64
CDRNConnectivityChecker::GetReserve( void ) const
{GUCEF_TRACE;

    UInt32 best = DRN_INVALID_INDEX != m_bestPair ? m_bestPair : FindBestAnswered( DRN_INVALID_INDEX );
    UInt64 rttUs = DRN_INVALID_INDEX != best ? m_pairs[ best ].lastRttUs : 0;
    return Earlier( Later( (UInt64) ConfirmReserve * m_probeIntervalUs, rttUs * 4 ), ( m_endTime - m_startTime ) / 3 );
}

/*-------------------------------------------------------------------------*/

/** From then on no other pair is chosen, so that the other side hears of the choice before the time is up */
UInt64
CDRNConnectivityChecker::GetLastChoiceTime( void ) const
{GUCEF_TRACE;

    return m_endTime - GetReserve();
}

/*-------------------------------------------------------------------------*/

/** From then on the choice is not announced again: the other side would take it over and its answer would come too late */
UInt64
CDRNConnectivityChecker::GetLastAnnouncementTime( void ) const
{GUCEF_TRACE;

    return m_endTime - Earlier( (UInt64) m_pairs[ m_bestPair ].lastRttUs * 2 + (UInt64) LateAnswer * m_probeIntervalUs, GetReserve() / 2 );
}

/*-------------------------------------------------------------------------*/

/** When a chosen pair the other side did not confirm is given up for another one */
UInt64
CDRNConnectivityChecker::GetConfirmTimeout( void ) const
{GUCEF_TRACE;

    return m_choiceTime + (UInt64) ConfirmWait * m_probeIntervalUs + (UInt64) m_pairs[ m_bestPair ].lastRttUs * 3;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::Choose( UInt64 now, UInt32 pair )
{GUCEF_TRACE;

    m_bestPair = pair;
    m_bestNumber = m_nextNumber;
    m_choiceTime = now;
    m_nextChoiceProbeTime = now;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectivityChecker::Update( UInt64 now )
{GUCEF_TRACE;

    if ( STATE_CHECKING != m_state )
        return;
    if ( now >= m_endTime )
    {
        m_state = STATE_FAILED;
        m_bestPair = DRN_INVALID_INDEX;
        m_answerCount = 0;
        return;
    }
    m_choiceClosed = now >= GetLastChoiceTime();
    if ( m_controlling && DRN_INVALID_INDEX != m_bestPair && now >= GetLastAnnouncementTime() )
        m_nextChoiceProbeTime = DRN_TIME_NEVER;
    if ( !m_controlling || m_choiceClosed )
        return;
    if ( DRN_INVALID_INDEX == m_bestPair )
    {
        if ( now >= GetChoiceTime() )
            Choose( now, FindBestAnswered( DRN_INVALID_INDEX ) );
    }
    else
    if ( now >= GetConfirmTimeout() )
    {
        // only when there is another one
        UInt32 other = FindBestAnswered( m_bestPair );
        if ( DRN_INVALID_INDEX != other )
        {
            ++m_pairs[ m_bestPair ].unconfirmedCount;
            Choose( now, other );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** From when on an address may get a probe without one having come from it. After MaxProbesToSilentHost that is the end of the search */
UInt64
CDRNConnectivityChecker::GetRemoteTime( UInt32 index ) const
{GUCEF_TRACE;

    const CCandidate& remote = m_remotes[ index ];
    if ( remote.answered )
        return 0;
    if ( DRN_CANDIDATE_DISCOVERED == remote.type )
        return DRN_TIME_NEVER;
    UInt32 probed = 0;
    for ( UInt32 i=0; i<MaxRemoteCandidates; ++i )
        if ( m_remotes[ i ].used && IsSameHost( m_remotes[ i ], remote ) )
            probed += m_remotes[ i ].probed;
    if ( probed < ProbesToSilentHostAtOnce )
        return 0;
    return m_startTime + ( m_endTime - m_startTime ) * ( probed - ProbesToSilentHostAtOnce + 1 ) / ( MaxProbesToSilentHost - ProbesToSilentHostAtOnce + 1 );
}

/*-------------------------------------------------------------------------*/

/** The pair to probe next and from when on, DRN_INVALID_INDEX = none */
UInt32
CDRNConnectivityChecker::FindNextPair( UInt64 now, UInt64& time ) const
{GUCEF_TRACE;

    time = DRN_TIME_NEVER;
    UInt64 remoteTimes[ MaxRemoteCandidates ];
    for ( UInt32 i=0; i<MaxRemoteCandidates; ++i )
        remoteTimes[ i ] = m_remotes[ i ].used ? GetRemoteTime( i ) : DRN_TIME_NEVER;
    bool chosen = m_controlling && DRN_INVALID_INDEX != m_bestPair;
    UInt64 confirmTimeout = chosen ? GetConfirmTimeout() : 0;

    UInt32 next = DRN_INVALID_INDEX;
    for ( UInt32 i=0; i<MaxPairs; ++i )
    {
        const CPair& pair = m_pairs[ i ];
        if ( !pair.used || ( chosen && i == m_bestPair ) )
            continue;
        const CCandidate& remote = m_remotes[ pair.remote ];
        UInt64 pairTime = 0;
        if ( !pair.triggered )
        {
            // what has a choice only looks further when the other side does not confirm it, and keeps open what works
            if ( STATE_CONNECTED == m_state || DRN_TIME_NEVER == remoteTimes[ pair.remote ] )
                continue;
            pairTime = Later( pair.nextTime, remoteTimes[ pair.remote ] );
            if ( chosen && !pair.answered )
                pairTime = Later( pairTime, confirmTimeout );
        }

        bool first = DRN_INVALID_INDEX == next;
        if ( !first )
        {
            const CPair& other = m_pairs[ next ];
            if ( pairTime > now || time > now )
                first = pairTime < time;
            else
            if ( ( pair.triggered && !remote.repeated ) != ( other.triggered && !m_remotes[ other.remote ].repeated ) )
                first = pair.triggered && !remote.repeated;
            else
            if ( pair.sortTime != other.sortTime )
                first = pair.sortTime < other.sortTime;
            else
                first = pair.order < other.order;
        }
        if ( first )
        {
            next = i;
            time = pairTime;
        }
    }
    return next;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::TakeProbe( UInt64 now, CDRNEndpoint& from, CDRNEndpoint& to, CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    const CDRNEndpoint* local = GUCEF_NULL;
    const CDRNEndpoint* remote = GUCEF_NULL;
    if ( !TakeProbe( now, local, remote, payload ) )
        return false;
    from = *local;
    to = *remote;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::TakeProbe( UInt64 now, const CDRNEndpoint*& from, const CDRNEndpoint*& to, CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    Update( now );
    if ( STATE_IDLE == m_state || STATE_FAILED == m_state )
        return false;

    if ( m_answerCount > 0 )
    {
        const CAnswer& answer = m_answers[ m_firstAnswer ];
        m_firstAnswer = ( m_firstAnswer + 1 ) % MaxQueuedAnswers;
        --m_answerCount;
        from = &m_locals[ answer.local ].endpoint;
        to = &answer.endpoint;
        if ( DRN_INVALID_INDEX != answer.remote )
            to = &m_remotes[ answer.remote ].endpoint;
        WriteProbe( ProbeAnswer, answer.accepted ? ProbeFlagChosen : 0, answer.number, answer.value, payload );
        return true;
    }

    if ( now < m_nextProbeTime )
        return false;
    UInt32 index = DRN_INVALID_INDEX;
    bool chosen = STATE_CHECKING == m_state && m_controlling && DRN_INVALID_INDEX != m_bestPair &&
                  now >= m_nextChoiceProbeTime;
    if ( chosen )
    {
        index = m_bestPair;
        m_nextChoiceProbeTime = now + (UInt64) ChoiceRepeat * m_probeIntervalUs;
    }
    else
    {
        UInt64 time = 0;
        index = FindNextPair( now, time );
        if ( DRN_INVALID_INDEX == index || time > now )
            return false;
    }

    CPair& pair = m_pairs[ index ];
    CCandidate& remote = m_remotes[ pair.remote ];
    UInt64 catchUp = (UInt64) MaxCatchUp * m_probeIntervalUs;
    m_nextProbeTime = Later( m_nextProbeTime, now > catchUp ? now - catchUp : 0 ) + m_probeIntervalUs;
    if ( 0 == pair.probeCount )
        pair.firstProbeTime = now;
    UInt32 repeat = 0 == pair.probeCount ? FirstRepeat : LongestRepeat;
    pair.nextTime = now + (UInt64) repeat * m_probeIntervalUs;
    pair.sortTime = pair.nextTime;
    ++pair.probeCount;
    if ( !remote.answered && !pair.triggered )
        ++remote.probed;
    pair.triggered = false;

    COpenProbe& open = m_openProbes[ m_nextNumber % MaxOpenProbes ];
    open.number = m_nextNumber;
    open.value = GetProbeValue( m_nextNumber );
    open.pair = index;
    open.time = now;
    open.chosen = chosen;
    from = &m_locals[ pair.local ].endpoint;
    to = &remote.endpoint;
    WriteProbe( ProbeRequest, chosen ? ProbeFlagChosen : 0, m_nextNumber++, open.value, payload );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Every number of a request counts once, and not when it is far behind */
bool
CDRNConnectivityChecker::IsNewNumber( UInt32 number, UInt32& highestNumber, UInt64& window )
{GUCEF_TRACE;

    if ( 0 == number )
        return false;
    if ( number > highestNumber )
    {
        UInt32 distance = number - highestNumber;
        window = distance < NumberWindowSize ? ( window << distance ) | 1 : 1;
        highestNumber = number;
        return true;
    }
    UInt32 distance = highestNumber - number;
    if ( distance >= NumberWindowSize || 0 != ( window & ( (UInt64) 1 << distance ) ) )
        return false;
    window |= (UInt64) 1 << distance;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::QueueAnswer( UInt64 now, UInt32 local, UInt32 remote, const CDRNEndpoint& from, UInt32 number, UInt64 value, bool accepted )
{GUCEF_TRACE;

    // more than the other member has reason to ask gets no answer
    UInt64 step = m_probeIntervalUs / AnswersPerInterval;
    if ( m_answerCount >= MaxQueuedAnswers || m_answerPaceTime > now + step * MaxQueuedAnswers )
        return false;
    m_answerPaceTime = Later( m_answerPaceTime, now ) + step;

    CAnswer& answer = m_answers[ ( m_firstAnswer + m_answerCount ) % MaxQueuedAnswers ];
    ++m_answerCount;
    answer.local = local;
    answer.remote = remote;
    if ( DRN_INVALID_INDEX == remote )
        answer.endpoint = from;
    answer.number = number;
    answer.value = value;
    answer.accepted = accepted;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A probe came over the pair: it is the next one, since earlier probes of ours can have met a translation that this one opened */
void
CDRNConnectivityChecker::Trigger( UInt64 now, UInt32 index )
{GUCEF_TRACE;

    CPair& pair = m_pairs[ index ];
    if ( pair.triggered )
        return;
    pair.triggered = true;
    pair.sortTime = now;
}

/*-------------------------------------------------------------------------*/

/** Exactly one side chooses. When both say the same the one with the higher id does */
void
CDRNConnectivityChecker::ResolveRoles( UInt64 senderId, bool fromControlling )
{GUCEF_TRACE;

    m_peerId = senderId;
    bool controlling = m_ownId > m_peerId;
    if ( fromControlling != m_controlling || controlling == m_controlling || STATE_CHECKING != m_state )
        return;
    m_controlling = controlling;
    m_bestPair = DRN_INVALID_INDEX;
    m_bestNumber = 0;
}

/*-------------------------------------------------------------------------*/

/** @return false when it is not the answer to a probe of ours from where that went */
bool
CDRNConnectivityChecker::OnAnswer( UInt64 now, UInt32 local, UInt32 remote, UInt64 senderId, UInt8 flags, UInt32 number, UInt64 value )
{GUCEF_TRACE;

    COpenProbe& open = m_openProbes[ number % MaxOpenProbes ];
    CPair& pair = m_pairs[ open.pair ];
    if ( 0 == number || open.number != number || open.value != value || pair.local != local || pair.remote != remote )
        return false;
    open.number = 0;
    ResolveRoles( senderId, 0 != ( flags & ProbeFlagControlling ) );

    UInt32 rttUs = (UInt32) Earlier( now > open.time ? now - open.time : 1, GUCEF_UINT32MAX );
    if ( !pair.answered || rttUs < pair.rttUs )
        pair.rttUs = rttUs;
    pair.lastRttUs = rttUs;
    pair.answered = true;
    pair.triggered = false;
    m_remotes[ remote ].answered = true;
    m_remotes[ remote ].repeated = false;
    m_remotes[ remote ].receiveTime = now;
    if ( DRN_TIME_NEVER == m_firstAnswerTime )
        m_firstAnswerTime = now;

    if ( m_controlling && open.chosen && 0 != ( flags & ProbeFlagChosen ) && STATE_CHECKING == m_state && DRN_INVALID_INDEX != m_bestPair )
    {
        if ( open.pair == m_bestPair && number >= m_bestNumber )
            m_state = STATE_CONNECTED;
        else
        if ( open.pair != m_bestPair && !m_choiceReturned )
        {
            // Confirmed too late, but it works in both directions: the other side is told again. Only once in a search, or two
            // pairs could take turns until its end with confirmations that are under way. Every other change of the choice
            // takes a confirm timeout, which follows the round trip measured last
            m_choiceReturned = true;
            Choose( now, open.pair );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** @return false when it was here before */
bool
CDRNConnectivityChecker::OnRequest( UInt64 now, const CDRNEndpoint& from, UInt32 local, UInt32 remote, UInt64 senderId, UInt8 flags, UInt32 number, UInt64 value )
{GUCEF_TRACE;

    // Somebody can send a copy from another address, and it can be here first. So every known address has a window of its own
    bool repeated = !IsNewNumber( number, m_highestNumber, m_numberWindow );
    if ( DRN_INVALID_INDEX == remote )
        remote = AddDiscovered( now, from, repeated );
    if ( DRN_INVALID_INDEX == remote )
    {
        if ( repeated )
            return false;
        ResolveRoles( senderId, 0 != ( flags & ProbeFlagControlling ) );
        QueueAnswer( now, local, remote, from, number, value, false );
        return true;
    }
    CCandidate& source = m_remotes[ remote ];
    if ( !IsNewNumber( number, source.highestNumber, source.numberWindow ) )
        return false;
    ResolveRoles( senderId, 0 != ( flags & ProbeFlagControlling ) );
    source.receiveTime = now;
    if ( !repeated )
        source.repeated = false;

    // To an address that only sent copies goes one datagram for each, a probe or an answer by turns: with probes alone two
    // members who both get copies first would wait for each other
    bool unproven = repeated && !source.answered && DRN_CANDIDATE_DISCOVERED == source.type;
    if ( unproven )
        source.answerCopy = !source.answerCopy;
    bool answer = !unproven || !source.answerCopy;
    bool accepted = false;
    UInt32 index = FindPair( local, remote );
    if ( DRN_INVALID_INDEX != index )
    {
        CPair& pair = m_pairs[ index ];
        if ( !m_controlling && 0 != ( flags & ProbeFlagControlling ) && 0 != ( flags & ProbeFlagChosen ) )
        {
            if ( number > pair.chosenNumber )
                pair.chosenNumber = number;
            // Taken over only when the other side hears of it with the answer
            if ( pair.answered && number > m_bestNumber )
            {
                m_bestPair = index;
                m_bestNumber = number;
                m_state = STATE_CONNECTED;
            }
            accepted = STATE_CONNECTED == m_state && index == m_bestPair;
        }
        if ( ( !unproven || !answer ) && !pair.answered && ( STATE_CHECKING == m_state || pair.chosenNumber > m_bestNumber ) )
            Trigger( now, index );
    }
    if ( answer )
        QueueAnswer( now, local, remote, from, number, value, accepted );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::OnProbe( UInt64 now, const CDRNEndpoint& from, const CDRNEndpoint& to, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    Update( now );
    if ( STATE_IDLE == m_state || STATE_FAILED == m_state || ProbeSize != payload.GetDataSize() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
    UInt8 tag[ ProbeTagSize ];
    Sign( data, tag );
    if ( !CDRNCrypto::ConstantTimeEquals( tag, data + ProbeBodySize, ProbeTagSize ) )
        return false;

    CDRNWireReader reader( data, ProbeBodySize );
    UInt8 kind = 0;
    UInt8 flags = 0;
    UInt32 number = 0;
    UInt64 senderId = 0;
    UInt64 value = 0;
    if ( !reader.ReadUInt8( kind ) || !reader.ReadUInt8( flags ) || !reader.ReadUInt32( number ) ||
         !reader.ReadUInt64( senderId ) || !reader.ReadUInt64( value ) )
        return false;
    if ( 0 == number || 0 == senderId || senderId == m_ownId ||       // our own one, sent back
         ( 0 != m_peerId && senderId != m_peerId ) )
        return false;
    UInt32 local = FindCandidate( m_locals, m_localCount, to );
    if ( DRN_INVALID_INDEX == local )
        return false;
    UInt32 remote = FindCandidate( m_remotes, MaxRemoteCandidates, from );
    if ( ProbeAnswer == kind )
        return OnAnswer( now, local, remote, senderId, flags, number, value );
    return ProbeRequest == kind && OnRequest( now, from, local, remote, senderId, flags, number, value );
}

/*-------------------------------------------------------------------------*/

CDRNConnectivityChecker::TState
CDRNConnectivityChecker::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectivityChecker::GetBestPair( CDRNEndpoint& local, CDRNEndpoint& remote ) const
{GUCEF_TRACE;

    if ( STATE_CONNECTED != m_state )
        return false;
    local = m_locals[ m_pairs[ m_bestPair ].local ].endpoint;
    remote = m_remotes[ m_pairs[ m_bestPair ].remote ].endpoint;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNConnectivityChecker::GetBestPairRtt( void ) const
{GUCEF_TRACE;

    return STATE_CONNECTED == m_state ? m_pairs[ m_bestPair ].rttUs : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNConnectivityChecker::GetNextTime( void ) const
{GUCEF_TRACE;

    if ( STATE_IDLE == m_state || STATE_FAILED == m_state )
        return DRN_TIME_NEVER;
    if ( m_answerCount > 0 )
        return 0;
    UInt64 time = DRN_TIME_NEVER;
    bool chosen = STATE_CHECKING == m_state && m_controlling && DRN_INVALID_INDEX != m_bestPair;
    if ( DRN_INVALID_INDEX != FindNextPair( m_nextProbeTime, time ) || chosen )
    {
        if ( chosen )
            time = Earlier( time, m_nextChoiceProbeTime );
        if ( DRN_TIME_NEVER != time )
            time = Later( time, m_nextProbeTime );
    }
    if ( STATE_CHECKING != m_state )
        return time;
    if ( m_controlling && !m_choiceClosed )
    {
        if ( !chosen )
            time = Earlier( time, GetChoiceTime() );
        else
        if ( DRN_INVALID_INDEX != FindBestAnswered( m_bestPair ) )
            time = Earlier( time, GetConfirmTimeout() );
    }
    return Earlier( time, m_endTime );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
