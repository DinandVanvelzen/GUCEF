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

#ifndef GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H
#define GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H
#include "gucefDRN_CDRNLockstepDesyncInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#include "gucefDRN_CDRNLockstepRunInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H
#include "gucefDRN_CDRNLockstepSequencerMember.h"
#define GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H
#include "gucefDRN_CDRNLockstepStallInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURN_H
#include "gucefDRN_CDRNLockstepTurn.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURN_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURN_H ? */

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
 *  The host's side of a lockstep run without any networking: takes the input of the members, seals the turns in the
 *  one order for all, counts votes, compares the state hashes and picks the input delay.
 *
 *  The methods that take something a member sent return false when the member broke the protocol, with the reason; what
 *  is late but honest (the input of an earlier epoch, a vote after the stall ended) is ignored and returns true.
 *  Not thread-safe, CDRNLockstep uses it from its Update().
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepSequencer
{
    public:

    typedef GUCEF::vector< UInt32 > TMemberIdVector;

    CDRNLockstepSequencer( void );

    ~CDRNLockstepSequencer();

    /** Starts over with a run that has not started and no members */
    void Reset( const CDRNLockstepSettings& settings );

    /** Adds a member before the start, in the lowest free place. NULL when the run is full or started. */
    CDRNLockstepSequencerMember* AddMember( const CORE::CString& name, const CORE::CString& userId, UInt32 peerId );

    /** Takes a member out before the start */
    bool RemoveMember( UInt32 memberId );

    /** NULL when there is no such member */
    CDRNLockstepSequencerMember* FindMember( UInt32 memberId );
    const CDRNLockstepSequencerMember* FindMember( UInt32 memberId ) const;

    CDRNLockstepSequencerMember* FindMemberByPeer( UInt32 peerId );
    const CDRNLockstepSequencerMember* FindMemberByPeer( UInt32 peerId ) const;

    /** The member the token belongs to; the comparison takes the same time whatever differs */
    CDRNLockstepSequencerMember* FindMemberByToken( const UInt8* token, UInt32 size );

    CDRNLockstepSequencerMember* FindMemberByUserId( const CORE::CString& userId );

    void GetMemberIds( TMemberIdVector& ids ) const;

    UInt32 GetMemberCount( void ) const;

    /** Starts the run: every member is active from turn 0 on */
    void Start( UInt32 inputDelayTurns );

    bool HasStarted( void ) const;

    /**
     *  Goes on with a run that another member hosted, in place of Reset() and Start().
     *  @param members          the roster after all sealed turns
     *  @param hostMemberId     the member this sequencer belongs to
     *  @param nextTurn         the first turn this host seals: it needs the input of everyone from there on
     *  @param isDesyncKnown    a difference between the states was told already
     */
    void Resume( const CDRNLockstepSettings& settings, const CDRNLockstepRunInfo::TMemberInfoVector& members, UInt32 hostMemberId, UInt32 nextTurn, UInt32 inputDelayTurns, bool isDesyncKnown );

    /** The first round of hashes compared after Resume(): old enough for the hashes no host may have compared */
    static UInt32 GetResumeRound( const CDRNLockstepSettings& settings, UInt32 nextTurn );

    /** After Resume(), before anything else of the member: the first round it has a hash of */
    bool OnResumed( UInt32 memberId, UInt32 epoch, UInt32 firstRound, CORE::CString& whyNot );

    /** The member this sequencer belongs to */
    UInt32 GetHostMemberId( void ) const;

    /** The roster as it is now */
    void GetRoster( CDRNLockstepRunInfo::TMemberInfoVector& members ) const;

    /** The next turn to seal */
    UInt32 GetNextTurn( void ) const;

    /** The input delay that counts after the last sealed turn */
    UInt32 GetInputDelay( void ) const;

    /** The input of a member for a turn: commands as CDRNLockstepProtocol::AreCommandsValid() takes them */
    bool OnInput( UInt32 memberId, UInt32 epoch, UInt32 turn, const UInt8* commands, UInt32 size, CORE::CString& whyNot );

    /** The state hash of a member after a turn */
    bool OnHash( UInt32 memberId, UInt32 epoch, UInt32 turn, UInt64 hash, CORE::CString& whyNot );

    /** A member that joined again loaded the state it was given */
    bool OnLoaded( UInt32 memberId, UInt32 epoch, UInt32 nextTurn, UInt64 hash, CORE::CString& whyNot );

    /** A member that joined again after it was dropped tells how far it is; it is added again once it is close */
    bool OnProgress( UInt32 memberId, UInt32 epoch, UInt32 nextTurn, CORE::CString& whyNot );

    /** A vote of a member to go on without another one, or to take that back */
    bool OnVote( UInt32 memberId, UInt32 aboutMemberId, bool goOn, CORE::CString& whyNot );

    /** Whether every active member's input of the next turn is there */
    bool CanSeal( void ) const;

    /** Seals the next turn into an empty turn object */
    void Seal( CDRNLockstepTurn& turn );

    /** The active members whose input of the next turn is missing */
    void GetWaitedFor( TMemberIdVector& memberIds ) const;

    /** Goes on without a member from the next turn on. The host itself cannot be dropped. */
    bool DropMember( UInt32 memberId, TDRNLockstepDropReason reason );

    /** A member comes back under another peer id. After it the member gets a state from nextTurn, with this hash. */
    bool BeginRejoin( UInt32 memberId, UInt32 peerId, UInt64 nowUs );

    void SetRejoinState( UInt32 memberId, UInt32 nextTurn, UInt64 hash );

    /** Takes the members out for whom more than half of the active members not waited for voted, true when there were any.
     *  Those in exempt stay: the session decides about them
     */
    bool ApplyVotes( TMemberIdVector& dropped, const TMemberIdVector& exempt = TMemberIdVector() );

    /** The first difference between state hashes, given once */
    bool TakeDesync( CDRNLockstepDesyncInfo& desync );

    /**
     *  The host executed a turn: adapts the input delay.
     *  @param spareTurns   the sealed turns that lay ready beyond that one
     *  @param waitedUs     how long the host had to wait for the turn, 0 when it did not or when the wait was a stall that was told
     */
    void OnTurnExecuted( UInt32 turn, UInt32 spareTurns, UInt64 waitedUs, UInt64 nowUs );

    private:

    typedef GUCEF::vector< CDRNLockstepSequencerMember* > TMemberVector;
    typedef GUCEF::vector< CDRNLockstepRosterChange > TRosterChangeVector;

    CDRNLockstepSequencer( const CDRNLockstepSequencer& src );
    CDRNLockstepSequencer& operator=( const CDRNLockstepSequencer& src );

    CDRNLockstepSequencerMember* CreateMember( UInt32 memberId );
    void AddChange( const CDRNLockstepRosterChange& change );
    static bool IsNeeded( const CDRNLockstepSequencerMember& member, UInt32 turn );
    bool IsHashTurn( UInt32 turn, UInt32& round ) const;
    UInt32 FirstRoundFrom( UInt32 turn ) const;
    void CompareHashes( void );
    void SetNewDelay( UInt32 inputDelayTurns );

    CDRNLockstepSettings m_settings;
    TMemberVector m_members;            /**< by member id - 1, NULL for a free place */
    UInt32 m_hostMemberId;
    bool m_started;
    UInt32 m_nextTurn;
    UInt32 m_inputDelay;
    UInt32 m_newInputDelay;             /**< goes with the next sealed turn, 0 for none */
    TRosterChangeVector m_changes;      /**< go with the next sealed turn: returns first, then drops, each by member id */
    UInt32 m_inputRingSize;
    UInt32 m_hashRingSize;
    UInt32 m_nextRound;                 /**< the next round of hashes to compare */
    bool m_desyncFound;
    bool m_desyncTaken;
    CDRNLockstepDesyncInfo m_desync;
    CDRNLockstepDesyncInfo m_compared;

    // adapting the input delay
    UInt64 m_windowStart;
    UInt32 m_windowMinSpare;
    bool m_windowWaited;
    UInt32 m_calmWindows;
    UInt32 m_settledAtTurn;             /**< the last change shows its effect from this turn on */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H ? */
