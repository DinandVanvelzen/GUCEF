/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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

#include "TestPhysicsModule.h"
#include "TestExecutors.h"
#include "TestStagedRun.h"
#include "TestWorldSettings.h"
#include "TestMassProperties.h"
#include "TestPhysicsShapes.h"
#include "TestShapeCooking.h"
#include "TestBodies.h"
#include "TestPlacementSync.h"
#include "TestIntegration.h"
#include "TestDofLocks.h"
#include "TestStateSnapshotBodies.h"
#include "TestBroadphase.h"
#include "TestNarrowphase.h"
#include "TestManifoldPersistence.h"
#include "TestSensors.h"
#include "TestContactSolver.h"
#include "TestIslandsSleeping.h"
#include "TestColouring.h"
#include "TestPhysicsEvents.h"
#include "TestContactForceReports.h"
#include "TestStability.h"
#include "TestJoints.h"
#include "TestJointBreaking.h"
#include "TestJointStability.h"
#include "TestContinuous.h"
#include "TestSceneQueries.h"
#include "TestQueryBatches.h"
#include "TestCharacterController.h"
#include "TestDeterminism.h"
#include "TestPresentationAndSerialization.h"
#include "TestBackendAndScene.h"
#include "TestWideSolverAndKernels.h"
#include "TestArticulationsAndRagdolls.h"
#include "TestForceFieldsBuoyancyVehicles.h"
#include "TestDeformables.h"
#include "TestFracture.h"
#include "TestFluidsAndGranular.h"
#include "TestWorld2DAndTooling.h"
#include "TestAstroAndRocketry.h"
#include "TestQuantumNuclearAndBlackHoles.h"
#include "TestAdvancedPhysicsDomains.h"
#include "TestPhysicsGapClosures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        GUCEF::CORE::CString logFilename = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( logFilename, "gucefPHYSICS_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefPHYSICS_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "gucefPHYSICS_TestApp_Results.xml" );

        PerformPhysicsModuleTests();
        PerformExecutorsTests();
        PerformStagedRunTests();
        PerformWorldSettingsTests();
        PerformMassPropertiesTests();
        PerformPhysicsShapesTests();
        PerformShapeCookingTests();
        PerformBodiesTests();
        PerformPlacementSyncTests();
        PerformIntegrationTests();
        PerformDofLocksTests();
        PerformStateSnapshotBodiesTests();
        PerformBroadphaseTests();
        PerformNarrowphaseTests();
        PerformManifoldPersistenceTests();
        PerformSensorsTests();
        PerformContactSolverTests();
        PerformIslandsSleepingTests();
        PerformColouringTests();
        PerformPhysicsEventsTests();
        PerformContactForceReportsTests();
        PerformStabilityTests();
        PerformJointsTests();
        PerformJointBreakingTests();
        PerformJointStabilityTests();
        PerformContinuousTests();
        PerformSceneQueriesTests();
        PerformQueryBatchesTests();
        PerformCharacterControllerTests();
        PerformDeterminismTests();
        PerformPresentationAndSerializationTests();
        PerformBackendAndSceneTests();
        PerformWideSolverAndKernelsTests();
        PerformArticulationsAndRagdollsTests();
        PerformForceFieldsBuoyancyVehiclesTests();
        PerformDeformablesTests();
        PerformFractureTests();
        PerformFluidsAndGranularTests();
        PerformWorld2DAndToolingTests();
        PerformAstroAndRocketryTests();
        PerformQuantumNuclearAndBlackHolesTests();
        PerformAdvancedPhysicsDomainsTests();
        PerformPhysicsGapClosuresTests();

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
