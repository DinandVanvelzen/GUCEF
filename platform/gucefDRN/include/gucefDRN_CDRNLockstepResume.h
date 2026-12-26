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

#ifndef GUCEF_DRN_CDRNLOCKSTEPRESUME_H
#define GUCEF_DRN_CDRNLOCKSTEPRESUME_H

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

/** What a new host tells every member of a lockstep run, for it to go on: who the host is and which turn is the last */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepResume
{
    public:

    typedef CDRNLockstepRunInfo::TMemberInfoVector TMemberInfoVector;

    CDRNLockstepResume( void );

    /** Takes what the member of the history needs to say as the new host */
    void Set( const CDRNLockstepHistory& history, UInt32 term );

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    /** NULL when there is no such member */
    const CDRNLockstepMemberInfo* FindMember( UInt32 memberId ) const;

    /** False when the new host is in no started run: there is nothing else then */
    bool HasRun( void ) const { return m_hasRun; }

    /** The term of the session in which the member became the host */
    UInt32 GetTerm( void ) const { return m_term; }

    UInt32 GetHostMemberId( void ) const { return m_hostMemberId; }

    /** The first turn the new host seals: the ones before are final, later ones of the old host count for nobody */
    UInt32 GetNextTurn( void ) const { return m_nextTurn; }

    /** Over all turns before that one, CORE::CSha256::DigestSize bytes */
    const UInt8* GetDigest( void ) const { return m_digest; }

    /** The roster after these turns */
    const TMemberInfoVector& GetMembers( void ) const { return m_members; }

    private:

    enum { ResumeVersion = 1 };

    bool m_hasRun;
    UInt32 m_term;
    UInt32 m_hostMemberId;
    UInt32 m_nextTurn;
    UInt8 m_digest[ CORE::CSha256::DigestSize ];
    TMemberInfoVector m_members;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPRESUME_H ? */
