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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Compositor/Pass/OgreCompositorPassDef.h>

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
 *  Definition of the GUI pass, the custom pass "gucef_gui" of the compositor.
 *
 *  A GUI pass draws the overlays of the window it renders to. It is either the pass of the overlay workspace of a
 *  window (the window context makes it) or a pass an application put into a workspace of its own
 *  (COgreNextGuiPassProvider::AddGuiPass()).
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiPassDef : public Ogre::CompositorPassDef
{
    public:

    COgreNextGuiPassDef( Ogre::CompositorTargetDef* parentTargetDef, bool isOverlayWorkspacePass );

    virtual ~COgreNextGuiPassDef();

    /** True for the pass of the overlay workspace that the window context makes, false for the pass of an application */
    bool IsOverlayWorkspacePass( void ) const;

    private:

    COgreNextGuiPassDef( const COgreNextGuiPassDef& src );              /**< not implemented */
    COgreNextGuiPassDef& operator=( const COgreNextGuiPassDef& src );   /**< not implemented */

    private:

    bool m_isOverlayWorkspacePass;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSDEF_H ? */
