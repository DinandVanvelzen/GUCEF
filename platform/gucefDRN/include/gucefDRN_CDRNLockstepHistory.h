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

#ifndef GUCEF_DRN_CDRNLOCKSTEPHISTORY_H
#define GUCEF_DRN_CDRNLOCKSTEPHISTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#include "gucefDRN_CDRNLockstepRunInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPRUNINFO_H ? */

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
 *  What a member of a lockstep run knows of the sealed turns it has, for a change of host: how far it is, a digest over
 *  all turns up to there, the roster and the input delay after them, and the last turns themselves. Two members in a run
 *  are never further apart than the input delay, so with these turns a new host can bring every other one up to date.
 *
 *  No networking and no locking: CDRNLockstep uses it under the lock of the node.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepHistory
{
    public:

    typedef CDRNLockstepRunInfo::TMemberInfoVector TMemberInfoVector;

    CDRNLockstepHistory( void );

    /** Knows nothing any more */
    void Clear( void );

    /**
     *  Starts with a run of which all turns before nextTurn are known.
     *  @param runInfo      the roster is the one after these turns
     *  @param ownMemberId  the member this is the history of
     *  @param term         the term of the session in which the host of the run became that
     *  @param digest       over these turns, DigestSize bytes
     *  @param inputDelay   the input delay after these turns
     */
    void Begin( const CDRNLockstepRunInfo& runInfo, UInt32 ownMemberId, UInt32 hostMemberId, UInt32 term, UInt32 nextTurn, const UInt8* digest, UInt32 inputDelay );

    /** Adds the turn after the last one, as CDRNLockstepTurn::Write() wrote it. False, with nothing changed, when it is another turn or cannot be */
    bool Add( const UInt8* turn, UInt32 size );

    /**
     *  A host of a later term goes on from nextTurn. When the turns here are others than the ones it has, or more, this member
     *  has diverged. When they are less that shows once the missing ones were added.
     */
    void Follow( UInt32 term, UInt32 hostMemberId, UInt32 nextTurn, const UInt8* digest );

    /** Whether there is a run that this member knows all turns of */
    bool IsInRun( void ) const { return m_inRun && !m_diverged; }

    bool HasDiverged( void ) const { return m_diverged; }

    /** The term of the last start or change of host whose turns this member has all */
    UInt32 GetTerm( void ) const { return m_term; }

    UInt32 GetOwnMemberId( void ) const { return m_ownMemberId; }

    /** The host of the run, also when not all of its turns are here yet */
    UInt32 GetHostMemberId( void ) const { return m_hostMemberId; }

    /** The turn after the last one that is here */
    UInt32 GetNextTurn( void ) const { return m_nextTurn; }

    /** The first turn that GetTurn() still has */
    UInt32 GetFirstTurn( void ) const { return m_firstTurn; }

    /** Over all turns that are here, DigestSize bytes */
    const UInt8* GetDigest( void ) const { return &m_digests[ (size_t) ( m_nextTurn % m_digestCount ) * CORE::CSha256::DigestSize ]; }

    /** Over all turns before the given one, NULL when that is not known any more */
    const UInt8* GetDigestBefore( UInt32 turn ) const;

    /** A turn as it was added, NULL when it is not here */
    const CORE::CDynamicBuffer* GetTurn( UInt32 turn ) const;

    /** The roster after all turns that are here */
    const TMemberInfoVector& GetMembers( void ) const { return m_members; }

    /** The largest input delay the run can have: members are at most this many turns apart */
    UInt32 GetMaxInputDelay( void ) const { return (UInt32) m_turns.size() - 2; }

    /** The input delay after all turns that are here */
    UInt32 GetInputDelay( void ) const { return m_inputDelay; }

    private:

    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;
    typedef GUCEF::vector< UInt8 > TByteVector;

    void CheckFollowed( void );

    bool m_inRun;
    bool m_diverged;
    UInt32 m_ownMemberId;
    UInt32 m_hostMemberId;
    UInt32 m_term;
    UInt32 m_firstTurn;
    UInt32 m_nextTurn;
    UInt32 m_inputDelay;
    UInt32 m_maxMembers;
    TMemberInfoVector m_members;
    TBufferVector m_turns;              /**< a ring by turn number */
    UInt32 m_digestCount;
    TByteVector m_digests;              /**< the digests over the turns before a turn, a ring by turn number with one place more than m_turns */
    bool m_follows;                     /**< the turns of a later term are not all here */
    UInt32 m_followedTerm;
    UInt32 m_followedTurn;
    UInt8 m_followedDigest[ CORE::CSha256::DigestSize ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPHISTORY_H ? */
