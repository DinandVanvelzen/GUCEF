/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include <cmath>

#include "gucefGUI_CLinearMotionModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLinearMotionModel::CLinearMotionModel( void )
    : CPointerMotionModel()
    , m_pixelsPerSecond( 800.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLinearMotionModel::CLinearMotionModel( Float32 pixelsPerSecond )
    : CPointerMotionModel()
    , m_pixelsPerSecond( pixelsPerSecond > 0.0f ? pixelsPerSecond : 800.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLinearMotionModel::~CLinearMotionModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinearMotionModel::SetPixelsPerSecond( Float32 pixelsPerSecond )
{GUCEF_TRACE;

    m_pixelsPerSecond = pixelsPerSecond > 0.0f ? pixelsPerSecond : 800.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CLinearMotionModel::GetPixelsPerSecond( void ) const
{GUCEF_TRACE;

    return m_pixelsPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt32
CLinearMotionModel::ComputeDurationMs( Int32 fromX             ,
                                       Int32 fromY             ,
                                       Int32 toX               ,
                                       Int32 toY               ,
                                       UInt32 targetWidth      ,
                                       Float32 speedMultiplier ,
                                       bool skipPresentation   ) const
{GUCEF_TRACE;

    (void) targetWidth;

    if ( skipPresentation )
        return 0;

    const Float64 dx = (Float64) ( toX - fromX );
    const Float64 dy = (Float64) ( toY - fromY );
    const Float64 distance = std::sqrt( dx * dx + dy * dy );
    if ( distance <= 0.0 )
        return 0;

    const Float64 baseMs = ( distance / (Float64) m_pixelsPerSecond ) * 1000.0;
    const Float64 scaled = baseMs / (Float64) SanitizeSpeed( speedMultiplier );
    if ( scaled < 1.0 )
        return 1;
    return (UInt32) ( scaled + 0.5 );
}

/*-------------------------------------------------------------------------*/

void
CLinearMotionModel::PlanPath( Int32 fromX                     ,
                              Int32 fromY                     ,
                              Int32 toX                       ,
                              Int32 toY                       ,
                              UInt32 targetWidth              ,
                              UInt32 seed                     ,
                              Float32 speedMultiplier         ,
                              bool skipPresentation           ,
                              TMotionSampleVector& samplesOut ) const
{GUCEF_TRACE;

    (void) seed;

    samplesOut.clear();

    if ( skipPresentation )
    {
        samplesOut.push_back( SMotionSample( toX, toY, 0 ) );
        return;
    }

    const UInt32 durationMs = ComputeDurationMs( fromX, fromY, toX, toY, targetWidth, speedMultiplier, false );
    if ( 0 == durationMs )
    {
        samplesOut.push_back( SMotionSample( toX, toY, 0 ) );
        return;
    }

    const Float32 speed = SanitizeSpeed( speedMultiplier );
    UInt32 stepCount = durationMs / 16u;
    if ( stepCount < 2u )
        stepCount = 2u;
    if ( stepCount > 64u )
        stepCount = 64u;
    if ( speed >= 8.0f )
        stepCount = 2u;

    samplesOut.reserve( stepCount );
    for ( UInt32 i = 1; i <= stepCount; ++i )
    {
        const Float64 t = (Float64) i / (Float64) stepCount;
        const Float64 sx = (Float64) fromX + (Float64) ( toX - fromX ) * t;
        const Float64 sy = (Float64) fromY + (Float64) ( toY - fromY ) * t;
        const Int32 rx = (Int32) ( sx < 0.0 ? sx - 0.5 : sx + 0.5 );
        const Int32 ry = (Int32) ( sy < 0.0 ? sy - 0.5 : sy + 0.5 );
        const UInt32 st = ( i == stepCount ) ? durationMs : (UInt32) ( t * (Float64) durationMs + 0.5 );
        samplesOut.push_back( SMotionSample( rx, ry, st ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
