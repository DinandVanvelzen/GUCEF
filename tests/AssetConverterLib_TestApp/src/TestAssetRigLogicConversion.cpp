/*
 *  AssetConverterLib_TestApp: Tests of the RBF solvers of the rig logic and its conversion into the runtime definition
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
#include <math.h>

#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#include "AssetConverterLib_CAssetRigLogic.h"
#define ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#endif /* ASSETCONVERTERLIB_CASSETRIGLOGIC_H ? */

#ifndef ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H
#include "AssetConverterLib_CRigLogicConverter.h"
#define ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H
#endif /* ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "gucefANIMATION_CRigLogicInstance.h"

#include "TestAssetConverterSupport.h"
#include "TestAssetRigLogicConversion.h"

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
 *  A rig of 3 joints (the third is not in the skin), 2 raw controls, one solver input (the pose control "poseUp", input 2) and
 *  one RBF solver of two poses on raw control 0 (interpolative, Euclidean, linear, radius 1 rad): the weights are 1 - x and x, the second
 *  pose adds weight * 2 * 0.5 to the solver input, and the joint matrix moves joint 1 by the solver input: 2 along x, 30 degrees about y.
 */
CAssetRigLogic
MakeSolverRig( void )
{
    CAssetRigLogic rig;
    rig.name = "SolverRig";
    rig.skin = 0;
    rig.lodCount = 1;
    rig.guiControls.push_back( "CTRL_a" );
    rig.rawControls.push_back( "rawA" ); rig.rawControls.push_back( "rawB" );
    rig.jointOfOutput.push_back( 1 ); rig.jointOfOutput.push_back( 0 ); rig.jointOfOutput.push_back( CAssetRigLogic::NoJoint );
    for ( UInt32 j=0; j<9; ++j )
    {
        rig.neutralTranslations.push_back( 0.0f );
        rig.neutralRotations.push_back( 0.0f );
    }
    rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 0 );
    rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    rig.psdCount = 0;
    rig.mlControls.clear();
    rig.rbfPoseControls.push_back( "poseUp" );
    rig.solverInputCount = 1;
    rig.jointRows = 27;
    rig.jointColumns = 3;
    CAssetRigLogic::SJointGroup group;
    group.lods.push_back( 2 );
    group.inputs.push_back( 2 );
    group.outputs.push_back( 9 ); group.outputs.push_back( 13 );
    group.values.push_back( 2.0f ); group.values.push_back( 30.0f );
    group.joints.push_back( 1 );
    rig.jointGroups.push_back( group );

    CAssetRigLogic::SRbfSolver solver;
    solver.name = "solver_up";
    solver.rawControls.push_back( 0 );
    solver.poses.push_back( 0 ); solver.poses.push_back( 1 );
    solver.targetValues.push_back( 0.0f ); solver.targetValues.push_back( 1.0f );
    solver.radius = 1.0f;
    solver.automaticRadius = false;
    solver.weightThreshold = 0.0f;
    solver.solverType = CAssetRigLogic::RBFSOLVER_INTERPOLATIVE;
    solver.distanceMethod = 0;
    solver.normalizeMethod = 0;
    solver.functionType = 2;
    solver.twistAxis = 0;
    rig.rbfSolvers.push_back( solver );
    CAssetRigLogic::SRbfPose rest;
    rest.name = "rest";
    CAssetRigLogic::SRbfPose up;
    up.name = "up";
    up.scale = 2.0f;
    up.outputControls.push_back( 2 );
    up.outputWeights.push_back( 0.5f );
    rig.rbfPoses.push_back( rest );
    rig.rbfPoses.push_back( up );
    rig.rbfLodSolvers.push_back( CAssetRigLogic::TUInt16Vector( 1, 0 ) );
    return rig;
}

/** A scene with the skin of the nodes "root", "head" and "jaw", and the rig of MakeSolverRig() on it: rig joint 0 is the head, joint 1 the root */
void
MakeSolverScene( CAssetScene& scene )
{
    CAssetSkin skin;
    skin.name = "skin";
    for ( UInt32 n=0; n<3; ++n )
    {
        static const char* const names[ 3 ] = { "root", "head", "jaw" };
        skin.joints.push_back( scene.AddNode( names[ n ], n > 0 ? 0 : -1 ) );
    }
    scene.m_skins.push_back( skin );
    scene.m_rigLogics.push_back( MakeSolverRig() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetRigLogicConversionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: a rig with a solver is valid and every size, index and number rule of the solvers and poses fails for a rig that breaks it" )
    try
    {
        CORE::CString problem;
        CAssetRigLogic rig = MakeSolverRig();
        ASSERT_TRUE( rig.IsValid( problem ) );

        rig = MakeSolverRig(); rig.rbfSolvers[ 0 ].targetValues.pop_back();
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "RBF solver 0" ) >= 0 && problem.HasSubstr( "target values" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfSolvers[ 0 ].rawControls[ 0 ] = 2;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "raw control 2" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfSolvers[ 0 ].poses[ 1 ] = 2;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "pose 2" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfSolvers[ 0 ].functionType = 5;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "not defined" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfPoses[ 1 ].outputWeights.push_back( 1.0f );
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "RBF pose 1" ) >= 0 );
        // a pose writes solver inputs only: input 1 is a raw control, input 3 is beyond the solver inputs
        rig = MakeSolverRig(); rig.rbfPoses[ 1 ].outputControls[ 0 ] = 1;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "no solver input" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfPoses[ 1 ].outputControls[ 0 ] = 3;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "no solver input" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfPoses[ 1 ].inputControls.push_back( 2 );
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "input control 2" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfLodSolvers[ 0 ][ 0 ] = 1;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "level 0" ) >= 0 );
        rig = MakeSolverRig(); rig.rbfPoseControls.push_back( "poseDown" );
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "solver inputs" ) >= 0 );
        // the joint matrix may read the solver input only because the rig has one
        rig = MakeSolverRig(); rig.solverInputCount = 0; rig.jointColumns = 2; rig.rbfPoseControls.clear(); rig.rbfPoses[ 1 ].outputControls.clear(); rig.rbfPoses[ 1 ].outputWeights.clear();
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "joint group 0" ) >= 0 );

        // a PSD entry reads a raw control or a solver input: with one PSD value the inputs are raw 0..1, PSD 2, solver input 3
        rig = MakeSolverRig(); rig.psdCount = 1; rig.jointColumns = 4; rig.jointGroups[ 0 ].inputs[ 0 ] = 3; rig.rbfPoses[ 1 ].outputControls[ 0 ] = 3;
        rig.psdRows.push_back( 0 ); rig.psdColumns.push_back( 3 ); rig.psdValues.push_back( 1.0f );
        ASSERT_TRUE( rig.IsValid( problem ) );
        rig.psdRows.push_back( 0 ); rig.psdColumns.push_back( 1 ); rig.psdValues.push_back( 1.0f );
        ASSERT_TRUE( rig.IsValid( problem ) );
        rig.psdRows.push_back( 0 ); rig.psdColumns.push_back( 2 ); rig.psdValues.push_back( 1.0f );
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "PSD value" ) >= 0 );
        rig.psdColumns.back() = 4;
        ASSERT_FALSE( rig.IsValid( problem ) ); ASSERT_TRUE( problem.HasSubstr( "beyond" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic RBF: names, scalars and counts survive Serialize and Deserialize (also through the JSON text) and TakeArrays brings the arrays in" )
    try
    {
        const CAssetRigLogic rig = MakeSolverRig();
        CORE::CDataNode node( "rigLogic", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( rig.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetRigLogic facts;
        ASSERT_TRUE( facts.Deserialize( parsed ) );
        ASSERT_TRUE( 1 == facts.rbfPoseControls.size() && "poseUp" == facts.rbfPoseControls[ 0 ] && 1 == facts.solverInputCount && facts.mlControls.empty() );
        ASSERT_TRUE( 1 == facts.rbfSolvers.size() && 2 == facts.rbfPoses.size() && 1 == facts.rbfLodSolvers.size() && 1 == facts.rbfLodSolvers[ 0 ].size() && 0 == facts.rbfLodSolvers[ 0 ][ 0 ] );
        const CAssetRigLogic::SRbfSolver& solver = facts.rbfSolvers[ 0 ];
        ASSERT_TRUE( "solver_up" == solver.name && 1 == solver.rawControls.size() && 2 == solver.poses.size() && 1.0f == solver.radius && !solver.automaticRadius && 1 == solver.solverType && 2 == solver.functionType );
        ASSERT_TRUE( "up" == facts.rbfPoses[ 1 ].name && 2.0f == facts.rbfPoses[ 1 ].scale && 1 == facts.rbfPoses[ 1 ].outputControls.size() && 1 == facts.rbfPoses[ 1 ].outputWeights.size() );
        // the arrays are not in the facts: TakeArrays brings them
        ASSERT_TRUE( solver.targetValues.empty() && facts.rbfPoses[ 1 ].outputControls[ 0 ] == 0 );
        ASSERT_TRUE( facts.TakeArrays( rig ) );
        CORE::CString problem;
        ASSERT_TRUE( facts.IsValid( problem ) && 2 == facts.rbfSolvers[ 0 ].targetValues.size() && 1.0f == facts.rbfSolvers[ 0 ].targetValues[ 1 ] && 2 == facts.rbfPoses[ 1 ].outputControls[ 0 ] && 0.5f == facts.rbfPoses[ 1 ].outputWeights[ 0 ] );
        ASSERT_TRUE( 1 == facts.jointGroups.size() && 2 == facts.jointGroups[ 0 ].values.size() && 27 == facts.jointRows );
        // other counts: nothing is taken
        CAssetRigLogic other = MakeSolverRig();
        other.rbfPoses.pop_back();
        CAssetRigLogic before = facts;
        ASSERT_FALSE( facts.TakeArrays( other ) );
        ASSERT_TRUE( before.rbfPoses.size() == facts.rbfPoses.size() && facts.rbfPoses[ 1 ].outputControls[ 0 ] == 2 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic ML: the machine learned behaviour survives Serialize and Deserialize (also through the JSON text), TakeArrays and the conversion to the runtime" )
    try
    {
        // the solver rig with one ML control (input 2, before the pose control, which moves to input 3) and one network: the gather of
        // ( rawA rawB ), W = [ 1 2 ] b = 0.5 linear, the scatter into the ML control
        CAssetRigLogic rig = MakeSolverRig();
        rig.mlControls.push_back( "ml_x" );
        rig.solverInputCount = 2;
        rig.rbfPoses[ 1 ].outputControls[ 0 ] = 3;
        rig.jointColumns = 4;
        typedef ANIMATION::CRigLogicDefinition D;
        D::SMlLayer layer;
        layer.weights.push_back( 1.0f ); layer.weights.push_back( 2.0f );
        layer.biases.push_back( 0.5f );
        D::SMlNetwork network;
        network.layers.push_back( layer );
        network.maskIndex = 0;
        rig.ml.networks.push_back( network );
        rig.ml.regionNames.push_back( "head/lips" );
        D::SMlType type;
        type.sets.resize( 3 );
        D::SMlOperation gather, mlp, scatter;
        gather.type = D::MLOPERATION_GATHER; gather.parameters.push_back( 0 ); gather.parameters.push_back( 1 );
        mlp.type = D::MLOPERATION_MLP; mlp.parameters.push_back( 0 ); mlp.dependencySets.push_back( 0 ); mlp.dependencyOperations.push_back( 0 );
        scatter.type = D::MLOPERATION_SCATTER; scatter.parameters.push_back( 2 ); scatter.dependencySets.push_back( 1 ); scatter.dependencyOperations.push_back( 0 );
        type.sets[ 0 ].operations.push_back( gather );
        type.sets[ 1 ].operations.push_back( mlp );
        type.sets[ 2 ].operations.push_back( scatter );
        for ( size_t set=0; set<3; ++set )
            type.sets[ set ].lodOperations.push_back( D::TUInt16Vector( 1, 0 ) );
        rig.ml.types.push_back( type );
        rig.ml.jointInputs.push_back( 2 ); rig.ml.jointOutputs.push_back( 0 );
        CORE::CString problem;
        ASSERT_TRUE( rig.IsValid( problem ) );

        CORE::CDataNode node( "rigLogic", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( rig.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetRigLogic facts;
        ASSERT_TRUE( facts.Deserialize( parsed ) );
        ASSERT_TRUE( 1 == facts.mlControls.size() && 1 == facts.ml.networks.size() && 0 == facts.ml.networks[ 0 ].maskIndex && 2.0f == facts.ml.networks[ 0 ].layers[ 0 ].weights[ 1 ] );
        ASSERT_TRUE( 1 == facts.ml.types.size() && 3 == facts.ml.types[ 0 ].sets.size() && 2 == facts.ml.types[ 0 ].sets[ 2 ].operations[ 0 ].parameters[ 0 ] && "head/lips" == facts.ml.regionNames[ 0 ] );
        ASSERT_TRUE( 1 == facts.ml.jointInputs.size() && 2 == facts.ml.jointInputs[ 0 ] );
        // the machine learned behaviour is one of the facts (the document holds all of it): TakeArrays leaves it as the facts have it
        ASSERT_TRUE( facts.TakeArrays( MakeSolverRig() ) && 1 == facts.ml.networks.size() && 1 == facts.ml.types.size() );

        // the conversion of the axes records the conversion of the translation and scale outputs for the ML joints, composed with an earlier one
        {
            CAssetRigLogic converted = rig;
            const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
            converted.ConvertSpace( swap, 0.01f, -1.0f );
            ASSERT_TRUE( 9 == converted.ml.outputSpace.size() && 0.01f == converted.ml.outputTranslationScale );
            for ( UInt32 i=0; i<9; ++i )
                ASSERT_TRUE( swap[ i ] == converted.ml.outputSpace[ i ] );
            converted.ConvertSpace( swap, 2.0f, -1.0f );                // swap twice: the identity
            ASSERT_TRUE( 1.0f == converted.ml.outputSpace[ 0 ] && 1.0f == converted.ml.outputSpace[ 4 ] && 1.0f == converted.ml.outputSpace[ 8 ] && 0.0f == converted.ml.outputSpace[ 5 ] );
            ASSERT_TRUE( fabsf( converted.ml.outputTranslationScale - 0.02f ) < 1.0e-7f );
            CAssetRigLogic plain = rig;
            plain.ml.jointInputs.clear(); plain.ml.jointOutputs.clear();
            plain.ConvertSpace( swap, 0.01f, -1.0f );
            ASSERT_TRUE( plain.ml.outputSpace.empty() );
        }

        // the conversion carries the ML behaviour with its joints; rawA = 1, rawB = 0.25: 1 + 0.5 + 0.5 = 2, which the ML joint adds to the x translation of joint 0
        CAssetScene scene;
        MakeSolverScene( scene );
        scene.m_rigLogics[ 0 ] = rig;
        CConversionReport report;
        ANIMATION::CRigLogicDefinition definition;
        ASSERT_TRUE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        ASSERT_TRUE( 1 == definition.GetContent().mlControlNames.size() && 1 == definition.GetContent().ml.types.size() && 0 == CountItems( report, REPORTITEM_WARNING, "machine learned joints" ) );
        ANIMATION::CRigLogicInstance instance;
        ASSERT_TRUE( instance.Bind( definition ) );
        instance.SetRawControl( 0, 1.0f );
        instance.SetRawControl( 1, 0.25f );
        instance.Evaluate( 0 );
        ASSERT_TRUE( fabsf( instance.GetInputs()[ 2 ] - 2.0f ) < 1.0e-6f );
        scene.m_rigLogics[ 0 ].ml.jointInputs.clear();
        scene.m_rigLogics[ 0 ].ml.jointOutputs.clear();
        ANIMATION::CRigLogicDefinition withoutJoints;
        ASSERT_TRUE( CRigLogicConverter::ToDefinition( scene, 0, withoutJoints, report, "test" ) );
        ANIMATION::CRigLogicInstance reference;
        ASSERT_TRUE( reference.Bind( withoutJoints ) );
        reference.SetRawControl( 0, 1.0f );
        reference.SetRawControl( 1, 0.25f );
        reference.Evaluate( 0 );
        ASSERT_TRUE( fabsf( instance.GetJointDeltas()[ 0 ] - reference.GetJointDeltas()[ 0 ] - 2.0f ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic conversion: the definition gets its joint names from the skin, an empty name for a joint that is not in it, the solvers and poses, and the file form reads back the same" )
    try
    {
        CAssetScene scene;
        MakeSolverScene( scene );
        CConversionReport report;
        ANIMATION::CRigLogicDefinition definition;
        ASSERT_TRUE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
        const ANIMATION::CRigLogicDefinition::SContent& c = definition.GetContent();
        ASSERT_TRUE( 3 == c.jointNames.size() && "head" == c.jointNames[ 0 ] && "root" == c.jointNames[ 1 ] && c.jointNames[ 2 ].IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "not in the skin" ) && 0 == CountItems( report, REPORTITEM_ERROR, "" ) && 0 == CountItems( report, REPORTITEM_WARNING, "" ) );
        ASSERT_TRUE( 1 == c.solverInputCount && 3 == c.jointColumns && 27 == c.jointRows && 1 == c.guiControls.size() && 2 == c.rawControls.size() && 1 == c.jointGroups.size() );

        // the quaternion rotation representation of the joints, the rotation signs and the conversion of the axes reach the definition; a twist that reads beyond the inputs is refused
        {
            CAssetScene quaternionScene;
            MakeSolverScene( quaternionScene );
            CAssetRigLogic& quaternionRig = quaternionScene.m_rigLogics[ 0 ];
            quaternionRig.jointRotationRepresentations.assign( 3, 1 );
            quaternionRig.rotationSigns.push_back( 1.0f ); quaternionRig.rotationSigns.push_back( -1.0f ); quaternionRig.rotationSigns.push_back( 1.0f );
            quaternionRig.rotationOrder = "ZYX";
            const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
            quaternionRig.ConvertSpace( swap, 1.0f, -1.0f );    // the rows of the test rig are partial triples: only the recorded conversion of the quaternions is of interest
            CConversionReport quaternionReport;
            ANIMATION::CRigLogicDefinition quaternionDefinition;
            ASSERT_TRUE( CRigLogicConverter::ToDefinition( quaternionScene, 0, quaternionDefinition, quaternionReport, "test" ) );
            const ANIMATION::CRigLogicDefinition::SContent& q = quaternionDefinition.GetContent();
            ASSERT_TRUE( 3 == q.jointRotationRepresentations.size() && 1 == q.jointRotationRepresentations[ 2 ] && 3 == q.rotationSigns.size() && -1.0f == q.rotationSigns[ 1 ] &&
                         9 == q.quaternionSpace.size() && -1.0f == q.quaternionSpaceDeterminant && 5 == quaternionDefinition.GetRotationSequence() );
            CAssetRigLogic::SRotationSetup twist;
            twist.blendWeights.push_back( 0.5f ); twist.outputJoints.push_back( 0 );
            for ( UInt16 i=0; i<4; ++i )
                twist.inputControls.push_back( i );
            quaternionRig.twists.push_back( twist );
            CConversionReport twistReport;
            ANIMATION::CRigLogicDefinition twistDefinition;
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( quaternionScene, 0, twistDefinition, twistReport, "test" ) );
            ASSERT_TRUE( 1 == CountItems( twistReport, REPORTITEM_ERROR, "twist or swing" ) );
        }

        // the DNA of a rig counts the inputs the joints read: below the index of the last one when an input in between is not read
        {
            CAssetScene counted;
            MakeSolverScene( counted );
            counted.m_rigLogics[ 0 ].jointColumns = 1;
            CConversionReport countedReport;
            ANIMATION::CRigLogicDefinition countedDefinition;
            CORE::CString countedProblem;
            ASSERT_TRUE( CRigLogicConverter::ToDefinition( counted, 0, countedDefinition, countedReport, "test" ) );
            ASSERT_TRUE( 3 == countedDefinition.GetContent().jointColumns && countedDefinition.IsValid( countedProblem ) );
        }
        ASSERT_TRUE( 1 == c.rbfSolvers.size() && 2 == c.rbfPoses.size() && 1 == c.rbfLodSolvers.size() && "solver_up" == c.rbfSolvers[ 0 ].name && 1 == c.rbfSolvers[ 0 ].solverType && 2 == c.rbfSolvers[ 0 ].functionType );
        ASSERT_TRUE( 1.0f == c.rbfSolvers[ 0 ].radius && 2 == c.rbfSolvers[ 0 ].poseIndices.size() && 2 == c.rbfSolvers[ 0 ].targetValues.size() && 2.0f == c.rbfPoses[ 1 ].scale && 2 == c.rbfPoses[ 1 ].outputControlIndices[ 0 ] );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );

        // the file is "<name>.guprig.<codec>": the codec of the last extension writes it, text (json) and binary (dnc) read back to the same definition
        static const char* const fileNames[ 2 ] = { "rig.guprig.json", "rig.guprig.dnc" };
        CORE::CDynamicBuffer sizes[ 2 ];
        for ( int f=0; f<2; ++f )
        {
            CORE::CDynamicBuffer bytes( 1024, true );
            ASSERT_TRUE( CRigLogicConverter::ToFile( definition, bytes, report, "test", fileNames[ f ] ) && bytes.GetDataSize() > 0 );
            CORE::CDataNode tree;
            ASSERT_TRUE( CDataFileCodec::FromBuffer( bytes, fileNames[ f ], tree ) );
            ANIMATION::CRigLogicDefinition read;
            ASSERT_TRUE( read.Deserialize( tree, problem ) );
            const ANIMATION::CRigLogicDefinition::SContent& r = read.GetContent();
            ASSERT_TRUE( r.jointNames.size() == 3 && "head" == r.jointNames[ 0 ] && r.rbfSolvers.size() == 1 && r.rbfPoses.size() == 2 && r.solverInputCount == 1 && 0.5f == r.rbfPoses[ 1 ].outputControlWeights[ 0 ] && r.jointGroups[ 0 ].values.size() == 2 );
            ASSERT_TRUE( 30.0f == r.jointGroups[ 0 ].values[ 1 ] && 2.0f == r.rbfPoses[ 1 ].scale && 1.0f == r.rbfSolvers[ 0 ].radius && "solver_up" == r.rbfSolvers[ 0 ].name );
            // the document that the codec returns is the document that was written
            CORE::CDataNode written;
            ASSERT_TRUE( definition.Serialize( written ) && read.Serialize( tree ) );
            ASSERT_TRUE( written == tree );
        }

        // a name without a codec, or with a codec that is not registered, is refused by name and writes nothing
        CORE::CDynamicBuffer none( 1024, true );
        CConversionReport refusedReport;
        ASSERT_FALSE( CRigLogicConverter::ToFile( definition, none, refusedReport, "test", "rig.guprig" ) );
        ASSERT_TRUE( refusedReport.HasFailures() && 0 == none.GetDataSize() );
        CConversionReport unknownReport;
        ASSERT_FALSE( CRigLogicConverter::ToFile( definition, none, unknownReport, "test", "rig.guprig.nosuchcodec" ) );
        ASSERT_TRUE( unknownReport.HasFailures() && 0 == none.GetDataSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogic conversion: a rig that cannot be converted is refused by name: not valid, no skin, a skin joint beyond the skin, another joint representation; the layers that are not evaluated are named" )
    try
    {
        {
            CAssetScene scene;
            MakeSolverScene( scene );
            scene.m_rigLogics[ 0 ].rbfPoses[ 1 ].outputControls[ 0 ] = 1;
            CConversionReport report;
            ANIMATION::CRigLogicDefinition definition;
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "no solver input" ) );
        }
        {
            CAssetScene scene;
            MakeSolverScene( scene );
            scene.m_rigLogics[ 0 ].skin = -1;
            CConversionReport report;
            ANIMATION::CRigLogicDefinition definition;
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "joint 0 of the rig is joint 1 of the skin" ) );
            scene.m_rigLogics[ 0 ].skin = 0;
            scene.m_rigLogics[ 0 ].jointOfOutput[ 0 ] = 3;
            CConversionReport second;
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( scene, 0, definition, second, "test" ) );
            ASSERT_TRUE( 1 == CountItems( second, REPORTITEM_ERROR, "joint 3 of the skin" ) );
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( scene, 1, definition, second, "test" ) );
            ASSERT_TRUE( 1 == CountItems( second, REPORTITEM_ERROR, "rig logic 1 is not in the scene" ) );
        }
        {
            CAssetScene scene;
            MakeSolverScene( scene );
            scene.m_rigLogics[ 0 ].extras.SetAttribute( "jointRepresentationNonDefault", true );
            CConversionReport report;
            ANIMATION::CRigLogicDefinition definition;
            ASSERT_FALSE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, "jbmd" ) );
        }
        {
            CAssetScene scene;
            MakeSolverScene( scene );
            scene.m_rigLogics[ 0 ].extras.SetAttribute( "unevaluatedLayers", "twsw (entries)" );
            scene.m_rigLogics[ 0 ].solvers.AddChild( "mlbh", GUCEF_DATATYPE_OBJECT );
            CConversionReport report;
            ANIMATION::CRigLogicDefinition definition;
            ASSERT_TRUE( CRigLogicConverter::ToDefinition( scene, 0, definition, report, "test" ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "twsw (entries)" ) && 1 == CountItems( report, REPORTITEM_WARNING, "(mlbh)" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
