/*
 *  AssetConverterLib tests: the importance of the parts of a model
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "TestAssetConverterSupport.h"
#include "TestSurfaceImportance.h"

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

typedef CSurfaceImportance::TFloatVector TFloatVector;

/** A cloth of 1 x 1 with waves that faces up, from 'left' to the right. The joint 0 has the left end and 1 the right end */
CAssetSubMesh
MakeSheet( UInt32 cells, Float32 left, Float32 wave )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    subMesh.m_influencesPerVertex = 2;
    for ( UInt32 v=0; v<=cells; ++v )
        for ( UInt32 u=0; u<=cells; ++u )
        {
            const Float32 x = (Float32) u / (Float32) cells, z = (Float32) v / (Float32) cells;
            const Float32 values[ 6 ] = { left + x, wave * sinf( 25.0f * x ) * sinf( 25.0f * z ), -z, 0.0f, 1.0f, 0.0f };
            subMesh.m_positions.insert( subMesh.m_positions.end(), values, values + 3 );
            subMesh.m_normals.insert( subMesh.m_normals.end(), values + 3, values + 6 );
            subMesh.m_uvSets[ 0 ].push_back( x );
            subMesh.m_uvSets[ 0 ].push_back( z );
            subMesh.m_joints.push_back( 0 );
            subMesh.m_joints.push_back( 1 );
            const Float32 right = x < 0.4f ? 0.0f : ( x > 0.6f ? 1.0f : 0.5f );
            subMesh.m_weights.push_back( 1.0f - right );
            subMesh.m_weights.push_back( right );
        }
    for ( UInt32 v=0; v<cells; ++v )
        for ( UInt32 u=0; u<cells; ++u )
        {
            const UInt32 a = v * ( cells + 1 ) + u;
            const UInt32 corners[ 6 ] = { a, a + 1, a + cells + 2, a, a + cells + 2, a + cells + 1 };
            subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
        }
    return subMesh;
}

/** A node "Article" with a mesh of 'count' sheets next to each other, each with a material "paint<number>", below a node "Group"; and joints "Spine", "Neck_Head" and "Jaw" */
void
MakeScene( CAssetScene& scene, UInt32 count, UInt32 cells, Float32 wave )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = "Sheets";
    for ( UInt32 s=0; s<count; ++s )
    {
        mesh.subMeshes.push_back( MakeSheet( cells, 2.0f * (Float32) s, wave ) );
        mesh.subMeshes[ s ].m_materialIndex = (Int32) s;
        CAssetMaterial material;
        material.m_name = "paint" + CORE::UInt32ToString( s );
        scene.m_materials.push_back( material );
    }
    scene.m_meshes.push_back( mesh );
    const UInt32 group = (UInt32) scene.AddNode( "Group" );
    const UInt32 article = (UInt32) scene.AddNode( "Article" );
    scene.m_nodes[ article ].parent = (Int32) group;
    scene.m_nodes[ group ].children.push_back( article );
    scene.m_nodes[ article ].mesh = 0;
}

/** Gives the mesh a skin with the joints 0 and 1 */
void
AddSkin( CAssetScene& scene, const char* first, const char* second )
{GUCEF_TRACE;

    CAssetSkin skin;
    skin.name = "Skin";
    skin.joints.push_back( (UInt32) scene.AddNode( first ) );
    skin.joints.push_back( (UInt32) scene.AddNode( second ) );
    skin.inverseBindMatrices.resize( 2 );
    skin.skeletonRoot = (Int32) skin.joints[ 0 ];
    scene.m_nodes[ skin.joints[ 1 ] ].parent = (Int32) skin.joints[ 0 ];
    scene.m_nodes[ skin.joints[ 0 ] ].children.push_back( skin.joints[ 1 ] );
    scene.m_skins.push_back( skin );
    scene.m_nodes[ 1 ].skin = 0;
}

/** The value of the first and of the last vertex of the first row */
bool
HasValues( const CAssetScene& scene, const CSurfacePart::TPartVector& parts, bool usesNames, UInt32 subMesh, Float32 first, Float32 last )
{GUCEF_TRACE;

    TFloatVector values;
    const CSurfaceImportance importance( scene, 0, parts, usesNames );
    importance.GetVertexValues( subMesh, scene.m_meshes[ 0 ].subMeshes[ subMesh ], values );
    return values.size() == scene.m_meshes[ 0 ].subMeshes[ subMesh ].GetVertexCount() && Near( first, values.front() ) && Near( last, values.back() );
}

UInt32
CountRight( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t p=0; p<subMesh.m_positions.size(); p+=3 )
        if ( subMesh.m_positions[ p ] > 0.6f )
            ++count;
    return count;
}

/** The surface in the texture of the sheet that begins at 'left' */
Float32
GetUvSurface( const CAssetMesh& mesh, Float32 left )
{GUCEF_TRACE;

    Float32 surface = 0.0f;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
        {
            const Float32 x = subMesh.m_positions[ (size_t) subMesh.m_indices[ i ] * 3 ];
            if ( x < left - 0.5f || x > left + 1.5f )
                continue;
            const Float32* const a = &subMesh.m_uvSets[ 0 ][ (size_t) subMesh.m_indices[ i ] * 2 ];
            const Float32* const b = &subMesh.m_uvSets[ 0 ][ (size_t) subMesh.m_indices[ i+1 ] * 2 ];
            const Float32* const c = &subMesh.m_uvSets[ 0 ][ (size_t) subMesh.m_indices[ i+2 ] * 2 ];
            surface += 0.5f * fabsf( ( b[ 0 ] - a[ 0 ] ) * ( c[ 1 ] - a[ 1 ] ) - ( c[ 0 ] - a[ 0 ] ) * ( b[ 1 ] - a[ 1 ] ) );
        }
    }
    return surface;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformSurfaceImportanceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SurfaceImportance" );

    GUCEF_TESTFW_TESTCASE( "SurfaceImportance: the names of joints that are important, by their words" )
    try
    {
        const char* const important[] = { "Head", "head_01", "LeftHand", "hand.R", "rig:RightHandIndex1", "bip01 l hand", "BIP_HEAD" };
        const char* const others[] = { "", "Spine", "Handle", "header", "Neck", "forearm", "01" };
        for ( UInt32 i=0; i<sizeof( important ) / sizeof( important[ 0 ] ); ++i )
            ASSERT_TRUE( CSurfaceImportance::IsImportantByName( important[ i ] ) );
        for ( UInt32 i=0; i<sizeof( others ) / sizeof( others[ 0 ] ); ++i )
            ASSERT_FALSE( CSurfaceImportance::IsImportantByName( others[ i ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceImportance: parts name nodes, submeshes, materials and joints, and the last one that fits a place counts" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, 2, 4, 0.0f );
        CSurfacePart::TPartVector parts;
        ASSERT_TRUE( CSurfaceImportance( scene, 0, parts, true ).IsEven() && HasValues( scene, parts, true, 0, 1.0f, 1.0f ) );
        parts.push_back( CSurfacePart( CSurfacePart::KIND_NODE, "group", 2.0f ) );
        ASSERT_TRUE( HasValues( scene, parts, true, 0, 2.0f, 2.0f ) && HasValues( scene, parts, true, 1, 2.0f, 2.0f ) );
        parts.push_back( CSurfacePart( CSurfacePart::KIND_MATERIAL, "*1", 0.0f ) );
        ASSERT_TRUE( HasValues( scene, parts, true, 0, 2.0f, 2.0f ) && HasValues( scene, parts, true, 1, 0.0f, 0.0f ) );
        parts.push_back( CSurfacePart( CSurfacePart::KIND_SUBMESH, "Sheets/1", 3.0f ) );
        ASSERT_TRUE( HasValues( scene, parts, true, 0, 2.0f, 2.0f ) && HasValues( scene, parts, true, 1, 3.0f, 3.0f ) );
        parts.clear();
        parts.push_back( CSurfacePart( CSurfacePart::KIND_NODE, "Other", 2.0f ) );
        ASSERT_TRUE( CSurfaceImportance( scene, 0, parts, true ).IsEven() );

        // joints: by name, with what is below them, and by a part
        AddSkin( scene, "Neck_Head", "Jaw" );
        ASSERT_TRUE( HasValues( scene, parts, true, 0, CSurfaceImportance::DefaultImportance, CSurfaceImportance::DefaultImportance ) );
        ASSERT_TRUE( HasValues( scene, parts, false, 0, 1.0f, 1.0f ) );
        scene.m_nodes[ scene.m_skins[ 0 ].joints[ 0 ] ].name = "Spine";
        parts.push_back( CSurfacePart( CSurfacePart::KIND_JOINT, "jaw", 3.0f ) );
        ASSERT_TRUE( HasValues( scene, parts, false, 0, 1.0f, 3.0f ) );
        const CSurfaceImportance importance( scene, 0, parts, false );
        CSurfaceImportance::TFlagVector flags( 1, 1 );
        importance.MarkVertices( 0, scene.m_meshes[ 0 ].subMeshes[ 0 ], flags );
        ASSERT_TRUE( 25 == flags.size() && 1 == flags[ 0 ] && 0 == flags[ 1 ] && 1 == flags[ 2 ] && 1 == flags[ 4 ] );
        TFloatVector densities;
        importance.GetTriangleDensities( 0, scene.m_meshes[ 0 ].subMeshes[ 0 ], densities );
        ASSERT_TRUE( 32 == densities.size() && Near( 1.0f, densities[ 0 ] ) && Near( 3.0f, densities[ 7 ] ) );
        parts[ 1 ].m_importance = 0.0f;
        CSurfaceImportance( scene, 0, parts, false ).GetTriangleDensities( 0, scene.m_meshes[ 0 ].subMeshes[ 0 ], densities );
        ASSERT_TRUE( Near( CSurfaceImportance::LeastDensity, densities[ 7 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceImportance: the settings are read and written, a wrong value is an error and a name that nothing has a warning" )
    try
    {
        CORE::CDataNode node;
        CORE::CString problem;
        CSurfacePart::TPartVector parts;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"parts\":[{\"kind\":\"joint\",\"name\":\"head\",\"importance\":2.5},{\"kind\":\"submesh\",\"name\":\"3\"}]}", node ) );
        ASSERT_TRUE( CSurfacePart::Deserialize( *node.FindChild( "parts" ), parts, problem ) && 2 == parts.size() );
        ASSERT_TRUE( CSurfacePart::KIND_JOINT == parts[ 0 ].m_kind && "head" == parts[ 0 ].m_name && Near( 2.5f, parts[ 0 ].m_importance ) && "3" == parts[ 1 ].m_name && Near( 1.0f, parts[ 1 ].m_importance ) );
        CORE::CDataNode list( "parts", GUCEF_DATATYPE_ARRAY );
        CSurfacePart::Serialize( parts, list );
        CSurfacePart::TPartVector again;
        ASSERT_TRUE( CSurfacePart::Deserialize( list, again, problem ) && 2 == again.size() && CSurfacePart::KIND_SUBMESH == again[ 1 ].m_kind && Near( 2.5f, again[ 0 ].m_importance ) );

        const char* const wrong[] = { "{\"kind\":\"face\",\"name\":\"a\"}", "{\"kind\":\"node\"}", "{\"kind\":\"node\",\"name\":\"a\",\"importance\":5}", "{\"kind\":\"node\",\"name\":\"a\",\"importance\":-1}" };
        for ( UInt32 i=0; i<4; ++i )
        {
            CAssetScene scene;
            MakeScene( scene, 1, 4, 0.0f );
            ASSERT_TRUE( CCanonicalJson::Parse( CORE::CString( "{\"SurfaceImportance\":{\"parts\":[" ) + wrong[ i ] + "]}}", scene.m_settings ) );
            CConversionReport report;
            ASSERT_TRUE( !CSurfaceImportance::CheckParts( scene, "Test", report ) && 1 == report.GetItemCount( REPORTITEM_ERROR ) );
        }
        CAssetScene scene;
        MakeScene( scene, 1, 4, 0.0f );
        AddSkin( scene, "Spine", "Head" );
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"SurfaceImportance\":{\"parts\":[{\"kind\":\"joint\",\"name\":\"tail\"},{\"kind\":\"joint\",\"name\":\"head\"},{\"kind\":\"node\",\"name\":\"art*\"},"
                                            "{\"kind\":\"material\",\"name\":\"paint0\"},{\"kind\":\"submesh\",\"name\":\"1\"}]}}", scene.m_settings ) );
        CConversionReport report;
        ASSERT_TRUE( CSurfaceImportance::CheckParts( scene, "Test", report ) && 2 == report.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SimplifyMeshes: an important part keeps more vertices, a head by its name when the surface is transferred, and an empty list turns that off" )
    try
    {
        const char* const settings[] = {
            "{\"SimplifyMeshes\":{\"ratio\":0.2}}",
            "{\"SimplifyMeshes\":{\"ratio\":0.2},\"SurfaceImportance\":{\"parts\":[{\"kind\":\"joint\",\"name\":\"head\",\"importance\":2}]}}",
            "{\"SimplifyMeshes\":{\"ratio\":0.2},\"TransferSurface\":{\"method\":\"keep\",\"seenFrom\":{\"keepOutlines\":false}},\"SurfaceImportance\":{\"parts\":[]}}",
            "{\"SimplifyMeshes\":{\"ratio\":0.2},\"TransferSurface\":{\"method\":\"keep\",\"seenFrom\":{\"keepOutlines\":false}}}" };
        UInt32 counts[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 i=0; i<4; ++i )
        {
            CAssetScene scene;
            MakeScene( scene, 1, 32, 0.03f );
            AddSkin( scene, "Spine", "Head" );
            ASSERT_TRUE( CCanonicalJson::Parse( settings[ i ], scene.m_settings ) );
            CMeshSimplifySettings simplify;
            simplify.m_ratio = 0.2f;
            CConversionReport report;
            ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( scene, simplify, report ) );
            counts[ i ] = CountRight( scene.m_meshes[ 0 ].subMeshes[ 0 ] );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceImportanceTests: vertices of the head " << counts[ 0 ] << ", " << counts[ 1 ] << " with a part; with a transfer " << counts[ 2 ] << ", " << counts[ 3 ] << " by its name" );
        ASSERT_TRUE( 4 * counts[ 1 ] > 5 * counts[ 0 ] && 4 * counts[ 3 ] > 5 * counts[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: a part gets its importance times the texels per length in a new layout, and the texture grows with it" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "importance" );
        UInt32 sides[ 2 ] = { 0, 0 };
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene;
            MakeScene( scene, 2, 4, 0.0f );
            ASSERT_TRUE( CCanonicalJson::Parse( 0 == r ? "{\"TransferSurface\":{}}" : "{\"TransferSurface\":{},\"SurfaceImportance\":{\"parts\":[{\"kind\":\"material\",\"name\":\"paint1\",\"importance\":3}]}}", scene.m_settings ) );
            CSurfaceTransferSettings settings;
            settings.m_method = CSurfaceTransferSettings::METHOD_NEWLAYOUT;
            settings.m_pixelSizeAtNearest = 0.02f;
            settings.m_compares = false;
            CConversionReport report;
            ASSERT_TRUE( 1 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/importance/out", "sheets", report ) );
            const Float32 plain = GetUvSurface( scene.m_meshes[ 0 ], 0.0f ), important = GetUvSurface( scene.m_meshes[ 0 ], 2.0f );
            const CORE::CDataNode* const list = scene.m_extras.FindChild( "transferredSurfaces" );
            ASSERT_TRUE( GUCEF_NULL != list && GUCEF_NULL != list->GetFirstChild() );
            sides[ r ] = list->GetFirstChild()->GetAttributeValueOrChildValueByName( "textureSize" ).AsUInt32();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceImportanceTests: surfaces in the texture " << plain << " and " << important << ", side " << sides[ r ] );
            ASSERT_TRUE( plain > 0.0f && Near( 0 == r ? 1.0f : 3.0f, sqrtf( important / plain ), 0 == r ? 0.03f : 0.2f ) );
        }
        ASSERT_TRUE( sides[ 1 ] > sides[ 0 ] && sides[ 0 ] > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
