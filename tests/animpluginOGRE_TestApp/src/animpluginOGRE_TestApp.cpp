/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestOgreAnimSupport.h"
#include "TestPluginLoad.h"
#include "TestSkeletonInstance.h"
#include "TestSkinningPaletteUpdater.h"
#include "TestOgreImport.h"
#include "TestPoseApplier.h"
#include "TestMorphWeights.h"
#include "TestRigLogicChain.h"
#include "TestSocketEffects.h"
#include "TestClothDeformer.h"
#include "TestHairAttacher.h"
#include "TestHairRenderer.h"
#include "TestRigLogicDriver.h"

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
        GUCEF::CORE::CString logFilename = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( logFilename, "animpluginOGRE_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "animpluginOGRE_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "animpluginOGRE_TestApp_Results.xml" );

        PerformPluginLoadTests();
        PerformAnimationEffectBridgeDataTests();

        // first Ogre without a render system: the cooker makes the test creature, the skeleton work needs nothing more
        bool cooked = false;
        GUCEF_TESTFW_TESTCASE( "Setup: Ogre starts without a render system, the cooker and its plugins load and the test creature cooks" )
        try
        {
            cooked = SetUpCookingOgre() && CookTestCreature();
            GUCEF_TESTFW_ASSERT_TRUE( cooked );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
        if ( cooked )
        {
            PerformSkeletonWithoutRenderSystemTests();
            PerformRigLogicChainTests();                // the data store codecs of the cook plugins are loaded now
            PerformOgreImportTests();
            PerformPoseApplierTests();
            PerformMorphWeightTests();
        }
        TearDownCookingOgre();

        // then with the OpenGL 3+ render system, headless: entities and pictures
        const GUCEF::CORE::CString noRenderReason = GetNoRenderReason();
        if ( cooked && noRenderReason.IsNULLOrEmpty() )
        {
            bool rendering = false;
            GUCEF_TESTFW_TESTCASE( "Setup: Ogre starts with the OpenGL 3+ render system in a hidden window and the shader generator" )
            try
            {
                rendering = SetUpRenderingOgre();
                GUCEF_TESTFW_ASSERT_TRUE( rendering );
            }
            catch ( ... )
            {
                GUCEF_TESTFW_ERRORHERE;
            }
            GUCEF_TESTFW_TESTCASE_END
            if ( rendering )
            {
                PerformSkeletonInstanceSkinningTests();
                PerformSkinningPaletteUpdaterTests();
                PerformAnimatedEntityTests();
                PerformClothDeformerTests();
                PerformHairAttacherTests();
                PerformHairRendererTests();
                PerformRigLogicDriverTests();
                PerformSocketEffectTests();
            }
            TearDownRenderingOgre();
        }
        else
        if ( !noRenderReason.IsNULLOrEmpty() )
        {
            GUCEF_LOG( GUCEF::CORE::LOGLEVEL_IMPORTANT, "animpluginOGRE_TestApp: the tests with a render system are skipped: " << noRenderReason );
        }
        TearDownWork();

        GUCEF::CORE::CLogStreamScope::FlushLogs();
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        GUCEF::CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                       "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
