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

#ifndef GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#include "gucefANIMATION_CAnimationBindingCache.h"
#define GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#endif /* GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#include "gucefANIMATION_CAnimationGraphClipSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationGraphClipSource::CAnimationGraphClipSource( void )
    : m_player()
    , m_reference()
    , m_additive( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphClipSource::Bind( const CORE::CString& clipPath                                 ,
                                 const CIAnimationGraphNode::SPlaybackSettings& settings      ,
                                 UInt32 sourceId                                              ,
                                 CIAnimationGraphNode::SInstantiateContext& context           )
{GUCEF_TRACE;

    m_player.Unbind();
    m_additive = false;
    if ( GUCEF_NULL == context.graph || GUCEF_NULL == context.bindings || context.skeleton.IsNULL() )
    {
        context.problem = "no graph, binding cache or skeleton";
        return false;
    }
    const TAnimationClipPtr clip = context.graph->GetClip( clipPath );
    if ( clip.IsNULL() )
    {
        context.problem = "the clip \"" + clipPath + "\" is not loaded";
        return false;
    }
    TClipBindingPtr binding;
    if ( !context.bindings->ObtainClipBinding( clip, context.skeleton, context.mapping, binding ) || !m_player.Bind( binding ) )
    {
        context.problem = "the clip \"" + clipPath + "\" cannot be bound to the skeleton";
        return false;
    }

    m_player.SetLoopMode( settings.hasLoopMode ? settings.loopMode : ( clip->GetInfo().loop ? ANIMATIONLOOPMODE_LOOP : ANIMATIONLOOPMODE_ONCE ) );
    m_player.SetEventTriggerWeight( settings.eventWeight >= 0.0f ? settings.eventWeight : context.eventTriggerWeight );
    m_player.SetSourceId( sourceId );
    m_player.SetRootMotionMode( context.rootMotionMode );
    m_player.SetSpeed( settings.speed );

    const CAnimationClipInfo& info = clip->GetInfo();
    if ( ANIMATIONADDITIVEKIND_REFERENCE_FRAME == info.additiveKind )
    {
        m_reference.Reserve( context.skeleton->GetBoneCount() );
        m_player.SetTime( info.additiveReferenceTime );
        if ( !m_player.Evaluate( m_reference ) )
        {
            context.problem = "the reference pose of the additive clip \"" + clipPath + "\" cannot be sampled";
            return false;
        }
        m_additive = true;
    }
    else
    if ( ANIMATIONADDITIVEKIND_REFERENCE_CLIP == info.additiveKind )
    {
        const TAnimationClipPtr referenceClip = context.graph->GetClip( info.additiveReferenceClip );
        TClipBindingPtr referenceBinding;
        CAnimationPlayer referencePlayer;
        m_reference.Reserve( context.skeleton->GetBoneCount() );
        if ( referenceClip.IsNULL() ||
             !context.bindings->ObtainClipBinding( referenceClip, context.skeleton, context.mapping, referenceBinding ) ||
             !referencePlayer.Bind( referenceBinding ) || !referencePlayer.Evaluate( m_reference ) )
        {
            context.problem = "the reference clip \"" + info.additiveReferenceClip + "\" of the additive clip \"" + clipPath + "\" is not loaded or cannot be bound";
            return false;
        }
        m_additive = true;
    }
    m_player.Restart();
    return true;
}

/*-------------------------------------------------------------------------*/

CAnimationPlayer&
CAnimationGraphClipSource::GetPlayer( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_player;
}

/*-------------------------------------------------------------------------*/

const CAnimationPlayer&
CAnimationGraphClipSource::GetPlayer( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_player;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphClipSource::IsAdditive( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_additive;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphClipSource::ApplySpeed( const CIAnimationGraphNode::SPlaybackSettings& settings, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 speed = settings.speed;
    if ( settings.speedParameter.IsValid() )
        speed *= parameters.GetValue( settings.speedParameter );
    m_player.SetSpeed( speed );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphClipSource::Evaluate( CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_player.Evaluate( out ) )
        return false;
    if ( m_additive )
        return CPoseBlender::MakeAdditive( out, m_reference, out );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
