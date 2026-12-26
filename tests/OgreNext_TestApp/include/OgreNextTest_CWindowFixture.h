/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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


#ifndef GUCEF_OGRENEXT_TESTAPP_CWINDOWFIXTURE_H
#define GUCEF_OGRENEXT_TESTAPP_CWINDOWFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreWindow.h"
#include "OgreImage2.h"
#include "OgreCamera.h"
#include "OgreSceneManager.h"
#include "OgreFrameListener.h"
#include "OgreColourValue.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreNextTest_CEnvironment.h"

#ifdef CreateWindow
#undef CreateWindow
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  A Root with a render system that is loaded from its plug-in library, and the windows that are made on it from native
 *  window parameters. Each window gets a workspace that clears it to a colour, and the frame is made in the order the
 *  window backend of the plug-in set uses: frame started, scene graph update, update of all render targets (which runs the
 *  workspaces, the frame rendering queued event and the swap), clear of the frame data, frame ended.
 *  The pixels of a window are read from the render target in the frame rendering queued event of a frame, before the swap.
 *  Windows go before the Root; the destructor undoes what is left in the order OgreNext needs.
 */
class CWindowFixture : public Ogre::FrameListener
{
    public:

    CWindowFixture( void );

    virtual ~CWindowFixture();

    /**
     *  Makes the thread listener, the LogManager, the Root, loads the render system library, selects the render system by
     *  its name, sets the options and initialises the Root without a window.
     *  @return false with the reason in 'failure' when any step fails (a render system that cannot start throws, which this call catches)
     */
    bool Setup( const GUCEF::CORE::CString& pluginPath                 ,
                const Ogre::String& renderSystemName                   ,
                const Ogre::NameValuePairList& configOptions           ,
                GUCEF::CORE::CString& failure                          );

    /** Makes a window from the parameters and a workspace that clears it to 'clearColour'. Null with the reason in 'failure' when OgreNext throws */
    Ogre::Window* CreateWindow( const Ogre::String& name                    ,
                                GUCEF::UInt32 width                         ,
                                GUCEF::UInt32 height                        ,
                                const Ogre::NameValuePairList& parameters   ,
                                const Ogre::ColourValue& clearColour        ,
                                GUCEF::CORE::CString& failure               );

    /** Removes the workspace of the window and the window */
    void DestroyWindow( Ogre::Window* window );

    /** Makes one frame. False when a frame listener or the validation of the device ended it */
    bool RenderFrame( void );

    /** Makes a frame and reads one pixel of the render target of 'window' before the swap. False when the window cannot be downloaded from or the frame failed */
    bool CapturePixel( Ogre::Window* window, GUCEF::UInt32 x, GUCEF::UInt32 y, Ogre::ColourValue& colour );

    /** Makes a frame and copies the whole colour target of 'window' before the swap. False when the window cannot be downloaded from or the frame failed */
    bool CaptureImage( Ogre::Window* window, Ogre::Image2& image );

    /** What the window reports: size, formats of the colour, depth and stencil targets, in one line of text for the log */
    GUCEF::CORE::CString DescribeWindow( Ogre::Window* window ) const;

    /** Closes the windows, the scene, the Root. Safe to call more than once */
    void Shutdown( void );

    Ogre::Root* GetRoot( void );

    Ogre::RenderSystem* GetRenderSystem( void );

    /** The scene manager and the camera that the workspaces of the windows render. Null before the first window is made */
    Ogre::SceneManager* GetSceneManager( void );

    Ogre::Camera* GetCamera( void );

    /** The systems the fixture is made on: the archive factory of the test archives and the VFS the HLMS data is read from */
    CEnvironment& GetEnvironment( void );

    virtual bool frameRenderingQueued( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWindowFixture( const CWindowFixture& src );
    CWindowFixture& operator=( const CWindowFixture& src );

    typedef GUCEF::map< Ogre::Window*, Ogre::CompositorWorkspace* > TWorkspaceMap;

    private:

    CEnvironment m_environment;
    Ogre::RenderSystem* m_renderSystem;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    TWorkspaceMap m_workspaces;
    GUCEF::vector< Ogre::String > m_workspaceDefinitions;
    Ogre::Window* m_captureWindow;
    GUCEF::UInt32 m_captureX;
    GUCEF::UInt32 m_captureY;
    Ogre::ColourValue m_captureColour;
    Ogre::Image2* m_captureImage;
    bool m_captured;
    bool m_frameListenerAdded;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CWINDOWFIXTURE_H ? */
