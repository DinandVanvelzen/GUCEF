/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTCONTEXT_H
#define GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#include "guidriverRmlUI_CRmlUIContext.h"

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVERRMLUIOGRENEXT_MACROS_H
#include "guidriverRmlUIOgreNext_macros.h"
#define GUIDRIVERRMLUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERRMLUIOGRENEXT_MACROS_H ? */

namespace GUCEF { namespace GUIDRIVEROGRENEXT { class COgreNextWindowContext; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERRMLUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

class CRmlUIOgreNextRenderInterface;

/**
 *  A context of RmlUi that draws in the GUI pass of an OgreNext window, as an overlay in the order of its layer.
 *
 *  The context owns its render interface. Drawing happens on the render thread inside the render pass of the GUI pass
 *  (RenderOverlay()); the preparation of RmlUi and of the effects happens before the frame, in OnRender().
 *
 *  CaptureFrame() draws the context alone into a render texture of the render size (opaque black below the bottom
 *  layer, transparent below the others) and reads it back. CapturePresentedFrame() gives the picture of the window,
 *  read back before it is presented: the 3D scene of the window is in it when the window has one, and its size is the
 *  size of the window.
 */
class GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP CRmlUIOgreNextContext : public guidriverRmlUI::CRmlUIContext          ,
                                                                public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    static const CORE::CString ClassTypeName;

    /** Takes the render interface, which must be initialised, and registers as an overlay of the OgreNext window */
    CRmlUIOgreNextContext( GUI::CGUIDriver* driver                  ,
                           GUI::TWindowContextPtr windowContext     ,
                           CRmlUIOgreNextRenderInterface* renderer  );

    virtual ~CRmlUIOgreNextContext();

    /** False when the window did not take the overlay: the context draws nothing then */
    bool IsRegisteredWithWindow( void ) const;

    CRmlUIOgreNextRenderInterface* GetRenderInterface( void ) const;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* GetOgreNextWindowContext( void ) const;

    /**
     *  Makes the image 'alias' stand for the OgreNext texture: drawing commands that draw the image draw the texture,
     *  without a copy. The image has the size 1 x 1, so its whole area is the source rectangle (0, 0, 1, 1). The texture
     *  belongs to the application, which keeps it alive until the alias is unregistered or the context is gone. Textures
     *  that the application renders into are made readable before the GUI pass draws (GetSampledRenderTextures()).
     *  Assigning another texture to a known alias replaces it
     */
    bool RegisterOgreNextTexture( const CORE::CString& alias, Ogre::TextureGpu* texture );

    bool UnregisterOgreNextTexture( const CORE::CString& alias );

    Ogre::TextureGpu* GetRegisteredOgreNextTexture( const CORE::CString& alias ) const;

    virtual bool CaptureFrame( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CapturePresentedFrame( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE;

    /** The textures of the application registered with RegisterOgreNextTexture() */
    virtual void GetSampledRenderTextures( TTextureGpuVector& textures ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnRender( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Rml::TextureHandle GetLastGeneratedTexture( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UpdateTextureRegion( Rml::TextureHandle texture, Int32 x, Int32 y, Int32 width, Int32 height, const Rml::byte* pixels, size_t rowBytes ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GenerateImageTexture( const CORE::CString& reference                             ,
                                       bool isFont                                                ,
                                       const IMAGE::CPixelMap& pixels                             ,
                                       const Rml::CallbackTextureInterface& textureInterface      ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, Ogre::TextureGpu* > TOgreNextTextureMap;

    CRmlUIOgreNextContext( const CRmlUIOgreNextContext& src );              /**< not implemented */
    CRmlUIOgreNextContext& operator=( const CRmlUIOgreNextContext& src );   /**< not implemented */

    private:

    CRmlUIOgreNextRenderInterface* m_renderer;
    TOgreNextTextureMap m_ogreNextTextures;
    bool m_registered;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */


#endif /* GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTCONTEXT_H ? */
