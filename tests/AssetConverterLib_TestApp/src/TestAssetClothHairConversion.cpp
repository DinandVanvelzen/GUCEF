/*
 *  AssetConverterLib_TestApp: Tests of the conversion of cloth and hair into the runtime definitions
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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#include "AssetConverterLib_CClothConverter.h"
#define ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#endif /* ASSETCONVERTERLIB_CCLOTHCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CHAIRCONVERTER_H
#include "AssetConverterLib_CHairConverter.h"
#define ASSETCONVERTERLIB_CHAIRCONVERTER_H
#endif /* ASSETCONVERTERLIB_CHAIRCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetClothHairConversion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

namespace {

UInt32
CountItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/**
 *  Nodes 0 root, 1 hip, 2 thigh, 3 spine; skin 0 has the joints spine, hip, thigh (skin joint j is node 3, 1, 2); mesh 0 "skirtMesh" has 3
 *  submeshes; materials 0 "skin" and 1 "hairMaterial"; textures 0 and 1 "bakedHair". The thigh holds the colliders: a capsule (radius 0.1,
 *  height 0.5 with the caps), a sphere, a cylinder and a box trigger.
 */
void
MakeScene( CAssetScene& scene )
{
    scene.AddNode( "root", -1 );
    scene.AddNode( "hip", 0 );
    const Int32 thigh = scene.AddNode( "thigh", 1 );
    scene.AddNode( "spine", 0 );
    CAssetSkin skin;
    skin.name = "body";
    skin.joints.push_back( 3 );
    skin.joints.push_back( 1 );
    skin.joints.push_back( 2 );
    scene.m_skins.push_back( skin );
    CAssetMesh mesh;
    mesh.name = "skirtMesh";
    mesh.subMeshes.resize( 3 );
    scene.m_meshes.push_back( mesh );
    CAssetMaterial skinMaterial;
    skinMaterial.m_name = "skin";
    scene.m_materials.push_back( skinMaterial );
    CAssetMaterial hairMaterial;
    hairMaterial.m_name = "hairMaterial";
    scene.m_materials.push_back( hairMaterial );
    CAssetTexture first;
    first.m_name = "albedo";
    scene.m_textures.push_back( first );
    CAssetTexture baked;
    baked.m_name = "bakedHair";
    scene.m_textures.push_back( baked );

    CAssetNode& node = scene.m_nodes[ thigh ];
    CAssetCollider capsule;
    capsule.name = "leg";
    capsule.shape = COLLIDERSHAPE_CAPSULE;
    capsule.radius = 0.1f;
    capsule.height = 0.5f;
    capsule.transform.position.x = 0.0f; capsule.transform.position.y = -0.25f; capsule.transform.position.z = 0.05f;
    capsule.transform.rotation.x = 0.0f; capsule.transform.rotation.y = 0.0f; capsule.transform.rotation.z = 0.5f; capsule.transform.rotation.w = 0.5f;
    node.colliders.push_back( capsule );
    CAssetCollider sphere;
    sphere.shape = COLLIDERSHAPE_SPHERE;
    sphere.radius = 0.3f;
    node.colliders.push_back( sphere );
    CAssetCollider box;
    box.name = "boxy";
    box.shape = COLLIDERSHAPE_BOX;
    box.halfExtents[ 0 ] = 0.1f; box.halfExtents[ 1 ] = 0.2f; box.halfExtents[ 2 ] = 0.3f;
    node.colliders.push_back( box );
    CAssetCollider cylinder;
    cylinder.name = "drum";
    cylinder.shape = COLLIDERSHAPE_CYLINDER;
    cylinder.radius = 0.2f;
    cylinder.height = 0.4f;
    node.colliders.push_back( cylinder );
    CAssetCollider trigger;
    trigger.name = "zone";
    trigger.shape = COLLIDERSHAPE_BOX;
    trigger.trigger = true;
    node.colliders.push_back( trigger );
}

void
AddFloats( CAssetCloth::TFloatVector& list, Float32 a, Float32 b, Float32 c )
{
    list.push_back( a ); list.push_back( b ); list.push_back( c );
}

/** A quad of 4 simulation vertices and 2 triangles, 2 influences per vertex (skin joints 2 and 1, then 1 and 2, ...), direct mapping of 5 render vertices, 2 weight maps and 3 parameters; the thigh is the collider node */
CAssetCloth
MakeCloth( void )
{
    CAssetCloth cloth;
    cloth.name = "Skirt";
    cloth.mesh = 0;
    cloth.subMeshes.push_back( 2 );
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
    cloth.simInfluencesPerVertex = 2;
    // the first use of a skin joint orders the bones: vertex 0 uses joints 2 and 1, so thigh is bone 0 and hip bone 1
    const UInt32 joints[ 8 ] = { 2, 1, 1, 2, 2, 1, 1, 2 };
    for ( UInt32 i=0; i<8; ++i )
    {
        cloth.simJoints.push_back( joints[ i ] );
        cloth.simWeights.push_back( 0 == i % 2 ? 0.75f : 0.25f );
    }
    cloth.mapping = CLOTHMAPPING_DIRECT;
    cloth.renderToSim.push_back( 0 ); cloth.renderToSim.push_back( 1 ); cloth.renderToSim.push_back( 2 );
    cloth.renderToSim.push_back( CAssetCloth::RenderKinematic ); cloth.renderToSim.push_back( 3 );
    CAssetClothWeightMap distance;
    distance.name = "MaxDistance";
    distance.values.push_back( 0.0f ); distance.values.push_back( 0.0f ); distance.values.push_back( 1.0f ); distance.values.push_back( 1.0f );
    cloth.weightMaps.push_back( distance );
    CAssetClothWeightMap backstop;
    backstop.name = "Backstop";
    backstop.values.assign( 4, 0.5f );
    cloth.weightMaps.push_back( backstop );
    CAssetClothParameter maxDistance;
    maxDistance.name = "MaxDistance"; maxDistance.low = 0.0f; maxDistance.high = 5.0f; maxDistance.weightMap = "MaxDistance"; maxDistance.isDistance = true;
    cloth.parameters.push_back( maxDistance );
    CAssetClothParameter damping;
    damping.name = "Damping"; damping.low = 0.4f;
    cloth.parameters.push_back( damping );
    CAssetClothParameter solver;
    solver.name = "Solver"; solver.text = "xpbd";
    cloth.parameters.push_back( solver );
    cloth.colliderNodes.push_back( 2 );
    return cloth;
}

/**
 *  A groom of 2 groups: group 0 has 3 strands of 3, 2 and 4 points (strand 1 is a guide), bound to 2 skin joints each (the thigh and the
 *  hip: skin joints 2 and 1), group 1 has 2 strands of 2 points and no binding. Levels: strands, cards, meshes, strands.
 */
CAssetGroom
MakeGroom( void )
{
    CAssetGroom groom;
    groom.name = "Ponytail";
    groom.skin = 0;
    groom.node = 1;
    groom.bindMesh = 0;
    groom.bindSubMesh = 1;
    groom.bakedTexture = 1;
    groom.bakedTextureMinLod = 3;
    groom.basisType = "BezierBasis";
    groom.curveType = "VariableOrder";

    CAssetGroomGroup a;
    a.name = "Group0";
    a.material = 1;
    a.width = 0.000125f;
    a.widthOverride = true;
    a.rootScale = 0.8f;
    a.tipScale = 0.4f;
    a.shadowDensity = 0.5f;
    const UInt32 counts[ 3 ] = { 3, 2, 4 };
    UInt32 first = 0;
    for ( UInt32 s=0; s<3; ++s )
    {
        a.strandFirstPoint.push_back( first );
        a.strandPointCount.push_back( counts[ s ] );
        a.rootUVs.push_back( 0.1f * s ); a.rootUVs.push_back( 0.2f * s );
        a.guide.push_back( 1 == s ? 1 : 0 );
        for ( UInt32 k=0; k<counts[ s ]; ++k )
        {
            a.points.push_back( (Float32) s ); a.points.push_back( (Float32) k ); a.points.push_back( 1.0f );
            a.widths.push_back( 0.001f * ( k + 1 ) );
            a.colours.push_back( 0.1f ); a.colours.push_back( 0.2f ); a.colours.push_back( 0.3f );
        }
        first += counts[ s ];
    }
    a.bindInfluences = 2;
    for ( UInt32 s=0; s<3; ++s )
    {
        a.bindTriangles.push_back( 10 + s );
        a.bindBarycentrics.push_back( 0.2f ); a.bindBarycentrics.push_back( 0.3f ); a.bindBarycentrics.push_back( 0.5f );
        a.bindJoints.push_back( 2 ); a.bindJoints.push_back( 1 );
        a.bindWeights.push_back( 0.6f ); a.bindWeights.push_back( 0.4f );
    }
    a.physics.SetAttribute( "enableSimulation", true );
    a.interpolation.SetAttribute( "globalInterpolation", true );
    groom.groups.push_back( a );

    CAssetGroomGroup b;
    b.name = "Group1";
    for ( UInt32 s=0; s<2; ++s )
    {
        b.strandFirstPoint.push_back( 2 * s );
        b.strandPointCount.push_back( 2 );
        for ( UInt32 k=0; k<2; ++k )
        {
            b.points.push_back( 5.0f ); b.points.push_back( (Float32) s ); b.points.push_back( (Float32) k );
            b.widths.push_back( 0.002f );
        }
    }
    groom.groups.push_back( b );

    CAssetGroomLod strands;
    strands.screenSize = 1.0f;
    strands.groupMeshes.push_back( -1 ); strands.groupMeshes.push_back( -1 );
    groom.lods.push_back( strands );
    CAssetGroomLod cards;
    cards.screenSize = 0.5f;
    cards.geometryType = CAssetGroomLod::GeometryCards;
    cards.groupMeshes.push_back( 0 ); cards.groupMeshes.push_back( 0 );
    groom.lods.push_back( cards );
    CAssetGroomLod meshes;
    meshes.screenSize = 0.25f;
    meshes.geometryType = CAssetGroomLod::GeometryMeshes;
    meshes.groupMeshes.push_back( 0 ); meshes.groupMeshes.push_back( 0 );
    groom.lods.push_back( meshes );
    CAssetGroomLod reduced;
    reduced.screenSize = 0.125f;
    reduced.curveDecimation = 0.5f;
    reduced.vertexDecimation = 0.75f;
    reduced.thicknessScale = 1.5f;
    reduced.angularThreshold = 3.0f;
    reduced.visible = false;
    reduced.groupMeshes.push_back( -1 ); reduced.groupMeshes.push_back( -1 );
    groom.lods.push_back( reduced );
    return groom;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetClothHairConversionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cloth conversion: the simulation data, the bones of the skin in order of first use, the render mesh, the mapping, the weight maps, parameters and colliders by node reach the definition" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.m_cloths.push_back( MakeCloth() );
        CConversionReport report;
        ANIMATION::CClothDefinition definition;
        ASSERT_TRUE( CClothConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        ASSERT_FALSE( report.HasFailures() );
        const ANIMATION::CClothDefinition::SContent& c = definition.GetContent();
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( "Skirt" == c.name && "skirtMesh" == c.renderMesh && 2 == c.renderSubMeshes.size() && 2 == c.renderSubMeshes[ 0 ] && 0 == c.renderSubMeshes[ 1 ] );
        ASSERT_TRUE( 4 == definition.GetSimVertexCount() && 12 == c.simPositions.size() && 3.0f == c.simPositions[ 11 ] && 12 == c.simNormals.size() && 6 == c.simTriangles.size() );

        // joints 2 (thigh) and 1 (hip) of the skin, in order of first use
        ASSERT_TRUE( 2 == c.boneNames.size() && "thigh" == c.boneNames[ 0 ] && "hip" == c.boneNames[ 1 ] && 2 == c.influences );
        const UInt32 bones[ 8 ] = { 0, 1, 1, 0, 0, 1, 1, 0 };
        ASSERT_TRUE( 8 == c.simBones.size() );
        for ( UInt32 i=0; i<8; ++i )
            ASSERT_TRUE( bones[ i ] == c.simBones[ i ] );
        ASSERT_TRUE( 8 == c.simWeights.size() && 0.75f == c.simWeights[ 0 ] && 0.25f == c.simWeights[ 1 ] );

        // the direct mapping, the weight maps and the parameters
        ASSERT_TRUE( !c.isProxyMapping && 5 == definition.GetRenderVertexCount() && CAssetCloth::RenderKinematic == c.renderToSim[ 3 ] && 3 == c.renderToSim[ 4 ] );
        ASSERT_TRUE( 2 == c.weightMaps.size() && "MaxDistance" == c.weightMaps[ 0 ].name && 1.0f == c.weightMaps[ 0 ].values[ 2 ] && 4 == c.weightMaps[ 1 ].values.size() );
        ASSERT_TRUE( 3 == c.parameters.size() && 5.0f == c.parameters[ 0 ].high && "MaxDistance" == c.parameters[ 0 ].weightMap && 0.4f == c.parameters[ 1 ].low && "xpbd" == c.parameters[ 2 ].text );

        // the colliders of the thigh: the capsule (the height 0.5 includes the caps of radius 0.1, the cylinder between them is 0.3 long, half of it 0.15), the sphere and the box; the cylinder is left out with a warning, the trigger with a note
        ASSERT_TRUE( 3 == c.colliders.size() );
        ASSERT_TRUE( "thigh" == c.colliders[ 0 ].boneName && ANIMATION::CClothDefinition::COLLIDERSHAPE_CAPSULE == c.colliders[ 0 ].shape && 0.1f == c.colliders[ 0 ].radius );
        ASSERT_TRUE( fabsf( c.colliders[ 0 ].halfHeight - 0.15f ) < 1.0e-6f && -0.25f == c.colliders[ 0 ].position[ 1 ] && 0.05f == c.colliders[ 0 ].position[ 2 ] && 0.5f == c.colliders[ 0 ].rotation[ 2 ] && 0.5f == c.colliders[ 0 ].rotation[ 3 ] );
        ASSERT_TRUE( ANIMATION::CClothDefinition::COLLIDERSHAPE_SPHERE == c.colliders[ 1 ].shape && 0.3f == c.colliders[ 1 ].radius );
        ASSERT_TRUE( ANIMATION::CClothDefinition::COLLIDERSHAPE_BOX == c.colliders[ 2 ].shape && 0.2f == c.colliders[ 2 ].halfExtents[ 1 ] && 0.3f == c.colliders[ 2 ].halfExtents[ 2 ] );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "drum" ) && 1 == CountItems( report, REPORTITEM_WARNING, "cylinder" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "zone" ) && 1 == CountItems( report, REPORTITEM_INFO, "trigger" ) );

        // the proxy mapping: the entries are carried, no direct mapping
        CAssetCloth proxy = MakeCloth();
        proxy.mapping = CLOTHMAPPING_PROXY;
        proxy.renderToSim.clear();
        proxy.proxyInfluences = 2;
        for ( UInt32 v=0; v<2; ++v )
            for ( UInt32 k=0; k<2; ++k )
            {
                proxy.proxyTriangles.push_back( k );
                proxy.proxyData.push_back( 0.2f ); proxy.proxyData.push_back( 0.3f ); proxy.proxyData.push_back( 0.5f );
                proxy.proxyData.push_back( 1.5f );
                proxy.proxyData.push_back( 0.5f );
            }
        CConversionReport proxyReport;
        ANIMATION::CClothDefinition proxyDefinition;
        ASSERT_TRUE( CClothConverter::ToDefinition( proxy, &scene, proxyDefinition, proxyReport, "test" ) );
        const ANIMATION::CClothDefinition::SContent& p = proxyDefinition.GetContent();
        ASSERT_TRUE( p.isProxyMapping && 2 == p.proxyInfluences && 4 == p.proxyTriangles.size() && 20 == p.proxyData.size() && p.renderToSim.empty() && 2 == proxyDefinition.GetRenderVertexCount() );
        ASSERT_TRUE( 1.5f == p.proxyData[ 3 ] && 1 == p.proxyTriangles[ 1 ] );

        // a cloth that has no skinning and no mesh needs no scene
        CAssetCloth loose = MakeCloth();
        loose.simInfluencesPerVertex = 0;
        loose.simJoints.clear();
        loose.simWeights.clear();
        loose.skin = -1;
        loose.mesh = -1;
        loose.subMeshes.clear();
        loose.colliderNodes.clear();
        CConversionReport looseReport;
        ANIMATION::CClothDefinition looseDefinition;
        ASSERT_TRUE( CClothConverter::ToDefinition( loose, GUCEF_NULL, looseDefinition, looseReport, "test" ) );
        ASSERT_TRUE( looseDefinition.GetContent().boneNames.empty() && looseDefinition.GetContent().renderMesh.IsNULLOrEmpty() && 0 == looseDefinition.GetContent().influences );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth conversion: a cloth that cannot be converted is refused by name: not valid, no skin, a joint beyond the skin, a mesh, submesh or collider node that is not there" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        {
            CAssetCloth cloth = MakeCloth();
            cloth.simWeights.pop_back();
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( report.HasFailures() );
            ASSERT_TRUE( definition.GetContent().simPositions.empty() );
        }
        {
            CAssetCloth cloth = MakeCloth();
            cloth.skin = 4;
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "skin 4" ) );
            CConversionReport noScene;
            ASSERT_FALSE( CClothConverter::ToDefinition( MakeCloth(), GUCEF_NULL, definition, noScene, "test" ) );
        }
        {
            CAssetCloth cloth = MakeCloth();
            cloth.simJoints[ 3 ] = 7;
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "joint 7" ) );
        }
        {
            CAssetCloth cloth = MakeCloth();
            cloth.mesh = 3;
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "render mesh 3" ) );
        }
        {
            CAssetCloth cloth = MakeCloth();
            cloth.subMeshes.push_back( 3 );
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "submesh 3" ) );
        }
        {
            CAssetCloth cloth = MakeCloth();
            cloth.colliderNodes.push_back( 9 );
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( cloth, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "collider node 9" ) );
        }
        {
            scene.m_cloths.push_back( MakeCloth() );
            CConversionReport report;
            ANIMATION::CClothDefinition definition;
            ASSERT_FALSE( CClothConverter::ToDefinition( scene, 5, definition, report, "test" ) );
            ASSERT_TRUE( report.HasFailures() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth conversion: the file is <name>.gupcloth.<codec>, text and binary codecs read back to the same definition, a missing or unknown codec is refused by name" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.m_cloths.push_back( MakeCloth() );
        CConversionReport report;
        ANIMATION::CClothDefinition definition;
        ASSERT_TRUE( CClothConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        CORE::CString problem;
        static const char* const fileNames[ 2 ] = { "skirt.gupcloth.json", "skirt.gupcloth.dnc" };
        for ( int f=0; f<2; ++f )
        {
            CORE::CDynamicBuffer bytes( 1024, true );
            ASSERT_TRUE( CClothConverter::ToFile( definition, bytes, report, "test", fileNames[ f ] ) && bytes.GetDataSize() > 0 );
            CORE::CDataNode tree;
            ASSERT_TRUE( CDataFileCodec::FromBuffer( bytes, fileNames[ f ], tree ) );
            ANIMATION::CClothDefinition read;
            ASSERT_TRUE( read.Deserialize( tree, problem ) );
            const ANIMATION::CClothDefinition::SContent& r = read.GetContent();
            const ANIMATION::CClothDefinition::SContent& w = definition.GetContent();
            ASSERT_TRUE( r.simPositions == w.simPositions && r.simBones == w.simBones && r.simWeights == w.simWeights && r.boneNames == w.boneNames && r.renderToSim == w.renderToSim );
            ASSERT_TRUE( 3 == r.colliders.size() && r.colliders[ 0 ].halfHeight == w.colliders[ 0 ].halfHeight && "skirtMesh" == r.renderMesh && r.renderSubMeshes == w.renderSubMeshes && 3 == r.parameters.size() );
            CORE::CDataNode written;
            ASSERT_TRUE( definition.Serialize( written ) && read.Serialize( tree ) );
            ASSERT_TRUE( written == tree );
        }
        CORE::CDynamicBuffer none( 1024, true );
        CConversionReport refused;
        ASSERT_FALSE( CClothConverter::ToFile( definition, none, refused, "test", "skirt.gupcloth" ) );
        ASSERT_TRUE( refused.HasFailures() && 0 == none.GetDataSize() );
        CConversionReport unknown;
        ASSERT_FALSE( CClothConverter::ToFile( definition, none, unknown, "test", "skirt.gupcloth.nosuchcodec" ) );
        ASSERT_TRUE( unknown.HasFailures() && 0 == none.GetDataSize() && 1 == CountItems( unknown, REPORTITEM_ERROR, "nosuchcodec" ) );
        CConversionReport invalidReport;
        ANIMATION::CClothDefinition empty;
        ASSERT_FALSE( CClothConverter::ToFile( empty, none, invalidReport, "test", "skirt.gupcloth.json" ) );
        ASSERT_TRUE( 0 == none.GetDataSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair conversion: strands, binding with bones in order of first use, names of mesh, node, materials and baked texture, the levels of strands; the cards and meshes levels are named and left out" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.m_grooms.push_back( MakeGroom() );
        CConversionReport report;
        ANIMATION::CHairStrandsDefinition definition;
        ASSERT_TRUE( CHairConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        ASSERT_FALSE( report.HasFailures() );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        const ANIMATION::CHairStrandsDefinition::SContent& c = definition.GetContent();
        ASSERT_TRUE( "Ponytail" == c.name && "hip" == c.nodeName && "skirtMesh" == c.bindMesh && 1 == c.bindSubMesh && "bakedHair" == c.bakedTexture && 3 == c.bakedTextureMinLod );
        ASSERT_TRUE( "BezierBasis" == c.basisType && "VariableOrder" == c.curveType );
        ASSERT_TRUE( 2 == c.boneNames.size() && "thigh" == c.boneNames[ 0 ] && "hip" == c.boneNames[ 1 ] && definition.IsBound() );

        ASSERT_TRUE( 2 == c.groups.size() && 5 == definition.GetStrandCount() && 13 == definition.GetPointCount() );
        const ANIMATION::CHairStrandsDefinition::SGroup& g = c.groups[ 0 ];
        ASSERT_TRUE( "Group0" == g.name && "hairMaterial" == g.material && g.widthOverride && 0.000125f == g.width && 0.8f == g.rootScale && 0.4f == g.tipScale && 0.5f == g.shadowDensity );
        ASSERT_TRUE( 3 == g.strandFirstPoint.size() && 5 == g.strandFirstPoint[ 2 ] && 4 == g.strandPointCount[ 2 ] && 6 == g.rootUVs.size() && 1 == g.guide[ 1 ] && 27 == g.points.size() && 9 == g.widths.size() && 27 == g.colours.size() );
        ASSERT_TRUE( 3 == g.bindTriangles.size() && 12 == g.bindTriangles[ 2 ] && 9 == g.bindBarycentrics.size() && 2 == g.bindInfluences && 6 == g.bindJoints.size() && 0 == g.bindJoints[ 0 ] && 1 == g.bindJoints[ 1 ] && 0.6f == g.bindWeights[ 4 ] );
        ASSERT_TRUE( g.physics.GetAttributeValueOrChildValueByName( "enableSimulation" ).AsBool( false ) && g.interpolation.GetAttributeValueOrChildValueByName( "globalInterpolation" ).AsBool( false ) );
        const ANIMATION::CHairStrandsDefinition::SGroup& u = c.groups[ 1 ];
        ASSERT_TRUE( "Group1" == u.name && u.material.IsNULLOrEmpty() && u.bindTriangles.empty() && u.bindJoints.empty() && 2 == u.strandFirstPoint.size() && 12 == u.points.size() );

        // the levels of strands: the first (all) and the last (0.5 of the strands, 0.75 of the points); cards and meshes are scene meshes, named in a warning each
        ASSERT_TRUE( 2 == c.lods.size() && 0 == c.lods[ 0 ].sourceLod && 3 == c.lods[ 1 ].sourceLod );
        ASSERT_TRUE( 1.0f == c.lods[ 0 ].curveDecimation && 0.5f == c.lods[ 1 ].curveDecimation && 0.75f == c.lods[ 1 ].vertexDecimation && 1.5f == c.lods[ 1 ].thicknessScale && 3.0f == c.lods[ 1 ].angularThreshold && !c.lods[ 1 ].visible && 0.125f == c.lods[ 1 ].screenSize );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "level 1 draws cards" ) && 1 == CountItems( report, REPORTITEM_WARNING, "level 2 draws meshes" ) );

        // the subsets of the last level over the converted data: the drawn strands of group 0 are 0 and 2, 0.5 keeps 1 of 2 (rounded half up: 1), the points of strand 2 (4 points from point 5, 0.75 keeps 3): 0 2 3 of the strand
        ANIMATION::CHairStrandsDefinition::TUInt32Vector strands, points;
        ASSERT_TRUE( definition.GetLodStrands( 0, 1, strands ) && 1 == strands.size() && 0 == strands[ 0 ] );
        ASSERT_TRUE( definition.GetLodStrandPoints( 0, 2, 1, points ) && 3 == points.size() && 5 == points[ 0 ] && 7 == points[ 1 ] && 8 == points[ 2 ] );

        // an unbound groom without skin and mesh
        CAssetGroom plain = MakeGroom();
        plain.skin = -1;
        plain.bindMesh = -1;
        plain.bindSubMesh = -1;
        plain.node = -1;
        plain.bakedTexture = -1;
        plain.groups[ 0 ].bindTriangles.clear();
        plain.groups[ 0 ].bindBarycentrics.clear();
        plain.groups[ 0 ].bindJoints.clear();
        plain.groups[ 0 ].bindWeights.clear();
        plain.groups[ 0 ].bindInfluences = 0;
        plain.groups[ 0 ].material = -1;
        CConversionReport plainReport;
        ANIMATION::CHairStrandsDefinition plainDefinition;
        ASSERT_TRUE( CHairConverter::ToDefinition( plain, GUCEF_NULL, plainDefinition, plainReport, "test" ) );
        ASSERT_TRUE( !plainDefinition.IsBound() && plainDefinition.GetContent().boneNames.empty() && plainDefinition.GetContent().nodeName.IsNULLOrEmpty() && plainDefinition.GetContent().bakedTexture.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair conversion: a groom that cannot be converted is refused by name: not valid, bind data without a mesh or a skin, a joint, mesh, node, material or texture that is not there" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.m_grooms.push_back( MakeGroom() );
        ANIMATION::CHairStrandsDefinition definition;
        {
            CAssetGroom groom = MakeGroom();
            groom.groups[ 0 ].points.pop_back();
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "the groom is not converted" ) );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.lods[ 1 ].geometryType = "ribbons";
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( report.HasFailures() );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.bindMesh = -1;
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "no bind mesh" ) );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.skin = -1;
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "skin -1" ) );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.groups[ 0 ].bindJoints[ 2 ] = 8;
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "joint 8" ) );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.bindMesh = 4;
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "bind mesh 4" ) );
            groom = MakeGroom();
            groom.bindSubMesh = 5;
            CConversionReport subReport;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, subReport, "test" ) );
            ASSERT_TRUE( 1 == CountItems( subReport, REPORTITEM_ERROR, "bind submesh 5" ) );
        }
        {
            CAssetGroom groom = MakeGroom();
            groom.node = 9;
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "node 9" ) );
            groom = MakeGroom();
            groom.groups[ 0 ].material = 7;
            CConversionReport materialReport;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, materialReport, "test" ) );
            ASSERT_TRUE( 1 == CountItems( materialReport, REPORTITEM_ERROR, "material 7" ) );
            groom = MakeGroom();
            groom.bakedTexture = 6;
            CConversionReport textureReport;
            ASSERT_FALSE( CHairConverter::ToDefinition( groom, &scene, definition, textureReport, "test" ) );
            ASSERT_TRUE( 1 == CountItems( textureReport, REPORTITEM_ERROR, "baked texture 6" ) );
        }
        {
            CConversionReport report;
            ASSERT_FALSE( CHairConverter::ToDefinition( scene, 3, definition, report, "test" ) );
            ASSERT_TRUE( report.HasFailures() );
        }
        ASSERT_TRUE( definition.GetContent().groups.empty() );                                         // never changed by a refusal
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth and hair: TakeArrays puts the arrays of a scene file over the facts of a sidecar and refuses a different number of weight maps or groups" )
    try
    {
        // the facts of a cloth without arrays, the arrays of a cloth without facts
        const CAssetCloth whole = MakeCloth();
        CAssetCloth facts = whole;
        facts.simPositions.clear(); facts.simNormals.clear(); facts.simTriangles.clear(); facts.simJoints.clear(); facts.simWeights.clear(); facts.renderToSim.clear();
        facts.weightMaps[ 0 ].values.clear(); facts.weightMaps[ 1 ].values.clear();
        CAssetCloth arrays;
        arrays.simPositions = whole.simPositions; arrays.simNormals = whole.simNormals; arrays.simTriangles = whole.simTriangles;
        arrays.simJoints = whole.simJoints; arrays.simWeights = whole.simWeights; arrays.renderToSim = whole.renderToSim;
        arrays.weightMaps.resize( 2 );
        arrays.weightMaps[ 0 ].values = whole.weightMaps[ 0 ].values;
        arrays.weightMaps[ 1 ].values = whole.weightMaps[ 1 ].values;
        ASSERT_TRUE( facts.TakeArrays( arrays ) );
        CORE::CString problem;
        ASSERT_TRUE( facts.IsValid( problem ) && "Skirt" == facts.name && 0 == facts.mesh && 0 == facts.skin && 3 == facts.parameters.size() );
        ASSERT_TRUE( facts.simPositions == whole.simPositions && facts.simJoints == whole.simJoints && facts.renderToSim == whole.renderToSim && facts.weightMaps[ 0 ].values == whole.weightMaps[ 0 ].values );
        CAssetCloth other = whole;
        other.weightMaps.pop_back();
        CAssetCloth untouched = whole;
        untouched.simPositions.clear();
        ASSERT_FALSE( untouched.TakeArrays( other ) );
        ASSERT_TRUE( untouched.simPositions.empty() );

        const CAssetGroom groomWhole = MakeGroom();
        CAssetGroom groomFacts = groomWhole;
        for ( size_t g=0; g<groomFacts.groups.size(); ++g )
        {
            CAssetGroomGroup& group = groomFacts.groups[ g ];
            group.strandFirstPoint.clear(); group.strandPointCount.clear(); group.rootUVs.clear(); group.guide.clear(); group.points.clear(); group.widths.clear();
            group.colours.clear(); group.bindTriangles.clear(); group.bindBarycentrics.clear(); group.bindJoints.clear(); group.bindWeights.clear();
        }
        CAssetGroom groomArrays;
        groomArrays.groups.resize( 2 );
        for ( size_t g=0; g<2; ++g )
        {
            const CAssetGroomGroup& from = groomWhole.groups[ g ];
            CAssetGroomGroup& to = groomArrays.groups[ g ];
            to.strandFirstPoint = from.strandFirstPoint; to.strandPointCount = from.strandPointCount; to.rootUVs = from.rootUVs; to.guide = from.guide; to.points = from.points;
            to.widths = from.widths; to.colours = from.colours; to.bindTriangles = from.bindTriangles; to.bindBarycentrics = from.bindBarycentrics; to.bindJoints = from.bindJoints; to.bindWeights = from.bindWeights;
        }
        ASSERT_TRUE( groomFacts.TakeArrays( groomArrays ) );
        ASSERT_TRUE( groomFacts.IsValid( problem ) && "Ponytail" == groomFacts.name && 2 == groomFacts.groups[ 0 ].bindInfluences && "Group0" == groomFacts.groups[ 0 ].name );
        ASSERT_TRUE( groomFacts.groups[ 0 ].points == groomWhole.groups[ 0 ].points && groomFacts.groups[ 1 ].strandFirstPoint == groomWhole.groups[ 1 ].strandFirstPoint && groomFacts.groups[ 0 ].bindJoints == groomWhole.groups[ 0 ].bindJoints );
        CAssetGroom fewer;
        fewer.groups.resize( 1 );
        CAssetGroom groomUntouched = groomWhole;
        ASSERT_FALSE( groomUntouched.TakeArrays( fewer ) );
        ASSERT_TRUE( groomUntouched.groups[ 0 ].points == groomWhole.groups[ 0 ].points );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hair conversion: the file is <name>.guphair.<codec>, text and binary codecs read back to the same definition and the same subsets, a missing or unknown codec is refused by name" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.m_grooms.push_back( MakeGroom() );
        CConversionReport report;
        ANIMATION::CHairStrandsDefinition definition;
        ASSERT_TRUE( CHairConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        CORE::CString problem;
        static const char* const fileNames[ 2 ] = { "ponytail.guphair.json", "ponytail.guphair.dnc" };
        for ( int f=0; f<2; ++f )
        {
            CORE::CDynamicBuffer bytes( 1024, true );
            ASSERT_TRUE( CHairConverter::ToFile( definition, bytes, report, "test", fileNames[ f ] ) && bytes.GetDataSize() > 0 );
            CORE::CDataNode tree;
            ASSERT_TRUE( CDataFileCodec::FromBuffer( bytes, fileNames[ f ], tree ) );
            ANIMATION::CHairStrandsDefinition read;
            ASSERT_TRUE( read.Deserialize( tree, problem ) );
            const ANIMATION::CHairStrandsDefinition::SContent& r = read.GetContent();
            const ANIMATION::CHairStrandsDefinition::SContent& w = definition.GetContent();
            ASSERT_TRUE( 2 == r.groups.size() && r.groups[ 0 ].points == w.groups[ 0 ].points && r.groups[ 0 ].bindJoints == w.groups[ 0 ].bindJoints && r.boneNames == w.boneNames && 2 == r.lods.size() );
            ASSERT_TRUE( r.groups[ 0 ].physics.GetAttributeValueOrChildValueByName( "enableSimulation" ).AsBool( false ) );
            ANIMATION::CHairStrandsDefinition::TUInt32Vector a, b;
            ASSERT_TRUE( definition.GetLodStrandPoints( 0, 2, 1, a ) && read.GetLodStrandPoints( 0, 2, 1, b ) && a == b );
            CORE::CDataNode written;
            ASSERT_TRUE( definition.Serialize( written ) && read.Serialize( tree ) );
            ASSERT_TRUE( written == tree );
        }
        CORE::CDynamicBuffer none( 1024, true );
        CConversionReport refused;
        ASSERT_FALSE( CHairConverter::ToFile( definition, none, refused, "test", "ponytail.guphair" ) );
        ASSERT_TRUE( refused.HasFailures() && 0 == none.GetDataSize() );
        CConversionReport unknown;
        ASSERT_FALSE( CHairConverter::ToFile( definition, none, unknown, "test", "ponytail.guphair.nosuchcodec" ) );
        ASSERT_TRUE( unknown.HasFailures() && 0 == none.GetDataSize() && 1 == CountItems( unknown, REPORTITEM_ERROR, "nosuchcodec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
