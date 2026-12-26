/*
 *  assetpluginGLTF_TestApp: Test application for the glTF plugin of the asset converter (assetpluginGLTF)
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

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfRoundTrip.h"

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

bool
GetPlugins( TAssetImporterPtr& importer, TAssetExporterPtr& exporter )
{
    CAssetPluginRegistry& registry = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    return registry.TryGetImporter( "gltf", importer ) && registry.TryGetExporter( "gltf", exporter );
}

/** Exports the scene into the folder and reads it back; false when a step fails or the report holds errors */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    if ( !GetPlugins( importer, exporter ) )
        return false;
    if ( !exporter->Export( source, folder, report ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, folder, folder + "/inter" ) )
        return false;
    result.name = source.name;
    return importer->Import( folder + "/" + source.name + ".gltf", context, result, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfRoundTripTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginGLTF.RoundTrip" );

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer and the exporter \"gltf\" are registered with their versions, and the importer takes .gltf and .glb files only" )
    try
    {
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) );
        ASSERT_TRUE( 8 == importer->GetVersion() && 7 == exporter->GetVersion() );
        CAssetPackContext context;
        ASSERT_TRUE( importer->CanImport( "pack/model.gltf", context ) && importer->CanImport( "pack/model.GLB", context ) );
        ASSERT_FALSE( importer->CanImport( "pack/model.fbx", context ) || importer->CanImport( "pack/model", context ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: a scene with every part of the model gives the same scene, and cgltf validates the file" )
    try
    {
        MakeWorkFolder( "rt" );
        CAssetScene source;
        BuildFullScene( source, "full" );
        CAssetTextureReference& otherFrame = source.materials[ 0 ].normalisedNormalTexture;
        otherFrame = CAssetTextureReference( 0, 1 );
        otherFrame.scale = 0.7f;
        otherFrame.hasTransform = true;
        otherFrame.offset[ 1 ] = 0.125f;
        otherFrame.tiling[ 0 ] = 4.0f;
        otherFrame.rotation = 0.25f;
        source.materials[ 0 ].masks.push_back( CAssetMaterialMask( "team", CAssetTextureReference( 0, 1 ) ) );
        source.materials[ 0 ].masks.push_back( CAssetMaterialMask( "dirt", otherFrame ) );
        source.materials[ 0 ].masks.back().texture.scale = 1.0f;
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/rt/out", result, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        ASSERT_TRUE( CORE::FileExists( WorkDiskPath( "rt/out/full.gltf" ) ) && CORE::FileExists( WorkDiskPath( "rt/out/full.bin" ) ) );

        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "rt/out/full.gltf" ), problem ) );

        CORE::CString difference;
        const bool same = CompareScenes( source, result, difference );
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Round trip of the full scene differs: " << difference );
        ASSERT_TRUE( same );
        ASSERT_TRUE( "scene extras" == result.extras.GetAttributeValueOrChildValueByName( "note" ).AsString() && GUCEF_NULL != result.extras.FindChild( "gltf" ) );

        // what the file says about itself
        const CORE::CString text = ReadVfsText( "work/rt/out/full.gltf" );
        const char* const names[] = { "KHR_lights_punctual", "KHR_texture_transform", "KHR_materials_emissive_strength", "KHR_materials_unlit", "KHR_materials_clearcoat", "MSFT_lod",
                                      "OMI_physics_shape", "OMI_physics_body", "JOINTS_1", "WEIGHTS_1", "\"targets\"", "\"CUBICSPLINE\"", "\"STEP\"", "MSFT_screencoverage" };
        for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
            ASSERT_TRUE( text.HasSubstr( names[ i ] ) >= 0 );
        ASSERT_TRUE( "gltf" == result.provenance.sourceFormat );
        ASSERT_TRUE( "2.0" == result.provenance.sourceFormatVersion );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: a scene edited by a rig edit document keeps its bones, bind matrices and weights through glTF" )
    try
    {
        MakeWorkFolder( "rtrig" );
        CAssetScene source;
        BuildFullScene( source, "rigged" );

        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "Head" );
        op->SetAttribute( "role", "serpent.chain" );
        CORE::CDataNode* joints = op->AddChild( "joints", GUCEF_DATATYPE_ARRAY );
        const Float32 positions[ 2 ][ 3 ] = { { 0.1f, 2.4f, 0.2f }, { 0.2f, 2.9f, 0.5f } };
        const char* const names[ 2 ] = { "Tail_01", "Tail_02" };
        for ( UInt32 j=0; j<2; ++j )
        {
            CORE::CDataNode* joint = joints->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            joint->SetAttribute( "name", names[ j ] );
            MATH::TFloat32Transform3D bind;
            bind.position = MATH::TFloat32Transform3D::TPositionVector( positions[ j ][ 0 ], positions[ j ][ 1 ], positions[ j ][ 2 ] );
            bind.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.70710678f, 0.0f, 0.70710678f );
            CRigEditDocument::WriteTransform( bind, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
        }
        op = document.AddOperation( CRigEditDocument::OpInsertBone );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "at", 0.5f );
        op->SetAttribute( "name", "SpineMid" );
        op = document.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "Head" );
        op->SetAttribute( "weightsTo", "parent" );
        CRigEditWeightSet set;
        set.mesh = 0;
        set.subMesh = 0;
        set.influences = 2;
        set.boneTable.push_back( "Tail_01" );
        set.boneTable.push_back( "Hip" );
        set.vertices.push_back( 1 );
        set.joints.push_back( 0 );
        set.joints.push_back( 1 );
        set.weights.push_back( 0.6f );
        set.weights.push_back( 0.4f );
        document.SetWeightSet( "w4", set );
        document.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w4" );

        CConversionReport applyReport;
        CRigEditApplier applier;
        ASSERT_TRUE( applier.Apply( document, source, applyReport ) );
        ASSERT_TRUE( 4 == applier.GetAppliedCount() && 0 == applier.GetSkippedCount() );
        ASSERT_TRUE( source.FindNode( "Head" ) < 0 && source.FindNode( "SpineMid" ) >= 0 && 5 == source.skins[ 0 ].joints.size() );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/rtrig/out", result, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "rtrig/out/rigged.gltf" ), problem ) );

        CORE::CString difference;
        const bool same = CompareScenes( source, result, difference );
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Round trip of the rig edited scene differs: " << difference );
        ASSERT_TRUE( same );

        // bones by name, bind matrices and weights within 1e-6
        ASSERT_TRUE( 1 == result.skins.size() && result.skins[ 0 ].joints.size() == source.skins[ 0 ].joints.size() );
        for ( size_t j=0; j<source.skins[ 0 ].joints.size(); ++j )
        {
            ASSERT_TRUE( source.nodes[ source.skins[ 0 ].joints[ j ] ].name == result.nodes[ result.skins[ 0 ].joints[ j ] ].name );
            for ( UInt32 e=0; e<16; ++e )
                ASSERT_TRUE( Near( source.skins[ 0 ].inverseBindMatrices[ j ].GetData()[ e ], result.skins[ 0 ].inverseBindMatrices[ j ].GetData()[ e ], 1e-6f ) );
        }
        const CAssetSubMesh& a = source.meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh& b = result.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( a.influencesPerVertex == b.influencesPerVertex && a.joints == b.joints && a.weights.size() == b.weights.size() );
        for ( size_t i=0; i<a.weights.size(); ++i )
            ASSERT_TRUE( Near( a.weights[ i ], b.weights[ i ], 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: bones mirrored by a rig edit document keep their bind matrices and weights through glTF" )
    try
    {
        MakeWorkFolder( "rtmirror" );
        CAssetScene source;
        BuildFullScene( source, "mirrored" );

        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "Spine" );
        CORE::CDataNode* joints = op->AddChild( "joints", GUCEF_DATATYPE_ARRAY );
        const Float32 positions[ 2 ][ 3 ] = { { 0.4f, 1.2f, 0.1f }, { 0.9f, 1.3f, 0.2f } };
        const char* const names[ 2 ] = { "Arm_L", "Hand_L" };
        for ( UInt32 j=0; j<2; ++j )
        {
            CORE::CDataNode* joint = joints->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            joint->SetAttribute( "name", names[ j ] );
            MATH::TFloat32Transform3D bind;
            bind.position = MATH::TFloat32Transform3D::TPositionVector( positions[ j ][ 0 ], positions[ j ][ 1 ], positions[ j ][ 2 ] );
            bind.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.18301270f, 0.18301270f, -0.68301270f, 0.68301270f );
            CRigEditDocument::WriteTransform( bind, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
        }
        op = document.AddOperation( CRigEditDocument::OpMirrorBones );
        CORE::CDataNode* bones = op->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        bones->AddValueAsChild( CORE::CVariant( CORE::CString( "Arm_L" ) ) );
        bones->AddValueAsChild( CORE::CVariant( CORE::CString( "Hand_L" ) ) );
        op->SetAttribute( "weights", false );

        CConversionReport applyReport;
        CRigEditApplier applier;
        ASSERT_TRUE( applier.Apply( document, source, applyReport ) );
        ASSERT_TRUE( 2 == applier.GetAppliedCount() && 0 == applier.GetSkippedCount() );
        ASSERT_TRUE( source.FindNode( "Arm_R" ) >= 0 && source.FindNode( "Hand_R" ) >= 0 );

        // weights on the mirrored bones, written by name, and mirrored back and forth through the file
        CRigEditDocument weights;
        CRigEditWeightSet set;
        set.mesh = 0;
        set.subMesh = 0;
        set.influences = 2;
        set.boneTable.push_back( "Hand_R" );
        set.boneTable.push_back( "Arm_R" );
        set.vertices.push_back( 1 );
        set.joints.push_back( 0 );
        set.joints.push_back( 1 );
        set.weights.push_back( 0.7f );
        set.weights.push_back( 0.3f );
        weights.SetWeightSet( "w1", set );
        weights.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w1" );
        CRigEditApplier second;
        ASSERT_TRUE( second.Apply( weights, source, applyReport ) && 1 == second.GetAppliedCount() );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/rtmirror/out", result, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "rtmirror/out/mirrored.gltf" ), problem ) );
        CORE::CString difference;
        const bool same = CompareScenes( source, result, difference );
        if ( !same )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Round trip of the mirrored scene differs: " << difference );
        ASSERT_TRUE( same );
        ASSERT_TRUE( 1 == result.skins.size() && result.skins[ 0 ].joints.size() == source.skins[ 0 ].joints.size() );
        for ( size_t j=0; j<source.skins[ 0 ].joints.size(); ++j )
        {
            ASSERT_TRUE( source.nodes[ source.skins[ 0 ].joints[ j ] ].name == result.nodes[ result.skins[ 0 ].joints[ j ] ].name );
            ASSERT_TRUE( result.nodes[ result.skins[ 0 ].joints[ j ] ].transform.scale.x > 0.0f );
            for ( UInt32 e=0; e<16; ++e )
                ASSERT_TRUE( Near( source.skins[ 0 ].inverseBindMatrices[ j ].GetData()[ e ], result.skins[ 0 ].inverseBindMatrices[ j ].GetData()[ e ], 1e-6f ) );
        }
        const CAssetSubMesh& a = source.meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh& b = result.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( a.influencesPerVertex == b.influencesPerVertex && a.joints == b.joints && a.weights.size() == b.weights.size() );
        for ( size_t i=0; i<a.weights.size(); ++i )
            ASSERT_TRUE( Near( a.weights[ i ], b.weights[ i ], 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: vertex colours of the base colour travel as COLOR_0, colours that are data as the attribute _COLOR_0" )
    try
    {
        MakeWorkFolder( "colours" );
        CAssetScene source;
        source.name = "coloured";
        CAssetMesh mesh;
        mesh.name = "Coloured";
        for ( UInt32 s=0; s<2; ++s )
        {
            CAssetSubMesh sub;
            const Float32 corners[ 3 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };
            for ( UInt32 v=0; v<3; ++v )
            {
                for ( UInt32 c=0; c<3; ++c ) sub.positions.push_back( corners[ v ][ c ] );
                sub.normals.push_back( 0.0f ); sub.normals.push_back( 0.0f ); sub.normals.push_back( 1.0f );
                sub.colours.push_back( v / 2.0f ); sub.colours.push_back( 0.25f ); sub.colours.push_back( 0.5f ); sub.colours.push_back( 1.0f );
                sub.indices.push_back( v );
            }
            sub.coloursAreBaseColour = 0 == s;
            mesh.subMeshes.push_back( sub );
        }
        source.meshes.push_back( mesh );
        const UInt32 node = source.AddNode( "Coloured" );
        source.nodes[ node ].mesh = 0;

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/colours/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "colours/out/coloured.gltf" ), problem ) );
        const CORE::CString text = ReadVfsText( "work/colours/out/coloured.gltf" );
        ASSERT_TRUE( text.HasSubstr( "\"COLOR_0\"" ) >= 0 && text.HasSubstr( "\"_COLOR_0\"" ) >= 0 );
        ASSERT_TRUE( 1 == result.meshes.size() && 2 == result.meshes[ 0 ].subMeshes.size() );
        for ( UInt32 s=0; s<2; ++s )
        {
            const CAssetSubMesh& back = result.meshes[ 0 ].subMeshes[ s ];
            ASSERT_TRUE( 12 == back.colours.size() && ( 0 == s ) == back.coloursAreBaseColour && ( 0 == s ) == back.HasBaseColourTint() );
            for ( UInt32 i=0; i<12; ++i )
                ASSERT_TRUE( back.colours[ i ] == mesh.subMeshes[ s ].colours[ i ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: the masks of the vertices travel as the attribute _MASK_0, apart from the colours, and cgltf validates the file" )
    try
    {
        MakeWorkFolder( "masks" );
        CAssetScene source;
        source.name = "masked";
        CAssetMesh mesh;
        mesh.name = "Masked";
        CAssetSubMesh sub;
        const Float32 corners[ 3 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };
        for ( UInt32 v=0; v<3; ++v )
        {
            for ( UInt32 c=0; c<3; ++c ) sub.positions.push_back( corners[ v ][ c ] );
            sub.normals.push_back( 0.0f ); sub.normals.push_back( 0.0f ); sub.normals.push_back( 1.0f );
            sub.masks.push_back( v / 2.0f ); sub.masks.push_back( 0.25f ); sub.masks.push_back( 0.0f ); sub.masks.push_back( 1.0f );
            sub.indices.push_back( v );
        }
        mesh.subMeshes.push_back( sub );
        CAssetSubMesh plain( sub );
        plain.masks.clear();
        mesh.subMeshes.push_back( plain );
        source.meshes.push_back( mesh );
        const UInt32 node = source.AddNode( "Masked" );
        source.nodes[ node ].mesh = 0;

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/masks/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "masks/out/masked.gltf" ), problem ) );
        ASSERT_TRUE( ReadVfsText( "work/masks/out/masked.gltf" ).HasSubstr( "\"_MASK_0\"" ) >= 0 && ReadVfsText( "work/masks/out/masked.gltf" ).HasSubstr( "COLOR_0" ) < 0 );
        ASSERT_TRUE( 1 == result.meshes.size() && 2 == result.meshes[ 0 ].subMeshes.size() );
        const CAssetSubMesh& back = result.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 12 == back.masks.size() && back.colours.empty() && result.meshes[ 0 ].subMeshes[ 1 ].masks.empty() );
        for ( UInt32 i=0; i<12; ++i )
            ASSERT_TRUE( back.masks[ i ] == sub.masks[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: the hidden face sets of the scene and the sets of each submesh travel in the extras, the extras of the scene keep nothing of them" )
    try
    {
        MakeWorkFolder( "hidden" );
        CAssetScene source;
        source.name = "dressed";
        source.extras.SetAttribute( "note", "kept" );
        CAssetHiddenFaceSet coat;
        coat.name = "Coat";
        coat.source = "map";
        coat.garments.push_back( "CoatNode" );
        coat.active = true;
        coat.hiddenTriangles = 1;
        source.hiddenFaceSets.push_back( coat );
        CAssetHiddenFaceSet boots;
        boots.name = "Boots";
        boots.hiddenTriangles = 1;
        source.hiddenFaceSets.push_back( boots );
        CAssetMesh mesh;
        mesh.name = "Body";
        const Float32 corners[ 3 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };
        for ( UInt32 s=0; s<3; ++s )
        {
            CAssetSubMesh sub;
            for ( UInt32 v=0; v<3; ++v )
            {
                for ( UInt32 c=0; c<3; ++c ) sub.positions.push_back( corners[ v ][ c ] + (Float32) s );
                sub.normals.push_back( 0.0f ); sub.normals.push_back( 0.0f ); sub.normals.push_back( 1.0f );
                sub.indices.push_back( v );
            }
            sub.hiddenBy = s;       // none, Coat, Boots
            mesh.subMeshes.push_back( sub );
        }
        mesh.subMeshes[ 2 ].hiddenBy = 3;   // both
        source.meshes.push_back( mesh );
        const UInt32 node = source.AddNode( "Body" );
        source.nodes[ node ].mesh = 0;

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/hidden/out", result, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "hidden/out/dressed.gltf" ), problem ) );
        ASSERT_TRUE( 2 == result.hiddenFaceSets.size() );
        ASSERT_TRUE( "Coat" == result.hiddenFaceSets[ 0 ].name && "map" == result.hiddenFaceSets[ 0 ].source && result.hiddenFaceSets[ 0 ].active && 1 == result.hiddenFaceSets[ 0 ].garments.size() && "CoatNode" == result.hiddenFaceSets[ 0 ].garments[ 0 ] );
        ASSERT_TRUE( "Boots" == result.hiddenFaceSets[ 1 ].name && !result.hiddenFaceSets[ 1 ].active && result.hiddenFaceSets[ 1 ].garments.empty() );
        ASSERT_TRUE( 1 == result.GetActiveHiddenFaceMask() );
        ASSERT_TRUE( 1 == result.meshes.size() && 3 == result.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 0 == result.meshes[ 0 ].subMeshes[ 0 ].hiddenBy && 1 == result.meshes[ 0 ].subMeshes[ 1 ].hiddenBy && 3 == result.meshes[ 0 ].subMeshes[ 2 ].hiddenBy );
        ASSERT_TRUE( !result.IsHiddenByActiveSet( result.meshes[ 0 ].subMeshes[ 0 ] ) && result.IsHiddenByActiveSet( result.meshes[ 0 ].subMeshes[ 2 ] ) );
        ASSERT_TRUE( GUCEF_NULL == result.extras.FindChild( CAssetHiddenFaceSet::SceneExtrasKey ) && "kept" == result.extras.GetAttributeValueOrChildValueByName( "note" ).AsString() );

        // choosing the outfits: exactly the named sets are active, unknown names are reported back
        CORE::CString::StringVector names;
        names.push_back( "Boots" );
        names.push_back( "Hat" );
        CORE::CString::StringVector unknown;
        ASSERT_TRUE( 1 == CAssetHiddenFaceSet::Activate( result.hiddenFaceSets, names, unknown ) );
        ASSERT_TRUE( 2 == result.GetActiveHiddenFaceMask() && 1 == unknown.size() && "Hat" == unknown[ 0 ] );
        ASSERT_TRUE( "Coat+Boots" == CAssetHiddenFaceSet::NamesOf( result.hiddenFaceSets, 3, "+" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: node weights and weights by name are written only when the scene has them" )
    try
    {
        MakeWorkFolder( "mw" );
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( plain, "work/mw/plain", result, report ) );
        const CORE::CString plainText = ReadVfsText( "work/mw/plain/plain.gltf" );
        ASSERT_TRUE( plainText.HasSubstr( "\"weights\"" ) < 0 && plainText.HasSubstr( "namedWeights" ) < 0 );

        CAssetScene source;
        BuildFullScene( source, "full" );
        ASSERT_TRUE( RoundTrip( source, "work/mw/full", result, report ) );
        const CORE::CString fullText = ReadVfsText( "work/mw/full/full.gltf" );
        ASSERT_TRUE( fullText.HasSubstr( "namedWeights" ) >= 0 && fullText.HasSubstr( "\"Smile\"" ) >= 0 );
        bool found = false;
        for ( size_t n=0; n<result.nodes.size(); ++n )
            if ( 2 == result.nodes[ n ].morphWeights.size() )
            {
                found = true;
                ASSERT_TRUE( 0.3f == result.nodes[ n ].morphWeights[ 0 ] && 0.7f == result.nodes[ n ].morphWeights[ 1 ] );
            }
        ASSERT_TRUE( found );
        bool named = false;
        for ( size_t a=0; a<result.animations.size(); ++a )
            for ( size_t c=0; c<result.animations[ a ].channels.size(); ++c )
                if ( 1 == result.animations[ a ].channels[ c ].targetNames.size() )
                    named = "Smile" == result.animations[ a ].channels[ c ].targetNames[ 0 ];
        ASSERT_TRUE( named );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: the events, sync markers and extras of an animation travel in its extras, the members of a foreign file are kept as extras" )
    try
    {
        MakeWorkFolder( "animmeta" );
        CAssetScene source;
        BuildFullScene( source, "full" );
        ASSERT_TRUE( !source.animations.empty() );
        CAssetAnimation& animation = source.animations[ 0 ];
        CAssetAnimationEvent step( 0.25f, "footstep" );
        step.intValue = 3;
        step.floatValue = 0.5f;
        step.stringValue = "left";
        animation.events.push_back( step );
        CAssetAnimationEvent state( 0.5f, "Window" );
        state.duration = 0.25f;
        animation.events.push_back( state );
        animation.syncMarkers.push_back( CAssetSyncMarker( "LeftDown", 0.1f ) );
        animation.extras.SetAttribute( "rateScale", 0.5f );
        animation.extras.AddChild( "origin", GUCEF_DATATYPE_OBJECT )->SetAttribute( "engine", CORE::CString( "test" ) );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/animmeta/full", result, report ) );
        ASSERT_TRUE( !result.animations.empty() );
        const CAssetAnimation& read = result.animations[ 0 ];
        ASSERT_TRUE( 2 == read.events.size() && 1 == read.syncMarkers.size() );
        if ( 2 == read.events.size() && 1 == read.syncMarkers.size() )
        {
            ASSERT_TRUE( "footstep" == read.events[ 0 ].name && 0.25f == read.events[ 0 ].time && 3 == read.events[ 0 ].intValue );
            ASSERT_TRUE( 0.5f == read.events[ 0 ].floatValue && "left" == read.events[ 0 ].stringValue && !read.events[ 0 ].IsState() );
            ASSERT_TRUE( "Window" == read.events[ 1 ].name && 0.25f == read.events[ 1 ].duration && read.events[ 1 ].IsState() );
            ASSERT_TRUE( "LeftDown" == read.syncMarkers[ 0 ].name && 0.1f == read.syncMarkers[ 0 ].time );
        }
        ASSERT_TRUE( 0.5f == read.extras.GetAttributeValueOrChildValueByName( "rateScale" ).AsFloat32() );
        ASSERT_TRUE( GUCEF_NULL != read.extras.FindChild( "origin" ) && "test" == read.extras.FindChild( "origin" )->GetAttributeValueOrChildValueByName( "engine" ).AsString() );
        // the facts of the clip itself stay members of the animation of the file, not extras
        ASSERT_TRUE( GUCEF_NULL == read.extras.FindChild( "events" ) && read.extras.GetAttributeValueOrChildValueByName( "frameRate" ).IsNULLOrEmpty() );

        // a clip without them writes none of the members
        CAssetScene plain;
        BuildFullScene( plain, "plain" );
        ASSERT_TRUE( RoundTrip( plain, "work/animmeta/plain", result, report ) );
        const CORE::CString plainText = ReadVfsText( "work/animmeta/plain/plain.gltf" );
        ASSERT_TRUE( plainText.HasSubstr( "\"events\"" ) < 0 && plainText.HasSubstr( "syncMarkers" ) < 0 && plainText.HasSubstr( "clipExtras" ) < 0 );

        // a member of the extras of an animation that this converter does not write is an extra of the animation
        CORE::CString text = ReadVfsText( "work/animmeta/plain/plain.gltf" );
        const CORE::CString foreign = text.ReplaceSubstr( "\"frameRate\"", "\"authorTool\": \"exporter\", \"frameRate\"" );
        ASSERT_TRUE( foreign != text );
        ASSERT_TRUE( WriteWorkText( "animmeta/plain/foreign.gltf", foreign ) );
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPackContext( context, "work/animmeta/plain", "work/animmeta/plain/inter" ) );
        CAssetScene imported;
        imported.name = "plain";
        ASSERT_TRUE( importer->Import( "work/animmeta/plain/foreign.gltf", context, imported, report ) );
        ASSERT_TRUE( !imported.animations.empty() );
        ASSERT_TRUE( "exporter" == imported.animations[ 0 ].extras.GetAttributeValueOrChildValueByName( "authorTool" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Round trip: the terrain of a node travels in its extras and the extras of the node keep nothing of it" )
    try
    {
        MakeWorkFolder( "terrain" );
        CAssetScene source;
        source.name = "land";
        source.AddNode( "Root" );
        source.AddNode( "Sky", 0 );
        const UInt32 land = source.AddNode( "Land", 0 );
        source.nodes[ land ].terrain = 0;
        source.nodes[ land ].extras.SetAttribute( "tag", "ground" );
        CAssetTerrain terrain;
        terrain.name = "Hills";
        terrain.columns = 2;
        terrain.rows = 2;
        terrain.heightFile = "hills.r16";
        source.terrains.push_back( terrain );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/terrain/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "terrain/out/land.gltf" ), problem ) );
        ASSERT_TRUE( 3 == result.nodes.size() );
        ASSERT_TRUE( -1 == result.nodes[ 0 ].terrain && -1 == result.nodes[ 1 ].terrain && 0 == result.nodes[ 2 ].terrain );
        ASSERT_TRUE( "ground" == result.nodes[ 2 ].extras.GetAttributeValueOrChildValueByName( "tag" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL == result.nodes[ 2 ].extras.GetAttribute( "gucefTerrain" ) );
        ASSERT_TRUE( ReadVfsText( "work/terrain/out/land.gltf" ).HasSubstr( "gucefTerrain" ) >= 0 );

        // a scene without terrains writes no trace of them
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        ASSERT_TRUE( RoundTrip( plain, "work/terrain/plain", result, report ) );
        ASSERT_TRUE( ReadVfsText( "work/terrain/plain/plain.gltf" ).HasSubstr( "gucefTerrain" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Determinism: the same scene gives byte-identical files, also after a trip through the importer" )
    try
    {
        MakeWorkFolder( "det" );
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) );
        CAssetScene source;
        BuildFullScene( source, "full" );
        CConversionReport report;
        ASSERT_TRUE( exporter->Export( source, "work/det/one", report ) );
        ASSERT_TRUE( exporter->Export( source, "work/det/two", report ) );
        ASSERT_TRUE( SameBytes( "work/det/one/full.gltf", "work/det/two/full.gltf" ) && SameBytes( "work/det/one/full.bin", "work/det/two/full.bin" ) );

        CAssetScene imported;
        ASSERT_TRUE( RoundTrip( source, "work/det/three", imported, report ) );
        ASSERT_TRUE( exporter->Export( imported, "work/det/four", report ) );
        ASSERT_TRUE( SameBytes( "work/det/one/full.gltf", "work/det/four/full.gltf" ) && SameBytes( "work/det/one/full.bin", "work/det/four/full.bin" ) );

        // golden hashes of the files of the full scene
        const CORE::CString gltfHash = CContentHash::HashFile( "work/det/one/full.gltf" );
        const CORE::CString binHash = CContentHash::HashFile( "work/det/one/full.bin" );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Golden: full.gltf " << gltfHash << " full.bin " << binHash );
        ASSERT_TRUE( "3188846903f46d7361fa45030a513025b259d256c6f4089d8caa8da563befd2a" == gltfHash );
        ASSERT_TRUE( "fa0558d083c0a08525e51bf013e61448d24a421d68eeff7b3c5064aab7aef1a3" == binHash );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: broken parts of a scene are left out with a warning and the file still validates" )
    try
    {
        MakeWorkFolder( "broken" );
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) );
        CAssetScene scene;
        BuildTriangleScene( scene, "broken" );
        CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        subMesh.normals.resize( 5 );                                // not three per vertex
        subMesh.indices.push_back( 77 );                            // not a triangle, and outside the vertices
        subMesh.influencesPerVertex = 4;                            // without joints and weights
        CAssetAnimation animation;
        animation.name = "Broken";
        CAssetAnimationChannel channel;
        channel.targetNode = 0;
        channel.times.push_back( 0.0f );
        channel.times.push_back( 1.0f );
        channel.values.push_back( 1.0f );                           // two keys need six values
        animation.channels.push_back( channel );
        scene.animations.push_back( animation );
        scene.nodes[ 0 ].skin = 4;                                  // no such skin
        CAssetCollider collider;
        collider.shape = COLLIDERSHAPE_CONVEX;
        collider.meshIndex = 9;                                     // no such mesh
        scene.nodes[ 0 ].colliders.push_back( collider );

        CConversionReport report;
        ASSERT_TRUE( exporter->Export( scene, "work/broken/out", report ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_WARNING ) >= 4 );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "broken/out/broken.gltf" ), problem ) );

        // a scene without anything is a valid file as well
        CAssetScene empty;
        empty.name = "empty";
        ASSERT_TRUE( exporter->Export( empty, "work/broken/out", report ) );
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "broken/out/empty.gltf" ), problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Textures: image URIs are relative to the file, also from another folder of the intermediate, and come back as the same source" )
    try
    {
        MakeWorkFolder( "uri" );
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) );
        CAssetScene scene;
        BuildTriangleScene( scene, "model" );
        scene.textures[ 0 ].name = "tri tex.png";
        scene.textures[ 0 ].bakedPath = "work/uri/inter/textures/tri tex.png";
        scene.textures[ 0 ].sources[ 0 ] = "work/uri/inter/textures/tri tex.png";
        CConversionReport report;
        ASSERT_TRUE( exporter->Export( scene, "work/uri/inter/props/model", report ) );
        const CORE::CString text = ReadVfsText( "work/uri/inter/props/model/model.gltf" );
        ASSERT_TRUE( text.HasSubstr( "\"uri\": \"../../textures/tri%20tex.png\"" ) >= 0 );

        ASSERT_TRUE( WriteWorkText( "uri/inter/textures/tri tex.png", "a picture" ) );     // a relation to a file that is there is resolved
        CAssetPackContext context;
        ASSERT_TRUE( OpenPackContext( context, "work/uri/inter/props/model", "work/uri/inter2" ) );
        CAssetScene result;
        ASSERT_TRUE( importer->Import( "work/uri/inter/props/model/model.gltf", context, result, report ) );
        ASSERT_TRUE( 1 == result.textures.size() && 1 == result.textures[ 0 ].sources.size() && "work/uri/inter/textures/tri tex.png" == result.textures[ 0 ].sources[ 0 ] );

        // the normalized relations (converter design 5.8): the buffer is a file of the model, the image a texture, each with its uri as written
        bool buffer = false;
        bool image = false;
        for ( size_t r=0; r<result.references.size(); ++r )
        {
            const CAssetReference& reference = result.references[ r ];
            if ( CAssetReference::KindUsesFile == reference.kind && reference.target.HasSubstr( "model.bin" ) > 0 && "model.bin" == reference.via )
                buffer = true;
            if ( CAssetReference::KindUsesTexture == reference.kind && "work/uri/inter/textures/tri tex.png" == CVfsPaths::Normalize( reference.target ) && "../../textures/tri%20tex.png" == reference.via )
                image = true;
        }
        ASSERT_TRUE( buffer && image && 2 == result.references.size() );

        // an image that is not there is kept as an unresolved relation with its uri
        ASSERT_TRUE( WriteWorkText( "uri/inter/props/lost/lost.gltf", "{ \"asset\": { \"version\": \"2.0\" }, \"images\": [ { \"uri\": \"gone.png\" } ], "
                                    "\"textures\": [ { \"source\": 0 } ], \"materials\": [ { \"name\": \"M\", \"pbrMetallicRoughness\": { \"baseColorTexture\": { \"index\": 0 } } } ] }" ) );
        CAssetScene lost;
        CConversionReport lostReport;
        importer->Import( "work/uri/inter/props/lost/lost.gltf", context, lost, lostReport );
        bool unresolved = false;
        for ( size_t r=0; r<lost.references.size(); ++r )
            if ( CAssetReference::KindUsesTexture == lost.references[ r ].kind && !lost.references[ r ].IsResolved() && "gone.png" == lost.references[ r ].via )
                unresolved = true;
        ASSERT_TRUE( unresolved );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
