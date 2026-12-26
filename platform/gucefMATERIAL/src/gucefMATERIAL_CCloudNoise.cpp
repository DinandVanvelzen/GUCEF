/*
 *  gucefMATERIAL: the noise volumes of the volumetric clouds, made on the CPU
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

#ifndef GUCEF_MATERIAL_CCLOUDNOISE_H
#include "gucefMATERIAL_CCloudNoise.h"
#define GUCEF_MATERIAL_CCLOUDNOISE_H
#endif /* GUCEF_MATERIAL_CCLOUDNOISE_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CCloudNoise::DefaultShapeSize;
const UInt32 CCloudNoise::DefaultDetailSize;

/*-------------------------------------------------------------------------*/

namespace {

/** An integer hash of a lattice point and a seed: the same on every machine */
inline UInt32
HashPoint( Int32 x, Int32 y, Int32 z, UInt32 seed )
{
    UInt32 h = seed ^ ( (UInt32) x * 0x8da6b343u ) ^ ( (UInt32) y * 0xd8163841u ) ^ ( (UInt32) z * 0xcb1ab31fu );
    h ^= h >> 16;
    h *= 0x7feb352du;
    h ^= h >> 15;
    h *= 0x846ca68bu;
    h ^= h >> 16;
    return h;
}

inline Float32
HashToUnit( UInt32 h )
{
    return (Float32) ( h >> 8 ) * ( 1.0f / 16777216.0f );
}

inline Int32
Wrap( Int32 value, Int32 period )
{
    const Int32 r = value % period;
    return r < 0 ? r + period : r;
}

inline Float32
Fade( Float32 t )
{
    return t * t * t * ( t * ( t * 6.0f - 15.0f ) + 10.0f );
}

inline Float32
Mix( Float32 a, Float32 b, Float32 t )
{
    return a + ( b - a ) * t;
}

inline Float32
Saturate( Float32 v )
{
    return v < 0.0f ? 0.0f : ( v > 1.0f ? 1.0f : v );
}

/** The gradient of the lattice point: one of the 12 edge directions of a cube */
inline Float32
GradientDot( UInt32 hash, Float32 x, Float32 y, Float32 z )
{
    switch ( hash % 12 )
    {
        case 0:  return  x + y;
        case 1:  return -x + y;
        case 2:  return  x - y;
        case 3:  return -x - y;
        case 4:  return  x + z;
        case 5:  return -x + z;
        case 6:  return  x - z;
        case 7:  return -x - z;
        case 8:  return  y + z;
        case 9:  return -y + z;
        case 10: return  y - z;
        default: return -y - z;
    }
}

/** Gradient noise on a lattice of 'period' cells per side that repeats with that period; the range is about [-1, 1] */
Float32
PeriodicPerlin( Float32 x, Float32 y, Float32 z, Int32 period, UInt32 seed )
{
    const Int32 ix = (Int32) ::floorf( x ), iy = (Int32) ::floorf( y ), iz = (Int32) ::floorf( z );
    const Float32 fx = x - (Float32) ix, fy = y - (Float32) iy, fz = z - (Float32) iz;
    const Float32 u = Fade( fx ), v = Fade( fy ), w = Fade( fz );
    const Int32 x0 = Wrap( ix, period ), x1 = Wrap( ix + 1, period );
    const Int32 y0 = Wrap( iy, period ), y1 = Wrap( iy + 1, period );
    const Int32 z0 = Wrap( iz, period ), z1 = Wrap( iz + 1, period );
    const Float32 c000 = GradientDot( HashPoint( x0, y0, z0, seed ), fx, fy, fz );
    const Float32 c100 = GradientDot( HashPoint( x1, y0, z0, seed ), fx - 1.0f, fy, fz );
    const Float32 c010 = GradientDot( HashPoint( x0, y1, z0, seed ), fx, fy - 1.0f, fz );
    const Float32 c110 = GradientDot( HashPoint( x1, y1, z0, seed ), fx - 1.0f, fy - 1.0f, fz );
    const Float32 c001 = GradientDot( HashPoint( x0, y0, z1, seed ), fx, fy, fz - 1.0f );
    const Float32 c101 = GradientDot( HashPoint( x1, y0, z1, seed ), fx - 1.0f, fy, fz - 1.0f );
    const Float32 c011 = GradientDot( HashPoint( x0, y1, z1, seed ), fx, fy - 1.0f, fz - 1.0f );
    const Float32 c111 = GradientDot( HashPoint( x1, y1, z1, seed ), fx - 1.0f, fy - 1.0f, fz - 1.0f );
    const Float32 xy0 = Mix( Mix( c000, c100, u ), Mix( c010, c110, u ), v );
    const Float32 xy1 = Mix( Mix( c001, c101, u ), Mix( c011, c111, u ), v );
    return Mix( xy0, xy1, w );
}

/** The jittered feature points of a periodic cell grid, computed once per grid */
class CWorleyGrid
{
    public:

    CWorleyGrid( Int32 cells, UInt32 seed )
        : m_cells( cells )
        , m_points( (size_t) cells * cells * cells * 3 )
    {
        for ( Int32 z=0; z<cells; ++z )
        {
            for ( Int32 y=0; y<cells; ++y )
            {
                for ( Int32 x=0; x<cells; ++x )
                {
                    const size_t index = ( ( (size_t) z * cells + y ) * cells + x ) * 3;
                    m_points[ index + 0 ] = HashToUnit( HashPoint( x, y, z, seed ^ 0x68bc21ebu ) );
                    m_points[ index + 1 ] = HashToUnit( HashPoint( x, y, z, seed ^ 0x02e5be93u ) );
                    m_points[ index + 2 ] = HashToUnit( HashPoint( x, y, z, seed ^ 0x967a889bu ) );
                }
            }
        }
    }

    /** One minus the distance to the closest feature point, the distance in units of a cell: high at the points, so billowy; x, y and z in cells */
    Float32 Billow( Float32 x, Float32 y, Float32 z ) const
    {
        const Int32 ix = (Int32) ::floorf( x ), iy = (Int32) ::floorf( y ), iz = (Int32) ::floorf( z );
        Float32 best = 4.0f;
        for ( Int32 dz=-1; dz<=1; ++dz )
        {
            for ( Int32 dy=-1; dy<=1; ++dy )
            {
                for ( Int32 dx=-1; dx<=1; ++dx )
                {
                    const Int32 cx = ix + dx, cy = iy + dy, cz = iz + dz;
                    const size_t index = ( ( (size_t) Wrap( cz, m_cells ) * m_cells + Wrap( cy, m_cells ) ) * m_cells + Wrap( cx, m_cells ) ) * 3;
                    const Float32 px = (Float32) cx + m_points[ index + 0 ] - x;
                    const Float32 py = (Float32) cy + m_points[ index + 1 ] - y;
                    const Float32 pz = (Float32) cz + m_points[ index + 2 ] - z;
                    const Float32 d2 = px * px + py * py + pz * pz;
                    if ( d2 < best )
                        best = d2;
                }
            }
        }
        return Saturate( 1.0f - ::sqrtf( best ) );
    }

    Int32 GetCells( void ) const { return m_cells; }

    private:

    Int32 m_cells;
    GUCEF::vector< Float32 > m_points;
};

/** A weighted sum of three Worley octaves ( 0.625, 0.25, 0.125 ) */
inline Float32
WorleyFbm( Float32 a, Float32 b, Float32 c )
{
    return 0.625f * a + 0.25f * b + 0.125f * c;
}

bool
CheckVolumeSize( UInt32 size, CORE::CString& problem )
{GUCEF_TRACE;

    if ( size < 1 )
    {
        problem = "the volume needs at least 1 texel per side";
        return false;
    }
    const UInt64 count = (UInt64) size * size * size * 4;
    if ( count > (UInt64) ( (size_t) -1 ) / 2 )
    {
        problem = "the volume is too large for the address space";
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

bool
CCloudNoise::GenerateShapeVolume( UInt32 seed, UInt32 size, TByteVector& texels, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckVolumeSize( size, problem ) )
        return false;

    // Worley grids of 4 to 64 cells per side feed the Worley octaves, Perlin octaves of 4, 8 and 16 cells the Perlin part
    CWorleyGrid grid4( 4, seed + 1 ), grid8( 8, seed + 2 ), grid16( 16, seed + 3 ), grid32( 32, seed + 4 ), grid64( 64, seed + 5 );
    const UInt32 perlinSeed = seed ^ 0x5bd1e995u;

    TByteVector result;
    result.resize( (size_t) size * size * size * 4 );
    const Float32 inverseSize = 1.0f / (Float32) size;
    size_t index = 0;
    for ( UInt32 z=0; z<size; ++z )
    {
        const Float32 pz = ( (Float32) z + 0.5f ) * inverseSize;
        for ( UInt32 y=0; y<size; ++y )
        {
            const Float32 py = ( (Float32) y + 0.5f ) * inverseSize;
            for ( UInt32 x=0; x<size; ++x )
            {
                const Float32 px = ( (Float32) x + 0.5f ) * inverseSize;

                const Float32 w4 = grid4.Billow( px * 4.0f, py * 4.0f, pz * 4.0f );
                const Float32 w8 = grid8.Billow( px * 8.0f, py * 8.0f, pz * 8.0f );
                const Float32 w16 = grid16.Billow( px * 16.0f, py * 16.0f, pz * 16.0f );
                const Float32 w32 = grid32.Billow( px * 32.0f, py * 32.0f, pz * 32.0f );
                const Float32 w64 = grid64.Billow( px * 64.0f, py * 64.0f, pz * 64.0f );

                const Float32 perlin = 0.5f * PeriodicPerlin( px * 4.0f, py * 4.0f, pz * 4.0f, 4, perlinSeed ) +
                                       0.25f * PeriodicPerlin( px * 8.0f, py * 8.0f, pz * 8.0f, 8, perlinSeed + 1 ) +
                                       0.125f * PeriodicPerlin( px * 16.0f, py * 16.0f, pz * 16.0f, 16, perlinSeed + 2 );
                const Float32 perlinUnit = Saturate( 0.5f + 0.5f * perlin / 0.875f );

                const Float32 low = WorleyFbm( w4, w8, w16 );
                result[ index++ ] = MATH::NormalizedToByte( 0.5f * ( perlinUnit + low ) );
                result[ index++ ] = MATH::NormalizedToByte( low );
                result[ index++ ] = MATH::NormalizedToByte( WorleyFbm( w8, w16, w32 ) );
                result[ index++ ] = MATH::NormalizedToByte( WorleyFbm( w16, w32, w64 ) );
            }
        }
    }
    texels.swap( result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCloudNoise::GenerateDetailVolume( UInt32 seed, UInt32 size, TByteVector& texels, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckVolumeSize( size, problem ) )
        return false;

    // four channels of three Worley octaves each: ( 2, 4, 8 ), ( 3, 6, 12 ), ( 4, 8, 16 ) and ( 5, 10, 20 ) cells per side
    CWorleyGrid grids[ 12 ] = {
        CWorleyGrid( 2, seed + 11 ), CWorleyGrid( 4, seed + 12 ), CWorleyGrid( 8, seed + 13 ),
        CWorleyGrid( 3, seed + 21 ), CWorleyGrid( 6, seed + 22 ), CWorleyGrid( 12, seed + 23 ),
        CWorleyGrid( 4, seed + 31 ), CWorleyGrid( 8, seed + 32 ), CWorleyGrid( 16, seed + 33 ),
        CWorleyGrid( 5, seed + 41 ), CWorleyGrid( 10, seed + 42 ), CWorleyGrid( 20, seed + 43 ) };

    TByteVector result;
    result.resize( (size_t) size * size * size * 4 );
    const Float32 inverseSize = 1.0f / (Float32) size;
    size_t index = 0;
    for ( UInt32 z=0; z<size; ++z )
    {
        const Float32 pz = ( (Float32) z + 0.5f ) * inverseSize;
        for ( UInt32 y=0; y<size; ++y )
        {
            const Float32 py = ( (Float32) y + 0.5f ) * inverseSize;
            for ( UInt32 x=0; x<size; ++x )
            {
                const Float32 px = ( (Float32) x + 0.5f ) * inverseSize;
                for ( UInt32 channel=0; channel<4; ++channel )
                {
                    const CWorleyGrid& a = grids[ channel * 3 + 0 ];
                    const CWorleyGrid& b = grids[ channel * 3 + 1 ];
                    const CWorleyGrid& c = grids[ channel * 3 + 2 ];
                    const Float32 fa = (Float32) a.GetCells(), fb = (Float32) b.GetCells(), fc = (Float32) c.GetCells();
                    result[ index++ ] = MATH::NormalizedToByte( WorleyFbm( a.Billow( px * fa, py * fa, pz * fa ),
                                                           b.Billow( px * fb, py * fb, pz * fb ),
                                                           c.Billow( px * fc, py * fc, pz * fc ) ) );
                }
            }
        }
    }
    texels.swap( result );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
