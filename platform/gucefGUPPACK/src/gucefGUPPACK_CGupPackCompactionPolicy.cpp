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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackCompactionPolicy.h"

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

CGupPackCompactionPolicy::CGupPackCompactionPolicy( void )
    : m_maxLayerCount( 8 )
    , m_maxDeltaPercentOfBase( 50 )
    , m_maxReplacedPercentOfBase( 30 )
    , m_maxOutsideBasePercent( 0 )
    , m_maxReadAmplificationHundredths( 0 )
    , m_maxMountMilliseconds( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackCompactionPolicy::~CGupPackCompactionPolicy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxLayerCount( void ) const
{GUCEF_TRACE;

    return m_maxLayerCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxLayerCount( UInt32 value )
{GUCEF_TRACE;

    m_maxLayerCount = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxDeltaPercentOfBase( void ) const
{GUCEF_TRACE;

    return m_maxDeltaPercentOfBase;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxDeltaPercentOfBase( UInt32 value )
{GUCEF_TRACE;

    m_maxDeltaPercentOfBase = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxReplacedPercentOfBase( void ) const
{GUCEF_TRACE;

    return m_maxReplacedPercentOfBase;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxReplacedPercentOfBase( UInt32 value )
{GUCEF_TRACE;

    m_maxReplacedPercentOfBase = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxOutsideBasePercent( void ) const
{GUCEF_TRACE;

    return m_maxOutsideBasePercent;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxOutsideBasePercent( UInt32 value )
{GUCEF_TRACE;

    m_maxOutsideBasePercent = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxReadAmplificationHundredths( void ) const
{GUCEF_TRACE;

    return m_maxReadAmplificationHundredths;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxReadAmplificationHundredths( UInt32 value )
{GUCEF_TRACE;

    m_maxReadAmplificationHundredths = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackCompactionPolicy::GetMaxMountMilliseconds( void ) const
{GUCEF_TRACE;

    return m_maxMountMilliseconds;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::SetMaxMountMilliseconds( UInt32 value )
{GUCEF_TRACE;

    m_maxMountMilliseconds = value;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionPolicy::Evaluate( const CGupPackLayerMetrics& metrics, UInt32 measuredMountMilliseconds, CGupPackCompactionDecision& decision ) const
{GUCEF_TRACE;

    decision = CGupPackCompactionDecision();
    decision.SetMetrics( metrics );
    if ( metrics.GetLayerCount() == 0 )
    {
        decision.SetReason( "The chain has no layers: there is nothing to compact" );
        return;
    }

    CORE::CString reasons;
    UInt32 tripped = 0;
    if ( m_maxLayerCount != 0 && metrics.GetLayerCount() > m_maxLayerCount )
    {
        reasons += "the chain has " + CORE::UInt32ToString( metrics.GetLayerCount() ) + " layers, more than " + CORE::UInt32ToString( m_maxLayerCount ) + "; ";
        ++tripped;
    }
    if ( m_maxDeltaPercentOfBase != 0 && metrics.GetDeltaPercentOfBase() > m_maxDeltaPercentOfBase )
    {
        reasons += "the delta packs are " + CORE::UInt32ToString( metrics.GetDeltaPercentOfBase() ) + "% of the base, more than " + CORE::UInt32ToString( m_maxDeltaPercentOfBase ) + "%; ";
        ++tripped;
    }
    if ( m_maxReplacedPercentOfBase != 0 && metrics.GetReplacedPercentOfBase() > m_maxReplacedPercentOfBase )
    {
        reasons += "the layers replace or delete " + CORE::UInt32ToString( metrics.GetReplacedPercentOfBase() ) + "% of the base, more than " + CORE::UInt32ToString( m_maxReplacedPercentOfBase ) + "%; ";
        ++tripped;
    }
    if ( m_maxOutsideBasePercent != 0 && metrics.GetOutsideBasePercent() > m_maxOutsideBasePercent )
    {
        reasons += CORE::UInt32ToString( metrics.GetOutsideBasePercent() ) + "% of the blocks of changed files lie outside the base, more than " + CORE::UInt32ToString( m_maxOutsideBasePercent ) + "%; ";
        ++tripped;
    }
    if ( m_maxReadAmplificationHundredths != 0 && metrics.GetReadAmplificationHundredths() > m_maxReadAmplificationHundredths )
    {
        reasons += "a read of a changed file touches " + CORE::UInt32ToString( metrics.GetReadAmplificationHundredths() ) + " hundredths of layers on average, more than " + CORE::UInt32ToString( m_maxReadAmplificationHundredths ) + "; ";
        ++tripped;
    }
    if ( m_maxMountMilliseconds != 0 && measuredMountMilliseconds > m_maxMountMilliseconds )
    {
        reasons += "mounting took " + CORE::UInt32ToString( measuredMountMilliseconds ) + " ms, more than " + CORE::UInt32ToString( m_maxMountMilliseconds ) + " ms; ";
        ++tripped;
    }
    decision.SetThresholdsExceeded( tripped );
    decision.SetShouldCompact( tripped > 0 );
    decision.SetReason( tripped > 0 ? reasons : CORE::CString( "No threshold is exceeded" ) );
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
