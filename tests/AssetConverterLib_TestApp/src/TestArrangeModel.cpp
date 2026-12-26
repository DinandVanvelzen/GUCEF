/*
 *  AssetConverterLib_TestApp: Tests of models that are arranged out of an asset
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

#ifndef ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H
#include "AssetConverterLib_CArrangeModelPostProcessor.h"
#define ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H
#include "AssetConverterLib_CArrangeModelSettings.h"
#define ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H
#endif /* ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "TestAssetConverterSupport.h"
#include "TestArrangeModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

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

/** A square in the plane of x and y from 0 to 'size' that faces along +z, with a texture over it */
void
MakeSquare( CAssetSubMesh& subMesh, Float32 size, Int32 material )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<4; ++v )
    {
        const Float32 u = (Float32) ( v & 1 ), w = (Float32) ( v >> 1 );
        subMesh.m_positions.push_back( u * size );
        subMesh.m_positions.push_back( w * size );
        subMesh.m_positions.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 1.0f );
        subMesh.m_uvSets[ 0 ].push_back( u );
        subMesh.m_uvSets[ 0 ].push_back( w );
    }
    const UInt32 corners[ 6 ] = { 0, 1, 2, 2, 1, 3 };
    subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
    subMesh.m_materialIndex = material;
}

/*-------------------------------------------------------------------------*/

/** The corners of what the triangles use */
void
GetCorners( const CAssetScene& scene, Float32 low[ 3 ], Float32 high[ 3 ] )
{GUCEF_TRACE;

    bool isFirst = true;
    for ( size_t s=0; s<scene.m_meshes[ 0 ].subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ s ];
        for ( size_t i=0; i<subMesh.m_indices.size(); ++i, isFirst=false )
            for ( UInt32 a=0; a<3; ++a )
            {
                const Float32 value = subMesh.m_positions[ (size_t) subMesh.m_indices[ i ] * 3 + a ];
                low[ a ] = isFirst || value < low[ a ] ? value : low[ a ];
                high[ a ] = isFirst || value > high[ a ] ? value : high[ a ];
            }
    }
}

/*-------------------------------------------------------------------------*/

bool
HasCorners( const CAssetScene& scene, Float32 lowX, Float32 lowY, Float32 lowZ, Float32 highX, Float32 highY, Float32 highZ )
{GUCEF_TRACE;

    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f }, high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    GetCorners( scene, low, high );
    return Near( low[ 0 ], lowX ) && Near( low[ 1 ], lowY ) && Near( low[ 2 ], lowZ ) && Near( high[ 0 ], highX ) && Near( high[ 1 ], highY ) && Near( high[ 2 ], highZ );
}

/*-------------------------------------------------------------------------*/

/** Whether the first triangle of a submesh faces along its first normal */
bool
IsFacingItsNormal( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const Float32* a = &subMesh.m_positions[ (size_t) subMesh.m_indices[ 0 ] * 3 ];
    const Float32* b = &subMesh.m_positions[ (size_t) subMesh.m_indices[ 1 ] * 3 ];
    const Float32* c = &subMesh.m_positions[ (size_t) subMesh.m_indices[ 2 ] * 3 ];
    const Float32 u[ 3 ] = { b[ 0 ]-a[ 0 ], b[ 1 ]-a[ 1 ], b[ 2 ]-a[ 2 ] }, v[ 3 ] = { c[ 0 ]-a[ 0 ], c[ 1 ]-a[ 1 ], c[ 2 ]-a[ 2 ] };
    const Float32* n = &subMesh.m_normals[ (size_t) subMesh.m_indices[ 0 ] * 3 ];
    return ( u[ 1 ]*v[ 2 ]-u[ 2 ]*v[ 1 ] ) * n[ 0 ] + ( u[ 2 ]*v[ 0 ]-u[ 0 ]*v[ 2 ] ) * n[ 1 ] + ( u[ 0 ]*v[ 1 ]-u[ 1 ]*v[ 0 ] ) * n[ 2 ] > 0.0f;
}

/*-------------------------------------------------------------------------*/

/**
 *  "shelf": the nodes "Left" at x 0 with a square of 1 m of "Wood" and below it "Left_Trim" at y 1 with one of "Metal", and "Right" at x 10 with a
 *  square of 2 m of "Wood"
 */
void
MakeShelf( CAssetScene& scene )
{GUCEF_TRACE;

    scene = CAssetScene();
    scene.m_name = "shelf";
    scene.m_materials.resize( 2 );
    scene.m_materials[ 0 ].m_name = "Wood";
    scene.m_materials[ 1 ].m_name = "Metal";
    scene.m_meshes.resize( 3 );
    for ( UInt32 m=0; m<3; ++m )
    {
        scene.m_meshes[ m ].subMeshes.resize( 1 );
        MakeSquare( scene.m_meshes[ m ].subMeshes[ 0 ], 2 == m ? 2.0f : 1.0f, 1 == m ? 1 : 0 );
    }
    const UInt32 left = scene.AddNode( "Left" );
    const UInt32 trim = scene.AddNode( "Left_Trim", (Int32) left );
    const UInt32 right = scene.AddNode( "Right" );
    scene.m_nodes[ left ].mesh = 0;
    scene.m_nodes[ trim ].mesh = 1;
    scene.m_nodes[ right ].mesh = 2;
    scene.m_nodes[ trim ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
    scene.m_nodes[ right ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 10.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

/** The shelf after the post-processor with the settings */
bool
Arrange( const char* settingsAsJson, CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    MakeShelf( scene );
    CORE::CDataNode settings;
    if ( !CCanonicalJson::Parse( settingsAsJson, settings ) )
        return false;
    report.SelectAsset( scene.m_name );
    CArrangeModelPostProcessor postProcessor;
    return postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformArrangeModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.ArrangeModel" );

    GUCEF_TESTFW_TESTCASE( "SubMesh: a matrix moves the positions and turns the normals; one that mirrors keeps the front faces in front" )
        try
        {
            CAssetSubMesh subMesh;
            MakeSquare( subMesh, 1.0f, 0 );
            ASSERT_TRUE( IsFacingItsNormal( subMesh ) );
            MATH::TFloat32Matrix4D matrix = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
            matrix( 0, 0 ) = -2.0f;
            matrix( 1, 3 ) = 5.0f;
            subMesh.Transform( matrix );
            ASSERT_TRUE( Near( subMesh.m_positions[ 3 ], -2.0f ) && Near( subMesh.m_positions[ 4 ], 5.0f ) );
            ASSERT_TRUE( Near( subMesh.m_normals[ 2 ], 1.0f ) && IsFacingItsNormal( subMesh ) );

            // the normal of a slope that is stretched stays perpendicular to it
            CAssetSubMesh slope;
            MakeSquare( slope, 1.0f, 0 );
            for ( UInt32 v=0; v<4; ++v )
            {
                slope.m_positions[ v*3+2 ] = slope.m_positions[ v*3 ];
                slope.m_normals[ v*3 ] = -0.70710678f;
                slope.m_normals[ v*3+2 ] = 0.70710678f;
            }
            matrix = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
            matrix( 0, 0 ) = 3.0f;
            slope.Transform( matrix );
            const Float32 along = ( slope.m_positions[ 3 ] - slope.m_positions[ 0 ] ) * slope.m_normals[ 0 ] + ( slope.m_positions[ 5 ] - slope.m_positions[ 2 ] ) * slope.m_normals[ 2 ];
            ASSERT_TRUE( Near( along, 0.0f ) && Near( slope.m_normals[ 0 ]*slope.m_normals[ 0 ] + slope.m_normals[ 2 ]*slope.m_normals[ 2 ], 1.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "SubMesh: two are joined when they have the same material and streams, else both stay as they are" )
        try
        {
            CAssetSubMesh first, second, other, plain;
            MakeSquare( first, 1.0f, 0 );
            MakeSquare( second, 2.0f, 0 );
            MakeSquare( other, 1.0f, 1 );
            MakeSquare( plain, 1.0f, 0 );
            plain.m_uvSets[ 0 ].clear();
            ASSERT_TRUE( first.Append( second ) );
            ASSERT_TRUE( 8 == first.GetVertexCount() && 4 == first.GetTriangleCount() && 4 == first.m_indices[ 6 ] && 16 == first.m_uvSets[ 0 ].size() );
            ASSERT_FALSE( first.Append( other ) );
            ASSERT_FALSE( first.Append( plain ) );
            ASSERT_TRUE( 8 == first.GetVertexCount() && 4 == first.GetTriangleCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "SubMesh: a cut ends at the border with the texture where it was; what is outside goes" )
        try
        {
            CAssetSubMesh subMesh;
            MakeSquare( subMesh, 1.0f, 0 );
            const Float32 low[ 3 ] = { 0.25f, -1.0f, -1.0f }, high[ 3 ] = { 0.75f, 0.5f, 1.0f };
            subMesh.Clip( low, high );
            ASSERT_TRUE( subMesh.GetTriangleCount() > 1 );
            Float32 area = 0.0f;
            for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
            {
                const Float32* a = &subMesh.m_positions[ (size_t) subMesh.m_indices[ i ] * 3 ];
                const Float32* b = &subMesh.m_positions[ (size_t) subMesh.m_indices[ i+1 ] * 3 ];
                const Float32* c = &subMesh.m_positions[ (size_t) subMesh.m_indices[ i+2 ] * 3 ];
                area += 0.5f * ( ( b[ 0 ]-a[ 0 ] ) * ( c[ 1 ]-a[ 1 ] ) - ( b[ 1 ]-a[ 1 ] ) * ( c[ 0 ]-a[ 0 ] ) );
            }
            ASSERT_TRUE( Near( area, 0.25f ) );
            for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
            {
                const size_t v = subMesh.m_indices[ i ];
                ASSERT_TRUE( subMesh.m_positions[ v*3 ] > 0.2499f && subMesh.m_positions[ v*3 ] < 0.7501f && subMesh.m_positions[ v*3+1 ] < 0.5001f );
                ASSERT_TRUE( Near( subMesh.m_positions[ v*3 ], subMesh.m_uvSets[ 0 ][ v*2 ] ) && Near( subMesh.m_positions[ v*3+1 ], subMesh.m_uvSets[ 0 ][ v*2+1 ] ) );
            }
            const Float32 farLow[ 3 ] = { 5.0f, 5.0f, 5.0f }, farHigh[ 3 ] = { 6.0f, 6.0f, 6.0f };
            subMesh.Clip( farLow, farHigh );
            ASSERT_TRUE( 0 == subMesh.GetTriangleCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Arrange: the parts that are named become one model with one submesh per material, standing on the ground" )
        try
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Left\"]}", scene, report ) );
            ASSERT_TRUE( 1 == scene.m_nodes.size() && 1 == scene.m_meshes.size() && 2 == scene.m_meshes[ 0 ].subMeshes.size() && 2 == scene.m_materials.size() );
            ASSERT_TRUE( HasCorners( scene, -0.5f, 0.0f, 0.0f, 0.5f, 2.0f, 0.0f ) );
            ASSERT_TRUE( GUCEF_NULL != scene.m_extras.FindChild( CArrangeModelPostProcessor::ExtrasName ) );

            // all of it: the two of wood are one submesh
            ASSERT_TRUE( Arrange( "{\"origin\":\"source\"}", scene, report ) );
            ASSERT_TRUE( 2 == scene.m_meshes[ 0 ].subMeshes.size() && 6 == scene.m_meshes[ 0 ].GetTriangleCount() && HasCorners( scene, 0.0f, 0.0f, 0.0f, 12.0f, 2.0f, 0.0f ) );
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Left*\"],\"withoutNodes\":[\"*_Trim\"]}", scene, report ) );
            ASSERT_TRUE( 1 == scene.m_meshes[ 0 ].subMeshes.size() && 1 == scene.m_materials.size() && HasCorners( scene, -0.5f, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f ) );
            ASSERT_TRUE( Arrange( "{\"withoutMaterials\":[\"Wood\"]}", scene, report ) );
            ASSERT_TRUE( 2 == scene.m_meshes[ 0 ].GetTriangleCount() && 1 == scene.m_materials.size() && "Metal" == scene.m_materials[ 0 ].m_name && 0 == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_materialIndex );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Arrange: the model is turned, cut, moved to its origin, fitted evenly, scaled and stretched" )
        try
        {
            CAssetScene scene;
            CConversionReport report;
            // about y the width becomes the length
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Right\"],\"turn\":90}", scene, report ) && HasCorners( scene, 0.0f, 0.0f, -1.0f, 0.0f, 2.0f, 1.0f ) );
            ASSERT_TRUE( IsFacingItsNormal( scene.m_meshes[ 0 ].subMeshes[ 0 ] ) && Near( scene.m_meshes[ 0 ].subMeshes[ 0 ].m_normals[ 0 ], 1.0f ) );
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Right\"],\"turn\":[90,0,0],\"origin\":\"centre\"}", scene, report ) && HasCorners( scene, -1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f ) );
            ASSERT_TRUE( Arrange( "{\"clip\":{\"low\":[10.5,0,-1],\"high\":[11,2,1]}}", scene, report ) && HasCorners( scene, -0.25f, 0.0f, 0.0f, 0.25f, 2.0f, 0.0f ) );
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Right\"],\"origin\":[10,1,0]}", scene, report ) && HasCorners( scene, 0.0f, -1.0f, 0.0f, 2.0f, 1.0f, 0.0f ) );
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Left\"],\"fit\":[3,1,0]}", scene, report ) && HasCorners( scene, -0.25f, 0.0f, 0.0f, 0.25f, 1.0f, 0.0f ) );
            ASSERT_TRUE( Arrange( "{\"nodes\":[\"Right\"],\"fit\":[1,0,0],\"scale\":2,\"stretch\":[1,3,1]}", scene, report ) && HasCorners( scene, -1.0f, 0.0f, 0.0f, 1.0f, 6.0f, 0.0f ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Arrange: a name that fits nothing, settings that are not known and a model of nothing are errors and leave the asset as it was" )
        try
        {
            const char* const wrong[] = { "{\"nodes\":[\"Nobody\"]}", "{\"withoutNodes\":[\"Nobody\"]}", "{\"withoutMaterials\":[\"Glass\"]}", "{\"nods\":[\"Left\"]}",
                                          "{\"origin\":\"somewhere\"}", "{\"scale\":-1}", "{\"withoutMaterials\":[\"Wood\",\"Metal\"]}" };
            for ( size_t w=0; w<sizeof( wrong ) / sizeof( wrong[ 0 ] ); ++w )
            {
                CAssetScene scene;
                CConversionReport report;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ArrangeModelTests: " << wrong[ w ] );
                ASSERT_FALSE( Arrange( wrong[ w ], scene, report ) );
                ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) > 0 && 3 == scene.m_nodes.size() && 3 == scene.m_meshes.size() );
            }

            // nothing is asked for: the asset stays a scene
            CAssetScene scene;
            MakeShelf( scene );
            CORE::CDataNode none( "settings", GUCEF_DATATYPE_OBJECT );
            ASSERT_FALSE( CArrangeModelPostProcessor().IsActiveFor( scene, none ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
