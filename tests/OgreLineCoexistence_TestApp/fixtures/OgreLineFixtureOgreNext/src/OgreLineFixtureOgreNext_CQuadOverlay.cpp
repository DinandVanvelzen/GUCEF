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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include <OgreRenderSystem.h>
#include <OgreTextureGpu.h>
#include <Vao/OgreVaoManager.h>
#include <Vao/OgreVertexArrayObject.h>

#include "OgreLineFixtureOgreNext_CQuadOverlay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OGRELINEFIXTUREOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CQuadOverlay::CQuadOverlay( void )
    : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
    , m_material( GUIDRIVEROGRENEXT::COgreNextGuiMaterial::BLENDMODE_PREMULTIPLIED )
    , m_renderSystem( GUCEF_NULL )
    , m_vertexBuffer( GUCEF_NULL )
    , m_indexBuffer( GUCEF_NULL )
    , m_vao( GUCEF_NULL )
    , m_texture( GUCEF_NULL )
    , m_hasFlatQuad( false )
    , m_hasTexturedQuad( false )
{GUCEF_TRACE;

    memset( m_flatRect, 0, sizeof( m_flatRect ) );
    memset( m_flatColour, 0, sizeof( m_flatColour ) );
    memset( m_texturedRect, 0, sizeof( m_texturedRect ) );
}

/*-------------------------------------------------------------------------*/

CQuadOverlay::~CQuadOverlay()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::Initialize( Ogre::RenderSystem* renderSystem )
{GUCEF_TRACE;

    m_renderSystem = renderSystem;
    return m_material.Initialize( renderSystem );
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::SetFlatQuad( Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    m_hasFlatQuad = true;
    m_flatRect[ 0 ] = x;
    m_flatRect[ 1 ] = y;
    m_flatRect[ 2 ] = (Int32) width;
    m_flatRect[ 3 ] = (Int32) height;
    m_flatColour[ 0 ] = r;
    m_flatColour[ 1 ] = g;
    m_flatColour[ 2 ] = b;
    return BuildGeometry();
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::SetTexturedQuad( Ogre::TextureGpu* texture, Int32 x, Int32 y, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_texture = texture;
    m_hasTexturedQuad = GUCEF_NULL != texture;
    m_texturedRect[ 0 ] = x;
    m_texturedRect[ 1 ] = y;
    m_texturedRect[ 2 ] = (Int32) width;
    m_texturedRect[ 3 ] = (Int32) height;
    return BuildGeometry();
}

/*-------------------------------------------------------------------------*/

void
CQuadOverlay::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return;
    DestroyGeometry();
    m_hasFlatQuad = false;
    m_hasTexturedQuad = false;
    m_texture = GUCEF_NULL;
    m_material.Release();
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CQuadOverlay::DestroyGeometry( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return;
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    if ( GUCEF_NULL != m_vao )
        vaoManager->destroyVertexArrayObject( m_vao );
    m_vao = GUCEF_NULL;
    if ( GUCEF_NULL != m_indexBuffer )
        vaoManager->destroyIndexBuffer( m_indexBuffer );
    m_indexBuffer = GUCEF_NULL;
    if ( GUCEF_NULL != m_vertexBuffer )
        vaoManager->destroyVertexBuffer( m_vertexBuffer );
    m_vertexBuffer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CQuadOverlay::BuildGeometry( void )
{GUCEF_TRACE;

    DestroyGeometry();
    if ( GUCEF_NULL == m_renderSystem )
        return false;

    /** Memory layout of one vertex in the vertex buffer */
    struct SVertex
    {
        float x, y;
        UInt8 colour[ 4 ];
        float u, v;
    };

    // the flat quad takes the first four vertices and the quad with the texture the next four, whether they are drawn or not
    SVertex vertices[ 8 ];
    for ( UInt32 quad=0; quad<2; ++quad )
    {
        const Int32* rect = 0 == quad ? m_flatRect : m_texturedRect;
        const float xs[ 4 ] = { (float) rect[ 0 ], (float) ( rect[ 0 ] + rect[ 2 ] ), (float) ( rect[ 0 ] + rect[ 2 ] ), (float) rect[ 0 ] };
        const float ys[ 4 ] = { (float) rect[ 1 ], (float) rect[ 1 ], (float) ( rect[ 1 ] + rect[ 3 ] ), (float) ( rect[ 1 ] + rect[ 3 ] ) };
        const float us[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
        const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<4; ++i )
        {
            SVertex& vertex = vertices[ quad * 4 + i ];
            vertex.x = xs[ i ];
            vertex.y = ys[ i ];
            vertex.colour[ 0 ] = 0 == quad ? m_flatColour[ 0 ] : 255;
            vertex.colour[ 1 ] = 0 == quad ? m_flatColour[ 1 ] : 255;
            vertex.colour[ 2 ] = 0 == quad ? m_flatColour[ 2 ] : 255;
            vertex.colour[ 3 ] = 255;
            vertex.u = us[ i ];
            vertex.v = vs[ i ];
        }
    }

    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    if ( sizeof( SVertex ) != 20 )
        return false;
    m_vertexBuffer = vaoManager->createVertexBuffer( elements, 8, Ogre::BT_IMMUTABLE, vertices, false );
    static GUCEF::UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    m_indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 6, Ogre::BT_IMMUTABLE, quadIndices, false );
    Ogre::VertexBufferPackedVec vertexBuffers;
    vertexBuffers.push_back( m_vertexBuffer );
    m_vao = vaoManager->createVertexArrayObject( vertexBuffers, m_indexBuffer, Ogre::OT_TRIANGLE_LIST );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CQuadOverlay::GetOverlayOrder( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CQuadOverlay::RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vao || ( !m_hasFlatQuad && !m_hasTexturedQuad ) )
        return;
    if ( !m_material.BeginDrawing( drawContext ) )
        return;
    if ( m_hasFlatQuad )
    {
        m_material.SetTexture( GUCEF_NULL );
        m_material.Render( m_vao, 0, 6, 0 );
    }
    if ( m_hasTexturedQuad )
    {
        m_material.SetTexture( m_texture );
        m_material.Render( m_vao, 0, 6, 4 );
    }
    m_material.EndDrawing();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRENEXT */
}; /* namespace GUCEF */
