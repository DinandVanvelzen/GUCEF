/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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

#include "TestCookerSupport.h"
#include "TestCookerMeshes.h"
#include "TestCookerSkinning.h"
#include "TestCookerVertices.h"
#include "TestCookerMaterials.h"
#include "TestCookerOutputs.h"
#include "TestCookerPipeline.h"
#include "TestCookerParticles.h"
#include "TestCookerAudio.h"
#include "TestCookFoliage.h"
#include "TestCookRuntimeVirtualTexture.h"
#include "TestCookDataObject.h"
#include "TestCookLevel.h"
#include "TestCookerTerrain.h"
#include "TestCookExpansion.h"
#include "TestCookSequence.h"
#include "TestCookLook.h"
#include "TestCookBakedLighting.h"
#include "TestCookLightProfile.h"
#include "TestCookRigLogic.h"
#include "TestCookClothHair.h"
#include "TestCookLodAuto.h"
#include "TestCookLevelTextures.h"
#include "TestCookPlan.h"
#include "TestCookImpostorBaker.h"
#include "TestCookImpostorCook.h"
#include "TestCookMaterialGraph.h"
#include "TestCookedRendering.h"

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
        CORE::AppendToPath( logFilename, "assetcookerOGRE_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "assetcookerOGRE_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        bool ready = false;
        {
            // the plugins the tests need, the glTF plugin among them
            GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Setup" );
            GUCEF_TESTFW_TESTCASE( "Setup: Ogre starts without a render system, the Ogre plugins, the JSON, zlib, image and glTF plugins and the cooker load and the work folder is mounted" )
            try
            {
                ready = SetUpCookerTests();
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
            PerformCookerMeshesTests();
            PerformCookerSkinningTests();
            PerformCookerVerticesTests();
            PerformCookerMaterialsTests();
            PerformCookerOutputsTests();
            PerformCookerParticlesTests();
            PerformCookerAudioTests();
            PerformCookFoliageTests();
            PerformCookRuntimeVirtualTextureTests();
            PerformCookDataObjectTests();
            PerformCookLevelTests();
            PerformCookerTerrainTests();
            PerformCookExpansionTests();
            PerformCookSequenceTests();
            PerformCookLookTests();
            PerformCookBakedLightingTests();
            PerformCookLightProfileTests();
            PerformCookRigLogicTests();
            PerformCookClothHairTests();
            PerformCookLodAutoTests();
            PerformCookLevelTextureTests();
            PerformCookPlanTests();
            PerformCookImpostorBakerTests();
            PerformCookImpostorCookTests();
            PerformCookLodFadeTests();
            PerformCookMaterialGraphTests();
            PerformCookerPipelineTests();
            PerformCookedRenderingCookTests();
        }
        TearDownCookerTests();

        // what was cooked drawn, by an Ogre with a render system
        if ( ready )
            PerformCookedRenderingTests();
        RemoveWorkRoot();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "assetcookerOGRE_TestApp_Results.xml" );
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
