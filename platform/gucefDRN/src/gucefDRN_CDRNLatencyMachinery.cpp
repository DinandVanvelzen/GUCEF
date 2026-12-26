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

#ifndef GUCEF_DRN_CDRNLATENCYLINKSENDER_H
#include "gucefDRN_CDRNLatencyLinkSender.h"
#define GUCEF_DRN_CDRNLATENCYLINKSENDER_H
#endif /* GUCEF_DRN_CDRNLATENCYLINKSENDER_H ? */

#ifndef GUCEF_DRN_CDRNLATENCYLINKRECEIVER_H
#include "gucefDRN_CDRNLatencyLinkReceiver.h"
#define GUCEF_DRN_CDRNLATENCYLINKRECEIVER_H
#endif /* GUCEF_DRN_CDRNLATENCYLINKRECEIVER_H ? */

#ifndef GUCEF_DRN_CDRNGRIDSTORESELECTOR_H
#include "gucefDRN_CDRNGridStoreSelector.h"
#define GUCEF_DRN_CDRNGRIDSTORESELECTOR_H
#endif /* GUCEF_DRN_CDRNGRIDSTORESELECTOR_H ? */

#ifndef GUCEF_DRN_CDRNUNPACEDLINKSENDER_H
#include "gucefDRN_CDRNUnpacedLinkSender.h"
#define GUCEF_DRN_CDRNUNPACEDLINKSENDER_H
#endif /* GUCEF_DRN_CDRNUNPACEDLINKSENDER_H ? */

#ifndef GUCEF_DRN_CDRNNOCONTROLLER_H
#include "gucefDRN_CDRNNoController.h"
#define GUCEF_DRN_CDRNNOCONTROLLER_H
#endif /* GUCEF_DRN_CDRNNOCONTROLLER_H ? */

#include "gucefDRN_CDRNLatencyMachinery.h"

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

const CORE::CString CDRNLatencyMachinery::MachineryName = "latency";

/*-------------------------------------------------------------------------*/

CDRNLatencyMachinery::CDRNLatencyMachinery( void )
    : CIDRNMachinery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLatencyMachinery::~CDRNLatencyMachinery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const
CORE::CString& CDRNLatencyMachinery::GetMachineryName( void ) const
{GUCEF_TRACE;

    return MachineryName;
}

/*-------------------------------------------------------------------------*/

void
CDRNLatencyMachinery::GetDefaultValues( CDRNPlanValues& values ) const
{GUCEF_TRACE;

    values.Set( DRN_PLANVALUE_CONTROLLER, CORE::CString( "model" ), DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 1000, DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_ACK_EVERY_PACKETS, (UInt32) 2, DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_ALLOWED_QUEUE_US, (UInt32) 10000, DRN_PLANORIGIN_DEFAULT );
}

/*-------------------------------------------------------------------------*/

CIDRNLinkSenderPtr
CDRNLatencyMachinery::CreateLinkSender( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    if ( plan.m_controller == CDRNNoController::ControllerName )
        return CIDRNLinkSenderPtr( GUCEF_NEW CDRNUnpacedLinkSender() );
    return CIDRNLinkSenderPtr( GUCEF_NEW CDRNLatencyLinkSender() );
}

/*-------------------------------------------------------------------------*/

CIDRNLinkReceiverPtr
CDRNLatencyMachinery::CreateLinkReceiver( const CDRNLinkPlan& /* plan */ )
{GUCEF_TRACE;

    return CIDRNLinkReceiverPtr( GUCEF_NEW CDRNLatencyLinkReceiver() );
}

/*-------------------------------------------------------------------------*/

CIDRNGridStorePtr
CDRNLatencyMachinery::CreateGridStore( const CDRNGridPlan& plan )
{GUCEF_TRACE;

    return CDRNGridStoreSelector::Create( plan, false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
