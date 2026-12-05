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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CTransformHierarchySolver.h"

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

typedef MATH::TFloat32Transform3D TTransform;
typedef MATH::TFloat32Vector4D TVec4;
typedef MATH::TFloat32Vector3D TVec3;

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE TTransform
ReadTransform( const MATH::TFloat32Quaternion* rotations, const TVec4* translations, const TVec4* scales, UInt32 i ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const TVec4& t = translations[ i ];
    const TVec4& s = scales[ i ];
    return TTransform( TVec3( t.x, t.y, t.z ), rotations[ i ], TVec3( s.x, s.y, s.z ) );
}

/*-------------------------------------------------------------------------*/

static GUCEF_MATH_FORCE_INLINE void
WriteTransform( const TTransform& transform, MATH::TFloat32Quaternion* rotations, TVec4* translations, TVec4* scales, UInt32 i ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    rotations[ i ] = transform.rotation;
    translations[ i ] = TVec4( transform.position.x, transform.position.y, transform.position.z, 0.0f );
    scales[ i ] = TVec4( transform.scale.x, transform.scale.y, transform.scale.z, 0.0f );
}

/*-------------------------------------------------------------------------*/

/**
 *  TTransform::Combine( parent, child ) inline on the pose arrays, with the same operations in the same order (the
 *  products through the SIMD backend of CTQuaternionOps that the exported members use): the same results without
 *  calls into gucefMATH per bone. The outputs may not alias the inputs.
 */
static GUCEF_MATH_FORCE_INLINE void
CombineInline( const MATH::TFloat32Quaternion& parentRotation ,
               const TVec4& parentTranslation                 ,
               const TVec4& parentScale                       ,
               const MATH::TFloat32Quaternion& childRotation  ,
               const TVec4& childTranslation                  ,
               const TVec4& childScale                        ,
               MATH::TFloat32Quaternion& rotation             ,
               TVec4& translation                             ,
               TVec4& scale                                   ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    typedef MATH::CTQuaternionOps< Float32 > TQuaternionOps;

    // Rp ( M Rc M ) for M the signs of the parent scale (TTransform::ReflectRotation)
    const bool nx = parentScale.x < 0.0f;
    const bool ny = parentScale.y < 0.0f;
    const bool nz = parentScale.z < 0.0f;
    const bool mirror = ( nx != ny ) != nz;
    const Float32 child[ 4 ] = { ( nx != mirror ) ? MATH::ComponentNegate( childRotation.x ) : childRotation.x,
                                 ( ny != mirror ) ? MATH::ComponentNegate( childRotation.y ) : childRotation.y,
                                 ( nz != mirror ) ? MATH::ComponentNegate( childRotation.z ) : childRotation.z, childRotation.w };
    const Float32 parentQ[ 4 ] = { parentRotation.x, parentRotation.y, parentRotation.z, parentRotation.w };
    Float32 combined[ 4 ];
    TQuaternionOps::Multiply( parentQ, child, combined );

    // the child origin through the parent: Origin() + ( position + R ( S ( Origin() + child position ) ) )
    const Float32 scaled[ 3 ] = { parentScale.x * ( 0.0f + childTranslation.x ), parentScale.y * ( 0.0f + childTranslation.y ),
                                  parentScale.z * ( 0.0f + childTranslation.z ) };
    Float32 rotated[ 3 ];
    TQuaternionOps::Rotate( parentQ, scaled, rotated );

    rotation = MATH::TFloat32Quaternion::FromXYZW( combined[ 0 ], combined[ 1 ], combined[ 2 ], combined[ 3 ] );
    translation = TVec4( 0.0f + ( parentTranslation.x + rotated[ 0 ] ), 0.0f + ( parentTranslation.y + rotated[ 1 ] ),
                         0.0f + ( parentTranslation.z + rotated[ 2 ] ), 0.0f );
    scale = TVec4( parentScale.x * childScale.x, parentScale.y * childScale.y, parentScale.z * childScale.z, 0.0f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CTransformHierarchySolver::LocalToModel( const CSkeletonDefinition& skeleton ,
                                         const CPose& localPose              ,
                                         CModelSpacePose& modelPose          ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return LocalToModel( skeleton.GetParentArray(), skeleton.GetBoneCount(), localPose, modelPose );
}

/*-------------------------------------------------------------------------*/

bool
CTransformHierarchySolver::LocalToModel( const Int32* parents   ,
                                         UInt32 boneCount       ,
                                         const CPose& localPose ,
                                         CPose& modelPose       ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( localPose.GetBoneCount() == boneCount && modelPose.GetBoneCount() == boneCount && &localPose != &modelPose );
    if ( localPose.GetBoneCount() != boneCount || modelPose.GetBoneCount() != boneCount || &localPose == &modelPose )
        return false;

    const MATH::TFloat32Quaternion* localRotations = localPose.GetRotations();
    const TVec4* localTranslations = localPose.GetTranslations();
    const TVec4* localScales = localPose.GetScales();
    MATH::TFloat32Quaternion* modelRotations = modelPose.GetRotations();
    TVec4* modelTranslations = modelPose.GetTranslations();
    TVec4* modelScales = modelPose.GetScales();

    for ( UInt32 i=0; i<boneCount; ++i )
    {
        const Int32 parent = parents[ i ];
        GUCEF_ANIMATION_ASSERT( parent < static_cast< Int32 >( i ) );
        if ( parent < 0 || parent >= static_cast< Int32 >( i ) )
        {
            modelRotations[ i ] = localRotations[ i ];
            modelTranslations[ i ] = localTranslations[ i ];
            modelScales[ i ] = localScales[ i ];
        }
        else
        {
            const UInt32 p = static_cast< UInt32 >( parent );
            CombineInline( modelRotations[ p ], modelTranslations[ p ], modelScales[ p ], localRotations[ i ], localTranslations[ i ], localScales[ i ],
                           modelRotations[ i ], modelTranslations[ i ], modelScales[ i ] );
        }
    }
    const UInt8* localFlags = localPose.GetFlagArray();
    UInt8* modelFlags = modelPose.GetFlagArray();
    for ( UInt32 i=0; i<boneCount; ++i )
        modelFlags[ i ] = localFlags[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransformHierarchySolver::ModelToLocal( const CSkeletonDefinition& skeleton ,
                                         const CModelSpacePose& modelPose    ,
                                         CPose& localPose                    ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return ModelToLocal( skeleton.GetParentArray(), skeleton.GetBoneCount(), modelPose, localPose );
}

/*-------------------------------------------------------------------------*/

bool
CTransformHierarchySolver::ModelToLocal( const Int32* parents   ,
                                         UInt32 boneCount       ,
                                         const CPose& modelPose ,
                                         CPose& localPose       ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( localPose.GetBoneCount() == boneCount && modelPose.GetBoneCount() == boneCount && &localPose != &modelPose );
    if ( localPose.GetBoneCount() != boneCount || modelPose.GetBoneCount() != boneCount || &localPose == &modelPose )
        return false;

    const MATH::TFloat32Quaternion* modelRotations = modelPose.GetRotations();
    const TVec4* modelTranslations = modelPose.GetTranslations();
    const TVec4* modelScales = modelPose.GetScales();
    MATH::TFloat32Quaternion* localRotations = localPose.GetRotations();
    TVec4* localTranslations = localPose.GetTranslations();
    TVec4* localScales = localPose.GetScales();

    for ( UInt32 i=0; i<boneCount; ++i )
    {
        const Int32 parent = parents[ i ];
        GUCEF_ANIMATION_ASSERT( parent < static_cast< Int32 >( i ) );
        if ( parent < 0 || parent >= static_cast< Int32 >( i ) )
        {
            localRotations[ i ] = modelRotations[ i ];
            localTranslations[ i ] = modelTranslations[ i ];
            localScales[ i ] = modelScales[ i ];
        }
        else
        {
            const TTransform parentModel = ReadTransform( modelRotations, modelTranslations, modelScales, static_cast< UInt32 >( parent ) );
            const TTransform model = ReadTransform( modelRotations, modelTranslations, modelScales, i );
            WriteTransform( TTransform::Combine( parentModel.Inverse(), model ), localRotations, localTranslations, localScales, i );
        }
    }
    const UInt8* modelFlags = modelPose.GetFlagArray();
    UInt8* localFlags = localPose.GetFlagArray();
    for ( UInt32 i=0; i<boneCount; ++i )
        localFlags[ i ] = modelFlags[ i ];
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
