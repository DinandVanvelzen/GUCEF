/*
 *  assetpluginASSIMP_TestApp: support of the tests: plugins, work folder, pack context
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
#include <string.h>

#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestAssimpSupport.h"

using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const TestPluginGroup = "assetpluginASSIMP_TestApp";
static const char* const WorkMountPoint = "work";
static const char* const WorkArchiveName = "assetpluginASSIMP_TestApp/work";
static CORE::CString g_workRoot;

/*-------------------------------------------------------------------------*/

static bool
LoadTestPlugin( const char* moduleName )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", TestPluginGroup, true ) || pluginControl.AddPluginFromDir( path, TestPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

bool
SetUpAssimpTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    CAssetConverterGlobal::Instance();

    // the importer plugin registers itself in the converter
    if ( !LoadTestPlugin( "assetpluginASSIMP" ) )
        return false;

    g_workRoot = CORE::CombinePath( CORE::TempDir(), TESTFW::ProcessTestName( "assetpluginASSIMP_TestApp" ) );
    if ( CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
    CORE::CreateDirs( g_workRoot );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return vfs.MountArchive( WorkArchiveName, g_workRoot, VFS::CVFS::FileSystemArchiveTypeName, WorkMountPoint, true, false, g_workRoot );
}

/*-------------------------------------------------------------------------*/

void
TearDownAssimpTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( WorkArchiveName );
    if ( !g_workRoot.IsNULLOrEmpty() && CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( TestPluginGroup );
}

/*-------------------------------------------------------------------------*/

CORE::CString
WorkDiskPath( const CORE::CString& relativePath )
{GUCEF_TRACE;

    return CORE::CombinePath( g_workRoot, relativePath );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeWorkFolder( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString folder = WorkDiskPath( name );
    if ( CORE::DirExists( folder ) )
        CORE::DeleteDir( folder, true );
    CORE::CreateDirs( folder );
    return folder;
}

/*-------------------------------------------------------------------------*/

bool
WriteWorkFile( const CORE::CString& relativePath, const void* bytes, UInt32 size )
{GUCEF_TRACE;

    const CORE::CString path = WorkDiskPath( relativePath );
    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && file.Write( bytes, 1, size ) == size;
}

/*-------------------------------------------------------------------------*/

bool
WriteWorkText( const CORE::CString& relativePath, const CORE::CString& text )
{GUCEF_TRACE;

    return WriteWorkFile( relativePath, text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
OpenPackContext( CAssetPackContext& context, const CORE::CString& sourceFolder, const CORE::CString& intermediateFolder )
{GUCEF_TRACE;

    CAssetPackManifest manifest;
    manifest.id = "test";
    manifest.source = "/" + sourceFolder;
    manifest.intermediate = "/" + intermediateFolder;
    return context.Open( manifest );
}

/*-------------------------------------------------------------------------*/

bool
ImportWithAssimp( const CORE::CString& vfsPath, const CORE::CString& folder, CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "assimp", importer ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, "work/" + folder, "work/" + folder + "_inter" ) )
        return false;
    return importer->Import( vfsPath, context, scene, report );
}

/*-------------------------------------------------------------------------*/

Int32
FindNodeByName( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].name == name )
            return (Int32) n;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/
