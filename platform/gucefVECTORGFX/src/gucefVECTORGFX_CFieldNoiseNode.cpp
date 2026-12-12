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

#include "gucefVECTORGFX_CFieldNoiseNode.h"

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

namespace {

bool
ReadFractalKind( const CORE::CString& text, CFieldFractal::TFractal& kind )
{GUCEF_TRACE;

    if ( text == "fbm" ) { kind = CFieldFractal::FRACTAL_FBM; return true; }
    if ( text == "ridged" ) { kind = CFieldFractal::FRACTAL_RIDGED; return true; }
    if ( text == "billow" ) { kind = CFieldFractal::FRACTAL_BILLOW; return true; }
    if ( text == "hybrid" ) { kind = CFieldFractal::FRACTAL_HYBRID; return true; }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: unknown fractal kind: " << text );
    return false;
}

}

/*-------------------------------------------------------------------------*/

CFieldNoiseNode::CFieldNoiseNode( void )
    : m_noise()
{GUCEF_TRACE;

    m_stretch[ 0 ] = m_stretch[ 1 ] = m_stretch[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

bool
CFieldNoiseNode::Read( const CORE::CDataNode& node, const CFieldReadContext& c )
{GUCEF_TRACE;

    Float64 seed, octaves, frequency, lacunarity, gain, offset, exponent;
    CFieldFractal::TFractal fractal = CFieldFractal::FRACTAL_FBM;
    const CORE::CString basis = c.Text( node, "basis", "perlin" );
    if ( basis != "perlin" && basis != "cells" && basis != "worley" )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FieldGraph: unknown noise basis: " << basis );
        return false;
    }
    if ( !ReadFractalKind( c.Text( node, "fractal", "fbm" ), fractal ) ||
         !c.Number( node, "seed", 1.0, seed ) || !c.Number( node, "octaves", 6.0, octaves ) ||
         !c.Number( node, "frequency", 1.0, frequency ) || !c.Number( node, "lacunarity", 2.0, lacunarity ) ||
         !c.Number( node, "gain", 0.5, gain ) || !c.Number( node, "offset", 0.8, offset ) || !c.Number( node, "H", 0.25, exponent ) )
        return false;
    if ( node.IsAttribute( "stretch" ) && !c.Vector( node, "stretch", "1 1 1", 3, m_stretch ) )
        return false;
    CFieldFractal s;
    s.SetBasis( basis == "perlin" ? CFieldFractal::BASIS_PERLIN : CFieldFractal::BASIS_CELLS );
    s.SetFractal( fractal );
    s.SetSeed( (UInt32) (Int64) seed );
    s.SetOctaves( octaves < 0.0 ? 0 : (UInt32) octaves );
    s.SetFrequency( frequency );
    s.SetLacunarity( lacunarity );
    s.SetGain( gain );
    s.SetHybridOffset( offset );
    s.SetHybridExponent( exponent );
    m_noise.Setup( s );
    AddInput( c.Text( node, "input", "" ), true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFieldNoiseNode::Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const
{GUCEF_TRACE;

    const Float64* q = inputs[ 0 ];
    if ( m_stretch[ 0 ] != 1.0 || m_stretch[ 1 ] != 1.0 || m_stretch[ 2 ] != 1.0 )
    {
        GUCEF::vector< Float64 > stretched( 3 * batch.GetCount() );
        for ( UInt32 i=0; i<batch.GetCount(); ++i )
            for ( UInt32 k=0; k<3; ++k )
                stretched[ 3 * i + k ] = q[ 3 * i + k ] * m_stretch[ k ];
        m_noise.Sample( &stretched[ 0 ], batch.GetCount(), batch.GetMaxFrequency(), output );
        return;
    }
    m_noise.Sample( q, batch.GetCount(), batch.GetMaxFrequency(), output );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
