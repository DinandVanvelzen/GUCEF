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

#include "gucefDRN_CDRNGridPlan.h"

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

CDRNGridPlan::CDRNGridPlan( void )
    : name()
    , machinery( "balanced" )
    , connection( 0 )
    , sendClass( DRN_SENDCLASS_STATE )
    , capacity( 0 )
    , maxSubscribers( 16 )
    , relevance( false )
    , valueType( CORE::DATATABLE_TYPE_UNSUPPORTED )
    , quantisation()
    , reliable( false )
    , sendIntervalUs( 50000 )
    , maxBytesPerTick( DRN_UNLIMITED )
    , maxBytesPerSecond( DRN_UNLIMITED )
    , relevanceIntervalUs( 250000 )
    , values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNGridPlan::ApplyValues( void )
{GUCEF_TRACE;

    sendIntervalUs = values.GetNumber( DRN_PLANVALUE_GRID_SEND_INTERVAL_US, sendIntervalUs );
    maxBytesPerTick = values.GetNumber( DRN_PLANVALUE_GRID_BYTES_PER_TICK, maxBytesPerTick );
    if ( 0 == maxBytesPerTick )
        maxBytesPerTick = DRN_UNLIMITED;
    maxBytesPerSecond = values.GetNumber( DRN_PLANVALUE_GRID_BYTES_PER_SECOND, maxBytesPerSecond );
    if ( 0 == maxBytesPerSecond )
        maxBytesPerSecond = DRN_UNLIMITED;
    relevanceIntervalUs = values.GetNumber( DRN_PLANVALUE_GRID_RELEVANCE_US, relevanceIntervalUs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
