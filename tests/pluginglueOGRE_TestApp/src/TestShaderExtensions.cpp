/*
 *  pluginglueOGRE_TestApp: Tests of the shared hooks of the run time shader system: the sub render state factories of
 *  pluginglueOGRE and the post processing programs of its data folder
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

#include <stdlib.h>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreGpuProgramManager.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreShaderGenerator.h"
#include "OgreException.h"
#include "OgreResourceGroupManager.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#include "pluginglueOGRE_COgreShaderExtensions.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CTransformSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H ? */

#include "TestSupport.h"
#include "TestShaderExtensions.h"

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

const char* const OgrePluginGroup = "ogreshaderextensiontests";
const char* const QuadProgram = "GUCEF/FullscreenQuadVP";

/*-------------------------------------------------------------------------*/

/** Why nothing is rendered here, empty when it is */
CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems of the support library with the OpenGL 3+ render system and a headless window; the shader generator is not started */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    return GUCEF_NULL != setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_ShaderExtensions", 64, 64, false, &params );
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** The hook as COgreRootSetup uses it: registered once the generator runs, gone with it, and again after a restart */
void
TestExtensionsFollowTheGenerator( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "COgreShaderExtensions: registered when the shader generator starts, unregistered when it stops, registered again by a restart" )
        try
        {
            PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
            ASSERT_FALSE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() );
            ASSERT_TRUE( setup.StartShaderGenerator() );
            ASSERT_TRUE( setup.IsShaderGeneratorStarted() );
            ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() );

            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            const size_t generatorFactories = generator.getNumSubRenderStateFactories();
            ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::GetFactoryCount() <= generatorFactories );

            // a second Register with the same generator keeps what is there
            const size_t count = PLUGINGLUE::OGRE::COgreShaderExtensions::GetFactoryCount();
            ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::Register( generator ) );
            ASSERT_TRUE( generatorFactories == generator.getNumSubRenderStateFactories() );
            ASSERT_TRUE( count == PLUGINGLUE::OGRE::COgreShaderExtensions::GetFactoryCount() );

            setup.StopShaderGenerator();
            ASSERT_FALSE( setup.IsShaderGeneratorStarted() );
            ASSERT_FALSE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() );
            ASSERT_TRUE( 0 == PLUGINGLUE::OGRE::COgreShaderExtensions::GetFactoryCount() );

            // Unregister without anything registered is harmless
            PLUGINGLUE::OGRE::COgreShaderExtensions::Unregister();
            ASSERT_FALSE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() );

            ASSERT_TRUE( setup.StartShaderGenerator() );
            ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() );
            ASSERT_TRUE( count == PLUGINGLUE::OGRE::COgreShaderExtensions::GetFactoryCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ShaderExtensions tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The scripts of the data folder of pluginglueOGRE are mounted with Ogre's internal resources and parsed */
void
TestPostProcessProgram( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefPostProcess.program: the full screen quad vertex program GUCEF/FullscreenQuadVP exists and compiles" )
        try
        {
            Ogre::HighLevelGpuProgramManager& programManager = Ogre::HighLevelGpuProgramManager::getSingleton();
            ASSERT_TRUE( programManager.resourceExists( QuadProgram ) );
            Ogre::GpuProgramPtr program = Ogre::GpuProgramManager::getSingleton().getByName( QuadProgram );
            ASSERT_TRUE( program );
            ASSERT_TRUE( Ogre::GPT_VERTEX_PROGRAM == program->getType() );
            program->load();
            ASSERT_TRUE( program->isLoaded() );
            ASSERT_TRUE( program->isSupported() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ShaderExtensions tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The shader libraries of the GUCEF sub render states come from the data folder of pluginglueOGRE */
void
TestShaderLibraries( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GucefCommon.glsl and GucefInstancing.glsl are Ogre internal resources, the GUCEF_Transform factory is registered with the generator" )
        try
        {
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            const Ogre::String names[ 2 ] = { "GucefCommon.glsl", "GucefInstancing.glsl" };
            const char* const functions[ 2 ] = { "GUCEF_Bayer4", "GUCEF_InstanceCull" };
            for ( UInt32 i=0; i<2; ++i )
            {
                ASSERT_TRUE( groups.resourceExists( Ogre::RGN_INTERNAL, names[ i ] ) );
                Ogre::DataStreamPtr stream = groups.openResource( names[ i ], Ogre::RGN_INTERNAL );
                ASSERT_TRUE( stream && Ogre::String::npos != stream->getAsString().find( functions[ i ] ) );
            }
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            Ogre::RTShader::SubRenderStateFactory* factory = GUCEF_NULL;
            for ( size_t i=0; i<generator.getNumSubRenderStateFactories(); ++i )
            {
                if ( "GUCEF_Transform" == generator.getSubRenderStateFactory( i )->getType() )
                    factory = generator.getSubRenderStateFactory( i );
            }
            ASSERT_TRUE( GUCEF_NULL != factory );
            ASSERT_TRUE( "gucef_transform" == PLUGINGLUE::OGRE::CTransformSubRenderStateFactory::GetScriptKeyword() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ShaderExtensions tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformShaderExtensionsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.ShaderExtensions" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "ShaderExtensions: the Ogre systems with the OpenGL 3+ render system and a headless window" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ShaderExtensions tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestExtensionsFollowTheGenerator();
        TestPostProcessProgram();
        TestShaderLibraries();
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
