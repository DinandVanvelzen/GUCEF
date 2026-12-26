/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#include "TestOgreNextCommandLine.h"
#include "TestOgreNextCookEnvironment.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextCookedTextures.h"
#include "TestOgreNextCookerPlugin.h"
#include "TestOgreNextLayerArrays.h"
#include "TestOgreNextMaterials.h"
#include "TestOgreNextCook.h"
#include "TestOgreNextInMemory.h"
#include "TestOgreNextLevels.h"
#include "TestOgreNextTreeZoom.h"
#include "TestOgreNextLevelTextures.h"
#include "TestOgreNextTerrains.h"
#include "TestOgreNextMeshes.h"
#include "TestOgreNextVertices.h"
#include "TestOgreNextWholeScene.h"
#include "TestOgreNextMorphTargets.h"
#include "TestOgreNextParticles.h"
#include "TestOgreNextSceneData.h"
#include "TestOgreNextSceneExtrasLoader.h"
#include "TestOgreNextSkeletons.h"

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
        CORE::AppendToPath( logFilename, "assetcookerOGRENEXT_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "assetcookerOGRENEXT_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // initializes the modules, as every application using them has to do
        VFS::CVfsGlobal::Instance();
        ASSETCONVERTER::CAssetConverterGlobal::Instance();

        PerformOgreNextCookEnvironmentTests();
        PerformOgreNextCookerPluginTests();

        GUCEF_TESTFW_TESTCASE( "Set up: the plugins and the work folder of the cook tests" )
        GUCEF_TESTFW_ASSERT_TRUE( SetUpOgreNextCookTests() );
        GUCEF_TESTFW_TESTCASE_END
        PerformOgreNextSkeletonTests();
        PerformOgreNextMeshTests();
        PerformOgreNextVertexTests();
        PerformOgreNextLevelTests();
        PerformOgreNextTreeZoomTests();
        PerformOgreNextLevelTextureTests();
        PerformOgreNextTerrainTests();
        PerformOgreNextMorphTargetTests();
        PerformOgreNextMaterialTests();
        PerformOgreNextCookedTextureTests();
        PerformOgreNextLayerArrayTests();
        PerformOgreNextParticleTests();
        PerformOgreNextCookTests();
        PerformOgreNextSceneExtrasLoaderTests();
        PerformOgreNextSceneDataTests();
        PerformOgreNextWholeSceneTests();
        PerformOgreNextInMemoryTests();
        PerformOgreNextCommandLineTests();
        TearDownOgreNextCookTests();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "assetcookerOGRENEXT_TestApp_Results.xml" );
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
