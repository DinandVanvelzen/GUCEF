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
#include "OgreParticle.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Follows the particles of a system over its steps: a particle keeps its id while its age grows; Ogre reuses the
 *  particle objects, so a younger particle in the same object is a new one. Births are kept, with the time they
 *  happened, until they are taken.
 */
class CParticleTracker : public TEffectParticleStepObserver
{
    public:

    CParticleTracker( void )
        : m_node( GUCEF_NULL ), m_tracked(), m_births(), m_nextId( 1 ), m_clock( 0.0 )
    {GUCEF_TRACE;
    }

    void Reset( const Ogre::SceneNode* node )
    {GUCEF_TRACE;

        m_node = node;
        m_tracked.clear();
        m_births.clear();
        m_clock = 0.0;
    }

    virtual void OnParticleStep( Ogre::ParticleSystem& system, Float32 stepSeconds ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // births kept at most between two takes: the oldest go first
        const size_t MaxBirths = 4096;

        m_clock += (Float64) stepSeconds;
        for ( TTrackedMap::iterator i = m_tracked.begin(); i != m_tracked.end(); ++i )
            (*i).second.seen = false;

        const size_t count = system.getNumParticles();
        for ( size_t n=0; n<count; ++n )
        {
            const Ogre::Particle* particle = system.getParticle( n );
            if ( Ogre::Particle::Visual != particle->mParticleType )
                continue;
            const Float32 age = particle->mTotalTimeToLive - particle->mTimeToLive;
            TTrackedMap::iterator found = m_tracked.find( particle );
            if ( found == m_tracked.end() || age + 1.0e-6f < (*found).second.age )
            {
                STracked tracked;
                tracked.id = m_nextId++;
                tracked.age = age;
                tracked.seen = true;
                m_tracked[ particle ] = tracked;

                SBirth birth;
                birth.id = tracked.id;
                birth.position = ToWorld( system, particle->mPosition );
                birth.velocity = DirectionToWorld( system, particle->mDirection );
                birth.bornAt = m_clock - (Float64) age;
                birth.lifetime = particle->mTotalTimeToLive;
                if ( m_births.size() >= MaxBirths )
                    m_births.erase( m_births.begin() );
                m_births.push_back( birth );
            }
            else
            {
                (*found).second.age = age;
                (*found).second.seen = true;
            }
        }

        TTrackedMap::iterator i = m_tracked.begin();
        while ( i != m_tracked.end() )
        {
            if ( (*i).second.seen )
                ++i;
            else
                m_tracked.erase( i++ );
        }
    }

    void TakeBirths( CEffectPlayer::TParticleVector& births )
    {GUCEF_TRACE;

        births.reserve( m_births.size() );
        for ( size_t b=0; b<m_births.size(); ++b )
        {
            CEffectPlayer::SParticle particle;
            particle.id = m_births[ b ].id;
            particle.position = m_births[ b ].position;
            particle.velocity = m_births[ b ].velocity;
            particle.age = (Float32) ( m_clock - m_births[ b ].bornAt );
            particle.lifetime = m_births[ b ].lifetime;
            births.push_back( particle );
        }
        m_births.clear();
    }

    void GetLive( Ogre::ParticleSystem& system, CEffectPlayer::TParticleVector& particles ) const
    {GUCEF_TRACE;

        const size_t count = system.getNumParticles();
        particles.reserve( count );
        for ( size_t n=0; n<count; ++n )
        {
            const Ogre::Particle* source = system.getParticle( n );
            TTrackedMap::const_iterator found = m_tracked.find( source );
            if ( Ogre::Particle::Visual != source->mParticleType || found == m_tracked.end() )
                continue;
            CEffectPlayer::SParticle particle;
            particle.id = (*found).second.id;
            particle.position = ToWorld( system, source->mPosition );
            particle.velocity = DirectionToWorld( system, source->mDirection );
            particle.age = source->mTotalTimeToLive - source->mTimeToLive;
            particle.lifetime = source->mTotalTimeToLive;
            particles.push_back( particle );
        }
    }

    private:

    struct STracked
    {
        UInt64 id;
        Float32 age;
        bool seen;
    };
    typedef GUCEF::map< const Ogre::Particle*, STracked > TTrackedMap;

    struct SBirth
    {
        UInt64 id;
        Ogre::Vector3 position;
        Ogre::Vector3 velocity;
        Float64 bornAt;                 /**< on the clock of the tracker */
        Float32 lifetime;
    };

    Ogre::Vector3 ToWorld( const Ogre::ParticleSystem& system, const Ogre::Vector3& position ) const
    {GUCEF_TRACE;

        if ( !system.getKeepParticlesInLocalSpace() || GUCEF_NULL == m_node )
            return position;
        return CEffectLine::ToWorld( *m_node, position );
    }

    /** The direction of a particle (metres per second, in the frame of its system) in world space */
    Ogre::Vector3 DirectionToWorld( const Ogre::ParticleSystem& system, const Ogre::Vector3& direction ) const
    {GUCEF_TRACE;

        if ( !system.getKeepParticlesInLocalSpace() || GUCEF_NULL == m_node )
            return direction;
        return CEffectLine::GetOrientation( *m_node ) * ( direction * CEffectLine::GetScale( *m_node ) );
    }

    const Ogre::SceneNode* m_node;
    TTrackedMap m_tracked;
    GUCEF::vector< SBirth > m_births;
    UInt64 m_nextId;
    Float64 m_clock;                    /**< seconds the tracker saw stepped */
};

/*-------------------------------------------------------------------------*/

/**
 *  A particle system of a template, pooled per template and stepped by TEffectParticleStepping on the age of the effect.
 *
 *  What a layer can do with ParticleFX: the node is placed and scaled (the scale moves the emitters and, for a system
 *  that is not in world space, scales the billboards with the node); a system in world space has its particle size
 *  scaled through its default dimensions. Colour and alpha curves are not applied: the colour of a particle belongs to
 *  the template's affectors, so a fading stop stops the emitters and lets the particles live out their lives.
 */
class CEffectParticleLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectParticleLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_object()
        , m_system( GUCEF_NULL )
        , m_node( GUCEF_NULL )
        , m_state()
        , m_baseWidth( 0.0f )
        , m_baseHeight( 0.0f )
        , m_fading( false )
        , m_scale( -1.0f )
        , m_tracking( false )
        , m_tracker()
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

        TEffectParticleStepping::TakeOver( *m_system );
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
        m_tracker.Reset( m_node );
        TEffectParticleStepping::Restart( *m_system, m_state, frame.seed, m_layer.particlePrewarm > 0.0f ? m_layer.particlePrewarm : TEffectParticleStepping::GetPrewarm( m_node ),
                                        m_tracking ? &m_tracker : GUCEF_NULL );
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_system )
            return;
        Place( frame );
        TEffectParticleStepping::Advance( *m_system, m_state, frame.deltaSeconds, m_tracking ? &m_tracker : GUCEF_NULL );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fading = true;
        if ( GUCEF_NULL != m_system )
            TEffectParticleStepping::StopEmitting( *m_system );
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

    virtual void SetParticleTracking( bool track ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_tracking = track;
    }

    virtual bool TakeParticleBirths( CEffectPlayer::TParticleVector& births ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_tracking )
            return false;
        m_tracker.TakeBirths( births );
        return true;
    }

    virtual bool GetLiveParticles( CEffectPlayer::TParticleVector& particles ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_tracking )
            return false;
        if ( GUCEF_NULL != m_system )
            m_tracker.GetLive( *m_system, particles );
        return true;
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
    TEffectParticleStepping::SState m_state;
    Float32 m_baseWidth;
    Float32 m_baseHeight;
    bool m_fading;
    Float32 m_scale;
    bool m_tracking;
    CParticleTracker m_tracker;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateParticleLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectParticleLayer( layer );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
