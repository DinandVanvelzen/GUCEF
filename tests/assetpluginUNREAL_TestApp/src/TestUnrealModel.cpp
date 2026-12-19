/*
 *  assetpluginUNREAL_TestApp: Tests of the BSP model reader and converter (placeholders of the sub work packages WS22b and WS22b2)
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

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealModel.h"
#include "assetpluginUNREAL_CUnrealModelReader.h"
#include "assetpluginUNREAL_CUnrealModelConverter.h"

#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "TestUnrealWriter.h"
#include <math.h>

#include "TestUnrealModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/** The items of the report of the given kind whose message holds the text; an empty text matches every item */
static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/


static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-4;
}

/*-------------------------------------------------------------------------*/

static const Float32 BoxCorners[ 8 ][ 3 ] =
{
    { 0, 0, 0 }, { 100, 0, 0 }, { 100, 100, 0 }, { 0, 100, 0 }, { 0, 0, 100 }, { 100, 0, 100 }, { 100, 100, 100 }, { 0, 100, 100 }
};

/** The corners of the six faces of the box, four per face */
static const UInt32 BoxFaces[ 6 ][ 4 ] =
{
    { 0, 1, 2, 3 }, { 4, 7, 6, 5 }, { 0, 4, 5, 1 }, { 1, 5, 6, 2 }, { 2, 6, 7, 3 }, { 3, 7, 4, 0 }
};

/** The normal of every face: index in the vectors 0..5 (+Z -Z ... ), U in vector 6 (X), V in vector 7 (Y) */
static const Float32 BoxVectors[ 8 ][ 3 ] =
{
    { 0, 0, -1 }, { 0, 0, 1 }, { 0, -1, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { -1, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }
};

/** The box as the reader gives it: 6 faces of 4 vertices, 3 surfaces of 2 faces each, the third without a material */
static CUnrealModel
MakeBox( void )
{
    CUnrealModel model;
    model.name = "Level";
    for ( UInt32 p=0; p<8; ++p )
        for ( UInt32 a=0; a<3; ++a )
            model.points.push_back( BoxCorners[ p ][ a ] );
    for ( UInt32 v=0; v<8; ++v )
        for ( UInt32 a=0; a<3; ++a )
            model.vectors.push_back( BoxVectors[ v ][ a ] );
    for ( UInt32 sf=0; sf<3; ++sf )
    {
        CUnrealModel::SSurf surf;
        surf.materialPath = 2 == sf ? CORE::CString() : "/Game/Materials/M_Wall" + CORE::UInt32ToString( sf ) + ".M_Wall" + CORE::UInt32ToString( sf );
        surf.polyFlags = 0;
        surf.pBase = 0;
        surf.vNormal = 0;
        surf.vTextureU = 6;
        surf.vTextureV = 7;
        model.surfs.push_back( surf );
    }
    for ( UInt32 f=0; f<6; ++f )
    {
        CUnrealModel::SNode node;
        node.plane[ 0 ] = BoxVectors[ f ][ 0 ]; node.plane[ 1 ] = BoxVectors[ f ][ 1 ]; node.plane[ 2 ] = BoxVectors[ f ][ 2 ];
        node.iSurf = (Int32) ( f / 2 );
        node.iVertPool = (Int32) ( f * 4 );
        node.iVertexIndex = (Int32) ( f * 4 );
        node.numVertices = 4;
        node.componentIndex = 0;
        model.nodes.push_back( node );
        for ( UInt32 k=0; k<4; ++k )
        {
            CUnrealModel::SVertex vertex;
            for ( UInt32 a=0; a<3; ++a )
                vertex.position[ a ] = BoxCorners[ BoxFaces[ f ][ k ] ][ a ];
            vertex.uv[ 0 ] = vertex.position[ 0 ] / 100.0f;
            vertex.uv[ 1 ] = vertex.position[ 1 ] / 100.0f;
            vertex.lightMapUv[ 0 ] = vertex.uv[ 0 ] * 0.5f;
            vertex.lightMapUv[ 1 ] = vertex.uv[ 1 ] * 0.5f;
            model.vertices.push_back( vertex );
        }
    }
    return model;
}

/*-------------------------------------------------------------------------*/

/** A package with a Level export and the Model of the box below it, in the layout asked for */
static void
BuildBoxPackage( Int32 ue4, Int32 rendering, bool owner, UInt32 nodeBytes, bool editor, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -7, ue4, 0 );
    writer.packageName = "/Game/Maps/Level";
    writer.packageFlags = editor ? 0 : 0x80000000;
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion(), rendering ) );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", 0, "Level" );
    const Int32 modelClass = writer.AddImport( "/Script/CoreUObject", "Class", 0, "Model" );
    const Int32 materialPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Materials/M_Wall0" );
    const Int32 material0 = writer.AddImport( "/Script/Engine", "Material", materialPackage, "M_Wall0" );
    const Int32 materialPackage1 = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Materials/M_Wall1" );
    const Int32 material1 = writer.AddImport( "/Script/Engine", "Material", materialPackage1, "M_Wall1" );

    CTestByteWriter levelBody;
    writer.BeginBody( levelBody );
    {
        CTestPropertyWriter p( levelBody, writer.names, writer.ue4, writer.ue5 );
        p.None();
    }
    const Int32 levelExport = writer.AddExport( levelClass, 0, "PersistentLevel", levelBody );

    CUnrealModel box = MakeBox();
    box.surfs[ 1 ].polyFlags = 0x100;
    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
    }
    body.Bool32( false );                       // guid flag
    body.U8( 0 ); body.U8( 0 );                 // strip flags
    for ( UInt32 a=0; a<3; ++a ) body.F32( 50.0f );
    for ( UInt32 a=0; a<3; ++a ) body.F32( 50.0f );
    body.F32( 90.0f );
    body.I32( 12 ); body.I32( (Int32) box.vectors.size() / 3 );
    for ( size_t v=0; v<box.vectors.size(); ++v ) body.F32( box.vectors[ v ] );
    body.I32( 12 ); body.I32( (Int32) box.points.size() / 3 );
    for ( size_t v=0; v<box.points.size(); ++v ) body.F32( box.points[ v ] );
    body.I32( (Int32) nodeBytes ); body.I32( (Int32) box.nodes.size() );
    for ( size_t n=0; n<box.nodes.size(); ++n )
    {
        const CUnrealModel::SNode& node = box.nodes[ n ];
        for ( UInt32 c=0; c<4; ++c ) body.F32( c < 3 ? node.plane[ c ] : 0.0f );
        body.I32( node.iVertPool ); body.I32( node.iSurf ); body.I32( node.iVertexIndex );
        body.U16( 0 ); body.U16( (UInt16) n ); body.I32( 0 );
        for ( UInt32 c=0; c<4; ++c ) body.I32( -1 );
        body.U8( 0 ); body.U8( 0 ); body.U8( (UInt8) node.numVertices ); body.U8( 0 );
        body.I32( -1 ); body.I32( -1 );
        if ( nodeBytes > 64 )
            body.Zero( nodeBytes - 64 );
    }
    if ( owner )
        body.I32( 0 );
    body.I32( (Int32) box.surfs.size() );
    for ( size_t sf=0; sf<box.surfs.size(); ++sf )
    {
        body.I32( 0 == sf ? material0 : ( 1 == sf ? material1 : 0 ) );
        body.U32( box.surfs[ sf ].polyFlags );
        body.I32( 0 ); body.I32( 0 ); body.I32( 6 ); body.I32( 7 );
        body.I32( -1 ); body.I32( 0 );
        body.Zero( 16 + 4 + 4 );
    }
    body.I32( 24 ); body.I32( (Int32) box.vertices.size() );
    for ( size_t v=0; v<box.vertices.size(); ++v )
    {
        body.I32( (Int32) v ); body.I32( 0 ); body.F32( 0.0f ); body.F32( 0.0f ); body.F32( 0.0f ); body.F32( 0.0f );
    }
    body.I32( 0 );                              // NumSharedSides
    if ( editor )
    {
        body.I32( 0 );
        body.I32( 4 ); body.I32( 0 );
        body.I32( 4 ); body.I32( 0 );
    }
    body.I32( 0 ); body.I32( 0 ); body.U32( (UInt32) box.vertices.size() );
    if ( rendering >= 26 )
    {
        body.I32( (Int32) box.vertices.size() );
        for ( size_t v=0; v<box.vertices.size(); ++v )
        {
            const CUnrealModel::SVertex& vertex = box.vertices[ v ];
            for ( UInt32 c=0; c<3; ++c ) body.F32( vertex.position[ c ] );
            for ( UInt32 c=0; c<3; ++c ) body.F32( 0.0f );
            body.F32( 0.0f ); body.F32( 0.0f ); body.F32( 1.0f ); body.F32( 1.0f );
            body.F32( vertex.uv[ 0 ] ); body.F32( vertex.uv[ 1 ] );
            body.F32( vertex.lightMapUv[ 0 ] ); body.F32( vertex.lightMapUv[ 1 ] );
        }
    }
    else
    {
        body.I32( 36 ); body.I32( (Int32) box.vertices.size() );
        for ( size_t v=0; v<box.vertices.size(); ++v )
        {
            const CUnrealModel::SVertex& vertex = box.vertices[ v ];
            for ( UInt32 c=0; c<3; ++c ) body.F32( vertex.position[ c ] );
            body.U32( 0x80808080 ); body.U32( 0xFF8080FF );
            body.F32( vertex.uv[ 0 ] ); body.F32( vertex.uv[ 1 ] );
            body.F32( vertex.lightMapUv[ 0 ] ); body.F32( vertex.lightMapUv[ 1 ] );
        }
    }
    writer.AddExport( modelClass, levelExport, "Model", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Model" );

    GUCEF_TESTFW_TESTCASE( "Model: a box in the layouts with 56 and 36 byte vertices, with and without the owner reference, and a node size that is not known" )
    try
    {
        struct SLayout { Int32 ue4; Int32 rendering; bool owner; UInt32 nodeBytes; bool editor; bool expectRead; };
        const SLayout layouts[] =
        {
            { 516, 26, false, 64, false, true },
            { 516, 19, false, 64, false, true },
            { 451, 19, true, 64, true, true },
            { 516, 26, false, 80, false, false }
        };
        for ( UInt32 l=0; l<sizeof( layouts ) / sizeof( layouts[ 0 ] ); ++l )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildBoxPackage( layouts[ l ].ue4, layouts[ l ].rendering, layouts[ l ].owner, layouts[ l ].nodeBytes, layouts[ l ].editor, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "model.uasset" ) );
            CUnrealModelReader reader;
            CUnrealModel model;
            const Int32 export0 = package.FindExport( "Model" );
            ASSERT_TRUE( export0 >= 0 );
            if ( !layouts[ l ].expectRead )
            {
                ASSERT_FALSE( reader.Read( package, (UInt32) export0, model ) );
                ASSERT_TRUE( reader.GetError().HasSubstr( "80" ) >= 0 && model.IsEmpty() );
                continue;
            }
            ASSERT_TRUE( reader.Read( package, (UInt32) export0, model ) );
            ASSERT_TRUE( 6 == model.nodes.size() && 24 == model.vertices.size() && 3 == model.surfs.size() && 8 == model.points.size() / 3 );
            ASSERT_TRUE( 12 == model.GetTriangleCount() );
            ASSERT_TRUE( model.surfs[ 0 ].materialPath.HasSubstr( "M_Wall" ) >= 0 && model.surfs[ 2 ].materialPath.IsNULLOrEmpty() );
            ASSERT_TRUE( 16 == model.nodes[ 4 ].iVertexIndex && 4 == model.nodes[ 4 ].numVertices && 0 == model.nodes[ 4 ].componentIndex );
            ASSERT_TRUE( 4 == model.nodes[ 5 ].numVertices && 20 == model.nodes[ 5 ].iVertexIndex );
            ASSERT_TRUE( Near( 100.0, model.vertices[ 1 ].position[ 0 ] ) && Near( 1.0, model.vertices[ 1 ].uv[ 0 ] ) );
            ASSERT_TRUE( Near( 50.0, model.boundsOrigin[ 0 ] ) && Near( 50.0, model.boundsExtent[ 2 ] ) );
            ASSERT_TRUE( 0x100 == model.surfs[ 1 ].polyFlags );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: the level model is the Model whose outer is the Level" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildBoxPackage( 516, 26, false, 64, false, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "model.uasset" ) );
        ASSERT_TRUE( -1 == CUnrealModelReader::FindLevelModel( package, (UInt32) package.FindExport( "Model" ) ) );
        ASSERT_TRUE( package.FindExport( "Model" ) == CUnrealModelReader::FindLevelModel( package, (UInt32) package.FindExport( "PersistentLevel" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: the converter makes one mesh per component with a submesh per material, both windings of two sided surfaces, no triangles for invisible surfaces and a triangle mesh collider of the solid ones" )
    try
    {
        CUnrealModel model = MakeBox();
        model.surfs[ 1 ].polyFlags = 0x100;                 // two sided
        model.surfs[ 2 ].polyFlags = 0x1;                   // invisible: collides, is not drawn
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Maps/Level.umap" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );
        const UInt32 level = scene.AddNode( "Level" );
        ASSERT_TRUE( CUnrealModelConverter::AddToScene( model, level, cache, scene, report ) );
        const Int32 bsp = scene.FindNode( "BSP" );
        ASSERT_TRUE( bsp >= 0 && scene.nodes[ (size_t) bsp ].parent == (Int32) level );
        const Int32 part = scene.FindNode( "BSP_0" );
        ASSERT_TRUE( part >= 0 && scene.nodes[ (size_t) part ].mesh >= 0 && 1 == scene.nodes[ (size_t) part ].colliders.size() );
        const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ (size_t) part ].mesh ];
        // surface 0: two faces of 2 triangles, surface 1 (two sided): two faces of 4, surface 2 (invisible): none
        UInt32 triangles = 0;
        for ( size_t sm=0; sm<mesh.subMeshes.size(); ++sm )
        {
            ASSERT_TRUE( mesh.subMeshes[ sm ].HasNormals() && mesh.subMeshes[ sm ].HasTangents() && mesh.subMeshes[ sm ].GetUvSetCount() >= 2 );
            triangles += mesh.subMeshes[ sm ].GetTriangleCount();
        }
        ASSERT_TRUE( 12 == triangles );
        ASSERT_TRUE( 2 == mesh.subMeshes.size() );
        const CAssetCollider& collider = scene.nodes[ (size_t) part ].colliders[ 0 ];
        ASSERT_TRUE( collider.IsMeshShape() && collider.meshIndex >= 0 );
        ASSERT_TRUE( 12 == scene.meshes[ (size_t) collider.meshIndex ].subMeshes[ 0 ].GetTriangleCount() );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "BSP: 6 nodes, 12 triangles drawn in 1 meshes, 1 triangle mesh colliders (2 invisible surfaces" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a model without nodes adds nothing and nodes outside the model are reported" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Maps/Level.umap" );
        CUnrealSceneAssetCache cache( resolver, GUCEF_NULL, CORE::CString::Empty, scene, report );
        CUnrealModel empty;
        ASSERT_FALSE( CUnrealModelConverter::AddToScene( empty, 0, cache, scene, report ) );
        ASSERT_TRUE( scene.nodes.empty() );
        CUnrealModel model = MakeBox();
        model.nodes[ 3 ].iVertexIndex = 1000;
        const UInt32 level = scene.AddNode( "Level" );
        ASSERT_TRUE( CUnrealModelConverter::AddToScene( model, level, cache, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "1 BSP nodes refer to surfaces" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
