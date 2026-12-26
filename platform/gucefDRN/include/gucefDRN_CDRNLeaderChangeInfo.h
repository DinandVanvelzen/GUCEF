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

#ifndef GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#define GUCEF_DRN_CDRNLEADERCHANGEINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHECK_H
#include "gucefDRN_CDRNLeaderCheck.h"
#define GUCEF_DRN_CDRNLEADERCHECK_H
#endif /* GUCEF_DRN_CDRNLEADERCHECK_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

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
 *  The leadership of a session changed, event data of LeaderChangedEvent. With the CHECKs of the round: who may report
 *  the new leader to others can show that a majority agreed
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderChangeInfo
{
    public:

    UInt32 m_term;
    UInt32 m_oldLeaderPeerId;
    UInt32 m_newLeaderPeerId;
    bool m_isLocalLeader;                     /**< this member is the leader from here on */
    bool m_isPlanned;                         /**< the old leader handed over */
    UInt8 m_digest[ DRN_LEADER_DIGEST_SIZE ]; /**< of the aggregate of the round, zeros without an election */
    TDRNLeaderCheckVector m_checks;

    CDRNLeaderChangeInfo( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTCloneableObj< CDRNLeaderChangeInfo > CDRNLeaderChangeInfoEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERCHANGEINFO_H ? */
