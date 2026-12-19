/*
 *  assetpluginGLTF_TestApp: Tests of the cloths, grooms and rig logics in the glTF files of the asset converter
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfClothGroomRig.h"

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

bool
Export( const CAssetScene& source, const CORE::CString& folder, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    return GetPlugins( importer, exporter ) && exporter->Export( source, folder, report );
}

bool
Import( const CORE::CString& folder, const CORE::CString& file, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    CAssetPackContext context;
    return GetPlugins( importer, exporter ) && OpenPackContext( context, folder, folder + "/inter" ) && importer->Import( folder + "/" + file, context, result, report );
}

/** Exports the scene into the folder and reads it back; false when a step fails */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    if ( !Export( source, folder, report ) )
        return false;
    result.name = source.name;
    return Import( folder, source.name + ".gltf", result, report );
}

/** Whether the floats are the same bits, so also the same sign of zero */
bool
SameFloats( const GUCEF::vector< Float32 >& a, const GUCEF::vector< Float32 >& b )
{
    return a.size() == b.size() && ( a.empty() || 0 == memcmp( &a[ 0 ], &b[ 0 ], a.size() * sizeof( Float32 ) ) );
}

template< typename T >
bool
SameInts( const GUCEF::vector< T >& a, const GUCEF::vector< T >& b )
{
    return a == b;
}

void
Add3( GUCEF::vector< Float32 >& list, Float32 a, Float32 b, Float32 c )
{
    list.push_back( a ); list.push_back( b ); list.push_back( c );
}

void
AddIndices3( GUCEF::vector< UInt32 >& list, UInt32 a, UInt32 b, UInt32 c )
{
    list.push_back( a ); list.push_back( b ); list.push_back( c );
}

/** A cloth of 4 simulation vertices skinned with 2 influences, a 2D pattern, tethers, 2 weight maps (one without values) and a direct mapping with a kinematic render vertex; awkward float values */
CAssetCloth
MakeDirectCloth( void )
{
    CAssetCloth cloth;
    cloth.name = "Skirt";
    cloth.source = CLOTHSOURCE_UNITY;
    cloth.mesh = 0;
    cloth.subMeshes.push_back( 0 );
    cloth.skin = 0;
    Add3( cloth.simPositions, 0.0f, -0.0f, 0.1f );
    Add3( cloth.simPositions, 100.0f, 1e-30f, -3.3333333f );
    Add3( cloth.simPositions, 100.0f, 200.0f, 0.0f );
    Add3( cloth.simPositions, 0.0f, 200.0f, 300.0f );
    for ( UInt32 v=0; v<4; ++v )
        Add3( cloth.simNormals, 0.0f, 0.0f, 1.0f );
    cloth.simPatternPositions.push_back( 0.0f ); cloth.simPatternPositions.push_back( 0.0f );
    cloth.simPatternPositions.push_back( 100.0f ); cloth.simPatternPositions.push_back( 0.0f );
    cloth.simPatternPositions.push_back( 100.0f ); cloth.simPatternPositions.push_back( 200.0f );
    cloth.simPatternPositions.push_back( 0.0f ); cloth.simPatternPositions.push_back( 200.0f );
    AddIndices3( cloth.simTriangles, 0, 1, 2 );
    AddIndices3( cloth.simTriangles, 0, 2, 3 );
    AddIndices3( cloth.simPatternTriangles, 0, 1, 2 );
    AddIndices3( cloth.simPatternTriangles, 0, 2, 3 );
    for ( UInt32 v=0; v<4; ++v )
        cloth.simPatternToSim.push_back( v );
    cloth.simInfluencesPerVertex = 2;
    for ( UInt32 v=0; v<4; ++v )
    {
        cloth.simJoints.push_back( 1 ); cloth.simJoints.push_back( 70000 + v );
        cloth.simWeights.push_back( 0.75f ); cloth.simWeights.push_back( 0.25f );
    }
    for ( UInt32 v=0; v<5; ++v )
        cloth.tetherStarts.push_back( v < 3 ? 0 : ( v - 2 ) );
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
    CAssetClothParameter maxDistance;
    maxDistance.name = "MaxDistance"; maxDistance.low = 0.0f; maxDistance.high = 5.0f; maxDistance.weightMap = "MaxDistance";
    cloth.parameters.push_back( maxDistance );
    cloth.colliderNodes.push_back( 0 );
    return cloth;
}

/** The same simulation mesh with a proxy mapping of 2 render vertices with 2 entries each, and 2 more weight maps */
CAssetCloth
MakeProxyCloth( void )
{
    CAssetCloth cloth = MakeDirectCloth();
    cloth.name = "Cape";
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
    CAssetClothWeightMap signs;
    signs.name = "Signs";
    signs.values.push_back( -0.0f ); signs.values.push_back( 0.0f ); signs.values.push_back( -1e-38f ); signs.values.push_back( 3.4e38f );
    cloth.weightMaps.insert( cloth.weightMaps.begin(), signs );
    CAssetClothWeightMap backstop;
    backstop.name = "BackstopRadius";
    backstop.values.assign( 4, 0.5f );
    cloth.weightMaps.push_back( backstop );
    cloth.parameters[ 0 ].weightMap = "MaxDistance";
    return cloth;
}

/** A groom of 2 groups with 5 strands: group 0 has 3 strands of 3, 2 and 4 points (the second a guide) and the binding, group 1 has 2 strands of 2 and 5 points and neither colours nor binding */
CAssetGroom
MakeGroom( void )
{
    CAssetGroom groom;
    groom.name = "Hair_Ponytail";
    groom.skin = 0;
    groom.node = 0;
    groom.bindMesh = 0;
    groom.bindSubMesh = 0;
    CAssetGroomGroup a;
    a.name = "Group0";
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
            Add3( a.points, (Float32) s, (Float32) k, 1.0f / 3.0f );
            a.widths.push_back( 0.001f * ( k + 1 ) );
            Add3( a.colours, 0.1f, 0.2f, 0.3f );
        }
        first += counts[ s ];
    }
    a.bindInfluences = 2;
    for ( UInt32 s=0; s<3; ++s )
    {
        a.bindTriangles.push_back( 1000000 + s );
        Add3( a.bindBarycentrics, 0.2f, 0.3f, 0.5f );
        a.bindJoints.push_back( 1 ); a.bindJoints.push_back( 2 );
        a.bindWeights.push_back( 0.6f ); a.bindWeights.push_back( 0.4f );
    }
    groom.groups.push_back( a );
    CAssetGroomGroup b;
    b.name = "Group1";
    const UInt32 countsB[ 2 ] = { 2, 5 };
    first = 0;
    for ( UInt32 s=0; s<2; ++s )
    {
        b.strandFirstPoint.push_back( first );
        b.strandPointCount.push_back( countsB[ s ] );
        for ( UInt32 k=0; k<countsB[ s ]; ++k )
        {
            Add3( b.points, 5.0f, (Float32) s, (Float32) k );
            b.widths.push_back( 0.002f );
        }
        first += countsB[ s ];
    }
    groom.groups.push_back( b );
    CAssetGroomLod lod;
    lod.groupMeshes.push_back( -1 ); lod.groupMeshes.push_back( -1 );
    groom.lods.push_back( lod );
    return groom;
}

/** A rig of 3 joints with quaternion neutral rotations, conditional tables, a PSD, 2 joint groups and blend shape lists */
CAssetRigLogic
MakeRigLogic( void )
{
    CAssetRigLogic rig;
    rig.name = "FaceRig";
    rig.skin = 0;
    rig.lodCount = 2;
    rig.guiControls.push_back( "CTRL_expressions_browDown" ); rig.guiControls.push_back( "CTRL_expressions_jawOpen" );
    rig.rawControls.push_back( "browDownL" ); rig.rawControls.push_back( "browDownR" ); rig.rawControls.push_back( "jawOpen" );
    rig.blendShapes.push_back( "brow_down_l" ); rig.blendShapes.push_back( "jaw_open" );
    rig.animatedMaps.push_back( "head_wm1_msk" );
    rig.jointOfOutput.push_back( 4 ); rig.jointOfOutput.push_back( 5 ); rig.jointOfOutput.push_back( CAssetRigLogic::NoJoint );
    Add3( rig.neutralTranslations, 0.0f, 0.0f, 0.0f );
    Add3( rig.neutralTranslations, 1.0f, 2.0f, 3.0f );
    Add3( rig.neutralTranslations, 0.25f, 0.5f, 0.75f );
    rig.neutralRotationsAreQuaternions = true;
    for ( UInt32 j=0; j<3; ++j )
    {
        rig.neutralRotations.push_back( 0.0f ); rig.neutralRotations.push_back( 0.0f ); rig.neutralRotations.push_back( 0.0f ); rig.neutralRotations.push_back( 1.0f );
    }
    for ( UInt32 e=0; e<2; ++e )
    {
        rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( (UInt16) e );
        rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    }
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
    rig.blendShapeLods.push_back( 65535 ); rig.blendShapeLods.push_back( 0 );
    rig.blendShapeInputs.push_back( 0 ); rig.blendShapeInputs.push_back( 2 );
    rig.blendShapeOutputs.push_back( 0 ); rig.blendShapeOutputs.push_back( 1 );
    rig.animatedMapLods.push_back( 1 );
    rig.blendShapeToMorph.push_back( 0 ); rig.blendShapeToMorph.push_back( -1 );

    // one solver of two poses on two raw controls; the second pose writes the one solver input (raw 3 + PSD 1 = input 4)
    rig.rbfPoseControls.push_back( "pose_a" );
    rig.solverInputCount = 1;
    CAssetRigLogic::SRbfSolver solver;
    solver.name = "solver_a";
    solver.rawControls.push_back( 0 ); solver.rawControls.push_back( 1 );
    solver.poses.push_back( 0 ); solver.poses.push_back( 1 );
    solver.targetValues.push_back( 0.0f ); solver.targetValues.push_back( 0.0f ); solver.targetValues.push_back( 1.0f ); solver.targetValues.push_back( 0.5f );
    solver.radius = 0.75f;
    solver.solverType = 1;
    solver.functionType = 3;
    rig.rbfSolvers.push_back( solver );
    CAssetRigLogic::SRbfPose rest;
    rest.name = "rest";
    CAssetRigLogic::SRbfPose turn;
    turn.name = "turn";
    turn.scale = 1.5f;
    turn.inputControls.push_back( 2 );
    turn.outputControls.push_back( 4 );
    turn.outputWeights.push_back( 0.25f );
    rig.rbfPoses.push_back( rest );
    rig.rbfPoses.push_back( turn );
    rig.rbfLodSolvers.push_back( CAssetRigLogic::TUInt16Vector( 1, 0 ) );
    rig.rbfLodSolvers.push_back( CAssetRigLogic::TUInt16Vector() );
    rig.jointRotationRepresentations.assign( rig.GetJointCount(), 1 );
    rig.rotationSigns.push_back( 1.0f ); rig.rotationSigns.push_back( -1.0f ); rig.rotationSigns.push_back( 1.0f );
    const Float32 space[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
    rig.quaternionSpace.assign( space, space + 9 );
    rig.quaternionSpaceDeterminant = -1.0f;
    CAssetRigLogic::SRotationSetup twist, swing;
    twist.twistAxis = 1; twist.blendWeights.push_back( 0.25f ); twist.outputJoints.push_back( 0 );
    swing.twistAxis = 2; swing.blendWeights.push_back( 0.5f ); swing.blendWeights.push_back( 0.75f ); swing.outputJoints.push_back( 0 ); swing.outputJoints.push_back( 0 );
    for ( UInt16 i=0; i<4; ++i )
    {
        twist.inputControls.push_back( i );
        swing.inputControls.push_back( i );
    }
    rig.twists.push_back( twist );
    rig.swings.push_back( swing );
    return rig;
}

/** The triangle scene with a skin-less node, a cloth of each mapping, a groom and a rig logic */
void
BuildCarriageScene( CAssetScene& scene, const CORE::CString& name )
{
    BuildTriangleScene( scene, name );
    scene.cloths.push_back( MakeDirectCloth() );
    scene.cloths.push_back( MakeProxyCloth() );
    scene.grooms.push_back( MakeGroom() );
    scene.rigLogics.push_back( MakeRigLogic() );
}

bool
SameClothArrays( const CAssetCloth& a, const CAssetCloth& b )
{
    if ( !SameFloats( a.simPositions, b.simPositions ) || !SameFloats( a.simNormals, b.simNormals ) || !SameFloats( a.simPatternPositions, b.simPatternPositions ) ||
         !SameInts( a.simTriangles, b.simTriangles ) || !SameInts( a.simPatternTriangles, b.simPatternTriangles ) || !SameInts( a.simPatternToSim, b.simPatternToSim ) ||
         !SameInts( a.simJoints, b.simJoints ) || !SameFloats( a.simWeights, b.simWeights ) || !SameInts( a.tetherStarts, b.tetherStarts ) ||
         !SameInts( a.tetherAnchors, b.tetherAnchors ) || !SameFloats( a.tetherLengths, b.tetherLengths ) || !SameInts( a.renderToSim, b.renderToSim ) ||
         !SameInts( a.proxyTriangles, b.proxyTriangles ) || !SameFloats( a.proxyData, b.proxyData ) || a.weightMaps.size() != b.weightMaps.size() )
        return false;
    for ( size_t w=0; w<a.weightMaps.size(); ++w )
        if ( !SameFloats( a.weightMaps[ w ].values, b.weightMaps[ w ].values ) )
            return false;
    return true;
}

bool
SameGroomArrays( const CAssetGroom& a, const CAssetGroom& b )
{
    if ( a.groups.size() != b.groups.size() )
        return false;
    for ( size_t g=0; g<a.groups.size(); ++g )
    {
        const CAssetGroomGroup& x = a.groups[ g ];
        const CAssetGroomGroup& y = b.groups[ g ];
        if ( !SameInts( x.strandFirstPoint, y.strandFirstPoint ) || !SameInts( x.strandPointCount, y.strandPointCount ) || !SameFloats( x.rootUVs, y.rootUVs ) || !SameInts( x.guide, y.guide ) ||
             !SameFloats( x.points, y.points ) || !SameFloats( x.widths, y.widths ) || !SameFloats( x.colours, y.colours ) || !SameInts( x.bindTriangles, y.bindTriangles ) ||
             !SameFloats( x.bindBarycentrics, y.bindBarycentrics ) || !SameInts( x.bindJoints, y.bindJoints ) || !SameFloats( x.bindWeights, y.bindWeights ) )
            return false;
    }
    return true;
}

bool
SameTable( const CAssetRigLogic::SConditionalTable& a, const CAssetRigLogic::SConditionalTable& b )
{
    return SameInts( a.inputs, b.inputs ) && SameInts( a.outputs, b.outputs ) && SameFloats( a.from, b.from ) && SameFloats( a.to, b.to ) && SameFloats( a.slope, b.slope ) && SameFloats( a.cut, b.cut );
}

bool
SameRigArrays( const CAssetRigLogic& a, const CAssetRigLogic& b )
{
    if ( !SameFloats( a.neutralTranslations, b.neutralTranslations ) || !SameFloats( a.neutralRotations, b.neutralRotations ) || !SameTable( a.guiToRaw, b.guiToRaw ) ||
         !SameTable( a.rawToAnimatedMaps, b.rawToAnimatedMaps ) || !SameInts( a.psdRows, b.psdRows ) || !SameInts( a.psdColumns, b.psdColumns ) || !SameFloats( a.psdValues, b.psdValues ) ||
         !SameInts( a.blendShapeLods, b.blendShapeLods ) || !SameInts( a.blendShapeInputs, b.blendShapeInputs ) || !SameInts( a.blendShapeOutputs, b.blendShapeOutputs ) ||
         !SameInts( a.animatedMapLods, b.animatedMapLods ) || !SameInts( a.jointRotationRepresentations, b.jointRotationRepresentations ) || !SameFloats( a.rotationSigns, b.rotationSigns ) ||
         !SameFloats( a.quaternionSpace, b.quaternionSpace ) || a.quaternionSpaceDeterminant != b.quaternionSpaceDeterminant || a.twists.size() != b.twists.size() || a.swings.size() != b.swings.size() ||
         ( !a.swings.empty() && ( a.swings[ 0 ].twistAxis != b.swings[ 0 ].twistAxis || !SameFloats( a.swings[ 0 ].blendWeights, b.swings[ 0 ].blendWeights ) || !SameInts( a.swings[ 0 ].inputControls, b.swings[ 0 ].inputControls ) ) ) ||
         ( !a.twists.empty() && ( a.twists[ 0 ].twistAxis != b.twists[ 0 ].twistAxis || !SameInts( a.twists[ 0 ].outputJoints, b.twists[ 0 ].outputJoints ) ) ) || a.jointGroups.size() != b.jointGroups.size() || a.rbfSolvers.size() != b.rbfSolvers.size() || a.rbfPoses.size() != b.rbfPoses.size() )
        return false;
    for ( size_t s=0; s<a.rbfSolvers.size(); ++s )
        if ( !SameInts( a.rbfSolvers[ s ].rawControls, b.rbfSolvers[ s ].rawControls ) || !SameInts( a.rbfSolvers[ s ].poses, b.rbfSolvers[ s ].poses ) || !SameFloats( a.rbfSolvers[ s ].targetValues, b.rbfSolvers[ s ].targetValues ) )
            return false;
    for ( size_t p=0; p<a.rbfPoses.size(); ++p )
        if ( !SameInts( a.rbfPoses[ p ].inputControls, b.rbfPoses[ p ].inputControls ) || !SameInts( a.rbfPoses[ p ].outputControls, b.rbfPoses[ p ].outputControls ) || !SameFloats( a.rbfPoses[ p ].outputWeights, b.rbfPoses[ p ].outputWeights ) )
            return false;
    for ( size_t j=0; j<a.jointGroups.size(); ++j )
        if ( !SameInts( a.jointGroups[ j ].lods, b.jointGroups[ j ].lods ) || !SameInts( a.jointGroups[ j ].inputs, b.jointGroups[ j ].inputs ) || !SameInts( a.jointGroups[ j ].outputs, b.jointGroups[ j ].outputs ) ||
             !SameFloats( a.jointGroups[ j ].values, b.jointGroups[ j ].values ) || !SameInts( a.jointGroups[ j ].joints, b.jointGroups[ j ].joints ) )
            return false;
    return true;
}

/** Reads a written glTF file back as a data tree */
bool
LoadJson( const CORE::CString& vfsPath, CORE::CDataNode& tree )
{
    return CCanonicalJson::Parse( ReadVfsText( vfsPath ), tree );
}

/** The element 'index' of the array member 'name' of 'node' */
CORE::CDataNode*
GetElementOf( CORE::CDataNode* node, const char* name, UInt32 index )
{
    CORE::CDataNode* array = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
    if ( GUCEF_NULL == array )
        return GUCEF_NULL;
    CORE::CDataNode* element = array->GetFirstChild();
    for ( UInt32 i=0; i<index && GUCEF_NULL != element; ++i )
        element = element->GetNext();
    return element;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfClothGroomRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the arrays of two cloths, a groom of 2 groups and a rig logic come back bit for bit and the file validates" )
    try
    {
        MakeWorkFolder( "cgr" );
        CAssetScene source;
        BuildCarriageScene( source, "carriage" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/cgr/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "cgr/out/carriage.gltf" ), problem ) );

        ASSERT_TRUE( 2 == result.cloths.size() && 1 == result.grooms.size() && 1 == result.rigLogics.size() );
        ASSERT_TRUE( SameClothArrays( source.cloths[ 0 ], result.cloths[ 0 ] ) );
        ASSERT_TRUE( SameClothArrays( source.cloths[ 1 ], result.cloths[ 1 ] ) );
        ASSERT_TRUE( SameGroomArrays( source.grooms[ 0 ], result.grooms[ 0 ] ) );
        ASSERT_TRUE( SameRigArrays( source.rigLogics[ 0 ], result.rigLogics[ 0 ] ) );
        ASSERT_TRUE( CAssetCloth::RenderKinematic == result.cloths[ 0 ].renderToSim[ 3 ] );
        ASSERT_TRUE( 2 == result.grooms[ 0 ].groups.size() && 5 == result.grooms[ 0 ].groups[ 0 ].GetStrandCount() + result.grooms[ 0 ].groups[ 1 ].GetStrandCount() );
        ASSERT_TRUE( 1 == result.grooms[ 0 ].groups[ 0 ].guide[ 1 ] && 5 == result.grooms[ 0 ].groups[ 1 ].strandPointCount[ 1 ] );

        // the three extensions are declared and written
        const CORE::CString text = ReadVfsText( "work/cgr/out/carriage.gltf" );
        ASSERT_TRUE( text.HasSubstr( "GUCEF_cloth" ) >= 0 && text.HasSubstr( "GUCEF_groom" ) >= 0 && text.HasSubstr( "GUCEF_rig_logic" ) >= 0 );
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( "work/cgr/out/carriage.gltf", tree ) );
        const CORE::CDataNode* used = tree.FindChild( "extensionsUsed" );
        CORE::CString::StringSet declared;
        for ( const CORE::CDataNode* i = GUCEF_NULL == used ? GUCEF_NULL : used->GetFirstChild(); GUCEF_NULL != i; i = i->GetNext() )
            declared.insert( i->GetValue().AsString() );
        ASSERT_TRUE( declared.end() != declared.find( "GUCEF_cloth" ) && declared.end() != declared.find( "GUCEF_groom" ) && declared.end() != declared.find( "GUCEF_rig_logic" ) );

        // the integer streams keep the width of their type: the guide flags are bytes, the 16 bit tables of the rig are shorts, the indices of the cloth are 32 bit
        CORE::CDataNode* extensions = tree.FindChild( "extensions" );
        ASSERT_TRUE( GUCEF_NULL != extensions );
        const CORE::CDataNode* groupEntry = GetElementOf( GetElementOf( extensions->FindChild( "GUCEF_groom" ), "grooms", 0 ), "groups", 0 );
        ASSERT_TRUE( GUCEF_NULL != groupEntry );
        const UInt32 guideAccessor = groupEntry->GetAttributeValueOrChildValueByName( "guide" ).AsUInt32( 0xFFFFFFFFu );
        const CORE::CDataNode* guide = GetElementOf( &tree, "accessors", guideAccessor );
        ASSERT_TRUE( GUCEF_NULL != guide && 5121 == guide->GetAttributeValueOrChildValueByName( "componentType" ).AsInt32( 0 ) && 3 == guide->GetAttributeValueOrChildValueByName( "count" ).AsInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: the facts of the sidecar and the arrays of the glTF merge by position into valid cloths, grooms and rig logics" )
    try
    {
        MakeWorkFolder( "cgrmerge" );
        CAssetScene source;
        BuildCarriageScene( source, "merge" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/cgrmerge/out", result, report ) );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( source, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        CAssetCloth::TClothVector cloths;
        CAssetGroom::TGroomVector grooms;
        CAssetRigLogic::TRigLogicVector rigs;
        ASSERT_TRUE( CConversionSidecar::ReadCloths( parsed, cloths ) && CConversionSidecar::ReadGrooms( parsed, grooms ) && CConversionSidecar::ReadRigLogics( parsed, rigs ) );
        ASSERT_TRUE( cloths.size() == result.cloths.size() && grooms.size() == result.grooms.size() && rigs.size() == result.rigLogics.size() );

        // the sidecar made one weight map, one group and one joint group per written entry, so the arrays go in by position
        for ( size_t c=0; c<cloths.size(); ++c )
        {
            ASSERT_TRUE( cloths[ c ].weightMaps.size() == result.cloths[ c ].weightMaps.size() );
            for ( size_t w=0; w<cloths[ c ].weightMaps.size(); ++w )
                cloths[ c ].weightMaps[ w ].values = result.cloths[ c ].weightMaps[ w ].values;
            const CAssetCloth& read = result.cloths[ c ];
            cloths[ c ].simPositions = read.simPositions; cloths[ c ].simNormals = read.simNormals; cloths[ c ].simPatternPositions = read.simPatternPositions;
            cloths[ c ].simTriangles = read.simTriangles; cloths[ c ].simPatternTriangles = read.simPatternTriangles; cloths[ c ].simPatternToSim = read.simPatternToSim;
            cloths[ c ].simJoints = read.simJoints; cloths[ c ].simWeights = read.simWeights; cloths[ c ].tetherStarts = read.tetherStarts;
            cloths[ c ].tetherAnchors = read.tetherAnchors; cloths[ c ].tetherLengths = read.tetherLengths; cloths[ c ].renderToSim = read.renderToSim;
            cloths[ c ].proxyTriangles = read.proxyTriangles; cloths[ c ].proxyData = read.proxyData;
            CORE::CString clothProblem;
            const bool isClothValid = cloths[ c ].IsValid( clothProblem );
            if ( !isClothValid )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGltfClothGroomRig: cloth " << (UInt32) c << " is not valid: " << clothProblem );
            ASSERT_TRUE( isClothValid );
            ASSERT_TRUE( SameClothArrays( source.cloths[ c ], cloths[ c ] ) && source.cloths[ c ].name == cloths[ c ].name && source.cloths[ c ].mapping == cloths[ c ].mapping );
        }
        ASSERT_TRUE( grooms[ 0 ].groups.size() == result.grooms[ 0 ].groups.size() );
        for ( size_t g=0; g<grooms[ 0 ].groups.size(); ++g )
        {
            CAssetGroomGroup& group = grooms[ 0 ].groups[ g ];
            const CAssetGroomGroup& read = result.grooms[ 0 ].groups[ g ];
            group.strandFirstPoint = read.strandFirstPoint; group.strandPointCount = read.strandPointCount; group.rootUVs = read.rootUVs; group.guide = read.guide;
            group.points = read.points; group.widths = read.widths; group.colours = read.colours; group.bindTriangles = read.bindTriangles;
            group.bindBarycentrics = read.bindBarycentrics; group.bindJoints = read.bindJoints; group.bindWeights = read.bindWeights;
        }
        CORE::CString groomProblem;
        const bool isGroomValid = grooms[ 0 ].IsValid( groomProblem );
        if ( !isGroomValid )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGltfClothGroomRig: the groom is not valid: " << groomProblem );
        ASSERT_TRUE( isGroomValid && SameGroomArrays( source.grooms[ 0 ], grooms[ 0 ] ) && "Hair_Ponytail" == grooms[ 0 ].name );

        ASSERT_TRUE( rigs[ 0 ].jointGroups.size() == result.rigLogics[ 0 ].jointGroups.size() && 1 == rigs[ 0 ].rbfSolvers.size() && 2 == rigs[ 0 ].rbfPoses.size() && 1 == result.rigLogics[ 0 ].rbfSolvers.size() && 2 == result.rigLogics[ 0 ].rbfPoses.size() );
        CAssetRigLogic& rig = rigs[ 0 ];
        const CAssetRigLogic& readRig = result.rigLogics[ 0 ];
        ASSERT_TRUE( rig.TakeArrays( readRig ) );
        rig.neutralTranslations = readRig.neutralTranslations; rig.neutralRotations = readRig.neutralRotations; rig.guiToRaw = readRig.guiToRaw; rig.rawToAnimatedMaps = readRig.rawToAnimatedMaps;
        rig.psdRows = readRig.psdRows; rig.psdColumns = readRig.psdColumns; rig.psdValues = readRig.psdValues; rig.jointGroups = readRig.jointGroups;
        rig.blendShapeLods = readRig.blendShapeLods; rig.blendShapeInputs = readRig.blendShapeInputs; rig.blendShapeOutputs = readRig.blendShapeOutputs; rig.animatedMapLods = readRig.animatedMapLods;
        CORE::CString rigProblem;
        const bool isRigValid = rig.IsValid( rigProblem );
        if ( !isRigValid )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGltfClothGroomRig: the rig logic is not valid: " << rigProblem );
        ASSERT_TRUE( isRigValid && SameRigArrays( source.rigLogics[ 0 ], rig ) && "FaceRig" == rig.name && 2 == rig.blendShapeToMorph.size() );
        // the solver facts come from the sidecar
        ASSERT_TRUE( "solver_a" == rig.rbfSolvers[ 0 ].name && 0.75f == rig.rbfSolvers[ 0 ].radius && 3 == rig.rbfSolvers[ 0 ].functionType && 1.5f == rig.rbfPoses[ 1 ].scale && "turn" == rig.rbfPoses[ 1 ].name &&
                     1 == rig.rbfPoseControls.size() && 2 == rig.rbfLodSolvers.size() && 1 == rig.rbfLodSolvers[ 0 ].size() && rig.rbfLodSolvers[ 1 ].empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: a scene without them writes no extension, no accessor for them and reads back none" )
    try
    {
        MakeWorkFolder( "cgrplain" );
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( plain, "work/cgrplain/out", result, report ) );
        const CORE::CString text = ReadVfsText( "work/cgrplain/out/plain.gltf" );
        ASSERT_TRUE( text.HasSubstr( "GUCEF_cloth" ) < 0 && text.HasSubstr( "GUCEF_groom" ) < 0 && text.HasSubstr( "GUCEF_rig_logic" ) < 0 );
        ASSERT_TRUE( result.cloths.empty() && result.grooms.empty() && result.rigLogics.empty() );

        // writing the same scene twice gives the same bytes, with the data and without
        MakeWorkFolder( "cgrdet" );
        CAssetScene source;
        BuildCarriageScene( source, "det" );
        CConversionReport reportA, reportB;
        ASSERT_TRUE( Export( source, "work/cgrdet/a", reportA ) && Export( source, "work/cgrdet/b", reportB ) );
        ASSERT_TRUE( SameBytes( "work/cgrdet/a/det.gltf", "work/cgrdet/b/det.gltf" ) && SameBytes( "work/cgrdet/a/det.bin", "work/cgrdet/b/det.bin" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: streams that do not divide into elements, empty arrays and an empty groom survive the round trip" )
    try
    {
        MakeWorkFolder( "cgredge" );
        CAssetScene source;
        BuildTriangleScene( source, "edge" );
        CAssetCloth odd;
        odd.name = "Odd";
        odd.simPositions.push_back( 1.0f ); odd.simPositions.push_back( 2.0f ); odd.simPositions.push_back( 3.0f ); odd.simPositions.push_back( 4.0f );    // 4 floats: no whole vertices
        odd.simTriangles.push_back( 7 ); odd.simTriangles.push_back( 8 );
        odd.simJoints.push_back( 1 ); odd.simJoints.push_back( 2 ); odd.simJoints.push_back( 3 );     // 3 values, no influences set
        odd.simWeights.push_back( 1.0f );
        source.cloths.push_back( odd );
        CAssetCloth none;
        none.name = "None";
        source.cloths.push_back( none );
        CAssetGroom emptyGroom;
        emptyGroom.name = "Bald";
        source.grooms.push_back( emptyGroom );
        CAssetGroom oneGroup;
        oneGroup.name = "Stubble";
        CAssetGroomGroup group;
        group.name = "Only";
        oneGroup.groups.push_back( group );
        source.grooms.push_back( oneGroup );
        CAssetRigLogic bare;
        bare.name = "Bare";
        source.rigLogics.push_back( bare );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/cgredge/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "cgredge/out/edge.gltf" ), problem ) );
        ASSERT_TRUE( 2 == result.cloths.size() && 2 == result.grooms.size() && 1 == result.rigLogics.size() );
        ASSERT_TRUE( SameClothArrays( odd, result.cloths[ 0 ] ) && SameClothArrays( none, result.cloths[ 1 ] ) );
        ASSERT_TRUE( result.grooms[ 0 ].groups.empty() && 1 == result.grooms[ 1 ].groups.size() && result.grooms[ 1 ].groups[ 0 ].points.empty() );
        ASSERT_TRUE( SameRigArrays( bare, result.rigLogics[ 0 ] ) && 0 == result.rigLogics[ 0 ].jointGroups.size() );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: an entry with an array that cannot be read is skipped with a report entry and the other entries are read" )
    try
    {
        MakeWorkFolder( "cgrbad" );
        CAssetScene source;
        BuildCarriageScene( source, "bad" );
        CConversionReport exportReport;
        ASSERT_TRUE( Export( source, "work/cgrbad/out", exportReport ) );
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( "work/cgrbad/out/bad.gltf", tree ) );
        CORE::CDataNode* extensions = tree.FindChild( "extensions" );
        ASSERT_TRUE( GUCEF_NULL != extensions );

        // the cloth 0: the triangles refer to an accessor that is not there
        CORE::CDataNode* cloth0 = GetElementOf( extensions->FindChild( "GUCEF_cloth" ), "cloths", 0 );
        ASSERT_TRUE( GUCEF_NULL != cloth0 );
        cloth0->SetAttribute( "simTriangles", (UInt32) 99999 );
        // the groom: the points refer to an accessor of the wrong component type (a 32 bit integer list)
        CORE::CDataNode* group0 = GetElementOf( GetElementOf( extensions->FindChild( "GUCEF_groom" ), "grooms", 0 ), "groups", 0 );
        CORE::CDataNode* cloth1 = GetElementOf( extensions->FindChild( "GUCEF_cloth" ), "cloths", 1 );
        ASSERT_TRUE( GUCEF_NULL != group0 && GUCEF_NULL != cloth1 );
        group0->SetAttribute( "points", cloth1->GetAttributeValueOrChildValueByName( "simTriangles" ).AsUInt32() );
        // the rig: a 16 bit table that refers to a list that holds values that do not fit
        CORE::CDataNode* rig0 = GetElementOf( extensions->FindChild( "GUCEF_rig_logic" ), "rigLogics", 0 );
        ASSERT_TRUE( GUCEF_NULL != rig0 );
        rig0->SetAttribute( "psdRows", cloth1->GetAttributeValueOrChildValueByName( "simJoints" ).AsUInt32() );
        ASSERT_TRUE( WriteWorkText( "cgrbad/out/bad.gltf", CCanonicalJson::ToJson( tree ) ) );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( Import( "work/cgrbad/out", "bad.gltf", result, report ) );
        ASSERT_TRUE( 2 == result.cloths.size() && 1 == result.grooms.size() && 1 == result.rigLogics.size() );
        ASSERT_TRUE( result.cloths[ 0 ].simPositions.empty() && result.cloths[ 0 ].simTriangles.empty() );                   // skipped as a whole
        ASSERT_TRUE( SameClothArrays( source.cloths[ 1 ], result.cloths[ 1 ] ) );                                            // the other cloth is read
        ASSERT_TRUE( result.grooms[ 0 ].groups.empty() );
        ASSERT_TRUE( result.rigLogics[ 0 ].neutralTranslations.empty() && result.rigLogics[ 0 ].psdRows.empty() && result.rigLogics[ 0 ].jointGroups.empty() );
        ASSERT_TRUE( 3 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothGroomRig: a truncated binary buffer is refused as a whole" )
    try
    {
        MakeWorkFolder( "cgrcut" );
        CAssetScene source;
        BuildCarriageScene( source, "cut" );
        CConversionReport exportReport;
        ASSERT_TRUE( Export( source, "work/cgrcut/out", exportReport ) );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( ReadVfsBytes( "work/cgrcut/out/cut.bin", bytes ) && bytes.GetDataSize() > 64 );
        ASSERT_TRUE( WriteWorkFile( "cgrcut/out/cut.bin", bytes.GetConstBufferPtr(), bytes.GetDataSize() / 2 ) );
        CConversionReport report;
        CAssetScene result;
        ASSERT_FALSE( Import( "work/cgrcut/out", "cut.gltf", result, report ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
