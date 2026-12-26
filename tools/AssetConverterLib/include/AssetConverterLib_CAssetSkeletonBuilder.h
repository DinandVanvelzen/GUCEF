/*
 *  AssetConverterLib: the skeletons of a scene as gucefANIMATION skeleton definitions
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

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace ANIMATION { class CSkeletonDefinition; }

namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  Builds the gucefANIMATION skeleton definition of the skins of a scene.
 *
 *  Skins that share a joint, or whose joints hang below one another, are one skeleton: the meshes of a character each
 *  have a skin over a part of the same armature (GroupSkins()). The joints of a group are the bones; the parent of a
 *  bone is the nearest ancestor node that is a joint of the group; the transforms of the nodes between two joints (and
 *  above a root joint) belong to the offset of the lower joint. The binding pose is that of the inverse bind matrices
 *  (of the skin with the most joints; the matrices of the other skins of the group are brought into its space through
 *  a shared joint), as the Ogre skeleton cooker takes it; a joint without a matrix binds at its rest pose. Bone names
 *  are the node names, made unique. The roles of bones that rig edits set ("roles" of CAssetScene::rig) become the
 *  role hints of the bones.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSkeletonBuilder
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< TUInt32Vector > TSkinGroupVector;

    /** The scene side of one bone */
    class SJoint
    {
        public:

        UInt32 node;                                /**< the node of the joint */
        MATH::TFloat32Matrix4D parentOffset;        /**< from the frame of the parent node of the joint to that of the parent bone (the scene for a root bone), at rest */
        TUInt32Vector offsetNodes;                  /**< the nodes between the joint and its parent bone, nearest first */

        SJoint( void ) : node( 0 ), parentOffset( MATH::TFloat32Matrix4D::Identity() ), offsetNodes() {}
    };
    typedef GUCEF::vector< SJoint > TJointVector;

    /**
     *  The skins of the scene in groups that make one skeleton each. In a group the skin with the most joints comes
     *  first; the groups are ordered by their number of joints, the largest first. Skins without a valid joint are
     *  left out.
     */
    static void GroupSkins( const CAssetScene& scene, TSkinGroupVector& groups );

    /**
     *  @param skins        the skins of one skeleton, as a group of GroupSkins()
     *  @param skeletonId   the id of the definition
     *  @param skeleton     receives the definition
     *  @param joints       receives the scene side of every bone, in the order of the definition
     *  @param report       receives approximations and why it failed, may be NULL
     *  @return false, leaving the outputs unchanged, when no definition can be made
     */
    static bool Build( const CAssetScene& scene                 ,
                       const TUInt32Vector& skins               ,
                       const CORE::CString& skeletonId          ,
                       ANIMATION::CSkeletonDefinition& skeleton ,
                       TJointVector& joints                     ,
                       CConversionReport* report                );

    /**
     *  Splits an affine matrix into a transform. False for a matrix with shear or without three axes: the transform is
     *  then the closest the matrix gives (translation and, where it has them, scale and rotation).
     */
    static bool ToTransform( const MATH::TFloat32Matrix4D& matrix, MATH::TFloat32Transform3D& transform );

    private:

    CAssetSkeletonBuilder( void );
    ~CAssetSkeletonBuilder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */
