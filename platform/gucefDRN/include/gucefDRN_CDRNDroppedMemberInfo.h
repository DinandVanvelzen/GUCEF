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

#ifndef GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#define GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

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
 *  A member that was dropped and may return, event data of MemberDroppedEvent
 */
class GUCEF_DRN_EXPORT_CPP CDRNDroppedMemberInfo
{
    public:

    enum TReason
    {
        REASON_VOTED = 0        ,   /**< a majority of the members decided it */
        REASON_ALONE                /**< of two members the other one went on alone */
    };

    UInt32 m_peerId;
    CORE::CString m_nodeId;
    CORE::CString m_userId;                   /**< of the authentication */
    UInt32 m_term;                            /**< when it was dropped */
    TReason m_reason;
    UInt8 m_ticketHash[ DRN_LEADER_DIGEST_SIZE ];  /**< SHA-256 of the ticket it proves itself with, zeros without one */

    CDRNDroppedMemberInfo( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNDroppedMemberInfo > TDRNDroppedMemberInfoVector;
typedef CORE::CTCloneableObj< CDRNDroppedMemberInfo > CDRNDroppedMemberInfoEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H ? */
