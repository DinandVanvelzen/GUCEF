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

#include "gucefDRN_CDRNNoController.h"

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

const CORE::CString CDRNNoController::ControllerName = "none";

/*-------------------------------------------------------------------------*/

CDRNNoController::CDRNNoController( void )
    : CIDRNCongestionController()
    , m_baseDelayUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNNoController::~CDRNNoController()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const
CORE::CString& CDRNNoController::GetControllerName( void ) const
{GUCEF_TRACE;

    return ControllerName;
}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::Start( UInt64 /* now */, const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_baseDelayUs = 0;
    ApplyPlan( plan );
}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::ApplyPlan( const CDRNLinkPlan& /* plan */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::SetAllowedQueue( UInt32 /* allowedQueueUs */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::SetPacketSize( UInt32 /* maxPacketSize */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::OnPacketSent( UInt64 /* now */, UInt32 /* size */, UInt64 /* bytesInFlight */, bool /* senderIsIdle */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::OnAcknowledged( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( 0 != sample.m_minRttUs )
        m_baseDelayUs = sample.m_minRttUs;        // one with losses only has none
}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::OnPersistentLoss( UInt64 /* now */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::OnPathChanged( UInt64 /* now */ )
{GUCEF_TRACE;

    m_baseDelayUs = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNNoController::OnTransportQueue( UInt64 /* now */, UInt32 /* queuedBytes */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CDRNNoController::GetSendRate( void ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNNoController::GetMaxBytesInFlight( void ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNNoController::GetBandwidth( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNNoController::GetBaseDelay( void ) const
{GUCEF_TRACE;

    return m_baseDelayUs;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNNoController::GetStateName( void ) const
{GUCEF_TRACE;

    return "none";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
