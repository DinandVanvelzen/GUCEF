/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <math.h>

#include "gucefANIMATION_CRigLogicRotation.h"

namespace GUCEF {
namespace ANIMATION {

void
CRigLogicRotation::FromEuler( const Float32* euler, UInt32 sequence, const Float32* signs, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // the terms of tdm::euler_to_quat per sequence: x = sx cy cz + a0 cx sy sz, y = cx sy cz + a1 sx cy sz,
    // z = cx cy sz + a2 sx sy cz, w = cx cy cz + a3 sx sy sz, with the angles x, y, z of the axes in this order
    static const Float32 terms[ SequenceCount ][ 4 ] =
    {
        { -1.0f,  1.0f, -1.0f,  1.0f },     // xyz
        {  1.0f,  1.0f, -1.0f, -1.0f },     // xzy
        { -1.0f,  1.0f,  1.0f, -1.0f },     // yxz
        { -1.0f, -1.0f,  1.0f,  1.0f },     // yzx
        {  1.0f, -1.0f, -1.0f,  1.0f },     // zxy
        {  1.0f, -1.0f,  1.0f, -1.0f }      // zyx
    };
    const Float32* a = terms[ sequence < SequenceCount ? sequence : 0 ];
    const Float32 sx = (Float32) sin( 0.5 * euler[ 0 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 0 ] ) );
    const Float32 sy = (Float32) sin( 0.5 * euler[ 1 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 1 ] ) );
    const Float32 sz = (Float32) sin( 0.5 * euler[ 2 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 2 ] ) );
    const Float32 cx = (Float32) cos( 0.5 * euler[ 0 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 0 ] ) );
    const Float32 cy = (Float32) cos( 0.5 * euler[ 1 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 1 ] ) );
    const Float32 cz = (Float32) cos( 0.5 * euler[ 2 ] * ( GUCEF_NULL == signs ? 1.0f : signs[ 2 ] ) );
    out[ 0 ] = sx * cy * cz + a[ 0 ] * cx * sy * sz;
    out[ 1 ] = cx * sy * cz + a[ 1 ] * sx * cy * sz;
    out[ 2 ] = cx * cy * sz + a[ 2 ] * sx * sy * cz;
    out[ 3 ] = cx * cy * cz + a[ 3 ] * sx * sy * sz;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicRotation::SequenceFromName( const char* letters, UInt32& sequence )
{
    if ( GUCEF_NULL == letters )
        return false;
    static const char* const names[ SequenceCount ] = { "xyz", "xzy", "yxz", "yzx", "zxy", "zyx" };
    for ( UInt32 i=0; i<SequenceCount; ++i )
    {
        UInt32 matching = 0;
        for ( UInt32 c=0; c<3; ++c )
            if ( letters[ c ] == names[ i ][ c ] || letters[ c ] == names[ i ][ c ] - 32 )
                ++matching;
        if ( 3 == matching && '\0' == letters[ 3 ] )
        {
            sequence = i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::ToEuler( const Float32* q, UInt32 sequence, const Float32* signs, Float32* euler )
{
    static const UInt32 axes[ SequenceCount ][ 3 ] = { { 0, 1, 2 }, { 0, 2, 1 }, { 1, 0, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 2, 1, 0 } };
    const UInt32* letter = axes[ sequence < SequenceCount ? sequence : 0 ];
    const UInt32 i = letter[ 0 ], j = letter[ 1 ], k = letter[ 2 ];
    const double s = ( ( j + 3 - i ) % 3 ) == 1 ? 1.0 : -1.0;

    // the rotation matrix M = R_k R_j R_i (the first letter is applied first, about the fixed axes)
    const double length = sqrt( (double) q[ 0 ] * q[ 0 ] + (double) q[ 1 ] * q[ 1 ] + (double) q[ 2 ] * q[ 2 ] + (double) q[ 3 ] * q[ 3 ] );
    const double x = length > 0.0 ? q[ 0 ] / length : 0.0, y = length > 0.0 ? q[ 1 ] / length : 0.0, z = length > 0.0 ? q[ 2 ] / length : 0.0, w = length > 0.0 ? q[ 3 ] / length : 1.0;
    const double m[ 3 ][ 3 ] = { { 1.0 - 2.0 * ( y * y + z * z ), 2.0 * ( x * y - z * w ), 2.0 * ( x * z + y * w ) },
                                 { 2.0 * ( x * y + z * w ), 1.0 - 2.0 * ( x * x + z * z ), 2.0 * ( y * z - x * w ) },
                                 { 2.0 * ( x * z - y * w ), 2.0 * ( y * z + x * w ), 1.0 - 2.0 * ( x * x + y * y ) } };

    double sinB = -s * m[ k ][ i ];
    sinB = sinB > 1.0 ? 1.0 : ( sinB < -1.0 ? -1.0 : sinB );
    double a, c;
    if ( sinB > -1.0 + 1e-12 && sinB < 1.0 - 1e-12 )
    {
        a = atan2( s * m[ k ][ j ], m[ k ][ k ] );
        c = atan2( s * m[ j ][ i ], m[ i ][ i ] );
    }
    else
    {
        c = 0.0;
        a = atan2( -s * m[ j ][ k ], m[ j ][ j ] );
    }
    const double angles[ 3 ] = { a, asin( sinB ), c };
    for ( UInt32 n=0; n<3; ++n )
    {
        const Float32 sign = GUCEF_NULL == signs || 0.0f == signs[ letter[ n ] ] ? 1.0f : signs[ letter[ n ] ];
        euler[ letter[ n ] ] = (Float32) ( angles[ n ] * sign );    // the sign is +1 or -1: dividing by it is multiplying by it
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::ConvertSpace( const Float32* q, const Float32* space, Float32 determinant, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 x = q[ 0 ], y = q[ 1 ], z = q[ 2 ], w = q[ 3 ];
    for ( UInt32 r=0; r<3; ++r )
        out[ r ] = determinant * ( space[ r ] * x + space[ 3 + r ] * y + space[ 6 + r ] * z );
    out[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::Multiply( const Float32* a, const Float32* b, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 x = a[ 3 ] * b[ 0 ] + a[ 0 ] * b[ 3 ] + a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    const Float32 y = a[ 3 ] * b[ 1 ] + a[ 1 ] * b[ 3 ] + a[ 2 ] * b[ 0 ] - a[ 0 ] * b[ 2 ];
    const Float32 z = a[ 3 ] * b[ 2 ] + a[ 2 ] * b[ 3 ] + a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ];
    const Float32 w = a[ 3 ] * b[ 3 ] - a[ 0 ] * b[ 0 ] - a[ 1 ] * b[ 1 ] - a[ 2 ] * b[ 2 ];
    out[ 0 ] = x;
    out[ 1 ] = y;
    out[ 2 ] = z;
    out[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::Inverse( const Float32* q, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 scale = 1.0f / ( q[ 0 ] * q[ 0 ] + q[ 1 ] * q[ 1 ] + q[ 2 ] * q[ 2 ] + q[ 3 ] * q[ 3 ] );
    const Float32 x = -q[ 0 ] * scale, y = -q[ 1 ] * scale, z = -q[ 2 ] * scale, w = q[ 3 ] * scale;
    out[ 0 ] = x;
    out[ 1 ] = y;
    out[ 2 ] = z;
    out[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::Normalize( const Float32* q, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 length2 = q[ 0 ] * q[ 0 ] + q[ 1 ] * q[ 1 ] + q[ 2 ] * q[ 2 ] + q[ 3 ] * q[ 3 ];
    if ( length2 == 0.0f )
    {
        out[ 0 ] = out[ 1 ] = out[ 2 ] = 0.0f;
        out[ 3 ] = 1.0f;
        return;
    }
    const Float32 scale = 1.0f / (Float32) sqrt( (double) length2 );
    const Float32 x = q[ 0 ] * scale, y = q[ 1 ] * scale, z = q[ 2 ] * scale, w = q[ 3 ] * scale;
    out[ 0 ] = x;
    out[ 1 ] = y;
    out[ 2 ] = z;
    out[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::Slerp( const Float32* a, const Float32* b, Float32 t, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 target[ 4 ] = { b[ 0 ], b[ 1 ], b[ 2 ], b[ 3 ] };
    Float32 cosTheta = a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ] + a[ 3 ] * b[ 3 ];
    if ( cosTheta < 0.0f )
    {
        target[ 0 ] = -target[ 0 ]; target[ 1 ] = -target[ 1 ]; target[ 2 ] = -target[ 2 ]; target[ 3 ] = -target[ 3 ];
        cosTheta = -cosTheta;
    }
    Float32 t1, t2;
    if ( cosTheta > 1.0f - 1.1920929e-07f )
    {
        t1 = 1.0f - t;
        t2 = t;
    }
    else
    {
        const Float32 theta = (Float32) acos( (double) cosTheta );
        const Float32 reciprocalSin = 1.0f / (Float32) sin( (double) theta );
        t1 = (Float32) sin( (double) ( ( 1.0f - t ) * theta ) ) * reciprocalSin;
        t2 = (Float32) sin( (double) ( t * theta ) ) * reciprocalSin;
    }
    for ( int i=0; i<4; ++i )
        out[ i ] = a[ i ] * t1 + target[ i ] * t2;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::BlendWithIdentity( const Float32* q, Float32 weight, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 bias = q[ 3 ] >= 0.0f ? 1.0f : -1.0f;
    const Float32 blended[ 4 ] = { q[ 0 ] * weight, q[ 1 ] * weight, q[ 2 ] * weight, q[ 3 ] * weight + bias * ( 1.0f - weight ) };
    const Float32 length2 = blended[ 0 ] * blended[ 0 ] + blended[ 1 ] * blended[ 1 ] + blended[ 2 ] * blended[ 2 ] + blended[ 3 ] * blended[ 3 ];
    const Float32 scale = 1.0f / (Float32) sqrt( (double) length2 );
    out[ 0 ] = blended[ 0 ] * scale;
    out[ 1 ] = blended[ 1 ] * scale;
    out[ 2 ] = blended[ 2 ] * scale;
    out[ 3 ] = blended[ 3 ] * scale;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicRotation::SeparateTwist( const Float32* q, UInt32 axis, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 twist[ 4 ] = { 0.0f, 0.0f, 0.0f, q[ 3 ] };
    twist[ axis < 3 ? axis : 0 ] = q[ axis < 3 ? axis : 0 ];
    Normalize( twist, out );
}

}; /* namespace ANIMATION */
}; /* namespace GUCEF */
