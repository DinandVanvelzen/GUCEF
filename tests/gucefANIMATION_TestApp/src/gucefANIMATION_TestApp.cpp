/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#include "TestAnimationModule.h"
#include "TestAllocationFree.h"
#include "TestAutoMapper.h"
#include "TestBoneNameNormalizer.h"
#include "TestSockets.h"
#include "TestIkRig.h"
#include "TestFullBodyIk.h"
#include "TestRigProgram.h"
#include "TestHumanoidFootIk.h"
#include "TestChainResample.h"
#include "TestChainRetarget.h"
#include "TestTranslationRetarget.h"
#include "TestClipCodecs.h"
#include "TestClipEditor.h"
#include "TestClipLibrary.h"
#include "TestClipQuality.h"
#include "TestPlaceholderClips.h"
#include "TestDeterminism.h"
#include "TestPlayer.h"
#include "TestBlendSpace.h"
#include "TestGraph.h"
#include "TestParallelBatch.h"
#include "TestPoseMath.h"
#include "TestProcedural.h"
#include "TestReferencePose.h"
#include "TestResourceLoader.h"
#include "TestRetarget.h"
#include "TestRigProfiles.h"
#include "TestSkeletonDefinition.h"
#include "TestTracks.h"
#include "TestSkeletonSignature.h"
#include "TestSkeletonSimilarity.h"
#include "TestRigTemplateCatalogue.h"
#include "TestMuscleDecoder.h"
#include "TestRigLogic.h"
#include "TestClothSolver.h"
#include "TestHairStrands.h"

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
        GUCEF::CORE::AppendToPath( logFilename, "gucefANIMATION_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefANIMATION_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "gucefANIMATION_TestApp_Results.xml" );

        PerformAnimationModuleTests();
        PerformSkeletonDefinitionTests();
        PerformPoseMathTests();
        PerformPoseTests();
        PerformTrackTests();
        PerformClipCodecTests();
        PerformResourceLoaderTests();
        PerformRigProfileTests();
        PerformBoneNameNormalizerTests();
        PerformAutoMapperTests();
        PerformReferencePoseTests();
        PerformRetargetTests();
        PerformChainResampleTests();
        PerformChainRetargetTests();
        PerformTranslationRetargetTests();
        PerformPlayerTests();
        PerformBlendSpaceTests();
        PerformGraphTests();
        PerformSocketSetTests();
        PerformIkRigTests();
        PerformFullBodyIkTests();
        PerformRigProgramTests();
        PerformHumanoidFootIkTests();
        PerformProceduralTests();
        PerformParallelBatchTests();
        PerformAllocationFreeTests();
        PerformDeterminismTests();
        PerformClipEditorTests();
        PerformClipLibraryTests();
        PerformClipQualityTests();
        PerformPlaceholderClipTests();
        PerformSkeletonSignatureTests();
        PerformSkeletonSimilarityTests();
        PerformRigTemplateCatalogueTests();
        PerformMuscleDecoderTests();
        PerformRigLogicTests();
        PerformClothSolverTests();
        PerformHairStrandsTests();

        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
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
