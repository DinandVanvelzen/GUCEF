/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#include "gucefANIMATION_CRigLogicRotation.h"
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestRigSupport.h"

#include "TestRigLogic.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 Tolerance = 1.0e-5f;

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b, Float32 tolerance = Tolerance )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static const Float32 HalfPi = 1.57079632679489661923f;
static const Float32 PiValue = 3.14159265358979323846f;

/** Writes the definition as a data node document and reads it back into 'read' */
static bool
RoundTrip( const CRigLogicDefinition& definition, CRigLogicDefinition& read, CORE::CString& problem )
{
    CORE::CDataNode tree;
    if ( !definition.Serialize( tree ) )
        return false;
    CORE::CDataNode copy( tree );
    return read.Deserialize( copy, problem );
}

/** A solver of 'inputs' inputs; 'values' holds targets x inputs target values, pose index t for target t */
static CRigLogicDefinition::SRbfSolver
MakeSolver( UInt32 inputs, UInt32 targets, const Float32* values, UInt32 solverType, UInt32 distance, UInt32 function, Float32 radius )
{
    CRigLogicDefinition::SRbfSolver solver;
    solver.name = "synthetic";
    for ( UInt32 i=0; i<inputs; ++i )
        solver.rawControlIndices.push_back( (UInt16) i );
    for ( UInt32 t=0; t<targets; ++t )
        solver.poseIndices.push_back( (UInt16) t );
    solver.targetValues.assign( values, values + inputs * targets );
    solver.solverType = (UInt16) solverType;
    solver.distanceMethod = (UInt16) distance;
    solver.functionType = (UInt16) function;
    solver.radius = radius;
    return solver;
}

/*-------------------------------------------------------------------------*/

/** Sets up the solver with scales of 1 (or 'scales') and gives the weights for the input; false when the set up is refused */
static bool
SolveOne( const CRigLogicDefinition::SRbfSolver& definition, const Float32* input, Float32* weights, const Float32* scales = GUCEF_NULL, Float32* radius = GUCEF_NULL )
{
    const size_t targets = definition.poseIndices.size();
    CRigLogicRbfSolver::TFloat32Vector poseScales( targets, 1.0f );
    if ( GUCEF_NULL != scales )
        poseScales.assign( scales, scales + targets );
    CRigLogicRbfSolver solver;
    CORE::CString problem;
    if ( !solver.Setup( definition, poseScales, problem ) )
        return false;
    if ( GUCEF_NULL != radius )
        *radius = solver.GetRadius();
    GUCEF::vector< Float32 > in( input, input + definition.rawControlIndices.size() );
    GUCEF::vector< Float32 > scratch( targets, 0.0f );
    solver.Solve( &in[ 0 ], &scratch[ 0 ], weights );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A rotation about an axis (0 x, 1 y, 2 z) as the quaternion xyzw at 'out' */
static void
AxisQuaternion( UInt32 axis, Float32 degrees, Float32* out )
{
    const Float32 half = degrees * PiValue / 360.0f;
    out[ 0 ] = out[ 1 ] = out[ 2 ] = 0.0f;
    out[ axis ] = sinf( half );
    out[ 3 ] = cosf( half );
}

/*-------------------------------------------------------------------------*/

static void
AddRow( CRigLogicDefinition::SConditionalTable& table, UInt16 input, UInt16 output, Float32 from, Float32 to, Float32 slope, Float32 cut )
{
    table.inputs.push_back( input );
    table.outputs.push_back( output );
    table.from.push_back( from );
    table.to.push_back( to );
    table.slope.push_back( slope );
    table.cut.push_back( cut );
}

/*-------------------------------------------------------------------------*/

/**
 *  A rig of 3 joints (jaw, brow, ghost: the skeleton of the tests has no ghost), 2 GUI controls, 3 raw controls, 2 PSD
 *  values, 2 blend shapes and 2 animated maps. The inputs vector is [ r0 r1 r2 p0 p1 ]:
 *    guiToRaw: r0 = g0 on [0,1]; r1 = 2 g0 - 1 on [0.5,1]; r2 = 0.5 g1 + 0.25 on [0,1], plus g1 on [0.9,1]
 *    PSD: p0 = ( r0 * 1 ) * ( r1 * 2 ), p1 = r2 * 0.5
 *    jaw group (rows ty, rx; inputs r0, p0): [ 1 0.5 ; 10 -5 ], LODs 2 then 1 rows
 *    brow group (rows tz, sy; inputs r2, p1): [ 2 4 ; 0.1 1 ], one LOD of 2 rows
 *    blend shapes: bs_mouth = r1, bs_brow = p1; LODs 2 then 1 entries
 *    animated maps: wm_a += 2 r2 - 0.5 on [0.3,1]; wm_b += 3 p0 on [0,1]; wm_a += r0 on [0.9,1]; LODs 3 then 1 entries
 */
static CRigLogicDefinition::SContent
MakeContent( void )
{
    CRigLogicDefinition::SContent c;
    c.name = "synthetic";
    c.lodCount = 2;
    c.guiControls.push_back( "CTRL_expressions.mouthOpen" );
    c.guiControls.push_back( "CTRL_expressions.browUp" );
    c.rawControls.push_back( "raw_a" );
    c.rawControls.push_back( "raw_b" );
    c.rawControls.push_back( "raw_c" );
    c.blendShapes.push_back( "bs_mouth" );
    c.blendShapes.push_back( "bs_brow" );
    c.animatedMaps.push_back( "wm_a" );
    c.animatedMaps.push_back( "wm_b" );
    c.jointNames.push_back( "jaw" );
    c.jointNames.push_back( "brow" );
    c.jointNames.push_back( "ghost" );

    const Float32 translations[ 9 ] = { 0.0f, -1.5f, 0.25f,   0.5f, 2.0f, 3.0f,   0.0f, 0.0f, 0.0f };
    const Float32 rotations[ 9 ] = { 0.0f, 90.0f, 0.0f,   0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 0.0f };
    c.neutralTranslations.assign( translations, translations + 9 );
    c.neutralRotations.assign( rotations, rotations + 9 );
    c.rotationOrder = "XYZ";

    AddRow( c.guiToRaw, 0, 0, 0.0f, 1.0f, 1.0f, 0.0f );
    AddRow( c.guiToRaw, 0, 1, 0.5f, 1.0f, 2.0f, -1.0f );
    AddRow( c.guiToRaw, 1, 2, 0.0f, 1.0f, 0.5f, 0.25f );
    AddRow( c.guiToRaw, 1, 2, 0.9f, 1.0f, 1.0f, 0.0f );

    c.psdCount = 2;
    c.psdRows.push_back( 0 ); c.psdColumns.push_back( 0 ); c.psdValues.push_back( 1.0f );
    c.psdRows.push_back( 0 ); c.psdColumns.push_back( 1 ); c.psdValues.push_back( 2.0f );
    c.psdRows.push_back( 1 ); c.psdColumns.push_back( 2 ); c.psdValues.push_back( 0.5f );

    c.jointRows = 27;
    c.jointColumns = 5;

    CRigLogicDefinition::SJointGroup jaw;
    jaw.lods.push_back( 2 ); jaw.lods.push_back( 1 );
    jaw.inputs.push_back( 0 ); jaw.inputs.push_back( 3 );
    jaw.outputs.push_back( 1 ); jaw.outputs.push_back( 3 );
    jaw.values.push_back( 1.0f ); jaw.values.push_back( 0.5f ); jaw.values.push_back( 10.0f ); jaw.values.push_back( -5.0f );
    jaw.joints.push_back( 0 );
    c.jointGroups.push_back( jaw );

    CRigLogicDefinition::SJointGroup brow;
    brow.lods.push_back( 2 );
    brow.inputs.push_back( 2 ); brow.inputs.push_back( 4 );
    brow.outputs.push_back( 11 ); brow.outputs.push_back( 16 );
    brow.values.push_back( 2.0f ); brow.values.push_back( 4.0f ); brow.values.push_back( 0.1f ); brow.values.push_back( 1.0f );
    brow.joints.push_back( 1 );
    c.jointGroups.push_back( brow );

    c.blendShapeLods.push_back( 2 ); c.blendShapeLods.push_back( 1 );
    c.blendShapeInputs.push_back( 1 ); c.blendShapeOutputs.push_back( 0 );
    c.blendShapeInputs.push_back( 4 ); c.blendShapeOutputs.push_back( 1 );

    AddRow( c.rawToAnimatedMaps, 2, 0, 0.3f, 1.0f, 2.0f, -0.5f );
    AddRow( c.rawToAnimatedMaps, 3, 1, 0.0f, 1.0f, 3.0f, 0.0f );
    AddRow( c.rawToAnimatedMaps, 0, 0, 0.9f, 1.0f, 1.0f, 0.0f );
    c.animatedMapLods.push_back( 3 ); c.animatedMapLods.push_back( 1 );
    return c;
}

/*-------------------------------------------------------------------------*/

static void
SetMouthAndBrow( CRigLogicInstance& instance, Float32 mouth, Float32 brow )
{
    instance.SetGuiControl( "CTRL_expressions.mouthOpen", mouth );
    instance.SetGuiControl( "CTRL_expressions.browUp", brow );
}

/*-------------------------------------------------------------------------*/

/** The skeleton of the modifier tests: root with jaw and brow, in a neutral pose of translations only */
static bool
MakeFaceSkeleton( CSkeletonDefinition& skeleton )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 0.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "jaw", "root", TVector( 0.0f, -1.5f, 0.25f ), TQuaternion() );
    rig.AddAt( "brow", "root", TVector( 0.5f, 2.0f, 3.0f ), TQuaternion() );
    return rig.Build( skeleton, "test/face" );
}

/**
 *  The rotation that the modifier gives the jaw of an Euler or quaternion joint in the neutral base: neutral angles, delta rows of one control at 1,
 *  the sequence, the signs and the space (a column-major 3x3 matrix and its determinant) of the definition
 */
static bool
EvaluateJaw( const Float32 neutral[ 3 ], const Float32 rows[ 3 ], const char* sequence, const Float32* signs, const Float32* space, Float32 determinant, bool quaternionJoint, TQuaternion& result )
{
    CSkeletonDefinition skeleton;
    if ( !MakeFaceSkeleton( skeleton ) )
        return false;
    CRigLogicDefinition::SContent c;
    c.name = "space";
    c.lodCount = 1;
    c.rawControls.push_back( "r0" );
    c.jointNames.push_back( "jaw" );
    c.neutralTranslations.assign( 3, 0.0f );
    c.neutralRotations.assign( neutral, neutral + 3 );
    c.rotationOrder = sequence;
    if ( GUCEF_NULL != signs )
        c.rotationSigns.assign( signs, signs + 3 );
    if ( GUCEF_NULL != space )
    {
        c.quaternionSpace.assign( space, space + 9 );
        c.quaternionSpaceDeterminant = determinant;
    }
    if ( quaternionJoint )
        c.jointRotationRepresentations.assign( 1, CRigLogicDefinition::ROTATION_QUATERNION );
    c.jointRows = 9;
    c.jointColumns = 1;
    CRigLogicDefinition::SJointGroup group;
    group.lods.push_back( 3 );
    group.inputs.push_back( 0 );
    group.outputs.push_back( 3 ); group.outputs.push_back( 4 ); group.outputs.push_back( 5 );
    group.values.assign( rows, rows + 3 );
    group.joints.push_back( 0 );
    c.jointGroups.push_back( group );
    CRigLogicDefinition definition;
    definition.SetContent( c );
    CORE::CString problem;
    CORE::CDataNode settings;
    settings.SetAttribute( "base", "neutral" );
    CAnimationParameterBlock parameters;
    CModelSpacePose model;
    CRigLogicPoseModifier modifier;
    if ( !definition.IsValid( problem ) || !modifier.LoadConfig( settings ) || !modifier.SetDefinition( definition, problem ) || !modifier.Bind( skeleton, GUCEF_NULL, problem ) )
        return false;
    modifier.GetInstance().SetRawControl( 0, 1.0f );
    modifier.Update( 0.016f, parameters );
    CPose pose;
    skeleton.GetBindPose( pose );
    modifier.Apply( pose, model, 1.0f );
    result = pose.GetRotation( (UInt32) skeleton.FindBone( "jaw" ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigLogicTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigLogic: A synthetic definition is valid and the checks refuse broken ones" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( 3 == definition.GetJointCount() );

        CRigLogicDefinition::SContent broken = MakeContent();
        broken.jointGroups[ 0 ].values.pop_back();
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.blendShapeOutputs[ 1 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.psdColumns[ 0 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.jointRows = 18;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = MakeContent();
        broken.jointGroups[ 1 ].lods[ 0 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        CRigLogicInstance instance;
        ASSERT_FALSE( instance.Bind( definition ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The GUI mapping, PSD values, joint deltas, blend shape and animated map weights match the hand computation" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        ASSERT_TRUE( 2 == instance.GetGuiControlCount() && 3 == instance.GetRawControlCount() && 2 == instance.GetPsdCount() );

        // g0 = 0.8, g1 = 0.4: raw [ 0.8, 2*0.8-1 = 0.6, 0.5*0.4+0.25 = 0.45 ]; p0 = 0.8*1 * 0.6*2 = 0.96, p1 = 0.45*0.5 = 0.225
        SetMouthAndBrow( instance, 0.8f, 0.4f );
        instance.Evaluate( 0 );
        const Float32* inputs = instance.GetInputs();
        ASSERT_TRUE( Near( inputs[ 0 ], 0.8f ) && Near( inputs[ 1 ], 0.6f ) && Near( inputs[ 2 ], 0.45f ) );
        ASSERT_TRUE( Near( inputs[ 3 ], 0.96f ) && Near( inputs[ 4 ], 0.225f ) );

        // jaw ty = 1*0.8 + 0.5*0.96 = 1.28, rx = 10*0.8 - 5*0.96 = 3.2; brow tz = 2*0.45 + 4*0.225 = 1.8, sy = 0.1*0.45 + 1*0.225 = 0.27
        const Float32* deltas = instance.GetJointDeltas();
        for ( UInt32 o=0; o<27; ++o )
        {
            Float32 expected = 0.0f;
            expected = 1 == o ? 1.28f : expected;
            expected = 3 == o ? 3.2f : expected;
            expected = 11 == o ? 1.8f : expected;
            expected = 16 == o ? 0.27f : expected;
            ASSERT_TRUE( Near( deltas[ o ], expected ) );
        }

        // bs_mouth = r1 = 0.6, bs_brow = p1 = 0.225
        ASSERT_TRUE( Near( instance.GetBlendShapeWeights()[ 0 ], 0.6f ) && Near( instance.GetBlendShapeWeights()[ 1 ], 0.225f ) );

        // wm_a = 2*0.45 - 0.5 = 0.4 (r0 = 0.8 is outside [0.9,1]); wm_b = 3*0.96 = 2.88 limited to 1
        ASSERT_TRUE( Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) && Near( instance.GetAnimatedMapWeights()[ 1 ], 1.0f ) );

        // the same controls give the same bits
        const Float32 first = instance.GetJointDeltas()[ 1 ];
        instance.Evaluate( 0 );
        ASSERT_TRUE( first == instance.GetJointDeltas()[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: A LOD cuts rows, entries and table entries; a LOD past the last uses the last" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        SetMouthAndBrow( instance, 0.8f, 0.4f );

        // LOD 1: the jaw group keeps its first row (ty = 1.28), rx is cut; blend shape 1 is cut; wm_b is cut
        for ( UInt32 lod=1; lod<4; ++lod )
        {
            instance.Evaluate( lod );
            ASSERT_TRUE( Near( instance.GetJointDeltas()[ 1 ], 1.28f ) && 0.0f == instance.GetJointDeltas()[ 3 ] );
            ASSERT_TRUE( Near( instance.GetJointDeltas()[ 11 ], 1.8f ) && Near( instance.GetJointDeltas()[ 16 ], 0.27f ) );
            ASSERT_TRUE( Near( instance.GetBlendShapeWeights()[ 0 ], 0.6f ) && 0.0f == instance.GetBlendShapeWeights()[ 1 ] );
            ASSERT_TRUE( Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) && 0.0f == instance.GetAnimatedMapWeights()[ 1 ] );
        }

        // back to LOD 0: everything returns
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 3 ], 3.2f ) && Near( instance.GetBlendShapeWeights()[ 1 ], 0.225f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: Raw controls set directly bypass the mapping, rows outside their range add nothing and raw limiting follows the definition" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );

        ASSERT_TRUE( instance.SetRawControl( "raw_a", 1.0f ) && instance.SetRawControl( "raw_b", 0.5f ) && instance.SetRawControl( "raw_c", 0.0f ) );
        ASSERT_FALSE( instance.SetRawControl( "missing", 1.0f ) || instance.SetRawControl( 3, 1.0f ) || instance.SetGuiControl( 2, 1.0f ) );
        instance.Evaluate( 0 );
        // p0 = 1*1 * 0.5*2 = 1; jaw ty = 1*1 + 0.5*1 = 1.5, rx = 10 - 5 = 5
        ASSERT_TRUE( Near( instance.GetInputs()[ 3 ], 1.0f ) && Near( instance.GetJointDeltas()[ 1 ], 1.5f ) && Near( instance.GetJointDeltas()[ 3 ], 5.0f ) );

        // g1 = 1 sums two rows into r2: 0.5 + 0.25 + 1 = 1.75, limited to 1 (or kept)
        instance.SetGuiControl( "CTRL_expressions.browUp", 1.0f );
        instance.SetGuiControl( "CTRL_expressions.mouthOpen", 0.0f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 2 ], 1.0f ) && Near( instance.GetInputs()[ 1 ], 0.0f ) );

        CRigLogicDefinition::SContent unlimited = MakeContent();
        unlimited.clampRawControls = false;
        CRigLogicDefinition other;
        other.SetContent( unlimited );
        CRigLogicInstance unlimitedInstance;
        ASSERT_TRUE( unlimitedInstance.Bind( other ) );
        unlimitedInstance.SetGuiControl( "CTRL_expressions.browUp", 1.0f );
        unlimitedInstance.Evaluate( 0 );
        ASSERT_TRUE( Near( unlimitedInstance.GetInputs()[ 2 ], 1.75f ) );

        instance.Reset();
        instance.Evaluate( 0 );
        ASSERT_TRUE( 0.0f == instance.GetJointDeltas()[ 1 ] && 0.0f == instance.GetInputs()[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The .guprig document form round trips and every damage is refused" )
    try
    {
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        CORE::CDataNode tree;
        CORE::CString problem;
        ASSERT_TRUE( definition.Serialize( tree ) );
        ASSERT_TRUE( GUCEF_DATATYPE_OBJECT == tree.GetNodeType() && "riglogic" == tree.GetAttributeValueOrChildValueByName( "format" ).AsString() && "base64-le" == tree.GetAttributeValueOrChildValueByName( "encoding" ).AsString() );

        // the arrays are base64 text of little-endian values: the jaw group holds the floats 1 0.5 10 -5 for 2 rows of 2 inputs
        const CORE::CDataNode* groups = tree.FindChild( "jointGroups" );
        ASSERT_TRUE( GUCEF_NULL != groups && 2 == groups->GetNrOfDirectChildNodes() );
        const CORE::CString values = groups->GetFirstChild()->GetAttributeValueOrChildValueByName( "values" ).AsString();
        ASSERT_TRUE( CORE::CString( "AACAPwAAAD8AACBBAACgwA==" ) == values );

        CRigLogicDefinition read;
        ASSERT_TRUE( RoundTrip( definition, read, problem ) );
        CORE::CDataNode again;
        ASSERT_TRUE( read.Serialize( again ) && again == tree );
        ASSERT_TRUE( read.GetContent().jointNames.size() == 3 && read.GetContent().jointNames[ 1 ] == "brow" && "XYZ" == read.GetContent().rotationOrder );

        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( read ) );
        SetMouthAndBrow( instance, 0.8f, 0.4f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 3 ], 3.2f ) && Near( instance.GetAnimatedMapWeights()[ 0 ], 0.4f ) );

        // an array that is not base64 of little-endian values of its type, a document of another format, an unknown encoding
        {
            CORE::CDataNode damaged( tree );
            CRigLogicDefinition target;
            damaged.FindChild( "jointGroups" )->GetFirstChild()->SetAttribute( "values", CORE::CString( "AACAPwAAAD8AACBBAA==" ) );      // 14 bytes: no whole floats
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "values" ) >= 0 );
            damaged.FindChild( "jointGroups" )->GetFirstChild()->SetAttribute( "values", CORE::CString( "not base64 !!" ) );
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( target.GetContent().name.IsNULLOrEmpty() );                                         // unchanged when it fails
        }
        {
            CORE::CDataNode other( tree );
            other.SetAttribute( "format", CORE::CString( "muscletable" ) );
            CRigLogicDefinition target;
            ASSERT_FALSE( target.Deserialize( other, problem ) );
            CORE::CDataNode encoding( tree );
            encoding.SetAttribute( "encoding", CORE::CString( "base64-be" ) );
            ASSERT_FALSE( target.Deserialize( encoding, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "base64-be" ) >= 0 );
        }
        // an array that is cut short leaves the sizes inconsistent: refused by IsValid() with the reason
        {
            CORE::CDataNode cut( tree );
            cut.SetAttribute( "psdValues", CORE::CString( "AACAPw==" ) );
            CRigLogicDefinition target;
            ASSERT_FALSE( target.Deserialize( cut, problem ) );
            ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        }

        // a definition that is not valid is read back as not valid, never accepted
        CRigLogicDefinition::SContent broken = MakeContent();
        broken.psdValues.pop_back();
        CRigLogicDefinition invalid;
        invalid.SetContent( broken );
        CRigLogicDefinition target;
        ASSERT_FALSE( RoundTrip( invalid, target, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: Solver inputs follow the PSD values in the input vector: joint groups, blend shapes and animated maps reach them, indices beyond are refused" )
    try
    {
        // 3 raw controls, 2 PSD values, 2 solver inputs: inputs 5 and 6 are solver inputs
        CRigLogicDefinition::SContent content = MakeContent();
        content.solverInputCount = 2;
        content.jointColumns = 7;
        CRigLogicDefinition::SJointGroup rbf;
        rbf.lods.push_back( 2 );
        rbf.inputs.push_back( 5 ); rbf.inputs.push_back( 6 );
        rbf.outputs.push_back( 2 ); rbf.outputs.push_back( 5 );
        rbf.values.push_back( 3.0f ); rbf.values.push_back( 1.0f ); rbf.values.push_back( -1.0f ); rbf.values.push_back( 4.0f );
        rbf.joints.push_back( 0 );
        content.jointGroups.push_back( rbf );
        content.blendShapes.push_back( "bs_rbf" );
        content.blendShapeLods[ 0 ] = 3;
        content.blendShapeInputs.push_back( 6 ); content.blendShapeOutputs.push_back( 2 );
        content.animatedMaps.push_back( "wm_rbf" );
        AddRow( content.rawToAnimatedMaps, 5, 2, 0.0f, 1.0f, 1.0f, 0.0f );
        content.animatedMapLods[ 0 ] = 4;

        CRigLogicDefinition definition;
        definition.SetContent( content );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );

        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        ASSERT_TRUE( 3 == instance.GetRawControlCount() && 2 == instance.GetPsdCount() && 2 == instance.GetSolverInputCount() );
        ASSERT_TRUE( instance.SetSolverInput( 0, 0.5f ) && instance.SetSolverInput( 1, 0.25f ) );
        ASSERT_FALSE( instance.SetSolverInput( 2, 1.0f ) );
        instance.SetRawControl( 0, 0.0f );
        instance.Evaluate( 0 );

        // the solver inputs sit after the raw controls and PSD values and survive Evaluate()
        ASSERT_TRUE( Near( instance.GetInputs()[ 5 ], 0.5f ) && Near( instance.GetInputs()[ 6 ], 0.25f ) );
        // joint 0: tz = 3*0.5 + 1*0.25 = 1.75, rz = -1*0.5 + 4*0.25 = 0.5
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 2 ], 1.75f ) && Near( instance.GetJointDeltas()[ 5 ], 0.5f ) );
        ASSERT_TRUE( Near( instance.GetBlendShapeWeights()[ 2 ], 0.25f ) );
        ASSERT_TRUE( Near( instance.GetAnimatedMapWeights()[ 2 ], 0.5f ) );

        instance.Reset();
        ASSERT_TRUE( Near( instance.GetInputs()[ 5 ], 0.0f ) && Near( instance.GetInputs()[ 6 ], 0.0f ) );

        // the file form keeps the solver input count
        CRigLogicDefinition read;
        ASSERT_TRUE( RoundTrip( definition, read, problem ) );
        ASSERT_TRUE( 2 == read.GetContent().solverInputCount && 7 == read.GetContent().jointColumns );

        // an input beyond the raw controls, PSD values and solver inputs is refused everywhere
        CRigLogicDefinition::SContent broken = content;
        broken.jointGroups[ 2 ].inputs[ 1 ] = 7;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = content;
        broken.blendShapeInputs[ 2 ] = 7;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = content;
        broken.rawToAnimatedMaps.inputs[ 3 ] = 7;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        // a column count that omits the solver inputs is refused, as is a solver input count that the columns do not include
        broken = content;
        broken.jointColumns = 5;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = content;
        broken.solverInputCount = 0;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: A PSD entry reads a raw control or a solver input, never a PSD value" )
    try
    {
        // 3 raw controls (0..2), 2 PSD values (3, 4), 2 solver inputs (5, 6): p1 = r2 * 0.5 * ( s0 * 3 )
        CRigLogicDefinition::SContent content = MakeContent();
        content.solverInputCount = 2;
        content.jointColumns = 7;
        content.psdRows.push_back( 1 ); content.psdColumns.push_back( 5 ); content.psdValues.push_back( 3.0f );

        CRigLogicDefinition definition;
        definition.SetContent( content );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );

        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        ASSERT_TRUE( instance.SetSolverInput( 0, 0.5f ) );
        instance.SetRawControl( 2, 1.0f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 4 ], 1.0f * 0.5f * ( 0.5f * 3.0f ) ) );

        // the file form keeps the entry
        CRigLogicDefinition read;
        ASSERT_TRUE( RoundTrip( definition, read, problem ) );
        ASSERT_TRUE( 5 == read.GetContent().psdColumns.back() );

        // a PSD value as column and a column beyond the inputs are refused
        CRigLogicDefinition::SContent broken = content;
        broken.psdColumns.back() = 4;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        broken = content;
        broken.psdColumns.back() = 7;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The modifier adds the deltas to the pose, half of them at weight 0.5, and reports the weights" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );
        const UInt32 brow = (UInt32) skeleton.FindBone( "brow" );

        CPoseModifierRegistry registry;
        ASSERT_TRUE( registry.IsRegistered( "rigLogic" ) );
        CORE::CString problem;
        CORE::CDataNode settings;
        CPoseModifierRegistry::TProductPtr product = registry.CreateConfigured( "rigLogic", settings, problem );
        ASSERT_TRUE( !product.IsNULL() && product->GetClassTypeName() == "GUCEF::ANIMATION::CRigLogicPoseModifier" );
        CRigLogicPoseModifier& modifier = static_cast< CRigLogicPoseModifier& >( *product );

        // no definition yet
        CAnimationParameterBlock parameters;
        ASSERT_FALSE( modifier.Bind( skeleton, GUCEF_NULL, problem ) );

        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        ASSERT_TRUE( modifier.SetDefinition( definition, problem ) );

        struct SSink : public CIRigLogicWeightSink
        {
            Float32 shapes[ 2 ];
            Float32 maps[ 2 ];
            UInt32 calls;
            SSink( void ) : calls( 0 ) { shapes[ 0 ] = shapes[ 1 ] = maps[ 0 ] = maps[ 1 ] = -1.0f; }
            virtual void OnRigLogicWeights( const CRigLogicDefinition&, const Float32* s, UInt32 sc, const Float32* m, UInt32 mc )
            {
                ++calls;
                if ( 2 == sc && 2 == mc )
                {
                    shapes[ 0 ] = s[ 0 ]; shapes[ 1 ] = s[ 1 ];
                    maps[ 0 ] = m[ 0 ]; maps[ 1 ] = m[ 1 ];
                }
            }
        } sink;
        modifier.SetWeightSink( &sink );

        // the parameters named like the GUI controls, with an underscore for the dot
        CAnimationParameterBlock::SParameterInfo info;
        info.type = ANIMATIONPARAMETERTYPE_FLOAT;
        info.name = "CTRL_expressions_mouthOpen";
        const UInt32 mouthParameter = parameters.AddParameter( info );
        info.name = "CTRL_expressions_browUp";
        const UInt32 browParameter = parameters.AddParameter( info );
        info.name = "unrelated";
        parameters.AddParameter( info );
        ASSERT_TRUE( modifier.BindParameters( parameters, problem ) && modifier.Bind( skeleton, GUCEF_NULL, problem ) );
        parameters.SetFloat( mouthParameter, 0.8f );
        parameters.SetFloat( browParameter, 0.4f );
        modifier.Update( 0.016f, parameters );

        CPose full;
        CPose half;
        CPose none;
        skeleton.GetBindPose( full );
        skeleton.GetBindPose( half );
        skeleton.GetBindPose( none );
        CModelSpacePose model;
        modifier.Apply( full, model, 1.0f );
        modifier.Apply( half, model, 0.5f );
        modifier.Apply( none, model, 0.0f );

        const TVector jawBind = skeleton.GetBone( jaw ).bindLocal.position;
        const TVector browBind = skeleton.GetBone( brow ).bindLocal.position;
        // jaw: ty +1.28, rotation 3.2 degrees about X: ( sin 1.6, 0, 0, cos 1.6 )
        ASSERT_TRUE( Near( full.GetTranslation( jaw ).y, jawBind.y + 1.28f ) && Near( full.GetTranslation( jaw ).x, jawBind.x ) );
        ASSERT_TRUE( Near( full.GetRotation( jaw ).x, 0.02792164f, 1.0e-5f ) && Near( full.GetRotation( jaw ).w, 0.99961012f, 1.0e-5f ) &&
                     Near( full.GetRotation( jaw ).y, 0.0f ) && Near( full.GetRotation( jaw ).z, 0.0f ) );
        // brow: tz +1.8, sy + 0.27
        ASSERT_TRUE( Near( full.GetTranslation( brow ).z, browBind.z + 1.8f ) && Near( full.GetScale( brow ).y, 1.27f ) && Near( full.GetScale( brow ).x, 1.0f ) );
        // half: 0.64 and 1.6 degrees: ( sin 0.8, 0, 0, cos 0.8 ), 0.9, 0.135
        ASSERT_TRUE( Near( half.GetTranslation( jaw ).y, jawBind.y + 0.64f ) && Near( half.GetRotation( jaw ).x, 0.01396218f, 1.0e-5f ) && Near( half.GetRotation( jaw ).w, 0.99990252f, 1.0e-5f ) );
        ASSERT_TRUE( Near( half.GetTranslation( brow ).z, browBind.z + 0.9f ) && Near( half.GetScale( brow ).y, 1.135f ) );
        // weight 0 leaves the pose
        ASSERT_TRUE( Near( none.GetTranslation( jaw ).y, jawBind.y ) && Near( none.GetRotation( jaw ).x, 0.0f ) && Near( none.GetScale( brow ).y, 1.0f ) );

        // the sink got the weights of the last call (weight 0): scaled to 0; of the call before: half
        ASSERT_TRUE( 3 == sink.calls && 0.0f == sink.shapes[ 0 ] && 0.0f == sink.maps[ 1 ] );
        modifier.Apply( half, model, 0.5f );
        ASSERT_TRUE( Near( sink.shapes[ 0 ], 0.3f ) && Near( sink.shapes[ 1 ], 0.1125f ) && Near( sink.maps[ 0 ], 0.2f ) && Near( sink.maps[ 1 ], 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic: The neutral base sums Euler angles or composes a quaternion neutral, and blends with the incoming pose" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );

        CORE::CString problem;
        CORE::CDataNode settings;
        settings.SetAttribute( "base", "neutral" );
        CAnimationParameterBlock parameters;
        CModelSpacePose model;

        // Euler neutral ( 0, 90, 0 ) plus the delta ( 3.2, 0, 0 ): Ry( 90 ) after Rx( 3.2 ) about the fixed axes
        CRigLogicPoseModifier euler;
        CRigLogicDefinition definition;
        definition.SetContent( MakeContent() );
        ASSERT_TRUE( euler.LoadConfig( settings ) && euler.SetDefinition( definition, problem ) && euler.Bind( skeleton, GUCEF_NULL, problem ) );
        SetMouthAndBrow( euler.GetInstance(), 0.8f, 0.4f );
        euler.Update( 0.016f, parameters );
        CPose pose;
        skeleton.GetBindPose( pose );
        euler.Apply( pose, model, 1.0f );
        ASSERT_TRUE( Near( pose.GetRotation( jaw ).x, 0.01974358f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).y, 0.70683109f, 1.0e-4f ) &&
                     Near( pose.GetRotation( jaw ).z, -0.01974358f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).w, 0.70683109f, 1.0e-4f ) );
        // neutral translation ( 0, -1.5, 0.25 ) plus ( 0, 1.28, 0 )
        ASSERT_TRUE( Near( pose.GetTranslation( jaw ).y, -1.5f + 1.28f ) && Near( pose.GetTranslation( jaw ).z, 0.25f ) );

        // a quaternion neutral qy( 90 ) takes the delta qx( 3.2 ) on top: qx * qy
        CRigLogicDefinition::SContent quaternionContent = MakeContent();
        quaternionContent.neutralRotationsAreQuaternions = true;
        const Float32 rotations[ 12 ] = { 0.0f, 0.70710678f, 0.0f, 0.70710678f,   0.0f, 0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 0.0f, 1.0f };
        quaternionContent.neutralRotations.assign( rotations, rotations + 12 );
        CRigLogicDefinition quaternionDefinition;
        quaternionDefinition.SetContent( quaternionContent );
        CRigLogicPoseModifier composed;
        ASSERT_TRUE( composed.LoadConfig( settings ) && composed.SetDefinition( quaternionDefinition, problem ) && composed.Bind( skeleton, GUCEF_NULL, problem ) );
        SetMouthAndBrow( composed.GetInstance(), 0.8f, 0.4f );
        composed.Update( 0.016f, parameters );
        CPose second;
        skeleton.GetBindPose( second );
        composed.Apply( second, model, 1.0f );
        ASSERT_TRUE( Near( second.GetRotation( jaw ).x, 0.01974358f, 1.0e-4f ) && Near( second.GetRotation( jaw ).y, 0.70683109f, 1.0e-4f ) &&
                     Near( second.GetRotation( jaw ).z, 0.01974358f, 1.0e-4f ) && Near( second.GetRotation( jaw ).w, 0.70683109f, 1.0e-4f ) );

        // weight 0.5 halves the translation change from the incoming pose (the bind pose here)
        CPose blended;
        skeleton.GetBindPose( blended );
        const TVector bind = skeleton.GetBone( jaw ).bindLocal.position;
        composed.Apply( blended, model, 0.5f );
        ASSERT_TRUE( Near( blended.GetTranslation( jaw ).y, bind.y + 0.5f * ( -1.5f + 1.28f - bind.y ), 1.0e-4f ) );

        // an unknown setting value is refused
        CORE::CDataNode wrong;
        wrong.SetAttribute( "base", "elsewhere" );
        CRigLogicPoseModifier refused;
        ASSERT_FALSE( refused.LoadConfig( wrong ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic Euler convention: the sequence letters are the order of application about the fixed axes, first letter first, for every sequence, in the quaternion joints and in the Euler path of the modifier" )
    try
    {
        // the quaternions of Euler angles ( 30, 45, 60 ) degrees from the formulas of tdm::quat (xyzw); the reading in which the
        // letters name moving axes (intrinsic, Rx * Ry * Rz as column matrices) gives the other row of each pair
        static const char* const names[ 6 ] = { "XYZ", "XZY", "YXZ", "YZX", "ZXY", "ZYX" };
        static const Float32 expected[ 6 ][ 4 ] = {
            { 0.0222600f, 0.4396797f, 0.3604234f, 0.8223632f },
            { 0.3919038f, 0.4396797f, 0.3604234f, 0.7233174f },
            { 0.0222600f, 0.4396797f, 0.5319757f, 0.7233174f },
            { 0.0222600f, 0.2005621f, 0.5319757f, 0.8223632f },
            { 0.3919038f, 0.2005621f, 0.3604234f, 0.8223632f },
            { 0.3919038f, 0.2005621f, 0.5319757f, 0.7233174f } };
        static const Float32 intrinsic[ 6 ][ 4 ] = {
            { 0.3919038f, 0.2005621f, 0.5319757f, 0.7233174f },
            { 0.0222600f, 0.2005621f, 0.5319757f, 0.8223632f },
            { 0.3919038f, 0.2005621f, 0.3604234f, 0.8223632f },
            { 0.3919038f, 0.4396797f, 0.3604234f, 0.7233174f },
            { 0.0222600f, 0.4396797f, 0.5319757f, 0.7233174f },
            { 0.0222600f, 0.4396797f, 0.3604234f, 0.8223632f } };
        const Float32 toRadians = PiValue / 180.0f;
        const Float32 euler[ 3 ] = { 30.0f * toRadians, 45.0f * toRadians, 60.0f * toRadians };
        const Float32 plus[ 3 ] = { 1.0f, 1.0f, 1.0f };
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );
        CORE::CDataNode settings;
        settings.SetAttribute( "base", "neutral" );
        CAnimationParameterBlock parameters;
        CModelSpacePose model;

        for ( UInt32 sequence=0; sequence<6; ++sequence )
        {
            // the conversion of a sequence on its own
            Float32 q[ 4 ];
            CRigLogicRotation::FromEuler( euler, sequence, plus, q );
            ASSERT_TRUE( Near( q[ 0 ], expected[ sequence ][ 0 ] ) && Near( q[ 1 ], expected[ sequence ][ 1 ] ) && Near( q[ 2 ], expected[ sequence ][ 2 ] ) && Near( q[ 3 ], expected[ sequence ][ 3 ] ) );
            ASSERT_FALSE( Near( q[ 0 ], intrinsic[ sequence ][ 0 ], 0.05f ) && Near( q[ 1 ], intrinsic[ sequence ][ 1 ], 0.05f ) && Near( q[ 2 ], intrinsic[ sequence ][ 2 ], 0.05f ) );

            // an Euler joint: the neutral angles ( 10, 20, 30 ) and the delta rows ( 20, 25, 30 ) of one control at 1 are summed to ( 30, 45, 60 ) before the sequence turns them
            CRigLogicDefinition::SContent c;
            c.name = "euler";
            c.lodCount = 1;
            c.rawControls.push_back( "r0" );
            c.jointNames.push_back( "jaw" );
            c.neutralTranslations.assign( 3, 0.0f );
            const Float32 neutral[ 3 ] = { 10.0f, 20.0f, 30.0f };
            c.neutralRotations.assign( neutral, neutral + 3 );
            c.rotationOrder = names[ sequence ];
            c.jointRows = 9;
            c.jointColumns = 1;
            CRigLogicDefinition::SJointGroup group;
            group.lods.push_back( 3 );
            group.inputs.push_back( 0 );
            group.outputs.push_back( 3 ); group.outputs.push_back( 4 ); group.outputs.push_back( 5 );
            group.values.push_back( 20.0f ); group.values.push_back( 25.0f ); group.values.push_back( 30.0f );
            group.joints.push_back( 0 );
            c.jointGroups.push_back( group );
            CRigLogicDefinition definition;
            definition.SetContent( c );
            CORE::CString problem;
            ASSERT_TRUE( definition.IsValid( problem ) && sequence == definition.GetRotationSequence() );
            CRigLogicPoseModifier modifier;
            ASSERT_TRUE( modifier.LoadConfig( settings ) && modifier.SetDefinition( definition, problem ) && modifier.Bind( skeleton, GUCEF_NULL, problem ) );
            modifier.GetInstance().SetRawControl( 0, 1.0f );
            modifier.Update( 0.016f, parameters );
            CPose pose;
            skeleton.GetBindPose( pose );
            modifier.Apply( pose, model, 1.0f );
            const TQuaternion r = pose.GetRotation( jaw );
            ASSERT_TRUE( Near( r.x, expected[ sequence ][ 0 ] ) && Near( r.y, expected[ sequence ][ 1 ] ) && Near( r.z, expected[ sequence ][ 2 ] ) && Near( r.w, expected[ sequence ][ 3 ] ) );

            // a quaternion joint with the same rows at the input 1 (its quaternion is the one of the sequence) and a neutral that is the identity
            CRigLogicDefinition::SContent quaternionContent = c;
            quaternionContent.neutralRotations.assign( 3, 0.0f );
            quaternionContent.jointRotationRepresentations.assign( 1, CRigLogicDefinition::ROTATION_QUATERNION );
            quaternionContent.jointGroups[ 0 ].values[ 0 ] = 30.0f; quaternionContent.jointGroups[ 0 ].values[ 1 ] = 45.0f; quaternionContent.jointGroups[ 0 ].values[ 2 ] = 60.0f;
            CRigLogicDefinition quaternionDefinition;
            quaternionDefinition.SetContent( quaternionContent );
            ASSERT_TRUE( quaternionDefinition.IsValid( problem ) );
            CRigLogicPoseModifier quaternionModifier;
            ASSERT_TRUE( quaternionModifier.LoadConfig( settings ) && quaternionModifier.SetDefinition( quaternionDefinition, problem ) && quaternionModifier.Bind( skeleton, GUCEF_NULL, problem ) );
            quaternionModifier.GetInstance().SetRawControl( 0, 1.0f );
            quaternionModifier.Update( 0.016f, parameters );
            CPose second;
            skeleton.GetBindPose( second );
            quaternionModifier.Apply( second, model, 1.0f );
            const TQuaternion r2 = second.GetRotation( jaw );
            ASSERT_TRUE( Near( r2.x, expected[ sequence ][ 0 ] ) && Near( r2.y, expected[ sequence ][ 1 ] ) && Near( r2.z, expected[ sequence ][ 2 ] ) && Near( r2.w, expected[ sequence ][ 3 ] ) );
        }

        // a quaternion joint with an Euler neutral in the neutral base: the neutral angles ( 0, 0, 90 ) first, the quaternion delta of ( 90, 0, 0 ) about x on top ( delta * neutral )
        CRigLogicDefinition::SContent mixed;
        mixed.name = "mixed";
        mixed.lodCount = 1;
        mixed.rawControls.push_back( "r0" );
        mixed.jointNames.push_back( "jaw" );
        mixed.neutralTranslations.assign( 3, 0.0f );
        const Float32 neutralZ[ 3 ] = { 0.0f, 0.0f, 90.0f };
        mixed.neutralRotations.assign( neutralZ, neutralZ + 3 );
        mixed.jointRotationRepresentations.assign( 1, CRigLogicDefinition::ROTATION_QUATERNION );
        mixed.jointRows = 9;
        mixed.jointColumns = 1;
        CRigLogicDefinition::SJointGroup mixedGroup;
        mixedGroup.lods.push_back( 3 );
        mixedGroup.inputs.push_back( 0 );
        mixedGroup.outputs.push_back( 3 ); mixedGroup.outputs.push_back( 4 ); mixedGroup.outputs.push_back( 5 );
        mixedGroup.values.push_back( 90.0f ); mixedGroup.values.push_back( 0.0f ); mixedGroup.values.push_back( 0.0f );
        mixedGroup.joints.push_back( 0 );
        mixed.jointGroups.push_back( mixedGroup );
        CRigLogicDefinition mixedDefinition;
        mixedDefinition.SetContent( mixed );
        CORE::CString mixedProblem;
        ASSERT_TRUE( mixedDefinition.IsValid( mixedProblem ) );
        CRigLogicPoseModifier mixedModifier;
        ASSERT_TRUE( mixedModifier.LoadConfig( settings ) && mixedModifier.SetDefinition( mixedDefinition, mixedProblem ) && mixedModifier.Bind( skeleton, GUCEF_NULL, mixedProblem ) );
        mixedModifier.GetInstance().SetRawControl( 0, 1.0f );
        mixedModifier.Update( 0.016f, parameters );
        CPose third;
        skeleton.GetBindPose( third );
        mixedModifier.Apply( third, model, 1.0f );
        // qx( 90 ) * qz( 90 ) = ( 0.5, -0.5, 0.5, 0.5 )
        const TQuaternion r3 = third.GetRotation( skeleton.FindBone( "jaw" ) );
        ASSERT_TRUE( Near( r3.x, 0.5f ) && Near( r3.y, -0.5f ) && Near( r3.z, 0.5f ) && Near( r3.w, 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic space: Euler angles add up in the axes of the DNA, the rotation they make is converted to the axes of the scene, for Euler and quaternion joints" )
    try
    {
        // neutral ( 10, 20, 30 ) plus the rows ( 20, 25, 30 ) make ( 30, 45, 60 ) degrees in the axes of the DNA; the space swaps y and z (determinant -1)
        // and the rotation of the sum is P R P^T: the vector part ( -x, -z, -y ) of the quaternion of the sequence (see the table of the convention case)
        static const char* const names[ 6 ] = { "XYZ", "XZY", "YXZ", "YZX", "ZXY", "ZYX" };
        static const Float32 swapped[ 6 ][ 4 ] = {
            { -0.0222600f, -0.3604234f, -0.4396797f, 0.8223632f },
            { -0.3919038f, -0.3604234f, -0.4396797f, 0.7233174f },
            { -0.0222600f, -0.5319757f, -0.4396797f, 0.7233174f },
            { -0.0222600f, -0.5319757f, -0.2005621f, 0.8223632f },
            { -0.3919038f, -0.3604234f, -0.2005621f, 0.8223632f },
            { -0.3919038f, -0.5319757f, -0.2005621f, 0.7233174f } };
        const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
        const Float32 neutral[ 3 ] = { 10.0f, 20.0f, 30.0f };
        const Float32 rows[ 3 ] = { 20.0f, 25.0f, 30.0f };
        const Float32 none[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 sumRows[ 3 ] = { 30.0f, 45.0f, 60.0f };
        for ( UInt32 sequence=0; sequence<6; ++sequence )
        {
            TQuaternion euler, quaternion;
            ASSERT_TRUE( EvaluateJaw( neutral, rows, names[ sequence ], GUCEF_NULL, swap, -1.0f, false, euler ) );
            ASSERT_TRUE( Near( euler.x, swapped[ sequence ][ 0 ] ) && Near( euler.y, swapped[ sequence ][ 1 ] ) && Near( euler.z, swapped[ sequence ][ 2 ] ) && Near( euler.w, swapped[ sequence ][ 3 ] ) );
            ASSERT_TRUE( EvaluateJaw( none, sumRows, names[ sequence ], GUCEF_NULL, swap, -1.0f, true, quaternion ) );
            ASSERT_TRUE( Near( quaternion.x, swapped[ sequence ][ 0 ] ) && Near( quaternion.y, swapped[ sequence ][ 1 ] ) && Near( quaternion.z, swapped[ sequence ][ 2 ] ) && Near( quaternion.w, swapped[ sequence ][ 3 ] ) );
        }

        // the rotation signs of the DNA reverse the angle of an axis before the sequence turns it: ZYX with y reversed, then the swap
        const Float32 signs[ 3 ] = { 1.0f, -1.0f, 1.0f };
        TQuaternion signed_;
        ASSERT_TRUE( EvaluateJaw( neutral, rows, "ZYX", signs, swap, -1.0f, false, signed_ ) );
        ASSERT_TRUE( Near( signed_.x, -0.0222600f ) && Near( signed_.y, -0.3604234f ) && Near( signed_.z, 0.4396797f ) && Near( signed_.w, 0.8223632f ) );
        TQuaternion signedQuaternion;
        ASSERT_TRUE( EvaluateJaw( none, sumRows, "ZYX", signs, swap, -1.0f, true, signedQuaternion ) );
        ASSERT_TRUE( Near( signedQuaternion.x, -0.0222600f ) && Near( signedQuaternion.y, -0.3604234f ) && Near( signedQuaternion.z, 0.4396797f ) && Near( signedQuaternion.w, 0.8223632f ) );

        // a space that is a rotation (30 degrees about z, determinant 1) and no permutation of axes: ( 30, 45, 60 ) in XYZ is turned about z by 30 degrees
        const Float32 c = 0.86602540f, s = 0.5f;
        const Float32 turn[ 9 ] = { c, s, 0,  -s, c, 0,  0, 0, 1 };
        TQuaternion turned;
        ASSERT_TRUE( EvaluateJaw( neutral, rows, "XYZ", GUCEF_NULL, turn, 1.0f, false, turned ) );
        ASSERT_TRUE( Near( turned.x, -0.2005621f ) && Near( turned.y, 0.3919038f ) && Near( turned.z, 0.3604234f ) && Near( turned.w, 0.8223632f ) );

        // no space: the angles of the DNA as they are, signs included
        TQuaternion plain;
        ASSERT_TRUE( EvaluateJaw( neutral, rows, "ZYX", signs, GUCEF_NULL, 1.0f, false, plain ) );
        ASSERT_TRUE( Near( plain.x, 0.0222600f ) && Near( plain.y, -0.4396797f ) && Near( plain.z, 0.3604234f ) && Near( plain.w, 0.8223632f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic Euler angles: the conversion from a rotation back to angles gives the rotation again in every sequence, with signs and at gimbal lock" )
    try
    {
        static const Float32 angles[ 5 ][ 3 ] = { { 30.0f, 45.0f, 60.0f }, { -120.0f, 10.0f, 170.0f }, { 20.0f, 90.0f, 40.0f }, { 20.0f, -90.0f, 40.0f }, { 0.0f, 0.0f, 0.0f } };
        const Float32 toRadians = PiValue / 180.0f;
        const Float32 signs[ 3 ] = { -1.0f, 1.0f, -1.0f };
        for ( UInt32 sequence=0; sequence<6; ++sequence )
            for ( UInt32 n=0; n<5; ++n )
                for ( UInt32 withSigns=0; withSigns<2; ++withSigns )
                {
                    const Float32 euler[ 3 ] = { angles[ n ][ 0 ] * toRadians, angles[ n ][ 1 ] * toRadians, angles[ n ][ 2 ] * toRadians };
                    const Float32* s = 0 == withSigns ? GUCEF_NULL : signs;
                    // the axis of the middle letter of the sequence is the one that locks at +-90 degrees
                    static const UInt32 middle[ 6 ] = { 1, 2, 0, 2, 0, 1 };
                    Float32 turned[ 3 ] = { euler[ 0 ], euler[ 1 ], euler[ 2 ] };
                    if ( 2 == n || 3 == n )
                    {
                        turned[ 0 ] = 20.0f * toRadians; turned[ 1 ] = 40.0f * toRadians; turned[ 2 ] = 40.0f * toRadians;
                        turned[ middle[ sequence ] ] = ( 2 == n ? 90.0f : -90.0f ) * toRadians;
                    }
                    Float32 q[ 4 ], back[ 3 ], again[ 4 ];
                    CRigLogicRotation::FromEuler( turned, sequence, s, q );
                    CRigLogicRotation::ToEuler( q, sequence, s, back );
                    CRigLogicRotation::FromEuler( back, sequence, s, again );
                    const Float32 dot = q[ 0 ] * again[ 0 ] + q[ 1 ] * again[ 1 ] + q[ 2 ] * again[ 2 ] + q[ 3 ] * again[ 3 ];
                    ASSERT_TRUE( Near( 1.0f, dot < 0.0f ? -dot : dot, 1.0e-5f ) );
                    if ( 0 == n )
                        ASSERT_TRUE( Near( turned[ 0 ], back[ 0 ], 1.0e-4f ) && Near( turned[ 1 ], back[ 1 ], 1.0e-4f ) && Near( turned[ 2 ], back[ 2 ], 1.0e-4f ) );
                }

        UInt32 sequence = 7;
        ASSERT_TRUE( CRigLogicRotation::SequenceFromName( "zyx", sequence ) && 5 == sequence );
        ASSERT_TRUE( CRigLogicRotation::SequenceFromName( "YXZ", sequence ) && 2 == sequence );
        ASSERT_FALSE( CRigLogicRotation::SequenceFromName( "XXY", sequence ) || CRigLogicRotation::SequenceFromName( "XY", sequence ) || CRigLogicRotation::SequenceFromName( "XYZW", sequence ) || CRigLogicRotation::SequenceFromName( GUCEF_NULL, sequence ) );
        ASSERT_TRUE( 2 == sequence );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: Every kernel gives the weights of its formula for Euclidean distances" )
    try
    {
        // one input, targets at 0 and 4, radius 2, input 1: the distances are 1 and 3
        const Float32 targets[ 2 ] = { 0.0f, 4.0f };
        const Float32 input[ 1 ] = { 1.0f };
        Float32 weights[ 2 ];
        CRigLogicDefinition::SRbfSolver solver = MakeSolver( 1, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 2.0f );

        // linear: 1 - d / r = 0.5, and 1 - 1.5 below 0 is 0
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f ) && Near( weights[ 1 ], 0.0f ) );

        // cubic: 1 - 0.5^3 = 0.875
        solver.functionType = CRigLogicDefinition::RBFFUNCTION_CUBIC;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.875f ) && Near( weights[ 1 ], 0.0f ) );

        // quintic: 1 - 0.5^5 = 0.96875
        solver.functionType = CRigLogicDefinition::RBFFUNCTION_QUINTIC;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.96875f ) && Near( weights[ 1 ], 0.0f ) );

        // gaussian: exp( -d / r^2 ) = exp( -0.25 ) and exp( -0.75 ); their sum is above 1, so they are divided by it
        solver.functionType = CRigLogicDefinition::RBFFUNCTION_GAUSSIAN;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.62245933f ) && Near( weights[ 1 ], 0.37754067f ) );

        // exponential: exp( -2 d / r ) = exp( -1 ) and exp( -3 ); the sum is below 1, so they stay
        solver.functionType = CRigLogicDefinition::RBFFUNCTION_EXPONENTIAL;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.36787944f ) && Near( weights[ 1 ], 0.04978707f ) );

        // always normalise: divided by the sum 0.41766651 whatever it is
        solver.normalizeMethod = CRigLogicDefinition::RBFNORMALIZE_ALWAYS;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.88079708f ) && Near( weights[ 1 ], 0.11920292f ) );

        // a sum of 0 under always normalise gives weights of 0
        const Float32 far[ 1 ] = { 100.0f };
        solver.functionType = CRigLogicDefinition::RBFFUNCTION_LINEAR;
        ASSERT_TRUE( SolveOne( solver, far, weights ) );
        ASSERT_TRUE( 0.0f == weights[ 0 ] && 0.0f == weights[ 1 ] );

        // two inputs: the target ( 3, 4 ) lies at distance 5 from the input ( 0, 0 ); radius 10 gives 1 and 0.5, divided by their sum 1.5
        const Float32 plane[ 4 ] = { 0.0f, 0.0f, 3.0f, 4.0f };
        const Float32 origin[ 2 ] = { 0.0f, 0.0f };
        solver = MakeSolver( 2, 2, plane, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 10.0f );
        ASSERT_TRUE( SolveOne( solver, origin, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 2.0f / 3.0f ) && Near( weights[ 1 ], 1.0f / 3.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: Pose scales, the weight threshold and the automatic radius" )
    try
    {
        // targets 0, 1, 2, input 0.5, radius 2: the weights 0.75 0.75 0.25 (sum 1.75) become 0.428571 0.428571 0.142857; scales 1 0.5 1; threshold 0.2
        const Float32 targets[ 3 ] = { 0.0f, 1.0f, 2.0f };
        const Float32 input[ 1 ] = { 0.5f };
        const Float32 scales[ 3 ] = { 1.0f, 0.5f, 1.0f };
        Float32 weights[ 3 ];
        CRigLogicDefinition::SRbfSolver solver = MakeSolver( 1, 3, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 2.0f );
        solver.weightThreshold = 0.2f;
        ASSERT_TRUE( SolveOne( solver, input, weights, scales ) );
        ASSERT_TRUE( Near( weights[ 0 ], 3.0f / 7.0f ) && Near( weights[ 1 ], 1.5f / 7.0f ) && 0.0f == weights[ 2 ] );

        // the automatic radius is the mean distance over the pairs: targets 0, 1, 3 give ( 1 + 3 + 2 ) / 3 = 2
        const Float32 spread[ 3 ] = { 0.0f, 1.0f, 3.0f };
        const Float32 origin[ 1 ] = { 0.0f };
        Float32 radius = 0.0f;
        solver = MakeSolver( 1, 3, spread, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 99.0f );
        solver.automaticRadius = true;
        ASSERT_TRUE( SolveOne( solver, origin, weights, GUCEF_NULL, &radius ) );
        ASSERT_TRUE( Near( radius, 2.0f ) );
        ASSERT_TRUE( Near( weights[ 0 ], 2.0f / 3.0f ) && Near( weights[ 1 ], 1.0f / 3.0f ) && 0.0f == weights[ 2 ] );

        // refused: an automatic radius with one target, a radius that is not above 0, target values of the wrong size, an enum that is not defined, quaternions of 3 inputs
        CRigLogicDefinition::SRbfSolver single = MakeSolver( 1, 1, spread, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 1.0f );
        single.automaticRadius = true;
        ASSERT_FALSE( SolveOne( single, origin, weights ) );
        single.automaticRadius = false;
        single.radius = 0.0f;
        ASSERT_FALSE( SolveOne( single, origin, weights ) );
        solver = MakeSolver( 1, 3, spread, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 1.0f );
        solver.targetValues.pop_back();
        ASSERT_FALSE( SolveOne( solver, origin, weights ) );
        solver = MakeSolver( 1, 3, spread, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 1.0f );
        solver.functionType = 5;
        ASSERT_FALSE( SolveOne( solver, origin, weights ) );
        const Float32 three[ 3 ] = { 0.0f, 0.0f, 1.0f };
        solver = MakeSolver( 3, 1, three, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_QUATERNION, CRigLogicDefinition::RBFFUNCTION_LINEAR, 1.0f );
        const Float32 threeInput[ 3 ] = { 0.0f, 0.0f, 1.0f };
        ASSERT_FALSE( SolveOne( solver, threeInput, weights ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: The interpolative solver gives 1 at its targets and the interpolated weights between them" )
    try
    {
        // linear kernel, radius 2, targets 0 and 1: the matrix [ 1 0.5 ; 0.5 1 ]
        const Float32 targets[ 2 ] = { 0.0f, 1.0f };
        Float32 weights[ 2 ];
        CRigLogicDefinition::SRbfSolver solver = MakeSolver( 1, 2, targets, CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_LINEAR, 2.0f );
        Float32 input[ 1 ] = { 0.0f };
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 1.0f ) && Near( weights[ 1 ], 0.0f ) );
        input[ 0 ] = 1.0f;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.0f ) && Near( weights[ 1 ], 1.0f ) );
        input[ 0 ] = 0.5f;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f ) && Near( weights[ 1 ], 0.5f ) );

        // outside the targets the weights are limited to [ 0, 1 ]: the kernel vector ( 0, 0.5 ) gives ( -1/3, 2/3 )
        input[ 0 ] = 2.0f;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.0f ) && Near( weights[ 1 ], 2.0f / 3.0f ) );

        // three targets 0, 1, 2 with the same kernel: each target gets 1 at itself
        const Float32 line[ 3 ] = { 0.0f, 1.0f, 2.0f };
        Float32 three[ 3 ];
        solver = MakeSolver( 1, 3, line, CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_GAUSSIAN, 1.5f );
        input[ 0 ] = 2.0f;
        ASSERT_TRUE( SolveOne( solver, input, three ) );
        ASSERT_TRUE( Near( three[ 0 ], 0.0f, 1.0e-4f ) && Near( three[ 1 ], 0.0f, 1.0e-4f ) && Near( three[ 2 ], 1.0f, 1.0e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: Quaternion, swing angle and twist angle distances" )
    try
    {
        Float32 weights[ 2 ];

        // quaternion: targets identity and 90 degrees about x, input 45 degrees about x: the arc length to both is pi / 4; linear, radius pi / 2 gives 0.5 each
        Float32 targets[ 8 ];
        AxisQuaternion( 0, 0.0f, &targets[ 0 ] );
        AxisQuaternion( 0, 90.0f, &targets[ 4 ] );
        Float32 input[ 4 ];
        AxisQuaternion( 0, 45.0f, input );
        CRigLogicDefinition::SRbfSolver solver = MakeSolver( 4, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_QUATERNION, CRigLogicDefinition::RBFFUNCTION_LINEAR, HalfPi );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f, 1.0e-4f ) && Near( weights[ 1 ], 0.5f, 1.0e-4f ) );

        // the negated quaternion is the same rotation
        for ( UInt32 i=0; i<4; ++i )
            input[ i ] = -input[ i ];
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f, 1.0e-4f ) && Near( weights[ 1 ], 0.5f, 1.0e-4f ) );

        // 30 degrees: the distances are pi / 6 and pi / 3, the weights 1 - 1/3 and 1 - 2/3, their sum 1 stays
        AxisQuaternion( 0, 30.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 2.0f / 3.0f, 1.0e-4f ) && Near( weights[ 1 ], 1.0f / 3.0f, 1.0e-4f ) );

        // swing angle about x: targets identity and 60 degrees about y; the input is a rotation about x alone (no swing), at distance 0 and pi / 3; linear, radius pi: 1 and 2/3 become 0.6 and 0.4
        AxisQuaternion( 0, 0.0f, &targets[ 0 ] );
        AxisQuaternion( 1, 60.0f, &targets[ 4 ] );
        solver = MakeSolver( 4, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_SWINGANGLE, CRigLogicDefinition::RBFFUNCTION_LINEAR, PiValue );
        solver.twistAxis = CRigLogicDefinition::RBFTWISTAXIS_X;
        AxisQuaternion( 0, 30.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.6f, 1.0e-4f ) && Near( weights[ 1 ], 0.4f, 1.0e-4f ) );
        AxisQuaternion( 0, 120.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.6f, 1.0e-4f ) && Near( weights[ 1 ], 0.4f, 1.0e-4f ) );

        // swing angle about y and z: the rotation about the axis itself is no swing
        Float32 other[ 8 ];
        AxisQuaternion( 1, 0.0f, &other[ 0 ] );
        AxisQuaternion( 0, 60.0f, &other[ 4 ] );
        solver = MakeSolver( 4, 2, other, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_SWINGANGLE, CRigLogicDefinition::RBFFUNCTION_LINEAR, PiValue );
        solver.twistAxis = CRigLogicDefinition::RBFTWISTAXIS_Y;
        AxisQuaternion( 1, 77.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.6f, 1.0e-4f ) && Near( weights[ 1 ], 0.4f, 1.0e-4f ) );
        AxisQuaternion( 2, 0.0f, &other[ 0 ] );
        AxisQuaternion( 0, 60.0f, &other[ 4 ] );
        solver = MakeSolver( 4, 2, other, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_SWINGANGLE, CRigLogicDefinition::RBFFUNCTION_LINEAR, PiValue );
        solver.twistAxis = CRigLogicDefinition::RBFTWISTAXIS_Z;
        AxisQuaternion( 2, 77.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.6f, 1.0e-4f ) && Near( weights[ 1 ], 0.4f, 1.0e-4f ) );

        // twist angle about z: targets 0 and 90 degrees, input 45 degrees: pi / 4 from both; radius pi / 2 gives 0.5 each
        AxisQuaternion( 2, 0.0f, &targets[ 0 ] );
        AxisQuaternion( 2, 90.0f, &targets[ 4 ] );
        solver = MakeSolver( 4, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_TWISTANGLE, CRigLogicDefinition::RBFFUNCTION_LINEAR, HalfPi );
        solver.twistAxis = CRigLogicDefinition::RBFTWISTAXIS_Z;
        AxisQuaternion( 2, 45.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f, 1.0e-4f ) && Near( weights[ 1 ], 0.5f, 1.0e-4f ) );

        // the x and y components of the input are no twist: the same weights
        input[ 0 ] = 0.1f;
        input[ 1 ] = -0.2f;
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.5f, 1.0e-4f ) && Near( weights[ 1 ], 0.5f, 1.0e-4f ) );

        // the twist angles are not wrapped: targets +120 and -120 degrees, input -120: the distances are 240 degrees (4.18879) and 0; linear, radius 8
        AxisQuaternion( 2, 120.0f, &targets[ 0 ] );
        AxisQuaternion( 2, -120.0f, &targets[ 4 ] );
        solver = MakeSolver( 4, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_TWISTANGLE, CRigLogicDefinition::RBFFUNCTION_LINEAR, 8.0f );
        solver.twistAxis = CRigLogicDefinition::RBFTWISTAXIS_Z;
        AxisQuaternion( 2, -120.0f, input );
        ASSERT_TRUE( SolveOne( solver, input, weights ) );
        ASSERT_TRUE( Near( weights[ 0 ], 0.32267734f, 1.0e-4f ) && Near( weights[ 1 ], 0.67732266f, 1.0e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: The instance evaluates the solvers into the solver inputs and the joints read them" )
    try
    {
        // 4 raw controls (one quaternion), no PSD, 2 solver inputs ( index 4 and 5 ), one joint
        CRigLogicDefinition::SContent c;
        c.name = "rbf";
        c.lodCount = 2;
        for ( UInt32 i=0; i<4; ++i )
            c.rawControls.push_back( "q" + CORE::UInt32ToString( i ) );
        c.jointNames.push_back( "joint" );
        const Float32 zeros[ 3 ] = { 0.0f, 0.0f, 0.0f };
        c.neutralTranslations.assign( zeros, zeros + 3 );
        c.neutralRotations.assign( zeros, zeros + 3 );
        c.solverInputCount = 2;
        c.jointRows = 9;
        c.jointColumns = 6;
        CRigLogicDefinition::SJointGroup group;
        group.inputs.push_back( 4 ); group.inputs.push_back( 5 );
        group.outputs.push_back( 1 );
        group.values.push_back( 10.0f ); group.values.push_back( 100.0f );
        group.joints.push_back( 0 );
        c.jointGroups.push_back( group );

        // pose 0 adds its weight to input 4; pose 1 adds it to input 5 and half of it to input 4; the solver 0 weighs both
        CRigLogicDefinition::SRbfPose pose0, pose1;
        pose0.outputControlIndices.push_back( 4 ); pose0.outputControlWeights.push_back( 1.0f );
        pose1.outputControlIndices.push_back( 5 ); pose1.outputControlWeights.push_back( 1.0f );
        pose1.outputControlIndices.push_back( 4 ); pose1.outputControlWeights.push_back( 0.5f );
        c.rbfPoses.push_back( pose0 );
        c.rbfPoses.push_back( pose1 );
        Float32 targets[ 8 ];
        AxisQuaternion( 0, 0.0f, &targets[ 0 ] );
        AxisQuaternion( 0, 90.0f, &targets[ 4 ] );
        c.rbfSolvers.push_back( MakeSolver( 4, 2, targets, CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_QUATERNION, CRigLogicDefinition::RBFFUNCTION_LINEAR, HalfPi ) );

        CRigLogicDefinition definition;
        definition.SetContent( c );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        Float32 q[ 4 ];
        AxisQuaternion( 0, 45.0f, q );
        for ( UInt32 i=0; i<4; ++i )
            instance.SetRawControl( i, q[ i ] );
        instance.Evaluate( 0 );

        // the weights are 0.5 and 0.5: input 4 = 0.5 + 0.5 * 0.5, input 5 = 0.5; ty = 10 * 0.75 + 100 * 0.5
        ASSERT_TRUE( Near( instance.GetInputs()[ 4 ], 0.75f, 1.0e-4f ) && Near( instance.GetInputs()[ 5 ], 0.5f, 1.0e-4f ) );
        ASSERT_TRUE( Near( instance.GetJointDeltas()[ 1 ], 57.5f, 1.0e-3f ) );

        // a second evaluation gives the same values: the solver inputs are set to 0 before the poses add to them
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 4 ], 0.75f, 1.0e-4f ) && Near( instance.GetJointDeltas()[ 1 ], 57.5f, 1.0e-3f ) );

        // the pose weight is multiplied by the raw control that the pose names: pose 0 reads q3 ( 0.9238795 ) and q0 ( 0.3826834 )
        c.rbfPoses[ 0 ].inputControlIndices.push_back( 3 );
        definition.SetContent( c );
        ASSERT_TRUE( instance.Bind( definition ) );
        for ( UInt32 i=0; i<4; ++i )
            instance.SetRawControl( i, q[ i ] );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 4 ], 0.5f * q[ 3 ] + 0.25f, 1.0e-4f ) );

        // per LOD list: the second solver runs at LOD 0 and not at LOD 1 (it alone would give input 5 the value 1)
        c.rbfPoses[ 0 ].inputControlIndices.clear();
        CRigLogicDefinition::SRbfPose pose2;
        pose2.outputControlIndices.push_back( 5 ); pose2.outputControlWeights.push_back( 2.0f );
        c.rbfPoses.push_back( pose2 );
        CRigLogicDefinition::SRbfSolver second = MakeSolver( 4, 1, &targets[ 4 ], CRigLogicDefinition::RBFSOLVER_ADDITIVE, CRigLogicDefinition::RBFDISTANCE_QUATERNION, CRigLogicDefinition::RBFFUNCTION_LINEAR, HalfPi );
        second.poseIndices[ 0 ] = 2;
        c.rbfSolvers.push_back( second );
        CRigLogicDefinition::TUInt16Vector both, onlyFirst;
        both.push_back( 0 ); both.push_back( 1 );
        onlyFirst.push_back( 0 );
        c.rbfLodSolvers.push_back( both );
        c.rbfLodSolvers.push_back( onlyFirst );
        definition.SetContent( c );
        ASSERT_TRUE( instance.Bind( definition ) );
        for ( UInt32 i=0; i<4; ++i )
            instance.SetRawControl( i, q[ i ] );
        instance.Evaluate( 0 );
        // the second solver has one target at 90 degrees, input at 45: distance pi / 4, weight 0.5, pose output weight 2 on input 5; it zeroes input 5 first
        ASSERT_TRUE( Near( instance.GetInputs()[ 5 ], 1.0f, 1.0e-4f ) );
        instance.SetSolverInput( 1, 0.25f );
        instance.Evaluate( 1 );
        ASSERT_TRUE( Near( instance.GetInputs()[ 5 ], 0.5f, 1.0e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: The file form carries the solvers, and the checks refuse broken solver data" )
    try
    {
        CRigLogicDefinition::SContent c = MakeContent();
        c.solverInputCount = 2;
        c.jointColumns = 5;
        CRigLogicDefinition::SRbfPose pose0, pose1;
        pose0.scale = 0.5f;
        pose0.outputControlIndices.push_back( 5 ); pose0.outputControlWeights.push_back( 1.0f );
        pose1.outputControlIndices.push_back( 6 ); pose1.outputControlWeights.push_back( 0.25f );
        pose1.inputControlIndices.push_back( 1 );
        c.rbfPoses.push_back( pose0 );
        c.rbfPoses.push_back( pose1 );
        const Float32 targets[ 6 ] = { 0.0f, 0.0f, 1.0f, 1.0f, 2.0f, 0.5f };
        CRigLogicDefinition::SRbfSolver solver = MakeSolver( 3, 2, targets, CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE, CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN, CRigLogicDefinition::RBFFUNCTION_CUBIC, 3.0f );
        solver.name = "solverA";
        solver.weightThreshold = 0.01f;
        solver.normalizeMethod = CRigLogicDefinition::RBFNORMALIZE_ALWAYS;
        c.rbfSolvers.push_back( solver );
        CRigLogicDefinition::TUInt16Vector lod;
        lod.push_back( 0 );
        c.rbfLodSolvers.push_back( lod );
        c.rbfLodSolvers.push_back( CRigLogicDefinition::TUInt16Vector() );

        CRigLogicDefinition definition;
        definition.SetContent( c );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        CRigLogicDefinition read;
        ASSERT_TRUE( RoundTrip( definition, read, problem ) );
        const CRigLogicDefinition::SContent& r = read.GetContent();
        ASSERT_TRUE( 2 == r.rbfPoses.size() && 1 == r.rbfSolvers.size() && 2 == r.rbfLodSolvers.size() );
        ASSERT_TRUE( 0.5f == r.rbfPoses[ 0 ].scale && 6 == r.rbfPoses[ 1 ].outputControlIndices[ 0 ] && 1 == r.rbfPoses[ 1 ].inputControlIndices[ 0 ] && 0.25f == r.rbfPoses[ 1 ].outputControlWeights[ 0 ] );
        ASSERT_TRUE( "solverA" == r.rbfSolvers[ 0 ].name && 3 == r.rbfSolvers[ 0 ].rawControlIndices.size() && 2 == r.rbfSolvers[ 0 ].poseIndices.size() && 6 == r.rbfSolvers[ 0 ].targetValues.size() );
        ASSERT_TRUE( 3.0f == r.rbfSolvers[ 0 ].radius && 0.01f == r.rbfSolvers[ 0 ].weightThreshold && !r.rbfSolvers[ 0 ].automaticRadius );
        ASSERT_TRUE( CRigLogicDefinition::RBFSOLVER_INTERPOLATIVE == r.rbfSolvers[ 0 ].solverType && CRigLogicDefinition::RBFFUNCTION_CUBIC == r.rbfSolvers[ 0 ].functionType &&
                     CRigLogicDefinition::RBFNORMALIZE_ALWAYS == r.rbfSolvers[ 0 ].normalizeMethod && CRigLogicDefinition::RBFDISTANCE_EUCLIDEAN == r.rbfSolvers[ 0 ].distanceMethod );
        ASSERT_TRUE( 1 == r.rbfLodSolvers[ 0 ].size() && r.rbfLodSolvers[ 1 ].empty() );

        // refused: a solver reading beyond the raw controls, a pose writing a raw control, a pose multiplying a PSD value, a LOD list naming a solver beyond the solvers
        CRigLogicDefinition::SContent broken = c;
        broken.rbfSolvers[ 0 ].rawControlIndices[ 2 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.rbfPoses[ 0 ].outputControlIndices[ 0 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.rbfPoses[ 1 ].inputControlIndices[ 0 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.rbfLodSolvers[ 0 ][ 0 ] = 1;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.rbfSolvers[ 0 ].poseIndices[ 1 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic quaternion joints: the rotation rows make one quaternion per input, blended with the identity and multiplied" )
    try
    {
        // 5 raw controls, 3 joints that all have the quaternion rotation representation; the rows of joint 0 (rotation: outputs 3, 4, 5) hold Euler degrees per input
        CRigLogicDefinition::SContent c;
        c.name = "quaternionJoints";
        c.lodCount = 1;
        for ( UInt32 r=0; r<5; ++r )
            c.rawControls.push_back( "raw" + CORE::UInt32ToString( r ) );
        c.jointNames.push_back( "jaw" );
        c.jointNames.push_back( "brow" );
        c.jointNames.push_back( "ghost" );
        c.neutralTranslations.assign( 9, 0.0f );
        c.neutralRotations.assign( 9, 0.0f );
        c.jointRotationRepresentations.assign( 3, CRigLogicDefinition::ROTATION_QUATERNION );
        c.jointRows = 27;
        c.jointColumns = 5;
        CRigLogicDefinition::SJointGroup group;
        group.lods.push_back( 6 );
        group.inputs.push_back( 0 ); group.inputs.push_back( 1 );
        // joint 0: z rotates 90 degrees at both inputs; joint 1 (outputs 12, 13, 14): x and y 90 degrees at input 0 only
        group.outputs.push_back( 3 ); group.outputs.push_back( 4 ); group.outputs.push_back( 5 );
        group.values.push_back( 0.0f ); group.values.push_back( 0.0f );
        group.values.push_back( 0.0f ); group.values.push_back( 0.0f );
        group.values.push_back( 90.0f ); group.values.push_back( 90.0f );
        group.outputs.push_back( 12 ); group.outputs.push_back( 13 ); group.outputs.push_back( 14 );
        group.values.push_back( 90.0f ); group.values.push_back( 0.0f );
        group.values.push_back( 90.0f ); group.values.push_back( 0.0f );
        group.values.push_back( 0.0f ); group.values.push_back( 0.0f );
        group.joints.push_back( 0 ); group.joints.push_back( 1 );
        c.jointGroups.push_back( group );

        CRigLogicDefinition definition;
        definition.SetContent( c );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( definition.IsJointRotationQuaternion( 1 ) );

        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        const Float32 h = 0.70710678f;
        instance.SetRawControl( (UInt32) 0, 1.0f );
        instance.SetRawControl( (UInt32) 1, 0.0f );
        instance.Evaluate( 0 );
        const Float32* r = instance.GetJointRotationDeltas();
        // input 0 at 1, input 1 at 0: the quaternion of the first input as it is; the second blends to the identity (0, 0, 0, 1), which keeps the sign of w
        ASSERT_TRUE( Near( r[ 0 ], 0.0f ) && Near( r[ 1 ], 0.0f ) && Near( r[ 2 ], h ) && Near( r[ 3 ], h ) );
        // x then y of 90 degrees in the sequence xyz (intrinsic Rx * Ry): ( 0.5, 0.5, -0.5, 0.5 )
        ASSERT_TRUE( Near( r[ 4 ], 0.5f ) && Near( r[ 5 ], 0.5f ) && Near( r[ 6 ], -0.5f ) && Near( r[ 7 ], 0.5f ) );
        // the joint without rows stays at the identity and the Euler outputs of quaternion joints stay at 0
        ASSERT_TRUE( Near( r[ 8 ], 0.0f ) && Near( r[ 11 ], 1.0f ) );
        for ( UInt32 o=0; o<27; ++o )
            ASSERT_TRUE( Near( instance.GetJointDeltas()[ o ], 0.0f ) );

        // both inputs at 1: two quarter turns about z are a half turn, the product is ( 0, 0, 1, 0 )
        instance.SetRawControl( (UInt32) 1, 1.0f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( r[ 2 ], 1.0f ) && Near( r[ 3 ], 0.0f, 1.0e-6f ) );

        // input 0 at 0.5: lerp with the identity, then normalised: half the angle
        instance.SetRawControl( (UInt32) 0, 0.5f );
        instance.SetRawControl( (UInt32) 1, 0.0f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( Near( r[ 2 ], 0.38268343f ) && Near( r[ 3 ], 0.92387953f ) );

        // the axes of the DNA to the scene: ( x, y, z ) to ( x, z, y ) with determinant -1 turns the vector part ( 0, 0, s ) into ( 0, -s, 0 )
        CRigLogicDefinition::SContent converted = c;
        const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
        converted.quaternionSpace.assign( swap, swap + 9 );
        converted.quaternionSpaceDeterminant = -1.0f;
        CRigLogicDefinition convertedDefinition;
        convertedDefinition.SetContent( converted );
        CRigLogicInstance convertedInstance;
        ASSERT_TRUE( convertedInstance.Bind( convertedDefinition ) );
        convertedInstance.SetRawControl( (UInt32) 0, 1.0f );
        convertedInstance.Evaluate( 0 );
        const Float32* q = convertedInstance.GetJointRotationDeltas();
        ASSERT_TRUE( Near( q[ 0 ], 0.0f ) && Near( q[ 1 ], -h ) && Near( q[ 2 ], 0.0f ) && Near( q[ 3 ], h ) );

        // the file form carries the representations, the signs and the conversion
        converted.rotationSigns.push_back( 1.0f ); converted.rotationSigns.push_back( -1.0f ); converted.rotationSigns.push_back( 1.0f );
        convertedDefinition.SetContent( converted );
        CRigLogicDefinition reread;
        ASSERT_TRUE( RoundTrip( convertedDefinition, reread, problem ) );
        ASSERT_TRUE( reread.GetContent().jointRotationRepresentations == converted.jointRotationRepresentations && reread.GetContent().rotationSigns == converted.rotationSigns &&
                     reread.GetContent().quaternionSpace == converted.quaternionSpace && reread.GetContent().quaternionSpaceDeterminant == -1.0f );

        // refused: representations of the wrong count or beyond the two, signs that are not +1 or -1
        CRigLogicDefinition::SContent broken = c;
        broken.jointRotationRepresentations.pop_back();
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.jointRotationRepresentations[ 1 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.rotationSigns.assign( 3, 0.5f );
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        // the Euler sequence changes the quaternion of two turned axes: yxz of 90 and 90 degrees about x and y gives ( 0.5, 0.5, 0.5, 0.5 )
        broken = c;
        broken.rotationOrder = "YXZ";
        definition.SetContent( broken );
        CRigLogicInstance sequenced;
        ASSERT_TRUE( sequenced.Bind( definition ) );
        sequenced.SetRawControl( (UInt32) 0, 1.0f );
        sequenced.Evaluate( 0 );
        ASSERT_TRUE( Near( sequenced.GetJointRotationDeltas()[ 4 ], 0.5f ) && Near( sequenced.GetJointRotationDeltas()[ 5 ], 0.5f ) && Near( sequenced.GetJointRotationDeltas()[ 6 ], 0.5f ) && Near( sequenced.GetJointRotationDeltas()[ 7 ], 0.5f ) );
        // a negative sign turns the angle about that axis the other way
        broken = c;
        broken.rotationSigns.push_back( 1.0f ); broken.rotationSigns.push_back( 1.0f ); broken.rotationSigns.push_back( -1.0f );
        definition.SetContent( broken );
        CRigLogicInstance signed_;
        ASSERT_TRUE( signed_.Bind( definition ) );
        signed_.SetRawControl( (UInt32) 0, 1.0f );
        signed_.Evaluate( 0 );
        ASSERT_TRUE( Near( signed_.GetJointRotationDeltas()[ 2 ], -h ) && Near( signed_.GetJointRotationDeltas()[ 3 ], h ) );

        // the modifier applies the quaternion of a quaternion joint to the pose
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeFaceSkeleton( skeleton ) );
        const UInt32 jaw = (UInt32) skeleton.FindBone( "jaw" );
        CRigLogicPoseModifier modifier;
        CAnimationParameterBlock parameters;
        CModelSpacePose model;
        definition.SetContent( c );
        ASSERT_TRUE( modifier.SetDefinition( definition, problem ) && modifier.Bind( skeleton, GUCEF_NULL, problem ) );
        modifier.GetInstance().SetRawControl( (UInt32) 0, 1.0f );
        modifier.Update( 0.016f, parameters );
        CPose pose;
        skeleton.GetBindPose( pose );
        modifier.Apply( pose, model, 1.0f );
        ASSERT_TRUE( Near( pose.GetRotation( jaw ).x, 0.0f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).y, 0.0f, 1.0e-4f ) && Near( pose.GetRotation( jaw ).z, h, 1.0e-4f ) && Near( pose.GetRotation( jaw ).w, h, 1.0e-4f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic twist and swing: setups evaluate after the joint groups, a twist alone and a twist with the swing of the same inputs" )
    try
    {
        // 5 raw controls: the controls 1 to 4 hold the input rotation x, y, z, w; joints 0 and 1 are the outputs
        CRigLogicDefinition::SContent c;
        c.name = "twistSwing";
        c.lodCount = 1;
        for ( UInt32 r=0; r<5; ++r )
            c.rawControls.push_back( "raw" + CORE::UInt32ToString( r ) );
        c.jointNames.push_back( "jaw" );
        c.jointNames.push_back( "brow" );
        c.neutralTranslations.assign( 6, 0.0f );
        c.neutralRotations.assign( 6, 0.0f );
        c.jointRotationRepresentations.assign( 2, CRigLogicDefinition::ROTATION_QUATERNION );
        c.jointRows = 18;
        c.jointColumns = 5;
        c.clampRawControls = false;
        CRigLogicDefinition::SRotationSetup twist, swing;
        for ( UInt16 i=1; i<=4; ++i )
        {
            twist.inputControls.push_back( i );
            swing.inputControls.push_back( i );
        }
        twist.twistAxis = 0;
        twist.blendWeights.push_back( 0.5f ); twist.outputJoints.push_back( 0 );
        c.twists.push_back( twist );
        CRigLogicDefinition definition;
        definition.SetContent( c );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );

        const Float32 h = 0.70710678f;
        CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        // a quarter turn about x is all twist: the twist alone writes half of it, back towards the identity (the twist is not inverted without the swing)
        instance.SetRawControl( (UInt32) 1, h ); instance.SetRawControl( (UInt32) 2, 0.0f ); instance.SetRawControl( (UInt32) 3, 0.0f ); instance.SetRawControl( (UInt32) 4, h );
        instance.Evaluate( 0 );
        const Float32* r = instance.GetJointRotationDeltas();
        ASSERT_TRUE( Near( r[ 0 ], 0.38268343f ) && Near( r[ 1 ], 0.0f ) && Near( r[ 2 ], 0.0f ) && Near( r[ 3 ], 0.92387953f ) );
        ASSERT_TRUE( Near( r[ 4 ], 0.0f ) && Near( r[ 7 ], 1.0f ) );

        // with the swing of the same inputs the twist is inverted: joint 0 gets half of the inverse turn, joint 1 the swing output
        swing.twistAxis = 0;
        swing.blendWeights.push_back( 1.0f ); swing.outputJoints.push_back( 1 );
        c.swings.push_back( swing );
        definition.SetContent( c );
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( instance.Bind( definition ) );
        instance.SetRawControl( (UInt32) 1, h ); instance.SetRawControl( (UInt32) 2, 0.0f ); instance.SetRawControl( (UInt32) 3, 0.0f ); instance.SetRawControl( (UInt32) 4, h );
        instance.Evaluate( 0 );
        r = instance.GetJointRotationDeltas();
        ASSERT_TRUE( Near( r[ 0 ], -0.38268343f ) && Near( r[ 1 ], 0.0f ) && Near( r[ 2 ], 0.0f ) && Near( r[ 3 ], 0.92387953f ) );
        // the swing is the identity for a pure twist; its output is the inverse twist times the identity
        ASSERT_TRUE( Near( r[ 4 ], -h ) && Near( r[ 5 ], 0.0f ) && Near( r[ 6 ], 0.0f ) && Near( r[ 7 ], h ) );

        // a turn of 60 degrees about y is all swing about the x axis: no twist, the swing output at weight 0.5 is the inverse swing halfway to the identity
        c.swings[ 0 ].blendWeights[ 0 ] = 0.5f;
        c.twists[ 0 ].blendWeights[ 0 ] = 1.0f;
        definition.SetContent( c );
        ASSERT_TRUE( instance.Bind( definition ) );
        instance.SetRawControl( (UInt32) 1, 0.0f ); instance.SetRawControl( (UInt32) 2, 0.5f ); instance.SetRawControl( (UInt32) 3, 0.0f ); instance.SetRawControl( (UInt32) 4, 0.8660254f );
        instance.Evaluate( 0 );
        r = instance.GetJointRotationDeltas();
        ASSERT_TRUE( Near( r[ 4 ], 0.0f ) && Near( r[ 5 ], -0.25881905f ) && Near( r[ 6 ], 0.0f ) && Near( r[ 7 ], 0.96592583f ) );
        // the twist of that input is the identity: weight 1 keeps the identity
        ASSERT_TRUE( Near( r[ 0 ], 0.0f ) && Near( r[ 3 ], 1.0f ) );

        // the file form carries the setups, setups that write a joint without a quaternion representation or read beyond the inputs are refused
        CRigLogicDefinition reread;
        ASSERT_TRUE( RoundTrip( definition, reread, problem ) );
        ASSERT_TRUE( reread.GetContent().twists.size() == 1 && reread.GetContent().swings.size() == 1 && reread.GetContent().swings[ 0 ].blendWeights[ 0 ] == 0.5f &&
                     reread.GetContent().twists[ 0 ].inputControls == c.twists[ 0 ].inputControls );
        CRigLogicDefinition::SContent broken = c;
        broken.jointRotationRepresentations[ 0 ] = CRigLogicDefinition::ROTATION_EULER;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.swings[ 0 ].inputControls[ 3 ] = 5;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.twists[ 0 ].twistAxis = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = c;
        broken.twists[ 0 ].blendWeights.push_back( 1.0f );
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
