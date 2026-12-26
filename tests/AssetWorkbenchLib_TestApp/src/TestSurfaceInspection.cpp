/*
 *  AssetWorkbenchLib_TestApp: Tests of the views of a surface and of the importance of the parts of a model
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#include "AssetWorkbenchLib_CModelPartImportance.h"
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#include "AssetWorkbenchLib_CSurfacePainter.h"
#define ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#endif /* ASSETWORKBENCHLIB_CSURFACEPAINTER_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#include "AssetWorkbenchLib_CSurfaceTransferReport.h"
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetWorkbenchAssets.h"
#include "TestPackProjectSession.h"
#include "TestSurfaceInspection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETWORKBENCH;

namespace {

bool
IsNear( Float32 a, Float32 b, Float32 distance = 0.01f )
{GUCEF_TRACE;

    return fabsf( a - b ) <= distance;
}

/** Adds a square in the plane of X and Y with its corner at (x, 0), whose texture goes from u to u + uvSize */
void
AddSquare( CAssetSubMesh& subMesh, Float32 x, Float32 side, Float32 u, Float32 uvSize )
{GUCEF_TRACE;

    const UInt32 first = (UInt32) subMesh.m_positions.size() / 3;
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 across = 1 == c || 2 == c ? 1.0f : 0.0f;
        const Float32 up = c > 1 ? 1.0f : 0.0f;
        subMesh.m_positions.push_back( x + across * side );
        subMesh.m_positions.push_back( up * side );
        subMesh.m_positions.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 1.0f );
        subMesh.m_uvSets[ 0 ].push_back( u + across * uvSize );
        subMesh.m_uvSets[ 0 ].push_back( up * uvSize );
    }
    const UInt32 corners[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    for ( UInt32 i=0; i<6; ++i )
        subMesh.m_indices.push_back( first + corners[ i ] );
}

/** Two nodes, "Left" with a square of 1 metre and "Right" below it with one of 2 metres, of the same half of a texture each */
void
MakeSquares( CAssetScene& scene, CSurfacePainter::CInput& input, UInt32 textureSize )
{GUCEF_TRACE;

    scene.m_materials.resize( 1 );
    scene.m_materials[ 0 ].m_name = "Painted";
    scene.m_meshes.resize( 2 );
    scene.m_nodes.resize( 2 );
    for ( UInt32 n=0; n<2; ++n )
    {
        scene.m_meshes[ n ].name = 0 == n ? "Small" : "Large";
        scene.m_meshes[ n ].subMeshes.resize( 1 );
        scene.m_meshes[ n ].subMeshes[ 0 ].m_materialIndex = 0;
        AddSquare( scene.m_meshes[ n ].subMeshes[ 0 ], 0 == n ? 0.0f : 2.0f, 0 == n ? 1.0f : 2.0f, 0 == n ? 0.0f : 0.5f, 0.5f );
        scene.m_nodes[ n ].name = 0 == n ? "Left" : "Right";
        scene.m_nodes[ n ].mesh = (Int32) n;
    }
    scene.m_nodes[ 0 ].children.push_back( 1 );
    scene.m_nodes[ 1 ].parent = 0;
    scene.m_rootNodes.push_back( 0 );
    input.textures.push_back( CSurfacePainter::CMaterialTexture( textureSize, textureSize, 0 ) );
}

/** The colour of a vertex of a painted mesh */
const Float32*
GetColour( const CAssetScene& painted, size_t mesh, size_t vertex = 0 )
{GUCEF_TRACE;

    return &painted.m_meshes[ mesh ].subMeshes[ 0 ].m_colours[ vertex * 4 ];
}

/** The channel with the most light: 0 red, 1 green, 2 blue */
UInt32
GetStrongest( const Float32* colour )
{GUCEF_TRACE;

    return colour[ 0 ] >= colour[ 1 ] && colour[ 0 ] >= colour[ 2 ] ? 0 : ( colour[ 1 ] >= colour[ 2 ] ? 1 : 2 );
}

} // namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSurfaceInspectionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.SurfaceInspection" );

    GUCEF_TESTFW_TESTCASE( "The texel density of a model is measured by area, and is blue below the wanted one and yellow to red above it" )
        try
        {
            CAssetScene scene;
            CSurfacePainter::CInput input;
            MakeSquares( scene, input, 1024 );
            // 512 texels on 1 metre and on 2 metres
            CSurfacePainter::CFacts facts;
            CSurfacePainter::MeasureDensity( scene, input.textures, facts );
            REQUIRE( IsNear( facts.medianDensity, 256.0f, 1.0f ) && IsNear( facts.lowDensity, 256.0f, 1.0f ) && IsNear( facts.highDensity, 512.0f, 1.0f ) );

            CAssetScene painted;
            CORE::CString problem;
            input.wantedDensity = 512.0f;
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_DENSITY, input, painted, facts, problem ) );
            REQUIRE( 4 == facts.triangles && IsNear( facts.usedDensity, 512.0f ) && 2 == painted.m_meshes.size() && 1 == painted.m_materials.size() && painted.m_materials[ 0 ].m_unlit );
            REQUIRE( 1 == GetStrongest( GetColour( painted, 0 ) ) );
            REQUIRE( GetColour( painted, 1 )[ 2 ] > GetColour( painted, 0 )[ 2 ] );
            input.wantedDensity = 64.0f;
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_DENSITY, input, painted, facts, problem ) );
            REQUIRE( 0 == GetStrongest( GetColour( painted, 0 ) ) );
            // the node scales what is below it
            scene.m_nodes[ 0 ].transform.scale = MATH::CTVector3D< Float32 >( 2.0f, 2.0f, 2.0f );
            CSurfacePainter::MeasureDensity( scene, input.textures, facts );
            REQUIRE( IsNear( facts.medianDensity, 128.0f, 1.0f ) );
            // nothing can be said without a texture
            input.textures.clear();
            REQUIRE( !CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_DENSITY, input, painted, facts, problem ) && !problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Triangles that share an edge of the texture layout are one island, which gets one colour" )
        try
        {
            CAssetSubMesh subMesh;
            AddSquare( subMesh, 0.0f, 1.0f, 0.0f, 0.25f );
            AddSquare( subMesh, 1.0f, 1.0f, 0.5f, 0.25f );
            GUCEF::vector< UInt32 > islands;
            REQUIRE( 2 == CSurfacePainter::FindIslands( subMesh, 0, islands ) && 4 == islands.size() );
            REQUIRE( islands[ 0 ] == islands[ 1 ] && islands[ 2 ] == islands[ 3 ] && islands[ 0 ] != islands[ 2 ] );

            CAssetScene scene;
            CAssetScene painted;
            CSurfacePainter::CInput input;
            CSurfacePainter::CFacts facts;
            CORE::CString problem;
            MakeSquares( scene, input, 64 );
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_ISLANDS, input, painted, facts, problem ) && 2 == facts.islands );
            const Float32* const left = GetColour( painted, 0 );
            const Float32* const right = GetColour( painted, 1 );
            REQUIRE( fabsf( left[ 0 ] - right[ 0 ] ) + fabsf( left[ 1 ] - right[ 1 ] ) + fabsf( left[ 2 ] - right[ 2 ] ) > 0.1f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "What the rays of a bake missed is red where the picture of the bake says so, and a bake without a picture is told apart from one that missed nothing" )
        try
        {
            CAssetScene scene;
            CAssetScene painted;
            CSurfacePainter::CInput input;
            CSurfacePainter::CFacts facts;
            CORE::CString problem;
            MakeSquares( scene, input, 64 );
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_MISSED, input, painted, facts, problem ) && facts.missedPart < 0.0f );
            REQUIRE( 2 == GetStrongest( GetColour( painted, 0 ) ) );

            // the left half of the picture, which the square of 1 metre uses, was missed
            UInt8 pixels[ 64 * 64 ];
            for ( UInt32 p=0; p<64*64; ++p )
                pixels[ p ] = p % 64 < 32 ? 255 : 0;
            input.textures[ 0 ].SetMissed( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( pixels, 64, 64, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) ) );
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_MISSED, input, painted, facts, problem ) );
            REQUIRE( IsNear( facts.missedPart, 0.2f, 0.03f ) );
            REQUIRE( 0 == GetStrongest( GetColour( painted, 0 ) ) && GetColour( painted, 0 )[ 0 ] > 2.0f * GetColour( painted, 0 )[ 1 ] );
            REQUIRE( GetColour( painted, 1, 2 )[ 0 ] < 1.2f * GetColour( painted, 1, 2 )[ 1 ] );
            REQUIRE( painted.m_meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() > 2 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The importance of a part counts for what is below it, the last part that fits counts, and a picked part stays bright" )
        try
        {
            CAssetScene scene;
            CAssetScene painted;
            CSurfacePainter::CInput input;
            CSurfacePainter::CFacts facts;
            CORE::CString problem;
            MakeSquares( scene, input, 64 );
            CModelPartImportance::TPartVector& parts = input.parts;
            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_NODE, "Left", 2.0f, problem ) );
            REQUIRE( !CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_NODE, "Left", 5.0f, problem ) && !problem.IsNULLOrEmpty() );
            CModelPartImportance::TFloatVector values;
            CModelPartImportance::GetVertexImportance( scene, 1, 0, parts, values );
            REQUIRE( 4 == values.size() && IsNear( values[ 0 ], 2.0f ) );
            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_NODE, "Right", 0.5f, problem ) );
            CModelPartImportance::GetVertexImportance( scene, 1, 0, parts, values );
            REQUIRE( IsNear( values[ 0 ], 0.5f ) );
            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_MATERIAL, "Painted", 3.0f, problem ) );
            CModelPartImportance::GetVertexImportance( scene, 1, 0, parts, values );
            REQUIRE( IsNear( values[ 0 ], 3.0f ) );
            REQUIRE( CModelPartImportance::Remove( parts, CModelPartImportance::CPart::KIND_MATERIAL, "Painted" ) && !CModelPartImportance::Remove( parts, CModelPartImportance::CPart::KIND_MATERIAL, "Painted" ) );

            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_IMPORTANCE, input, painted, facts, problem ) );
            REQUIRE( IsNear( facts.leastImportance, 0.5f ) && IsNear( facts.mostImportance, 2.0f ) );
            const Float32 before = GetColour( painted, 0 )[ 0 ];
            input.hasPickedPart = true;
            input.pickedPart = CModelPartImportance::CPart( CModelPartImportance::CPart::KIND_SUBMESH, "large/*", 1.0f );
            REQUIRE( CSurfacePainter::Paint( scene, CSurfacePainter::VIEW_IMPORTANCE, input, painted, facts, problem ) );
            REQUIRE( GetColour( painted, 0 )[ 0 ] < 0.6f * before );

            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_MATERIAL, "paint*", 0.0f, problem ) );
            CModelPartImportance::TPartVector found;
            CModelPartImportance::GetPartsOfModel( scene, parts, found );
            REQUIRE( CModelPartImportance::Find( found, CModelPartImportance::CPart::KIND_NODE, "Right" ) >= 0 && CModelPartImportance::Find( found, CModelPartImportance::CPart::KIND_SUBMESH, "Small/0" ) >= 0 &&
                     CModelPartImportance::Find( found, CModelPartImportance::CPart::KIND_MATERIAL, "Painted" ) >= 0 && CModelPartImportance::Find( found, CModelPartImportance::CPart::KIND_MATERIAL, "paint*" ) >= 0 );
            REQUIRE( IsNear( found[ CModelPartImportance::Find( found, CModelPartImportance::CPart::KIND_MATERIAL, "Painted" ) ].m_importance, 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The joints of heads and hands have more importance until a part is named, and a joint counts with those below it" )
        try
        {
            CAssetScene scene;
            BuildTestTubeScene( scene, true );
            Int32 shown = -1;
            for ( size_t n=0; n<scene.m_nodes.size(); ++n )
            {
                if ( scene.m_nodes[ n ].mesh >= 0 )
                    shown = (Int32) n;
                if ( "Bone2" == scene.m_nodes[ n ].name )
                    scene.m_nodes[ n ].name = "Head";
            }
            REQUIRE( shown >= 0 );
            const CAssetSubMesh& subMesh = scene.m_meshes[ scene.m_nodes[ shown ].mesh ].subMeshes[ 0 ];
            CModelPartImportance::TPartVector parts;
            CModelPartImportance::TFloatVector values;
            CORE::CString problem;
            CModelPartImportance::GetVertexImportance( scene, (UInt32) shown, 0, parts, values );
            REQUIRE( values.size() == subMesh.GetVertexCount() );
            for ( size_t v=0; v<values.size(); ++v )
                REQUIRE( fabsf( subMesh.m_positions[ v*3+1 ] - 2.0f ) < 0.06f || IsNear( values[ v ], subMesh.m_positions[ v*3+1 ] > 2.0f ? ASSETCONVERTER::CSurfaceImportance::DefaultImportance : 1.0f ) );
            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_JOINT, "Bone1", 0.0f, problem ) );
            CModelPartImportance::GetVertexImportance( scene, (UInt32) shown, 0, parts, values );
            for ( size_t v=0; v<values.size(); ++v )
                REQUIRE( fabsf( subMesh.m_positions[ v*3+1 ] - 1.0f ) < 0.06f || IsNear( values[ v ], subMesh.m_positions[ v*3+1 ] > 1.0f ? 0.0f : 1.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The importance of the parts is a member of the item of a pack project: an edit is one step of the history, and without parts the member goes" )
        try
        {
            CPackSessionBench bench;
            REQUIRE( bench.SetUp( "parts" ) );
            REQUIRE( bench.EditItem( "{\"action\":\"change\",\"id\":\"cube\",\"item\":{\"parts\":[{\"kind\":\"node\",\"name\":\"lid\",\"importance\":2}]}}" ) );
            const CORE::CString original = bench.GetText();
            CModelPartImportance::TPartVector parts;
            parts = bench.session.GetProject().FindItem( "cube" )->GetParts();
            REQUIRE( 1 == parts.size() && CModelPartImportance::CPart::KIND_NODE == parts[ 0 ].m_kind && "lid" == parts[ 0 ].m_name && IsNear( parts[ 0 ].m_importance, 2.0f ) );

            CORE::CString message;
            REQUIRE( CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_NODE, "lid", 2.5f, message ) && CModelPartImportance::Set( parts, CModelPartImportance::CPart::KIND_MATERIAL, "badge", 3.0f, message ) );
            CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
            CModelPartImportance::AddChange( *bench.session.GetProject().FindItem( "cube" ), parts, operations );
            REQUIRE( bench.session.EditItems( operations, message ) );
            parts = bench.session.GetProject().FindItem( "cube" )->GetParts();
            REQUIRE( 2 == parts.size() && IsNear( parts[ 0 ].m_importance, 2.5f ) && CModelPartImportance::CPart::KIND_MATERIAL == parts[ 1 ].m_kind );
            // the rule of a conversion with the parts, which a reduction of the shown model has too
            CORE::CDataNode rule;
            CModelPartImportance::MakeRule( parts, rule );
            CModelPartImportance::TPartVector read;
            const CORE::CDataNode* const list = rule.FindChild( ASSETCONVERTER::CSurfaceImportance::SettingParts );
            REQUIRE( ASSETCONVERTER::CSurfaceImportance::SettingsName == rule.GetName() && GUCEF_NULL != list && ASSETCONVERTER::CSurfacePart::Deserialize( *list, read, message ) );
            REQUIRE( 2 == read.size() && "lid" == read[ 0 ].m_name && IsNear( read[ 0 ].m_importance, 2.5f ) && "badge" == read[ 1 ].m_name && IsNear( read[ 1 ].m_importance, 3.0f ) );
            CModelPartImportance::MakeRule( CModelPartImportance::TPartVector(), rule );
            REQUIRE( !rule.HasChildren() );
            REQUIRE( bench.session.Undo() && original == bench.GetText() );
            parts.clear();
            CORE::CDataNode removal( "operations", GUCEF_DATATYPE_ARRAY );
            CModelPartImportance::AddChange( *bench.session.GetProject().FindItem( "cube" ), parts, removal );
            REQUIRE( bench.session.EditItems( removal, message ) && bench.session.GetProject().FindItem( "cube" )->GetParts().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The records of a conversion say which texture sets were baked, what missed, and how far the result is from its source" )
        try
        {
            CORE::CDataNode sidecar;
            REQUIRE( CCanonicalJson::Parse( "{\"extras\":{\"transferredSurfaces\":[{\"mesh\":\"Crate\",\"material\":\"crate_surface0\",\"method\":\"newLayout\",\"reason\":\"few triangles stay\","
                                            "\"textureSize\":1024,\"islands\":12,\"cover\":0.78,\"missed\":0.004,\"deviation\":0.01}]}}", sidecar ) );
            CSurfaceTransferReport report;
            REQUIRE( report.IsEmpty() && !report.NeedsLook() );
            report.ReadSidecar( sidecar );
            REQUIRE( 1 == report.GetTextureSets().size() && GUCEF_NULL != report.FindTextureSet( "crate_surface0" ) && GUCEF_NULL == report.FindTextureSet( "crate" ) );
            REQUIRE( 12 == report.GetTextureSets()[ 0 ].GetIslands() && 1024 == report.GetTextureSets()[ 0 ].GetTextureSize() && !report.NeedsLook() );
            const CORE::CString text = CSurfaceTransferReport::Describe( report.GetTextureSets()[ 0 ] );
            REQUIRE( text.HasSubstr( "newLayout", true ) >= 0 && text.HasSubstr( "0.4 %", true ) >= 0 );

            CORE::CDataNode document;
            REQUIRE( CCanonicalJson::Parse( "{\"mesh\":\"Crate\",\"isAboveLimit\":true,\"difference\":0.09,\"outlineDifference\":0.01,\"localDifference\":0.2,\"addedFlicker\":0,"
                                            "\"views\":[{\"distance\":25,\"elevation\":50,\"direction\":0,\"difference\":0.09,\"localDifference\":0.2,\"isAboveLimit\":true},"
                                            "{\"distance\":60,\"elevation\":50,\"direction\":0,\"difference\":0.03,\"localDifference\":0.1,\"isAboveLimit\":false}]}", document ) );
            report.AddComparison( document, "sheet.png" );
            REQUIRE( report.NeedsLook() && 1 == report.GetComparisons().size() && "sheet.png" == report.GetComparisons()[ 0 ].GetSheet() );
            CSurfaceTransferReport::CView view;
            REQUIRE( report.FindView( 60.0f, 50.0f, 0, view ) && IsNear( view.GetDifference(), 0.03f, 0.0001f ) && !view.IsAboveLimit() );
            REQUIRE( !report.FindView( 200.0f, 50.0f, 0, view ) && !report.FindView( 60.0f, 50.0f, 3, view ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
