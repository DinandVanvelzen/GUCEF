/*
 *  gucefMATERIAL: the CPU twins of the intrinsics of the material graph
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = MATH::CTMathConstants< Float32 >::Pi();

inline Float32 Frac( Float32 x ) { return x - floorf( x ); }

/** The 3D PCG hash of Jarzynski and Olano, three values per lattice point */
void
Pcg3d( Int32 x, Int32 y, Int32 z, UInt32 out[ 3 ] )
{
    UInt32 vx = (UInt32) x * 1664525u + 1013904223u;
    UInt32 vy = (UInt32) y * 1664525u + 1013904223u;
    UInt32 vz = (UInt32) z * 1664525u + 1013904223u;
    vx += vy * vz; vy += vz * vx; vz += vx * vy;
    vx ^= vx >> 16; vy ^= vy >> 16; vz ^= vz >> 16;
    vx += vy * vz; vy += vz * vx; vz += vx * vy;
    out[ 0 ] = vx; out[ 1 ] = vy; out[ 2 ] = vz;
}

/** A hash as a value in 0 .. 1 */
inline Float32
Unit( UInt32 hash )
{
    return (Float32) ( hash >> 8 ) * ( 1.0f / 16777216.0f );
}

/** The lattice index of a cell, wrapped when the noise tiles */
inline Int32
Wrap( Int32 i, Int32 period )
{
    if ( period <= 0 )
        return i;
    Int32 r = i % period;
    return r < 0 ? r + period : r;
}

inline Float32
Fade( Float32 t, bool quintic )
{
    return quintic ? t * t * t * ( t * ( t * 6.0f - 15.0f ) + 10.0f ) : t * t * ( 3.0f - 2.0f * t );
}

/** The twelve edge gradients of improved Perlin noise */
const Float32 EdgeGradients[ 12 ][ 3 ] =
{
    { 1, 1, 0 }, { -1, 1, 0 }, { 1, -1, 0 }, { -1, -1, 0 },
    { 1, 0, 1 }, { -1, 0, 1 }, { 1, 0, -1 }, { -1, 0, -1 },
    { 0, 1, 1 }, { 0, -1, 1 }, { 0, 1, -1 }, { 0, -1, -1 }
};

/** The gradient of a lattice point: one of the edge gradients, or a unit vector over the sphere */
void
Gradient( Int32 x, Int32 y, Int32 z, bool sphere, Float32 g[ 3 ] )
{
    UInt32 h[ 3 ];
    Pcg3d( x, y, z, h );
    if ( !sphere )
    {
        const UInt32 k = h[ 0 ] % 12u;
        g[ 0 ] = EdgeGradients[ k ][ 0 ]; g[ 1 ] = EdgeGradients[ k ][ 1 ]; g[ 2 ] = EdgeGradients[ k ][ 2 ];
        return;
    }
    const Float32 zz = Unit( h[ 0 ] ) * 2.0f - 1.0f;
    const Float32 phi = Unit( h[ 1 ] ) * 2.0f * Pi;
    const Float32 r = sqrtf( 1.0f - zz * zz );
    g[ 0 ] = r * cosf( phi ); g[ 1 ] = r * sinf( phi ); g[ 2 ] = zz;
}

/** Perlin gradient noise in -1 .. 1 */
Float32
GradientNoise( const Float32 p[ 3 ], bool sphere, bool quintic, Int32 period )
{
    const Float32 fx = floorf( p[ 0 ] ), fy = floorf( p[ 1 ] ), fz = floorf( p[ 2 ] );
    const Int32 ix = (Int32) fx, iy = (Int32) fy, iz = (Int32) fz;
    const Float32 x = p[ 0 ] - fx, y = p[ 1 ] - fy, z = p[ 2 ] - fz;
    const Float32 u = Fade( x, quintic ), v = Fade( y, quintic ), w = Fade( z, quintic );
    Float32 corner[ 8 ];
    for ( UInt32 c=0; c<8; ++c )
    {
        const Int32 dx = c & 1, dy = ( c >> 1 ) & 1, dz = ( c >> 2 ) & 1;
        Float32 g[ 3 ];
        Gradient( Wrap( ix + dx, period ), Wrap( iy + dy, period ), Wrap( iz + dz, period ), sphere, g );
        corner[ c ] = g[ 0 ] * ( x - (Float32) dx ) + g[ 1 ] * ( y - (Float32) dy ) + g[ 2 ] * ( z - (Float32) dz );
    }
    const Float32 x00 = MATH::Lerp< Float32 >( corner[ 0 ], corner[ 1 ], u ), x10 = MATH::Lerp< Float32 >( corner[ 2 ], corner[ 3 ], u );
    const Float32 x01 = MATH::Lerp< Float32 >( corner[ 4 ], corner[ 5 ], u ), x11 = MATH::Lerp< Float32 >( corner[ 6 ], corner[ 7 ], u );
    const Float32 r = MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( x00, x10, v ), MATH::Lerp< Float32 >( x01, x11, v ), w );
    // the largest value of noise with unit gradients in three dimensions is sqrt( 3 ) / 2; the edge gradients stay within -1 .. 1
    const Float32 range = sphere ? 0.8660254f : 1.0f;
    const Float32 scaled = r / range;
    return scaled < -1.0f ? -1.0f : ( scaled > 1.0f ? 1.0f : scaled );
}

/** Value noise in -1 .. 1 */
Float32
ValueNoise( const Float32 p[ 3 ], bool quintic, Int32 period )
{
    const Float32 fx = floorf( p[ 0 ] ), fy = floorf( p[ 1 ] ), fz = floorf( p[ 2 ] );
    const Int32 ix = (Int32) fx, iy = (Int32) fy, iz = (Int32) fz;
    const Float32 u = Fade( p[ 0 ] - fx, quintic ), v = Fade( p[ 1 ] - fy, quintic ), w = Fade( p[ 2 ] - fz, quintic );
    Float32 corner[ 8 ];
    for ( UInt32 c=0; c<8; ++c )
    {
        UInt32 h[ 3 ];
        Pcg3d( Wrap( ix + ( c & 1 ), period ), Wrap( iy + ( ( c >> 1 ) & 1 ), period ), Wrap( iz + ( ( c >> 2 ) & 1 ), period ), h );
        corner[ c ] = Unit( h[ 0 ] ) * 2.0f - 1.0f;
    }
    const Float32 x00 = MATH::Lerp< Float32 >( corner[ 0 ], corner[ 1 ], u ), x10 = MATH::Lerp< Float32 >( corner[ 2 ], corner[ 3 ], u );
    const Float32 x01 = MATH::Lerp< Float32 >( corner[ 4 ], corner[ 5 ], u ), x11 = MATH::Lerp< Float32 >( corner[ 6 ], corner[ 7 ], u );
    return MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( x00, x10, v ), MATH::Lerp< Float32 >( x01, x11, v ), w );
}

/** Worley noise: 1 - 2 * saturate( distance to the nearest feature point ), in -1 .. 1 */
Float32
VoronoiNoise( const Float32 p[ 3 ], Int32 period )
{
    const Float32 fx = floorf( p[ 0 ] ), fy = floorf( p[ 1 ] ), fz = floorf( p[ 2 ] );
    const Int32 ix = (Int32) fx, iy = (Int32) fy, iz = (Int32) fz;
    const Float32 x = p[ 0 ] - fx, y = p[ 1 ] - fy, z = p[ 2 ] - fz;
    Float32 best = 8.0f;
    for ( Int32 dz=-1; dz<=1; ++dz )
        for ( Int32 dy=-1; dy<=1; ++dy )
            for ( Int32 dx=-1; dx<=1; ++dx )
            {
                UInt32 h[ 3 ];
                Pcg3d( Wrap( ix + dx, period ), Wrap( iy + dy, period ), Wrap( iz + dz, period ), h );
                const Float32 ox = (Float32) dx + Unit( h[ 0 ] ) - x;
                const Float32 oy = (Float32) dy + Unit( h[ 1 ] ) - y;
                const Float32 oz = (Float32) dz + Unit( h[ 2 ] ) - z;
                const Float32 d = ox * ox + oy * oy + oz * oz;
                if ( d < best )
                    best = d;
            }
    return 1.0f - 2.0f * MATH::Clamp01< Float32 >( sqrtf( best ) );
}

/** 3D simplex noise (Gustavson), gradients from the lattice hash, in -1 .. 1 */
Float32
SimplexNoise( const Float32 p[ 3 ] )
{
    const Float32 F3 = 1.0f / 3.0f, G3 = 1.0f / 6.0f;
    const Float32 s = ( p[ 0 ] + p[ 1 ] + p[ 2 ] ) * F3;
    const Int32 i = (Int32) floorf( p[ 0 ] + s ), j = (Int32) floorf( p[ 1 ] + s ), k = (Int32) floorf( p[ 2 ] + s );
    const Float32 t = (Float32) ( i + j + k ) * G3;
    const Float32 x0 = p[ 0 ] - ( (Float32) i - t ), y0 = p[ 1 ] - ( (Float32) j - t ), z0 = p[ 2 ] - ( (Float32) k - t );
    Int32 i1, j1, k1, i2, j2, k2;
    if ( x0 >= y0 )
    {
        if ( y0 >= z0 )      { i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 1; k2 = 0; }
        else if ( x0 >= z0 ) { i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 0; k2 = 1; }
        else                 { i1 = 0; j1 = 0; k1 = 1; i2 = 1; j2 = 0; k2 = 1; }
    }
    else
    {
        if ( y0 < z0 )       { i1 = 0; j1 = 0; k1 = 1; i2 = 0; j2 = 1; k2 = 1; }
        else if ( x0 < z0 )  { i1 = 0; j1 = 1; k1 = 0; i2 = 0; j2 = 1; k2 = 1; }
        else                 { i1 = 0; j1 = 1; k1 = 0; i2 = 1; j2 = 1; k2 = 0; }
    }
    const Float32 dx[ 4 ] = { x0, x0 - (Float32) i1 + G3, x0 - (Float32) i2 + 2.0f * G3, x0 - 1.0f + 3.0f * G3 };
    const Float32 dy[ 4 ] = { y0, y0 - (Float32) j1 + G3, y0 - (Float32) j2 + 2.0f * G3, y0 - 1.0f + 3.0f * G3 };
    const Float32 dz[ 4 ] = { z0, z0 - (Float32) k1 + G3, z0 - (Float32) k2 + 2.0f * G3, z0 - 1.0f + 3.0f * G3 };
    const Int32 ox[ 4 ] = { 0, i1, i2, 1 };
    const Int32 oy[ 4 ] = { 0, j1, j2, 1 };
    const Int32 oz[ 4 ] = { 0, k1, k2, 1 };
    Float32 sum = 0.0f;
    for ( UInt32 c=0; c<4; ++c )
    {
        Float32 a = 0.6f - dx[ c ] * dx[ c ] - dy[ c ] * dy[ c ] - dz[ c ] * dz[ c ];
        if ( a > 0.0f )
        {
            Float32 g[ 3 ];
            Gradient( i + ox[ c ], j + oy[ c ], k + oz[ c ], false, g );
            a *= a;
            sum += a * a * ( g[ 0 ] * dx[ c ] + g[ 1 ] * dy[ c ] + g[ 2 ] * dz[ c ] );
        }
    }
    const Float32 r = 32.0f * sum;
    return r < -1.0f ? -1.0f : ( r > 1.0f ? 1.0f : r );
}

/** The Unity hash of a lattice cell: a unit gradient */
void
UnityGradientDirection( Float32 px, Float32 py, Float32& dx, Float32& dy )
{
    px = fmodf( px, 289.0f );
    py = fmodf( py, 289.0f );
    Float32 x = fmodf( ( 34.0f * px + 1.0f ) * px, 289.0f ) + py;
    x = fmodf( ( 34.0f * x + 1.0f ) * x, 289.0f );
    x = Frac( x / 41.0f ) * 2.0f - 1.0f;
    dx = x - floorf( x + 0.5f );
    dy = fabsf( x ) - 0.5f;
    const Float32 length = sqrtf( dx * dx + dy * dy );
    if ( length > 0.0f )
    {
        dx /= length;
        dy /= length;
    }
}

/** The deterministic hash of the Unity nodes: an integer hash of the rounded cell coordinates to 0 .. 1 (Hash_Tchou_2_1 of the Core RP library) */
Float32
UnityIntegerHash( Float32 u, Float32 v )
{
    UInt32 x = (UInt32) (Int32) floorf( u + 0.5f );
    UInt32 y = (UInt32) (Int32) floorf( v + 0.5f );
    y ^= 1103515245U;
    x += y;
    x *= y;
    x ^= x >> 5U;
    x *= 0x27d4eb2dU;
    return (Float32) ( x >> 8U ) * ( 1.0f / 16777215.0f );
}

void
UnityIntegerGradientDirection( Float32 px, Float32 py, Float32& dx, Float32& dy )
{
    const Float32 x = UnityIntegerHash( px, py );
    dx = x - floorf( x + 0.5f );
    dy = fabsf( x ) - 0.5f;
    const Float32 length = sqrtf( dx * dx + dy * dy );
    dx /= length;
    dy /= length;
}

Float32
UnityRandomValue( Float32 u, Float32 v )
{
    return Frac( sinf( u * 12.9898f + v * 78.233f ) * 43758.5453f );
}

Float32
UnityValueNoise( Float32 u, Float32 v )
{
    const Float32 iu = floorf( u ), iv = floorf( v );
    Float32 fu = Frac( u ), fv = Frac( v );
    fu = fu * fu * ( 3.0f - 2.0f * fu );
    fv = fv * fv * ( 3.0f - 2.0f * fv );
    const Float32 r0 = UnityRandomValue( iu, iv );
    const Float32 r1 = UnityRandomValue( iu + 1.0f, iv );
    const Float32 r2 = UnityRandomValue( iu, iv + 1.0f );
    const Float32 r3 = UnityRandomValue( iu + 1.0f, iv + 1.0f );
    const Float32 bottom = ( 1.0f - fu ) * r0 + fu * r1;
    const Float32 top = ( 1.0f - fu ) * r2 + fu * r3;
    return ( 1.0f - fv ) * bottom + fv * top;
}

void
UnityVoronoiVector( Float32 u, Float32 v, Float32 offset, Float32& ox, Float32& oy )
{
    const Float32 a = u * 15.27f + v * 99.41f;
    const Float32 b = u * 47.63f + v * 89.98f;
    const Float32 s0 = Frac( sinf( a ) * 46839.32f );
    const Float32 s1 = Frac( sinf( b ) * 46839.32f );
    ox = sinf( s1 * offset ) * 0.5f + 0.5f;
    oy = cosf( s0 * offset ) * 0.5f + 0.5f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphIntrinsics::SNoiseParameters::SNoiseParameters( void )
    : function( NOISE_GRADIENT )
    , quality( 1 )
    , levels( 1 )
    , scale( 1.0f )
    , turbulence( false )
    , outputMin( 0.0f )
    , outputMax( 1.0f )
    , levelScale( 2.0f )
    , tiling( false )
    , repeatSize( 512.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::UnityGradientNoiseDeterministic( Float32 u, Float32 v, Float32 scale )
{GUCEF_TRACE;

    const Float32 px = u * scale, py = v * scale;
    const Float32 ipx = floorf( px ), ipy = floorf( py );
    Float32 fx = px - ipx, fy = py - ipy;
    Float32 gx, gy;
    UnityIntegerGradientDirection( ipx, ipy, gx, gy );
    const Float32 d00 = gx * fx + gy * fy;
    UnityIntegerGradientDirection( ipx, ipy + 1.0f, gx, gy );
    const Float32 d01 = gx * fx + gy * ( fy - 1.0f );
    UnityIntegerGradientDirection( ipx + 1.0f, ipy, gx, gy );
    const Float32 d10 = gx * ( fx - 1.0f ) + gy * fy;
    UnityIntegerGradientDirection( ipx + 1.0f, ipy + 1.0f, gx, gy );
    const Float32 d11 = gx * ( fx - 1.0f ) + gy * ( fy - 1.0f );
    fx = fx * fx * fx * ( fx * ( fx * 6.0f - 15.0f ) + 10.0f );
    fy = fy * fy * fy * ( fy * ( fy * 6.0f - 15.0f ) + 10.0f );
    return MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( d00, d01, fy ), MATH::Lerp< Float32 >( d10, d11, fy ), fx ) + 0.5f;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::UnitySimpleNoiseDeterministic( Float32 u, Float32 v, Float32 scale )
{GUCEF_TRACE;

    Float32 t = 0.0f;
    Float32 frequency = 1.0f;
    Float32 amplitude = 0.125f;
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float32 pu = u * ( scale / frequency ), pv = v * ( scale / frequency );
        const Float32 iu = floorf( pu ), iv = floorf( pv );
        Float32 fu = Frac( pu ), fv = Frac( pv );
        fu = fu * fu * ( 3.0f - 2.0f * fu );
        fv = fv * fv * ( 3.0f - 2.0f * fv );
        const Float32 bottom = MATH::Lerp< Float32 >( UnityIntegerHash( iu, iv ), UnityIntegerHash( iu + 1.0f, iv ), fu );
        const Float32 top = MATH::Lerp< Float32 >( UnityIntegerHash( iu, iv + 1.0f ), UnityIntegerHash( iu + 1.0f, iv + 1.0f ), fu );
        t += MATH::Lerp< Float32 >( bottom, top, fv ) * amplitude;
        frequency *= 2.0f;
        amplitude *= 2.0f;
    }
    return t;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::UnityGradientNoise( Float32 u, Float32 v, Float32 scale )
{GUCEF_TRACE;

    const Float32 px = u * scale, py = v * scale;
    const Float32 ipx = floorf( px ), ipy = floorf( py );
    Float32 fx = px - ipx, fy = py - ipy;
    Float32 gx, gy;
    UnityGradientDirection( ipx, ipy, gx, gy );
    const Float32 d00 = gx * fx + gy * fy;
    UnityGradientDirection( ipx, ipy + 1.0f, gx, gy );
    const Float32 d01 = gx * fx + gy * ( fy - 1.0f );
    UnityGradientDirection( ipx + 1.0f, ipy, gx, gy );
    const Float32 d10 = gx * ( fx - 1.0f ) + gy * fy;
    UnityGradientDirection( ipx + 1.0f, ipy + 1.0f, gx, gy );
    const Float32 d11 = gx * ( fx - 1.0f ) + gy * ( fy - 1.0f );
    fx = fx * fx * fx * ( fx * ( fx * 6.0f - 15.0f ) + 10.0f );
    fy = fy * fy * fy * ( fy * ( fy * 6.0f - 15.0f ) + 10.0f );
    return MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( d00, d01, fy ), MATH::Lerp< Float32 >( d10, d11, fy ), fx ) + 0.5f;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::UnitySimpleNoise( Float32 u, Float32 v, Float32 scale )
{GUCEF_TRACE;

    Float32 t = 0.0f;
    Float32 frequency = 1.0f;
    Float32 amplitude = 0.125f;
    for ( UInt32 i=0; i<3; ++i )
    {
        t += UnityValueNoise( u * scale / frequency, v * scale / frequency ) * amplitude;
        frequency *= 2.0f;
        amplitude *= 2.0f;
    }
    return t;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::UnityVoronoi( Float32 u, Float32 v, Float32 angleOffset, Float32 cellDensity, Float32& out, Float32& cells )
{GUCEF_TRACE;

    const Float32 pu = u * cellDensity, pv = v * cellDensity;
    const Float32 gu = floorf( pu ), gv = floorf( pv );
    const Float32 fu = pu - gu, fv = pv - gv;
    Float32 bestDistance = 8.0f;
    Float32 bestCell = 0.0f;
    out = 8.0f;
    cells = 0.0f;
    for ( Int32 y=-1; y<=1; ++y )
        for ( Int32 x=-1; x<=1; ++x )
        {
            Float32 ox, oy;
            UnityVoronoiVector( (Float32) x + gu, (Float32) y + gv, angleOffset, ox, oy );
            const Float32 dx = (Float32) x + ox - fu, dy = (Float32) y + oy - fv;
            const Float32 d = sqrtf( dx * dx + dy * dy );
            if ( d < bestDistance )
            {
                bestDistance = d;
                bestCell = ox;
                out = d;
                cells = bestCell;
            }
        }
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::DitherThreshold( Float32 pixelX, Float32 pixelY )
{GUCEF_TRACE;

    static const Float32 thresholds[ 16 ] =
    {
        1.0f / 17.0f, 9.0f / 17.0f, 3.0f / 17.0f, 11.0f / 17.0f,
        13.0f / 17.0f, 5.0f / 17.0f, 15.0f / 17.0f, 7.0f / 17.0f,
        4.0f / 17.0f, 12.0f / 17.0f, 2.0f / 17.0f, 10.0f / 17.0f,
        16.0f / 17.0f, 8.0f / 17.0f, 14.0f / 17.0f, 6.0f / 17.0f
    };
    const UInt32 x = pixelX > 0.0f ? (UInt32) pixelX : 0u;
    const UInt32 y = pixelY > 0.0f ? (UInt32) pixelY : 0u;
    return thresholds[ ( x % 4u ) * 4u + ( y % 4u ) ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::BlackBody( Float32 kelvin, Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    const Float32 T = kelvin < 1000.0f ? 1000.0f : ( kelvin > 15000.0f ? 15000.0f : kelvin );
    const Float32 u = ( 0.860117757f + 1.54118254e-4f * T + 1.28641212e-7f * T * T ) / ( 1.0f + 8.42420235e-4f * T + 7.08145163e-7f * T * T );
    const Float32 v = ( 0.317398726f + 4.22806245e-5f * T + 4.20481691e-8f * T * T ) / ( 1.0f - 2.89741816e-5f * T + 1.61456053e-7f * T * T );
    const Float32 d = 2.0f * u - 8.0f * v + 4.0f;
    const Float32 x = 3.0f * u / d, y = 2.0f * v / d;
    const Float32 X = x / y, Y = 1.0f, Z = ( 1.0f - x - y ) / y;
    const Float32 r = 3.2404542f * X - 1.5371385f * Y - 0.4985314f * Z;
    const Float32 g = -0.9692660f * X + 1.8760108f * Y + 0.0415560f * Z;
    const Float32 b = 0.0556434f * X - 0.2040259f * Y + 1.0572252f * Z;
    rgb[ 0 ] = r > 0.0f ? r : 0.0f;
    rgb[ 1 ] = g > 0.0f ? g : 0.0f;
    rgb[ 2 ] = b > 0.0f ? b : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::SphereMask( const Float32* a, const Float32* b, UInt32 width, Float32 radius, Float32 hardness )
{GUCEF_TRACE;

    Float32 sum = 0.0f;
    for ( UInt32 i=0; i<width; ++i )
        sum += ( a[ i ] - b[ i ] ) * ( a[ i ] - b[ i ] );
    const Float32 distance = sqrtf( sum );
    const Float32 soft = 1.0f - hardness;
    return MATH::Clamp01< Float32 >( ( 1.0f - distance / radius ) / ( soft > 1e-5f ? soft : 1e-5f ) );
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::Fresnel( Float32 exponent, Float32 baseReflect, const Float32 normal[ 3 ], const Float32 view[ 3 ] )
{GUCEF_TRACE;

    const Float32 d = normal[ 0 ] * view[ 0 ] + normal[ 1 ] * view[ 1 ] + normal[ 2 ] * view[ 2 ];
    return baseReflect + ( 1.0f - baseReflect ) * powf( 1.0f - MATH::Clamp01< Float32 >( d ), exponent > 0.0f ? exponent : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::HueShift( const Float32 rgb[ 3 ], Float32 turns, Float32 out[ 3 ] )
{GUCEF_TRACE;

    const Float32 angle = turns * 2.0f * Pi;
    const Float32 c = cosf( angle ), s = sinf( angle );
    const Float32 k = 0.57735027f;
    const Float32 dot = k * ( rgb[ 0 ] + rgb[ 1 ] + rgb[ 2 ] );
    // k x rgb with k = ( 1, 1, 1 ) / sqrt( 3 )
    const Float32 cx = k * ( rgb[ 2 ] - rgb[ 1 ] );
    const Float32 cy = k * ( rgb[ 0 ] - rgb[ 2 ] );
    const Float32 cz = k * ( rgb[ 1 ] - rgb[ 0 ] );
    const Float32 r = rgb[ 0 ] * c + cx * s + k * dot * ( 1.0f - c );
    const Float32 g = rgb[ 1 ] * c + cy * s + k * dot * ( 1.0f - c );
    const Float32 b = rgb[ 2 ] * c + cz * s + k * dot * ( 1.0f - c );
    out[ 0 ] = r; out[ 1 ] = g; out[ 2 ] = b;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::ConvertColourSpace( const Float32 in[ 3 ], EColourSpace from, EColourSpace to, Float32 out[ 3 ] )
{GUCEF_TRACE;

    Float32 c[ 3 ] = { in[ 0 ], in[ 1 ], in[ 2 ] };
    if ( from == to )
    {
        out[ 0 ] = c[ 0 ]; out[ 1 ] = c[ 1 ]; out[ 2 ] = c[ 2 ];
        return;
    }

    // to gamma encoded RGB
    if ( SPACE_LINEAR == from )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 lo = c[ i ] * 12.92f;
            const Float32 hi = powf( fmaxf( fabsf( c[ i ] ), 1.192e-7f ), 1.0f / 2.4f ) * 1.055f - 0.055f;
            c[ i ] = c[ i ] <= 0.0031308f ? lo : hi;
        }
    }
    else
    if ( SPACE_HSV == from )
    {
        const Float32 K[ 4 ] = { 1.0f, 2.0f / 3.0f, 1.0f / 3.0f, 3.0f };
        Float32 rgb[ 3 ];
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 P = fabsf( Frac( c[ 0 ] + K[ i ] ) * 6.0f - K[ 3 ] );
            rgb[ i ] = c[ 2 ] * MATH::Lerp< Float32 >( K[ 0 ], MATH::Clamp01< Float32 >( P - K[ 0 ] ), c[ 1 ] );
        }
        c[ 0 ] = rgb[ 0 ]; c[ 1 ] = rgb[ 1 ]; c[ 2 ] = rgb[ 2 ];
    }

    // from gamma encoded RGB to the target
    if ( SPACE_LINEAR == to )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 lo = c[ i ] / 12.92f;
            const Float32 hi = powf( fmaxf( fabsf( ( c[ i ] + 0.055f ) / 1.055f ), 1.192e-7f ), 2.4f );
            c[ i ] = c[ i ] <= 0.04045f ? lo : hi;
        }
    }
    else
    if ( SPACE_HSV == to )
    {
        const Float32 r = c[ 0 ], g = c[ 1 ], b = c[ 2 ];
        // K = ( 0, -1/3, 2/3, -1 ); P = lerp( ( b, g, K.w, K.z ), ( g, b, K.x, K.y ), step( b, g ) )
        const bool gb = g >= b;
        const Float32 P[ 4 ] = { gb ? g : b, gb ? b : g, gb ? 0.0f : -1.0f, gb ? -1.0f / 3.0f : 2.0f / 3.0f };
        // Q = lerp( ( P.x, P.y, P.w, r ), ( r, P.y, P.z, P.x ), step( P.x, r ) )
        const bool rp = r >= P[ 0 ];
        const Float32 Q[ 4 ] = { rp ? r : P[ 0 ], P[ 1 ], rp ? P[ 2 ] : P[ 3 ], rp ? P[ 0 ] : r };
        const Float32 D = Q[ 0 ] - fminf( Q[ 3 ], Q[ 1 ] );
        const Float32 E = 1e-10f;
        c[ 0 ] = fabsf( Q[ 2 ] + ( Q[ 3 ] - Q[ 1 ] ) / ( 6.0f * D + E ) );
        c[ 1 ] = D / ( Q[ 0 ] + E );
        c[ 2 ] = Q[ 0 ];
    }
    out[ 0 ] = c[ 0 ]; out[ 1 ] = c[ 1 ]; out[ 2 ] = c[ 2 ];
}

/*-------------------------------------------------------------------------*/

Float32
CMaterialGraphIntrinsics::Noise( const Float32 position[ 3 ], const SNoiseParameters& parameters )
{GUCEF_TRACE;

    const UInt32 levels = parameters.levels < 1 ? 1 : parameters.levels;
    const bool quintic = parameters.quality > 0 && NOISE_FASTGRADIENT != parameters.function;
    Int32 period = 0;
    if ( parameters.tiling && parameters.repeatSize >= 1.0f )
        period = (Int32) ( parameters.repeatSize + 0.5f );

    Float32 sum = 0.0f;
    Float32 amplitude = 1.0f;
    Float32 amplitudeSum = 0.0f;
    Float32 frequency = parameters.scale;
    for ( UInt32 level=0; level<levels; ++level )
    {
        const Float32 p[ 3 ] = { position[ 0 ] * frequency, position[ 1 ] * frequency, position[ 2 ] * frequency };
        Float32 n = 0.0f;
        switch ( parameters.function )
        {
            case NOISE_SIMPLEX : n = SimplexNoise( p ); break;
            case NOISE_PERLINGRADIENT : n = GradientNoise( p, true, quintic, period ); break;
            case NOISE_FASTGRADIENT : n = GradientNoise( p, false, false, period ); break;
            case NOISE_GRADIENT : n = GradientNoise( p, false, quintic, period ); break;
            case NOISE_VALUE : n = ValueNoise( p, quintic, period ); break;
            case NOISE_VORONOI : n = VoronoiNoise( p, period ); break;
        }
        if ( parameters.turbulence )
            n = fabsf( n );
        sum += n * amplitude;
        amplitudeSum += amplitude;
        amplitude *= 0.5f;
        frequency *= parameters.levelScale;
    }
    sum /= amplitudeSum;
    const Float32 t = parameters.turbulence ? sum : sum * 0.5f + 0.5f;
    return parameters.outputMin + t * ( parameters.outputMax - parameters.outputMin );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::RotateAboutAxis( const Float32 axis[ 3 ], Float32 angle, const Float32 pivot[ 3 ], const Float32 position[ 3 ], Float32 out[ 3 ] )
{GUCEF_TRACE;

    const Float32 rel[ 3 ] = { position[ 0 ] - pivot[ 0 ], position[ 1 ] - pivot[ 1 ], position[ 2 ] - pivot[ 2 ] };
    const Float32 along = axis[ 0 ] * rel[ 0 ] + axis[ 1 ] * rel[ 1 ] + axis[ 2 ] * rel[ 2 ];
    // the part of the position in the plane of the rotation, and the direction a quarter turn on
    const Float32 u[ 3 ] = { rel[ 0 ] - axis[ 0 ] * along, rel[ 1 ] - axis[ 1 ] * along, rel[ 2 ] - axis[ 2 ] * along };
    const Float32 w[ 3 ] = { axis[ 1 ] * u[ 2 ] - axis[ 2 ] * u[ 1 ], axis[ 2 ] * u[ 0 ] - axis[ 0 ] * u[ 2 ], axis[ 0 ] * u[ 1 ] - axis[ 1 ] * u[ 0 ] };
    const Float32 c = cosf( angle ), s = sinf( angle );
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = u[ i ] * c + w[ i ] * s - u[ i ];
}

/*-------------------------------------------------------------------------*/

namespace {

const Float32 TreeWindTwoPi = 6.283185307179586f;
const Float32 TreeWindLargestAngle = 1.5f;

Float32
TreeWindWave( Float32 cycles )
{
    const Float32 f = ( cycles - floorf( cycles ) ) * TreeWindTwoPi;
    return 0.7f * sinf( f ) + 0.3f * sinf( f * 2.0f + 1.0f );
}

void
TurnInWind( const Float32 axis[ 3 ], Float32 angle, const Float32 pivot[ 3 ], Float32 position[ 3 ] )
{
    const Float32 limited = angle < -TreeWindLargestAngle ? -TreeWindLargestAngle : ( angle > TreeWindLargestAngle ? TreeWindLargestAngle : angle );
    Float32 offset[ 3 ];
    CMaterialGraphIntrinsics::RotateAboutAxis( axis, limited, pivot, position, offset );
    for ( UInt32 i=0; i<3; ++i )
        position[ i ] += offset[ i ];
}

/** The unit vector of 'v'; 0 for a vector without a length. The length */
Float32
TreeWindNormalise( const Float32 v[ 3 ], Float32 out[ 3 ] )
{
    const Float32 length = sqrtf( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] );
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = length > 0.0f ? v[ i ] / length : 0.0f;
    return length;
}

}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphIntrinsics::TreeWind( const Float32 position[ 3 ], const Float32 normal[ 3 ], const Float32 wind[ 4 ], Float32 time, const Float32 blocks[ MaxTreeWindBlocks ][ 4 ], Float32 out[ 3 ] )
{GUCEF_TRACE;

    const Float32 root[ 3 ] = { 0.0f, 0.0f, 0.0f };
    const Float32* trunk = blocks[ 0 ];
    const Float32* trunkSwing = blocks[ 1 ];
    const Float32* leaf = blocks[ 6 ];
    const Float32* air = blocks[ 7 ];

    Float32 gust = 1.0f + air[ 2 ] * TreeWindWave( air[ 1 ] * time );
    if ( gust < 0.0f )
        gust = 0.0f;
    Float32 strength = ( wind[ 3 ] > 0.0f ? wind[ 3 ] : 0.0f ) * gust;
    if ( air[ 0 ] > 0.0f )
        strength = air[ 0 ] * ( 1.0f - expf( -strength / air[ 0 ] ) );

    Float32 direction[ 3 ], up[ 3 ], axis[ 3 ];
    TreeWindNormalise( wind, direction );
    const Float32 height = TreeWindNormalise( trunk, up );
    const Float32 across[ 3 ] = { up[ 1 ] * direction[ 2 ] - up[ 2 ] * direction[ 1 ], up[ 2 ] * direction[ 0 ] - up[ 0 ] * direction[ 2 ], up[ 0 ] * direction[ 1 ] - up[ 1 ] * direction[ 0 ] };
    const bool isTurning = TreeWindNormalise( across, axis ) > 1e-5f;

    const Float32 along = position[ 0 ] * direction[ 0 ] + position[ 1 ] * direction[ 1 ] + position[ 2 ] * direction[ 2 ];
    const Float32 flutter = leaf[ 0 ] * strength * TreeWindWave( leaf[ 1 ] * time + leaf[ 2 ] + leaf[ 3 ] * along );
    Float32 moved[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        moved[ i ] = position[ i ] + normal[ i ] * flutter;

    if ( isTurning )
    {
        for ( UInt32 b=4; b>=2; b-=2 )
        {
            const Float32* swing = blocks[ b + 1 ];
            TurnInWind( axis, blocks[ b ][ 3 ] * strength * ( swing[ 1 ] + ( 1.0f - swing[ 1 ] ) * TreeWindWave( swing[ 0 ] * time + swing[ 2 ] ) ), blocks[ b ], moved );
        }
        Float32 h = ( moved[ 0 ] * up[ 0 ] + moved[ 1 ] * up[ 1 ] + moved[ 2 ] * up[ 2 ] ) / height;
        if ( h < 0.0f )
            h = 0.0f;
        const Float32 bend = powf( h, trunkSwing[ 3 ] > 0.0f ? trunkSwing[ 3 ] : 2.0f );
        TurnInWind( axis, trunk[ 3 ] * strength * ( 1.0f - trunkSwing[ 1 ] + trunkSwing[ 1 ] * TreeWindWave( trunkSwing[ 0 ] * time + trunkSwing[ 2 ] ) ) * bend, root, moved );
    }
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = moved[ i ] - position[ i ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
