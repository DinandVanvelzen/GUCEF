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

#ifndef GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERCONTEXT_H
#define GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext, which live in a build dependent namespace */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUIDRIVERRMLUIOGRENEXT_MACROS_H
#include "guidriverRmlUIOgreNext_macros.h"
#define GUIDRIVERRMLUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERRMLUIOGRENEXT_MACROS_H ? */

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

/**
 *  Shows an OgreNext texture of the application in a widget of a context of RmlUiOgreNext without a copy. Static
 *  functions only, on the draw surface of a RenderContext widget.
 */
class GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP CRmlUIOgreNextRenderContext
{
    public:

    /** The name of the image that stands for the texture of the widget */
    static CORE::CString GetImageAlias( const GUI::CWidget& widget );

    /**
     *  The widget shows the texture in 'target' (widget coordinates in logical pixels): its drawing is replaced by
     *  the whole texture scaled into the rectangle. The texture stays the one of the application, which keeps it
     *  alive until ClearOgreNextTexture() or until the context is gone. False when the widget is not in a context
     *  of RmlUiOgreNext or the texture is NULL
     */
    static bool SetOgreNextTexture( GUI::CDrawSurface& widget  ,
                                    Ogre::TextureGpu* texture  ,
                                    const GUI::CRect& target   );

    /** The widget no longer shows a texture: its drawing is cleared and the texture let go */
    static bool ClearOgreNextTexture( GUI::CDrawSurface& widget );

    /** The texture the widget shows, NULL for none */
    static Ogre::TextureGpu* GetOgreNextTexture( const GUI::CDrawSurface& widget );

    private:

    CRmlUIOgreNextRenderContext( void );                                                /**< not implemented: static functions only */
    CRmlUIOgreNextRenderContext( const CRmlUIOgreNextRenderContext& src );              /**< not implemented */
    CRmlUIOgreNextRenderContext& operator=( const CRmlUIOgreNextRenderContext& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */


#endif /* GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTRENDERCONTEXT_H ? */
