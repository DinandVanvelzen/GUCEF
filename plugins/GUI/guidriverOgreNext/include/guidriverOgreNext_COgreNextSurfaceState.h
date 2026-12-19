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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H
#define GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Whether an OgreNext window has a native surface to draw on, and what is to be done when the platform window
 *  loses its native surface and gets one again (an Android app that goes to the background and returns).
 *
 *  The window, the Root and the resources stay when the surface goes: OgreNext is told that the surface is gone while
 *  the native window still exists, no frames are drawn, and OgreNext gets the new native window when it comes
 *  (Vulkan: VulkanWindow::setNativeWindow()). A loss without a window, a second loss and a restore without a loss
 *  before are ignored. The class holds no OgreNext type: the window context carries out the actions.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextSurfaceState
{
    public:

    enum EState
    {
        SURFACESTATE_NO_WINDOW = 0,     /**< no window */
        SURFACESTATE_READY,             /**< the window has its surface: frames are drawn */
        SURFACESTATE_LOST               /**< the native surface is gone: nothing is drawn until it comes back */
    };

    enum EAction
    {
        SURFACEACTION_NONE = 0,
        SURFACEACTION_RELEASE_SURFACE,  /**< tell OgreNext the surface goes (the native window is set to none) */
        SURFACEACTION_ADOPT_SURFACE     /**< give OgreNext the new native window */
    };

    COgreNextSurfaceState( void );

    void OnWindowCreated( void );

    void OnWindowDestroyed( void );

    /** The platform window loses its native surface */
    EAction OnSurfaceLost( void );

    /** The platform window has a native surface again; 'hasNativeWindow' says whether its native window property names one */
    EAction OnSurfaceRestored( bool hasNativeWindow );

    /** Whether a frame can be drawn now */
    bool CanDraw( void ) const;

    EState GetState( void ) const;

    /** How often the surface was lost and how often a new one was adopted */
    UInt32 GetLossCount( void ) const;

    UInt32 GetRestoreCount( void ) const;

    static const char* ToString( EState state );

    private:

    EState m_state;
    UInt32 m_lossCount;
    UInt32 m_restoreCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTSURFACESTATE_H ? */
