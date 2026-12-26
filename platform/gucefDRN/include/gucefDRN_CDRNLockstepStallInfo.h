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

#ifndef GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H
#define GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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

/** Data of CDRNLockstep::StalledEvent: the run waits */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepStallInfo
{
    public:

    typedef GUCEF::vector< UInt32 > TMemberIdVector;

    CDRNLockstepStallInfo( void );

    bool Has( UInt32 memberId ) const;

    /** The turn that cannot be sealed */
    UInt32 GetTurn( void ) const { return m_turn; }
    void SetTurn( UInt32 value ) { m_turn = value; }

    /** The members waited for; the host when nothing is heard from it */
    const TMemberIdVector& GetMemberIds( void ) const { return m_memberIds; }
    TMemberIdVector& GetMemberIds( void ) { return m_memberIds; }

    private:

    UInt32 m_turn;
    TMemberIdVector m_memberIds;
};

typedef CORE::CTCloneableObj< CDRNLockstepStallInfo > CDRNLockstepStallEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPSTALLINFO_H ? */
