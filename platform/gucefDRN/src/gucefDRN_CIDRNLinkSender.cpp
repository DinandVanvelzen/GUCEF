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

#include <new>

#include "gucefDRN_CIDRNLinkSender.h"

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

CIDRNLinkSender::CIDRNLinkSender( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIDRNLinkSender::~CIDRNLinkSender()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIDRNLinkSender::SetAcksAuthenticated( bool /* areAuthenticated */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIDRNLinkSender::OnPacketNotSent( UInt64 /* now */, UInt32 /* maxPacketSize */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIDRNLinkSender::IsLastAckWanted( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIDRNLinkSender::RequestSizeTest( UInt32 /* packetSize */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIDRNLinkSender::TakeSizeTestResult( UInt32& /* packetSize */, bool& /* arrived */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CIDRNLinkSender::GetFileAllowance( UInt64 /* now */ ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CIDRNLinkSender::GetExpiredMessageCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CIDRNLinkSender::MakeRoom( CORE::CDynamicBuffer& buffer, UInt32 size )
{GUCEF_TRACE;

    const UInt32 bufferSize = buffer.GetBufferSize();
    if ( bufferSize < size && !buffer.SetBufferSize( CDRNWireWriter::GetGrownSize( bufferSize, size ), false ) )
        throw std::bad_alloc();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
