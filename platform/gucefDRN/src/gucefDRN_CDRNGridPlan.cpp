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
    : m_name()
    , m_machinery( "balanced" )
    , m_connection( 0 )
    , m_sendClass( DRN_SENDCLASS_STATE )
    , m_capacity( 0 )
    , m_maxSubscribers( 16 )
    , m_relevance( false )
    , m_valueType( CORE::DATATABLE_TYPE_UNSUPPORTED )
    , m_quantisation()
    , m_reliable( false )
    , m_sendIntervalUs( 50000 )
    , m_maxBytesPerTick( DRN_UNLIMITED )
    , m_maxBytesPerSecond( DRN_UNLIMITED )
    , m_relevanceIntervalUs( 250000 )
    , m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNGridPlan::ApplyValues( void )
{GUCEF_TRACE;

    m_sendIntervalUs = m_values.GetNumber( DRN_PLANVALUE_GRID_SEND_INTERVAL_US, m_sendIntervalUs );
    m_maxBytesPerTick = m_values.GetNumber( DRN_PLANVALUE_GRID_BYTES_PER_TICK, m_maxBytesPerTick );
    if ( 0 == m_maxBytesPerTick )
        m_maxBytesPerTick = DRN_UNLIMITED;
    m_maxBytesPerSecond = m_values.GetNumber( DRN_PLANVALUE_GRID_BYTES_PER_SECOND, m_maxBytesPerSecond );
    if ( 0 == m_maxBytesPerSecond )
        m_maxBytesPerSecond = DRN_UNLIMITED;
    m_relevanceIntervalUs = m_values.GetNumber( DRN_PLANVALUE_GRID_RELEVANCE_US, m_relevanceIntervalUs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
