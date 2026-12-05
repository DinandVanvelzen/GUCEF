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

#include "gucefANIMATION_CExternalPoseNode.h"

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

const char* const CExternalPoseNode::KindName = "externalPose";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CExternalPoseNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                       const CAnimationParameterBlock& /*parameters*/  ,
                                       CORE::CString::StringVector& /*inputs*/         ,
                                       CORE::CString& problem                          )
{GUCEF_TRACE;

    const CORE::CString initial = definition.GetString( "initial" );
    if ( !initial.IsNULLOrEmpty() && !initial.Equals( "bind", false ) && !initial.Equals( "identity", false ) )
    {
        problem = "initial: \"" + initial + "\" is not bind or identity";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CExternalPoseNode::CExternalPoseNode( void )
    : CIAnimationGraphNode()
    , m_pose()
    , m_writes( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CExternalPoseNode::~CExternalPoseNode()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CExternalPoseNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& inputs             ,
                                     CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CExternalPoseNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, context.graph->GetParameters(), inputs, context.problem ) )
        return false;
    if ( definition.GetString( "initial" ).Equals( "identity", false ) )
        m_pose.Reserve( context.skeleton->GetBoneCount() );
    else
        context.skeleton->GetBindPose( m_pose );
    m_writes = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CExternalPoseNode::Reset( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CExternalPoseNode::Update( SUpdateContext& /*context*/, Float32 /*weight*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

bool
CExternalPoseNode::Evaluate( SEvaluateContext& /*context*/, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return out.GetBoneCount() == m_pose.GetBoneCount() && out.CopyFrom( m_pose );
}

/*-------------------------------------------------------------------------*/

UInt32
CExternalPoseNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

CPose&
CExternalPoseNode::GetPose( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_pose;
}

/*-------------------------------------------------------------------------*/

const CPose&
CExternalPoseNode::GetPose( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_pose;
}

/*-------------------------------------------------------------------------*/

bool
CExternalPoseNode::SetPose( const CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( pose.GetBoneCount() != m_pose.GetBoneCount() || !m_pose.CopyFrom( pose ) )
        return false;
    ++m_writes;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CExternalPoseNode::GetWriteCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_writes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
