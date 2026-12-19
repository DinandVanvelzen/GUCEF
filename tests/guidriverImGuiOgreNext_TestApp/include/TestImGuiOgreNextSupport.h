/*
 *  guidriverImGuiOgreNext_TestApp: Test application for the GUI driver ImGuiOgreNext (guidriverImGuiOgreNext)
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


#ifndef GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTSUPPORT_H
#define GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace ImGuiOgreNextTestSupport {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::GUIDRIVEROGRENEXT::COgreNextWindowContext TWindowContext;

extern const char* const WindowPluginGroup;
extern const char* const OgreNextPluginGroup;
extern const char* const FontPluginGroup;

enum EWindowMode
{
    WINDOWMODE_NONE = 0 ,   /**< no windows: GUCEF_TEST_RENDER_GPU=0, or a display server the tests may not use */
    WINDOWMODE_X11      ,   /**< XWinGL windows on the X server of DISPLAY, when GUCEF_TEST_X11_WINDOWS=1 */
    WINDOWMODE_OFFSCREEN    /**< headless windows, without any display server */
};

EWindowMode GetWindowMode( void );

/**
 *  The plugins and the Root of one render system, taken down in the order of an application. SetUp() loads the render
 *  system plugin, the VFS and image codec plugins of OgreNext, makes the Root and loads the window backend OgreNext
 *  (and XWinGL for X windows). The image codec "ogwtex" of the tests is registered: "OGW1" and the four bytes of a colour
 *  are a 4 x 4 RGBA picture of that colour
 */
class CWindowSystems
{
    public:

    CWindowSystems( void );

    ~CWindowSystems();

    /** False when the render system or the platform window driver is not there; the reason in 'reason' */
    bool SetUp( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode, GUCEF::CORE::CString& reason );

    void TearDown( void );

    private:

    CWindowSystems( const CWindowSystems& src );                /**< not implemented */
    CWindowSystems& operator=( const CWindowSystems& src );     /**< not implemented */

    private:

    bool m_loaded;
};

/** Counts the log messages that contain a text */
class CLogTextCounter : public GUCEF::CORE::CILogger
{
    public:

    GUCEF::CORE::CString m_text;
    GUCEF::UInt32 m_count;
    GUCEF::MT::CMutex m_lock;

    explicit CLogTextCounter( const GUCEF::CORE::CString& text );

    virtual void Log( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CString& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Log( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CVariantStream& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void LogWithoutFormatting( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CString& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void LogWithoutFormatting( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CVariantStream& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMinimalLogLevel( const GUCEF::Int32 minimalLogLevel ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/** Loads a plugin module that sits beside the test application, by its release or its debug name */
bool LoadBesideApplication( const char* moduleName, const char* group );

/** A window of the window backend OgreNext, on XWinGL or headless by 'mode' */
GUCEF::GUI::TWindowContextPtr MakeWindow( const char* rendererName, EWindowMode mode, GUCEF::UInt32 width, GUCEF::UInt32 height );

TWindowContext* AsContext( const GUCEF::GUI::TWindowContextPtr& window );

void DestroyWindow( GUCEF::GUI::TWindowContextPtr& window );

/** Whether the pixel of the RGBA pixel map has the colour, give or take 'tolerance' per channel */
bool PixelIs( const GUCEF::IMAGE::TPixelMapPtr& pixels, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::Int32 tolerance = 2 );

/** A texture of the application: one colour, made by hand in the texture manager of the render system. NULL when it cannot be made */
Ogre::TextureGpu* MakeSolidTexture( const char* name, GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::UInt8 a );

void DestroyTexture( Ogre::TextureGpu* texture );

bool TextureExists( const char* name );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTSUPPORT_H ? */
