/*
 *  animpluginOGRE: drives the rig logic of a face: raw controls in, joint corrections and morph weights out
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#include "gucefANIMATION_CRigLogicPoseModifier.h"
#define GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H
#include "animpluginOGRE_CRigLogicMorphSink.h"
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICMORPHSINK_H ? */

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

/**
 *  Puts the rig logic of a face (the document that CRigLogicCook writes as "<name>.guprig.<codec>" and names with the node property
 *  "gucefRigLogic") to work on an entity: the application sets controls by name, Update() evaluates the rig, adds the joint corrections
 *  to a local pose and sets the weights of the blend shapes on the morph weights of the entity.
 *
 *  Bind() gives the definition to a CRigLogicPoseModifier, binds that to the skeleton definition (the joints of the rig act on the bones
 *  named like them) and binds a CRigLogicMorphSink (blend shape i drives the pose of the mesh named like it) to the morph weight applier
 *  when there is one. A control is a raw control by its name, or a GUI control (the table of the definition maps those to the raw
 *  controls), see SetControl().
 *
 *  Update() takes a local pose of the skeleton definition: the corrections of the joints are added to it as the pose modifier does
 *  (its mode "pose": deltas on the incoming pose). The pose is then applied to the entity by the owner of the pose (COgreAnimatedEntity
 *  does that after its driver). The weights go to the morph weight applier, whose Apply() is called here. Allocates nothing.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreRigLogicDriver
{
    public:

    COgreRigLogicDriver( void );

    ~COgreRigLogicDriver();

    /**
     *  Binds a copy of 'definition' to the skeleton; the blend shapes drive the poses of 'applier', which must be attached and outlive the
     *  driver (NULL: the weights are not applied). False, with the reason in 'problem', for an invalid definition or a skeleton none of
     *  whose bones is a joint of the rig. Allocates
     */
    bool Bind( const ANIMATION::CRigLogicDefinition& definition, const ANIMATION::TSkeletonDefinitionPtr& skeleton, COgreMorphWeightApplier* applier, CORE::CString& problem );

    /** Reads the file "<name>.guprig.<codec>" of the resource group (CRigLogicFile) and binds it */
    bool Load( const Ogre::String& resourceName, const Ogre::String& group, const ANIMATION::TSkeletonDefinitionPtr& skeleton, COgreMorphWeightApplier* applier, CORE::CString& problem );

    void Unbind( void );

    bool IsBound( void ) const;

    /** Sets the control of that name: the raw control, else the GUI control; false for a name the rig has neither of */
    bool SetControl( const CORE::CString& name, Float32 value );

    bool SetRawControl( const CORE::CString& name, Float32 value );

    bool SetGuiControl( const CORE::CString& name, Float32 value );

    /** The number of blend shapes that drive a pose of the applier */
    UInt32 GetDrivenBlendShapeCount( void ) const;

    /** Evaluates the rig and adds its joint corrections to 'local' (the bone count of the skeleton definition); applies the morph weights. False when unbound or the pose is of another bone count */
    bool Update( Float32 dt, ANIMATION::CPose& local ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The modifier, for its settings (level of detail, base pose) and the instance with the controls */
    ANIMATION::CRigLogicPoseModifier& GetModifier( void );

    private:

    COgreRigLogicDriver( const COgreRigLogicDriver& src );              /**< not implemented */
    COgreRigLogicDriver& operator=( const COgreRigLogicDriver& src );   /**< not implemented */

    private:

    ANIMATION::CRigLogicPoseModifier m_modifier;
    CRigLogicMorphSink m_sink;
    ANIMATION::TSkeletonDefinitionPtr m_skeleton;
    COgreMorphWeightApplier* m_applier;
    ANIMATION::CAnimationParameterBlock m_parameters;
    ANIMATION::CModelSpacePose m_model;
    UInt32 m_drivenShapes;
    bool m_isBound;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H ? */
