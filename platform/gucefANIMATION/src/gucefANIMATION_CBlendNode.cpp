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

#include "gucefANIMATION_CBlendNode.h"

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

const char* const CBlendNode::KindName = "blend";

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
CBlendNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                const CAnimationParameterBlock& parameters      ,
                                CORE::CString::StringVector& inputs             ,
                                CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( !ReadInputNames( definition, "inputs", 2, 2, inputs, problem ) )
        return false;
    Float32 alpha = 0.0f;
    if ( !definition.GetFloat( "alpha", 0.5f, alpha ) )
    {
        problem = "alpha: not a number";
        return false;
    }
    CAnimationParameterBlock::SReference reference;
    return ReadNumberParameter( definition, "alphaParam", parameters, false, reference, problem );
}

/*-------------------------------------------------------------------------*/

CBlendNode::CBlendNode( void )
    : CIAnimationGraphNode()
    , m_first( GUCEF_NULL )
    , m_second( GUCEF_NULL )
    , m_alphaParameter()
    , m_constantAlpha( 0.5f )
    , m_alpha( 0.5f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendNode::~CBlendNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                              const CAnimationParameterBlock& parameters      ,
                              CORE::CString::StringVector& inputs             ,
                              CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CBlendNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) || definition.inputs.size() != 2 )
        return false;
    m_first = context.instance->GetNode( definition.inputs[ 0 ] );
    m_second = context.instance->GetNode( definition.inputs[ 1 ] );
    if ( GUCEF_NULL == m_first || GUCEF_NULL == m_second )
    {
        context.problem = "inputs: an input node is not instantiated";
        return false;
    }
    definition.GetFloat( "alpha", 0.5f, m_constantAlpha );
    m_constantAlpha = ClampUnit( m_constantAlpha );
    ReadNumberParameter( definition, "alphaParam", parameters, false, m_alphaParameter, context.problem );
    m_alpha = m_alphaParameter.IsValid() ? ClampUnit( parameters.GetValue( m_alphaParameter ) ) : m_constantAlpha;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendNode::Reset( void )
{GUCEF_TRACE;

    m_first->Reset();
    m_second->Reset();
}

/*-------------------------------------------------------------------------*/

void
CBlendNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_alpha = m_alphaParameter.IsValid() ? ClampUnit( context.parameters->GetValue( m_alphaParameter ) ) : m_constantAlpha;
    if ( m_alpha < 1.0f )
        m_first->UpdateNode( context, weight * ( 1.0f - m_alpha ) );
    if ( m_alpha > 0.0f )
        m_second->UpdateNode( context, weight * m_alpha );
}

/*-------------------------------------------------------------------------*/

bool
CBlendNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !( m_alpha > 0.0f ) )
        return m_first->Evaluate( context, out );
    if ( !( m_alpha < 1.0f ) )
        return m_second->Evaluate( context, out );
    if ( !m_first->Evaluate( context, out ) )
        return false;
    CPose* second = context.poses->Push();
    if ( GUCEF_NULL == second )
        return false;
    const bool ok = m_second->Evaluate( context, *second ) &&
                    CPoseBlender::Blend( out, *second, m_alpha, out, context.rotationMode );
    context.poses->Pop();
    return ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    const UInt32 first = m_first->GetPoseStackDepth();
    const UInt32 second = m_second->GetPoseStackDepth() + 1;
    return first > second ? first : second;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendNode::GetAlpha( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_alpha;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
