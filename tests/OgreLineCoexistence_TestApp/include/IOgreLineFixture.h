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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_IOGRELINEFIXTURE_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_IOGRELINEFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#include "OgreLineFixturePixels.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a fixture plugin of the coexistence test gives the test application: one line of Ogre, driven without an Ogre
 *  type in the interface. A fixture loads the render system and the window backend of its line, makes windows that
 *  show a clear colour, a flat quad and a quad with a texture, and gives the frames back as pixels.
 *  The windows are named by the identifiers that MakeWindow() gives.
 */
class IOgreLineFixture
{
    public:

    virtual ~IOgreLineFixture() {}

    /** Name of the line, "Ogre" or "OgreNext" */
    virtual GUCEF::CORE::CString GetLineName( void ) const = 0;

    /**
     *  Loads the render system plugin of the renderer ("OpenGL" or "Vulkan") and the window backend of the line and tells
     *  the Root of the line to use the renderer. The support library of the line is loaded by the caller.
     *  False with the reason when the renderer or the backend is not there.
     */
    virtual bool StartLine( const GUCEF::CORE::CString& renderer, GUCEF::CORE::CString& reason ) = 0;

    /** Closes the windows, drops what the fixture made, unloads the window backend, destroys the Root and unloads the render system plugins */
    virtual void StopLine( void ) = 0;

    /** The renderer the windows of the line draw with, empty before StartLine() */
    virtual GUCEF::CORE::CString GetRenderer( void ) const = 0;

    /** Makes a window on the platform window backend 'platformBackend' ("XWinGL"); 0 when it cannot be made */
    virtual GUCEF::UInt32 MakeWindow( GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::CORE::CString& platformBackend ) = 0;

    /** The window context of the window as the GUI manager knows it, so that GUI drivers can make contexts in it; empty for an unknown window */
    virtual GUCEF::GUI::TWindowContextPtr GetWindowContext( GUCEF::UInt32 windowId ) = 0;

    virtual bool CloseWindow( GUCEF::UInt32 windowId ) = 0;

    /** Asks the window for a new size and gives the window system time to follow; false when it does not follow */
    virtual bool ResizeWindow( GUCEF::UInt32 windowId, GUCEF::UInt32 width, GUCEF::UInt32 height ) = 0;

    virtual bool SetClearColour( GUCEF::UInt32 windowId, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b ) = 0;

    /** The flat quad over the clear colour, in pixels of the window from the top left; replaces the earlier one */
    virtual bool SetQuad( GUCEF::UInt32 windowId, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32 width, GUCEF::UInt32 height,
                          GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b ) = 0;

    /**
     *  Makes a texture of one colour with the name, outside of any frame, the way an application loads a resource
     *  between two frames. A texture of that name that exists is replaced.
     */
    virtual bool MakeTexture( const GUCEF::CORE::CString& textureName, GUCEF::UInt32 width, GUCEF::UInt32 height,
                              GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b ) = 0;

    /** Lets go of the texture. A quad that draws it is taken out first by SetTextureQuad() with an empty name */
    virtual bool DropTexture( const GUCEF::CORE::CString& textureName ) = 0;

    /** A quad with the texture over the clear colour, drawn from the next frame on; an empty name takes the quad out */
    virtual bool SetTextureQuad( GUCEF::UInt32 windowId, const GUCEF::CORE::CString& textureName,
                                 GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt32 width, GUCEF::UInt32 height ) = 0;

    /** Draws a frame of the window; the pixels of the frame go to 'pixels' when it is given */
    virtual bool RenderFrame( GUCEF::UInt32 windowId, COgreLineFixturePixels* pixels ) = 0;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_IOGRELINEFIXTURE_H ? */
