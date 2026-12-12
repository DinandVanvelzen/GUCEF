/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreSceneNode.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_COgreParticleStepping.h"
#include "pluginglueOGRE_CEffectPlayerImpl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A particle system of a template, pooled per template and stepped by COgreParticleStepping on the age of the effect.
 *
 *  What a layer can do with ParticleFX: the node is placed and scaled (the scale moves the emitters and, for a system
 *  that is not in world space, scales the billboards with the node); a system in world space has its particle size
 *  scaled through its default dimensions. Colour and alpha curves are not applied: the colour of a particle belongs to
 *  the template's affectors, so a fading stop stops the emitters and lets the particles live out their lives.
 */
class CEffectParticleLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectParticleLayer( const SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_object()
        , m_system( GUCEF_NULL )
        , m_node( GUCEF_NULL )
        , m_state()
        , m_baseWidth( 0.0f )
        , m_baseHeight( 0.0f )
        , m_fading( false )
        , m_scale( -1.0f )
    {GUCEF_TRACE;
    }

    virtual ~CEffectParticleLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_object = services.pools->Acquire( EFFECTPOOLEDKIND_PARTICLESYSTEM, m_layer.particleTemplate );
        if ( m_object.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectParticleLayer: The particle system of the template \"" << m_layer.particleTemplate << "\" cannot be made" );
            return false;
        }
        m_system = static_cast< Ogre::ParticleSystem* >( m_object->GetObject() );
        m_node = m_object->GetNode();

        COgreParticleStepping::TakeOver( *m_system );
        m_system->setKeepParticlesInLocalSpace( !m_layer.worldSpace );
        // the template holds the size the pooled system had before a layer scaled it
        m_baseWidth = m_system->getDefaultWidth();
        m_baseHeight = m_system->getDefaultHeight();
        Ogre::ParticleSystemManager* manager = Ogre::ParticleSystemManager::getSingletonPtr();
        const Ogre::ParticleSystem* source = GUCEF_NULL != manager ? manager->getTemplate( m_layer.particleTemplate.STL_String() ) : GUCEF_NULL;
        if ( GUCEF_NULL != source )
        {
            m_baseWidth = source->getDefaultWidth();
            m_baseHeight = source->getDefaultHeight();
        }
        if ( m_layer.worldSpace )
            m_system->setDefaultDimensions( m_baseWidth, m_baseHeight );
        m_fading = false;
        m_scale = -1.0f;

        // placed before it starts: the particles of a world space system are made where the node is
        Place( frame );
        COgreParticleStepping::Restart( *m_system, m_state, frame.seed, m_layer.particlePrewarm > 0.0f ? m_layer.particlePrewarm : COgreParticleStepping::GetPrewarm( m_node ) );
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_system )
            return;
        Place( frame );
        COgreParticleStepping::Advance( *m_system, m_state, frame.deltaSeconds );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fading = true;
        if ( GUCEF_NULL != m_system )
            COgreParticleStepping::StopEmitting( *m_system );
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_system )
            return true;
        return m_fading && 0 == m_system->getNumParticles();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // parked by the free list when the reference goes: emitters off, particles cleared, hidden
        m_system = GUCEF_NULL;
        m_node = GUCEF_NULL;
        m_object.Unlink();
    }

    virtual UInt32 GetParticleCount( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_system ? (UInt32) m_system->getNumParticles() : 0;
    }

    virtual UInt32 GetParticleQuota( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_system )
            return (UInt32) m_system->getParticleQuota();
        Ogre::ParticleSystemManager* manager = Ogre::ParticleSystemManager::getSingletonPtr();
        if ( GUCEF_NULL == manager )
            return 0;
        const Ogre::ParticleSystem* system = manager->getTemplate( m_layer.particleTemplate.STL_String() );
        return GUCEF_NULL != system ? (UInt32) system->getParticleQuota() : 0;
    }

    private:

    void Place( const SEffectLayerFrame& frame )
    {GUCEF_TRACE;

        m_node->setPosition( frame.position );
        m_node->setOrientation( frame.orientation );

        Float32 scale = m_layer.GetSizeAt( frame.layerNormalizedTime );
        if ( m_layer.scaleWithTarget )
            scale *= frame.targetRadius;
        if ( scale < 0.0f )
            scale = 0.0f;
        if ( scale != m_scale )
        {
            m_scale = scale;
            m_node->setScale( scale, scale, scale );
            if ( m_layer.worldSpace )
                m_system->setDefaultDimensions( m_baseWidth * scale, m_baseHeight * scale );
        }

        m_system->setVisible( !( frame.culled || frame.lodReduced ) );
    }

    TEffectPooledObjectPtr m_object;
    Ogre::ParticleSystem* m_system;
    Ogre::SceneNode* m_node;
    COgreParticleStepping::SState m_state;
    Float32 m_baseWidth;
    Float32 m_baseHeight;
    bool m_fading;
    Float32 m_scale;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateParticleLayer( const SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectParticleLayer( layer );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
