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

#ifndef GUCEF_ANIMATION_CMODIFIERNODE_H
#define GUCEF_ANIMATION_CMODIFIERNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H
#include "gucefANIMATION_CPoseModifierRegistry.h"
#define GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H
#endif /* GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H ? */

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
 *  Node kind "modifier": a pose modifier of the modifier registry
 *  (CPoseModifierRegistry) applied to the pose of an input. Settings: "type" (the modifier type, required),
 *  "settings" (an object, the settings of the modifier), "input" (a node name), "weight" (a constant in [0, 1],
 *  default 1) or "weightParam" (a parameter that replaces it).
 *  A modifier node without "input" is a post modifier: it is listed in the "post" member of a layer node, which
 *  updates it and applies it to its result (ApplyTo()); evaluated on its own it fails. The model space pose a modifier
 *  needs is computed from the local pose before each application.
 *  History dependent when its modifier is stateful.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CModifierNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CModifierNode( void );

    virtual ~CModifierNode() GUCEF_VIRTUAL_OVERRIDE;

    static bool ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                    const CAnimationParameterBlock& parameters      ,
                                    CORE::CString::StringVector& inputs             ,
                                    CORE::CString& problem                          );

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHistoryDependent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the node has an input; one without is a post modifier of a layer node */
    bool HasInput( void ) const;

    /** Applies the modifier to a pose with the weight of the last update */
    bool ApplyTo( CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The modifier, NULL before instantiation; for the game to configure it further (a ground probe, a target) */
    CIPoseModifier* GetModifier( void ) const;

    private:

    CModifierNode( const CModifierNode& src );              /**< not implemented */
    CModifierNode& operator=( const CModifierNode& src );   /**< not implemented */

    private:

    CIAnimationGraphNode* m_input;
    CPoseModifierRegistry::TProductPtr m_modifier;
    CIPoseModifier* m_modifierObject;              /**< of m_modifier, for the hot path */
    TSkeletonDefinitionPtr m_skeleton;
    const CSkeletonDefinition* m_skeletonObject;
    CModelSpacePose m_model;
    CAnimationParameterBlock::SReference m_weightParameter;
    Float32 m_constantWeight;
    Float32 m_weight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMODIFIERNODE_H ? */
