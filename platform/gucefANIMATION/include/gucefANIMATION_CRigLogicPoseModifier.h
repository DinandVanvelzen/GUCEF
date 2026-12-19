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

#ifndef GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#define GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICINSTANCE_H
#include "gucefANIMATION_CRigLogicInstance.h"
#define GUCEF_ANIMATION_CRIGLOGICINSTANCE_H
#endif /* GUCEF_ANIMATION_CRIGLOGICINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#include "gucefANIMATION_CIRigLogicWeightSink.h"
#define GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H
#endif /* GUCEF_ANIMATION_CIRIGLOGICWEIGHTSINK_H ? */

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
 *  Modifier type "rigLogic": evaluates a CRigLogicDefinition for the face joints of the skeleton. The definition is
 *  given with SetDefinition() before Bind(). Per update the float parameters named like a control drive it: the name
 *  of a GUI control, else of a raw control, where an underscore of the parameter name may stand for a '.' of the
 *  control name ("CTRL_expressions_browDownL" drives "CTRL_expressions.browDownL"). The deltas of the joints act on the
 *  bones named like the joints of the rig, and the blend shape and animated map weights go to the weight sink.
 *  Settings:
 *  - "lod": the level of detail that is evaluated (default 0);
 *  - "base": "pose" (default) adds the deltas to the incoming local pose of the joints, "neutral" starts from the
 *    neutral pose of the definition (an Euler rotation sums with the delta angles, a quaternion rotation takes the
 *    delta rotation on top) and blends the result with the incoming pose by the weight.
 *  The weight of Apply() scales the deltas in "pose" mode (a delta rotation turns by that share of its angle) and
 *  the published weights in both modes. Translations and scales add; the delta rotation turns about the fixed axes
 *  of the parent. The modifier is not stateful.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicPoseModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;

    CRigLogicPoseModifier( void );

    virtual ~CRigLogicPoseModifier() GUCEF_VIRTUAL_OVERRIDE;

    /** Takes a copy of the definition; false when it is not valid. Call before Bind() */
    bool SetDefinition( const CRigLogicDefinition& definition, CORE::CString& problem );

    const CRigLogicDefinition& GetDefinition( void ) const;

    /** The receiver of the weights, NULL for none; not owned */
    void SetWeightSink( CIRigLogicWeightSink* sink );

    /** The controls and outputs; set controls here to drive the modifier without parameters */
    CRigLogicInstance& GetInstance( void );

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CRigLogicPoseModifier( const CRigLogicPoseModifier& src );              /**< not implemented */
    CRigLogicPoseModifier& operator=( const CRigLogicPoseModifier& src );   /**< not implemented */

    /** A parameter that drives a control */
    class SBinding
    {
        public:

        UInt32 parameter;
        UInt32 control;
        bool isGui;
    };

    typedef GUCEF::vector< SBinding > TBindingVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    UInt32 FindControl( const CORE::CString& parameterName, bool& isGui ) const;

    private:

    CRigLogicDefinition m_definition;
    CRigLogicInstance m_instance;
    CIRigLogicWeightSink* m_sink;
    const CSkeletonDefinition* m_skeleton;
    TBindingVector m_bindings;
    TFloat32Vector m_scaledShapes;      /**< the blend shape weights times the weight of Apply(), kept to allocate once */
    TFloat32Vector m_scaledMaps;
    TInt32Vector m_bones;               /**< per joint of the rig the bone, -1 for a joint the skeleton does not have */
    UInt32 m_lod;
    bool m_isNeutralBase;
    bool m_isDefinitionSet;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H ? */
