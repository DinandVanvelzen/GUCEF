/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#include "OgreLineTestSupport.h"
#include "TestSupport.h"
#include "common/TestStreamAdapters.h"
#include "TestLogAdapter.h"
#include "TestRootWithoutFiles.h"
#include "TestLiveRootPlugins.h"
#include "TestPluginLoading.h"
#include "common/TestVfsArchive.h"
#include "common/TestSfxConversion.h"
#include "common/TestIOAccessArchive.h"
#include "TestImageCodec.h"
#include "TestDdsOgreCodec.h"
#include "TestWorkQueue.h"
#include "TestFutureBridge.h"
#include "TestWorkQueueBenchmark.h"
#include "TestRenderContextScope.h"
#include "TestDebugDrawRenderer.h"
#include "TestEffects.h"
#include "TestMeshParticles.h"
#include "TestEffectLayersArea.h"
#include "TestEffectLayersBeam.h"
#include "TestSpecialEffects.h"
#include "TestGasSolver.h"
#include "TestGasVolume.h"
#include "TestTerrainDefinition.h"
#include "TestTerrainBuilder.h"
#include "TestFoliageFormats.h"
#include "TestGrassField.h"
#include "TestTerrainMeshBuilder.h"
#include "TestBakedLightingFormats.h"
#include "TestInstanceBatchBuilder.h"
#include "TestMaterialGraphRuntime.h"
#include "TestMaterialGraphPixelStage.h"
#include "TestSceneLook.h"
#include "TestLodHysteresis.h"
#include "TestSceneLookRender.h"
#include "TestShaderExtensions.h"
#include "TestSky.h"
#include "TestDecals.h"
#include "TestLevelSequencePlayer.h"
#include "TestInstanceExpansionLoader.h"
#include "TestImpostor.h"
#include "TestGucefSkinning.h"
#include "TestHardwareSkinning.h"
#include "TestSkinningBenchmark.h"
#include "TestTextureSampling.h"

using namespace GUCEF;
using namespace GUCEF_OGRELINE_TEST_NAMESPACE;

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
        CORE::AppendToPath( logFilename, "pluginglueOGRE_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );
        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the modules, as every application using them has to do
        VFS::CVfsGlobal::Instance();
        IMAGE::CImageGlobal::Instance();

        RemoveTestWorkDir();

        GUCEF_TESTFW_INIT( "pluginglueOGRE_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // data only: no Ogre systems
        PerformTerrainDefinitionTests();
        PerformTerrainBuilderTests();
        PerformFoliageFormatTests();
        PerformGrassFieldDataTests();
        PerformTerrainMeshBuilderDataTests();
        PerformBakedLightingFormatTests();
        PerformSceneLookTests();
        PerformLodHysteresisTests();
        PerformSfxConversionTests();

        // these make their own Ogre systems, and need that there are none
        PerformStreamAdapterTests();
        PerformLogAdapterTests();
        PerformRootWithoutFilesTests();
        PerformLiveRootPluginTests();

        // the Ogre systems of the support library, and the plugins in them
        PerformPluginLoadingTests();
        PerformVfsArchiveTests();
        PerformIOAccessArchiveTests();
        PerformImageCodecTests();
        PerformDdsOgreCodecTests();
        PerformWorkQueueTests();
        PerformFutureBridgeTests();
        PerformWorkQueueBenchmarkTests();
        PerformPluginUnloadingTests();

        // the owner of the Ogre line in the arbiter, with its own load and unload of the support library
        PerformRenderContextScopeTests();

        // these make the Ogre systems again, with a render system
        PerformDebugDrawRendererTests();
        PerformInstanceBatchBuilderTests();
        PerformMaterialGraphRuntimeTests();
        PerformMaterialGraphPixelStageTests();
        PerformInstanceExpansionLoaderTests();
        PerformLevelSequencePlayerTests();
        PerformSceneLookRenderTests();
        PerformShaderExtensionsTests();
        PerformSkyTests();
        PerformDecalTests();
        PerformEffectTests();
        PerformEffectLayersAreaTests();
        PerformEffectLayersBeamTests();
        PerformGasSolverTests();
        PerformGasVolumeTests();
        PerformSpecialEffectTests();
        PerformImpostorTests();
        PerformGucefSkinningTests();
        PerformHardwareSkinningTests();
        PerformSkinningBenchmarkTests();
        PerformTextureSamplingTests();
        PerformGrassFieldRenderTests();
        PerformTerrainMeshBuilderRenderTests();
        PerformMeshParticleTests();

        RemoveTestWorkDir();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "pluginglueOGRE_TestApp_Results.xml" );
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
