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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#include "animpluginOGRE_COgreClothDeformer.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H
#include "animpluginOGRE_COgreHairRenderer.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H
#include "animpluginOGRE_COgreRigLogicDriver.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#include "animpluginOGRE_COgreMorphWeightApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#include "animpluginOGRE_COgreDataNodeFile.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H
#include "animpluginOGRE_CRigLogicFile.h"
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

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
    , m_scratchPose()
    , m_cloths()
    , m_hairs()
    , m_hairRenderers()
    , m_rigLogic( GUCEF_NULL )
    , m_morphWeights( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreAnimatedEntity::~COgreAnimatedEntity()
{GUCEF_TRACE;

    DetachNodeProperties();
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
    m_scratchPose.Reserve( definition->GetBoneCount() );
    definition->GetBindPose( m_pose );
    m_entity = entity;
    m_heldLod = 0xFFFFFFFF;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::Unbind( bool resetBones )
{GUCEF_TRACE;

    DetachNodeProperties();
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
    if ( GUCEF_NULL != m_rigLogic )
        m_rigLogic->Update( dt, m_pose );
    UpdateHeldBones();
    if ( !m_applier.Apply( m_pose ) )
        return false;
    if ( m_applyRootMotion )
        ApplyRootMotion();
    UpdateAttachments( dt );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreAnimatedEntity::ApplyPose( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return false;
    UpdateHeldBones();
    if ( GUCEF_NULL != m_rigLogic && pose.GetBoneCount() == m_scratchPose.GetBoneCount() )
    {
        // the pose is the caller's: the corrections of the rig go on a copy
        m_scratchPose = pose;
        m_rigLogic->Update( 0.0f, m_scratchPose );
        return m_applier.Apply( m_scratchPose );
    }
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

bool
COgreAnimatedEntity::GetProperty( const Ogre::SceneNode& node, const CORE::CString& key, CORE::CString& value )
{GUCEF_TRACE;

    return PLUGINGLUE::OGRE::GetUserDataText( node.getUserObjectBindings(), key.STL_String(), value ) && !value.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreAnimatedEntity::AttachNodeProperties( const Ogre::String& group, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    DetachNodeProperties();
    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_entity->getParentSceneNode() )
        return 0;
    const Ogre::SceneNode& node = *m_entity->getParentSceneNode();
    const ANIMATION::TSkeletonDefinitionPtr& skeleton = m_applier.GetDefinition();
    UInt32 made = 0;

    // the key of the n-th thing of a kind: the name, then name_2, name_3, ...
    for ( UInt32 n=1; ; ++n )
    {
        const CORE::CString key = 1 == n ? CORE::CString( "gucefCloth" ) : "gucefCloth_" + CORE::UInt32ToString( n );
        CORE::CString file;
        if ( !GetProperty( node, key, file ) )
            break;
        ANIMATION::CClothDefinition definition;
        CORE::CDataNode document;
        CORE::CString problem;
        COgreClothDeformer* cloth = GUCEF_NULL;
        if ( COgreDataNodeFile::Load( file.STL_String(), group, ANIMATION::CClothDefinition::FileExtension, document, problem ) && definition.Deserialize( document, problem ) )
        {
            cloth = GUCEF_NEW COgreClothDeformer();
            if ( cloth->Bind( *m_entity, definition, skeleton, problem ) )
            {
                m_cloths.push_back( cloth );
                ++made;
                continue;
            }
            GUCEF_DELETE cloth;
        }
        problems.push_back( key + " \"" + file + "\": " + problem );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreAnimatedEntity: the cloth of the property " << problems.back() );
    }

    for ( UInt32 n=1; ; ++n )
    {
        const CORE::CString key = 1 == n ? CORE::CString( "gucefHair" ) : "gucefHair_" + CORE::UInt32ToString( n );
        CORE::CString file;
        if ( !GetProperty( node, key, file ) )
            break;
        ANIMATION::CHairStrandsDefinition definition;
        CORE::CDataNode document;
        CORE::CString problem;
        if ( COgreDataNodeFile::Load( file.STL_String(), group, ANIMATION::CHairStrandsDefinition::FileExtension, document, problem ) && definition.Deserialize( document, problem ) )
        {
            COgreHairAttacher* hair = GUCEF_NEW COgreHairAttacher();
            if ( hair->Bind( *m_entity, definition, problem ) )
            {
                // the strands are drawn; a groom that cannot be drawn keeps its strand data
                COgreHairRenderer* renderer = GUCEF_NEW COgreHairRenderer();
                if ( !renderer->Create( *m_entity, *hair, problem ) )
                {
                    GUCEF_DELETE renderer;
                    renderer = GUCEF_NULL;
                    problems.push_back( key + " \"" + file + "\": not drawn: " + problem );
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreAnimatedEntity: the hair of the property " << problems.back() );
                }
                m_hairs.push_back( hair );
                m_hairRenderers.push_back( renderer );
                ++made;
                continue;
            }
            GUCEF_DELETE hair;
        }
        problems.push_back( key + " \"" + file + "\": " + problem );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreAnimatedEntity: the hair of the property " << problems.back() );
    }

    for ( UInt32 n=1; ; ++n )
    {
        const CORE::CString key = 1 == n ? CORE::CString( "gucefRigLogic" ) : "gucefRigLogic_" + CORE::UInt32ToString( n );
        CORE::CString file;
        if ( !GetProperty( node, key, file ) )
            break;
        CORE::CString problem;
        if ( GUCEF_NULL != m_rigLogic )
            problem = "the entity has the rig logic of an earlier property already: an entity has one";
        else
        {
            COgreMorphWeightApplier* morphs = GUCEF_NEW COgreMorphWeightApplier();
            if ( !morphs->Attach( m_entity ) )
            {
                GUCEF_DELETE morphs;
                morphs = GUCEF_NULL;
            }
            COgreRigLogicDriver* rig = GUCEF_NEW COgreRigLogicDriver();
            if ( rig->Load( file.STL_String(), group, skeleton, morphs, problem ) )
            {
                m_rigLogic = rig;
                m_morphWeights = morphs;
                ++made;
                continue;
            }
            GUCEF_DELETE rig;
            GUCEF_DELETE morphs;
        }
        problems.push_back( key + " \"" + file + "\": " + problem );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreAnimatedEntity: the rig logic of the property " << problems.back() );
    }
    return made;
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::DetachNodeProperties( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_cloths.size(); ++i )
        GUCEF_DELETE m_cloths[ i ];
    m_cloths.clear();
    for ( size_t i=0; i<m_hairRenderers.size(); ++i )
        GUCEF_DELETE m_hairRenderers[ i ];
    m_hairRenderers.clear();
    for ( size_t i=0; i<m_hairs.size(); ++i )
        GUCEF_DELETE m_hairs[ i ];
    m_hairs.clear();
    GUCEF_DELETE m_rigLogic;
    m_rigLogic = GUCEF_NULL;
    if ( GUCEF_NULL != m_morphWeights )
    {
        m_morphWeights->Detach();
        GUCEF_DELETE m_morphWeights;
        m_morphWeights = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreAnimatedEntity::UpdateAttachments( Float32 dt )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_cloths.size(); ++i )
        m_cloths[ i ]->Update( dt );
    for ( size_t i=0; i<m_hairs.size(); ++i )
    {
        m_hairs[ i ]->Update();
        if ( GUCEF_NULL != m_hairRenderers[ i ] )
            m_hairRenderers[ i ]->Update();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreAnimatedEntity::GetClothCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_cloths.size();
}

/*-------------------------------------------------------------------------*/

COgreClothDeformer*
COgreAnimatedEntity::GetCloth( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_cloths.size() ? m_cloths[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreAnimatedEntity::GetHairCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_hairs.size();
}

/*-------------------------------------------------------------------------*/

COgreHairAttacher*
COgreAnimatedEntity::GetHair( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_hairs.size() ? m_hairs[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreHairRenderer*
COgreAnimatedEntity::GetHairRenderer( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_hairRenderers.size() ? m_hairRenderers[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreRigLogicDriver*
COgreAnimatedEntity::GetRigLogic( void ) const
{GUCEF_TRACE;

    return m_rigLogic;
}

/*-------------------------------------------------------------------------*/

COgreMorphWeightApplier*
COgreAnimatedEntity::GetMorphWeights( void ) const
{GUCEF_TRACE;

    return m_morphWeights;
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
