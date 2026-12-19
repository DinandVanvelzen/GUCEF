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

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Compositor/Pass/OgreCompositorPass.h>

#ifndef GUIDRIVEROGRENEXT_MACROS_H
#include "guidriverOgreNext_macros.h"
#define GUIDRIVEROGRENEXT_MACROS_H
#endif /* GUIDRIVEROGRENEXT_MACROS_H ? */

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#include "guidriverOgreNext_COgreNextGuiDrawContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIDRAWCONTEXT_H ? */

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
 *  The GUI pass of the compositor: draws the overlays of the window it renders to.
 *
 *  The pass executes in the order of the built in quad pass: the barriers (with the render textures that the overlays
 *  sample), the resource transitions, the render pass descriptor of the pass, the listeners, the delayed actions of the
 *  render system, and then each overlay of the window in overlay order. The window is known by the colour target of
 *  the pass. The pass allocates nothing once its vectors have grown to the number of overlays.
 */
class GUIDRIVEROGRENEXT_PUBLIC_CPP COgreNextGuiPass : public Ogre::CompositorPass
{
    public:

    COgreNextGuiPass( const COgreNextGuiPassDef* definition   ,
                      Ogre::CompositorNode* parentNode        ,
                      const Ogre::RenderTargetViewDef* rtv    );

    virtual ~COgreNextGuiPass();

    virtual void execute( const Ogre::Camera* lodCamera ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the render textures that the overlays sample readable */
    virtual void analyzeBarriers( const bool bClearBarriers = true ) GUCEF_VIRTUAL_OVERRIDE;

    /** The colour target of the pass: the texture of the window the overlays draw into */
    Ogre::TextureGpu* GetTarget( void ) const;

    private:

    COgreNextGuiPass( const COgreNextGuiPass& src );              /**< not implemented */
    COgreNextGuiPass& operator=( const COgreNextGuiPass& src );   /**< not implemented */

    private:

    const COgreNextGuiPassDef* m_definition;
    Ogre::TextureGpu* m_target;
    bool m_madeExternalPass;
    COgreNextGuiDrawContext m_drawContext;
    GUCEF::vector< CIOgreNextWindowOverlay* > m_overlays;
    CIOgreNextWindowOverlay::TTextureGpuVector m_sampledTextures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H ? */
