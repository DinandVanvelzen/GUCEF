/*
 *  AssetWorkbenchStageOGRE: the sockets and animation effects of a model on Ogre 1.x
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageSocketAttachment.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageSocketAttachment::COgreStageSocketAttachment( COgreStageModel& model )
    : CIStageSocketAttachment()
    , m_model( model )
    , m_effects( GUCEF_NULL )
    , m_sockets()
    , m_fx()
    , m_target( 0 )
    , m_onBones( false )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageSocketAttachment::~COgreStageSocketAttachment()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CEffectPlayer*
COgreStageSocketAttachment::GetPlayer( void ) const
{GUCEF_TRACE;

    COgreStageEffectPreview* preview = dynamic_cast< COgreStageEffectPreview* >( m_effects );
    return GUCEF_NULL != preview ? &preview->GetPlayer() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::SetEffects( CIStageEffectPreview* effects )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_effects = effects;
    m_fx.SetPlayer( GetPlayer() );
}

/*-------------------------------------------------------------------------*/

CIStageEffectPreview*
COgreStageSocketAttachment::GetEffects( void ) const
{GUCEF_TRACE;

    return m_effects;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageSocketAttachment::GetEffectTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageSocketAttachment::HasEffectTarget( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != GetPlayer() && 0 != m_target;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageSocketAttachment::SeekEffects( const ANIMATION::CAnimationClip& clip, Float32 clipTime )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_fx.SeekTo( clip, clipTime );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageSocketAttachment::ConsumeEffects( const ANIMATION::CAnimationEventBuffer& events, Float32 time )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return m_fx.Consume( events, time );
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::ResetEffects( bool immediate )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_fx.Reset( immediate );
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::OnClipEnded( Int32 source, bool immediate )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_fx.OnClipEnded( source, immediate );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageSocketAttachment::Bind( const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping, bool onBones, const ANIMATION::CPose* pose )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    // the effect player is the one of the Ogre line: the sockets and the target are made on the Ogre model
    PLUGINGLUE::OGRE::CEffectPlayer* player = GetPlayer();
    Ogre::Entity* entity = m_model.GetEntity();
    if ( GUCEF_NULL == player || !player->IsInitialized() || GUCEF_NULL == entity || GUCEF_NULL == entity->getParentSceneNode() )
        return false;

    // the sockets on the bones while the skeleton is driven, else those on the model origin
    m_sockets.Unbind();
    m_onBones = false;
    bool bound = false;
    if ( onBones )
    {
        bound = m_sockets.Bind( m_model.GetAnimatedEntity(), sockets, mapping, 0.0f );
        m_onBones = bound;
        if ( bound && GUCEF_NULL != pose )
            m_sockets.UpdatePose( *pose );
    }
    if ( !bound )
        bound = m_sockets.BindStatic( *entity, sockets, 0.0f );

    PLUGINGLUE::OGRE::CEffectTarget target;
    if ( bound )
        target = m_sockets.MakeTarget();
    else
    {
        target = PLUGINGLUE::OGRE::CEffectTarget( entity->getParentSceneNode(), entity->getBoundingRadius() > 0.0f ? entity->getBoundingRadius() : 1.0f );
        target.entities.push_back( entity );
    }
    if ( 0 != m_target && player->IsTarget( m_target ) )
        player->UpdateTarget( m_target, target );
    else
        m_target = player->RegisterTarget( target );
    m_fx.SetPlayer( player );
    m_fx.SetTarget( m_target );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::Unbind( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_fx.Reset( true );
    PLUGINGLUE::OGRE::CEffectPlayer* player = GetPlayer();
    if ( GUCEF_NULL != player && 0 != m_target )
        player->ReleaseTarget( m_target );
    m_target = 0;
    m_fx.SetTarget( 0 );
    m_sockets.Unbind();
    m_onBones = false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::UnbindBoneSockets( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( m_onBones )
    {
        m_sockets.Unbind();
        m_onBones = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageSocketAttachment::IsBound( void ) const
{GUCEF_TRACE;

    return m_sockets.IsBound();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageSocketAttachment::AreSocketsOnBones( void ) const
{GUCEF_TRACE;

    return m_onBones;
}

/*-------------------------------------------------------------------------*/

void
COgreStageSocketAttachment::UpdatePose( const ANIMATION::CPose& localPose )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( m_onBones && m_sockets.IsBound() )
        m_sockets.UpdatePose( localPose );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageSocketAttachment::GetSocketCount( void ) const
{GUCEF_TRACE;

    return m_sockets.GetSocketCount();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageSocketAttachment::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_sockets.FindSocket( name );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageSocketAttachment::GetSocketWorldTransform( UInt32 socketIndex, MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation ) const
{GUCEF_TRACE;

    return m_sockets.GetSocketWorldTransform( socketIndex, position, orientation );
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet::TResolvedSocketVector&
COgreStageSocketAttachment::GetResolvedSockets( void ) const
{GUCEF_TRACE;

    return m_sockets.GetResolvedSockets();
}

/*-------------------------------------------------------------------------*/

Float32
COgreStageSocketAttachment::GetBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_sockets.GetBoundingRadius();
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRE::COgreSocketAttacher&
COgreStageSocketAttachment::GetSocketAttacher( void ) const
{GUCEF_TRACE;

    return m_sockets;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
