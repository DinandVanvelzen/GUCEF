/*
 *  guidriverImGuiOgreNext: gucefGUI driver ImGuiOgreNext: Dear ImGui drawn through OgreNext over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTCONTEXT_H
#define GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#ifndef GUIDRIVERIMGUI_CIMGUICONTEXT_H
#include "guidriverImGui_CImGuiContext.h"
#define GUIDRIVERIMGUI_CIMGUICONTEXT_H
#endif /* GUIDRIVERIMGUI_CIMGUICONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVERIMGUIOGRENEXT_MACROS_H
#include "guidriverImGuiOgreNext_macros.h"
#define GUIDRIVERIMGUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERIMGUIOGRENEXT_MACROS_H ? */

namespace GUCEF { namespace GUIDRIVEROGRENEXT { class COgreNextWindowContext; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CImGuiOgreNextRenderer;

/**
 *  A Dear ImGui context drawn through OgreNext in an OgreNext window (window backend "OgreNext"), over the workspaces of
 *  the application.
 *
 *  It is an overlay of its window (CIOgreNextWindowOverlay) with its GUI layer as the overlay order. In a frame of the window
 *  the redraw event lets it build its ImGui frame (OnRender(), BuildFrameEvent); RenderDrawData() serves the texture
 *  requests of the frame and prepares the effects of the frame at once, outside of a render pass, and keeps the draw data,
 *  which the window lets it draw in its GUI pass (RenderOverlay()). The draw data is the one of the ImGui context and is
 *  valid until the next frame. The logical picture is drawn on the present rectangle of the window at the present scale;
 *  the window is not cleared by it.
 *
 *  CaptureFrame() draws the last draw data again, alone, into a render texture of the render size on opaque black and
 *  reads it back. CapturePresentedFrame() gives the picture of the window, read back before it is presented: the 3D
 *  scene of the window is in it when the window has one, and its size is the size of the window.
 *
 *  OgreNext textures of the application are shown with ImGui::Image( GetTextureRef( texture ), ... ); the application keeps
 *  them alive while they are drawn.
 */
class GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP CImGuiOgreNextContext : public GUIDRIVERIMGUI::CImGuiContext        ,
                                                                public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    static const CORE::CString ClassTypeName;

    /** Makes the context for an OgreNext window and registers it as an overlay of the window; IsRendererReady() tells whether it worked */
    CImGuiOgreNextContext( GUIDRIVERIMGUI::CImGuiDriver* driver, GUI::TWindowContextPtr windowContext );

    virtual ~CImGuiOgreNextContext();

    /** The renderer and the GUI material are made and the context is an overlay of the window: it can draw */
    bool IsRendererReady( void ) const;

    CImGuiOgreNextRenderer* GetRenderer( void ) const;

    GUIDRIVEROGRENEXT::COgreNextWindowContext* GetOgreNextWindowContext( void ) const;

    /** An OgreNext texture of the application as a texture reference for ImGui::Image(): its pointer is the ImTextureID */
    ImTextureRef GetTextureRef( Ogre::TextureGpu* texture ) const;

    /**
     *  Makes an OgreNext texture of the application an image of the context under 'alias', for the drawing commands of
     *  widgets (CImGuiOgreNextRenderContext shows one in a DrawSurface): a one pixel stand-in is registered as the image, the
     *  texture is drawn through its texture reference without a copy, and the context keeps the pointer until it is
     *  unregistered or the context goes; the texture belongs to the application, which keeps it alive until then. Textures
     *  that the application renders into are made readable before the GUI pass draws (GetSampledRenderTextures()). The source
     *  rectangle (0, 0, 1, 1) of a drawing command is the whole texture. Registering an alias again replaces its texture.
     *  False for an empty alias or a NULL texture
     */
    bool RegisterOgreNextTexture( const CORE::CString& alias, Ogre::TextureGpu* texture );

    bool UnregisterOgreNextTexture( const CORE::CString& alias );

    /** The texture registered under the alias, NULL for none */
    Ogre::TextureGpu* GetRegisteredOgreNextTexture( const CORE::CString& alias ) const;

    virtual bool GetBackendImageTextureRef( const CORE::CString& reference, ImTextureRef& textureRef ) const GUCEF_VIRTUAL_OVERRIDE;

    /** How often the window let this context draw its overlay (not the captures) */
    UInt32 GetOverlayDrawCount( void ) const;

    virtual bool CapturePresentedFrame( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE;

    /** The textures of the application registered with RegisterOgreNextTexture() */
    virtual void GetSampledRenderTextures( TTextureGpuVector& textures ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnRendererNewFrame( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RenderDrawData( ImDrawData& drawData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RenderDrawDataOffscreen( ImDrawData& drawData, UInt32 width, UInt32 height, IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseRenderer( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnEffectDraw( const CEffectDraw& draw, const ::ImDrawCmd& command ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CImGuiOgreNextContext( const CImGuiOgreNextContext& src );              /**< not implemented */
    CImGuiOgreNextContext& operator=( const CImGuiOgreNextContext& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, Ogre::TextureGpu* > TOgreNextTextureMap;

    /** Remembers a texture that the draw data made before this call may still name */
    void RetireTexture( Ogre::TextureGpu* texture );

    CImGuiOgreNextRenderer* m_renderer;
    TOgreNextTextureMap m_ogreNextTextures;     /**< the application textures that are images of this context, by alias */
    TTextureGpuVector m_retiredTextures;        /**< application textures that were replaced or unregistered since the draw data was made */
    const ImDrawData* m_drawData;               /**< what the overlay draws: of the last frame, valid until the next one */
    UInt32 m_overlayDrawCount;
    bool m_registered;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTCONTEXT_H ? */
