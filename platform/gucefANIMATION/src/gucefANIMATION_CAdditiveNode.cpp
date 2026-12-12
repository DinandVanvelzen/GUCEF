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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#include "gucefANIMATION_CAdditiveNode.h"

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

const char* const CAdditiveNode::KindName = "additive";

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAdditiveNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( !ReadInputName( definition, "base", inputs, problem ) || !ReadInputName( definition, "additive", inputs, problem ) )
        return false;
    Float32 weight = 0.0f;
    if ( !definition.GetFloat( "weight", 1.0f, weight ) )
    {
        problem = "weight: not a number";
        return false;
    }
    CAnimationParameterBlock::SReference reference;
    return ReadNumberParameter( definition, "weightParam", parameters, false, reference, problem );
}

/*-------------------------------------------------------------------------*/

CAdditiveNode::CAdditiveNode( void )
    : CIAnimationGraphNode()
    , m_base( GUCEF_NULL )
    , m_additive( GUCEF_NULL )
    , m_weightParameter()
    , m_constantWeight( 1.0f )
    , m_weight( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAdditiveNode::~CAdditiveNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAdditiveNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                 const CAnimationParameterBlock& parameters      ,
                                 CORE::CString::StringVector& inputs             ,
                                 CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CAdditiveNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) || definition.inputs.size() != 2 )
        return false;
    m_base = context.instance->GetNode( definition.inputs[ 0 ] );
    m_additive = context.instance->GetNode( definition.inputs[ 1 ] );
    if ( GUCEF_NULL == m_base || GUCEF_NULL == m_additive )
    {
        context.problem = "an input node is not instantiated";
        return false;
    }
    definition.GetFloat( "weight", 1.0f, m_constantWeight );
    m_constantWeight = ClampUnit( m_constantWeight );
    ReadNumberParameter( definition, "weightParam", parameters, false, m_weightParameter, context.problem );
    m_weight = m_weightParameter.IsValid() ? ClampUnit( parameters.GetValue( m_weightParameter ) ) : m_constantWeight;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAdditiveNode::Reset( void )
{GUCEF_TRACE;

    m_base->Reset();
    m_additive->Reset();
}

/*-------------------------------------------------------------------------*/

void
CAdditiveNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_weight = m_weightParameter.IsValid() ? ClampUnit( context.parameters->GetValue( m_weightParameter ) ) : m_constantWeight;
    m_base->UpdateNode( context, weight );
    if ( m_weight > 0.0f )
        m_additive->UpdateNode( context, weight * m_weight );
}

/*-------------------------------------------------------------------------*/

bool
CAdditiveNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_base->Evaluate( context, out ) )
        return false;
    if ( !( m_weight > 0.0f ) )
        return true;
    CPose* delta = context.poses->Push();
    if ( GUCEF_NULL == delta )
        return false;
    const bool ok = m_additive->Evaluate( context, *delta ) &&
                    CPoseBlender::ApplyAdditive( out, *delta, m_weight, out );
    context.poses->Pop();
    return ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CAdditiveNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    const UInt32 base = m_base->GetPoseStackDepth();
    const UInt32 additive = m_additive->GetPoseStackDepth() + 1;
    return base > additive ? base : additive;
}

/*-------------------------------------------------------------------------*/

Float32
CAdditiveNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_base->GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CAdditiveNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_base->GetDuration();
}

/*-------------------------------------------------------------------------*/

void
CAdditiveNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_base->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
