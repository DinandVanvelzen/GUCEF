/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreWindow.h"
#include "OgreHighLevelGpuProgramManager.h"
#include "OgreHighLevelGpuProgram.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreNextTest_ChildProcess.h"
#include "TestOgreNextVulkan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const VulkanPluginEnvironmentVariable = "GUCEF_OGRENEXT_TESTAPP_VULKAN_PLUGIN";
static const char* const VulkanRenderSystemName = "Vulkan Rendering Subsystem";
static const int HelperExitPass = 0;
static const int HelperExitFail = 3;
static const int HelperExitLoaderPresent = 4;

/*-------------------------------------------------------------------------*/

/** The part of the helper that loads the plug-in. Returns the Vulkan render system, null when it did not register */
static Ogre::RenderSystem*
LoadVulkanPlugin( CEnvironment& env, const GUCEF::CORE::CString& pluginPath )
{GUCEF_TRACE;

    // an optional plug-in: a failure is logged and not thrown
    env.GetRoot()->loadPlugin( pluginPath.C_String(), true, GUCEF_NULL );
    return env.GetRoot()->getRenderSystemByName( VulkanRenderSystemName );
}

/*-------------------------------------------------------------------------*/

/** V1: the render system with the NULL window compiles a GLSL program through glslang */
static int
RunHelperV1( CEnvironment& env, const GUCEF::CORE::CString& pluginPath )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = LoadVulkanPlugin( env, pluginPath );
    if ( GUCEF_NULL == renderSystem )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V1: the Vulkan render system did not register" );
        return HelperExitFail;
    }

    renderSystem->setConfigOption( "Interface", "null" );
    env.GetRoot()->setRenderSystem( renderSystem );
    env.GetRoot()->initialise( false );
    Ogre::NameValuePairList parameters;
    parameters[ "windowType" ] = "null";
    Ogre::Window* window = env.GetRoot()->createRenderWindow( "OgreNextTestVulkanV1", 64, 64, false, &parameters );
    if ( GUCEF_NULL == window )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V1: no window of the NULL interface" );
        return HelperExitFail;
    }

    Ogre::HighLevelGpuProgramManager& programManager = Ogre::HighLevelGpuProgramManager::getSingleton();
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;

    // a GLSL fragment program with the root layout block the render system needs
    Ogre::HighLevelGpuProgramPtr program = programManager.createProgram( "OgreNextTestV1Fragment", group, "glslvk", Ogre::GPT_FRAGMENT_PROGRAM );
    program->setSource( "#version 450\n"
                        "/*\n## ROOT LAYOUT BEGIN\n{\n}\n## ROOT LAYOUT END\n*/\n"
                        "layout( location = 0 ) out vec4 outColour;\n"
                        "void main()\n{\n    outColour = vec4( 1.0, 0.5, 0.25, 1.0 );\n}\n" );
    program->load();
    const bool compiled = program->isLoaded() && !program->hasCompileError();
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V1: fragment program loaded: " << ( program->isLoaded() ? "yes" : "no" ) << ", compile error: " << ( program->hasCompileError() ? "yes" : "no" ) );

    // negative control: a program with a syntax error does not compile
    bool brokenRejected = false;
    Ogre::HighLevelGpuProgramPtr broken = programManager.createProgram( "OgreNextTestV1Broken", group, "glslvk", Ogre::GPT_FRAGMENT_PROGRAM );
    broken->setSource( "#version 450\n"
                       "/*\n## ROOT LAYOUT BEGIN\n{\n}\n## ROOT LAYOUT END\n*/\n"
                       "layout( location = 0 ) out vec4 outColour;\n"
                       "void main()\n{\n    outColour = this is not glsl;\n}\n" );
    try
    {
        broken->load();
        brokenRejected = broken->hasCompileError();
    }
    catch ( const Ogre::Exception& )
    {
        brokenRejected = true;
    }
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V1: program with a syntax error rejected: " << ( brokenRejected ? "yes" : "no" ) );

    broken.reset();
    program.reset();
    env.GetRoot()->shutdown();
    return compiled && brokenRejected ? HelperExitPass : HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** V2: with no usable driver, loading the plug-in does not crash. Whatever the loader does is logged */
static int
RunHelperV2( CEnvironment& env, const GUCEF::CORE::CString& pluginPath )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = LoadVulkanPlugin( env, pluginPath );
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V2: the Vulkan render system registered: " << ( GUCEF_NULL != renderSystem ? "yes" : "no" ) );
    env.GetRoot()->shutdown();
    return HelperExitPass;
}

/*-------------------------------------------------------------------------*/

/** V3: with no loader, loading the plug-in is a logged failure and no render system registers */
static int
RunHelperV3( CEnvironment& env, const GUCEF::CORE::CString& pluginPath )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = LoadVulkanPlugin( env, pluginPath );
    if ( GUCEF_NULL != renderSystem )
    {
        // the machine has a Vulkan loader that this process could see
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V3: a Vulkan loader is present" );
        env.GetRoot()->shutdown();
        return HelperExitLoaderPresent;
    }
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V3: no Vulkan render system registered" );
    env.GetRoot()->shutdown();
    return HelperExitPass;
}

/*-------------------------------------------------------------------------*/

int
RunVulkanHelper( const GUCEF::CORE::CString& mode )
{GUCEF_TRACE;

    try
    {
        // what the helper logs goes to the file the case reads
        const GUCEF::CORE::CString logPath = GUCEF::CORE::GetEnv( HelperLogEnvironmentVariable );
        GUCEF::CORE::CFileAccess logFileAccess( logPath, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        if ( !logPath.IsNULLOrEmpty() )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::VFS::CVfsGlobal::Instance();

        int result = HelperExitFail;
        {
            CEnvironment env;
            env.SetThreadListener();
            env.CreateLogManager();
            env.CreateRoot();

            const GUCEF::CORE::CString pluginPath = GUCEF::CORE::GetEnv( VulkanPluginEnvironmentVariable );
            if ( "vulkan-v1" == mode )
                result = RunHelperV1( env, pluginPath );
            else
            if ( "vulkan-v2" == mode )
                result = RunHelperV2( env, pluginPath );
            else
            if ( "vulkan-v3" == mode )
                result = RunHelperV3( env, pluginPath );
            else
            {
                GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Unknown helper: " << mode );
            }

            // the Root is deleted by the environment, with the render system plug-in of the case still installed
            env.DestroyRoot();
            env.DestroyLogManager();
            env.ClearThreadListener();
        }

        GUCEF::CORE::CLogStreamScope::FlushLogs();
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return result;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": " << e.getFullDescription().c_str() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Helper " << mode << ": unknown exception" );
    }
    GUCEF::CORE::CLogStreamScope::FlushLogs();
    return HelperExitFail;
}

/*-------------------------------------------------------------------------*/

/** The driver manifest of the lavapipe software driver, empty when it is not installed */
static GUCEF::CORE::CString
FindLavapipeManifest( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    static const char* const directories[] = { "/usr/share/vulkan/icd.d", "/etc/vulkan/icd.d", "/usr/local/share/vulkan/icd.d" };
    for ( size_t i=0; i<sizeof( directories ) / sizeof( directories[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::CombinePath( directories[ i ], "lvp_icd.json" );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    #endif
    return GUCEF::CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The environment of a helper: which one it is, the plug-in it loads and the file it logs to */
static GUCEF::CORE::CProcess::TStringMap
MakeHelperEnvironment( const GUCEF::CORE::CString& mode, const GUCEF::CORE::CString& pluginPath, const GUCEF::CORE::CString& logPath )
{GUCEF_TRACE;

    GUCEF::CORE::CProcess::TStringMap environment;
    environment[ HelperEnvironmentVariable ] = mode;
    environment[ VulkanPluginEnvironmentVariable ] = pluginPath;
    environment[ HelperLogEnvironmentVariable ] = logPath;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
    return environment;
}

/*-------------------------------------------------------------------------*/

/** The text of a log file, empty when there is none */
static GUCEF::CORE::CString
ReadLog( const GUCEF::CORE::CString& path )
{GUCEF_TRACE;

    GUCEF::CORE::CString text;
    GUCEF::CORE::CFileAccess file( path, "rb" );
    if ( file.IsValid() )
    {
        const GUCEF::UInt64 size = file.GetSize();
        if ( size > 0 && size < 4 * 1024 * 1024 )
        {
            GUCEF::vector< char > buffer;
            buffer.resize( (size_t) size + 1, '\0' );
            if ( 1 == file.Read( &buffer[ 0 ], (GUCEF::UInt32) size, 1 ) )
                text = &buffer[ 0 ];
        }
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/**
 *  The arguments that start the helper in a private mount namespace in which the files of the Vulkan loader are empty.
 *  The shell script mounts /dev/null over each libvulkan the dynamic linker cache lists, then starts the program.
 */
static void
MakeNoLoaderCommand( const GUCEF::CORE::CString& exePath, GUCEF::CORE::CString& program, GUCEF::CORE::CProcess::TStringVector& args )
{GUCEF_TRACE;

    program = "unshare";
    args.push_back( "-r" );
    args.push_back( "-m" );
    args.push_back( "/bin/sh" );
    args.push_back( "-c" );
    args.push_back( "PATH=\"$PATH:/sbin:/usr/sbin\"; "
                    "for f in $(ldconfig -p 2>/dev/null | awk '/^[ \\t]*libvulkan\\.so(\\.1)? /{print $NF}'); do "
                    "mount --bind /dev/null \"$f\" || exit 97; done; exec \"$0\"" );
    args.push_back( exePath );
}

/*-------------------------------------------------------------------------*/

void
PerformVulkanTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Vulkan" );

    const GUCEF::CORE::CString exePath = GetTestAppPath();
    const GUCEF::CORE::CString pluginPath = FindBuiltPlugin( "OgreNextRenderSystem_Vulkan" );
    const GUCEF::CORE::CString lavapipe = FindLavapipeManifest();

    GUCEF_TESTFW_TESTCASE( "V1: the Vulkan render system loads as an optional plug-in, initialises with the NULL window on lavapipe and compiles a GLSL program through glslang" )
        GUCEF_TESTFW_SKIP_IF( lavapipe.IsNULLOrEmpty(), "the lavapipe software driver (lvp_icd.json) is not installed" );
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF_TESTFW_ASSERT_FALSE( pluginPath.IsNULLOrEmpty() );

            const GUCEF::CORE::CString workDir = GetTestWorkDir( "V1" );
            const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );
            GUCEF::CORE::CProcess::TStringMap environment = MakeHelperEnvironment( "vulkan-v1", pluginPath, logPath );
            environment[ "VK_DRIVER_FILES" ] = lavapipe;
            environment[ "VK_ICD_FILENAMES" ] = lavapipe;

            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString output;
            const bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 180000 );
            if ( !ran || HelperExitPass != exitCode )
            {
                GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V1: helper exit code " << exitCode << ", output: " << output << ", log: " << ReadLog( logPath ) );
            }
            GUCEF_TESTFW_ASSERT_TRUE( ran );
            GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        RemoveTestWorkDir( "V1" );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "V2: with a driver manifest that does not exist, loading the Vulkan plug-in as an optional plug-in does not crash" )
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF_TESTFW_ASSERT_FALSE( pluginPath.IsNULLOrEmpty() );

            const GUCEF::CORE::CString workDir = GetTestWorkDir( "V2" );
            const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );
            const GUCEF::CORE::CString missing = GUCEF::CORE::CombinePath( workDir, "no_such_driver_icd.json" );
            GUCEF::CORE::CProcess::TStringMap environment = MakeHelperEnvironment( "vulkan-v2", pluginPath, logPath );
            environment[ "VK_DRIVER_FILES" ] = missing;
            environment[ "VK_ICD_FILENAMES" ] = missing;

            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString output;
            const bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 180000 );
            const GUCEF::CORE::CString log = ReadLog( logPath );
            if ( !ran || HelperExitPass != exitCode )
            {
                GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V2: helper exit code " << exitCode << ", output: " << output << ", log: " << log );
            }
            GUCEF_TESTFW_ASSERT_TRUE( ran );
            GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );

            // the helper ran to its end: it logged what the render system made of the missing driver
            GUCEF_TESTFW_ASSERT_TRUE( log.HasSubstr( "V2: the Vulkan render system registered:" ) > -1 );
            GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V2: helper log: " << log );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        RemoveTestWorkDir( "V2" );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "V3: with no Vulkan loader, loading the Vulkan plug-in as an optional plug-in logs the failure and registers no render system" )
        bool simulated = false;
        try
        {
            GUCEF_TESTFW_ASSERT_FALSE( exePath.IsNULLOrEmpty() );
            GUCEF_TESTFW_ASSERT_FALSE( pluginPath.IsNULLOrEmpty() );

            const GUCEF::CORE::CString workDir = GetTestWorkDir( "V3" );
            const GUCEF::CORE::CString logPath = GUCEF::CORE::CombinePath( workDir, "helper.log" );
            const GUCEF::CORE::CProcess::TStringMap environment = MakeHelperEnvironment( "vulkan-v3", pluginPath, logPath );

            // The loader is loaded by the dynamic linker of the process, by name: an environment variable cannot hide it from
            // this process. First the helper runs as it is, which is the case on a machine without a loader.
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString output;
            bool ran = RunChildProcess( exePath, GUCEF::CORE::CProcess::TStringVector(), workDir, environment, exitCode, output, 180000 );
            GUCEF::CORE::CString log = ReadLog( logPath );

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            if ( ran && HelperExitLoaderPresent == exitCode )
            {
                // the machine has a loader: the helper runs again in a mount namespace without it
                GUCEF::CORE::CString program;
                GUCEF::CORE::CProcess::TStringVector args;
                MakeNoLoaderCommand( exePath, program, args );
                ran = RunChildProcess( program, args, workDir, environment, exitCode, output, 180000 );
                log = ReadLog( logPath );
            }
            #endif

            if ( ran && ( HelperExitPass == exitCode || exitCode >= 128 || HelperExitFail == exitCode ) )
            {
                // the helper ran and ended with a result of its own
                simulated = true;
                if ( HelperExitPass != exitCode )
                {
                    GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V3: helper exit code " << exitCode << ", output: " << output << ", log: " << log );
                }
                GUCEF_TESTFW_ASSERT_TRUE( HelperExitPass == exitCode );

                // the exception of the render system is logged by Root::loadPlugin
                GUCEF_TESTFW_ASSERT_TRUE( log.HasSubstr( "The Vulkan loader" ) > -1 );
                GUCEF_TESTFW_ASSERT_TRUE( log.HasSubstr( "V3: no Vulkan render system registered" ) > -1 );
            }
            else
            {
                GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "V3: the missing loader could not be simulated on this machine (exit code " << exitCode << ", " << output << "), the case is skipped" );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        RemoveTestWorkDir( "V3" );
        GUCEF_TESTFW_SKIP_IF( !simulated, "a machine with a Vulkan loader and no private mount namespace (unshare -r -m) cannot run the helper without the loader" );
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
