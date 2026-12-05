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

#include "gucefANIMATION_PoseArrayFunctions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Quaternion TQuat;
typedef MATH::TFloat32Vector4D TVec4;
typedef MATH::CTVector4Ops< Float32 > TVec4Ops;

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE TVec4
QuatAsVector( const TQuat& q ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return TVec4( q.x, q.y, q.z, q.w );
}

/*-------------------------------------------------------------------------*/

/** a ( 1 - t ) + b t through the SIMD backend */
static GUCEF_MATH_FORCE_INLINE void
LerpVector( const TVec4& a, const TVec4& b, Float32 t, TVec4& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVec4 scaledA;
    TVec4 scaledB;
    TVec4Ops::Multiply( a, 1.0f - t, scaledA );
    TVec4Ops::Multiply( b, t, scaledB );
    TVec4Ops::Add( scaledA, scaledB, out );
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE TQuat
NlerpOne( const TQuat& a, const TQuat& b, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // Nlerp normalises, which may change the last bit of a: the end point is returned as it is
    if ( 0.0f == t )
        return a;
    return TQuat::Nlerp( a, b, t );
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE TQuat
SlerpOne( const TQuat& a, const TQuat& b, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0.0f == t )
        return a;
    return TQuat::Slerp( a, b, t );
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE TQuat
AdditiveRotation( const TQuat& base, const TQuat& delta, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0.0f == weight )
        return base;
    if ( 1.0f == weight )
        return delta * base;
    return TQuat::Slerp( TQuat::Identity(), delta, weight ) * base;
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE void
AdditiveTranslation( const TVec4& base, const TVec4& delta, Float32 weight, TVec4& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TVec4 scaled;
    TVec4Ops::Multiply( delta, weight, scaled );
    TVec4Ops::Add( base, scaled, out );
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE void
AdditiveScale( const TVec4& base, const TVec4& delta, Float32 weight, TVec4& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0.0f == weight )
    {
        out = base;
        return;
    }
    const TVec4 one( 1.0f, 1.0f, 1.0f, 1.0f );
    TVec4 factor;
    LerpVector( one, delta, weight, factor );
    out = base.ComponentMultiply( factor );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
BlendRotationsNlerp( const TQuat* a, const TQuat* b, Float32 t, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = NlerpOne( a[ i ], b[ i ], t );
}

/*-------------------------------------------------------------------------*/

void
BlendRotationsNlerpWeighted( const TQuat* a, const TQuat* b, const Float32* weights, Float32 t, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = NlerpOne( a[ i ], b[ i ], t * weights[ i ] );
}

/*-------------------------------------------------------------------------*/

void
BlendRotationsSlerp( const TQuat* a, const TQuat* b, Float32 t, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = SlerpOne( a[ i ], b[ i ], t );
}

/*-------------------------------------------------------------------------*/

void
BlendRotationsSlerpWeighted( const TQuat* a, const TQuat* b, const Float32* weights, Float32 t, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = SlerpOne( a[ i ], b[ i ], t * weights[ i ] );
}

/*-------------------------------------------------------------------------*/

void
LerpVectors( const TVec4* a, const TVec4* b, Float32 t, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        LerpVector( a[ i ], b[ i ], t, out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
LerpVectorsWeighted( const TVec4* a, const TVec4* b, const Float32* weights, Float32 t, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 weight = t * weights[ i ];
        if ( 0.0f == weight )
            out[ i ] = a[ i ];
        else
            LerpVector( a[ i ], b[ i ], weight, out[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
AccumulateRotations( const TQuat* reference, const TQuat* in, Float32 weight, TQuat* accumulator, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
    {
        const TQuat& q = in[ i ];
        const Float32 signedWeight = reference[ i ].Dot( q ) < 0.0f ? -weight : weight;
        TVec4 scaled;
        TVec4 sum;
        TVec4Ops::Multiply( QuatAsVector( q ), signedWeight, scaled );
        TVec4Ops::Add( QuatAsVector( accumulator[ i ] ), scaled, sum );
        accumulator[ i ] = TQuat::FromXYZW( sum.x, sum.y, sum.z, sum.w );
    }
}

/*-------------------------------------------------------------------------*/

void
AccumulateVectors( const TVec4* in, Float32 weight, TVec4* accumulator, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
    {
        TVec4 scaled;
        TVec4Ops::Multiply( in[ i ], weight, scaled );
        TVec4Ops::Add( accumulator[ i ], scaled, accumulator[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
ScaleVectors( const TVec4* in, Float32 factor, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        TVec4Ops::Multiply( in[ i ], factor, out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
NormalizeRotations( const TQuat* in, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // Normalized() gives the identity for a zero or non-finite quaternion
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = in[ i ].Normalized();
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveRotations( const TQuat* base, const TQuat* delta, Float32 weight, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = AdditiveRotation( base[ i ], delta[ i ], weight );
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveRotationsWeighted( const TQuat* base, const TQuat* delta, const Float32* weights, Float32 weight, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = AdditiveRotation( base[ i ], delta[ i ], weight * weights[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveTranslations( const TVec4* base, const TVec4* delta, Float32 weight, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        AdditiveTranslation( base[ i ], delta[ i ], weight, out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveTranslationsWeighted( const TVec4* base, const TVec4* delta, const Float32* weights, Float32 weight, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 w = weight * weights[ i ];
        if ( 0.0f == w )
            out[ i ] = base[ i ];
        else
            AdditiveTranslation( base[ i ], delta[ i ], w, out[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveScales( const TVec4* base, const TVec4* delta, Float32 weight, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        AdditiveScale( base[ i ], delta[ i ], weight, out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ApplyAdditiveScalesWeighted( const TVec4* base, const TVec4* delta, const Float32* weights, Float32 weight, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        AdditiveScale( base[ i ], delta[ i ], weight * weights[ i ], out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ComputeAdditiveRotations( const TQuat* pose, const TQuat* reference, TQuat* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = pose[ i ] * reference[ i ].Conjugate();
}

/*-------------------------------------------------------------------------*/

void
ComputeAdditiveTranslations( const TVec4* pose, const TVec4* reference, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        TVec4Ops::Subtract( pose[ i ], reference[ i ], out[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ComputeAdditiveScales( const TVec4* pose, const TVec4* reference, TVec4* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
    {
        const TVec4& p = pose[ i ];
        const TVec4& r = reference[ i ];
        out[ i ] = TVec4( 0.0f == r.x ? 1.0f : p.x / r.x ,
                          0.0f == r.y ? 1.0f : p.y / r.y ,
                          0.0f == r.z ? 1.0f : p.z / r.z ,
                          0.0f == r.w ? 1.0f : p.w / r.w );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
