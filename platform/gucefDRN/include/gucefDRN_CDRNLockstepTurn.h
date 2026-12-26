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

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURN_H
#define GUCEF_DRN_CDRNLOCKSTEPTURN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H
#include "gucefDRN_CDRNLockstepRosterChange.h"
#define GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#include "gucefDRN_CDRNLockstepSettings.h"
#define GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H ? */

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
 *  A sealed turn: the commands of all members in the one order that holds for everybody (by member id, then as
 *  issued), and the changes of the roster and of the input delay. The object keeps its memory when it is used again.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepTurn
{
    public:

    CDRNLockstepTurn( void );

    /** Empties the turn and gives it a number */
    void Clear( UInt32 turn = 0 );

    UInt32 GetTurn( void ) const;

    UInt32 GetCommandCount( void ) const;

    /** The member that issued the command */
    UInt32 GetCommandMember( UInt32 index ) const;

    const UInt8* GetCommandData( UInt32 index ) const;

    UInt32 GetCommandSize( UInt32 index ) const;

    /** The size of all commands together */
    UInt32 GetCommandBytes( void ) const;

    UInt32 GetRosterChangeCount( void ) const;

    const CDRNLockstepRosterChange& GetRosterChange( UInt32 index ) const;

    /** The input delay that counts after this turn, 0 when it stays as it is */
    UInt32 GetNewInputDelay( void ) const;

    void AddCommand( UInt32 memberId, const void* data, UInt32 size );

    void AddRosterChange( const CDRNLockstepRosterChange& change );

    void SetNewInputDelay( UInt32 inputDelayTurns );

    void Write( CDRNWireWriter& writer ) const;

    /** Reads a turn within the limits of the settings; false, with the turn in an undefined state, when it is malformed or beyond a limit */
    bool Read( CDRNWireReader& reader, const CDRNLockstepSettings& settings );

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< CDRNLockstepRosterChange > TRosterChangeVector;

    UInt32 m_turn;
    UInt32 m_newInputDelay;
    TRosterChangeVector m_changes;
    TUInt32Vector m_commandMembers;
    TUInt32Vector m_commandOffsets;
    TUInt32Vector m_commandSizes;
    CORE::CDynamicBuffer m_data;        /**< the commands one after the other */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPTURN_H ? */
