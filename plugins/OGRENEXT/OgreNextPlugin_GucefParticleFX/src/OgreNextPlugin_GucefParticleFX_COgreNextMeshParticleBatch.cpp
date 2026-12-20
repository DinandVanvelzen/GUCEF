/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#include <math.h>
#include <string.h>

#include "OgreMesh2.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreVertexIndexData.h"
#include "OgreHlmsManager.h"
#include "OgreHlms.h"
#include "OgreRoot.h"

#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshParticleBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Puts the direction 'v' moved by the 3 x 3 matrix, with the length 1, at 'out' */
void
PutDirection( const float m[ 9 ], const float* v, float* out )
{GUCEF_TRACE;

    float length = 0.0f;
    for ( Ogre::uint32 i=0; i<3; ++i )
    {
        out[ i ] = m[ i * 3 ] * v[ 0 ] + m[ i * 3 + 1 ] * v[ 1 ] + m[ i * 3 + 2 ] * v[ 2 ];
        length += out[ i ] * out[ i ];
    }
    length = sqrtf( length );
    for ( Ogre::uint32 i=0; i<3 && length > 0.0f; ++i )
        out[ i ] /= length;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextMeshParticleBatch::COgreNextMeshParticleBatch( void )
    : Ogre::Renderable()
    , m_geometry()
    , m_vertexData( GUCEF_NULL )
    , m_indexData( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_vertexSize( 0 )
    , m_particleCount( 0 )
    , m_capacity( 0 )
    , m_vertices()
    , m_indices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMeshParticleBatch::~COgreNextMeshParticleBatch()
{GUCEF_TRACE;

    OGRE_DELETE m_vertexData;
    OGRE_DELETE m_indexData;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMeshParticleBatch::Load( const Ogre::Mesh& mesh, Ogre::uint32 subMesh, Ogre::uint32 lod )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_vertexData || !m_geometry.Load( mesh, subMesh, lod ) )
        return false;
    m_vertexData = OGRE_NEW Ogre::v1::VertexData( GUCEF_NULL );
    m_indexData = OGRE_NEW Ogre::v1::IndexData();
    Ogre::v1::VertexDeclaration& declaration = *m_vertexData->vertexDeclaration;
    size_t offset = 0;
    declaration.addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += 3 * sizeof( float );
    if ( !m_geometry.GetNormals().empty() )
    {
        declaration.addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        offset += 3 * sizeof( float );
        if ( !m_geometry.GetTangents().empty() )
        {
            declaration.addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TANGENT );
            offset += 4 * sizeof( float );
        }
    }
    declaration.addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_DIFFUSE );
    offset += 4 * sizeof( float );
    static const Ogre::VertexElementType types[ 4 ] = { Ogre::VET_FLOAT1, Ogre::VET_FLOAT2, Ogre::VET_FLOAT3, Ogre::VET_FLOAT4 };
    const GUCEF::vector< Ogre::uint32 >& texCoords = m_geometry.GetTexCoordSizes();
    for ( size_t t=0; t<texCoords.size(); ++t )
    {
        declaration.addElement( 0, offset, types[ texCoords[ t ] - 1 ], Ogre::VES_TEXTURE_COORDINATES, (unsigned short) t );
        offset += texCoords[ t ] * sizeof( float );
    }
    m_vertexSize = (Ogre::uint32) ( offset / sizeof( float ) );
    m_vertexData->vertexStart = 0;
    m_vertexData->vertexCount = 0;
    m_indexData->indexStart = 0;
    m_indexData->indexCount = 0;
    Grow( 16 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshParticleBatch::Grow( Ogre::uint32 particleCount )
{GUCEF_TRACE;

    Ogre::uint32 capacity = 0 == m_capacity ? 16 : m_capacity;
    while ( capacity < particleCount )
        capacity *= 2;
    if ( capacity == m_capacity )
        return;
    m_capacity = capacity;
    Ogre::v1::HardwareBufferManager& manager = Ogre::v1::HardwareBufferManager::getSingleton();
    m_vertexData->vertexBufferBinding->setBinding( 0, manager.createVertexBuffer( m_vertexSize * sizeof( float ), (size_t) capacity * m_geometry.GetVertexCount(),
                                                                                  Ogre::v1::HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE ) );
    m_indexData->indexBuffer = manager.createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_32BIT, (size_t) capacity * m_geometry.GetIndices().size(),
                                                          Ogre::v1::HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshParticleBatch::Begin( Ogre::Node* node )
{GUCEF_TRACE;

    m_node = node;
    m_particleCount = 0;
    m_vertices.clear();
    m_indices.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshParticleBatch::Add( const SMeshParticleResult& particle, const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const float* const rows = particle.rows;
    // the normals go with the inverse transpose, which is the matrix of the cofactors times the sign of the determinant here
    const float linear[ 9 ] = { rows[ 0 ], rows[ 1 ], rows[ 2 ], rows[ 4 ], rows[ 5 ], rows[ 6 ], rows[ 8 ], rows[ 9 ], rows[ 10 ] };
    float cofactors[ 9 ];
    for ( Ogre::uint32 r=0; r<3; ++r )
        for ( Ogre::uint32 c=0; c<3; ++c )
        {
            const Ogre::uint32 r1 = ( r + 1 ) % 3, r2 = ( r + 2 ) % 3, c1 = ( c + 1 ) % 3, c2 = ( c + 2 ) % 3;
            cofactors[ r * 3 + c ] = ( linear[ r1 * 3 + c1 ] * linear[ r2 * 3 + c2 ] - linear[ r1 * 3 + c2 ] * linear[ r2 * 3 + c1 ] ) * ( particle.isMirrored ? -1.0f : 1.0f );
        }

    const Ogre::uint32 vertexCount = m_geometry.GetVertexCount();
    const Ogre::uint32 firstVertex = m_particleCount * vertexCount;
    const size_t base = m_vertices.size();
    m_vertices.resize( base + (size_t) vertexCount * m_vertexSize );
    float* out = &m_vertices[ base ];
    const bool hasNormals = !m_geometry.GetNormals().empty();
    const bool hasTangents = hasNormals && !m_geometry.GetTangents().empty();
    const bool hasColours = !m_geometry.GetColours().empty();
    const GUCEF::vector< Ogre::uint32 >& texCoords = m_geometry.GetTexCoordSizes();
    for ( Ogre::uint32 v=0; v<vertexCount; ++v )
    {
        const float* const position = &m_geometry.GetPositions()[ (size_t) v * 3 ];
        for ( Ogre::uint32 r=0; r<3; ++r )
            *out++ = rows[ r * 4 ] * position[ 0 ] + rows[ r * 4 + 1 ] * position[ 1 ] + rows[ r * 4 + 2 ] * position[ 2 ] + rows[ r * 4 + 3 ];
        if ( hasNormals )
        {
            PutDirection( cofactors, &m_geometry.GetNormals()[ (size_t) v * 3 ], out );
            out += 3;
        }
        if ( hasTangents )
        {
            const float* const tangent = &m_geometry.GetTangents()[ (size_t) v * 4 ];
            PutDirection( linear, tangent, out );
            out[ 3 ] = particle.isMirrored ? -tangent[ 3 ] : tangent[ 3 ];
            out += 4;
        }
        for ( Ogre::uint32 c=0; c<4; ++c )
            *out++ = colour[ c ] * ( hasColours ? m_geometry.GetColours()[ (size_t) v * 4 + c ] : 1.0f );
        for ( size_t t=0; t<texCoords.size(); ++t )
        {
            const float* const texCoord = &m_geometry.GetTexCoords( t )[ (size_t) v * texCoords[ t ] ];
            for ( Ogre::uint32 i=0; i<texCoords[ t ]; ++i )
                *out++ = 0 == t && i < 2 ? particle.uvRect[ i ] + texCoord[ i ] * particle.uvRect[ i + 2 ] : texCoord[ i ];
        }
    }

    // a mirrored particle turns its triangles inside out: they are written the other way round
    const COgreNextParticleMeshGeometry::TIndexVector& indices = m_geometry.GetIndices();
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        m_indices.push_back( firstVertex + indices[ i ] );
        m_indices.push_back( firstVertex + indices[ particle.isMirrored ? i + 2 : i + 1 ] );
        m_indices.push_back( firstVertex + indices[ particle.isMirrored ? i + 1 : i + 2 ] );
    }
    ++m_particleCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMeshParticleBatch::End( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vertexData || 0 == m_particleCount || m_indices.empty() )
        return false;
    Grow( m_particleCount );
    m_vertexData->vertexBufferBinding->getBuffer( 0 )->writeData( 0, m_vertices.size() * sizeof( float ), &m_vertices[ 0 ], true );
    m_indexData->indexBuffer->writeData( 0, m_indices.size() * sizeof( Ogre::uint32 ), &m_indices[ 0 ], true );
    m_vertexData->vertexCount = (size_t) m_particleCount * m_geometry.GetVertexCount();
    m_indexData->indexCount = m_indices.size();
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextMeshParticleBatch::GetParticleCount( void ) const
{GUCEF_TRACE;

    return m_particleCount;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry&
COgreNextMeshParticleBatch::GetGeometry( void ) const
{GUCEF_TRACE;

    return m_geometry;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextMeshParticleBatch::GetVertexSize( void ) const
{GUCEF_TRACE;

    return m_vertexSize;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< float >&
COgreNextMeshParticleBatch::GetVertices( void ) const
{GUCEF_TRACE;

    return m_vertices;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Ogre::uint32 >&
COgreNextMeshParticleBatch::GetIndices( void ) const
{GUCEF_TRACE;

    return m_indices;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshParticleBatch::getRenderOperation( Ogre::v1::RenderOperation& op, bool /* casterPass */ )
{GUCEF_TRACE;

    op.operationType = Ogre::OT_TRIANGLE_LIST;
    op.useIndexes = true;
    op.vertexData = m_vertexData;
    op.indexData = m_indexData;
#if OGRE_DEBUG_MODE
    op.srcRenderable = this;
#endif
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshParticleBatch::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = GUCEF_NULL != m_node ? m_node->_getFullTransform() : Ogre::Matrix4::IDENTITY;
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
COgreNextMeshParticleBatch::getLights( void ) const
{GUCEF_TRACE;

    static const Ogre::LightList noLights;
    return noLights;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
