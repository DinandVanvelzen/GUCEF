/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterModel.h"
#include "TestAssetConverterProcessing.h"
#include "TestAssetConverterPipeline.h"
#include "TestAssetConverterCli.h"
#include "TestAssetConverterParticles.h"
#include "TestAssetConverterGas.h"
#include "TestAssetConverterAudio.h"
#include "TestAssetConverterRunModes.h"
#include "TestAssetConverterPackIndex.h"
#include "TestAssetConverterRigEdit.h"
#include "TestAssetConverterSkinWeights.h"
#include "TestAssetConverterRigQuality.h"
#include "TestAssetConverterAnimation.h"
#include "TestAssetConverterCubeTexture.h"
#include "TestAssetConverterTerrain.h"
#include "TestAssetConverterTerrainDetail.h"
#include "TestAssetFoliage.h"
#include "TestAssetDataObject.h"
#include "TestAssetConverterRigDocuments.h"
#include "TestAssetEnvironment.h"
#include "TestAssetLook.h"
#include "TestAssetRuntimeVirtualTexture.h"
#include "TestAssetDecal.h"
#include "TestAssetCameraSequence.h"
#include "TestArrangeModel.h"
#include "TestAssetCameraScene.h"
#include "TestAssetSceneClone.h"
#include "TestAssetClothGroomRig.h"
#include "TestAssetRigLogicConversion.h"
#include "TestAssetClothHairConversion.h"
#include "TestBakedLighting.h"
#include "TestAssetMaterialGraph.h"
#include "TestAssetMaterialData.h"
#include "TestAssetCookPreparation.h"
#include "TestAssetTextureEncoder.h"
#include "TestTextureSizeRule.h"
#include "TestAssetIndexOrder.h"
#include "TestFoliageLevels.h"
#include "TestMeshSimplifier.h"
#include "TestSurfaceTransfer.h"
#include "TestSurfaceTransferBake.h"
#include "TestViewAwareReduction.h"
#include "TestSurfaceImportance.h"
#include "TestSurfaceTuner.h"
#include "TestMaterialSurfaceSampler.h"
#include "TestSurfaceComparison.h"
#include "TestAssetSceneMath.h"
#include "TestPackProjectContract.h"
#include "TestPackProjectModel.h"
#include "TestPackProjectTable.h"
#include "TestPlatformProfiles.h"
#include "TestPackBuildSteps.h"
#include "TestPackBuildOutputs.h"
#include "TestPackBuildKeys.h"
#include "TestPackBuildReferences.h"
#include "TestPackBuildPlanner.h"
#include "TestPackBuildCache.h"
#include "TestPackBuildRun.h"
#include "TestPackProjectOperations.h"
#include "TestPackProjectPublish.h"
#include "TestPackProjectScript.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "AssetConverterLib_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "AssetConverterLib_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        bool ready = false;
        {
            // the plugins of the converter and the tests; every test below needs them
            GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.Setup" );
            GUCEF_TESTFW_TESTCASE( "Setup: the JSON, zlib, image and zip plugins load, the work folder is mounted, the test plugins register" )
            try
            {
                ready = SetUpConverterTests();
                GUCEF_TESTFW_ASSERT_TRUE( ready );
            }
            catch ( ... )
            {
                GUCEF_TESTFW_ERRORHERE;
            }
            GUCEF_TESTFW_TESTCASE_END
        }

        if ( ready )
        {
            PerformAssetConverterModelTests();
            PerformAssetConverterParticleTests();
            PerformAssetConverterGasTests();
            PerformAssetConverterAudioTests();
            PerformAssetConverterProcessingTests();
            PerformAssetConverterPipelineTests();
            PerformAssetConverterRunModeTests();
            PerformAssetConverterPackIndexTests();
            PerformAssetConverterRigEditTests();
            PerformAssetConverterSkinWeightTests();
            PerformAssetConverterRigQualityTests();
            PerformAssetConverterAnimationTests();
            PerformAssetConverterCubeTextureTests();
            PerformAssetConverterTerrainTests();
            PerformAssetConverterTerrainDetailTests();
            PerformAssetFoliageTests();
            PerformAssetDataObjectTests();
            PerformAssetConverterRigDocumentTests();
            PerformAssetEnvironmentTests();
            PerformAssetLookTests();
            PerformAssetRuntimeVirtualTextureTests();
            PerformAssetDecalTests();
            PerformAssetCameraSequenceTests();
            PerformAssetCameraSceneTests();
            PerformAssetSceneCloneTests();
            PerformAssetClothGroomRigTests();
            PerformAssetRigLogicConversionTests();
            PerformAssetClothHairConversionTests();
            PerformAssetBakedLightingTests();
            PerformAssetMaterialGraphTests();
            PerformAssetMaterialDataTests();
            PerformAssetCookPreparationTests();
            PerformAssetTextureEncoderTests();
            PerformTextureSizeRuleTests();
            PerformAssetIndexOrderTests();
            PerformArrangeModelTests();
            PerformMeshSimplifierTests();
            PerformFoliageLevelTests();
            PerformSurfaceTransferTests();
            PerformSurfaceTransferBakeTests();
            PerformViewAwareReductionTests();
            PerformSurfaceTunerTests();
            PerformSurfaceImportanceTests();
            PerformMaterialSurfaceSamplerTests();
            PerformSurfaceComparisonTests();
            PerformAssetSceneMathTests();
            PerformPackProjectContractTests();
            PerformPackProjectModelTests();
            PerformPackProjectTableTests();
            PerformPlatformProfileTests();
            PerformPackBuildStepTests();
            PerformPackBuildOutputTests();
            PerformPackBuildKeyTests();
            PerformPackBuildReferenceTests();
            PerformPackBuildPlannerTests();
            PerformPackBuildCacheTests();
            PerformPackBuildRunTests();
            PerformPackProjectOperationTests();
            PerformPackProjectPublishTests();
            PerformPackProjectScriptTests();
            PerformAssetConverterCliTests();
        }
        TearDownConverterTests();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "AssetConverterLib_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );

        CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
