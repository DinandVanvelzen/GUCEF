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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGUIPASSRIG_H
#define GUCEF_OGRENEXT_TESTAPP_CGUIPASSRIG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreWindow.h"
#include "OgreCamera.h"
#include "OgreSceneManager.h"
#include "OgreFrameListener.h"
#include "OgreColourValue.h"
#include "OgreImage2.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorWorkspace.h"

#include "OgreNextTest_CWindowFixture.h"
#include "OgreNextTest_CGuiMaterial.h"
#include "OgreNextTest_CGuiPassDef.h"
#include "OgreNextTest_CGuiPassProvider.h"

#ifdef CreateWindow
#undef CreateWindow
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/** The compositor node of a rig */
enum EGuiWorkspaceKind
{
    /// a clear pass for colour, depth and stencil (stencil value 5), a clear pass for the stencil only (value 0), and the GUI pass with Load for every load action
    GUIWORKSPACEKIND_LOAD = 0,
    /// the GUI pass alone, with Clear for every load action
    GUIWORKSPACEKIND_CLEAR,
    /// one clear pass for colour, depth and stencil (stencil value 0), and the GUI pass with Load for every load action
    GUIWORKSPACEKIND_LOAD_ONE_CLEAR,
    /// one clear pass for colour and depth, and the GUI pass with Load for colour and depth and Clear for the stencil (value 0)
    GUIWORKSPACEKIND_LOAD_STENCIL_CLEAR
};

/**
 *  A Root with a render system (through CWindowFixture), a window, a compositor workspace with the custom GUI pass, and a
 *  readback of the colour target of each frame before the swap. The window goes before the Root.
 */
class CGuiPassRig : public Ogre::FrameListener
{
    public:

    CGuiPassRig( void );

    virtual ~CGuiPassRig();

    /** Makes the Root and loads the render system. 'language' is the language of the low-level programs: "glsl" or "glslvk" */
    bool Setup( const GUCEF::CORE::CString& pluginPath         ,
                const Ogre::String& renderSystemName           ,
                const GUCEF::CORE::CString& language           ,
                GUCEF::CORE::CString& failure                  );

    /** Makes a window on the Root, null with the reason in 'failure' when OgreNext throws */
    Ogre::Window* CreateWindow( const Ogre::String& name, GUCEF::UInt32 width, GUCEF::UInt32 height, const Ogre::NameValuePairList& parameters, GUCEF::CORE::CString& failure );

    /** Uses the window: makes the material, the pass provider, the scene manager and the camera */
    bool Start( Ogre::Window* window, GUCEF::CORE::CString& failure );

    /** Makes the workspace of the given kind on the window and enables it. A workspace of an earlier call is removed */
    bool SetWorkspaceKind( EGuiWorkspaceKind kind, const Ogre::ColourValue& clearColour, GUCEF::CORE::CString& failure );

    /** The table of commands that the GUI pass draws each frame; the table must outlive the frames */
    void SetCommands( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands );

    /** One frame in the order of the window backend, with the colour target read back before the swap. False when the frame or the readback failed */
    bool RenderFrame( void );

    /** The colour of a pixel of the last frame that RenderFrame read back; origin of the image is the first row of the readback */
    bool GetPixel( GUCEF::UInt32 x, GUCEF::UInt32 y, Ogre::ColourValue& colour ) const;

    CWindowFixture& GetFixture( void );

    CGuiMaterial& GetMaterial( void );

    Ogre::Window* GetWindow( void ) const;

    /** Number of frames in which the GUI pass drew */
    GUCEF::UInt32 GetGuiPassExecuteCount( void ) const;

    /**
     *  Whether all passes of the workspace render into the same depth and stencil texture. They do for a window with a native
     *  surface; for a Vulkan null window every pass of a target has a texture of its own.
     */
    bool PassesShareDepthStencil( void ) const;

    /** Removes the workspace, the window, the scene and the material, then shuts the Root down. Safe to call more than once */
    void Shutdown( void );

    virtual bool frameRenderingQueued( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGuiPassRig( const CGuiPassRig& src );
    CGuiPassRig& operator=( const CGuiPassRig& src );

    void RemoveWorkspace( void );

    private:

    CWindowFixture m_fixture;
    CGuiMaterial m_material;
    CGuiPassProvider m_provider;
    GUCEF::CORE::CString m_language;
    Ogre::Window* m_window;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    CGuiPassDef* m_guiPassDef;
    GUCEF::vector< Ogre::String > m_nodeDefinitions;
    GUCEF::vector< Ogre::String > m_workspaceDefinitions;
    const SGuiDrawCommand* m_commands;
    GUCEF::UInt32 m_numCommands;
    Ogre::Image2 m_image;
    bool m_capturing;
    bool m_captured;
    bool m_frameListenerAdded;
    GUCEF::UInt32 m_definitionCounter;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGUIPASSRIG_H ? */
