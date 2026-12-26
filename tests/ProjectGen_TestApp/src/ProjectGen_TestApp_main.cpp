/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#include "TestIncludeDirInstruction.h"
#include "TestModuleInfoMerge.h"

#include "TestGeneratorFeatures.h"
#include "TestAndroidGradle.h"
#include "TestNsisInstaller.h"
#include "TestConanRecipe.h"
#include "TestConanPackages.h"
#include "TestCpuInstruction.h"
#include "TestCargoPackages.h"
#include "TestMsvcCompilerFlags.h"
#include "TestNuGetPackages.h"
#include "TestPackageDefinitions.h"
#include "TestMavenPackages.h"
#include "TestRpmProvider.h"
#include "TestPackageFeedSafety.h"
#include "TestPackageProviderManager.h"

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
        GUCEF::CORE::AppendToPath( logFilename, "ProjectGen_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );

        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "ProjectGen_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // Load configured plugins via CConfigStore / CPluginControl
        GUCEF::PROJECTGEN::CProjectGenGlobal::Instance();
        GUCEF::CORE::CString bootstrapPath = GUCEF::CORE::GetEnv( "GUCEF_TEST_BOOTSTRAP_FILE" );
        if ( bootstrapPath.IsNULLOrEmpty() )
        {
            bootstrapPath = GUCEF::CORE::RelativePath( "$MODULEDIR$" );
            GUCEF::CORE::AppendToPath( bootstrapPath, "ProjectGen_TestApp_bootstrap.ini" );
        }
        if ( GUCEF::CORE::FileExists( bootstrapPath ) )
        {
            GUCEF::CORE::CConfigStore& configStore = GUCEF::CORE::CCoreGlobal::Instance()->GetConfigStore();
            configStore.SetBootstrapConfigFile( bootstrapPath );
            configStore.LoadConfig();
        }
        else
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_IMPORTANT, "ProjectGen_TestApp: Bootstrap config not found at \"" + bootstrapPath + "\"; running without configured plugins" );
        }

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "ProjectGen_TestApp_Results.xml" );

        PerformPackageDefinitionTests();
        PerformIncludeDirInstructionTests();
        PerformCpuInstructionTests();
        PerformModuleInfoMergeTests();
        PerformGeneratorFeatureTests();
        PerformAndroidGradleTests();
        PerformNsisInstallerTests();
        PerformConanRecipeTests();
        PerformConanPackagesTests();
        PerformCargoPackageTests();
        PerformMsvcCompilerFlagsTests();
        PerformNuGetPackagesTests();
        PerformMavenPackagesTests();
        PerformRpmProviderTests();
        PerformPackageFeedSafetyTests();
        PerformPackageProviderManagerTests();

        GUCEF::CORE::CLogStreamScope::FlushLogs();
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
