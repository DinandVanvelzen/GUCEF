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

#include "gucefDRN_CDRNReconnector.h"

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

CDRNReconnector::CDRNReconnector( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::~CDRNReconnector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnPartTick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnPartReset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::Start( UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::Stop( UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::IsTrying( UInt32 /* peerId */ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
