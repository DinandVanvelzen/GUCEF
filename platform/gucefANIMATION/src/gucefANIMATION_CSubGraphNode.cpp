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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#include "gucefANIMATION_CSubGraphNode.h"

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

const char* const CSubGraphNode::KindName = "subGraph";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSubGraphNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& /*parameters*/  ,
                                   CORE::CString::StringVector& /*inputs*/         ,
                                   CORE::CString& problem                          )
{GUCEF_TRACE;

    // the input, the root of the sub-graph, is added by the graph definition
    if ( definition.GetString( "graph" ).IsNULLOrEmpty() )
    {
        problem = "graph: the path of a graph file is required";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSubGraphNode::CSubGraphNode( void )
    : CIAnimationGraphNode()
    , m_input( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSubGraphNode::~CSubGraphNode()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CSubGraphNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                 const CAnimationParameterBlock& parameters      ,
                                 CORE::CString::StringVector& inputs             ,
                                 CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CSubGraphNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, context.graph->GetParameters(), inputs, context.problem ) )
        return false;
    m_input = 1 == definition.inputs.size() ? context.instance->GetNode( definition.inputs[ 0 ] ) : GUCEF_NULL;
    if ( GUCEF_NULL == m_input )
    {
        context.problem = "graph: the root of the sub-graph is not instantiated";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSubGraphNode::Reset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_input )
        m_input->Reset();
}

/*-------------------------------------------------------------------------*/

void
CSubGraphNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_input->UpdateNode( context, weight );
}

/*-------------------------------------------------------------------------*/

bool
CSubGraphNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_input->Evaluate( context, out );
}

/*-------------------------------------------------------------------------*/

UInt32
CSubGraphNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input ? m_input->GetPoseStackDepth() : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CSubGraphNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetNormalizedTime() : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CSubGraphNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetDuration() : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CSubGraphNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL != m_input )
        m_input->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------*/

bool
CSubGraphNode::HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input && m_input->HasEnded();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
