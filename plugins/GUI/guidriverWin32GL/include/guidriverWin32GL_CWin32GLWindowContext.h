/*
 *  guidriverWin32GL: module implementing GL based window management for Win32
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

#ifndef GUIDRIVERWIN32GL_CWIN32GLWINDOWCONTEXT_H
#define GUIDRIVERWIN32GL_CWIN32GLWINDOWCONTEXT_H 

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Windows.h>

#ifndef GUCEF_CORE_CMSWIN32WINDOW_H
#include "gucefCORE_CMsWin32Window.h"
#define GUCEF_CORE_CMSWIN32WINDOW_H
#endif /* GUCEF_CORE_CMSWIN32WINDOW_H ? */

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

#ifndef GUIDRIVERWIN32GL_MACROS_H
#include "guidriverWin32GL_macros.h"
#define GUIDRIVERWIN32GL_MACROS_H
#endif /* GUIDRIVERWIN32GL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERWIN32GL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Win32 window with an OpenGL (WGL) context.
 *
 *  The window is an owner of the arbiter of the thread-current contexts (CORE::CThreadCurrentContextArbiter) from when its
 *  OpenGL context is made until it is shut down, so that several windows and the rendering engines draw on one thread. Its
 *  context is made current before every event the window sends and stays current until another owner is activated.
 */
class GUIDRIVERWIN32GL_PUBLIC_CPP CWin32GLWindowContext : public GUI::CWindowContext ,
                                                          public CORE::CIThreadCurrentContextOwner
{        
    public:
    
    CWin32GLWindowContext( void );
    
    virtual ~CWin32GLWindowContext();
    
    virtual void SetGuiContext( GUI::TGuiContextPtr& context );
    
    virtual GUI::TGuiContextPtr GetGuiContext( void );

    virtual GUI::UInt32 GetWidth( void ) const;

    virtual GUI::UInt32 GetHeight( void ) const;
    
    virtual GUI::UInt32 GetID( void ) const;
    
    virtual bool IsActive( void ) const;
    
    virtual GUI::CString GetName( void ) const;

    virtual GUI::CString GetProperty( const GUI::CString& propertyName ) const;

    /** Shows or hides the system cursor over the client area of the window */
    virtual bool SetSystemCursorVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** A system cursor (LoadCursor) set as the cursor of the window class, so all windows of the class show it */
    virtual bool SetSystemCursorShape( GUI::TCursorShape shape );

    /** Makes the OpenGL context of the window current on the calling thread, through the arbiter of the thread-current contexts */
    virtual bool MakeGraphicsContextCurrent( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** For the arbiter: the context of the window is not current on the calling thread anymore */
    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** For the arbiter: the context of the window is current on the calling thread */
    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool Initialize( const GUI::CString& title                ,
                     const GUI::CVideoSettings& videoSettings );

    /** Full screen or a window of the size of the settings, waiting for the vertical blank or not */
    bool ApplyVideoSettings( const GUI::CVideoSettings& videoSettings );

    void Shutdown( void );

    virtual const CORE::CString& GetClassTypeName( void ) const;

    protected:
   
    virtual void OnNotify( CORE::CNotifier* notifier          ,
                           const CORE::CEvent& eventID        ,
                           CORE::CICloneable* evenData = GUCEF_NULL );
    
    private:
    
    CWin32GLWindowContext( const CWin32GLWindowContext& src );            /**< private because: must be unique */ 
    CWin32GLWindowContext& operator=( const CWin32GLWindowContext& src ); /**< private because: must be unique */

    /** Whether the OpenGL context of the window is the current one of the calling thread, on this window */
    bool IsContextCurrent( void ) const;

    /** Makes the OpenGL context of the window current, without the arbiter; false when there is none or Windows refuses it */
    bool BindContext( void );

    /** Swaps wait for the vertical blank or not; false when the driver cannot set it */
    bool ApplySwapInterval( bool vsync );

    private:

    GUI::TGuiContextPtr m_guiContext;
    GUI::UInt32 m_id;
    GUI::CString m_name;
    CORE::CMsWin32Window m_window;
    HGLRC m_renderContext;
    HDC m_deviceContext;
    GUI::UInt32 m_normalWidth;
    GUI::UInt32 m_normalHeight;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CWin32GLWindowContext, MT::CMutex >  TWin32GLWindowContextPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUIDRIVERWIN32GL */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERWIN32GL_CWIN32GLWINDOWCONTEXT_H ? */
