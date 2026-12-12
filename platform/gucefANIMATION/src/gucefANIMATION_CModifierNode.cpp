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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#include "gucefANIMATION_CModifierNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CModifierNode::KindName = "modifier";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static GUCEF_ANIMATION_REALTIME_CONTEXT Float32
ClampUnit( Float32 value )
{
    if ( !( value > 0.0f ) )
        return 0.0f;
    return value < 1.0f ? value : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** Makes the modifier of a definition and resolves its parameters */
static CPoseModifierRegistry::TProductPtr
MakeModifier( const CAnimationGraphNodeDefinition& definition, const CAnimationParameterBlock& parameters, CORE::CString& problem )
{
    const CORE::CString type = definition.GetString( "type" );
    if ( type.IsNULLOrEmpty() )
    {
        problem = "type: a modifier type is required";
        return CPoseModifierRegistry::TProductPtr();
    }
    const CORE::CDataNode* settings = definition.GetChild( "settings" );
    const CORE::CDataNode none;
    CORE::CString reason;
    CPoseModifierRegistry::TProductPtr modifier =
        CAnimationGlobal::Instance()->GetPoseModifierRegistry().CreateConfigured( type, GUCEF_NULL != settings ? *settings : none, reason );
    if ( modifier.IsNULL() )
    {
        problem = "settings: " + reason;
        return modifier;
    }
    if ( !modifier->BindParameters( parameters, reason ) )
    {
        problem = "settings: " + reason;
        return CPoseModifierRegistry::TProductPtr();
    }
    return modifier;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CModifierNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( definition.HasMember( "input" ) && !ReadInputName( definition, "input", inputs, problem ) )
        return false;
    Float32 weight = 0.0f;
    if ( !definition.GetFloat( "weight", 1.0f, weight ) )
    {
        problem = "weight: not a number";
        return false;
    }
    CAnimationParameterBlock::SReference reference;
    if ( !ReadNumberParameter( definition, "weightParam", parameters, false, reference, problem ) )
        return false;
    return !MakeModifier( definition, parameters, problem ).IsNULL();
}

/*-------------------------------------------------------------------------*/

CModifierNode::CModifierNode( void )
    : CIAnimationGraphNode()
    , m_input( GUCEF_NULL )
    , m_modifier()
    , m_modifierObject( GUCEF_NULL )
    , m_skeleton()
    , m_skeletonObject( GUCEF_NULL )
    , m_model()
    , m_weightParameter()
    , m_constantWeight( 1.0f )
    , m_weight( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModifierNode::~CModifierNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                 const CAnimationParameterBlock& parameters      ,
                                 CORE::CString::StringVector& inputs             ,
                                 CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    m_input = GUCEF_NULL;
    if ( !definition.inputs.empty() )
    {
        m_input = context.instance->GetNode( definition.inputs[ 0 ] );
        if ( GUCEF_NULL == m_input )
        {
            context.problem = "input: the node is not instantiated";
            return false;
        }
    }
    m_modifierObject = GUCEF_NULL;
    m_modifier = MakeModifier( definition, parameters, context.problem );
    if ( m_modifier.IsNULL() )
        return false;
    CORE::CString reason;
    if ( !m_modifier->Bind( *context.skeleton, context.mapping.GetPointerAlways(), reason ) )
    {
        context.problem = "settings: " + reason;
        m_modifier = CPoseModifierRegistry::TProductPtr();
        return false;
    }
    m_modifierObject = m_modifier.GetPointerAlways();
    m_skeleton = context.skeleton;
    m_skeletonObject = context.skeleton.GetPointerAlways();
    m_model.Reserve( context.skeleton->GetBoneCount() );
    definition.GetFloat( "weight", 1.0f, m_constantWeight );
    m_constantWeight = ClampUnit( m_constantWeight );
    ReadNumberParameter( definition, "weightParam", parameters, false, m_weightParameter, context.problem );
    m_weight = m_weightParameter.IsValid() ? ClampUnit( parameters.GetValue( m_weightParameter ) ) : m_constantWeight;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModifierNode::Reset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_input )
        m_input->Reset();
    if ( GUCEF_NULL != m_modifierObject )
        m_modifierObject->Reset();
}

/*-------------------------------------------------------------------------*/

void
CModifierNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_weight = m_weightParameter.IsValid() ? ClampUnit( context.parameters->GetValue( m_weightParameter ) ) : m_constantWeight;
    m_modifierObject->SetGroundProbe( context.instance->GetGroundProbe() );
    m_modifierObject->Update( context.dt, *context.parameters );
    if ( GUCEF_NULL != m_input )
        m_input->UpdateNode( context, weight );
}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_input || !m_input->Evaluate( context, out ) )
        return false;
    return ApplyTo( out );
}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::ApplyTo( CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_modifierObject || !CTransformHierarchySolver::LocalToModel( *m_skeletonObject, pose, m_model ) )
        return false;
    m_modifierObject->Apply( pose, m_model, m_weight );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CModifierNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input ? m_input->GetPoseStackDepth() : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CModifierNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetNormalizedTime() : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CModifierNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetDuration() : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CModifierNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL != m_input )
        m_input->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_modifierObject && m_modifierObject->IsStateful();
}

/*-------------------------------------------------------------------------*/

bool
CModifierNode::HasInput( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input;
}

/*-------------------------------------------------------------------------*/

CIPoseModifier*
CModifierNode::GetModifier( void ) const
{GUCEF_TRACE;

    return m_modifierObject;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
