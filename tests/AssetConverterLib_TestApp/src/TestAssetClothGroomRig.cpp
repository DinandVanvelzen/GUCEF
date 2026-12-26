/*
 *  AssetConverterLib_TestApp: Tests of the cloth, groom and rig logic classes of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETCLOTH_H
#include "AssetConverterLib_CAssetCloth.h"
#define ASSETCONVERTERLIB_CASSETCLOTH_H
#endif /* ASSETCONVERTERLIB_CASSETCLOTH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGROOM_H
#include "AssetConverterLib_CAssetGroom.h"
#define ASSETCONVERTERLIB_CASSETGROOM_H
#endif /* ASSETCONVERTERLIB_CASSETGROOM_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#include "AssetConverterLib_CAssetRigLogic.h"
#define ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#endif /* ASSETCONVERTERLIB_CASSETRIGLOGIC_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetClothGroomRig.h"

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

/** +X right, +Z up, +Y forward, centimetres: a rotation of the axes of glTF (+X, +Y, -Z forward) */
MATH::CCoordinateSystem
MakeRotatedSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
}

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres; a mirror of the axes of glTF */
MATH::CCoordinateSystem
MakeMirroredSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

void
AddFloats( CAssetCloth::TFloatVector& list, Float32 a, Float32 b, Float32 c )
{
    list.push_back( a );
    list.push_back( b );
    list.push_back( c );
}

void
AddIndices( CAssetCloth::TUInt32Vector& list, UInt32 a, UInt32 b, UInt32 c )
{
    list.push_back( a );
    list.push_back( b );
    list.push_back( c );
}

/** A cloth of 4 simulation vertices (a quad of 2 triangles) skinned with 2 influences, 2D pattern, tethers, 2 weight maps and 3 parameters, direct mapping */
CAssetCloth
MakeDirectCloth( void )
{
    CAssetCloth cloth;
    cloth.name = "Skirt";
    cloth.source = CLOTHSOURCE_UNITY;
    cloth.mesh = 0;
    cloth.subMeshes.push_back( 0 );
    cloth.skin = 0;
    AddFloats( cloth.simPositions, 0.0f, 0.0f, 0.0f );
    AddFloats( cloth.simPositions, 100.0f, 0.0f, 0.0f );
    AddFloats( cloth.simPositions, 100.0f, 200.0f, 0.0f );
    AddFloats( cloth.simPositions, 0.0f, 200.0f, 300.0f );
    for ( UInt32 v=0; v<4; ++v )
        AddFloats( cloth.simNormals, 0.0f, 0.0f, 1.0f );
    cloth.simPatternPositions.push_back( 0.0f ); cloth.simPatternPositions.push_back( 0.0f );
    cloth.simPatternPositions.push_back( 100.0f ); cloth.simPatternPositions.push_back( 0.0f );
    cloth.simPatternPositions.push_back( 100.0f ); cloth.simPatternPositions.push_back( 200.0f );
    cloth.simPatternPositions.push_back( 0.0f ); cloth.simPatternPositions.push_back( 200.0f );
    AddIndices( cloth.simTriangles, 0, 1, 2 );
    AddIndices( cloth.simTriangles, 0, 2, 3 );
    AddIndices( cloth.simPatternTriangles, 0, 1, 2 );
    AddIndices( cloth.simPatternTriangles, 0, 2, 3 );
    for ( UInt32 v=0; v<4; ++v )
        cloth.simPatternToSim.push_back( v );
    cloth.simInfluencesPerVertex = 2;
    for ( UInt32 v=0; v<4; ++v )
    {
        cloth.simJoints.push_back( 1 ); cloth.simJoints.push_back( 2 );
        cloth.simWeights.push_back( 0.75f ); cloth.simWeights.push_back( 0.25f );
    }
    for ( UInt32 v=0; v<5; ++v )
        cloth.tetherStarts.push_back( v < 3 ? 0 : ( v - 2 ) );    // vertex 0 and 1 have none, vertex 2 and 3 one each
    cloth.tetherAnchors.push_back( 0 );
    cloth.tetherAnchors.push_back( 1 );
    cloth.tetherLengths.push_back( 223.6f );
    cloth.tetherLengths.push_back( 360.5f );
    cloth.mapping = CLOTHMAPPING_DIRECT;
    cloth.renderToSim.push_back( 0 ); cloth.renderToSim.push_back( 1 ); cloth.renderToSim.push_back( 2 );
    cloth.renderToSim.push_back( CAssetCloth::RenderKinematic ); cloth.renderToSim.push_back( 3 );
    CAssetClothWeightMap distance;
    distance.name = "MaxDistance";
    distance.values.push_back( 0.0f ); distance.values.push_back( 0.0f ); distance.values.push_back( 1.0f ); distance.values.push_back( 1.0f );
    cloth.weightMaps.push_back( distance );
    CAssetClothWeightMap backstop;
    backstop.name = "BackstopRadius";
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
    cloth.colliderNodes.push_back( 3 );
    cloth.extras.SetAttribute( "asset", "Nun_1" );
    return cloth;
}

/** The same simulation mesh with a proxy mapping of 2 render vertices with 2 entries each */
CAssetCloth
MakeProxyCloth( void )
{
    CAssetCloth cloth = MakeDirectCloth();
    cloth.mapping = CLOTHMAPPING_PROXY;
    cloth.renderToSim.clear();
    cloth.proxyInfluences = 2;
    for ( UInt32 v=0; v<2; ++v )
        for ( UInt32 k=0; k<2; ++k )
        {
            cloth.proxyTriangles.push_back( k );
            cloth.proxyData.push_back( 0.2f ); cloth.proxyData.push_back( 0.3f ); cloth.proxyData.push_back( 0.5f );
            cloth.proxyData.push_back( 1.5f );
            cloth.proxyData.push_back( 0.5f );
        }
    return cloth;
}

bool
HasClothMetadata( const CAssetCloth& cloth )
{
    return "Skirt" == cloth.name && CLOTHSOURCE_UNITY == cloth.source && 0 == cloth.mesh && 1 == cloth.subMeshes.size() && 0 == cloth.subMeshes[ 0 ] && 0 == cloth.skin &&
           2 == cloth.simInfluencesPerVertex && CLOTHMAPPING_DIRECT == cloth.mapping && 2 == cloth.weightMaps.size() &&
           "MaxDistance" == cloth.weightMaps[ 0 ].name && "BackstopRadius" == cloth.weightMaps[ 1 ].name && 3 == cloth.parameters.size() &&
           "MaxDistance" == cloth.parameters[ 0 ].name && Near( 5.0f, cloth.parameters[ 0 ].high ) && "MaxDistance" == cloth.parameters[ 0 ].weightMap && cloth.parameters[ 0 ].isDistance &&
           Near( 0.4f, cloth.parameters[ 1 ].low ) && !cloth.parameters[ 1 ].isDistance && "xpbd" == cloth.parameters[ 2 ].text &&
           2 == cloth.colliderNodes.size() && 2 == cloth.colliderNodes[ 0 ] && 3 == cloth.colliderNodes[ 1 ] &&
           "Nun_1" == cloth.extras.GetAttributeValueOrChildValueByName( "asset" ).AsString();
}

/** A groom of 2 groups: group 0 with 3 strands of 3, 2 and 4 points (the second a guide), group 1 with 2 strands of 2 points, 2 levels (strands, cards) */
CAssetGroom
MakeGroom( void )
{
    CAssetGroom groom;
    groom.name = "Hair_Ponytail";
    groom.skin = 0;
    groom.node = 1;
    groom.bindMesh = 0;
    groom.bindSubMesh = 0;
    groom.bakedTexture = 2;
    groom.bakedTextureMinLod = 3;
    groom.basisType = "BezierBasis";
    groom.curveType = "VariableOrder";
    groom.extras.SetAttribute( "asset", "GM_Ponytail" );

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
        a.bindTriangles.push_back( s );
        a.bindBarycentrics.push_back( 0.2f ); a.bindBarycentrics.push_back( 0.3f ); a.bindBarycentrics.push_back( 0.5f );
        a.bindJoints.push_back( 1 ); a.bindJoints.push_back( 2 );
        a.bindWeights.push_back( 0.6f ); a.bindWeights.push_back( 0.4f );
    }
    a.physics.SetAttribute( "enableSimulation", false );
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
    strands.curveDecimation = 0.7f;
    strands.vertexDecimation = 0.9f;
    strands.thicknessScale = 1.1f;
    strands.groupMeshes.push_back( -1 ); strands.groupMeshes.push_back( -1 );
    groom.lods.push_back( strands );
    CAssetGroomLod cards;
    cards.screenSize = 0.25f;
    cards.geometryType = CAssetGroomLod::GeometryCards;
    cards.angularThreshold = 2.0f;
    cards.visible = false;
    cards.groupMeshes.push_back( 1 ); cards.groupMeshes.push_back( 2 );
    groom.lods.push_back( cards );
    return groom;
}

bool
HasGroomMetadata( const CAssetGroom& groom )
{
    if ( "Hair_Ponytail" != groom.name || 0 != groom.skin || 1 != groom.node || 0 != groom.bindMesh || 0 != groom.bindSubMesh || 2 != groom.bakedTexture || 3 != groom.bakedTextureMinLod ||
         "BezierBasis" != groom.basisType || "VariableOrder" != groom.curveType || 2 != groom.groups.size() || 2 != groom.lods.size() ||
         "GM_Ponytail" != groom.extras.GetAttributeValueOrChildValueByName( "asset" ).AsString() )
        return false;
    const CAssetGroomGroup& a = groom.groups[ 0 ];
    if ( "Group0" != a.name || 1 != a.material || !Near( 0.000125f, a.width, 1e-9f ) || !a.widthOverride || !Near( 0.8f, a.rootScale ) || !Near( 0.4f, a.tipScale ) ||
         !Near( 0.5f, a.shadowDensity ) || 2 != a.bindInfluences ||
         a.physics.GetAttributeValueOrChildValueByName( "enableSimulation" ).AsBool( true ) || !a.interpolation.GetAttributeValueOrChildValueByName( "globalInterpolation" ).AsBool( false ) )
        return false;
    const CAssetGroomGroup& b = groom.groups[ 1 ];
    if ( "Group1" != b.name || -1 != b.material || !Near( 1.0f, b.rootScale ) || !Near( 1.0f, b.shadowDensity ) || b.widthOverride || 0 != b.bindInfluences )
        return false;
    const CAssetGroomLod& strands = groom.lods[ 0 ];
    const CAssetGroomLod& cards = groom.lods[ 1 ];
    return Near( 0.7f, strands.curveDecimation ) && Near( 0.9f, strands.vertexDecimation ) && Near( 1.1f, strands.thicknessScale ) && strands.visible && "strands" == strands.geometryType &&
           2 == strands.groupMeshes.size() && -1 == strands.groupMeshes[ 0 ] && -1 == strands.groupMeshes[ 1 ] &&
           Near( 0.25f, cards.screenSize ) && "cards" == cards.geometryType && Near( 2.0f, cards.angularThreshold ) && !cards.visible && 2 == cards.groupMeshes.size() && 1 == cards.groupMeshes[ 0 ] && 2 == cards.groupMeshes[ 1 ];
}

/** A rig of 3 joints (2 in the skin), 2 gui controls, 3 raw controls, 2 blend shapes, 1 animated map, 1 PSD and a joint group over joint 0 and 1 */
CAssetRigLogic
MakeRigLogic( void )
{
    CAssetRigLogic rig;
    rig.name = "FaceRig";
    rig.skin = 0;
    rig.lodCount = 2;
    rig.guiControls.push_back( "CTRL_expressions_browDown" ); rig.guiControls.push_back( "CTRL_expressions_jawOpen" );
    rig.rawControls.push_back( "browDownL" ); rig.rawControls.push_back( "browDownR" ); rig.rawControls.push_back( "jawOpen" );
    rig.blendShapes.push_back( "head_lod0_mesh__brow_down_l" ); rig.blendShapes.push_back( "head_lod0_mesh__jaw_open" );
    rig.animatedMaps.push_back( "head_wm1_msk" );
    rig.jointOfOutput.push_back( 4 ); rig.jointOfOutput.push_back( 5 ); rig.jointOfOutput.push_back( CAssetRigLogic::NoJoint );
    AddFloats( rig.neutralTranslations, 0.0f, 0.0f, 0.0f );
    AddFloats( rig.neutralTranslations, 100.0f, 200.0f, 300.0f );
    AddFloats( rig.neutralTranslations, 1.0f, 1.0f, 1.0f );
    AddFloats( rig.neutralRotations, 0.0f, 0.0f, 0.0f );
    AddFloats( rig.neutralRotations, 0.0f, 0.0f, 90.0f );
    AddFloats( rig.neutralRotations, 0.0f, 0.0f, 0.0f );

    rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 0 ); rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 1 ); rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    rig.rawToAnimatedMaps.inputs.push_back( 2 ); rig.rawToAnimatedMaps.outputs.push_back( 0 );
    rig.rawToAnimatedMaps.from.push_back( 0.0f ); rig.rawToAnimatedMaps.to.push_back( 1.0f ); rig.rawToAnimatedMaps.slope.push_back( 0.5f ); rig.rawToAnimatedMaps.cut.push_back( 0.25f );
    rig.psdCount = 1;
    rig.psdRows.push_back( 0 ); rig.psdColumns.push_back( 1 ); rig.psdValues.push_back( 0.75f );
    rig.jointRows = 27;
    rig.jointColumns = 4;
    CAssetRigLogic::SJointGroup group;
    group.lods.push_back( 0 ); group.lods.push_back( 1 );
    group.inputs.push_back( 0 ); group.inputs.push_back( 3 );
    for ( UInt32 o=0; o<6; ++o )
        group.outputs.push_back( (UInt16) o );
    for ( UInt32 o=0; o<6; ++o )
    {
        group.values.push_back( (Float32) ( o + 1 ) );
        group.values.push_back( (Float32) ( 10 * ( o + 1 ) ) );
    }
    group.joints.push_back( 0 );
    rig.jointGroups.push_back( group );
    CAssetRigLogic::SJointGroup second;
    second.lods.push_back( 0 );
    second.inputs.push_back( 2 );
    second.outputs.push_back( 9 );
    second.values.push_back( 2.5f );
    second.joints.push_back( 1 );
    rig.jointGroups.push_back( second );
    rig.blendShapeLods.push_back( 2 ); rig.blendShapeLods.push_back( 0 );
    rig.blendShapeInputs.push_back( 0 ); rig.blendShapeInputs.push_back( 2 );
    rig.blendShapeOutputs.push_back( 0 ); rig.blendShapeOutputs.push_back( 1 );
    rig.animatedMapLods.push_back( 1 );
    rig.blendShapeToMorph.push_back( 0 ); rig.blendShapeToMorph.push_back( -1 );
    rig.solvers.SetAttribute( "rbfSolverCount", 2 );
    return rig;
}

bool
HasRigMetadata( const CAssetRigLogic& rig )
{
    return "FaceRig" == rig.name && 0 == rig.skin && 2 == rig.lodCount && 2 == rig.guiControls.size() && "CTRL_expressions_jawOpen" == rig.guiControls[ 1 ] &&
           3 == rig.rawControls.size() && "jawOpen" == rig.rawControls[ 2 ] && 2 == rig.blendShapes.size() && 1 == rig.animatedMaps.size() && "head_wm1_msk" == rig.animatedMaps[ 0 ] &&
           3 == rig.jointOfOutput.size() && 4 == rig.jointOfOutput[ 0 ] && CAssetRigLogic::NoJoint == rig.jointOfOutput[ 2 ] &&
           1 == rig.psdCount && 27 == rig.jointRows && 4 == rig.jointColumns && 2 == rig.jointGroups.size() && 2 == rig.blendShapeToMorph.size() && 0 == rig.blendShapeToMorph[ 0 ] && -1 == rig.blendShapeToMorph[ 1 ] &&
           2 == rig.solvers.GetAttributeValueOrChildValueByName( "rbfSolverCount" ).AsInt32( 0 ) && !rig.neutralRotationsAreQuaternions && "XYZ" == rig.rotationOrder;
}

/** The conversion of MakeRotatedSystem() to glTF as a column-major matrix: x stays, y goes to -z, z goes to y */
void
GetRotationAxes( Float32 p[ 9 ] )
{
    const Float32 values[ 9 ] = { 1.0f, 0.0f, 0.0f,   0.0f, 0.0f, -1.0f,   0.0f, 1.0f, 0.0f };
    for ( UInt32 i=0; i<9; ++i )
        p[ i ] = values[ i ];
}

CAssetSubMesh
MakeTriangleSubMesh( void )
{
    CAssetSubMesh subMesh;
    subMesh.m_positions.push_back( 0.0f ); subMesh.m_positions.push_back( 0.0f ); subMesh.m_positions.push_back( 0.0f );
    subMesh.m_positions.push_back( 100.0f ); subMesh.m_positions.push_back( 0.0f ); subMesh.m_positions.push_back( 0.0f );
    subMesh.m_positions.push_back( 0.0f ); subMesh.m_positions.push_back( 100.0f ); subMesh.m_positions.push_back( 0.0f );
    subMesh.m_indices.push_back( 0 ); subMesh.m_indices.push_back( 1 ); subMesh.m_indices.push_back( 2 );
    return subMesh;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetClothGroomRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: a new cloth, groom and rig logic are empty and their enums have names" )
    try
    {
        CAssetCloth cloth;
        CORE::CString problem;
        ASSERT_TRUE( cloth.IsValid( problem ) && 0 == cloth.GetSimVertexCount() && 0 == cloth.GetRenderVertexCount() && -1 == cloth.mesh && -1 == cloth.skin );
        CAssetGroom groom;
        ASSERT_FALSE( groom.IsValid( problem ) );     // a groom has at least one group
        ASSERT_TRUE( -1 == groom.skin && -1 == groom.node && -1 == groom.bindMesh && 0 == groom.GetStrandCount() );
        CAssetRigLogic rig;
        ASSERT_TRUE( rig.IsValid( problem ) && 0 == rig.GetJointCount() && "XYZ" == rig.rotationOrder );
        TClothSource source = CLOTHSOURCE_CHAOS;
        TClothMapping mapping = CLOTHMAPPING_DIRECT;
        ASSERT_TRUE( FromString( "unity", source ) && CLOTHSOURCE_UNITY == source && "unity" == ToString( source ) );
        ASSERT_TRUE( FromString( "proxy", mapping ) && CLOTHMAPPING_PROXY == mapping && "proxy" == ToString( mapping ) );
        ASSERT_FALSE( FromString( "other", source ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: a direct and a proxy mapped cloth are valid and count their vertices" )
    try
    {
        CORE::CString problem;
        const CAssetCloth direct = MakeDirectCloth();
        ASSERT_TRUE( direct.IsValid( problem ) );
        ASSERT_TRUE( 4 == direct.GetSimVertexCount() && 4 == direct.GetPatternVertexCount() && 5 == direct.GetRenderVertexCount() );
        ASSERT_TRUE( 1 == direct.FindWeightMap( "BackstopRadius" ) && -1 == direct.FindWeightMap( "Other" ) && 2 == direct.FindParameter( "Solver" ) && -1 == direct.FindParameter( "Other" ) );
        const CAssetCloth proxy = MakeProxyCloth();
        ASSERT_TRUE( proxy.IsValid( problem ) );
        ASSERT_TRUE( 2 == proxy.GetRenderVertexCount() && 20 == proxy.proxyData.size() && 4 == proxy.proxyTriangles.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: every size rule of IsValid fails for a cloth that breaks it and says which" )
    try
    {
        CORE::CString problem;
        CAssetCloth cloth = MakeDirectCloth();
        cloth.simPositions.push_back( 1.0f );
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "simPositions" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.simNormals.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "simNormals" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.simTriangles[ 2 ] = 4;
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "simTriangles" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.simPatternToSim.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "simPatternToSim" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.simWeights.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "simJoints" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.tetherStarts[ 4 ] = 1;
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "tetherStarts" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.tetherLengths.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "tetherLengths" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.renderToSim[ 1 ] = 4;
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "renderToSim" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.weightMaps[ 1 ].values.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "weight map" ) >= 0 );

        cloth = MakeDirectCloth();
        cloth.parameters[ 0 ].weightMap = "Missing";
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "Missing" ) >= 0 );

        // the proxy data is 5 floats per influence per render vertex
        cloth = MakeProxyCloth();
        cloth.proxyData.pop_back();
        ASSERT_FALSE( cloth.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "proxyData" ) >= 0 );
        cloth = MakeProxyCloth();
        cloth.proxyTriangles[ 0 ] = 2;                  // the simulation mesh has 2 triangles
        ASSERT_FALSE( cloth.IsValid( problem ) );
        cloth = MakeProxyCloth();
        cloth.renderToSim.push_back( 0 );
        ASSERT_FALSE( cloth.IsValid( problem ) );
        cloth = MakeDirectCloth();
        cloth.proxyTriangles.push_back( 0 );
        ASSERT_FALSE( cloth.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: the weight maps, parameters and scalars survive Serialize and Deserialize, also through the JSON text; the arrays are not in the node" )
    try
    {
        const CAssetCloth cloth = MakeDirectCloth();
        CORE::CDataNode node( "cloth", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( cloth.Serialize( node ) );
        ASSERT_TRUE( 4 == node.GetAttributeValueOrChildValueByName( "simVertexCount" ).AsUInt32( 0 ) && 5 == node.GetAttributeValueOrChildValueByName( "renderVertexCount" ).AsUInt32( 0 ) );
        ASSERT_TRUE( GUCEF_NULL == node.FindChild( "simPositions" ) && GUCEF_NULL == node.FindChild( "renderToSim" ) );
        CAssetCloth back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasClothMetadata( back ) );
        ASSERT_TRUE( back.simPositions.empty() && back.renderToSim.empty() && back.weightMaps[ 0 ].values.empty() );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetCloth fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasClothMetadata( fromText ) );

        // a proxy cloth keeps its influences
        const CAssetCloth proxy = MakeProxyCloth();
        CORE::CDataNode proxyNode( "cloth", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( proxy.Serialize( proxyNode ) );
        CAssetCloth proxyBack;
        ASSERT_TRUE( proxyBack.Deserialize( proxyNode ) );
        ASSERT_TRUE( CLOTHMAPPING_PROXY == proxyBack.mapping && 2 == proxyBack.proxyInfluences );

        // the weight map and the parameter alone
        CORE::CDataNode mapNode( "map", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( cloth.weightMaps[ 0 ].Serialize( mapNode ) && 4 == mapNode.GetAttributeValueOrChildValueByName( "count" ).AsUInt32( 0 ) );
        CORE::CDataNode plainParameter( "parameter", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CAssetClothParameter().Serialize( plainParameter ) && 1 == plainParameter.GetAttCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Groom: a groom of 2 groups is valid and counts strands and points" )
    try
    {
        CORE::CString problem;
        const CAssetGroom groom = MakeGroom();
        ASSERT_TRUE( groom.IsValid( problem ) );
        ASSERT_TRUE( 5 == groom.GetStrandCount() && 13 == groom.GetPointCount() && 9 == groom.groups[ 0 ].GetPointCount() && 4 == groom.groups[ 1 ].GetPointCount() );
        ASSERT_TRUE( groom.groups[ 0 ].IsGuide( 1 ) && !groom.groups[ 0 ].IsGuide( 0 ) && !groom.groups[ 1 ].IsGuide( 0 ) && !groom.groups[ 0 ].IsGuide( 7 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Groom: every size rule of IsValid fails for a groom that breaks it and says which" )
    try
    {
        CORE::CString problem;
        CAssetGroom groom = MakeGroom();
        groom.groups[ 0 ].strandPointCount[ 2 ] = 5;            // the last strand ends beyond the points
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "strand 2" ) >= 0 && problem.HasSubstr( "Group0" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].strandPointCount.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "strandPointCount" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 1 ].points.push_back( 1.0f );
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "points" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].widths.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "widths" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].colours.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "colours" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].rootUVs.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "rootUVs" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].guide.push_back( 0 );
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "guide" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].bindBarycentrics.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "bindBarycentrics" ) >= 0 );

        groom = MakeGroom();
        groom.groups[ 0 ].bindWeights.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "bindJoints" ) >= 0 );

        // a level has one mesh entry per group, and a known geometry type
        groom = MakeGroom();
        groom.lods[ 1 ].groupMeshes.pop_back();
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "groupMeshes" ) >= 0 );
        groom = MakeGroom();
        groom.lods[ 0 ].geometryType = "ribbons";
        ASSERT_FALSE( groom.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "ribbons" ) >= 0 );

        // an unbound groom without per strand optionals is valid
        groom = MakeGroom();
        groom.groups[ 1 ].rootUVs.clear();
        groom.groups[ 0 ].bindTriangles.clear();
        groom.groups[ 0 ].bindBarycentrics.clear();
        groom.groups[ 0 ].bindJoints.clear();
        groom.groups[ 0 ].bindWeights.clear();
        ASSERT_TRUE( groom.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Groom: the groups, levels and settings survive Serialize and Deserialize, also through the JSON text; the arrays are not in the node" )
    try
    {
        const CAssetGroom groom = MakeGroom();
        CORE::CDataNode node( "groom", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( groom.Serialize( node ) );
        ASSERT_TRUE( 5 == node.GetAttributeValueOrChildValueByName( "strandCount" ).AsUInt32( 0 ) && 13 == node.GetAttributeValueOrChildValueByName( "pointCount" ).AsUInt32( 0 ) );
        CAssetGroom back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasGroomMetadata( back ) );
        ASSERT_TRUE( back.groups[ 0 ].points.empty() && back.groups[ 0 ].strandFirstPoint.empty() );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetGroom fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasGroomMetadata( fromText ) );

        // a level with the defaults writes the geometry type only
        CAssetGroomLod plain;
        CORE::CDataNode plainNode( "lod", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) && 1 == plainNode.GetAttCount() && !plainNode.HasChildren() );
        CAssetGroomLod plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) && plainBack.visible && Near( 1.0f, plainBack.screenSize ) && "strands" == plainBack.geometryType );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: a rig is valid, and every size and index rule of IsValid fails for a rig that breaks it" )
    try
    {
        CORE::CString problem;
        CAssetRigLogic rig = MakeRigLogic();
        ASSERT_TRUE( rig.IsValid( problem ) );
        ASSERT_TRUE( 3 == rig.GetJointCount() );

        rig = MakeRigLogic();
        rig.guiToRaw.cut.pop_back();
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "conditional" ) >= 0 );

        rig = MakeRigLogic();
        rig.guiToRaw.outputs[ 0 ] = 3;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "guiToRaw" ) >= 0 );

        rig = MakeRigLogic();
        rig.rawToAnimatedMaps.outputs[ 0 ] = 1;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "rawToAnimatedMaps" ) >= 0 );

        rig = MakeRigLogic();
        rig.psdValues.push_back( 1.0f );
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "psd" ) >= 0 );

        rig = MakeRigLogic();
        rig.neutralTranslations.pop_back();
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "neutralTranslations" ) >= 0 );

        rig = MakeRigLogic();
        rig.neutralRotationsAreQuaternions = true;       // 4 per joint expected now
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "neutralRotations" ) >= 0 );

        rig = MakeRigLogic();
        rig.jointRows = 26;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "jointRows" ) >= 0 );

        rig = MakeRigLogic();
        rig.jointGroups[ 0 ].values.pop_back();
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "joint group 0" ) >= 0 );

        rig = MakeRigLogic();
        rig.jointGroups[ 1 ].inputs[ 0 ] = 4;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "joint group 1" ) >= 0 );

        rig = MakeRigLogic();
        rig.jointGroups[ 1 ].joints[ 0 ] = 3;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "joint 3" ) >= 0 );

        rig = MakeRigLogic();
        rig.blendShapeInputs.pop_back();
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "blend shapes" ) >= 0 );

        rig = MakeRigLogic();
        rig.blendShapeOutputs[ 1 ] = 2;
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "blend shapes" ) >= 0 );

        rig = MakeRigLogic();
        rig.blendShapeToMorph.push_back( 0 );
        ASSERT_FALSE( rig.IsValid( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "blendShapeToMorph" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: the names, indices and solver data survive Serialize and Deserialize, also through the JSON text" )
    try
    {
        const CAssetRigLogic rig = MakeRigLogic();
        CORE::CDataNode node( "rigLogic", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( rig.Serialize( node ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "jointGroupCount" ).AsUInt32( 0 ) && 2 == node.GetAttributeValueOrChildValueByName( "guiToRawCount" ).AsUInt32( 0 ) );
        CAssetRigLogic back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasRigMetadata( back ) );
        ASSERT_TRUE( back.jointGroups[ 0 ].values.empty() && back.neutralTranslations.empty() && back.psdValues.empty() );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetRigLogic fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasRigMetadata( fromText ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: the neutral rotation of a joint is a quaternion whether it is stored as Euler angles or as a quaternion" )
    try
    {
        CAssetRigLogic rig = MakeRigLogic();
        Float32 q[ 4 ];
        ASSERT_TRUE( rig.GetNeutralRotation( 1, q ) );
        ASSERT_TRUE( Near( 0.0f, q[ 0 ] ) && Near( 0.0f, q[ 1 ] ) && Near( 0.70710678f, q[ 2 ] ) && Near( 0.70710678f, q[ 3 ] ) );
        ASSERT_FALSE( rig.GetNeutralRotation( 3, q ) );

        // two rotations about different axes: X applies first, so the result is Rz * Rx
        rig.neutralRotations[ 3 ] = 90.0f; rig.neutralRotations[ 4 ] = 0.0f; rig.neutralRotations[ 5 ] = 90.0f;
        ASSERT_TRUE( rig.GetNeutralRotation( 1, q ) );
        ASSERT_TRUE( Near( 0.5f, q[ 0 ] ) && Near( 0.5f, q[ 1 ] ) && Near( 0.5f, q[ 2 ] ) && Near( 0.5f, q[ 3 ] ) );
        rig.rotationOrder = "ZYX";
        ASSERT_TRUE( rig.GetNeutralRotation( 1, q ) );
        ASSERT_TRUE( Near( 0.5f, q[ 0 ] ) && Near( -0.5f, q[ 1 ] ) && Near( 0.5f, q[ 2 ] ) && Near( 0.5f, q[ 3 ] ) );

        // stored as quaternions
        CAssetRigLogic stored;
        stored.jointOfOutput.push_back( 0 );
        stored.neutralRotationsAreQuaternions = true;
        stored.neutralRotations.push_back( 0.1f ); stored.neutralRotations.push_back( 0.2f ); stored.neutralRotations.push_back( 0.3f ); stored.neutralRotations.push_back( 0.9f );
        ASSERT_TRUE( stored.GetNeutralRotation( 0, q ) && Near( 0.2f, q[ 1 ] ) && Near( 0.9f, q[ 3 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: ConvertSpace keeps Euler neutral rotations in the axes of the DNA, GetNeutralRotation gives the converted rotation exactly and SetNeutralRotation inverts it" )
    try
    {
        // one joint with the neutral angles ( 10, 20, 30 ) about X, Y and Z: more than one axis, so the angles cannot be recombined linearly
        CAssetRigLogic rig;
        rig.jointOfOutput.push_back( 0 );
        AddFloats( rig.neutralTranslations, 0.0f, 0.0f, 0.0f );
        AddFloats( rig.neutralRotations, 10.0f, 20.0f, 30.0f );
        Float32 q[ 4 ];
        ASSERT_TRUE( rig.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( 0.0381346f, q[ 0 ] ) && Near( 0.1893079f, q[ 1 ] ) && Near( 0.2392983f, q[ 2 ] ) && Near( 0.9515485f, q[ 3 ] ) );

        // swap y and z (determinant -1): the rotation P R P^T has the vector part ( -x, -z, -y )
        const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
        ASSERT_TRUE( rig.ConvertSpace( swap, 1.0f, -1.0f ) );
        ASSERT_TRUE( !rig.neutralRotationsAreQuaternions && 3 == rig.neutralRotations.size() && Near( 10.0f, rig.neutralRotations[ 0 ] ) && Near( 20.0f, rig.neutralRotations[ 1 ] ) && Near( 30.0f, rig.neutralRotations[ 2 ] ) );
        ASSERT_TRUE( rig.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( -0.0381346f, q[ 0 ] ) && Near( -0.2392983f, q[ 1 ] ) && Near( -0.1893079f, q[ 2 ] ) && Near( 0.9515485f, q[ 3 ] ) );

        // a second conversion, a turn of 30 degrees about z, composes with the first
        const Float32 turn[ 9 ] = { 0.86602540f, 0.5f, 0.0f,   -0.5f, 0.86602540f, 0.0f,   0.0f, 0.0f, 1.0f };
        ASSERT_TRUE( rig.ConvertSpace( turn, 1.0f, 1.0f ) );
        ASSERT_TRUE( rig.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( 0.0866237f, q[ 0 ] ) && Near( -0.2263057f, q[ 1 ] ) && Near( -0.1893079f, q[ 2 ] ) && Near( 0.9515485f, q[ 3 ] ) );

        // the other way: a rotation of the scene gives the Euler angles that make it, and a rotation that the angles cannot hold exactly is held to float precision
        const Float32 wanted[ 4 ] = { 0.18257419f, 0.36514837f, 0.54772256f, 0.73029674f };
        ASSERT_TRUE( rig.SetNeutralRotation( 0, wanted ) && rig.GetNeutralRotation( 0, q ) );
        const Float32 sign = q[ 3 ] * wanted[ 3 ] < 0.0f ? -1.0f : 1.0f;
        ASSERT_TRUE( Near( wanted[ 0 ], sign * q[ 0 ], 2.0e-6f ) && Near( wanted[ 1 ], sign * q[ 1 ], 2.0e-6f ) && Near( wanted[ 2 ], sign * q[ 2 ], 2.0e-6f ) && Near( wanted[ 3 ], sign * q[ 3 ], 2.0e-6f ) );
        ASSERT_FALSE( rig.SetNeutralRotation( 1, wanted ) );

        // the sequence and the signs of the DNA: ZYX with y reversed, angles ( 30, 45, 60 ), then the swap
        CAssetRigLogic signs;
        signs.jointOfOutput.push_back( 0 );
        AddFloats( signs.neutralTranslations, 0.0f, 0.0f, 0.0f );
        AddFloats( signs.neutralRotations, 30.0f, 45.0f, 60.0f );
        signs.rotationOrder = "ZYX";
        AddFloats( signs.rotationSigns, 1.0f, -1.0f, 1.0f );
        ASSERT_TRUE( signs.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( 0.0222600f, q[ 0 ] ) && Near( -0.4396797f, q[ 1 ] ) && Near( 0.3604234f, q[ 2 ] ) && Near( 0.8223632f, q[ 3 ] ) );
        ASSERT_TRUE( signs.ConvertSpace( swap, 1.0f, -1.0f ) && signs.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( -0.0222600f, q[ 0 ] ) && Near( -0.3604234f, q[ 1 ] ) && Near( 0.4396797f, q[ 2 ] ) && Near( 0.8223632f, q[ 3 ] ) );

        // quaternion neutral rotations are converted: the vector part times the determinant and P
        CAssetRigLogic stored;
        stored.jointOfOutput.push_back( 0 );
        stored.neutralRotationsAreQuaternions = true;
        AddFloats( stored.neutralTranslations, 0.0f, 0.0f, 0.0f );
        stored.neutralRotations.push_back( 0.1f ); stored.neutralRotations.push_back( 0.2f ); stored.neutralRotations.push_back( 0.3f ); stored.neutralRotations.push_back( 0.9f );
        ASSERT_TRUE( stored.ConvertSpace( swap, 1.0f, -1.0f ) && stored.GetNeutralRotation( 0, q ) );
        ASSERT_TRUE( Near( -0.1f, q[ 0 ] ) && Near( -0.3f, q[ 1 ] ) && Near( -0.2f, q[ 2 ] ) && Near( 0.9f, q[ 3 ] ) );

        // a P that is not orthogonal has no form for rotations: they stay and the rig says so
        CAssetRigLogic stretched;
        stretched.jointOfOutput.push_back( 0 );
        AddFloats( stretched.neutralTranslations, 1.0f, 1.0f, 1.0f );
        AddFloats( stretched.neutralRotations, 10.0f, 20.0f, 30.0f );
        const Float32 stretch[ 9 ] = { 2, 0, 0,  0, 1, 0,  0, 0, 1 };
        ASSERT_FALSE( stretched.ConvertSpace( stretch, 1.0f, 1.0f ) );
        ASSERT_TRUE( stretched.quaternionSpace.empty() && Near( 2.0f, stretched.neutralTranslations[ 0 ] ) && Near( 10.0f, stretched.neutralRotations[ 0 ] ) );
        ASSERT_TRUE( stretched.extras.GetAttributeValueOrChildValueByName( "spaceConversionIncomplete" ).AsBool( false ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the summary counts cloths, grooms with their strands and rig logics and writes them only when present" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        CAssetSceneSummary none;
        none.Compute( scene );
        CORE::CDataNode noneNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( none.Serialize( noneNode ) );
        ASSERT_FALSE( noneNode.IsAttribute( "cloths" ) || noneNode.IsAttribute( "grooms" ) || noneNode.IsAttribute( "groomStrands" ) || noneNode.IsAttribute( "rigLogics" ) );

        scene.m_cloths.push_back( MakeDirectCloth() );
        scene.m_grooms.push_back( MakeGroom() );
        scene.m_grooms.push_back( MakeGroom() );
        scene.m_rigLogics.push_back( MakeRigLogic() );
        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 1 == summary.clothCount && 2 == summary.groomCount && 10 == summary.groomStrandCount && 1 == summary.rigLogicCount );
        CORE::CDataNode node( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( summary.Serialize( node ) );
        ASSERT_TRUE( 1 == node.GetAttributeValueOrChildValueByName( "cloths" ).AsUInt32( 0 ) && 2 == node.GetAttributeValueOrChildValueByName( "grooms" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 10 == node.GetAttributeValueOrChildValueByName( "groomStrands" ).AsUInt32( 0 ) && 1 == node.GetAttributeValueOrChildValueByName( "rigLogics" ).AsUInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the normaliser converts a Z-up centimetre scene to Y-up metres, keeps the winding of a rotation and leaves root UVs and barycentrics" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeRotatedSystem();
        scene.AddNode( "Root" );
        CAssetMesh mesh;
        mesh.subMeshes.push_back( MakeTriangleSubMesh() );
        scene.m_meshes.push_back( mesh );
        scene.m_cloths.push_back( MakeProxyCloth() );
        scene.m_grooms.push_back( MakeGroom() );
        scene.m_rigLogics.push_back( MakeRigLogic() );
        CConversionReport report;
        report.SelectAsset( "cloth.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        // x stays, y goes to -z, z goes to y: (100, 200, 300) cm is (1, 3, -2) m; the mesh triangle keeps its winding
        const CAssetCloth& cloth = scene.m_cloths[ 0 ];
        ASSERT_TRUE( Near( 1.0f, cloth.simPositions[ 3 ] ) && Near( 0.0f, cloth.simPositions[ 4 ] ) && Near( 0.0f, cloth.simPositions[ 5 ] ) );
        ASSERT_TRUE( Near( 1.0f, cloth.simPositions[ 6 ] ) && Near( 0.0f, cloth.simPositions[ 7 ] ) && Near( -2.0f, cloth.simPositions[ 8 ] ) );
        ASSERT_TRUE( Near( 0.0f, cloth.simPositions[ 9 ] ) && Near( 3.0f, cloth.simPositions[ 10 ] ) && Near( -2.0f, cloth.simPositions[ 11 ] ) );
        ASSERT_TRUE( Near( 0.0f, cloth.simNormals[ 0 ] ) && Near( 1.0f, cloth.simNormals[ 1 ] ) && Near( 0.0f, cloth.simNormals[ 2 ] ) );
        ASSERT_TRUE( 0 == cloth.simTriangles[ 0 ] && 1 == cloth.simTriangles[ 1 ] && 2 == cloth.simTriangles[ 2 ] && 2 == cloth.simTriangles[ 4 ] && 3 == cloth.simTriangles[ 5 ] );
        ASSERT_TRUE( 1 == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices[ 1 ] && 2 == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices[ 2 ] );
        ASSERT_TRUE( Near( 1.0f, cloth.simPatternPositions[ 2 ] ) && Near( 2.0f, cloth.simPatternPositions[ 5 ] ) );
        ASSERT_TRUE( Near( 2.236f, cloth.tetherLengths[ 0 ] ) && Near( 3.605f, cloth.tetherLengths[ 1 ] ) );
        ASSERT_TRUE( Near( 0.015f, cloth.proxyData[ 3 ], 1e-5f ) && Near( 0.3f, cloth.proxyData[ 1 ] ) && Near( 0.5f, cloth.proxyData[ 2 ] ) && Near( 0.5f, cloth.proxyData[ 4 ] ) );
        ASSERT_TRUE( Near( 0.05f, cloth.parameters[ 0 ].high, 1e-5f ) && Near( 0.4f, cloth.parameters[ 1 ].low ) );        // a distance scales, damping does not
        ASSERT_TRUE( Near( 0.75f, cloth.simWeights[ 0 ] ) && Near( 1.0f, cloth.weightMaps[ 0 ].values[ 2 ] ) );

        // hair: the points and widths scale and swizzle, the root UVs and the barycentrics stay
        const CAssetGroomGroup& group = scene.m_grooms[ 0 ].groups[ 0 ];
        ASSERT_TRUE( Near( 0.0f, group.points[ 3 ] ) && Near( 0.01f, group.points[ 4 ], 1e-6f ) && Near( -0.01f, group.points[ 5 ], 1e-6f ) );
        ASSERT_TRUE( Near( 0.00001f, group.widths[ 0 ], 1e-9f ) && Near( 0.00000125f, group.width, 1e-10f ) );
        ASSERT_TRUE( Near( 0.1f, group.rootUVs[ 2 ] ) && Near( 0.2f, group.rootUVs[ 3 ] ) && Near( 0.3f, group.bindBarycentrics[ 1 ] ) && Near( 0.6f, group.bindWeights[ 0 ] ) );
        ASSERT_TRUE( Near( 0.8f, group.rootScale ) && Near( 0.5f, group.shadowDensity ) );

        // the rig: the neutral translations scale and swizzle, the Euler rotations stay in the axes of the DNA and make the quaternion of the new axes
        const CAssetRigLogic& rig = scene.m_rigLogics[ 0 ];
        ASSERT_TRUE( Near( 1.0f, rig.neutralTranslations[ 3 ] ) && Near( 3.0f, rig.neutralTranslations[ 4 ] ) && Near( -2.0f, rig.neutralTranslations[ 5 ] ) );
        ASSERT_TRUE( !rig.neutralRotationsAreQuaternions && 9 == rig.neutralRotations.size() && 9 == rig.quaternionSpace.size() && Near( 1.0f, rig.quaternionSpaceDeterminant ) );
        Float32 neutral[ 4 ];
        ASSERT_TRUE( rig.GetNeutralRotation( 1, neutral ) );
        ASSERT_TRUE( Near( 0.0f, neutral[ 0 ] ) && Near( 0.70710678f, neutral[ 1 ] ) && Near( 0.0f, neutral[ 2 ] ) && Near( 0.70710678f, neutral[ 3 ] ) );
        CORE::CString problem;
        ASSERT_TRUE( rig.IsValid( problem ) && scene.m_cloths[ 0 ].IsValid( problem ) && scene.m_grooms[ 0 ].IsValid( problem ) );

        // the second joint group holds the translation x of joint 1 alone: the axes move, so it could not be recombined
        ASSERT_TRUE( rig.extras.GetAttributeValueOrChildValueByName( "spaceConversionIncomplete" ).AsBool( false ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the normaliser of a mirrored system reverses the winding of the simulation triangles like the one of a mesh and swaps b1 and b2 of the proxy entries" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeMirroredSystem();
        scene.AddNode( "Root" );
        CAssetMesh mesh;
        mesh.subMeshes.push_back( MakeTriangleSubMesh() );
        scene.m_meshes.push_back( mesh );
        scene.m_cloths.push_back( MakeProxyCloth() );
        CConversionReport report;
        report.SelectAsset( "cloth.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( 2 == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices[ 1 ] && 1 == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices[ 2 ] );
        const CAssetCloth& cloth = scene.m_cloths[ 0 ];
        ASSERT_TRUE( 0 == cloth.simTriangles[ 0 ] && 2 == cloth.simTriangles[ 1 ] && 1 == cloth.simTriangles[ 2 ] && 0 == cloth.simTriangles[ 3 ] && 3 == cloth.simTriangles[ 4 ] && 2 == cloth.simTriangles[ 5 ] );
        ASSERT_TRUE( 2 == cloth.simPatternTriangles[ 1 ] && 1 == cloth.simPatternTriangles[ 2 ] );
        ASSERT_TRUE( Near( 0.2f, cloth.proxyData[ 0 ] ) && Near( 0.5f, cloth.proxyData[ 1 ] ) && Near( 0.3f, cloth.proxyData[ 2 ] ) );
        CORE::CString problem;
        ASSERT_TRUE( cloth.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: ConvertSpace recombines the rows of a translation and scale triple, scales the translation rows and leaves the rotation rows" )
    try
    {
        // one joint: tx ty tz (0..2), rx ry rz (3..5) in one group with 2 inputs; rows 1 2 / 3 4 / 5 6 and the same again
        CAssetRigLogic rig;
        rig.jointOfOutput.push_back( 0 );
        rig.jointRows = 9;
        rig.jointColumns = 2;
        CAssetRigLogic::SJointGroup group;
        group.inputs.push_back( 0 ); group.inputs.push_back( 1 );
        for ( UInt32 o=0; o<6; ++o )
            group.outputs.push_back( (UInt16) o );
        for ( UInt32 o=0; o<6; ++o )
        {
            group.values.push_back( (Float32) ( 1 + 2 * ( o % 3 ) ) );
            group.values.push_back( (Float32) ( 2 + 2 * ( o % 3 ) ) );
        }
        group.joints.push_back( 0 );
        rig.jointGroups.push_back( group );
        Float32 p[ 9 ];
        GetRotationAxes( p );
        ASSERT_TRUE( rig.ConvertSpace( p, 0.01f, 1.0f ) );
        const CAssetRigLogic::TFloatVector& v = rig.jointGroups[ 0 ].values;
        // translation: x' = x, y' = z, z' = -y, times 0.01
        ASSERT_TRUE( Near( 0.01f, v[ 0 ] ) && Near( 0.02f, v[ 1 ] ) && Near( 0.05f, v[ 2 ] ) && Near( 0.06f, v[ 3 ] ) && Near( -0.03f, v[ 4 ] ) && Near( -0.04f, v[ 5 ] ) );
        // rotation: the rows stay, Euler angles of different axes add up in the axes of the DNA; the space is kept for the rotation that they make
        ASSERT_TRUE( Near( 1.0f, v[ 6 ] ) && Near( 2.0f, v[ 7 ] ) && Near( 3.0f, v[ 8 ] ) && Near( 4.0f, v[ 9 ] ) && Near( 5.0f, v[ 10 ] ) && Near( 6.0f, v[ 11 ] ) );
        ASSERT_TRUE( 9 == rig.quaternionSpace.size() && Near( 1.0f, rig.quaternionSpaceDeterminant ) && Near( 1.0f, rig.quaternionSpace[ 0 ] ) && Near( -1.0f, rig.quaternionSpace[ 5 ] ) && Near( 1.0f, rig.quaternionSpace[ 7 ] ) );
        ASSERT_FALSE( rig.extras.IsAttribute( "spaceConversionIncomplete" ) );

        // a triple that is split over groups cannot be recombined when the axes move: the rows stay and the rig says so
        CAssetRigLogic split;
        split.jointOfOutput.push_back( 0 );
        split.jointRows = 9;
        split.jointColumns = 1;
        CAssetRigLogic::SJointGroup part;
        part.inputs.push_back( 0 );
        part.outputs.push_back( 0 ); part.outputs.push_back( 1 );
        part.values.push_back( 1.0f ); part.values.push_back( 2.0f );
        part.joints.push_back( 0 );
        split.jointGroups.push_back( part );
        ASSERT_FALSE( split.ConvertSpace( p, 0.01f, 1.0f ) );
        ASSERT_TRUE( Near( 1.0f, split.jointGroups[ 0 ].values[ 0 ] ) && Near( 2.0f, split.jointGroups[ 0 ].values[ 1 ] ) );
        ASSERT_TRUE( split.extras.GetAttributeValueOrChildValueByName( "spaceConversionIncomplete" ).AsBool( false ) );

        // axes that only change sign need no partner rows: a mirror of x
        const Float32 mirror[ 9 ] = { -1.0f, 0.0f, 0.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f };
        CAssetRigLogic mirrored = split;
        mirrored.extras = CORE::CDataNode( "extras", GUCEF_DATATYPE_OBJECT );
        mirrored.jointGroups[ 0 ].values.clear();
        mirrored.jointGroups[ 0 ].values.push_back( 1.0f ); mirrored.jointGroups[ 0 ].values.push_back( 2.0f );
        ASSERT_TRUE( mirrored.ConvertSpace( mirror, 0.5f, -1.0f ) );
        ASSERT_TRUE( Near( -0.5f, mirrored.jointGroups[ 0 ].values[ 0 ] ) && Near( 1.0f, mirrored.jointGroups[ 0 ].values[ 1 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: a scene prune keeps the cards mesh of a groom, the mesh of a cloth, the material of a groom and the node of a groom" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 head = scene.AddNode( "Head", (Int32) root );
        scene.AddNode( "Empty", (Int32) root );
        const UInt32 collider = scene.AddNode( "Collider", (Int32) root );
        for ( UInt32 m=0; m<5; ++m )
            scene.m_meshes.push_back( CAssetMesh() );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials.push_back( CAssetMaterial() );

        CAssetGroom groom = MakeGroom();
        groom.node = (Int32) head;
        groom.bindMesh = 3;
        groom.lods[ 1 ].groupMeshes[ 0 ] = 1;
        groom.lods[ 1 ].groupMeshes[ 1 ] = 2;
        groom.groups[ 0 ].material = 2;
        scene.m_grooms.push_back( groom );
        CAssetCloth cloth = MakeDirectCloth();
        cloth.mesh = 4;
        cloth.colliderNodes.clear();
        cloth.colliderNodes.push_back( collider );
        scene.m_cloths.push_back( cloth );

        CPruneEmptyNodesPostProcessor prune;
        CConversionReport report;
        report.SelectAsset( "hair.stub" );
        ASSERT_TRUE( prune.Process( scene, CORE::CDataNode(), report ) );
        ASSERT_TRUE( scene.FindNode( "Head" ) >= 0 && scene.FindNode( "Collider" ) >= 0 && scene.FindNode( "Empty" ) < 0 );
        ASSERT_TRUE( (Int32) scene.m_grooms[ 0 ].node == scene.FindNode( "Head" ) && scene.IsGroomNode( (UInt32) scene.FindNode( "Head" ) ) );
        ASSERT_TRUE( 1 == scene.m_cloths[ 0 ].colliderNodes.size() && (Int32) scene.m_cloths[ 0 ].colliderNodes[ 0 ] == scene.FindNode( "Collider" ) );

        // meshes 1 2 3 4 are used (cards, binding target, cloth), mesh 0 is not
        ASSERT_TRUE( 1 == scene.RemoveUnusedMeshes() && 4 == scene.m_meshes.size() );
        ASSERT_TRUE( 0 == scene.m_grooms[ 0 ].lods[ 1 ].groupMeshes[ 0 ] && 1 == scene.m_grooms[ 0 ].lods[ 1 ].groupMeshes[ 1 ] && -1 == scene.m_grooms[ 0 ].lods[ 0 ].groupMeshes[ 0 ] );
        ASSERT_TRUE( 2 == scene.m_grooms[ 0 ].bindMesh && 3 == scene.m_cloths[ 0 ].mesh );

        // materials: the one of the groom stays and its index follows
        ASSERT_TRUE( 2 == scene.RemoveUnusedMaterials() && 1 == scene.m_materials.size() && 0 == scene.m_grooms[ 0 ].groups[ 0 ].material );

        // removing the cloth mesh removes the cloth; removing the binding target unbinds the groom; removing cards leaves none
        CAssetScene::TUInt32Set meshesToRemove;
        meshesToRemove.insert( 3 );
        ASSERT_TRUE( 1 == scene.RemoveMeshes( meshesToRemove ) && scene.m_cloths.empty() );
        meshesToRemove.clear();
        meshesToRemove.insert( 2 );
        ASSERT_TRUE( 1 == scene.RemoveMeshes( meshesToRemove ) );
        ASSERT_TRUE( -1 == scene.m_grooms[ 0 ].bindMesh && -1 == scene.m_grooms[ 0 ].bindSubMesh && scene.m_grooms[ 0 ].groups[ 0 ].bindTriangles.empty() && 0 == scene.m_grooms[ 0 ].groups[ 0 ].bindInfluences );
        meshesToRemove.clear();
        meshesToRemove.insert( 1 );
        ASSERT_TRUE( 1 == scene.RemoveMeshes( meshesToRemove ) && 0 == scene.m_grooms[ 0 ].lods[ 1 ].groupMeshes[ 0 ] && -1 == scene.m_grooms[ 0 ].lods[ 1 ].groupMeshes[ 1 ] );
        CORE::CString problem;
        ASSERT_TRUE( scene.m_grooms[ 0 ].IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: removing nodes follows the skin joints of the simulation, the binding and the rig, and removes grooms and collider nodes of removed nodes" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 j0 = scene.AddNode( "J0", (Int32) root );
        const UInt32 j1 = scene.AddNode( "J1", (Int32) j0 );
        const UInt32 j2 = scene.AddNode( "J2", (Int32) j0 );
        const UInt32 holder = scene.AddNode( "Holder", (Int32) root );
        const UInt32 hair = scene.AddNode( "Hair", (Int32) holder );
        CAssetSkin skin;
        skin.joints.push_back( j0 ); skin.joints.push_back( j1 ); skin.joints.push_back( j2 );
        for ( UInt32 j=0; j<3; ++j )
            skin.inverseBindMatrices.push_back( MATH::TFloat32Matrix4D::Identity() );
        scene.m_skins.push_back( skin );
        scene.m_meshes.push_back( CAssetMesh() );

        // joint 1 of the skin goes: joints 0 1 2 become 0 -> 0, 1 -> removed, 2 -> 1
        CAssetCloth cloth = MakeDirectCloth();
        cloth.mesh = 0;
        cloth.simInfluencesPerVertex = 2;
        cloth.simJoints.clear(); cloth.simWeights.clear();
        for ( UInt32 v=0; v<4; ++v )
        {
            cloth.simJoints.push_back( 1 ); cloth.simJoints.push_back( 2 );
            cloth.simWeights.push_back( 0.25f ); cloth.simWeights.push_back( 0.75f );
        }
        cloth.colliderNodes.clear();
        cloth.colliderNodes.push_back( j1 );
        cloth.colliderNodes.push_back( j2 );
        scene.m_cloths.push_back( cloth );

        CAssetGroom groom = MakeGroom();
        groom.node = (Int32) hair;
        groom.skin = 0;
        scene.m_grooms.push_back( groom );
        CAssetGroom other = MakeGroom();
        other.node = (Int32) j2;
        scene.m_grooms.push_back( other );

        CAssetRigLogic rig = MakeRigLogic();
        rig.jointOfOutput.clear();
        rig.jointOfOutput.push_back( 0 ); rig.jointOfOutput.push_back( 1 ); rig.jointOfOutput.push_back( 2 );
        scene.m_rigLogics.push_back( rig );

        CAssetScene::TUInt32Set remove;
        remove.insert( j1 );
        remove.insert( holder );
        ASSERT_TRUE( 3 == scene.RemoveNodes( remove ) );

        // the simulation joints: the weight of the removed joint is gone and the rest is 1
        const CAssetCloth& kept = scene.m_cloths[ 0 ];
        ASSERT_TRUE( 0 == kept.simJoints[ 0 ] && Near( 0.0f, kept.simWeights[ 0 ] ) && 1 == kept.simJoints[ 1 ] && Near( 1.0f, kept.simWeights[ 1 ] ) );
        ASSERT_TRUE( 1 == kept.colliderNodes.size() && (Int32) kept.colliderNodes[ 0 ] == scene.FindNode( "J2" ) );

        // the groom of the removed node goes, the other follows the node and its binding joints
        ASSERT_TRUE( 1 == scene.m_grooms.size() && scene.m_grooms[ 0 ].node == scene.FindNode( "J2" ) );
        const CAssetGroomGroup& group = scene.m_grooms[ 0 ].groups[ 0 ];
        ASSERT_TRUE( 0 == group.bindJoints[ 0 ] && Near( 0.0f, group.bindWeights[ 0 ] ) && 1 == group.bindJoints[ 1 ] && Near( 1.0f, group.bindWeights[ 1 ] ) );

        // the rig: the joint of the removed skin joint has none, the last follows
        const CAssetRigLogic& keptRig = scene.m_rigLogics[ 0 ];
        ASSERT_TRUE( 0 == keptRig.jointOfOutput[ 0 ] && CAssetRigLogic::NoJoint == keptRig.jointOfOutput[ 1 ] && 1 == keptRig.jointOfOutput[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the sidecar lists cloths, grooms and rig logics only when the scene has them and stays as it was otherwise" )
    try
    {
        CConversionReportEntry entry;
        CAssetPackContext context;

        CAssetScene scene;
        scene.AddNode( "Root" );
        CORE::CDataNode plain;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plain );
        ASSERT_TRUE( GUCEF_NULL == plain.FindChild( "cloths" ) && GUCEF_NULL == plain.FindChild( "grooms" ) && GUCEF_NULL == plain.FindChild( "rigLogics" ) );
        const CORE::CString plainJson = CCanonicalJson::ToJson( plain );

        // a scene with only a cloth lists only the cloth, and the rest of the sidecar is what it was
        scene.m_cloths.push_back( MakeDirectCloth() );
        CORE::CDataNode withCloth;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", withCloth );
        ASSERT_TRUE( GUCEF_NULL != withCloth.FindChild( "cloths" ) && GUCEF_NULL == withCloth.FindChild( "grooms" ) && GUCEF_NULL == withCloth.FindChild( "rigLogics" ) );
        ASSERT_TRUE( GUCEF_NULL != withCloth.FindChild( "cloths" )->GetFirstChild() );

        scene.m_cloths.clear();
        CORE::CDataNode cleared;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", cleared );
        ASSERT_TRUE( plainJson == CCanonicalJson::ToJson( cleared ) );

        scene.m_cloths.push_back( MakeDirectCloth() );
        scene.m_grooms.push_back( MakeGroom() );
        scene.m_rigLogics.push_back( MakeRigLogic() );
        CORE::CDataNode all;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", all );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( all ), parsed ) );
        const CORE::CDataNode* cloths = parsed.FindChild( "cloths" );
        const CORE::CDataNode* grooms = parsed.FindChild( "grooms" );
        const CORE::CDataNode* rigLogics = parsed.FindChild( "rigLogics" );
        ASSERT_TRUE( GUCEF_NULL != cloths && GUCEF_NULL != grooms && GUCEF_NULL != rigLogics );

        // the entries read back into the classes with the facts they were written with
        CAssetCloth cloth;
        ASSERT_TRUE( GUCEF_NULL != cloths->GetFirstChild() && cloth.Deserialize( *cloths->GetFirstChild() ) && cloth.name == scene.m_cloths[ 0 ].name );
        CAssetGroom groom;
        ASSERT_TRUE( GUCEF_NULL != grooms->GetFirstChild() && groom.Deserialize( *grooms->GetFirstChild() ) && groom.name == scene.m_grooms[ 0 ].name );
        CAssetRigLogic rig;
        ASSERT_TRUE( GUCEF_NULL != rigLogics->GetFirstChild() && rig.Deserialize( *rigLogics->GetFirstChild() ) && rig.name == scene.m_rigLogics[ 0 ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the sidecar Read functions give the facts of cloths, grooms and rig logics with empty arrays, groups and joint groups one per entry, and refuse damaged entries" )
    try
    {
        CConversionReportEntry entry;
        CAssetPackContext context;
        CAssetScene scene;
        scene.m_cloths.push_back( MakeDirectCloth() );
        scene.m_cloths.push_back( MakeProxyCloth() );
        scene.m_grooms.push_back( MakeGroom() );
        scene.m_rigLogics.push_back( MakeRigLogic() );
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        const CORE::CString text = CCanonicalJson::ToJson( sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( text, parsed ) );

        CAssetCloth::TClothVector cloths;
        ASSERT_TRUE( CConversionSidecar::ReadCloths( parsed, cloths ) && 2 == cloths.size() );
        ASSERT_TRUE( HasClothMetadata( cloths[ 0 ] ) && CLOTHMAPPING_PROXY == cloths[ 1 ].mapping && 2 == cloths[ 1 ].proxyInfluences );
        ASSERT_TRUE( cloths[ 0 ].simPositions.empty() && cloths[ 0 ].simTriangles.empty() && cloths[ 0 ].renderToSim.empty() && cloths[ 1 ].proxyData.empty() );
        ASSERT_TRUE( 2 == cloths[ 0 ].weightMaps.size() && cloths[ 0 ].weightMaps[ 0 ].values.empty() && cloths[ 0 ].weightMaps[ 1 ].values.empty() );

        CAssetGroom::TGroomVector grooms;
        ASSERT_TRUE( CConversionSidecar::ReadGrooms( parsed, grooms ) && 1 == grooms.size() );
        ASSERT_TRUE( HasGroomMetadata( grooms[ 0 ] ) && grooms[ 0 ].groups[ 0 ].points.empty() && grooms[ 0 ].groups[ 1 ].strandFirstPoint.empty() );

        CAssetRigLogic::TRigLogicVector rigLogics;
        ASSERT_TRUE( CConversionSidecar::ReadRigLogics( parsed, rigLogics ) && 1 == rigLogics.size() );
        ASSERT_TRUE( HasRigMetadata( rigLogics[ 0 ] ) && rigLogics[ 0 ].neutralTranslations.empty() && rigLogics[ 0 ].psdValues.empty() &&
                     rigLogics[ 0 ].jointGroups[ 0 ].values.empty() && rigLogics[ 0 ].jointGroups[ 1 ].joints.empty() );

        // a sidecar without the lists gives empty results
        CORE::CDataNode plain;
        CAssetScene plainScene;
        CConversionSidecar::Build( plainScene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plain );
        CORE::CDataNode plainParsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( plain ), plainParsed ) );
        cloths.push_back( CAssetCloth() ); grooms.push_back( CAssetGroom() ); rigLogics.push_back( CAssetRigLogic() );
        ASSERT_TRUE( CConversionSidecar::ReadCloths( plainParsed, cloths ) && cloths.empty() );
        ASSERT_TRUE( CConversionSidecar::ReadGrooms( plainParsed, grooms ) && grooms.empty() );
        ASSERT_TRUE( CConversionSidecar::ReadRigLogics( plainParsed, rigLogics ) && rigLogics.empty() );

        // a truncated text is no sidecar
        CORE::CDataNode truncated;
        ASSERT_FALSE( CCanonicalJson::Parse( text.SubstrFromRange( 0, text.Length() / 2 ), truncated ) );

        // an entry without a member that Serialize always writes is damaged: refused, the other entries are still returned
        CORE::CDataNode damaged;
        ASSERT_TRUE( CCanonicalJson::Parse( text, damaged ) );
        CORE::CDataNode* damagedCloths = damaged.FindChild( "cloths" );
        ASSERT_TRUE( GUCEF_NULL != damagedCloths && GUCEF_NULL != damagedCloths->GetFirstChild() );
        damagedCloths->GetFirstChild()->DelAttribute( "simVertexCount" );
        ASSERT_FALSE( CConversionSidecar::ReadCloths( damaged, cloths ) );
        ASSERT_TRUE( 2 == cloths.size() && CLOTHMAPPING_PROXY == cloths[ 1 ].mapping );
        CORE::CDataNode* damagedGrooms = damaged.FindChild( "grooms" );
        ASSERT_TRUE( GUCEF_NULL != damagedGrooms && GUCEF_NULL != damagedGrooms->GetFirstChild() && damagedGrooms->GetFirstChild()->DelChild( "groups" ) );
        ASSERT_FALSE( CConversionSidecar::ReadGrooms( damaged, grooms ) );
        CORE::CDataNode* damagedRigs = damaged.FindChild( "rigLogics" );
        ASSERT_TRUE( GUCEF_NULL != damagedRigs && GUCEF_NULL != damagedRigs->GetFirstChild() );
        damagedRigs->GetFirstChild()->DelAttribute( "jointGroupCount" );
        ASSERT_FALSE( CConversionSidecar::ReadRigLogics( damaged, rigLogics ) );

        // an empty entry is damaged too
        CORE::CDataNode empty;
        CORE::CDataNode* list = empty.AddChild( "grooms", GUCEF_DATATYPE_ARRAY );
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( CConversionSidecar::ReadGrooms( empty, grooms ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
