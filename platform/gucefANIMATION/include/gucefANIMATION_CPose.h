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

#ifndef GUCEF_ANIMATION_CPOSE_H
#define GUCEF_ANIMATION_CPOSE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The local transforms (relative to the parent bone) of the bones of one skeleton, channel-separated over one
 *  allocation:
 *
 *  | rotations: TFloat32Quaternion[ n ] | translations: TFloat32Vector4D[ n ] | scales: TFloat32Vector4D[ n ] | flags: UInt8[ n ] |
 *
 *  Translations and scales are padded to 4 components (w is 0 and carries no meaning) so the CTVector4Ops SIMD
 *  backends apply to them; the start of every array is 16-byte aligned. The bone count is fixed at construction or by
 *  Reserve(), which allocates and is not for the hot path. Every other member function is realtime-safe.
 *
 *  The flags mark bones a source has written (POSEFLAG_WRITTEN: partial clips, masks); whoever evaluates into a pose
 *  clears them first.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CPose
{
    public:

    enum EPoseFlag
    {
        POSEFLAG_WRITTEN = 0x01     /**< a source wrote the bone */
    };

    CPose( void );

    /** A pose of 'boneCount' identity transforms */
    explicit CPose( UInt32 boneCount );

    CPose( const CPose& src );

    virtual ~CPose();

    /** Allocates when the bone counts differ */
    CPose& operator=( const CPose& src );

    /** Sets the bone count and makes every transform the identity; allocates when the count changes */
    void Reserve( UInt32 boneCount );

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Copies transforms and flags; the bone counts must be equal (debug assertion, nothing copied otherwise) */
    bool CopyFrom( const CPose& src ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Every transform the identity, every flag cleared */
    void SetIdentity( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ClearFlags( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Per bone ( 'bone' must be below GetBoneCount() )                    */
    /*---------------------------------------------------------------------*/

    const MATH::TFloat32Quaternion& GetRotation( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetRotation( UInt32 bone, const MATH::TFloat32Quaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Vector3D GetTranslation( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetTranslation( UInt32 bone, const MATH::TFloat32Vector3D& translation ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Vector3D GetScale( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetScale( UInt32 bone, const MATH::TFloat32Vector3D& scale ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Transform3D GetTransform( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetTransform( UInt32 bone, const MATH::TFloat32Transform3D& transform ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt8 GetFlags( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetFlags( UInt32 bone, UInt8 flags ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  The arrays, GetBoneCount() elements each, NULL for a pose of 0 bones */
    /*---------------------------------------------------------------------*/

    MATH::TFloat32Quaternion* GetRotations( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const MATH::TFloat32Quaternion* GetRotations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Vector4D* GetTranslations( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const MATH::TFloat32Vector4D* GetTranslations( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Vector4D* GetScales( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const MATH::TFloat32Vector4D* GetScales( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt8* GetFlagArray( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const UInt8* GetFlagArray( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    void Release( void );

    private:

    UInt8* m_buffer;
    MATH::TFloat32Quaternion* m_rotations;
    MATH::TFloat32Vector4D* m_translations;
    MATH::TFloat32Vector4D* m_scales;
    UInt8* m_flags;
    UInt32 m_boneCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPOSE_H ? */
