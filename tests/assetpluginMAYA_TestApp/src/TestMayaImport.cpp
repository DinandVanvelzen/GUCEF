/*
 *  assetpluginMAYA_TestApp: tests of the importer "maya": synthetic ASCII and binary scene files through the importer into the model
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
#include <stdio.h>
#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "DVCPPOSWRAP.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"
#include "TestMayaSupport.h"
#include "TestMayaAscii.h"
#include "TestMayaBinary.h"
#include "TestMayaImport.h"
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

using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

static const Float32 HalfSqrt = 0.70710678f;

/*-------------------------------------------------------------------------*/

static bool
ImportBytes( const CORE::CString& text, const vector< UInt8 >& bytes, const CORE::CString& folder, const CORE::CString& file, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "maya", importer ) )
        return false;
    MakeWorkFolder( folder );
    const bool written = text.IsNULLOrEmpty() ? CTestMayaBinary::WriteBytes( folder + "/" + file, bytes ) : WriteWorkFile( folder + "/" + file, text.C_String(), text.ByteSize() - 1 );
    if ( !written )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, "work/" + folder, "work/" + folder + "_inter" ) )
        return false;
    return importer->Import( "work/" + folder + "/" + file, context, scene, report );
}

/*-------------------------------------------------------------------------*/

/** Writes the text as model.ma in a work folder and imports it with the importer "maya" */
static bool
ImportAscii( const CTestMayaAscii& ascii, const CORE::CString& folder, CAssetScene& scene, CConversionReport& report )
{
    return ImportBytes( ascii.GetText(), vector< UInt8 >(), folder, "model.ma", scene, report );
}

/*-------------------------------------------------------------------------*/

static bool
ImportBinary( const CTestMayaBinary& binary, const CORE::CString& folder, CAssetScene& scene, CConversionReport& report )
{
    return ImportBytes( CORE::CString::Empty, binary.GetBytes(), folder, "model.mb", scene, report );
}

/*-------------------------------------------------------------------------*/

static CTestMayaAscii
NewScene( const CORE::CString& linear = "centimeter", const CORE::CString& angular = "degree", const CORE::CString& time = "film" )
{
    CTestMayaAscii ascii;
    ascii.Header( "2020", linear, angular, time );
    return ascii;
}

/*-------------------------------------------------------------------------*/

/** The quaternion of a transform with its w above zero, so that the two signs of a rotation compare equal */
static bool
RotationIs( const MATH::TFloat32Transform3D& transform, Float32 x, Float32 y, Float32 z, Float32 w, Float32 tolerance = 1e-4f )
{
    Float32 q[ 4 ] = { transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w };
    if ( q[ 3 ] < 0.0f || ( 0.0f == q[ 3 ] && q[ 0 ] < 0.0f ) )
        for ( UInt32 c=0; c<4; ++c )
            q[ c ] = -q[ c ];
    Float32 e[ 4 ] = { x, y, z, w };
    if ( e[ 3 ] < 0.0f || ( 0.0f == e[ 3 ] && e[ 0 ] < 0.0f ) )
        for ( UInt32 c=0; c<4; ++c )
            e[ c ] = -e[ c ];
    return Near( q[ 0 ], e[ 0 ], tolerance ) && Near( q[ 1 ], e[ 1 ], tolerance ) && Near( q[ 2 ], e[ 2 ], tolerance ) && Near( q[ 3 ], e[ 3 ], tolerance );
}

/*-------------------------------------------------------------------------*/

static bool
PositionIs( const MATH::TFloat32Transform3D& transform, Float32 x, Float32 y, Float32 z, Float32 tolerance = 1e-4f )
{
    return Near( transform.position.x, x, tolerance ) && Near( transform.position.y, y, tolerance ) && Near( transform.position.z, z, tolerance );
}

/*-------------------------------------------------------------------------*/

static Int32
FindMaterial( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t m=0; m<scene.materials.size(); ++m )
        if ( scene.materials[ m ].name == name )
            return (Int32) m;
    return -1;
}

/*-------------------------------------------------------------------------*/

static const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& animation, UInt32 node, TAnimationPath path )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The unit cube: the points of its eight corners and its six faces, counterclockwise as seen from outside */
static void
CubeGeometry( vector< Float64 >& positions, vector< vector< UInt32 > >& faces )
{
    const Float64 points[ 24 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0, 0,0,1, 1,0,1, 1,1,1, 0,1,1 };
    positions.assign( points, points + 24 );
    const UInt32 sides[ 6 ][ 4 ] = { { 0, 3, 2, 1 }, { 4, 5, 6, 7 }, { 0, 1, 5, 4 }, { 3, 7, 6, 2 }, { 0, 4, 7, 3 }, { 1, 2, 6, 5 } };
    faces.clear();
    for ( UInt32 f=0; f<6; ++f )
        faces.push_back( vector< UInt32 >( sides[ f ], sides[ f ] + 4 ) );
}

/*-------------------------------------------------------------------------*/

/** A transform with a mesh shape of the cube; 'uvs' gives the texture coordinates of the 24 corners when set */
static void
AddCube( CTestMayaAscii& ascii, const CORE::CString& transformName, const CORE::CString& shapeName, bool soft, bool withUvs, const CORE::CString& parent = CORE::CString::Empty )
{
    vector< Float64 > positions;
    vector< vector< UInt32 > > faces;
    CubeGeometry( positions, faces );
    vector< Float64 > uvs;
    if ( withUvs )
        for ( UInt32 c=0; c<24; ++c )
        {
            uvs.push_back( (Float64) c / 32.0 );
            uvs.push_back( 0.25 );
        }
    ascii.CreateNode( "transform", transformName, parent );
    ascii.CreateNode( "mesh", shapeName, transformName );
    ascii.SetMeshGeometry( shapeName, positions, faces, soft, uvs );
}

/*-------------------------------------------------------------------------*/

/** Whether every triangle faces the way that the normals of its vertices point */
static bool
TrianglesFollowNormals( const CAssetSubMesh& subMesh )
{
    for ( size_t t=0; t+2<subMesh.indices.size(); t += 3 )
    {
        const UInt32 i0 = subMesh.indices[ t ];
        const UInt32 i1 = subMesh.indices[ t + 1 ];
        const UInt32 i2 = subMesh.indices[ t + 2 ];
        const Float32* a = &subMesh.positions[ i0 * 3 ];
        const Float32* b = &subMesh.positions[ i1 * 3 ];
        const Float32* c = &subMesh.positions[ i2 * 3 ];
        const Float32 u[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
        const Float32 v[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
        const Float32 n[ 3 ] = { u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ] };
        const Float32* normal = &subMesh.normals[ i0 * 3 ];
        if ( n[ 0 ] * normal[ 0 ] + n[ 1 ] * normal[ 1 ] + n[ 2 ] * normal[ 2 ] <= 0.0f )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static Int32
FindVertex( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z )
{
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        if ( Near( subMesh.positions[ v*3 ], x ) && Near( subMesh.positions[ v*3+1 ], y ) && Near( subMesh.positions[ v*3+2 ], z ) )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

static void
TestPluginEntry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer \"maya\" is registered, takes .ma and .mb files only, declares the model kind and recognises a folder of Maya files as a model pack" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "maya", importer ) );
        ASSERT_TRUE( "maya" == importer->GetName() && 1 == importer->GetVersion() );

        CAssetPackContext any;
        ASSERT_TRUE( importer->CanImport( "pack/scene.ma", any ) && importer->CanImport( "pack/scene.mb", any ) && importer->CanImport( "pack/SCENE.MA", any ) );
        ASSERT_FALSE( importer->CanImport( "pack/scene.mel", any ) || importer->CanImport( "pack/scene.max", any ) || importer->CanImport( "pack/ma", any ) );

        TAssetFileKindVector declared;
        importer->GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:test" );
        ASSERT_TRUE( ASSETKIND_MODEL == kinds.GetKindOfPath( "a.ma" ) && ASSETKIND_MODEL == kinds.GetKindOfPath( "a.mb" ) );

        CAssetPackListing listing;
        listing.AddFile( "models/scene.mb" );
        listing.AddFile( "models/scene.png" );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer->RecognisePack( listing, profile ) && "model-pack" == profile.packType );
        CAssetPackListing other;
        other.AddFile( "models/scene.png" );
        CAssetPackProfile none;
        ASSERT_FALSE( importer->RecognisePack( other, none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUnitsAndFacts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Facts: the units of the file set the unit of the scene, the version and the file information are kept, the up axis is reported as assumed" )
    try
    {
        {
            CTestMayaAscii ascii = NewScene( "meter", "radian", "pal" );
            ascii.CreateNode( "transform", "unit" );
            ascii.SetAttr( ".r", "-type \"double3\" 0 1.5707963267948966 0" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "units1", scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 1.0f ) );
            ASSERT_TRUE( MATH::SIGNEDAXIS_POSITIVE_X == scene.coordinateSystem.GetRightAxis() && MATH::SIGNEDAXIS_POSITIVE_Y == scene.coordinateSystem.GetUpAxis() && MATH::SIGNEDAXIS_NEGATIVE_Z == scene.coordinateSystem.GetForwardAxis() );
            REQUIRE( 1 == scene.nodes.size() );
            // an angle in radians
            ASSERT_TRUE( RotationIs( scene.nodes[ 0 ].transform, 0.0f, HalfSqrt, 0.0f, HalfSqrt ) );
            ASSERT_TRUE( "ma" == scene.provenance.sourceFormat && "2020" == scene.provenance.sourceFormatVersion && "maya" == scene.provenance.importerName );
            const CORE::CDataNode* facts = scene.extras.FindChild( "maya" );
            REQUIRE( GUCEF_NULL != facts );
            ASSERT_TRUE( "2020" == facts->GetAttributeValue( "version" ).AsString() && "meter" == facts->GetAttributeValue( "linearUnit" ).AsString() && "pal" == facts->GetAttributeValue( "timeUnit" ).AsString() );
            const CORE::CDataNode* info = facts->FindChild( "fileInfo" );
            REQUIRE( GUCEF_NULL != info );
            ASSERT_TRUE( "maya" == info->GetAttributeValue( "application" ).AsString() );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "up" ) >= 1 );
        }
        {
            CTestMayaAscii ascii = NewScene( "centimeter" );
            ascii.CreateNode( "transform", "unit" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "units2", scene, report ) );
            ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 100.0f ) );
        }
        {
            CTestMayaAscii ascii = NewScene( "furlong", "degree", "fortnight" );
            ascii.CreateNode( "transform", "unit" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "units3", scene, report ) );
            ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 100.0f ) );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "furlong" ) >= 1 && CountReportItems( report, REPORTITEM_WARNING, "fortnight" ) >= 1 );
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
TestTransforms( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Transform: translation, rotation in degrees, scale, rotate order, pivots, pivot translations and the joint orient are composed as Maya composes them" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "plain" );
        ascii.SetAttr( ".t", "-type \"double3\" 1 2 3" );
        ascii.SetAttr( ".r", "-type \"double3\" 0 90 0" );
        ascii.SetAttr( ".s", "-type \"double3\" 2 2 2" );
        // the rotation about X first, then about Y
        ascii.CreateNode( "transform", "xyz" );
        ascii.SetAttr( ".r", "-type \"double3\" 90 90 0" );
        ascii.CreateNode( "transform", "zyx" );
        ascii.SetAttr( ".ro", "5" );
        ascii.SetAttr( ".r", "-type \"double3\" 90 90 0" );
        // a rotation of 90 degrees about Z around the pivot (1, 0, 0)
        ascii.CreateNode( "transform", "pivot" );
        ascii.SetAttr( ".rp", "-type \"double3\" 1 0 0" );
        ascii.SetAttr( ".rz", "90" );
        ascii.CreateNode( "transform", "pivotShift" );
        ascii.SetAttr( ".rpt", "-type \"double3\" 0 0 5" );
        ascii.SetAttr( ".t", "-type \"double3\" 1 0 0" );
        ascii.CreateNode( "transform", "scalePivot" );
        ascii.SetAttr( ".sp", "-type \"double3\" 1 0 0" );
        ascii.SetAttr( ".s", "-type \"double3\" 2 1 1" );
        ascii.CreateNode( "joint", "bone" );
        ascii.SetAttr( ".jo", "-type \"double3\" 0 0 90" );
        ascii.SetAttr( ".r", "-type \"double3\" 0 90 0" );
        // the parts of the vectors set one by one, as Maya writes the keyed ones
        ascii.CreateNode( "transform", "parts" );
        ascii.SetAttr( ".tx", "4" );
        ascii.SetAttr( ".sy", "3" );
        ascii.CreateNode( "transform", "child", "plain" );
        ascii.SetAttr( ".t", "-type \"double3\" 0 1 0" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "transforms", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        REQUIRE( 9 == scene.nodes.size() );
        ASSERT_TRUE( 8 == scene.rootNodes.size() );

        const MATH::TFloat32Transform3D& plain = scene.nodes[ (size_t) scene.FindNode( "plain" ) ].transform;
        ASSERT_TRUE( PositionIs( plain, 1.0f, 2.0f, 3.0f ) && Near( plain.scale.x, 2.0f ) && Near( plain.scale.y, 2.0f ) && Near( plain.scale.z, 2.0f ) );
        ASSERT_TRUE( RotationIs( plain, 0.0f, HalfSqrt, 0.0f, HalfSqrt ) );

        // the first axis of the order is applied first
        ASSERT_TRUE( RotationIs( scene.nodes[ (size_t) scene.FindNode( "xyz" ) ].transform, 0.5f, 0.5f, -0.5f, 0.5f ) );
        ASSERT_TRUE( RotationIs( scene.nodes[ (size_t) scene.FindNode( "zyx" ) ].transform, 0.5f, 0.5f, 0.5f, 0.5f ) );

        const MATH::TFloat32Transform3D& pivot = scene.nodes[ (size_t) scene.FindNode( "pivot" ) ].transform;
        ASSERT_TRUE( PositionIs( pivot, 1.0f, -1.0f, 0.0f ) && RotationIs( pivot, 0.0f, 0.0f, HalfSqrt, HalfSqrt ) );
        ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) scene.FindNode( "pivotShift" ) ].transform, 1.0f, 0.0f, 5.0f ) );
        const MATH::TFloat32Transform3D& scalePivot = scene.nodes[ (size_t) scene.FindNode( "scalePivot" ) ].transform;
        ASSERT_TRUE( PositionIs( scalePivot, -1.0f, 0.0f, 0.0f ) && Near( scalePivot.scale.x, 2.0f ) && Near( scalePivot.scale.y, 1.0f ) );

        // the joint orient is applied after the rotation
        ASSERT_TRUE( RotationIs( scene.nodes[ (size_t) scene.FindNode( "bone" ) ].transform, -0.5f, 0.5f, 0.5f, 0.5f ) );

        const MATH::TFloat32Transform3D& parts = scene.nodes[ (size_t) scene.FindNode( "parts" ) ].transform;
        ASSERT_TRUE( PositionIs( parts, 4.0f, 0.0f, 0.0f ) && Near( parts.scale.x, 1.0f ) && Near( parts.scale.y, 3.0f ) && Near( parts.scale.z, 1.0f ) );

        const Int32 plainIndex = scene.FindNode( "plain" );
        const Int32 childIndex = scene.FindNode( "child" );
        REQUIRE( plainIndex >= 0 && childIndex >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) childIndex ].parent == plainIndex && 1 == scene.nodes[ (size_t) plainIndex ].children.size() && PositionIs( scene.nodes[ (size_t) childIndex ].transform, 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( "joint" == scene.nodes[ (size_t) scene.FindNode( "bone" ) ].extras.FindChild( "maya" )->GetAttributeValue( "type" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTransformReports( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Transform: shear, a node that does not inherit and a hidden node are in the report, not silently dropped" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "sheared" );
        ascii.SetAttr( ".sh", "-type \"double3\" 0.5 0 0" );
        ascii.CreateNode( "transform", "loose" );
        ascii.SetAttr( ".it", "no" );
        ascii.CreateNode( "transform", "hidden" );
        ascii.Line( "\tsetAttr -k off \".tx\";" );
        ascii.SetAttr( ".v", "no" );
        ascii.CreateNode( "transform", "shown" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "transformreports", scene, report ) );
        REQUIRE( 4 == scene.nodes.size() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "shear" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "inherit" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "hidden" ) >= 1 );
        const CORE::CDataNode* facts = scene.nodes[ (size_t) scene.FindNode( "hidden" ) ].extras.FindChild( "maya" );
        REQUIRE( GUCEF_NULL != facts );
        ASSERT_FALSE( facts->GetAttributeValue( "visible" ).AsBool( true ) );
        ASSERT_TRUE( GUCEF_NULL == scene.nodes[ (size_t) scene.FindNode( "shown" ) ].extras.FindChild( "maya" )->FindChild( "visible" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHierarchy( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Hierarchy: nested nodes, the same name under two parents, the start up cameras and renamed nodes" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "persp", CORE::CString::Empty, true );
        ascii.CreateNode( "camera", "perspShape", "persp", true );
        ascii.CreateNode( "transform", "g1" );
        ascii.CreateNode( "transform", "g2" );
        ascii.CreateNode( "transform", "item", "g1" );
        ascii.SetAttr( ".t", "-type \"double3\" 1 0 0" );
        ascii.CreateNode( "transform", "item", "g2" );
        ascii.SetAttr( ".t", "-type \"double3\" 2 0 0" );
        ascii.CreateNode( "transform", "deep", "|g2|item" );
        ascii.CreateNode( "transform", "old" );
        ascii.Line( "rename \"old\" \"renamed\";" );
        ascii.CreateNode( "transform", "mover" );
        ascii.Line( "parent \"mover\" \"g1\";" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "hierarchy", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        // g1, g2, item, item, deep, renamed, mover: the start up camera is no part of the scene
        REQUIRE( 7 == scene.nodes.size() );
        ASSERT_TRUE( scene.cameras.empty() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_INFO, "start up" ) >= 1 );
        const Int32 g1 = scene.FindNode( "g1" );
        const Int32 g2 = scene.FindNode( "g2" );
        REQUIRE( g1 >= 0 && g2 >= 0 );
        ASSERT_TRUE( 2 == scene.nodes[ (size_t) g1 ].children.size() && 1 == scene.nodes[ (size_t) g2 ].children.size() );
        const UInt32 firstItem = scene.nodes[ (size_t) g1 ].children[ 0 ];
        const UInt32 secondItem = scene.nodes[ (size_t) g2 ].children[ 0 ];
        ASSERT_TRUE( "item" == scene.nodes[ firstItem ].name && "item" == scene.nodes[ secondItem ].name );
        ASSERT_TRUE( Near( scene.nodes[ firstItem ].transform.position.x, 1.0f ) && Near( scene.nodes[ secondItem ].transform.position.x, 2.0f ) );
        ASSERT_TRUE( 1 == scene.nodes[ secondItem ].children.size() && "deep" == scene.nodes[ scene.nodes[ secondItem ].children[ 0 ] ].name );
        ASSERT_TRUE( scene.FindNode( "renamed" ) >= 0 && scene.FindNode( "old" ) < 0 );
        ASSERT_TRUE( "mover" == scene.nodes[ scene.nodes[ (size_t) g1 ].children[ 1 ] ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStoredMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: the stored points and faces become triangles that face outward, hard edges split the normals, soft edges share them, the texture coordinates are flipped to v downwards" )
    try
    {
        {
            CTestMayaAscii ascii = NewScene();
            AddCube( ascii, "hardCube", "hardCubeShape", false, true );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshhard", scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            // the shape is on the node of its transform
            REQUIRE( 1 == scene.nodes.size() && 1 == scene.meshes.size() && 0 == scene.nodes[ 0 ].mesh );
            ASSERT_TRUE( "hardCubeShape" == scene.meshes[ 0 ].name );
            REQUIRE( 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& cube = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( 12 == cube.GetTriangleCount() && 24 == cube.GetVertexCount() && cube.HasNormals() );
            ASSERT_TRUE( TrianglesFollowNormals( cube ) );
            // a hard edge: the normal of a vertex is the normal of its face
            for ( UInt32 v=0; v<cube.GetVertexCount(); ++v )
            {
                const Float32 length = (Float32) sqrt( cube.normals[ v*3 ] * cube.normals[ v*3 ] + cube.normals[ v*3+1 ] * cube.normals[ v*3+1 ] + cube.normals[ v*3+2 ] * cube.normals[ v*3+2 ] );
                ASSERT_TRUE( Near( length, 1.0f, 1e-4f ) );
                const Float32 axes = (Float32) ( fabs( cube.normals[ v*3 ] ) + fabs( cube.normals[ v*3+1 ] ) + fabs( cube.normals[ v*3+2 ] ) );
                ASSERT_TRUE( Near( axes, 1.0f, 1e-4f ) );
            }
            // the texture coordinates: u is the corner number over 32 and v = 1 - 0.25
            REQUIRE( 1 == cube.GetUvSetCount() && cube.uvSets[ 0 ].size() == (size_t) cube.GetVertexCount() * 2 );
            for ( UInt32 v=0; v<cube.GetVertexCount(); ++v )
                ASSERT_TRUE( Near( cube.uvSets[ 0 ][ v*2+1 ], 0.75f ) && cube.uvSets[ 0 ][ v*2 ] >= 0.0f && cube.uvSets[ 0 ][ v*2 ] <= 24.0f / 32.0f );
        }
        {
            CTestMayaAscii ascii = NewScene();
            AddCube( ascii, "softCube", "softCubeShape", true, false );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshsoft", scene, report ) );
            REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
            const CAssetSubMesh& cube = scene.meshes[ 0 ].subMeshes[ 0 ];
            // soft edges all around: one vertex per point with the average of the normals of its three faces
            ASSERT_TRUE( 12 == cube.GetTriangleCount() && 8 == cube.GetVertexCount() && 0 == cube.GetUvSetCount() );
            ASSERT_TRUE( TrianglesFollowNormals( cube ) );
            const Int32 corner = FindVertex( cube, 1.0f, 1.0f, 1.0f );
            REQUIRE( corner >= 0 );
            ASSERT_TRUE( Near( cube.normals[ corner*3 ], 0.57735f, 1e-3f ) && Near( cube.normals[ corner*3+1 ], 0.57735f, 1e-3f ) && Near( cube.normals[ corner*3+2 ], 0.57735f, 1e-3f ) );
            const Int32 origin = FindVertex( cube, 0.0f, 0.0f, 0.0f );
            REQUIRE( origin >= 0 );
            ASSERT_TRUE( Near( cube.normals[ origin*3 ], -0.57735f, 1e-3f ) && Near( cube.normals[ origin*3+1 ], -0.57735f, 1e-3f ) && Near( cube.normals[ origin*3+2 ], -0.57735f, 1e-3f ) );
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
TestMeshDetails( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: the tweak offsets move the points, the normals that were set on the mesh are used, polygons that are no triangles are triangulated, holes and colour sets are reported" )
    try
    {
        {
            CTestMayaAscii ascii = NewScene();
            AddCube( ascii, "tweaked", "tweakedShape", true, false );
            ascii.Line( "select -ne \"tweakedShape\";" );
            ascii.SetAttr( ".pt[0]", "-type \"float3\" 0.5 0 0" );
            ascii.SetAttr( ".clr[0].clrn", "-type \"string\" \"colorSet1\"" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshtweak", scene, report ) );
            REQUIRE( 1 == scene.meshes.size() );
            const CAssetSubMesh& cube = scene.meshes[ 0 ].subMeshes[ 0 ];
            ASSERT_TRUE( FindVertex( cube, 0.5f, 0.0f, 0.0f ) >= 0 && FindVertex( cube, 0.0f, 0.0f, 0.0f ) < 0 );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "colour sets" ) >= 1 );
        }
        {
            CTestMayaAscii ascii = NewScene();
            AddCube( ascii, "locked", "lockedShape", true, false );
            ascii.Line( "select -ne \"lockedShape\";" );
            CORE::CString normals;
            for ( UInt32 c=0; c<24; ++c )
                normals += c > 0 ? " 0 0 1" : "0 0 1";
            ascii.Line( "\tsetAttr -s 24 \".n[0:23]\" -type \"float3\" " + normals + ";" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshlocked", scene, report ) );
            REQUIRE( 1 == scene.meshes.size() );
            const CAssetSubMesh& cube = scene.meshes[ 0 ].subMeshes[ 0 ];
            for ( UInt32 v=0; v<cube.GetVertexCount(); ++v )
                ASSERT_TRUE( Near( cube.normals[ v*3 ], 0.0f ) && Near( cube.normals[ v*3+1 ], 0.0f ) && Near( cube.normals[ v*3+2 ], 1.0f ) );
        }
        {
            // a pentagon and a triangle in the XY plane
            CTestMayaAscii ascii = NewScene();
            vector< Float64 > positions;
            const Float64 points[ 21 ] = { 0,0,0, 2,0,0, 3,1,0, 1.5,2,0, -0.5,1,0, 4,0,0, 3,-1,0 };
            positions.assign( points, points + 21 );
            vector< vector< UInt32 > > faces;
            const UInt32 pentagon[ 5 ] = { 0, 1, 2, 3, 4 };
            const UInt32 triangle[ 3 ] = { 1, 5, 2 };
            faces.push_back( vector< UInt32 >( pentagon, pentagon + 5 ) );
            faces.push_back( vector< UInt32 >( triangle, triangle + 3 ) );
            ascii.CreateNode( "transform", "poly" );
            ascii.CreateNode( "mesh", "polyShape", "poly" );
            ascii.SetMeshGeometry( "polyShape", positions, faces, false, vector< Float64 >() );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshpoly", scene, report ) );
            REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
            ASSERT_TRUE( 4 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
            ASSERT_TRUE( TrianglesFollowNormals( scene.meshes[ 0 ].subMeshes[ 0 ] ) );
        }
        {
            // a face with a hole: the face is converted, the hole is in the report
            CTestMayaAscii ascii = NewScene();
            ascii.CreateNode( "transform", "holey" );
            ascii.CreateNode( "mesh", "holeyShape", "holey" );
            ascii.Line( "select -ne \"holeyShape\";" );
            ascii.Line( "\tsetAttr -s 8 \".vt[0:7]\" 0 0 0 4 0 0 4 4 0 0 4 0 1 1 0 1 3 0 3 3 0 3 1 0;" );
            ascii.Line( "\tsetAttr -s 8 \".ed[0:7]\" 0 1 0 1 2 0 2 3 0 3 0 0 4 5 0 5 6 0 6 7 0 7 4 0;" );
            ascii.Line( "\tsetAttr -s 1 \".fc[0]\" -type \"polyFaces\" f 4 0 1 2 3 h 4 4 5 6 7;" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "meshhole", scene, report ) );
            REQUIRE( 1 == scene.meshes.size() );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "hole" ) >= 1 );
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
TestConstructionHistory( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: a shape that only has construction history is reported with the reason, a shape with stored geometry next to it is converted" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "pCube1" );
        ascii.CreateNode( "mesh", "pCubeShape1", "pCube1" );
        ascii.CreateNode( "polyCube", "polyCube1" );
        ascii.ConnectAttr( "polyCube1.out", "pCubeShape1.i" );
        ascii.CreateNode( "transform", "pCube2" );
        ascii.CreateNode( "mesh", "pCubeShape2", "pCube2" );
        ascii.CreateNode( "transform", "stored" );
        ascii.CreateNode( "mesh", "storedShape", "stored" );
        vector< Float64 > positions;
        vector< vector< UInt32 > > faces;
        CubeGeometry( positions, faces );
        ascii.SetMeshGeometry( "storedShape", positions, faces, false, vector< Float64 >() );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "history", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 3 == scene.nodes.size() );
        ASSERT_TRUE( 1 == scene.meshes.size() && scene.nodes[ (size_t) scene.FindNode( "stored" ) ].mesh >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "pCube1" ) ].mesh < 0 && scene.nodes[ (size_t) scene.FindNode( "pCube2" ) ].mesh < 0 );
        // the first names the node that drives it, the second has nothing
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "construction history" ) >= 2 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "polyCube" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShadingGroups( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: shading groups of a whole shape and of faces give the materials, lambert, blinn, phong, surface shader and standard surface map to metallic-roughness, transparency becomes alpha" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        AddCube( ascii, "whole", "wholeShape", false, false );
        AddCube( ascii, "split", "splitShape", false, false );
        AddCube( ascii, "second", "secondShape", false, false );

        ascii.CreateNode( "lambert", "red" );
        ascii.SetAttr( ".c", "-type \"float3\" 1 0 0" );
        ascii.SetAttr( ".dc", "1" );
        ascii.SetAttr( ".ic", "-type \"float3\" 0.25 0 0" );
        ascii.CreateNode( "shadingEngine", "redSG" );
        ascii.ConnectAttr( "red.oc", "redSG.ss" );
        ascii.ConnectAttr( "wholeShape.iog", "redSG.dsm", true );
        ascii.ConnectAttr( "secondShape.iog", "redSG.dsm", true );

        ascii.CreateNode( "blinn", "glossy" );
        ascii.SetAttr( ".c", "-type \"float3\" 0 0 1" );
        ascii.SetAttr( ".dc", "0.5" );
        ascii.SetAttr( ".ec", "0.4" );
        ascii.SetAttr( ".it", "-type \"float3\" 0.5 0.5 0.5" );
        ascii.CreateNode( "shadingEngine", "glossySG" );
        ascii.ConnectAttr( "glossy.oc", "glossySG.ss" );

        ascii.CreateNode( "phong", "shiny" );
        ascii.SetAttr( ".cp", "18" );
        ascii.CreateNode( "shadingEngine", "shinySG" );
        ascii.ConnectAttr( "shiny.oc", "shinySG.ss" );

        // the first three faces in one group, the other three in another
        ascii.ConnectAttr( "splitShape.iog[0].og[0]", "glossySG.dsm", true );
        ascii.ConnectAttr( "splitShape.iog[0].og[1]", "shinySG.dsm", true );
        ascii.Line( "select -ne \"splitShape\";" );
        ascii.SetAttr( ".iog[0].og[0].gcl", "-type \"componentList\" 1 \"f[0:2]\"" );
        ascii.SetAttr( ".iog[0].og[1].gcl", "-type \"componentList\" 2 \"f[3]\" \"f[4:5]\"" );

        ascii.CreateNode( "surfaceShader", "flat" );
        ascii.SetAttr( ".oc", "-type \"float3\" 0 1 0" );
        ascii.CreateNode( "shadingEngine", "flatSG" );
        ascii.ConnectAttr( "flat.oc", "flatSG.ss" );
        AddCube( ascii, "flatCube", "flatCubeShape", false, false );
        ascii.ConnectAttr( "flatCubeShape.iog", "flatSG.dsm", true );

        ascii.CreateNode( "standardSurface", "metal" );
        ascii.SetAttr( ".bc", "-type \"float3\" 0.2 0.4 0.6" );
        ascii.SetAttr( ".m", "1" );
        ascii.SetAttr( ".sr", "0.35" );
        ascii.CreateNode( "shadingEngine", "metalSG" );
        ascii.ConnectAttr( "metal.oc", "metalSG.ss" );
        AddCube( ascii, "metalCube", "metalCubeShape", false, false );
        ascii.ConnectAttr( "metalCubeShape.iog", "metalSG.dsm", true );

        AddCube( ascii, "defaultCube", "defaultCubeShape", false, false );
        ascii.Line( "select -ne :initialShadingGroup;" );
        ascii.SetAttr( ".ro", "yes" );
        ascii.ConnectAttr( "defaultCubeShape.iog", ":initialShadingGroup.dsm", true );
        ascii.CreateNode( "transform", "bare" );
        ascii.CreateNode( "mesh", "bareShape", "bare" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "materials", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 red = FindMaterial( scene, "red" );
        REQUIRE( red >= 0 );
        const CAssetMaterial& redMaterial = scene.materials[ (size_t) red ];
        ASSERT_TRUE( Near( redMaterial.baseColorFactor[ 0 ], 1.0f ) && Near( redMaterial.baseColorFactor[ 1 ], 0.0f ) && Near( redMaterial.baseColorFactor[ 2 ], 0.0f ) && Near( redMaterial.baseColorFactor[ 3 ], 1.0f ) );
        ASSERT_TRUE( Near( redMaterial.metallicFactor, 0.0f ) && Near( redMaterial.roughnessFactor, 1.0f ) && Near( redMaterial.emissiveFactor[ 0 ], 0.25f ) );
        ASSERT_TRUE( ALPHAMODE_OPAQUE == redMaterial.alphaMode );

        // two shapes in one group
        const Int32 whole = scene.FindNode( "whole" );
        const Int32 second = scene.FindNode( "second" );
        REQUIRE( whole >= 0 && second >= 0 && scene.nodes[ (size_t) whole ].mesh >= 0 && scene.nodes[ (size_t) second ].mesh >= 0 );
        ASSERT_TRUE( red == scene.meshes[ (size_t) scene.nodes[ (size_t) whole ].mesh ].subMeshes[ 0 ].materialIndex );
        ASSERT_TRUE( red == scene.meshes[ (size_t) scene.nodes[ (size_t) second ].mesh ].subMeshes[ 0 ].materialIndex );

        const Int32 glossy = FindMaterial( scene, "glossy" );
        const Int32 shiny = FindMaterial( scene, "shiny" );
        REQUIRE( glossy >= 0 && shiny >= 0 );
        const CAssetMaterial& glossyMaterial = scene.materials[ (size_t) glossy ];
        ASSERT_TRUE( Near( glossyMaterial.baseColorFactor[ 2 ], 0.5f ) && Near( glossyMaterial.roughnessFactor, 0.4f ) );
        ASSERT_TRUE( Near( glossyMaterial.baseColorFactor[ 3 ], 0.5f ) && ALPHAMODE_BLEND == glossyMaterial.alphaMode );
        ASSERT_TRUE( Near( scene.materials[ (size_t) shiny ].roughnessFactor, (Float32) sqrt( 2.0 / 20.0 ), 1e-4f ) );

        // the faces of the split shape: two submeshes, one per group
        const Int32 split = scene.FindNode( "split" );
        REQUIRE( split >= 0 && scene.nodes[ (size_t) split ].mesh >= 0 );
        const CAssetMesh& splitMesh = scene.meshes[ (size_t) scene.nodes[ (size_t) split ].mesh ];
        REQUIRE( 2 == splitMesh.subMeshes.size() );
        ASSERT_TRUE( splitMesh.subMeshes[ 0 ].materialIndex != splitMesh.subMeshes[ 1 ].materialIndex );
        ASSERT_TRUE( 6 == splitMesh.subMeshes[ 0 ].GetTriangleCount() && 6 == splitMesh.subMeshes[ 1 ].GetTriangleCount() );
        ASSERT_TRUE( ( glossy == splitMesh.subMeshes[ 0 ].materialIndex && shiny == splitMesh.subMeshes[ 1 ].materialIndex ) || ( shiny == splitMesh.subMeshes[ 0 ].materialIndex && glossy == splitMesh.subMeshes[ 1 ].materialIndex ) );

        const Int32 flat = FindMaterial( scene, "flat" );
        REQUIRE( flat >= 0 );
        ASSERT_TRUE( scene.materials[ (size_t) flat ].unlit && Near( scene.materials[ (size_t) flat ].baseColorFactor[ 1 ], 1.0f ) );

        const Int32 metal = FindMaterial( scene, "metal" );
        REQUIRE( metal >= 0 );
        ASSERT_TRUE( Near( scene.materials[ (size_t) metal ].metallicFactor, 1.0f ) && Near( scene.materials[ (size_t) metal ].roughnessFactor, 0.35f ) );
        ASSERT_TRUE( Near( scene.materials[ (size_t) metal ].baseColorFactor[ 0 ], 0.2f ) && Near( scene.materials[ (size_t) metal ].baseColorFactor[ 2 ], 0.6f ) );

        // the group of every scene stands for a grey material, and a shape in no group has none
        const Int32 defaultMaterial = FindMaterial( scene, "lambert1" );
        REQUIRE( defaultMaterial >= 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "default shading group" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "metallic-roughness" ) >= 2 );
        const Int32 bare = scene.FindNode( "bare" );
        ASSERT_TRUE( bare >= 0 && scene.nodes[ (size_t) bare ].mesh < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTextures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: file textures on the colour, the incandescence and the bump of a material resolve to files of the pack with their placement, missing files and height bumps are reported" )
    try
    {
        // a stand-in file for the texture: the importer checks that the pack has it
        const UInt8 pixel[ 4 ] = { 1, 2, 3, 4 };
        MakeWorkFolder( "textures" );
        REQUIRE( WriteWorkFile( "textures/sourceimages/wood.png", pixel, 4 ) );
        REQUIRE( WriteWorkFile( "textures/sourceimages/wood_n.png", pixel, 4 ) );
        REQUIRE( WriteWorkFile( "textures/sourceimages/glow.png", pixel, 4 ) );

        CTestMayaAscii ascii = NewScene();
        AddCube( ascii, "box", "boxShape", false, false );
        ascii.CreateNode( "lambert", "wood" );
        ascii.CreateNode( "file", "woodFile" );
        ascii.SetAttr( ".ftn", "-type \"string\" \"D:/projects/old/sourceimages/wood.png\"" );
        ascii.CreateNode( "place2dTexture", "woodPlace" );
        ascii.SetAttr( ".re", "-type \"float2\" 2 3" );
        ascii.SetAttr( ".o", "-type \"float2\" 0.5 0.25" );
        ascii.ConnectAttr( "woodPlace.o", "woodFile.uv" );
        ascii.ConnectAttr( "woodFile.oc", "wood.c" );
        ascii.CreateNode( "file", "glowFile" );
        ascii.SetAttr( ".ftn", "-type \"string\" \"sourceimages/glow.png\"" );
        ascii.ConnectAttr( "glowFile.oc", "wood.ic" );
        ascii.CreateNode( "bump2d", "woodBump" );
        ascii.SetAttr( ".bi", "1" );
        ascii.SetAttr( ".bd", "0.5" );
        ascii.CreateNode( "file", "normalFile" );
        ascii.SetAttr( ".ftn", "-type \"string\" \"sourceimages/wood_n.png\"" );
        ascii.ConnectAttr( "normalFile.oa", "woodBump.bv" );
        ascii.ConnectAttr( "woodBump.o", "wood.n" );
        ascii.CreateNode( "shadingEngine", "woodSG" );
        ascii.ConnectAttr( "wood.oc", "woodSG.ss" );
        ascii.ConnectAttr( "boxShape.iog", "woodSG.dsm", true );

        // a second material with a missing file and a height bump
        AddCube( ascii, "box2", "box2Shape", false, false );
        ascii.CreateNode( "lambert", "plain" );
        ascii.CreateNode( "file", "missingFile" );
        ascii.SetAttr( ".ftn", "-type \"string\" \"sourceimages/missing.png\"" );
        ascii.ConnectAttr( "missingFile.oc", "plain.c" );
        ascii.CreateNode( "bump2d", "heightBump" );
        ascii.CreateNode( "file", "heightFile" );
        ascii.SetAttr( ".ftn", "-type \"string\" \"sourceimages/wood.png\"" );
        ascii.ConnectAttr( "heightFile.oa", "heightBump.bv" );
        ascii.ConnectAttr( "heightBump.o", "plain.n" );
        ascii.CreateNode( "shadingEngine", "plainSG" );
        ascii.ConnectAttr( "plain.oc", "plainSG.ss" );
        ascii.ConnectAttr( "box2Shape.iog", "plainSG.dsm", true );

        CAssetScene scene;
        CConversionReport report;
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "maya", importer ) );
        REQUIRE( ascii.WriteToFile( "textures/model.ma" ) );
        CAssetPackContext context;
        REQUIRE( OpenPackContext( context, "work/textures", "work/textures_inter" ) );
        REQUIRE( importer->Import( "work/textures/model.ma", context, scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const Int32 wood = FindMaterial( scene, "wood" );
        REQUIRE( wood >= 0 );
        const CAssetMaterial& woodMaterial = scene.materials[ (size_t) wood ];
        REQUIRE( woodMaterial.baseColorTexture.textureIndex >= 0 && woodMaterial.emissiveTexture.textureIndex >= 0 && woodMaterial.normalTexture.textureIndex >= 0 );
        ASSERT_TRUE( 3 == scene.textures.size() );
        const CAssetTexture& colour = scene.textures[ (size_t) woodMaterial.baseColorTexture.textureIndex ];
        REQUIRE( 1 == colour.sources.size() );
        ASSERT_TRUE( colour.sources[ 0 ].HasSubstr( "sourceimages/wood.png" ) >= 0 && TEXTUREUSAGE_COLOUR == colour.usage );
        ASSERT_TRUE( TEXTUREUSAGE_NORMAL == scene.textures[ (size_t) woodMaterial.normalTexture.textureIndex ].usage && Near( woodMaterial.normalTexture.scale, 0.5f ) );
        // the repeat and the offset of the placement
        ASSERT_TRUE( woodMaterial.baseColorTexture.hasTransform && Near( woodMaterial.baseColorTexture.tiling[ 0 ], 2.0f ) && Near( woodMaterial.baseColorTexture.tiling[ 1 ], 3.0f ) );
        ASSERT_TRUE( Near( woodMaterial.baseColorTexture.offset[ 0 ], 0.5f ) && Near( woodMaterial.baseColorTexture.offset[ 1 ], 0.25f ) );
        ASSERT_FALSE( woodMaterial.emissiveTexture.hasTransform );
        bool dependsOnWood = false;
        for ( size_t d=0; d<scene.dependencies.size(); ++d )
            dependsOnWood = dependsOnWood || scene.dependencies[ d ].HasSubstr( "sourceimages/wood.png" ) >= 0;
        ASSERT_TRUE( dependsOnWood );

        const Int32 plain = FindMaterial( scene, "plain" );
        REQUIRE( plain >= 0 );
        ASSERT_TRUE( scene.materials[ (size_t) plain ].baseColorTexture.textureIndex < 0 && scene.materials[ (size_t) plain ].normalTexture.textureIndex < 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "missing.png" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "height map" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skin: the skin cluster gives the joints, the bind matrices and the weights, found through the history of a deformed shape whose geometry is on its intermediate shape" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "joint", "j1" );
        ascii.CreateNode( "joint", "j2", "j1" );
        ascii.SetAttr( ".t", "-type \"double3\" 0 1 0" );
        ascii.CreateNode( "transform", "skinMesh" );
        ascii.CreateNode( "mesh", "skinMeshShape", "skinMesh" );
        ascii.CreateNode( "mesh", "skinMeshShapeOrig", "skinMesh" );
        ascii.SetAttr( ".io", "yes" );
        // a quad strip: two points at the joint j1 and two at j2
        vector< Float64 > positions;
        const Float64 points[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
        positions.assign( points, points + 12 );
        vector< vector< UInt32 > > faces;
        const UInt32 quad[ 4 ] = { 0, 1, 2, 3 };
        faces.push_back( vector< UInt32 >( quad, quad + 4 ) );
        ascii.SetMeshGeometry( "skinMeshShapeOrig", positions, faces, true, vector< Float64 >() );
        ascii.CreateNode( "groupParts", "groupParts1" );
        ascii.CreateNode( "skinCluster", "skinCluster1" );
        ascii.SetAttr( ".pm[0]", "-type \"matrix\" 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1" );
        ascii.SetAttr( ".pm[1]", "-type \"matrix\" 1 0 0 0 0 1 0 0 0 0 1 0 0 -1 0 1" );
        ascii.Line( "\tsetAttr -s 2 \".wl[0].w[0:1]\" 1 0;" );
        ascii.Line( "\tsetAttr -s 2 \".wl[1].w[0:1]\" 1 0;" );
        ascii.Line( "\tsetAttr -s 2 \".wl[2].w[0:1]\" 0 1;" );
        ascii.Line( "\tsetAttr \".wl[3].w[0]\" 0.25;" );
        ascii.Line( "\tsetAttr \".wl[3].w[1]\" 0.75;" );
        ascii.ConnectAttr( "skinMeshShapeOrig.w", "groupParts1.ig" );
        ascii.ConnectAttr( "groupParts1.og", "skinCluster1.ip[0].ig" );
        ascii.ConnectAttr( "skinCluster1.og[0]", "skinMeshShape.i" );
        ascii.ConnectAttr( "j1.wm", "skinCluster1.ma[0]" );
        ascii.ConnectAttr( "j2.wm", "skinCluster1.ma[1]" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "skin", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        // j1, j2 and the node of the mesh: the intermediate shape is no shape of the scene
        REQUIRE( 3 == scene.nodes.size() && 1 == scene.meshes.size() && 1 == scene.skins.size() );
        const Int32 j1 = scene.FindNode( "j1" );
        const Int32 j2 = scene.FindNode( "j2" );
        const Int32 skinNode = scene.FindNode( "skinMesh" );
        REQUIRE( j1 >= 0 && j2 >= 0 && skinNode >= 0 );
        ASSERT_TRUE( 0 == scene.nodes[ (size_t) skinNode ].skin && 0 == scene.nodes[ (size_t) skinNode ].mesh );
        const CAssetSkin& skin = scene.skins[ 0 ];
        REQUIRE( 2 == skin.joints.size() && 2 == skin.inverseBindMatrices.size() );
        ASSERT_TRUE( (Int32) skin.joints[ 0 ] == j1 && (Int32) skin.joints[ 1 ] == j2 && skin.skeletonRoot == j1 );
        ASSERT_TRUE( Near( skin.inverseBindMatrices[ 1 ]( 1, 3 ), -1.0f ) && Near( skin.inverseBindMatrices[ 1 ]( 3, 3 ), 1.0f ) && Near( skin.inverseBindMatrices[ 0 ]( 1, 3 ), 0.0f ) );
        ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) j2 ].transform, 0.0f, 1.0f, 0.0f ) );

        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        REQUIRE( subMesh.IsSkinned() && subMesh.influencesPerVertex >= 2 );
        const UInt32 stride = subMesh.influencesPerVertex;
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            Float32 total = 0.0f;
            for ( UInt32 i=0; i<stride; ++i )
                total += subMesh.weights[ v * stride + i ];
            ASSERT_TRUE( Near( total, 1.0f, 1e-4f ) );
        }
        // the point at the origin follows j1 alone, the point at (1, 1, 0) follows j2 alone, the one at (0, 1, 0) has both
        const Int32 low = FindVertex( subMesh, 0.0f, 0.0f, 0.0f );
        const Int32 high = FindVertex( subMesh, 1.0f, 1.0f, 0.0f );
        const Int32 mixed = FindVertex( subMesh, 0.0f, 1.0f, 0.0f );
        REQUIRE( low >= 0 && high >= 0 && mixed >= 0 );
        ASSERT_TRUE( 0 == subMesh.joints[ (size_t) low * stride ] && Near( subMesh.weights[ (size_t) low * stride ], 1.0f ) );
        ASSERT_TRUE( 1 == subMesh.joints[ (size_t) high * stride ] && Near( subMesh.weights[ (size_t) high * stride ], 1.0f ) );
        ASSERT_TRUE( 1 == subMesh.joints[ (size_t) mixed * stride ] && Near( subMesh.weights[ (size_t) mixed * stride ], 0.75f ) );
        ASSERT_TRUE( 0 == subMesh.joints[ (size_t) mixed * stride + 1 ] && Near( subMesh.weights[ (size_t) mixed * stride + 1 ], 0.25f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_INFO, "intermediate" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkinLimits( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skin: more than four influences keep the strongest four, a vertex without weights is bound to the first joint, both are reported" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        for ( UInt32 j=0; j<6; ++j )
            ascii.CreateNode( "joint", "joint" + CORE::UInt32ToString( j ) );
        ascii.CreateNode( "transform", "skinMesh" );
        ascii.CreateNode( "mesh", "skinMeshShape", "skinMesh" );
        ascii.CreateNode( "mesh", "skinMeshShapeOrig", "skinMesh" );
        ascii.SetAttr( ".io", "yes" );
        vector< Float64 > positions;
        const Float64 points[ 9 ] = { 0,0,0, 1,0,0, 0,1,0 };
        positions.assign( points, points + 9 );
        vector< vector< UInt32 > > faces;
        const UInt32 triangle[ 3 ] = { 0, 1, 2 };
        faces.push_back( vector< UInt32 >( triangle, triangle + 3 ) );
        ascii.SetMeshGeometry( "skinMeshShapeOrig", positions, faces, true, vector< Float64 >() );
        ascii.CreateNode( "skinCluster", "skinCluster1" );
        // the first point has six influences, the second has none, the third has one
        ascii.Line( "\tsetAttr -s 6 \".wl[0].w[0:5]\" 0.05 0.1 0.2 0.3 0.25 0.1;" );
        ascii.Line( "\tsetAttr \".wl[2].w[5]\" 1;" );
        ascii.ConnectAttr( "skinMeshShapeOrig.w", "skinCluster1.ip[0].ig" );
        ascii.ConnectAttr( "skinCluster1.og[0]", "skinMeshShape.i" );
        for ( UInt32 j=0; j<6; ++j )
            ascii.ConnectAttr( "joint" + CORE::UInt32ToString( j ) + ".wm", "skinCluster1.ma[" + CORE::UInt32ToString( j ) + "]" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "skinlimits", scene, report ) );
        REQUIRE( 1 == scene.skins.size() && 1 == scene.meshes.size() );
        ASSERT_TRUE( 6 == scene.skins[ 0 ].joints.size() );
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        const UInt32 stride = subMesh.influencesPerVertex;
        REQUIRE( stride >= 4 );
        const Int32 many = FindVertex( subMesh, 0.0f, 0.0f, 0.0f );
        const Int32 none = FindVertex( subMesh, 1.0f, 0.0f, 0.0f );
        const Int32 one = FindVertex( subMesh, 0.0f, 1.0f, 0.0f );
        REQUIRE( many >= 0 && none >= 0 && one >= 0 );
        // the strongest four are the joints 3, 4, 2 and 1 (0.3, 0.25, 0.2, 0.1), normalised by their total 0.85
        ASSERT_TRUE( 3 == subMesh.joints[ (size_t) many * stride ] && Near( subMesh.weights[ (size_t) many * stride ], 0.3f / 0.85f, 1e-4f ) );
        ASSERT_TRUE( 4 == subMesh.joints[ (size_t) many * stride + 1 ] && 2 == subMesh.joints[ (size_t) many * stride + 2 ] );
        ASSERT_TRUE( 0 == subMesh.joints[ (size_t) none * stride ] && Near( subMesh.weights[ (size_t) none * stride ], 1.0f ) );
        ASSERT_TRUE( 5 == subMesh.joints[ (size_t) one * stride ] && Near( subMesh.weights[ (size_t) one * stride ], 1.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "more than 4 influences" ) >= 1 && CountReportItems( report, REPORTITEM_APPROXIMATION, "no weights" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
AddCurve( CTestMayaAscii& ascii, const CORE::CString& type, const CORE::CString& name, const CORE::CString& plug, const CORE::CString& keys, const CORE::CString& tangents, UInt32 keyCount )
{
    ascii.CreateNode( type, name );
    const CORE::CString range = "[0:" + CORE::UInt32ToString( keyCount - 1 ) + "]";
    ascii.Line( "\tsetAttr -s " + CORE::UInt32ToString( keyCount ) + " \".ktv" + range + "\" " + keys + ";" );
    ascii.Line( "\tsetAttr -s " + CORE::UInt32ToString( keyCount ) + " \".kit" + range + "\" " + tangents + ";" );
    ascii.Line( "\tsetAttr -s " + CORE::UInt32ToString( keyCount ) + " \".kot" + range + "\" " + tangents + ";" );
    ascii.ConnectAttr( name + ".o", plug );
}

/*-------------------------------------------------------------------------*/

static void
TestAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: curves on the translation, rotation and scale of nodes become one animation in seconds; linear curves keep their keys, curves with other tangents are sampled at every frame" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "mover" );
        ascii.CreateNode( "transform", "spinner" );
        ascii.CreateNode( "transform", "still" );
        ascii.CreateNode( "transform", "fixed" );
        AddCurve( ascii, "animCurveTL", "mover_translateX", "mover.tx", "1 0 25 10", "2 2", 2 );
        // flat tangents between 0 and 90 degrees: an ease in and out
        AddCurve( ascii, "animCurveTA", "spinner_rotateY", "spinner.ry", "1 0 5 90", "3 3", 2 );
        // a curve with one key holds its value
        AddCurve( ascii, "animCurveTL", "fixed_translateZ", "fixed.tz", "1 7", "2", 1 );
        // visibility and a material colour are not converted
        AddCurve( ascii, "animCurveTU", "still_visibility", "still.v", "1 1 10 0", "2 2", 2 );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "animation", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 1 == scene.animations.size() );
        const CAssetAnimation& animation = scene.animations[ 0 ];
        ASSERT_TRUE( Near( animation.frameRate, 24.0f ) && Near( animation.firstFrame, 1.0f ) && Near( animation.lastFrame, 25.0f ) );

        const UInt32 mover = (UInt32) scene.FindNode( "mover" );
        const UInt32 spinner = (UInt32) scene.FindNode( "spinner" );
        const CAssetAnimationChannel* move = FindChannel( animation, mover, ANIMATIONPATH_TRANSLATION );
        REQUIRE( GUCEF_NULL != move );
        // linear tangents: the two keys, in seconds
        REQUIRE( 2 == move->times.size() && 6 == move->values.size() );
        ASSERT_TRUE( Near( move->times[ 0 ], 1.0f / 24.0f ) && Near( move->times[ 1 ], 25.0f / 24.0f ) );
        ASSERT_TRUE( Near( move->values[ 0 ], 0.0f ) && Near( move->values[ 3 ], 10.0f ) );

        const CAssetAnimationChannel* spin = FindChannel( animation, spinner, ANIMATIONPATH_ROTATION );
        REQUIRE( GUCEF_NULL != spin );
        // the frames 1 to 5, a quaternion per key; at the middle the angle is 45 degrees, after a quarter of the way 14.0625 degrees
        REQUIRE( 5 == spin->times.size() && 20 == spin->values.size() );
        ASSERT_TRUE( Near( spin->values[ 1 * 4 + 1 ], (Float32) sin( 14.0625 * 3.14159265358979 / 360.0 ), 1e-3f ) );
        ASSERT_TRUE( Near( spin->values[ 2 * 4 + 1 ], (Float32) sin( 45.0 * 3.14159265358979 / 360.0 ), 1e-3f ) );
        ASSERT_TRUE( Near( spin->values[ 4 * 4 + 1 ], HalfSqrt, 1e-3f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "sampled at every frame" ) >= 1 );

        // the single key is the transform of the node, with no channel
        const Int32 fixedNode = scene.FindNode( "fixed" );
        REQUIRE( fixedNode >= 0 );
        ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) fixedNode ].transform, 0.0f, 0.0f, 7.0f ) );
        ASSERT_TRUE( GUCEF_NULL == FindChannel( animation, (UInt32) fixedNode, ANIMATIONPATH_TRANSLATION ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "animation curves drive something other" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCamera( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Camera: the focal length and the film aperture give the field of view, the clip planes and an orthographic camera carry over, the start up cameras do not" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "persp", CORE::CString::Empty, true );
        ascii.CreateNode( "camera", "perspShape", "persp", true );
        ascii.CreateNode( "transform", "shotCamera" );
        ascii.SetAttr( ".t", "-type \"double3\" 0 5 20" );
        ascii.CreateNode( "camera", "shotCameraShape", "shotCamera" );
        ascii.SetAttr( ".fl", "50" );
        ascii.SetAttr( ".ncp", "0.5" );
        ascii.SetAttr( ".fcp", "500" );
        ascii.SetAttr( ".fs", "2.8" );
        ascii.SetAttr( ".fd", "12" );
        ascii.CreateNode( "transform", "plan" );
        ascii.CreateNode( "camera", "planShape", "plan" );
        ascii.SetAttr( ".o", "yes" );
        ascii.SetAttr( ".ow", "12" );
        ascii.CreateNode( "transform", "broken" );
        ascii.CreateNode( "camera", "brokenShape", "broken" );
        ascii.SetAttr( ".fl", "0" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "camera", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 2 == scene.cameras.size() );
        const Int32 shot = scene.FindNode( "shotCamera" );
        REQUIRE( shot >= 0 && scene.nodes[ (size_t) shot ].camera >= 0 );
        const CAssetCamera& camera = scene.cameras[ (size_t) scene.nodes[ (size_t) shot ].camera ];
        ASSERT_TRUE( CAssetCamera::PROJECTION_PERSPECTIVE == camera.projection && "shotCameraShape" == camera.name );
        ASSERT_TRUE( Near( camera.horizontalFov, (Float32) ( 2.0 * atan( 1.417 * 25.4 / 100.0 ) ), 1e-4f ) );
        ASSERT_TRUE( Near( camera.nearClip, 0.5f ) && Near( camera.farClip, 500.0f ) && Near( camera.focalLength, 50.0f ) && Near( camera.aperture, 2.8f ) && Near( camera.focusDistance, 12.0f ) );
        ASSERT_TRUE( Near( camera.sensorWidth, 1.417f * 25.4f, 1e-3f ) && Near( camera.aspectRatio, 1.417f / 0.945f, 1e-3f ) );
        ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) shot ].transform, 0.0f, 5.0f, 20.0f ) );
        const Int32 plan = scene.FindNode( "plan" );
        REQUIRE( plan >= 0 && scene.nodes[ (size_t) plan ].camera >= 0 );
        ASSERT_TRUE( CAssetCamera::PROJECTION_ORTHOGRAPHIC == scene.cameras[ (size_t) scene.nodes[ (size_t) plan ].camera ].projection && Near( scene.cameras[ (size_t) scene.nodes[ (size_t) plan ].camera ].orthoWidth, 12.0f ) );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "broken" ) ].camera < 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "no usable lens" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUnconvertedContent( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Content: nurbs, lights, blend shapes, references, commands and plug-ins that the importer does not read are in the report with their counts" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.Line( "requires \"mtoa\" \"4.0.1\";" );
        ascii.Line( "requires -nodeType \"aiStandardSurface\" \"mtoa\" \"4.0.1\";" );
        ascii.Line( "file -r -ns \"rig\" -dr 1 -rfn \"rigRN\" -typ \"mayaAscii\" \"scenes/rig.ma\";" );
        ascii.CreateNode( "transform", "nurbsT" );
        ascii.CreateNode( "nurbsSurface", "nurbsShape1", "nurbsT" );
        ascii.CreateNode( "nurbsSurface", "nurbsShape2", "nurbsT" );
        ascii.CreateNode( "transform", "lampT" );
        ascii.CreateNode( "pointLight", "lampShape", "lampT" );
        ascii.CreateNode( "blendShape", "blendShape1" );
        ascii.Line( "addAttr -ci true -sn \"custom\" -ln \"custom\" -at \"double\";" );
        ascii.Line( "addAttr -ci true -sn \"other\" -ln \"other\" -at \"double\";" );
        ascii.Line( "setKeyframe \"nurbsT.tx\";" );
        ascii.Line( "select -ne \"ghostNode\";" );
        ascii.Line( "\tsetAttr \"neverCreated.tx\" 3;" );
        ascii.Line( "connectAttr \"neverCreated.tx\" \"nurbsT.ty\";" );
        // the last command of the file is cut off
        ascii.Line( "createNode transform -n \"cutOff\"" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "content", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( scene.FindNode( "nurbsT" ) >= 0 && scene.FindNode( "lampT" ) >= 0 && scene.FindNode( "cutOff" ) < 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "2 nodes of the type \"nurbsSurface\"" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "lights are not converted" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "blend shapes are not converted" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "references the file scenes/rig.ma" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "2 commands \"addAttr\"" ) >= 1 && CountReportItems( report, REPORTITEM_SKIPPED, "1 commands \"setKeyframe\"" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_INFO, "mtoa" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "middle of a command" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "does not create" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDamagedAscii( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Damage: an empty file, text that is no Maya scene and a file with a header only fail with an error and no crash; values of the wrong shape do not stop the import" )
    try
    {
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBytes( CORE::CString::Empty, vector< UInt8 >(), "damage1", "model.ma", scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
        }
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBytes( "this is no scene file;\nneither is this one\n", vector< UInt8 >(), "damage2", "model.ma", scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
        }
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBytes( "//Maya ASCII 2020 scene\n", vector< UInt8 >(), "damage3", "model.ma", scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
        }
        {
            // values of the wrong shape, a mesh with faces that name edges and points that do not exist, a connection of a bad plug
            CTestMayaAscii ascii = NewScene();
            ascii.CreateNode( "transform", "odd" );
            ascii.SetAttr( ".t", "-type \"double3\" 1 2" );
            ascii.SetAttr( ".r", "-type \"double3\" a b c" );
            ascii.Line( "\tsetAttr \".s\" -type \"double3\" 1 2 3 4 5;" );
            ascii.CreateNode( "mesh", "oddShape", "odd" );
            ascii.Line( "select -ne \"oddShape\";" );
            ascii.Line( "\tsetAttr -s 3 \".vt[0:2]\" 0 0 0 1 0 0 0 1 0;" );
            ascii.Line( "\tsetAttr -s 2 \".ed[0:1]\" 0 1 0 1 2 0;" );
            ascii.Line( "\tsetAttr -s 1 \".fc[0]\" -type \"polyFaces\" f 3 0 1 99;" );
            ascii.ConnectAttr( "odd.", "oddShape.i" );
            ascii.ConnectAttr( "odd.t[", "oddShape.i" );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportAscii( ascii, "damage4", scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 1 == scene.nodes.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static vector< Float64 >
Numbers( Float64 a, Float64 b = 0.0, Float64 c = 0.0, UInt32 count = 3 )
{
    vector< Float64 > numbers;
    numbers.push_back( a );
    if ( count >= 2 )
        numbers.push_back( b );
    if ( count >= 3 )
        numbers.push_back( c );
    return numbers;
}

/*-------------------------------------------------------------------------*/

static bool
HasPosition( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z )
{
    for ( size_t v=0; v+2<subMesh.positions.size(); v+=3 )
    {
        if ( Near( subMesh.positions[ v ], x ) && Near( subMesh.positions[ v + 1 ], y ) && Near( subMesh.positions[ v + 2 ], z ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
TestFaceRanges( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: faces that are stored in several ranges of the polyFaces attribute (the later ranges are written without the type) are all converted" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        ascii.CreateNode( "transform", "twoTriangles" );
        ascii.CreateNode( "mesh", "twoTrianglesShape", "twoTriangles" );
        ascii.Line( "\tsetAttr -s 4 \".vt[0:3]\"  0 0 0 1 0 0 1 1 0 0 1 0;" );
        ascii.Line( "\tsetAttr -s 5 \".ed[0:4]\"  0 1 0 1 2 0 2 0 0 2 3 0 3 0 0;" );
        ascii.Line( "\tsetAttr -s 2 \".fc[0:0]\" -type \"polyFaces\"" );
        ascii.Line( "\t\tf 3 0 1 2;" );
        ascii.Line( "\tsetAttr \".fc[1:1]\"" );
        ascii.Line( "\t\tf 3 -3 3 4;" );
        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportAscii( ascii, "faceranges", scene, report ) );
        REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 2 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBinary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Binary: FOR4 and FOR8 files give the nodes, the hierarchy, the attribute values in the internal units (radians, ticks), the camera, the animation curves and the connections that the ASCII form gives" )
    try
    {
        for ( UInt32 word=4; word<=8; word+=4 )
        {
            // files with node ids mark nodes without a parent in the flags, files without them do not
            const bool withNodeId = 8 == word;
            CTestMayaBinary binary( word );
            binary.BeginScene();
            binary.BeginNode( "XFRM", "rig", CORE::CString::Empty, false, withNodeId );
            binary.Doubles( "DBL3", "t", Numbers( 1.0, 2.0, 3.0 ) );
            binary.Doubles( "DBL3", "r", Numbers( 0.0, 1.57079632679489661923, 0.0 ) );
            binary.Doubles( "DBLE", "ro", Numbers( 0.0, 0.0, 0.0, 1 ) );
            binary.EndForm();
            binary.BeginNode( "XFRM", "arm", "rig", false, withNodeId );
            binary.Doubles( "DBL3", "s", Numbers( 2.0, 2.0, 2.0 ) );
            binary.EndForm();
            binary.BeginNode( "XFRM", "shotCamera", CORE::CString::Empty, false, withNodeId );
            binary.EndForm();
            binary.BeginNode( "DCAM", "shotCameraShape", "shotCamera", false, withNodeId );
            binary.Doubles( "DBLE", "fl", Numbers( 50.0, 0.0, 0.0, 1 ) );
            binary.EndForm();
            binary.BeginNode( "XFRM", "mover", CORE::CString::Empty, false, withNodeId );
            binary.EndForm();
            binary.BeginNode( "PCTL", "mover_translateX", CORE::CString::Empty, false, withNodeId );
            {
                vector< Int32 > ticks;
                ticks.push_back( 250 ); ticks.push_back( 6250 );
                vector< Float64 > values;
                values.push_back( 0.0 ); values.push_back( 10.0 );
                binary.Size( "ktv", 2 );
                binary.Keys( "ktv[0:1]", ticks, values );
            }
            binary.EndForm();
            binary.BeginSelect( "rig" );
            binary.String( "notes", "a note" );
            binary.Ticks( "o", 250 );
            binary.EndForm();
            binary.BeginConnections();
            binary.Connect( "mover_translateX.o", "mover.tx" );
            binary.Connect( "arm.message", "defaultLightSet.dsm", true );
            binary.EndConnections();
            binary.EndForm();

            CAssetScene scene;
            CConversionReport report;
            const CORE::CString folder = "binary" + CORE::UInt32ToString( word );
            REQUIRE( ImportBinary( binary, folder, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( "mb" == scene.provenance.sourceFormat && "2020" == scene.provenance.sourceFormatVersion );
            // the numbers are centimetres whatever the units of the user interface are
            ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 100.0f ) );

            const Int32 rig = scene.FindNode( "rig" );
            const Int32 arm = scene.FindNode( "arm" );
            REQUIRE( rig >= 0 && arm >= 0 );
            ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) rig ].transform, 1.0f, 2.0f, 3.0f ) );
            ASSERT_TRUE( RotationIs( scene.nodes[ (size_t) rig ].transform, 0.0f, HalfSqrt, 0.0f, HalfSqrt ) );
            ASSERT_TRUE( Near( scene.nodes[ (size_t) arm ].transform.scale.y, 2.0f ) );
            ASSERT_TRUE( scene.nodes[ (size_t) arm ].parent == rig );
            ASSERT_TRUE( scene.nodes[ (size_t) rig ].parent < 0 );

            const Int32 shot = scene.FindNode( "shotCamera" );
            REQUIRE( shot >= 0 && scene.nodes[ (size_t) shot ].camera >= 0 );
            ASSERT_TRUE( Near( scene.cameras[ (size_t) scene.nodes[ (size_t) shot ].camera ].focalLength, 50.0f ) );

            // 250 ticks are 1/24 s, 6250 ticks are 25/24 s
            REQUIRE( 1 == scene.animations.size() );
            const CAssetAnimationChannel* move = FindChannel( scene.animations[ 0 ], (UInt32) scene.FindNode( "mover" ), ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != move );
            // the tangent types are the defaults of the file (no chunk for them): the curve is sampled from the first key to the last
            REQUIRE( move->times.size() >= 2 && move->values.size() == move->times.size() * 3 );
            ASSERT_TRUE( Near( move->times[ 0 ], 250.0f / 6000.0f ) && Near( move->times[ move->times.size() - 1 ], 6250.0f / 6000.0f ) );
            ASSERT_TRUE( Near( move->values[ 0 ], 0.0f ) && Near( move->values[ move->values.size() - 3 ], 10.0f ) );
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
TestBinaryMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Binary: the MESH chunk gives the vertices, edges, faces with reversed edges, normals and the uv set of a polygon mesh" )
    try
    {
        for ( UInt32 word=4; word<=8; word+=4 )
        {
            // a quad and a triangle that share the edge 1 (the triangle uses it reversed)
            vector< Float32 > vertices;
            const Float32 points[ 15 ] = { 0,0,0,  1,0,0,  1,1,0,  0,1,0,  2,0,0 };
            vertices.assign( points, points + 15 );
            vector< UInt32 > edges;
            const UInt32 edgeData[ 21 ] = { 0,1,0,  1,2,1,  2,3,0,  3,0,0,  1,4,0,  4,2,0,  2,1,0 };
            edges.assign( edgeData, edgeData + 21 );
            vector< Int32 > faceEdges;
            const Int32 faceEdgeData[ 7 ] = { 0, 1, 2, 3,  4, 5, -2 };
            faceEdges.assign( faceEdgeData, faceEdgeData + 7 );
            vector< UInt32 > faceSizes;
            faceSizes.push_back( 4 ); faceSizes.push_back( 3 );
            vector< Float32 > uvs;
            const Float32 uvData[ 10 ] = { 0,0,  1,0,  1,1,  0,1,  2,0 };
            uvs.assign( uvData, uvData + 10 );
            vector< UInt32 > uvIds;
            const UInt32 uvIdData[ 7 ] = { 0, 1, 2, 3,  1, 4, 2 };
            uvIds.assign( uvIdData, uvIdData + 7 );

            CTestMayaBinary binary( word );
            binary.BeginScene();
            binary.BeginNode( "XFRM", "box" );
            binary.EndForm();
            binary.BeginNode( "DMSH", "boxShape", "box" );
            // the FOR8 file has an array of normals with an entry per vertex that is not set (1e20): no normal is locked
            const vector< Float32 > normals( 8 == word ? 15 : 0, 1.0e20f );
            binary.Mesh( vertices, edges, faceEdges, faceSizes, normals, "map1", uvs, uvIds );
            binary.EndForm();
            binary.EndForm();

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBinary( binary, "binarymesh" + CORE::UInt32ToString( word ), scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == CountReportItems( report, REPORTITEM_SKIPPED, "MESH" ) );
            const Int32 box = scene.FindNode( "box" );
            REQUIRE( box >= 0 && scene.nodes[ (size_t) box ].mesh >= 0 );
            const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ (size_t) box ].mesh ];
            REQUIRE( 1 == mesh.subMeshes.size() );
            const CAssetSubMesh& subMesh = mesh.subMeshes[ 0 ];
            // two triangles for the quad, one for the triangle
            ASSERT_TRUE( 9 == subMesh.indices.size() );
            ASSERT_TRUE( HasPosition( subMesh, 0.0f, 1.0f, 0.0f ) && HasPosition( subMesh, 2.0f, 0.0f, 0.0f ) );
            ASSERT_TRUE( subMesh.uvSets[ 0 ].size() == subMesh.positions.size() / 3 * 2 );
            // the vertex at x = 2 has the uv (2, 0)
            bool uvFound = false;
            for ( size_t v=0; v<subMesh.positions.size() / 3; ++v )
            {
                // the model has v downwards: the importer gives 1 - v
                if ( Near( subMesh.positions[ v * 3 ], 2.0f ) && subMesh.uvSets[ 0 ].size() > v * 2 + 1 )
                    uvFound = Near( subMesh.uvSets[ 0 ][ v * 2 ], 2.0f ) && Near( subMesh.uvSets[ 0 ][ v * 2 + 1 ], 1.0f );
            }
            ASSERT_TRUE( uvFound );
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
TestBinaryNotDecoded( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Binary: what is not decoded is reported by name and does not stop the rest: node types without a known code, compounds, matrices of other sizes, meshes with more uv sets" )
    try
    {
        CTestMayaBinary binary( 8 );
        binary.BeginScene();
        binary.BeginNode( "XFRM", "kept" );
        binary.Doubles( "DBL3", "t", Numbers( 4.0, 5.0, 6.0 ) );
        binary.Compound( "covm[0]", 24 );
        binary.Matrix( "xm[0]", vector< Float64 >( 25, 1.0 ) );
        binary.EndForm();
        binary.BeginNode( "ZZZZ", "alien" );
        binary.EndForm();
        binary.BeginNode( "\x00\x0b\x40\x10", "plugged" );
        binary.EndForm();
        {
            vector< Float32 > vertices( 9, 0.0f );
            vertices[ 3 ] = 1.0f; vertices[ 7 ] = 1.0f;
            vector< UInt32 > edges;
            const UInt32 edgeData[ 9 ] = { 0,1,0,  1,2,0,  2,0,0 };
            edges.assign( edgeData, edgeData + 9 );
            vector< Int32 > faceEdges;
            faceEdges.push_back( 0 ); faceEdges.push_back( 1 ); faceEdges.push_back( 2 );
            vector< UInt32 > faceSizes( 1, 3 );
            vector< Float32 > uvs( 6, 0.5f );
            vector< UInt32 > uvIds( 3, 0 );
            binary.BeginNode( "XFRM", "tri" );
            binary.EndForm();
            binary.BeginNode( "DMSH", "triShape", "tri" );
            binary.Mesh( vertices, edges, faceEdges, faceSizes, vector< Float32 >(), "map1", uvs, uvIds, 2 );
            binary.EndForm();
        }
        vector< UInt8 > other( 5, 7 );
        binary.Chunk( "XXXX", other );
        binary.EndForm();

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBinary( binary, "binaryskipped", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        const Int32 kept = scene.FindNode( "kept" );
        REQUIRE( kept >= 0 );
        ASSERT_TRUE( PositionIs( scene.nodes[ (size_t) kept ].transform, 4.0f, 5.0f, 6.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "binary node type ZZZZ" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "binary node type 0x000b4010" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "CMPD covm" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "MATR xm" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "MESH uv sets" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "Maya/XXXX" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBinaryDamage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Binary: a cut off file gives the chunks it has and a warning, bytes that are no IFF file give an error, a mesh chunk that declares more than it holds is reported" )
    try
    {
        CTestMayaBinary whole( 4 );
        whole.BeginScene();
        whole.BeginNode( "XFRM", "first" );
        whole.EndForm();
        whole.BeginNode( "XFRM", "second" );
        whole.Doubles( "DBL3", "t", Numbers( 4.0, 5.0, 6.0 ) );
        whole.EndForm();
        whole.EndForm();
        {
            // cut inside the second node
            vector< UInt8 > bytes = whole.GetBytes();
            REQUIRE( bytes.size() > 40 );
            bytes.resize( bytes.size() - 30 );
            CAssetScene scene;
            CConversionReport report;
            ImportBytes( CORE::CString::Empty, bytes, "bindamage1", "model.mb", scene, report );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "cut off" ) >= 1 );
            ASSERT_TRUE( scene.FindNode( "first" ) >= 0 );
        }
        {
            vector< UInt8 > bytes;
            const char* text = "FOR4";
            bytes.assign( text, text + 4 );
            for ( UInt32 b=0; b<5; ++b )
                bytes.push_back( 1 );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBytes( CORE::CString::Empty, bytes, "bindamage2", "model.mb", scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
        }
        {
            // a mesh chunk whose vertex count is a million and that holds two
            CTestMayaBinary binary( 4 );
            binary.BeginScene();
            binary.BeginNode( "XFRM", "big" );
            binary.EndForm();
            binary.BeginNode( "DMSH", "bigShape", "big" );
            vector< UInt8 > data;
            const char* plug = "o";
            data.assign( plug, plug + 2 );
            data.push_back( 0x20 );
            const UInt8 declared[ 4 ] = { 0, 0x0F, 0x42, 0x40 };
            data.insert( data.end(), declared, declared + 4 );
            for ( UInt32 b=0; b<8; ++b )
                data.push_back( 0 );
            binary.Chunk( "MESH", data );
            binary.EndForm();
            binary.EndForm();
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBinary( binary, "bindamage3", scene, report ) );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "unexpected layout" ) >= 1 );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "MESH chunks" ) >= 1 );
            ASSERT_TRUE( scene.FindNode( "big" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  Imports the files that the environment variable MAYA_TEST_FILES names (a list separated by semicolons) and writes one line
 *  per file with the counts of the scene and the report to the file that MAYA_TEST_OUT names (with MAYA_TEST_MESHES set, a
 *  line per mesh too). Without the variables nothing is imported: the case exists to measure the importer on files that are
 *  not part of the repository.
 */
static void
TestFilesFromEnvironment( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Files named by the environment: every file imports without a crash and the counts are written" )
    try
    {
        const CORE::CString list = CORE::GetEnv( "MAYA_TEST_FILES" );
        const CORE::CString out = CORE::GetEnv( "MAYA_TEST_OUT" );
        if ( list.IsNULLOrEmpty() || out.IsNULLOrEmpty() )
            return;
        const CORE::CString::StringVector files = list.ParseElements( ';', false );
        CORE::CString text;
        for ( size_t f=0; f<files.size(); ++f )
        {
            vector< UInt8 > bytes;
            FILE* file = fopen( files[ f ].C_String(), "rb" );
            if ( GUCEF_NULL == file )
                continue;
            fseek( file, 0, SEEK_END );
            const long length = ftell( file );
            fseek( file, 0, SEEK_SET );
            bytes.resize( (size_t) length );
            if ( length > 0 && (size_t) length != fread( &bytes[ 0 ], 1, (size_t) length, file ) )
                bytes.clear();
            fclose( file );
            CAssetScene scene;
            CConversionReport report;
            const bool ok = ImportBytes( CORE::CString::Empty, bytes, "envfile" + CORE::UInt32ToString( (UInt32) f ), "model.mb", scene, report );
            UInt32 vertices = 0;
            for ( size_t m=0; m<scene.meshes.size(); ++m )
                vertices += scene.meshes[ m ].GetVertexCount();
            if ( !CORE::GetEnv( "MAYA_TEST_MESHES" ).IsNULLOrEmpty() )
            {
                for ( size_t m=0; m<scene.meshes.size(); ++m )
                    text += "mesh " + scene.meshes[ m ].name + " " + CORE::UInt32ToString( scene.meshes[ m ].GetVertexCount() ) + "\n";
            }
            text += "file " + CORE::UInt32ToString( (UInt32) f ) + " ok=" + CORE::UInt32ToString( ok ? 1 : 0 ) + " nodes=" + CORE::UInt32ToString( (UInt32) scene.nodes.size() ) +
                    " meshes=" + CORE::UInt32ToString( (UInt32) scene.meshes.size() ) + " vertices=" + CORE::UInt32ToString( vertices ) +
                    " materials=" + CORE::UInt32ToString( (UInt32) scene.materials.size() ) + " skins=" + CORE::UInt32ToString( (UInt32) scene.skins.size() ) +
                    " animations=" + CORE::UInt32ToString( (UInt32) scene.animations.size() ) + " errors=" + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_ERROR ) ) +
                    " warnings=" + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_WARNING ) ) + " skipped=" + CORE::UInt32ToString( report.GetItemCount( REPORTITEM_SKIPPED ) ) + "\n" +
                    report.ToSummaryText() + "\n";
        }
        FILE* result = fopen( out.C_String(), "wb" );
        if ( GUCEF_NULL != result )
        {
            fwrite( text.C_String(), 1, text.ByteSize() - 1, result );
            fclose( result );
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
TestRepeatedImport( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Repeat: importing the same file twice gives the same scene, and a second scene is not influenced by the first" )
    try
    {
        CTestMayaAscii ascii = NewScene();
        AddCube( ascii, "box", "boxShape", false, true );
        CAssetScene first;
        CConversionReport firstReport;
        REQUIRE( ImportAscii( ascii, "repeat", first, firstReport ) );
        CAssetScene second;
        CConversionReport secondReport;
        REQUIRE( ImportAscii( ascii, "repeat", second, secondReport ) );
        REQUIRE( 1 == first.meshes.size() && 1 == second.meshes.size() );
        ASSERT_TRUE( first.nodes.size() == second.nodes.size() && first.materials.size() == second.materials.size() );
        ASSERT_TRUE( first.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() == second.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );
        ASSERT_TRUE( first.meshes[ 0 ].subMeshes[ 0 ].positions == second.meshes[ 0 ].subMeshes[ 0 ].positions );
        ASSERT_TRUE( firstReport.GetItemCount( REPORTITEM_WARNING ) == secondReport.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformMayaImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginMAYA.Import" );

    TestPluginEntry();
    TestUnitsAndFacts();
    TestTransforms();
    TestTransformReports();
    TestHierarchy();
    TestStoredMesh();
    TestMeshDetails();
    TestConstructionHistory();
    TestShadingGroups();
    TestTextures();
    TestSkin();
    TestSkinLimits();
    TestAnimation();
    TestCamera();
    TestUnconvertedContent();
    TestDamagedAscii();
    TestFaceRanges();
    TestBinary();
    TestBinaryMesh();
    TestBinaryNotDecoded();
    TestBinaryDamage();
    TestRepeatedImport();
    TestFilesFromEnvironment();
}

/*-------------------------------------------------------------------------*/
