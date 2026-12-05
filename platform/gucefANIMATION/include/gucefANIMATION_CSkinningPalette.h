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

#ifndef GUCEF_ANIMATION_CSKINNINGPALETTE_H
#define GUCEF_ANIMATION_CSKINNINGPALETTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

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

class CSkeletonDefinition;

/*-------------------------------------------------------------------------*/

/**
 *  The skinning matrices of one skeleton: palette[ i ] = model[ i ] * inverseBind[ i ] (column vectors, gucefMATH
 *  conventions), the transform from the bind-pose model space of a vertex to its posed model space.
 *
 *  Bind() copies the inverse bind matrices of the skeleton into a contiguous array and sizes the palette (it allocates);
 *  Compute() is realtime-safe: the rotations go through the batch function MATH::QuaternionsToMatrices, scale and
 *  translation are written into those matrices, and MATH::MultiplyMatrices applies the inverse binds, both with
 *  MATHBATCH_REALTIME (SCALAR and SIMD providers only).
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkinningPalette
{
    public:

    CSkinningPalette( void );

    /** Copies the inverse bind matrices of 'skeleton'; the palette holds identities until Compute() */
    void Bind( const CSkeletonDefinition& skeleton );

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False, nothing computed, when the pose has another bone count than the bound skeleton */
    bool Compute( const CModelSpacePose& modelPose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** GetBoneCount() matrices; NULL when nothing is bound */
    const MATH::TFloat32Matrix4D* GetMatrices( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Writes the upper three rows of every matrix, 12 Float32 per bone in row-major order (m00 m01 m02 m03 m10 ...),
     *  the layout of GPU bone buffers and Ogre's 3x4 skinning. 'out' holds 12 * GetBoneCount() values.
     */
    void CopyTo3x4Rows( Float32* out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< MATH::TFloat32Matrix4D > TMatrixVector;

    TMatrixVector m_inverseBinds;
    TMatrixVector m_palette;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSKINNINGPALETTE_H ? */
