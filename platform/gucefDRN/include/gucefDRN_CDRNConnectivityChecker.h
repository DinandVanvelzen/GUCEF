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

#ifndef GUCEF_DRN_CDRNCONNECTIVITYCHECKER_H
#define GUCEF_DRN_CDRNCONNECTIVITYCHECKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

#ifndef GUCEF_COMCORE_CIPV6ADDRESS_H
#include "gucefCOMCORE_CIPv6Address.h"
#define GUCEF_COMCORE_CIPV6ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV6ADDRESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

/** How a member came to know an address of itself */
enum TDRNCandidateType
{
    DRN_CANDIDATE_LOCAL         = 0,    /**< of its own network interface, IPv4 or IPv6 */
    DRN_CANDIDATE_MAPPED        = 1,    /**< a port opened in the router */
    DRN_CANDIDATE_REFLEXIVE     = 2,    /**< as others on the internet see it */
    DRN_CANDIDATE_DISCOVERED    = 3     /**< a probe came from it, nobody named it */
};

/*-------------------------------------------------------------------------*/

/**
 *  Finds out over which addresses two members reach each other directly while their link runs over a relay. Both sides
 *  probe every pair of a local and a remote address; the probes of each side open the address translation of its own
 *  router for those of the other. One side, the controlling one, chooses the pair: a path that stays on the local
 *  network before one through address translation, then the one with the lowest delay. The relay is not checked: it is
 *  what the link has when nothing is found.
 *
 *  Messages and time in, messages and a result out: no socket, clock, timer or lock.
 *
 *  The time that is given to the functions must never go back. They have to be called at least
 *  every 5 probe intervals: less often costs probes, and with many addresses on both sides a path can be missed.
 *
 *  What others can do with it:
 *  - Somebody without the key can make no probe of his own. A probe counts only with the tag of a key made from the secret
 *    of the two members and the id of the search, so one of another search counts as little as a forged one.
 *  - An address is only chosen, and only counts as one that answers, after it returned the random value of a probe that was
 *    sent to it. The other member, who has the key, cannot aim the link at an address whose datagrams it does not see.
 *  - The other member can have probes sent to addresses it names: at most MaxProbesToSilentHost to a host that never
 *    answers, and on average one per probe interval over all of them. To an address it sends a probe from, or claims to,
 *    it can cause two datagrams of the size of that probe.
 *  - Somebody on the path can send probes on from another address. That address gets at most two datagrams for a probe
 *    that was not seen before and one for a copy, and is not chosen. With many copies from many addresses, which arrive
 *    before the original, he can delay or prevent a direct connection: the link stays on the relay. If he passes on the
 *    answers as well he becomes the path; with the addresses of the other member he can have the two sides end with
 *    different ones of the pairs that answer. The link has to be protected by itself.
 *
 *  What the caller has to do:
 *  - The socket must not allow broadcast: the broadcast address of a network cannot be told from that of a host.
 *  - From STATE_CONNECTED on nothing is sent here to keep the address translations open: the link has to use the pair, or
 *    keep it alive, from then on.
 *  - STATE_CONNECTED does not prove that the other side is connected, also when nothing was lost: the last word is always
 *    under way when the time ends. A pair over which nothing arrives has to be given up for the relay.
 *  - Both sides should start within about half a second. What one is later the other has less time for, and with many
 *    addresses and a long way a path can be missed.
 */
class GUCEF_DRN_EXPORT_CPP CDRNConnectivityChecker
{
    public:

    enum TState
    {
        STATE_IDLE          ,   /**< not started */
        STATE_CHECKING      ,
        STATE_CONNECTED     ,   /**< GetBestPair() gives the pair both sides use */
        STATE_FAILED            /**< the time is up without one, or there is no usable key. Final */
    };

    static const UInt32 DefaultProbeIntervalUs = 20000;
    static const UInt32 DefaultDurationUs = 5000000;

    /** The smallest key Reset() takes */
    static const UInt32 MinKeySize = 16;

    /** The size of every probe and every answer */
    static const UInt32 ProbeSize = 38;

    static const UInt32 MaxLocalCandidates = 8;
    static const UInt32 MaxNamedCandidates = 16;            /**< remote addresses the other member named */
    static const UInt32 MaxDiscoveredCandidates = 16;       /**< remote addresses its probes came from */
    static const UInt32 MaxPairs = MaxLocalCandidates * ( MaxNamedCandidates + MaxDiscoveredCandidates );

    /** The shortest time between two probes Start() takes */
    static const UInt32 MinProbeIntervalUs = 5000;

    /** What a host that never answered and never sent a probe gets at most, over all its ports */
    static const UInt32 MaxProbesToSilentHost = 128;

    CDRNConnectivityChecker( void );

    ~CDRNConnectivityChecker();

    /**
     *  Forgets everything. A new search needs it at both sides, in any order
     *  @param key secret of the two members, the same on both sides and used for nothing else
     *  @param controlling true at one of the two sides. When both say the same, their random ids decide
     *  @param searchId the same on both sides and different for every search with the same key, for example random and sent with
     *         the message that starts it. Probes of a search with another id have no effect. With the same id a recorded
     *         probe of an earlier search can block this one
     */
    void Reset( const UInt8* key, UInt32 keySize, bool controlling, UInt64 searchId );

    /**
     *  An address this member receives probes at: the local end of a socket. More can be added while checking.
     *  Only DRN_CANDIDATE_LOCAL is used: no datagram leaves from the other types, they are for the other member to know.
     *  A socket for both IP families is added once for each.
     */
    void AddLocalCandidate( const CDRNEndpoint& endpoint, TDRNCandidateType type );

    /**
     *  An address the other member named. What cannot be the address of one member is ignored (names, multicast,
     *  broadcast, no port), and one of this machine or of a single network segment is only used from a local one of that kind
     */
    void AddRemoteCandidate( const CDRNEndpoint& endpoint, TDRNCandidateType type );

    /** Begins the search, once after every Reset(). Probes that are late because of rare calls are sent together, up to 5 */
    void Start( UInt64 now, UInt32 probeIntervalUs, UInt32 durationUs );

    /**
     *  The next probe that has to be sent now; call until it returns false
     *  @param from the local address it has to leave from
     *  @param to the remote address
     */
    bool TakeProbe( UInt64 now, CDRNEndpoint& from, CDRNEndpoint& to, CORE::CDynamicBuffer& payload );

    /** The same without copying the addresses, which stay valid until the next call that is not const */
    bool TakeProbe( UInt64 now, const CDRNEndpoint*& from, const CDRNEndpoint*& to, CORE::CDynamicBuffer& payload );

    /**
     *  A probe arrived
     *  @param from the remote address it came from
     *  @param to the local address it arrived at, as given to AddLocalCandidate()
     *  @return false when it is not from the other member, or not new: it changed nothing
     */
    bool OnProbe( UInt64 now, const CDRNEndpoint& from, const CDRNEndpoint& to, const CORE::CDynamicBuffer& payload );

    TState GetState( void ) const;

    /**
     *  The pair that answered in both directions and that the controlling side chose.
     *  The controlling side has it once the other side confirmed it. Until then the other side can be told a better one.
     */
    bool GetBestPair( CDRNEndpoint& local, CDRNEndpoint& remote ) const;

    /** The round trip time over that pair in microseconds, 0 = there is no pair */
    UInt32 GetBestPairRtt( void ) const;

    /** When TakeProbe() has something to give, or the state changes by time; DRN_TIME_NEVER = never */
    UInt64 GetNextTime( void ) const;

    private:

    static const UInt32 MaxRemoteCandidates = MaxNamedCandidates + MaxDiscoveredCandidates;
    static const UInt32 MaxOpenProbes = 256;
    static const UInt32 MaxQueuedAnswers = 16;

    /** Which networks an address belongs to */
    enum TScope
    {
        SCOPE_NONE          ,   /**< not the address of one host */
        SCOPE_ANY           ,   /**< the unspecified address: a socket on all interfaces */
        SCOPE_LOOPBACK      ,
        SCOPE_SEGMENT       ,   /**< link-local */
        SCOPE_PRIVATE       ,
        SCOPE_GLOBAL        ,
        SCOPE_UNKNOWN           /**< of a channel type with addresses of its own */
    };

    class CCandidate
    {
        public:
        CDRNEndpoint endpoint;
        TDRNCandidateType type;
        bool used;
        bool isIp;                          /**< address, zone and port are valid */
        COMCORE::CIPv6Address address;      /**< IPv4 in its mapped form */
        CORE::CString zone;
        UInt16 port;
        TScope scope;
        bool answered;                      /**< an answer came from it */
        UInt32 order;                       /**< its place among those of its kind */
        UInt32 probed;                      /**< probes sent to it before it answered, apart from those that a probe from it caused */
        bool repeated;                      /**< discovered by a copy of a probe that came from elsewhere before */
        bool answerCopy;                    /**< to such a one goes a probe or an answer, by turns */
        UInt32 highestNumber;               /**< of the requests that came from it */
        UInt64 numberWindow;                /**< bit n: the highest number less n arrived */
        UInt64 discoverTime;
        UInt64 receiveTime;

        CCandidate( void );
    };

    class CPair
    {
        public:
        bool used;
        UInt32 local;
        UInt32 remote;
        UInt32 order;               /**< of the first probes, lower goes first */
        bool nearby;                /**< on the same network by its addresses, or without translation at the other side */
        bool answered;              /**< a probe of ours came back */
        UInt32 rttUs;               /**< the lowest measured: what the pair is chosen by */
        UInt32 lastRttUs;           /**< the last one measured: what the waiting for it goes by */
        UInt32 probeCount;
        UInt64 firstProbeTime;
        UInt64 nextTime;            /**< from then on it can get its next probe */
        UInt64 sortTime;            /**< of those that can the lowest goes first */
        bool triggered;             /**< probe it because one arrived */
        UInt32 unconfirmedCount;    /**< how often it was chosen without the other side confirming it */
        UInt32 chosenNumber;        /**< the last probe that said this pair is chosen, 0 = none */

        CPair( void );
    };

    /** A probe that was sent and can be answered */
    class COpenProbe
    {
        public:
        UInt32 number;              /**< 0 = not in use */
        UInt64 value;               /**< random, the answer returns it */
        UInt32 pair;
        UInt64 time;
        bool chosen;

        COpenProbe( void );
    };

    class CAnswer
    {
        public:
        UInt32 local;
        UInt32 remote;              /**< DRN_INVALID_INDEX = endpoint */
        CDRNEndpoint endpoint;
        UInt32 number;              /**< of the probe to answer */
        UInt64 value;
        bool accepted;              /**< the pair is chosen here as well */

        CAnswer( void );
    };

    CDRNConnectivityChecker( const CDRNConnectivityChecker& src );
    CDRNConnectivityChecker& operator=( const CDRNConnectivityChecker& src );

    static TScope GetScope( const COMCORE::CIPv6Address& address );
    static bool Parse( const CDRNEndpoint& endpoint, CCandidate& candidate );
    static bool IsSameAddress( const CCandidate& a, const CCandidate& b );
    static bool IsSameHost( const CCandidate& a, const CCandidate& b );
    static bool IsOnLocalNetwork( const CCandidate& remote );
    static UInt32 FindCandidate( CCandidate* candidates, UInt32 count, const CDRNEndpoint& endpoint );

    UInt32 FindPair( UInt32 local, UInt32 remote ) const;
    void AddPair( UInt64 now, UInt32 local, UInt32 remote );
    void RemovePair( UInt32 index );
    UInt32 AddDiscovered( UInt64 now, const CDRNEndpoint& endpoint, bool repeated );
    void PairRemote( UInt64 now, UInt32 remote );
    static bool IsNearby( const CCandidate& local, const CCandidate& remote );

    static bool IsNewNumber( UInt32 number, UInt32& highestNumber, UInt64& window );
    void Trigger( UInt64 now, UInt32 pair );
    void Choose( UInt64 now, UInt32 pair );
    void ResolveRoles( UInt64 senderId, bool fromControlling );
    bool OnAnswer( UInt64 now, UInt32 local, UInt32 remote, UInt64 senderId, UInt8 flags, UInt32 number, UInt64 value );
    bool OnRequest( UInt64 now, const CDRNEndpoint& from, UInt32 local, UInt32 remote, UInt64 senderId, UInt8 flags, UInt32 number, UInt64 value );
    bool QueueAnswer( UInt64 now, UInt32 local, UInt32 remote, const CDRNEndpoint& from, UInt32 number, UInt64 value, bool accepted );

    void Update( UInt64 now );
    UInt32 FindBestAnswered( UInt32 except ) const;
    UInt64 GetChoiceTime( void ) const;
    UInt64 GetReserve( void ) const;
    UInt64 GetLastChoiceTime( void ) const;
    UInt64 GetLastAnnouncementTime( void ) const;
    UInt64 GetConfirmTimeout( void ) const;
    UInt64 GetRemoteTime( UInt32 remote ) const;
    UInt32 FindNextPair( UInt64 now, UInt64& time ) const;

    void Sign( const UInt8* body, UInt8* tag );
    UInt64 GetProbeValue( UInt32 number );
    void WriteProbe( UInt8 kind, UInt8 flags, UInt32 number, UInt64 value, CORE::CDynamicBuffer& payload );

    CORE::CHmacSha256 m_mac;
    CORE::CHmacSha256 m_valueMac;       /**< with a random key only this side has */
    bool m_hasKey;
    bool m_controlling;
    TState m_state;
    UInt64 m_ownId;
    UInt64 m_peerId;                /**< 0 = nothing came from it yet */
    UInt32 m_highestNumber;         /**< of its requests, over all addresses */
    UInt64 m_numberWindow;
    CCandidate m_locals[ MaxLocalCandidates ];
    UInt32 m_localCount;
    CCandidate m_remotes[ MaxRemoteCandidates ];        /**< first those that were named, then the discovered ones */
    CPair m_pairs[ MaxPairs ];
    COpenProbe m_openProbes[ MaxOpenProbes ];
    CAnswer m_answers[ MaxQueuedAnswers ];
    UInt32 m_firstAnswer;
    UInt32 m_answerCount;
    UInt64 m_answerPaceTime;
    UInt32 m_bestPair;
    UInt32 m_bestNumber;            /**< controlling: the first probe that announced the choice, otherwise the last one */
    UInt64 m_choiceTime;
    UInt64 m_nextChoiceProbeTime;
    bool m_choiceClosed;            /**< too late for another choice */
    bool m_choiceReturned;          /**< a pair was given up, confirmed after that and chosen again. Once in a search */
    UInt64 m_firstAnswerTime;
    UInt32 m_nextNumber;
    UInt64 m_nextProbeTime;
    UInt64 m_startTime;
    UInt64 m_endTime;
    UInt32 m_probeIntervalUs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNCONNECTIVITYCHECKER_H ? */
