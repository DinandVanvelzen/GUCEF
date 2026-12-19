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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreLineFixtureOgre_CQuadOverlay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CQuadOverlay::CQuadOverlay( void )
    : GUIDRIVEROGRE::CIOgreWindowOverlay()
    , m_material( GUIDRIVEROGRE::COgreGuiMaterial::BLENDMODE_PREMULTIPLIED )
    , m_flatQuad()
    , m_texturedQuad()
    , m_texture()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CQuadOverlay::~CQuadOverlay()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::Initialize( void )
{GUCEF_TRACE;

    return m_material.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::SetFlatQuad( Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    return m_flatQuad.Build( (float) x, (float) y, (float) width, (float) height, r, g, b, 255 );
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::SetTexturedQuad( const Ogre::TexturePtr& texture, Int32 x, Int32 y, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_texturedQuad.Clear();
    m_texture = texture;
    if ( !texture )
        return true;
    return m_texturedQuad.Build( (float) x, (float) y, (float) width, (float) height, 255, 255, 255, 255 );
}

/*-------------------------------------------------------------------------*/

void
CQuadOverlay::Release( void )
{GUCEF_TRACE;

    m_flatQuad.Clear();
    m_texturedQuad.Clear();
    m_texture.reset();
    m_material.Release();
}

/*-------------------------------------------------------------------------*/

Int32
CQuadOverlay::GetOverlayOrder( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CQuadOverlay::RenderOverlay( Ogre::RenderSystem& renderSystem, Ogre::Viewport& viewport, Ogre::SceneManager* sceneManager, bool isCapture )
{GUCEF_TRACE;

    if ( !m_flatQuad.IsBuilt() && !m_texturedQuad.IsBuilt() )
        return;

    const Ogre::Matrix4 projection = GUIDRIVEROGRE::COgreGuiMaterial::MakeProjection( 0.0f, 0.0f, 1.0f, 1.0f,
        (UInt32) viewport.getActualWidth(), (UInt32) viewport.getActualHeight(), viewport.getTarget()->requiresTextureFlipping() );
    m_material.BeginDrawing( renderSystem, projection );
    if ( m_flatQuad.IsBuilt() )
    {
        m_material.SetTexture( renderSystem, Ogre::TexturePtr() );
        m_material.Render( renderSystem, m_flatQuad.GetOperation() );
    }
    if ( m_texturedQuad.IsBuilt() )
    {
        m_material.SetTexture( renderSystem, m_texture );
        m_material.Render( renderSystem, m_texturedQuad.GetOperation() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */
