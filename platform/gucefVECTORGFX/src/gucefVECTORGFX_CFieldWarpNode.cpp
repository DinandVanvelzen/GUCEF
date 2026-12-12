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

#include "gucefVECTORGFX_CFieldWarpNode.h"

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

CFieldWarpNode::CFieldWarpNode( void )
    : m_strength( 0.3 )
{GUCEF_TRACE;

    m_axes[ 0 ] = m_axes[ 1 ] = m_axes[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

bool
CFieldWarpNode::GivesPoints( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFieldWarpNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    Float64 frequency, octaves, seed;
    if ( !c.Number( node, "strength", 0.3, m_strength ) || !c.Number( node, "frequency", 1.0, frequency ) ||
         !c.Number( node, "octaves", 4.0, octaves ) || !c.Number( node, "seed", 9.0, seed ) )
        return false;
    if ( node.IsAttribute( "axes" ) && !c.Vector( node, "axes", "1 1 1", 3, m_axes ) )
        return false;
    for ( UInt32 i=0; i<3; ++i )
    {
        CFieldFractal s;
        s.SetSeed( (UInt32) (Int64) seed + i * 3 );
        s.SetOctaves( octaves < 0.0 ? 0 : (UInt32) octaves );
        s.SetFrequency( frequency );
        m_noise[ i ].Setup( s );
    }
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldWarpNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    static const Float64 offsets[ 3 ][ 3 ] = { { 0.0, 0.0, 0.0 }, { 5.2, 1.3, 2.8 }, { 1.7, 9.2, 3.1 } };
    const Float64* q = inputs[ 0 ];
    GUCEF::vector< Float64 > shifted( 3 * batch.GetCount() );
    GUCEF::vector< Float64 > d( batch.GetCount() );
    for ( UInt32 i=0; i<3 * batch.GetCount(); ++i )
        output[ i ] = q[ i ];
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        for ( UInt32 i=0; i<batch.GetCount(); ++i )
            for ( UInt32 k=0; k<3; ++k )
                shifted[ 3 * i + k ] = q[ 3 * i + k ] + offsets[ axis ][ k ];
        m_noise[ axis ].Sample( &shifted[ 0 ], batch.GetCount(), batch.GetMaxFrequency(), &d[ 0 ] );
        for ( UInt32 i=0; i<batch.GetCount(); ++i )
            output[ 3 * i + axis ] += m_strength * ( d[ i ] * m_axes[ axis ] );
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
