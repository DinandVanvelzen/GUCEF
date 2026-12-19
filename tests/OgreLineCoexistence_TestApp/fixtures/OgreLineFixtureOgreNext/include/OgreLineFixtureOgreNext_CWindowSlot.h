/*
 *  OgreLineFixtureOgreNext: fixture plugin of the coexistence test, drives OgreNext without OgreNext types in its interface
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

#ifndef OGRELINEFIXTUREOGRENEXT_CWINDOWSLOT_H
#define OGRELINEFIXTUREOGRENEXT_CWINDOWSLOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Ogre.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#include "gucefGUI_CWindowManagerBackend.h"
#define GUCEF_GUI_CWINDOWMANAGERBACKEND_H
#endif /* GUCEF_GUI_CWINDOWMANAGERBACKEND_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#include "OgreLineFixtureOgreNext_CQuadOverlay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A window of the fixture with the workspace that gives its clear colour and the overlay that draws its quads */
class CWindowSlot
{
    public:

    CWindowSlot( void );

    ~CWindowSlot();

    /** Makes the window on the backend and what it shows. False with the window made but unusable gone again */
    bool Create( GUI::TWindowManagerBackendPtr& backend, UInt32 windowId, UInt32 width, UInt32 height,
                 const CORE::CString& renderer, const CORE::CString& platformBackend );

    /** Takes what Create() made down and closes the window */
    void Destroy( GUI::TWindowManagerBackendPtr& backend );

    GUI::TWindowContextPtr& GetWindowPointer( void );

    GUIDRIVEROGRENEXT::COgreNextWindowContext* GetWindowContext( void ) const;

    CQuadOverlay& GetOverlay( void );

    /** Replaces the workspace of the window by one that clears to the colour */
    bool SetClearColour( UInt8 r, UInt8 g, UInt8 b );

    private:

    CWindowSlot( const CWindowSlot& src );                /**< not implemented */
    CWindowSlot& operator=( const CWindowSlot& src );     /**< not implemented */

    void RemoveWorkspace( void );

    private:

    CORE::CString m_name;
    GUI::TWindowContextPtr m_window;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    bool m_hasWorkspaceDefinition;
    CQuadOverlay m_overlay;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRENEXT */
}; /* namespace GUCEF */

#endif /* OGRELINEFIXTUREOGRENEXT_CWINDOWSLOT_H ? */
