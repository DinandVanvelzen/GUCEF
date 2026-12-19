/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineFixtureModule.h"
#include "OgreLineLogRecorder.h"
#include "TestOgreLineGuiDrivers.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 WindowWidth = 160;
const UInt32 WindowHeight = 120;

const char* const PlatformPluginGroup = "coexistenceguiplatformwindows";
const char* const FontPluginGroup = "coexistenceguifonts";

/** The message of the RmlUi driver when it starts RmlUi, one per start of the process wide RmlUi */
const char* const RmlUiStartMessage = "RmlUIDriver: Started RmlUi";

/*-------------------------------------------------------------------------*/

/** Loads a plugin module that sits beside the test application, by its release or its debug name */
bool
LoadBesideApplication( const char* moduleName, const char* group )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName, group, true ) )
        return true;
    return pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName + "_d", group, true );
}

/*-------------------------------------------------------------------------*/

void
UnloadPluginGroup( const char* group )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( group );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( group );
}

/*-------------------------------------------------------------------------*/

GUI::CGUIManager&
GetGuiManager( void )
{GUCEF_TRACE;

    return GUI::CGuiGlobal::Instance()->GetGuiManager();
}

/*-------------------------------------------------------------------------*/

/** One line of the pair with its window; the clear colour of the window is the colour that no widget of the cases has */
class CGuiLine
{
    public:

    CGuiLine( EOgreLine line, UInt8 clearR, UInt8 clearG, UInt8 clearB )
        : m_module( line ), m_windowId( 0 ), m_started( false )
    {GUCEF_TRACE;

        m_clear[ 0 ] = clearR; m_clear[ 1 ] = clearG; m_clear[ 2 ] = clearB;
    }

    ~CGuiLine()
    {GUCEF_TRACE;

        Stop();
    }

    EOgreLine GetLine( void ) const {GUCEF_TRACE; return m_module.GetLine(); }
    IOgreLineFixture* GetFixture( void ) const {GUCEF_TRACE; return m_module.GetFixture(); }
    const UInt8* GetClear( void ) const {GUCEF_TRACE; return m_clear; }

    bool Start( const CORE::CString& renderer, CORE::CString& reason )
    {GUCEF_TRACE;

        m_started = true;
        if ( !LoadOgreLine( m_module.GetLine() ) )
        {
            reason = "the support library of " + GetOgreLineName( m_module.GetLine() ) + " did not load";
            return false;
        }
        if ( !m_module.Attach() )
        {
            reason = "the fixture module of " + GetOgreLineName( m_module.GetLine() ) + " is not beside the test application";
            return false;
        }
        if ( !GetFixture()->StartLine( renderer, reason ) )
            return false;
        m_windowId = GetFixture()->MakeWindow( WindowWidth, WindowHeight, GetPlatformWindowBackendName() );
        if ( 0 == m_windowId )
        {
            reason = "no " + GetOgreLineName( m_module.GetLine() ) + " window on the renderer " + renderer;
            return false;
        }
        if ( !GetFixture()->SetClearColour( m_windowId, m_clear[ 0 ], m_clear[ 1 ], m_clear[ 2 ] ) || !GetFixture()->RenderFrame( m_windowId, GUCEF_NULL ) )
        {
            reason = "the first frame of " + GetOgreLineName( m_module.GetLine() ) + " failed";
            return false;
        }
        return true;
    }

    void Stop( void )
    {GUCEF_TRACE;

        if ( !m_started )
            return;
        m_started = false;
        if ( GUCEF_NULL != GetFixture() )
            GetFixture()->StopLine();
        m_module.Detach();
        UnloadOgreLine( m_module.GetLine() );
        m_windowId = 0;
    }

    GUI::TWindowContextPtr GetWindow( void ) const
    {GUCEF_TRACE;

        if ( GUCEF_NULL == GetFixture() || 0 == m_windowId )
            return GUI::TWindowContextPtr();
        return GetFixture()->GetWindowContext( m_windowId );
    }

    /** Draws a frame of the window and gives its pixels */
    bool Draw( COgreLineFixturePixels& pixels )
    {GUCEF_TRACE;

        return GetFixture()->RenderFrame( m_windowId, &pixels ) && WindowWidth == pixels.GetWidth() && WindowHeight == pixels.GetHeight();
    }

    private:

    CGuiLine( const CGuiLine& src );                /**< not implemented */
    CGuiLine& operator=( const CGuiLine& src );     /**< not implemented */

    private:

    COgreLineFixtureModule m_module;
    UInt32 m_windowId;
    bool m_started;
    UInt8 m_clear[ 3 ];
};

/*-------------------------------------------------------------------------*/

/** The colours of the widgets of a driver in the window of a line: a panel and the panel in it */
class CWidgetColours
{
    public:

    CWidgetColours( UInt8 panelR, UInt8 panelG, UInt8 panelB, UInt8 innerR, UInt8 innerG, UInt8 innerB )
    {GUCEF_TRACE;

        panel[ 0 ] = panelR; panel[ 1 ] = panelG; panel[ 2 ] = panelB;
        inner[ 0 ] = innerR; inner[ 1 ] = innerG; inner[ 2 ] = innerB;
    }

    UInt8 panel[ 3 ];
    UInt8 inner[ 3 ];
};

/*-------------------------------------------------------------------------*/

/** A full window root with a panel at 20,20 of 100 x 60 and a panel of 30 x 20 at 10,10 in it, one widget tree that RmlUi shows as a document */
void
BuildWidgets( GUI::CGUIContext* context, const CWidgetColours& colours )
{GUCEF_TRACE;

    GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
    root->SetProperty( "Size", "1,0 1,0" );
    context->ShowRoot( root, false );

    GUI::CWidget* panel = context->CreateWidget( "Panel", "Panel", root );
    panel->SetProperty( "Position", "0,20 0,20" );
    panel->SetProperty( "Size", "0,100 0,60" );
    panel->SetColourProperty( "BackgroundColour", GUI::CColour( colours.panel[ 0 ], colours.panel[ 1 ], colours.panel[ 2 ], 255 ) );

    GUI::CWidget* inner = context->CreateWidget( "Panel", "Inner", panel );
    inner->SetProperty( "Position", "0,10 0,10" );
    inner->SetProperty( "Size", "0,30 0,20" );
    inner->SetColourProperty( "BackgroundColour", GUI::CColour( colours.inner[ 0 ], colours.inner[ 1 ], colours.inner[ 2 ], 255 ) );
}

/*-------------------------------------------------------------------------*/

/** The window shows the clear colour of its line outside of the panel, the panel and the inner panel in their colours */
bool
CheckWidgets( const COgreLineFixturePixels& pixels, const CGuiLine& line, const CWidgetColours& colours )
{GUCEF_TRACE;

    return pixels.PixelIs( 5, 110, line.GetClear()[ 0 ], line.GetClear()[ 1 ], line.GetClear()[ 2 ] ) &&
           pixels.PixelIs( 130, 30, line.GetClear()[ 0 ], line.GetClear()[ 1 ], line.GetClear()[ 2 ] ) &&
           pixels.PixelIs( 100, 70, colours.panel[ 0 ], colours.panel[ 1 ], colours.panel[ 2 ] ) &&
           pixels.PixelIs( 45, 40, colours.inner[ 0 ], colours.inner[ 1 ], colours.inner[ 2 ] );
}

/*-------------------------------------------------------------------------*/

/** A GUI driver of one line: the plugin that registers it, its registration name and the widgets that it draws */
class CGuiDriverSide
{
    public:

    CGuiDriverSide( const char* pluginName, const char* group, const char* registrationName, const CWidgetColours& colours )
        : m_pluginName( pluginName ), m_group( group ), m_registrationName( registrationName ), m_colours( colours ), m_context()
    {GUCEF_TRACE;

    }

    ~CGuiDriverSide()
    {GUCEF_TRACE;

        Unload();
    }

    const char* GetRegistrationName( void ) const {GUCEF_TRACE; return m_registrationName; }
    const CWidgetColours& GetColours( void ) const {GUCEF_TRACE; return m_colours; }

    bool Load( void )
    {GUCEF_TRACE;

        return LoadBesideApplication( m_pluginName, m_group ) && GUCEF_NULL != GetGuiManager().GetGuiDriver( m_registrationName );
    }

    /** Gives the context up first, the driver goes with its plugin */
    void Unload( void )
    {GUCEF_TRACE;

        ReleaseContext();
        UnloadPluginGroup( m_group );
    }

    bool IsRegistered( void ) const
    {GUCEF_TRACE;

        return GUCEF_NULL != GetGuiManager().GetGuiDriver( m_registrationName );
    }

    /** A context of the driver in the window with the widgets of the driver */
    bool MakeContext( const GUI::TWindowContextPtr& window )
    {GUCEF_TRACE;

        ReleaseContext();
        m_context = GetGuiManager().CreateGUIContext( m_registrationName, window );
        GUI::CGUIContext* context = m_context.IsNULL() ? GUCEF_NULL : m_context->AsGUIContext();
        if ( GUCEF_NULL == context )
            return false;
        context->SetLogicalResolution( WindowWidth, WindowHeight );
        BuildWidgets( context, m_colours );
        return true;
    }

    /** True when the driver makes no context in the window */
    bool Refuses( const GUI::TWindowContextPtr& window ) const
    {GUCEF_TRACE;

        GUI::TGuiContextPtr context = GetGuiManager().CreateGUIContext( m_registrationName, window );
        return context.IsNULL();
    }

    void ReleaseContext( void )
    {GUCEF_TRACE;

        m_context.Unlink();
    }

    private:

    CGuiDriverSide( const CGuiDriverSide& src );                /**< not implemented */
    CGuiDriverSide& operator=( const CGuiDriverSide& src );     /**< not implemented */

    private:

    const char* m_pluginName;
    const char* m_group;
    const char* m_registrationName;
    CWidgetColours m_colours;
    GUI::TGuiContextPtr m_context;
};

/*-------------------------------------------------------------------------*/

/** Draws the windows of both lines in the orders ABAB and BBAA and checks the widgets of their drivers */
bool
DrawAndCheckPair( CGuiLine& ogre, CGuiDriverSide& ogreDriver, CGuiLine& next, CGuiDriverSide& nextDriver )
{GUCEF_TRACE;

    const char* order = "ABABBBAA";
    for ( const char* step = order; '\0' != *step; ++step )
    {
        CGuiLine& line = 'A' == *step ? ogre : next;
        CGuiDriverSide& driver = 'A' == *step ? ogreDriver : nextDriver;
        COgreLineFixturePixels pixels;
        if ( !line.Draw( pixels ) || !CheckWidgets( pixels, line, driver.GetColours() ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "T12: the window of " << GetOgreLineName( line.GetLine() ) << " does not show the widgets of " << driver.GetRegistrationName()
                << " at step " << (UInt32) ( step - order ) );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Both lines with a window on the renderers of a pair and the drivers of one GUI library, set up and taken down in one place */
class CGuiPairRig
{
    public:

    CGuiPairRig( void )
        : m_ogre( OGRELINE_OGRE1X, 0, 0, 255 )
        , m_next( OGRELINE_OGRENEXT, 40, 40, 40 )
        , m_platformLoaded( false )
        , m_fontsLoaded( false )
    {GUCEF_TRACE;

    }

    ~CGuiPairRig()
    {GUCEF_TRACE;

        TearDown();
    }

    CGuiLine& GetOgre( void ) {GUCEF_TRACE; return m_ogre; }
    CGuiLine& GetNext( void ) {GUCEF_TRACE; return m_next; }

    bool SetUp( const CORE::CString& rendererOgre, const CORE::CString& rendererNext, CORE::CString& reason )
    {GUCEF_TRACE;

        const CORE::CString pluginName = GetPlatformWindowPluginName();
        if ( !LoadBesideApplication( pluginName.C_String(), PlatformPluginGroup ) )
        {
            reason = "the plugin " + pluginName + " is not beside the test application";
            return false;
        }
        m_platformLoaded = true;
        if ( !m_ogre.Start( rendererOgre, reason ) || !m_next.Start( rendererNext, reason ) )
            return false;
        return true;
    }

    /** The font plugin that ImGui rasterizes with */
    bool LoadFonts( void )
    {GUCEF_TRACE;

        m_fontsLoaded = LoadBesideApplication( "fontpluginFREETYPE", FontPluginGroup );
        return m_fontsLoaded;
    }

    void TearDown( void )
    {GUCEF_TRACE;

        m_ogre.Stop();
        m_next.Stop();
        if ( m_fontsLoaded )
            UnloadPluginGroup( FontPluginGroup );
        m_fontsLoaded = false;
        if ( m_platformLoaded )
            UnloadPluginGroup( PlatformPluginGroup );
        m_platformLoaded = false;
    }

    private:

    CGuiPairRig( const CGuiPairRig& src );                /**< not implemented */
    CGuiPairRig& operator=( const CGuiPairRig& src );     /**< not implemented */

    private:

    CGuiLine m_ogre;
    CGuiLine m_next;
    bool m_platformLoaded;
    bool m_fontsLoaded;
};

/*-------------------------------------------------------------------------*/

/** The cases of the two drivers of a GUI library, a driver of each line, in the windows of a pair */
void
TestDriverPair( CGuiPairRig& rig, bool ready, const CORE::CString& reason, const CORE::CString& label, CGuiDriverSide& ogreDriver, CGuiDriverSide& nextDriver )
{GUCEF_TRACE;

    GUI::TWindowContextPtr ogreWindow = ready ? rig.GetOgre().GetWindow() : GUI::TWindowContextPtr();
    GUI::TWindowContextPtr nextWindow = ready ? rig.GetNext().GetWindow() : GUI::TWindowContextPtr();

    GUCEF_TESTFW_TESTCASE( ( label + ": each line has its driver, and a driver of one line refuses the window of the other line" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( !ogreWindow.IsNULL() && !nextWindow.IsNULL() );
            ASSERT_TRUE( ogreDriver.IsRegistered() );
            ASSERT_TRUE( nextDriver.IsRegistered() );
            ASSERT_TRUE( ogreDriver.Refuses( nextWindow ) );
            ASSERT_TRUE( nextDriver.Refuses( ogreWindow ) );
            ASSERT_TRUE( ogreDriver.Refuses( GUI::TWindowContextPtr() ) );
            ASSERT_TRUE( nextDriver.Refuses( GUI::TWindowContextPtr() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( label + ": the widgets of the driver of each line are drawn in the window of that line, in the frame orders ABAB and BBAA" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( ogreDriver.MakeContext( ogreWindow ) );
            ASSERT_TRUE( nextDriver.MakeContext( nextWindow ) );
            ASSERT_TRUE( DrawAndCheckPair( rig.GetOgre(), ogreDriver, rig.GetNext(), nextDriver ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestGuiDriversOfPair( const CORE::CString& rendererOgre, const CORE::CString& rendererNext )
{GUCEF_TRACE;

    const CORE::CString label = "T12 Ogre 1.x " + rendererOgre + " with OgreNext " + rendererNext;
    COgreLineLogRecorder recorder;

    CGuiPairRig rig;
    CORE::CString reason;
    bool ready = rig.SetUp( rendererOgre, rendererNext, reason );
    if ( ready )
        ready = rig.LoadFonts();
    if ( !ready && reason.IsNULLOrEmpty() )
        reason = "the plugin fontpluginFREETYPE is not beside the test application";

    // RmlUi: the first driver starts it, the second one shares it
    CGuiDriverSide rmlOgre( "guidriverRmlUIOgre", "coexistenceguirmluiogre", "RmlUiOgre", CWidgetColours( 200, 50, 50, 250, 250, 0 ) );
    CGuiDriverSide rmlNext( "guidriverRmlUIOgreNext", "coexistenceguirmluiogrenext", "RmlUiOgreNext", CWidgetColours( 50, 200, 50, 250, 0, 250 ) );

    bool rmlReady = ready && rmlOgre.Load();
    const UInt32 startsAfterFirst = recorder.Count( RmlUiStartMessage );
    rmlReady = rmlReady && rmlNext.Load();
    const UInt32 startsAfterSecond = recorder.Count( RmlUiStartMessage );
    const CORE::CString rmlReason = ready ? "the plugins guidriverRmlUIOgre and guidriverRmlUIOgreNext did not load" : reason;

    GUCEF_TESTFW_TESTCASE( ( label + ": RmlUi is started once by the first driver and the driver of the other line shares it" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( rmlReady );
            ASSERT_TRUE( 1 == startsAfterFirst );
            ASSERT_TRUE( 1 == startsAfterSecond );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    TestDriverPair( rig, rmlReady, rmlReason, label + " RmlUi", rmlOgre, rmlNext );

    GUCEF_TESTFW_TESTCASE( ( label + ": RmlUi stops after the second driver: the driver of the other line draws on when the first goes, and RmlUi starts again with the next driver" ).C_String() )
        if ( !rmlReady )
            GUCEF_TESTFW_SKIP( rmlReason.C_String() );
        try
        {
            rmlOgre.Unload();
            ASSERT_FALSE( rmlOgre.IsRegistered() );
            ASSERT_TRUE( rmlNext.IsRegistered() );
            COgreLineFixturePixels pixels;
            ASSERT_TRUE( rig.GetNext().Draw( pixels ) );
            ASSERT_TRUE( CheckWidgets( pixels, rig.GetNext(), rmlNext.GetColours() ) );
            ASSERT_TRUE( rig.GetOgre().Draw( pixels ) );
            ASSERT_TRUE( 1 == recorder.Count( RmlUiStartMessage ) );

            rmlNext.Unload();
            ASSERT_FALSE( rmlNext.IsRegistered() );
            ASSERT_TRUE( rig.GetNext().Draw( pixels ) );
            ASSERT_TRUE( rig.GetOgre().Draw( pixels ) );

            // RmlUi was stopped with the last driver: the next driver starts it again
            ASSERT_TRUE( rmlOgre.Load() );
            ASSERT_TRUE( 2 == recorder.Count( RmlUiStartMessage ) );
            ASSERT_TRUE( rmlOgre.MakeContext( rig.GetOgre().GetWindow() ) );
            ASSERT_TRUE( rig.GetOgre().Draw( pixels ) );
            ASSERT_TRUE( CheckWidgets( pixels, rig.GetOgre(), rmlOgre.GetColours() ) );
            rmlOgre.Unload();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ImGui: one driver of each line, each with its own Dear ImGui context
    CGuiDriverSide imguiOgre( "guidriverImGuiOgre", "coexistenceguiimguiogre", "ImGuiOgre", CWidgetColours( 200, 50, 50, 250, 250, 0 ) );
    CGuiDriverSide imguiNext( "guidriverImGuiOgreNext", "coexistenceguiimguiogrenext", "ImGuiOgreNext", CWidgetColours( 50, 200, 50, 250, 0, 250 ) );
    const bool imguiReady = ready && imguiOgre.Load() && imguiNext.Load();
    const CORE::CString imguiReason = ready ? "the plugins guidriverImGuiOgre and guidriverImGuiOgreNext did not load" : reason;

    TestDriverPair( rig, imguiReady, imguiReason, label + " ImGui", imguiOgre, imguiNext );

    GUCEF_TESTFW_TESTCASE( ( label + ": the drivers of one line go first and the other line keeps drawing its widgets" ).C_String() )
        if ( !imguiReady )
            GUCEF_TESTFW_SKIP( imguiReason.C_String() );
        try
        {
            COgreLineFixturePixels pixels;
            imguiOgre.Unload();
            ASSERT_TRUE( rig.GetNext().Draw( pixels ) );
            ASSERT_TRUE( CheckWidgets( pixels, rig.GetNext(), imguiNext.GetColours() ) );
            ASSERT_TRUE( rig.GetOgre().Draw( pixels ) );
            ASSERT_TRUE( pixels.PixelIs( 100, 70, rig.GetOgre().GetClear()[ 0 ], rig.GetOgre().GetClear()[ 1 ], rig.GetOgre().GetClear()[ 2 ] ) );
            imguiNext.Unload();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    imguiNext.Unload();
    imguiOgre.Unload();
    rmlNext.Unload();
    rmlOgre.Unload();
    rig.TearDown();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiDriverPairTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.GuiDrivers" );

    const CORE::CString noWindowReason = GetNoWindowReason();
    if ( !noWindowReason.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "T12 GUI drivers: the drivers of both lines are tried in windows on an X server for tests (Xvfb) with GUCEF_TEST_X11_WINDOWS=1 on Linux, and on Windows unless GUCEF_TEST_RENDER_GPU=0" )
            GUCEF_TESTFW_SKIP( noWindowReason.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    // the pairs of renderers: GUCEF_TEST_OGRE_COEXIST_PAIRS names them as for the window pairs ("OpenGL+OpenGL,Vulkan+Vulkan")
    const CORE::CString selection = CORE::GetEnv( "GUCEF_TEST_OGRE_COEXIST_PAIRS" );
    if ( selection.IsNULLOrEmpty() )
    {
        TestGuiDriversOfPair( "OpenGL", "OpenGL" );
        TestGuiDriversOfPair( "Vulkan", "Vulkan" );
        return;
    }
    const CORE::CString::StringVector items = selection.ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CString::StringVector parts = items[ i ].ParseElements( '+', false );
        if ( 2 == parts.size() )
            TestGuiDriversOfPair( parts[ 0 ], parts[ 1 ] );
    }
}

/*-------------------------------------------------------------------------*/
