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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#include "gucefDRN_CDRNLinkMove.h"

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

const UInt32 CDRNLinkMove::TokenSize;
const UInt32 CDRNLinkMove::ChallengeSize;
const UInt32 CDRNLinkMove::TagSize;
const UInt8 CDRNLinkMove::PacketId;
const UInt32 CDRNLinkMove::ChallengeTimeoutUs;
const UInt32 CDRNLinkMove::DefaultRepeatIntervalUs;
const UInt32 CDRNLinkMove::MinRepeatIntervalUs;
const UInt32 CDRNLinkMove::MaxRepeatIntervalUs;
const UInt32 CDRNLinkMove::MaxAmplification;
const UInt32 CDRNLinkMove::MaxCandidates;
const UInt32 CDRNLinkMove::TokenSlots;
const UInt32 CDRNLinkMove::MinOverduePackets;
const UInt32 CDRNLinkMove::DefaultMinSilenceUs;
const UInt32 CDRNLinkMove::MaxMinSilenceUs;
const UInt32 CDRNLinkMove::MaxAnswersPerRoundTrip;
const UInt32 CDRNLinkMove::KeySize;
const UInt32 CDRNLinkMove::CookiePartSize;
const UInt32 CDRNLinkMove::ReceivedSlots;
const UInt32 CDRNLinkMove::RetryKinds;
const UInt32 CDRNLinkMove::RetriesPerKind;
const UInt32 CDRNLinkMove::MaxSeenCookies;
const UInt32 CDRNLinkMove::MaxSentMarks;
const UInt32 CDRNLinkMove::MarksPerRoundTrip;

/** Until SetPathTimes() is called */
static const UInt32 DefaultRoundTripUs = 100000;

/** What SetPathTimes() takes */
static const UInt64 MinRoundTripUs = 1000;
static const UInt64 MaxPathTimeUs = 10000000;

/** Marks, and so probes, in the shortest silence that counts, at most; and the gaps in it at least */
static const UInt32 MarksPerSilence = 8;
static const UInt32 GapsPerSilence = 4;

/**
 *  A time that is further back than this is a clock that was set back. Less than that is a time that was taken earlier, for
 *  instance when a datagram arrived: taken for a clock step it would end the evidence every time, and the link would never move
 */
static const UInt64 ClockStepUs = 1000000;

static const char TokenIdLabel[] = "DRN link move id";
static const char TokenKeyLabel[] = "DRN link move key";

/** The window and cookie part of a cookie, without the version */
static const UInt32 CookieSize = DRN_UDP_COOKIE_SIZE - 2;

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CTokenSlot::CTokenSlot( void )
    : number( 0 )
    , acknowledged( false )
    , inUse( false )
{GUCEF_TRACE;

    memset( token, 0, sizeof( token ) );
    memset( id, 0, sizeof( id ) );
    memset( key, 0, sizeof( key ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::CTokenSlot::Clear( void )
{GUCEF_TRACE;

    CORE::SecureWipe( token, sizeof( token ) );
    CORE::SecureWipe( id, sizeof( id ) );
    CORE::SecureWipe( key, sizeof( key ) );
    number = 0;
    acknowledged = false;
    inUse = false;
}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CCandidate::CCandidate( void )
    : address()
    , tokenNumber( 0 )
    , used( false )
    , refused( false )
    , start( 0 )
    , end( 0 )
    , nextRepeat( 0 )
    , repeatInterval( 0 )
    , received( 0 )
    , sent( 0 )
{GUCEF_TRACE;

    memset( challenge, 0, sizeof( challenge ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::CCandidate::Clear( void )
{GUCEF_TRACE;

    address.Clear();
    CORE::SecureWipe( challenge, sizeof( challenge ) );
    tokenNumber = 0;
    used = false;
    refused = false;
    start = 0;
    end = 0;
    nextRepeat = 0;
    repeatInterval = 0;
    received = 0;
    sent = 0;
}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CRetry::CRetry( void )
    : time( 0 )
    , used( false )
    , open( false )
{GUCEF_TRACE;

    memset( cookie, 0, sizeof( cookie ) );
}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CSentMark::CSentMark( void )
    : time( 0 )
    , sequence( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CDRNLinkMove( void )
    : m_noAddress()
{GUCEF_TRACE;

    Reset();
}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::~CDRNLinkMove()
{GUCEF_TRACE;

    Reset();
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::Reset( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TokenSlots; ++i )
        m_issued[ i ].Clear();
    m_lastIssued = 0;
    for ( UInt32 i=0; i<MaxCandidates; ++i )
        m_candidates[ i ].Clear();
    m_repeatIntervalUs = DefaultRepeatIntervalUs;

    for ( UInt32 i=0; i<ReceivedSlots; ++i )
        m_received[ i ].Clear();
    m_newestUsed = 0;
    memset( m_moveCookie, 0, sizeof( m_moveCookie ) );
    m_moveTime = 0;
    for ( UInt32 kind=0; kind<RetryKinds; ++kind )
    {
        for ( UInt32 i=0; i<RetriesPerKind; ++i )
            m_retries[ kind ][ i ] = CRetry();
        m_arrived[ kind ] = 0;
    }
    m_nextKind = 0;
    m_secret = 0;
    m_random = 0;
    m_now = 0;
    memset( m_seenCookies, 0, sizeof( m_seenCookies ) );
    m_firstMark = 0;
    m_markCount = 0;
    m_lastSent = 0;
    m_roundTripUs = DefaultRoundTripUs;
    m_varianceUs = DefaultRoundTripUs / 4;
    m_peerWaitUs = DefaultRoundTripUs / 4;
    m_acknowledgeUs = 0;
    m_minSilenceUs = DefaultMinSilenceUs;
    m_probeAsked = false;
    m_probeTime = 0;
    m_answersUntil = 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::GetElapsed( UInt64 now, UInt64 since )
{GUCEF_TRACE;

    return now > since ? now - since : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::OnTime( UInt64 now )
{GUCEF_TRACE;

    if ( now >= m_now || m_now - now < ClockStepUs )
    {
        m_now = now > m_now ? now : m_now;
        return;
    }

    // the clock was set back: what was due stays due after the same time, and the evidence starts anew
    UInt64 step = m_now - now;
    m_now = now;
    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        CCandidate& c = m_candidates[ i ];
        c.start = GetElapsed( c.start, step );
        c.end = GetElapsed( c.end, step );
        c.nextRepeat = GetElapsed( c.nextRepeat, step );
    }
    for ( UInt32 kind=0; kind<RetryKinds; ++kind )
        for ( UInt32 i=0; i<RetriesPerKind; ++i )
            m_retries[ kind ][ i ].time = GetElapsed( m_retries[ kind ][ i ].time, step );
    m_moveTime = GetElapsed( m_moveTime, step );
    m_lastSent = GetElapsed( m_lastSent, step );
    m_probeTime = GetElapsed( m_probeTime, step );
    m_answersUntil = GetElapsed( m_answersUntil, step );
    m_markCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::Mix( UInt64 value )
{GUCEF_TRACE;

    value = ( value ^ ( value >> 30 ) ) * 0xBF58476D1CE4E5B9ULL;
    value = ( value ^ ( value >> 27 ) ) * 0x94D049BB133111EBULL;
    return value ^ ( value >> 31 );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLinkMove::GetRandomBelow( UInt32 limit )
{GUCEF_TRACE;

    m_random += 0x9E3779B97F4A7C15ULL;
    return (UInt32) ( ( Mix( m_random ) >> 32 ) % limit );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::MakeTokenId( const UInt8* token, UInt8* tokenId )
{GUCEF_TRACE;

    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    CORE::CHmacSha256::Mac( token, TokenSize, TokenIdLabel, (UInt32) sizeof( TokenIdLabel ) - 1, mac );
    memcpy( tokenId, mac, TokenSize );
    CORE::SecureWipe( mac, sizeof( mac ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::FillToken( CTokenSlot& slot, UInt32 number, const UInt8* token )
{GUCEF_TRACE;

    slot.Clear();
    memcpy( slot.token, token, TokenSize );
    MakeTokenId( token, slot.id );
    CORE::CHmacSha256::Mac( token, TokenSize, TokenKeyLabel, (UInt32) sizeof( TokenKeyLabel ) - 1, slot.key );
    slot.number = number;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::MakeTag( const UInt8* key, const UInt8* cookie, const UInt8* tokenId, UInt8* tag )
{GUCEF_TRACE;

    UInt8 input[ 2 + CookieSize + TokenSize ];
    input[ 0 ] = PacketId;
    input[ 1 ] = DRN_UDP_COOKIE_VERSION;
    memcpy( input + 2, cookie, CookieSize );
    memcpy( input + 2 + CookieSize, tokenId, TokenSize );
    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    CORE::CHmacSha256::Mac( key, KeySize, input, (UInt32) sizeof( input ), mac );
    memcpy( tag, mac, TagSize );
    CORE::SecureWipe( mac, sizeof( mac ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::IsTokenWanted( void ) const
{GUCEF_TRACE;

    bool room = false;
    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        if ( 0 == m_issued[ i ].number )
            room = true;
        else
        if ( !m_issued[ i ].acknowledged )
            return false;
    }
    return room;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::SetIssuedToken( const UInt8* token )
{GUCEF_TRACE;

    if ( GUCEF_NULL == token || !IsTokenWanted() )
        return false;
    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        if ( 0 == m_issued[ i ].number )
        {
            FillToken( m_issued[ i ], ++m_lastIssued, token );
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::GetUnacknowledgedToken( UInt32& number, UInt8* token ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        if ( 0 != m_issued[ i ].number && !m_issued[ i ].acknowledged )
        {
            number = m_issued[ i ].number;
            memcpy( token, m_issued[ i ].token, TokenSize );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::OnTokenAcknowledged( UInt32 number )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        CTokenSlot& slot = m_issued[ i ];
        if ( 0 == number || number != slot.number || slot.acknowledged )
            continue;
        slot.acknowledged = true;
        CORE::SecureWipe( slot.token, sizeof( slot.token ) );

        // the token of the last move was kept for want of this one
        for ( UInt32 j=0; j<TokenSlots; ++j )
            if ( m_issued[ j ].inUse )
                m_issued[ j ].Clear();
        return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::GetIssuedTokenId( UInt32 slot, UInt8* tokenId ) const
{GUCEF_TRACE;

    if ( slot >= TokenSlots || 0 == m_issued[ slot ].number )
        return false;
    memcpy( tokenId, m_issued[ slot ].id, TokenSize );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLinkMove::FindIssued( const UInt8* tokenId ) const
{GUCEF_TRACE;

    // every slot is compared
    UInt32 found = TokenSlots;
    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        bool equal = CDRNCrypto::ConstantTimeEquals( m_issued[ i ].id, tokenId, TokenSize );
        if ( equal && 0 != m_issued[ i ].number )
            found = i;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::IsIssuedToken( const UInt8* tokenId ) const
{GUCEF_TRACE;

    return GUCEF_NULL != tokenId && TokenSlots != FindIssued( tokenId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::CheckPathMoved( const UInt8* cookie, const UInt8* tokenId, const UInt8* tag ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == cookie || GUCEF_NULL == tokenId || GUCEF_NULL == tag )
        return false;
    UInt32 slot = FindIssued( tokenId );
    if ( TokenSlots == slot )
        return false;
    UInt8 expected[ TagSize ];
    MakeTag( m_issued[ slot ].key, cookie, tokenId, expected );
    return CDRNCrypto::ConstantTimeEquals( expected, tag, TagSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::SetRepeatInterval( UInt64 intervalUs )
{GUCEF_TRACE;

    if ( 0 == intervalUs )
        intervalUs = DefaultRepeatIntervalUs;
    if ( intervalUs < MinRepeatIntervalUs )
        intervalUs = MinRepeatIntervalUs;
    if ( intervalUs > MaxRepeatIntervalUs )
        intervalUs = MaxRepeatIntervalUs;
    m_repeatIntervalUs = intervalUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::EndTokens( UInt32 number )
{GUCEF_TRACE;

    // the peer uses the older ones first: they are used or were never there. Its own stays when it would have none otherwise
    bool haveNewer = false;
    for ( UInt32 i=0; i<TokenSlots; ++i )
        haveNewer = haveNewer || ( m_issued[ i ].acknowledged && m_issued[ i ].number > number );
    for ( UInt32 i=0; i<TokenSlots; ++i )
    {
        CTokenSlot& slot = m_issued[ i ];
        if ( 0 == slot.number || slot.number > number )
            continue;
        if ( slot.number == number && !haveNewer )
            slot.inUse = true;
        else
            slot.Clear();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLinkMove::FindCandidate( UInt64 now, const CDRNEndpoint& address ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxCandidates; ++i )
        if ( m_candidates[ i ].used && now < m_candidates[ i ].end && m_candidates[ i ].address == address )
            return i;
    return MaxCandidates;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::StartChallenge( UInt64 now, const CDRNEndpoint& currentAddress, const CDRNEndpoint& newAddress, const UInt8* tokenId, const UInt8* challenge, UInt32 receivedBytes )
{GUCEF_TRACE;

    OnTime( now );
    if ( GUCEF_NULL == tokenId || GUCEF_NULL == challenge || currentAddress == newAddress )
        return false;
    UInt32 slot = FindIssued( tokenId );
    if ( TokenSlots == slot )
        return false;
    UInt32 number = m_issued[ slot ].number;
    OnTokenAcknowledged( number );

    UInt32 index = FindCandidate( now, newAddress );
    if ( MaxCandidates != index )
    {
        // the same address again: its challenge is out already and is repeated by time
        CCandidate& known = m_candidates[ index ];
        known.received += receivedBytes;
        known.refused = false;
        known.end = now + ChallengeTimeoutUs;
        if ( number > known.tokenNumber )
            known.tokenNumber = number;
        return false;
    }

    // a free place, or the place of the one that waits longest
    index = 0;
    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        if ( !m_candidates[ i ].used || now >= m_candidates[ i ].end )
        {
            index = i;
            break;
        }
        if ( m_candidates[ i ].start < m_candidates[ index ].start )
            index = i;
    }
    CCandidate& candidate = m_candidates[ index ];
    candidate.Clear();
    candidate.used = true;
    candidate.address = newAddress;
    memcpy( candidate.challenge, challenge, ChallengeSize );
    candidate.tokenNumber = number;
    candidate.start = now;
    candidate.end = now + ChallengeTimeoutUs;
    candidate.repeatInterval = m_repeatIntervalUs;
    candidate.nextRepeat = now + m_repeatIntervalUs;
    candidate.received = receivedBytes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::IsChallenging( UInt64 now ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxCandidates; ++i )
        if ( m_candidates[ i ].used && now < m_candidates[ i ].end )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

const CDRNEndpoint&
CDRNLinkMove::GetPendingAddress( void ) const
{GUCEF_TRACE;

    UInt32 latest = MaxCandidates;
    for ( UInt32 i=0; i<MaxCandidates; ++i )
        if ( m_candidates[ i ].used && ( MaxCandidates == latest || m_candidates[ i ].start >= m_candidates[ latest ].start ) )
            latest = i;
    return MaxCandidates != latest ? m_candidates[ latest ].address : m_noAddress;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::IsPending( UInt64 now, const CDRNEndpoint& address ) const
{GUCEF_TRACE;

    return MaxCandidates != FindCandidate( now, address );
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::OnPendingReceived( const CDRNEndpoint& address, UInt32 bytes )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        if ( m_candidates[ i ].used && m_candidates[ i ].address == address )
        {
            m_candidates[ i ].received += bytes;
            m_candidates[ i ].refused = false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::TakePendingAllowance( const CDRNEndpoint& address, UInt32 bytes )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        CCandidate& c = m_candidates[ i ];
        if ( !c.used || c.address != address )
            continue;
        if ( c.sent + bytes > c.received * MaxAmplification )
            return false;
        c.sent += bytes;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::TakeChallengeRepeat( UInt64 now, UInt32 bytes, CDRNEndpoint& address, UInt8* challenge )
{GUCEF_TRACE;

    OnTime( now );
    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        CCandidate& c = m_candidates[ i ];
        if ( c.used && now >= c.end )
            c.Clear();
        if ( !c.used || c.refused || now < c.nextRepeat )
            continue;
        if ( c.sent + bytes > c.received * MaxAmplification )
        {
            c.refused = true;
            continue;
        }
        c.sent += bytes;
        c.repeatInterval = c.repeatInterval * 2 < MaxRepeatIntervalUs ? c.repeatInterval * 2 : MaxRepeatIntervalUs;
        c.nextRepeat = now + c.repeatInterval;
        address = c.address;
        memcpy( challenge, c.challenge, ChallengeSize );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::OnResponse( UInt64 now, const CDRNEndpoint& from, const UInt8* response, CDRNEndpoint& newAddress )
{GUCEF_TRACE;

    OnTime( now );
    if ( GUCEF_NULL == response )
        return false;

    // every challenge is compared, whichever matches
    bool matches[ MaxCandidates ];
    for ( UInt32 i=0; i<MaxCandidates; ++i )
        matches[ i ] = CDRNCrypto::ConstantTimeEquals( m_candidates[ i ].challenge, response, ChallengeSize );
    UInt32 confirmed = FindCandidate( now, from );
    if ( MaxCandidates == confirmed || !matches[ confirmed ] )
        return false;

    newAddress = m_candidates[ confirmed ].address;
    EndTokens( m_candidates[ confirmed ].tokenNumber );
    for ( UInt32 i=0; i<MaxCandidates; ++i )
        m_candidates[ i ].Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::SetReceivedToken( UInt32 number, const UInt8* token )
{GUCEF_TRACE;

    if ( 0 == number || GUCEF_NULL == token )
        return false;
    if ( number <= m_newestUsed )
        return true;
    UInt32 place = ReceivedSlots;
    for ( UInt32 i=0; i<ReceivedSlots; ++i )
    {
        if ( number == m_received[ i ].number )
            return true;
        if ( 0 == m_received[ i ].number && ReceivedSlots == place )
            place = i;
    }
    if ( ReceivedSlots == place )
        return false;
    FillToken( m_received[ place ], number, token );
    CORE::SecureWipe( m_received[ place ].token, TokenSize );

    // both ends know the key and nobody else does: what is chosen with it cannot be foreseen by an observer
    UInt64 part[ 2 ];
    memcpy( part, m_received[ place ].key, sizeof( part ) );
    m_secret = Mix( m_secret ^ part[ 0 ] );
    m_random = Mix( m_random ^ part[ 1 ] );
    CORE::SecureWipe( part, sizeof( part ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::HasReceivedToken( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ReceivedSlots; ++i )
        if ( 0 != m_received[ i ].number )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::SetPathTimes( UInt64 roundTripUs, UInt64 varianceUs, UInt64 peerWaitUs )
{GUCEF_TRACE;

    // without a round trip probes would go without a pause
    m_roundTripUs = roundTripUs < MinRoundTripUs ? MinRoundTripUs : roundTripUs > MaxPathTimeUs ? MaxPathTimeUs : roundTripUs;
    m_varianceUs = varianceUs < MaxPathTimeUs ? varianceUs : MaxPathTimeUs;
    m_peerWaitUs = peerWaitUs < MaxPathTimeUs ? peerWaitUs : MaxPathTimeUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::SetMinSilence( UInt64 silenceUs )
{GUCEF_TRACE;

    m_minSilenceUs = silenceUs < MaxMinSilenceUs ? silenceUs : MaxMinSilenceUs;
}

/*-------------------------------------------------------------------------*/

const CDRNLinkMove::CSentMark&
CDRNLinkMove::GetMark( UInt32 index ) const
{GUCEF_TRACE;

    return m_marks[ ( m_firstMark + index ) % MaxSentMarks ];
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::GetMarkSpacing( void ) const
{GUCEF_TRACE;

    // the peer acknowledges packets that arrive within its wait together: they are one piece of evidence
    UInt64 spacing = m_roundTripUs / MarksPerRoundTrip;
    UInt64 together = m_peerWaitUs + m_varianceUs;
    UInt64 part = m_minSilenceUs / MarksPerSilence;
    spacing = spacing > together ? spacing : together;
    return spacing > part ? spacing : part;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::GetGapLimit( void ) const
{GUCEF_TRACE;

    UInt64 spacing = GetMarkSpacing();
    UInt64 part = m_minSilenceUs / GapsPerSilence;
    return spacing > part ? spacing : part;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLinkMove::FindEvidence( void ) const
{GUCEF_TRACE;

    // a gap in which nothing was sent says little
    UInt64 gap = GetGapLimit();
    UInt64 silence = 0;
    for ( UInt32 i=1; i<m_markCount; ++i )
    {
        UInt64 since = GetElapsed( GetMark( i ).time, GetMark( i - 1 ).time );
        silence += since < gap ? since : gap;
        if ( i + 1 >= MinOverduePackets && silence >= m_minSilenceUs )
            return i;
    }
    return MaxSentMarks;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::GetOverdueTime( void ) const
{GUCEF_TRACE;

    UInt64 expected = m_roundTripUs + m_varianceUs + m_peerWaitUs;
    UInt64 seen = m_acknowledgeUs + m_varianceUs;
    return expected > seen ? expected : seen;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::OnPacketSent( UInt64 now, UInt32 sequence )
{GUCEF_TRACE;

    OnTime( now );
    m_lastSent = now;
    if ( 0 != m_markCount && GetElapsed( now, GetMark( m_markCount - 1 ).time ) < GetMarkSpacing() )
        return;
    if ( MaxSentMarks == m_markCount )
    {
        // with marks from before the times were set they can lie too close together: the oldest goes
        if ( MaxSentMarks != FindEvidence() )
            return;
        m_firstMark = ( m_firstMark + 1 ) % MaxSentMarks;
        --m_markCount;
    }
    CSentMark& mark = m_marks[ ( m_firstMark + m_markCount ) % MaxSentMarks ];
    mark.time = now;
    mark.sequence = sequence;
    ++m_markCount;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkMove::OnPacketAcknowledged( UInt64 now, UInt32 newestSequence )
{GUCEF_TRACE;

    OnTime( now );
    bool full = MaxSentMarks == m_markCount;
    bool arrived = false;
    UInt64 sent = 0;
    while ( 0 != m_markCount && (Int32) ( newestSequence - m_marks[ m_firstMark ].sequence ) >= 0 )
    {
        sent = m_marks[ m_firstMark ].time;
        arrived = true;
        m_firstMark = ( m_firstMark + 1 ) % MaxSentMarks;
        --m_markCount;
    }
    if ( !arrived )
        return;

    // how long it really takes, whatever was measured, within reason. After a full ring was emptied it may
    // have been a packet without a mark
    if ( !full || 0 != m_markCount )
    {
        UInt64 took = GetElapsed( now, sent );
        UInt64 most = ( m_roundTripUs + m_varianceUs + m_peerWaitUs ) * 4;
        took = took < most ? took : most;
        m_acknowledgeUs = took > m_acknowledgeUs ? took : m_acknowledgeUs - ( m_acknowledgeUs - took ) / 4;
    }

    // a packet that left after a HELLO_RETRY came has arrived: this address is known
    for ( UInt32 kind=0; kind<RetryKinds; ++kind )
    {
        for ( UInt32 i=0; i<RetriesPerKind; ++i )
            if ( m_retries[ kind ][ i ].used && m_retries[ kind ][ i ].time < sent )
                m_retries[ kind ][ i ] = CRetry();
        m_arrived[ kind ] = CountOpen( kind );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::IsPathDead( UInt64 now ) const
{GUCEF_TRACE;

    UInt32 evidence = FindEvidence();
    return MaxSentMarks != evidence && GetElapsed( now, GetMark( evidence ).time ) >= GetOverdueTime();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::HasRetries( bool openOnly ) const
{GUCEF_TRACE;

    for ( UInt32 kind=0; kind<RetryKinds; ++kind )
        for ( UInt32 i=0; i<RetriesPerKind; ++i )
            if ( m_retries[ kind ][ i ].used && ( m_retries[ kind ][ i ].open || !openOnly ) )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLinkMove::CountOpen( UInt32 kind ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<RetriesPerKind; ++i )
        count += m_retries[ kind ][ i ].used && m_retries[ kind ][ i ].open ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::OnHelloRetry( UInt64 now, const UInt8* retry, UInt32 retrySize )
{GUCEF_TRACE;

    if ( GUCEF_NULL == retry || DRN_UDP_COOKIE_SIZE != retrySize || DRN_UDP_HELLO_RETRY != retry[ 0 ] || DRN_UDP_COOKIE_VERSION != retry[ 1 ] )
        return false;

    OnTime( now );

    // the peer sends the same cookie for every packet. Where that is kept depends on the secret: nobody can aim at it
    const UInt8* cookie = retry + 1;
    UInt64 parts[ 3 ] = { 0, 0, 0 };
    memcpy( parts, cookie, CookiePartSize );
    UInt64 hash = Mix( Mix( Mix( m_secret ^ parts[ 0 ] ) ^ parts[ 1 ] ) ^ parts[ 2 ] );
    UInt32 mark = (UInt32) ( hash >> 32 ) | 1;
    UInt32& seen = m_seenCookies[ (UInt32) hash % MaxSeenCookies ];
    UInt32 kind = mark == seen ? 1 : 0;
    seen = mark;

    CRetry* place = GUCEF_NULL;
    for ( UInt32 i=0; i<RetriesPerKind; ++i )
    {
        CRetry& once = m_retries[ 0 ][ i ];
        if ( once.used && 0 == memcmp( once.cookie, cookie, CookiePartSize ) )
        {
            once = CRetry();
            m_arrived[ 0 ] = CountOpen( 0 );
            kind = 1;
        }
    }
    for ( UInt32 i=0; i<RetriesPerKind; ++i )
    {
        CRetry& again = m_retries[ 1 ][ i ];
        if ( again.used && 0 == memcmp( again.cookie, cookie, CookiePartSize ) )
        {
            m_arrived[ 1 ] += again.open ? 0 : 1;
            again.time = now;
            again.open = true;
            return true;
        }
    }

    // each kind has places of its own: a free one, or that of the oldest answered one
    for ( UInt32 i=0; i<RetriesPerKind; ++i )
    {
        CRetry& r = m_retries[ kind ][ i ];
        if ( !r.open && ( GUCEF_NULL == place || ( place->used && ( !r.used || r.time < place->time ) ) ) )
            place = &r;
    }
    ++m_arrived[ kind ];
    if ( GUCEF_NULL == place )
    {
        // each that came since the last answer has the same chance to be kept, whenever it came
        UInt32 chosen = GetRandomBelow( m_arrived[ kind ] );
        if ( chosen >= RetriesPerKind )
            return true;
        place = &m_retries[ kind ][ chosen ];
    }
    memcpy( place->cookie, cookie, CookiePartSize );
    place->time = now;
    place->used = true;
    place->open = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::TakeProbeRequest( UInt64 now )
{GUCEF_TRACE;

    OnTime( now );
    if ( !HasRetries( false ) )
        return false;
    if ( MaxSentMarks == FindEvidence() )
    {
        if ( 0 != m_markCount && GetElapsed( now, GetMark( m_markCount - 1 ).time ) < GetMarkSpacing() )
            return false;
        if ( m_probeAsked && GetElapsed( now, m_probeTime ) < GetMarkSpacing() )
            return false;
    }
    else
    {
        if ( !IsPathDead( now ) || GetElapsed( now, m_lastSent ) < GetOverdueTime() )
            return false;
        if ( m_probeAsked && GetElapsed( now, m_probeTime ) < GetOverdueTime() )
            return false;
    }
    m_probeAsked = true;
    m_probeTime = now;
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNLinkMove::CTokenSlot*
CDRNLinkMove::SelectToken( UInt64 now, const UInt8* cookie )
{GUCEF_TRACE;

    CTokenSlot* inUse = GUCEF_NULL;
    CTokenSlot* next = GUCEF_NULL;
    for ( UInt32 i=0; i<ReceivedSlots; ++i )
    {
        CTokenSlot& slot = m_received[ i ];
        if ( 0 == slot.number )
            continue;
        if ( slot.inUse )
            inUse = &slot;
        else
        if ( GUCEF_NULL == next || slot.number < next->number )
            next = &slot;
    }
    bool sameAddress = 0 == memcmp( m_moveCookie, cookie, CookiePartSize );
    bool unanswered = GetElapsed( now, m_moveTime ) * 2 >= m_roundTripUs * 5;
    if ( GUCEF_NULL == next || ( GUCEF_NULL != inUse && sameAddress && !unanswered ) )
    {
        if ( GUCEF_NULL != inUse )
            memcpy( m_moveCookie, cookie, CookiePartSize );
        return inUse;
    }

    if ( GUCEF_NULL != inUse )
        inUse->Clear();
    next->inUse = true;
    m_newestUsed = next->number;
    m_moveTime = now;
    memcpy( m_moveCookie, cookie, CookiePartSize );
    return next;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::WritePathMoved( UInt64 now, CDRNWireWriter& writer )
{GUCEF_TRACE;

    OnTime( now );
    if ( !HasRetries( true ) || !IsPathDead( now ) )
        return false;

    // so many at once, then one per part of a round trip
    UInt64 interval = m_roundTripUs / MaxAnswersPerRoundTrip;
    UInt64 until = m_answersUntil > now ? m_answersUntil : now;
    until = until < now + interval * MaxAnswersPerRoundTrip ? until : now + interval * MaxAnswersPerRoundTrip;
    if ( until - now > interval * ( MaxAnswersPerRoundTrip - 1 ) )
    {
        m_answersUntil = until;
        return false;
    }

    // the kinds take turns, and chance decides within a kind
    UInt32 kind = 0 != CountOpen( m_nextKind ) ? m_nextKind : 1 - m_nextKind;
    UInt32 chosen = GetRandomBelow( CountOpen( kind ) );
    CRetry* retry = GUCEF_NULL;
    for ( UInt32 i=0; i<RetriesPerKind && GUCEF_NULL == retry; ++i )
        if ( m_retries[ kind ][ i ].open && 0 == chosen-- )
            retry = &m_retries[ kind ][ i ];
    if ( GUCEF_NULL == retry )
        return false;
    retry->open = false;
    m_arrived[ kind ] = CountOpen( kind );
    m_nextKind = 1 - kind;
    CTokenSlot* use = SelectToken( now, retry->cookie );
    if ( GUCEF_NULL == use )
        return false;
    m_answersUntil = until + interval;

    UInt8 tag[ TagSize ];
    MakeTag( use->key, retry->cookie + 1, use->id, tag );
    writer.WriteUInt8( PacketId );
    writer.WriteBytes( retry->cookie, CookiePartSize );
    writer.WriteBytes( use->id, TokenSize );
    writer.WriteBytes( tag, TagSize );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLinkMove::GetNextTime( void ) const
{GUCEF_TRACE;

    UInt64 next = DRN_TIME_NEVER;
    for ( UInt32 i=0; i<MaxCandidates; ++i )
    {
        const CCandidate& c = m_candidates[ i ];
        if ( !c.used )
            continue;
        UInt64 at = !c.refused && c.nextRepeat < c.end ? c.nextRepeat : c.end;
        next = at < next ? at : next;
    }

    if ( HasRetries( false ) )
    {
        UInt64 at = 0;
        UInt32 evidence = FindEvidence();
        if ( MaxSentMarks == evidence )
        {
            at = 0 != m_markCount ? GetMark( m_markCount - 1 ).time + GetMarkSpacing() : 0;
            if ( m_probeAsked && m_probeTime + GetMarkSpacing() > at )
                at = m_probeTime + GetMarkSpacing();
        }
        else
        {
            // the answer, or with nothing left to answer the next probe
            at = GetMark( evidence ).time + GetOverdueTime();
            if ( HasRetries( true ) )
            {
                UInt64 burst = m_roundTripUs / MaxAnswersPerRoundTrip * ( MaxAnswersPerRoundTrip - 1 );
                if ( m_answersUntil > at + burst )
                    at = m_answersUntil - burst;
            }
            else
            {
                UInt64 last = m_probeAsked && m_probeTime > m_lastSent ? m_probeTime : m_lastSent;
                at = last + GetOverdueTime() > at ? last + GetOverdueTime() : at;
            }
        }
        next = at < next ? at : next;
    }
    return next;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkMove::ReadPathMoved( CDRNWireReader& reader, const UInt8*& cookie, const UInt8*& tokenId, const UInt8*& tag )
{GUCEF_TRACE;

    UInt8 id = 0;
    UInt8 version = 0;
    if ( !reader.ReadUInt8( id ) || PacketId != id || !reader.ReadUInt8( version ) || DRN_UDP_COOKIE_VERSION != version )
        return false;
    cookie = reader.GetCurrentPtr();
    if ( !reader.SkipBytes( CookieSize ) )
        return false;
    tokenId = reader.GetCurrentPtr();
    if ( !reader.SkipBytes( TokenSize ) )
        return false;
    tag = reader.GetCurrentPtr();
    return reader.SkipBytes( TagSize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
