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

#ifndef GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H
#define GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPPOSITION_H
#include "gucefDRN_CDRNLockstepPosition.h"
#define GUCEF_DRN_CDRNLOCKSTEPPOSITION_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPPOSITION_H ? */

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
 *  A member of a lockstep run on its way to be the new host, without any networking: from how far each member is it finds
 *  the last turn that was sealed, and collects the turns it lacks itself. What it is given is checked against the digest
 *  of the member that has the most turns.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepTakeOver
{
    public:

    typedef GUCEF::vector< CDRNLockstepPosition > TPositionVector;
    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;

    CDRNLockstepTakeOver( void );

    void Clear( void );

    /**
     *  @param own          the history of this member
     *  @param positions    of the members whose word counts
     *  @param sessionTerm  the term this member is to lead: nobody can have turns of a later one
     *  @return false when this member cannot be the host: it has no part in a run that others are in, or went on apart
     */
    bool Begin( const CDRNLockstepHistory& own, const TPositionVector& positions, UInt32 sessionTerm );

    /** Whether all sealed turns are here, or nobody is in a run */
    bool IsReady( void ) const { return m_ready; }

    /** The peer that has the turns still missing here, 0 when none are missing or it failed */
    UInt32 GetHolder( void ) const;

    /** The first turn that is missing */
    UInt32 GetWantedTurn( void ) const { return m_history.GetNextTurn(); }

    /** Takes turns of the holder from GetWantedTurn() on. When they are not what it said it has, or none, this goes on without the holder */
    void OnTurns( UInt32 peerId, CDRNWireReader& reader );

    /** Goes on without the holder, with what the others have */
    void SkipHolder( void );

    /** The history of this member with the turns collected */
    const CDRNLockstepHistory& GetHistory( void ) const { return m_history; }

    /** The turns this member lacked, in order */
    const TBufferVector& GetAddedTurns( void ) const { return m_added; }

    private:

    enum { NoHolder = 0xFFFFFFFF };

    bool IsPlaced( void ) const;
    bool Add( const CORE::CDynamicBuffer& turn );
    void Choose( void );
    void Extend( void );

    CDRNLockstepHistory m_own;
    CDRNLockstepHistory m_history;
    TPositionVector m_positions;        /**< those that can be */
    UInt32 m_holder;                    /**< index in m_positions, NoHolder for none */
    TBufferVector m_added;
    bool m_ready;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H ? */
