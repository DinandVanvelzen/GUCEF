/*
 *  assetpluginMAX_TestApp: tests of the chunk tree, the scene, the parameter blocks and the geometry of 3ds Max files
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

#include "assetpluginMAX_Ids.h"
#include "assetpluginMAX_CMaxChunkTree.h"
#include "assetpluginMAX_CMaxScene.h"
#include "assetpluginMAX_CMaxParamBlock.h"
#include "assetpluginMAX_CMaxAssetMetaData.h"
#include "assetpluginMAX_CMaxPolyReader.h"
#include "assetpluginMAX_CMaxMeshReader.h"
#include "assetpluginMAX_CMaxNormalSpec.h"
#include "assetpluginMAX_CMaxMeshBuilder.h"

#include "TestMaxSupport.h"
#include "TestMaxWriter.h"
#include "TestMaxChunks.h"

using namespace GUCEF::ASSETPLUGIN::MAX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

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

/** A container with a leaf and a nested container, in the header size asked for */
static void
BuildNestedStream( bool longHeader, CORE::CDynamicBuffer& stream )
{
    CTestMaxChunk outer = CTestMaxChunk::Container( 0x2029 );
    outer.Add( CTestMaxChunk::Leaf( 0x0100, CTestMaxBytes().U32( 7 ).F32( 1.5f ).U16( 9 ) ) );
    CTestMaxChunk& inner = outer.Add( CTestMaxChunk::Container( 0x0200 ) );
    inner.Add( CTestMaxChunk::Leaf( 0x0300, CTestMaxBytes().Utf16( "Ab", true ) ) );
    inner.Add( CTestMaxChunk::Leaf( 0x0300, CTestMaxBytes().Utf16( "Cd", false ) ) );
    outer.Add( CTestMaxChunk::Leaf( 0x0400, CTestMaxBytes() ) );
    stream.Clear();
    outer.Serialize( stream, longHeader );
    // the second chunk at the top
    CTestMaxChunk::Leaf( 0x0500, CTestMaxBytes().U32( 1 ) ).Serialize( stream, longHeader );
}

/*-------------------------------------------------------------------------*/

static void
TestChunkTree( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Chunk tree: chunks with 6 and with 14 byte headers form the same tree of containers and leaves; the typed reads stay inside the data of a chunk" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CORE::CDynamicBuffer stream;
            BuildNestedStream( 1 == variant, stream );
            CMaxChunkTree tree;
            CORE::CString error;
            REQUIRE( tree.Parse( stream, error ) );
            ASSERT_TRUE( 7 == tree.GetChunkCount() );
            ASSERT_TRUE( 2 == tree.GetRoots().size() );

            const UInt32 outer = tree.GetRoots()[ 0 ];
            ASSERT_TRUE( 0x2029 == tree.GetChunk( outer ).GetId() && tree.GetChunk( outer ).IsContainer() && -1 == tree.GetChunk( outer ).GetParent() );
            ASSERT_TRUE( 3 == tree.GetChunk( outer ).GetChildren().size() );
            ASSERT_TRUE( 0x0500 == tree.GetChunk( tree.GetRoots()[ 1 ] ).GetId() && !tree.GetChunk( tree.GetRoots()[ 1 ] ).IsContainer() );

            const Int32 leaf = tree.FindChild( outer, 0x0100 );
            REQUIRE( leaf >= 0 );
            ASSERT_TRUE( 10 == tree.GetDataSize( (UInt32) leaf ) );
            UInt32 u32 = 0;
            Float32 f32 = 0.0f;
            UInt16 u16 = 0;
            ASSERT_TRUE( tree.ReadUInt32( (UInt32) leaf, 0, u32 ) && 7 == u32 );
            ASSERT_TRUE( tree.ReadFloat32( (UInt32) leaf, 4, f32 ) && Near( f32, 1.5f ) );
            ASSERT_TRUE( tree.ReadUInt16( (UInt32) leaf, 8, u16 ) && 9 == u16 );
            // a read that reaches past the data of the chunk fails, also where the stream goes on
            ASSERT_FALSE( tree.ReadUInt32( (UInt32) leaf, 8, u32 ) );
            ASSERT_FALSE( tree.ReadUInt16( (UInt32) leaf, 9, u16 ) );
            Float32 several[ 3 ];
            ASSERT_FALSE( tree.ReadFloat32s( (UInt32) leaf, 0, 3, several ) );

            const Int32 inner = tree.FindChild( outer, 0x0200 );
            REQUIRE( inner >= 0 );
            CMaxChunkTree::TChunkIndexVector texts;
            tree.FindChildren( (UInt32) inner, 0x0300, texts );
            REQUIRE( 2 == texts.size() );
            ASSERT_TRUE( tree.GetChunk( texts[ 0 ] ).GetParent() == inner );
            // text stops at the NUL unit; the second text has none
            ASSERT_TRUE( "Ab" == tree.ReadUtf16String( texts[ 0 ] ) );
            ASSERT_TRUE( "Cd" == tree.ReadUtf16String( texts[ 1 ] ) );
            CORE::CString text;
            ASSERT_TRUE( tree.ReadUtf16Units( texts[ 1 ], 0, 1, text ) && "C" == text );
            ASSERT_FALSE( tree.ReadUtf16Units( texts[ 1 ], 0, 3, text ) );

            ASSERT_TRUE( tree.FindDescendant( outer, 0x0300 ) == (Int32) texts[ 0 ] );
            ASSERT_TRUE( tree.FindDescendant( outer, 0x0500 ) < 0 );
            ASSERT_TRUE( tree.FindChild( outer, 0x0300 ) < 0 );
            ASSERT_TRUE( NULL == tree.GetData( 99 ) && 0 == tree.GetDataSize( 99 ) );
            ASSERT_TRUE( 0 == tree.GetDataSize( (UInt32) tree.FindChild( outer, 0x0400 ) ) );
        }

        // padding after the last chunk of the stream is not a chunk
        CORE::CDynamicBuffer padded;
        BuildNestedStream( false, padded );
        padded.Append( "\0\0\0", 3 );
        CMaxChunkTree paddedTree;
        CORE::CString error;
        ASSERT_TRUE( paddedTree.Parse( padded, error ) && 7 == paddedTree.GetChunkCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestChunkTreeDamage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Chunk tree: a size that is smaller than the header, or that leaves the container or the stream, or a cut off long header, refuses the stream" )
    try
    {
        // a size below the header size
        {
            CTestMaxBytes bytes;
            bytes.U16( 0x0100 ).U32( 3 ).Zeros( 4 );
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_FALSE( tree.Parse( bytes.GetBuffer(), error ) );
            ASSERT_TRUE( error.HasSubstr( "0100" ) >= 0 && 0 == tree.GetChunkCount() );
        }
        // a child that is larger than its container
        {
            CTestMaxBytes bytes;
            bytes.U16( 0x0100 ).U32( 0x80000000 | 14 ).U16( 0x0200 ).U32( 20 ).Zeros( 2 );
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_FALSE( tree.Parse( bytes.GetBuffer(), error ) );
            ASSERT_TRUE( error.HasSubstr( "0200" ) >= 0 );
        }
        // a chunk that is larger than the stream
        {
            CTestMaxBytes bytes;
            bytes.U16( 0x0100 ).U32( 500 ).Zeros( 4 );
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_FALSE( tree.Parse( bytes.GetBuffer(), error ) );
        }
        // a long header that the stream ends in
        {
            CTestMaxBytes bytes;
            bytes.U16( 0x0100 ).U32( 0 ).U16( 5 );
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_FALSE( tree.Parse( bytes.GetBuffer(), error ) );
        }
        // a container that ends inside the header of a child
        {
            CTestMaxBytes bytes;
            bytes.U16( 0x0100 ).U32( 0x80000000 | 9 ).Zeros( 3 );
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_FALSE( tree.Parse( bytes.GetBuffer(), error ) );
        }
        // an empty stream is a tree without chunks
        {
            CORE::CDynamicBuffer empty;
            CMaxChunkTree tree;
            CORE::CString error;
            ASSERT_TRUE( tree.Parse( empty, error ) && 0 == tree.GetChunkCount() && tree.GetRoots().empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSceneObjects( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene: the classes of the class directory and the objects of the scene with their references, as a list and as slots in use; the class is told by "
                           "its identifiers, not by its name" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CTestMaxBuilder builder;
            builder.SetLongHeaders( 1 == variant );
            const Int32 root = builder.AddRoot();
            const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Int32 controller = builder.AddTransformController( zero, zero, one, false );
            const Int32 node = builder.AddNode( "Box", root, controller, -1, -1 );
            const Int32 other = builder.AddOtherObject( "Localised name", SuperClassGeometry, 0x1234 );

            CORE::CDynamicBuffer scene;
            CORE::CDynamicBuffer classes;
            builder.BuildScene( scene );
            builder.BuildClassDirectory( classes );
            CMaxScene model;
            CORE::CString error;
            REQUIRE( model.Load( classes, scene, error ) );
            ASSERT_TRUE( model.GetObjectCount() == (UInt32) other + 1 );
            ASSERT_TRUE( model.GetClassCount() >= 6 );

            const CMaxClass* nodeClass = model.GetObjectClass( (UInt32) node );
            REQUIRE( NULL != nodeClass );
            ASSERT_TRUE( nodeClass->Is( SuperClassNode, ClassNodeA, ClassNodeB ) && "Node" == nodeClass->name && -1 == nodeClass->dllIndex );
            ASSERT_FALSE( nodeClass->Is( SuperClassNode, 2, 0 ) );
            ASSERT_TRUE( model.IsObjectOfFamily( node, SuperClassNode, ClassNodeA ) && !model.IsObjectOfFamily( root, SuperClassNode, ClassNodeA ) );
            ASSERT_TRUE( model.IsObjectOfFamily( root, SuperClassNode, 2 ) && !model.IsObjectOfFamily( -1, SuperClassNode, 1 ) );
            ASSERT_TRUE( model.IsObjectOfFamily( other, SuperClassGeometry, 0x1234 ) );
            ASSERT_TRUE( NULL == model.GetObjectClass( 9999 ) && model.GetObjectChunk( 9999 ) < 0 );

            // the slots in use of the node: only the controller
            CMaxScene::TReferenceVector references;
            model.GetReferences( (UInt32) node, references );
            ASSERT_TRUE( references.size() == 16 && references[ NodeSlotTransform ] == controller && references[ NodeSlotObject ] < 0 );
            ASSERT_TRUE( model.GetReference( (UInt32) node, NodeSlotTransform ) == controller && model.GetReference( (UInt32) node, 99 ) < 0 );
            // the list of the controller: its three parts
            model.GetReferences( (UInt32) controller, references );
            ASSERT_TRUE( 3 == references.size() && model.IsObjectOfFamily( references[ 1 ], SuperClassRotationController, ClassEulerXyzA ) );
            // an object without references has none
            model.GetReferences( (UInt32) other, references );
            ASSERT_TRUE( 0 == references.size() );
            ASSERT_TRUE( model.FindObjectChunk( (UInt32) node, ChunkNodeName ) >= 0 && model.FindObjectChunk( (UInt32) node, 0x0BAD ) < 0 );
        }

        // no chunk with the objects, damaged class directory
        {
            CTestMaxBuilder builder;
            builder.AddRoot();
            CORE::CDynamicBuffer scene;
            CORE::CDynamicBuffer classes;
            builder.BuildClassDirectory( classes );
            CORE::CString error;
            CMaxScene model;
            CORE::CDynamicBuffer wrongScene;
            CTestMaxChunk::Leaf( 0x0100, CTestMaxBytes().U32( 1 ) ).Serialize( wrongScene, false );
            ASSERT_FALSE( model.Load( classes, wrongScene, error ) );
            ASSERT_TRUE( error.HasSubstr( "0x2029" ) >= 0 );
            CORE::CDynamicBuffer wrongClasses;
            CTestMaxChunk container = CTestMaxChunk::Container( ChunkClassContainer );
            container.Add( CTestMaxChunk::Leaf( ChunkClassName, CTestMaxBytes().Utf16( "x", true ) ) );
            container.Serialize( wrongClasses, false );
            builder.BuildScene( scene );
            ASSERT_FALSE( model.Load( wrongClasses, scene, error ) );
            ASSERT_TRUE( error.HasSubstr( "class identifiers" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestParamBlocks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Parameter blocks: the numbers, colours and arrays of a ParamBlock2 by parameter identifier with its descriptor and block index, and the values of a ParamBlock" )
    try
    {
        CTestMaxBuilder builder;
        const Float32 diffuse[ 3 ] = { 0.25f, 0.5f, 0.75f };
        const Int32 material = builder.AddStandardMaterial( "Wood", diffuse, 0.5f, true, -1 );
        vector< Int32 > ids;
        ids.push_back( 4 );
        ids.push_back( 9 );
        ids.push_back( 2 );
        vector< Int32 > subs( 3, material );
        const Int32 multi = builder.AddMultiMaterial( "Set", ids, subs );
        CTestMaxPlacementSpec placement;
        placement.offsetU = 0.125f;
        placement.tilingV = 3.0f;
        UInt8 identifier[ 16 ];
        CTestMaxBuilder::MakeIdentifier( 1, identifier );
        const Int32 bitmap = builder.AddBitmap( identifier, placement );

        CORE::CDynamicBuffer scene;
        CORE::CDynamicBuffer classes;
        builder.BuildScene( scene );
        builder.BuildClassDirectory( classes );
        CMaxScene model;
        CORE::CString error;
        REQUIRE( model.Load( classes, scene, error ) );

        // the blocks of the Standard material: extended parameters (block 1) hold the opacity
        CMaxScene::TReferenceVector references;
        model.GetReferences( (UInt32) material, references );
        REQUIRE( references.size() == 5 );
        CMaxParamBlock basic;
        CMaxParamBlock extended;
        REQUIRE( basic.Load( model, references[ 3 ] ) && extended.Load( model, references[ 4 ] ) );
        ASSERT_TRUE( basic.IsLoaded() && StdMaterialDescriptor == basic.GetDescriptorId() && 0 == basic.GetBlockIndex() && 1 == extended.GetBlockIndex() );
        Int32 twoSided = 0;
        Float32 opacity = 0.0f;
        ASSERT_TRUE( basic.GetInt( StdMaterialTwoSided, twoSided ) && 1 == twoSided );
        ASSERT_TRUE( extended.GetFloat( StdMaterialOpacity, opacity ) && Near( opacity, 0.5f ) );
        ASSERT_FALSE( extended.HasParameter( 77 ) || extended.GetFloat( 77, opacity ) );

        // a colour is three numbers; more than there are fails
        CMaxParamBlock shader;
        REQUIRE( shader.Load( model, model.GetReference( (UInt32) references[ 2 ], 0 ) ) );
        Float32 colour[ 3 ] = { 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( shader.GetFloats( ShaderDiffuse, 3, colour ) && Near( colour[ 0 ], 0.25f ) && Near( colour[ 1 ], 0.5f ) && Near( colour[ 2 ], 0.75f ) );
        Float32 tooMany[ 4 ];
        ASSERT_FALSE( shader.GetFloats( ShaderDiffuse, 4, tooMany ) );

        // the array of the material ids of a Multi/Sub-Object material
        model.GetReferences( (UInt32) multi, references );
        CMaxParamBlock idBlock;
        CMaxParamBlock::TInt32Vector values;
        REQUIRE( idBlock.Load( model, references[ 0 ] ) );
        ASSERT_TRUE( idBlock.GetIntArray( MultiMaterialIds, values ) && 3 == values.size() && 4 == values[ 0 ] && 9 == values[ 1 ] && 2 == values[ 2 ] );
        ASSERT_FALSE( idBlock.GetIntArray( 55, values ) );

        // the ParamBlock of a Placement
        model.GetReferences( (UInt32) bitmap, references );
        CMaxScene::TReferenceVector placementReferences;
        model.GetReferences( (UInt32) references[ 0 ], placementReferences );
        CMaxParamBlock placementBlock;
        REQUIRE( placementBlock.Load( model, placementReferences[ 0 ] ) );
        ASSERT_TRUE( -1 == placementBlock.GetBlockIndex() && 0xFFFFFFFF == placementBlock.GetDescriptorId() );
        Float32 offsetU = 0.0f;
        Float32 tilingV = 0.0f;
        ASSERT_TRUE( placementBlock.GetFloat( PlacementOffsetU, offsetU ) && Near( offsetU, 0.125f ) );
        ASSERT_TRUE( placementBlock.GetFloat( PlacementTilingV, tilingV ) && Near( tilingV, 3.0f ) );

        // an object that is no parameter block
        CMaxParamBlock none;
        ASSERT_FALSE( none.Load( model, material ) || none.Load( model, -1 ) || none.IsLoaded() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAssetMetaData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Asset records: a record has an identifier, a type and two paths; a stream that ends inside a record keeps the records before it" )
    try
    {
        CTestMaxBuilder builder;
        UInt8 first[ 16 ];
        UInt8 second[ 16 ];
        UInt8 unknown[ 16 ];
        CTestMaxBuilder::MakeIdentifier( 1, first );
        CTestMaxBuilder::MakeIdentifier( 2, second );
        CTestMaxBuilder::MakeIdentifier( 3, unknown );
        builder.AddAssetRecord( first, "D:\\art\\Textures\\Wall.tif", "C:\\Users\\a\\archive\\Wall.tif" );
        builder.AddAssetRecord( second, "Floor.png", "" );

        // the records are written by the builder into the compound file: read them back from there
        const CORE::CString path = "assetrecords/records.max";
        MakeWorkFolder( "assetrecords" );
        REQUIRE( builder.BuildToFile( WorkDiskPath( path ), CTestMaxBuilder::DAMAGE_NONE ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        REQUIRE( vfs.MountArchive( "assetrecords_mount", "work/" + path, "cfb", "assetrecords_mount", false, false ) );
        CORE::CDynamicBuffer records;
        const bool loaded = vfs.LoadFile( records, "assetrecords_mount/FileAssetMetaData3", "rb" );
        vfs.UnmountArchiveByName( "assetrecords_mount" );
        REQUIRE( loaded );

        CMaxAssetMetaData assets;
        ASSERT_TRUE( assets.Load( records ) && 2 == assets.GetRecordCount() );
        CORE::CString type;
        CORE::CString recordPath;
        CORE::CString savedPath;
        ASSERT_TRUE( assets.FindPaths( first, type, recordPath, savedPath ) && "Bitmap" == type && "D:\\art\\Textures\\Wall.tif" == recordPath && "C:\\Users\\a\\archive\\Wall.tif" == savedPath );
        ASSERT_TRUE( assets.FindPaths( second, type, recordPath, savedPath ) && "Floor.png" == recordPath && savedPath.IsNULLOrEmpty() );
        ASSERT_FALSE( assets.FindPaths( unknown, type, recordPath, savedPath ) );

        // cut inside the second record: the first one stays
        CORE::CDynamicBuffer cut;
        cut.Append( records.GetConstBufferPtr(), records.GetDataSize() - 5 );
        CMaxAssetMetaData partial;
        ASSERT_FALSE( partial.Load( cut ) );
        ASSERT_TRUE( 1 == partial.GetRecordCount() && partial.FindPaths( first, type, recordPath, savedPath ) );
        ASSERT_FALSE( partial.FindPaths( second, type, recordPath, savedPath ) );

        // an empty stream has no records and is not damaged
        CORE::CDynamicBuffer empty;
        CMaxAssetMetaData none;
        ASSERT_TRUE( none.Load( empty ) && 0 == none.GetRecordCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPolyReader( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Poly: vertices, polygons with the fields their flags say are there (smoothing groups, material id, the unknown word, diagonals) and map channels; "
                           "damaged lists and channels are refused with the reason" )
    try
    {
        CTestMaxPolySpec spec;
        spec.writeUnknownWord = true;
        spec.AddVertex( 0, 0, 0 );
        spec.AddVertex( 1, 0, 0 );
        spec.AddVertex( 1, 1, 0 );
        spec.AddVertex( 0, 1, 0 );
        spec.AddVertex( 2, 0, 1 );
        const UInt32 quad[ 4 ] = { 0, 1, 2, 3 };
        const UInt32 triangle[ 3 ] = { 1, 4, 2 };
        spec.AddPolygon( quad, 4, 0x5, 7 );
        spec.AddPolygon( triangle, 3, 0, 0 );
        CTestMaxChannelSpec channel;
        channel.channel = 1;
        const Float32 uvs[ 9 ] = { 0, 0, 0, 1, 0, 0, 1, 1, 0 };
        channel.values.assign( uvs, uvs + 9 );
        channel.faces.push_back( vector< UInt32 >( quad, quad + 3 ) );
        channel.faces[ 0 ].push_back( 2 );
        const UInt32 faceTwo[ 3 ] = { 1, 2, 2 };
        channel.faces.push_back( vector< UInt32 >( faceTwo, faceTwo + 3 ) );
        spec.channels.push_back( channel );
        channel.channel = 2;
        spec.channels.push_back( channel );

        CTestMaxBuilder builder;
        const Int32 poly = builder.AddEditablePoly( spec );
        CORE::CDynamicBuffer scene;
        CORE::CDynamicBuffer classes;
        builder.BuildScene( scene );
        builder.BuildClassDirectory( classes );
        CMaxScene model;
        CORE::CString error;
        REQUIRE( model.Load( classes, scene, error ) );

        CMaxPolyReader reader( model );
        CMaxGeometry geometry;
        CORE::CString problem;
        CORE::CString::StringVector notes;
        REQUIRE( reader.Read( (UInt32) poly, geometry, problem, notes ) );
        ASSERT_TRUE( notes.empty() && 5 == geometry.GetVertexCount() && 2 == geometry.polygons.size() );
        ASSERT_TRUE( Near( geometry.positions[ 12 ], 2.0f ) && Near( geometry.positions[ 14 ], 1.0f ) );
        ASSERT_TRUE( 4 == geometry.polygons[ 0 ].vertices.size() && 3 == geometry.polygons[ 0 ].vertices[ 3 ] );
        ASSERT_TRUE( 0x5 == geometry.polygons[ 0 ].smoothingGroups && 7 == geometry.polygons[ 0 ].materialId );
        ASSERT_TRUE( 2 == geometry.polygons[ 0 ].diagonals.size() && 0 == geometry.polygons[ 0 ].diagonals[ 0 ] && 2 == geometry.polygons[ 0 ].diagonals[ 1 ] );
        ASSERT_TRUE( 3 == geometry.polygons[ 1 ].vertices.size() && 0 == geometry.polygons[ 1 ].smoothingGroups && geometry.polygons[ 1 ].diagonals.empty() );
        REQUIRE( 2 == geometry.channels.size() );
        ASSERT_TRUE( NULL != geometry.FindChannel( 1 ) && NULL != geometry.FindChannel( 2 ) && NULL == geometry.FindChannel( 3 ) );
        ASSERT_TRUE( 3 == geometry.channels[ 0 ].GetMapVertexCount() && 2 == geometry.channels[ 0 ].faces.size() && 4 == geometry.channels[ 0 ].faces[ 0 ].size() );

        // a polygon with a vertex that is not there
        {
            CTestMaxPolySpec bad = spec;
            bad.polygons[ 1 ][ 1 ] = 40;
            CTestMaxBuilder badBuilder;
            const Int32 badPoly = badBuilder.AddEditablePoly( bad );
            CORE::CDynamicBuffer badScene;
            CORE::CDynamicBuffer badClasses;
            badBuilder.BuildScene( badScene );
            badBuilder.BuildClassDirectory( badClasses );
            CMaxScene badModel;
            REQUIRE( badModel.Load( badClasses, badScene, error ) );
            CMaxPolyReader badReader( badModel );
            CMaxGeometry badGeometry;
            CORE::CString::StringVector badNotes;
            ASSERT_FALSE( badReader.Read( (UInt32) badPoly, badGeometry, problem, badNotes ) );
            ASSERT_TRUE( problem.HasSubstr( "vertex 40" ) >= 0 );
        }
        // a map channel whose faces do not match the polygons is left out and named
        {
            CTestMaxPolySpec bad = spec;
            bad.channels[ 1 ].faces[ 1 ].push_back( 0 );
            CTestMaxBuilder badBuilder;
            const Int32 badPoly = badBuilder.AddEditablePoly( bad );
            CORE::CDynamicBuffer badScene;
            CORE::CDynamicBuffer badClasses;
            badBuilder.BuildScene( badScene );
            badBuilder.BuildClassDirectory( badClasses );
            CMaxScene badModel;
            REQUIRE( badModel.Load( badClasses, badScene, error ) );
            CMaxPolyReader badReader( badModel );
            CMaxGeometry badGeometry;
            CORE::CString::StringVector badNotes;
            ASSERT_TRUE( badReader.Read( (UInt32) badPoly, badGeometry, problem, badNotes ) );
            ASSERT_TRUE( 1 == badGeometry.channels.size() && 1 == badNotes.size() && badNotes[ 0 ].HasSubstr( "channel 2" ) >= 0 );
        }
        // an object that is no Editable Poly
        {
            CTestMaxBuilder otherBuilder;
            const Int32 other = otherBuilder.AddOtherObject( "Sphere", SuperClassGeometry, 0x11 );
            CORE::CDynamicBuffer otherScene;
            CORE::CDynamicBuffer otherClasses;
            otherBuilder.BuildScene( otherScene );
            otherBuilder.BuildClassDirectory( otherClasses );
            CMaxScene otherModel;
            REQUIRE( otherModel.Load( otherClasses, otherScene, error ) );
            CMaxPolyReader otherReader( otherModel );
            CMaxGeometry otherGeometry;
            ASSERT_FALSE( otherReader.Read( (UInt32) other, otherGeometry, problem, notes ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMeshReader( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Editable Mesh: vertices, faces with their smoothing groups and the material id in the high bits of the flags, map channels by their number (also a negative one), "
                           "specified normals with their explicit flags; damaged lists, channels and normals are refused or left out with the reason" )
    try
    {
        CTestMaxMeshSpec spec;
        for ( UInt32 v=0; v<40; ++v )
            spec.AddVertex( (Float32) v, (Float32) ( v * 2 ), 0.0f );
        spec.AddFace( 0, 1, 2, 0x5, 7 );
        spec.AddFace( 2, 1, 39, 0, 0xFFFF );
        spec.edgeFlags[ 1 ] = 3;
        CTestMaxChannelSpec channel;
        channel.channel = -2;
        const Float32 values[ 6 ] = { 0.25f, 0.25f, 0.25f, 1.0f, 1.0f, 1.0f };
        channel.values.assign( values, values + 6 );
        const UInt32 faceA[ 3 ] = { 0, 1, 1 };
        channel.faces.push_back( vector< UInt32 >( faceA, faceA + 3 ) );
        channel.faces.push_back( vector< UInt32 >( faceA, faceA + 3 ) );
        spec.channels.push_back( channel );
        channel.channel = 12;
        spec.channels.push_back( channel );
        // 9 normals: the explicit flags span two bytes, only the first and the ninth are explicit
        for ( UInt32 n=0; n<9; ++n )
        {
            spec.normals.push_back( 0.0f );
            spec.normals.push_back( 0.0f );
            spec.normals.push_back( 1.0f );
            spec.explicitNormals.push_back( 0 == n || 8 == n );
        }
        const UInt32 corners[ 6 ] = { 0, 1, 2, 8, 7, 6 };
        spec.normalFaces.assign( corners, corners + 6 );

        CTestMaxBuilder builder;
        const Int32 mesh = builder.AddEditableMesh( spec );
        CORE::CDynamicBuffer scene;
        CORE::CDynamicBuffer classes;
        builder.BuildScene( scene );
        builder.BuildClassDirectory( classes );
        CMaxScene model;
        CORE::CString error;
        REQUIRE( model.Load( classes, scene, error ) );

        CMaxMeshReader reader( model );
        CMaxGeometry geometry;
        CORE::CString problem;
        CORE::CString::StringVector notes;
        REQUIRE( reader.Read( (UInt32) mesh, geometry, problem, notes ) );
        ASSERT_TRUE( notes.empty() && 40 == geometry.GetVertexCount() && 2 == geometry.polygons.size() );
        ASSERT_TRUE( Near( geometry.positions[ 39 * 3 + 1 ], 78.0f ) );
        ASSERT_TRUE( 3 == geometry.polygons[ 0 ].vertices.size() && 2 == geometry.polygons[ 0 ].vertices[ 2 ] && geometry.polygons[ 0 ].diagonals.empty() );
        ASSERT_TRUE( 0x5 == geometry.polygons[ 0 ].smoothingGroups && 7 == geometry.polygons[ 0 ].materialId );
        ASSERT_TRUE( 39 == geometry.polygons[ 1 ].vertices[ 2 ] && 0 == geometry.polygons[ 1 ].smoothingGroups && 0xFFFF == geometry.polygons[ 1 ].materialId );
        REQUIRE( 2 == geometry.channels.size() );
        ASSERT_TRUE( NULL != geometry.FindChannel( -2 ) && NULL != geometry.FindChannel( 12 ) && NULL == geometry.FindChannel( 1 ) );
        ASSERT_TRUE( 2 == geometry.channels[ 0 ].GetMapVertexCount() && 2 == geometry.channels[ 0 ].faces.size() && 3 == geometry.channels[ 0 ].faces[ 1 ].size() );
        ASSERT_TRUE( geometry.normalSpec.IsUsable() && 9 == geometry.normalSpec.GetNormalCount() && 2 == geometry.normalSpec.explicitCount );
        ASSERT_TRUE( 2 == geometry.normalSpec.faces.size() && 8 == geometry.normalSpec.faces[ 1 ][ 0 ] && 6 == geometry.normalSpec.faces[ 1 ][ 2 ] );
        CMaxNormalSpec none;
        ASSERT_TRUE( !none.IsUsable() && 0 == none.GetNormalCount() && 0 == none.explicitCount );

        // a face with a vertex that is not there, a map face with a map vertex that is not there, a face of the normals with a normal that is not there
        {
            CTestMaxMeshSpec bad = spec;
            bad.faces[ 4 ] = 400;
            CTestMaxBuilder badBuilder;
            const Int32 badMesh = badBuilder.AddEditableMesh( bad );
            CORE::CDynamicBuffer badScene;
            CORE::CDynamicBuffer badClasses;
            badBuilder.BuildScene( badScene );
            badBuilder.BuildClassDirectory( badClasses );
            CMaxScene badModel;
            REQUIRE( badModel.Load( badClasses, badScene, error ) );
            CMaxMeshReader badReader( badModel );
            CMaxGeometry badGeometry;
            ASSERT_FALSE( badReader.Read( (UInt32) badMesh, badGeometry, problem, notes ) );
            ASSERT_TRUE( problem.HasSubstr( "uses the vertex 400 of 40" ) >= 0 );
        }
        {
            CTestMaxMeshSpec bad = spec;
            bad.channels[ 1 ].faces[ 0 ][ 0 ] = 50;
            bad.normalFaces[ 3 ] = 9;
            CTestMaxBuilder badBuilder;
            const Int32 badMesh = badBuilder.AddEditableMesh( bad );
            CORE::CDynamicBuffer badScene;
            CORE::CDynamicBuffer badClasses;
            badBuilder.BuildScene( badScene );
            badBuilder.BuildClassDirectory( badClasses );
            CMaxScene badModel;
            REQUIRE( badModel.Load( badClasses, badScene, error ) );
            CMaxMeshReader badReader( badModel );
            CMaxGeometry badGeometry;
            CORE::CString::StringVector badNotes;
            REQUIRE( badReader.Read( (UInt32) badMesh, badGeometry, problem, badNotes ) );
            ASSERT_TRUE( 2 == badNotes.size() && 1 == badGeometry.channels.size() && !badGeometry.normalSpec.IsUsable() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTriangulation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Triangulation: the diagonals of a polygon cut it into triangles, whichever diagonal the quad has; without diagonals a polygon of more than three corners is a fan" )
    try
    {
        // a quad cut along 1-3
        {
            CMaxPolygon polygon;
            for ( UInt32 v=0; v<4; ++v )
                polygon.vertices.push_back( v );
            polygon.diagonals.push_back( 1 );
            polygon.diagonals.push_back( 3 );
            GUCEF::vector< UInt32 > triangles;
            ASSERT_TRUE( CMaxMeshBuilder::Triangulate( polygon, triangles ) && 6 == triangles.size() );
            // 1 2 3 and 3 0 1: the corners of the first ring from 1 to 3 and of the second from 3 to 1, fanned
            ASSERT_TRUE( 1 == triangles[ 0 ] && 2 == triangles[ 1 ] && 3 == triangles[ 2 ] );
            ASSERT_TRUE( 3 == triangles[ 3 ] && 0 == triangles[ 4 ] && 1 == triangles[ 5 ] );
        }
        // a pentagon with the two diagonals from corner 0
        {
            CMaxPolygon polygon;
            for ( UInt32 v=0; v<5; ++v )
                polygon.vertices.push_back( 10 + v );
            const UInt32 diagonals[ 4 ] = { 0, 2, 0, 3 };
            polygon.diagonals.assign( diagonals, diagonals + 4 );
            GUCEF::vector< UInt32 > triangles;
            ASSERT_TRUE( CMaxMeshBuilder::Triangulate( polygon, triangles ) && 9 == triangles.size() );
            // every triangle is made of three different corners and every corner is used
            UInt32 used = 0;
            for ( size_t t=0; t<triangles.size(); ++t )
                used |= 1u << triangles[ t ];
            ASSERT_TRUE( 0x1F == used );
        }
        // no diagonals: a fan, reported as not exact
        {
            CMaxPolygon polygon;
            for ( UInt32 v=0; v<5; ++v )
                polygon.vertices.push_back( v );
            GUCEF::vector< UInt32 > triangles;
            ASSERT_FALSE( CMaxMeshBuilder::Triangulate( polygon, triangles ) );
            ASSERT_TRUE( 9 == triangles.size() && 0 == triangles[ 0 ] && 1 == triangles[ 1 ] && 2 == triangles[ 2 ] && 0 == triangles[ 6 ] && 3 == triangles[ 7 ] && 4 == triangles[ 8 ] );
        }
        // a triangle needs nothing
        {
            CMaxPolygon polygon;
            polygon.vertices.push_back( 4 );
            polygon.vertices.push_back( 5 );
            polygon.vertices.push_back( 6 );
            GUCEF::vector< UInt32 > triangles;
            ASSERT_TRUE( CMaxMeshBuilder::Triangulate( polygon, triangles ) && 3 == triangles.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformMaxChunkTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginMAX.Chunks" );

    TestChunkTree();
    TestChunkTreeDamage();
    TestSceneObjects();
    TestParamBlocks();
    TestAssetMetaData();
    TestPolyReader();
    TestMeshReader();
    TestTriangulation();
}

/*-------------------------------------------------------------------------*/
