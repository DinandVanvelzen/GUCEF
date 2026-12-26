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

#ifndef GUCEF_DRN_CDRNLINKMOVE_H
#define GUCEF_DRN_CDRNLINKMOVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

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

/**
 *  Lets a link survive that the address of the connecting side changes. One object per link at each side; the accepting side
 *  uses the first half of the calls, the connecting side the second. Logic only: time and random bytes come as arguments.
 *  Times are microseconds; one that lies in the future counts as just now. They come from one monotonic clock and can be out
 *  of order by less than a second. More than that counts as a clock that was set back.
 *
 *      connecting side                                     accepting side
 *                                <- DRN_LINK_TOKEN         after the handshake and after every move, encrypted
 *      (its address changes)
 *      any packet ->                                       from an unknown address: HELLO_RETRY with a cookie
 *      (its packets are not acknowledged)
 *      PATH_MOVED ->                                       checks the cookie against the source address, finds the link by
 *                                                          the token id, checks the tag and the packet in it
 *                                <- DRN_LINK_PATH_CHALLENGE to the new address, encrypted, repeated while unanswered
 *      DRN_LINK_PATH_RESPONSE ->                           from the new address: the link moves
 *
 *      PATH_MOVED := u8 PacketId, u8 version, u32 window, 16 bytes cookie, 8 bytes token id, 16 bytes tag,
 *                    a protected packet of the link
 *
 *  The token itself never goes on the wire in the clear: PATH_MOVED carries an id and a tag, a MAC over cookie and id under
 *  a key derived from the token. The cookie is valid only for the address it was sent to, so a copy of a PATH_MOVED sent
 *  from another address fails either the cookie or the tag, before any state is kept.
 *
 *  Tokens are numbered in the order of issue. At most one is on its way: the next is issued when the peer acknowledged it,
 *  and no valid token is ever pushed out. A confirmed move ends its token and the older ones, except that the token of the
 *  move stays valid until the peer acknowledged a newer one: whatever is lost, the peer has a token that is valid. The
 *  connecting side uses one token per new address as long as it has unused ones, so that an observer cannot connect the
 *  addresses by it. Tokens have no limit of age. A link whose address changes before its first token arrived cannot move.
 *
 *  HELLO_RETRY is not authenticated, and packets of the peer can arrive at the old address after a change. So the
 *  connecting side answers one only when it looks as if its own packets do not arrive: at least MinOverduePackets packets
 *  in a row that ask for an acknowledgement, which the peer cannot have acknowledged together, are without one for longer
 *  than it can take, and the first and the last of them were sent at least the time of SetMinSilence() apart.
 *
 *  That indicates a change of address, it does not prove one. Somebody who can watch and inject packets and passes them on
 *  gets the link to his address when the packets get no answer for that long, with or without a real change. He can block
 *  the link then, but not read or alter it, and it comes back when he stops.
 *
 *  Until the answer to the challenge came, the link keeps its address, and at most MaxAmplification times the bytes that
 *  arrived from a new address go to it. Up to MaxCandidates new addresses can wait at once. Needs a protected link.
 *  The caller keeps an index of its links by address and one by token id (GetIssuedTokenId), so that a datagram of a
 *  stranger costs one lookup.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLinkMove
{
    public:

    static const UInt32 TokenSize = 8;
    static const UInt32 ChallengeSize = 8;

    /** The MAC of a PATH_MOVED behind the token id */
    static const UInt32 TagSize = 16;

    /** First byte of a datagram PATH_MOVED */
    static const UInt8 PacketId = 0xD9;

    /** How long the connecting side has to answer a challenge */
    static const UInt32 ChallengeTimeoutUs = 3000000;

    /** When a challenge goes again if no answer came, doubled every time up to MaxRepeatIntervalUs, see SetRepeatInterval() */
    static const UInt32 DefaultRepeatIntervalUs = 200000;
    static const UInt32 MinRepeatIntervalUs = 10000;
    static const UInt32 MaxRepeatIntervalUs = 400000;

    /** What may go to an address that is not confirmed, as a multiple of what came from it */
    static const UInt32 MaxAmplification = 3;

    /** New addresses that can wait for the answer to their challenge at the same time */
    static const UInt32 MaxCandidates = 4;

    /** Tokens that can be valid at the same time */
    static const UInt32 TokenSlots = 4;

    /** Packets in a row without acknowledgement that indicate that nothing arrives, at least */
    static const UInt32 MinOverduePackets = 3;

    /** See SetMinSilence() */
    static const UInt32 DefaultMinSilenceUs = 100000;
    static const UInt32 MaxMinSilenceUs = 2000000;

    /** PATH_MOVED that go out at once at most, and then in every round trip */
    static const UInt32 MaxAnswersPerRoundTrip = 64;

    CDRNLinkMove( void );

    ~CDRNLinkMove();

    /** As constructed, the times that were set included */
    void Reset( void );

    /** What goes on the wire for a token: its id */
    static void MakeTokenId( const UInt8* token, UInt8* tokenId );

    /** When something is due: TakeChallengeRepeat(), TakeProbeRequest() or WritePathMoved(). DRN_TIME_NEVER = nothing, the past = now */
    UInt64 GetNextTime( void ) const;

    // accepting side

    /** Whether SetIssuedToken() takes a token: none is on its way and there is room */
    bool IsTokenWanted( void ) const;

    /**
     *  A new token for the peer, to be called whenever IsTokenWanted(): after the handshake, an acknowledgement or a move
     *  @param token TokenSize random bytes
     *  @return false when none is wanted: nothing changes
     */
    bool SetIssuedToken( const UInt8* token );

    /**
     *  The token that is on its way. It goes to the peer until it is acknowledged: in DRN_LINK_TOKEN, and with every
     *  challenge and every repeat of one
     *  @return false when there is none
     */
    bool GetUnacknowledgedToken( UInt32& number, UInt8* token ) const;

    /** The peer has the token with this number */
    void OnTokenAcknowledged( UInt32 number );

    /** The ids of the valid tokens, slot from 0 to TokenSlots - 1, for the index of the caller; false when the slot is empty */
    bool GetIssuedTokenId( UInt32 slot, UInt8* tokenId ) const;

    /** Whether a token id (as PATH_MOVED has it) is that of a valid token; in constant time */
    bool IsIssuedToken( const UInt8* tokenId ) const;

    /** Whether the token id is valid and the tag authenticates cookie and id, as ReadPathMoved() gives them; in constant time */
    bool CheckPathMoved( const UInt8* cookie, const UInt8* tokenId, const UInt8* tag ) const;

    /** When a challenge goes again without answer the first time, about 2 to 3 round trips; kept within the limits above. 0 = the default */
    void SetRepeatInterval( UInt64 intervalUs );

    /**
     *  A PATH_MOVED that passed CheckPathMoved() and whose packet authenticates came from a new address
     *  @param tokenId as PATH_MOVED has it: refused when it is not valid. The peer has this token, so it counts as acknowledged
     *  @param challenge ChallengeSize random bytes, what goes to newAddress when this returns true
     *  @param receivedBytes the size of that datagram
     *  @return true: send the challenge to newAddress, after TakePendingAllowance(). false: nothing to send, because the
     *          address is the current one, the token is not valid, or this address waits already (its bytes are counted
     *          and TakeChallengeRepeat() repeats its challenge)
     */
    bool StartChallenge( UInt64 now, const CDRNEndpoint& currentAddress, const CDRNEndpoint& newAddress, const UInt8* tokenId, const UInt8* challenge, UInt32 receivedBytes );

    /** Whether a challenge waits for its answer, and the address of the latest one */
    bool IsChallenging( UInt64 now ) const;
    const CDRNEndpoint& GetPendingAddress( void ) const;

    /** Whether the address waits for the answer to its challenge */
    bool IsPending( UInt64 now, const CDRNEndpoint& address ) const;

    /** More arrived from a pending address; for an address that does not wait nothing happens */
    void OnPendingReceived( const CDRNEndpoint& address, UInt32 bytes );

    /** Whether so many bytes may go to a pending address; when they may, they count as sent */
    bool TakePendingAllowance( const CDRNEndpoint& address, UInt32 bytes );

    /**
     *  A challenge that is due to go again: the caller sends it. Also forgets the challenges whose time is over
     *  @param bytes the size of the datagram, which counts as sent to the address. One that its allowance refuses is not
     *         taken and stays due until more arrived from there
     *  @param challenge receives ChallengeSize bytes
     *  @return false when none is due
     */
    bool TakeChallengeRepeat( UInt64 now, UInt32 bytes, CDRNEndpoint& address, UInt8* challenge );

    /**
     *  The answer to a challenge arrived; in constant time over the challenges
     *  @return true: the link moves to newAddress, the other challenges are over. The path starts from the beginning
     */
    bool OnResponse( UInt64 now, const CDRNEndpoint& from, const UInt8* response, CDRNEndpoint& newAddress );

    // connecting side

    /**
     *  A token for a next move arrived
     *  @return whether to acknowledge its number, also when it was there already
     */
    bool SetReceivedToken( UInt32 number, const UInt8* token );

    /** Whether there is a token to move with */
    bool HasReceivedToken( void ) const;

    /**
     *  What the link knows of its path; the caller sets it again when it changes, also after a move
     *  @param peerWaitUs how long the peer takes at most before it acknowledges, the time between two of its passes included
     *  Acknowledgements that take longer than these times say make up for it, up to 4 times their sum. So a slower path
     *  than that needs new times. After a delay the longer time falls again with each acknowledgement, by a quarter of the
     *  difference: a change of address right after it waits longer. Each time is kept within 10 seconds, and the round trip
     *  is at least a millisecond
     */
    void SetPathTimes( UInt64 roundTripUs, UInt64 varianceUs, UInt64 peerWaitUs );

    /**
     *  How far apart the first and the last overdue packet were sent at least before a HELLO_RETRY is answered. Shorter
     *  losses and delays do not give the link to somebody who passes packets on; a move takes that much longer. A gap in
     *  which nothing was sent counts for a quarter of it at most. 0 = only the number of packets counts. No more than 2
     *  seconds: with the round trips of a move on top a longer one comes near the time after which a silent link is closed
     */
    void SetMinSilence( UInt64 silenceUs );

    /** A packet that wants an acknowledgement was sent, the ones behind PATH_MOVED included. Costs a few comparisons */
    void OnPacketSent( UInt64 now, UInt32 sequence );

    /** @param newestSequence the newest packet the peer acknowledged, from a packet that authenticated */
    void OnPacketAcknowledged( UInt64 now, UInt32 newestSequence );

    /**
     *  A HELLO_RETRY arrived on a link that is operational. It is remembered; call WritePathMoved() and TakeProbeRequest() next
     *  @return false when the datagram is no HELLO_RETRY: nothing changes
     */
    bool OnHelloRetry( UInt64 now, const UInt8* retry, UInt32 retrySize );

    /**
     *  Whether the link has to send a packet now that asks for an acknowledgement, because the answer to a HELLO_RETRY
     *  depends on it or a move goes on and nothing else is sent. It has to hold a message the peer acknowledges, and
     *  OnPacketSent() reports it. DRN_LINK_ECHO does not do: no acknowledgement is ever sent for it, so a quiet link would
     *  look as if its address had changed. When the link cannot send, the next request comes a while later.
     *  The caller first reads all datagrams that wait, as for WritePathMoved()
     */
    bool TakeProbeRequest( UInt64 now );

    /**
     *  Writes PATH_MOVED for a remembered HELLO_RETRY when the packets of this side do not seem to arrive. Call it until it
     *  returns false.
     *
     *  The caller first reads all datagrams that wait: after a pause of the program the acknowledgements among them would
     *  look overdue otherwise, and somebody who passes packets on would get the link.
     *
     *  No more than MaxAnswersPerRoundTrip go out. Cookies that came once and those that came again, as that of the peer
     *  does, take turns, and within a kind chance decides that nobody can foresee: forged ones slow the real one down by
     *  their number, but no choice of cookie or moment shuts it out.
     *
     *  A new address gets the oldest unused token. The same address keeps its token for 2.5 round trips and gets the next
     *  one then. When no unused one is left, the last one is used again
     *  @param writer gets PATH_MOVED up to the protected packet, which the link writes behind it. The caller checks the
     *         writer: a datagram that did not fit is not sent
     */
    bool WritePathMoved( UInt64 now, CDRNWireWriter& writer );

    // both

    /**
     *  Reads PATH_MOVED up to the protected packet. cookie points to window and cookie as COOKIE_ECHO has them,
     *  tokenId to TokenSize bytes, tag to TagSize bytes
     */
    static bool ReadPathMoved( CDRNWireReader& reader, const UInt8*& cookie, const UInt8*& tokenId, const UInt8*& tag );

    private:

    static const UInt32 KeySize = 32;
    static const UInt32 CookiePartSize = DRN_UDP_COOKIE_SIZE - 1;   /**< version, window and cookie */
    static const UInt32 ReceivedSlots = TokenSlots + 1;             /**< the valid ones and that of a move that is over */
    static const UInt32 RetryKinds = 2;                             /**< cookies that came once, and that came again */
    static const UInt32 RetriesPerKind = 4;
    static const UInt32 MaxSeenCookies = 64;
    static const UInt32 MaxSentMarks = 40;
    static const UInt32 MarksPerRoundTrip = 16;

    /** A token of either side */
    class CTokenSlot
    {
        public:
        UInt8 token[ TokenSize ];   /**< of the accepting side, until it is acknowledged */
        UInt8 id[ TokenSize ];
        UInt8 key[ KeySize ];
        UInt32 number;              /**< 0 = the slot is empty */
        bool acknowledged;          /**< accepting side */
        bool inUse;                 /**< a PATH_MOVED went out with it; accepting side: a move was confirmed with it */
        CTokenSlot( void );
        void Clear( void );
    };

    /** A new address that waits for the answer to its challenge */
    class CCandidate
    {
        public:
        CDRNEndpoint address;
        UInt8 challenge[ ChallengeSize ];
        UInt32 tokenNumber;         /**< the newest it came with */
        bool used;
        bool refused;               /**< a repeat did not fit in the allowance, nothing arrived since */
        UInt64 start;
        UInt64 end;
        UInt64 nextRepeat;
        UInt64 repeatInterval;
        UInt64 received;
        UInt64 sent;
        CCandidate( void );
        void Clear( void );
    };

    /** A HELLO_RETRY that was not dropped yet */
    class CRetry
    {
        public:
        UInt8 cookie[ CookiePartSize ];
        UInt64 time;
        bool used;
        bool open;                  /**< not answered */
        CRetry( void );
    };

    /** A packet sent after the newest one that was acknowledged */
    class CSentMark
    {
        public:
        UInt64 time;
        UInt32 sequence;
        CSentMark( void );
    };

    CDRNLinkMove( const CDRNLinkMove& src );
    CDRNLinkMove& operator=( const CDRNLinkMove& src );

    static UInt64 GetElapsed( UInt64 now, UInt64 since );
    static UInt64 Mix( UInt64 value );
    UInt32 GetRandomBelow( UInt32 limit );
    void OnTime( UInt64 now );
    static void FillToken( CTokenSlot& slot, UInt32 number, const UInt8* token );
    static void MakeTag( const UInt8* key, const UInt8* cookie, const UInt8* tokenId, UInt8* tag );
    UInt32 FindIssued( const UInt8* tokenId ) const;
    void EndTokens( UInt32 number );
    UInt32 FindCandidate( UInt64 now, const CDRNEndpoint& address ) const;
    const CSentMark& GetMark( UInt32 index ) const;
    UInt64 GetMarkSpacing( void ) const;
    UInt64 GetGapLimit( void ) const;
    UInt32 FindEvidence( void ) const;      /**< the mark that completes it, MaxSentMarks = none */
    UInt64 GetOverdueTime( void ) const;
    bool IsPathDead( UInt64 now ) const;
    bool HasRetries( bool openOnly ) const;
    UInt32 CountOpen( UInt32 kind ) const;
    CTokenSlot* SelectToken( UInt64 now, const UInt8* cookie );

    CTokenSlot m_issued[ TokenSlots ];
    UInt32 m_lastIssued;
    CCandidate m_candidates[ MaxCandidates ];
    UInt64 m_repeatIntervalUs;
    CDRNEndpoint m_noAddress;

    CTokenSlot m_received[ ReceivedSlots ];
    UInt32 m_newestUsed;                    /**< number of the newest token a PATH_MOVED went out with */
    UInt8 m_moveCookie[ CookiePartSize ];   /**< the token in use went out with */
    UInt64 m_moveTime;                      /**< when it did for the first time */
    CRetry m_retries[ RetryKinds ][ RetriesPerKind ];
    UInt32 m_arrived[ RetryKinds ];         /**< what the open ones of a kind were chosen from */
    UInt32 m_nextKind;                      /**< whose turn it is to be answered */
    UInt64 m_secret;                        /**< from the keys of the tokens: where a cookie is kept in m_seenCookies */
    UInt64 m_random;                        /**< from the keys of the tokens */
    UInt32 m_seenCookies[ MaxSeenCookies ]; /**< a part of the hash of each cookie that came, the newest per place */
    UInt64 m_now;                           /**< the latest time a call came with */
    CSentMark m_marks[ MaxSentMarks ];      /**< a ring, oldest first */
    UInt32 m_firstMark;
    UInt32 m_markCount;
    UInt64 m_lastSent;
    UInt64 m_roundTripUs;
    UInt64 m_varianceUs;
    UInt64 m_peerWaitUs;
    UInt64 m_acknowledgeUs;                 /**< how long acknowledgements took lately, the longest, falling with each */
    UInt64 m_minSilenceUs;
    bool m_probeAsked;
    UInt64 m_probeTime;                     /**< when a probe was asked for last */
    UInt64 m_answersUntil;                  /**< PATH_MOVED went out for the time until then, a part of a round trip each */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLINKMOVE_H ? */
