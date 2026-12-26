/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#include <stdio.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#include "gucefANIMATION_CAnimationCodecRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#include "gucefANIMATION_CIAnimationCodec.h"
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H
#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_H
#include "animpluginOGRENEXT.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#include "TestOgreNextAnimSupport.h"
#include "TestOgreNextAnimPluginLoad.h"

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

const char* const PluginGroupName = "animpluginOGRENEXT_TestApp";

/** The type name of the skeleton codec of the plugin of Ogre 1.x, which the test registers itself as a stand-in */
const char* const OgreV1CodecTypeName = "ogre-skeleton";

/** A codec of the type name of the plugin of Ogre 1.x; reads nothing */
class CStandInSkeletonCodec : public ANIMATION::CIAnimationCodec
{
    public:

    CStandInSkeletonCodec( void ) : ANIMATION::CIAnimationCodec() {GUCEF_TRACE;}

    virtual ~CStandInSkeletonCodec() GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE;}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return OgreV1CodecTypeName;}

    virtual bool CanHandle( ANIMATION::TAnimationDefinitionKind kind ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return ANIMATION::ANIMATIONDEFINITIONKIND_SKELETON == kind;}

    virtual bool CanRead( const void* header, UInt32 headerSize ) const GUCEF_VIRTUAL_OVERRIDE {GUCEF_TRACE; return false;}
};

typedef CORE::CTFactory< ANIMATION::CIAnimationCodec, CStandInSkeletonCodec, MT::CMutex >  TStandInCodecFactory;

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** The text that the tool nm prints for the symbols that a module defines, demangled; empty when the tool cannot be run */
CORE::CString
ReadDefinedSymbols( const CORE::CString& modulePath )
{GUCEF_TRACE;

    const CORE::CString command = "nm -D -C --defined-only \"" + modulePath + "\" 2>/dev/null";
    FILE* pipe = popen( command.C_String(), "r" );
    if ( GUCEF_NULL == pipe )
        return CORE::CString::Empty;

    CORE::CDynamicBuffer text( true );
    char buffer[ 4096 ];
    size_t got = 0;
    while ( ( got = fread( buffer, 1, sizeof( buffer ), pipe ) ) > 0 )
        text.Append( buffer, (UInt32) got );
    text.Append( "", 1 );
    const int status = pclose( pipe );
    if ( 0 != status )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( text.GetConstBufferPtr() ) );
}

/*-------------------------------------------------------------------------*/

/** The path of the module of the plugin, empty when it is not found */
CORE::CString
FindPluginModule( void )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString moduleName = "libanimpluginOGRENEXT_d.so";
    #else
    const CORE::CString moduleName = "libanimpluginOGRENEXT.so";
    #endif
    const CORE::CString modulePath = CORE::RelativePath( "$MODULEDIR$" );
    CORE::CString candidate = CORE::CombinePath( modulePath, moduleName );
    if ( CORE::FileExists( candidate ) )
        return candidate;
    candidate = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( modulePath, ".." ), "lib" ), moduleName );
    if ( CORE::FileExists( candidate ) )
        return candidate;
    return CORE::CString::Empty;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextAnimPluginTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "animpluginOGRENEXT.Plugin" );

    GUCEF_TESTFW_TESTCASE( "PluginLoad: the codec ogrenext-skeleton is registered when the plugin loads, beside a codec of the type name of Ogre 1.x, and only it is removed when the plugin unloads" )
        try
        {
            ANIMATION::CAnimationGlobal* animation = ANIMATION::CAnimationGlobal::Instance();
            ASSERT_TRUE( GUCEF_NULL != animation );
            ANIMATION::CAnimationCodecRegistry& registry = animation->GetCodecRegistry();

            TStandInCodecFactory standInFactory;
            CORE::CString::StringSet standInExtensions;
            standInExtensions.insert( "skeleton" );
            ASSERT_TRUE( registry.RegisterCodec( OgreV1CodecTypeName, standInFactory, standInExtensions ) );
            ASSERT_FALSE( registry.IsRegistered( "ogrenext-skeleton" ) );

            CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
            const bool isLoaded = pluginControl.AddPluginFromDir( "$MODULEDIR$/animpluginOGRENEXT", PluginGroupName, true ) ||
                                  pluginControl.AddPluginFromDir( "$MODULEDIR$/animpluginOGRENEXT_d", PluginGroupName, true );
            ASSERT_TRUE( isLoaded );

            // both are there, each under its own type name and with its own codec
            ASSERT_TRUE( registry.IsRegistered( "ogrenext-skeleton" ) );
            ASSERT_TRUE( registry.IsRegistered( OgreV1CodecTypeName ) );
            ANIMATION::CAnimationCodecRegistry::TCodecPtr nextCodec = registry.CreateCodec( "ogrenext-skeleton" );
            ASSERT_FALSE( nextCodec.IsNULL() );
            ASSERT_TRUE( CORE::CString( "ogrenext-skeleton" ) == nextCodec->GetType() );
            ANIMATION::CAnimationCodecRegistry::TCodecPtr standInCodec = registry.CreateCodec( OgreV1CodecTypeName );
            ASSERT_FALSE( standInCodec.IsNULL() );
            ASSERT_TRUE( CORE::CString( OgreV1CodecTypeName ) == standInCodec->GetType() );

            // a lookup by the extension finds the first in the order of the type names, which is the codec of Ogre 1.x
            CORE::CString typeName;
            ASSERT_TRUE( registry.TryGetTypeByPath( "rig.skeleton", ANIMATION::ANIMATIONDEFINITIONKIND_SKELETON, typeName ) );
            ASSERT_TRUE( CORE::CString( OgreV1CodecTypeName ) == typeName );
            nextCodec = ANIMATION::CAnimationCodecRegistry::TCodecPtr();
            standInCodec = ANIMATION::CAnimationCodecRegistry::TCodecPtr();

            ASSERT_TRUE( pluginControl.UnloadPluginGroup( PluginGroupName ) );
            ASSERT_FALSE( registry.IsRegistered( "ogrenext-skeleton" ) );
            ASSERT_TRUE( registry.IsRegistered( OgreV1CodecTypeName ) );
            registry.UnregisterCodec( OgreV1CodecTypeName );
            ASSERT_FALSE( registry.IsRegistered( OgreV1CodecTypeName ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LinkedEntryPoints: a program that links the plugin and the plugin glue reaches the entry points of each of them" )
        try
        {
            const CORE::CString pluginModules( ANIMPLUGINOGRENEXT::animpluginOGRENEXT_GUCEFPlugin_GetLinkBackModuleDependencies() );
            const CORE::CString glueModules( PLUGINGLUE::OGRENEXT::pluginglueOGRENEXT_GUCEFPlugin_GetLinkBackModuleDependencies() );
            ASSERT_TRUE( CORE::CString( "gucefCORE,gucefANIMATION,pluginglueOGRENEXT" ) == pluginModules );
            ASSERT_TRUE( CORE::CString( "gucefCORE,gucefVFS" ) == glueModules );

            // loading through the entry point of the plugin registers the codec, unloading removes it
            ANIMATION::CAnimationCodecRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetCodecRegistry();
            ASSERT_FALSE( registry.IsRegistered( "ogrenext-skeleton" ) );
            ASSERT_TRUE( 1 == ANIMPLUGINOGRENEXT::animpluginOGRENEXT_GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            ASSERT_TRUE( registry.IsRegistered( "ogrenext-skeleton" ) );
            ANIMPLUGINOGRENEXT::animpluginOGRENEXT_GUCEFPlugin_Unload();
            ASSERT_FALSE( registry.IsRegistered( "ogrenext-skeleton" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Symbols: the symbols that the plugin defines are in the namespaces of the Ogre-Next line and none is in a namespace of Ogre 1.x or of its plugin glue" )
        try
        {
            const CORE::CString modulePath = FindPluginModule();
            ASSERT_FALSE( modulePath.IsNULLOrEmpty() );
            const CORE::CString symbols = ReadDefinedSymbols( modulePath );
            if ( symbols.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Symbols: the symbols of " << modulePath << " cannot be listed here (is nm installed?), the check is skipped" );
            }
            else
            {
                // the check is not vacuous: the classes of the line are there
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreSkeletonCodec::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreSkeletonImporter::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreClipImporter::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::CPluginGlobal::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreNextPoseApplier::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreNextAnimatedItem::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreNextSocketAttacher::" ) >= 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRENEXT::COgreNextDebugSkeletonData::" ) >= 0 );

                // none of the names of the other line
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ANIMPLUGINOGRE::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRE::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRECOMMON::" ) < 0 );
                ASSERT_TRUE( symbols.HasSubstr( "Ogre::" ) < 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */
}

/*-------------------------------------------------------------------------*/
