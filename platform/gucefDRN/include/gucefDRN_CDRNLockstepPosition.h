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

#ifndef GUCEF_DRN_CDRNLOCKSTEPPOSITION_H
#define GUCEF_DRN_CDRNLOCKSTEPPOSITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPHISTORY_H
#include "gucefDRN_CDRNLockstepHistory.h"
#define GUCEF_DRN_CDRNLOCKSTEPHISTORY_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPHISTORY_H ? */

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
 *  How far a member is in a lockstep run: its contribution to a change of host. The one that is furthest in the latest
 *  term says which turn is the last. It has its newest turns with it, as many as fit, for a new host that lacks them.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepPosition
{
    public:

    CDRNLockstepPosition( void );

    /** Takes the position of a history, with turns of together at most maxTurnBytes */
    void Set( const CDRNLockstepHistory& history, UInt32 maxTurnBytes );

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    /** Whether it is further, or in a later term */
    bool IsBeyond( UInt32 term, UInt32 nextTurn ) const;

    /** Whose position it is */
    UInt32 GetPeerId( void ) const { return m_peerId; }
    void SetPeerId( UInt32 value ) { m_peerId = value; }

    /** False for a member that has no part in a started run, or does not know all of its turns: there is nothing else then */
    bool IsInRun( void ) const { return m_inRun; }

    UInt32 GetTerm( void ) const { return m_term; }

    UInt32 GetNextTurn( void ) const { return m_nextTurn; }

    /** CORE::CSha256::DigestSize bytes */
    const UInt8* GetDigest( void ) const { return m_digest; }

    UInt32 GetTurnCount( void ) const { return (UInt32) m_turns.size(); }

    /** The turns with it are the last ones before GetNextTurn(), in order */
    const CORE::CDynamicBuffer& GetTurn( UInt32 index ) const { return m_turns[ index ]; }

    private:

    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;

    enum { PositionVersion = 1 };

    UInt32 m_peerId;
    bool m_inRun;
    UInt32 m_term;
    UInt32 m_nextTurn;
    UInt8 m_digest[ CORE::CSha256::DigestSize ];
    TBufferVector m_turns;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPPOSITION_H ? */
