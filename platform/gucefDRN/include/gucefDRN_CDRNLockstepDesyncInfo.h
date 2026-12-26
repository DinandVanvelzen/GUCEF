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

#ifndef GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H
#define GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#include "gucefDRN_CDRNLockstepProtocol.h"
#define GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H ? */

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

/** Data of CDRNLockstep::DesyncEvent: the first turn after which the states of the members differ */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepDesyncInfo
{
    public:

    typedef GUCEF::vector< UInt32 > TMemberIdVector;
    typedef GUCEF::vector< UInt64 > THashVector;

    CDRNLockstepDesyncInfo( void );

    void Clear( void );

    void Add( UInt32 memberId, UInt64 hash );

    /** Whether not all hashes are the same */
    bool HasDifference( void ) const;

    /** The members outside the largest group with the same hash; when groups are equally large that of the first member (the host) counts */
    void GetDifferingMembers( TMemberIdVector& differing ) const;

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    UInt32 GetTurn( void ) const { return m_turn; }
    void SetTurn( UInt32 value ) { m_turn = value; }

    /** The members compared */
    const TMemberIdVector& GetMemberIds( void ) const { return m_memberIds; }

    /** The hash of each of them, same index */
    const THashVector& GetHashes( void ) const { return m_hashes; }

    private:

    UInt32 m_turn;
    TMemberIdVector m_memberIds;
    THashVector m_hashes;
};

typedef CORE::CTCloneableObj< CDRNLockstepDesyncInfo > CDRNLockstepDesyncEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPDESYNCINFO_H ? */
