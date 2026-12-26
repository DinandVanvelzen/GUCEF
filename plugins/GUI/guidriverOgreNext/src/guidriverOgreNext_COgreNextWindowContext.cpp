/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#include <algorithm>

#include <Ogre.h>
#include <OgreWindow.h>
#include <OgreRenderSystem.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>
#include <OgreDepthBuffer.h>
#include <OgreImage2.h>
#include <OgreTextureBox.h>
#include <OgrePixelFormatGpuUtils.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorWorkspace.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#include "guidriverOgreNext_COgreNextGuiPassProvider.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H ? */

#include "guidriverOgreNext_COgreNextWindowContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextWindowContext::ClassTypeName = "GUCEF::GUIDRIVEROGRENEXT::COgreNextWindowContext";
// the same text as COgreNextPlatformWindowSupport::PlatformBackendParameterName and OffscreenBackend; literals, because
// the order in which the constants of two source files are made is not defined
const CORE::CString COgreNextWindowContext::PlatformBackendParameterName = "PlatformBackend";
const CORE::CString COgreNextWindowContext::OffscreenPlatformBackend = "Offscreen";
const CORE::CString COgreNextWindowContext::GraphicsApiName = "OgreNext";
const CORE::CString COgreNextWindowContext::GuiOverlayParameterName = "GuiOverlay";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Every OgreNext window needs a name of its own */
UInt32 g_windowCounter = 0;

/** The windows that are made, in the order they were made. Read and changed with the line lock held */
GUCEF::vector< COgreNextWindowContext* > g_windowContexts;

/** The render system of the config option and the name of the renderer that asks for it */
const char* const GL3PlusRendererName = "OpenGL";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextWindowContext::COgreNextWindowContext( void )
    : GUI::CWindowContext()
    , Ogre::FrameListener()
    , m_guiContext()
    , m_id( ++g_windowCounter )
    , m_name()
    , m_platformBackendName()
    , m_platformBackend()
    , m_platformWindow()
    , m_window( GUCEF_NULL )
    , m_renderSystemKind( COgreNextPlatformWindowSupport::RENDERSYSTEMKIND_UNKNOWN )
    , m_x11Handles()
    , m_frameWorkspaces()
    , m_overlayWorkspace( GUCEF_NULL )
    , m_guiOverlayWorkspace()
    , m_guiPassProvider( GUCEF_NULL )
    , m_guiOverlayEnabled( true )
    , m_guiOverlayDrawn( false )
    , m_providerReplacedLogged( false )
    , m_captureTarget( GUCEF_NULL )
    , m_captureSucceeded( false )
    , m_overlayCaptureTexture( GUCEF_NULL )
    , m_frameCount( 0 )
    , m_inFrame( false )
    , m_pacingFrames( false )
    , m_nextFrameInMs( 0.0 )
    , m_frameListenerAdded( false )
    , m_videoSettings()
    , m_surfaceState()
{GUCEF_TRACE;

    m_x11Handles.display = GUCEF_NULL;
    m_x11Handles.window = 0;
}

/*-------------------------------------------------------------------------*/

COgreNextWindowContext::~COgreNextWindowContext()
{GUCEF_TRACE;

    Shutdown();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextWindowContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::SetGuiContext( GUI::TGuiContextPtr& context )
{GUCEF_TRACE;

    m_guiContext = context;
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
COgreNextWindowContext::GetGuiContext( void )
{GUCEF_TRACE;

    return m_guiContext;
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
COgreNextWindowContext::GetID( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

GUI::CString
COgreNextWindowContext::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::IsActive( void ) const
{GUCEF_TRACE;

    return !m_platformWindow.IsNULL() && m_platformWindow->IsActive();
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
COgreNextWindowContext::GetWidth( void ) const
{GUCEF_TRACE;

    if ( !m_platformWindow.IsNULL() )
        return m_platformWindow->GetWidth();
    return GUCEF_NULL != m_window ? (GUI::UInt32) m_window->getWidth() : 0;
}

/*-------------------------------------------------------------------------*/

GUI::UInt32
COgreNextWindowContext::GetHeight( void ) const
{GUCEF_TRACE;

    if ( !m_platformWindow.IsNULL() )
        return m_platformWindow->GetHeight();
    return GUCEF_NULL != m_window ? (GUI::UInt32) m_window->getHeight() : 0;
}

/*-------------------------------------------------------------------------*/

GUI::CString
COgreNextWindowContext::GetProperty( const GUI::CString& propertyName ) const
{GUCEF_TRACE;

    if ( "GRAPHICS_API" == propertyName )
        return GraphicsApiName;
    if ( propertyName.StartsWith( "GL_" ) )
        return GUI::CString::Empty;
    if ( "PLATFORM_BACKEND" == propertyName )
        return m_platformBackendName;
    if ( "RENDERER" == propertyName )
        return GUCEF_NULL != m_window ? PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().GetActiveRenderer() : GUI::CString::Empty;
    if ( "OgreNext::Window" == propertyName )
        return CORE::PointerToString( m_window );
    if ( "OgreNext::SceneManager" == propertyName )
    {
        // the scene manager of the first workspace of the window
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        if ( !m_frameWorkspaces.empty() )
            sceneManager = m_frameWorkspaces.front().workspace->getSceneManager();
        return CORE::PointerToString( sceneManager );
    }
    if ( !m_platformWindow.IsNULL() )
        return m_platformWindow->GetProperty( propertyName );
    return GUI::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::SetSystemCursorVisible( bool visible )
{GUCEF_TRACE;

    if ( m_platformWindow.IsNULL() )
        return false;
    return m_platformWindow->SetSystemCursorVisible( visible );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::SetSystemCursorShape( GUI::TCursorShape shape )
{GUCEF_TRACE;

    if ( m_platformWindow.IsNULL() )
        return false;
    return m_platformWindow->SetSystemCursorShape( shape );
}

/*-------------------------------------------------------------------------*/

Ogre::Window*
COgreNextWindowContext::GetOgreNextWindow( void ) const
{GUCEF_TRACE;

    return m_window;
}

/*-------------------------------------------------------------------------*/

Ogre::Root*
COgreNextWindowContext::GetOgreNextRoot( void ) const
{GUCEF_TRACE;

    return Ogre::Root::getSingletonPtr();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
COgreNextWindowContext::GetPlatformWindowContext( void ) const
{GUCEF_TRACE;

    return m_platformWindow;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextWindowContext::GetPlatformBackendName( void ) const
{GUCEF_TRACE;

    return m_platformBackendName;
}

/*-------------------------------------------------------------------------*/

COgreNextPlatformWindowSupport::ERenderSystemKind
COgreNextWindowContext::GetRenderSystemKind( void ) const
{GUCEF_TRACE;

    return m_renderSystemKind;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextWindowContext::GetFrameCount( void ) const
{GUCEF_TRACE;

    return m_frameCount;
}

/*-------------------------------------------------------------------------*/

const COgreNextSurfaceState&
COgreNextWindowContext::GetSurfaceState( void ) const
{GUCEF_TRACE;

    return m_surfaceState;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::HasStencil( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_window )
        return false;
    if ( GUCEF_NULL != m_window->getStencilBuffer() )
        return true;
    const Ogre::TextureGpu* depth = m_window->getDepthBuffer();
    return GUCEF_NULL != depth && Ogre::PixelFormatGpuUtils::isStencil( depth->getPixelFormat() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::PrepareRoot( const GUI::CVideoSettings& videoSettings, CORE::CString& problem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( !rootSetup.CreateRoot() )
    {
        problem = "there is no OgreNext Root";
        return false;
    }

    // a window without a platform window on GL3Plus needs the headless interface of the render system, which the render
    // system reads when the Root initialises
    if ( OffscreenPlatformBackend == m_platformBackendName && !rootSetup.GetRoot()->isInitialised() )
    {
        CORE::CString renderer = videoSettings.GetWindowRenderer();
        if ( renderer.IsNULLOrEmpty() )
        {
            CORE::CString::StringVector available;
            rootSetup.GetAvailableRenderers( available );
            if ( !available.empty() )
                renderer = available.front();
        }
        CORE::CString optionName;
        CORE::CString optionValue;
        if ( COgreNextPlatformWindowSupport::GetOffscreenInterfaceOption( COgreNextPlatformWindowSupport::GetRenderSystemKind( renderer ), optionName, optionValue ) )
        {
            bool known = false;
            const PLUGINGLUE::OGRENEXT::COgreNextRootSetup::TRenderSystemOptionVector& options = rootSetup.GetRenderSystemOptions();
            for ( size_t i=0; i<options.size(); ++i )
                known = known || ( options[ i ].name == optionName && options[ i ].value == optionValue );
            if ( !known )
            {
                PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption option;
                option.renderer = GL3PlusRendererName;
                option.name = optionName;
                option.value = optionValue;
                rootSetup.AddRenderSystemOption( option );
            }
        }
    }

    if ( !rootSetup.InitialiseRoot( videoSettings.GetWindowRenderer() ) )
    {
        problem = "the OgreNext Root has no render system";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::Initialize( const GUI::CString& title                ,
                                    const GUI::CVideoSettings& videoSettings ,
                                    const CORE::CValueList* params           )
{GUCEF_TRACE;

    Shutdown();

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    m_name = title;
    m_videoSettings = videoSettings;
    m_guiOverlayEnabled = true;
    if ( GUCEF_NULL != params && params->HasKey( GuiOverlayParameterName ) )
        m_guiOverlayEnabled = CORE::StringToBool( params->GetValueAlways( GuiOverlayParameterName ).AsString(), true );
    m_platformBackendName = COgreNextPlatformWindowSupport::SelectPlatformBackend( params, COgreNextPlatformWindowSupport::GetDefaultPlatformBackend() );
    CORE::CString problem;
    if ( !COgreNextPlatformWindowSupport::IsPlatformBackendSupported( m_platformBackendName, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: No window \"" << title << "\" made on the platform backend \""
            << m_platformBackendName << "\": " << problem );
        return false;
    }

    if ( !PrepareRoot( videoSettings, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: No window \"" << title << "\" made: " << problem );
        return false;
    }
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();

    // the Root keeps the renderer it was initialised with: the window can be served only when that one can draw on it
    m_renderSystemKind = COgreNextPlatformWindowSupport::GetRenderSystemKind( rootSetup.GetActiveRenderer() );
    if ( !COgreNextPlatformWindowSupport::IsRenderSystemSupported( m_platformBackendName, m_renderSystemKind, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: No window \"" << title << "\" made with the renderer \""
            << rootSetup.GetActiveRenderer() << "\" on the platform backend \"" << m_platformBackendName << "\": " << problem );
        return false;
    }

    if ( OffscreenPlatformBackend != m_platformBackendName && !CreatePlatformWindow( title, videoSettings, params ) )
    {
        Shutdown();
        return false;
    }

    if ( !CreateOgreNextWindow( title, videoSettings ) )
    {
        Shutdown();
        return false;
    }

    // the render system has its shader languages once a window exists: the HLMS are registered from the data files of
    // the modules. Without them the window still works, for workspaces that need no shaders
    if ( !rootSetup.RegisterHlms() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The HLMS are not registered: workspaces that draw "
            "with them cannot be drawn" );
    }
    m_guiPassProvider = COgreNextGuiPassProvider::Acquire( Ogre::Root::getSingleton() );
    if ( GUCEF_NULL == m_guiPassProvider )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The GUI pass is not available: nothing is drawn by the GUI drivers in the window \"" << m_name << "\"" );
    }
    else
    if ( m_guiOverlayEnabled && m_guiOverlayWorkspace.Create( m_window->getTexture() ) )
    {
        m_overlayWorkspace = m_guiOverlayWorkspace.GetWorkspace();
    }
    if ( !HasStencil() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The depth buffer of the window \"" << m_name
            << "\" has no stencil bits: the GUI cannot clip with the stencil in it" );
    }

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: Made the OgreNext window \"" << m_name << "\" of "
        << m_window->getWidth() << " x " << m_window->getHeight() << " on the platform backend " << m_platformBackendName
        << " with " << rootSetup.GetActiveRenderer() );

    g_windowContexts.push_back( this );
    Ogre::Root::getSingleton().addFrameListener( this );
    m_frameListenerAdded = true;

    const UInt32 pulseInterval = COgreNextPlatformWindowSupport::GetPulseIntervalInMs( videoSettings.GetFrequency() );
    if ( m_platformWindow.IsNULL() && pulseInterval > 0 )
    {
        // without a platform window the window paces its own frames
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        pulseGenerator->RequestPeriodicPulses( this, pulseInterval );
        TEventCallback pulse( this, &COgreNextWindowContext::OnPulse );
        SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, pulse );
        m_pacingFrames = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::CreatePlatformWindow( const GUI::CString& title                ,
                                              const GUI::CVideoSettings& videoSettings ,
                                              const CORE::CValueList* params           )
{GUCEF_TRACE;

    m_platformBackend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_platformBackendName );
    if ( m_platformBackend.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The platform window backend \"" << m_platformBackendName
            << "\" is not there: load its window driver plugin first" );
        return false;
    }
    if ( !m_platformBackend->IsGraphicsApiSupported( GUI::CWindowManagerBackend::GraphicsApiNone ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The platform window backend \"" << m_platformBackendName
            << "\" cannot make windows without a graphics context (GraphicsApi None), which an OgreNext window needs" );
        return false;
    }

    // the window without a graphics context of its own: OgreNext makes the surface
    CORE::CValueList platformParams;
    if ( GUCEF_NULL != params )
        platformParams = *params;
    platformParams.Delete( PlatformBackendParameterName );
    platformParams.Delete( GuiOverlayParameterName );
    platformParams.Set( GUI::CWindowManagerBackend::GraphicsApiParameterName, GUI::CWindowManagerBackend::GraphicsApiNone );
    m_platformWindow = m_platformBackend->CreateWindowContext( title, videoSettings, &platformParams );
    if ( m_platformWindow.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The platform window backend \"" << m_platformBackendName << "\" made no window" );
        return false;
    }

    TEventCallback redraw( this, &COgreNextWindowContext::OnPlatformRedraw );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextRedrawEvent, redraw );
    TEventCallback size( this, &COgreNextWindowContext::OnPlatformSize );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextSizeEvent, size );
    TEventCallback activate( this, &COgreNextWindowContext::OnPlatformActivate );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextActivateEvent, activate );
    TEventCallback closeRequest( this, &COgreNextWindowContext::OnPlatformCloseRequest );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextCloseRequestEvent, closeRequest );
    TEventCallback surfaceLost( this, &COgreNextWindowContext::OnPlatformSurfaceLost );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextSurfaceLostEvent, surfaceLost );
    TEventCallback surfaceRestored( this, &COgreNextWindowContext::OnPlatformSurfaceRestored );
    SubscribeTo( m_platformWindow.GetPointerAlways(), GUI::CWindowContext::WindowContextSurfaceRestoredEvent, surfaceRestored );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::CreateOgreNextWindow( const GUI::CString& title                ,
                                              const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    Ogre::NameValuePairList miscParams;
    COgreNextPlatformWindowSupport::AddVideoSettingParams( videoSettings, title, miscParams );

    UInt32 width = videoSettings.GetResolutionWidthInPixels();
    UInt32 height = videoSettings.GetResolutionHeightInPixels();
    if ( !m_platformWindow.IsNULL() )
    {
        // the native handles of the platform window, as its properties give them
        CORE::CString problem;
        if ( !COgreNextPlatformWindowSupport::AddNativeWindowParams( m_platformBackendName, m_renderSystemKind, *m_platformWindow, m_x11Handles, miscParams, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: No OgreNext window can be made: " << problem );
            return false;
        }
        width = m_platformWindow->GetWidth();
        height = m_platformWindow->GetHeight();
    }
    else
    {
        COgreNextPlatformWindowSupport::AddOffscreenWindowParams( m_renderSystemKind, miscParams );
    }
    width = width > 0 ? width : 1;
    height = height > 0 ? height : 1;

    try
    {
        const Ogre::String name = ( title + " #" + CORE::UInt32ToString( m_id ) ).C_String();
        m_window = Ogre::Root::getSingleton().createRenderWindow( name, width, height, false, &miscParams );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: OgreNext made no window: " << e.getFullDescription() );
        m_window = GUCEF_NULL;
        return false;
    }
    if ( GUCEF_NULL == m_window )
        return false;

    // the texture of a window without a swap chain is not marked as specific to a window: every pass that draws to it with the explicit depth
    // pool would make a depth buffer of its own, which then lives as long as the window. The shared pool lets the passes use one.
    Ogre::TextureGpu* windowTexture = m_window->getTexture();
    const Ogre::TextureGpu* windowDepth = m_window->getDepthBuffer();
    if ( GUCEF_NULL != windowTexture && GUCEF_NULL != windowDepth && !windowTexture->isRenderWindowSpecific() )
        windowTexture->_setDepthBufferDefaults( Ogre::DepthBuffer::POOL_DEFAULT, false, windowDepth->getPixelFormat() );

    m_surfaceState.OnWindowCreated();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::Shutdown( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // only what was subscribed is unsubscribed: while the pulse generator delivers a pulse (a window made from a handler of the pulse) the request is
    // mailed to it, and a context that is taken apart before the mail is read is an observer that is gone when the mail is carried out
    if ( m_pacingFrames )
    {
        m_pacingFrames = false;
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        pulseGenerator->RequestStopOfPeriodicUpdates( this );
        UnsubscribeFrom( pulseGenerator.GetPointerAlways() );
    }

    GUCEF::vector< COgreNextWindowContext* >::iterator registered = std::find( g_windowContexts.begin(), g_windowContexts.end(), this );
    if ( registered != g_windowContexts.end() )
        g_windowContexts.erase( registered );

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( m_frameListenerAdded )
    {
        m_frameListenerAdded = false;
        if ( GUCEF_NULL != root )
            root->removeFrameListener( this );
    }

    ReleaseGuiOverlay();
    m_frameWorkspaces.clear();
    m_overlayWorkspace = GUCEF_NULL;
    m_captureTarget = GUCEF_NULL;
    DestroyOverlayCaptureTexture();

    if ( GUCEF_NULL != m_window )
    {
        Ogre::RenderSystem* renderSystem = GUCEF_NULL != root ? root->getRenderSystem() : GUCEF_NULL;
        if ( GUCEF_NULL != renderSystem )
        {
            try
            {
                renderSystem->destroyRenderWindow( m_window );
                // the context of a destroyed window releases the thread-current context of the thread, which is the one of
                // the render system when the destroyed window was not the one it drew in last: the render system makes its own current again
                renderSystem->postExtraThreadsStarted();
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: OgreNext could not destroy the window: " << e.getFullDescription() );
            }
        }
        m_window = GUCEF_NULL;
        m_surfaceState.OnWindowDestroyed();
    }

    if ( !m_platformWindow.IsNULL() )
    {
        UnsubscribeFrom( m_platformWindow.GetPointerAlways() );
        if ( !m_platformBackend.IsNULL() )
            m_platformBackend->DestroyWindowContext( m_platformWindow );
    }
    m_platformWindow.Unlink();
    m_platformBackend.Unlink();
    m_x11Handles.display = GUCEF_NULL;
    m_x11Handles.window = 0;
    m_frameCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::ApplyVideoSettings( const GUI::CVideoSettings& videoSettings )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == m_window )
        return false;
    bool success = true;
    if ( !m_platformWindow.IsNULL() )
        success = m_platformBackend->ApplyVideoSettings( m_platformWindow, videoSettings );
    else
    if ( COgreNextPlatformWindowSupport::CanResizeOffscreenWindow( m_renderSystemKind ) )
    {
        m_window->requestResolution( videoSettings.GetResolutionWidthInPixels(), videoSettings.GetResolutionHeightInPixels() );
        m_window->windowMovedOrResized();
    }
    else
    if ( videoSettings.GetResolutionWidthInPixels() != m_window->getWidth() || videoSettings.GetResolutionHeightInPixels() != m_window->getHeight() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The render system of the window \"" << m_name
            << "\" cannot change the size of a window without a platform window: it stays " << m_window->getWidth() << " x " << m_window->getHeight() );
        success = false;
    }
    m_window->setVSync( videoSettings.GetVSyncState(), 1 );
    if ( videoSettings.GetAntiAliasingFactor() != m_videoSettings.GetAntiAliasingFactor() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The anti aliasing of a window is chosen when it is made, "
            "the new factor applies to windows made from now on" );
    }
    if ( m_platformWindow.IsNULL() && videoSettings.GetFrequency() != m_videoSettings.GetFrequency() && m_pacingFrames )
    {
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        pulseGenerator->RequestStopOfPeriodicUpdates( this );
        const UInt32 pulseInterval = COgreNextPlatformWindowSupport::GetPulseIntervalInMs( videoSettings.GetFrequency() );
        if ( pulseInterval > 0 )
            pulseGenerator->RequestPeriodicPulses( this, pulseInterval );
    }
    m_videoSettings = videoSettings;
    return success;
}

/*-------------------------------------------------------------------------*/

GUI::CVideoSettings
COgreNextWindowContext::GetVideoSettings( void ) const
{GUCEF_TRACE;

    GUI::CVideoSettings settings( m_videoSettings );
    if ( GUCEF_NULL != m_window )
    {
        settings.SetResolution( GetWidth(), GetHeight(), m_videoSettings.GetResolutionDepthInBits() );
        settings.SetVSyncState( m_window->getVSync() );
        settings.SetAntiAliasingFactor( m_window->getSampleDescription().getColourSamples() );
    }
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::IsFinalTargetOfWindow( const Ogre::CompositorWorkspace* workspace ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_window && GUCEF_NULL != workspace && workspace->getFinalTarget() == m_window->getTexture();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::IsTrackedByAnyWindow( const Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    for ( size_t i=0; i<g_windowContexts.size(); ++i )
    {
        const COgreNextWindowContext* context = g_windowContexts[ i ];
        if ( context->m_overlayWorkspace == workspace )
            return true;
        for ( size_t n=0; n<context->m_frameWorkspaces.size(); ++n )
            if ( context->m_frameWorkspaces[ n ].workspace == workspace )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::AddFrameWorkspace( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == workspace || GUCEF_NULL == m_window )
        return;
    const bool updatedOnce = !IsFinalTargetOfWindow( workspace );
    for ( size_t i=0; i<m_frameWorkspaces.size(); ++i )
    {
        if ( m_frameWorkspaces[ i ].workspace == workspace )
        {
            // marked again: an update in the next frame is asked for again
            m_frameWorkspaces[ i ].updatedOnce = updatedOnce;
            return;
        }
    }
    CFrameWorkspaceEntry entry;
    entry.workspace = workspace;
    entry.updatedOnce = updatedOnce;
    m_frameWorkspaces.push_back( entry );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::RemoveFrameWorkspace( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    for ( TFrameWorkspaceVector::iterator i=m_frameWorkspaces.begin(); i!=m_frameWorkspaces.end(); ++i )
    {
        if ( (*i).workspace == workspace )
        {
            m_frameWorkspaces.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

COgreNextWindowContext*
COgreNextWindowContext::GetWindowInFrame( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<g_windowContexts.size(); ++i )
    {
        if ( g_windowContexts[ i ]->m_inFrame )
            return g_windowContexts[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::RemoveFrameWorkspaceFromAllWindows( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    for ( size_t i=0; i<g_windowContexts.size(); ++i )
        g_windowContexts[ i ]->RemoveFrameWorkspace( workspace );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWindowContext::GetFrameWorkspaceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_frameWorkspaces.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::SetOverlayWorkspace( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( workspace != m_guiOverlayWorkspace.GetWorkspace() )
        m_guiOverlayWorkspace.Destroy();
    m_overlayWorkspace = workspace;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorWorkspace*
COgreNextWindowContext::GetOverlayWorkspace( void ) const
{GUCEF_TRACE;

    return m_overlayWorkspace;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::SetGuiOverlayEnabled( bool enabled )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    m_guiOverlayEnabled = enabled;
    if ( GUCEF_NULL == m_window || GUCEF_NULL == m_guiPassProvider )
        return;

    if ( enabled )
    {
        if ( GUCEF_NULL == m_guiOverlayWorkspace.GetWorkspace() && m_guiOverlayWorkspace.Create( m_window->getTexture() ) )
            m_overlayWorkspace = m_guiOverlayWorkspace.GetWorkspace();
    }
    else
    {
        if ( m_overlayWorkspace == m_guiOverlayWorkspace.GetWorkspace() )
            m_overlayWorkspace = GUCEF_NULL;
        m_guiOverlayWorkspace.Destroy();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::IsGuiOverlayEnabled( void ) const
{GUCEF_TRACE;

    return m_guiOverlayEnabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::RegisterOverlay( CIOgreNextWindowOverlay* overlay )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_window || GUCEF_NULL == m_guiPassProvider || GUCEF_NULL == overlay )
        return false;
    m_guiPassProvider->RegisterOverlay( m_window->getTexture(), overlay );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::UnregisterOverlay( CIOgreNextWindowOverlay* overlay )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_guiPassProvider )
        m_guiPassProvider->UnregisterOverlay( overlay );
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassProvider*
COgreNextWindowContext::GetGuiPassProvider( void ) const
{GUCEF_TRACE;

    return m_guiPassProvider;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::ReleaseGuiOverlay( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_guiPassProvider )
        return;
    if ( GUCEF_NULL != m_window )
        m_guiPassProvider->UnregisterOverlaysOfTarget( m_window->getTexture() );
    m_guiOverlayWorkspace.Destroy();
    m_guiPassProvider = GUCEF_NULL;
    COgreNextGuiPassProvider::Release();
    m_providerReplacedLogged = false;
    m_guiOverlayDrawn = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::HasApplicationWorkspaceOnWindow( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_frameWorkspaces.size(); ++i )
    {
        if ( IsFinalTargetOfWindow( m_frameWorkspaces[ i ].workspace ) && m_frameWorkspaces[ i ].workspace->getEnabled() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::PrepareGuiOverlay( void )
{GUCEF_TRACE;

    m_guiOverlayDrawn = false;
    if ( GUCEF_NULL == m_window )
        return;

    bool providerOk = true;
    if ( GUCEF_NULL != m_guiPassProvider )
    {
        providerOk = m_guiPassProvider->IsInstalled();
        if ( !providerOk )
        {
            if ( !m_providerReplacedLogged )
            {
                m_providerReplacedLogged = true;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The compositor pass provider of the GUI was replaced by one of the "
                    "application: no GUI is drawn in the window \"" << m_name << "\". The application chains its provider with "
                    "COgreNextGuiPassProvider::SetChained()" );
            }
        }
        else
        {
            m_providerReplacedLogged = false;
        }
    }

    // the overlay workspace of the context goes behind the workspaces that were added after it, and clears the picture
    // when the application has none for this window
    if ( GUCEF_NULL != m_overlayWorkspace && m_overlayWorkspace == m_guiOverlayWorkspace.GetWorkspace() )
    {
        m_guiOverlayWorkspace.KeepLast();
        m_overlayWorkspace = m_guiOverlayWorkspace.GetWorkspace();
        m_guiOverlayWorkspace.SetClearsPicture( !HasApplicationWorkspaceOnWindow() );
    }

    // a window with a GUI pass in a workspace of the application is drawn by that pass
    m_guiOverlayDrawn = GUCEF_NULL != m_overlayWorkspace && providerOk &&
                        ( GUCEF_NULL == m_guiPassProvider || !m_guiPassProvider->HasExternalPass( m_window->getTexture() ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::SetWorkspacesForFrame( TSavedFlagVector& saved, TSceneManagerVector& sceneManagers )
{GUCEF_TRACE;

    CSavedWorkspaceFlag flag;

    // the workspaces of the other windows do not update in the frame of this one
    for ( size_t c=0; c<g_windowContexts.size(); ++c )
    {
        const COgreNextWindowContext* other = g_windowContexts[ c ];
        if ( other == this )
            continue;
        for ( size_t n=0; n<=other->m_frameWorkspaces.size(); ++n )
        {
            Ogre::CompositorWorkspace* workspace = n < other->m_frameWorkspaces.size() ? other->m_frameWorkspaces[ n ].workspace : other->m_overlayWorkspace;
            if ( GUCEF_NULL == workspace || !workspace->getEnabled() )
                continue;
            flag.workspace = workspace;
            flag.enabled = true;
            saved.push_back( flag );
            workspace->setEnabled( false );
        }
    }

    // the workspaces of this window: the ones that were marked for this frame are enabled, the others follow their own flag
    for ( size_t n=0; n<=m_frameWorkspaces.size(); ++n )
    {
        const bool isOverlay = n == m_frameWorkspaces.size();
        Ogre::CompositorWorkspace* workspace = isOverlay ? m_overlayWorkspace : m_frameWorkspaces[ n ].workspace;
        if ( GUCEF_NULL == workspace )
            continue;
        if ( isOverlay || m_frameWorkspaces[ n ].updatedOnce )
        {
            flag.workspace = workspace;
            flag.enabled = workspace->getEnabled();
            saved.push_back( flag );
            workspace->setEnabled( !isOverlay || m_guiOverlayDrawn );
        }
        if ( workspace->getEnabled() && std::find( sceneManagers.begin(), sceneManagers.end(), workspace->getSceneManager() ) == sceneManagers.end() )
            sceneManagers.push_back( workspace->getSceneManager() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::RestoreWorkspaces( const TSavedFlagVector& saved )
{GUCEF_TRACE;

    // last saved first: a workspace that two windows hold has its flag from before the first change at the end
    for ( size_t i=saved.size(); i>0; --i )
    {
        // a workspace that was taken out of the compositor by a listener of the frame is not touched
        if ( IsTrackedByAnyWindow( saved[ i-1 ].workspace ) )
            saved[ i-1 ].workspace->setEnabled( saved[ i-1 ].enabled );
    }

    for ( TFrameWorkspaceVector::iterator i=m_frameWorkspaces.begin(); i!=m_frameWorkspaces.end(); )
    {
        if ( (*i).updatedOnce )
            i = m_frameWorkspaces.erase( i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::RenderFrame( IMAGE::TPixelMapPtr* capture )
{GUCEF_TRACE;

    // step 0 of the frame: the line lock and the thread-current context of the line
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == m_window || m_inFrame || !m_surfaceState.CanDraw() )
        return false;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;

    m_inFrame = true;
    bool success = true;
    bool windowCaptured = false;
    TSavedFlagVector savedFlags;
    TSceneManagerVector sceneManagers;
    try
    {
        // the frame listeners of the application; the frame is skipped when one of them or the render system says so
        if ( !root->_fireFrameStarted() )
        {
            m_inFrame = false;
            return false;
        }

        // the GUI contexts of the window update and prepare
        NotifyObservers( WindowContextRedrawEvent );

        if ( GUCEF_NULL != m_window )
        {
            PrepareGuiOverlay();
            SetWorkspacesForFrame( savedFlags, sceneManagers );
            for ( size_t i=0; i<sceneManagers.size(); ++i )
                sceneManagers[ i ]->updateSceneGraph();

            if ( GUCEF_NULL != capture )
            {
                m_window->setWantsToDownload( true );
                // Metal has the texture of the window only while a frame is drawn: whether it can be read is known behind the drawing
                windowCaptured = COgreNextPlatformWindowSupport::RENDERSYSTEMKIND_METAL == m_renderSystemKind || m_window->canDownloadData();
                m_captureTarget = windowCaptured ? capture : GUCEF_NULL;
                m_captureSucceeded = false;
                if ( windowCaptured && GUCEF_NULL != m_guiPassProvider )
                    m_guiPassProvider->SetCaptureTarget( m_window->getTexture() );
            }

            // the compositor, the capture in the frame listener, the swap and the end of the update
            success = root->_updateAllRenderTargets();

            if ( GUCEF_NULL != capture )
            {
                m_captureTarget = GUCEF_NULL;
                if ( GUCEF_NULL != m_guiPassProvider )
                    m_guiPassProvider->SetCaptureTarget( GUCEF_NULL );
                m_window->setWantsToDownload( false );
                success = success && windowCaptured && m_captureSucceeded;
            }

            for ( size_t i=0; i<sceneManagers.size(); ++i )
                sceneManagers[ i ]->clearFrameData();
        }
        else
        {
            success = false;
        }

        root->_fireFrameEnded();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The frame failed: " << e.getFullDescription() );
        success = false;
        m_captureTarget = GUCEF_NULL;
        if ( GUCEF_NULL != m_guiPassProvider )
            m_guiPassProvider->SetCaptureTarget( GUCEF_NULL );
    }
    RestoreWorkspaces( savedFlags );
    ++m_frameCount;
    m_inFrame = false;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::frameRenderingQueued( const Ogre::FrameEvent& evt )
{GUCEF_TRACE;

    if ( m_inFrame && GUCEF_NULL != m_captureTarget && GUCEF_NULL != m_window && m_window->canDownloadData() )
        m_captureSucceeded = ReadTexture( m_window->getTexture(), *m_captureTarget );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::ReadTexture( Ogre::TextureGpu* texture, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    try
    {
        Ogre::Image2 image;
        image.convertFromTexture( texture, 0, 0 );
        const UInt32 width = image.getWidth();
        const UInt32 height = image.getHeight();
        if ( 0 == width || 0 == height )
            return false;

        if ( pixels.IsNULL() || pixels->GetWidthInPixels() != width || pixels->GetHeightInPixels() != height ||
             IMAGE::PSF_RGBA != pixels->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != pixels->GetPixelComponentDataType() )
        {
            pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        }

        // the bytes R, G, B, A in memory, as the pixel map has them, in the colour space the texture has
        const Ogre::PixelFormatGpu sourceFormat = image.getPixelFormat();
        const Ogre::PixelFormatGpu destinationFormat = Ogre::PixelFormatGpuUtils::isSRgb( sourceFormat ) ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RGBA8_UNORM;
        Ogre::TextureBox source = image.getData( 0 );
        Ogre::TextureBox destination( width, height, 1, 1, 4, width * 4, (size_t) width * height * 4 );
        destination.data = pixels->GetDataPtr();
        Ogre::PixelFormatGpuUtils::bulkPixelConversion( source, sourceFormat, destination, destinationFormat, false );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The picture could not be read back: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::PrepareOverlayCaptureTexture( Ogre::RenderSystem& renderSystem, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_overlayCaptureTexture && m_overlayCaptureTexture->getWidth() == width && m_overlayCaptureTexture->getHeight() == height )
        return true;
    DestroyOverlayCaptureTexture();

    // the colours of the picture are those of the window: sRGB when its texture is
    Ogre::TextureGpuManager* textureManager = renderSystem.getTextureGpuManager();
    m_overlayCaptureTexture = textureManager->createTexture( ( CORE::CString( "GucefOgreNextWindow/Capture/" ) + CORE::ToString( m_id ) ).C_String() ,
                                                             Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_overlayCaptureTexture->setResolution( width, height );
    m_overlayCaptureTexture->setNumMipmaps( 1 );
    m_overlayCaptureTexture->setPixelFormat( Ogre::PixelFormatGpuUtils::isSRgb( m_window->getTexture()->getPixelFormat() ) ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RGBA8_UNORM );
    // the GUI clips with the stencil: the depth format of the window when it has stencil bits
    const Ogre::TextureGpu* windowDepth = m_window->getDepthBuffer();
    m_overlayCaptureTexture->_setDepthBufferDefaults( Ogre::DepthBuffer::POOL_DEFAULT, false,
        GUCEF_NULL != windowDepth && Ogre::PixelFormatGpuUtils::isStencil( windowDepth->getPixelFormat() ) ? windowDepth->getPixelFormat() : Ogre::DepthBuffer::DefaultDepthBufferFormat );
    m_overlayCaptureTexture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::DestroyOverlayCaptureTexture( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != m_overlayCaptureTexture && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
        root->getRenderSystem()->getTextureGpuManager()->destroyTexture( m_overlayCaptureTexture );
    m_overlayCaptureTexture = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWindowContext::CaptureOverlay( CIOgreNextWindowOverlay& overlay ,
                                        UInt32 width                     ,
                                        UInt32 height                    ,
                                        bool opaque                      ,
                                        IMAGE::TPixelMapPtr& pixels      )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == m_window || GUCEF_NULL != GetWindowInFrame() || GUCEF_NULL == m_guiPassProvider || !m_guiPassProvider->IsInstalled() ||
         GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || 0 == width || 0 == height )
        return false;

    Ogre::RenderSystem* renderSystem = root->getRenderSystem();
    COgreNextGuiOverlayWorkspace captureWorkspace;
    bool success = false;
    try
    {
        if ( PrepareOverlayCaptureTexture( *renderSystem, width, height ) && captureWorkspace.Create( m_overlayCaptureTexture ) )
        {
            captureWorkspace.SetClearsPicture( true );
            captureWorkspace.SetClearsToTransparent( !opaque );
            // it is updated here and not by the frames of a window
            captureWorkspace.GetWorkspace()->setEnabled( false );
            m_guiPassProvider->SetSoleOverlay( m_overlayCaptureTexture, &overlay );
            m_guiPassProvider->SetCaptureTarget( m_overlayCaptureTexture );

            renderSystem->_beginFrameOnce();
            captureWorkspace.GetWorkspace()->_beginUpdate( true );
            captureWorkspace.GetWorkspace()->_update();
            captureWorkspace.GetWorkspace()->_endUpdate( true );
            renderSystem->_update();
            renderSystem->_endFrameOnce();
            success = true;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The overlay could not be captured: " << e.getFullDescription() );
    }
    m_guiPassProvider->SetSoleOverlay( GUCEF_NULL, GUCEF_NULL );
    m_guiPassProvider->SetCaptureTarget( GUCEF_NULL );
    captureWorkspace.Destroy();
    return success && ReadTexture( m_overlayCaptureTexture, pixels );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformRedraw( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Float64 nowInMs = (Float64) MT::PrecisionTickCount() * 1000.0 / (Float64) MT::PrecisionTimerResolution();
    if ( COgreNextPlatformWindowSupport::IsFrameDue( m_videoSettings.GetFrequency(), nowInMs, m_nextFrameInMs ) )
        RenderFrame( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RenderFrame( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformSize( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL != m_window && !m_platformWindow.IsNULL() && m_surfaceState.CanDraw() )
    {
        if ( COgreNextPlatformWindowSupport::RESIZEMETHOD_FROM_NATIVE == COgreNextPlatformWindowSupport::GetResizeMethod( m_platformBackendName, m_renderSystemKind ) )
        {
            // OgreNext reads the size of the native window it was given
            m_window->windowMovedOrResized();
        }
        else
        {
            const UInt32 width = m_platformWindow->GetWidth();
            const UInt32 height = m_platformWindow->GetHeight();
            if ( width > 0 && height > 0 )
            {
                // the window learns its new size from the native window when it asks it to resize
                m_window->requestResolution( width, height );
                m_window->windowMovedOrResized();
            }
        }
    }
    NotifyObservers( WindowContextSizeEvent );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformSurfaceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( COgreNextSurfaceState::SURFACEACTION_RELEASE_SURFACE != m_surfaceState.OnSurfaceLost() )
        return;
    if ( !COgreNextPlatformWindowSupport::CanLoseSurface( m_platformBackendName ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The platform window of backend " << m_platformBackendName
            << " lost its surface, which OgreNext cannot be told on this platform: nothing is drawn until it comes back" );
        return;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: The native surface of \"" << m_name << "\" is gone, no frames are drawn until it comes back" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformSurfaceRestored( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_platformWindow.IsNULL() )
        return;
    void* nativeWindow = CORE::StringToPointer( m_platformWindow->GetProperty( "WINDOW" ) );
    if ( COgreNextSurfaceState::SURFACEACTION_ADOPT_SURFACE != m_surfaceState.OnSurfaceRestored( GUCEF_NULL != nativeWindow ) )
        return;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWindowContext: \"" << m_name << "\" has a native surface again" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformActivate( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( WindowContextActivateEvent, eventData );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWindowContext::OnPlatformCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( WindowContextCloseRequestEvent, eventData );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
