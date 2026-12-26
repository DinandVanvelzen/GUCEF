/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the light profiles of a scene: the .gupies files and the light user data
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#include "assetcookerOGRE_CLodCooker.h"
#include "assetcookerOGRE_CMeshDeviation.h"

#include "TestCookerSupport.h"
#include "TestCookLodAuto.h"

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

typedef GUCEF::ASSETCOOKER::OGRE::CLodCooker TLodCooker;
typedef GUCEF::ASSETCOOKER::OGRECOMMON::CLodTable TLodTable;
typedef GUCEF::ASSETCOOKER::OGRE::CMeshDeviation TDeviation;

const char* const Group = "LodAutoGroup";

/** A sphere of 'rings' x 'segments' with unwelded seams: 2 * segments + ( rings - 2 ) * segments * 2 triangles */
void
FillSphere( CAssetSubMesh& subMesh, UInt32 rings, UInt32 segments, Float32 radius )
{
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 theta = 3.14159265f * (Float32) r / (Float32) rings;
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 phi = 6.28318531f * (Float32) s / (Float32) segments;
            const Float32 x = sinf( theta ) * cosf( phi ), y = cosf( theta ), z = sinf( theta ) * sinf( phi );
            subMesh.positions.push_back( x * radius ); subMesh.positions.push_back( y * radius ); subMesh.positions.push_back( z * radius );
            subMesh.normals.push_back( x ); subMesh.normals.push_back( y ); subMesh.normals.push_back( z );
            subMesh.uvSets[ 0 ].push_back( (Float32) s / (Float32) segments ); subMesh.uvSets[ 0 ].push_back( (Float32) r / (Float32) rings );
        }
    }
    for ( UInt32 r=0; r<rings; ++r )
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt32 a = r * ( segments + 1 ) + s, b = a + segments + 1;
            if ( r > 0 )
            {
                subMesh.indices.push_back( a ); subMesh.indices.push_back( b ); subMesh.indices.push_back( a + 1 );
            }
            if ( r + 1 < rings )
            {
                subMesh.indices.push_back( a + 1 ); subMesh.indices.push_back( b ); subMesh.indices.push_back( b + 1 );
            }
        }
}

/** A scene with one sphere mesh on the node "Ball"; 'ball' receives the node */
void
BuildBallScene( CAssetScene& scene, UInt32 rings, UInt32 segments, UInt32& ball )
{
    CAssetMaterial material;
    material.name = "BallMaterial";
    scene.materials.push_back( material );
    ball = scene.AddNode( "Ball" );
    CAssetMesh mesh;
    mesh.name = "BallMesh";
    CAssetSubMesh subMesh;
    FillSphere( subMesh, rings, segments, 0.5f );
    subMesh.materialIndex = 0;
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    scene.nodes[ ball ].mesh = 0;
}

/** Cooks the scene as "Props/Ball.fbx" with the LOD policy into "work/<folder>" and loads the mesh */
Ogre::MeshPtr
CookBall( const CORE::CString& folder, const CORE::CString& policy, const CAssetScene& scene, CConversionReport& report )
{
    MakeWorkFolder( folder );
    CCookSettings settings;
    settings.lodPolicy = policy;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Ball.fbx", asset ) )
        return Ogre::MeshPtr();
    settings.assets.push_back( asset );
    if ( !CookIntermediate( folder, settings, report ) || report.HasFailures() )
        return Ogre::MeshPtr();
    if ( !UseOgreGroup( Group, GetProfileDir( folder ) ) )
        return Ogre::MeshPtr();
    return Ogre::MeshManager::getSingleton().load( "pack/Props/Ball/BallMesh.mesh", Group );
}

UInt32
TrianglesOfLevel( const Ogre::MeshPtr& mesh, UInt32 lod )
{
    UInt32 vertices = 0, triangles = 0;
    TLodCooker::CountLevel( mesh, lod, vertices, triangles );
    return triangles;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookLodAutoTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.LodAuto" );

    GUCEF_TESTFW_TESTCASE( "UnrealAutoScreenSize: no deviation is 1, the projection of 90 degrees at 1920 x 1080 gives the size of the bounding sphere at the view distance of the deviation" )
    try
    {
        ASSERT_TRUE( Near( 1.0f, TLodTable::UnrealAutoScreenSize( 0.0f, 8.0f, 100.0f ) ) );
        // d = 1 * 960 / 8 = 120; 2 * max( 0.5, 0.5 * 1920 / 1080 ) * 100 / ( 120 + 100 )
        const Float32 expected = 2.0f * ( 0.5f * 1920.0f / 1080.0f ) * 100.0f / 220.0f;
        ASSERT_TRUE( Near( expected, TLodTable::UnrealAutoScreenSize( 1.0f, 8.0f, 100.0f ), 1e-5f ) );
        // a larger deviation, a larger pixel error: smaller on the screen
        ASSERT_TRUE( TLodTable::UnrealAutoScreenSize( 4.0f, 8.0f, 100.0f ) < TLodTable::UnrealAutoScreenSize( 1.0f, 8.0f, 100.0f ) );
        ASSERT_TRUE( TLodTable::UnrealAutoScreenSize( 1.0f, 16.0f, 100.0f ) > TLodTable::UnrealAutoScreenSize( 1.0f, 8.0f, 100.0f ) );
        // a view distance under 1 is held to 1: 2 * ( 0.5 * 1920 / 1080 ) * 0.5 / 1
        ASSERT_TRUE( Near( 2.0f * ( 0.5f * 1920.0f / 1080.0f ) * 0.5f, TLodTable::UnrealAutoScreenSize( 0.001f, 8.0f, 0.5f ), 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSurfaceDeviation: a surface against itself is 0, a quad moved 0.1 along its normal is 0.1, a surface without triangles cannot be measured" )
    try
    {
        const Float32 quad[ 12 ] = { 0, 0, 0,  1, 0, 0,  1, 1, 0,  0, 1, 0 };
        const Float32 moved[ 12 ] = { 0, 0, 0.1f,  1, 0, 0.1f,  1, 1, 0.1f,  0, 1, 0.1f };
        const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        ASSERT_TRUE( Near( 0.0f, CSurfaceDeviation::Compute( quad, 4, quad, 4, indices, 6 ), 1e-6f ) );
        ASSERT_TRUE( Near( 0.1f, CSurfaceDeviation::Compute( quad, 4, moved, 4, indices, 6 ), 1e-6f ) );
        ASSERT_TRUE( CSurfaceDeviation::Compute( quad, 4, moved, 4, indices, 0 ) < 0.0f );
        // reference vertices off the edge of the other surface: the largest distance to the nearest point of its triangles, 3 - 1
        const Float32 shifted[ 12 ] = { 2, 0, 0,  3, 0, 0,  3, 1, 0,  2, 1, 0 };
        ASSERT_TRUE( Near( 2.0f, CSurfaceDeviation::Compute( shifted, 4, quad, 4, indices, 6 ), 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NaniteChain: levels that keep half the triangles each, until fewer than the minimum or the maximum number of levels" )
    try
    {
        CAssetLodGroup::TGeneratedVector chain;
        TLodTable::NaniteChain( 2208, 8.0f, 500, 6, chain );
        ASSERT_TRUE( 3 == chain.size() );
        for ( size_t l=0; l<chain.size() && l<3; ++l )
            ASSERT_TRUE( chain[ l ].lodIndex == l + 1 && chain[ l ].baseLevel == l && Near( 0.5f, chain[ l ].percentTriangles ) );
        TLodTable::NaniteChain( 10000000, 8.0f, 500, 6, chain );
        ASSERT_TRUE( 6 == chain.size() );
        TLodTable::NaniteChain( 400, 8.0f, 500, 6, chain );
        ASSERT_TRUE( chain.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Policy auto: a sphere of 2208 triangles without levels gets a chain with halving triangle counts and falling screen values; policy source leaves it alone" )
    try
    {
        CAssetScene scene;
        UInt32 ball = 0;
        BuildBallScene( scene, 24, 48, ball );
        ASSERT_TRUE( 2208 == scene.meshes[ 0 ].subMeshes[ 0 ].indices.size() / 3 );
        CConversionReport report;
        Ogre::MeshPtr mesh = CookBall( "lodautochain", "auto", scene, report );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_TRUE( 4 == mesh->getNumLodLevels() );
            const Float32 base = (Float32) TrianglesOfLevel( mesh, 0 );
            ASSERT_TRUE( Near( 2208.0f, base ) );
            Float32 share = 1.0f;
            Float32 previousValue = 1.0e9f;
            for ( UInt32 l=1; l<mesh->getNumLodLevels(); ++l )
            {
                share *= 0.5f;
                const Float32 measured = (Float32) TrianglesOfLevel( mesh, l ) / base;
                ASSERT_TRUE( fabsf( measured - share ) <= 0.1f * share );
                ASSERT_TRUE( (Float32) mesh->getLodLevel( (unsigned short) l ).userValue < previousValue );
                previousValue = (Float32) mesh->getLodLevel( (unsigned short) l ).userValue;
            }
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "generated level(s) of detail" ) );
        }
        mesh.reset();
        DropOgreGroup( Group );

        CConversionReport sourceReport;
        mesh = CookBall( "lodautosource", "source", scene, sourceReport );
        ASSERT_TRUE( mesh && 1 == mesh->getNumLodLevels() );
        mesh.reset();
        DropOgreGroup( Group );

        // below the minimum number of triangles nothing is generated
        CAssetScene small;
        BuildBallScene( small, 12, 24, ball );
        CConversionReport smallReport;
        mesh = CookBall( "lodautosmall", "auto", small, smallReport );
        ASSERT_TRUE( mesh && 1 == mesh->getNumLodLevels() );
        mesh.reset();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generated levels of the source (percent of triangles 0.5 and 0.5 of that) with stated screen sizes make 2 levels with 50 and 25 percent of the triangles at those sizes" )
    try
    {
        CAssetScene scene;
        UInt32 ball = 0;
        BuildBallScene( scene, 16, 32, ball );
        CAssetLodGroup group;
        group.name = "Ball";
        group.AddLevel( ball, 1.0f );
        group.autoScreenSize = false;
        CAssetLodGroup::SGeneratedLevel first;
        first.lodIndex = 1; first.baseLevel = 0; first.percentTriangles = 0.5f; first.screenRelativeHeight = 0.5f;
        CAssetLodGroup::SGeneratedLevel second;
        second.lodIndex = 2; second.baseLevel = 1; second.percentTriangles = 0.5f; second.screenRelativeHeight = 0.2f;
        group.generated.push_back( first );
        group.generated.push_back( second );
        scene.lodGroups.push_back( group );
        scene.nodes[ ball ].lodGroup = 0;
        const UInt32 triangles = (UInt32) ( scene.meshes[ 0 ].subMeshes[ 0 ].indices.size() / 3 );
        CConversionReport report;
        Ogre::MeshPtr mesh = CookBall( "lodautogen", "auto", scene, report );
        ASSERT_TRUE( mesh && 3 == mesh->getNumLodLevels() );
        if ( mesh && 3 == mesh->getNumLodLevels() )
        {
            ASSERT_TRUE( triangles == TrianglesOfLevel( mesh, 0 ) );
            ASSERT_TRUE( fabsf( (Float32) TrianglesOfLevel( mesh, 1 ) / (Float32) triangles - 0.5f ) <= 0.05f );
            ASSERT_TRUE( fabsf( (Float32) TrianglesOfLevel( mesh, 2 ) / (Float32) triangles - 0.25f ) <= 0.025f );
            ASSERT_TRUE( Near( TLodTable::ToStrategyValue( 0.5f, 0.0f ), (float) mesh->getLodLevel( 1 ).userValue, 1e-5f ) );
            ASSERT_TRUE( Near( TLodTable::ToStrategyValue( 0.2f, 0.0f ), (float) mesh->getLodLevel( 2 ).userValue, 1e-5f ) );
        }
        mesh.reset();
        DropOgreGroup( Group );

        // the policy source cooks only the authored level
        CConversionReport sourceReport;
        mesh = CookBall( "lodautogensource", "source", scene, sourceReport );
        ASSERT_TRUE( mesh && 1 == mesh->getNumLodLevels() );
        mesh.reset();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generated levels with bAutoComputeLODScreenSize: the screen size of a level is the one of the engine formula for its measured deviation and pixel error" )
    try
    {
        CAssetScene scene;
        UInt32 ball = 0;
        BuildBallScene( scene, 16, 32, ball );
        CAssetLodGroup group;
        group.name = "Ball";
        group.AddLevel( ball, 1.0f );
        group.autoScreenSize = true;
        CAssetLodGroup::SGeneratedLevel first;
        first.lodIndex = 1; first.baseLevel = 0; first.percentTriangles = 0.5f; first.pixelError = 8.0f;
        CAssetLodGroup::SGeneratedLevel second;
        second.lodIndex = 2; second.baseLevel = 1; second.percentTriangles = 0.5f; second.pixelError = 4.0f;
        group.generated.push_back( first );
        group.generated.push_back( second );
        scene.lodGroups.push_back( group );
        scene.nodes[ ball ].lodGroup = 0;
        CConversionReport report;
        Ogre::MeshPtr mesh = CookBall( "lodautogenauto", "auto", scene, report );
        ASSERT_TRUE( mesh && 3 == mesh->getNumLodLevels() );
        if ( mesh && 3 == mesh->getNumLodLevels() )
        {
            // the sphere of radius 0.5 m: the bounding sphere of its box has the radius 0.5 * sqrt( 3 ) m; lengths in centimetres
            const Float32 radius = 0.5f * sqrtf( 3.0f ) * 100.0f;
            const Float32 pixelErrors[ 2 ] = { 8.0f, 4.0f };
            Float32 previous = 1.0f;
            for ( UInt32 l=1; l<=2; ++l )
            {
                const Float32 deviation = TDeviation::Compute( *mesh, 0, l ) * 100.0f;
                ASSERT_TRUE( deviation > 0.0f );
                Float32 expected = TLodTable::UnrealAutoScreenSize( deviation, pixelErrors[ l - 1 ], radius );
                if ( expected >= previous )
                    expected = previous * 0.999f;
                previous = expected;
                const Float32 value = TLodTable::ToStrategyValue( expected, 0.0f );
                ASSERT_TRUE( fabsf( (Float32) mesh->getLodLevel( (unsigned short) l ).userValue - value ) <= 0.01f * value );
            }
        }
        mesh.reset();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SimplifyMeshes: its pixel error and the weights of its levels reach the cooked mesh, whose first level stays as it is" )
    try
    {
        CAssetScene source;
        UInt32 ball = 0;
        BuildBallScene( source, 32, 64, ball );
        static const char* const texts[ 3 ] = { "{\"triangles\":2000,\"levels\":[400,60]}", "{\"triangles\":2000,\"levels\":[400,60],\"pixelError\":2}",
                                                "{\"triangles\":2000,\"levels\":[400,60],\"levelWeights\":{\"normalWeight\":0,\"uvWeight\":20}}" };
        static const Float32 pixelErrors[ 3 ] = { 8.0f, 2.0f, 8.0f };
        GUCEF::vector< UInt8 > indices[ 3 ][ 3 ];
        const Float32 radius = 0.5f * sqrtf( 3.0f ) * 100.0f;
        for ( UInt32 r=0; r<3; ++r )
        {
            CAssetScene scene( source );
            CORE::CDataNode settings;
            CConversionReport report;
            CSimplifyMeshesPostProcessor processor;
            ASSERT_TRUE( CCanonicalJson::Parse( texts[ r ], settings ) && processor.Process( scene, settings, report ) );
            Ogre::MeshPtr mesh = CookBall( "lodsimplifymeshes" + CORE::UInt32ToString( r ), "auto", scene, report );
            ASSERT_TRUE( mesh && 3 == mesh->getNumLodLevels() );
            if ( mesh && 3 == mesh->getNumLodLevels() )
            {
                Float32 previous = 1.0f;
                for ( UInt32 l=0; l<3; ++l )
                {
                    const Ogre::IndexData& data = 0 == l ? *mesh->getSubMesh( 0 )->indexData : *mesh->getSubMesh( 0 )->mLodFaceList[ l-1 ];
                    indices[ r ][ l ].resize( data.indexCount * data.indexBuffer->getIndexSize() );
                    data.indexBuffer->readData( data.indexStart * data.indexBuffer->getIndexSize(), indices[ r ][ l ].size(), &indices[ r ][ l ][ 0 ] );
                    if ( 0 == l )
                        continue;
                    const Float32 deviation = TDeviation::Compute( *mesh, 0, l ) * 100.0f;
                    Float32 expected = TLodTable::UnrealAutoScreenSize( deviation, pixelErrors[ r ], radius );
                    if ( expected >= previous )
                        expected = previous * 0.999f;
                    previous = expected;
                    const Float32 value = TLodTable::ToStrategyValue( expected, 0.0f );
                    ASSERT_TRUE( fabsf( (Float32) mesh->getLodLevel( (unsigned short) l ).userValue - value ) <= 0.02f * value );
                }
            }
            mesh.reset();
            DropOgreGroup( Group );
        }
        // the pixel error changes heights only, the weights the further levels only
        for ( UInt32 l=0; l<3; ++l )
            ASSERT_TRUE( !indices[ 0 ][ l ].empty() && indices[ 0 ][ l ] == indices[ 1 ][ l ] );
        ASSERT_TRUE( indices[ 0 ][ 0 ] == indices[ 2 ][ 0 ] && indices[ 0 ][ 1 ] != indices[ 2 ][ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generated levels that cannot be exact are refused by name: a maximum deviation alone and a base level that is not made" )
    try
    {
        CAssetScene scene;
        UInt32 ball = 0;
        BuildBallScene( scene, 16, 32, ball );
        CAssetLodGroup group;
        group.name = "Ball";
        group.AddLevel( ball, 1.0f );
        CAssetLodGroup::SGeneratedLevel deviationOnly;
        deviationOnly.lodIndex = 1; deviationOnly.baseLevel = 0; deviationOnly.maxDeviation = 2.0f; deviationOnly.screenRelativeHeight = 0.5f;
        CAssetLodGroup::SGeneratedLevel orphan;
        orphan.lodIndex = 2; orphan.baseLevel = 1; orphan.percentTriangles = 0.5f; orphan.screenRelativeHeight = 0.2f;
        group.generated.push_back( deviationOnly );
        group.generated.push_back( orphan );
        scene.lodGroups.push_back( group );
        scene.nodes[ ball ].lodGroup = 0;
        CConversionReport report;
        Ogre::MeshPtr mesh = CookBall( "lodautorefuse", "auto", scene, report );
        ASSERT_TRUE( mesh && 1 == mesh->getNumLodLevels() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "reduced to a maximum deviation of" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "is generated from LOD 1, which this mesh does not make" ) );
        mesh.reset();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
