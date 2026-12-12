/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CSPLITMIX64_H
#include "gucefMATH_CSplitMix64.h"
#define GUCEF_MATH_CSPLITMIX64_H
#endif /* GUCEF_MATH_CSPLITMIX64_H ? */

#ifndef GUCEF_MATH_CPERLINNOISE_H
#include "gucefMATH_CPerlinNoise.h"
#define GUCEF_MATH_CPERLINNOISE_H
#endif /* GUCEF_MATH_CPERLINNOISE_H ? */

#ifndef GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#include "gucefVECTORGFX_FieldFunctions.h"
#define GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_FIELDFUNCTIONS_H ? */

#include "gucefVECTORGFX_CFieldCratersNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFieldCratersNode::CFieldCratersNode( void )
    : m_seed( 4 )
    , m_turbulence( 0.15 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFieldCratersNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    Float64 seed;
    if ( !c.Number( node, "seed", 4.0, seed ) || !c.Number( node, "turbulence", 0.15, m_turbulence ) )
        return false;
    m_seed = (UInt32) (Int64) seed;
    const CORE::CDataNode* scales = node.FindChild( "scales" );
    for ( const CORE::CDataNode* sc = GUCEF_NULL != scales ? scales->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != sc; sc = sc->GetNext() )
    {
        Float64 scale[ SCALE_VALUES ];
        Float64 radius[ 2 ];
        if ( !c.Number( *sc, "frequency", 4.0, scale[ SCALE_FREQUENCY ] ) || !c.Number( *sc, "density", 0.5, scale[ SCALE_DENSITY ] ) ||
             !c.Vector( *sc, "radius", "0.15 0.4", 2, radius ) || !c.Number( *sc, "depth", 0.1, scale[ SCALE_DEPTH ] ) ||
             !c.Number( *sc, "rim", 0.04, scale[ SCALE_RIM ] ) || !c.Number( *sc, "peak", 0.0, scale[ SCALE_PEAK ] ) )
            return false;
        scale[ SCALE_RADIUSMIN ] = radius[ 0 ];
        scale[ SCALE_RADIUSMAX ] = radius[ 1 ];
        m_scales.insert( m_scales.end(), scale, scale + SCALE_VALUES );
    }
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldCratersNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* q = inputs[ 0 ];
    const MATH::CPerlinNoise turbulence( m_seed + 99 );
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        const Float64 qx = q[ 3 * i ], qy = q[ 3 * i + 1 ], qz = q[ 3 * i + 2 ];
        const Float64 tn = m_turbulence > 0.0 ? turbulence.Noise3D( qx * 9.0, qy * 9.0, qz * 9.0 ) : 0.0;
        Float64 r = 0.0;
        for ( size_t si=0; si<m_scales.size() / SCALE_VALUES; ++si )
        {
            const Float64* scale = &m_scales[ si * SCALE_VALUES ];
            const Float64 frequency = scale[ SCALE_FREQUENCY ];
            const Float64 density = scale[ SCALE_DENSITY ];
            const Float64 radiusMin = scale[ SCALE_RADIUSMIN ];
            const Float64 radiusMax = scale[ SCALE_RADIUSMAX ];
            const Float64 depth = scale[ SCALE_DEPTH ];
            const Float64 rim = scale[ SCALE_RIM ];
            const Float64 peakHeight = scale[ SCALE_PEAK ];
            const UInt32 ss = m_seed * 31 + (UInt32) si * 7;
            const Float64 gx = qx * frequency, gy = qy * frequency, gz = qz * frequency;
            const Int32 fx0 = FloorInt( gx ), fy0 = FloorInt( gy ), fz0 = FloorInt( gz );
            for ( UInt32 n=0; n<27; ++n )
            {
                Int32 a, b, cc;
                NeighbourOffset( n, a, b, cc );
                const Int32 cx = fx0 + a, cy = fy0 + b, cz = fz0 + cc;
                if ( !( CFieldNoise::CellHash( cx, cy, cz, ss, 5 ) < density ) )
                    continue;
                const Float64 fx = cx + 0.5 + 0.8 * ( CFieldNoise::CellHash( cx, cy, cz, ss, 1 ) - 0.5 );
                const Float64 fy = cy + 0.5 + 0.8 * ( CFieldNoise::CellHash( cx, cy, cz, ss, 2 ) - 0.5 );
                const Float64 fz = cz + 0.5 + 0.8 * ( CFieldNoise::CellHash( cx, cy, cz, ss, 3 ) - 0.5 );
                const Float64 h6 = CFieldNoise::CellHash( cx, cy, cz, ss, 6 );
                const Float64 rad = radiusMin + ( radiusMax - radiusMin ) * ( h6 * h6 );
                const Float64 deg = 1.0 - 0.7 * CFieldNoise::CellHash( cx, cy, cz, ss, 7 );
                Float64 d = sqrt( ( gx - fx ) * ( gx - fx ) + ( gy - fy ) * ( gy - fy ) + ( gz - fz ) * ( gz - fz ) ) / rad;
                d = d * ( 1.0 + m_turbulence * tn );
                if ( !( d < 2.6 ) )
                    continue;
                const Float64 bowl = d < 1.0 ? ( d * d - 1.0 ) * depth : 0.0;
                const Float64 ringT = ( d - 1.0 ) / 0.13;
                const Float64 ring = rim * exp( -( ringT * ringT ) );
                const Float64 ejecta = d > 1.0 ? rim * 0.5 * exp( -( d - 1.0 ) * 2.2 ) : 0.0;
                const Float64 peakT = d / 0.16;
                const Float64 peak = rad > ( radiusMin + radiusMax ) * 0.5 ? peakHeight * exp( -( peakT * peakT ) ) : 0.0;
                r += ( bowl + ring + ejecta + peak ) * deg * Clamp( ( 2.6 - d ) / 0.6, 0.0, 1.0 );
            }
        }
        output[ i ] = r;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
