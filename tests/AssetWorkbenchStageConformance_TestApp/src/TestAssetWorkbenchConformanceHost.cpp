/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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
#include <string.h>
#include <stdexcept>

// the workbench before the headers of X11, whose macros clash with names of GUCEF
#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CONFIGSTORE_H
#endif /* GUCEF_CORE_CONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"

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

namespace {

/** The main windows, one per cook target, made when a target is first asked for its window */
typedef GUCEF::map< CORE::CString, GUI::TWindowContextPtr > TWindowMap;

TWindowMap g_mainWindows;
CORE::CString g_currentTarget;

/** The name of the parameter of a window backend that names the platform window it is made on; the same text for the window backends of the lines */
const char* const PlatformBackendParameterName = "PlatformBackend";
const char* const OffscreenPlatformBackend = "Offscreen";

ASSETWORKBENCH::CWorkbenchStageBackendRegistry&
Registry( void )
{GUCEF_TRACE;

    return ASSETWORKBENCH::CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
}

}

/*-------------------------------------------------------------------------*/

void
GetRegisteredTestTargets( CORE::CString::StringVector& targets )
{GUCEF_TRACE;

    Registry().GetTargets( targets );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetTestRendererOfTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( cookTarget.Equals( "ogrenext", false ) )
    {
        const CORE::CString renderer = CORE::GetEnv( "GUCEF_TEST_OGRENEXT_RENDERER" );
        if ( !renderer.IsNULLOrEmpty() )
            return renderer;
    }
    return GetTestRenderer();
}

/*-------------------------------------------------------------------------*/

bool
SetTestTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Registry().TryGet( cookTarget ) )
        return false;
    g_currentTarget = cookTarget;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsTestTargetUsable( const CORE::CString& cookTarget, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETWORKBENCH::CIWorkbenchStageBackend* backend = Registry().TryGet( cookTarget );
    if ( GUCEF_NULL == backend )
    {
        problem = "the target " + cookTarget + " is not loaded";
        return false;
    }
    return backend->CheckUsable( ASSETWORKBENCH::STAGEUSE_WINDOWS, problem );
}

/*-------------------------------------------------------------------------*/

bool
IsTestTargetUsableForStage( const CORE::CString& cookTarget, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETWORKBENCH::CIWorkbenchStageBackend* backend = Registry().TryGet( cookTarget );
    if ( GUCEF_NULL == backend )
    {
        problem = "the target " + cookTarget + " is not loaded";
        return false;
    }
    return backend->CheckUsable( ASSETWORKBENCH::STAGEUSE_CAPTURES, problem );
}

/*-------------------------------------------------------------------------*/

bool
SetUpWorkbenchTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    IMAGE::CImageGlobal::Instance();
    GUI::CGuiGlobal::Instance();

    // the plugins of the test bootstrap file as the application loads them: the support libraries and drivers of the lines, their
    // engine plugins and their stage backends, which register in the registry of the library when they load
    LoadCommonTestPlugins();
    // GUCEF_TEST_BOOTSTRAP_FILE names another test bootstrap file (the variants of the cross target matrix have the entries of one line only)
    CORE::CString bootstrapPath = CORE::GetEnv( "GUCEF_TEST_BOOTSTRAP_FILE" );
    if ( bootstrapPath.IsNULLOrEmpty() )
    {
        bootstrapPath = CORE::RelativePath( "$MODULEDIR$" );
        CORE::AppendToPath( bootstrapPath, "AssetWorkbenchStageConformance_TestApp_bootstrap.ini" );
    }
    CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
    configStore.SetBootstrapConfigFile( bootstrapPath );
    configStore.LoadConfig();

    CORE::CString::StringVector targets;
    GetRegisteredTestTargets( targets );
    if ( targets.empty() )
        return false;
    g_currentTarget = targets[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownWorkbenchTests( void )
{GUCEF_TRACE;

    // the order of an application: the windows, the GUI and window plugins (their GPU resources go while the engine exists), the OgreNext plugin modules (their plugin objects live in a support library that the application does not link, so they go before it), the engine with its support library, the Ogre plugin modules, and last the stage plugins (the engine keeps objects whose code lives in them until it is gone)
    ReleaseMainTestWindow();
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( "gui" );
    pluginControl.UnloadPluginGroup( "ogrenext" );
    pluginControl.UnloadPluginGroup( "bootstrap" );
    pluginControl.UnloadPluginGroup( "ogre" );
    pluginControl.UnloadPluginGroup( "stages" );
    UnloadTestGuiPlugins();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
GetMainTestWindow( void )
{GUCEF_TRACE;

    ASSETWORKBENCH::CIWorkbenchStageBackend* stageBackend = Registry().TryGet( g_currentTarget );
    if ( GUCEF_NULL == stageBackend || TESTWINDOWMODE_NONE == GetTestWindowMode() )
        return GUI::TWindowContextPtr();
    TWindowMap::iterator existing = g_mainWindows.find( g_currentTarget );
    if ( existing != g_mainWindows.end() )
        return existing->second;
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( stageBackend->GetWindowBackendName() );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();

    GUI::CVideoSettings settings;
    // 1280 x 720, or the size that GUCEF_TEST_WINDOW_SIZE gives ("1600x900"), for the pictures that people look at
    UInt32 width = 1280;
    UInt32 height = 720;
    const char* size = ::getenv( "GUCEF_TEST_WINDOW_SIZE" );
    if ( GUCEF_NULL != size && '\0' != size[ 0 ] )
    {
        const CORE::CString text( size );
        const CORE::CString::StringVector parts = text.ParseElements( 'x', false );
        if ( 2 == parts.size() && CORE::StringToUInt32( parts[ 0 ], 0 ) >= 640 && CORE::StringToUInt32( parts[ 1 ], 0 ) >= 480 )
        {
            width = CORE::StringToUInt32( parts[ 0 ], 0 );
            height = CORE::StringToUInt32( parts[ 1 ], 0 );
        }
    }
    settings.SetResolution( width, height, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( GetTestRendererOfTarget( g_currentTarget ) );
    // the tests draw the frames themselves; the X11 window paces its own (60 a second) when the application pulses
    settings.SetFrequency( TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() ? 0 : 60 );
    CORE::CValueList params;
    if ( TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() )
        stageBackend->GetOffscreenWindowParameters( params );
    else
        params.Set( PlatformBackendParameterName, TESTWINDOWMODE_WIN32 == GetTestWindowMode() ? "Win32" : "XWinGL" );
    GUI::TWindowContextPtr window = backend->CreateWindowContext( "WorkbenchTest", settings, &params );
    if ( !window.IsNULL() )
        g_mainWindows[ g_currentTarget ] = window;
    return window;
}

/*-------------------------------------------------------------------------*/

void
ReleaseMainTestWindow( void )
{GUCEF_TRACE;

    TWindowMap::iterator i = g_mainWindows.begin();
    while ( i != g_mainWindows.end() )
    {
        ASSETWORKBENCH::CIWorkbenchStageBackend* stageBackend = Registry().TryGet( i->first );
        GUI::TWindowManagerBackendPtr backend = GUCEF_NULL != stageBackend ? GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( stageBackend->GetWindowBackendName() ) : GUI::TWindowManagerBackendPtr();
        if ( !backend.IsNULL() )
            backend->DestroyWindowContext( i->second );
        i->second.Unlink();
        ++i;
    }
    g_mainWindows.clear();
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CIWorkbenchStageBackend&
GetTestBackend( void )
{GUCEF_TRACE;

    ASSETWORKBENCH::CIWorkbenchStageBackend* backend = Registry().TryGet( g_currentTarget );
    if ( GUCEF_NULL == backend )
        throw std::runtime_error( ( CORE::CString( "The stage backend of the cook target " ) + g_currentTarget + " is not registered" ).C_String() );
    return *backend;
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CreateWorkbenchContext( void )
{GUCEF_TRACE;

    GUI::TWindowContextPtr window = GetMainTestWindow();
    if ( window.IsNULL() )
        return GUI::TGuiContextPtr();
    GUI::TGuiContextPtr contextPtr = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( GetTestBackend().GetGuiDriverName(), window );
    GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
    if ( GUCEF_NULL == context )
        return GUI::TGuiContextPtr();
    context->SetLogicalResolution( 0, 0 );
    if ( !GUI::CGuiGlobal::Instance()->MountData() || !context->RegisterFont( "WorkbenchFont", GUI::CGuiGlobal::DefaultUiFontPath, 14 ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CreateWorkbenchContext: The font of the forms cannot be made" );
    CORE::CDataNode theme;
    GUI::BuildDarkTheme( theme, "WorkbenchFont" );
    context->SetTheme( theme );
    return contextPtr;
}

/*-------------------------------------------------------------------------*/
