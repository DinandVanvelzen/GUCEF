/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules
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
#include "OgreResourceGroupManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlms.h"
#include "OgreGpuProgramManager.h"
#include "OgreDataStream.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H
#include "pluginglueOGRENEXT_COgreNextHlmsSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H
#include "pluginglueOGRENEXT_COgreNextLowLevelProgram.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H
#include "pluginglueOGRENEXT_COgreNextShaderCache.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextHlms.h"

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

typedef PLUGINGLUE::OGRENEXT::COgreNextShaderCache TShaderCache;
typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsSetup THlmsSetup;

const CORE::CString HlmsPluginGroup = "ogrenexthlmstests";

/*-------------------------------------------------------------------------*/

/** Loads the support library with the NULL render system and the VFS plugin, as the bootstrap configuration of an application does */
bool
LoadSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", HlmsPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( HlmsPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( HlmsPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/**
 *  A GPU program manager that makes no programs. The NULL render system has none; with one the microcode cache has its
 *  owner, as it has with the render systems that draw
 */
class CTestGpuProgramManager : public Ogre::GpuProgramManager
{
    protected:

    virtual Ogre::Resource* createImpl( const Ogre::String&, Ogre::ResourceHandle, const Ogre::String&, bool, Ogre::ManualResourceLoader*, Ogre::GpuProgramType, const Ogre::String& ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return GUCEF_NULL;
    }

    virtual Ogre::Resource* createImpl( const Ogre::String&, Ogre::ResourceHandle, const Ogre::String&, bool, Ogre::ManualResourceLoader*, const Ogre::NameValuePairList* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return GUCEF_NULL;
    }
};

/*-------------------------------------------------------------------------*/

/** A payload with a recognisable content */
CORE::CString
MakePayload( void )
{GUCEF_TRACE;

    return "payload of a shader cache that stands in for compiled programs";
}

/*-------------------------------------------------------------------------*/

bool
WriteCacheOf( const CORE::CString& path, const CORE::CString& identity, const CORE::CString& payload )
{GUCEF_TRACE;

    CORE::CDynamicBuffer file;
    if ( !TShaderCache::EncodeFile( identity, payload.C_String(), payload.ByteSize() - 1, file ) )
        return false;
    return CORE::CreatePathDirectories( path ) && file.WriteContentToFile( path, 0, true );
}

}

/*-------------------------------------------------------------------------*/

static void
TestCacheFileFormat( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shader cache: a file is accepted with the identity it was written for, and rejected for another OgreNext version, render system, device or driver, a bad magic, a bad format version, a short file, a wrong size and a wrong checksum" )
        try
        {
            const CORE::CString identity = "ogrenext=196608|renderSystem=NULL Rendering Subsystem|device=NULL|driver=0.0.0.0";
            const CORE::CString payload = MakePayload();
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( TShaderCache::EncodeFile( identity, payload.C_String(), payload.ByteSize() - 1, file ) );

            UInt32 offset = 0;
            UInt32 size = 0;
            CORE::CString reason;
            ASSERT_TRUE( TShaderCache::DecodeFile( file, identity, offset, size, reason ) );
            ASSERT_TRUE( size == payload.ByteSize() - 1 );
            ASSERT_TRUE( 0 == memcmp( file.AsConstTypePtr< char >( offset ), payload.C_String(), size ) );

            // another build, render system, device or driver
            ASSERT_FALSE( TShaderCache::DecodeFile( file, "ogrenext=196609|renderSystem=NULL Rendering Subsystem|device=NULL|driver=0.0.0.0", offset, size, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "was written for" ) >= 0 );
            ASSERT_FALSE( TShaderCache::DecodeFile( file, "ogrenext=196608|renderSystem=Vulkan Rendering Subsystem|device=NULL|driver=0.0.0.0", offset, size, reason ) );
            ASSERT_FALSE( TShaderCache::DecodeFile( file, "ogrenext=196608|renderSystem=NULL Rendering Subsystem|device=Other|driver=0.0.0.0", offset, size, reason ) );
            ASSERT_FALSE( TShaderCache::DecodeFile( file, "ogrenext=196608|renderSystem=NULL Rendering Subsystem|device=NULL|driver=1.0.0.0", offset, size, reason ) );

            // a bad magic
            CORE::CDynamicBuffer damaged( file, true );
            damaged.AsTypePtr< char >()[ 0 ] = 'X';
            ASSERT_FALSE( TShaderCache::DecodeFile( damaged, identity, offset, size, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not a shader cache" ) >= 0 );

            // a bad format version
            CORE::CDynamicBuffer otherVersion( file, true );
            otherVersion.AsTypePtr< char >()[ 8 ] = 9;
            ASSERT_FALSE( TShaderCache::DecodeFile( otherVersion, identity, offset, size, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "format version" ) >= 0 );

            // short files: cut inside the header and inside the payload
            for ( UInt32 cut = 0; cut < file.GetDataSize(); cut += 7 )
            {
                CORE::CDynamicBuffer cutFile( file.AsConstTypePtr< char >(), cut );
                ASSERT_FALSE( TShaderCache::DecodeFile( cutFile, identity, offset, size, reason ) );
            }

            // a longer file than the size says
            CORE::CDynamicBuffer longer( file, true );
            longer.Append( "x", 1 );
            ASSERT_FALSE( TShaderCache::DecodeFile( longer, identity, offset, size, reason ) );

            // a changed payload
            CORE::CDynamicBuffer changed( file, true );
            changed.AsTypePtr< char >()[ changed.GetDataSize() - 1 ] ^= 0x55;
            ASSERT_FALSE( TShaderCache::DecodeFile( changed, identity, offset, size, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "checksum" ) >= 0 );

            // an empty payload is a payload
            CORE::CDynamicBuffer empty;
            ASSERT_TRUE( TShaderCache::EncodeFile( identity, GUCEF_NULL, 0, empty ) );
            ASSERT_TRUE( TShaderCache::DecodeFile( empty, identity, offset, size, reason ) && 0 == size );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPathMapping( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HLMS setup: the paths of the HLMS map to the data files of the module that holds them, and the shading language follows the render system" )
        try
        {
            ASSERT_TRUE( "OgreNextMain/Hlms/Common/GLSL" == THlmsSetup::GetVfsPathOfHlmsPath( "Hlms/Common/GLSL" ) );
            ASSERT_TRUE( "OgreNextHlmsPbs/Hlms/Pbs/Any/Main" == THlmsSetup::GetVfsPathOfHlmsPath( "Hlms/Pbs/Any/Main" ) );
            ASSERT_TRUE( "OgreNextHlmsUnlit/Hlms/Unlit/HLSL" == THlmsSetup::GetVfsPathOfHlmsPath( "Hlms/Unlit/HLSL" ) );
            ASSERT_TRUE( THlmsSetup::GetVfsPathOfHlmsPath( "Hlms/Other/Any" ).IsNULLOrEmpty() );
            ASSERT_TRUE( THlmsSetup::GetVfsPathOfHlmsPath( "Hlms" ).IsNULLOrEmpty() );

            ASSERT_TRUE( "GLSL" == THlmsSetup::GetShadingLanguageFolder( "Vulkan Rendering Subsystem" ) );
            ASSERT_TRUE( "GLSL" == THlmsSetup::GetShadingLanguageFolder( "NULL Rendering Subsystem" ) );
            ASSERT_TRUE( "GLSLES" == THlmsSetup::GetShadingLanguageFolder( "OpenGL ES 2.x Rendering Subsystem" ) );
            ASSERT_TRUE( "HLSL" == THlmsSetup::GetShadingLanguageFolder( "Direct3D11 Rendering Subsystem" ) );
            ASSERT_TRUE( "Metal" == THlmsSetup::GetShadingLanguageFolder( "Metal Rendering Subsystem" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Counts the times that 'name' occurs in 'text' as "<prefix> <name>," or "<prefix> <name> )" with one of the prefixes of the kinds of textures */
static UInt32
CountMacroUses( const Ogre::String& text, const char* prefix, const Ogre::String& name )
{GUCEF_TRACE;

    static const char* const kinds[ 4 ] = { "2D", "3D", "CUBE", "" };
    UInt32 count = 0;
    for ( UInt32 k=0; k<4; ++k )
    {
        const Ogre::String use = Ogre::String( prefix ) + kinds[ k ] + "( " + name;
        Ogre::String::size_type place = text.find( use );
        while ( Ogre::String::npos != place )
        {
            const char next = place + use.size() < text.size() ? text[ place + use.size() ] : ' ';
            if ( ',' == next || ' ' == next )
                ++count;
            place = text.find( use, place + use.size() );
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

static void
TestLowLevelProgramSources( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Low level programs: every source has a text for GLSL, HLSL and Metal, and the entry point of the Metal text gets every texture and every parameter that the shared text names" )
        try
        {
            typedef PLUGINGLUE::OGRENEXT::COgreNextLowLevelProgram TLowLevelProgram;

            static const char* const sources[ 11 ] = { "GucefAtmosphere", "GucefBloom", "GucefCloudShadow", "GucefExposureMeter", "GucefFinish", "GucefGasRaymarch",
                                                      "GucefPostProcess", "GucefSky", "GucefSkyPrefilter", "GucefTonemap", "GucefVirtualTexture" };
            static const char* const languages[ 4 ] = { "glsl", "glslvk", "hlsl", "metal" };
            UInt32 sharedTexts = 0;
            for ( UInt32 i=0; i<11; ++i )
            {
                for ( UInt32 k=0; k<4; ++k )
                {
                    Ogre::String text;
                    CORE::CString problem;
                    ASSERT_TRUE( TLowLevelProgram::GetSource( sources[ i ], languages[ k ], Ogre::GPT_FRAGMENT_PROGRAM, text, problem ) );
                    ASSERT_TRUE( problem.IsNULLOrEmpty() );
                    ASSERT_TRUE( Ogre::String::npos == text.find( "#include \"" ) );
                    if ( 3 != k )
                        continue;

                    ASSERT_TRUE( Ogre::String::npos != text.find( "\nfragment float4 Gucef" ) || Ogre::String::npos != text.find( "\nfragment GUCEF_COLOUR Gucef" ) );
                    ASSERT_TRUE( Ogre::String::npos != text.find( "#include <metal_stdlib>" ) );

                    // a text that is shared by the languages: its textures are arguments of the entry point, passed on to the struct
                    static const Ogre::String structStart( "\nstruct GucefProgram" );
                    const Ogre::String::size_type begin = text.find( structStart );
                    if ( Ogre::String::npos == begin )
                        continue;
                    ++sharedTexts;
                    const Ogre::String shared = text.substr( begin );
                    static const Ogre::String macro( "GUCEF_TEXTURE" );
                    UInt32 textures = 0;
                    Ogre::String::size_type place = shared.find( macro );
                    while ( Ogre::String::npos != place )
                    {
                        const Ogre::String::size_type nameBegin = shared.find( "( ", place ) + 2;
                        const Ogre::String name = shared.substr( nameBegin, shared.find( ',', nameBegin ) - nameBegin );
                        ASSERT_TRUE( 1 == CountMacroUses( shared, "GUCEF_ARGUMENT", name ) );
                        ASSERT_TRUE( 1 == CountMacroUses( shared, "GUCEF_PASS", name ) );
                        ++textures;
                        place = shared.find( macro, nameBegin );
                    }
                    ASSERT_TRUE( 0 != textures );

                    // the parameters are members of the struct of uniforms and keep their names
                    if ( Ogre::String::npos == shared.find( "GUCEF_UNIFORMS_BEGIN" ) )
                        continue;
                    const Ogre::String::size_type uniform = shared.find( "\nuniform vec4 " );
                    ASSERT_TRUE( Ogre::String::npos != uniform );
                    const Ogre::String::size_type uniformName = uniform + 14;
                    const Ogre::String name = shared.substr( uniformName, shared.find_first_of( " [;", uniformName ) - uniformName );
                    ASSERT_TRUE( Ogre::String::npos != shared.find( "\n#define " + name + " gucefUniforms->" + name + "\n" ) ||
                                 Ogre::String::npos != shared.find( "\n#define " + name + " gucefUniforms->" + name + "\r" ) );
                }
            }
            ASSERT_TRUE( 7 == sharedTexts );

            // a source that is not there says so
            Ogre::String text;
            CORE::CString problem;
            ASSERT_FALSE( TLowLevelProgram::GetSource( "GucefNotThere", "metal", Ogre::GPT_FRAGMENT_PROGRAM, text, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HLMS setup: HLMS Unlit and PBS are registered on the NULL render system from the data files through the VFS, the internal resource group is initialised, and the switch turns the registration off" )
        try
        {
            ASSERT_TRUE( LoadSystems() );
            PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();

            // before the Root draws with a render system there is nothing to register on
            {
                TESTFW::CLogTextCapture capture;
                ASSERT_FALSE( rootSetup.RegisterHlms() );
                ASSERT_TRUE( capture.Contains( "initialised with a render system" ) );
            }
            ASSERT_TRUE( rootSetup.InitialiseRoot( "Null" ) );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL == root )
                throw std::exception();

            // the render system makes its device managers with the first window
            {
                TESTFW::CLogTextCapture capture;
                ASSERT_FALSE( rootSetup.RegisterHlms() );
                ASSERT_TRUE( capture.Contains( "make the first window" ) );
            }
            ASSERT_TRUE( GUCEF_NULL != root->createRenderWindow( "HlmsTestWindow", 64, 64, false ) );
            ASSERT_TRUE( GUCEF_NULL == root->getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );

            // switched off: nothing is registered and that is not an error
            ASSERT_TRUE( rootSetup.GetRegisterHlms() );
            rootSetup.SetRegisterHlms( false );
            ASSERT_TRUE( rootSetup.RegisterHlms() );
            ASSERT_FALSE( rootSetup.AreHlmsRegistered() );
            ASSERT_TRUE( GUCEF_NULL == root->getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
            rootSetup.SetRegisterHlms( true );

            ASSERT_TRUE( rootSetup.RegisterHlms() );
            ASSERT_TRUE( rootSetup.AreHlmsRegistered() );
            Ogre::Hlms* unlit = root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
            Ogre::Hlms* pbs = root->getHlmsManager()->getHlms( Ogre::HLMS_PBS );
            ASSERT_TRUE( GUCEF_NULL != unlit && GUCEF_NULL != pbs );

            // the programs and materials of the internal group came from the data files, through the VFS
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            ASSERT_TRUE( groups.resourceExists( Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, "Quad.program" ) );
            ASSERT_TRUE( groups.resourceExists( Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, "Mipmaps.material.json" ) );
            ASSERT_TRUE( groups.resourceExists( Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, "ClearUav.material.json" ) );
            ASSERT_TRUE( groups.resourceExists( Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, "CrossPlatformSettings_piece_all.glsl" ) );

            // again: no second registration
            ASSERT_TRUE( rootSetup.RegisterHlms() );
            ASSERT_TRUE( unlit == root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) && pbs == root->getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );

            UnloadSystems();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShaderCaches( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shader cache: the caches of the registered HLMS are written when the Root is destroyed and read at the next registration, the microcode cache goes through the GPU program manager, and a cache written for another render system or damaged is deleted and not used" )
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "shadercache" );
            const CORE::CString cacheDir = CORE::CombinePath( dir, "cache" );
            const CORE::CString pbsFile = CORE::CombinePath( cacheDir, "hlms-pbs-null.cache" );
            const CORE::CString unlitFile = CORE::CombinePath( cacheDir, "hlms-unlit-null.cache" );
            const CORE::CString microcodeFile = CORE::CombinePath( cacheDir, "microcode-null.cache" );

            // first run: nothing to read, the HLMS files are written when the Root is destroyed
            ASSERT_TRUE( LoadSystems() );
            {
                PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
                rootSetup.SetShaderCachePath( cacheDir );
                ASSERT_TRUE( rootSetup.InitialiseRoot( "Null" ) );
                ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "HlmsTestWindow", 64, 64, false ) );
                ASSERT_TRUE( rootSetup.RegisterHlms() );
                ASSERT_FALSE( CORE::FileExists( pbsFile ) );
            }
            UnloadSystems();
            ASSERT_TRUE( CORE::FileExists( pbsFile ) && CORE::FileExists( unlitFile ) );
            ASSERT_FALSE( CORE::FileExists( microcodeFile ) );
            const UInt64 pbsSize = CORE::FileSize( pbsFile );
            ASSERT_TRUE( pbsSize > 0 );

            // second run: a cache that was written for another render system is deleted, the one that is right is kept
            ASSERT_TRUE( WriteCacheOf( unlitFile, "ogrenext=196608|renderSystem=Vulkan Rendering Subsystem|device=x|driver=1", MakePayload() ) );
            ASSERT_TRUE( LoadSystems() );
            {
                PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
                rootSetup.SetShaderCachePath( cacheDir );
                ASSERT_TRUE( rootSetup.InitialiseRoot( "Null" ) );
                Ogre::Root* root = Ogre::Root::getSingletonPtr();
                ASSERT_TRUE( GUCEF_NULL != root->createRenderWindow( "HlmsTestWindow", 64, 64, false ) );

                {
                    TESTFW::CLogTextCapture capture;
                    ASSERT_TRUE( rootSetup.RegisterHlms() );
                    ASSERT_TRUE( capture.Contains( "hlms-unlit-null.cache: the cache was written for" ) );
                }
                ASSERT_FALSE( CORE::FileExists( unlitFile ) );
                ASSERT_TRUE( CORE::FileExists( pbsFile ) );

                // the microcode cache: written when the GPU program manager reports changes, read back into a new manager
                TShaderCache cache( cacheDir );
                {
                    CTestGpuProgramManager programs;
                    ASSERT_FALSE( programs.isCacheDirty() );
                    Ogre::GpuProgramManager::Microcode microcode = programs.createMicrocode( 16 );
                    memcpy( microcode->getPtr(), "0123456789abcdef", 16 );
                    programs.addMicrocodeToCache( "source of a program", microcode );
                    ASSERT_TRUE( programs.isCacheDirty() );
                    ASSERT_TRUE( 3 == cache.SaveAll( *root ) );
                    ASSERT_TRUE( CORE::FileExists( microcodeFile ) && CORE::FileExists( unlitFile ) );
                }
                {
                    CTestGpuProgramManager programs;
                    ASSERT_FALSE( programs.isMicrocodeAvailableInCache( "source of a program" ) );
                    ASSERT_TRUE( 3 == cache.LoadAll( *root ) );
                    ASSERT_TRUE( programs.isMicrocodeAvailableInCache( "source of a program" ) );
                    ASSERT_TRUE( 16 == programs.getMicrocodeFromCache( "source of a program" )->size() );
                    ASSERT_FALSE( programs.isCacheDirty() );

                    // a damaged file is rejected and removed, the others are used
                    CORE::CDynamicBuffer damaged;
                    ASSERT_TRUE( damaged.LoadContentFromFile( microcodeFile ) );
                    damaged.AsTypePtr< char >()[ damaged.GetDataSize() - 1 ] ^= 0x7F;
                    ASSERT_TRUE( damaged.WriteContentToFile( microcodeFile, 0, true ) );
                    TESTFW::CLogTextCapture capture;
                    ASSERT_TRUE( 2 == cache.LoadAll( *root ) );
                    ASSERT_TRUE( capture.Contains( "the checksum of the payload does not match" ) );
                    ASSERT_FALSE( CORE::FileExists( microcodeFile ) );
                }
            }
            UnloadSystems();
            ASSERT_TRUE( CORE::FileExists( pbsFile ) && CORE::FileExists( unlitFile ) );
            ASSERT_TRUE( CORE::FileSize( pbsFile ) == pbsSize );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformHlmsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Hlms" );

    TestCacheFileFormat();
    TestPathMapping();
    TestLowLevelProgramSources();
    TestRegistration();
    TestShaderCaches();
}

/*-------------------------------------------------------------------------*/
