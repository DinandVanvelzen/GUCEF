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

#include "gucefDRN_CDRNLeaderService.h"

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

CDRNLeaderService::CDRNLeaderService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_election()
    , m_witness( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::~CDRNLeaderService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnPartTick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnPartReset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Suspect( const CORE::CString& /* reason */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::HandOver( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsElecting( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnLeaderLinkLost( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnLeaderLeft( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SetWitness( CIDRNElectionWitness* witness )
{GUCEF_TRACE;

    m_witness = witness;
}

/*-------------------------------------------------------------------------*/

CIDRNElectionWitness*
CDRNLeaderService::GetWitness( void ) const
{GUCEF_TRACE;

    return m_witness;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnWitnessVote( UInt32 /* term */, const UInt8* /* digest */, bool /* isGiven */ )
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
