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

#include "gucefDRN_CDRNFixedController.h"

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

const CORE::CString CDRNFixedController::ControllerName = "fixed";

/*-------------------------------------------------------------------------*/

CDRNFixedController::CDRNFixedController( void )
    : CIDRNCongestionController()
    , m_bytesPerSecond( DRN_UNLIMITED )
    , m_baseDelayUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNFixedController::~CDRNFixedController()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const
CORE::CString& CDRNFixedController::GetControllerName( void ) const
{GUCEF_TRACE;

    return ControllerName;
}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::Start( UInt64 /* now */, const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_baseDelayUs = 0;
    ApplyPlan( plan );
}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_bytesPerSecond = plan.m_fixedBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::SetAllowedQueue( UInt32 /* allowedQueueUs */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::SetPacketSize( UInt32 /* maxPacketSize */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::OnPacketSent( UInt64 /* now */, UInt32 /* size */, UInt64 /* bytesInFlight */, bool /* senderIsIdle */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::OnAcknowledged( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( 0 != sample.m_minRttUs )
        m_baseDelayUs = sample.m_minRttUs;        // one with losses only has none
}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::OnPersistentLoss( UInt64 /* now */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::OnPathChanged( UInt64 /* now */ )
{GUCEF_TRACE;

    m_baseDelayUs = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNFixedController::OnTransportQueue( UInt64 /* now */, UInt32 /* queuedBytes */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CDRNFixedController::GetSendRate( void ) const
{GUCEF_TRACE;

    return m_bytesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNFixedController::GetMaxBytesInFlight( void ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNFixedController::GetBandwidth( void ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED != m_bytesPerSecond ? m_bytesPerSecond : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNFixedController::GetBaseDelay( void ) const
{GUCEF_TRACE;

    return m_baseDelayUs;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNFixedController::GetStateName( void ) const
{GUCEF_TRACE;

    return "fixed";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
