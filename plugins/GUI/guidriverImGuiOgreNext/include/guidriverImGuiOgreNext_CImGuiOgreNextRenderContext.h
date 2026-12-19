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

#ifndef GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERCONTEXT_H
#define GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUIDRIVERIMGUIOGRENEXT_MACROS_H
#include "guidriverImGuiOgreNext_macros.h"
#define GUIDRIVERIMGUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERIMGUIOGRENEXT_MACROS_H ? */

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

/**
 *  Shows an OgreNext texture of the application (a render target of its own workspace, a video frame on the GPU) in a
 *  RenderContext or DrawSurface widget of a context of the driver ImGuiOgreNext, without a copy: the texture is registered
 *  with the context (CImGuiOgreNextContext::RegisterOgreNextTexture()) as an image that the drawing of the widget names, and the
 *  context draws that image through the texture reference of the texture (CImGuiOgreNextContext::GetTextureRef()).
 *  Rendering into the texture is the application's OgreNext code; the widget shows what the texture holds when the window
 *  draws (the texture is made readable before the GUI pass), and the texture belongs to the application, which keeps it
 *  alive until the widget is cleared or the context goes.
 */
class GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP CImGuiOgreNextRenderContext
{
    public:

    /** The name of the image that stands for the texture of the widget */
    static CORE::CString GetImageAlias( const GUI::CWidget& widget );

    /**
     *  The widget shows the texture in 'target' (widget coordinates in logical pixels): its drawing is replaced by
     *  the whole texture scaled into the rectangle. False when the widget is not in a context of ImGuiOgreNext or the
     *  texture is NULL
     */
    static bool SetOgreNextTexture( GUI::CDrawSurface& widget       ,
                                    Ogre::TextureGpu* texture       ,
                                    const GUI::CRect& target        );

    /** The widget no longer shows a texture: its drawing is cleared and the texture let go */
    static bool ClearOgreNextTexture( GUI::CDrawSurface& widget );

    /** The texture the widget shows, NULL for none */
    static Ogre::TextureGpu* GetOgreNextTexture( const GUI::CDrawSurface& widget );

    private:

    CImGuiOgreNextRenderContext( void );                                            /**< not implemented: static functions only */
    CImGuiOgreNextRenderContext( const CImGuiOgreNextRenderContext& src );              /**< not implemented */
    CImGuiOgreNextRenderContext& operator=( const CImGuiOgreNextRenderContext& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTRENDERCONTEXT_H ? */
