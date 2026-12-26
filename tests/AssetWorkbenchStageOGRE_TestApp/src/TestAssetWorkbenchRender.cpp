/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H
#include "gucefCORE_CFileSystemEntryListIterator.h"
#define GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H
#endif /* GUCEF_CORE_CFILESYSTEMENTRYLISTITERATOR_H ? */

#ifndef GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#include "gucefCORE_CNativeFileSystemAccess.h"
#define GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchStageOGRE_COgreWorkbenchMaterials.h"

#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#include "AssetWorkbenchStageOGRE_COgreStageBackend.h"
#include "AssetWorkbenchStageOGRE_COgreMeshInspector.h"
#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#include "AssetWorkbenchLib_CModelRigFeatures.h"
#define ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#endif /* ASSETWORKBENCHLIB_CMODELRIGFEATURES_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchRender.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

const char* const TestGroup = "AssetWorkbenchTest";
const UInt32 TileSize = 96;

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

/** The centre of a tile of a sheet, moved by an offset (the centre line itself holds the axes, which a quad in the same plane fights with) */
void
TileSpot( UInt32 tile, UInt32 tileIndex, Int32 offsetX, Int32 offsetY, Int32& x, Int32& y )
{
    UInt32 originX = 0, originY = 0;
    CAssetCapture::GetTileOrigin( tile, tileIndex, originX, originY );
    x = (Int32) originX + (Int32) tile / 2 + offsetX;
    y = (Int32) originY + (Int32) tile / 2 + offsetY;
}

/** A quad of four vertex colours made as a mesh of the test group: x and y from -1 to 1, in the plane z = 0, facing +z */
Ogre::MeshPtr
MakeColouredQuad( COgreWorkbenchStage& stage, const char* name, float r, float g, float b )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "QuadMaker" );
    quad->begin( COgreWorkbenchMaterials::VertexColoursMaterialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->colour( r, g, b, 1.0f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( name, TestGroup );
    sceneManager->destroyManualObject( quad );
    return mesh;
}

/** A lit cube of 24 vertices with normals, 1 unit wide, in a material of the given name */
Ogre::MeshPtr
MakeLitCube( COgreWorkbenchStage& stage, const char* name, const char* materialName )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* cube = sceneManager->createManualObject( "CubeMaker" );
    cube->begin( materialName, Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
    static const float faces[ 6 ][ 9 ] =
    {
        {  1, 0, 0,   0, 1, 0,   0, 0, 1 }, { -1, 0, 0,   0, 0, 1,   0, 1, 0 }, {  0, 1, 0,   0, 0, 1,   1, 0, 0 },
        {  0,-1, 0,   1, 0, 0,   0, 0, 1 }, {  0, 0, 1,   1, 0, 0,   0, 1, 0 }, {  0, 0,-1,   0, 1, 0,   1, 0, 0 }
    };
    static const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 f=0; f<6; ++f )
    {
        for ( UInt32 c=0; c<4; ++c )
        {
            cube->position( 0.5f * ( faces[ f ][ 0 ] + corners[ c ][ 0 ] * faces[ f ][ 3 ] + corners[ c ][ 1 ] * faces[ f ][ 6 ] ) ,
                            0.5f * ( faces[ f ][ 1 ] + corners[ c ][ 0 ] * faces[ f ][ 4 ] + corners[ c ][ 1 ] * faces[ f ][ 7 ] ) ,
                            0.5f * ( faces[ f ][ 2 ] + corners[ c ][ 0 ] * faces[ f ][ 5 ] + corners[ c ][ 1 ] * faces[ f ][ 8 ] ) );
            cube->normal( faces[ f ][ 0 ], faces[ f ][ 1 ], faces[ f ][ 2 ] );
        }
        cube->quad( f*4, f*4+1, f*4+2, f*4+3 );
    }
    cube->end();
    Ogre::MeshPtr mesh = cube->convertToMesh( name, TestGroup );
    sceneManager->destroyManualObject( cube );
    return mesh;
}

/** How many pixels of a tile are not the background of the stage: the tile has something in it */
UInt32
CountModelPixels( const IMAGE::TPixelMapPtr& sheet, UInt32 tile, UInt32 tileIndex )
{
    UInt32 originX = 0, originY = 0;
    CAssetCapture::GetTileOrigin( tile, tileIndex, originX, originY );
    UInt32 count = 0;
    for ( UInt32 y=0; y<tile; y+=2 )
    {
        for ( UInt32 x=0; x<tile; x+=2 )
        {
            UInt8 rgba[ 4 ];
            GetPixel( sheet, (Int32) ( originX + x ), (Int32) ( originY + y ), rgba );
            const bool background = abs( (Int32) rgba[ 0 ] - 43 ) < 14 && abs( (Int32) rgba[ 1 ] - 46 ) < 14 && abs( (Int32) rgba[ 2 ] - 54 ) < 14;
            const bool line = abs( (Int32) rgba[ 0 ] - (Int32) rgba[ 1 ] ) < 14 && abs( (Int32) rgba[ 1 ] - (Int32) rgba[ 2 ] ) < 24;     // grid and axes are grey
            if ( !background && !line )
                ++count;
        }
    }
    return count;
}

/** The files of the test model in a folder: the glTF and the picture it names */
bool
WriteModelFolder( const CORE::CString& dir )
{
    return WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/checker.png", 8, 8 );
}

/** A zip at a path of the file system with the model and its picture below 'folder' ("" or "Sub/"), and a zip given as a member */
bool
WriteModelZip( const CORE::CString& path, const CORE::CString& modelFolder, const CORE::CString& folder, const CORE::CString& innerZip )
{
    VFS::CVFS::TArchiveWriterPtr writer = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchiveWriter( "zip" );
    CORE::CreatePathDirectories( path );
    CORE::CFileAccess output( path, "wb" );
    if ( writer.IsNULL() || !output.IsValid() || !writer->Open( output ) )
        return false;
    VFS::CArchiveWriterEntrySettings settings;
    bool ok = writer->AddFileFromPath( folder + "model.gltf", modelFolder + "/model.gltf", settings );
    ok = ok && writer->AddFileFromPath( folder + "checker.png", modelFolder + "/checker.png", settings );
    if ( !innerZip.IsNULLOrEmpty() )
        ok = ok && writer->AddFileFromPath( "inner.zip", innerZip, settings );
    return writer->Close() && ok;
}

CORE::CString
HashOfNativeFile( const CORE::CString& path )
{
    CORE::CDynamicBuffer data;
    data.LoadContentFromFile( path );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( data.GetBufferPtr(), data.GetDataSize(), digest );
    return CORE::ConvertBytesToHexString( digest, CORE::CSha256::DigestSize, false, false ).Lowercase();
}

UInt32
CountFiles( const CORE::CString& dir, const CORE::CString& extension )
{
    CORE::CNativeFileSystemAccess access;
    CORE::TFileSystemIteratorPtr iterator;
    if ( CORE::FILESYSTEMACCESS_SUCCESS != access.TryGetFileSystemIterator( dir, iterator ) )
        return 0;
    CORE::CFileSystemEntryListIterator::TEntryVector entries;
    CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, dir, entries );
    UInt32 count = 0;
    for ( size_t i=0; i<entries.size(); ++i )
        if ( entries[ i ].isFile && entries[ i ].name.Length() >= extension.Length() && entries[ i ].name.SubstrFromRange( entries[ i ].name.Length() - extension.Length(), entries[ i ].name.Length() ) == extension )
            ++count;
    return count;
}

bool
HasName( const CORE::CFileSystemEntryListIterator::TEntryVector& entries, const CORE::CString& name, bool directory )
{
    for ( size_t i=0; i<entries.size(); ++i )
        if ( entries[ i ].name == name && entries[ i ].isDirectory == directory )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------*/

static void
TestStageAndCapture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capture: a mesh made by the test is drawn from the four fixed views: the sheet has the size and the layout of the tiles, the unlit coloured quad shows face on and vanishes edge on" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        ASSERT_TRUE( capture.IsInitialized() && TileSize == capture.GetTileSize() );

        // the size and the layout of a sheet: margins around and between two by two tiles
        ASSERT_TRUE( 2 * TileSize + 3 * 4 == CAssetCapture::GetSheetSize( TileSize ) );
        UInt32 x = 0, y = 0;
        CAssetCapture::GetTileOrigin( TileSize, 0, x, y );
        ASSERT_TRUE( 4 == x && 4 == y );
        CAssetCapture::GetTileOrigin( TileSize, 1, x, y );
        ASSERT_TRUE( 4 + TileSize + 4 == x && 4 == y );
        CAssetCapture::GetTileOrigin( TileSize, 2, x, y );
        ASSERT_TRUE( 4 == x && 4 + TileSize + 4 == y );
        CAssetCapture::GetTileOrigin( TileSize, 3, x, y );
        ASSERT_TRUE( 4 + TileSize + 4 == x && 4 + TileSize + 4 == y );

        Ogre::MeshPtr quad = MakeColouredQuad( OgreStageOf( capture ), "TestQuad", 1.0f, 0.0f, 0.0f );
        ASSERT_TRUE( (bool) quad );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestQuad", sheet ) );
        ASSERT_TRUE( !sheet.IsNULL() && CAssetCapture::GetSheetSize( TileSize ) == sheet->GetWidthInPixels() && CAssetCapture::GetSheetSize( TileSize ) == sheet->GetHeightInPixels() );
        DumpPicture( sheet, "capture_quad_" + CORE::CString( GetTestRenderer() ) );

        // the margins and the gaps are the colour of the sheet
        UInt8 sheetRed = 0, sheetGreen = 0, sheetBlue = 0;
        CAssetCapture::GetSheetColour( sheetRed, sheetGreen, sheetBlue );
        ASSERT_TRUE( PixelIs( sheet, 0, 0, sheetRed, sheetGreen, sheetBlue, 2 ) );
        ASSERT_TRUE( PixelIs( sheet, 4 + TileSize + 1, 50, sheetRed, sheetGreen, sheetBlue, 2 ) );
        ASSERT_TRUE( PixelIs( sheet, 50, 4 + TileSize + 1, sheetRed, sheetGreen, sheetBlue, 2 ) );
        ASSERT_TRUE( PixelIs( sheet, (Int32) sheet->GetWidthInPixels() - 1, (Int32) sheet->GetHeightInPixels() - 1, sheetRed, sheetGreen, sheetBlue, 2 ) );

        // front (tile 0) and three quarter (tile 3): the quad covers the spot; side (1) and top (2): it is edge on, so the spot is not red
        Int32 px = 0, py = 0;
        TileSpot( TileSize, 0, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_TRUE( PixelIs( sheet, px, py, 255, 0, 0, 12 ) );
        TileSpot( TileSize, 3, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_TRUE( PixelIs( sheet, px, py, 255, 0, 0, 12 ) );
        TileSpot( TileSize, 1, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_FALSE( PixelIs( sheet, px, py, 255, 0, 0, 40 ) );
        TileSpot( TileSize, 2, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_FALSE( PixelIs( sheet, px, py, 255, 0, 0, 40 ) );
        // the corner of a tile is the background of the stage
        TileSpot( TileSize, 0, -(Int32) TileSize / 2 + 2, -(Int32) TileSize / 2 + 2, px, py );
        ASSERT_TRUE( PixelIs( sheet, px, py, 43, 46, 54, 8 ) );

        // another colour of the same view
        Ogre::MeshPtr blue = MakeColouredQuad( OgreStageOf( capture ), "TestQuadBlue", 0.0f, 0.0f, 1.0f );
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestQuadBlue", sheet ) );
        TileSpot( TileSize, 0, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_TRUE( PixelIs( sheet, px, py, 0, 0, 255, 12 ) );

        // a mesh that is not there is refused, and the capture goes on afterwards
        ASSERT_FALSE( capture.CaptureMeshSheet( TestGroup, "DoesNotExist.mesh", sheet ) );
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestQuad", sheet ) );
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

    GUCEF_TESTFW_TESTCASE( "Stage bloom: --bloom on puts the bloom compositor on the views of the stage, a scene below the threshold is drawn as without it, and the default is off" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( !Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
            Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );

        ASSERT_FALSE( COgreStageBloom::IsDefaultEnabled() );
        ASSERT_TRUE( 0.0f == COgreStageBloom::GetDefaultExposureEv() );
        COgreStageBloom bloom;
        ASSERT_FALSE( bloom.IsEnabled() );
        ASSERT_TRUE( 0 == bloom.GetAttachedCount() );
        ASSERT_TRUE( 0.675f == bloom.GetSettings().m_bloomIntensity && 1.0f == bloom.GetSettings().m_bloomThreshold && 0.7f == bloom.GetSettings().m_bloomScatter );
        ASSERT_FALSE( bloom.Attach( GUCEF_NULL ) );

        Ogre::MeshPtr quad;
        IMAGE::TPixelMapPtr plain, bloomed;
        {
            CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
            ASSERT_TRUE( capture.Initialize( TileSize ) );
            ASSERT_FALSE( capture.GetStage().IsBloomEnabled() );
            ASSERT_FALSE( OgreStageOf( capture ).GetBloom().IsEnabled() );
            ASSERT_TRUE( 0 == OgreStageOf( capture ).GetBloom().GetAttachedCount() );
            quad = MakeColouredQuad( OgreStageOf( capture ), "TestQuadBloom", 1.0f, 0.0f, 0.0f );
            ASSERT_TRUE( (bool) quad && capture.CaptureMeshSheet( TestGroup, "TestQuadBloom", plain ) );
        }
        // the defaults reach the Ogre stage through the neutral backend interface (--bloom, --exposure)
        GetOgreTestBackend().SetBloomDefaults( true, 1.5f );
        try
        {
            ASSERT_TRUE( COgreStageBloom::IsDefaultEnabled() && 1.5f == COgreStageBloom::GetDefaultExposureEv() );
            CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
            ASSERT_TRUE( capture.Initialize( TileSize ) );
            ASSERT_TRUE( capture.GetStage().IsBloomEnabled() );
            ASSERT_TRUE( OgreStageOf( capture ).GetBloom().IsEnabled() );
            ASSERT_TRUE( 1.5f == OgreStageOf( capture ).GetBloom().GetExposureEv() );
            ASSERT_TRUE( OgreStageOf( capture ).GetBloom().GetAttachedCount() >= 1 );
            // the neutral switch of the stage
            capture.GetStage().SetBloomEnabled( false );
            ASSERT_FALSE( capture.GetStage().IsBloomEnabled() );
            capture.GetStage().SetBloomEnabled( true );
            ASSERT_TRUE( capture.GetStage().IsBloomEnabled() );
        }
        catch ( ... )
        {
            GetOgreTestBackend().SetBloomDefaults( false, 0.0f );
            throw;
        }
        GetOgreTestBackend().SetBloomDefaults( true, 0.0f );
        try
        {
            CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
            ASSERT_TRUE( capture.Initialize( TileSize ) );
            ASSERT_TRUE( capture.GetStage().IsBloomEnabled() );
            ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestQuadBloom", bloomed ) );
        }
        catch ( ... )
        {
            GetOgreTestBackend().SetBloomDefaults( false, 0.0f );
            throw;
        }
        GetOgreTestBackend().SetBloomDefaults( false, 0.0f );
        ASSERT_TRUE( !plain.IsNULL() && !bloomed.IsNULL() );
        Int32 px = 0, py = 0;
        TileSpot( TileSize, 0, TileSize / 8, -(Int32) TileSize / 8, px, py );
        ASSERT_TRUE( PixelIs( plain, px, py, 255, 0, 0, 12 ) && PixelIs( bloomed, px, py, 255, 0, 0, 12 ) );
        TileSpot( TileSize, 0, -(Int32) TileSize / 2 + 2, -(Int32) TileSize / 2 + 2, px, py );
        ASSERT_TRUE( PixelIs( plain, px, py, 43, 46, 54, 8 ) && PixelIs( bloomed, px, py, 43, 46, 54, 8 ) );
        // the whole picture is the one without the bloom, and not turned over: nothing in it exceeds the threshold
        ASSERT_TRUE( plain->GetWidthInPixels() == bloomed->GetWidthInPixels() && plain->GetHeightInPixels() == bloomed->GetHeightInPixels() &&
                     plain->GetSizeOfPixelInBytes() == bloomed->GetSizeOfPixelInBytes() );
        const UInt8* plainBytes = static_cast< const UInt8* >( plain->GetDataPtr() );
        const UInt8* bloomedBytes = static_cast< const UInt8* >( bloomed->GetDataPtr() );
        const UInt32 pixelSize = (UInt32) plain->GetSizeOfPixelInBytes();
        UInt32 differing = 0;
        for ( UInt32 i=0; i<plain->GetPixelCount(); ++i )
            for ( UInt32 c=0; c<3; ++c )
                if ( ::abs( (Int32) plainBytes[ i * pixelSize + c ] - (Int32) bloomedBytes[ i * pixelSize + c ] ) > 8 )
                {
                    ++differing;
                    break;
                }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Stage bloom: pixels that differ from the picture without the bloom: " << differing );
        ASSERT_TRUE( 0 == differing );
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

    GUCEF_TESTFW_TESTCASE( "Materials: the colours of the vertices tint a material only when asked for, and a white material without a picture is made a light grey so that the lights shade it" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );

        // what a loader makes of a mesh with colours: the tracking is on; the diffuse colour of the material is white
        Ogre::MaterialPtr tracked = Ogre::MaterialManager::getSingleton().create( "AssetWorkbenchTest/Tracked", TestGroup );
        Ogre::Pass* trackedPass = tracked->getTechnique( 0 )->getPass( 0 );
        trackedPass->setLightingEnabled( true );
        trackedPass->setDiffuse( 1.0f, 1.0f, 1.0f, 1.0f );
        trackedPass->setVertexColourTracking( Ogre::TVC_DIFFUSE );
        // a material with its own colour keeps it, and its tracking goes too
        Ogre::MaterialPtr coloured = Ogre::MaterialManager::getSingleton().create( "AssetWorkbenchTest/Coloured", TestGroup );
        Ogre::Pass* colouredPass = coloured->getTechnique( 0 )->getPass( 0 );
        colouredPass->setLightingEnabled( true );
        colouredPass->setDiffuse( 0.2f, 0.4f, 0.6f, 1.0f );
        colouredPass->setVertexColourTracking( Ogre::TVC_DIFFUSE );

        CORE::CString::StringVector names, groups;
        names.push_back( "AssetWorkbenchTest/Tracked" );
        names.push_back( "AssetWorkbenchTest/Coloured" );
        groups.push_back( TestGroup );
        groups.push_back( TestGroup );
        COgreStageModel::RemoveMissingTextures( names, groups, TestGroup );

        ASSERT_TRUE( Ogre::TVC_NONE == trackedPass->getVertexColourTracking() && Ogre::TVC_NONE == colouredPass->getVertexColourTracking() );
        const Ogre::ColourValue grey = trackedPass->getDiffuse();
        ASSERT_TRUE( grey.r > 0.7f && grey.r < 0.85f && grey.r == grey.g && grey.g == grey.b );
        const Ogre::ColourValue kept = colouredPass->getDiffuse();
        ASSERT_TRUE( kept.r == 0.2f && kept.g == 0.4f && kept.b == 0.6f );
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

    GUCEF_TESTFW_TESTCASE( "Capture: a lit cube takes the colour of its material under the light preset, and only the ambient light of the flat preset when the material has none" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );

        Ogre::MaterialPtr green = Ogre::MaterialManager::getSingleton().create( "AssetWorkbenchTest/LitGreen", TestGroup );
        Ogre::Pass* pass = green->getTechnique( 0 )->getPass( 0 );
        pass->setLightingEnabled( true );
        pass->setAmbient( 0.0f, 0.0f, 0.0f );
        pass->setDiffuse( 0.0f, 1.0f, 0.0f, 1.0f );
        pass->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
        Ogre::MeshPtr cube = MakeLitCube( OgreStageOf( capture ), "TestCube", "AssetWorkbenchTest/LitGreen" );
        ASSERT_TRUE( (bool) cube );

        OgreStageOf( capture ).SetLightPreset( COgreWorkbenchStage::LIGHTPRESET_STUDIO );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestCube", sheet ) );
        DumpPicture( sheet, "capture_cube_" + CORE::CString( GetTestRenderer() ) );
        Int32 px = 0, py = 0;
        TileSpot( TileSize, 3, -(Int32) TileSize / 10, 0, px, py );
        UInt8 rgba[ 4 ];
        GetPixel( sheet, px, py, rgba );
        ASSERT_TRUE( rgba[ 1 ] > 50 && rgba[ 0 ] < rgba[ 1 ] / 2 && rgba[ 2 ] < rgba[ 1 ] / 2 );
        TileSpot( TileSize, 0, 0, 0, px, py );
        GetPixel( sheet, px, py, rgba );
        ASSERT_TRUE( rgba[ 1 ] > 50 && rgba[ 0 ] < rgba[ 1 ] / 2 );

        // flat: no lights, the ambient light times the ambient colour of the material, which is black
        OgreStageOf( capture ).SetLightPreset( COgreWorkbenchStage::LIGHTPRESET_FLAT );
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestCube", sheet ) );
        TileSpot( TileSize, 3, -(Int32) TileSize / 10, 0, px, py );
        GetPixel( sheet, px, py, rgba );
        ASSERT_TRUE( rgba[ 1 ] < 20 );
        OgreStageOf( capture ).SetLightPreset( COgreWorkbenchStage::LIGHTPRESET_STUDIO );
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

    GUCEF_TESTFW_TESTCASE( "Colour: a cube of a cooked material (metal_roughness stage) is about as bright as one of the plain material of the same colour, as the lights are drawn "
                           "with the power pi while only physically based materials are shown; the linear colour factor of a glTF model is gamma encoded once" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );

        // the colour of a brown crate as a plain pass colour, and as the cooker writes it for the factor
        const float red = 170.0f / 255.0f, green = 110.0f / 255.0f, blue = 60.0f / 255.0f;
        Ogre::MaterialPtr plain = Ogre::MaterialManager::getSingleton().create( "AssetWorkbenchTest/PlainBrown", TestGroup );
        Ogre::Pass* plainPass = plain->getTechnique( 0 )->getPass( 0 );
        plainPass->setLightingEnabled( true );
        plainPass->setDiffuse( red, green, blue, 1.0f );
        plainPass->setAmbient( red, green, blue );
        const CORE::CString script = "material \"AssetWorkbenchTest/CookedBrown\"\n{\n technique\n {\n pass\n {\n diffuse 0.666667 0.431373 0.235294 1\n specular 0.953 0 0 1 0\n"
                                     " rtshader_system\n {\n lighting_stage metal_roughness\n }\n }\n }\n}\n";
        Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "CookedBrown.material", const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
        Ogre::MaterialManager::getSingleton().parseScript( stream, TestGroup );
        Ogre::MaterialPtr cooked = Ogre::MaterialManager::getSingleton().getByName( "AssetWorkbenchTest/CookedBrown", TestGroup );
        ASSERT_TRUE( (bool) cooked );
        ASSERT_TRUE( COgreWorkbenchStage::IsPhysicallyBased( cooked ) );
        ASSERT_FALSE( COgreWorkbenchStage::IsPhysicallyBased( plain ) );

        ASSERT_TRUE( (bool) MakeLitCube( OgreStageOf( capture ), "TestCubePlain", "AssetWorkbenchTest/PlainBrown" ) );
        ASSERT_TRUE( (bool) MakeLitCube( OgreStageOf( capture ), "TestCubeCooked", "AssetWorkbenchTest/CookedBrown" ) );
        OgreStageOf( capture ).SetLightPreset( COgreWorkbenchStage::LIGHTPRESET_STUDIO );
        IMAGE::TPixelMapPtr plainSheet, cookedSheet;
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestCubePlain", plainSheet ) );
        ASSERT_TRUE( 1.0f == OgreStageOf( capture ).GetLightPowerScale() );
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestCubeCooked", cookedSheet ) );
        ASSERT_TRUE( fabsf( OgreStageOf( capture ).GetLightPowerScale() - (float) Ogre::Math::PI ) < 1e-4f );
        Int32 px = 0, py = 0;
        TileSpot( TileSize, 0, 0, 0, px, py );
        UInt8 plainRgba[ 4 ];
        UInt8 cookedRgba[ 4 ];
        GetPixel( plainSheet, px, py, plainRgba );
        GetPixel( cookedSheet, px, py, cookedRgba );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Colour: plain " << (UInt32) plainRgba[ 0 ] << " " << (UInt32) plainRgba[ 1 ] << " " << (UInt32) plainRgba[ 2 ] <<
                   ", cooked " << (UInt32) cookedRgba[ 0 ] << " " << (UInt32) cookedRgba[ 1 ] << " " << (UInt32) cookedRgba[ 2 ] );
        ASSERT_TRUE( plainRgba[ 0 ] > 100 );
        for ( UInt32 c=0; c<3; ++c )
            ASSERT_TRUE( cookedRgba[ c ] * 100 > plainRgba[ c ] * 75 && cookedRgba[ c ] * 100 < plainRgba[ c ] * 135 );
        // the plain one is drawn with the plain power again
        ASSERT_TRUE( capture.CaptureMeshSheet( TestGroup, "TestCubePlain", plainSheet ) );
        ASSERT_TRUE( 1.0f == OgreStageOf( capture ).GetLightPowerScale() );

        // the picture of the metal_roughness stage counts as a texture of the material before the shader generator made its layer
        Ogre::TextureManager::getSingleton().createManual( "AssetWorkbenchTest/Base", TestGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
        Ogre::TextureManager::getSingleton().createManual( "AssetWorkbenchTest/MetalRoughness", TestGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
        const CORE::CString textured = "material \"AssetWorkbenchTest/CookedTextured\"\n{\n technique\n {\n pass\n {\n texture_unit\n {\n texture AssetWorkbenchTest/Base\n }\n"
                                       " rtshader_system\n {\n lighting_stage metal_roughness texture \"AssetWorkbenchTest/MetalRoughness\"\n }\n }\n }\n}\n";
        Ogre::DataStreamPtr texturedStream( OGRE_NEW Ogre::MemoryDataStream( "CookedTextured.material", const_cast< char* >( textured.C_String() ), textured.ByteSize() - 1, false, true ) );
        Ogre::MaterialManager::getSingleton().parseScript( texturedStream, TestGroup );
        CORE::CString::StringVector texturedNames, texturedGroups;
        texturedNames.push_back( "AssetWorkbenchTest/CookedTextured" );
        texturedGroups.push_back( TestGroup );
        SMeshStatistics counted;
        COgreMeshInspector::GetMaterialStatistics( texturedNames, texturedGroups, counted );
        ASSERT_TRUE( 1 == counted.materialCount && 2 == counted.textureCount );

        // what the loader of a glTF model makes: the linear factor as the diffuse colour, a white ambient reflectance
        Ogre::MaterialPtr factor = Ogre::MaterialManager::getSingleton().create( "AssetWorkbenchTest/GltfFactor", TestGroup );
        Ogre::Pass* factorPass = factor->getTechnique( 0 )->getPass( 0 );
        factorPass->setDiffuse( 0.402f, 0.1559f, 0.0452f, 0.5f );
        factorPass->setAmbient( 1.0f, 1.0f, 1.0f );
        CORE::CString::StringVector names, groups;
        names.push_back( "AssetWorkbenchTest/GltfFactor" );
        groups.push_back( TestGroup );
        COgreStageModel::ApplySourceColourSpace( "model.obj", names, groups );
        ASSERT_TRUE( 0.402f == factorPass->getDiffuse().r );
        COgreStageModel::ApplySourceColourSpace( "Model.GLTF", names, groups );
        COgreStageModel::ApplySourceColourSpace( "Model.GLTF", names, groups );
        const Ogre::ColourValue encoded = factorPass->getDiffuse();
        ASSERT_TRUE( fabsf( encoded.r - 0.661f ) < 0.005f && fabsf( encoded.g - 0.430f ) < 0.005f && fabsf( encoded.b - 0.245f ) < 0.005f && 0.5f == encoded.a );
        ASSERT_TRUE( factorPass->getAmbient().r == encoded.r && factorPass->getAmbient().g == encoded.g && factorPass->getAmbient().b == encoded.b );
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
}

/*-------------------------------------------------------------------------*/

static void
TestStageResize( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage: the texture of another size is drawn over its whole size, after it was made again" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        COgreWorkbenchStage& stage = OgreStageOf( capture );
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && 64 == pixels->GetWidthInPixels() );
        ASSERT_TRUE( PixelIs( pixels, 63, 63, 51, 102, 153, 3 ) );

        // bigger, narrower, then smaller again: every corner is the background, and a quad made for the view fills its own share
        const UInt32 widths[ 3 ] = { 160, 72, 40 };
        const UInt32 heights[ 3 ] = { 90, 120, 24 };
        Ogre::ResourceGroupManager::getSingleton().createResourceGroup( "AssetWorkbenchResize" );
        for ( UInt32 i=0; i<3; ++i )
        {
            ASSERT_TRUE( stage.Resize( widths[ i ], heights[ i ] ) );
            ASSERT_TRUE( widths[ i ] == stage.GetWidth() && heights[ i ] == stage.GetHeight() );
            ASSERT_TRUE( capture.RenderStage( pixels ) );
            ASSERT_TRUE( widths[ i ] == pixels->GetWidthInPixels() && heights[ i ] == pixels->GetHeightInPixels() );
            ASSERT_TRUE( PixelIs( pixels, 1, 1, 51, 102, 153, 3 ) && PixelIs( pixels, (Int32) widths[ i ] - 2, (Int32) heights[ i ] - 2, 51, 102, 153, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 1, (Int32) heights[ i ] - 2, 51, 102, 153, 3 ) && PixelIs( pixels, (Int32) widths[ i ] - 2, 1, 51, 102, 153, 3 ) );

            // the quad of the view in front of the camera covers the middle, and the middle only
            const CORE::CString name = "ResizeQuad" + CORE::UInt32ToString( i );
            Ogre::MeshPtr quad = MakeColouredQuad( stage, name.C_String(), 1.0f, 0.0f, 0.0f );
            Ogre::Entity* entity = stage.GetSceneManager()->createEntity( quad );
            stage.GetContentNode()->attachObject( entity );
            COrbitController controller;
            controller.SetAspectRatio( (Float32) widths[ i ] / (Float32) heights[ i ] );
            controller.SetBounds( COrbitController::SVector3(), 1.0f );
            controller.ApplyPreset( COrbitController::VIEWPRESET_FRONT );
            stage.ApplyController( controller );
            ASSERT_TRUE( capture.RenderStage( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, (Int32) widths[ i ] / 2, (Int32) heights[ i ] / 2, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 1, 1, 51, 102, 153, 3 ) && PixelIs( pixels, (Int32) widths[ i ] - 2, (Int32) heights[ i ] - 2, 51, 102, 153, 3 ) );
            stage.GetContentNode()->detachObject( entity );
            stage.GetSceneManager()->destroyEntity( entity );
        }
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( "AssetWorkbenchResize" );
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
}

/*-------------------------------------------------------------------------*/

static void
TestModelView( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Model view: a glTF written by the test is loaded through the Assimp codec and its statistics match the file: vertices, triangles, sub meshes, bones, materials, textures, clips" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltf" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltf", dir ) );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CModelView model( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "/avgltf/model.gltf", relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() && "model.gltf" == relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_TRUE( model.IsLoaded() && model.GetSubMeshCount() == TestGltfSubMeshCount );

        const SMeshStatistics& statistics = model.GetStatistics();
        ASSERT_TRUE( TestGltfVertexCount == statistics.vertexCount );
        ASSERT_TRUE( TestGltfTriangleCount == statistics.triangleCount );
        ASSERT_TRUE( TestGltfSubMeshCount == statistics.subMeshCount );
        ASSERT_TRUE( TestGltfSkeletonBoneCount == statistics.boneCount && statistics.hasSkeleton );
        ASSERT_TRUE( 1 == statistics.animationCount && 1 == statistics.lodLevelCount );
        ASSERT_TRUE( TestGltfMaterialCount == statistics.materialCount );
        ASSERT_TRUE( 1 == statistics.textureCount && statistics.textureMemory >= 8 * 8 * 4 );
        ASSERT_TRUE( statistics.hasNormals && statistics.uvSetCount >= 1 );
        ASSERT_TRUE( statistics.boundsMax[ 1 ] - statistics.boundsMin[ 1 ] > 1.9f );

        // the same facts in the data of the inspector
        CORE::CDataNode data;
        model.WriteInspectorData( data );
        const CORE::CDataNode* counts = data.FindChild( "Statistics" );
        ASSERT_TRUE( GUCEF_NULL != counts );
        if ( GUCEF_NULL != counts )
        {
            ASSERT_TRUE( CORE::UInt32ToString( TestGltfVertexCount ) == counts->GetAttributeValue( "Vertices" ).AsString() );
            ASSERT_TRUE( CORE::UInt32ToString( TestGltfTriangleCount ) == counts->GetAttributeValue( "Triangles" ).AsString() );
            ASSERT_TRUE( CORE::UInt32ToString( TestGltfSubMeshCount ) == counts->GetAttributeValue( "Submeshes" ).AsString() );
            ASSERT_TRUE( CORE::UInt32ToString( TestGltfSkeletonBoneCount ) == counts->GetAttributeValue( "Bones" ).AsString() );
            ASSERT_TRUE( CORE::UInt32ToString( TestGltfMaterialCount ) == counts->GetAttributeValue( "Materials" ).AsString() );
            ASSERT_TRUE( "1" == counts->GetAttributeValue( "Textures" ).AsString() );
        }
        const CORE::CDataNode* submeshes = data.FindChild( "Submeshes" );
        ASSERT_TRUE( GUCEF_NULL != submeshes && 2 == submeshes->GetNrOfDirectChildNodes() );

        // the geometry read back from the render system
        SSubMeshGeometry cube, strip;
        ASSERT_TRUE( COgreMeshInspector::ReadSubMesh( COgreStageModel::From( &model.GetStageModel() )->GetMesh(), 0, cube ) && COgreMeshInspector::ReadSubMesh( COgreStageModel::From( &model.GetStageModel() )->GetMesh(), 1, strip ) );
        ASSERT_TRUE( 24 == cube.vertexCount && 12 == cube.triangleCount && 72 == cube.positions.size() && 72 == cube.normals.size() && 48 == cube.texCoords.size() && 36 == cube.indices.size() );
        ASSERT_TRUE( 6 == strip.vertexCount && 4 == strip.triangleCount );
        Float32 lowest = 1000.0f, highest = -1000.0f;
        for ( size_t i=0; i<cube.positions.size(); ++i )
        {
            lowest = cube.positions[ i ] < lowest ? cube.positions[ i ] : lowest;
            highest = cube.positions[ i ] > highest ? cube.positions[ i ] : highest;
        }
        ASSERT_TRUE( fabsf( lowest + 0.5f ) < 1e-3f && fabsf( highest - 0.5f ) < 1e-3f );

        // the clip of the skeleton and its time
        // the clip plays through gucefANIMATION (CModelAnimator): the clips of the model come first, procedural motion for its chain after them
        ASSERT_TRUE( !model.GetClips().empty() && "Wave" == model.GetClips()[ 0 ].name );
        for ( size_t c=1; c<model.GetClips().size(); ++c )
            ASSERT_TRUE( CModelAnimator::SOURCEKIND_MODEL_CLIP != model.GetAnimator().GetSources()[ c ].kind );
        ASSERT_TRUE( model.GetClips()[ 0 ].lengthInMs > TestGltfAnimationLengthInMs - 20 && model.GetClips()[ 0 ].lengthInMs < TestGltfAnimationLengthInMs + 20 );
        ASSERT_TRUE( model.SelectClip( 0 ) && 0 == model.GetSelectedClip() );
        model.SetClipTime( 1000 );
        ASSERT_TRUE( fabs( model.GetAnimator().GetTime() - 1.0 ) < 1e-6 && 0 == model.GetAnimator().GetSelected() );
        ASSERT_FALSE( model.SelectClip( (Int32) model.GetClips().size() ) );

        // the model is in the middle of the view the controller frames
        COrbitController controller;
        model.FrameInController( controller );
        COrbitController::SVector3 center;
        Float32 radius = 0.0f;
        model.GetBoundingSphere( center, radius );
        // the box of the model is framed: every corner is in the view, and the biggest part of the view that it takes is the part asked for
        ASSERT_TRUE( radius > 1.0f && controller.HasBoundsBox() );
        {
            const COrbitController::SVector3 eye = controller.GetEye();
            COrbitController::SVector3 forward, right, up;
            controller.GetBasis( forward, right, up );
            const Float32 tanVertical = tanf( 0.5f * controller.GetFieldOfView() * 3.14159265f / 180.0f );
            Float32 largest = 0.0f;
            for ( UInt32 c=0; c<8; ++c )
            {
                const COrbitController::SVector3 corner( c & 1 ? controller.GetBoundsMaximum().x : controller.GetBoundsMinimum().x, c & 2 ? controller.GetBoundsMaximum().y : controller.GetBoundsMinimum().y, c & 4 ? controller.GetBoundsMaximum().z : controller.GetBoundsMinimum().z );
                const Float32 dx = corner.x - eye.x, dy = corner.y - eye.y, dz = corner.z - eye.z;
                const Float32 depth = dx * forward.x + dy * forward.y + dz * forward.z;
                const Float32 x = ( dx * right.x + dy * right.y + dz * right.z ) / ( depth * tanVertical * controller.GetAspectRatio() );
                const Float32 y = ( dx * up.x + dy * up.y + dz * up.z ) / ( depth * tanVertical );
                largest = fabsf( x ) > largest ? fabsf( x ) : largest;
                largest = fabsf( y ) > largest ? fabsf( y ) : largest;
            }
            ASSERT_TRUE( largest > 0.5f && largest <= controller.GetFillFraction() + 0.02f );
        }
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

    GUCEF_TESTFW_TESTCASE( "Model view: display modes, bounds, bones, sub mesh visibility and materials, forced level of detail, and the UV layout of a sub mesh" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltf2" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltf2", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        COgreWorkbenchStage& stage = OgreStageOf( capture );
        CModelView model( stage );
        CORE::CString relative;
        ASSERT_TRUE( model.LoadMesh( mounter.GetResourceGroup( "avgltf2/model.gltf", relative ), relative ) );
        Ogre::Entity* entity = OgreEntityOf( model );
        const CORE::CString original0 = model.GetSubMeshMaterial( 0 );
        const CORE::CString original1 = model.GetSubMeshMaterial( 1 );
        ASSERT_TRUE( !original0.IsNULLOrEmpty() && original0 != original1 );

        // shaded is the start; wireframe is the polygon mode of the camera; the checker and the colours swap the material of every sub mesh
        ASSERT_TRUE( CModelView::DISPLAYMODE_SHADED == model.GetDisplayMode() && !stage.IsWireframe() );
        model.SetDisplayMode( CModelView::DISPLAYMODE_WIREFRAME );
        ASSERT_TRUE( stage.IsWireframe() && Ogre::PM_WIREFRAME == stage.GetCamera()->getPolygonMode() );
        IMAGE::TPixelMapPtr wire;
        ASSERT_TRUE( capture.RenderStage( wire ) );
        model.SetDisplayMode( CModelView::DISPLAYMODE_UV_CHECKER );
        ASSERT_FALSE( stage.IsWireframe() );
        ASSERT_TRUE( COgreWorkbenchMaterials::UvCheckerMaterialName == CORE::CString( entity->getSubEntity( 0 )->getMaterialName() ) && COgreWorkbenchMaterials::UvCheckerMaterialName == CORE::CString( entity->getSubEntity( 1 )->getMaterialName() ) );
        IMAGE::TPixelMapPtr checker;
        ASSERT_TRUE( capture.RenderStage( checker ) );
        model.SetDisplayMode( CModelView::DISPLAYMODE_VERTEX_COLOURS );
        ASSERT_TRUE( COgreWorkbenchMaterials::VertexColoursMaterialName == CORE::CString( entity->getSubEntity( 0 )->getMaterialName() ) );
        ASSERT_TRUE( capture.RenderStage( checker ) );
        model.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
        ASSERT_TRUE( original0 == CORE::CString( entity->getSubEntity( 0 )->getMaterialName() ) && original1 == CORE::CString( entity->getSubEntity( 1 )->getMaterialName() ) );

        // normals as lines over the model: sections of the line object; the tangents of a model that has none draw nothing
        model.SetDisplayMode( CModelView::DISPLAYMODE_NORMALS );
        Ogre::ManualObject* normals = stage.GetLineObject( "Normals" );
        ASSERT_TRUE( GUCEF_NULL != normals && normals->getNumSections() > 0 );
        ASSERT_TRUE( capture.RenderStage( checker ) );
        model.SetDisplayMode( CModelView::DISPLAYMODE_TANGENTS );
        ASSERT_TRUE( 0 == normals->getNumSections() );
        model.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
        ASSERT_TRUE( 0 == stage.GetLineObject( "Tangents" )->getNumSections() && 0 == normals->getNumSections() );

        // the bounding box and the bones
        model.SetBoundsVisible( true );
        ASSERT_TRUE( model.IsBoundsVisible() && stage.GetLineObject( "Bounds" )->getNumSections() > 0 );
        model.SetBoundsVisible( false );
        ASSERT_TRUE( 0 == stage.GetLineObject( "Bounds" )->getNumSections() );
        model.SetSkeletonVisible( true );
        ASSERT_TRUE( model.IsSkeletonVisible() && model.GetSkeletonOverlay().GetDrawList().GetSphereCount() == TestGltfSkeletonBoneCount );
        ASSERT_TRUE( capture.RenderStage( checker ) );
        model.SetSkeletonVisible( false );
        ASSERT_TRUE( model.GetSkeletonOverlay().GetDrawList().IsEmpty() );

        // sub meshes: hidden and shown, the material of one changed to the material of the other
        ASSERT_TRUE( model.IsSubMeshVisible( 1 ) && entity->getSubEntity( 1 )->isVisible() );
        model.SetSubMeshVisible( 1, false );
        ASSERT_TRUE( !model.IsSubMeshVisible( 1 ) && !entity->getSubEntity( 1 )->isVisible() && entity->getSubEntity( 0 )->isVisible() );
        ASSERT_TRUE( model.ApplyProperty( "Submeshes/Submesh1@Visible", "true" ) && entity->getSubEntity( 1 )->isVisible() );
        ASSERT_TRUE( model.SetSubMeshMaterial( 0, original1 ) && original1 == model.GetSubMeshMaterial( 0 ) && original1 == CORE::CString( entity->getSubEntity( 0 )->getMaterialName() ) );
        ASSERT_FALSE( model.SetSubMeshMaterial( 0, "no such material" ) );
        ASSERT_TRUE( model.ApplyProperty( "Submeshes/Submesh0@Material", original0 ) && original0 == model.GetSubMeshMaterial( 0 ) );
        CORE::CString::StringVector choices;
        model.GetMaterialChoices( choices );
        bool hasOriginal = false;
        for ( size_t i=0; i<choices.size(); ++i )
            hasOriginal = hasOriginal || choices[ i ] == original0;
        ASSERT_TRUE( hasOriginal );
        ASSERT_FALSE( model.ApplyProperty( "Nothing@Else", "1" ) );

        // the level of detail: this model has one level; forcing it and back to automatic are accepted, the distance follows the camera
        ASSERT_TRUE( 1 == model.GetLodLevelCount() );
        model.SetForcedLod( 0 );
        ASSERT_TRUE( 0 == model.GetForcedLod() );
        ASSERT_TRUE( model.ApplyProperty( "View@Lod", "Auto" ) && -1 == model.GetForcedLod() );
        COrbitController controller;
        model.FrameInController( controller );
        model.Update( controller );
        ASSERT_TRUE( model.GetCameraDistance() > 1.0f );
        const Float32 near = model.GetCameraDistance();
        controller.SetDistance( controller.GetDistance() * 3.0f );
        model.Update( controller );
        ASSERT_TRUE( model.GetCameraDistance() > near * 1.5f );

        // the UV layout of the cube: edges of its twelve triangles in the unit square; a sub mesh that is not there has none
        IMAGE::TPixelMapPtr layout;
        ASSERT_TRUE( model.RenderUvLayout( 0, 128, layout ) && !layout.IsNULL() && 128 == layout->GetWidthInPixels() && 128 == layout->GetHeightInPixels() );
        UInt32 lines = 0;
        for ( Int32 yy=0; yy<128; ++yy )
        {
            for ( Int32 xx=0; xx<128; ++xx )
            {
                UInt8 rgba[ 4 ];
                GetPixel( layout, xx, yy, rgba );
                if ( 120 == rgba[ 0 ] && 200 == rgba[ 1 ] && 255 == rgba[ 2 ] )
                    ++lines;
            }
        }
        ASSERT_TRUE( lines > 200 );
        ASSERT_TRUE( PixelIs( layout, 64, 64, 120, 200, 255, 1 ) || lines > 200 );
        DumpPicture( layout, "uv_layout_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_FALSE( model.RenderUvLayout( 9, 128, layout ) );

        // taken out again
        model.Unload();
        ASSERT_FALSE( model.IsLoaded() );
        ASSERT_TRUE( capture.RenderStage( checker ) );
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

    GUCEF_TESTFW_TESTCASE( "Contact sheet of a model of the mounts: four views of the glTF, the model in the middle of each" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltf3" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltf3", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureContactSheet( mounter, "/avgltf3/model.gltf", sheet ) );
        ASSERT_TRUE( !sheet.IsNULL() && CAssetCapture::GetSheetSize( TileSize ) == sheet->GetWidthInPixels() );
        DumpPicture( sheet, "contact_sheet_gltf_" + CORE::CString( GetTestRenderer() ) );
        // every view has the model in it, in colours (the grid and the axes are grey, the cube is red and blue, the strip light blue)
        for ( UInt32 tile=0; tile<4; ++tile )
            ASSERT_TRUE( CountModelPixels( sheet, TileSize, tile ) > 150 );
        ASSERT_FALSE( capture.CaptureContactSheet( mounter, "/avgltf3/missing.gltf", sheet ) );
        ASSERT_FALSE( capture.CaptureContactSheet( mounter, "/avgltf3/readme.txt", sheet ) );
        ASSERT_FALSE( capture.CaptureContactSheet( mounter, "/nomount/model.gltf", sheet ) );
        ASSERT_TRUE( "avgltf3_model.gltf.png" == CAssetCapture::MakeSheetFileName( "/avgltf3/model.gltf" ) );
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

    GUCEF_TESTFW_TESTCASE( "Contact sheet of a model addressed through a zip inside a mounted folder, and through a zip inside that zip: the model and the picture beside it are read from the zip" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltfzipped" );
        const CORE::CString parts = MakeCleanTestDir( "gltfzipped_parts" );
        ASSERT_TRUE( WriteModelFolder( parts ) );
        ASSERT_TRUE( WriteModelZip( parts + "/inner.zip", parts, "Deep/", CORE::CString::Empty ) );
        ASSERT_TRUE( WriteModelZip( dir + "/store/Pack.zip", parts, "Sub/", parts + "/inner.zip" ) );
        ASSERT_TRUE( WriteModelZip( dir + "/store/Flat.zip", parts, CORE::CString::Empty, CORE::CString::Empty ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltfzipped", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        const char* const models[] = { "/avgltfzipped/store/Pack.zip/Sub/model.gltf", "/avgltfzipped/store/Pack.zip/inner.zip/Deep/model.gltf", "/avgltfzipped/store/Flat.zip/model.gltf" };
        for ( UInt32 m=0; m<3; ++m )
        {
            IMAGE::TPixelMapPtr sheet;
            ASSERT_TRUE( capture.CaptureContactSheet( mounter, models[ m ], sheet ) );
            ASSERT_TRUE( !sheet.IsNULL() );
            for ( UInt32 tile=0; !sheet.IsNULL() && tile<4; ++tile )
                ASSERT_TRUE( CountModelPixels( sheet, TileSize, tile ) > 150 );
        }
        // the mounts of the workbench are those that were made
        ASSERT_TRUE( 1 == mounter.GetMountCount() );
        mounter.UnmountAll();
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().UnmountAll();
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
}

/*-------------------------------------------------------------------------*/

static void
TestTextureView( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture view: a PNG and a DDS of the mounts give an image with the size, the format and the memory of the file, the compressed one decoded" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "textures" );
        ASSERT_TRUE( WriteTestPng( dir + "/pic.png", 8, 4 ) );
        ASSERT_TRUE( WriteTestDds( dir + "/block.dds", 8, 8, 0xF800 ) );
        ASSERT_TRUE( WriteTestFile( dir + "/broken.png", "this is not a picture" ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avtex", dir ) );

        CTextureView texture;
        ASSERT_TRUE( texture.Load( "avtex/pic.png" ) && texture.IsLoaded() );
        const CTextureView::SInfo& info = texture.GetInfo();
        ASSERT_TRUE( 8 == info.width && 4 == info.height && 1 == info.depth && 1 == info.faces && 1 == info.mipLevels );
        ASSERT_TRUE( 8 * 4 * 4 == info.memoryBytes && !info.isCompressed && info.hasAlpha && info.displayable && !info.isCube );
        ASSERT_TRUE( !info.formatName.IsNULLOrEmpty() );
        IMAGE::CImage* image = texture.GetImage();
        ASSERT_TRUE( GUCEF_NULL != image && 1 == image->GetFrameCount() );
        IMAGE::TPixelMapPtr pixels = texture.GetFirstPixelMap();
        ASSERT_TRUE( !pixels.IsNULL() && 8 == pixels->GetWidthInPixels() && 4 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( PixelIs( pixels, 0, 0, 255, 0, 0, 0 ) && PixelIs( pixels, 3, 3, 255, 0, 0, 0 ) && PixelIs( pixels, 4, 0, 0, 0, 255, 0 ) && PixelIs( pixels, 7, 3, 0, 0, 255, 0 ) );

        CORE::CDataNode data;
        texture.WriteInspectorData( data );
        const CORE::CDataNode* node = data.FindChild( "Picture" );
        ASSERT_TRUE( GUCEF_NULL != node && "8" == node->GetAttributeValue( "Width" ).AsString() && "4" == node->GetAttributeValue( "Height" ).AsString() && "128 B" == node->GetAttributeValue( "Memory" ).AsString() );

        // the compressed picture is a block of eight red pixels in two blocks across and two down
        ASSERT_TRUE( texture.Load( "avtex/block.dds" ) );
        ASSERT_TRUE( 8 == texture.GetInfo().width && 8 == texture.GetInfo().height && texture.GetInfo().isCompressed && texture.GetInfo().displayable );
        ASSERT_TRUE( CORE::CString( "PF_DXT1" ) == texture.GetInfo().formatName );
        ASSERT_TRUE( 4 * 8 == texture.GetInfo().memoryBytes );
        pixels = texture.GetFirstPixelMap();
        ASSERT_TRUE( !pixels.IsNULL() && PixelIs( pixels, 0, 0, 255, 0, 0, 0 ) && PixelIs( pixels, 7, 7, 255, 0, 0, 0 ) );

        // what no codec reads is refused with a note, and a file that is not there
        ASSERT_FALSE( texture.Load( "avtex/broken.png" ) );
        ASSERT_FALSE( texture.IsLoaded() || GUCEF_NULL != texture.GetImage() );
        ASSERT_FALSE( texture.Load( "avtex/nothing.png" ) );

        // the picture as a thumbnail through the capture path: fitted in the square
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        IMAGE::TPixelMapPtr thumbnail;
        ASSERT_TRUE( capture.CaptureThumbnail( mounter, "avtex/pic.png", 32, thumbnail ) );
        ASSERT_TRUE( !thumbnail.IsNULL() && 32 == thumbnail->GetWidthInPixels() && 16 == thumbnail->GetHeightInPixels() );
        ASSERT_TRUE( PixelIs( thumbnail, 3, 8, 255, 0, 0, 4 ) && PixelIs( thumbnail, 28, 8, 0, 0, 255, 4 ) );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureContactSheet( mounter, "avtex/pic.png", sheet ) && CAssetCapture::GetSheetSize( TileSize ) == sheet->GetWidthInPixels() );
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
}

/*-------------------------------------------------------------------------*/

static void
TestMaterialView( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material view: the materials of a script are found, one is shown on a sphere, its values are in the inspector data and edits reach the material" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "materials" );
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/test.material", BuildTestMaterialScript() ) );
        ASSERT_TRUE( WriteTestPng( dir + "/checker.png", 8, 8 ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avmat", dir ) );

        // the names the script defines, with a parent and in quotes
        CORE::CString::StringVector names;
        CMaterialView::ParseMaterialNames( BuildTestMaterialScript(), names );
        ASSERT_TRUE( 2 == names.size() && "TestRed" == names[ 0 ] && "TestTextured" == names[ 1 ] );
        CMaterialView::ParseMaterialNames( "// nothing\nmaterial   Spaced   {\n}\n  material \"Two Words\"\n{\n}\nmaterials x\n", names );
        ASSERT_TRUE( 2 == names.size() && "Spaced" == names[ 0 ] && "Two Words" == names[ 1 ] );

        // a Wavefront material library: a script per newmtl; a picture that is not there is left out
        const CORE::CString library = "# made by hand\r\nnewmtl Blue\r\nKd 0 0 1\r\nKa 0 0 0.2\r\nNs 12\r\nmap_Kd checker.png\r\n"
                                      "newmtl Gone\nKd 1 0 0\nd 0.5\nmap_Kd nothere.png\n";
        CORE::CString::StringVector pictures;
        CMaterialView::ListWavefrontTextures( library, "scripts/", pictures );
        ASSERT_TRUE( 2 == pictures.size() && "scripts/checker.png" == pictures[ 0 ] && "scripts/nothere.png" == pictures[ 1 ] );
        CORE::CString::StringSet present;
        present.insert( pictures[ 0 ] );
        CORE::CString script;
        ASSERT_TRUE( CMaterialView::TranslateWavefrontLibrary( library, "scripts/crate.mtl", "scripts/", &present, script ) );
        CMaterialView::ParseMaterialNames( script, names );
        ASSERT_TRUE( 2 == names.size() && "scripts/crate.mtl/Blue" == names[ 0 ] && "scripts/crate.mtl/Gone" == names[ 1 ] );
        ASSERT_TRUE( script.HasSubstr( "scripts/checker.png", true ) >= 0 && script.HasSubstr( "nothere", true ) < 0 );
        CORE::CString unused;
        ASSERT_FALSE( CMaterialView::TranslateWavefrontLibrary( "# nothing\n", "x.mtl", CORE::CString::Empty, GUCEF_NULL, unused ) );
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/crate.mtl", "newmtl Blue\nKd 0 0 1\nKa 0 0 0.2\nNs 12\n" ) );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CMaterialView view( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avmat/scripts/test.material", relative );
        ASSERT_TRUE( view.LoadScript( group, relative ) );
        ASSERT_TRUE( 2 == view.GetMaterialNames().size() && "TestRed" == view.GetSelectedMaterial() );
        ASSERT_TRUE( view.GetPreview().IsLoaded() && "TestRed" == view.GetPreview().GetSubMeshMaterial( 0 ) );

        CORE::CDataNode data;
        view.WriteInspectorData( data );
        const CORE::CDataNode* pass = data.FindChild( "Pass" );
        ASSERT_TRUE( GUCEF_NULL != pass );
        if ( GUCEF_NULL != pass )
        {
            ASSERT_TRUE( "255,0,0,255" == pass->GetAttributeValue( "Diffuse" ).AsString() );
            ASSERT_TRUE( "51,0,0,255" == pass->GetAttributeValue( "Ambient" ).AsString() );
            ASSERT_TRUE( "true" == pass->GetAttributeValue( "Lighting" ).AsString() );
            ASSERT_TRUE( "12.5" == pass->GetAttributeValue( "Shininess" ).AsString() );
        }
        GUI::CPropertyInspectorForm::TDescriptorMap descriptors;
        view.GetInspectorDescriptors( descriptors );
        ASSERT_TRUE( descriptors.find( "Pass@Diffuse" ) != descriptors.end() && GUI::CPropertyRowDescriptor::VALUETYPE_COLOUR == descriptors[ "Pass@Diffuse" ].type );

        // the sphere in red, lit; then green after the edit
        IMAGE::TPixelMapPtr picture;
        COrbitController controller;
        view.GetPreview().FrameInController( controller );
        OgreStageOf( capture ).ApplyController( controller );
        ASSERT_TRUE( capture.RenderStage( picture ) );
        UInt8 rgba[ 4 ];
        GetPixel( picture, (Int32) picture->GetWidthInPixels() / 2, (Int32) picture->GetHeightInPixels() / 2, rgba );
        ASSERT_TRUE( rgba[ 0 ] > 60 && rgba[ 1 ] < rgba[ 0 ] / 3 && rgba[ 2 ] < rgba[ 0 ] / 3 );
        ASSERT_TRUE( view.ApplyProperty( "Pass@Diffuse", "0,255,0,255" ) );
        ASSERT_TRUE( view.ApplyProperty( "Pass@Ambient", "0,0,0,255" ) );
        ASSERT_TRUE( capture.RenderStage( picture ) );
        GetPixel( picture, (Int32) picture->GetWidthInPixels() / 2, (Int32) picture->GetHeightInPixels() / 2, rgba );
        ASSERT_TRUE( rgba[ 1 ] > 60 && rgba[ 0 ] < rgba[ 1 ] / 3 && rgba[ 2 ] < rgba[ 1 ] / 3 );
        DumpPicture( picture, "material_sphere_" + CORE::CString( GetTestRenderer() ) );
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( "TestRed", group.STL_String() );
        ASSERT_TRUE( (bool) material && fabsf( material->getTechnique( 0 )->getPass( 0 )->getDiffuse().g - 1.0f ) < 1e-3f );
        ASSERT_TRUE( view.ApplyProperty( "Pass@Lighting", "false" ) && !material->getTechnique( 0 )->getPass( 0 )->getLightingEnabled() );
        ASSERT_TRUE( view.ApplyProperty( "Pass@Shininess", "64" ) && fabsf( material->getTechnique( 0 )->getPass( 0 )->getShininess() - 64.0f ) < 1e-3f );
        ASSERT_TRUE( view.ApplyProperty( "Pass@Culling", "Clockwise" ) && Ogre::CULL_CLOCKWISE == material->getTechnique( 0 )->getPass( 0 )->getCullingMode() );
        ASSERT_FALSE( view.ApplyProperty( "Pass@Nothing", "1" ) );

        // the other shapes, and the material that has a texture slot
        view.SetShape( CMaterialView::SHAPE_CUBE );
        ASSERT_TRUE( CMaterialView::SHAPE_CUBE == view.GetShape() && view.GetPreview().IsLoaded() && "TestRed" == view.GetPreview().GetSubMeshMaterial( 0 ) );
        view.SetShape( CMaterialView::SHAPE_PLANE );
        ASSERT_TRUE( view.GetPreview().IsLoaded() );
        ASSERT_TRUE( view.ShowMaterial( "TestTextured", group ) );
        view.WriteInspectorData( data = CORE::CDataNode() );
        const CORE::CDataNode* textures = data.FindChild( "Textures" );
        ASSERT_TRUE( GUCEF_NULL != textures && "checker.png" == textures->FindChild( "Slot0" )->GetAttributeValue( "Texture" ).AsString() );
        ASSERT_FALSE( view.ShowMaterial( "NoSuchMaterial", group ) );
        ASSERT_FALSE( view.LoadScript( group, "scripts/nothing.material" ) );

        // the capture path shows the material too
        IMAGE::TPixelMapPtr thumbnail;
        ASSERT_TRUE( capture.CaptureThumbnail( mounter, "avmat/scripts/test.material", 64, thumbnail ) && 64 == thumbnail->GetWidthInPixels() );

        // a .mtl is a material asset of its own: its materials are shown on the preview shape, also read a second time
        for ( UInt32 pass2=0; pass2<2; ++pass2 )
        {
            const CORE::CString mtlGroup = mounter.GetResourceGroup( "avmat/scripts/crate.mtl", relative );
            ASSERT_TRUE( view.LoadScript( mtlGroup, relative ) );
            ASSERT_TRUE( 1 == view.GetMaterialNames().size() && relative + "/Blue" == view.GetSelectedMaterial() && view.GetPreview().IsLoaded() );
            view.GetPreview().FrameInController( controller );
            OgreStageOf( capture ).ApplyController( controller );
            ASSERT_TRUE( capture.RenderStage( picture ) );
        }
        view.WriteInspectorData( data = CORE::CDataNode() );
        const CORE::CDataNode* blue = data.FindChild( "Pass" );
        ASSERT_TRUE( GUCEF_NULL != blue && "0,0,255,255" == blue->GetAttributeValue( "Diffuse" ).AsString() );
        // the capture brings its own preview to the stage: the one of this view leaves it
        view.Unload();
        thumbnail.Unlink();
        const bool captured = capture.CaptureThumbnail( mounter, "avmat/scripts/crate.mtl", 64, thumbnail ) && !thumbnail.IsNULL() && 64 == thumbnail->GetWidthInPixels();
        ASSERT_TRUE( captured );
        if ( captured )
        {
            UInt8 blueRgba[ 4 ];
            GetPixel( thumbnail, 32, 32, blueRgba );
            ASSERT_TRUE( blueRgba[ 2 ] > 40 && blueRgba[ 0 ] < blueRgba[ 2 ] / 2 && blueRgba[ 1 ] < blueRgba[ 2 ] / 2 );
        }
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
}

/*-------------------------------------------------------------------------*/

static void
TestSceneView( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene view: a DotScene file loads, its node tree is listed as folders and files, a selection is drawn and described" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "scene" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        ASSERT_TRUE( WriteTestFile( dir + "/level/test.scene", BuildTestScene( "model.gltf" ) ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avscene", dir ) );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avscene/level/test.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 4 == scene.GetNodeCount() && 2 == scene.GetObjectCount() );

        // the tree
        CORE::TFileSystemAccessPtr tree = scene.GetFileSystem();
        CORE::TFileSystemIteratorPtr iterator;
        CORE::CFileSystemEntryListIterator::TEntryVector entries;
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == tree->TryGetFileSystemIterator( "/", iterator ) && CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, "/", entries ) );
        ASSERT_TRUE( 2 == entries.size() && HasName( entries, "Parent", true ) && HasName( entries, "Lamp", true ) );
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == tree->TryGetFileSystemIterator( "/Parent", iterator ) && CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, "/Parent", entries ) );
        ASSERT_TRUE( 2 == entries.size() && HasName( entries, "Child", true ) && HasName( entries, "Sibling", true ) );
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == tree->TryGetFileSystemIterator( "/Parent/Child", iterator ) && CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, "/Parent/Child", entries ) );
        ASSERT_TRUE( 1 == entries.size() && HasName( entries, "TheCube.entity", false ) );
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == tree->TryGetFileSystemIterator( "/Lamp", iterator ) && CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, "/Lamp", entries ) );
        ASSERT_TRUE( 1 == entries.size() && HasName( entries, "LampLight.light", false ) );

        // the selection: a node, an object, and what is not there
        COgreWorkbenchStage& stage = OgreStageOf( capture );
        ASSERT_TRUE( scene.Select( "/Parent/Child" ) && "/Parent/Child" == scene.GetSelectedPath() );
        ASSERT_TRUE( stage.GetLineObject( "Selection" )->getNumSections() > 0 );
        CORE::CDataNode data;
        scene.WriteInspectorData( data );
        const CORE::CDataNode* node = data.FindChild( "Node" );
        ASSERT_TRUE( GUCEF_NULL != node && "Child" == node->GetAttributeValue( "Name" ).AsString() && "0, 5, 0" == node->GetAttributeValue( "Position" ).AsString() );
        // the world position has the scale and the position of the parent in it
        ASSERT_TRUE( "1, 12, 3" == node->GetAttributeValue( "WorldPosition" ).AsString() );
        ASSERT_TRUE( scene.Select( "/Parent/Child/TheCube.entity" ) );
        scene.WriteInspectorData( data = CORE::CDataNode() );
        const CORE::CDataNode* object = data.FindChild( "Object" );
        ASSERT_TRUE( GUCEF_NULL != object && "entity" == object->GetAttributeValue( "Kind" ).AsString() && "model.gltf" == object->GetAttributeValue( "Mesh" ).AsString() && "2" == object->GetAttributeValue( "Submeshes" ).AsString() );
        ASSERT_TRUE( scene.Select( "/Lamp/LampLight.light" ) );
        scene.WriteInspectorData( data = CORE::CDataNode() );
        ASSERT_TRUE( "point" == data.FindChild( "Object" )->GetAttributeValue( "LightType" ).AsString() );
        ASSERT_TRUE( scene.Select( "/" ) );
        ASSERT_FALSE( scene.Select( "/Parent/Nothing" ) );
        ASSERT_FALSE( scene.Select( "/Parent/Child/Nothing.entity" ) );

        // the scene frames in the controller and is drawn
        COrbitController::SVector3 center;
        Float32 radius = 0.0f;
        scene.GetBoundingSphere( center, radius );
        ASSERT_TRUE( radius > 0.5f );
        COrbitController controller;
        controller.SetBounds( center, radius );
        OgreStageOf( capture ).ApplyController( controller );
        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( capture.RenderStage( picture ) );
        DumpPicture( picture, "scene_" + CORE::CString( GetTestRenderer() ) );

        // the whole scene is one asset of the capture
        IMAGE::TPixelMapPtr sheet;
        scene.Unload();
        ASSERT_FALSE( scene.IsLoaded() );
        ASSERT_TRUE( capture.CaptureContactSheet( mounter, "avscene/level/test.scene", sheet ) );

        // a scene file that is not one
        ASSERT_TRUE( WriteTestFile( dir + "/level/bad.scene", "<scene><nodes><node" ) );
        ASSERT_FALSE( scene.Load( group, "level/bad.scene" ) );
        ASSERT_FALSE( scene.Load( group, "level/missing.scene" ) );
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
}

/*-------------------------------------------------------------------------*/

static void
TestThumbnails( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Thumbnails: answered later, from the cache when the content is the same, rendered again when it changed, none for what is no asset" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "thumbs" );
        // a cache folder that is not there yet, two levels deep: the provider makes it
        const CORE::CString cacheDir = MakeCleanTestDir( "thumbs_cache" ) + "/nested/cache";
        ASSERT_FALSE( CORE::DirExists( cacheDir ) );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        ASSERT_TRUE( WriteTestFile( dir + "/notes.txt", "not an asset" ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avthumb", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );

        CThumbnailProvider provider( mounter, capture );
        provider.SetCacheFolder( cacheDir );
        ASSERT_TRUE( CORE::DirExists( cacheDir ) );
        CThumbnailRecorder recorder( &provider, GUI::CIThumbnailProvider::ThumbnailReadyEvent );

        // the name of a cache file has the content, the version of the workbench and the size
        ASSERT_TRUE( CORE::CString( "abc_v" ) + CORE::UInt32ToString( CThumbnailProvider::GetWorkbenchVersion() ) + "_64.png" == CThumbnailProvider::MakeCacheFileName( "abc", 64 ) );
        // the target "ogre" and no target leave the name as it is, another target is part of it
        ASSERT_TRUE( CThumbnailProvider::MakeCacheFileName( "abc", 64 ) == CThumbnailProvider::MakeCacheFileName( "abc", 64, "ogre" ) );
        ASSERT_TRUE( CThumbnailProvider::MakeCacheFileName( "abc", 64 ) == CThumbnailProvider::MakeCacheFileName( "abc", 64, CORE::CString::Empty ) );
        ASSERT_TRUE( CORE::CString( "abc_ogrenext_v" ) + CORE::UInt32ToString( CThumbnailProvider::GetWorkbenchVersion() ) + "_64.png" == CThumbnailProvider::MakeCacheFileName( "abc", 64, "OgreNext" ) );
        // the hash is the SHA-256 of the file
        const CORE::CString hash = CThumbnailProvider::HashContent( "/avthumb/model.gltf" );
        ASSERT_TRUE( 64 == hash.Length() && hash == HashOfNativeFile( dir + "/model.gltf" ) );
        ASSERT_TRUE( CThumbnailProvider::HashContent( "/avthumb/missing.gltf" ).IsNULLOrEmpty() );

        // a request does not answer: the answer comes when the application gives the provider its turn
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        ASSERT_TRUE( 1 == provider.GetQueuedCount() && 0 == recorder.count );
        ASSERT_TRUE( 1 == provider.Update( 100 ) );
        ASSERT_TRUE( 1 == recorder.count && "/avthumb/model.gltf" == recorder.lastPath && 64 == recorder.lastSize && recorder.lastHadPixels );
        ASSERT_TRUE( 1 == provider.GetRenderCount() && 0 == provider.GetCacheHitCount() && 0 == provider.GetQueuedCount() );
        const CORE::CString cacheFile = CORE::CombinePath( cacheDir, CThumbnailProvider::MakeCacheFileName( hash, 64 ) );
        ASSERT_TRUE( CORE::FileExists( cacheFile ) );

        // the same content again: the cache serves it, nothing is rendered
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) );
        ASSERT_TRUE( 2 == recorder.count && recorder.lastHadPixels );
        ASSERT_TRUE( 1 == provider.GetRenderCount() && 1 == provider.GetCacheHitCount() );

        // a cache file that is no picture is not trusted: the thumbnail is made again
        ASSERT_TRUE( WriteTestFile( cacheFile, "garbage" ) );
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) && recorder.lastHadPixels );
        ASSERT_TRUE( 2 == provider.GetRenderCount() && 1 == provider.GetCacheHitCount() );

        // another size is another thumbnail
        provider.RequestThumbnail( "/avthumb/model.gltf", 32 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) && 32 == recorder.lastSize );
        ASSERT_TRUE( 3 == provider.GetRenderCount() );

        // changed content has another hash and is rendered again
        const UInt32 filesBefore = CountFiles( cacheDir, ".png" );
        ASSERT_TRUE( WriteTestFile( dir + "/model.gltf", BuildTestGltf() + "\n\n" ) );
        ASSERT_TRUE( CThumbnailProvider::HashContent( "/avthumb/model.gltf" ) != hash );
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) && recorder.lastHadPixels );
        ASSERT_TRUE( 4 == provider.GetRenderCount() && 1 == provider.GetCacheHitCount() );
        ASSERT_TRUE( CountFiles( cacheDir, ".png" ) == filesBefore + 1 );

        // a picture is a thumbnail too; a text file and a file that is not there are answered with no picture, at once
        provider.RequestThumbnail( "/avthumb/checker.png", 32 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) && recorder.lastHadPixels );
        const UInt32 renders = provider.GetRenderCount();
        provider.RequestThumbnail( "/avthumb/notes.txt", 64 );
        provider.RequestThumbnail( "/avthumb/missing.fbx", 64 );
        ASSERT_TRUE( 2 == provider.GetQueuedCount() );
        const UInt32 failures = provider.GetFailureCount();
        // both are answered in one turn: the text file at once, the file that is not there after a try at a render
        ASSERT_TRUE( 2 == provider.Update( 100 ) && !recorder.lastHadPixels && "/avthumb/missing.fbx" == recorder.lastPath );
        ASSERT_TRUE( renders == provider.GetRenderCount() && failures + 1 == provider.GetFailureCount() );

        // a cancelled request is not answered
        const UInt32 answered = recorder.count;
        provider.RequestThumbnail( "/avthumb/model.gltf", 48 );
        provider.CancelThumbnail( "/avthumb/model.gltf", 48 );
        ASSERT_TRUE( 0 == provider.GetQueuedCount() && 0 == provider.Update( 100 ) && answered == recorder.count );

        // without a cache folder everything is rendered
        provider.SetCacheFolder( CORE::CString::Empty );
        provider.RequestThumbnail( "/avthumb/model.gltf", 64 );
        ASSERT_TRUE( 1 == provider.Update( 100 ) && recorder.lastHadPixels );
        ASSERT_TRUE( 1 == provider.GetCacheHitCount() );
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
}

/*-------------------------------------------------------------------------*/

namespace {

/** Appends a 32 bit value, little endian as the binary STL format has it */
void
AppendUInt32( CORE::CDynamicBuffer& buffer, UInt32 value )
{
    const UInt8 bytes[ 4 ] = { (UInt8) ( value & 0xFF ), (UInt8) ( ( value >> 8 ) & 0xFF ), (UInt8) ( ( value >> 16 ) & 0xFF ), (UInt8) ( ( value >> 24 ) & 0xFF ) };
    buffer.Append( bytes, 4 );
}

void
AppendFloat32( CORE::CDynamicBuffer& buffer, Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, 4 );
    AppendUInt32( buffer, bits );
}

/** A binary STL of a box from 'low' to 'high', two triangles a side: 12 triangles, 3 vertices each */
bool
WriteBinaryStlBox( const CORE::CString& path, const Float32 low[ 3 ], const Float32 high[ 3 ] )
{
    // the corners by bits: bit 0 picks x, bit 1 y, bit 2 z; each side as two triangles of corner indices
    static const UInt32 sides[ 12 ][ 3 ] =
    {
        { 0, 2, 1 }, { 1, 2, 3 }, { 4, 5, 6 }, { 5, 7, 6 },     // z low, z high
        { 0, 1, 4 }, { 1, 5, 4 }, { 2, 6, 3 }, { 3, 6, 7 },     // y low, y high
        { 0, 4, 2 }, { 2, 4, 6 }, { 1, 3, 5 }, { 3, 7, 5 }      // x low, x high
    };
    CORE::CDynamicBuffer buffer;
    const UInt8 header[ 80 ] = { 0 };
    buffer.Append( header, 80 );
    AppendUInt32( buffer, 12 );
    for ( UInt32 t=0; t<12; ++t )
    {
        for ( UInt32 n=0; n<3; ++n )
            AppendFloat32( buffer, 0.0f );      // the reader makes the normals
        for ( UInt32 v=0; v<3; ++v )
        {
            const UInt32 corner = sides[ t ][ v ];
            AppendFloat32( buffer, ( corner & 1 ) ? high[ 0 ] : low[ 0 ] );
            AppendFloat32( buffer, ( corner & 2 ) ? high[ 1 ] : low[ 1 ] );
            AppendFloat32( buffer, ( corner & 4 ) ? high[ 2 ] : low[ 2 ] );
        }
        const UInt8 attributes[ 2 ] = { 0, 0 };
        buffer.Append( attributes, 2 );
    }
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    return buffer.GetDataSize() == file.Write( buffer.GetBufferPtr(), 1, buffer.GetDataSize() );
}

bool
AddTextEntry( VFS::CIArchiveWriter& writer, const CORE::CString& name, const CORE::CString& text )
{
    CORE::CDynamicBuffer content;
    content.CopyFrom( text.Length(), text.C_String() );
    CORE::CDynamicBufferAccess access( content );
    VFS::CArchiveWriterEntrySettings settings;
    return writer.AddFile( name, access, settings );
}

/** A 3MF package with one object: a tetrahedron 10 wide and 20 high along Z, standing at the origin */
bool
Write3mfTetrahedron( const CORE::CString& path )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CFileAccess output( path, "wb" );
    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() || !writer->Open( output ) )
        return false;
    const bool written =
        AddTextEntry( *writer, "[Content_Types].xml",
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
            "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
            "<Default Extension=\"model\" ContentType=\"application/vnd.ms-package.3dmanufacturing-3dmodel+xml\"/></Types>\n" ) &&
        AddTextEntry( *writer, "_rels/.rels",
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
            "<Relationship Target=\"/3D/3dmodel.model\" Id=\"rel0\" Type=\"http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel\"/>"
            "</Relationships>\n" ) &&
        AddTextEntry( *writer, "3D/3dmodel.model",
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<model unit=\"millimeter\" xml:lang=\"en-US\" xmlns=\"http://schemas.microsoft.com/3dmanufacturing/core/2015/02\">"
            "<resources><object id=\"1\" type=\"model\"><mesh>"
            "<vertices><vertex x=\"0\" y=\"0\" z=\"0\"/><vertex x=\"10\" y=\"0\" z=\"0\"/><vertex x=\"0\" y=\"10\" z=\"0\"/><vertex x=\"0\" y=\"0\" z=\"20\"/></vertices>"
            "<triangles><triangle v1=\"0\" v2=\"2\" v3=\"1\"/><triangle v1=\"0\" v2=\"1\" v3=\"3\"/><triangle v1=\"1\" v2=\"2\" v3=\"3\"/><triangle v1=\"0\" v2=\"3\" v3=\"2\"/></triangles>"
            "</mesh></object></resources><build><item objectid=\"1\"/></build></model>\n" );
    return writer->Close() && written;
}

bool
Near( Float32 a, Float32 b )
{
    return fabsf( a - b ) < 1e-3f;
}

bool
CenterIs( const CModelView& model, Float32 x, Float32 y, Float32 z )
{
    COrbitController::SVector3 center;
    Float32 radius = 0.0f;
    model.GetBoundingSphere( center, radius );
    return Near( center.x, x ) && Near( center.y, y ) && Near( center.z, z );
}

}

/*-------------------------------------------------------------------------*/

void
TestPrintFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Print formats: the extensions of 3D printing files in any case are known, the others are not" )
    try
    {
        ASSERT_TRUE( CModelView::IsPrintFormat( "stl" ) && CModelView::IsPrintFormat( "STL" ) && CModelView::IsPrintFormat( "3mf" ) && CModelView::IsPrintFormat( "Amf" ) );
        ASSERT_FALSE( CModelView::IsPrintFormat( "fbx" ) || CModelView::IsPrintFormat( "obj" ) || CModelView::IsPrintFormat( "" ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Print formats: a binary STL, an ASCII STL with an upper case extension and a 3MF stand Z up on the grid; the settings turn and move them back; a broken file does not load" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "print" );
        // a box 20 wide (x), 10 deep (y) and 30 high (z), on a build plate at 100, 50
        const Float32 low[ 3 ] = { 100.0f, 50.0f, 0.0f };
        const Float32 high[ 3 ] = { 120.0f, 60.0f, 30.0f };
        ASSERT_TRUE( WriteBinaryStlBox( dir + "/box.stl", low, high ) );
        ASSERT_TRUE( WriteTestFile( dir + "/TRI.STL", "solid tri\nfacet normal 0 0 1\n outer loop\n  vertex 0 0 0\n  vertex 10 0 0\n  vertex 0 10 0\n endloop\nendfacet\nendsolid tri\n" ) );
        ASSERT_TRUE( Write3mfTetrahedron( dir + "/tetra.3mf" ) );
        ASSERT_TRUE( WriteTestFile( dir + "/broken.stl", "not a model" ) );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avprint", dir ) );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        COgreWorkbenchStage& stage = OgreStageOf( capture );
        CModelView model( stage );
        CORE::CString relative;

        // the binary STL: three vertices a triangle, Z up and on the grid: its middle over the origin, its foot on the ground
        CORE::CString group = mounter.GetResourceGroup( "/avprint/box.stl", relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_TRUE( 12 == model.GetStatistics().triangleCount && 36 == model.GetStatistics().vertexCount );
        ASSERT_TRUE( CModelView::UPAXIS_AUTOMATIC == model.GetUpAxis() && CModelView::UPAXIS_Z == model.GetEffectiveUpAxis() );
        ASSERT_TRUE( CModelView::PLACEMENT_ON_GRID == model.GetEffectivePlacement() );
        ASSERT_TRUE( CenterIs( model, 0.0f, 15.0f, 0.0f ) );
        // the content node turns the file's Z into Y: the top of the box is 30 up
        const Ogre::Vector3 top = stage.GetContentNode()->_getFullTransform() * Ogre::Vector3( 110.0f, 55.0f, 30.0f );
        ASSERT_TRUE( Near( top.x, 0.0f ) && Near( top.y, 30.0f ) && Near( top.z, 0.0f ) );

        // the size in the inspector is that of the file: 20 x 10 x 30, and the view says how the model stands
        CORE::CDataNode data;
        model.WriteInspectorData( data );
        const CORE::CDataNode* bounds = data.FindChild( "Bounds" );
        const CORE::CDataNode* view = data.FindChild( "View" );
        ASSERT_TRUE( GUCEF_NULL != bounds && GUCEF_NULL != view );
        if ( GUCEF_NULL != bounds && GUCEF_NULL != view )
        {
            const CORE::CString expected = GUI::CPropertyRowDescriptor::NumberToText( 20.0, 3 ) + " x " + GUI::CPropertyRowDescriptor::NumberToText( 10.0, 3 )
                                           + " x " + GUI::CPropertyRowDescriptor::NumberToText( 30.0, 3 );
            ASSERT_TRUE( expected == bounds->GetAttributeValue( "Size" ).AsString() );
            ASSERT_TRUE( CORE::CString( CModelView::GetUpAxisName( CModelView::UPAXIS_Z ) ) == view->GetAttributeValue( "UpAxis" ).AsString() );
            ASSERT_TRUE( CORE::CString( CModelView::GetPlacementName( CModelView::PLACEMENT_ON_GRID ) ) == view->GetAttributeValue( "Placement" ).AsString() );
        }

        // the settings: Y up as authored is the file as it is, Z up as authored turns it about X only
        model.SetUpAxis( CModelView::UPAXIS_Y );
        model.SetPlacement( CModelView::PLACEMENT_AS_AUTHORED );
        ASSERT_TRUE( CenterIs( model, 110.0f, 55.0f, 15.0f ) );
        ASSERT_TRUE( stage.GetContentNode()->getOrientation() == Ogre::Quaternion::IDENTITY && stage.GetContentNode()->getPosition() == Ogre::Vector3::ZERO );
        model.SetUpAxis( CModelView::UPAXIS_Z );
        ASSERT_TRUE( CenterIs( model, 110.0f, 15.0f, -55.0f ) );
        // Y up on the grid: the file's lowest Y on the ground
        model.SetUpAxis( CModelView::UPAXIS_Y );
        model.SetPlacement( CModelView::PLACEMENT_ON_GRID );
        ASSERT_TRUE( CenterIs( model, 0.0f, 5.0f, 0.0f ) );
        model.SetUpAxis( CModelView::UPAXIS_AUTOMATIC );
        model.SetPlacement( CModelView::PLACEMENT_AUTOMATIC );

        // the ASCII STL of the upper case name: a flat triangle that lies on the ground
        group = mounter.GetResourceGroup( "/avprint/TRI.STL", relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_TRUE( 1 == model.GetStatistics().triangleCount && CModelView::UPAXIS_Z == model.GetEffectiveUpAxis() );
        ASSERT_TRUE( CenterIs( model, 0.0f, 0.0f, 0.0f ) );

        // the 3MF, a zip that the reader seeks in from its end: four triangles, 20 high
        group = mounter.GetResourceGroup( "/avprint/tetra.3mf", relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_TRUE( 4 == model.GetStatistics().triangleCount && CModelView::UPAXIS_Z == model.GetEffectiveUpAxis() );
        ASSERT_TRUE( CenterIs( model, 0.0f, 10.0f, 0.0f ) );

        // a glTF is shown as authored and Y up, from the coordinates of the stage
        group = mounter.GetResourceGroup( "/avprint/model.gltf", relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_TRUE( CModelView::UPAXIS_Y == model.GetEffectiveUpAxis() && CModelView::PLACEMENT_AS_AUTHORED == model.GetEffectivePlacement() );
        ASSERT_TRUE( stage.GetContentNode()->getOrientation() == Ogre::Quaternion::IDENTITY && stage.GetContentNode()->getPosition() == Ogre::Vector3::ZERO );

        // a file the importer cannot read is a failure, not an empty model, and leaves the stage as it was
        group = mounter.GetResourceGroup( "/avprint/broken.stl", relative );
        ASSERT_FALSE( model.LoadMesh( group, relative ) );
        ASSERT_FALSE( model.IsLoaded() );
        ASSERT_TRUE( stage.GetContentNode()->getOrientation() == Ogre::Quaternion::IDENTITY && stage.GetContentNode()->getPosition() == Ogre::Vector3::ZERO );

        // a Z up model that is let go of leaves the stage in its own coordinates
        group = mounter.GetResourceGroup( "/avprint/box.stl", relative );
        ASSERT_TRUE( model.LoadMesh( group, relative ) );
        ASSERT_FALSE( stage.GetContentNode()->getOrientation() == Ogre::Quaternion::IDENTITY );
        model.Unload();
        ASSERT_TRUE( stage.GetContentNode()->getOrientation() == Ogre::Quaternion::IDENTITY && stage.GetContentNode()->getPosition() == Ogre::Vector3::ZERO );

        // the contact sheet of the box: the middle of the front view is the box, lit (its file has zero normals, which the reader
        // makes from the facets: with zero normals it would be black)
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( capture.CaptureContactSheet( mounter, "/avprint/box.stl", sheet ) );
        DumpPicture( sheet, "print_box_" + CORE::CString( GetTestRenderer() ) );
        UInt32 originX = 0, originY = 0;
        CAssetCapture::GetTileOrigin( TileSize, 0, originX, originY );
        UInt8 middle[ 4 ];
        GetPixel( sheet, (Int32) ( originX + TileSize / 2 ), (Int32) ( originY + TileSize / 2 ), middle );
        ASSERT_TRUE( (UInt32) middle[ 0 ] + middle[ 1 ] + middle[ 2 ] > 3 * 90 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestModelShownTwice( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Model view: a skinned model that is shown gets a thumbnail and a second view of its own, and is loaded again afterwards: its mesh and skeleton stay those of the view that shows it" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltfshared" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltfshared", dir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "/avgltfshared/model.gltf", relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() );

        // the main view shows the model
        COgreWorkbenchStage mainStage( "SharedMain" );
        ASSERT_TRUE( mainStage.Initialize( 160, 120 ) );
        CModelView main( mainStage );
        ASSERT_TRUE( main.LoadMesh( group, relative ) );
        ASSERT_TRUE( main.GetStatistics().hasSkeleton );
        const Ogre::MeshPtr shown = COgreStageModel::From( &main.GetStageModel() )->GetMesh();
        const Ogre::String skeletonName = shown->getSkeletonName();
        ASSERT_TRUE( !skeletonName.empty() && Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, group.STL_String() ) );

        // the thumbnail of the same file is drawn on the stage of the capture, with a view of its own
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.CaptureThumbnail( mounter, "/avgltfshared/model.gltf", 64, pixels ) && !pixels.IsNULL() );

        // the main view still shows its mesh: the mesh and the skeleton are those of the manager, and loaded
        ASSERT_TRUE( main.IsLoaded() && COgreStageModel::From( &main.GetStageModel() )->GetMesh() == shown && shown->isLoaded() );
        ASSERT_TRUE( Ogre::MeshManager::getSingleton().getByName( relative.STL_String(), group.STL_String() ) == shown );
        ASSERT_TRUE( Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, group.STL_String() ) );
        ASSERT_TRUE( GUCEF_NULL != OgreEntityOf( main ) && OgreEntityOf( main )->hasSkeleton() );

        // a second view while the first shows it, which then goes before the second
        {
            CModelView second( OgreStageOf( capture ) );
            ASSERT_TRUE( second.LoadMesh( group, relative ) && second.GetStatistics().boneCount == TestGltfSkeletonBoneCount );
            main.Unload();
            ASSERT_TRUE( second.IsLoaded() && COgreStageModel::From( &second.GetStageModel() )->GetMesh()->isLoaded() );
        }
        ASSERT_FALSE( Ogre::MeshManager::getSingleton().resourceExists( relative.STL_String(), group.STL_String() ) );
        ASSERT_FALSE( Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, group.STL_String() ) );

        // loaded again, by the main view, twice
        ASSERT_TRUE( main.LoadMesh( group, relative ) && main.GetStatistics().hasSkeleton );
        ASSERT_TRUE( main.LoadMesh( group, relative ) && main.GetStatistics().boneCount == TestGltfSkeletonBoneCount );
        main.Unload();
        ASSERT_FALSE( Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, group.STL_String() ) );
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
}

/*-------------------------------------------------------------------------*/

static bool
WriteTreeAsJson( const CORE::CString& path, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( true );
    if ( !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, path, bytes ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( bytes.GetConstBufferPtr(), bytes.GetDataSize(), 1 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The documents that a cooked model has beside its mesh, made for a model that is loaded: a cloth of its first sub mesh that hangs on one
 *  vertex, a groom of one strand on the first joint, and a rig logic whose control "lift" moves that joint up by twice its value
 */
static bool
WriteRigFeatureFiles( const CORE::CString& dir, const CIStageModel& model, const SSubMeshGeometry& geometry )
{GUCEF_TRACE;

    const ANIMATION::TSkeletonDefinitionPtr skeleton = model.GetSkeletonDefinition();
    if ( skeleton.IsNULL() || geometry.normals.size() != geometry.positions.size() )
        return false;
    const CORE::CString joint = skeleton->GetBone( 0 ).name;
    CORE::CString problem;
    CORE::CDataNode clothTree, hairTree, rigTree;

    ANIMATION::CClothDefinition::SContent cloth;
    cloth.name = "cover";
    cloth.renderMesh = "model.gltf";
    cloth.renderSubMeshes.push_back( 0 );
    cloth.boneNames.push_back( joint );
    cloth.influences = 1;
    cloth.simPositions = geometry.positions;
    cloth.simNormals = geometry.normals;
    cloth.simTriangles.assign( geometry.indices.begin(), geometry.indices.end() );
    ANIMATION::CClothDefinition::SWeightMap pin;
    pin.name = "pin";
    for ( UInt32 v=0; v<geometry.vertexCount; ++v )
    {
        cloth.simBones.push_back( 0 );
        cloth.simWeights.push_back( 1.0f );
        cloth.renderToSim.push_back( v );
        pin.values.push_back( v > 0 ? 1.0f : 0.0f );
    }
    cloth.weightMaps.push_back( pin );
    ANIMATION::CClothDefinition::SParameter maxDistance;
    maxDistance.name = "maxDistance";
    maxDistance.low = 0.0f;
    maxDistance.high = 100.0f;
    maxDistance.weightMap = "pin";
    cloth.parameters.push_back( maxDistance );
    ANIMATION::CClothDefinition clothDefinition;
    clothDefinition.SetContent( cloth );

    ANIMATION::CHairStrandsDefinition::SContent hair;
    hair.name = "tuft";
    hair.nodeName = joint;
    ANIMATION::CHairStrandsDefinition::SGroup group;
    group.name = "all";
    group.width = 0.01f;
    group.strandFirstPoint.push_back( 0 );
    group.strandPointCount.push_back( 3 );
    for ( UInt32 i=0; i<3; ++i )
    {
        group.points.push_back( 0.0f ); group.points.push_back( 1.0f + i ); group.points.push_back( 0.0f );
    }
    hair.groups.push_back( group );
    ANIMATION::CHairStrandsDefinition::SLod lod;
    lod.screenSize = 1.0f;
    lod.curveDecimation = 1.0f;
    lod.vertexDecimation = 1.0f;
    lod.thicknessScale = 1.0f;
    lod.visible = true;
    lod.sourceLod = 0;
    hair.lods.push_back( lod );
    ANIMATION::CHairStrandsDefinition hairDefinition;
    hairDefinition.SetContent( hair );

    ANIMATION::CRigLogicDefinition::SContent rig;
    rig.name = "LiftRig";
    rig.lodCount = 1;
    rig.rawControls.push_back( "lift" );
    rig.jointNames.push_back( joint );
    rig.neutralTranslations.assign( 3, 0.0f );
    rig.neutralRotations.assign( 3, 0.0f );
    rig.jointRows = ANIMATION::CRigLogicDefinition::OutputsPerJoint;
    rig.jointColumns = 1;
    ANIMATION::CRigLogicDefinition::SJointGroup joints;
    joints.lods.push_back( 1 );
    joints.inputs.push_back( 0 );
    joints.outputs.push_back( 1 );
    joints.values.push_back( 2.0f );
    joints.joints.push_back( 0 );
    rig.jointGroups.push_back( joints );
    ANIMATION::CRigLogicDefinition rigDefinition;
    rigDefinition.SetContent( rig );

    if ( !clothDefinition.IsValid( problem ) || !hairDefinition.IsValid( problem ) || !rigDefinition.IsValid( problem ) ||
         !clothDefinition.Serialize( clothTree ) || !hairDefinition.Serialize( hairTree ) || !rigDefinition.Serialize( rigTree ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteRigFeatureFiles: " << problem );
        return false;
    }
    return WriteTreeAsJson( dir + "/model_cover.gupcloth.json", clothTree ) && WriteTreeAsJson( dir + "/model_tuft.guphair.json", hairTree ) &&
           WriteTreeAsJson( dir + "/model.guprig.json", rigTree );
}

/*-------------------------------------------------------------------------*/

static void
TestModelRigFeatures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Model view: the cloth, hair and rig logic documents beside a model are found, the cloth falls and takes the place of its sub mesh, a control of the rig logic moves its joint, and each goes with its switch and with the model" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetMounter mounter;
        const CORE::CString plainDir = MakeCleanTestDir( "gltfplain" );
        ASSERT_TRUE( WriteModelFolder( plainDir ) && mounter.Mount( "avgltfplain", plainDir ) );
        const CORE::CString dir = MakeCleanTestDir( "gltfrigfeatures" );
        ASSERT_TRUE( WriteModelFolder( dir ) );

        COgreWorkbenchStage stage( "RigFeatures" );
        ASSERT_TRUE( stage.Initialize( 160, 120 ) );
        CModelView view( stage );
        CORE::CString relative;
        CORE::CString group = mounter.GetResourceGroup( "/avgltfplain/model.gltf", relative );
        ASSERT_TRUE( view.LoadMesh( group, relative ) );
        ASSERT_FALSE( view.GetRigFeatures().Has( CModelRigFeatures::FEATURE_CLOTH ) || view.GetRigFeatures().Has( CModelRigFeatures::FEATURE_HAIR ) || view.GetRigFeatures().Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) );
        SSubMeshGeometry geometry;
        ASSERT_TRUE( view.GetStageModel().ReadSubMesh( 0, geometry ) );
        ASSERT_TRUE( WriteRigFeatureFiles( dir, view.GetStageModel(), geometry ) );
        ASSERT_TRUE( mounter.Mount( "avgltfrigfeatures", dir ) );
        group = mounter.GetResourceGroup( "/avgltfrigfeatures/model.gltf", relative );

        // the model view: all three are there and on
        ASSERT_TRUE( view.LoadMesh( group, relative ) );
        const CModelRigFeatures& features = view.GetRigFeatures();
        ASSERT_TRUE( features.GetProblems().empty() );
        ASSERT_TRUE( features.Has( CModelRigFeatures::FEATURE_CLOTH ) && features.Has( CModelRigFeatures::FEATURE_HAIR ) && features.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) );
        CIStageModel& model = view.GetStageModel();
        ASSERT_TRUE( model.GetDeformedSurface().IsAttached() && geometry.vertexCount == model.GetDeformedSurface().GetVertexCount() );
        ASSERT_TRUE( 3 == features.GetHairPointCount() );

        MATH::CTTransform3D< Float32 > before, after;
        ASSERT_TRUE( model.GetJointTransform( 0, STAGEJOINTSPACE_POSED_MODEL, before ) );
        ASSERT_FALSE( view.SetRigControl( "nothing", 1.0f ) );
        ASSERT_TRUE( view.SetRigControl( "lift", 0.5f ) );
        ASSERT_TRUE( model.GetJointTransform( 0, STAGEJOINTSPACE_POSED_MODEL, after ) && fabsf( after.position.y - before.position.y - 1.0f ) < 0.01f );
        view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC, false );
        ASSERT_TRUE( model.GetJointTransform( 0, STAGEJOINTSPACE_POSED_MODEL, after ) && fabsf( after.position.y - before.position.y ) < 0.01f );
        view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_HAIR, false );
        ASSERT_TRUE( 0 == features.GetHairPointCount() );
        view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_CLOTH, false );
        ASSERT_FALSE( model.GetDeformedSurface().IsAttached() );
        view.Unload();
        ASSERT_FALSE( features.Has( CModelRigFeatures::FEATURE_CLOTH ) );

        // the features alone: the cloth falls with the time it is given, what the surface has is what the solver made
        CIStageModel* alone = stage.CreateModel();
        CORE::CString problem;
        ASSERT_TRUE( alone->Load( group, relative, GUCEF_NULL, problem ) && alone->BindPose( problem ) );
        {
            CModelRigFeatures falling( stage );
            falling.Attach( *alone, relative );
            const CORE::CString::StringVector noNames;
            const CModelRigFeatures::TFloat32Vector noValues;
            falling.OnPose( 0.0f, true, GUCEF_NULL, noNames, noValues );
            const CModelRigFeatures::TFloat32Vector start = falling.GetClothPositions();
            ASSERT_TRUE( start.size() == geometry.positions.size() );
            for ( UInt32 i=0; i<30; ++i )
                falling.OnPose( 0.02f, false, GUCEF_NULL, noNames, noValues );
            const CModelRigFeatures::TFloat32Vector& end = falling.GetClothPositions();
            ASSERT_TRUE( start.size() == end.size() && fabsf( end[ 1 ] - start[ 1 ] ) < 0.01f );
            Float32 lowest = 0.0f;
            for ( size_t v=0; v<end.size() / 3 && v<start.size() / 3; ++v )
                lowest = std::min( lowest, end[ v * 3 + 1 ] - start[ v * 3 + 1 ] );
            ASSERT_TRUE( lowest < -0.1f );
            CIStageDeformedSurface::TFloat32Vector written, normals;
            ASSERT_TRUE( alone->GetDeformedSurface().Read( written, normals ) && written.size() == end.size() );
            for ( size_t i=0; i<written.size() && i<end.size(); ++i )
                ASSERT_TRUE( fabsf( written[ i ] - end[ i ] ) < 0.0001f );
        }
        ASSERT_FALSE( alone->GetDeformedSurface().IsAttached() );
        stage.DestroyObject( alone );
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
}

/*-------------------------------------------------------------------------*/

static void
TestStageModelPrepared( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage model: a model prepared by the backend loads into a model of the stage through the interface, is used up by the load, gives its statistics and bone assignments, and is unloaded again" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "gltfprepared" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltfprepared", dir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "/avgltfprepared/model.gltf", relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() );

        COgreWorkbenchStage stage( "PreparedModel" );
        ASSERT_TRUE( stage.Initialize( 160, 120 ) );
        COgreStageBackend ogreBackend;
        CIWorkbenchStageBackend* backend = &ogreBackend;

        CIStagePreparedModel* prepared = backend->PrepareModel( group, relative, GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != prepared && prepared->IsValid() && prepared->GetProblem().IsNULLOrEmpty() );

        CIStageModel* model = stage.CreateModel();
        ASSERT_TRUE( GUCEF_NULL != model && !model->IsLoaded() );
        CORE::CString problem;
        ASSERT_TRUE( model->Load( group, relative, prepared, problem ) );
        ASSERT_TRUE( model->IsLoaded() );

        // what a model took from the prepared model is no longer valid; the backend takes the wrapper back
        ASSERT_FALSE( prepared->IsValid() );
        backend->DiscardPrepared( prepared );

        SMeshStatistics statistics;
        model->GetStatistics( statistics );
        ASSERT_TRUE( statistics.hasSkeleton && statistics.boneCount == TestGltfSkeletonBoneCount );
        ASSERT_TRUE( model->GetSubMeshCount() > 0 && statistics.subMeshVertexCounts.size() == model->GetSubMeshCount() );
        ASSERT_TRUE( statistics.subMeshTriangleCounts.size() == model->GetSubMeshCount() );

        CStageBoneAssignments assignments;
        ASSERT_TRUE( model->ReadBoneAssignments( 0, assignments ) );
        ASSERT_FALSE( model->ReadBoneAssignments( model->GetSubMeshCount(), assignments ) );

        model->Unload();
        ASSERT_FALSE( model->IsLoaded() );
        stage.DestroyObject( model );

        // a model that does not exist is prepared as an invalid model that says why
        CIStagePreparedModel* missing = backend->PrepareModel( group, "no_such_model.mesh", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != missing && !missing->IsValid() && !missing->GetProblem().IsNULLOrEmpty() );
        CIStageModel* other = stage.CreateModel();
        ASSERT_FALSE( other->Load( group, "no_such_model.mesh", missing, problem ) );
        ASSERT_FALSE( other->IsLoaded() );
        backend->DiscardPrepared( missing );
        stage.DestroyObject( other );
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
}

/*-------------------------------------------------------------------------*/

/** Where a point of the content node shows in a stage, in its pixels; false behind the camera */
bool
ProjectToStage( COgreWorkbenchStage& stage, const CSkeletonOverlay::TPoint& point, Int32& x, Int32& y )
{
    const Ogre::Vector3 world = stage.GetContentNode()->_getFullTransform() * Ogre::Vector3( point.x, point.y, point.z );
    Ogre::Camera* camera = stage.GetCamera();
    const Ogre::Vector4 clip = camera->getProjectionMatrix() * ( camera->getViewMatrix() * Ogre::Vector4( world.x, world.y, world.z, 1.0f ) );
    if ( clip.w <= 0.0f )
        return false;
    x = (Int32) ( ( clip.x / clip.w + 1.0f ) * 0.5f * (Float32) stage.GetWidth() );
    y = (Int32) ( ( 1.0f - clip.y / clip.w ) * 0.5f * (Float32) stage.GetHeight() );
    return true;
}

/** A ray of the world from a point along a direction */
GEOMETRY::CTRay3D< Float32 >
MakeRay( Float32 x, Float32 y, Float32 z, Float32 dx, Float32 dy, Float32 dz )
{
    return GEOMETRY::CTRay3D< Float32 >( MATH::CTPoint3D< Float32 >( x, y, z ), MATH::CTDirectionVector3D< Float32 >( MATH::CTVector3D< Float32 >( dx, dy, dz ) ) );
}

/** A click of the left button at a point of the surface, with modifiers */
void
ClickTool( CJointPickTool& tool, Int32 x, Int32 y, UInt32 modifiers )
{
    tool.OnPointerButton( x, y, GUI::MOUSEBUTTON_LEFT, true, 1, modifiers );
    tool.OnPointerButton( x, y, GUI::MOUSEBUTTON_LEFT, false, 1, modifiers );
}

static void
TestSharedVertexInfluences( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Rig: vertices that several sub meshes share count once for the joints that move them" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );

        // two sub meshes on the same four vertices: two of them follow the first bone, two the second
        Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( "SharedVertices.skeleton", Ogre::RGN_DEFAULT, true );
        Ogre::Bone* low = skeleton->createBone( "Low", 0 );
        Ogre::Bone* high = skeleton->createBone( "High", 1 );
        high->setPosition( 0.0f, 1.0f, 0.0f );
        low->addChild( high );
        skeleton->setBindingPose();
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( "SharedVertices.mesh", Ogre::RGN_DEFAULT );
        mesh->sharedVertexData = OGRE_NEW Ogre::VertexData();
        mesh->sharedVertexData->vertexCount = 4;
        mesh->sharedVertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
        mesh->sharedVertexData->vertexDeclaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        const float corners[ 4 * 6 ] = { 0.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,   1.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,
                                         0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f };
        Ogre::HardwareVertexBufferSharedPtr buffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 24, 4, Ogre::HBU_GPU_ONLY, true );
        buffer->writeData( 0, sizeof( corners ), corners, true );
        mesh->sharedVertexData->vertexBufferBinding->setBinding( 0, buffer );
        const Ogre::uint16 triangles[ 2 ][ 3 ] = { { 0, 1, 2 }, { 1, 3, 2 } };
        for ( UInt32 s=0; s<2; ++s )
        {
            Ogre::SubMesh* subMesh = mesh->createSubMesh();
            subMesh->useSharedVertices = true;
            subMesh->setMaterialName( "BaseWhite" );
            subMesh->indexData->indexCount = 3;
            subMesh->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 3, Ogre::HBU_GPU_ONLY, true );
            subMesh->indexData->indexBuffer->writeData( 0, sizeof( triangles[ s ] ), triangles[ s ], true );
        }
        for ( UInt32 v=0; v<4; ++v )
        {
            Ogre::VertexBoneAssignment assignment;
            assignment.vertexIndex = v;
            assignment.boneIndex = v < 2 ? 0 : 1;
            assignment.weight = 1.0f;
            mesh->addBoneAssignment( assignment );
        }
        mesh->_setBounds( Ogre::AxisAlignedBox( 0.0f, 0.0f, -0.1f, 1.0f, 1.0f, 0.1f ), false );
        mesh->_setBoundingSphereRadius( 1.5f );
        mesh->_notifySkeleton( skeleton );
        mesh->load();
        {
            CModelView model( OgreStageOf( capture ) );
            ASSERT_TRUE( model.LoadMesh( Ogre::RGN_DEFAULT, "SharedVertices.mesh" ) );
            const CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
            ASSERT_TRUE( overlay.IsAttached() && 2 == overlay.GetJointCount() );
            for ( UInt32 j=0; j<2; ++j )
                ASSERT_TRUE( 2 == overlay.GetJoint( j ).influencedVertices && 2 == overlay.GetJoint( j ).dominatedVertices );
        }
        Ogre::MeshManager::getSingleton().remove( mesh );
        Ogre::SkeletonManager::getSingleton().remove( skeleton );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkeletonOverlay( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Rig: the skeleton overlay draws the joints, the bones, the selection and the names; joints are picked nearest first, through the model only with x-ray; the bone tree and the Joint page describe them" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        // the size of the joints: a quarter of the median bone, within 0.4% and 2% of the model
        ASSERT_TRUE( fabsf( CSkeletonOverlay::ComputeJointRadius( 1.0f, 100.0f ) - 0.4f ) < 1e-5f );
        ASSERT_TRUE( fabsf( CSkeletonOverlay::ComputeJointRadius( 1.0f, 10.0f ) - 0.2f ) < 1e-5f );
        ASSERT_TRUE( fabsf( CSkeletonOverlay::ComputeJointRadius( 0.4f, 10.0f ) - 0.1f ) < 1e-5f );

        const CORE::CString dir = MakeCleanTestDir( "gltfrig" );
        ASSERT_TRUE( WriteModelFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avgltfrig", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        COgreWorkbenchStage& stage = OgreStageOf( capture );
        CModelView model( stage );
        CRigSelection selection;
        model.SetRigSelection( &selection );
        CORE::CString relative;
        ASSERT_TRUE( model.LoadMesh( mounter.GetResourceGroup( "/avgltfrig/model.gltf", relative ), relative ) );
        CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
        ASSERT_TRUE( overlay.IsAttached() && TestGltfSkeletonBoneCount == overlay.GetJointCount() );
        const Int32 bone0 = overlay.FindJoint( "Bone0" );
        const Int32 bone1 = overlay.FindJoint( "Bone1" );
        ASSERT_TRUE( bone0 >= 0 && bone1 >= 0 && bone0 == overlay.GetJoint( (UInt32) bone1 ).parent );
        ASSERT_TRUE( fabsf( overlay.GetJoint( (UInt32) bone1 ).bindPosition.y - 1.0f ) < 1e-4f && fabsf( overlay.GetJoint( (UInt32) bone0 ).bindPosition.y ) < 1e-4f );
        ASSERT_TRUE( overlay.GetJointRadius() > 0.0f && overlay.GetJointRadius() <= 0.25f );
        // the weights: Bone1 has two vertices of the strip alone, two shared in equal parts
        ASSERT_TRUE( 4 == overlay.GetJoint( (UInt32) bone1 ).influencedVertices && 2 == overlay.GetJoint( (UInt32) bone1 ).dominatedVertices );

        // nothing is drawn until the skeleton is shown; then a sphere per joint, bones, a stub on the leaf
        ASSERT_TRUE( overlay.GetDrawList().IsEmpty() );
        model.SetSkeletonVisible( true );
        const GEOMETRY::CDebugDrawList& list = overlay.GetDrawList();
        ASSERT_TRUE( TestGltfSkeletonBoneCount == list.GetSphereCount() && list.GetTriangleCount() >= 16 );
        ASSERT_TRUE( 0 == list.GetPrimitiveCount( CSkeletonOverlay::LAYER_HIGHLIGHT ) && 0 == list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS ) );
        ASSERT_TRUE( list.GetPrimitiveCountWithFlags( GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY ) == list.GetSegmentCount() + list.GetTriangleCount() + list.GetSphereCount() );

        // the camera on the model; a selected joint stands out and is named
        COrbitController controller;
        model.FrameInController( controller );
        controller.SetAngles( 0.0f, 0.0f );
        stage.ApplyController( controller );
        model.Update( controller );
        selection.Select( "Bone1" );
        ASSERT_TRUE( list.GetPrimitiveCount( CSkeletonOverlay::LAYER_HIGHLIGHT ) > 0 && list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS ) > 0 );
        const UInt32 selectedLabel = list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS );
        overlay.SetNamesMode( CSkeletonOverlay::NAMES_ALL );
        ASSERT_TRUE( list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS ) > selectedLabel );
        overlay.SetNamesMode( CSkeletonOverlay::NAMES_NONE );
        ASSERT_TRUE( 0 == list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS ) );
        overlay.SetNamesMode( CSkeletonOverlay::NAMES_SELECTED );
        overlay.SetSizeScale( 10.0f );
        ASSERT_TRUE( CSkeletonOverlay::MaximumSizeScale == overlay.GetSizeScale() );
        overlay.SetSizeScale( 1.0f );

        // the highlight is drawn: orange where the selected joint is
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) );
        DumpPicture( pixels, "skeleton_overlay_" + CORE::CString( GetTestRenderer() ) );
        Int32 jointX = 0, jointY = 0;
        ASSERT_TRUE( ProjectToStage( stage, overlay.GetJoint( (UInt32) bone1 ).position, jointX, jointY ) );
        UInt32 orange = 0;
        for ( Int32 y=jointY-6; y<=jointY+6; ++y )
        {
            for ( Int32 x=jointX-6; x<=jointX+6; ++x )
            {
                if ( x < 0 || y < 0 || x >= (Int32) stage.GetWidth() || y >= (Int32) stage.GetHeight() )
                    continue;
                UInt8 rgba[ 4 ];
                GetPixel( pixels, x, y, rgba );
                if ( rgba[ 0 ] > 200 && rgba[ 1 ] > 90 && rgba[ 1 ] < 190 && rgba[ 2 ] < 90 )
                    ++orange;
            }
        }
        ASSERT_TRUE( orange > 4 );

        // picking: the nearest joint along the ray
        ASSERT_TRUE( bone1 == overlay.PickJoint( MakeRay( 0.0f, 5.0f, 0.0f, 0.0f, -1.0f, 0.0f ) ) );
        const Int32 fromBelow = overlay.PickJoint( MakeRay( 0.0f, -5.0f, 0.0f, 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( fromBelow >= 0 && fabsf( overlay.GetJoint( (UInt32) fromBelow ).position.y ) < 1e-3f );
        ASSERT_TRUE( -1 == overlay.PickJoint( MakeRay( 3.0f, 5.0f, 0.0f, 0.0f, -1.0f, 0.0f ) ) );
        // a bone stands for the joint it starts at
        ASSERT_TRUE( bone0 == overlay.PickJoint( MakeRay( 0.0f, 0.5f, 5.0f, 0.0f, 0.0f, -1.0f ) ) );
        // the joint inside the cube is hidden by it without x-ray; the one above the cube is not
        ASSERT_TRUE( fromBelow == overlay.PickJoint( MakeRay( 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, -1.0f ) ) );
        overlay.SetXRay( false );
        ASSERT_TRUE( 0 == list.GetPrimitiveCountWithFlags( GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY ) - list.GetPrimitiveCount( CSkeletonOverlay::LAYER_HIGHLIGHT ) - list.GetPrimitiveCount( CSkeletonOverlay::LAYER_LABELS ) );
        ASSERT_TRUE( -1 == overlay.PickJoint( MakeRay( 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, -1.0f ) ) );
        ASSERT_TRUE( bone1 == overlay.PickJoint( MakeRay( 0.0f, 1.0f, 5.0f, 0.0f, 0.0f, -1.0f ) ) );
        overlay.SetXRay( true );

        // the tool of the Joints mode: a click selects, Shift adds, Ctrl toggles, a click on nothing clears; the pointer hovers
        CJointPickTool tool( stage, controller, overlay, selection );
        tool.OnSurfaceResized( stage.GetWidth(), stage.GetHeight() );
        selection.Clear();
        ClickTool( tool, jointX, jointY, 0 );
        ASSERT_TRUE( selection.IsEmpty() );                         // not active: Model mode
        tool.OnKey( INPUT::KEYCODE_TAB, true, 0 );
        ASSERT_TRUE( tool.IsActive() && tool.IsEventConsumed() );
        ASSERT_TRUE( bone1 == tool.PickAt( jointX, jointY ) );
        ClickTool( tool, jointX, jointY, 0 );
        ASSERT_TRUE( 1 == selection.GetCount() && "Bone1" == selection.GetPrimary() );
        Int32 rootX = 0, rootY = 0;
        ASSERT_TRUE( ProjectToStage( stage, overlay.GetJoint( (UInt32) bone0 ).position, rootX, rootY ) );
        ClickTool( tool, rootX, rootY, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( 2 == selection.GetCount() && selection.IsSelected( "Bone1" ) && overlay.GetJoint( (UInt32) tool.PickAt( rootX, rootY ) ).position.y < 0.01f );
        ClickTool( tool, jointX, jointY, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 1 == selection.GetCount() && !selection.IsSelected( "Bone1" ) );
        // a drag is no click
        tool.OnPointerButton( jointX, jointY, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        tool.OnPointerMove( jointX + 30, jointY, 1 << GUI::MOUSEBUTTON_LEFT, 0 );
        tool.OnPointerButton( jointX, jointY, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        ASSERT_TRUE( 1 == selection.GetCount() && !selection.IsSelected( "Bone1" ) );
        ClickTool( tool, 1, 1, 0 );
        ASSERT_TRUE( selection.IsEmpty() );
        tool.OnPointerMove( jointX, jointY, 0, 0 );
        ASSERT_TRUE( bone1 == overlay.GetHoveredJoint() );
        tool.SetActive( false );
        ASSERT_TRUE( -1 == overlay.GetHoveredJoint() );

        // the bone tree: a folder per joint, with the joint as a file in it
        const CSkeletonOverlay::SJoint& joint1 = overlay.GetJoint( (UInt32) bone1 );
        ASSERT_TRUE( joint1.treePath == overlay.GetJoint( (UInt32) bone0 ).treePath + "/Bone1" );
        CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == overlay.GetJointTree()->TryGetEntryType( joint1.treePath, type ) && CORE::FILESYSTEMENTRYTYPE_DIRECTORY == type );
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == overlay.GetJointTree()->TryGetEntryType( joint1.treePath + "/Bone1.joint", type ) && CORE::FILESYSTEMENTRYTYPE_FILE == type );
        ASSERT_TRUE( bone1 == overlay.FindJointByTreePath( joint1.treePath + "/Bone1.joint" ) && bone1 == overlay.FindJointByTreePath( joint1.treePath ) );
        ASSERT_TRUE( -1 == overlay.FindJointByTreePath( "/nothing" ) );

        // the Joint page of the inspector, first of the model, for the primary joint
        selection.Select( "Bone1" );
        CORE::CDataNode data;
        model.WriteInspectorData( data );
        const CORE::CDataNode* page = data.FindChild( "Joint" );
        ASSERT_TRUE( GUCEF_NULL != page && "Bone1" == page->GetAttributeValue( "Name" ).AsString() && "Bone0" == page->GetAttributeValue( "Parent" ).AsString() );
        ASSERT_TRUE( "4 (2 over 0.5)" == page->GetAttributeValue( "Influenced" ).AsString() && "0" == page->GetAttributeValue( "Children" ).AsString() );
        const CORE::CDataNode* bind = GUCEF_NULL != page ? page->FindChild( "Bind" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != bind && GUCEF_NULL != page->FindChild( "Pose" ) && "0.000, 1.000, 0.000" == bind->GetAttributeValue( "ModelPosition" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != data.FindChild( "Skeleton" ) && CORE::UInt32ToString( TestGltfSkeletonBoneCount ) == data.FindChild( "Skeleton" )->GetAttributeValue( "Joints" ).AsString() );
        GUI::CPropertyInspectorForm::TDescriptorMap descriptors;
        model.GetInspectorDescriptors( descriptors );
        ASSERT_TRUE( descriptors.find( "Joint@Influenced" ) != descriptors.end() && descriptors.find( "Joint/Bind@ModelPosition" ) != descriptors.end() && descriptors.find( "Skeleton@JointSize" ) != descriptors.end() );
        ASSERT_TRUE( model.ApplyProperty( "Skeleton@JointSize", "2" ) && fabsf( overlay.GetSizeScale() - 2.0f ) < 1e-5f );

        // a model that goes takes its overlay along
        model.Unload();
        ASSERT_TRUE( !overlay.IsAttached() && overlay.GetDrawList().IsEmpty() && -1 == overlay.PickJoint( MakeRay( 0.0f, 5.0f, 0.0f, 0.0f, -1.0f, 0.0f ) ) );
        model.SetRigSelection( GUCEF_NULL );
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
}

/*-------------------------------------------------------------------------*/

static void
TestPickRayAgainstOgre( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Render: the pick ray of the orbit controller is the camera to viewport ray of the camera of the stage" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COgreWorkbenchStage stage( "PickRay" );
        ASSERT_TRUE( stage.Initialize( 320, 180 ) );
        COrbitController controller;
        controller.SetBounds( COrbitController::SVector3( 2.0f, 1.0f, -3.0f ), 4.0f );
        const Float32 fields[ 3 ] = { 25.0f, 45.0f, 90.0f };
        const Float32 angles[ 3 ][ 2 ] = { { 0.0f, 0.0f }, { 2.4f, 0.9f }, { -0.8f, -1.2f } };
        const Float32 points[ 5 ][ 2 ] = { { 0.5f, 0.5f }, { 0.0f, 0.0f }, { 1.0f, 1.0f }, { 0.9f, 0.2f }, { 0.13f, 0.77f } };
        for ( UInt32 f=0; f<3; ++f )
        {
            for ( UInt32 a=0; a<3; ++a )
            {
                controller.SetFieldOfView( fields[ f ] );
                controller.SetAngles( angles[ a ][ 0 ], angles[ a ][ 1 ] );
                controller.SetAspectRatio( 320.0f / 180.0f );
                stage.ApplyController( controller );
                for ( UInt32 p=0; p<5; ++p )
                {
                    GEOMETRY::CTRay3D< Float32 > ray;
                    ASSERT_TRUE( controller.GetPickRay( points[ p ][ 0 ] * 320.0f, points[ p ][ 1 ] * 180.0f, 320, 180, ray ) );
                    const Ogre::Ray expected = stage.GetCamera()->getCameraToViewportRay( points[ p ][ 0 ], points[ p ][ 1 ] );
                    const Ogre::Vector3 direction( ray.direction.GetX(), ray.direction.GetY(), ray.direction.GetZ() );
                    ASSERT_TRUE( ( direction - expected.getDirection().normalisedCopy() ).length() < 1e-4f );
                    // Ogre starts its ray on the near plane: that point is on the ray from the eye
                    const MATH::CTPoint3D< Float32 > start( expected.getOrigin().x, expected.getOrigin().y, expected.getOrigin().z );
                    ASSERT_TRUE( ray.GetDistance( start ) < 1e-3f );
                }
            }
        }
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
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Render" );

    TestStageAndCapture();
    TestStageResize();
    TestPickRayAgainstOgre();
    TestModelView();
    TestModelShownTwice();
    TestModelRigFeatures();
    TestStageModelPrepared();
    TestSkeletonOverlay();
    TestSharedVertexInfluences();
    TestTextureView();
    TestMaterialView();
    TestSceneView();
    TestThumbnails();
    TestPrintFormats();

    if ( Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
}

/*-------------------------------------------------------------------------*/
