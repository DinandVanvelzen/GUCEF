/*
 *  guidriverMyGUI_TestApp: Application for testing the CEGUI GUI driver and its Lua scripting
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

#include <GL/gl.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_GUIDRIVEREGL_CEGLWINDOWCONTEXT_H
#include "guidriverEGL_CEGLWindowContext.h"
#define GUCEF_GUIDRIVEREGL_CEGLWINDOWCONTEXT_H
#endif /* GUCEF_GUIDRIVEREGL_CEGLWINDOWCONTEXT_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "CEGUI/CEGUI.h"
#include "CEGUI/ScriptModules/Lua/ScriptModule.h"

#include "guidriverCEGUI_TestCommon.h"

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

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const UInt32 WindowWidth = 640;
const UInt32 WindowHeight = 480;

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const char* moduleName, const char* pluginGroup )
{GUCEF_TRACE;

    CORE::CString release = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    CORE::CString debug = release + "_d";
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString& first = debug;
    const CORE::CString& second = release;
    #else
    const CORE::CString& first = release;
    const CORE::CString& second = debug;
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, pluginGroup, true ) || pluginControl.AddPluginFromDir( second, pluginGroup, true );
}

/*-------------------------------------------------------------------------*/

bool
LoadImageCodecs( void )
{GUCEF_TRACE;

    CORE::CPluginMetaData pluginMetaData;
    pluginMetaData.SetPluginType( "GucefImageCodecPlugin" );
    pluginMetaData.SetFullModulePath( "$MODULEDIR$" );
    pluginMetaData.SetModuleFilename( "imgpluginFreeImage" );
    pluginMetaData.SetAltModuleFilename( "imgpluginFreeImage_d" );
    pluginMetaData.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    IMAGE::CImageGlobal::Instance();
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData, "cegui_testapp_imagecodecs", true, true );
}

/*-------------------------------------------------------------------------*/

/** The schemes, fonts and layouts that come with CEGUI: below GUCEF_HOME or the repository the test program is in */
CORE::CString
FindDataFilesDir( void )
{GUCEF_TRACE;

    CORE::CString candidates[ 2 ];
    candidates[ 0 ] = CORE::GetEnv( "GUCEF_HOME" );
    candidates[ 1 ] = CORE::RelativePath( "$MODULEDIR$", true );
    for ( int c=0; c<2; ++c )
    {
        CORE::CString dir = candidates[ c ];
        for ( int up=0; up<8 && !dir.IsNULLOrEmpty(); ++up )
        {
            CORE::CString dataFiles = CORE::CombinePath( dir, "dependencies/cegui/datafiles" );
            if ( CORE::DirExists( dataFiles ) )
                return dataFiles;
            dir = CORE::StripFilename( dir );
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
AddResourceGroup( CORE::CDataNode& vfsAdapter, const char* name, const char* path )
{GUCEF_TRACE;

    CORE::CDataNode group( "ResourceGroup" );
    group.SetAttribute( "Name", CORE::CString( name ) );
    group.SetAttribute( "Path", CORE::CString( path ) );
    vfsAdapter.AddChild( group );
}

/*-------------------------------------------------------------------------*/

bool
ConfigureDriver( GUI::CGUIDriver& driver )
{GUCEF_TRACE;

    CORE::CDataNode vfsAdapter( "VFSAdapter" );
    AddResourceGroup( vfsAdapter, "CEGUI", "CEGUI" );
    AddResourceGroup( vfsAdapter, "CEGUI.ImageSets", "CEGUI/imagesets" );
    AddResourceGroup( vfsAdapter, "CEGUI.Fonts", "CEGUI/fonts" );
    AddResourceGroup( vfsAdapter, "CEGUI.Schemes", "CEGUI/schemes" );
    AddResourceGroup( vfsAdapter, "CEGUI.Schemas", "CEGUI/xml_schemas" );
    AddResourceGroup( vfsAdapter, "CEGUI.LookNFeels", "CEGUI/looknfeel" );
    AddResourceGroup( vfsAdapter, "CEGUI.Layouts", "CEGUI/layouts" );
    AddResourceGroup( vfsAdapter, "CEGUI.Animations", "CEGUI/animations" );
    AddResourceGroup( vfsAdapter, "CEGUI.Scripts", "CEGUI/lua_scripts" );

    CORE::CDataNode cegui( "CEGUI" );
    cegui.SetAttribute( "Scheme", CORE::CString( "TaharezLook.scheme" ) );
    cegui.SetAttribute( "DefaultFont", CORE::CString( "DejaVuSans-10" ) );
    cegui.SetAttribute( "DefaultCursorImage", CORE::CString( "TaharezLook/MouseArrow" ) );
    cegui.SetAttribute( "DefaultResourceGroup", CORE::CString( "CEGUI" ) );
    cegui.SetAttribute( "ImageSetsResourceGroup", CORE::CString( "CEGUI.ImageSets" ) );
    cegui.SetAttribute( "FontsResourceGroup", CORE::CString( "CEGUI.Fonts" ) );
    cegui.SetAttribute( "SchemesResourceGroup", CORE::CString( "CEGUI.Schemes" ) );
    cegui.SetAttribute( "SchemasResourceGroup", CORE::CString( "CEGUI.Schemas" ) );
    cegui.SetAttribute( "LookNFeelsResourceGroup", CORE::CString( "CEGUI.LookNFeels" ) );
    cegui.SetAttribute( "LayoutsResourceGroup", CORE::CString( "CEGUI.Layouts" ) );
    cegui.SetAttribute( "AnimationsResourceGroup", CORE::CString( "CEGUI.Animations" ) );
    cegui.SetAttribute( "ScriptsResourceGroup", CORE::CString( "CEGUI.Scripts" ) );
    cegui.AddChild( vfsAdapter );

    CORE::CDataNode root( "Config" );
    root.AddChild( cegui );
    return driver.LoadConfig( root );
}

/*-------------------------------------------------------------------------*/

/** Draws a frame and counts the pixels of the rectangle that are not black, y counted from the top */
UInt32
DrawAndCountLit( GUIDRIVEREGL::CEGLWindowContext& window, Int32 x, Int32 y, Int32 width, Int32 height )
{GUCEF_TRACE;

    window.RequestRedraw();
    ::glFinish();
    CORE::CDynamicBuffer pixels( (UInt32) ( width * height * 4 ), true );
    ::glPixelStorei( GL_PACK_ALIGNMENT, 1 );
    ::glReadPixels( x, (GLint) WindowHeight - y - height, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.GetBufferPtr() );
    const UInt8* data = static_cast< const UInt8* >( pixels.GetConstBufferPtr() );
    UInt32 lit = 0;
    for ( Int32 i=0; i<width*height; ++i )
        if ( data[ i*4 ] > 8 || data[ i*4+1 ] > 8 || data[ i*4+2 ] > 8 )
            ++lit;
    return lit;
}

/*-------------------------------------------------------------------------*/

/** Whether the script is refused with an exception of the script module */
bool
IsScriptRefused( CEGUI::ScriptModule& scriptModule, const char* script )
{GUCEF_TRACE;

    try
    {
        scriptModule.executeString( script );
    }
    catch ( CEGUI::ScriptException& )
    {
        return true;
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCEGUITests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "CEGUI OpenGL driver" );

    GUI::TWindowContextPtr window;
    GUI::TGuiContextPtr guiContext;
    GUIDRIVEREGL::CEGLWindowContext* eglWindow = GUCEF_NULL;
    CEGUI::Window* root = GUCEF_NULL;

    GUCEF_TESTFW_TESTCASE( "The driver makes a context in an offscreen window with its scheme and font out of the VFS" )
    try
    {
        CORE::CString dataFiles = FindDataFilesDir();
        ASSERT_FALSE( dataFiles.IsNULLOrEmpty() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( "CEGUI", dataFiles, VFS::CVFS::FileSystemArchiveTypeName, "CEGUI", false, false, dataFiles ) );
        ASSERT_TRUE( LoadTestPlugin( "dstorepluginPARSIFALXML", "dstoreplugin" ) );
        ASSERT_TRUE( LoadImageCodecs() );
        ASSERT_TRUE( LoadTestPlugin( "guidriverEGL", "guidriver" ) );
        ASSERT_TRUE( LoadTestPlugin( "guidriverCEGUIOpenGL", "guidriver" ) );

        GUI::CGUIManager& manager = GUI::CGuiGlobal::Instance()->GetGuiManager();
        GUI::CGUIDriver* driver = manager.GetGuiDriver( "CEGUIOpenGL" );
        ASSERT_TRUE( GUCEF_NULL != driver );
        GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "EGL" );
        ASSERT_FALSE( backend.IsNULL() );
        if ( GUCEF_NULL != driver && !backend.IsNULL() )
        {
            ASSERT_TRUE( ConfigureDriver( *driver ) );
            window = backend->CreateWindowContext( "Test", WindowWidth, WindowHeight, false );
            ASSERT_FALSE( window.IsNULL() );
            if ( !window.IsNULL() )
            {
                eglWindow = static_cast< GUIDRIVEREGL::CEGLWindowContext* >( window.GetPointerAlways() );
                guiContext = manager.CreateGUIContext( "CEGUIOpenGL", window );
                ASSERT_FALSE( guiContext.IsNULL() );
            }
        }
        if ( !guiContext.IsNULL() )
        {
            root = CEGUI::System::getSingleton().getDefaultGUIContext().getRootWindow();
            ASSERT_TRUE( GUCEF_NULL != root );
            ASSERT_TRUE( CEGUI::SchemeManager::getSingleton().isDefined( "TaharezLook" ) );
            ASSERT_TRUE( CEGUI::FontManager::getSingleton().isDefined( "DejaVuSans-10" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( GUCEF_NULL == root )
        return;

    GUCEF_TESTFW_TESTCASE( "A frame window is drawn where it is laid out and goes when it is hidden" )
    try
    {
        ASSERT_TRUE( 0 == DrawAndCountLit( *eglWindow, 100, 100, 200, 150 ) );
        CEGUI::Window* frame = CEGUI::WindowManager::getSingleton().createWindow( "TaharezLook/FrameWindow", "Frame" );
        frame->setPosition( CEGUI::UVector2( CEGUI::UDim( 0, 100 ), CEGUI::UDim( 0, 100 ) ) );
        frame->setSize( CEGUI::USize( CEGUI::UDim( 0, 200 ), CEGUI::UDim( 0, 150 ) ) );
        frame->setText( "Title" );
        root->addChild( frame );
        ASSERT_TRUE( DrawAndCountLit( *eglWindow, 100, 100, 200, 150 ) > 200 * 150 / 2 );
        ASSERT_TRUE( 0 == DrawAndCountLit( *eglWindow, 400, 300, 200, 150 ) );
        frame->hide();
        ASSERT_TRUE( 0 == DrawAndCountLit( *eglWindow, 100, 100, 200, 150 ) );
        CEGUI::WindowManager::getSingleton().destroyWindow( frame );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text is checked with a regular expression, by an edit box and by a spinner" )
    try
    {
        CEGUI::Editbox* edit = static_cast< CEGUI::Editbox* >( CEGUI::WindowManager::getSingleton().createWindow( "TaharezLook/Editbox", "Edit" ) );
        root->addChild( edit );
        edit->setValidationString( "[0-9]*" );
        edit->activate();
        CEGUI::GUIContext& inputContext = root->getGUIContext();
        inputContext.injectChar( '1' );
        inputContext.injectChar( 'a' );
        inputContext.injectChar( '2' );
        ASSERT_TRUE( "12" == edit->getText() );
        CEGUI::Spinner* spinner = static_cast< CEGUI::Spinner* >( CEGUI::WindowManager::getSingleton().createWindow( "TaharezLook/Spinner", "Spinner" ) );
        root->addChild( spinner );
        spinner->setCurrentValue( 7 );
        ASSERT_TRUE( 7 == spinner->getCurrentValue() );
        CEGUI::WindowManager::getSingleton().destroyWindow( spinner );
        CEGUI::WindowManager::getSingleton().destroyWindow( edit );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A layout is loaded through a form, and a resource that is missing or broken is refused" )
    try
    {
        GUI::CFormBackend* form = guiContext->CreateFormBackend();
        ASSERT_TRUE( GUCEF_NULL != form );
        size_t childCount = root->getChildCount();
        ASSERT_TRUE( form->LoadLayout( "CEGUI/layouts/Console.wnd" ) );
        ASSERT_TRUE( childCount + 1 == root->getChildCount() );
        ASSERT_TRUE( GUCEF_NULL != form->GetRootWidget() );
        ASSERT_TRUE( DrawAndCountLit( *eglWindow, 0, 0, WindowWidth, WindowHeight ) > 0 );
        CEGUI::WindowManager::getSingleton().destroyWindow( root->getChildAtIdx( childCount ) );
        guiContext->DestroyFormBackend( form );

        form = guiContext->CreateFormBackend();
        ASSERT_FALSE( form->LoadLayout( "CEGUI/layouts/NoSuchFile.layout" ) );
        ASSERT_FALSE( form->LoadLayout( "CEGUI/schemes/TaharezLook.scheme" ) );
        guiContext->DestroyFormBackend( form );

        bool refused = false;
        try
        {
            CEGUI::WindowManager::getSingleton().loadLayoutFromFile( "NoSuchFile.layout" );
        }
        catch ( CEGUI::Exception& )
        {
            refused = true;
        }
        ASSERT_TRUE( refused );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A Lua script makes a window, handles its events and reads files out of the VFS" )
    try
    {
        CEGUI::LuaScriptModule& scriptModule = CEGUI::LuaScriptModule::create();
        CEGUI::System::getSingleton().setScriptingModule( &scriptModule );

        scriptModule.executeString( "function Answer() return math.floor( tonumber( string.rep( '4', 2 ) ) ) - #table.concat( { 'a', 'b' } ) end" );
        ASSERT_TRUE( 42 == scriptModule.executeScriptGlobal( "Answer" ) );

        scriptModule.executeString(
            "clicks = 0\n"
            "function OnClicked( args ) clicks = clicks + 1; return true end\n"
            "function Clicks() return clicks end\n"
            "local button = CEGUI.WindowManager:getSingleton():createWindow( 'TaharezLook/Button', 'ScriptButton' )\n"
            "button:setPosition( CEGUI.UVector2( CEGUI.UDim( 0, 300 ), CEGUI.UDim( 0, 200 ) ) )\n"
            "button:setSize( CEGUI.USize( CEGUI.UDim( 0, 120 ), CEGUI.UDim( 0, 40 ) ) )\n"
            "button:setText( 'Script' )\n"
            "button:subscribeEvent( 'Clicked', 'OnClicked' )\n"
            "CEGUI.System:getSingleton():getDefaultGUIContext():getRootWindow():addChild( button )\n" );
        ASSERT_TRUE( root->isChild( "ScriptButton" ) );
        if ( root->isChild( "ScriptButton" ) )
        {
            CEGUI::Window* button = root->getChild( "ScriptButton" );
            ASSERT_TRUE( "Script" == button->getText() );
            // the skin draws the button as a frame around its text
            UInt32 lit = DrawAndCountLit( *eglWindow, 300, 200, 120, 40 );
            ASSERT_TRUE( lit > 500 );
            ASSERT_TRUE( lit == DrawAndCountLit( *eglWindow, 0, 0, WindowWidth, WindowHeight ) );
            CEGUI::WindowEventArgs args( button );
            button->fireEvent( CEGUI::PushButton::EventClicked, args, CEGUI::PushButton::EventNamespace );
            ASSERT_TRUE( 1 == args.handled );
            ASSERT_TRUE( 1 == scriptModule.executeScriptGlobal( "Clicks" ) );
            CEGUI::WindowManager::getSingleton().destroyWindow( button );
        }

        ASSERT_TRUE( IsScriptRefused( scriptModule, "error( 'on purpose' )" ) );
        ASSERT_TRUE( IsScriptRefused( scriptModule, "this is not a script" ) );
        ASSERT_TRUE( 42 == scriptModule.executeScriptGlobal( "Answer" ) );

        // the script that comes with CEGUI, which loads its own layout
        CEGUI::GUIContext& defaultContext = CEGUI::System::getSingleton().getDefaultGUIContext();
        scriptModule.executeScriptFile( "demo8.lua", "CEGUI.Scripts" );
        CEGUI::Window* demoRoot = defaultContext.getRootWindow();
        ASSERT_TRUE( GUCEF_NULL != demoRoot && demoRoot != root );
        if ( GUCEF_NULL != demoRoot && demoRoot != root )
        {
            ASSERT_TRUE( demoRoot->isChild( "Demo8/Window1/Controls/Red" ) );
            CEGUI::Scrollbar* red = static_cast< CEGUI::Scrollbar* >( demoRoot->getChild( "Demo8/Window1/Controls/Red" ) );
            CEGUI::Window* sample = demoRoot->getChild( "Demo8/Window1/Controls/ColourSample" );
            CEGUI::String colours = sample->getProperty( "ImageColours" );
            red->setScrollPosition( red->getScrollPosition() > 0.5f ? 0.25f : 0.75f );
            ASSERT_TRUE( colours != sample->getProperty( "ImageColours" ) );
            defaultContext.setRootWindow( root );
            CEGUI::WindowManager::getSingleton().destroyWindow( demoRoot );
        }

        // destroyed windows wait in a pool with their event handlers, those of the script need its Lua state when they go
        CEGUI::WindowManager::getSingleton().cleanDeadPool();
        CEGUI::System::getSingleton().setScriptingModule( GUCEF_NULL );
        CEGUI::LuaScriptModule::destroy( scriptModule );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CEGUI goes with the last context, and a new context starts it again" )
    try
    {
        GUI::CGUIManager& manager = GUI::CGuiGlobal::Instance()->GetGuiManager();
        GUI::CGUIDriver* driver = manager.GetGuiDriver( "CEGUIOpenGL" );
        ASSERT_TRUE( 1 == driver->GetContextCount() );
        GUI::TGuiContextPtr second = manager.CreateGUIContext( "CEGUIOpenGL", window );
        ASSERT_FALSE( second.IsNULL() );
        ASSERT_TRUE( 2 == driver->GetContextCount() );
        second.Unlink();
        ASSERT_TRUE( 1 == driver->GetContextCount() );
        ASSERT_TRUE( root == CEGUI::System::getSingleton().getDefaultGUIContext().getRootWindow() );

        root = GUCEF_NULL;
        guiContext.Unlink();
        ASSERT_TRUE( 0 == driver->GetContextCount() );
        ASSERT_TRUE( GUCEF_NULL == CEGUI::System::getSingletonPtr() );

        guiContext = manager.CreateGUIContext( "CEGUIOpenGL", window );
        ASSERT_FALSE( guiContext.IsNULL() );
        ASSERT_TRUE( GUCEF_NULL != CEGUI::System::getSingletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
