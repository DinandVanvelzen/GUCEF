/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#include "OgreLineTestSupport.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextLogAdapter.h"
#include "TestOgreNextRoot.h"
#include "TestOgreNextLevelSequence.h"
#include "TestOgreNextSceneExtras.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextEffectLayers.h"
#include "TestOgreNextSpecialEffects.h"
#include "TestOgreNextEffectPictures.h"
#include "TestOgreNextThreads.h"
#include "TestOgreNextPluginLoading.h"
#include "TestOgreNextRenderContextScope.h"
#include "TestImageCodec2.h"
#include "TestOgreNextVfsPlugin.h"
#include "TestOgreNextParticleFx.h"
#include "TestOgreNextHlms.h"
#include "TestOgreNextHlmsPbs.h"
#include "TestOgreNextHlmsExtension.h"
#include "TestOgreNextImpostors.h"
#include "TestOgreNextLevelFade.h"
#include "TestOgreNextIndirectLight.h"
#include "TestOgreNextIndirectPass.h"
#include "TestOgreNextMaterialGraphs.h"
#include "TestOgreNextShadingModels.h"
#include "TestOgreNextSceneLook.h"
#include "TestOgreNextPictureEffects.h"
#include "TestOgreNextSky.h"
#include "TestOgreNextVirtualTextures.h"
#include "TestOgreNextSceneContent.h"
#include "TestOgreNextDebugDraw.h"
#include "TestOgreNextDynamicMesh.h"
#include "TestOgreNextScreenWarp.h"
#include "TestOgreNextSurfaces.h"
#include "TestOgreNextSymbols.h"
#include "TestOgreNextTerrain.h"
#include "common/TestStreamAdapters.h"
#include "common/TestVfsArchive.h"
#include "common/TestSfxConversion.h"
#include "common/TestIOAccessArchive.h"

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
        CORE::AppendToPath( logFilename, "pluginglueOGRENEXT_TestApp_Log.txt" );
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

        GUCEF_TESTFW_INIT( "pluginglueOGRENEXT_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        // data only: no OgreNext systems
        PerformSfxConversionTests();

        // these make their own OgreNext systems, and need that there are none
        PerformLogAdapterTests();
        PerformRootTests();
        const UInt32 deliberateAsserts = PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetFailedAssertCount();
        PerformThreadTests();

        // the OgreNext systems of the support library, and the plugins in them
        PerformPluginLoadingTests();

        // the adapters, the archives and their use through the resource groups, shared with the Ogre 1.x tests
        if ( OgreLineTestSupport::LoadSharedTestPlugins() )
        {
            PerformStreamAdapterTests();
            PerformVfsArchiveTests();
            PerformIOAccessArchiveTests();
        }
        else
        {
            GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.SharedTests" );
            GUCEF_TESTFW_TESTCASE( "Shared tests: the support library and the plugin of the archive factories load for the tests shared with Ogre 1.x" )
                GUCEF_TESTFW_ERRORHERE;
            GUCEF_TESTFW_TESTCASE_END
        }
        OgreLineTestSupport::UnloadSharedTestPlugins();

        // the OgreNext image codecs that decode through gucefIMAGE, loaded as a plugin of the support library
        PerformImageCodec2Tests();

        // the OgreNext plugin of the archive factories that read through the VFS, loaded as a plugin of the support library
        PerformVfsPluginTests();

        // the OgreNext plugin with the particle affectors and renderers of GUCEF, beside the ParticleFX plugin of OgreNext
        PerformParticleFxTests();

        // the HLMS registered from the data files of the modules through the VFS, and the shader caches
        PerformHlmsTests();
        PerformOgreNextHlmsPbsTests();
        PerformOgreNextHlmsExtensionTests();
        PerformOgreNextIndirectPassTests();
        PerformOgreNextMaterialGraphTests();
        PerformOgreNextShadingModelTests();
        PerformOgreNextSceneLookTests();
        PerformOgreNextPictureEffectTests();
        PerformOgreNextIndirectLightTests();
        PerformOgreNextSkyTests();
        PerformOgreNextSceneContentTests();
        PerformOgreNextImpostorTests();
        PerformOgreNextLevelFadeTests();
        PerformOgreNextVirtualTextureTests();
        PerformOgreNextDynamicMeshTests();
        PerformOgreNextScreenWarpTests();
        PerformOgreNextSurfaceTests();
        PerformOgreNextTerrainTests();

        // the debug draw renderer and the particle stepping of the support library
        PerformDebugDrawTests();

        // the loader of the documents beside cooked scenes, with prefabs that the tests make
        PerformSceneExtrasTests();

        // the effect player and its layers, shared with Ogre 1.x
        PerformEffectTests();
        PerformEffectLayerTests();
        PerformSpecialEffectTests();
        PerformEffectPictureTests();

        // the level sequence player, shared with Ogre 1.x
        PerformOgreNextLevelSequenceTests();

        // the owner of the OgreNext line in the arbiter and the line lock, with their own load and unload of the support library
        PerformRenderContextScopeTests();

        // the symbols of the module itself
        PerformSymbolTests();

        GUCEF_TESTFW_TESTCASE( "No assert of OgreNext failed in the tests" )
            GUCEF_TESTFW_ASSERT_TRUE( deliberateAsserts == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetFailedAssertCount() );
        GUCEF_TESTFW_TESTCASE_END

        RemoveTestWorkDir();

        CORE::CLogStreamScope::FlushLogs();
        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "pluginglueOGRENEXT_TestApp_Results.xml" );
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
