/*
 *  gucefMATH: GUCEF module providing math: scalar, vector, matrix and numeric classes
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

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#define GUCEF_MATH_PACKINGFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <limits>

#ifndef GUCEF_MATH_MACROS_H
#include "gucefMATH_macros.h"
#define GUCEF_MATH_MACROS_H
#endif /* GUCEF_MATH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Scalar packing of normalised values into 8 and 16 bit integers, with the conversion rules of Vulkan and
 *  Direct3D. The functions are templates over the floating point kind, the arithmetic is done in Float64 so every
 *  code survives a round trip through Float32. A NaN packs to 0. All functions are realtime safe.
 */

/*-------------------------------------------------------------------------*/

/** Rounds to the nearest integer, ties to the even integer. The input is within +-2^32 */
GUCEF_MATH_FORCE_INLINE Float64
PackingRoundHalfEven( Float64 value ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 floored = floor( value );
    Float64 fraction = value - floored;
    if ( fraction < 0.5 )
        return floored;
    if ( fraction > 0.5 )
        return floored + 1.0;
    // tie: the even neighbour
    return ( fmod( floored, 2.0 ) == 0.0 ) ? floored : floored + 1.0;
}

/*-------------------------------------------------------------------------*/

/** Clamps to [0, 1] and packs as round( x * 255 ) */
template< typename T >
GUCEF_MATH_FORCE_INLINE UInt8
PackUnorm8( const T& value ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) value;
    if ( !( x > 0.0 ) ) return 0;          // also NaN
    if ( x >= 1.0 ) return 255;
    return (UInt8) PackingRoundHalfEven( x * 255.0 );
}

/*-------------------------------------------------------------------------*/

/** Clamps to [0, 1] and packs as round( x * 65535 ) */
template< typename T >
GUCEF_MATH_FORCE_INLINE UInt16
PackUnorm16( const T& value ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) value;
    if ( !( x > 0.0 ) ) return 0;
    if ( x >= 1.0 ) return 65535;
    return (UInt16) PackingRoundHalfEven( x * 65535.0 );
}

/*-------------------------------------------------------------------------*/

/** code / 255 */
template< typename T >
GUCEF_MATH_FORCE_INLINE T
UnpackUnorm8( UInt8 code ) GUCEF_MATH_REALTIME_CONTEXT
{
    return (T) ( (Float64) code / 255.0 );
}

/*-------------------------------------------------------------------------*/

/** code / 65535 */
template< typename T >
GUCEF_MATH_FORCE_INLINE T
UnpackUnorm16( UInt16 code ) GUCEF_MATH_REALTIME_CONTEXT
{
    return (T) ( (Float64) code / 65535.0 );
}

/*-------------------------------------------------------------------------*/

/** Clamps to [-1, 1] and packs as round( x * 127 ); the code -128 is never produced */
template< typename T >
GUCEF_MATH_FORCE_INLINE Int8
PackSnorm8( const T& value ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) value;
    if ( x != x ) return 0;
    if ( x <= -1.0 ) return -127;
    if ( x >= 1.0 ) return 127;
    return (Int8) PackingRoundHalfEven( x * 127.0 );
}

/*-------------------------------------------------------------------------*/

/** Clamps to [-1, 1] and packs as round( x * 32767 ); the code -32768 is never produced */
template< typename T >
GUCEF_MATH_FORCE_INLINE Int16
PackSnorm16( const T& value ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) value;
    if ( x != x ) return 0;
    if ( x <= -1.0 ) return -32767;
    if ( x >= 1.0 ) return 32767;
    return (Int16) PackingRoundHalfEven( x * 32767.0 );
}

/*-------------------------------------------------------------------------*/

/** max( code / 127, -1 ): the code -128 decodes to -1 as well */
template< typename T >
GUCEF_MATH_FORCE_INLINE T
UnpackSnorm8( Int8 code ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) code / 127.0;
    return (T) ( x < -1.0 ? -1.0 : x );
}

/*-------------------------------------------------------------------------*/

/** max( code / 32767, -1 ): the code -32768 decodes to -1 as well */
template< typename T >
GUCEF_MATH_FORCE_INLINE T
UnpackSnorm16( Int16 code ) GUCEF_MATH_REALTIME_CONTEXT
{
    Float64 x = (Float64) code / 32767.0;
    return (T) ( x < -1.0 ? -1.0 : x );
}

/*-------------------------------------------------------------------------*/

/**
 *  The value of an unsigned small float of the packed formats of Direct3D, Vulkan and OpenGL (B10G11R11_UFLOAT,
 *  R11F_G11F_B10F): 5 exponent bits (bias 15) above 'mantissaBits' mantissa bits (6 for 11 bit, 5 for 10 bit floats),
 *  in the low bits of 'code'. Exponent 0 is denormal, exponent 31 infinity (mantissa 0) or NaN.
 */
template< typename T >
GUCEF_MATH_FORCE_INLINE T
UnpackUnsignedSmallFloat( UInt32 code, UInt32 mantissaBits ) GUCEF_MATH_REALTIME_CONTEXT
{
    const UInt32 mantissaMask = ( (UInt32) 1 << mantissaBits ) - 1;
    const UInt32 mantissa = code & mantissaMask;
    const UInt32 exponent = ( code >> mantissaBits ) & 31;
    const Float64 fraction = (Float64) mantissa / (Float64) ( (UInt32) 1 << mantissaBits );
    if ( 0 == exponent )
        return (T) ( fraction / 16384.0 );                                        /* 2^-14 * fraction */
    if ( 31 == exponent )
    {
        return (T) ( 0 == mantissa ? std::numeric_limits< Float64 >::infinity()
                                    : std::numeric_limits< Float64 >::quiet_NaN() );
    }
    Float64 scale = 1.0;
    for ( Int32 e = (Int32) exponent - 15; e > 0; --e )
        scale *= 2.0;
    for ( Int32 e = (Int32) exponent - 15; e < 0; ++e )
        scale *= 0.5;
    return (T) ( ( 1.0 + fraction ) * scale );
}

/*-------------------------------------------------------------------------*/

/**
 *  The red, green and blue of a packed 32 bit R11G11B10 float word (DXGI_FORMAT_R11G11B10_FLOAT,
 *  VK_FORMAT_B10G11R11_UFLOAT_PACK32, GL_R11F_G11F_B10F): red in bits 0-10, green in bits 11-21, blue in bits 22-31
 */
template< typename T >
GUCEF_MATH_FORCE_INLINE void
UnpackR11G11B10Float( UInt32 word, T rgb[ 3 ] ) GUCEF_MATH_REALTIME_CONTEXT
{
    rgb[ 0 ] = UnpackUnsignedSmallFloat< T >( word & 0x7FF, 6 );
    rgb[ 1 ] = UnpackUnsignedSmallFloat< T >( ( word >> 11 ) & 0x7FF, 6 );
    rgb[ 2 ] = UnpackUnsignedSmallFloat< T >( ( word >> 22 ) & 0x3FF, 5 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The code of the unsigned small float nearest to 'value', with 5 exponent bits and the given number of mantissa bits.
 *  Values below 0 and not a number give 0, values beyond the range the largest finite code
 */
template< typename T >
GUCEF_MATH_FORCE_INLINE UInt32
PackUnsignedSmallFloat( T value, UInt32 mantissaBits ) GUCEF_MATH_REALTIME_CONTEXT
{
    const UInt32 steps = (UInt32) 1 << mantissaBits;
    const UInt32 largest = ( (UInt32) 30 << mantissaBits ) | ( steps - 1 );
    if ( !( value > (T) 0 ) )
        return 0;
    Float64 scaled = (Float64) value;
    if ( scaled >= 65536.0 )
        return largest;
    if ( scaled * 16384.0 < 1.0 )
        return (UInt32) ( scaled * 16384.0 * (Float64) steps + 0.5 );             /* a mantissa that rounds up gives exponent 1 */
    UInt32 exponent = 15;
    for ( ; scaled >= 2.0; ++exponent )
        scaled *= 0.5;
    for ( ; scaled < 1.0; --exponent )
        scaled *= 2.0;
    const UInt32 code = ( exponent << mantissaBits ) + (UInt32) ( ( scaled - 1.0 ) * (Float64) steps + 0.5 );
    return code > largest ? largest : code;
}

/*-------------------------------------------------------------------------*/

/** The packed 32 bit R11G11B10 float word nearest to a red, green and blue, see UnpackR11G11B10Float() and PackUnsignedSmallFloat() */
template< typename T >
GUCEF_MATH_FORCE_INLINE UInt32
PackR11G11B10Float( const T rgb[ 3 ] ) GUCEF_MATH_REALTIME_CONTEXT
{
    return PackUnsignedSmallFloat< T >( rgb[ 0 ], 6 ) | ( PackUnsignedSmallFloat< T >( rgb[ 1 ], 6 ) << 11 ) |
           ( PackUnsignedSmallFloat< T >( rgb[ 2 ], 5 ) << 22 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace MATH */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */
