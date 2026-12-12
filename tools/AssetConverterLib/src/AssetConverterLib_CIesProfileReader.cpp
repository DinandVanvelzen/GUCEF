/*
 *  AssetConverterLib: the reader of light profiles (IES files, Unreal light profile textures)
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
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#include "AssetConverterLib_CIesProfileReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = MATH::CTMathConstants< Float32 >::Pi();

bool
StartsWithNoCase( const char* text, const char* prefix )
{
    while ( 0 != *prefix )
    {
        char a = *text, b = *prefix;
        if ( a >= 'a' && a <= 'z' ) a = (char) ( a - 'a' + 'A' );
        if ( b >= 'a' && b <= 'z' ) b = (char) ( b - 'a' + 'A' );
        if ( a != b )
            return false;
        ++text;
        ++prefix;
    }
    return true;
}

/** Reads the numbers of the text that follows, separated by anything that is not part of a number */
void
ReadNumbers( const char* text, const char* end, GUCEF::vector< Float64 >& numbers )
{
    const char* p = text;
    while ( p < end )
    {
        const char c = *p;
        if ( ( c >= '0' && c <= '9' ) || '-' == c || '+' == c || '.' == c )
        {
            char* stop = GUCEF_NULL;
            const Float64 value = strtod( p, &stop );
            if ( stop == p )
            {
                ++p;
                continue;
            }
            numbers.push_back( value );
            p = stop;
        }
        else
            ++p;
    }
}

/** The index of the sorted angles at or just below 'angle' and the fraction towards the next; false outside the range */
bool
Bracket( const GUCEF::vector< Float32 >& angles, Float32 angle, size_t& index, Float32& fraction )
{
    const size_t n = angles.size();
    if ( 0 == n || angle < angles[ 0 ] - 1e-4f || angle > angles[ n - 1 ] + 1e-4f )
        return false;
    if ( 1 == n )
    {
        index = 0; fraction = 0.0f;
        return true;
    }
    size_t i = 0;
    while ( i + 2 < n && angles[ i + 1 ] <= angle )
        ++i;
    const Float32 span = angles[ i + 1 ] - angles[ i ];
    index = i;
    fraction = span > 0.0f ? ( angle - angles[ i ] ) / span : 0.0f;
    fraction = fraction < 0.0f ? 0.0f : ( fraction > 1.0f ? 1.0f : fraction );
    return true;
}

/** The index of the angle of the list that equals the given one within a tolerance; the nearest one when none does */
size_t
NearestIndex( const GUCEF::vector< Float32 >& angles, Float32 angle )
{
    size_t best = 0;
    Float32 bestDistance = 1e30f;
    for ( size_t i=0; i<angles.size(); ++i )
    {
        const Float32 d = fabsf( angles[ i ] - angle );
        if ( d < bestDistance )
        {
            bestDistance = d;
            best = i;
        }
    }
    return best;
}

Float32
FoldAngle( Float32 angle, UInt32 mode )
{
    Float32 a = fmodf( angle, 360.0f );
    if ( a < 0.0f )
        a += 360.0f;
    switch ( mode )
    {
        case 1 :        // a quadrant, 0 .. 90
            if ( a > 180.0f ) a = 360.0f - a;
            if ( a > 90.0f ) a = 180.0f - a;
            return a;
        case 2 :        // a half, 0 .. 180
            return a > 180.0f ? 360.0f - a : a;
        default :       // a half, 90 .. 270
            if ( a < 90.0f || a > 270.0f )
            {
                a = 180.0f - a;
                if ( a < 0.0f ) a += 360.0f;
            }
            return a;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CIesProfileReader::Read( const void* data, UInt32 size, CAssetLightProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == data || 0 == size )
    {
        problem = "the file is empty";
        return false;
    }
    return Read( CORE::CString( static_cast< const char* >( data ), size ), profile, problem );
}

/*-------------------------------------------------------------------------*/

bool
CIesProfileReader::Read( const CORE::CString& text, CAssetLightProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    const char* begin = text.C_String();
    const char* end = begin + text.Length();

    // the line with TILT: what is before it is the format line, keyword lines and label lines
    const char* tilt = GUCEF_NULL;
    const char* line = begin;
    while ( line < end )
    {
        const char* p = line;
        while ( p < end && ( ' ' == *p || '\t' == *p ) )
            ++p;
        if ( end - p >= 5 && StartsWithNoCase( p, "TILT=" ) )
        {
            tilt = p;
            break;
        }
        while ( line < end && '\n' != *line )
            ++line;
        ++line;
    }
    if ( GUCEF_NULL == tilt )
    {
        problem = "there is no TILT line: the file is not LM-63 photometry";
        return false;
    }
    const char* afterTilt = tilt;
    while ( afterTilt < end && '\n' != *afterTilt )
        ++afterTilt;
    const bool includeTilt = StartsWithNoCase( tilt + 5, "INCLUDE" );

    GUCEF::vector< Float64 > n;
    ReadNumbers( afterTilt, end, n );
    size_t at = 0;
    if ( includeTilt )
    {
        // the lamp to luminaire geometry, the number of angles, the angles and the multiplying factors
        if ( n.size() < 2 )
        {
            problem = "the tilt table is cut off";
            return false;
        }
        const Float64 count = n[ 1 ];
        if ( count < 0.0 || count > 1e6 )
        {
            problem = "the tilt table has no sensible size";
            return false;
        }
        at = 2 + 2 * (size_t) count;
    }
    if ( n.size() < at + 13 )
    {
        problem = "the photometric data is cut off";
        return false;
    }
    const Float64 lampCount = n[ at + 0 ];
    const Float64 lumensPerLamp = n[ at + 1 ];
    const Float64 candelaMultiplier = n[ at + 2 ];
    const Float64 vCountF = n[ at + 3 ], hCountF = n[ at + 4 ];
    const Int32 photometricType = (Int32) n[ at + 5 ];
    const Float64 ballastFactor = n[ at + 10 ];             // after the units type and the three sizes of the luminous opening
    const Float64 photometricFactor = n[ at + 11 ];
    at += 13;
    if ( vCountF < 1.0 || hCountF < 1.0 || vCountF > 100000.0 || hCountF > 100000.0 )
    {
        problem = "the number of angles is not sensible";
        return false;
    }
    if ( photometricType < 1 || photometricType > 3 )
    {
        problem = "the photometric type is not 1, 2 or 3";
        return false;
    }
    const size_t vCount = (size_t) vCountF, hCount = (size_t) hCountF;
    if ( n.size() < at + vCount + hCount + vCount * hCount )
    {
        problem = "the angles and intensities are cut off";
        return false;
    }

    GUCEF::vector< Float32 > vAngles, hAngles, values;
    for ( size_t i=0; i<vCount; ++i )
        vAngles.push_back( (Float32) n[ at + i ] );
    at += vCount;
    for ( size_t i=0; i<hCount; ++i )
        hAngles.push_back( (Float32) n[ at + i ] );
    at += hCount;
    const Float64 factor = candelaMultiplier * ( ballastFactor > 0.0 ? ballastFactor : 1.0 ) * ( photometricFactor > 0.0 ? photometricFactor : 1.0 );
    for ( size_t i=0; i<vCount * hCount; ++i )
        values.push_back( (Float32) ( n[ at + i ] * factor ) );
    for ( size_t i=1; i<vCount; ++i )
        if ( !( vAngles[ i ] > vAngles[ i - 1 ] ) )
        {
            problem = "the vertical angles do not ascend";
            return false;
        }
    for ( size_t i=1; i<hCount; ++i )
        if ( !( hAngles[ i ] > hAngles[ i - 1 ] ) )
        {
            problem = "the horizontal angles do not ascend";
            return false;
        }

    CAssetLightProfile result;
    result.source = "ies";
    if ( 1 == photometricType )
    {
        result.verticalAngles = vAngles;
        if ( 1 == hCount )
        {
            result.candela = values;
        }
        else
        {
            UInt32 mode = 0;
            if ( 0.0f == hAngles.front() && 90.0f == hAngles.back() ) mode = 1;
            else if ( 0.0f == hAngles.front() && 180.0f == hAngles.back() ) mode = 2;
            else if ( 90.0f == hAngles.front() && 270.0f == hAngles.back() ) mode = 3;
            if ( 0 == mode )
            {
                result.horizontalAngles = hAngles;
                result.candela = values;
            }
            else
            {
                // the angles of the full circle that the mirrored ones give, each from the column of its folded angle
                GUCEF::vector< Float32 > full;
                for ( size_t i=0; i<hCount; ++i )
                {
                    const Float32 a = hAngles[ i ];
                    Float32 mirrored[ 4 ] = { a, 0, 0, 0 };
                    size_t m = 1;
                    if ( 1 == mode ) { mirrored[ 1 ] = 180.0f - a; mirrored[ 2 ] = 180.0f + a; mirrored[ 3 ] = 360.0f - a; m = 4; }
                    else if ( 2 == mode ) { mirrored[ 1 ] = 360.0f - a; m = 2; }
                    else { mirrored[ 1 ] = 180.0f - a; if ( mirrored[ 1 ] < 0.0f ) mirrored[ 1 ] += 360.0f; m = 2; }
                    for ( size_t k=0; k<m; ++k )
                    {
                        Float32 angle = mirrored[ k ];
                        if ( angle >= 360.0f - 1e-4f )
                            angle -= 360.0f;
                        bool known = false;
                        for ( size_t f=0; f<full.size(); ++f )
                            if ( fabsf( full[ f ] - angle ) < 1e-3f )
                                known = true;
                        if ( !known )
                            full.push_back( angle );
                    }
                }
                // sort ascending
                for ( size_t i=1; i<full.size(); ++i )
                    for ( size_t k=i; k>0 && full[ k ] < full[ k - 1 ]; --k )
                    {
                        const Float32 t = full[ k ]; full[ k ] = full[ k - 1 ]; full[ k - 1 ] = t;
                    }
                result.horizontalAngles = full;
                for ( size_t f=0; f<full.size(); ++f )
                {
                    const size_t column = NearestIndex( hAngles, FoldAngle( full[ f ], mode ) );
                    for ( size_t v=0; v<vCount; ++v )
                        result.candela.push_back( values[ column * vCount + v ] );
                }
            }
        }
    }
    else
    {
        // types B and A: resample to a type C grid
        const bool typeB = 2 == photometricType;
        const bool mirrorH = hAngles.front() >= 0.0f;
        const bool mirrorV = vAngles.front() >= 0.0f;
        for ( UInt32 g=0; g<=180; ++g )
            result.verticalAngles.push_back( (Float32) g );
        for ( UInt32 c=0; c<72; ++c )
            result.horizontalAngles.push_back( (Float32) ( c * 5 ) );
        for ( size_t c=0; c<result.horizontalAngles.size(); ++c )
            for ( size_t g=0; g<result.verticalAngles.size(); ++g )
            {
                const Float32 gamma = result.verticalAngles[ g ] * Pi / 180.0f;
                const Float32 phi = result.horizontalAngles[ c ] * Pi / 180.0f;
                const Float32 x = sinf( gamma ) * cosf( phi ), y = sinf( gamma ) * sinf( phi ), z = cosf( gamma );
                Float32 h = typeB ? atan2f( x, z ) : atan2f( y, z );
                Float32 e = asinf( typeB ? y : x );
                h *= 180.0f / Pi;
                e *= 180.0f / Pi;
                if ( mirrorH ) h = fabsf( h );
                if ( mirrorV ) e = fabsf( e );
                size_t hi = 0, vi = 0;
                Float32 hf = 0.0f, vf = 0.0f;
                Float32 value = 0.0f;
                if ( Bracket( hAngles, h, hi, hf ) && Bracket( vAngles, e, vi, vf ) )
                {
                    const size_t hj = hi + 1 < hCount ? hi + 1 : hi;
                    const size_t vj = vi + 1 < vCount ? vi + 1 : vi;
                    const Float32 a = values[ hi * vCount + vi ] + ( values[ hi * vCount + vj ] - values[ hi * vCount + vi ] ) * vf;
                    const Float32 b = values[ hj * vCount + vi ] + ( values[ hj * vCount + vj ] - values[ hj * vCount + vi ] ) * vf;
                    value = a + ( b - a ) * hf;
                }
                result.candela.push_back( value );
            }
    }

    // relative intensities, the largest one in candela and the luminous flux
    Float32 maximum = 0.0f;
    for ( size_t i=0; i<result.candela.size(); ++i )
    {
        if ( result.candela[ i ] < 0.0f )
            result.candela[ i ] = 0.0f;
        if ( result.candela[ i ] > maximum )
            maximum = result.candela[ i ];
    }
    if ( maximum > 0.0f )
        for ( size_t i=0; i<result.candela.size(); ++i )
            result.candela[ i ] /= maximum;
    result.maxCandela = maximum;
    result.multiplier = (Float32) factor;
    result.lumens = lumensPerLamp > 0.0 && lampCount > 0.0 ? (Float32) ( lumensPerLamp * lampCount ) : 0.0f;

    if ( !result.IsValid( problem ) )
        return false;
    profile = result;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIesProfileReader::FromTexture( const Float32* values, UInt32 width, UInt32 height, Float32 brightness, Float32 textureMultiplier,
                                CAssetLightProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == width || 0 == height )
    {
        problem = "the texture is empty";
        return false;
    }
    CAssetLightProfile result;
    result.source = "unreal";
    Float32 maximum = 0.0f;
    for ( size_t i=0; i<(size_t) width * height; ++i )
        if ( values[ i ] > maximum )
            maximum = values[ i ];

    for ( UInt32 i=width; i>0; --i )
        result.verticalAngles.push_back( 180.0f * ( 1.0f - ( (Float32) ( i - 1 ) + 0.5f ) / (Float32) width ) );
    for ( UInt32 j=0; j<height; ++j )
    {
        if ( height > 1 )
            result.horizontalAngles.push_back( 360.0f * ( (Float32) j + 0.5f ) / (Float32) height );
        for ( UInt32 i=width; i>0; --i )
        {
            const Float32 v = values[ (size_t) j * width + ( i - 1 ) ];
            result.candela.push_back( maximum > 0.0f ? ( v > 0.0f ? v / maximum : 0.0f ) : 0.0f );
        }
    }
    result.maxCandela = maximum * textureMultiplier;
    result.lumens = brightness;
    result.multiplier = textureMultiplier;
    if ( !result.IsValid( problem ) )
        return false;
    profile = result;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
