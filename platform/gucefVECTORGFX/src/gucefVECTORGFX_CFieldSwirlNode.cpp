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

#include "gucefVECTORGFX_CFieldSwirlNode.h"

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

bool
CFieldSwirlNode::GivesPoints( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldSwirlNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    Float64 seed, count, radius, angle, band;
    Float64 centre[ 3 ] = { 0.0, 0.0, 1.0 };
    if ( !c.Number( node, "seed", 5.0, seed ) || !c.Number( node, "count", 3.0, count ) || !c.Number( node, "radius", 0.3, radius ) ||
         !c.Number( node, "angle", 3.0, angle ) || !c.Number( node, "latitude", 1.0, band ) )
        return false;
    const bool hasCentre = node.IsAttribute( "centre" );
    if ( hasCentre && !c.Vector( node, "centre", "0 0 1", 3, centre ) )
        return false;
    MATH::CSplitMix64 rng( (UInt64) (UInt32) (Int64) seed );
    const UInt32 n = count < 0.0 ? 0 : (UInt32) count;
    for ( UInt32 i=0; i<n; ++i )
    {
        Float64 at[ 3 ];
        DrawDirection( rng, at );
        CVector3D direction( at[ 0 ], at[ 1 ] * band, at[ 2 ] );
        if ( 0 == i && hasCentre )
            direction = LoadPoint( centre );
        direction = direction / direction.GetLength();
        m_centres.push_back( direction.x );
        m_centres.push_back( direction.y );
        m_centres.push_back( direction.z );
        m_radii.push_back( radius * ( 0.5 + DrawUnit( rng ) ) );
        const Float64 strength = 0.6 + 0.8 * DrawUnit( rng );
        const Float64 sign = DrawUnit( rng ) < 0.5 ? 1.0 : -1.0;
        m_angles.push_back( angle * strength * sign );
    }
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldSwirlNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* q = inputs[ 0 ];
    for ( UInt32 i=0; i<3 * batch.GetCount(); ++i )
        output[ i ] = q[ i ];
    for ( size_t s=0; s<m_radii.size(); ++s )
    {
        const CVector3D centre = LoadPoint( &m_centres[ 3 * s ] );
        const Float64 swirlRadius = m_radii[ s ];
        const Float64 swirlAngle = m_angles[ s ];
        for ( UInt32 i=0; i<batch.GetCount(); ++i )
        {
            Float64* r = &output[ 3 * i ];
            const CVector3D point = LoadPoint( r );
            Float64 l = point.GetLength();
            if ( l < 1e-9 )
                l = 1e-9;
            const Float64 dist = ( point / l - centre ).GetLength() / swirlRadius;
            const Float64 weight = exp( -( dist * dist ) );
            StorePoint( RotationAboutAxis( centre, swirlAngle * weight ) * point, r );
        }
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
