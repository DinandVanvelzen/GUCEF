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

#include "gucefANIMATION_CClipNode.h"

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

const char* const CClipNode::KindName = "clip";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CClipNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                               const CAnimationParameterBlock& parameters      ,
                               CORE::CString::StringVector& /*inputs*/         ,
                               CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( definition.GetString( "clip" ).IsNULLOrEmpty() )
    {
        problem = "clip: a clip path is required";
        return false;
    }
    SPlaybackSettings settings;
    if ( !ReadPlaybackSettings( definition, parameters, settings, problem ) )
        return false;
    const CORE::CString restartOn = definition.GetString( "restartOn" );
    if ( !restartOn.IsNULLOrEmpty() )
    {
        const UInt32 index = parameters.GetParameterIndex( restartOn );
        if ( CAnimationParameterBlock::InvalidIndex == index || ANIMATIONPARAMETERTYPE_TRIGGER != parameters.GetType( index ) )
        {
            problem = "restartOn: \"" + restartOn + "\" is not a trigger parameter";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipNode::CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths )
{GUCEF_TRACE;

    const CORE::CString path = definition.GetString( "clip" );
    if ( !path.IsNULLOrEmpty() )
        paths.insert( path );
}

/*-------------------------------------------------------------------------*/

CClipNode::CClipNode( void )
    : CIAnimationGraphNode()
    , m_source()
    , m_settings()
    , m_restartTrigger( CAnimationParameterBlock::InvalidIndex )
    , m_syncGroup( -1 )
    , m_nodeIndex( 0 )
    , m_endReported( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipNode::~CClipNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CClipNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                             const CAnimationParameterBlock& parameters      ,
                             CORE::CString::StringVector& inputs             ,
                             CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CClipNode::GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    CollectClipPaths( definition, paths );
}

/*-------------------------------------------------------------------------*/

bool
CClipNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) ||
         !ReadPlaybackSettings( definition, parameters, m_settings, context.problem ) )
        return false;
    m_nodeIndex = nodeIndex;
    const CORE::CString restartOn = definition.GetString( "restartOn" );
    m_restartTrigger = restartOn.IsNULLOrEmpty() ? CAnimationParameterBlock::InvalidIndex : parameters.GetParameterIndex( restartOn );
    m_syncGroup = m_settings.syncGroup.IsNULLOrEmpty() ? -1 : context.graph->FindSyncGroup( m_settings.syncGroup );
    if ( m_syncGroup >= 0 && !context.instance->ReserveSyncMembers( static_cast< UInt32 >( m_syncGroup ), 1 ) )
    {
        context.problem = "sync: the group \"" + m_settings.syncGroup + "\" cannot be reserved";
        return false;
    }
    if ( !m_source.Bind( definition.GetString( "clip" ), m_settings, nodeIndex, context ) )
        return false;
    m_endReported = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipNode::Reset( void )
{GUCEF_TRACE;

    m_source.GetPlayer().Restart();
    m_endReported = false;
}

/*-------------------------------------------------------------------------*/

void
CClipNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CAnimationPlayer& player = m_source.GetPlayer();
    m_source.ApplySpeed( m_settings, *context.parameters );
    if ( CAnimationParameterBlock::InvalidIndex != m_restartTrigger && context.parameters->IsTriggerFresh( m_restartTrigger ) )
    {
        player.Restart();
        m_endReported = false;
    }

    if ( m_syncGroup >= 0 )
    {
        CAnimationSyncGroup* group = context.instance->GetSyncGroup( static_cast< UInt32 >( m_syncGroup ) );
        if ( GUCEF_NULL != group && group->AddMember( player, weight ) )
            return;
    }
    player.Advance( context.dt, context.events, context.rootMotion, weight );
    if ( !m_endReported && player.HasEnded() )
    {
        m_endReported = true;
        context.instance->AddClipEnded( m_nodeIndex );
    }
}

/*-------------------------------------------------------------------------*/

bool
CClipNode::Evaluate( SEvaluateContext& /*context*/, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_source.Evaluate( out );
}

/*-------------------------------------------------------------------------*/

UInt32
CClipNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

Float32
CClipNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_source.GetPlayer().GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CClipNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CAnimationPlayer& player = m_source.GetPlayer();
    return 0.0f != player.GetSpeed() ? ( player.GetRangeEnd() - player.GetRangeStart() ) / fabsf( player.GetSpeed() ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CClipNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CAnimationPlayer& player = m_source.GetPlayer();
    const Float32 start = player.GetRangeStart();
    player.SetTime( static_cast< Float64 >( start ) + static_cast< Float64 >( time ) * ( static_cast< Float64 >( player.GetRangeEnd() ) - start ) );
}

/*-------------------------------------------------------------------------*/

bool
CClipNode::HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_source.GetPlayer().HasEnded();
}

/*-------------------------------------------------------------------------*/

void
CClipNode::SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_source.GetPlayer().SetRootMotionMode( mode );
}

/*-------------------------------------------------------------------------*/

CAnimationPlayer&
CClipNode::GetPlayer( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_source.GetPlayer();
}

/*-------------------------------------------------------------------------*/

void
CClipNode::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_source.GetPlayer().ReleaseOwnerThread();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
