/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgrePoseApplier;

/*-------------------------------------------------------------------------*/

/**
 *  Model space joint positions and bone segments of a skeleton for debug drawing: the caller draws them with its own
 *  renderer. One joint per bone of the definition, one segment per bone with
 *  a parent, from the parent joint to the joint of the bone.
 *
 *  Two sources: a local pose of the definition (what gucefANIMATION evaluated), or the derived transforms of the Ogre
 *  bones a pose applier drives (what Ogre skins with); comparing both shows a binding problem. The arrays are sized
 *  when the bone count changes; with the same skeleton an update allocates nothing.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreDebugSkeletonData
{
    public:

    /** A bone drawn as a line from the joint of its parent to its own joint */
    struct SSegment
    {
        UInt32 parentJoint;
        UInt32 childJoint;

        SSegment( void ) : parentJoint( 0 ), childJoint( 0 ) {}
    };

    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;
    typedef GUCEF::vector< SSegment > TSegmentVector;
    typedef GUCEF::vector< bool > TBoolVector;

    COgreDebugSkeletonData( void );

    /** From a local pose of the definition; false when the pose has another bone count */
    bool Update( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CPose& localPose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  From the derived positions of the Ogre bones the applier drives, in the space of the skeleton (the entity),
     *  as Ogre computes them after updating the transforms of the skeleton; joints of bones that drive no Ogre bone are
     *  invalid. False when the applier is unbound
     */
    bool Update( const COgrePoseApplier& applier ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetJointCount( void ) const;

    const TVectorVector& GetJointPositions( void ) const;

    /** Whether the joint has a position: false for a bone without an Ogre bone */
    bool IsJointValid( UInt32 joint ) const;

    /** The segments of bones whose joint and parent joint are valid */
    const TSegmentVector& GetSegments( void ) const;

    private:

    void Resize( const ANIMATION::CSkeletonDefinition& skeleton );

    void BuildSegments( const ANIMATION::CSkeletonDefinition& skeleton ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    ANIMATION::CModelSpacePose m_modelPose;
    TVectorVector m_joints;
    TBoolVector m_valid;
    TSegmentVector m_segments;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H ? */
