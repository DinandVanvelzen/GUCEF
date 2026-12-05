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

#ifndef GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H
#include "gucefANIMATION_PoseArrayFunctions.h"
#define GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H
#endif /* GUCEF_ANIMATION_POSEARRAYFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#include "gucefANIMATION_CBoneMask.h"
#define GUCEF_ANIMATION_CBONEMASK_H
#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */

#include "gucefANIMATION_CPoseBlender.h"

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

static GUCEF_MATH_FORCE_INLINE bool
SameBoneCount( const CPose& a, const CPose& b, const CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const bool same = a.GetBoneCount() == b.GetBoneCount() && a.GetBoneCount() == out.GetBoneCount();
    GUCEF_ANIMATION_ASSERT( same );
    return same;
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE void
UniteFlags( const UInt8* a, const UInt8* b, UInt8* out, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 i=0; i<count; ++i )
        out[ i ] = static_cast< UInt8 >( a[ i ] | b[ i ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPoseBlender::Blend( const CPose& a                  ,
                     const CPose& b                  ,
                     Float32 t                       ,
                     CPose& out                      ,
                     TRotationBlendMode rotationMode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !SameBoneCount( a, b, out ) )
        return false;
    const UInt32 count = out.GetBoneCount();
    if ( ROTATIONBLENDMODE_SLERP == rotationMode )
        BlendRotationsSlerp( a.GetRotations(), b.GetRotations(), t, out.GetRotations(), count );
    else
        BlendRotationsNlerp( a.GetRotations(), b.GetRotations(), t, out.GetRotations(), count );
    LerpVectors( a.GetTranslations(), b.GetTranslations(), t, out.GetTranslations(), count );
    LerpVectors( a.GetScales(), b.GetScales(), t, out.GetScales(), count );
    UniteFlags( a.GetFlagArray(), b.GetFlagArray(), out.GetFlagArray(), count );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPoseBlender::BlendN( const CPose* const* poses ,
                      const Float32* weights    ,
                      UInt32 count              ,
                      CPose& out                ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 boneCount = out.GetBoneCount();
    Float32 totalWeight = 0.0f;
    const CPose* reference = GUCEF_NULL;
    for ( UInt32 k=0; k<count; ++k )
    {
        GUCEF_ANIMATION_ASSERT( poses[ k ] != &out && poses[ k ]->GetBoneCount() == boneCount );
        if ( poses[ k ] == &out || poses[ k ]->GetBoneCount() != boneCount )
            return false;
        if ( weights[ k ] > 0.0f )
        {
            totalWeight += weights[ k ];
            if ( GUCEF_NULL == reference )
                reference = poses[ k ];
        }
    }
    if ( GUCEF_NULL == reference || !( totalWeight > 0.0f ) )
        return false;

    // zero the accumulators, then add every source; the hemisphere reference is the first contributing source
    const MATH::TFloat32Quaternion zeroRotation = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f );
    const MATH::TFloat32Vector4D zero( 0.0f, 0.0f, 0.0f, 0.0f );
    MATH::TFloat32Quaternion* rotations = out.GetRotations();
    MATH::TFloat32Vector4D* translations = out.GetTranslations();
    MATH::TFloat32Vector4D* scales = out.GetScales();
    UInt8* flags = out.GetFlagArray();
    for ( UInt32 i=0; i<boneCount; ++i )
    {
        rotations[ i ] = zeroRotation;
        translations[ i ] = zero;
        scales[ i ] = zero;
        flags[ i ] = 0;
    }
    for ( UInt32 k=0; k<count; ++k )
    {
        const Float32 weight = weights[ k ];
        if ( !( weight > 0.0f ) )
            continue;
        const CPose& source = *poses[ k ];
        AccumulateRotations( reference->GetRotations(), source.GetRotations(), weight, rotations, boneCount );
        AccumulateVectors( source.GetTranslations(), weight, translations, boneCount );
        AccumulateVectors( source.GetScales(), weight, scales, boneCount );
        UniteFlags( flags, source.GetFlagArray(), flags, boneCount );
    }
    NormalizeRotations( rotations, rotations, boneCount );
    const Float32 inverseWeight = 1.0f / totalWeight;
    ScaleVectors( translations, inverseWeight, translations, boneCount );
    ScaleVectors( scales, inverseWeight, scales, boneCount );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPoseBlender::ApplyAdditive( const CPose& base     ,
                             const CPose& additive ,
                             Float32 weight        ,
                             CPose& out            ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !SameBoneCount( base, additive, out ) )
        return false;
    const UInt32 count = out.GetBoneCount();
    ApplyAdditiveRotations( base.GetRotations(), additive.GetRotations(), weight, out.GetRotations(), count );
    ApplyAdditiveTranslations( base.GetTranslations(), additive.GetTranslations(), weight, out.GetTranslations(), count );
    ApplyAdditiveScales( base.GetScales(), additive.GetScales(), weight, out.GetScales(), count );
    UniteFlags( base.GetFlagArray(), additive.GetFlagArray(), out.GetFlagArray(), count );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPoseBlender::BlendMasked( const CPose& a                  ,
                           const CPose& b                  ,
                           const CBoneMask& mask           ,
                           Float32 t                       ,
                           CPose& out                      ,
                           TRotationBlendMode rotationMode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !SameBoneCount( a, b, out ) )
        return false;
    const UInt32 count = out.GetBoneCount();
    GUCEF_ANIMATION_ASSERT( mask.GetBoneCount() == count );
    if ( mask.GetBoneCount() != count )
        return false;
    const Float32* weights = mask.GetWeights();
    if ( ROTATIONBLENDMODE_SLERP == rotationMode )
        BlendRotationsSlerpWeighted( a.GetRotations(), b.GetRotations(), weights, t, out.GetRotations(), count );
    else
        BlendRotationsNlerpWeighted( a.GetRotations(), b.GetRotations(), weights, t, out.GetRotations(), count );
    LerpVectorsWeighted( a.GetTranslations(), b.GetTranslations(), weights, t, out.GetTranslations(), count );
    LerpVectorsWeighted( a.GetScales(), b.GetScales(), weights, t, out.GetScales(), count );
    // b contributes only to bones it has weight on
    const UInt8* flagsA = a.GetFlagArray();
    const UInt8* flagsB = b.GetFlagArray();
    UInt8* flags = out.GetFlagArray();
    for ( UInt32 i=0; i<count; ++i )
        flags[ i ] = static_cast< UInt8 >( 0.0f != t * weights[ i ] ? ( flagsA[ i ] | flagsB[ i ] ) : flagsA[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPoseBlender::ApplyAdditiveMasked( const CPose& base     ,
                                   const CPose& additive ,
                                   const CBoneMask& mask ,
                                   Float32 weight        ,
                                   CPose& out            ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !SameBoneCount( base, additive, out ) )
        return false;
    const UInt32 count = out.GetBoneCount();
    GUCEF_ANIMATION_ASSERT( mask.GetBoneCount() == count );
    if ( mask.GetBoneCount() != count )
        return false;
    const Float32* weights = mask.GetWeights();
    ApplyAdditiveRotationsWeighted( base.GetRotations(), additive.GetRotations(), weights, weight, out.GetRotations(), count );
    ApplyAdditiveTranslationsWeighted( base.GetTranslations(), additive.GetTranslations(), weights, weight, out.GetTranslations(), count );
    ApplyAdditiveScalesWeighted( base.GetScales(), additive.GetScales(), weights, weight, out.GetScales(), count );
    const UInt8* flagsBase = base.GetFlagArray();
    const UInt8* flagsAdditive = additive.GetFlagArray();
    UInt8* flags = out.GetFlagArray();
    for ( UInt32 i=0; i<count; ++i )
        flags[ i ] = static_cast< UInt8 >( 0.0f != weight * weights[ i ] ? ( flagsBase[ i ] | flagsAdditive[ i ] ) : flagsBase[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPoseBlender::MakeAdditive( const CPose& pose      ,
                            const CPose& reference ,
                            CPose& out             ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !SameBoneCount( pose, reference, out ) )
        return false;
    const UInt32 count = out.GetBoneCount();
    ComputeAdditiveRotations( pose.GetRotations(), reference.GetRotations(), out.GetRotations(), count );
    ComputeAdditiveTranslations( pose.GetTranslations(), reference.GetTranslations(), out.GetTranslations(), count );
    ComputeAdditiveScales( pose.GetScales(), reference.GetScales(), out.GetScales(), count );
    if ( &out != &pose )
    {
        const UInt8* flags = pose.GetFlagArray();
        UInt8* outFlags = out.GetFlagArray();
        for ( UInt32 i=0; i<count; ++i )
            outFlags[ i ] = flags[ i ];
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
