/*
 *  AssetWorkbenchStageOGRENEXT: the socket attachment of the cook target "ogrenext"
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include <OgreItem.h>
#include <OgreSceneNode.h>

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageSocketAttachment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageSocketAttachment::COgreNextStageSocketAttachment( COgreNextStageModel& model )
    : CIStageSocketAttachment()
    , m_model( model )
    , m_effects( GUCEF_NULL )
    , m_sockets()
    , m_fx()
    , m_target( 0 )
    , m_onBones( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageSocketAttachment::~COgreNextStageSocketAttachment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::CEffectPlayer*
COgreNextStageSocketAttachment::GetPlayer( void ) const
{GUCEF_TRACE;

    COgreStageEffectPreview* preview = dynamic_cast< COgreStageEffectPreview* >( m_effects );
    return GUCEF_NULL != preview ? &preview->GetPlayer() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageSocketAttachment::SetEffects( CIStageEffectPreview* effects )
{GUCEF_TRACE;

    m_effects = effects;
    m_fx.SetPlayer( GetPlayer() );
}

/*-------------------------------------------------------------------------*/

CIStageEffectPreview*
COgreNextStageSocketAttachment::GetEffects( void ) const
{GUCEF_TRACE;

    return m_effects;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageSocketAttachment::GetEffectTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageSocketAttachment::HasEffectTarget( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != GetPlayer() && 0 != m_target;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageSocketAttachment::SeekEffects( const ANIMATION::CAnimationClip& clip, Float32 clipTime )
{GUCEF_TRACE;

    return m_fx.SeekTo( clip, clipTime );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageSocketAttachment::ConsumeEffects( const ANIMATION::CAnimationEventBuffer& events, Float32 time )
{GUCEF_TRACE;

    return m_fx.Consume( events, time );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageSocketAttachment::ResetEffects( bool immediate )
{GUCEF_TRACE;

    m_fx.Reset( immediate );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageSocketAttachment::OnClipEnded( Int32 source, bool immediate )
{GUCEF_TRACE;

    m_fx.OnClipEnded( source, immediate );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageSocketAttachment::Bind( const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping, bool onBones, const ANIMATION::CPose* pose )
{GUCEF_TRACE;

    Ogre::Item* item = m_model.GetItem();
    if ( GUCEF_NULL == item || GUCEF_NULL == item->getParentSceneNode() )
        return false;

    // the sockets on the bones while the skeleton is driven, else those on the model origin
    m_sockets.Unbind();
    m_onBones = false;
    bool bound = false;
    if ( onBones )
    {
        bound = m_sockets.Bind( m_model.GetAnimatedItem(), sockets, mapping, 0.0f );
        m_onBones = bound;
        if ( bound && GUCEF_NULL != pose )
            m_sockets.UpdatePose( *pose );
    }
    if ( !bound )
        bound = m_sockets.BindStatic( *item, sockets, 0.0f );

    PLUGINGLUE::OGRENEXT::CEffectPlayer* player = GetPlayer();
    if ( GUCEF_NULL == player || !player->IsInitialized() )
        return bound;
    PLUGINGLUE::OGRENEXT::CEffectTarget target;
    if ( bound )
        target = m_sockets.MakeTarget();
    else
    {
        const Float32 radius = item->getWorldRadius();
        target = PLUGINGLUE::OGRENEXT::CEffectTarget( item->getParentSceneNode(), radius > 0.0f ? radius : 1.0f );
        target.entities.push_back( item );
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
COgreNextStageSocketAttachment::Unbind( void )
{GUCEF_TRACE;

    m_fx.Reset( true );
    PLUGINGLUE::OGRENEXT::CEffectPlayer* player = GetPlayer();
    if ( GUCEF_NULL != player && 0 != m_target )
        player->ReleaseTarget( m_target );
    m_target = 0;
    m_fx.SetTarget( 0 );
    m_sockets.Unbind();
    m_onBones = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageSocketAttachment::UnbindBoneSockets( void )
{GUCEF_TRACE;

    if ( m_onBones )
    {
        m_sockets.Unbind();
        m_onBones = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageSocketAttachment::IsBound( void ) const
{GUCEF_TRACE;

    return m_sockets.IsBound();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageSocketAttachment::AreSocketsOnBones( void ) const
{GUCEF_TRACE;

    return m_onBones;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageSocketAttachment::UpdatePose( const ANIMATION::CPose& localPose )
{GUCEF_TRACE;

    if ( m_onBones && m_sockets.IsBound() )
        m_sockets.UpdatePose( localPose );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageSocketAttachment::GetSocketCount( void ) const
{GUCEF_TRACE;

    return m_sockets.GetSocketCount();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageSocketAttachment::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    return m_sockets.FindSocket( name );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageSocketAttachment::GetSocketWorldTransform( UInt32 socketIndex, MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation ) const
{GUCEF_TRACE;

    return m_sockets.GetSocketWorldTransform( socketIndex, position, orientation );
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet::TResolvedSocketVector&
COgreNextStageSocketAttachment::GetResolvedSockets( void ) const
{GUCEF_TRACE;

    return m_sockets.GetResolvedSockets();
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageSocketAttachment::GetBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_sockets.GetBoundingRadius();
}

/*-------------------------------------------------------------------------*/

const ANIMPLUGINOGRENEXT::COgreNextSocketAttacher&
COgreNextStageSocketAttachment::GetSocketAttacher( void ) const
{GUCEF_TRACE;

    return m_sockets;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
