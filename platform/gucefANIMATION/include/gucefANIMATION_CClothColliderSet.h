/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H
#define GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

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
 *  The collision shapes a cloth collides with: spheres, capsules and boxes in the frame of a bone (from the
 *  definition) or fixed in world space (AddSphere(), AddCapsule(), AddBox()). Update() puts the bone shapes in world
 *  space for a pose; PushOut() moves a point out of every shape, keeping the distance 'thickness' to its surface.
 *  Realtime-safe after Bind(); one owner thread at a time.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClothColliderSet
{
    public:

    typedef MATH::TFloat32Vector3D TVector;
    typedef MATH::TFloat32Quaternion TQuaternion;

    CClothColliderSet( void );

    /** Binds the colliders of the definition to the bones of the skeleton; false, with the problem, for a bone that is not in it */
    bool Bind( const CClothDefinition& definition, const CSkeletonDefinition& skeleton, CORE::CString& problem );

    /** A shape in world space, no bone; the index of the shape */
    UInt32 AddSphere( const TVector& center, Float32 radius );
    UInt32 AddCapsule( const TVector& center, const TQuaternion& rotation, Float32 radius, Float32 halfHeight );
    UInt32 AddBox( const TVector& center, const TQuaternion& rotation, const TVector& halfExtents );

    void Clear( void );

    UInt32 GetColliderCount( void ) const;

    /** The shapes of the bones in world space for the pose under the world transform; shapes without bone stay */
    void Update( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Moves 'position' out of every shape to 'thickness' from its surface, one shape after the other in the order of
     *  the set. 'normal' receives the direction of the last push.
     *
     *  @return whether the point was moved
     */
    bool PushOut( TVector& position, Float32 thickness, TVector& normal ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    class SShape
    {
        public:

        CClothDefinition::TColliderShape shape;
        Int32 bone;                         /**< -1: fixed in world space */
        TVector position;                   /**< in the frame of the bone, or the world */
        TQuaternion rotation;
        Float32 radius;
        Float32 halfHeight;
        TVector halfExtents;
        TVector worldPosition;
        TQuaternion worldRotation;
        Float32 worldScale;
    };

    typedef GUCEF::vector< SShape > TShapeVector;

    static bool PushOutOfShape( const SShape& shape, TVector& position, Float32 thickness, TVector& normal ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    TShapeVector m_shapes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H ? */
