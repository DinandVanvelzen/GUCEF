/*
 *  AssetWorkbenchLib: a frozen scene for the passes and tiles of a photo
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

#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#include "AssetWorkbenchLib_CStageCaptureScope.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const MeshLodBiasKey = "AssetWorkbench/MeshLodBias";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageCaptureScope::CStageCaptureScope( CWorkbenchStage& stage )
    : m_stage( stage )
    , m_outermost( 0 == stage.m_captureScopes )
    , m_timeFactor( 1.0f )
    , m_particles()
    , m_entities()
{GUCEF_TRACE;

    ++m_stage.m_captureScopes;
    if ( !m_outermost )
        return;
    try
    {
        if ( GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
        {
            m_timeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
            Ogre::ControllerManager::getSingleton().setTimeFactor( 0.0f );
        }
        Collect( m_stage.GetContentNode() );
        for ( size_t i=0; i<m_particles.size(); ++i )
            m_particles[ i ].system->setSpeedFactor( 0.0f );
        // the most detailed level: level 0 is both the most and the least detailed level allowed
        for ( size_t i=0; i<m_entities.size(); ++i )
            m_entities[ i ].entity->setMeshLodBias( 1.0f, 0, 0 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CStageCaptureScope: The scene of " << m_stage.GetName() << " cannot be frozen fully: " << e.getFullDescription() );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

CStageCaptureScope::~CStageCaptureScope()
{GUCEF_TRACE;

    if ( m_stage.m_captureScopes > 0 )
        --m_stage.m_captureScopes;
    if ( !m_outermost )
        return;
    try
    {
        if ( GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
            Ogre::ControllerManager::getSingleton().setTimeFactor( m_timeFactor );
        for ( size_t i=0; i<m_particles.size(); ++i )
            m_particles[ i ].system->setSpeedFactor( m_particles[ i ].speedFactor );
        for ( size_t i=0; i<m_entities.size(); ++i )
        {
            const SMeshLodBias& bias = m_entities[ i ].bias;
            m_entities[ i ].entity->setMeshLodBias( bias.factor, bias.maxDetailIndex, bias.minDetailIndex );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CStageCaptureScope: The scene of " << m_stage.GetName() << " cannot be restored fully: " << e.getFullDescription() );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CStageCaptureScope::Collect( Ogre::SceneNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return;
    const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
    {
        Ogre::MovableObject* object = objects[ i ];
        const Ogre::String& type = object->getMovableType();
        if ( type == Ogre::MOT_PARTICLE_SYSTEM )
        {
            SParticleState state;
            state.system = static_cast< Ogre::ParticleSystem* >( object );
            state.speedFactor = state.system->getSpeedFactor();
            m_particles.push_back( state );
        }
        else
        if ( type == Ogre::MOT_ENTITY )
        {
            SEntityState state;
            state.entity = static_cast< Ogre::Entity* >( object );
            state.bias = GetMeshLodBias( *state.entity );
            m_entities.push_back( state );
        }
    }
    const Ogre::SceneNode::ChildNodeMap& children = node->getChildren();
    for ( size_t i=0; i<children.size(); ++i )
        Collect( static_cast< Ogre::SceneNode* >( children[ i ] ) );
}

/*-------------------------------------------------------------------------*/

void
CStageCaptureScope::SetMeshLodBias( Ogre::Entity& entity, const SMeshLodBias& bias )
{GUCEF_TRACE;

    entity.setMeshLodBias( bias.factor, bias.maxDetailIndex, bias.minDetailIndex );
    entity.getUserObjectBindings().setUserAny( MeshLodBiasKey, Ogre::Any( bias ) );
}

/*-------------------------------------------------------------------------*/

CStageCaptureScope::SMeshLodBias
CStageCaptureScope::GetMeshLodBias( const Ogre::Entity& entity )
{GUCEF_TRACE;

    const Ogre::Any& stored = entity.getUserObjectBindings().getUserAny( MeshLodBiasKey );
    if ( !stored.has_value() )
        return SMeshLodBias();
    try
    {
        return Ogre::any_cast< SMeshLodBias >( stored );
    }
    catch ( const std::exception& )
    {
        return SMeshLodBias();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
