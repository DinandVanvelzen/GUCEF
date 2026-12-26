/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <stdio.h>

#include "OgreRoot.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#include "TestOgreNextCookerPlugin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const PluginGroupName = "assetcookerOGRENEXT_TestApp";
const char* const WorkArchiveName = "assetcookerOGRENEXT_TestApp_Work";

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const CORE::CString& moduleName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = "$MODULEDIR$/" + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", PluginGroupName, true ) || pluginControl.AddPluginFromDir( path, PluginGroupName, true );
}

/*-------------------------------------------------------------------------*/

CAssetPluginRegistry&
GetRegistry( void )
{GUCEF_TRACE;

    return CAssetConverterGlobal::Instance()->GetPluginRegistry();
}

/*-------------------------------------------------------------------------*/

/** The number of errors that the report has for an asset */
UInt32
CountErrors( const CConversionReport& report, const CORE::CString& assetPath )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReportEntry* entry = report.FindEntry( assetPath );
    if ( GUCEF_NULL != entry )
        for ( size_t i=0; i<entry->items.size(); ++i )
            if ( REPORTITEM_ERROR == entry->items[ i ].kind )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** The names of the symbols that the module of the plugin defines or uses, demangled; empty when they cannot be listed */
CORE::CString
ReadPluginSymbols( void )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString moduleName = "libassetcookerOGRENEXT_d.so";
    #else
    const CORE::CString moduleName = "libassetcookerOGRENEXT.so";
    #endif
    const CORE::CString moduleDir = CORE::RelativePath( "$MODULEDIR$" );
    CORE::CString modulePath = CORE::CombinePath( moduleDir, moduleName );
    if ( !CORE::FileExists( modulePath ) )
        modulePath = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( moduleDir, ".." ), "lib" ), moduleName );

    const CORE::CString command = "nm -D -C \"" + modulePath + "\" 2>/dev/null";
    FILE* pipe = popen( command.C_String(), "r" );
    if ( GUCEF_NULL == pipe )
        return CORE::CString::Empty;
    CORE::CDynamicBuffer text( true );
    char buffer[ 4096 ];
    size_t got = 0;
    while ( ( got = fread( buffer, 1, sizeof( buffer ), pipe ) ) > 0 )
        text.Append( buffer, (UInt32) got );
    text.Append( "", 1 );
    if ( 0 != pclose( pipe ) )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( text.GetConstBufferPtr() ) );
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCookerPluginTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Plugin" );

    GUCEF_TESTFW_TESTCASE( "Plugin: it registers its cooker under its name and the name of its cooked area, and takes both back" )
    try
    {
        TAssetCookerPtr cooker;
        ASSERT_FALSE( GetRegistry().TryGetCooker( "ogrenext", cooker ) );
        ASSERT_TRUE( LoadTestPlugin( "assetcookerOGRENEXT" ) );
        ASSERT_TRUE( GetRegistry().TryGetCooker( "ogrenext", cooker ) && !cooker.IsNULL() );
        TAssetCookerPtr byAlias;
        ASSERT_TRUE( GetRegistry().TryGetCooker( "gucef-ogrenext", byAlias ) && byAlias.GetPointerAlways() == cooker.GetPointerAlways() );
        if ( !cooker.IsNULL() )
            ASSERT_TRUE( "ogrenext" == cooker->GetTargetName() && 22 == cooker->GetVersion() && 0 == cooker->GetMaxBonesPerSubMesh() &&
                         cooker->SupportsRule( "layerArrays" ) && !cooker->SupportsRule( "lod" ) );
        cooker.Unlink();
        byAlias.Unlink();
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroupName );
        ASSERT_FALSE( GetRegistry().TryGetCooker( "ogrenext", cooker ) );
        ASSERT_FALSE( GetRegistry().TryGetCooker( "gucef-ogrenext", cooker ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Plugin: a cook reports an error for every asset without a model and leaves no Root behind" )
    try
    {
        const CORE::CString workRoot = CORE::CombinePath( CORE::TempDir(), "assetcookerOGRENEXT_TestApp_" + CORE::ToString( CORE::GetOwnProcessId() ) );
        CORE::CreateDirs( CORE::CombinePath( workRoot, "inter" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( WorkArchiveName, workRoot, VFS::CVFS::FileSystemArchiveTypeName, "work", true, false, workRoot ) );
        ASSERT_TRUE( LoadTestPlugin( "dstorepluginJSONPARSER" ) && LoadTestPlugin( "assetpluginGLTF" ) );
        ASSERT_TRUE( LoadTestPlugin( "assetcookerOGRENEXT" ) );
        TAssetCookerPtr cooker;
        ASSERT_TRUE( GetRegistry().TryGetCooker( "ogrenext", cooker ) );
        if ( !cooker.IsNULL() )
        {
            CCookSettings settings;
            settings.packId = "pack";
            CCookSettings::SAsset asset;
            asset.assetPath = "first.gltf";
            settings.assets.push_back( asset );
            asset.assetPath = "second.gltf";
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( cooker->Cook( "work/inter", "work/out", settings, report ) );
            ASSERT_TRUE( 1 == CountErrors( report, "first.gltf" ) && 1 == CountErrors( report, "second.gltf" ) );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        }
        cooker.Unlink();
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroupName );
        CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( PluginGroupName );
        vfs.UnmountArchiveByName( WorkArchiveName );
        CORE::DeleteDir( workRoot, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Plugin: the cookers of both lines are loaded in one process and both environments are prepared at the same time" )
    try
    {
        const CORE::CString workRoot = CORE::CombinePath( CORE::TempDir(), "assetcookerOGRENEXT_TestApp_" + CORE::ToString( CORE::GetOwnProcessId() ) );
        CORE::CreateDirs( CORE::CombinePath( workRoot, "inter" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( WorkArchiveName, workRoot, VFS::CVFS::FileSystemArchiveTypeName, "work", true, false, workRoot ) );
        ASSERT_TRUE( LoadTestPlugin( "dstorepluginJSONPARSER" ) && LoadTestPlugin( "assetpluginGLTF" ) );
        ASSERT_TRUE( LoadTestPlugin( "assetcookerOGRE" ) && LoadTestPlugin( "assetcookerOGRENEXT" ) );
        TAssetCookerPtr ogreCooker;
        TAssetCookerPtr ogreNextCooker;
        ASSERT_TRUE( GetRegistry().TryGetCooker( "gucef-ogre3d", ogreCooker ) && GetRegistry().TryGetCooker( "gucef-ogrenext", ogreNextCooker ) );
        if ( !ogreCooker.IsNULL() && !ogreNextCooker.IsNULL() )
        {
            // a cook without assets prepares the environment of the cooker of Ogre 1.x, which keeps it until its plugin unloads
            CCookSettings settings;
            settings.packId = "pack";
            CConversionReport report;
            ASSERT_TRUE( ogreCooker->Cook( "work/inter", "work/out", settings, report ) );
            COgreNextCookEnvironment environment;
            CORE::CString problem;
            ASSERT_TRUE( environment.Prepare( problem ) && environment.IsRootOwned() );
            ASSERT_TRUE( ogreCooker->Cook( "work/inter", "work/out", settings, report ) );
            ASSERT_TRUE( ogreNextCooker->Cook( "work/inter", "work/out", settings, report ) );
            ASSERT_TRUE( environment.IsPrepared() && GUCEF_NULL != Ogre::Root::getSingletonPtr() );
            environment.Release();
            ASSERT_TRUE( ogreCooker->Cook( "work/inter", "work/out", settings, report ) );
        }
        ogreCooker.Unlink();
        ogreNextCooker.Unlink();
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroupName );
        CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( PluginGroupName );
        vfs.UnmountArchiveByName( WorkArchiveName );
        CORE::DeleteDir( workRoot, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Plugin: the names of the engine and of the cooker in its symbols are those of the OgreNext line" )
    try
    {
        const CORE::CString symbols = ReadPluginSymbols();
        if ( symbols.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "the symbols of the plugin cannot be listed (is nm installed?)" );
        ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ASSETCOOKER::OGRENEXT::COgreNextCooker::" ) >= 0 );
        ASSERT_TRUE( symbols.HasSubstr( "OgreNext::Root::" ) >= 0 );
        ASSERT_TRUE( symbols.HasSubstr( "Ogre::" ) < 0 );
        ASSERT_TRUE( symbols.HasSubstr( "GUCEF::ASSETCOOKER::OGRE::" ) < 0 );
        // the code that both cookers link is not visible; its types are among the parameters of the classes of the cooker
        ASSERT_TRUE( symbols.HasSubstr( " T GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 && symbols.HasSubstr( " W GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 );
        ASSERT_TRUE( symbols.HasSubstr( " B GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 && symbols.HasSubstr( " D GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 );
        ASSERT_TRUE( symbols.HasSubstr( " R GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 && symbols.HasSubstr( " for GUCEF::ASSETCOOKER::OGRECOMMON::" ) < 0 );
        ASSERT_TRUE( symbols.HasSubstr( "GUCEF::PLUGINGLUE::OGRE::" ) < 0 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */
}

/*-------------------------------------------------------------------------*/
