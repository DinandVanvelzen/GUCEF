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

#include "gucefDRN_CIDRNLeadershipUser.h"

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

CIDRNLeadershipUser::CIDRNLeadershipUser( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIDRNLeadershipUser::~CIDRNLeadershipUser()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNLeadershipUser::OnMemberMissing( CDRNSession& /* session */, UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNLeadershipUser::OnMemberBack( CDRNSession& /* session */, UInt32 /* oldPeerId */, UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNLeadershipUser::OnMemberDropped( CDRNSession& /* session */, const CDRNDroppedMemberInfo& /* info */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CIDRNLeadershipUser::GetProgress( const CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
