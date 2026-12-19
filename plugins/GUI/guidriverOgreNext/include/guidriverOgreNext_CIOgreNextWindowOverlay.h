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

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H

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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#include "guidriverOgreNext_COgreNextGuiDrawContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H ? */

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
 *  Something that draws over the picture of an OgreNext window: a GUI context of a GUI driver on OgreNext.
 *
 *  An overlay registers with its window (COgreNextWindowContext::RegisterOverlay()). In every frame of the window the
 *  overlays draw in the GUI pass, after the workspaces of the application, from the lowest order up (equal orders in
 *  the order they were registered), before the picture is presented.
 *
 *  Drawing happens on the render thread, inside the render pass of the GUI pass. The overlay sets every render state
 *  it depends on.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP CIOgreNextWindowOverlay
{
    public:

    typedef GUCEF::vector< Ogre::TextureGpu* > TTextureGpuVector;

    CIOgreNextWindowOverlay( void );

    virtual ~CIOgreNextWindowOverlay();

    /** Where the overlay is drawn among the overlays of its window: lower first. GUI contexts give their layer */
    virtual Int32 GetOverlayOrder( void ) const = 0;

    /** Draws the overlay with what the draw context gives */
    virtual void RenderOverlay( COgreNextGuiDrawContext& drawContext ) = 0;

    /**
     *  Adds the textures the overlay samples while it draws and that another pass renders into in the same frame
     *  (render textures given to a GUI driver by the application). The GUI pass makes them readable before it starts.
     *  Textures that are uploaded from the CPU are not added. The overlay adds nothing by default
     */
    virtual void GetSampledRenderTextures( TTextureGpuVector& textures ) const;

    private:

    CIOgreNextWindowOverlay( const CIOgreNextWindowOverlay& src );              /**< not implemented */
    CIOgreNextWindowOverlay& operator=( const CIOgreNextWindowOverlay& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */
