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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreFrameListener.h>

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#include "gucefGUI_CWindowManagerBackend.h"
#define GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#endif /* GUCEF_GUI_CWINDOWMANAGERBACKEND_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H
#include "guidriverOgreNext_COgreNextSurfaceState.h"
#define GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#include "guidriverOgreNext_COgreNextPlatformWindowSupport.h"
#define GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTPLATFORMWINDOWSUPPORT_H ? */

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H
#include "guidriverOgreNext_COgreNextGuiOverlayWorkspace.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H ? */

#include "OgrePrerequisites.h"   /* forward declares Ogre::Root, which lives in a build dependent namespace of OgreNext */

namespace Ogre { class Window; class CompositorWorkspace; class SceneManager; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

class COgreNextGuiPassProvider;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A window of the window backend "OgreNext": an OgreNext window on a window of a platform window backend, or an
 *  OgreNext window of its own without a platform window (platform backend Offscreen).
 *
 *  The platform window is made with the window parameter GraphicsApi=None, so it has no graphics context, and the
 *  OgreNext window is made from its native handles (COgreNextPlatformWindowSupport). Size, close requests, activation,
 *  the cursor and the properties of the platform window are passed on. The platform backend is the window parameter
 *  "PlatformBackend", by default the one of the build platform. An offscreen GL3Plus window needs the headless EGL
 *  interface of the render system, which is chosen before the Root initialises: the window sets it when it is the one
 *  that makes the Root initialise, and the OgreNext line of a process that has windows of this kind makes no GLX windows.
 *
 *  Frames are paced by the platform window (by the pulse generator for a window without one). On each redraw the
 *  window draws one frame in this order:
 *  0. the OgreNext line lock is taken and the line becomes the owner of the thread-current context
 *     (COgreNextRenderContextScope);
 *  1. Root::_fireFrameStarted(): the frame listeners of the application; the frame is skipped when it returns false;
 *  2. its own WindowContextRedrawEvent: the GUI contexts of the window update and prepare their frame;
 *  3. SceneManager::updateSceneGraph() for each scene manager of a workspace that is updated in this frame;
 *  4. the workspaces of this window are enabled and the workspaces of the other windows of the line are disabled for
 *     the frame, then Root::_updateAllRenderTargets() runs the compositor, Root::_fireFrameRenderingQueued(), the swap
 *     of the final targets, the lod events and the clean up of the depth buffers; the enabled flags are restored;
 *  5. SceneManager::clearFrameData() for the scene managers of 3;
 *  6. Root::_fireFrameEnded(); the line lock is released after it.
 *  Applications do not call Root::renderOneFrame() or Root::startRendering().
 *
 *  Workspaces. The workspaces that render to the window texture are given to the context with AddFrameWorkspace()
 *  and are updated with every frame of this window, when their own enabled flag is set; the context disables them in
 *  the frames of the other windows. A workspace given to the context whose final target is another texture is updated
 *  once, in the next frame of this window. A workspace the context does not know is updated whenever Root updates the
 *  compositor, in the frames of every window. Workspaces whose final target is the window texture are removed by their
 *  owner before the window goes.
 *
 *  The GUI. The window has an overlay workspace (COgreNextGuiOverlayWorkspace) that draws the overlays registered with
 *  RegisterOverlay() in a GUI pass (COgreNextGuiPassProvider). It is enabled in every frame of this window and is the
 *  last workspace of the compositor: when the number of workspaces changed since the last frame, it is made again
 *  behind the new ones. A window that has no workspace given to the context is cleared to opaque black before the GUI
 *  draws. An application that puts a GUI pass into a workspace of its own (COgreNextGuiPassProvider::AddGuiPass())
 *  gets no overlay workspace drawn for that window. When the compositor pass provider of the GUI is not the one of the
 *  compositor manager any more, an error is logged and no GUI is drawn. The window parameter "GuiOverlay" with the
 *  value 0 or false, and SetGuiOverlayEnabled(), turn the overlay workspace off; the GUI pass stays installed.
 *
 *  Capture. RenderFrame() with a pixel map reads the window texture in Root::_fireFrameRenderingQueued(), before the
 *  swap, rows from the top, RGBA. CaptureOverlay() draws one overlay alone into a render texture, outside of a frame.
 *
 *  The window reports the property GRAPHICS_API "OgreNext" and offers no GL properties, so GUI drivers for OpenGL do
 *  not draw in it.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextWindowContext : public GUI::CWindowContext       ,
                                                            private Ogre::FrameListener
{
    public:

    static const CORE::CString ClassTypeName;                   /**< what GetClassTypeName() gives, to recognise the windows of this backend */
    static const CORE::CString PlatformBackendParameterName;    /**< "PlatformBackend" */
    static const CORE::CString OffscreenPlatformBackend;        /**< "Offscreen" */
    static const CORE::CString GraphicsApiName;                 /**< "OgreNext": the GRAPHICS_API property of the windows */
    static const CORE::CString GuiOverlayParameterName;         /**< "GuiOverlay": 0 or false makes the window without an overlay workspace */

    COgreNextWindowContext( void );

    virtual ~COgreNextWindowContext();

    /**
     *  Makes the platform window and the OgreNext window. The Root is the one of pluginglueOGRENEXT, initialised here
     *  with the render system of the video settings (or of its configuration) when it is not initialised yet.
     *  'params' may hold "PlatformBackend" and the parameters of the platform backend. The video settings give the
     *  size, vsync, the frequency of the frames of a window without a platform window, and the anti aliasing.
     *  False, with the reason in the log, when the platform backend or the render system cannot serve the window
     */
    bool Initialize( const GUI::CString& title                ,
                     const GUI::CVideoSettings& videoSettings ,
                     const CORE::CValueList* params           );

    /** Destroys the OgreNext window and the platform window */
    void Shutdown( void );

    /** The OgreNext window, NULL before Initialize() and after Shutdown() */
    Ogre::Window* GetOgreNextWindow( void ) const;

    /** The Root the window belongs to */
    Ogre::Root* GetOgreNextRoot( void ) const;

    /** The window of the platform backend, NULL for an offscreen window */
    GUI::TWindowContextPtr GetPlatformWindowContext( void ) const;

    /** "XWinGL", "Offscreen", ... */
    const CORE::CString& GetPlatformBackendName( void ) const;

    /** The render system of the window */
    COgreNextPlatformWindowSupport::ERenderSystemKind GetRenderSystemKind( void ) const;

    /** Full screen and size through the platform window, vsync through the OgreNext window */
    bool ApplyVideoSettings( const GUI::CVideoSettings& videoSettings );

    /** The video settings the window has now: size, vsync and anti aliasing as OgreNext reports them */
    GUI::CVideoSettings GetVideoSettings( void ) const;

    /**
     *  The workspace is updated with the frames of this window: every frame when its final target is the texture of the
     *  window, once in the next frame otherwise. A workspace that is given again is not added twice. The workspace
     *  is to be taken out with RemoveFrameWorkspace() before the owner removes it
     */
    void AddFrameWorkspace( Ogre::CompositorWorkspace* workspace );

    void RemoveFrameWorkspace( Ogre::CompositorWorkspace* workspace );

    /** The number of workspaces that the context holds, not counting the overlay workspace */
    UInt32 GetFrameWorkspaceCount( void ) const;

    /** The window whose frame is under way, NULL when none is: for a frame listener that hands workspaces to that frame */
    static COgreNextWindowContext* GetWindowInFrame( void );

    /** RemoveFrameWorkspace() on every window, for the owner of a workspace that it is about to remove */
    static void RemoveFrameWorkspaceFromAllWindows( Ogre::CompositorWorkspace* workspace );

    /**
     *  Replaces the overlay workspace of the window by one of the application: enabled in every frame, NULL for none.
     *  The workspace of the context is removed. The workspace of the application is not removed by the context and is
     *  to be added after all others by the application. SetGuiOverlayEnabled( true ) brings the workspace of the
     *  context back
     */
    void SetOverlayWorkspace( Ogre::CompositorWorkspace* workspace );

    Ogre::CompositorWorkspace* GetOverlayWorkspace( void ) const;

    /** Whether the window draws the overlay workspace of the context. On unless the window parameter "GuiOverlay" says otherwise */
    void SetGuiOverlayEnabled( bool enabled );

    bool IsGuiOverlayEnabled( void ) const;

    /** Adds an overlay that draws in the GUI pass of the window. False without a window. The overlay is not owned */
    bool RegisterOverlay( CIOgreNextWindowOverlay* overlay );

    void UnregisterOverlay( CIOgreNextWindowOverlay* overlay );

    /** The provider of the GUI pass, NULL before Initialize() and after Shutdown() */
    COgreNextGuiPassProvider* GetGuiPassProvider( void ) const;

    /**
     *  Draws a frame now, as a redraw of the platform window does. With 'capture' the picture of the window is read
     *  back before it is presented (RGBA, rows from the top). False when there is no window, the frame is skipped (a
     *  listener of the application returned false, the surface is lost), the frame is under way or reading failed
     */
    bool RenderFrame( IMAGE::TPixelMapPtr* capture = GUCEF_NULL );

    /**
     *  Draws the overlay alone into a render texture of the size given and reads it back (RGBA, rows from the top),
     *  without a frame of the window: nothing is presented and no frame listener is called. The texture starts as opaque
     *  black when 'opaque', else as transparent black, and is kept for the next capture of the same size. The overlay
     *  need not be registered. False when there is no window, a frame is under way or reading failed
     */
    bool CaptureOverlay( CIOgreNextWindowOverlay& overlay ,
                         UInt32 width                     ,
                         UInt32 height                    ,
                         bool opaque                      ,
                         IMAGE::TPixelMapPtr& pixels      );

    /** The number of frames drawn since Initialize() */
    UInt64 GetFrameCount( void ) const;

    /** Whether the window has its native surface, and how often it was lost and adopted again */
    const COgreNextSurfaceState& GetSurfaceState( void ) const;

    /** Whether the depth buffer of the window has stencil bits, which the GUI drawing needs */
    bool HasStencil( void ) const;

    virtual void SetGuiContext( GUI::TGuiContextPtr& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::TGuiContextPtr GetGuiContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::UInt32 GetID( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  GRAPHICS_API is "OgreNext", GL_* properties are empty, "OgreNext::Window" is the pointer of the OgreNext window,
     *  "OgreNext::SceneManager" the scene manager of the first workspace of the window (NULL while there is none),
     *  RENDERER is the renderer the window draws with ("Vulkan", "OpenGL", ...), PLATFORM_BACKEND the platform backend;
     *  everything else is the platform window's (WINDOW, DISPLAY, ...)
     */
    virtual GUI::CString GetProperty( const GUI::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetSystemCursorVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The platform window shows the shape, the OgreNext window is only drawn into it */
    virtual bool SetSystemCursorShape( GUI::TCursorShape shape ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< COgreNextWindowContext > TEventCallback;

    /** One workspace of the window: whether it is updated once or in every frame is decided by its final target */
    class CFrameWorkspaceEntry
    {
        public:

        CFrameWorkspaceEntry( void ) : workspace( GUCEF_NULL ), updatedOnce( false ) {}

        Ogre::CompositorWorkspace* workspace;
        bool updatedOnce;
    };
    typedef GUCEF::vector< CFrameWorkspaceEntry > TFrameWorkspaceVector;

    /** A workspace and the enabled flag it had before the frame changed it */
    class CSavedWorkspaceFlag
    {
        public:

        CSavedWorkspaceFlag( void ) : workspace( GUCEF_NULL ), enabled( false ) {}

        Ogre::CompositorWorkspace* workspace;
        bool enabled;
    };
    typedef GUCEF::vector< CSavedWorkspaceFlag > TSavedFlagVector;

    typedef GUCEF::vector< Ogre::SceneManager* > TSceneManagerVector;

    void OnPlatformRedraw( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlatformSize( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlatformActivate( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlatformCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlatformSurfaceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlatformSurfaceRestored( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Reads the window texture when a capture is asked for in this frame */
    virtual bool frameRenderingQueued( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    bool CreatePlatformWindow( const GUI::CString& title, const GUI::CVideoSettings& videoSettings, const CORE::CValueList* params );
    bool CreateOgreNextWindow( const GUI::CString& title, const GUI::CVideoSettings& videoSettings );
    bool PrepareRoot( const GUI::CVideoSettings& videoSettings, CORE::CString& problem );
    bool IsFinalTargetOfWindow( const Ogre::CompositorWorkspace* workspace ) const;
    static bool IsTrackedByAnyWindow( const Ogre::CompositorWorkspace* workspace );
    void SetWorkspacesForFrame( TSavedFlagVector& saved, TSceneManagerVector& sceneManagers );
    void RestoreWorkspaces( const TSavedFlagVector& saved );
    bool ReadTexture( Ogre::TextureGpu* texture, IMAGE::TPixelMapPtr& pixels );
    bool PrepareOverlayCaptureTexture( Ogre::RenderSystem& renderSystem, UInt32 width, UInt32 height );
    void DestroyOverlayCaptureTexture( void );
    bool HasApplicationWorkspaceOnWindow( void ) const;
    void PrepareGuiOverlay( void );
    void ReleaseGuiOverlay( void );

    COgreNextWindowContext( const COgreNextWindowContext& src );            /**< not implemented */
    COgreNextWindowContext& operator=( const COgreNextWindowContext& src ); /**< not implemented */

    private:

    GUI::TGuiContextPtr m_guiContext;
    GUI::UInt32 m_id;
    GUI::CString m_name;
    CORE::CString m_platformBackendName;
    GUI::TWindowManagerBackendPtr m_platformBackend;
    GUI::TWindowContextPtr m_platformWindow;
    Ogre::Window* m_window;
    COgreNextPlatformWindowSupport::ERenderSystemKind m_renderSystemKind;
    SOgreNextX11WindowHandles m_x11Handles;     /**< what the Vulkan window of OgreNext reads on XWinGL; alive as long as the window */
    TFrameWorkspaceVector m_frameWorkspaces;
    Ogre::CompositorWorkspace* m_overlayWorkspace;
    COgreNextGuiOverlayWorkspace m_guiOverlayWorkspace;     /**< the overlay workspace the context made, when m_overlayWorkspace is it */
    COgreNextGuiPassProvider* m_guiPassProvider;
    bool m_guiOverlayEnabled;
    bool m_guiOverlayDrawn;         /**< whether the overlay workspace is updated in the frame that is prepared */
    bool m_providerReplacedLogged;
    IMAGE::TPixelMapPtr* m_captureTarget;       /**< set during a frame with a capture */
    bool m_captureSucceeded;
    Ogre::TextureGpu* m_overlayCaptureTexture;  /**< what CaptureOverlay() draws into, NULL until the first capture */
    UInt64 m_frameCount;
    bool m_inFrame;
    bool m_pacingFrames;            /**< subscribed to the pulse generator to pace the frames of a window without a platform window */
    Float64 m_nextFrameInMs;        /**< when a window on a platform window draws again, see COgreNextPlatformWindowSupport::IsFrameDue() */
    bool m_frameListenerAdded;
    GUI::CVideoSettings m_videoSettings;
    COgreNextSurfaceState m_surfaceState;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< COgreNextWindowContext, MT::CMutex > TOgreNextWindowContextPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */
