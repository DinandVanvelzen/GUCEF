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

#include "gucefVECTORGFX_CFieldFractal.h"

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

CFieldFractal::CFieldFractal( void )
    : m_basis( BASIS_PERLIN )
    , m_fractal( FRACTAL_FBM )
    , m_seed( 1 )
    , m_octaves( 6 )
    , m_frequency( 1.0 )
    , m_lacunarity( 2.0 )
    , m_gain( 0.5 )
    , m_hybridOffset( 0.8 )
    , m_hybridExponent( 0.25 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetBasis( TBasis basis )
{GUCEF_TRACE;

    m_basis = basis;
}

/*-------------------------------------------------------------------------*/

CFieldFractal::TBasis
CFieldFractal::GetBasis( void ) const
{GUCEF_TRACE;

    return m_basis;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetFractal( TFractal fractal )
{GUCEF_TRACE;

    m_fractal = fractal;
}

/*-------------------------------------------------------------------------*/

CFieldFractal::TFractal
CFieldFractal::GetFractal( void ) const
{GUCEF_TRACE;

    return m_fractal;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_seed = seed;
}

/*-------------------------------------------------------------------------*/

UInt32
CFieldFractal::GetSeed( void ) const
{GUCEF_TRACE;

    return m_seed;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetOctaves( UInt32 octaves )
{GUCEF_TRACE;

    m_octaves = octaves;
}

/*-------------------------------------------------------------------------*/

UInt32
CFieldFractal::GetOctaves( void ) const
{GUCEF_TRACE;

    return m_octaves;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetFrequency( Float64 frequency )
{GUCEF_TRACE;

    m_frequency = frequency;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFractal::GetFrequency( void ) const
{GUCEF_TRACE;

    return m_frequency;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetLacunarity( Float64 lacunarity )
{GUCEF_TRACE;

    m_lacunarity = lacunarity;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFractal::GetLacunarity( void ) const
{GUCEF_TRACE;

    return m_lacunarity;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetGain( Float64 gain )
{GUCEF_TRACE;

    m_gain = gain;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFractal::GetGain( void ) const
{GUCEF_TRACE;

    return m_gain;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetHybridOffset( Float64 hybridOffset )
{GUCEF_TRACE;

    m_hybridOffset = hybridOffset;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFractal::GetHybridOffset( void ) const
{GUCEF_TRACE;

    return m_hybridOffset;
}

/*-------------------------------------------------------------------------*/

void
CFieldFractal::SetHybridExponent( Float64 hybridExponent )
{GUCEF_TRACE;

    m_hybridExponent = hybridExponent;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldFractal::GetHybridExponent( void ) const
{GUCEF_TRACE;

    return m_hybridExponent;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
