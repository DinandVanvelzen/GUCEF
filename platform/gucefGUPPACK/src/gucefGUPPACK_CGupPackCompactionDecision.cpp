/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include "gucefGUPPACK_CGupPackCompactionDecision.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackCompactionDecision::CGupPackCompactionDecision( void )
    : m_shouldCompact( false )
    , m_thresholdsExceeded( 0 )
    , m_reason()
    , m_metrics()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackCompactionDecision::~CGupPackCompactionDecision()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactionDecision::GetShouldCompact( void ) const
{GUCEF_TRACE;

    return m_shouldCompact;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionDecision::SetShouldCompact( bool value )
{GUCEF_TRACE;

    m_shouldCompact = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionDecision::GetThresholdsExceeded( void ) const
{GUCEF_TRACE;

    return m_thresholdsExceeded;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionDecision::SetThresholdsExceeded( UInt32 value )
{GUCEF_TRACE;

    m_thresholdsExceeded = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackCompactionDecision::GetReason( void ) const
{GUCEF_TRACE;

    return m_reason;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionDecision::SetReason( const CORE::CString& value )
{GUCEF_TRACE;

    m_reason = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackLayerMetrics&
CGupPackCompactionDecision::GetMetrics( void ) const
{GUCEF_TRACE;

    return m_metrics;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionDecision::SetMetrics( const CGupPackLayerMetrics& value )
{GUCEF_TRACE;

    m_metrics = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
