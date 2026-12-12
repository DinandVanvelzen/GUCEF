/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#include "gucefIMAGE_CCubemapPrefilter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.14159265358979323846;

typedef CCubemapPrefilter::TFloatVector TFloatVector;
typedef CCubemapPrefilter::TLevel TLevel;

/** One mip of the source pyramid: faces of size x size RGBA texels */
struct SPyramidLevel
{
    UInt32 size;
    TFloatVector faces[ 6 ];
};
typedef GUCEF::vector< SPyramidLevel > TPyramid;

/** A sample of the lobe in tangent space: direction, its N.L weight and the fractional pyramid level to read */
struct SLobeSample
{
    Float64 x, y, z;
    Float64 weight;
    Float64 lod;
};
typedef GUCEF::vector< SLobeSample > TLobeSamples;

/*-------------------------------------------------------------------------*/

UInt32
GetSide( UInt32 size, UInt32 level )
{GUCEF_TRACE;

    const UInt32 side = level >= 32 ? 0 : ( size >> level );
    return side > 0 ? side : 1;
}

/*-------------------------------------------------------------------------*/

/** The van der Corput radical inverse in base 2 of i */
Float64
RadicalInverse( UInt32 i )
{GUCEF_TRACE;

    i = ( i << 16 ) | ( i >> 16 );
    i = ( ( i & 0x55555555 ) << 1 ) | ( ( i & 0xAAAAAAAA ) >> 1 );
    i = ( ( i & 0x33333333 ) << 2 ) | ( ( i & 0xCCCCCCCC ) >> 2 );
    i = ( ( i & 0x0F0F0F0F ) << 4 ) | ( ( i & 0xF0F0F0F0 ) >> 4 );
    i = ( ( i & 0x00FF00FF ) << 8 ) | ( ( i & 0xFF00FF00 ) >> 8 );
    return (Float64) i / 4294967296.0;
}

/*-------------------------------------------------------------------------*/

/** The face and the texture coordinates ( 0 ... 1, v downwards ) the direction hits */
void
GetFaceCoordinates( Float64 x, Float64 y, Float64 z, UInt32& face, Float64& s, Float64& t )
{GUCEF_TRACE;

    const Float64 ax = fabs( x ), ay = fabs( y ), az = fabs( z );
    Float64 u, v;
    if ( ax >= ay && ax >= az )
    {
        if ( x > 0.0 ) { face = 0; u = -z / ax; v = -y / ax; }
        else           { face = 1; u = z / ax;  v = -y / ax; }
    }
    else
    if ( ay >= az )
    {
        if ( y > 0.0 ) { face = 2; u = x / ay; v = z / ay; }
        else           { face = 3; u = x / ay; v = -z / ay; }
    }
    else
    {
        if ( z > 0.0 ) { face = 4; u = x / az;  v = -y / az; }
        else           { face = 5; u = -x / az; v = -y / az; }
    }
    s = ( u + 1.0 ) * 0.5;
    t = ( v + 1.0 ) * 0.5;
}

/*-------------------------------------------------------------------------*/

/** Bilinear lookup of a face in texel space with the edges clamped */
void
SampleFace( const TFloatVector& face, UInt32 size, Float64 s, Float64 t, Float64 ( &rgba )[ 4 ] )
{GUCEF_TRACE;

    const Float64 fx = s * size - 0.5;
    const Float64 fy = t * size - 0.5;
    Float64 x0f = floor( fx );
    Float64 y0f = floor( fy );
    const Float64 wx = fx - x0f;
    const Float64 wy = fy - y0f;
    const Int64 limit = (Int64) size - 1;
    Int64 x0 = (Int64) x0f, y0 = (Int64) y0f;
    Int64 x1 = x0 + 1, y1 = y0 + 1;
    x0 = x0 < 0 ? 0 : ( x0 > limit ? limit : x0 );
    x1 = x1 < 0 ? 0 : ( x1 > limit ? limit : x1 );
    y0 = y0 < 0 ? 0 : ( y0 > limit ? limit : y0 );
    y1 = y1 < 0 ? 0 : ( y1 > limit ? limit : y1 );

    const Float32* p00 = &face[ (size_t) ( ( y0 * size + x0 ) * 4 ) ];
    const Float32* p10 = &face[ (size_t) ( ( y0 * size + x1 ) * 4 ) ];
    const Float32* p01 = &face[ (size_t) ( ( y1 * size + x0 ) * 4 ) ];
    const Float32* p11 = &face[ (size_t) ( ( y1 * size + x1 ) * 4 ) ];
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float64 top = p00[ c ] * ( 1.0 - wx ) + p10[ c ] * wx;
        const Float64 bottom = p01[ c ] * ( 1.0 - wx ) + p11[ c ] * wx;
        rgba[ c ] = top * ( 1.0 - wy ) + bottom * wy;
    }
}

/*-------------------------------------------------------------------------*/

/** Trilinear lookup of the pyramid in a direction at the fractional level 'lod' */
void
SamplePyramid( const TPyramid& pyramid, Float64 x, Float64 y, Float64 z, Float64 lod, Float64 ( &rgba )[ 4 ] )
{GUCEF_TRACE;

    UInt32 face = 0;
    Float64 s = 0, t = 0;
    GetFaceCoordinates( x, y, z, face, s, t );

    const Float64 maxLevel = (Float64) ( pyramid.size() - 1 );
    if ( lod < 0.0 ) lod = 0.0;
    if ( lod > maxLevel ) lod = maxLevel;
    const UInt32 lower = (UInt32) lod;
    const UInt32 upper = lower + 1 < pyramid.size() ? lower + 1 : lower;
    const Float64 blend = lod - (Float64) lower;

    SampleFace( pyramid[ lower ].faces[ face ], pyramid[ lower ].size, s, t, rgba );
    if ( upper != lower && blend > 0.0 )
    {
        Float64 other[ 4 ];
        SampleFace( pyramid[ upper ].faces[ face ], pyramid[ upper ].size, s, t, other );
        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] = rgba[ c ] * ( 1.0 - blend ) + other[ c ] * blend;
    }
}

/*-------------------------------------------------------------------------*/

/** Box filtered pyramid down to 1x1 */
void
BuildPyramid( const Float32* const ( &faces )[ 6 ], UInt32 size, TPyramid& pyramid )
{GUCEF_TRACE;

    const UInt32 levelCount = CCubemapPrefilter::GetMipCount( size );
    pyramid.resize( levelCount );
    pyramid[ 0 ].size = size;
    for ( UInt32 f=0; f<6; ++f )
        pyramid[ 0 ].faces[ f ].assign( faces[ f ], faces[ f ] + (size_t) size * size * 4 );

    for ( UInt32 level=1; level<levelCount; ++level )
    {
        const SPyramidLevel& source = pyramid[ level - 1 ];
        SPyramidLevel& target = pyramid[ level ];
        target.size = GetSide( size, level );
        const UInt32 sourceLimit = source.size - 1;
        for ( UInt32 f=0; f<6; ++f )
        {
            target.faces[ f ].resize( (size_t) target.size * target.size * 4 );
            for ( UInt32 y=0; y<target.size; ++y )
            {
                for ( UInt32 x=0; x<target.size; ++x )
                {
                    const UInt32 x0 = x * 2 > sourceLimit ? sourceLimit : x * 2;
                    const UInt32 x1 = x0 + 1 > sourceLimit ? sourceLimit : x0 + 1;
                    const UInt32 y0 = y * 2 > sourceLimit ? sourceLimit : y * 2;
                    const UInt32 y1 = y0 + 1 > sourceLimit ? sourceLimit : y0 + 1;
                    for ( UInt32 c=0; c<4; ++c )
                    {
                        const Float64 sum = (Float64) source.faces[ f ][ ( y0 * source.size + x0 ) * 4 + c ] +
                                            source.faces[ f ][ ( y0 * source.size + x1 ) * 4 + c ] +
                                            source.faces[ f ][ ( y1 * source.size + x0 ) * 4 + c ] +
                                            source.faces[ f ][ ( y1 * source.size + x1 ) * 4 + c ];
                        target.faces[ f ][ ( y * target.size + x ) * 4 + c ] = (Float32) ( sum * 0.25 );
                    }
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The samples of the GGX lobe for N = V = R in tangent space (N is +Z): for each of the Hammersley points the half
 *  vector H, the light direction L = 2 ( V.H ) H - V, the weight N.L and the pyramid level of the solid angle one
 *  sample stands for against the solid angle of a texel of the source.
 */
void
BuildLobeSamples( Float64 alpha, UInt32 sampleCount, UInt32 sourceSize, TLobeSamples& samples )
{GUCEF_TRACE;

    samples.clear();
    const Float64 a2 = alpha * alpha;
    const Float64 texelSolidAngle = 4.0 * Pi / ( 6.0 * (Float64) sourceSize * (Float64) sourceSize );
    for ( UInt32 i=0; i<sampleCount; ++i )
    {
        const Float64 e1 = ( (Float64) i + 0.5 ) / (Float64) sampleCount;
        const Float64 e2 = RadicalInverse( i );
        const Float64 phi = 2.0 * Pi * e2;
        const Float64 cosTheta = sqrt( ( 1.0 - e1 ) / ( 1.0 + ( a2 - 1.0 ) * e1 ) );
        const Float64 sinTheta = sqrt( 1.0 - cosTheta * cosTheta );
        const Float64 hx = sinTheta * cos( phi );
        const Float64 hy = sinTheta * sin( phi );
        const Float64 hz = cosTheta;

        // V = N = ( 0, 0, 1 ): L = 2 ( V.H ) H - V
        SLobeSample sample;
        sample.x = 2.0 * hz * hx;
        sample.y = 2.0 * hz * hy;
        sample.z = 2.0 * hz * hz - 1.0;
        if ( sample.z <= 0.0 )
            continue;
        sample.weight = sample.z;

        // pdf( L ) = D( H ) ( N.H ) / ( 4 V.H ) = D( H ) / 4 for N = V
        const Float64 denominator = hz * hz * ( a2 - 1.0 ) + 1.0;
        const Float64 d = a2 / ( Pi * denominator * denominator );
        const Float64 pdf = d * 0.25;
        const Float64 sampleSolidAngle = 1.0 / ( (Float64) sampleCount * pdf + 1e-12 );
        Float64 lod = 0.5 * log( sampleSolidAngle / texelSolidAngle ) / log( 2.0 ) + 1.0;
        if ( lod < 0.0 )
            lod = 0.0;
        sample.lod = lod;
        samples.push_back( sample );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCubemapPrefilter::CCubemapPrefilter( TConvention convention ,
                                      UInt32 sampleCount     )
    : m_convention( convention )
    , m_sampleCount( sampleCount > 0 ? sampleCount : 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCubemapPrefilter::~CCubemapPrefilter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCubemapPrefilter::SetConvention( TConvention convention )
{GUCEF_TRACE;

    m_convention = convention;
}

/*-------------------------------------------------------------------------*/

CCubemapPrefilter::TConvention
CCubemapPrefilter::GetConvention( void ) const
{GUCEF_TRACE;

    return m_convention;
}

/*-------------------------------------------------------------------------*/

void
CCubemapPrefilter::SetSampleCount( UInt32 sampleCount )
{GUCEF_TRACE;

    m_sampleCount = sampleCount > 0 ? sampleCount : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CCubemapPrefilter::GetSampleCount( void ) const
{GUCEF_TRACE;

    return m_sampleCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CCubemapPrefilter::GetMipCount( UInt32 size )
{GUCEF_TRACE;

    UInt32 count = 0;
    while ( size > 0 )
    {
        ++count;
        size >>= 1;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

Float32
CCubemapPrefilter::GetRoughnessOfMip( TConvention convention, UInt32 mip, UInt32 mipCount )
{GUCEF_TRACE;

    if ( 0 == mip || 0 == mipCount )
        return 0.0f;

    Float64 roughness = 1.0;
    switch ( convention )
    {
        case CONVENTION_UNREAL :
        {
            // mip = mipCount - 2 + 1.2 log2( roughness )
            roughness = pow( 2.0, ( (Float64) mip - ( (Float64) mipCount - 2.0 ) ) / 1.2 );
            break;
        }
        case CONVENTION_UNITY :
        {
            // mip / 6 = r ( 1.7 - 0.7 r ): the smaller root of 0.7 r^2 - 1.7 r + t = 0
            const Float64 t = (Float64) mip / 6.0;
            roughness = t >= 1.0 ? 1.0 : ( 1.7 - sqrt( 2.89 - 2.8 * t ) ) / 1.4;
            break;
        }
        case CONVENTION_FILAMENT :
        {
            // mip / ( mipCount - 1 ) = r ( 2 - r )
            const Float64 last = (Float64) ( mipCount > 1 ? mipCount - 1 : 1 );
            const Float64 t = (Float64) mip / last;
            roughness = t >= 1.0 ? 1.0 : 1.0 - sqrt( 1.0 - t );
            break;
        }
    }
    if ( roughness > 1.0 )
        roughness = 1.0;
    if ( roughness < 0.0 )
        roughness = 0.0;
    return (Float32) roughness;
}

/*-------------------------------------------------------------------------*/

void
CCubemapPrefilter::GetTexelDirection( UInt32 face, UInt32 x, UInt32 y, UInt32 size, Float32 ( &direction )[ 3 ] )
{GUCEF_TRACE;

    const Float64 u = 2.0 * ( (Float64) x + 0.5 ) / (Float64) size - 1.0;
    const Float64 v = 2.0 * ( (Float64) y + 0.5 ) / (Float64) size - 1.0;
    Float64 d[ 3 ];
    switch ( face )
    {
        case 0 : d[ 0 ] = 1.0;  d[ 1 ] = -v;  d[ 2 ] = -u;  break;
        case 1 : d[ 0 ] = -1.0; d[ 1 ] = -v;  d[ 2 ] = u;   break;
        case 2 : d[ 0 ] = u;    d[ 1 ] = 1.0; d[ 2 ] = v;   break;
        case 3 : d[ 0 ] = u;    d[ 1 ] = -1.0; d[ 2 ] = -v; break;
        case 4 : d[ 0 ] = u;    d[ 1 ] = -v;  d[ 2 ] = 1.0; break;
        default : d[ 0 ] = -u;  d[ 1 ] = -v;  d[ 2 ] = -1.0; break;
    }
    direction[ 0 ] = (Float32) d[ 0 ];
    direction[ 1 ] = (Float32) d[ 1 ];
    direction[ 2 ] = (Float32) d[ 2 ];
}

/*-------------------------------------------------------------------------*/

bool
CCubemapPrefilter::Prefilter( const Float32* const ( &faces )[ 6 ] ,
                              UInt32 size                          ,
                              TLevelVector& levels                 ) const
{GUCEF_TRACE;

    if ( 0 == size )
        return false;
    for ( UInt32 f=0; f<6; ++f )
        if ( GUCEF_NULL == faces[ f ] )
            return false;

    TPyramid pyramid;
    BuildPyramid( faces, size, pyramid );

    const UInt32 mipCount = GetMipCount( size );
    TLevelVector result( mipCount );

    // mip 0 is the input
    result[ 0 ].size = size;
    for ( UInt32 f=0; f<6; ++f )
        result[ 0 ].faces[ f ].assign( faces[ f ], faces[ f ] + (size_t) size * size * 4 );

    TLobeSamples samples;
    for ( UInt32 mip=1; mip<mipCount; ++mip )
    {
        TLevel& target = result[ mip ];
        target.size = GetSide( size, mip );
        const Float32 roughness = GetRoughnessOfMip( m_convention, mip, mipCount );
        const Float64 alpha = (Float64) roughness * roughness;

        // a mirror like lobe is the pyramid mip itself
        const bool isMirror = alpha < 1e-6;
        if ( !isMirror )
            BuildLobeSamples( alpha, m_sampleCount, size, samples );

        for ( UInt32 f=0; f<6; ++f )
        {
            target.faces[ f ].resize( (size_t) target.size * target.size * 4 );
            for ( UInt32 y=0; y<target.size; ++y )
            {
                for ( UInt32 x=0; x<target.size; ++x )
                {
                    Float32 direction[ 3 ];
                    GetTexelDirection( f, x, y, target.size, direction );
                    const Float64 length = sqrt( (Float64) direction[ 0 ] * direction[ 0 ] + (Float64) direction[ 1 ] * direction[ 1 ] + (Float64) direction[ 2 ] * direction[ 2 ] );
                    const Float64 nx = direction[ 0 ] / length;
                    const Float64 ny = direction[ 1 ] / length;
                    const Float64 nz = direction[ 2 ] / length;

                    Float64 sum[ 4 ] = { 0, 0, 0, 0 };
                    Float64 weightSum = 0.0;
                    if ( isMirror )
                    {
                        SamplePyramid( pyramid, nx, ny, nz, (Float64) mip, sum );
                        weightSum = 1.0;
                    }
                    else
                    {
                        // tangent frame of N
                        const Float64 upx = fabs( nz ) < 0.999 ? 0.0 : 1.0;
                        const Float64 upy = 0.0;
                        const Float64 upz = fabs( nz ) < 0.999 ? 1.0 : 0.0;
                        Float64 tx = upy * nz - upz * ny;
                        Float64 ty = upz * nx - upx * nz;
                        Float64 tz = upx * ny - upy * nx;
                        const Float64 tl = sqrt( tx * tx + ty * ty + tz * tz );
                        tx /= tl; ty /= tl; tz /= tl;
                        const Float64 bx = ny * tz - nz * ty;
                        const Float64 by = nz * tx - nx * tz;
                        const Float64 bz = nx * ty - ny * tx;

                        for ( size_t i=0; i<samples.size(); ++i )
                        {
                            const SLobeSample& sample = samples[ i ];
                            const Float64 lx = tx * sample.x + bx * sample.y + nx * sample.z;
                            const Float64 ly = ty * sample.x + by * sample.y + ny * sample.z;
                            const Float64 lz = tz * sample.x + bz * sample.y + nz * sample.z;
                            Float64 rgba[ 4 ];
                            SamplePyramid( pyramid, lx, ly, lz, sample.lod, rgba );
                            for ( UInt32 c=0; c<4; ++c )
                                sum[ c ] += rgba[ c ] * sample.weight;
                            weightSum += sample.weight;
                        }
                    }
                    Float32* out = &target.faces[ f ][ (size_t) ( y * target.size + x ) * 4 ];
                    for ( UInt32 c=0; c<4; ++c )
                        out[ c ] = weightSum > 0.0 ? (Float32) ( sum[ c ] / weightSum ) : 0.0f;
                }
            }
        }
    }
    levels.swap( result );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
