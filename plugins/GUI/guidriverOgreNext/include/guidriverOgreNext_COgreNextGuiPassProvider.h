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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares Ogre::Root, which lives in a build dependent namespace of OgreNext */
#include <Compositor/Pass/OgreCompositorPassProvider.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H
#include "guidriverOgreNext_COgreNextGuiPassDef.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The compositor pass provider of the GUI pass: makes the definitions and the passes of the custom id "gucef_gui".
 *
 *  There is one provider in a process. The window contexts acquire it with Acquire() when they are made and give it
 *  back with Release(); the first acquire installs it on the compositor manager, the last release takes it out. It
 *  also holds
 *  - the overlays of the windows, by the texture of the window,
 *  - the node and workspace definitions of the overlay workspace of a window and the scene manager and camera that
 *    those workspaces share. The scene manager has no worker threads,
 *  - which windows have a GUI pass of the application in a workspace of their own.
 *
 *  Chaining. A compositor manager has one provider. A provider that was installed before Acquire() is kept as the
 *  chained provider: custom ids of other kinds go to it, and it is installed again by the last Release(). An
 *  application that installs its provider after Acquire() does not replace this one: it gives its provider to
 *  SetChained(). A replaced provider is found by IsInstalled(), and the window context then draws no GUI.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiPassProvider : public Ogre::CompositorPassProvider
{
    public:

    typedef GUCEF::vector< CIOgreNextWindowOverlay* > TOverlayVector;

    static const CORE::CString CustomIdName;                /**< "gucef_gui" */
    static const CORE::CString OverlayNodeName;             /**< the node definition of the overlay workspace */
    static const CORE::CString OverlayWorkspaceName;        /**< the workspace definition of the overlay workspace */

    /** The execution mask bit of the pass that clears colour and depth: windows that have no workspace of the application */
    static const UInt8 ExecutionMaskClearPicture = 0x01;

    /** The execution mask bit of the pass that clears the stencil: all windows */
    static const UInt8 ExecutionMaskClearStencil = 0x02;

    /** The execution mask bit of the pass that clears colour to transparent black, and depth: captures of an overlay without a background */
    static const UInt8 ExecutionMaskClearTransparent = 0x04;

    /** The custom id of the pass */
    static Ogre::IdString GetCustomId( void );

    /**
     *  Makes the provider and installs it when it is not there yet, otherwise counts one more user. NULL, with the
     *  reason in the log, when the Root has no compositor manager or the definitions cannot be made
     */
    static COgreNextGuiPassProvider* Acquire( Ogre::Root& root );

    /** Gives one use back. The last release takes the provider out of the compositor manager and destroys it */
    static void Release( void );

    /** The provider, NULL while nobody holds it */
    static COgreNextGuiPassProvider* GetInstance( void );

    /**
     *  Adds the GUI pass to the target of a node definition of an application, with every load action Load: for
     *  applications that want the GUI inside their own chain, before a post process for instance. The window context
     *  then draws no overlay workspace for the window that this target renders to. The number of passes of the target
     *  is the one of the application. NULL when no provider is installed
     */
    static COgreNextGuiPassDef* AddGuiPass( Ogre::CompositorTargetDef& targetDef );

    /** Counted by the GUI passes of applications: the texture they render to has its GUI drawn by the application */
    static void NotifyExternalPassMade( const Ogre::TextureGpu* target );
    static void NotifyExternalPassDestroyed( const Ogre::TextureGpu* target );

    virtual ~COgreNextGuiPassProvider();

    virtual Ogre::CompositorPassDef* addPassDef( Ogre::CompositorPassType passType            ,
                                                 Ogre::IdString customId                      ,
                                                 Ogre::CompositorTargetDef* parentTargetDef   ,
                                                 Ogre::CompositorNodeDef* parentNodeDef       ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::CompositorPass* addPass( const Ogre::CompositorPassDef* definition   ,
                                           Ogre::Camera* defaultCamera                 ,
                                           Ogre::CompositorNode* parentNode            ,
                                           const Ogre::RenderTargetViewDef* rtvDef     ,
                                           Ogre::SceneManager* sceneManager            ) GUCEF_VIRTUAL_OVERRIDE;

    /** The provider that gets the custom ids of other kinds, NULL for none */
    Ogre::CompositorPassProvider* GetChained( void ) const;

    void SetChained( Ogre::CompositorPassProvider* chained );

    /** False when something else was installed on the compositor manager after this provider */
    bool IsInstalled( void ) const;

    /** The overlays of the window with the texture. They draw in the order of registration among equal orders */
    void RegisterOverlay( const Ogre::TextureGpu* target, CIOgreNextWindowOverlay* overlay );

    void UnregisterOverlay( CIOgreNextWindowOverlay* overlay );

    /** Takes every overlay of the window out: the window goes */
    void UnregisterOverlaysOfTarget( const Ogre::TextureGpu* target );

    /** Adds the overlays of the target to 'overlays', lowest order first, equal orders in the order of registration */
    void GetOverlays( const Ogre::TextureGpu* target, TOverlayVector& overlays ) const;

    UInt32 GetOverlayCount( const Ogre::TextureGpu* target ) const;

    /** Whether an application has a GUI pass that renders to the target */
    bool HasExternalPass( const Ogre::TextureGpu* target ) const;

    /** The frames drawn for a capture draw to the target: overlays are told */
    void SetCaptureTarget( const Ogre::TextureGpu* target );

    bool IsCaptureTarget( const Ogre::TextureGpu* target ) const;

    /**
     *  The target gets this one overlay, whether it is registered with a window or not, for the picture of an overlay
     *  alone. NULL and NULL end it
     */
    void SetSoleOverlay( const Ogre::TextureGpu* target, CIOgreNextWindowOverlay* overlay );

    /** Whether the target gets the one overlay of SetSoleOverlay() */
    bool HasSoleOverlay( const Ogre::TextureGpu* target ) const;

    Ogre::CompositorManager2* GetCompositorManager( void ) const;

    /** The scene manager and the camera that the overlay workspaces of all windows share */
    Ogre::SceneManager* GetOverlaySceneManager( void ) const;

    Ogre::Camera* GetOverlayCamera( void ) const;

    private:

    COgreNextGuiPassProvider( Ogre::CompositorManager2* manager );

    COgreNextGuiPassProvider( const COgreNextGuiPassProvider& src );              /**< not implemented */
    COgreNextGuiPassProvider& operator=( const COgreNextGuiPassProvider& src );   /**< not implemented */

    bool MakeOverlayInfrastructure( Ogre::Root& root );
    void DestroyOverlayInfrastructure( void );

    /** An overlay and the window it draws in */
    class COverlayRegistration
    {
        public:

        COverlayRegistration( void ) : target( GUCEF_NULL ), overlay( GUCEF_NULL ) {}

        const Ogre::TextureGpu* target;
        CIOgreNextWindowOverlay* overlay;
    };
    typedef GUCEF::vector< COverlayRegistration > TOverlayRegistrationVector;
    typedef GUCEF::vector< const Ogre::TextureGpu* > TTargetVector;

    private:

    Ogre::CompositorManager2* m_manager;
    Ogre::CompositorPassProvider* m_chained;
    Ogre::Root* m_root;
    Ogre::SceneManager* m_overlaySceneManager;
    Ogre::Camera* m_overlayCamera;
    TOverlayRegistrationVector m_registrations;
    TTargetVector m_externalPassTargets;
    const Ogre::TextureGpu* m_captureTarget;
    const Ogre::TextureGpu* m_soleOverlayTarget;
    CIOgreNextWindowOverlay* m_soleOverlay;
    UInt32 m_users;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H ? */
