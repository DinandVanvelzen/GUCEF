/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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
#include <algorithm>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreRenderQueue.h"
#include "OgreParticle.h"
#include "OgreParticleIterator.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleAffector.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextRibbonRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextTrailRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextSpriteSheetRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextParticleFx.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CORE::CString ParticleFxBasePluginGroup = "ogrenextparticlefxBase";
const CORE::CString ParticleFxPluginGroup = "ogrenextparticlefx";
const float StepSeconds = 0.1f;

/** Loads the support library with the NULL render system, the VFS plugin and the ParticleFX plugin of OgreNext, and initialises the Root with a window and the HLMS */
bool
LoadBaseSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ParticleFxBasePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_ParticleFX", "OgreNextPlugin", false );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;

    // the scene managers need the HLMS and with them the base material, which the render system makes with its first window
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( !rootSetup.InitialiseRoot( "Null" ) )
        return false;
    if ( GUCEF_NULL == Ogre::Root::getSingleton().createRenderWindow( "ParticleFxWindow", 64, 64, false ) )
        return false;
    return rootSetup.RegisterHlms();
}

/*-------------------------------------------------------------------------*/

/** Loads the plugin under test, as the bootstrap configuration of an application does */
bool
LoadParticleFxPlugin( void )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ParticleFxPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefParticleFX", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

/** Takes the plugins and the Root out again */
void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( ParticleFxPluginGroup );
    pluginControl.ClearMetaDataFromGroup( ParticleFxPluginGroup );
    pluginControl.UnloadPluginGroup( ParticleFxBasePluginGroup );
    pluginControl.ClearMetaDataFromGroup( ParticleFxBasePluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Whether the particle system manager can make an affector of the type */
bool
CanMakeAffector( Ogre::SceneManager* sceneManager, const Ogre::String& type )
{GUCEF_TRACE;

    Ogre::ParticleSystem* system = sceneManager->createParticleSystem( 10 );
    bool made = false;
    try
    {
        made = GUCEF_NULL != system->addAffector( type );
    }
    catch ( const Ogre::Exception& )
    {
        made = false;
    }
    sceneManager->destroyParticleSystem( system );
    return made;
}

/*-------------------------------------------------------------------------*/

/** A scene manager with a particle system on a node, a camera and the plugin under test loaded */
class CParticleFxFixture
{
    public:

    CParticleFxFixture( void )
        : m_sceneManager( GUCEF_NULL )
        , m_node( GUCEF_NULL )
        , m_camera( GUCEF_NULL )
        , m_system( GUCEF_NULL )
    {GUCEF_TRACE;
    }

    ~CParticleFxFixture()
    {GUCEF_TRACE;

        Destroy();
    }

    /** The systems loaded, a scene manager with a camera and a system of the renderer type with a point emitter */
    bool Create( const Ogre::String& rendererType, size_t quota )
    {GUCEF_TRACE;

        if ( !LoadBaseSystems() || !LoadParticleFxPlugin() )
            return false;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root )
            return false;
        m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 0, "pluginglueOGRENEXT_ParticleFx" );
        if ( GUCEF_NULL == m_sceneManager )
            return false;
        m_camera = m_sceneManager->createCamera( "ParticleFxCamera" );
        m_system = m_sceneManager->createParticleSystem( quota );
        m_system->setNonVisibleUpdateTimeout( 0 );
        m_system->setRenderer( rendererType );
        Ogre::ParticleEmitter* emitter = m_system->addEmitter( "Point" );
        emitter->setParameter( "emission_rate", "10" );
        emitter->setParameter( "time_to_live", "10" );
        emitter->setParameter( "velocity", "10" );
        emitter->setParameter( "direction", "1 0 0" );
        emitter->setParameter( "angle", "0" );
        m_node = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_node->attachObject( m_system );
        return true;
    }

    /** The particle system, the scene manager, the plugins and the Root go, in that order */
    void Destroy( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_sceneManager )
        {
            if ( GUCEF_NULL != m_system )
            {
                m_node->detachObject( m_system );
                m_sceneManager->destroyParticleSystem( m_system );
            }
            m_system = GUCEF_NULL;
            if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
                Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
            m_sceneManager = GUCEF_NULL;
            m_node = GUCEF_NULL;
            m_camera = GUCEF_NULL;
        }
        UnloadSystems();
    }

    Ogre::SceneManager* GetSceneManager( void ) const { return m_sceneManager; }
    Ogre::ParticleSystem* GetSystem( void ) const { return m_system; }
    Ogre::Camera* GetCamera( void ) const { return m_camera; }
    Ogre::SceneNode* GetNode( void ) const { return m_node; }

    /** Steps the system the number of times, StepSeconds each */
    void Step( int steps )
    {GUCEF_TRACE;

        for ( int i=0; i<steps; ++i )
            m_system->_update( StepSeconds );
    }

    /** The active particles, in the list that renderers are given */
    void GetParticles( Ogre::list< Ogre::Particle* >::type& particles )
    {GUCEF_TRACE;

        particles.clear();
        Ogre::ParticleIterator iterator = m_system->_getIterator();
        while ( !iterator.end() )
            particles.push_back( iterator.getNext() );
    }

    /** The active particle that has lived the longest, NULL when there is none */
    Ogre::Particle* GetOldest( void )
    {GUCEF_TRACE;

        Ogre::Particle* oldest = GUCEF_NULL;
        Ogre::ParticleIterator iterator = m_system->_getIterator();
        while ( !iterator.end() )
        {
            Ogre::Particle* particle = iterator.getNext();
            if ( GUCEF_NULL == oldest || particle->mTimeToLive < oldest->mTimeToLive )
                oldest = particle;
        }
        return oldest;
    }

    /** Asks the renderer of the system for its renderables, as the system does when it is rendered */
    bool UpdateRenderQueue( Ogre::RenderableArray& renderables )
    {GUCEF_TRACE;

        Ogre::list< Ogre::Particle* >::type particles;
        GetParticles( particles );
        m_system->getRenderer()->_updateRenderQueue( m_sceneManager->getRenderQueue(), m_camera, m_camera, particles, false, renderables );
        return true;
    }

    private:

    CParticleFxFixture( const CParticleFxFixture& src );
    CParticleFxFixture& operator=( const CParticleFxFixture& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    Ogre::Camera* m_camera;
    Ogre::ParticleSystem* m_system;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the affectors and renderers are registered with the particle system manager while the plugin is loaded, and are not there before" )
        try
        {
            ASSERT_TRUE( LoadBaseSystems() );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL == root )
                throw std::exception();
            Ogre::SceneManager* sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 0, "pluginglueOGRENEXT_ParticleFxRegistration" );

            ASSERT_FALSE( CanMakeAffector( sceneManager, "GucefColourCurve" ) );
            ASSERT_FALSE( CanMakeAffector( sceneManager, "GucefDrag" ) );

            ASSERT_TRUE( LoadParticleFxPlugin() );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefColourCurve" ) );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefSizeCurve" ) );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefDrag" ) );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefVortex" ) );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefWind" ) );
            ASSERT_TRUE( CanMakeAffector( sceneManager, "GucefOrbit" ) );
            // the affectors of the ParticleFX plugin of OgreNext are still there
            ASSERT_TRUE( CanMakeAffector( sceneManager, "LinearForce" ) );

            Ogre::ParticleSystem* system = sceneManager->createParticleSystem( 10 );
            system->setRenderer( "gucef_ribbon" );
            ASSERT_TRUE( "gucef_ribbon" == system->getRenderer()->getType() );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextRibbonRenderer* >( system->getRenderer() ) );
            system->setRenderer( "gucef_trail" );
            ASSERT_TRUE( "gucef_trail" == system->getRenderer()->getType() );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextTrailRenderer* >( system->getRenderer() ) );
            system->setRenderer( "gucef_sprite_sheet" );
            ASSERT_TRUE( "gucef_sprite_sheet" == system->getRenderer()->getType() );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextSpriteSheetRenderer* >( system->getRenderer() ) );
            sceneManager->destroyParticleSystem( system );

            root->destroySceneManager( sceneManager );
            UnloadSystems();
        }
        catch ( ... )
        {
            ERRORHERE;
            UnloadSystems();
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAffectors( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the drag affector slows the particles by exp( -drag * seconds ) over the steps, and a system without it keeps their speed" )
        try
        {
            const float drag = 1.0f;
            const int steps = 30;
            {
                CParticleFxFixture plain;
                ASSERT_TRUE( plain.Create( "billboard", 100 ) );
                plain.Step( steps );
                Ogre::Particle* oldest = plain.GetOldest();
                ASSERT_TRUE( GUCEF_NULL != oldest );
                if ( GUCEF_NULL != oldest )
                    ASSERT_TRUE( fabs( oldest->mDirection.length() - 10.0f ) < 0.001f );
            }
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "billboard", 100 ) );
            Ogre::ParticleAffector* affector = fixture.GetSystem()->addAffector( "GucefDrag" );
            ASSERT_TRUE( GUCEF_NULL != affector );
            if ( GUCEF_NULL == affector )
                throw std::exception();
            affector->setParameter( "drag", "1.0" );
            ASSERT_TRUE( fabs( Ogre::StringConverter::parseReal( affector->getParameter( "drag" ), 0.0f ) - drag ) < 0.0001f );
            fixture.Step( steps );
            ASSERT_TRUE( fixture.GetSystem()->getNumParticles() > 10 );

            // the oldest particle was affected once per step since it was emitted, the last emission being in the last steps
            Ogre::Particle* oldest = fixture.GetOldest();
            ASSERT_TRUE( GUCEF_NULL != oldest );
            if ( GUCEF_NULL != oldest )
            {
                const float speed = oldest->mDirection.length();
                ASSERT_TRUE( speed < 10.0f * expf( -drag * StepSeconds * (float) ( steps - 2 ) ) + 0.01f );
                ASSERT_TRUE( speed > 10.0f * expf( -drag * StepSeconds * (float) steps ) - 0.01f );
            }
            // a younger particle is faster than the oldest
            Ogre::list< Ogre::Particle* >::type particles;
            fixture.GetParticles( particles );
            float fastest = 0.0f;
            for ( Ogre::list< Ogre::Particle* >::type::iterator i = particles.begin(); i != particles.end(); ++i )
                if ( (*i)->mDirection.length() > fastest )
                    fastest = (*i)->mDirection.length();
            ASSERT_TRUE( GUCEF_NULL != oldest && fastest > oldest->mDirection.length() + 1.0f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the colour curve affector sets the colour of a particle from its age, the size curve affector its size" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "billboard", 100 ) );
            Ogre::ParticleAffector* colour = fixture.GetSystem()->addAffector( "GucefColourCurve" );
            Ogre::ParticleAffector* size = fixture.GetSystem()->addAffector( "GucefSizeCurve" );
            ASSERT_TRUE( GUCEF_NULL != colour && GUCEF_NULL != size );
            if ( GUCEF_NULL == colour || GUCEF_NULL == size )
                throw std::exception();
            // red at the birth, blue at the death
            colour->setParameter( "keys", "0 1 0 0 1 1 0 0 1 1" );
            // the default size at the birth, three times it at the death
            size->setParameter( "keys", "0 1 1 1 3 3" );
            fixture.GetSystem()->setDefaultDimensions( 2.0f, 2.0f );
            fixture.Step( 50 );

            Ogre::Particle* oldest = fixture.GetOldest();
            ASSERT_TRUE( GUCEF_NULL != oldest );
            if ( GUCEF_NULL != oldest )
            {
                const float age = 1.0f - oldest->mTimeToLive / oldest->mTotalTimeToLive;
                ASSERT_TRUE( age > 0.3f && age < 0.6f );
                ASSERT_TRUE( fabs( oldest->mColour.r - ( 1.0f - age ) ) < 0.03f );
                ASSERT_TRUE( fabs( oldest->mColour.b - age ) < 0.03f );
                ASSERT_TRUE( fabs( oldest->mColour.a - 1.0f ) < 0.001f );
                ASSERT_TRUE( oldest->getOwnWidth() > 0.0f );
                ASSERT_TRUE( fabs( oldest->getOwnWidth() - 2.0f * ( 1.0f + 2.0f * age ) ) < 0.15f );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the wind affector moves the velocity of the particles to its velocity" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "billboard", 100 ) );
            Ogre::ParticleAffector* wind = fixture.GetSystem()->addAffector( "GucefWind" );
            ASSERT_TRUE( GUCEF_NULL != wind );
            if ( GUCEF_NULL == wind )
                throw std::exception();
            wind->setParameter( "velocity", "0 5 0" );
            wind->setParameter( "response", "5" );
            fixture.Step( 40 );
            Ogre::Particle* oldest = fixture.GetOldest();
            ASSERT_TRUE( GUCEF_NULL != oldest );
            if ( GUCEF_NULL != oldest )
            {
                ASSERT_TRUE( fabs( oldest->mDirection.y - 5.0f ) < 0.2f );
                ASSERT_TRUE( fabs( oldest->mDirection.x ) < 0.2f );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRibbonRenderer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the ribbon renderer puts one strip element on every particle in the order of their age and queues its renderable" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "gucef_ribbon", 100 ) );
            PLUGINGLUE::OGRENEXT::COgreNextRibbonRenderer* ribbon = dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextRibbonRenderer* >( fixture.GetSystem()->getRenderer() );
            ASSERT_TRUE( GUCEF_NULL != ribbon );
            if ( GUCEF_NULL == ribbon )
                throw std::exception();

            // no particles: nothing to draw
            Ogre::RenderableArray renderables;
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            ASSERT_TRUE( 0 == ribbon->GetElementCount() && renderables.empty() );

            fixture.Step( 20 );
            const size_t count = fixture.GetSystem()->getNumParticles();
            ASSERT_TRUE( count > 10 );
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            ASSERT_TRUE( count == ribbon->GetElementCount() );
            ASSERT_TRUE( 1 == renderables.size() );

            // along the strip by age: from 0 at the youngest to the tiling at the oldest, never back
            const GUCEF::vector< float >& coords = ribbon->GetTexCoords();
            ASSERT_TRUE( count == coords.size() );
            if ( count == coords.size() && count > 1 )
            {
                ASSERT_TRUE( fabs( coords.front() ) < 0.0001f );
                ASSERT_TRUE( fabs( coords.back() - 1.0f ) < 0.0001f );
                bool ascending = true;
                for ( size_t i=1; i<count; ++i )
                    if ( coords[ i ] < coords[ i - 1 ] )
                        ascending = false;
                ASSERT_TRUE( ascending );
            }

            // by index and tiled: evenly spaced, three repeats
            ribbon->setParameter( "uv_mode", "index" );
            ribbon->setParameter( "uv_tiling", "3" );
            ASSERT_TRUE( ribbon->GetUvByIndex() && fabs( ribbon->GetUvTiling() - 3.0f ) < 0.0001f );
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            const GUCEF::vector< float >& tiled = ribbon->GetTexCoords();
            ASSERT_TRUE( count == tiled.size() );
            if ( count == tiled.size() && count > 2 )
            {
                ASSERT_TRUE( fabs( tiled.back() - 3.0f ) < 0.0001f );
                ASSERT_TRUE( fabs( tiled[ 1 ] - 3.0f / (float) ( count - 1 ) ) < 0.0001f );
            }
            ASSERT_TRUE( "index" == ribbon->getParameter( "uv_mode" ) );

            // the system takes the same way when it is asked for its render queue
            fixture.GetSystem()->_updateRenderQueue( fixture.GetSceneManager()->getRenderQueue(), fixture.GetCamera(), fixture.GetCamera() );
            ASSERT_TRUE( count == ribbon->GetElementCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTrailRenderer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the trail renderer keeps the positions of every particle up to its limit, queues its renderable, and drops the trails of particles that are gone" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "gucef_trail", 100 ) );
            PLUGINGLUE::OGRENEXT::COgreNextTrailRenderer* trail = dynamic_cast< PLUGINGLUE::OGRENEXT::COgreNextTrailRenderer* >( fixture.GetSystem()->getRenderer() );
            ASSERT_TRUE( GUCEF_NULL != trail );
            if ( GUCEF_NULL == trail )
                throw std::exception();
            trail->setParameter( "max_elements", "4" );
            trail->setParameter( "trail_lifetime", "1.0" );
            trail->setParameter( "min_vertex_distance", "0.5" );
            trail->setParameter( "width_keys", "0 1 1 0" );
            trail->setParameter( "colour_keys", "0 1 1 1 1 1 1 1 1 0" );
            ASSERT_TRUE( 4 == trail->GetMaxElements() );
            ASSERT_TRUE( 2 == trail->GetWidthKeys().size() / 2 );
            ASSERT_TRUE( 2 == trail->GetColourKeys().size() / 5 );

            Ogre::RenderableArray renderables;
            for ( int step=0; step<20; ++step )
            {
                fixture.Step( 1 );
                ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            }
            const size_t count = fixture.GetSystem()->getNumParticles();
            ASSERT_TRUE( count > 10 );
            ASSERT_TRUE( count == trail->GetTrailCount() );
            ASSERT_TRUE( 1 == renderables.size() );

            // the first particle moved 1 unit per step: it has the positions up to the limit, a younger one fewer
            Ogre::Particle* oldest = fixture.GetOldest();
            ASSERT_TRUE( GUCEF_NULL != oldest );
            if ( GUCEF_NULL != oldest )
                ASSERT_TRUE( 4 == trail->GetTrailPointCount( oldest ) );
            Ogre::list< Ogre::Particle* >::type particles;
            fixture.GetParticles( particles );
            size_t fewest = 1000;
            for ( Ogre::list< Ogre::Particle* >::type::iterator i = particles.begin(); i != particles.end(); ++i )
                if ( trail->GetTrailPointCount( *i ) < fewest )
                    fewest = trail->GetTrailPointCount( *i );
            ASSERT_TRUE( fewest >= 1 && fewest < 4 );

            // no new particles, and the old ones expire: their trails go
            fixture.GetSystem()->getEmitter( 0 )->setParameter( "emission_rate", "0" );
            fixture.Step( 120 );
            ASSERT_TRUE( 0 == fixture.GetSystem()->getNumParticles() );
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            ASSERT_TRUE( 0 == trail->GetTrailCount() );
            ASSERT_TRUE( renderables.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSpriteSheetRenderer( void )
{GUCEF_TRACE;

    typedef PLUGINGLUE::OGRENEXT::COgreNextSpriteSheetRenderer TSheet;

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the sprite sheet renderer computes the cell from the age of the particle, forward over the life by default and by the texture animation parameters otherwise" )
        try
        {
            // a sheet of 8 cells over the life: the first cell at birth, the last just before the death
            ASSERT_TRUE( 0 == TSheet::ComputeFrame( 10.0f, 10.0f, 0.0f, 8, 0, 0, 0.0f ) );
            ASSERT_TRUE( 4 == TSheet::ComputeFrame( 5.0f, 10.0f, 0.0f, 8, 0, 0, 0.0f ) );
            ASSERT_TRUE( 7 == TSheet::ComputeFrame( 0.1f, 10.0f, 0.0f, 8, 0, 0, 0.0f ) );
            // a part of the sheet: the cells 2 to 5
            ASSERT_TRUE( 2 == TSheet::ComputeFrame( 10.0f, 10.0f, 0.0f, 8, 2, 4, 0.0f ) );
            ASSERT_TRUE( 5 == TSheet::ComputeFrame( 0.1f, 10.0f, 0.0f, 8, 2, 4, 0.0f ) );
            // a count past the end of the sheet stops at the last cell
            ASSERT_TRUE( 7 == TSheet::ComputeFrame( 0.1f, 10.0f, 0.0f, 8, 6, 9, 0.0f ) );
            // a duration of a quarter of the life: four passes, the cell 4 at the age of 0.15
            ASSERT_TRUE( 4 == TSheet::ComputeFrame( 8.5f, 10.0f, 0.0f, 8, 0, 0, 2.5f ) );
            // a phase of a half pass moves the cell by half the count
            ASSERT_TRUE( 4 == TSheet::ComputeFrame( 10.0f, 10.0f, 0.5f, 8, 0, 0, 0.0f ) );
            // no animation: the phase picks the cell and it stays
            ASSERT_TRUE( 0 == TSheet::ComputeFrame( 3.0f, 10.0f, 0.0f, 8, 0, 0, -1.0f ) );
            ASSERT_TRUE( 4 == TSheet::ComputeFrame( 3.0f, 10.0f, 0.5f, 8, 0, 0, -1.0f ) );
            ASSERT_TRUE( 4 == TSheet::ComputeFrame( 9.0f, 10.0f, 0.5f, 8, 0, 0, -1.0f ) );
            // one cell is not a sheet
            ASSERT_TRUE( 0 == TSheet::ComputeFrame( 3.0f, 10.0f, 0.0f, 1, 0, 0, 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the sprite sheet renderer gives every particle the cell of its age: the older the particle, the higher the cell, and the billboard parameters and the texture animation parameters are set through the system" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "gucef_sprite_sheet", 100 ) );
            TSheet* sheet = dynamic_cast< TSheet* >( fixture.GetSystem()->getRenderer() );
            ASSERT_TRUE( GUCEF_NULL != sheet );
            if ( GUCEF_NULL == sheet )
                throw std::exception();

            // the parameters of the billboard renderer apply, the grid is 2 rows of 4 columns
            sheet->setParameter( "billboard_type", "oriented_self" );
            ASSERT_TRUE( "oriented_self" == sheet->getParameter( "billboard_type" ) );
            sheet->setParameter( "stacks", "2" );
            sheet->setParameter( "slices", "4" );
            ASSERT_TRUE( 2 == sheet->getTextureStacks() && 4 == sheet->getTextureSlices() );
            sheet->setParameter( "texcoord_start", "1" );
            sheet->setParameter( "texcoord_count", "6" );
            sheet->setParameter( "duration", "0" );
            sheet->setParameter( "random_offset", "false" );
            ASSERT_TRUE( 1 == sheet->GetTexcoordStart() && 6 == sheet->GetTexcoordCount() );
            ASSERT_TRUE( "6" == sheet->getParameter( "texcoord_count" ) );
            ASSERT_TRUE( "false" == sheet->getParameter( "random_offset" ) );

            // a system of the billboard renderer does not know the texture animation parameters
            {
                Ogre::ParticleSystem* plain = fixture.GetSceneManager()->createParticleSystem( 10 );
                plain->setRenderer( "billboard" );
                ASSERT_FALSE( plain->getRenderer()->setParameter( "texcoord_count", "6" ) );
                fixture.GetSceneManager()->destroyParticleSystem( plain );
            }

            fixture.Step( 40 );
            Ogre::RenderableArray renderables;
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            ASSERT_TRUE( 1 == renderables.size() );
            Ogre::list< Ogre::Particle* >::type particles;
            fixture.GetParticles( particles );
            const GUCEF::vector< Ogre::uint32 >& frames = sheet->GetFrames();
            ASSERT_TRUE( particles.size() > 10 && particles.size() == frames.size() );
            if ( particles.size() == frames.size() )
            {
                size_t index = 0;
                Ogre::uint32 lowest = 100, highest = 0;
                for ( Ogre::list< Ogre::Particle* >::type::iterator i = particles.begin(); i != particles.end(); ++i, ++index )
                {
                    const Ogre::Particle* p = *i;
                    const Ogre::uint32 expected = TSheet::ComputeFrame( p->mTimeToLive, p->mTotalTimeToLive, 0.0f, 8, 1, 6, 0.0f );
                    ASSERT_TRUE( expected == frames[ index ] );
                    ASSERT_TRUE( frames[ index ] >= 1 && frames[ index ] <= 6 );
                    lowest = std::min( lowest, frames[ index ] );
                    highest = std::max( highest, frames[ index ] );
                    // the cell follows the age: 6 cells over the life, from the cell 1 on
                    const float age = 1.0f - p->mTimeToLive / p->mTotalTimeToLive;
                    ASSERT_TRUE( frames[ index ] == 1 + (Ogre::uint32) ( age * 6.0f ) );
                }
                ASSERT_TRUE( highest > lowest );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the sprite sheet renderer with a random offset keeps the cell of a particle at the same age and moves it with the age, and a negative duration keeps one cell" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "gucef_sprite_sheet", 100 ) );
            TSheet* sheet = dynamic_cast< TSheet* >( fixture.GetSystem()->getRenderer() );
            ASSERT_TRUE( GUCEF_NULL != sheet );
            if ( GUCEF_NULL == sheet )
                throw std::exception();
            sheet->setParameter( "stacks", "1" );
            sheet->setParameter( "slices", "8" );
            sheet->setParameter( "duration", "-1" );
            sheet->setParameter( "random_offset", "true" );

            fixture.Step( 60 );
            Ogre::RenderableArray renderables;
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            const GUCEF::vector< Ogre::uint32 > first = sheet->GetFrames();
            ASSERT_TRUE( first.size() > 10 );
            fixture.Step( 5 );
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            const GUCEF::vector< Ogre::uint32 >& second = sheet->GetFrames();
            // the particles that are in both updates are the first of the list and keep their cell
            ASSERT_TRUE( second.size() >= first.size() );
            bool kept = true;
            bool varied = false;
            for ( size_t i=0; i<first.size() && i<second.size(); ++i )
            {
                if ( first[ i ] != second[ i ] )
                    kept = false;
                if ( first[ i ] != first[ 0 ] )
                    varied = true;
                ASSERT_TRUE( first[ i ] < 8 );
            }
            ASSERT_TRUE( kept );
            ASSERT_TRUE( varied );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ParticleFX plugin: the sprite sheet renderer plays a row per particle, a frame curve, passes over the life and a start phase" )
        try
        {
            CParticleFxFixture fixture;
            ASSERT_TRUE( fixture.Create( "gucef_sprite_sheet", 100 ) );
            TSheet* sheet = dynamic_cast< TSheet* >( fixture.GetSystem()->getRenderer() );
            ASSERT_TRUE( GUCEF_NULL != sheet );
            if ( GUCEF_NULL == sheet )
                throw std::exception();
            sheet->setParameter( "stacks", "4" );
            sheet->setParameter( "slices", "8" );
            ASSERT_TRUE( sheet->setParameter( "random_row", "true" ) && "true" == sheet->getParameter( "random_row" ) );
            fixture.Step( 60 );
            Ogre::RenderableArray renderables;
            ASSERT_TRUE( fixture.UpdateRenderQueue( renderables ) );
            Ogre::list< Ogre::Particle* >::type particles;
            fixture.GetParticles( particles );
            const GUCEF::vector< Ogre::uint32 > frames = sheet->GetFrames();
            ASSERT_TRUE( particles.size() > 10 && particles.size() == frames.size() );
            Ogre::uint32 rows = 0;
            size_t index = 0;
            for ( Ogre::list< Ogre::Particle* >::type::iterator i = particles.begin(); i != particles.end() && index < frames.size(); ++i, ++index )
            {
                const float age = 1.0f - (*i)->mTimeToLive / (*i)->mTotalTimeToLive;
                ASSERT_TRUE( frames[ index ] % 8 == (Ogre::uint32) ( age * 8.0f ) );
                rows |= 1u << ( frames[ index ] / 8 );
            }
            ASSERT_TRUE( 0 != ( rows & ( rows - 1 ) ) && rows < 16 );

            // the values between the parameters and the cells
            const GUCEF::PLUGINGLUE::OGRENEXT::CSpriteSheetAnimation& animation = sheet->GetAnimation();
            sheet->setParameter( "random_row", "false" );
            ASSERT_TRUE( sheet->setParameter( "cycles", "2" ) && 0 == animation.GetCell( 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) && 4 == animation.GetCell( 0.25f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) && 4 == animation.GetCell( 0.75f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) );
            sheet->setParameter( "cycles", "1" );
            ASSERT_TRUE( sheet->setParameter( "frame_curve", "0 1 1 1 0 0.5" ) );
            ASSERT_TRUE( 7 == animation.GetCell( 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) && 3 == animation.GetCell( 0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) && 5 == animation.GetCell( 0.6f, 1.0f, 0.0f, 0.0f, 1.0f, 1, 8 ) );
            sheet->setParameter( "frame_curve", "" );
            ASSERT_TRUE( sheet->setParameter( "start_phase", "0.25 0.5" ) && 2 == animation.GetCell( 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1, 8 ) && 4 == animation.GetCell( 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1, 8 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformParticleFxTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.ParticleFx" );

    TestRegistration();
    TestAffectors();
    TestRibbonRenderer();
    TestTrailRenderer();
    TestSpriteSheetRenderer();
}

/*-------------------------------------------------------------------------*/
