/*
 *  gucefANDROIDGLUE_SmokeApp: GUI application for trying the platform services of GUCEF on a device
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

#include <string.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#include "gucefCORE_CEventAggregateTrigger.h"
#define GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#endif /* GUCEF_CORE_CEVENTAGGREGATETRIGGER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUIINPUTADAPTER_H
#include "gucefGUI_CGUIInputAdapter.h"
#define GUCEF_GUI_CGUIINPUTADAPTER_H
#endif /* GUCEF_GUI_CGUIINPUTADAPTER_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
  #ifndef GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
  #include "gucefANDROIDGLUE_CAndroidAppContext.h"
  #define GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
  #endif /* GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H ? */
#endif

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const UiFontName = "Ui";
static const GUCEF::UInt32 LogLimit = 200;
static const GUCEF::UInt32 ScrollRows = 50;

/**
 *  The application: one screen with the facts of the platform, an edit box, the clipboard and browser hooks, a log
 *  of what the user does and a scrolling panel. It is the first thing to run on a new platform layer.
 */
class CSmokeApp : public GUCEF::CORE::CObservingNotifier
{
    public:

    CSmokeApp( int argc, char** argv )
        : GUCEF::CORE::CObservingNotifier()
        , m_args()
        , m_exitTimer( 1000 )
        , m_window()
        , m_context()
        , m_input( GUCEF_NULL )
        , m_inputAdapter( GUCEF_NULL )
        , m_info( GUCEF_NULL )
        , m_edit( GUCEF_NULL )
        , m_log( GUCEF_NULL )
        , m_logLines()
        , m_exitAfterMs( 0 )
        , m_exitCode( 0 )
    {GUCEF_TRACE;

        for ( int i=1; i<argc; ++i )
            m_args.push_back( argv[ i ] );
        for ( size_t i=0; i+1<m_args.size(); ++i )
            if ( "--exit-after" == m_args[ i ] )
                m_exitAfterMs = GUCEF::CORE::StringToUInt32( m_args[ i + 1 ], 0 );

        GUCEF::CORE::CGUCEFApplication& application = GUCEF::CORE::CCoreGlobal::Instance()->GetApplication();
        TEventCallback started( this, &CSmokeApp::OnStart );
        SubscribeTo( &application, GUCEF::CORE::CGUCEFApplication::FirstCycleEvent, started );
    }

    virtual ~CSmokeApp()
    {GUCEF_TRACE;

        DestroyGui();
    }

    /** The GUI goes before the window it draws in; it must be gone before the application stops */
    void DestroyGui( void )
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
        m_info = GUCEF_NULL;
        m_edit = GUCEF_NULL;
        m_log = GUCEF_NULL;
        if ( GUCEF_NULL != m_inputAdapter )
        {
            m_inputAdapter->Detach();
            GUCEF_DELETE m_inputAdapter;
            m_inputAdapter = GUCEF_NULL;
        }
        if ( GUCEF_NULL != m_input )
        {
            GUCEF::INPUT::CInputGlobal::Instance()->GetInputController().DestroyContext( m_input );
            m_input = GUCEF_NULL;
        }
        m_context.Unlink();
        if ( !m_window.IsNULL() )
        {
            GUCEF::CORE::CString windowDriver;
            GUCEF::CORE::CString inputDriver;
            GetPlatformDrivers( windowDriver, inputDriver );
            GUCEF::GUI::TWindowManagerBackendPtr backend = GUCEF::GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( windowDriver );
            if ( !backend.IsNULL() )
                backend->DestroyWindowContext( m_window );
        }
        m_window.Unlink();
    }

    int GetExitCode( void ) const { return m_exitCode; }

    private:

    typedef GUCEF::CORE::CTEventHandlerFunctor< CSmokeApp > TEventCallback;

    static bool LoadPlugin( const char* moduleName, const char* group )
    {GUCEF_TRACE;

        const GUCEF::CORE::CString release = GUCEF::CORE::CString( "$MODULEDIR$/" ) + moduleName;
        const GUCEF::CORE::CString debug = release + "_d";
        GUCEF::CORE::CPluginControl& pluginControl = GUCEF::CORE::CCoreGlobal::Instance()->GetPluginControl();
        #ifdef GUCEF_DEBUG_MODE
        return pluginControl.AddPluginFromDir( debug, group, true ) || pluginControl.AddPluginFromDir( release, group, true );
        #else
        return pluginControl.AddPluginFromDir( release, group, true ) || pluginControl.AddPluginFromDir( debug, group, true );
        #endif
    }

    static void GetPlatformDrivers( GUCEF::CORE::CString& windowDriver, GUCEF::CORE::CString& inputDriver )
    {GUCEF_TRACE;

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
        windowDriver = "AndroidGLES";
        inputDriver = "ANDROID";
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        windowDriver = "XWinGL";
        inputDriver = "XWINMSG";
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        windowDriver = "Win32GL";
        inputDriver = "MSWINMSG";
        #endif
    }

    void Fail( const GUCEF::CORE::CString& reason )
    {GUCEF_TRACE;

        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_CRITICAL, "SmokeApp: " + reason );
        m_exitCode = 1;
        GUCEF::CORE::CCoreGlobal::Instance()->GetApplication().Stop();
    }

    void AddLog( const GUCEF::CORE::CString& line )
    {GUCEF_TRACE;

        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SmokeApp: " + line );
        m_logLines.push_back( line );
        if ( m_logLines.size() > LogLimit )
            m_logLines.erase( m_logLines.begin() );
        if ( GUCEF_NULL != m_log )
        {
            m_log->SetStringListProperty( GUCEF::GUI::EWidgetProperty_Items, m_logLines );
            m_log->SetIntProperty( GUCEF::GUI::EWidgetProperty_SelectedIndex, (GUCEF::Int32) m_logLines.size() - 1 );
        }
    }

    void SetInfo( void )
    {GUCEF_TRACE;

        GUCEF::CORE::CString text = "platform " + GUCEF::CORE::GetPlatformName();
        if ( !m_window.IsNULL() )
        {
            text += ", window " + GUCEF::CORE::UInt32ToString( m_window->GetWidth() ) + "x" + GUCEF::CORE::UInt32ToString( m_window->GetHeight() );
            text += ", scale " + m_window->GetProperty( "SCALE" ) + ", dpi " + m_window->GetProperty( "DPI" );
        }
        text += "\nmodule dir " + GUCEF::CORE::ModuleDir();
        text += "\nresource dir " + GUCEF::CORE::ResolveVars( "$APPRESOURCEDIR$" );
        text += "\nconfig dir " + GUCEF::CORE::ResolveVars( "$APPCONFIGDIR$" );
        text += "\ncache dir " + GUCEF::CORE::ResolveVars( "$CACHEDIR$" );
        if ( GUCEF_NULL != m_info )
            m_info->SetProperty( GUCEF::GUI::EWidgetProperty_Text, text );
    }

    GUCEF::GUI::CWidget* MakeWidget( const char* type, const char* name, GUCEF::GUI::CWidget* parent, const char* position, const char* size )
    {GUCEF_TRACE;

        GUCEF::GUI::CGUIContext* context = GetContext();
        GUCEF::GUI::CWidget* widget = context->CreateWidget( type, name, parent );
        if ( GUCEF_NULL != widget )
        {
            widget->SetProperty( "Position", position );
            widget->SetProperty( "Size", size );
        }
        return widget;
    }

    GUCEF::GUI::CGUIContext* GetContext( void )
    {GUCEF_TRACE;

        return m_context.IsNULL() ? GUCEF_NULL : m_context->AsGUIContext();
    }

    bool MakeWindow( GUCEF::CORE::CString& problem )
    {GUCEF_TRACE;

        GUCEF::CORE::CString windowDriver;
        GUCEF::CORE::CString inputDriver;
        GetPlatformDrivers( windowDriver, inputDriver );
        GUCEF::GUI::CGuiGlobal* gui = GUCEF::GUI::CGuiGlobal::Instance();
        GUCEF::GUI::TWindowManagerBackendPtr backend = gui->GetWindowManager().GetBackend( windowDriver );
        if ( backend.IsNULL() )
        {
            problem = "there is no window driver \"" + windowDriver + "\"";
            return false;
        }
        GUCEF::GUI::CVideoSettings video;
        video.SetResolution( 1024, 640, 24 );
        video.SetFrequency( 60 );
        m_window = backend->CreateWindowContext( "GUCEF Smoke", video, GUCEF_NULL );
        if ( m_window.IsNULL() )
        {
            problem = "the window could not be made";
            return false;
        }
        m_context = gui->GetGuiManager().CreateGUIContext( "RmlUi", m_window );
        GUCEF::GUI::CGUIContext* context = GetContext();
        if ( GUCEF_NULL == context )
        {
            problem = "the GUI driver RmlUi could not make a GUI";
            return false;
        }
        context->SetLogicalResolution( 0, 0 );

        GUCEF::CORE::CValueList inputParams;
        inputParams.Set( "WINDOW", m_window->GetProperty( "WINDOW" ) );
        m_input = GUCEF::INPUT::CInputGlobal::Instance()->GetInputController().CreateContext( inputDriver, inputParams );
        if ( GUCEF_NULL == m_input )
        {
            problem = "the input driver \"" + inputDriver + "\" could not make an input context";
            return false;
        }
        m_inputAdapter = GUCEF_NEW GUCEF::GUI::CGUIInputAdapter( *context, (GUCEF::Int32) m_input->GetID() );
        m_inputAdapter->Attach();
        return true;
    }

    bool MakeTheme( GUCEF::CORE::CString& problem )
    {GUCEF_TRACE;

        GUCEF::GUI::CGuiGlobal* gui = GUCEF::GUI::CGuiGlobal::Instance();
        if ( !gui->MountData() )
        {
            problem = "the data files of gucefGUI (its font) are not next to the program";
            return false;
        }
        if ( !gui->GetFontRasterizerRegistry().HasRasterizers() )
        {
            problem = "no font rasterizer is registered: the font plugin is not loaded";
            return false;
        }
        // text sizes follow the density of the screen
        GUCEF::UInt32 pixelSize = 15;
        const GUCEF::CORE::CString scale = m_window->GetProperty( "SCALE" );
        if ( !scale.IsNULLOrEmpty() )
        {
            const GUCEF::Float32 factor = GUCEF::CORE::StringToFloat( scale, 1.0f );
            if ( factor >= 0.5f && factor <= 6.0f )
                pixelSize = (GUCEF::UInt32) ( 15.0f * factor + 0.5f );
        }
        GUCEF::GUI::CGUIContext* context = GetContext();
        if ( !context->RegisterFont( UiFontName, GUCEF::GUI::CGuiGlobal::DefaultUiFontPath, pixelSize ) )
        {
            problem = "the font cannot be made from " + GUCEF::GUI::CGuiGlobal::DefaultUiFontPath;
            return false;
        }
        GUCEF::CORE::CDataNode theme;
        GUCEF::GUI::BuildDarkTheme( theme, UiFontName );
        if ( !context->SetTheme( theme ) )
        {
            problem = "the theme is refused by the GUI context";
            return false;
        }
        return true;
    }

    void BuildScreen( void )
    {GUCEF_TRACE;

        GUCEF::GUI::CGUIContext* context = GetContext();
        GUCEF::GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        root->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( root, false );

        m_info = MakeWidget( "Label", "Info", root, "0,12 0,12", "1,-24 0,120" );
        m_edit = MakeWidget( "Editbox", "Input", root, "0,12 0,140", "0.5,-18 0,44" );
        GUCEF::GUI::CWidget* copy = MakeWidget( "Button", "Copy", root, "0.5,0 0,140", "0,100 0,44" );
        GUCEF::GUI::CWidget* paste = MakeWidget( "Button", "Paste", root, "0.5,106 0,140", "0,100 0,44" );
        GUCEF::GUI::CWidget* url = MakeWidget( "Button", "OpenUrl", root, "0.5,212 0,140", "0,140 0,44" );
        copy->SetProperty( GUCEF::GUI::EWidgetProperty_Text, "Copy" );
        paste->SetProperty( GUCEF::GUI::EWidgetProperty_Text, "Paste" );
        url->SetProperty( GUCEF::GUI::EWidgetProperty_Text, "Open URL" );
        m_log = MakeWidget( "Listbox", "Log", root, "0,12 0,196", "0.5,-18 1,-208" );
        GUCEF::GUI::CWidget* scroll = MakeWidget( "ScrollPanel", "Scroll", root, "0.5,6 0,196", "0.5,-18 1,-208" );
        for ( GUCEF::UInt32 i=0; i<ScrollRows; ++i )
        {
            const GUCEF::CORE::CString name = "Row" + GUCEF::CORE::UInt32ToString( i );
            const GUCEF::CORE::CString position = "0,0 0," + GUCEF::CORE::UInt32ToString( i * 34 );
            GUCEF::GUI::CWidget* row = MakeWidget( "Label", name.C_String(), scroll, position.C_String(), "1,0 0,30" );
            row->SetProperty( GUCEF::GUI::EWidgetProperty_Text, "Row " + GUCEF::CORE::UInt32ToString( i + 1 ) );
        }

        TEventCallback activated( this, &CSmokeApp::OnActivated );
        SubscribeTo( copy, GUCEF::GUI::CWidget::ActivatedEvent, activated );
        SubscribeTo( paste, GUCEF::GUI::CWidget::ActivatedEvent, activated );
        SubscribeTo( url, GUCEF::GUI::CWidget::ActivatedEvent, activated );
        TEventCallback clicked( this, &CSmokeApp::OnClicked );
        SubscribeTo( root, GUCEF::GUI::CWidget::MouseClickEvent, clicked );
        TEventCallback key( this, &CSmokeApp::OnKey );
        SubscribeTo( root, GUCEF::GUI::CWidget::KeyDownEvent, key );
        TEventCallback text( this, &CSmokeApp::OnText );
        SubscribeTo( m_edit, GUCEF::GUI::CWidget::TextInputEvent, text );
        TEventCallback focus( this, &CSmokeApp::OnFocus );
        SubscribeTo( m_edit, GUCEF::GUI::CWidget::KeyboardFocusReceivedEvent, focus );
        SubscribeTo( m_edit, GUCEF::GUI::CWidget::KeyboardFocusLostEvent, focus );
        TEventCallback navigation( this, &CSmokeApp::OnNavigation );
        SubscribeTo( root, GUCEF::GUI::CWidget::NavigationEvent, navigation );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
        GUCEF::ANDROIDGLUE::CAndroidAppContext* app = GUCEF::ANDROIDGLUE::CAndroidAppContext::Instance();
        TEventCallback lifecycle( this, &CSmokeApp::OnLifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::PauseEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::ResumeEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::FocusGainedEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::FocusLostEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::WindowCreatedEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::WindowDestroyedEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::ConfigChangedEvent, lifecycle );
        SubscribeTo( app, GUCEF::ANDROIDGLUE::CAndroidAppContext::LowMemoryEvent, lifecycle );
        #endif

        context->FlushChanges();
        SetInfo();
    }

    void OnStart( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        GUCEF::CORE::CString problem;
        if ( !LoadPlugin( "guidriverRmlUIOpenGL", "guidriver" ) )
        {
            Fail( "the plugin guidriverRmlUIOpenGL is not loaded" );
            return;
        }
        if ( !LoadPlugin( "fontpluginFREETYPE", "fontplugin" ) )
        {
            Fail( "the plugin fontpluginFREETYPE is not loaded" );
            return;
        }
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
        const bool driversLoaded = LoadPlugin( "guidriverAndroidGLES", "guidriver" ) && LoadPlugin( "inputdriverANDROID", "inputdriver" );
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        const bool driversLoaded = LoadPlugin( "guidriverXWinGL", "guidriver" ) && LoadPlugin( "inputdriverXWINMSG", "inputdriver" );
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        const bool driversLoaded = LoadPlugin( "guidriverWin32GL", "guidriver" ) && LoadPlugin( "inputdriverMSWINMSG", "inputdriver" );
        #else
        const bool driversLoaded = false;
        #endif
        if ( !driversLoaded )
        {
            Fail( "the window or input plugin of this platform is not loaded" );
            return;
        }
        if ( !MakeWindow( problem ) || !MakeTheme( problem ) )
        {
            Fail( problem );
            return;
        }
        BuildScreen();
        AddLog( "started" );

        if ( m_exitAfterMs > 0 )
        {
            m_exitTimer.SetInterval( m_exitAfterMs );
            TEventCallback expired( this, &CSmokeApp::OnExitTimer );
            SubscribeTo( &m_exitTimer, GUCEF::CORE::CTimer::TimerUpdateEvent, expired );
            m_exitTimer.SetEnabled( true );
        }
    }

    void OnActivated( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        GUCEF::GUI::CWidget* widget = static_cast< GUCEF::GUI::CWidget* >( notifier );
        const GUCEF::CORE::CString name = widget->GetName();
        if ( "Copy" == name )
        {
            const GUCEF::CORE::CString text = m_edit->GetProperty( GUCEF::GUI::EWidgetProperty_Text );
            const bool done = OSWRAP_TRUE == GUCEF::CORE::StringToClipboard( text.C_String() );
            AddLog( GUCEF::CORE::CString( "copy " ) + ( done ? "done: " : "failed: " ) + text );
        }
        else
        if ( "Paste" == name )
        {
            char buffer[ 1024 ];
            buffer[ 0 ] = '\0';
            GUCEF::UInt32 written = 0;
            const bool done = OSWRAP_TRUE == GUCEF::CORE::StringFromClipboard( buffer, sizeof( buffer ), &written );
            if ( done )
                m_edit->SetProperty( GUCEF::GUI::EWidgetProperty_Text, buffer );
            AddLog( GUCEF::CORE::CString( "paste " ) + ( done ? "done: " : "failed: " ) + buffer );
        }
        else
        if ( "OpenUrl" == name )
        {
            const bool done = GUCEF::CORE::OpenUrlInSystemBrowser( "https://example.org" );
            AddLog( GUCEF::CORE::CString( "open url " ) + ( done ? "done" : "failed" ) );
        }
    }

    void OnClicked( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        const GUCEF::GUI::CRoutedEventData* routed = GUCEF::GUI::CRoutedEventData::FromCloneable( eventData );
        const GUCEF::GUI::CPointerEventData* pointer = GUCEF_NULL == routed ? GUCEF_NULL : static_cast< const GUCEF::GUI::CPointerEventData* >( routed );
        if ( GUCEF_NULL != pointer )
            AddLog( "click " + GUCEF::CORE::Int32ToString( pointer->x ) + "," + GUCEF::CORE::Int32ToString( pointer->y ) );
    }

    void OnKey( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        const GUCEF::GUI::CRoutedEventData* routed = GUCEF::GUI::CRoutedEventData::FromCloneable( eventData );
        const GUCEF::GUI::CKeyEventData* key = GUCEF_NULL == routed ? GUCEF_NULL : static_cast< const GUCEF::GUI::CKeyEventData* >( routed );
        if ( GUCEF_NULL != key )
            AddLog( GUCEF::CORE::CString( "key " ) + GUCEF::INPUT::KeyCodeToString( key->keyCode ) );
    }

    void OnText( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        const GUCEF::GUI::CRoutedEventData* routed = GUCEF::GUI::CRoutedEventData::FromCloneable( eventData );
        const GUCEF::GUI::CTextEventData* text = GUCEF_NULL == routed ? GUCEF_NULL : static_cast< const GUCEF::GUI::CTextEventData* >( routed );
        if ( GUCEF_NULL != text )
            AddLog( "text " + text->text );
    }

    void OnFocus( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        AddLog( GUCEF::GUI::CWidget::KeyboardFocusReceivedEvent == eventId ? "edit box focus gained" : "edit box focus lost" );
    }

    void OnNavigation( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        const GUCEF::GUI::CNavigationEventData* navigation = static_cast< const GUCEF::GUI::CNavigationEventData* >( eventData );
        if ( GUCEF_NULL != navigation && GUCEF::GUI::NAVIGATION_CANCEL == navigation->direction && GUCEF::GUI::EVENTPHASE_TUNNEL != navigation->phase )
        {
            // the GUI is taken down by the timer, not inside the event of one of its widgets
            AddLog( "cancel" );
            m_exitTimer.SetInterval( 1 );
            TEventCallback expired( this, &CSmokeApp::OnExitTimer );
            SubscribeTo( &m_exitTimer, GUCEF::CORE::CTimer::TimerUpdateEvent, expired );
            m_exitTimer.SetEnabled( true );
        }
    }

    void OnExitTimer( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        m_exitTimer.SetEnabled( false );
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SmokeApp: the application stops" );
        DestroyGui();
        GUCEF::CORE::CCoreGlobal::Instance()->GetApplication().Stop();
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    void OnLifecycle( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        AddLog( "lifecycle " + eventId.GetName() );
        SetInfo();
    }
    #endif

    private:

    CSmokeApp( const CSmokeApp& src );              /**< not implemented */
    CSmokeApp& operator=( const CSmokeApp& src );   /**< not implemented */

    GUCEF::CORE::CString::StringVector m_args;
    GUCEF::CORE::CTimer m_exitTimer;
    GUCEF::GUI::TWindowContextPtr m_window;
    GUCEF::GUI::TGuiContextPtr m_context;
    GUCEF::INPUT::CInputContext* m_input;
    GUCEF::GUI::CGUIInputAdapter* m_inputAdapter;
    GUCEF::GUI::CWidget* m_info;
    GUCEF::GUI::CWidget* m_edit;
    GUCEF::GUI::CWidget* m_log;
    GUCEF::GUI::CWidget::TStringVector m_logLines;
    GUCEF::UInt32 m_exitAfterMs;
    int m_exitCode;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      MAIN                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    GUCEF::CORE::CCoreGlobal::Instance();
    GUCEF::VFS::CVfsGlobal::Instance();
    GUCEF::GUI::CGuiGlobal::Instance();
    GUCEF::INPUT::CInputGlobal::Instance();

    CSmokeApp app( argc, argv );
    GUCEF::CORE::CGUCEFApplication& application = GUCEF::CORE::CCoreGlobal::Instance()->GetApplication();
    application.main( argc, argv, true );
    return app.GetExitCode();
}
GUCEF_OSMAIN_END
