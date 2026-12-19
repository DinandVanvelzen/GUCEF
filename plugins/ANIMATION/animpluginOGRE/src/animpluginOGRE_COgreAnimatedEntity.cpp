/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#include "OgreEntity.h"
#include "OgreSkeletonInstance.h"
#include "OgreAnimationState.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreAnimatedEntity.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreAnimatedEntity::COgreAnimatedEntity( void )
    : m_entity( GUCEF_NULL )
    , m_player( GUCEF_NULL )
    , m_applier()
    , m_pose()
    , m_applyRootMotion( false )
    , m_lodOffset( 0 )
    , m_heldLod( 0xFFFFFFFF )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreAnimatedEntity::~COgreAnimatedEntity()
{GUCEF_TRACE;

    m_entity = GUCEF_NULL;
    m_player = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::Bind( Ogre::Entity* entity, const ANIMATION::TSkeletonDefinitionPtr& definition )
{GUCEF_TRACE;

    Unbind( false );
    if ( GUCEF_NULL == entity || definition.IsNULL() || !entity->hasSkeleton() )
        return false;

    // Ogre animates nothing of its own: the AnimationStates of the entity are switched off
    Ogre::AnimationStateSet* states = entity->getAllAnimationStates();
    if ( GUCEF_NULL != states )
    {
        const Ogre::AnimationStateMap& stateMap = states->getAnimationStates();
        for ( Ogre::AnimationStateMap::const_iterator i = stateMap.begin(); i != stateMap.end(); ++i )
            i->second->setEnabled( false );
    }

    if ( !m_applier.Bind( definition, entity->getSkeleton() ) )
        return false;
    m_pose.Reserve( definition->GetBoneCount() );
    definition->GetBindPose( m_pose );
    m_entity = entity;
    m_heldLod = 0xFFFFFFFF;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::Unbind( bool resetBones )
{GUCEF_TRACE;

    m_applier.Unbind( resetBones );
    m_entity = GUCEF_NULL;
    m_heldLod = 0xFFFFFFFF;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
COgreAnimatedEntity::GetEntity( void ) const
{GUCEF_TRACE;

    return m_entity;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::SetPlayer( ANIMATION::CAnimationPlayer* player )
{GUCEF_TRACE;

    m_player = player;
}

/*-------------------------------------------------------------------------*/

ANIMATION::CAnimationPlayer*
COgreAnimatedEntity::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::SetApplyRootMotion( bool applyRootMotion )
{GUCEF_TRACE;

    m_applyRootMotion = applyRootMotion;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::GetApplyRootMotion( void ) const
{GUCEF_TRACE;

    return m_applyRootMotion;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::Update( Float32 dt, ANIMATION::CAnimationEventBuffer* events ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_player || !m_player->IsBound() )
        return false;
    m_player->Advance( dt, events, GUCEF_NULL );
    if ( !m_player->Evaluate( m_pose ) )
        return false;
    UpdateHeldBones();
    if ( !m_applier.Apply( m_pose ) )
        return false;
    if ( m_applyRootMotion )
        ApplyRootMotion();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::ApplyPose( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return false;
    UpdateHeldBones();
    return m_applier.Apply( pose );
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::SetLodOffset( UInt32 lodOffset )
{GUCEF_TRACE;

    m_lodOffset = lodOffset;
    m_heldLod = 0xFFFFFFFF;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreAnimatedEntity::GetLodOffset( void ) const
{GUCEF_TRACE;

    return m_lodOffset;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::UpdateHeldBones( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr& definition = m_applier.GetDefinition();
    if ( GUCEF_NULL == m_entity || definition.IsNULL() )
        return;
    const UInt32 lod = (UInt32) m_entity->getCurrentLodIndex() + m_lodOffset;
    if ( lod == m_heldLod )
        return;
    m_heldLod = lod;
    m_applier.SetHeldBones( definition->GetLodRemovedBones( lod ) );
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::ApplyRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    Ogre::SceneNode* node = m_entity->getParentSceneNode();
    if ( GUCEF_NULL == node )
        return;
    // the delta is a rigid motion in the frame of the root at the start of the update: move, then turn
    const ANIMATION::SRootMotionSample& delta = m_player->GetLastRootMotionDelta();
    node->translate( Ogre::Vector3( (Ogre::Real) delta.x, (Ogre::Real) delta.y, (Ogre::Real) delta.z ), Ogre::Node::TS_LOCAL );
    if ( 0.0f != delta.yaw )
        node->yaw( Ogre::Radian( (Ogre::Real) delta.yaw ), Ogre::Node::TS_LOCAL );
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CPose&
COgreAnimatedEntity::GetPose( void ) const
{GUCEF_TRACE;

    return m_pose;
}

/*-------------------------------------------------------------------------*/

COgrePoseApplier&
COgreAnimatedEntity::GetApplier( void )
{GUCEF_TRACE;

    return m_applier;
}

/*-------------------------------------------------------------------------*/

const COgrePoseApplier&
COgreAnimatedEntity::GetApplier( void ) const
{GUCEF_TRACE;

    return m_applier;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
