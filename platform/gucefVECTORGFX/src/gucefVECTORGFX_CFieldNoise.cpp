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

#ifndef GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#include "gucefVECTORGFX_FieldFunctions.h"
#define GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_FIELDFUNCTIONS_H ? */

#include "gucefVECTORGFX_CFieldNoise.h"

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

/** Fills the octave rotations: a fixed table of 16 rotations from CSplitMix64( 1000 + octave ) */
bool
MakeOctaveRotations( CMatrix3D* table )
{GUCEF_TRACE;

    for ( UInt32 o=0; o<16; ++o )
    {
        MATH::CSplitMix64 rng( 1000 + o );
        table[ o ] = DrawRotation( rng );
    }
    return true;
}

/** The octave rotations, one per octave */
const CMatrix3D*
OctaveRotations( void )
{GUCEF_TRACE;

    static CMatrix3D table[ 16 ];
    static const bool made = MakeOctaveRotations( table );
    return made ? table : GUCEF_NULL;
}

/* make the table at load time, before threads use it */
const CMatrix3D* const g_octaveRotationsAtLoad = OctaveRotations();

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CFieldNoise::CFieldNoise( void )
    : m_noises() ,
      m_settings()
{GUCEF_TRACE;

    Setup( m_settings );
}

/*-------------------------------------------------------------------------*/

CFieldNoise::CFieldNoise( const CFieldFractal& settings )
    : m_noises() ,
      m_settings()
{GUCEF_TRACE;

    Setup( settings );
}

/*-------------------------------------------------------------------------*/

void
CFieldNoise::Setup( const CFieldFractal& settings )
{GUCEF_TRACE;

    m_settings = settings;
    if ( m_settings.GetOctaves() > 16 )
        m_settings.SetOctaves( 16 );
    m_noises.clear();
    for ( UInt32 o=0; o<m_settings.GetOctaves(); ++o )
        m_noises.push_back( MATH::CPerlinNoise( m_settings.GetSeed() + o * 7 ) );
}

/*-------------------------------------------------------------------------*/

const CFieldFractal&
CFieldNoise::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

Float64
CFieldNoise::Perlin( UInt32 seed, Float64 x, Float64 y, Float64 z )
{GUCEF_TRACE;

    return MATH::CPerlinNoise( seed ).Noise3D( x, y, z );
}

/*-------------------------------------------------------------------------*/

Float64
CFieldNoise::CellHash( Int32 x, Int32 y, Int32 z, UInt32 seed, UInt32 salt )
{
    UInt32 h = ( (UInt32) x * 0x8da6b343U ) ^ ( (UInt32) y * 0xd8163841U ) ^ ( (UInt32) z * 0xcb1ab31fU ) ^ ( seed * 0x9E3779B1U + salt * 0x85EBCA77U );
    h ^= h >> 16; h *= 0x7feb352dU;
    h ^= h >> 15; h *= 0x846ca68bU;
    h ^= h >> 16;
    return (Float64) h / 4294967296.0;
}

/*-------------------------------------------------------------------------*/

void
CFieldNoise::Cells( Float64 x, Float64 y, Float64 z, UInt32 seed, Float64 jitter, Float64& f1, Float64& f2, Float64& id )
{
    const Int32 ix = FloorInt( x ), iy = FloorInt( y ), iz = FloorInt( z );
    f1 = 9.0; f2 = 9.0; id = 0.0;
    for ( UInt32 n=0; n<27; ++n )
    {
        Int32 a, b, c;
        NeighbourOffset( n, a, b, c );
        const Int32 cx = ix + a, cy = iy + b, cz = iz + c;
        const Float64 fx = cx + 0.5 + jitter * ( CellHash( cx, cy, cz, seed, 1 ) - 0.5 );
        const Float64 fy = cy + 0.5 + jitter * ( CellHash( cx, cy, cz, seed, 2 ) - 0.5 );
        const Float64 fz = cz + 0.5 + jitter * ( CellHash( cx, cy, cz, seed, 3 ) - 0.5 );
        const Float64 d = sqrt( ( x - fx ) * ( x - fx ) + ( y - fy ) * ( y - fy ) + ( z - fz ) * ( z - fz ) );
        if ( d < f1 )
        {
            f2 = f1;
            id = CellHash( cx, cy, cz, seed, 4 );
            f1 = d;
        }
        else
        if ( d < f2 )
            f2 = d;
    }
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CFieldNoise::OctaveRotation( UInt32 octave )
{
    return OctaveRotations()[ octave & 15 ];
}

/*-------------------------------------------------------------------------*/

void
CFieldNoise::Sample( const Float64* points, UInt32 count, Float64 maxFrequency, Float64* values ) const
{GUCEF_TRACE;

    const CFieldFractal& s = m_settings;
    // 1.14: the amplitude of the gradient noise that the recipes are tuned with (CPerlinNoise is scaled to a largest value of 1)
    const Float64 basisGain = 1.14;
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = 0.0;
    GUCEF::vector< Float64 > weight;
    if ( CFieldFractal::FRACTAL_HYBRID == s.GetFractal() )
        weight.resize( count, 0.0 );
    Float64 norm = 0.0, amp = 1.0, freq = s.GetFrequency();
    for ( UInt32 o=0; o<s.GetOctaves(); ++o )
    {
        Float64 fade = 1.0;
        if ( maxFrequency > 0.0 )
        {
            fade = Clamp( ( maxFrequency - freq ) / ( 0.5 * maxFrequency ), 0.0, 1.0 );
            if ( fade <= 0.0 )
                break;
        }
        const CMatrix3D& r = OctaveRotation( o );
        const Float64 shift = o * 31.7;
        const Float64 hybridScale = CFieldFractal::FRACTAL_HYBRID == s.GetFractal() ? pow( freq / s.GetFrequency(), -s.GetHybridExponent() ) : 1.0;
        for ( UInt32 i=0; i<count; ++i )
        {
            const CVector3D turned = r * CVector3D( points[ 3 * i ] * freq, points[ 3 * i + 1 ] * freq, points[ 3 * i + 2 ] * freq );
            const Float64 qx = turned.x + shift, qy = turned.y + shift, qz = turned.z + shift;
            Float64 n;
            if ( CFieldFractal::BASIS_PERLIN == s.GetBasis() )
                n = m_noises[ o ].Noise3D( qx, qy, qz ) * basisGain;
            else
            {
                Float64 f1, f2, id;
                Cells( qx, qy, qz, s.GetSeed() + o * 7, 0.9, f1, f2, id );
                n = 1.0 - 2.0 * f1;
            }
            switch ( s.GetFractal() )
            {
                case CFieldFractal::FRACTAL_FBM: values[ i ] += amp * fade * n; break;
                case CFieldFractal::FRACTAL_RIDGED:
                {
                    Float64 v = 1.0 - fabs( n );
                    values[ i ] += amp * fade * v * v;
                    break;
                }
                case CFieldFractal::FRACTAL_BILLOW: values[ i ] += amp * fade * ( 2.0 * fabs( n ) - 1.0 ); break;
                case CFieldFractal::FRACTAL_HYBRID:
                {
                    const Float64 signal = ( n + s.GetHybridOffset() ) * hybridScale;
                    if ( 0 == o )
                    {
                        values[ i ] = signal * fade;
                        weight[ i ] = signal;
                    }
                    else
                    {
                        if ( weight[ i ] > 1.0 )
                            weight[ i ] = 1.0;
                        values[ i ] += weight[ i ] * signal * fade;
                        weight[ i ] = weight[ i ] * signal;
                    }
                    break;
                }
            }
        }
        if ( CFieldFractal::FRACTAL_HYBRID == s.GetFractal() )
        {
            if ( 0 == o )
                norm += 1.0;
        }
        else
            norm += amp;
        freq *= s.GetLacunarity();
        amp *= s.GetGain();
    }
    // the scale and offset of each kind give about the same spread of values for every kind
    for ( UInt32 i=0; i<count; ++i )
    {
        switch ( s.GetFractal() )
        {
            case CFieldFractal::FRACTAL_HYBRID: values[ i ] = 1.0790 * ( values[ i ] / ( norm > 1.0 ? norm : 1.0 ) - s.GetHybridOffset() - 1.1 ) / 1.8 - 0.0375; break;
            case CFieldFractal::FRACTAL_FBM: values[ i ] = 1.1158 * ( values[ i ] / ( norm > 1e-9 ? norm : 1e-9 ) ) * 2.1 - 0.0401; break;
            case CFieldFractal::FRACTAL_RIDGED: values[ i ] = 1.0736 * ( values[ i ] / ( norm > 1e-9 ? norm : 1e-9 ) - 0.57 ) * 3.0 - 0.0285; break;
            case CFieldFractal::FRACTAL_BILLOW: values[ i ] = 1.1067 * ( values[ i ] / ( norm > 1e-9 ? norm : 1e-9 ) + 0.37 ) * 2.0 + 0.0567; break;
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
