/*
 *  OgreLineFixtureOgre: fixture plugin of the coexistence test, drives Ogre 1.x without Ogre types in its interface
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

#ifndef OGRELINEFIXTUREOGRE_CQUADOVERLAY_H
#define OGRELINEFIXTUREOGRE_CQUADOVERLAY_H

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

#ifndef GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H
#include "guidriverOgre_CIOgreWindowOverlay.h"
#define GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H
#endif /* GUIDRIVEROGRE_CIOGREWINDOWOVERLAY_H ? */

#ifndef GUIDRIVEROGRE_COGREGUIMATERIAL_H
#include "guidriverOgre_COgreGuiMaterial.h"
#define GUIDRIVEROGRE_COGREGUIMATERIAL_H
#endif /* GUIDRIVEROGRE_COGREGUIMATERIAL_H ? */

#include "OgreLineFixtureOgre_CQuadBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The overlay of a fixture window: a flat quad and a quad with a texture, drawn with the GUI material of guidriverOgre */
class CQuadOverlay : public GUIDRIVEROGRE::CIOgreWindowOverlay
{
    public:

    CQuadOverlay( void );

    virtual ~CQuadOverlay() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the material; the caller makes the Ogre line the owner of the context */
    bool Initialize( void );

    /** The flat quad, replacing the one that was set */
    bool SetFlatQuad( Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b );

    /** The quad with the texture, replacing the one that was set. A texture without a pointer takes the quad out */
    bool SetTexturedQuad( const Ogre::TexturePtr& texture, Int32 x, Int32 y, UInt32 width, UInt32 height );

    /** Lets go of the quads, the texture and the material */
    void Release( void );

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RenderOverlay( Ogre::RenderSystem& renderSystem, Ogre::Viewport& viewport, Ogre::SceneManager* sceneManager, bool isCapture ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CQuadOverlay( const CQuadOverlay& src );                /**< not implemented */
    CQuadOverlay& operator=( const CQuadOverlay& src );     /**< not implemented */

    private:

    GUIDRIVEROGRE::COgreGuiMaterial m_material;
    CQuadBatch m_flatQuad;
    CQuadBatch m_texturedQuad;
    Ogre::TexturePtr m_texture;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */

#endif /* OGRELINEFIXTUREOGRE_CQUADOVERLAY_H ? */
