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

#ifndef GUCEF_ANIMATION_CLAYERNODE_H
#define GUCEF_ANIMATION_CLAYERNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H
#include "gucefANIMATION_CAnimationLayerStack.h"
#define GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H
#endif /* GUCEF_ANIMATION_CANIMATIONLAYERSTACK_H ? */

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

class CBoneMask;
class CModifierNode;

/*-------------------------------------------------------------------------*/

/**
 *  Node kind "layer": a base input with layers on top, applied in order by a
 *  CAnimationLayerStack. Settings: "base" (a node name, required), "layers" (an array of { "input": node, "mode":
 *  "override" or "additive" (default override), "mask": a mask of the rig profile by name ("upper-body", needs the
 *  rig mapping of the instance) or an inline mask { "include": [ { "bone": .., "role": .., "weight": ..,
 *  "subtree": .., "falloff": .. } ] }, "weight": a constant (default 1), "weightParam": a parameter that replaces it
 *  (empty for none) }). "post" lists modifier nodes without an input (CModifierNode) that are applied to the result in
 *  order, look-at and foot placement after the layers. A layer of weight 0 is neither updated nor evaluated.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CLayerNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CLayerNode( void );

    virtual ~CLayerNode() GUCEF_VIRTUAL_OVERRIDE;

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

    const CAnimationLayerStack& GetLayerStack( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    struct SLayer
    {
        CIAnimationGraphNode* input;
        CBoneMask* mask;                                    /**< owned, NULL for none */
        CAnimationParameterBlock::SReference weightParameter;
        Float32 constantWeight;
    };
    typedef GUCEF::vector< SLayer > TLayerVector;
    typedef GUCEF::vector< CModifierNode* > TModifierNodeVector;

    void Release( void );

    private:

    CIAnimationGraphNode* m_base;
    TLayerVector m_layers;
    TModifierNodeVector m_post;
    CAnimationLayerStack m_stack;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CLAYERNODE_H ? */
