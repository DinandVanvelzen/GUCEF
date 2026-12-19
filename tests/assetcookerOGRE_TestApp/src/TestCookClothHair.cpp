/*
 *  assetcookerOGRE_TestApp: Tests of the cook of cloth and hair into .gupcloth.<codec> and .guphair.<codec> files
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#include "gucefANIMATION_CHairStrandsDefinition.h"
#define GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H
#endif /* GUCEF_ANIMATION_CHAIRSTRANDSDEFINITION_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigLogic.h"
#include "AssetConverterLib_CAssetCloth.h"
#include "AssetConverterLib_CAssetGroom.h"
#include "AssetConverterLib_CConversionReport.h"

#include "TestCookerSupport.h"
#include "TestCookClothHair.h"

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const CORE::CString LevelFolder = "pack/Fx/Level/";

void
Add3( CAssetSubMesh::TFloatVector& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c );
}

/**
 *  A character: nodes Root, J0, J1 (the joints of skin 0) and Body that shows the mesh 0 (a grid of 4x4 vertices, 18 triangles, one
 *  influence per vertex, joint 0 below and joint 1 above) with the skin 0; a sphere collider on J1. The mesh 1 is shown by no node.
 */
void
BuildCharacter( CAssetScene& scene )
{
    CAssetMaterial material;
    material.name = "Cloth";
    scene.materials.push_back( material );
    CAssetMaterial hairMaterial;
    hairMaterial.name = "HairMat";
    scene.materials.push_back( hairMaterial );
    const UInt32 root = scene.AddNode( "Root" );
    CAssetSkin skin;
    skin.name = "Rig";
    Int32 parent = (Int32) root;
    for ( UInt32 b=0; b<2; ++b )
    {
        const UInt32 joint = scene.AddNode( "J" + CORE::UInt32ToString( b ), parent );
        scene.nodes[ joint ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.1f, 0.0f, 0.0f );
        skin.joints.push_back( joint );
        MATH::TFloat32Matrix4D inverse;
        inverse.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -0.1f * (Float32) ( b + 1 ), 0.0f, 0.0f ) );
        skin.inverseBindMatrices.push_back( inverse );
        parent = (Int32) joint;
    }
    skin.skeletonRoot = (Int32) skin.joints[ 0 ];
    scene.skins.push_back( skin );

    CAssetCollider sphere;
    sphere.name = "ball";
    sphere.shape = COLLIDERSHAPE_SPHERE;
    sphere.radius = 0.25f;
    scene.nodes[ skin.joints[ 1 ] ].colliders.push_back( sphere );

    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetMesh mesh;
        mesh.name = 0 == m ? "SkinMesh" : "Lonely";
        CAssetSubMesh subMesh;
        subMesh.materialIndex = 0;
        subMesh.influencesPerVertex = 1;
        for ( UInt32 y=0; y<4; ++y )
            for ( UInt32 x=0; x<4; ++x )
            {
                Add3( subMesh.positions, 0.5f * (Float32) x - 0.75f, 0.5f * (Float32) y - 0.75f, 0.0f );
                Add3( subMesh.normals, 0.0f, 0.0f, 1.0f );
                subMesh.uvSets[ 0 ].push_back( (Float32) x / 3.0f );
                subMesh.uvSets[ 0 ].push_back( (Float32) y / 3.0f );
                subMesh.joints.push_back( y < 2 ? 0 : 1 );
                subMesh.weights.push_back( 1.0f );
            }
        for ( UInt32 y=0; y<3; ++y )
            for ( UInt32 x=0; x<3; ++x )
            {
                const UInt32 a = y * 4 + x;
                const UInt32 indices[ 6 ] = { a, a + 1, a + 5, a, a + 5, a + 4 };
                subMesh.indices.insert( subMesh.indices.end(), indices, indices + 6 );
            }
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
    }
    const UInt32 body = scene.AddNode( "Body", (Int32) root );
    scene.nodes[ body ].mesh = 0;
    scene.nodes[ body ].skin = 0;
}

void
AddFloats( CAssetCloth::TFloatVector& list, Float32 a, Float32 b, Float32 c )
{
    list.push_back( a ); list.push_back( b ); list.push_back( c );
}

/** A cloth of 4 simulation vertices over the 16 vertices of the mesh: the skin joints 1, 1, 0, 0 (J1 is the first bone in order of use), a pin weight map, a damping parameter and the collider node of J1 */
CAssetCloth
MakeCloth( const CORE::CString& name, Int32 mesh )
{
    CAssetCloth cloth;
    cloth.name = name;
    cloth.mesh = mesh;
    cloth.subMeshes.push_back( 0 );
    cloth.skin = 0;
    AddFloats( cloth.simPositions, 0.0f, 0.0f, 0.0f );
    AddFloats( cloth.simPositions, 1.0f, 0.0f, 0.0f );
    AddFloats( cloth.simPositions, 1.0f, 2.0f, 0.0f );
    AddFloats( cloth.simPositions, 0.0f, 2.0f, 3.0f );
    for ( UInt32 v=0; v<4; ++v )
        AddFloats( cloth.simNormals, 0.0f, 0.0f, 1.0f );
    cloth.simTriangles.push_back( 0 ); cloth.simTriangles.push_back( 1 ); cloth.simTriangles.push_back( 2 );
    cloth.simTriangles.push_back( 0 ); cloth.simTriangles.push_back( 2 ); cloth.simTriangles.push_back( 3 );
    cloth.simInfluencesPerVertex = 1;
    const UInt32 joints[ 4 ] = { 1, 1, 0, 0 };
    for ( UInt32 v=0; v<4; ++v )
    {
        cloth.simJoints.push_back( joints[ v ] );
        cloth.simWeights.push_back( 1.0f );
    }
    cloth.mapping = CLOTHMAPPING_DIRECT;
    for ( UInt32 v=0; v<16; ++v )
        cloth.renderToSim.push_back( v % 4 );
    CAssetClothWeightMap pin;
    pin.name = "pin";
    pin.values.push_back( 0.0f ); pin.values.push_back( 0.0f ); pin.values.push_back( 1.0f ); pin.values.push_back( 1.0f );
    cloth.weightMaps.push_back( pin );
    CAssetClothParameter pinned;
    pinned.name = "MaxDistance"; pinned.low = 0.0f; pinned.high = 5.0f; pinned.weightMap = "pin";
    cloth.parameters.push_back( pinned );
    CAssetClothParameter damping;
    damping.name = "Damping"; damping.low = 0.4f;
    cloth.parameters.push_back( damping );
    cloth.colliderNodes.push_back( 2 );
    return cloth;
}

/** A groom bound to the grid mesh: 3 strands of 4, 3 and 2 points (strand 1 is a guide) bound to the joints 0 and 1; levels: strands, cards (a scene mesh), strands with half of the strands and 0.5 of the points */
CAssetGroom
MakeGroom( const CORE::CString& name )
{
    CAssetGroom groom;
    groom.name = name;
    groom.skin = 0;
    groom.node = 1;
    groom.bindMesh = 0;
    groom.bindSubMesh = 0;
    CAssetGroomGroup group;
    group.name = "Group0";
    group.material = 1;
    group.width = 0.0002f;
    group.widthOverride = true;
    const UInt32 counts[ 3 ] = { 4, 3, 2 };
    UInt32 first = 0;
    group.bindInfluences = 2;
    for ( UInt32 s=0; s<3; ++s )
    {
        group.strandFirstPoint.push_back( first );
        group.strandPointCount.push_back( counts[ s ] );
        group.guide.push_back( 1 == s ? 1 : 0 );
        group.rootUVs.push_back( 0.1f * s ); group.rootUVs.push_back( 0.2f * s );
        for ( UInt32 k=0; k<counts[ s ]; ++k )
        {
            group.points.push_back( (Float32) s ); group.points.push_back( (Float32) k ); group.points.push_back( 1.0f );
            group.widths.push_back( 0.001f * ( k + 1 ) );
        }
        first += counts[ s ];
        group.bindTriangles.push_back( 2 + s );
        group.bindBarycentrics.push_back( 0.2f ); group.bindBarycentrics.push_back( 0.3f ); group.bindBarycentrics.push_back( 0.5f );
        group.bindJoints.push_back( 0 ); group.bindJoints.push_back( 1 );
        group.bindWeights.push_back( 0.6f ); group.bindWeights.push_back( 0.4f );
    }
    group.physics.SetAttribute( "enableSimulation", true );
    groom.groups.push_back( group );
    CAssetGroomLod strands;
    strands.groupMeshes.push_back( -1 );
    groom.lods.push_back( strands );
    CAssetGroomLod cards;
    cards.screenSize = 0.5f;
    cards.geometryType = CAssetGroomLod::GeometryCards;
    cards.groupMeshes.push_back( 1 );
    groom.lods.push_back( cards );
    CAssetGroomLod reduced;
    reduced.screenSize = 0.25f;
    reduced.curveDecimation = 0.5f;
    reduced.vertexDecimation = 0.5f;
    reduced.groupMeshes.push_back( -1 );
    groom.lods.push_back( reduced );
    return groom;
}

bool
CookScene( const CORE::CString& caseFolder, CAssetScene& scene, const CORE::CString& codec, CConversionReport& report )
{
    CCookSettings settings;
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

/** Reads "<name>.gupcloth.<codec>" through the codec of its last extension */
bool
ReadClothFile( const CORE::CString& vfsPath, ANIMATION::CClothDefinition& definition, CORE::CString& problem )
{
    CORE::CDynamicBuffer bytes;
    CORE::CDataNode tree;
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) && CDataFileCodec::FromBuffer( bytes, vfsPath, tree ) && definition.Deserialize( tree, problem );
}

bool
ReadHairFile( const CORE::CString& vfsPath, ANIMATION::CHairStrandsDefinition& definition, CORE::CString& problem )
{
    CORE::CDynamicBuffer bytes;
    CORE::CDataNode tree;
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) && CDataFileCodec::FromBuffer( bytes, vfsPath, tree ) && definition.Deserialize( tree, problem );
}

/** The scene file of the cook of the case, empty when there is none */
CORE::CString
ReadSceneText( const CORE::CString& caseFolder )
{
    return ReadVfsText( GetProfileDir( caseFolder ) + "/" + LevelFolder + "Level.scene" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookClothHairTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.ClothHair" );

    GUCEF_TESTFW_TESTCASE( "Cloth: a scene with a garment gets a .gupcloth.json that the runtime reads back, the bones named after the skin, the render mesh and collider bones named, and the node property gucefCloth on the character" )
    try
    {
        MakeWorkFolder( "cloth_one" );
        CAssetScene scene;
        BuildCharacter( scene );
        scene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        CConversionReport report;
        ASSERT_TRUE( CookScene( "cloth_one", scene, "", report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString resource = GetProfileDir( "cloth_one" ) + "/" + LevelFolder + "Skirt.gupcloth.json";
        ASSERT_TRUE( VfsFileExists( resource ) && ReportHasFile( report, resource ) );
        ANIMATION::CClothDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( ReadClothFile( resource, definition, problem ) && definition.IsValid( problem ) );
        const ANIMATION::CClothDefinition::SContent& c = definition.GetContent();
        ASSERT_TRUE( "Skirt" == c.name && "SkinMesh" == c.renderMesh && 1 == c.renderSubMeshes.size() && 0 == c.renderSubMeshes[ 0 ] );
        ASSERT_TRUE( 4 == definition.GetSimVertexCount() && 16 == definition.GetRenderVertexCount() && !c.isProxyMapping && 3 == c.renderToSim[ 7 ] );
        ASSERT_TRUE( 2 == c.boneNames.size() && "J1" == c.boneNames[ 0 ] && "J0" == c.boneNames[ 1 ] && 1 == c.influences );
        ASSERT_TRUE( 4 == c.simBones.size() && 0 == c.simBones[ 0 ] && 1 == c.simBones[ 2 ] && 1.0f == c.simWeights[ 3 ] );
        ASSERT_TRUE( 1 == c.weightMaps.size() && "pin" == c.weightMaps[ 0 ].name && 1.0f == c.weightMaps[ 0 ].values[ 2 ] && 2 == c.parameters.size() && "pin" == c.parameters[ 0 ].weightMap );
        ASSERT_TRUE( 1 == c.colliders.size() && "J1" == c.colliders[ 0 ].boneName && ANIMATION::CClothDefinition::COLLIDERSHAPE_SPHERE == c.colliders[ 0 ].shape && 0.25f == c.colliders[ 0 ].radius );

        // the property is on the node that shows the mesh of the garment, its value names the file
        const CORE::CString text = ReadSceneText( "cloth_one" );
        const Int32 body = text.HasSubstr( "<node name=\"Body\"" );
        const Int32 property = text.HasSubstr( "name=\"gucefCloth\" data=\"" );
        ASSERT_TRUE( body >= 0 && property > body && text.HasSubstr( "Skirt.gupcloth.json\"", property ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "gucefCloth_2" ) < 0 && text.HasSubstr( "gucefHair" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the setting dataCodec chooses the codec: the binary file reads back as the text file does, an unknown codec writes nothing and is named, a cloth that cannot be converted gets no file, a second cloth on the node is gucefCloth_2, a mesh no node shows gets a warning" )
    try
    {
        MakeWorkFolder( "cloth_text" );
        CAssetScene textScene;
        BuildCharacter( textScene );
        textScene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        CConversionReport textReport;
        ASSERT_TRUE( CookScene( "cloth_text", textScene, "json", textReport ) );
        MakeWorkFolder( "cloth_binary" );
        CAssetScene binaryScene;
        BuildCharacter( binaryScene );
        binaryScene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        CConversionReport binaryReport;
        ASSERT_TRUE( CookScene( "cloth_binary", binaryScene, "dnc", binaryReport ) );
        ASSERT_FALSE( binaryReport.HasFailures() );
        const CORE::CString textPath = GetProfileDir( "cloth_text" ) + "/" + LevelFolder + "Skirt.gupcloth.json";
        const CORE::CString binaryPath = GetProfileDir( "cloth_binary" ) + "/" + LevelFolder + "Skirt.gupcloth.dnc";
        ASSERT_TRUE( VfsFileExists( textPath ) && VfsFileExists( binaryPath ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "cloth_binary" ) + "/" + LevelFolder + "Skirt.gupcloth.json" ) );
        ANIMATION::CClothDefinition fromText, fromBinary;
        CORE::CString problem;
        ASSERT_TRUE( ReadClothFile( textPath, fromText, problem ) && ReadClothFile( binaryPath, fromBinary, problem ) );
        CORE::CDataNode textTree, binaryTree;
        ASSERT_TRUE( fromText.Serialize( textTree ) && fromBinary.Serialize( binaryTree ) && textTree == binaryTree );
        ASSERT_TRUE( ReadSceneText( "cloth_binary" ).HasSubstr( "Skirt.gupcloth.dnc\"" ) >= 0 );

        MakeWorkFolder( "cloth_nocodec" );
        CAssetScene unknownScene;
        BuildCharacter( unknownScene );
        unknownScene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        CConversionReport unknownReport;
        CookScene( "cloth_nocodec", unknownScene, "nosuchcodec", unknownReport );
        ASSERT_TRUE( ReportHas( unknownReport, REPORTITEM_ERROR, "nosuchcodec" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "cloth_nocodec" ) + "/" + LevelFolder + "Skirt.gupcloth.nosuchcodec" ) );

        // a garment that cannot be converted: no file, the error names the cloth; the other garment is still cooked
        MakeWorkFolder( "cloth_refused" );
        CAssetScene refusedScene;
        BuildCharacter( refusedScene );
        CAssetCloth broken = MakeCloth( "Broken", 0 );
        broken.simJoints[ 1 ] = 9;
        refusedScene.cloths.push_back( broken );
        refusedScene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        CConversionReport refusedReport;
        CookScene( "cloth_refused", refusedScene, "", refusedReport );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "cloth_refused" ) + "/" + LevelFolder + "Broken.gupcloth.json" ) );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "cloth_refused" ) + "/" + LevelFolder + "Skirt.gupcloth.json" ) );
        ASSERT_TRUE( ReportHas( refusedReport, REPORTITEM_ERROR, "joint 9" ) );

        // two garments on the character; a garment on a mesh that no node shows is written and named in a warning
        MakeWorkFolder( "cloth_two" );
        CAssetScene twoScene;
        BuildCharacter( twoScene );
        twoScene.cloths.push_back( MakeCloth( "Skirt", 0 ) );
        twoScene.cloths.push_back( MakeCloth( "Cape", 0 ) );
        twoScene.cloths.push_back( MakeCloth( "Orphan", 1 ) );
        CConversionReport twoReport;
        ASSERT_TRUE( CookScene( "cloth_two", twoScene, "", twoReport ) );
        const CORE::CString twoText = ReadSceneText( "cloth_two" );
        ASSERT_TRUE( twoText.HasSubstr( "name=\"gucefCloth\" data=\"" ) >= 0 && twoText.HasSubstr( "name=\"gucefCloth_2\" data=\"" ) >= 0 && twoText.HasSubstr( "gucefCloth_3" ) < 0 );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "cloth_two" ) + "/" + LevelFolder + "Orphan.gupcloth.json" ) );
        ASSERT_TRUE( ReportHas( twoReport, REPORTITEM_WARNING, "gucefCloth is not set" ) );

        // a scene without cloth writes none
        MakeWorkFolder( "cloth_none" );
        CAssetScene plain;
        BuildCharacter( plain );
        CConversionReport plainReport;
        ASSERT_TRUE( CookScene( "cloth_none", plain, "", plainReport ) );
        ASSERT_FALSE( ReportHas( plainReport, REPORTITEM_INFO, "cloth written" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair: a scene with a groom gets a .guphair.json that the runtime reads back with the binding, the bones named after the skin and the levels of strands; cards are named and left out; the node property gucefHair is on the character" )
    try
    {
        MakeWorkFolder( "hair_one" );
        CAssetScene scene;
        BuildCharacter( scene );
        scene.grooms.push_back( MakeGroom( "Ponytail" ) );
        CConversionReport report;
        ASSERT_TRUE( CookScene( "hair_one", scene, "", report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString resource = GetProfileDir( "hair_one" ) + "/" + LevelFolder + "Ponytail.guphair.json";
        ASSERT_TRUE( VfsFileExists( resource ) && ReportHasFile( report, resource ) );
        ANIMATION::CHairStrandsDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( ReadHairFile( resource, definition, problem ) && definition.IsValid( problem ) );
        const ANIMATION::CHairStrandsDefinition::SContent& c = definition.GetContent();
        ASSERT_TRUE( "Ponytail" == c.name && "J0" == c.nodeName && "SkinMesh" == c.bindMesh && 0 == c.bindSubMesh && definition.IsBound() );
        ASSERT_TRUE( 2 == c.boneNames.size() && "J0" == c.boneNames[ 0 ] && "J1" == c.boneNames[ 1 ] );
        ASSERT_TRUE( 1 == c.groups.size() && 3 == definition.GetStrandCount() && 9 == definition.GetPointCount() && "HairMat" == c.groups[ 0 ].material );
        const ANIMATION::CHairStrandsDefinition::SGroup& g = c.groups[ 0 ];
        ASSERT_TRUE( 3 == g.bindTriangles.size() && 4 == g.bindTriangles[ 2 ] && 6 == g.bindJoints.size() && 0.4f == g.bindWeights[ 1 ] && 1 == g.guide[ 1 ] && 6 == g.rootUVs.size() );
        ASSERT_TRUE( g.physics.GetAttributeValueOrChildValueByName( "enableSimulation" ).AsBool( false ) );

        // two levels of strands (the second is source level 2: the cards level is named and left out)
        ASSERT_TRUE( 2 == c.lods.size() && 0 == c.lods[ 0 ].sourceLod && 2 == c.lods[ 1 ].sourceLod && 0.5f == c.lods[ 1 ].curveDecimation );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "level 1 draws cards" ) );
        // the drawn strands are 0 and 2: half of them is strand 0; strand 0 has 4 points of which half stay: 0 and 3 (round( 3 j / 1 )) of the strand
        ANIMATION::CHairStrandsDefinition::TUInt32Vector strands, points;
        ASSERT_TRUE( definition.GetLodStrands( 0, 1, strands ) && 1 == strands.size() && 0 == strands[ 0 ] );
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 0, 1, points ) && 2 == points.size() && 0 == points[ 0 ] && 3 == points[ 1 ] );

        const CORE::CString text = ReadSceneText( "hair_one" );
        const Int32 body = text.HasSubstr( "<node name=\"Body\"" );
        const Int32 property = text.HasSubstr( "name=\"gucefHair\" data=\"" );
        ASSERT_TRUE( body >= 0 && property > body && text.HasSubstr( "Ponytail.guphair.json\"", property ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "gucefCloth" ) < 0 );

        // the binary codec reads back the same definition; an unknown codec writes nothing and is named
        MakeWorkFolder( "hair_binary" );
        CAssetScene binaryScene;
        BuildCharacter( binaryScene );
        binaryScene.grooms.push_back( MakeGroom( "Ponytail" ) );
        CConversionReport binaryReport;
        ASSERT_TRUE( CookScene( "hair_binary", binaryScene, "dnc", binaryReport ) );
        ANIMATION::CHairStrandsDefinition fromBinary;
        ASSERT_TRUE( ReadHairFile( GetProfileDir( "hair_binary" ) + "/" + LevelFolder + "Ponytail.guphair.dnc", fromBinary, problem ) );
        CORE::CDataNode textTree, binaryTree;
        ASSERT_TRUE( definition.Serialize( textTree ) && fromBinary.Serialize( binaryTree ) && textTree == binaryTree );
        MakeWorkFolder( "hair_nocodec" );
        CAssetScene unknownScene;
        BuildCharacter( unknownScene );
        unknownScene.grooms.push_back( MakeGroom( "Ponytail" ) );
        CConversionReport unknownReport;
        CookScene( "hair_nocodec", unknownScene, "nosuchcodec", unknownReport );
        ASSERT_TRUE( ReportHas( unknownReport, REPORTITEM_ERROR, "nosuchcodec" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "hair_nocodec" ) + "/" + LevelFolder + "Ponytail.guphair.nosuchcodec" ) );

        // a groom that cannot be converted gets no file; a second groom is gucefHair_2
        MakeWorkFolder( "hair_two" );
        CAssetScene twoScene;
        BuildCharacter( twoScene );
        CAssetGroom broken = MakeGroom( "Broken" );
        broken.groups[ 0 ].bindJoints[ 1 ] = 8;
        twoScene.grooms.push_back( broken );
        twoScene.grooms.push_back( MakeGroom( "Ponytail" ) );
        twoScene.grooms.push_back( MakeGroom( "Bun" ) );
        CConversionReport twoReport;
        CookScene( "hair_two", twoScene, "", twoReport );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "hair_two" ) + "/" + LevelFolder + "Broken.guphair.json" ) );
        ASSERT_TRUE( ReportHas( twoReport, REPORTITEM_ERROR, "joint 8" ) );
        const CORE::CString twoText = ReadSceneText( "hair_two" );
        ASSERT_TRUE( twoText.HasSubstr( "name=\"gucefHair\" data=\"" ) >= 0 && twoText.HasSubstr( "name=\"gucefHair_2\" data=\"" ) >= 0 && twoText.HasSubstr( "gucefHair_3" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rig logic: the node property gucefRigLogic names the file and sits on the node that shows the skin of the rig; a rig whose skin no node has is written with a warning" )
    try
    {
        MakeWorkFolder( "rigprop_one" );
        CAssetScene scene;
        BuildCharacter( scene );
        CAssetRigLogic rig;
        rig.name = "FaceRig";
        rig.skin = 0;
        rig.lodCount = 1;
        rig.guiControls.push_back( "CTRL_a" );
        rig.rawControls.push_back( "rawA" );
        rig.jointOfOutput.push_back( 1 );
        rig.neutralTranslations.assign( 3, 0.0f );
        rig.neutralRotations.assign( 3, 0.0f );
        rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 0 );
        rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
        rig.jointRows = 9;
        rig.jointColumns = 1;
        CAssetRigLogic::SJointGroup group;
        group.lods.push_back( 1 );
        group.inputs.push_back( 0 );
        group.outputs.push_back( 0 );
        group.values.push_back( 1.0f );
        group.joints.push_back( 0 );
        rig.jointGroups.push_back( group );
        scene.rigLogics.push_back( rig );
        CConversionReport report;
        ASSERT_TRUE( CookScene( "rigprop_one", scene, "", report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "rigprop_one" ) + "/" + LevelFolder + "FaceRig.guprig.json" ) );
        const CORE::CString text = ReadSceneText( "rigprop_one" );
        const Int32 body = text.HasSubstr( "<node name=\"Body\"" );
        const Int32 property = text.HasSubstr( "name=\"gucefRigLogic\" data=\"" );
        ASSERT_TRUE( body >= 0 && property > body && text.HasSubstr( "FaceRig.guprig.json\"", property ) >= 0 );

        // a skin that no node has: the file is written, the property is not
        MakeWorkFolder( "rigprop_none" );
        CAssetScene lonely;
        BuildCharacter( lonely );
        lonely.nodes[ lonely.nodes.size() - 1 ].skin = -1;
        lonely.rigLogics.push_back( rig );
        CConversionReport lonelyReport;
        CookScene( "rigprop_none", lonely, "", lonelyReport );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "rigprop_none" ) + "/" + LevelFolder + "FaceRig.guprig.json" ) );
        ASSERT_TRUE( ReportHas( lonelyReport, REPORTITEM_WARNING, "gucefRigLogic is not set" ) );
        ASSERT_TRUE( ReadSceneText( "rigprop_none" ).HasSubstr( "gucefRigLogic" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
