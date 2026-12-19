/*
 *  assetpluginUNREAL_TestApp: Test application for the Unreal plugin of the asset converter (assetpluginUNREAL)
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

#include <stdlib.h>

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

#include "TestUnrealSupport.h"
#include "TestUnrealPackage.h"
#include "TestUnrealProperties.h"
#include "TestUnrealRobustness.h"
#include "TestUnrealImporter.h"
#include "TestUnrealMesh.h"
#include "TestUnrealCharacter.h"
#include "TestUnrealOodle.h"
#include "TestUnrealTexture.h"
#include "TestUnrealDeltaTexture.h"
#include "TestUnrealPackRecogniser.h"
#include "TestUnrealPackTriage.h"
#include "TestUnrealLegacyForms.h"
#include "TestUnrealNiagara.h"
#include "TestUnrealSound.h"
#include "TestUnrealKinds.h"
#include "TestUnrealDataObjects.h"
#include "TestUnrealInput.h"
#include "TestUnrealBehave.h"
#include "TestUnrealGraphReport.h"
#include "TestUnrealMovieScene.h"
#include "TestUnrealCollision.h"
#include "TestUnrealAnimSequence.h"
#include "TestUnrealAnimSequencer.h"
#include "TestUnrealBlueprint.h"
#include "TestUnrealBlueprintConverter.h"
#include "TestUnrealCascade.h"
#include "TestUnrealCascadeConverter.h"
#include "TestUnrealLevelSequence.h"
#include "TestUnrealTextureCube.h"
#include "TestUnrealAnimAssets.h"
#include "TestUnrealBlendSpace.h"
#include "TestUnrealPoseAsset.h"
#include "TestUnrealAnimBlueprint.h"
#include "TestUnrealTransitionRule.h"
#include "TestUnrealEdGraphPinsLegacy.h"
#include "TestUnrealSockets.h"
#include "TestUnrealLandscape.h"
#include "TestUnrealLandscapeMaterial.h"
#include "TestUnrealFoliage.h"
#include "TestUnrealFoliageActor.h"
#include "TestUnrealWind.h"
#include "TestUnrealChaosCloth.h"
#include "TestUnrealGroom.h"
#include "TestUnrealDna.h"
#include "TestUnrealMaterialLowering.h"
#include "TestUnrealMaterialData.h"
#include "TestUnrealMaterialAssets.h"
#include "TestUnrealInstancedMesh.h"
#include "TestUnrealLevelReader.h"
#include "TestUnrealLevelConverter.h"
#include "TestUnrealLights.h"
#include "TestUnrealLook.h"
#include "TestUnrealLevelBlueprints.h"
#include "TestUnrealRigs.h"
#include "TestUnrealControlRig.h"
#include "TestUnrealRigHierarchy.h"
#include "TestUnrealLodSettings.h"
#include "TestUnrealModel.h"
#include "TestUnrealSplineMesh.h"
#include "TestUnrealSequenceBinding.h"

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
        CORE::AppendToPath( logFilename, "assetpluginUNREAL_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "assetpluginUNREAL_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        bool ready = false;
        {
            // the plugins the tests need: zip archives and the Unreal plugin
            GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Setup" );
            GUCEF_TESTFW_TESTCASE( "Setup: the zip and Unreal plugins load and the work folder is mounted" )
            try
            {
                ready = SetUpUnrealTests();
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
            // GUCEF_TEST_UNREAL_ONLY, a list of suite names (package, properties, robustness, importer, mesh, character, oodle, texture, forms, triage), limits the run
            const char* only = getenv( "GUCEF_TEST_UNREAL_ONLY" );
            const CORE::CString selection = GUCEF_NULL != only ? CORE::CString( only ) : CORE::CString();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "package" ) >= 0 ) PerformUnrealPackageTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "properties" ) >= 0 ) PerformUnrealPropertyTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "robustness" ) >= 0 ) PerformUnrealRobustnessTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "importer" ) >= 0 ) PerformUnrealImporterTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "mesh" ) >= 0 ) PerformUnrealMeshTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "character" ) >= 0 ) PerformUnrealCharacterTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "oodle" ) >= 0 ) PerformUnrealOodleTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "texture" ) >= 0 ) PerformUnrealTextureTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "delta" ) >= 0 ) PerformUnrealDeltaTextureTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "recogniser" ) >= 0 ) PerformUnrealPackRecogniserTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "forms" ) >= 0 ) PerformUnrealLegacyFormTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "niagara" ) >= 0 ) PerformUnrealNiagaraTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "sound" ) >= 0 ) PerformUnrealSoundTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "kinds" ) >= 0 ) PerformUnrealKindsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "moviescene" ) >= 0 ) PerformUnrealMovieSceneTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "collision" ) >= 0 ) PerformUnrealCollisionTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "animsequence" ) >= 0 ) PerformUnrealAnimSequenceTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "animsequencer" ) >= 0 ) PerformUnrealAnimSequencerTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "blueprint" ) >= 0 ) PerformUnrealBlueprintTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "blueprintconverter" ) >= 0 ) PerformUnrealBlueprintConverterTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "cascade" ) >= 0 ) PerformUnrealCascadeTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "cascadeconverter" ) >= 0 ) PerformUnrealCascadeConverterTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "levelsequence" ) >= 0 ) PerformUnrealLevelSequenceTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "texturecube" ) >= 0 ) PerformUnrealTextureCubeTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "animassets" ) >= 0 ) PerformUnrealAnimAssetsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "blendspace" ) >= 0 ) PerformUnrealBlendSpaceTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "poseasset" ) >= 0 ) PerformUnrealPoseAssetTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "animblueprint" ) >= 0 ) PerformUnrealAnimBlueprintTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "transitionrule" ) >= 0 ) PerformUnrealTransitionRuleTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "edgraphpinslegacy" ) >= 0 ) PerformUnrealEdGraphPinsLegacyTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "sockets" ) >= 0 ) PerformUnrealSocketsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "landscape" ) >= 0 ) PerformUnrealLandscapeTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "landscapematerial" ) >= 0 ) PerformUnrealLandscapeMaterialTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "foliage" ) >= 0 ) PerformUnrealFoliageTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "foliageactor" ) >= 0 ) PerformUnrealFoliageActorTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "wind" ) >= 0 ) PerformUnrealWindTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "materiallowering" ) >= 0 ) PerformUnrealMaterialLoweringTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "materialdata" ) >= 0 ) PerformUnrealMaterialDataTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "materialassets" ) >= 0 ) PerformUnrealMaterialAssetsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "instancedmesh" ) >= 0 ) PerformUnrealInstancedMeshTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "levelreader" ) >= 0 ) PerformUnrealLevelReaderTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "levelconverter" ) >= 0 ) PerformUnrealLevelConverterTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "lights" ) >= 0 ) PerformUnrealLightsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "look" ) >= 0 ) PerformUnrealLookTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "levelblueprints" ) >= 0 ) PerformUnrealLevelBlueprintsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "rigs" ) >= 0 ) PerformUnrealRigTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "controlrig" ) >= 0 ) PerformUnrealControlRigTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "righierarchy" ) >= 0 || selection.HasSubstr( "controlrig" ) >= 0 ) PerformUnrealRigHierarchyTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "lodsettings" ) >= 0 ) PerformUnrealLodSettingsTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "bspmodel" ) >= 0 ) PerformUnrealModelTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "splinemesh" ) >= 0 ) PerformUnrealSplineMeshTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "sequencebinding" ) >= 0 ) PerformUnrealSequenceBindingTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "dataobjects" ) >= 0 ) PerformUnrealDataObjectTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "input" ) >= 0 ) PerformUnrealInputTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "behave" ) >= 0 ) PerformUnrealBehaveTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "graph" ) >= 0 ) PerformUnrealGraphReportTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "chaoscloth" ) >= 0 ) PerformUnrealChaosClothTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "groom" ) >= 0 ) PerformUnrealGroomTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "dna" ) >= 0 ) PerformUnrealDnaTests();
            if ( selection.IsNULLOrEmpty() || selection.HasSubstr( "triage" ) >= 0 ) PerformUnrealPackTriage();
        }
        TearDownUnrealTests();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "assetpluginUNREAL_TestApp_Results.xml" );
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
