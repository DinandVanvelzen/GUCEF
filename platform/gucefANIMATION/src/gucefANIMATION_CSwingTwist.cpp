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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefANIMATION_CSwingTwist.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 SwingTwistPi = 3.14159265358979323846f;
static const Float32 SwingTwistTwoPi = 6.28318530717958647692f;

/** Below this length a vector has no direction */
static const Float32 SwingTwistMinimumLength = 1.0e-6f;

/** The smallest ellipse axis in the tan( angle / 4 ) plane, below it the cone is flat in that direction */
static const Float32 SwingTwistMinimumExtent = 1.0e-6f;

/** Angles and normalised ellipse values this far over a limit count as within it */
static const Float32 SwingTwistSlack = 4.0e-6f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The unit vector of 'v', false when it has no direction (zero, not finite) */
static bool
TryUnit( const MATH::TFloat32Vector3D& v, MATH::TFloat32Vector3D& unit )
{
    const Float32 length = sqrtf( v.x*v.x + v.y*v.y + v.z*v.z );
    if ( !( length > SwingTwistMinimumLength && length <= 1.0e30f ) )
        return false;
    unit = MATH::TFloat32Vector3D( v.x / length, v.y / length, v.z / length );
    return true;
}

/*-------------------------------------------------------------------------*/

static MATH::TFloat32Quaternion
PositiveW( const MATH::TFloat32Quaternion& q )
{
    return q.w < 0.0f ? -q : q;
}

/*-------------------------------------------------------------------------*/

/*
 *  The quaternion product and normalisation inline, through the SIMD backend of CTQuaternionOps that the exported
 *  members of TFloat32Quaternion use: the same results without a call into gucefMATH
 */
typedef MATH::CTQuaternionOps< Float32 > TQuaternionOps;

static GUCEF_MATH_FORCE_INLINE MATH::TFloat32Quaternion
MultiplyInline( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b )
{
    const Float32 ca[ 4 ] = { a.x, a.y, a.z, a.w };
    const Float32 cb[ 4 ] = { b.x, b.y, b.z, b.w };
    Float32 out[ 4 ];
    TQuaternionOps::Multiply( ca, cb, out );
    return MATH::TFloat32Quaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
}

/** As TFloat32Quaternion::Normalized(): the identity for a zero or non-finite quaternion */
static GUCEF_MATH_FORCE_INLINE MATH::TFloat32Quaternion
NormalizedInline( const MATH::TFloat32Quaternion& q )
{
    const Float32 in[ 4 ] = { q.x, q.y, q.z, q.w };
    Float32 out[ 4 ];
    if ( !TQuaternionOps::Normalize( in, out ) )
        return MATH::TFloat32Quaternion();
    return MATH::TFloat32Quaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
}

/*-------------------------------------------------------------------------*/

/** Rotation by 'angle' radians about the unit vector 'axis' */
static MATH::TFloat32Quaternion
RotationAbout( const MATH::TFloat32Vector3D& axis, Float32 angle )
{
    const Float32 s = sinf( angle * 0.5f );
    return MATH::TFloat32Quaternion::FromXYZW( axis.x * s, axis.y * s, axis.z * s, cosf( angle * 0.5f ) );
}

/*-------------------------------------------------------------------------*/

static Float32
ClampValue( Float32 value, Float32 lowest, Float32 highest )
{
    return value < lowest ? lowest : ( value > highest ? highest : value );
}

/*-------------------------------------------------------------------------*/

/** The distance between two angles along the circle */
static Float32
CircularDistance( Float32 a, Float32 b )
{
    const Float32 difference = fabsf( a - b );
    return difference > SwingTwistPi ? SwingTwistTwoPi - difference : difference;
}

/*-------------------------------------------------------------------------*/

/** The extent of a swing half-angle in the plane of tan( angle / 4 ) */
static Float32
SwingExtent( Float32 halfAngle )
{
    return tanf( ClampValue( halfAngle, 0.0f, SwingTwistPi ) * 0.25f );
}

/*-------------------------------------------------------------------------*/

/**
 *  Limits a swing to the elliptical cone. True when 'swing' was changed. 'axis', 'first' and 'second' are the unit
 *  twist axis and its swing basis, the extents those of SwingExtent().
 */
static bool
ClampSwing( MATH::TFloat32Quaternion& swing        ,
            const MATH::TFloat32Vector3D& axis     ,
            const MATH::TFloat32Vector3D& first    ,
            const MATH::TFloat32Vector3D& second   ,
            Float32 extentFirst                    ,
            Float32 extentSecond                   )
{
    const MATH::TFloat32Vector3D vectorPart( swing.x, swing.y, swing.z );
    MATH::TFloat32Vector3D swingAxis;
    if ( !TryUnit( vectorPart, swingAxis ) )
        return false;

    const Float32 angle = CSwingTwist::GetSwingAngle( swing );

    // the direction the axis tilts to: swingAxis x axis
    const MATH::TFloat32Vector3D tilt = swingAxis.Cross( axis );
    const Float32 radius = tanf( angle * 0.25f );
    Float32 u = radius * tilt.Dot( first );
    Float32 v = radius * tilt.Dot( second );

    if ( extentFirst < SwingTwistMinimumExtent || extentSecond < SwingTwistMinimumExtent )
    {
        // a flat cone: the ellipse is a line segment (or a point)
        const Float32 clampedU = ClampValue( u, -extentFirst, extentFirst );
        const Float32 clampedV = ClampValue( v, -extentSecond, extentSecond );
        if ( fabsf( clampedU - u ) <= SwingTwistSlack && fabsf( clampedV - v ) <= SwingTwistSlack )
            return false;
        u = clampedU;
        v = clampedV;
    }
    else
    {
        const Float32 normalisedU = u / extentFirst;
        const Float32 normalisedV = v / extentSecond;
        const Float32 value = normalisedU * normalisedU + normalisedV * normalisedV;
        if ( value <= 1.0f + SwingTwistSlack )
            return false;
        const Float32 scale = 1.0f / sqrtf( value );
        u *= scale;
        v *= scale;
    }

    const Float32 clampedRadius = sqrtf( u*u + v*v );
    if ( clampedRadius < SwingTwistMinimumExtent )
    {
        swing = MATH::TFloat32Quaternion::Identity();
        return true;
    }
    const MATH::TFloat32Vector3D clampedTilt = first * ( u / clampedRadius ) + second * ( v / clampedRadius );
    MATH::TFloat32Vector3D clampedAxis;
    if ( !TryUnit( axis.Cross( clampedTilt ), clampedAxis ) )
        return false;
    swing = RotationAbout( clampedAxis, 4.0f * atanf( clampedRadius ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSwingTwist::Decompose( const MATH::TFloat32Quaternion& rotation ,
                        const MATH::TFloat32Vector3D& twistAxis  ,
                        MATH::TFloat32Quaternion& swing          ,
                        MATH::TFloat32Quaternion& twist          ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const MATH::TFloat32Quaternion q = NormalizedInline( rotation );
    MATH::TFloat32Vector3D axis;
    if ( !TryUnit( twistAxis, axis ) )
    {
        swing = PositiveW( q );
        twist = MATH::TFloat32Quaternion::Identity();
        return false;
    }

    // the twist is the part of the quaternion along the axis, renormalised
    const Float32 along = q.x * axis.x + q.y * axis.y + q.z * axis.z;
    const Float32 length = sqrtf( along * along + q.w * q.w );
    if ( length <= SwingTwistMinimumLength )
    {
        swing = PositiveW( q );
        twist = MATH::TFloat32Quaternion::Identity();
        return true;
    }
    const Float32 scaled = along / length;
    twist = PositiveW( MATH::TFloat32Quaternion::FromXYZW( axis.x * scaled, axis.y * scaled, axis.z * scaled, q.w / length ) );
    swing = PositiveW( NormalizedInline( MultiplyInline( q, twist.Conjugate() ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSwingTwist::Compose( const MATH::TFloat32Quaternion& swing ,
                      const MATH::TFloat32Quaternion& twist ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return MultiplyInline( swing, twist );
}

/*-------------------------------------------------------------------------*/

Float32
CSwingTwist::GetTwistAngle( const MATH::TFloat32Quaternion& twist   ,
                            const MATH::TFloat32Vector3D& twistAxis ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    MATH::TFloat32Vector3D axis;
    if ( !TryUnit( twistAxis, axis ) )
        return 0.0f;
    const MATH::TFloat32Quaternion q = PositiveW( twist );
    const Float32 angle = 2.0f * atan2f( q.x * axis.x + q.y * axis.y + q.z * axis.z, q.w );
    return angle <= -SwingTwistPi ? SwingTwistPi : angle;
}

/*-------------------------------------------------------------------------*/

Float32
CSwingTwist::GetSwingAngle( const MATH::TFloat32Quaternion& swing ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // atan2 instead of acos( w ): accurate for small angles as well
    return 2.0f * atan2f( sqrtf( swing.x * swing.x + swing.y * swing.y + swing.z * swing.z ), fabsf( swing.w ) );
}

/*-------------------------------------------------------------------------*/

bool
CSwingTwist::GetSwingBasis( const MATH::TFloat32Vector3D& twistAxis      ,
                            const MATH::TFloat32Vector3D& swingReference ,
                            MATH::TFloat32Vector3D& first                ,
                            MATH::TFloat32Vector3D& second               ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    MATH::TFloat32Vector3D axis;
    if ( !TryUnit( twistAxis, axis ) )
        return false;

    MATH::TFloat32Vector3D reference = swingReference;
    MATH::TFloat32Vector3D projected;
    if ( !TryUnit( reference - axis * reference.Dot( axis ), projected ) )
    {
        // a reference along the axis (or without direction) gives way to the default one
        reference = GetDefaultSwingReference( axis );
        if ( !TryUnit( reference - axis * reference.Dot( axis ), projected ) )
            return false;
    }
    first = projected;
    second = axis.Cross( projected );
    return true;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CSwingTwist::GetDefaultSwingReference( const MATH::TFloat32Vector3D& twistAxis ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    MATH::TFloat32Vector3D axis;
    if ( TryUnit( twistAxis, axis ) && fabsf( axis.y ) > 0.99f )
        return MATH::TFloat32Vector3D::UnitZ();
    return MATH::TFloat32Vector3D::UnitY();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSwingTwist::Clamp( const MATH::TFloat32Quaternion& rotation ,
                    const MATH::TFloat32Vector3D& twistAxis  ,
                    const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return Clamp( rotation, twistAxis, GetDefaultSwingReference( twistAxis ), limit );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSwingTwist::Clamp( const MATH::TFloat32Quaternion& rotation    ,
                    const MATH::TFloat32Vector3D& twistAxis     ,
                    const MATH::TFloat32Vector3D& swingReference,
                    const CJointLimit& limit                    ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !limit.enabled )
        return rotation;

    MATH::TFloat32Vector3D axis;
    MATH::TFloat32Vector3D first;
    MATH::TFloat32Vector3D second;
    if ( !TryUnit( twistAxis, axis ) || !GetSwingBasis( axis, swingReference, first, second ) )
        return rotation;

    return ClampAbout( rotation, axis, first, second, SwingExtent( limit.swingFirst ), SwingExtent( limit.swingSecond ), limit );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSwingTwist::Clamp( const MATH::TFloat32Quaternion& rotation ,
                    const SPreparedLimit& prepared           ,
                    const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( IsWithin( rotation, prepared ) )
        return rotation;
    return ClampAbout( rotation, prepared.axis, prepared.first, prepared.second, prepared.extentFirst, prepared.extentSecond, limit );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSwingTwist::ClampAbout( const MATH::TFloat32Quaternion& rotation ,
                         const MATH::TFloat32Vector3D& axis       ,
                         const MATH::TFloat32Vector3D& first      ,
                         const MATH::TFloat32Vector3D& second     ,
                         Float32 extentFirst                      ,
                         Float32 extentSecond                     ,
                         const CJointLimit& limit                 ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    MATH::TFloat32Quaternion swing;
    MATH::TFloat32Quaternion twist;
    Decompose( rotation, axis, swing, twist );

    bool changed = ClampSwing( swing, axis, first, second, extentFirst, extentSecond );

    const Float32 angle = GetTwistAngle( twist, axis );
    if ( angle < limit.twistMinimum - SwingTwistSlack || angle > limit.twistMaximum + SwingTwistSlack )
    {
        // the nearer end of the range, measured along the circle
        const Float32 clamped = CircularDistance( angle, limit.twistMinimum ) <= CircularDistance( angle, limit.twistMaximum ) ?
                                limit.twistMinimum : limit.twistMaximum;
        twist = RotationAbout( axis, clamped );
        changed = true;
    }

    if ( !changed )
        return rotation;

    const MATH::TFloat32Quaternion result = NormalizedInline( Compose( swing, twist ) );
    return result.Dot( rotation ) < 0.0f ? -result : result;
}

/*-------------------------------------------------------------------------*/

/** The margin by which the quick test stays inside the limit: half twist angles in radians and the normalised ellipse value */
static const Float32 SwingTwistQuickTwistMargin = 1.0e-3f;
static const Float32 SwingTwistQuickSwingMargin = 1.0e-3f;
/** The largest 1 / tan( swing / 4 ) of the quick test: narrower cones go to Clamp(), the rounding of the test grows with it */
static const Float32 SwingTwistQuickLargestSwingScale = 100.0f;
/** A tangent bound that every rotation the quick test accepts satisfies */
static const Float32 SwingTwistQuickNoBound = 1.0e30f;

/*-------------------------------------------------------------------------*/

CSwingTwist::SPreparedLimit::SPreparedLimit( void )
    : axis()
    , first()
    , second()
    , extentFirst( 0.0f )
    , extentSecond( 0.0f )
    , swingScaleFirst( 0.0f )
    , swingScaleSecond( 0.0f )
    , twistTangentMinimum( 0.0f )
    , twistTangentMaximum( 0.0f )
    , unlimited( true )
    , testable( false )
{
}

/*-------------------------------------------------------------------------*/

void
CSwingTwist::PrepareLimit( const MATH::TFloat32Vector3D& twistAxis      ,
                           const MATH::TFloat32Vector3D& swingReference ,
                           const CJointLimit& limit                     ,
                           SPreparedLimit& prepared                     ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    prepared = SPreparedLimit();
    if ( !limit.enabled )
        return;
    if ( !TryUnit( twistAxis, prepared.axis ) || !GetSwingBasis( prepared.axis, swingReference, prepared.first, prepared.second ) )
        return;
    prepared.unlimited = false;

    // the swing: the ellipse of Clamp() in the plane of tan( angle / 4 ), scaled to the unit circle
    prepared.extentFirst = SwingExtent( limit.swingFirst );
    prepared.extentSecond = SwingExtent( limit.swingSecond );
    if ( !( prepared.extentFirst * SwingTwistQuickLargestSwingScale >= 1.0f ) || !( prepared.extentSecond * SwingTwistQuickLargestSwingScale >= 1.0f ) )
        return;
    prepared.swingScaleFirst = 1.0f / prepared.extentFirst;
    prepared.swingScaleSecond = 1.0f / prepared.extentSecond;

    // the twist: the accepted range of Clamp() tightened by the margin, as tangents of half angles. The quick test only
    // accepts half angles below atan( sqrt( 99 ) ) ( about 1.4706 ) in size: bounds beyond that bound nothing.
    const Float32 halfPi = 0.5f * SwingTwistPi;
    const Float32 lowest = 0.5f * ( limit.twistMinimum - SwingTwistSlack ) + SwingTwistQuickTwistMargin;
    const Float32 highest = 0.5f * ( limit.twistMaximum + SwingTwistSlack ) - SwingTwistQuickTwistMargin;
    if ( !( lowest <= highest ) )
        return;
    prepared.twistTangentMinimum = lowest > -halfPi + 1.0e-3f ? tanf( lowest ) : -SwingTwistQuickNoBound;
    prepared.twistTangentMaximum = highest < halfPi - 1.0e-3f ? tanf( highest ) : SwingTwistQuickNoBound;
    prepared.testable = true;
}

/*-------------------------------------------------------------------------*/

bool
CSwingTwist::IsWithin( const MATH::TFloat32Quaternion& rotation ,
                       const SPreparedLimit& prepared           ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( prepared.unlimited )
        return true;
    if ( !prepared.testable )
        return false;

    // the twist as in Decompose(), without normalising: every quantity below does not depend on the length
    const MATH::TFloat32Vector3D& axis = prepared.axis;
    const Float32 along = rotation.x * axis.x + rotation.y * axis.y + rotation.z * axis.z;
    const Float32 squaredLength = rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w;
    const Float32 squaredTwistLength = along * along + rotation.w * rotation.w;
    // away from a swing of 180 degrees and from twists of 180 degrees, where the rounding of the test grows
    if ( !( squaredTwistLength > 0.01f * squaredLength ) || !( rotation.w * rotation.w > 0.01f * squaredTwistLength ) )
        return false;

    // twist angle = 2 atan( along / w ) on the hemisphere of a non-negative w
    const Float32 w = fabsf( rotation.w );
    const Float32 signedAlong = rotation.w < 0.0f ? -along : along;
    if ( signedAlong < w * prepared.twistTangentMinimum || signedAlong > w * prepared.twistTangentMaximum )
        return false;

    // swing = rotation * conjugate( twist ) with twist = ( axis along, w ); tan( swing angle / 4 ) along the tilt is
    // ( v x axis ) / ( |w| + |swing| ). Plain arithmetic: the margin covers its rounding.
    const Float32 tx = -axis.x * along;
    const Float32 ty = -axis.y * along;
    const Float32 tz = -axis.z * along;
    const Float32 tw = rotation.w;
    const Float32 sx = rotation.w * tx + rotation.x * tw + rotation.y * tz - rotation.z * ty;
    const Float32 sy = rotation.w * ty - rotation.x * tz + rotation.y * tw + rotation.z * tx;
    const Float32 sz = rotation.w * tz + rotation.x * ty - rotation.y * tx + rotation.z * tw;
    const Float32 sw = rotation.w * tw - rotation.x * tx - rotation.y * ty - rotation.z * tz;
    const Float32 cx = sy * axis.z - sz * axis.y;
    const Float32 cy = sz * axis.x - sx * axis.z;
    const Float32 cz = sx * axis.y - sy * axis.x;
    const MATH::TFloat32Vector3D& first = prepared.first;
    const MATH::TFloat32Vector3D& second = prepared.second;
    const Float32 u = ( cx * first.x + cy * first.y + cz * first.z ) * prepared.swingScaleFirst;
    const Float32 v = ( cx * second.x + cy * second.y + cz * second.z ) * prepared.swingScaleSecond;
    const Float32 denominator = fabsf( sw ) + sqrtf( sx * sx + sy * sy + sz * sz + sw * sw );
    return u * u + v * v <= ( 1.0f - SwingTwistQuickSwingMargin ) * denominator * denominator;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
