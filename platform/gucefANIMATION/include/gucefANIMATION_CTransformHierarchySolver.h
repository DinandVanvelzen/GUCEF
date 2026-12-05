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

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Conversion between local transforms (relative to the parent) and model space transforms for arrays of bones in
 *  parent-first order (the parent of bone i has an index below i, -1 for a root).
 *
 *  LocalToModel: model[ i ] = Combine( model[ parent ], local[ i ] ), model[ root ] = local[ root ], with
 *  MATH::CTTransform3D::Combine: exact for uniform scale, the TRS approximation (as Ogre and glTF engines use for
 *  bones) for non-uniform scale on a parent. ModelToLocal is its inverse: local[ i ] = Combine( Inverse( model[ parent ] ),
 *  model[ i ] ), exact for uniform scale.
 *
 *  The poses must have the bone count of the parent array (debug assertion; false and nothing written otherwise) and
 *  must be distinct objects. Every function is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTransformHierarchySolver
{
    public:

    static bool LocalToModel( const CSkeletonDefinition& skeleton ,
                              const CPose& localPose              ,
                              CModelSpacePose& modelPose          ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** As above with a parent array of 'boneCount' entries; any pose type for other hierarchies than skeletons */
    static bool LocalToModel( const Int32* parents   ,
                              UInt32 boneCount       ,
                              const CPose& localPose ,
                              CPose& modelPose       ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static bool ModelToLocal( const CSkeletonDefinition& skeleton ,
                              const CModelSpacePose& modelPose    ,
                              CPose& localPose                    ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static bool ModelToLocal( const Int32* parents   ,
                              UInt32 boneCount       ,
                              const CPose& modelPose ,
                              CPose& localPose       ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CTransformHierarchySolver( void );                  /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */
