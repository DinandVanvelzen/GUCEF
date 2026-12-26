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

#ifndef GUCEF_DRN_CDRNMEMBERVOTERESULT_H
#define GUCEF_DRN_CDRNMEMBERVOTERESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#include "gucefDRN_CDRNMemberVoteChoice.h"
#define GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTECHOICE_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTECAST_H
#include "gucefDRN_CDRNMemberVoteCast.h"
#define GUCEF_DRN_CDRNMEMBERVOTECAST_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTECAST_H ? */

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
 *  How a member vote stands or ended: event data of MemberVoteProgressEvent and MemberVoteEndedEvent, and message MEMBER_VOTE
 */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVoteResult
{
    public:

    UInt32 m_voteId;
    CORE::CString m_subject;                  /**< that of the question */
    bool m_isDecided;                         /**< a choice has the majority; false in the event of the end: the question ended without */
    CDRNMemberVoteChoice m_choice;            /**< the one decided on */
    TDRNMemberVoteCastVector m_votes;         /**< the votes counted */
    UInt32 m_votesNeeded;

    CDRNMemberVoteResult( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTCloneableObj< CDRNMemberVoteResult > CDRNMemberVoteResultEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMEMBERVOTERESULT_H ? */
