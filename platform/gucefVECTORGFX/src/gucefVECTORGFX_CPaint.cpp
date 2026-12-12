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
#include <string.h>

#include "gucefVECTORGFX_CPaint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The ordered dither pattern of 4 x 4 (a Bayer matrix), values 0 .. 15 */
const UInt8 Bayer4[ 16 ] = { 0, 8, 2, 10,
                             12, 4, 14, 6,
                             3, 11, 1, 9,
                             15, 7, 13, 5 };

/** A hash of a lattice point and a seed: integer arithmetic only, so the noise is the same on every machine */
UInt32
LatticeHash( Int32 x, Int32 y, UInt32 seed )
{
    UInt32 h = (UInt32) x * 0x8da6b343u ^ (UInt32) y * 0xd8163841u ^ seed * 0xcb1ab31fu;
    h ^= h >> 16;
    h *= 0x7feb352du;
    h ^= h >> 15;
    h *= 0x846ca68bu;
    h ^= h >> 16;
    return h;
}

/** Value noise: the lattice values 0 .. 1 mixed bilinearly with smoothstep weights */
Float64
ValueNoise( Float64 x, Float64 y, UInt32 seed )
{
    const Float64 fx = floor( x ), fy = floor( y );
    const Int32 ix = (Int32) fx, iy = (Int32) fy;
    Float64 tx = x - fx, ty = y - fy;
    tx = tx * tx * ( 3.0 - 2.0 * tx );
    ty = ty * ty * ( 3.0 - 2.0 * ty );
    const Float64 scale = 1.0 / 16777215.0;
    const Float64 v00 = (Float64) ( LatticeHash( ix, iy, seed ) & 0xffffffu ) * scale;
    const Float64 v10 = (Float64) ( LatticeHash( ix + 1, iy, seed ) & 0xffffffu ) * scale;
    const Float64 v01 = (Float64) ( LatticeHash( ix, iy + 1, seed ) & 0xffffffu ) * scale;
    const Float64 v11 = (Float64) ( LatticeHash( ix + 1, iy + 1, seed ) & 0xffffffu ) * scale;
    const Float64 top = v00 + ( v10 - v00 ) * tx, bottom = v01 + ( v11 - v01 ) * tx;
    return top + ( bottom - top ) * ty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPaint::CPaint( void )
    : m_kind( PAINT_SOLID )         ,
      m_colour()                    ,
      m_gradient()                  ,
      m_spread( SPREAD_PAD )        ,
      m_paintToUser()               ,
      m_opacity( 1.0f )             ,
      m_dithering( true )           ,
      m_x0( 0.0 ), m_y0( 0.0 ), m_x1( 1.0 ), m_y1( 0.0 ) ,
      m_radius( 1.0 )               ,
      m_focalX( 0.0 ), m_focalY( 0.0 ) ,
      m_noiseSeed( 0 )              ,
      m_noiseScale( 1.0 )           ,
      m_noiseOctaves( 1 )           ,
      m_noisePersistence( 0.5 )     ,
      m_deviceToPaint()             ,
      m_invertible( true )          ,
      m_table()                     ,
      m_tableValid( false )         ,
      m_tableOpacity( 1.0f )
{GUCEF_TRACE;

    m_solid[ 0 ] = m_solid[ 1 ] = m_solid[ 2 ] = 0;
    m_solid[ 3 ] = 255;
}

/*-------------------------------------------------------------------------*/

CPaint::CPaint( const SRgba8& colour )
    : m_kind( PAINT_SOLID )         ,
      m_colour( colour )            ,
      m_gradient()                  ,
      m_spread( SPREAD_PAD )        ,
      m_paintToUser()               ,
      m_opacity( 1.0f )             ,
      m_dithering( true )           ,
      m_x0( 0.0 ), m_y0( 0.0 ), m_x1( 1.0 ), m_y1( 0.0 ) ,
      m_radius( 1.0 )               ,
      m_focalX( 0.0 ), m_focalY( 0.0 ) ,
      m_noiseSeed( 0 )              ,
      m_noiseScale( 1.0 )           ,
      m_noiseOctaves( 1 )           ,
      m_noisePersistence( 0.5 )     ,
      m_deviceToPaint()             ,
      m_invertible( true )          ,
      m_table()                     ,
      m_tableValid( false )         ,
      m_tableOpacity( 1.0f )
{GUCEF_TRACE;

    m_solid[ 0 ] = m_solid[ 1 ] = m_solid[ 2 ] = 0;
    m_solid[ 3 ] = 255;
}

/*-------------------------------------------------------------------------*/

CPaint::CPaint( const CPaint& src )
    : m_kind( src.m_kind )                   ,
      m_colour( src.m_colour )               ,
      m_gradient( src.m_gradient )           ,
      m_spread( src.m_spread )               ,
      m_paintToUser( src.m_paintToUser )     ,
      m_opacity( src.m_opacity )             ,
      m_dithering( src.m_dithering )         ,
      m_x0( src.m_x0 ), m_y0( src.m_y0 ), m_x1( src.m_x1 ), m_y1( src.m_y1 ) ,
      m_radius( src.m_radius )               ,
      m_focalX( src.m_focalX ), m_focalY( src.m_focalY ) ,
      m_noiseSeed( src.m_noiseSeed )         ,
      m_noiseScale( src.m_noiseScale )       ,
      m_noiseOctaves( src.m_noiseOctaves )   ,
      m_noisePersistence( src.m_noisePersistence ) ,
      m_deviceToPaint( src.m_deviceToPaint ) ,
      m_invertible( src.m_invertible )       ,
      m_table( src.m_table )                 ,
      m_tableValid( src.m_tableValid )       ,
      m_tableOpacity( src.m_tableOpacity )
{GUCEF_TRACE;

    memcpy( m_solid, src.m_solid, 4 );
}

/*-------------------------------------------------------------------------*/

CPaint::~CPaint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPaint&
CPaint::operator=( const CPaint& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_kind = src.m_kind;
        m_colour = src.m_colour;
        m_gradient = src.m_gradient;
        m_spread = src.m_spread;
        m_paintToUser = src.m_paintToUser;
        m_opacity = src.m_opacity;
        m_dithering = src.m_dithering;
        m_x0 = src.m_x0; m_y0 = src.m_y0; m_x1 = src.m_x1; m_y1 = src.m_y1;
        m_radius = src.m_radius;
        m_focalX = src.m_focalX; m_focalY = src.m_focalY;
        m_noiseSeed = src.m_noiseSeed;
        m_noiseScale = src.m_noiseScale;
        m_noiseOctaves = src.m_noiseOctaves;
        m_noisePersistence = src.m_noisePersistence;
        m_deviceToPaint = src.m_deviceToPaint;
        m_invertible = src.m_invertible;
        m_table = src.m_table;
        m_tableValid = src.m_tableValid;
        m_tableOpacity = src.m_tableOpacity;
        memcpy( m_solid, src.m_solid, 4 );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CPaint::SetSolid( const SRgba8& colour )
{
    m_kind = PAINT_SOLID;
    m_colour = colour;
}

/*-------------------------------------------------------------------------*/

void
CPaint::SetLinearGradient( Float64 x0, Float64 y0, Float64 x1, Float64 y1 )
{
    m_kind = PAINT_LINEAR_GRADIENT;
    m_x0 = x0; m_y0 = y0; m_x1 = x1; m_y1 = y1;
}

/*-------------------------------------------------------------------------*/

void
CPaint::SetRadialGradient( Float64 cx, Float64 cy, Float64 radius, Float64 fx, Float64 fy )
{
    m_kind = PAINT_RADIAL_GRADIENT;
    m_x0 = cx; m_y0 = cy;
    m_radius = radius > 0.0 ? radius : 1.0;
    // the focal point stays inside the circle (just: on the circle the gradient is not defined)
    const Float64 dx = fx - cx, dy = fy - cy;
    const Float64 distance = sqrt( dx * dx + dy * dy );
    const Float64 limit = m_radius * 0.999;
    if ( distance > limit )
    {
        fx = cx + dx / distance * limit;
        fy = cy + dy / distance * limit;
    }
    m_focalX = fx; m_focalY = fy;
}

/*-------------------------------------------------------------------------*/

void
CPaint::SetNoise( UInt32 seed, Float64 scale, UInt32 octaves, Float64 persistence )
{
    m_kind = PAINT_NOISE;
    m_noiseSeed = seed;
    m_noiseScale = scale > 1e-9 ? scale : 1e-9;
    m_noiseOctaves = octaves < 1 ? 1 : ( octaves > 8 ? 8 : octaves );
    m_noisePersistence = persistence < 0.0 ? 0.0 : ( persistence > 1.0 ? 1.0 : persistence );
}

/*-------------------------------------------------------------------------*/

Float64
CPaint::NoiseAt( Float64 px, Float64 py ) const
{
    Float64 sum = 0.0, amplitude = 1.0, total = 0.0, frequency = 1.0 / m_noiseScale;
    for ( UInt32 o=0; o<m_noiseOctaves; ++o )
    {
        sum += amplitude * ValueNoise( px * frequency, py * frequency, m_noiseSeed + o * 131u );
        total += amplitude;
        amplitude *= m_noisePersistence;
        frequency *= 2.0;
    }
    const Float64 v = total > 0.0 ? sum / total : 0.0;
    return v < 0.0 ? 0.0 : ( v > 1.0 ? 1.0 : v );
}

/*-------------------------------------------------------------------------*/

TPaintKind CPaint::GetKind( void ) const { return m_kind; }
SRgba8 CPaint::GetSolidColour( void ) const { return m_colour; }
const CGradient& CPaint::GetGradient( void ) const { return m_gradient; }

CGradient&
CPaint::GetGradient( void )
{
    m_tableValid = false;       // the caller may change the stops
    return m_gradient;
}

void CPaint::SetSpread( TSpreadMode spread ) { m_spread = spread; }
TSpreadMode CPaint::GetSpread( void ) const { return m_spread; }
void CPaint::SetPaintTransform( const CAffine2D& paintToUser ) { m_paintToUser = paintToUser; }
void CPaint::SetOpacity( Float32 opacity ) { m_opacity = opacity < 0.0f ? 0.0f : ( opacity > 1.0f ? 1.0f : opacity ); }
Float32 CPaint::GetOpacity( void ) const { return m_opacity; }
void CPaint::SetDithering( bool dithering ) { m_dithering = dithering; }
bool CPaint::IsDithering( void ) const { return m_dithering; }

/*-------------------------------------------------------------------------*/

void
CPaint::Prepare( const CAffine2D& userToDevice ) const
{GUCEF_TRACE;

    if ( PAINT_SOLID == m_kind )
    {
        const Float32 alpha = (Float32) m_colour.a / 255.0f * m_opacity;
        m_solid[ 3 ] = (UInt8) ( alpha * 255.0f + 0.5f );
        m_solid[ 0 ] = (UInt8) ( (Float32) m_colour.r * alpha + 0.5f );
        m_solid[ 1 ] = (UInt8) ( (Float32) m_colour.g * alpha + 0.5f );
        m_solid[ 2 ] = (UInt8) ( (Float32) m_colour.b * alpha + 0.5f );
        return;
    }
    const CAffine2D paintToDevice = userToDevice.Multiply( m_paintToUser );
    m_invertible = paintToDevice.Invert( m_deviceToPaint );
    if ( !m_tableValid || m_tableOpacity != m_opacity || m_table.size() != (size_t) CGradient::TableSize() * 4 )
    {
        m_table.resize( (size_t) CGradient::TableSize() * 4 );
        m_gradient.BuildTable( &m_table[ 0 ], m_opacity );
        m_tableValid = true;
        m_tableOpacity = m_opacity;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CPaint::OffsetAt( Float64 px, Float64 py ) const
{
    Float64 t;
    if ( PAINT_NOISE == m_kind )
        return NoiseAt( px, py );
    if ( PAINT_LINEAR_GRADIENT == m_kind )
    {
        const Float64 dx = m_x1 - m_x0, dy = m_y1 - m_y0;
        const Float64 length2 = dx * dx + dy * dy;
        t = length2 > 0.0 ? ( ( px - m_x0 ) * dx + ( py - m_y0 ) * dy ) / length2 : 0.0;
    }
    else
    {
        // the point on the circle that the ray from the focal point through the pixel reaches: the offset is the distance of the pixel as a part of it
        const Float64 dx = px - m_focalX, dy = py - m_focalY;
        const Float64 a = dx * dx + dy * dy;
        if ( a <= 0.0 )
            return 0.0;
        const Float64 fx = m_focalX - m_x0, fy = m_focalY - m_y0;
        const Float64 b = 2.0 * ( fx * dx + fy * dy );
        const Float64 c = fx * fx + fy * fy - m_radius * m_radius;
        const Float64 discriminant = b * b - 4.0 * a * c;
        const Float64 s = ( -b + sqrt( discriminant > 0.0 ? discriminant : 0.0 ) ) / ( 2.0 * a );
        t = s > 0.0 ? 1.0 / s : 0.0;
    }
    if ( t != t )
        return 0.0;
    switch ( m_spread )
    {
        case SPREAD_REPEAT :
        {
            return t - floor( t );
        }
        case SPREAD_REFLECT :
        {
            const Float64 u = fabs( t ) - 2.0 * floor( fabs( t ) * 0.5 );
            return u > 1.0 ? 2.0 - u : u;
        }
        default :
        {
            return t < 0.0 ? 0.0 : ( t > 1.0 ? 1.0 : t );
        }
    }
}

/*-------------------------------------------------------------------------*/

SRgba8
CPaint::ColourAt( Float64 deviceX, Float64 deviceY ) const
{GUCEF_TRACE;

    if ( PAINT_SOLID == m_kind )
        return SRgba8( m_solid[ 0 ], m_solid[ 1 ], m_solid[ 2 ], m_solid[ 3 ] );
    if ( !m_invertible || m_table.empty() )
        return SRgba8( 0, 0, 0, 0 );
    Float64 px, py;
    m_deviceToPaint.Apply( deviceX, deviceY, px, py );
    const Float64 t = OffsetAt( px, py );
    const UInt32 last = CGradient::TableSize() - 1;
    const UInt16* entry = &m_table[ 0 ] + (size_t) (UInt32) ( t * (Float64) last + 0.5 ) * 4;
    UInt32 v[ 4 ];
    for ( UInt32 c=0; c<4; ++c )
    {
        v[ c ] = ( (UInt32) entry[ c ] + 128 ) / 257;
        if ( v[ c ] > 255 ) v[ c ] = 255;
    }
    for ( UInt32 c=0; c<3; ++c )
        if ( v[ c ] > v[ 3 ] ) v[ c ] = v[ 3 ];
    return SRgba8( (UInt8) v[ 0 ], (UInt8) v[ 1 ], (UInt8) v[ 2 ], (UInt8) v[ 3 ] );
}

/*-------------------------------------------------------------------------*/

void
CPaint::FillRow( UInt8* rgba, Int32 deviceX, Int32 deviceY, UInt32 count ) const
{GUCEF_TRACE;

    if ( PAINT_SOLID == m_kind )
    {
        for ( UInt32 i=0; i<count; ++i )
            memcpy( rgba + (size_t) i * 4, m_solid, 4 );
        return;
    }
    if ( !m_invertible || m_table.empty() )
    {
        memset( rgba, 0, (size_t) count * 4 );
        return;
    }
    const UInt32 last = CGradient::TableSize() - 1;
    const UInt16* table = &m_table[ 0 ];
    for ( UInt32 i=0; i<count; ++i )
    {
        const Int32 x = deviceX + (Int32) i;
        Float64 px, py;
        m_deviceToPaint.Apply( (Float64) x + 0.5, (Float64) deviceY + 0.5, px, py );
        const Float64 t = OffsetAt( px, py );
        const UInt16* entry = table + (size_t) (UInt32) ( t * (Float64) last + 0.5 ) * 4;
        // 16 bit to 8 bit: the plain rounding, or with the threshold of the pattern at this device position
        const UInt32 threshold = m_dithering ? ( (UInt32) Bayer4[ ( ( (UInt32) deviceY & 3 ) << 2 ) | ( (UInt32) x & 3 ) ] * 257 + 128 ) / 16 : 128;
        UInt32 v[ 4 ];
        for ( UInt32 c=0; c<4; ++c )
        {
            v[ c ] = ( (UInt32) entry[ c ] + threshold ) / 257;
            if ( v[ c ] > 255 ) v[ c ] = 255;
        }
        // premultiplied: no colour above alpha
        for ( UInt32 c=0; c<3; ++c )
            if ( v[ c ] > v[ 3 ] ) v[ c ] = v[ 3 ];
        UInt8* out = rgba + (size_t) i * 4;
        out[ 0 ] = (UInt8) v[ 0 ]; out[ 1 ] = (UInt8) v[ 1 ]; out[ 2 ] = (UInt8) v[ 2 ]; out[ 3 ] = (UInt8) v[ 3 ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
