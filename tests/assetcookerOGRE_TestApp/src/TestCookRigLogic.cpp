/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the rig logic into .guprig.<codec> files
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

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigLogic.h"
#include "AssetConverterLib_CConversionReport.h"

#include "TestCookerSupport.h"
#include "TestCookRigLogic.h"

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const CORE::CString LevelFolder = "pack/Fx/Level/";

/**
 *  A scene with the skin of the nodes "root", "head", "jaw" and a rig of 3 joints (the third is not in the skin), 2 raw controls and one solver
 *  of two poses on raw control 0 whose second pose writes the one solver input (input 2), which the joint matrix reads
 */
void
BuildRigScene( CAssetScene& scene )
{
    CAssetSkin skin;
    skin.name = "skin";
    static const char* const names[ 3 ] = { "root", "head", "jaw" };
    for ( UInt32 n=0; n<3; ++n )
        skin.joints.push_back( scene.AddNode( names[ n ], n > 0 ? 0 : -1 ) );
    scene.skins.push_back( skin );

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
    solver.solverType = 1;
    solver.functionType = 2;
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
    scene.rigLogics.push_back( rig );
}

bool
CookRigScene( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report )
{
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

/** Reads "<name>.guprig.<codec>" through the codec of its last extension */
bool
ReadDefinitionFile( const CORE::CString& vfsPath, ANIMATION::CRigLogicDefinition& definition )
{
    CORE::CDynamicBuffer bytes;
    CORE::CString problem;
    CORE::CDataNode tree;
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) && CDataFileCodec::FromBuffer( bytes, vfsPath, tree ) && definition.Deserialize( tree, problem );
}

bool
CookRigSceneWithCodec( const CORE::CString& caseFolder, CAssetScene& scene, const CORE::CString& codec, CConversionReport& report )
{
    CCookSettings settings;
    settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookRigLogicTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.RigLogic" );

    GUCEF_TESTFW_TESTCASE( "Rig logic: a scene with a rig of RBF solvers gets a .guprig.json that the runtime reads, the joints named after the skin, the joint that is not in the skin nameless" )
    try
    {
        MakeWorkFolder( "rig_one" );
        CAssetScene scene;
        BuildRigScene( scene );
        CConversionReport report;
        ASSERT_TRUE( CookRigScene( "rig_one", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "rig_one" );
        const CORE::CString resource = LevelFolder + "SolverRig.guprig.json";
        ASSERT_TRUE( VfsFileExists( profileDir + "/" + resource ) );
        ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + resource ) );
        ANIMATION::CRigLogicDefinition definition;
        ASSERT_TRUE( ReadDefinitionFile( profileDir + "/" + resource, definition ) );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        const ANIMATION::CRigLogicDefinition::SContent& c = definition.GetContent();
        ASSERT_TRUE( "SolverRig" == c.name && 3 == c.jointNames.size() && "head" == c.jointNames[ 0 ] && "root" == c.jointNames[ 1 ] && c.jointNames[ 2 ].IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == c.solverInputCount && 1 == c.rbfSolvers.size() && 2 == c.rbfPoses.size() && "solver_up" == c.rbfSolvers[ 0 ].name && 1.0f == c.rbfSolvers[ 0 ].radius );
        ASSERT_TRUE( 2 == c.rbfPoses[ 1 ].outputControlIndices[ 0 ] && 0.5f == c.rbfPoses[ 1 ].outputControlWeights[ 0 ] && 2.0f == c.rbfPoses[ 1 ].scale && 1 == c.rbfLodSolvers.size() );
        ASSERT_TRUE( 1 == c.jointGroups.size() && 2 == c.jointGroups[ 0 ].values.size() && 30.0f == c.jointGroups[ 0 ].values[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rig logic: the setting dataCodec chooses the codec of the file: the binary data node file reads back as the text file does, an unknown codec writes nothing and says so" )
    try
    {
        MakeWorkFolder( "rig_text" );
        CAssetScene textScene;
        BuildRigScene( textScene );
        CConversionReport textReport;
        ASSERT_TRUE( CookRigSceneWithCodec( "rig_text", textScene, "json", textReport ) );
        MakeWorkFolder( "rig_binary" );
        CAssetScene binaryScene;
        BuildRigScene( binaryScene );
        CConversionReport binaryReport;
        ASSERT_TRUE( CookRigSceneWithCodec( "rig_binary", binaryScene, "dnc", binaryReport ) );
        ASSERT_FALSE( binaryReport.HasFailures() );
        const CORE::CString textPath = GetProfileDir( "rig_text" ) + "/" + LevelFolder + "SolverRig.guprig.json";
        const CORE::CString binaryPath = GetProfileDir( "rig_binary" ) + "/" + LevelFolder + "SolverRig.guprig.dnc";
        ASSERT_TRUE( VfsFileExists( textPath ) && VfsFileExists( binaryPath ) && ReportHasFile( binaryReport, binaryPath ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "rig_binary" ) + "/" + LevelFolder + "SolverRig.guprig.json" ) );
        ANIMATION::CRigLogicDefinition fromText, fromBinary;
        ASSERT_TRUE( ReadDefinitionFile( textPath, fromText ) && ReadDefinitionFile( binaryPath, fromBinary ) );
        CORE::CDataNode textTree, binaryTree;
        ASSERT_TRUE( fromText.Serialize( textTree ) && fromBinary.Serialize( binaryTree ) );
        ASSERT_TRUE( textTree == binaryTree );
        CORE::CString problem;
        ASSERT_TRUE( fromBinary.IsValid( problem ) && 1 == fromBinary.GetContent().rbfSolvers.size() && 30.0f == fromBinary.GetContent().jointGroups[ 0 ].values[ 1 ] );

        MakeWorkFolder( "rig_nocodec" );
        CAssetScene unknownScene;
        BuildRigScene( unknownScene );
        CConversionReport unknownReport;
        CookRigSceneWithCodec( "rig_nocodec", unknownScene, "nosuchcodec", unknownReport );
        ASSERT_TRUE( ReportHas( unknownReport, REPORTITEM_ERROR, "nosuchcodec" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "rig_nocodec" ) + "/" + LevelFolder + "SolverRig.guprig.nosuchcodec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rig logic: a rig that cannot be converted gets no file and an error naming the reason; a scene without a rig writes none" )
    try
    {
        MakeWorkFolder( "rig_refused" );
        CAssetScene scene;
        BuildRigScene( scene );
        scene.rigLogics[ 0 ].extras.SetAttribute( "jointRepresentationNonDefault", true );
        CConversionReport report;
        CookRigScene( "rig_refused", scene, report );
        const CORE::CString profileDir = GetProfileDir( "rig_refused" );
        ASSERT_FALSE( VfsFileExists( profileDir + "/" + LevelFolder + "SolverRig.guprig.json" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "jbmd" ) );

        MakeWorkFolder( "rig_none" );
        CAssetScene plain;
        plain.AddNode( "Level" );
        CConversionReport plainReport;
        ASSERT_TRUE( CookRigScene( "rig_none", plain, plainReport ) );
        ASSERT_FALSE( ReportHas( plainReport, REPORTITEM_INFO, "rig logic written" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
