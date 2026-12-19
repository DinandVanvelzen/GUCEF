/*
 *  AssetWorkbenchStageOGRE_TestApp: Test application for the stage backend of the asset workbench on Ogre 1.x (AssetWorkbenchStageOGRE)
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

#include <Ogre.h>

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

#include "AssetWorkbenchStageOGRE.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H
#include "AssetWorkbenchStageOGRE_COgreStageBackend.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#include "AssetWorkbenchStageOGRE_COgreStageScene.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include <stdexcept>

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#include "TestAssetWorkbenchSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

GUI::TWindowContextPtr g_mainWindow;
const char* const OgrePluginGroup = "assetWorkbenchTestOgrePlugins";

void
AddOgrePluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName, bool loadFailAllowed )
{
    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

}

/*-------------------------------------------------------------------------*/

bool
SetUpWorkbenchTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    IMAGE::CImageGlobal::Instance();
    GUI::CGuiGlobal::Instance();

    // the systems of the support library, as its plugin entry point makes them when the bootstrap configuration loads it
    if ( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::Instance() )
        return false;

    // the stage backend of the cook target ogre, as the plugin entry point of AssetWorkbenchStageOGRE registers it when the bootstrap configuration loads it
    if ( !ASSETWORKBENCHSTAGEOGRE::RegisterOgreStageBackend() )
        return false;

    // the image codecs come first: the Ogre plugin that hands them to Ogre makes its codecs of the ones that are there when it loads
    LoadTestGuiPlugin( "imgpluginFreeImage" );

    // the Ogre plugins as the bootstrap configuration lists them
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddOgrePluginEntry( *group, "OgreRenderSystem_GL3Plus", true );
    AddOgrePluginEntry( *group, "OgreRenderSystem_Vulkan", true );
    AddOgrePluginEntry( *group, "OgrePlugin_GLSLangProgramManager", true );
    AddOgrePluginEntry( *group, "OgrePlugin_GucefVFS", true );
    AddOgrePluginEntry( *group, "OgreCodec_GucefIMAGE", true );
    AddOgrePluginEntry( *group, "OgreCodec_Assimp", true );
    AddOgrePluginEntry( *group, "OgrePlugin_DotScene", true );
    AddOgrePluginEntry( *group, "OgrePlugin_ParticleFX", true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    renderSystems.push_back( "Vulkan Rendering Subsystem" );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().SetRenderSystems( renderSystems );

    // the window backend, the platform window driver, the GUI driver, the fonts and the archives of the VFS
    LoadCommonTestPlugins();
    LoadTestGuiPlugin( "guidriverOgre" );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    LoadTestGuiPlugin( "guidriverXWinGL" );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    LoadTestGuiPlugin( "guidriverWin32" );
    #endif
    LoadTestGuiPlugin( "guidriverImGuiOgre" );
    return !GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" ).IsNULL();
}

/*-------------------------------------------------------------------------*/

void
TearDownWorkbenchTests( void )
{GUCEF_TRACE;

    // the order of an application: the windows, the GUI and window plugins (their GPU resources go while the Root exists), the
    // Root (Ogre shuts down while the code of its plugins is loaded), the Ogre plugin modules
    ReleaseMainTestWindow();
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    UnloadTestGuiPlugins();
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    pluginControl.UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
GetMainTestWindow( void )
{GUCEF_TRACE;

    if ( !g_mainWindow.IsNULL() )
        return g_mainWindow;
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    if ( backend.IsNULL() || TESTWINDOWMODE_NONE == GetTestWindowMode() )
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
    settings.SetRenderer( GetTestRenderer() );
    // the tests draw the frames themselves; the X11 window paces its own (60 a second) when the application pulses
    settings.SetFrequency( TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() ? 0 : 60 );
    CORE::CValueList params;
    if ( TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() )
        params.Set( GUIDRIVEROGRE::COgreWindowContext::PlatformBackendParameterName, GUIDRIVEROGRE::COgreWindowContext::OffscreenPlatformBackend );
    else
        params.Set( GUIDRIVEROGRE::COgreWindowContext::PlatformBackendParameterName, TESTWINDOWMODE_WIN32 == GetTestWindowMode() ? "Win32" : "XWinGL" );
    g_mainWindow = backend->CreateWindowContext( "WorkbenchTest", settings, &params );
    return g_mainWindow;
}

/*-------------------------------------------------------------------------*/

void
ReleaseMainTestWindow( void )
{GUCEF_TRACE;

    if ( g_mainWindow.IsNULL() )
        return;
    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "Ogre" );
    if ( !backend.IsNULL() )
        backend->DestroyWindowContext( g_mainWindow );
    g_mainWindow.Unlink();
}

/*-------------------------------------------------------------------------*/

GUIDRIVEROGRE::COgreWindowContext*
AsOgreWindow( GUI::TWindowContextPtr window )
{GUCEF_TRACE;

    if ( window.IsNULL() || GUIDRIVEROGRE::COgreWindowContext::ClassTypeName != window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< GUIDRIVEROGRE::COgreWindowContext* >( window.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CIWorkbenchStageBackend&
GetOgreTestBackend( void )
{GUCEF_TRACE;

    ASSETWORKBENCH::CIWorkbenchStageBackend* backend = ASSETWORKBENCH::CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( ASSETWORKBENCHSTAGEOGRE::COgreStageBackend::CookTarget );
    if ( GUCEF_NULL == backend )
        throw std::runtime_error( "The stage backend of the cook target ogre is not registered" );
    return *backend;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CIWorkbenchStageBackend&
GetTestBackend( void )
{GUCEF_TRACE;

    return GetOgreTestBackend();
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage&
OgreStageOf( ASSETWORKBENCH::CAssetCapture& capture )
{GUCEF_TRACE;

    ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage* stage = dynamic_cast< ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage* >( &capture.GetStage() );
    if ( GUCEF_NULL == stage )
        throw std::runtime_error( "The stage of the capture is not a stage of the Ogre 1.x line" );
    return *stage;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage&
OgreStageOf( ASSETWORKBENCH::CWorkbenchShell& shell )
{GUCEF_TRACE;

    ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage* stage = dynamic_cast< ASSETWORKBENCHSTAGEOGRE::COgreWorkbenchStage* >( &shell.GetStage() );
    if ( GUCEF_NULL == stage )
        throw std::runtime_error( "The stage of the shell is not a stage of the Ogre 1.x line" );
    return *stage;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCHSTAGEOGRE::COgreStageEffectPreview&
OgreEffectsOf( ASSETWORKBENCH::CWorkbenchShell& shell )
{GUCEF_TRACE;

    ASSETWORKBENCHSTAGEOGRE::COgreStageEffectPreview* preview = dynamic_cast< ASSETWORKBENCHSTAGEOGRE::COgreStageEffectPreview* >( &shell.GetEffectPreview() );
    if ( GUCEF_NULL == preview )
        throw std::runtime_error( "The effect preview of the shell is not the preview of the Ogre 1.x line" );
    return *preview;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCHSTAGEOGRE::COgreStageScene&
OgreSceneOf( ASSETWORKBENCH::CSceneView& view )
{GUCEF_TRACE;

    ASSETWORKBENCHSTAGEOGRE::COgreStageScene* scene = ASSETWORKBENCHSTAGEOGRE::COgreStageScene::From( &view.GetScene() );
    if ( GUCEF_NULL == scene )
        throw std::runtime_error( "The scene of the view is not a scene of the Ogre 1.x line" );
    return *scene;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
OgreEntityOf( ASSETWORKBENCH::CModelView& view )
{GUCEF_TRACE;

    ASSETWORKBENCHSTAGEOGRE::COgreStageModel* model = ASSETWORKBENCHSTAGEOGRE::COgreStageModel::From( &view.GetStageModel() );
    return GUCEF_NULL != model ? model->GetEntity() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CreateWorkbenchContext( void )
{GUCEF_TRACE;

    GUI::TWindowContextPtr window = GetMainTestWindow();
    if ( window.IsNULL() )
        return GUI::TGuiContextPtr();
    GUI::TGuiContextPtr contextPtr = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( "ImGuiOgre", window );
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

