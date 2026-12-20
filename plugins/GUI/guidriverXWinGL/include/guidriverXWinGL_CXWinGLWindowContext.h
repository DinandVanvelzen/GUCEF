/*
 *  guidriverXWinGL: module implementing GL based window management for X11
 *  Copyright (C) 2002 - 2011.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUIDRIVERXWINGL_CXWINGLWINDOWCONTEXT_H
#define GUIDRIVERXWINGL_CXWINGLWINDOWCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CX11WINDOW_H
#include "gucefCORE_CX11Window.h"
#define GUCEF_CORE_CX11WINDOW_H
#endif /* GUCEF_CORE_CX11WINDOW_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CX11EVENTDISPATCHER_H
#include "gucefCORE_CX11EventDispatcher.h"
#define GUCEF_CORE_CX11EVENTDISPATCHER_H
#endif /* GUCEF_CORE_CX11EVENTDISPATCHER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#include "gucefCORE_CIThreadCurrentContextOwner.h"
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUIDRIVERXWINGL_MACROS_H
#include "guidriverXWinGL_macros.h"
#define GUIDRIVERXWINGL_MACROS_H
#endif /* GUIDRIVERXWINGL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERXWINGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An X11 window with an OpenGL (GLX) context, or without a graphics context.
 *
 *  The window is an owner of the arbiter of the thread-current contexts (CORE::CThreadCurrentContextArbiter) from when its
 *  OpenGL context is made until it is shut down, so that several windows and the rendering engines draw on one thread. Its
 *  context is made current before every event the window sends and stays current until another owner is activated.
 */
class GUIDRIVERXWINGL_PUBLIC_CPP CXWinGLWindowContext : public GUI::CWindowContext ,
                                                        public CORE::CIThreadCurrentContextOwner
{
    public:

    CXWinGLWindowContext( void );

    virtual ~CXWinGLWindowContext();

    virtual void SetGuiContext( GUI::TGuiContextPtr& context );

    virtual GUI::TGuiContextPtr GetGuiContext( void );

    virtual GUI::UInt32 GetWidth( void ) const;

    virtual GUI::UInt32 GetHeight( void ) const;

    virtual GUI::UInt32 GetID( void ) const;

    virtual bool IsActive( void ) const;

    virtual GUI::CString GetName( void ) const;

    virtual GUI::CString GetProperty( const GUI::CString& propertyName ) const;

    virtual bool SetSystemCursorVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** A cursor of the X font of cursors: the diagonal resize shapes are the corner cursors, which the font has no double arrows for */
    virtual bool SetSystemCursorShape( GUI::TCursorShape shape ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the OpenGL context of the window current on the calling thread, through the arbiter of the thread-current contexts */
    virtual bool MakeGraphicsContextCurrent( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** For the arbiter: the context of the window is not current on the calling thread anymore */
    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** For the arbiter: the context of the window is current on the calling thread */
    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Full screen or a window of the size of the settings, waiting for the vertical blank or not */
    bool ApplyVideoSettings( const GUI::CVideoSettings& videoSettings );

    bool Initialize( const GUI::CString& title                ,
                     const GUI::CVideoSettings& videoSettings );

    /**
     *  As above; 'params' may hold "X" and "Y": where the window (its frame) is placed on the screen, honoured when the point
     *  is on the screen. The property "POSITION" ("x,y") gives the place to restore a window at.
     *  'params' may hold "GraphicsApi" (GUI::CWindowManagerBackend::GraphicsApiParameterName): "GL", the default, makes
     *  an OpenGL context; "None" makes the window without a GL context, for a renderer that makes its own surface from the
     *  properties "WINDOW" and "DISPLAY". Such a window is neither cleared nor swapped, its redraw event only paces the
     *  frames, and it has no GL_* properties; "GRAPHICS_API" says which of the two the window has
     */
    bool Initialize( const GUI::CString& title                ,
                     const GUI::CVideoSettings& videoSettings ,
                     const CORE::CValueList* params           );

    void Shutdown( void );

    virtual const CORE::CString& GetClassTypeName( void ) const;

    private:

    typedef CORE::CTEventHandlerFunctor< CXWinGLWindowContext > TEventCallback;

    void OnWindowPaint( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWindowResize( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWindowClose( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWindowActivation( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Whether the OpenGL context of the window is the current one of the calling thread, on this window */
    bool IsContextCurrent( void ) const;

    /** Makes the OpenGL context of the window current, without the arbiter; false when there is none or the X server refuses it */
    bool BindContext( void );

    /** Draws a frame: the observers redraw the window, then the buffers are swapped */
    void Redraw( void );

    /** Makes the X11 window with the visual (an XVisualInfo), or with the default visual of the screen when NULL (no GL context) */
    bool InitializeWindow( const GUI::CString& title                ,
                           const GUI::CVideoSettings& videoSettings ,
                           const CORE::CValueList* params           ,
                           ::Display* display                       ,
                           void* visualInfo                         );

    CXWinGLWindowContext( const CXWinGLWindowContext& src );            /**< private because: must be unique */
    CXWinGLWindowContext& operator=( const CXWinGLWindowContext& src ); /**< private because: must be unique */

    /** Swaps wait for the vertical blank or not; the GL context must be current. False when the driver cannot set it */
    bool ApplySwapInterval( bool vsync );

    private:

    GUI::TGuiContextPtr m_guiContext;
    GUI::UInt32 m_id;
    GUI::CString m_name;
    CORE::CX11Window m_window;
    void* m_renderContext;          /**< GLXContext */
    bool m_isCoreProfile;
    bool m_graphicsApiNone;         /**< made without a GL context (GraphicsApi None) */
    bool m_shown;                   /**< mapped or exposed: before that a swap can wait for a window that is not shown (XWayland) */
    CORE::CX11ActivationTokenProvider* m_activation;    /**< gives the launcher of the browser the startup id of the last key or button press while this window exists; NULL when somebody else's provider is installed */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CXWinGLWindowContext, MT::CMutex >  TXWinGLWindowContextPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUIDRIVERXWINGL */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERXWINGL_CXWINGLWINDOWCONTEXT_H ? */
