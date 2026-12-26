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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNMemberVoteService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNMemberVoteService::CDRNMemberVoteService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_vote()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMemberVoteService::~CDRNMemberVoteService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnPartTick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnPartReset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::Open( const CORE::CString& /* subject */, const TDRNMemberVoteChoiceVector& /* choices */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::Cast( UInt32 /* voteId */, const CORE::CString& /* choiceName */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnElectionFailed( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnMissingChanged( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
