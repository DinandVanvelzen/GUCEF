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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H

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

namespace Ogre { struct RenderPassDescriptor; }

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
 *  What an overlay of a window gets to draw with: the render system, the texture that is drawn into, the render pass
 *  descriptor that is current while the overlay draws, and whether the picture is a capture.
 *
 *  The GUI pass makes one draw context for each pass execution and gives it to every overlay of the window in turn.
 *  The render pass descriptor is the one of the GUI pass, with every load action set to Load: an overlay that begins
 *  it again to change the scissor or the stencil keeps the picture that is there.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiDrawContext
{
    public:

    COgreNextGuiDrawContext( void );

    ~COgreNextGuiDrawContext();

    /** Sets what the overlays draw with. Called by the GUI pass before the overlays are drawn */
    void Update( Ogre::RenderSystem* renderSystem                  ,
                 Ogre::TextureGpu* target                          ,
                 const Ogre::RenderPassDescriptor* renderPassDesc  ,
                 bool isCapture                                    ,
                 bool isOverlayAlone                               );

    /** The render system of the Root, inside the render pass of the GUI pass */
    Ogre::RenderSystem* GetRenderSystem( void ) const;

    /** The texture that is drawn into: the window texture, or the texture of a capture of the overlay alone */
    Ogre::TextureGpu* GetTarget( void ) const;

    /** Width of the target in pixels, 0 without a target */
    UInt32 GetTargetWidth( void ) const;

    /** Height of the target in pixels, 0 without a target */
    UInt32 GetTargetHeight( void ) const;

    /** The render pass descriptor that is current, NULL outside a pass */
    const Ogre::RenderPassDescriptor* GetRenderPassDescriptor( void ) const;

    /** True when the frame is read back for a capture */
    bool IsCapture( void ) const;

    /**
     *  True when the overlay is drawn alone into a texture of the size the capture asked for
     *  (COgreNextWindowContext::CaptureOverlay()): at the origin and without the scaling of the window
     */
    bool IsOverlayAlone( void ) const;

    private:

    COgreNextGuiDrawContext( const COgreNextGuiDrawContext& src );              /**< not implemented */
    COgreNextGuiDrawContext& operator=( const COgreNextGuiDrawContext& src );   /**< not implemented */

    private:

    Ogre::RenderSystem* m_renderSystem;
    Ogre::TextureGpu* m_target;
    const Ogre::RenderPassDescriptor* m_renderPassDesc;
    bool m_isCapture;
    bool m_isOverlayAlone;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H ? */
