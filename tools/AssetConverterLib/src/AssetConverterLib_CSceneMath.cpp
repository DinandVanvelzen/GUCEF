/*
 *  AssetConverterLib: the transforms of the nodes of the intermediate as matrices and as position, rotation and scale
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

#include "AssetConverterLib_CSceneMath.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 Tolerance = 1e-5f;

/** The cosine from which on two rotations are blended linearly */
static const Float32 LinearBlendCosine = 1.0f - 1e-3f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
DotOf( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{GUCEF_TRACE;

    return 0.0f + a.x * b.x + a.y * b.y + a.z * b.z;
}

/*-------------------------------------------------------------------------*/

static Float32
DotOf( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b )
{GUCEF_TRACE;

    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

/*-------------------------------------------------------------------------*/

static MATH::TFloat32Vector3D
CrossOf( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{GUCEF_TRACE;

    return MATH::TFloat32Vector3D( a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x );
}

/*-------------------------------------------------------------------------*/

/** 'v' without its part along the unit vector 'axis' */
static MATH::TFloat32Vector3D
Reject( const MATH::TFloat32Vector3D& v, const MATH::TFloat32Vector3D& axis, Float32 part )
{GUCEF_TRACE;

    return MATH::TFloat32Vector3D( v.x - part * axis.x, v.y - part * axis.y, v.z - part * axis.z );
}

/*-------------------------------------------------------------------------*/

/** Brings the vector to unit length; false for a vector without length */
static bool
Normalize( MATH::TFloat32Vector3D& v )
{GUCEF_TRACE;

    const Float32 length = sqrtf( DotOf( v, v ) );
    if ( !( length > 0.0f ) )
        return false;
    const Float32 inverse = 1.0f / length;
    v = MATH::TFloat32Vector3D( v.x * inverse, v.y * inverse, v.z * inverse );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A unit vector perpendicular to a unit vector: the axis it leans to the least, without its part along it */
static MATH::TFloat32Vector3D
GetPerpendicular( const MATH::TFloat32Vector3D& axis )
{GUCEF_TRACE;

    const Float32 x = fabsf( axis.x );
    const Float32 y = fabsf( axis.y );
    const Float32 z = fabsf( axis.z );
    MATH::TFloat32Vector3D other( 0.0f, 0.0f, 1.0f );
    if ( x <= y && x <= z )
        other = MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f );
    else
    if ( y <= z )
        other = MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f );
    MATH::TFloat32Vector3D result = Reject( other, axis, DotOf( axis, other ) );
    Normalize( result );
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives the axes that a matrix scales to nothing the directions that complete a right handed rotation with the others.
 *  'valid' tells which axes have a direction
 */
static void
CompleteAxes( MATH::TFloat32Vector3D axes[ 3 ], const bool valid[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        const UInt32 next = ( i + 1 ) % 3;
        const UInt32 last = ( i + 2 ) % 3;
        if ( !valid[ i ] && valid[ next ] && valid[ last ] )
        {
            axes[ i ] = CrossOf( axes[ next ], axes[ last ] );
            return;
        }
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !valid[ i ] )
            continue;
        const UInt32 next = ( i + 1 ) % 3;
        axes[ next ] = GetPerpendicular( axes[ i ] );
        axes[ ( i + 2 ) % 3 ] = CrossOf( axes[ i ], axes[ next ] );
        return;
    }
    axes[ 0 ] = MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f );
    axes[ 1 ] = MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f );
    axes[ 2 ] = MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

/** The rotation whose matrix has the axes as its columns, from the largest of its components */
static MATH::TFloat32Quaternion
FromAxes( const MATH::TFloat32Vector3D axes[ 3 ] )
{GUCEF_TRACE;

    const Float32 m[ 3 ][ 3 ] = { { axes[ 0 ].x, axes[ 1 ].x, axes[ 2 ].x },
                                  { axes[ 0 ].y, axes[ 1 ].y, axes[ 2 ].y },
                                  { axes[ 0 ].z, axes[ 1 ].z, axes[ 2 ].z } };
    const Float32 trace = m[ 0 ][ 0 ] + m[ 1 ][ 1 ] + m[ 2 ][ 2 ];
    if ( trace > 0.0f )
    {
        const Float32 root = sqrtf( trace + 1.0f );
        const Float32 factor = 0.5f / root;
        return MATH::TFloat32Quaternion::FromXYZW( ( m[ 2 ][ 1 ] - m[ 1 ][ 2 ] ) * factor, ( m[ 0 ][ 2 ] - m[ 2 ][ 0 ] ) * factor, ( m[ 1 ][ 0 ] - m[ 0 ][ 1 ] ) * factor, 0.5f * root );
    }
    UInt32 i = 0;
    if ( m[ 1 ][ 1 ] > m[ 0 ][ 0 ] )
        i = 1;
    if ( m[ 2 ][ 2 ] > m[ i ][ i ] )
        i = 2;
    const UInt32 j = ( i + 1 ) % 3;
    const UInt32 k = ( i + 2 ) % 3;
    const Float32 root = sqrtf( m[ i ][ i ] - m[ j ][ j ] - m[ k ][ k ] + 1.0f );
    const Float32 factor = 0.5f / root;
    Float32 v[ 3 ];
    v[ i ] = 0.5f * root;
    v[ j ] = ( m[ j ][ i ] + m[ i ][ j ] ) * factor;
    v[ k ] = ( m[ k ][ i ] + m[ i ][ k ] ) * factor;
    return MATH::TFloat32Quaternion::FromXYZW( v[ 0 ], v[ 1 ], v[ 2 ], ( m[ k ][ j ] - m[ j ][ k ] ) * factor );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CSceneMath::ToMatrix( const MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    const MATH::TFloat32Quaternion& q = transform.rotation;
    const Float32 tx = q.x + q.x;
    const Float32 ty = q.y + q.y;
    const Float32 tz = q.z + q.z;
    const Float32 twx = tx * q.w;
    const Float32 twy = ty * q.w;
    const Float32 twz = tz * q.w;
    const Float32 txx = tx * q.x;
    const Float32 txy = ty * q.x;
    const Float32 txz = tz * q.x;
    const Float32 tyy = ty * q.y;
    const Float32 tyz = tz * q.y;
    const Float32 tzz = tz * q.z;
    const Float32 rotation[ 3 ][ 3 ] = { { 1.0f - ( tyy + tzz ), txy - twz, txz + twy },
                                         { txy + twz, 1.0f - ( txx + tzz ), tyz - twx },
                                         { txz - twy, tyz + twx, 1.0f - ( txx + tyy ) } };
    const Float32 scale[ 3 ] = { transform.scale.x, transform.scale.y, transform.scale.z };
    MATH::TFloat32Matrix4D matrix;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            matrix( r, c ) = scale[ c ] * rotation[ r ][ c ];
    matrix( 0, 3 ) = transform.position.x;
    matrix( 1, 3 ) = transform.position.y;
    matrix( 2, 3 ) = transform.position.z;
    return matrix;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CSceneMath::ToAffine( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D affine;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<4; ++c )
            affine( r, c ) = matrix( r, c );
    return affine;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CSceneMath::Multiply( const MATH::TFloat32Matrix4D& a, const MATH::TFloat32Matrix4D& b )
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D product;
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<3; ++c )
            product( r, c ) = a( r, 0 ) * b( 0, c ) + a( r, 1 ) * b( 1, c ) + a( r, 2 ) * b( 2, c );
        product( r, 3 ) = a( r, 0 ) * b( 0, 3 ) + a( r, 1 ) * b( 1, 3 ) + a( r, 2 ) * b( 2, 3 ) + a( r, 3 );
    }
    return product;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CSceneMath::Inverse( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    // the adjugate over the determinant, the factor taken into the first column and into the first row of the matrix
    const Float32 m10 = matrix( 1, 0 ), m11 = matrix( 1, 1 ), m12 = matrix( 1, 2 );
    const Float32 m20 = matrix( 2, 0 ), m21 = matrix( 2, 1 ), m22 = matrix( 2, 2 );
    const Float32 c00 = m22 * m11 - m21 * m12;
    const Float32 c10 = m20 * m12 - m22 * m10;
    const Float32 c20 = m21 * m10 - m20 * m11;
    const Float32 factor = 1.0f / ( matrix( 0, 0 ) * c00 + matrix( 0, 1 ) * c10 + matrix( 0, 2 ) * c20 );
    const Float32 m00 = matrix( 0, 0 ) * factor;
    const Float32 m01 = matrix( 0, 1 ) * factor;
    const Float32 m02 = matrix( 0, 2 ) * factor;

    MATH::TFloat32Matrix4D inverse;
    inverse( 0, 0 ) = c00 * factor;
    inverse( 0, 1 ) = m02 * m21 - m01 * m22;
    inverse( 0, 2 ) = m01 * m12 - m02 * m11;
    inverse( 1, 0 ) = c10 * factor;
    inverse( 1, 1 ) = m00 * m22 - m02 * m20;
    inverse( 1, 2 ) = m02 * m10 - m00 * m12;
    inverse( 2, 0 ) = c20 * factor;
    inverse( 2, 1 ) = m01 * m20 - m00 * m21;
    inverse( 2, 2 ) = m00 * m11 - m01 * m10;
    for ( UInt32 r=0; r<3; ++r )
        inverse( r, 3 ) = -( inverse( r, 0 ) * matrix( 0, 3 ) + inverse( r, 1 ) * matrix( 1, 3 ) + inverse( r, 2 ) * matrix( 2, 3 ) );
    return inverse;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CSceneMath::Decompose( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    // the axes of the matrix made perpendicular in their order (Gram-Schmidt)
    MATH::TFloat32Vector3D columns[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        columns[ c ] = MATH::TFloat32Vector3D( matrix( 0, c ), matrix( 1, c ), matrix( 2, c ) );
    MATH::TFloat32Vector3D axes[ 3 ];
    bool valid[ 3 ];
    axes[ 0 ] = columns[ 0 ];
    valid[ 0 ] = Normalize( axes[ 0 ] );
    axes[ 1 ] = Reject( columns[ 1 ], axes[ 0 ], DotOf( axes[ 0 ], columns[ 1 ] ) );
    valid[ 1 ] = Normalize( axes[ 1 ] );
    axes[ 2 ] = Reject( Reject( columns[ 2 ], axes[ 0 ], DotOf( axes[ 0 ], columns[ 2 ] ) ), axes[ 1 ], DotOf( axes[ 1 ], columns[ 2 ] ) );
    valid[ 2 ] = Normalize( axes[ 2 ] );
    if ( !valid[ 0 ] || !valid[ 1 ] || !valid[ 2 ] )
        CompleteAxes( axes, valid );

    // a matrix that mirrors: a rotation has no mirror, so all axes turn round and the scales become negative
    if ( axes[ 0 ].x * ( axes[ 1 ].y * axes[ 2 ].z - axes[ 2 ].y * axes[ 1 ].z ) + axes[ 1 ].x * ( axes[ 2 ].y * axes[ 0 ].z - axes[ 0 ].y * axes[ 2 ].z ) + axes[ 2 ].x * ( axes[ 0 ].y * axes[ 1 ].z - axes[ 1 ].y * axes[ 0 ].z ) < 0.0f )
        for ( UInt32 c=0; c<3; ++c )
            axes[ c ] = MATH::TFloat32Vector3D( -axes[ c ].x, -axes[ c ].y, -axes[ c ].z );

    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Vector3D( matrix( 0, 3 ), matrix( 1, 3 ), matrix( 2, 3 ) );
    transform.rotation = NormalizeRotation( FromAxes( axes ) );
    transform.scale = MATH::TFloat32Vector3D( DotOf( axes[ 0 ], columns[ 0 ] ), DotOf( axes[ 1 ], columns[ 1 ] ), DotOf( axes[ 2 ], columns[ 2 ] ) );
    return transform;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CSceneMath::GetWorld( const CAssetScene& scene, Int32 node )
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D world;
    UInt32 guard = 0;
    while ( node >= 0 && (size_t) node < scene.m_nodes.size() && guard++ < scene.m_nodes.size() )
    {
        world = Multiply( ToMatrix( scene.m_nodes[ node ].transform ), world );
        node = scene.m_nodes[ node ].parent;
    }
    return world;
}

/*-------------------------------------------------------------------------*/

bool
CSceneMath::IsNear( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b )
{GUCEF_TRACE;

    return fabsf( b.position.x - a.position.x ) <= Tolerance && fabsf( b.position.y - a.position.y ) <= Tolerance && fabsf( b.position.z - a.position.z ) <= Tolerance &&
           fabsf( b.scale.x - a.scale.x ) <= Tolerance && fabsf( b.scale.y - a.scale.y ) <= Tolerance && fabsf( b.scale.z - a.scale.z ) <= Tolerance &&
           fabs( fabs( (Float64) DotOf( a.rotation, b.rotation ) ) - 1.0 ) <= Tolerance;
}

/*-------------------------------------------------------------------------*/

bool
CSceneMath::IsIdentity( const MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    return IsNear( transform, MATH::TFloat32Transform3D() );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CSceneMath::GetOffset( const MATH::TFloat32Transform3D& rest, const MATH::TFloat32Transform3D& pose )
{GUCEF_TRACE;

    MATH::TFloat32Transform3D offset;
    offset.position = MATH::TFloat32Vector3D( pose.position.x - rest.position.x, pose.position.y - rest.position.y, pose.position.z - rest.position.z );
    offset.rotation = NormalizeRotation( MultiplyRotations( InverseRotation( rest.rotation ), pose.rotation ) );
    offset.scale = MATH::TFloat32Vector3D( 0.0f != rest.scale.x ? pose.scale.x / rest.scale.x : 1.0f,
                                           0.0f != rest.scale.y ? pose.scale.y / rest.scale.y : 1.0f,
                                           0.0f != rest.scale.z ? pose.scale.z / rest.scale.z : 1.0f );
    return offset;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSceneMath::MultiplyRotations( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b )
{GUCEF_TRACE;

    return MATH::TFloat32Quaternion::FromXYZW( a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                                               a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z,
                                               a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x,
                                               a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSceneMath::InverseRotation( const MATH::TFloat32Quaternion& rotation )
{GUCEF_TRACE;

    const Float32 squaredLength = DotOf( rotation, rotation );
    if ( !( squaredLength > 0.0f ) )
        return MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f );
    const Float32 factor = 1.0f / squaredLength;
    return MATH::TFloat32Quaternion::FromXYZW( -rotation.x * factor, -rotation.y * factor, -rotation.z * factor, rotation.w * factor );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSceneMath::NormalizeRotation( const MATH::TFloat32Quaternion& rotation )
{GUCEF_TRACE;

    const Float32 length = sqrtf( DotOf( rotation, rotation ) );
    if ( !( length > 0.0f ) )
        return MATH::TFloat32Quaternion();
    const Float32 factor = 1.0f / length;
    return MATH::TFloat32Quaternion::FromXYZW( factor * rotation.x, factor * rotation.y, factor * rotation.z, factor * rotation.w );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSceneMath::Slerp( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 t )
{GUCEF_TRACE;

    // the factors of the two rotations: the sines of the parts of the angle, or the parts themselves
    Float32 cosine = DotOf( a, b );
    const Float32 sign = cosine < 0.0f ? -1.0f : 1.0f;
    cosine *= sign;
    Float32 factorA = 1.0f - t;
    Float32 factorB = t;
    const bool linear = !( cosine < LinearBlendCosine );
    if ( !linear )
    {
        const Float32 sine = sqrtf( 1.0f - cosine * cosine );
        const Float32 angle = atan2f( sine, cosine );
        const Float32 inverseSine = 1.0f / sine;
        factorA = sinf( ( 1.0f - t ) * angle ) * inverseSine;
        factorB = sinf( t * angle ) * inverseSine;
    }
    const MATH::TFloat32Quaternion blend = MATH::TFloat32Quaternion::FromXYZW( factorA * a.x + factorB * ( sign * b.x ), factorA * a.y + factorB * ( sign * b.y ),
                                                                               factorA * a.z + factorB * ( sign * b.z ), factorA * a.w + factorB * ( sign * b.w ) );
    // a linear blend is shorter than its ends: the second pass takes out the rounding of the first
    return linear ? NormalizeRotation( NormalizeRotation( blend ) ) : NormalizeRotation( blend );
}

/*-------------------------------------------------------------------------*/

Float32
CSceneMath::GetDegreesApart( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b )
{GUCEF_TRACE;

    const MATH::TFloat32Quaternion turn = MultiplyRotations( InverseRotation( a ), b );
    const Float64 sine = sqrt( (Float64) turn.x * turn.x + (Float64) turn.y * turn.y + (Float64) turn.z * turn.z );
    return (Float32) ( 2.0 * atan2( sine, fabs( (Float64) turn.w ) ) ) * ( 180.0f / MATH::CTMathConstants< Float32 >::Pi() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
