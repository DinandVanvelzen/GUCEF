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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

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
 *  The overlay workspace of a window: a workspace whose final target is the window texture and that draws the GUI
 *  last.
 *
 *  The workspace has four passes, of which two or three run. One clears the colour and the depth, only for a window without a workspace of the
 *  application (a window with only a GUI is cleared to opaque black). One does so with transparent black, for the
 *  picture of an overlay alone. One clears the stencil to 0 so that the stencil
 *  mask of the GUI starts from 0. The last one is the GUI pass, with every load action Load, so the picture of the
 *  application stays under the GUI. Which of the clear passes run is set with SetClearsPicture(), through the
 *  execution mask of the workspace.
 *
 *  A workspace that the application adds later would be updated after this one. The window context therefore calls
 *  KeepLast() before each frame: when a workspace on the same target would be updated after this one, this one is
 *  removed and added again, which puts it at the end.
 *
 *  The compositor pass provider (COgreNextGuiPassProvider) has to be acquired by the owner for as long as the
 *  overlay workspace lives.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiOverlayWorkspace
{
    public:

    COgreNextGuiOverlayWorkspace( void );

    ~COgreNextGuiOverlayWorkspace();

    /** Adds the workspace for the target. False, with the reason in the log, when it cannot be made */
    bool Create( Ogre::TextureGpu* target );

    /** Removes the workspace */
    void Destroy( void );

    /** NULL before Create() and after Destroy() */
    Ogre::CompositorWorkspace* GetWorkspace( void ) const;

    /**
     *  Puts the workspace behind the workspaces on the same target that were added after it. True when the workspace was
     *  made again: the pointer of GetWorkspace() is a new one
     */
    bool KeepLast( void );

    /**
     *  True for a window that has no workspace of the application: the picture is cleared to opaque black before the
     *  GUI draws. False when the picture of the application is to stay
     */
    void SetClearsPicture( bool clearsPicture );

    bool GetClearsPicture( void ) const;

    /** True to clear the picture, when it is cleared, to transparent black in place of opaque black. Off unless it is set */
    void SetClearsToTransparent( bool clearsToTransparent );

    bool GetClearsToTransparent( void ) const;

    private:

    COgreNextGuiOverlayWorkspace( const COgreNextGuiOverlayWorkspace& src );              /**< not implemented */
    COgreNextGuiOverlayWorkspace& operator=( const COgreNextGuiOverlayWorkspace& src );   /**< not implemented */

    bool AddWorkspace( void );

    private:

    Ogre::TextureGpu* m_target;
    Ogre::CompositorWorkspace* m_workspace;
    bool m_clearsPicture;
    bool m_clearsToTransparent;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIOVERLAYWORKSPACE_H ? */
