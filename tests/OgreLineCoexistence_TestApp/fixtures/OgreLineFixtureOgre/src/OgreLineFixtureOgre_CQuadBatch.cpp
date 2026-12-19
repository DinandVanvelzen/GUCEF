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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CQuadBatch::CQuadBatch( void )
    : m_vertexData( GUCEF_NULL )
    , m_indexData( GUCEF_NULL )
    , m_operation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CQuadBatch::~CQuadBatch()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CQuadBatch::Clear( void )
{GUCEF_TRACE;

    OGRE_DELETE m_vertexData;
    m_vertexData = GUCEF_NULL;
    OGRE_DELETE m_indexData;
    m_indexData = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CQuadBatch::IsBuilt( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_vertexData;
}

/*-------------------------------------------------------------------------*/

bool
CQuadBatch::Build( float x, float y, float width, float height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    Clear();

    /** Memory layout of one vertex in the vertex buffer */
    struct SVertex
    {
        float x, y;
        UInt8 colour[ 4 ];
        float u, v;
    };

    const float xs[ 4 ] = { x, x + width, x + width, x };
    const float ys[ 4 ] = { y, y, y + height, y + height };
    const float us[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
    const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
    SVertex vertices[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        vertices[ i ].x = xs[ i ];
        vertices[ i ].y = ys[ i ];
        vertices[ i ].colour[ 0 ] = r;
        vertices[ i ].colour[ 1 ] = g;
        vertices[ i ].colour[ 2 ] = b;
        vertices[ i ].colour[ 3 ] = a;
        vertices[ i ].u = us[ i ];
        vertices[ i ].v = vs[ i ];
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };

    Ogre::HardwareBufferManager& buffers = Ogre::HardwareBufferManager::getSingleton();
    m_vertexData = OGRE_NEW Ogre::VertexData();
    m_vertexData->vertexStart = 0;
    m_vertexData->vertexCount = 4;
    Ogre::VertexDeclaration* declaration = m_vertexData->vertexDeclaration;
    declaration->addElement( 0, 0, Ogre::VET_FLOAT2, Ogre::VES_POSITION );
    declaration->addElement( 0, 8, Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
    declaration->addElement( 0, 12, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
    Ogre::HardwareVertexBufferSharedPtr vertexBuffer = buffers.createVertexBuffer( sizeof( SVertex ), 4, Ogre::HBU_GPU_ONLY );
    vertexBuffer->writeData( 0, 4 * sizeof( SVertex ), vertices, true );
    m_vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );
    m_indexData = OGRE_NEW Ogre::IndexData();
    m_indexData->indexStart = 0;
    m_indexData->indexCount = 6;
    m_indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_32BIT, 6, Ogre::HBU_GPU_ONLY );
    m_indexData->indexBuffer->writeData( 0, 6 * sizeof( UInt32 ), indices, true );
    m_operation.vertexData = m_vertexData;
    m_operation.indexData = m_indexData;
    m_operation.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    m_operation.useIndexes = true;
    return true;
}

/*-------------------------------------------------------------------------*/

const Ogre::RenderOperation&
CQuadBatch::GetOperation( void ) const
{GUCEF_TRACE;

    return m_operation;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRELINEFIXTUREOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
