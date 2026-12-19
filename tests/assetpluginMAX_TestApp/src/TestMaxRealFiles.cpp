/*
 *  assetpluginMAX_TestApp: tests of the importer on real 3ds Max files that the user of the test application lists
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"

#include "TestMaxSupport.h"
#include "TestMaxRealFiles.h"

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const RealFilesVariable = "GUCEF_ASSETPLUGINMAX_REALFILES";

/*-------------------------------------------------------------------------*/

/** Imports one file through a mount of its folder; the numbers of the result are logged */
static bool
ImportRealFile( const CORE::CString& diskPath, UInt32 index )
{GUCEF_TRACE;

    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "max", importer ) )
        return false;

    const CORE::CString folder = CORE::StripFilename( diskPath );
    const CORE::CString fileName = CORE::ExtractFilename( diskPath );
    const CORE::CString archiveName = "assetpluginMAX_TestApp/real" + CORE::UInt32ToString( index );
    const CORE::CString mountPoint = "real" + CORE::UInt32ToString( index );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( archiveName, folder, VFS::CVFS::FileSystemArchiveTypeName, mountPoint, true, false, folder ) )
        return false;

    bool imported = false;
    CAssetScene scene;
    CConversionReport report;
    try
    {
        CAssetPackContext context;
        imported = OpenPackContext( context, mountPoint, mountPoint + "_inter" ) && importer->Import( mountPoint + "/" + fileName, context, scene, report );
    }
    catch ( ... )
    {
        imported = false;
    }
    vfs.UnmountArchiveByName( archiveName );

    UInt32 triangles = 0;
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            triangles += scene.meshes[ m ].subMeshes[ s ].GetTriangleCount();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MAXREAL file " + CORE::UInt32ToString( index ) + ": imported " + ( imported ? "yes" : "no" ) +
               ", nodes " + CORE::UInt32ToString( (UInt32) scene.nodes.size() ) +
               ", meshes " + CORE::UInt32ToString( (UInt32) scene.meshes.size() ) +
               ", triangles " + CORE::UInt32ToString( triangles ) +
               ", materials " + CORE::UInt32ToString( (UInt32) scene.materials.size() ) +
               ", textures " + CORE::UInt32ToString( (UInt32) scene.textures.size() ) +
               ", errors " + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_ERROR ) ) +
               ", warnings " + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_WARNING ) ) +
               ", skipped " + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_SKIPPED ) ) );
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( REPORTITEM_ERROR == entries[ e ].items[ i ].kind || REPORTITEM_WARNING == entries[ e ].items[ i ].kind || REPORTITEM_SKIPPED == entries[ e ].items[ i ].kind )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MAXREAL file " + CORE::UInt32ToString( index ) + ": " + entries[ e ].items[ i ].message );
    return imported && !scene.nodes.empty();
}

/*-------------------------------------------------------------------------*/

void
PerformMaxRealFileTests( void )
{GUCEF_TRACE;

    const CORE::CString listFile = CORE::GetEnv( RealFilesVariable );
    if ( listFile.IsNULLOrEmpty() )
        return;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginMAX.RealFiles" );
    GUCEF_TESTFW_TESTCASE( "Real files: every file of the list imports and yields nodes" )
    try
    {
        CORE::CString content;
        ASSERT_TRUE( CORE::LoadTextFileAsString( listFile, content, true, "\n" ) );
        CORE::CString::StringVector lines = content.ParseElements( '\n', false );
        UInt32 index = 0;
        for ( size_t l=0; l<lines.size(); ++l )
        {
            const CORE::CString path = lines[ l ].Trim( true ).Trim( false );
            if ( path.IsNULLOrEmpty() )
                continue;
            try
            {
                ASSERT_TRUE( ImportRealFile( path, index ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            ++index;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

