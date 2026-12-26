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

#ifndef GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H
#define GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#include "gucefDRN_CDRNLockstepMemberInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H ? */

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

class CDRNDataStream;

/** What the CDRNLockstepSequencer keeps of a member: its input not sealed yet and its hashes not compared yet */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepSequencerMember
{
    public:

    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;
    typedef GUCEF::vector< UInt64 > THashVector;

    CDRNLockstepSequencerMember( void );

    const CDRNLockstepMemberInfo& GetInfo( void ) const { return m_info; }
    CDRNLockstepMemberInfo& GetInfo( void ) { return m_info; }
    void SetInfo( const CDRNLockstepMemberInfo& value ) { m_info = value; }

    /** What the DRN authentication said, empty when it established nobody */
    const CORE::CString& GetUserId( void ) const { return m_info.GetUserId(); }
    void SetUserId( const CORE::CString& value ) { m_info.SetUserId( value ); }

    /** CDRNLockstepProtocol::TokenSize bytes, see HasToken() */
    const UInt8* GetToken( void ) const { return m_token; }
    void SetToken( const UInt8* token );

    /** A new host has the hash of the token only, until the member shows the token */
    bool HasToken( void ) const { return m_hasToken; }

    /** What it sends its input over, for CDRNLockstep; NULL for the host itself and without a link */
    CDRNDataStream* GetInputStream( void ) const { return m_inputStream; }
    void SetInputStream( CDRNDataStream* value ) { m_inputStream = value; }

    bool IsConnected( void ) const { return m_connected; }
    void SetIsConnected( bool value ) { m_connected = value; }

    /** Joined again, and still loading the state or catching up */
    bool IsJoining( void ) const { return m_joining; }
    void SetIsJoining( bool value ) { m_joining = value; }

    /** Broke the protocol: cannot come back in this run */
    bool IsShut( void ) const { return m_shut; }
    void SetIsShut( bool value ) { m_shut = value; }

    bool HasJoinedAgain( void ) const { return m_hasJoinedAgain; }
    void SetHasJoinedAgain( bool value ) { m_hasJoinedAgain = value; }

    /** Joined again, and the state is not on its way yet */
    bool NeedsState( void ) const { return m_needsState; }
    void SetNeedsState( bool value ) { m_needsState = value; }

    /** Microseconds, when it was given a state */
    UInt64 GetLastJoinTime( void ) const { return m_lastJoinTime; }
    void SetLastJoinTime( UInt64 value ) { m_lastJoinTime = value; }

    /** The turn its state is from */
    UInt32 GetJoinTurn( void ) const { return m_joinTurn; }
    void SetJoinTurn( UInt32 value ) { m_joinTurn = value; }

    /** The hash of that state on the host */
    UInt64 GetJoinHash( void ) const { return m_joinHash; }
    void SetJoinHash( UInt64 value ) { m_joinHash = value; }

    /** Joining: the next turn it executes */
    UInt32 GetProgress( void ) const { return m_progress; }
    void SetProgress( UInt32 value ) { m_progress = value; }

    UInt32 GetNextInputTurn( void ) const { return m_nextInputTurn; }
    void SetNextInputTurn( UInt32 value ) { m_nextInputTurn = value; }

    /** The commands per turn, encoded, a ring by turn number */
    const TBufferVector& GetInputs( void ) const { return m_inputs; }
    TBufferVector& GetInputs( void ) { return m_inputs; }

    UInt32 GetNextHashRound( void ) const { return m_nextHashRound; }
    void SetNextHashRound( UInt32 value ) { m_nextHashRound = value; }

    /** Rounds before this one are compared without the member */
    UInt32 GetFirstHashRound( void ) const { return m_firstHashRound; }
    void SetFirstHashRound( UInt32 value ) { m_firstHashRound = value; }

    /** A ring by round */
    const THashVector& GetHashes( void ) const { return m_hashes; }
    THashVector& GetHashes( void ) { return m_hashes; }

    /** After a change of host: it told the new one that it goes on */
    bool HasResumed( void ) const { return m_hasResumed; }
    void SetHasResumed( bool value ) { m_hasResumed = value; }

    /** Who wants to go on without the member: a bit per member id */
    UInt32 GetVotesAgainst( void ) const { return m_votesAgainst; }
    void SetVotesAgainst( UInt32 value ) { m_votesAgainst = value; }

    /** Since the last sealed turn */
    UInt32 GetVotesCast( void ) const { return m_votesCast; }
    void SetVotesCast( UInt32 value ) { m_votesCast = value; }

    /** One vote more; returns how many there are with it */
    UInt32 CountVote( void ) { return ++m_votesCast; }

    private:

    CDRNLockstepMemberInfo m_info;
    UInt8 m_token[ CDRNLockstepProtocol::TokenSize ];
    bool m_hasToken;
    CDRNDataStream* m_inputStream;
    bool m_connected;
    bool m_joining;
    bool m_shut;
    bool m_hasJoinedAgain;
    bool m_needsState;
    UInt64 m_lastJoinTime;
    UInt32 m_joinTurn;
    UInt64 m_joinHash;
    UInt32 m_progress;
    UInt32 m_nextInputTurn;
    TBufferVector m_inputs;
    UInt32 m_nextHashRound;
    UInt32 m_firstHashRound;
    THashVector m_hashes;
    bool m_hasResumed;
    UInt32 m_votesAgainst;
    UInt32 m_votesCast;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPSEQUENCERMEMBER_H ? */
