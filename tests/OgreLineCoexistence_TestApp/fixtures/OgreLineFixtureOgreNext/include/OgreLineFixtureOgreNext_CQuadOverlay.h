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

#ifndef OGRELINEFIXTUREOGRENEXT_CQUADOVERLAY_H
#define OGRELINEFIXTUREOGRENEXT_CQUADOVERLAY_H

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

#ifndef GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#include "guidriverOgreNext_CIOgreNextWindowOverlay.h"
#define GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRENEXT_CIOGRENEXTWINDOWOVERLAY_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#include "guidriverOgreNext_COgreNextGuiMaterial.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */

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

/** The overlay of a fixture window: a flat quad and a quad with a texture, drawn with the GUI material of guidriverOgreNext */
class CQuadOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    CQuadOverlay( void );

    virtual ~CQuadOverlay() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the material for the render system; the caller makes the OgreNext line the owner of the context */
    bool Initialize( Ogre::RenderSystem* renderSystem );

    /** The flat quad, replacing the one that was set */
    bool SetFlatQuad( Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b );

    /** The quad with the texture, replacing the one that was set. A NULL texture takes the quad out */
    bool SetTexturedQuad( Ogre::TextureGpu* texture, Int32 x, Int32 y, UInt32 width, UInt32 height );

    /** Lets go of the quads, the texture pointer and the material */
    void Release( void );

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CQuadOverlay( const CQuadOverlay& src );                /**< not implemented */
    CQuadOverlay& operator=( const CQuadOverlay& src );     /**< not implemented */

    bool BuildGeometry( void );

    void DestroyGeometry( void );

    private:

    GUIDRIVEROGRENEXT::COgreNextGuiMaterial m_material;
    Ogre::RenderSystem* m_renderSystem;
    Ogre::VertexBufferPacked* m_vertexBuffer;
    Ogre::IndexBufferPacked* m_indexBuffer;
    Ogre::VertexArrayObject* m_vao;
    Ogre::TextureGpu* m_texture;
    bool m_hasFlatQuad;
    bool m_hasTexturedQuad;
    Int32 m_flatRect[ 4 ];
    UInt8 m_flatColour[ 3 ];
    Int32 m_texturedRect[ 4 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRENEXT */
}; /* namespace GUCEF */

#endif /* OGRELINEFIXTUREOGRENEXT_CQUADOVERLAY_H ? */
