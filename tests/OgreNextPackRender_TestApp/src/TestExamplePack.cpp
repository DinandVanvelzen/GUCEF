/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#include "AssetConverterLib_CPackBuildCache.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#include "AssetConverterLib_CPackBuildFolderSourceResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#include "AssetConverterLib_CPackBuildPlanRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#include "AssetConverterLib_CPackBuildPlanner.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANNER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#include "AssetConverterLib_CPackBuildRun.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#include "AssetConverterLib_CPackBuildRunRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#include "TestExamplePack.h"
#include "TestPackEngine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const BuildPluginGroup = "OgreNextPackRender_Build";
static const char* const ExampleMountName = "packrenderexample";
static const char* const DataMountName = "packrenderdata";
static const char* const WorkMountName = "packrenderwork";
static const char* const ExampleVariant = "desktop/modern";

/*-------------------------------------------------------------------------*/

static bool
MountFolder( const char* name, const CORE::CString& folder, bool writeable )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( name, folder, VFS::CVFS::FileSystemArchiveTypeName, name, writeable, false, folder );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( CORE::DirExists( path ) )
            return path;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static void
LogProblems( const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ExamplePack: " << PackProblemSeverityToString( problems[ p ].GetSeverity() ) << " " << problems[ p ].GetCode() << " " << problems[ p ].GetItemId() << ": " << problems[ p ].GetText() );
}

/*-------------------------------------------------------------------------*/

static bool
AddItem( CPackProject& project, CPackBuildFolderSourceResolver& resolver, const CORE::CString& id, const char* type, const char* mountName, const char* sourcePath, const char* packPath )
{GUCEF_TRACE;

    CPackProjectItem item;
    item.SetId( id );
    item.SetType( type );
    CORE::CString reason;
    if ( !resolver.Trace( mountName, sourcePath, false, item.GetLink(), reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ExamplePack: " << sourcePath << ": " << reason );
        return false;
    }
    CPackProjectPlacement placement;
    placement.SetPackId( "base" );
    placement.SetPath( packPath );
    placement.SetFormat( CPackProjectPlacement::FormatAuto );
    item.GetPlacements().push_back( placement );
    project.GetItems().push_back( item );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The media of an engine module, which the application has in the folder "data" beside its own */
static bool
AddModuleData( CPackProject& project, CPackBuildFolderSourceResolver& resolver, const char* moduleName )
{GUCEF_TRACE;

    return AddItem( project, resolver, CORE::CString( "media." ) + CORE::CString( moduleName ).Lowercase(), "folder", "data", moduleName, moduleName );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CExamplePack::CExamplePack( void )
    : m_folder( CORE::CombinePath( CORE::TempDir(), "OgreNextPackRender_TestApp_" + CORE::ToString( CORE::GetOwnProcessId() ) ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CExamplePack::~CExamplePack()
{GUCEF_TRACE;

    CORE::DeleteDir( m_folder, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CExamplePack::Build( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString packFile;
    const char* const plugins[] = { "codecspluginZLIB", "imgpluginFreeImage", "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "assetpluginGLTF", "assetcookerOGRENEXT" };
    bool isReady = CORE::CreateDirs( m_folder );
    for ( size_t p=0; p<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++p )
        isReady = CPackEngine::LoadPlugin( plugins[ p ], BuildPluginGroup, false ) && isReady;
    const CORE::CString example = FindExampleFolder();
    isReady = isReady && !example.IsNULLOrEmpty() && MountFolder( ExampleMountName, example, false ) && MountFolder( WorkMountName, m_folder, true ) &&
              MountFolder( DataMountName, CORE::RelativePath( "$MODULEDIR$/../data" ), false );
    if ( isReady )
    {
        CPackProject project;
        CPlatformProfileRegistry profiles;
        CPackBuildFolderSourceResolver resolver;
        CPackBuildCache cache;
        CORE::CString revision;
        TPackProjectProblemVector problems;
        CPackProjectMount mount;
        mount.SetKind( PACKMOUNTKIND_FOLDER );
        mount.SetName( "articles" );
        resolver.AddRoot( mount, CORE::CString( ExampleMountName ) + "/articles" );
        mount.SetName( "data" );
        resolver.AddRoot( mount, DataMountName );
        isReady = CPackProjectStorage::Load( CORE::CString( ExampleMountName ) + "/example.packproject.json", project, revision, problems ) &&
                  0 < profiles.LoadFolder( CORE::CString( ExampleMountName ) + "/profiles", problems ) && cache.Open( CORE::CString( WorkMountName ) + "/cache", 0 );
        project.GetMounts().push_back( mount );
        // the example asks for the mesh of the cube alone; the renderer needs its scene
        isReady = isReady && AddItem( project, resolver, "cube.scene", "model", "articles", "models/cube.gltf", "scenes/cube.scene.json" );
        const char* const modules[] = { "OgreNextMain", "OgreNextHlmsPbs", "OgreNextHlmsUnlit", "pluginglueOGRENEXT" };
        for ( size_t m=0; m<sizeof( modules ) / sizeof( modules[ 0 ] ); ++m )
            isReady = isReady && AddModuleData( project, resolver, modules[ m ] );

        CPackBuildPlan plan;
        CPackBuildPlanRequest planRequest;
        planRequest.SetProject( &project );
        planRequest.SetProfiles( &profiles );
        planRequest.SetResolver( &resolver );
        planRequest.SetCache( &cache );
        planRequest.GetVariants().push_back( ExampleVariant );
        CPackBuildPlanner planner;
        isReady = isReady && planner.Plan( planRequest, plan );
        LogProblems( plan.GetProblems() );

        TPackBuildRecordVector records;
        CPackBuildRunRequest request;
        request.SetProject( &project );
        request.SetPlan( &plan );
        request.SetProfiles( &profiles );
        request.SetResolver( &resolver );
        request.SetCache( &cache );
        request.GetOptions().SetOutputVfsFolder( CORE::CString( WorkMountName ) + "/out" );
        CPackBuildRun build;
        isReady = isReady && build.Run( request, records, problems );
        LogProblems( problems );
        for ( size_t o=0; isReady && o<plan.GetOutputs().size(); ++o )
            if ( plan.GetOutputs()[ o ].GetVariant() == ExampleVariant )
                packFile = CORE::CombinePath( m_folder, "out/" + plan.GetOutputs()[ o ].GetFileName() );
    }
    vfs.UnmountArchiveByName( ExampleMountName );
    vfs.UnmountArchiveByName( DataMountName );
    vfs.UnmountArchiveByName( WorkMountName );
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( BuildPluginGroup );
    pluginControl.ClearMetaDataFromGroup( BuildPluginGroup );
    // what was converted and cooked goes too: the pack is all that the engine can find
    CORE::DeleteDir( CORE::CombinePath( m_folder, "cache" ), true );
    return packFile;
}

/*-------------------------------------------------------------------------*/
