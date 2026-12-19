/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreOldSkeletonManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreSceneNode.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreSkeletonAnimation.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextAnimatedItem::COgreNextAnimatedItem( void )
    : m_item( GUCEF_NULL )
    , m_player( GUCEF_NULL )
    , m_applier()
    , m_pose()
    , m_applyRootMotion( false )
    , m_lodOffset( 0 )
    , m_heldLod( 0xFFFFFFFF )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextAnimatedItem::~COgreNextAnimatedItem()
{GUCEF_TRACE;

    m_item = GUCEF_NULL;
    m_player = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::Bind( Ogre::Item* item, const ANIMATION::TSkeletonDefinitionPtr& definition )
{GUCEF_TRACE;

    Unbind( false );
    if ( GUCEF_NULL == item || definition.IsNULL() || !item->hasSkeleton() )
        return false;

    // Ogre-Next animates nothing of its own: the native animations of the skeleton instance are switched off
    Ogre::SkeletonInstance* skeleton = item->getSkeletonInstance();
    Ogre::SkeletonAnimationVec& animations = skeleton->getAnimationsNonConst();
    for ( Ogre::SkeletonAnimationVec::iterator i = animations.begin(); i != animations.end(); ++i )
        (*i).setEnabled( false );

    if ( !m_applier.Bind( definition, skeleton ) )
        return false;
    m_pose.Reserve( definition->GetBoneCount() );
    definition->GetBindPose( m_pose );
    m_item = item;
    m_heldLod = 0xFFFFFFFF;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::Unbind( bool resetBones )
{GUCEF_TRACE;

    m_applier.Unbind( resetBones );
    m_item = GUCEF_NULL;
    m_heldLod = 0xFFFFFFFF;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextAnimatedItem::GetItem( void ) const
{GUCEF_TRACE;

    return m_item;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::SetPlayer( ANIMATION::CAnimationPlayer* player )
{GUCEF_TRACE;

    m_player = player;
}

/*-------------------------------------------------------------------------*/

ANIMATION::CAnimationPlayer*
COgreNextAnimatedItem::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::SetApplyRootMotion( bool applyRootMotion )
{GUCEF_TRACE;

    m_applyRootMotion = applyRootMotion;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::GetApplyRootMotion( void ) const
{GUCEF_TRACE;

    return m_applyRootMotion;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::Update( Float32 dt, ANIMATION::CAnimationEventBuffer* events ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || GUCEF_NULL == m_player || !m_player->IsBound() )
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
COgreNextAnimatedItem::ApplyPose( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return false;
    UpdateHeldBones();
    return m_applier.Apply( pose );
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::SetLodOffset( UInt32 lodOffset )
{GUCEF_TRACE;

    m_lodOffset = lodOffset;
    m_heldLod = 0xFFFFFFFF;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextAnimatedItem::GetLodOffset( void ) const
{GUCEF_TRACE;

    return m_lodOffset;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::UpdateHeldBones( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr& definition = m_applier.GetDefinition();
    if ( GUCEF_NULL == m_item || definition.IsNULL() )
        return;
    const UInt32 lod = (UInt32) m_item->getCurrentMeshLod() + m_lodOffset;
    if ( lod == m_heldLod )
        return;
    m_heldLod = lod;
    m_applier.SetHeldBones( definition->GetLodRemovedBones( lod ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::ApplyRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    Ogre::SceneNode* node = m_item->getParentSceneNode();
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
COgreNextAnimatedItem::GetPose( void ) const
{GUCEF_TRACE;

    return m_pose;
}

/*-------------------------------------------------------------------------*/

COgreNextPoseApplier&
COgreNextAnimatedItem::GetApplier( void )
{GUCEF_TRACE;

    return m_applier;
}

/*-------------------------------------------------------------------------*/

const COgreNextPoseApplier&
COgreNextAnimatedItem::GetApplier( void ) const
{GUCEF_TRACE;

    return m_applier;
}

/*-------------------------------------------------------------------------*/

Ogre::SkeletonAnimation*
COgreNextAnimatedItem::FindNativeAnimation( const CORE::CString& animationName ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || !m_item->hasSkeleton() )
        return GUCEF_NULL;
    Ogre::SkeletonInstance* skeleton = m_item->getSkeletonInstance();
    const Ogre::IdString animationId( animationName.STL_String() );
    return skeleton->hasAnimation( animationId ) ? skeleton->getAnimation( animationId ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::AddNativeAnimationsFromSkeleton( const CORE::CString& skeletonName, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || !m_item->hasSkeleton() )
        return false;
    try
    {
        // Ogre-Next frees the weights of the animations of the instance when the skeleton cannot be found, so the skeleton must be there
        const Ogre::String name = skeletonName.STL_String();
        const Ogre::String group = resourceGroup.STL_String();
        if ( !Ogre::v1::OldSkeletonManager::getSingleton().getByName( name, group ) &&
             !Ogre::ResourceGroupManager::getSingleton().resourceExists( group, name ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextAnimatedItem: the skeleton \"" << skeletonName << "\" is not in the resource group \"" << resourceGroup << "\"" );
            return false;
        }
        m_item->getSkeletonInstance()->addAnimationsFromSkeleton( name, group );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextAnimatedItem: the animations of the skeleton \"" << skeletonName
            << "\" cannot be added: " << e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::HasNativeAnimation( const CORE::CString& animationName ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindNativeAnimation( animationName );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::SetNativeAnimation( const CORE::CString& animationName, bool enabled, Float32 time, Float32 weight, bool loop )
{GUCEF_TRACE;

    Ogre::SkeletonAnimation* animation = FindNativeAnimation( animationName );
    if ( GUCEF_NULL == animation )
        return false;
    animation->setLoop( loop );
    animation->mWeight = (Ogre::Real) weight;
    animation->setTime( (Ogre::Real) time );
    animation->setEnabled( enabled );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::AddNativeAnimationTime( const CORE::CString& animationName, Float32 dt )
{GUCEF_TRACE;

    Ogre::SkeletonAnimation* animation = FindNativeAnimation( animationName );
    if ( GUCEF_NULL == animation )
        return false;
    animation->addTime( (Ogre::Real) dt );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextAnimatedItem::GetNativeAnimationTime( const CORE::CString& animationName ) const
{GUCEF_TRACE;

    const Ogre::SkeletonAnimation* animation = FindNativeAnimation( animationName );
    return GUCEF_NULL != animation ? (Float32) animation->getCurrentTime() : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextAnimatedItem::GetNativeAnimationWeight( const CORE::CString& animationName ) const
{GUCEF_TRACE;

    const Ogre::SkeletonAnimation* animation = FindNativeAnimation( animationName );
    return GUCEF_NULL != animation ? (Float32) animation->mWeight : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAnimatedItem::IsNativeAnimationEnabled( const CORE::CString& animationName ) const
{GUCEF_TRACE;

    const Ogre::SkeletonAnimation* animation = FindNativeAnimation( animationName );
    return GUCEF_NULL != animation && animation->getEnabled();
}

/*-------------------------------------------------------------------------*/

void
COgreNextAnimatedItem::DisableNativeAnimations( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || !m_item->hasSkeleton() )
        return;
    Ogre::SkeletonAnimationVec& animations = m_item->getSkeletonInstance()->getAnimationsNonConst();
    for ( Ogre::SkeletonAnimationVec::iterator i = animations.begin(); i != animations.end(); ++i )
        (*i).setEnabled( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
