/*
 *  pluginglueOGRE_TestApp: the mesh particle renderer gucef_mesh of OgrePlugin_GucefParticleFX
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

#include <vector>

#include "OgreControllerManager.h"
#include "OgreDefaultHardwareBufferManager.h"
#include "OgreMaterialManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreParticle.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleSystemRenderer.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleEmitterFactory.h"
#include "OgreParticleAffector.h"
#include "OgreParticleAffectorFactory.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestLiveRootPlugins.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

int g_emittersAlive = 0;
int g_affectorsAlive = 0;
int g_renderersAlive = 0;

class CTestEmitter : public Ogre::ParticleEmitter
{
    public:

    CTestEmitter( Ogre::ParticleSystem* system, const Ogre::String& type ) : Ogre::ParticleEmitter( system )
    {
        mType = type;
        // the parameters are what a copy of an emitter takes over, its name and the emitter it emits among them
        if ( createParamDictionary( type ) )
            addBaseParameters();
        ++g_emittersAlive;
    }
    virtual ~CTestEmitter() { --g_emittersAlive; }
    virtual unsigned short _getEmissionCount( Ogre::Real ) { return 5; }
};

class CTestEmitterFactory : public Ogre::ParticleEmitterFactory
{
    public:

    virtual Ogre::String getName( void ) const { return "LiveRootTestEmitter"; }
    virtual Ogre::ParticleEmitter* createEmitter( Ogre::ParticleSystem* system )
    {
        Ogre::ParticleEmitter* emitter = OGRE_NEW CTestEmitter( system, getName() );
        mEmitters.push_back( emitter );
        return emitter;
    }
};

class CTestAffector : public Ogre::ParticleAffector
{
    public:

    CTestAffector( Ogre::ParticleSystem* system, const Ogre::String& type ) : Ogre::ParticleAffector( system ) { mType = type; ++g_affectorsAlive; }
    virtual ~CTestAffector() { --g_affectorsAlive; }
    virtual void _affectParticles( Ogre::ParticleSystem*, Ogre::Real ) {}
};

class CTestAffectorFactory : public Ogre::ParticleAffectorFactory
{
    public:

    virtual Ogre::String getName( void ) const { return "LiveRootTestAffector"; }
    virtual Ogre::ParticleAffector* createAffector( Ogre::ParticleSystem* system )
    {
        Ogre::ParticleAffector* affector = OGRE_NEW CTestAffector( system, getName() );
        mAffectors.push_back( affector );
        return affector;
    }
};

const Ogre::String&
GetTestRendererType( void )
{GUCEF_TRACE;

    static const Ogre::String type = "live_root_test_renderer";
    return type;
}

/** Draws nothing */
class CTestParticleRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    CTestParticleRenderer( void ) { ++g_renderersAlive; }
    virtual ~CTestParticleRenderer() { --g_renderersAlive; }
    virtual const Ogre::String& getType( void ) const { return GetTestRendererType(); }
    virtual void _updateRenderQueue( Ogre::RenderQueue*, std::vector< Ogre::Particle* >&, bool ) {}
    virtual void _setMaterial( Ogre::MaterialPtr& ) {}
    virtual void _notifyCurrentCamera( Ogre::Camera* ) {}
    virtual void _notifyAttached( Ogre::Node*, bool ) {}
    virtual void _notifyParticleQuota( size_t ) {}
    virtual void _notifyDefaultDimensions( Ogre::Real, Ogre::Real ) {}
    virtual void setRenderQueueGroup( Ogre::uint8 ) {}
    virtual void setRenderQueueGroupAndPriority( Ogre::uint8, Ogre::ushort ) {}
    virtual void setKeepParticlesInLocalSpace( bool ) {}
    virtual Ogre::SortMode _getSortMode( void ) const { return Ogre::SM_DISTANCE; }
    virtual void visitRenderables( Ogre::Renderable::Visitor*, bool ) {}
};

class CTestParticleRendererFactory : public Ogre::ParticleSystemRendererFactory
{
    public:

    virtual const Ogre::String& getType( void ) const { return GetTestRendererType(); }
    virtual Ogre::ParticleSystemRenderer* createInstance( const Ogre::String& ) { return OGRE_NEW CTestParticleRenderer(); }
    virtual void destroyInstance( Ogre::ParticleSystemRenderer* renderer ) { OGRE_DELETE renderer; }
};

/*-------------------------------------------------------------------------*/

/** The library of an Ogre plugin that was built beside this application, empty when there is none */
CORE::CString
FindPluginLibrary( const CORE::CString& moduleName )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const CORE::CString prefix;
    const CORE::CString extension( ".dll" );
    #else
    const CORE::CString prefix( "lib" );
    const CORE::CString extension( ".so" );
    #endif
    const CORE::CString moduleDir = CORE::RelativePath( "$MODULEDIR$" );
    const CORE::CString dirs[ 2 ] = { moduleDir, CORE::CombinePath( CORE::CombinePath( moduleDir, ".." ), "lib" ) };
    for ( UInt32 d=0; d<2; ++d )
    {
        const CORE::CString debugPath = CORE::CombinePath( dirs[ d ], prefix + moduleName + "_d" + extension );
        if ( CORE::FileExists( debugPath ) )
            return debugPath;
        const CORE::CString path = CORE::CombinePath( dirs[ d ], prefix + moduleName + extension );
        if ( CORE::FileExists( path ) )
            return path;
    }
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------*/

void
PerformLiveRootPluginTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LiveRootPlugins" );

    GUCEF_TESTFW_TESTCASE( "Live Root: a particle factory that is taken out leaves nothing of its type behind and can be added again" )
        try
        {
            Ogre::Root root( "", "", "" );
            // what a Root gets with its render system, which this one does without
            Ogre::DefaultHardwareBufferManager buffers;
            Ogre::ControllerManager controllers;
            Ogre::MaterialManager::getSingleton().initialise();
            Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
            manager._initialise();
            Ogre::SceneManager* scene = root.createSceneManager();
            for ( int round=0; round<2; ++round )
            {
                CTestEmitterFactory* emitters = OGRE_NEW CTestEmitterFactory();
                CTestAffectorFactory* affectors = OGRE_NEW CTestAffectorFactory();
                CTestParticleRendererFactory* renderers = OGRE_NEW CTestParticleRendererFactory();
                manager.addEmitterFactory( emitters );
                manager.addAffectorFactory( affectors );
                manager.addRendererFactory( renderers );

                // a template, a system made from it, and particles that emit particles themselves
                Ogre::ParticleSystem* source = manager.createTemplate( "LiveRootTestParticles", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
                source->setRenderer( GetTestRendererType() );
                source->addAffector( affectors->getName() );
                source->addAffector( affectors->getName() );
                source->addEmitter( emitters->getName() )->setEmittedEmitter( "Second" );
                source->addEmitter( emitters->getName() )->setName( "Second" );
                Ogre::ParticleSystem* system = scene->createParticleSystem( "LiveRootTestSystem", "LiveRootTestParticles" );
                scene->getRootSceneNode()->createChildSceneNode()->attachObject( system );
                system->_update( 0.1f );
                system->_update( 0.1f );
                ASSERT_TRUE( system->getNumParticles() > 0 );
                ASSERT_TRUE( g_emittersAlive > 4 && 4 == g_affectorsAlive && 2 == g_renderersAlive );

                // a factory that is not the registered one changes nothing
                CTestAffectorFactory other;
                manager.removeAffectorFactory( &other );
                ASSERT_TRUE( 4 == g_affectorsAlive );

                manager.removeRendererFactory( renderers );
                manager.removeAffectorFactory( affectors );
                manager.removeEmitterFactory( emitters );
                ASSERT_TRUE( 0 == g_emittersAlive && 0 == g_affectorsAlive && 0 == g_renderersAlive );
                ASSERT_TRUE( 0 == system->getNumEmitters() && 0 == system->getNumAffectors() && GUCEF_NULL == system->getRenderer() );
                ASSERT_TRUE( 0 == source->getNumEmitters() && 0 == source->getNumAffectors() && GUCEF_NULL == source->getRenderer() );
                OGRE_DELETE renderers;
                OGRE_DELETE affectors;
                OGRE_DELETE emitters;

                // the system lives on without them
                system->_update( 0.1f );
                bool refused = false;
                try
                {
                    system->addAffector( "LiveRootTestAffector" );
                }
                catch ( const Ogre::Exception& )
                {
                    refused = true;
                }
                ASSERT_TRUE( refused );
                system->detachFromParent();
                scene->destroyParticleSystem( system );
                manager.removeTemplate( "LiveRootTestParticles" );
            }
            root.destroySceneManager( scene );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Live Root tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Live Root: the particle plugin can be unloaded while templates use it, and loaded again" )
        const CORE::CString pluginPath = FindPluginLibrary( "OgrePlugin_GucefParticleFX" );
        GUCEF_TESTFW_SKIP_IF( pluginPath.IsNULLOrEmpty(), "the plugin OgrePlugin_GucefParticleFX is not built" );
        try
        {
            Ogre::Root root( "", "", "" );
            // what a Root gets with its render system, which this one does without
            Ogre::DefaultHardwareBufferManager buffers;
            Ogre::ControllerManager controllers;
            Ogre::MaterialManager::getSingleton().initialise();
            Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
            manager._initialise();
            for ( UInt32 round=0; round<3; ++round )
            {
                root.loadPlugin( pluginPath.C_String() );
                Ogre::ParticleSystem* source = manager.createTemplate( "LiveRootTestDrag", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
                source->addAffector( "GucefDrag" );
                source->setRenderer( "gucef_ribbon" );
                ASSERT_TRUE( 1 == source->getNumAffectors() && GUCEF_NULL != source->getRenderer() );
                root.unloadPlugin( pluginPath.C_String() );
                ASSERT_TRUE( 0 == source->getNumAffectors() && GUCEF_NULL == source->getRenderer() );
                manager.removeTemplate( "LiveRootTestDrag" );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Live Root tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Live Root: the render system of a plugin that is unloaded is not in the list of the Root any more" )
        const CORE::CString pluginPaths[ 2 ] = { FindPluginLibrary( "OgreRenderSystem_GL3Plus" ), FindPluginLibrary( "OgreRenderSystem_Vulkan" ) };
        GUCEF_TESTFW_SKIP_IF( pluginPaths[ 0 ].IsNULLOrEmpty() && pluginPaths[ 1 ].IsNULLOrEmpty(), "no render system plugin is built" );
        try
        {
            for ( UInt32 m=0; m<2; ++m )
            {
                if ( pluginPaths[ m ].IsNULLOrEmpty() )
                    continue;
                Ogre::Root root( "", "", "" );
                for ( UInt32 round=0; round<2; ++round )
                {
                    root.loadPlugin( pluginPaths[ m ].C_String() );
                    ASSERT_TRUE( 1 == root.getAvailableRenderers().size() );
                    root.unloadPlugin( pluginPaths[ m ].C_String() );
                    ASSERT_TRUE( root.getAvailableRenderers().empty() );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Live Root tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
