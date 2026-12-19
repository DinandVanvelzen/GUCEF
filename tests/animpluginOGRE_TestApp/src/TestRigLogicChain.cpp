/*
 *  animpluginOGRE_TestApp: Tests of the chain from the rig logic of a scene to the pose modifier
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigLogic.h"
#include "AssetConverterLib_CRigLogicConverter.h"
#include "AssetConverterLib_CConversionReport.h"
#include "gucefANIMATION_CSkeletonDefinition.h"
#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"
#include "gucefANIMATION_CRigLogicPoseModifier.h"
#include "gucefANIMATION_CAnimationParameterBlock.h"
#include "gucefANIMATION_CPose.h"
#include "gucefANIMATION_CModelSpacePose.h"

#include "animpluginOGRE_CRigLogicFile.h"
#include "TestRigLogicChain.h"

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRE;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

bool
IsNear( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabs( a - b ) <= tolerance;
}

/**
 *  A rig of 3 joints (rig joint 0 is the skin joint "head", 1 is "root", 2 is not in the skin), 2 raw controls and one RBF solver on raw control 0
 *  with two poses at 0 and 1 (interpolative, Euclidean, linear kernel, radius 1): the weights are 1 - x and x. The second pose adds weight * scale 2
 *  * output weight 0.5 to the one solver input (input 2), which the joint matrix reads: joint 1 gets 2 along x and 30 degrees about y per unit.
 */
ASSETCONVERTER::CAssetScene*
MakeScene( void )
{
    ASSETCONVERTER::CAssetScene* scene = new ASSETCONVERTER::CAssetScene();
    ASSETCONVERTER::CAssetSkin skin;
    skin.name = "skin";
    static const char* const names[ 3 ] = { "root", "head", "jaw" };
    for ( UInt32 n=0; n<3; ++n )
        skin.joints.push_back( scene->AddNode( names[ n ], n > 0 ? 0 : -1 ) );
    scene->skins.push_back( skin );

    ASSETCONVERTER::CAssetRigLogic rig;
    rig.name = "SolverRig";
    rig.skin = 0;
    rig.lodCount = 1;
    rig.guiControls.push_back( "CTRL_a" );
    rig.rawControls.push_back( "rawA" ); rig.rawControls.push_back( "rawB" );
    rig.blendShapes.push_back( "Smile" );
    rig.jointOfOutput.push_back( 1 ); rig.jointOfOutput.push_back( 0 ); rig.jointOfOutput.push_back( ASSETCONVERTER::CAssetRigLogic::NoJoint );
    for ( UInt32 j=0; j<9; ++j )
    {
        rig.neutralTranslations.push_back( 0.0f );
        rig.neutralRotations.push_back( 0.0f );
    }
    rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 0 );
    rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    rig.rbfPoseControls.push_back( "poseUp" );
    rig.solverInputCount = 1;
    rig.jointRows = 27;
    rig.jointColumns = 3;
    ASSETCONVERTER::CAssetRigLogic::SJointGroup group;
    group.lods.push_back( 2 );
    group.inputs.push_back( 2 );
    group.outputs.push_back( 9 ); group.outputs.push_back( 13 );
    group.values.push_back( 2.0f ); group.values.push_back( 30.0f );
    group.joints.push_back( 1 );
    rig.jointGroups.push_back( group );
    // the blend shape reads the solver input too
    rig.blendShapeLods.push_back( 1 );
    rig.blendShapeInputs.push_back( 2 );
    rig.blendShapeOutputs.push_back( 0 );
    ASSETCONVERTER::CAssetRigLogic::SRbfSolver solver;
    solver.name = "solver_up";
    solver.rawControls.push_back( 0 );
    solver.poses.push_back( 0 ); solver.poses.push_back( 1 );
    solver.targetValues.push_back( 0.0f ); solver.targetValues.push_back( 1.0f );
    solver.radius = 1.0f;
    solver.solverType = 1;
    solver.functionType = 2;
    rig.rbfSolvers.push_back( solver );
    ASSETCONVERTER::CAssetRigLogic::SRbfPose rest;
    rest.name = "rest";
    ASSETCONVERTER::CAssetRigLogic::SRbfPose up;
    up.name = "up";
    up.scale = 2.0f;
    up.outputControls.push_back( 2 );
    up.outputWeights.push_back( 0.5f );
    rig.rbfPoses.push_back( rest );
    rig.rbfPoses.push_back( up );
    rig.rbfLodSolvers.push_back( ASSETCONVERTER::CAssetRigLogic::TUInt16Vector( 1, 0 ) );
    scene->rigLogics.push_back( rig );
    return scene;
}

/** The skeleton root, head (child of root), jaw (child of head) with the bind positions root (0,0,0), head (0,1,0), jaw (0,0.5,0.25) */
bool
MakeSkeleton( CSkeletonDefinition& skeleton )
{
    CSkeletonDefinitionBuilder builder;
    builder.SetId( "test/solverface" );
    MATH::TFloat32Transform3D transform;
    builder.AddBone( "root", -1, transform );
    transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
    builder.AddBone( "head", 0, transform );
    transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.5f, 0.25f );
    builder.AddBone( "jaw", 1, transform );
    if ( !builder.Build( skeleton ) )
        return false;
    return 3 == skeleton.GetBoneCount();
}

}

void
PerformRigLogicChainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigLogicChain: a rig of a scene with an RBF solver goes through the converter, the file, the loader and the pose modifier to the joints it moves" )
    try
    {
        ASSETCONVERTER::CAssetScene* scene = MakeScene();
        ASSETCONVERTER::CConversionReport report;
        CRigLogicDefinition converted;
        CORE::CDynamicBuffer bytes( 1024, true );
        CORE::CDynamicBuffer binaryBytes( 1024, true );
        const bool made = ASSETCONVERTER::CRigLogicConverter::ToDefinition( *scene, 0, converted, report, "test" ) &&
                          ASSETCONVERTER::CRigLogicConverter::ToFile( converted, bytes, report, "test", "SolverRig.guprig.json" ) &&
                          ASSETCONVERTER::CRigLogicConverter::ToFile( converted, binaryBytes, report, "test", "SolverRig.guprig.dnc" );
        delete scene;
        ASSERT_TRUE( made );

        // the loader takes the codec from the last extension and checks the content; a name without a codec is refused by name
        CRigLogicDefinition definition;
        CORE::CString problem;
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig.guprig", definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "SolverRig.guprig" ) >= 0 && problem.HasSubstr( "codec" ) >= 0 );
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig", definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "no codec" ) >= 0 );
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig.guprig.nosuchcodec", definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "nosuchcodec" ) >= 0 );
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig.json", definition, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "guprig" ) >= 0 );
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize() / 2, "SolverRig.guprig.json", definition, problem ) );
        ASSERT_FALSE( CRigLogicFile::Parse( binaryBytes.GetConstBufferPtr(), binaryBytes.GetDataSize() / 2, "SolverRig.guprig.dnc", definition, problem ) );
        ASSERT_FALSE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig.guprig.dnc", definition, problem ) );

        // the binary data node file holds the same rig as the text file
        CRigLogicDefinition fromBinary;
        ASSERT_TRUE( CRigLogicFile::Parse( binaryBytes.GetConstBufferPtr(), binaryBytes.GetDataSize(), "dir/SolverRig.guprig.dnc", fromBinary, problem ) );
        ASSERT_TRUE( CRigLogicFile::Parse( bytes.GetConstBufferPtr(), bytes.GetDataSize(), "SolverRig.guprig.json", definition, problem ) );
        CORE::CDataNode textTree, binaryTree;
        ASSERT_TRUE( definition.Serialize( textTree ) && fromBinary.Serialize( binaryTree ) && textTree == binaryTree );
        ASSERT_TRUE( 1 == definition.GetContent().rbfSolvers.size() && 3 == definition.GetContent().jointNames.size() );

        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeSkeleton( skeleton ) );
        CRigLogicPoseModifier modifier;
        ASSERT_TRUE( modifier.SetDefinition( definition, problem ) );
        struct SSink : public CIRigLogicWeightSink
        {
            Float32 shape;
            SSink( void ) : shape( -1.0f ) {}
            virtual void OnRigLogicWeights( const CRigLogicDefinition&, const Float32* s, UInt32 sc, const Float32*, UInt32 ) { if ( 1 == sc ) shape = s[ 0 ]; }
        } sink;
        modifier.SetWeightSink( &sink );
        CAnimationParameterBlock parameters;
        CAnimationParameterBlock::SParameterInfo info;
        info.type = ANIMATIONPARAMETERTYPE_FLOAT;
        info.name = "CTRL_a";
        const UInt32 parameter = parameters.AddParameter( info );
        ASSERT_TRUE( modifier.BindParameters( parameters, problem ) && modifier.Bind( skeleton, GUCEF_NULL, problem ) );

        // gui 0.5: the weights of the poses are 0.5 and 0.5, the solver input 0.5 * 2 * 0.5 = 0.5, the root moves 1 along x and turns 15 degrees about y
        CPose pose;
        skeleton.GetBindPose( pose );
        CModelSpacePose model;
        parameters.SetFloat( parameter, 0.5f );
        modifier.Update( 0.016f, parameters );
        modifier.Apply( pose, model, 1.0f );
        const Float32 half = (Float32) sin( 7.5 * 3.14159265358979 / 180.0 ), cosHalf = (Float32) cos( 7.5 * 3.14159265358979 / 180.0 );
        ASSERT_TRUE( IsNear( pose.GetTranslation( 0 ).x, 1.0f ) && IsNear( pose.GetTranslation( 0 ).y, 0.0f ) );
        ASSERT_TRUE( IsNear( pose.GetRotation( 0 ).y, half ) && IsNear( pose.GetRotation( 0 ).w, cosHalf ) && IsNear( pose.GetRotation( 0 ).x, 0.0f ) && IsNear( pose.GetRotation( 0 ).z, 0.0f ) );
        // the joint that is not in the skin and the joints that no group moves stay at their bind pose
        ASSERT_TRUE( IsNear( pose.GetTranslation( 1 ).x, 0.0f ) && IsNear( pose.GetTranslation( 1 ).y, 1.0f ) && IsNear( pose.GetRotation( 1 ).w, 1.0f ) );
        ASSERT_TRUE( IsNear( pose.GetTranslation( 2 ).y, 0.5f ) && IsNear( pose.GetRotation( 2 ).w, 1.0f ) );
        ASSERT_TRUE( IsNear( sink.shape, 0.5f ) );

        // gui 1: only the second pose has weight, the solver input is 1: 2 along x and 30 degrees about y
        skeleton.GetBindPose( pose );
        parameters.SetFloat( parameter, 1.0f );
        modifier.Update( 0.016f, parameters );
        modifier.Apply( pose, model, 1.0f );
        const Float32 quarter = (Float32) sin( 15.0 * 3.14159265358979 / 180.0 );
        ASSERT_TRUE( IsNear( pose.GetTranslation( 0 ).x, 2.0f ) && IsNear( pose.GetRotation( 0 ).y, quarter ) && IsNear( sink.shape, 1.0f ) );

        // gui 0: the first pose has the weight and writes nothing
        skeleton.GetBindPose( pose );
        parameters.SetFloat( parameter, 0.0f );
        modifier.Update( 0.016f, parameters );
        modifier.Apply( pose, model, 1.0f );
        ASSERT_TRUE( IsNear( pose.GetTranslation( 0 ).x, 0.0f ) && IsNear( pose.GetRotation( 0 ).w, 1.0f ) && IsNear( sink.shape, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
