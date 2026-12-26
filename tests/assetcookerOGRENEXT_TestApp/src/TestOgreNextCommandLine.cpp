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

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCommandLine.h"
#include "TestOgreNextCookSupport.h"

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

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const CommandLinePluginGroup = "assetcookerOGRENEXT_TestApp_CommandLine";

/*-------------------------------------------------------------------------*/

/** A command line, whose texts it keeps */
class CCommandLine
{
    public:

    CCommandLine( void )
        : m_texts()
        , m_pointers()
    {GUCEF_TRACE;

        Add( "AssetConverter" );
    }

    CCommandLine& Add( const CORE::CString& argument )
    {GUCEF_TRACE;

        m_texts.push_back( argument );
        return *this;
    }

    int GetCount( void ) const
    {GUCEF_TRACE;

        return (int) m_texts.size();
    }

    char** GetArguments( void )
    {GUCEF_TRACE;

        m_pointers.clear();
        for ( size_t i=0; i<m_texts.size(); ++i )
            m_pointers.push_back( const_cast< char* >( m_texts[ i ].C_String() ) );
        m_pointers.push_back( GUCEF_NULL );
        return &m_pointers[ 0 ];
    }

    private:

    CORE::CString::StringVector m_texts;
    GUCEF::vector< char* > m_pointers;
};

/*-------------------------------------------------------------------------*/

/** Runs the converter on the pack for the targets; the exit code */
Int32
RunConverter( const CORE::CString& folder, const CORE::CString& targets, CConversionReport& report )
{GUCEF_TRACE;

    CCommandLine commandLine;
    commandLine.Add( "--manifest" ).Add( CORE::CombinePath( GetCookTestFolder(), folder + "/pack.assetpack.json" ) ).Add( "--cook" ).Add( targets );
    CAssetConverterApp app( commandLine.GetCount(), commandLine.GetArguments() );
    if ( !app.ParseCommandLine() )
        return -1;
    const Int32 exitCode = app.Run();
    report = app.GetReport();
    app.Unmount();
    return exitCode;
}

/*-------------------------------------------------------------------------*/

/** A pack in work/<folder> of two glTF models and their textures, with an output folder per target */
bool
WritePack( const CORE::CString& folder )
{GUCEF_TRACE;

    const CORE::CString root = "work/" + folder;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( root + "/src/models" );
    vfs.CreateDir( root + "/licences" );
    WriteTestPicture( root + "/src/models/wood.png", 200, 150, 100, 255 );
    WriteTestPicture( root + "/src/models/paint.png", 10, 20, 200, 255 );
    // no two pictures are the same: the asset that is converted first gives such a texture its name
    WriteTestPicture( root + "/src/models/skin.png", 220, 180, 150, 255 );
    WriteTestPicture( root + "/src/models/normal.png", 128, 128, 255, 255 );
    CAssetScene house;
    BuildHouseScene( house, root + "/src/models/wood.png", root + "/src/models/paint.png" );
    house.name = "house";
    CAssetScene character;
    BuildCharacterScene( character, root + "/src/models" );
    character.name = "rig";
    TAssetExporterPtr exporter;
    CConversionReport report;
    report.SelectAsset( "models" );
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) || !exporter->Export( house, root + "/src/models", report ) || !exporter->Export( character, root + "/src/models", report ) )
        return false;

    CLicenceRecord licence;
    licence.id = "rec";
    licence.store = "Test store";
    licence.product = "Test pack";
    licence.licenceName = "Test licence";
    licence.seats = 1;
    CORE::CDataNode licenceNode( "licence", GUCEF_DATATYPE_OBJECT );
    licence.Serialize( licenceNode );
    CORE::CDataNode manifest;
    const CORE::CString manifestText = "{ \"id\": \"both\", \"title\": \"Pack\", \"store\": \"Test store\", \"licenceRecord\": \"rec\", \"licenceFolder\": \"licences\", \"source\": \"src\", "
                                       "\"importer\": \"gltf\", \"cookProfiles\": [ { \"name\": \"desktop\" } ], "
                                       "\"targetOutputs\": [ { \"target\": \"ogre\", \"output\": \"ogre\", \"outputResourcePath\": \"both\" }, "
                                       "{ \"target\": \"ogrenext\", \"output\": \"ogrenext\", \"outputResourcePath\": \"both\" } ] }";
    CORE::CDynamicBuffer bytes;
    bytes.Append( manifestText.C_String(), manifestText.ByteSize() - 1 );
    return CCanonicalJson::Store( root + "/licences/rec.licence.json", licenceNode ) && vfs.StoreAsFile( root + "/pack.assetpack.json", bytes, 0, true );
}

/*-------------------------------------------------------------------------*/

/** The paths below the output folder of the target of the files that the report has for it, in the order of their names */
CORE::CString::StringSet
ListCookedFiles( const CConversionReport& report, const CORE::CString& target )
{GUCEF_TRACE;

    CORE::CString::StringSet files;
    const CORE::CString folder = "/" + target + "/";
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t f=0; f<entries[ e ].files.size(); ++f )
        {
            const CConversionReportFile& file = entries[ e ].files[ f ];
            const Int32 found = file.path.HasSubstr( folder );
            if ( file.IsCooked() && target == file.target && found >= 0 )
                files.insert( file.path.CutChars( (UInt32) found + folder.Length(), true, 0 ) );
        }
    return files;
}

/*-------------------------------------------------------------------------*/

/** Whether both sets of files are the same, and the files in both folders */
bool
AreSameFiles( const CORE::CString::StringSet& files, const CORE::CString& first, const CORE::CString::StringSet& others, const CORE::CString& second )
{GUCEF_TRACE;

    if ( files.empty() || files != others )
        return false;
    for ( CORE::CString::StringSet::const_iterator f = files.begin(); f != files.end(); ++f )
        if ( !IsSameTestFile( first + "/" + (*f), second + "/" + (*f) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The file " << (*f) << " of " << first << " is not that of " << second );
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindName( const CORE::CString::StringSet& files, const CORE::CString& suffix )
{GUCEF_TRACE;

    for ( CORE::CString::StringSet::const_iterator f = files.begin(); f != files.end(); ++f )
        if ( (*f).EndsWith( suffix ) )
            return (*f);
    return CORE::CString::Empty;
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestBothTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Command line: one run cooks for Ogre 1.x and OgreNext, each target as a run for it alone does, and the cache knows the targets apart" )
    try
    {
        ASSERT_TRUE( WritePack( "both" ) && WritePack( "alone" ) );
        CConversionReport both;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( "both", "ogre,ogrenext", both ) );
        ASSERT_TRUE( 0 == CountReportedErrors( both ) && 2 == both.GetAssetCount( ASSETSTATUS_CONVERTED ) + both.GetAssetCount( ASSETSTATUS_APPROXIMATED ) );
        const CORE::CString::StringSet ogreFiles = ListCookedFiles( both, "ogre" );
        const CORE::CString::StringSet ogreNextFiles = ListCookedFiles( both, "ogrenext" );
        ASSERT_TRUE( !FindName( ogreFiles, ".scene" ).IsNULLOrEmpty() && !FindName( ogreFiles, ".material" ).IsNULLOrEmpty() );
        ASSERT_TRUE( !FindName( ogreNextFiles, ".scene.json" ).IsNULLOrEmpty() && !FindName( ogreNextFiles, ".material.json" ).IsNULLOrEmpty() );
        ASSERT_TRUE( FindName( ogreNextFiles, ".material" ).IsNULLOrEmpty() && FindName( ogreFiles, ".material.json" ).IsNULLOrEmpty() );
        // the colliders are those of the scene for both
        const CORE::CString colliders = FindName( ogreFiles, ".collision.bin" );
        ASSERT_TRUE( !colliders.IsNULLOrEmpty() && IsSameTestFile( "work/both/ogre/" + colliders, "work/both/ogrenext/" + colliders ) );

        // the targets one after the other: the second run adds its target to what the first cooked
        CConversionReport ogreOnly;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( "alone", "ogre", ogreOnly ) );
        ASSERT_TRUE( ListCookedFiles( ogreOnly, "ogrenext" ).empty() );
        ASSERT_TRUE( AreSameFiles( ogreFiles, "work/both/ogre", ListCookedFiles( ogreOnly, "ogre" ), "work/alone/ogre" ) );
        CConversionReport ogreNextOnly;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( "alone", "ogrenext", ogreNextOnly ) );
        // the intermediate is that of the first run
        ASSERT_TRUE( 2 == ogreNextOnly.GetAssetCount( ASSETSTATUS_CACHED ) );
        ASSERT_TRUE( AreSameFiles( ogreNextFiles, "work/both/ogrenext", ListCookedFiles( ogreNextOnly, "ogrenext" ), "work/alone/ogrenext" ) );
        ASSERT_TRUE( AreSameFiles( ogreFiles, "work/both/ogre", ogreFiles, "work/alone/ogre" ) );

        // nothing to do for either target
        CConversionReport cached;
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( "both", "ogre,ogrenext", cached ) );
        ASSERT_TRUE( 2 == cached.GetAssetCount( ASSETSTATUS_CACHED ) );
        ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( "alone", "ogre", cached ) );
        ASSERT_TRUE( 2 == cached.GetAssetCount( ASSETSTATUS_CACHED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A pack in work/<folder> of one square whose normals point away from its middle, with a relief, that is baked with the settings */
static bool
WriteBakedPack( const CORE::CString& folder, const CORE::CString& frame )
{GUCEF_TRACE;

    const CORE::CString root = "work/" + folder;
    if ( !WritePack( folder ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    WriteTestPicture( root + "/src/models/relief.png", 160, 110, 230, 255, 60 );
    CAssetScene scene;
    scene.name = "square";
    CAssetTexture texture;
    texture.name = "relief";
    texture.usage = TEXTUREUSAGE_NORMAL;
    texture.sources.push_back( root + "/src/models/relief.png" );
    texture.bakedPath = texture.sources[ 0 ];
    scene.textures.push_back( texture );
    CAssetMaterial material;
    material.name = "Relief";
    material.normalTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( material );
    CAssetSubMesh square;
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 x = 1 == c || 2 == c ? 1.0f : -1.0f, y = c >= 2 ? 1.0f : -1.0f;
        const Float32 values[ 6 ] = { x, y, 0.0f, 0.5f * x, 0.5f * y, 0.70710678f };
        square.positions.insert( square.positions.end(), values, values + 3 );
        square.normals.insert( square.normals.end(), values + 3, values + 6 );
        square.uvSets[ 0 ].push_back( 0.5f + 0.5f * x );
        square.uvSets[ 0 ].push_back( 0.5f - 0.5f * y );
    }
    static const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    square.indices.assign( indices, indices + 6 );
    square.materialIndex = 0;
    CAssetMesh mesh;
    mesh.name = "square";
    mesh.subMeshes.push_back( square );
    scene.meshes.push_back( mesh );
    scene.nodes[ scene.AddNode( "square" ) ].mesh = 0;
    TAssetExporterPtr exporter;
    CConversionReport report;
    report.SelectAsset( "models" );
    CORE::CDataNode manifest;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) || !exporter->Export( scene, root + "/src/models", report ) || !CCanonicalJson::Load( root + "/pack.assetpack.json", manifest ) )
        return false;
    CORE::CDataNode* const settings = manifest.AddChild( "rules", GUCEF_DATATYPE_OBJECT )->AddChild( "TransferSurface", GUCEF_DATATYPE_OBJECT );
    settings->SetAttribute( "method", "newLayout" );
    settings->SetAttribute( "textureSize", 32 );
    settings->AddChild( "comparison", GUCEF_DATATYPE_OBJECT )->SetAttribute( "enabled", false );
    if ( !frame.IsNULLOrEmpty() )
        settings->SetAttribute( "tangentFrame", frame );
    CORE::CString::StringVector assets;
    assets.push_back( "models/square.gltf" );
    manifest.SetValuesOfChildByName( "assets", assets );
    vfs.DeleteFile( root + "/pack.assetpack.json", true );
    return CCanonicalJson::Store( root + "/pack.assetpack.json", manifest );
}

/*-------------------------------------------------------------------------*/

/** The normal map of the baked square among the cooked files of a target: the only texture, as the rest of the surface is even */
static CORE::CString
FindNormalMap( const CConversionReport& report, const CORE::CString& folder, const CORE::CString& target )
{GUCEF_TRACE;

    const CORE::CString::StringSet files = ListCookedFiles( report, target );
    for ( CORE::CString::StringSet::const_iterator f = files.begin(); f != files.end(); ++f )
        if ( 0 == (*f).HasSubstr( "textures/" ) )
            return "work/" + folder + "/" + target + "/" + (*f);
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static void
TestFrameOfTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Command line: a pack manifest with one bake gives each engine the normal map for its own tangent frame" )
    try
    {
        static const char* const frames[ 3 ] = { "", "interpolated", "normalised" };
        CORE::CString maps[ 3 ][ 2 ];
        for ( UInt32 f=0; f<3; ++f )
        {
            const CORE::CString folder = "frame" + CORE::UInt32ToString( f );
            CConversionReport report;
            ASSERT_TRUE( WriteBakedPack( folder, frames[ f ] ) );
            ASSERT_TRUE( CAssetConverterApp::ExitSuccess == RunConverter( folder, "ogre,ogrenext", report ) && 0 == CountReportedErrors( report ) );
            maps[ f ][ 0 ] = FindNormalMap( report, folder, "ogre" );
            maps[ f ][ 1 ] = FindNormalMap( report, folder, "ogrenext" );
            ASSERT_TRUE( !maps[ f ][ 0 ].IsNULLOrEmpty() && !maps[ f ][ 1 ].IsNULLOrEmpty() );
        }
        // the frames differ, and without a frame in the settings each engine has its own
        ASSERT_FALSE( IsSameTestFile( maps[ 1 ][ 0 ], maps[ 2 ][ 0 ] ) || IsSameTestFile( maps[ 1 ][ 1 ], maps[ 2 ][ 1 ] ) );
        ASSERT_TRUE( IsSameTestFile( maps[ 0 ][ 0 ], maps[ 1 ][ 0 ] ) );
        ASSERT_TRUE( IsSameTestFile( maps[ 0 ][ 1 ], maps[ 2 ][ 1 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCommandLineTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.CommandLine" );
    LoadCookTestPlugin( "assetcookerOGRE", CommandLinePluginGroup );
    LoadCookTestPlugin( "assetcookerOGRENEXT", CommandLinePluginGroup );
    TestBothTargets();
    TestFrameOfTargets();
    UnloadCookTestPlugins( CommandLinePluginGroup );
}

/*-------------------------------------------------------------------------*/
