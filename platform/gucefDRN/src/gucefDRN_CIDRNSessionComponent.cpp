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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CIDRNSessionComponent.h"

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

CIDRNSessionComponent::CIDRNSessionComponent( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIDRNSessionComponent::~CIDRNSessionComponent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIDRNSessionComponent::MayAcceptPacketKind( const CDRNLinkMessage& message ) const
{GUCEF_TRACE;

    return DRN_PACKETKIND_AEAD == message.m_packetKind;
}

/*-------------------------------------------------------------------------*/

void
CIDRNSessionComponent::OnMemberJoined( CDRNSession& /* session */, UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNSessionComponent::OnMemberLeft( CDRNSession& /* session */, UInt32 /* peerId */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNSessionComponent::OnSessionClosed( CDRNSession& /* session */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNSessionComponent::OnSessionDestroyed( CDRNSession& /* session */ )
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
