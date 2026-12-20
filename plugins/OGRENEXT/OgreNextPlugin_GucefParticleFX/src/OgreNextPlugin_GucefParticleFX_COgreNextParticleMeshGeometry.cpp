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

#include <string.h>

#include "OgreSubMesh2.h"
#include "OgreBitwise.h"
#include "OgreQuaternion.h"
#include "Vao/OgreAsyncTicket.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVertexBufferPacked.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextPlugin_GucefParticleFX_COgreNextParticleMeshGeometry.h"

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

/** The numbers of a vertex element, 0 to 4 of them; false for a format that is not known */
bool
ReadElement( Ogre::VertexElementType type, const Ogre::uint8* data, float values[ 4 ], Ogre::uint32& count )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = 0.0f;
    values[ 3 ] = 1.0f;
    switch ( type )
    {
        case Ogre::VET_FLOAT1:
        case Ogre::VET_FLOAT2:
        case Ogre::VET_FLOAT3:
        case Ogre::VET_FLOAT4:
        {
            count = Ogre::VET_FLOAT1 == type ? 1 : ( Ogre::VET_FLOAT2 == type ? 2 : ( Ogre::VET_FLOAT3 == type ? 3 : 4 ) );
            memcpy( values, data, count * sizeof( float ) );
            return true;
        }
        case Ogre::VET_HALF2:
        case Ogre::VET_HALF4:
        {
            count = Ogre::VET_HALF2 == type ? 2 : 4;
            for ( Ogre::uint32 i=0; i<count; ++i )
            {
                Ogre::uint16 half = 0;
                memcpy( &half, data + i * 2, 2 );
                values[ i ] = Ogre::Bitwise::halfToFloat( half );
            }
            return true;
        }
        case Ogre::VET_SHORT2_SNORM:
        case Ogre::VET_SHORT4_SNORM:
        {
            count = Ogre::VET_SHORT2_SNORM == type ? 2 : 4;
            for ( Ogre::uint32 i=0; i<count; ++i )
            {
                Ogre::int16 fixed = 0;
                memcpy( &fixed, data + i * 2, 2 );
                values[ i ] = Ogre::Bitwise::snorm16ToFloat( fixed );
            }
            return true;
        }
        case Ogre::VET_USHORT2_NORM:
        case Ogre::VET_USHORT4_NORM:
        {
            count = Ogre::VET_USHORT2_NORM == type ? 2 : 4;
            for ( Ogre::uint32 i=0; i<count; ++i )
            {
                Ogre::uint16 fixed = 0;
                memcpy( &fixed, data + i * 2, 2 );
                values[ i ] = fixed / 65535.0f;
            }
            return true;
        }
        case Ogre::VET_COLOUR:
        case Ogre::VET_COLOUR_ABGR:
        case Ogre::VET_UBYTE4_NORM:
        {
            count = 4;
            for ( Ogre::uint32 i=0; i<4; ++i )
                values[ i ] = data[ i ] / 255.0f;
            return true;
        }
        case Ogre::VET_COLOUR_ARGB:
        {
            count = 4;
            values[ 0 ] = data[ 2 ] / 255.0f;
            values[ 1 ] = data[ 1 ] / 255.0f;
            values[ 2 ] = data[ 0 ] / 255.0f;
            values[ 3 ] = data[ 3 ] / 255.0f;
            return true;
        }
        default:
            return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextParticleMeshGeometry::COgreNextParticleMeshGeometry( void )
    : m_vertexCount( 0 )
    , m_positions()
    , m_normals()
    , m_tangents()
    , m_colours()
    , m_texCoordSizes()
    , m_texCoords()
    , m_indices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextParticleMeshGeometry::Clear( void )
{GUCEF_TRACE;

    m_vertexCount = 0;
    m_positions.clear();
    m_normals.clear();
    m_tangents.clear();
    m_colours.clear();
    m_texCoordSizes.clear();
    m_texCoords.clear();
    m_indices.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextParticleMeshGeometry::LoadVertices( const Ogre::VertexBufferPacked& buffer, const Ogre::uint8* data )
{GUCEF_TRACE;

    const Ogre::VertexElement2Vec& elements = buffer.getVertexElements();
    const size_t stride = buffer.getBytesPerElement();
    size_t offset = 0;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        const Ogre::VertexElement2& element = elements[ e ];
        const size_t start = offset;
        offset += Ogre::v1::VertexElement::getTypeSize( element.mType );
        TFloatVector* target = GUCEF_NULL;
        Ogre::uint32 wanted = 3;
        const bool isQuaternion = Ogre::VES_NORMAL == element.mSemantic && Ogre::VET_SHORT4_SNORM == element.mType;
        float values[ 4 ];
        Ogre::uint32 count = 0;
        switch ( element.mSemantic )
        {
            case Ogre::VES_POSITION: target = &m_positions; break;
            case Ogre::VES_NORMAL: target = &m_normals; break;
            case Ogre::VES_TANGENT: target = &m_tangents; wanted = 4; break;
            case Ogre::VES_DIFFUSE: target = &m_colours; wanted = 4; break;
            case Ogre::VES_TEXTURE_COORDINATES:
            {
                if ( !ReadElement( element.mType, data + start, values, count ) )
                    return false;
                wanted = count;
                m_texCoordSizes.push_back( count );
                m_texCoords.push_back( TFloatVector() );
                target = &m_texCoords.back();
                break;
            }
            default: continue;
        }
        target->resize( (size_t) m_vertexCount * wanted );
        if ( isQuaternion )
            m_tangents.resize( (size_t) m_vertexCount * 4 );
        for ( Ogre::uint32 v=0; v<m_vertexCount; ++v )
        {
            if ( !ReadElement( element.mType, data + v * stride + start, values, count ) )
                return false;
            if ( isQuaternion )
            {
                // x y z w of the frame of the normal, the tangent and the bitangent, whose sign is that of w
                const Ogre::Quaternion frame( values[ 3 ], values[ 0 ], values[ 1 ], values[ 2 ] );
                const Ogre::Vector3 normal = frame.xAxis();
                const Ogre::Vector3 tangent = frame.yAxis();
                for ( Ogre::uint32 i=0; i<3; ++i )
                {
                    m_normals[ (size_t) v * 3 + i ] = normal[ i ];
                    m_tangents[ (size_t) v * 4 + i ] = tangent[ i ];
                }
                m_tangents[ (size_t) v * 4 + 3 ] = values[ 3 ] < 0.0f ? -1.0f : 1.0f;
                continue;
            }
            for ( Ogre::uint32 i=0; i<wanted; ++i )
                (*target)[ (size_t) v * wanted + i ] = values[ i ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextParticleMeshGeometry::Load( const Ogre::Mesh& mesh, Ogre::uint32 subMesh, Ogre::uint32 lod )
{GUCEF_TRACE;

    Clear();
    if ( subMesh >= mesh.getNumSubMeshes() || mesh.getSubMesh( subMesh )->mVao[ Ogre::VpNormal ].empty() )
        return false;
    const Ogre::VertexArrayObjectArray& levels = mesh.getSubMesh( subMesh )->mVao[ Ogre::VpNormal ];
    const Ogre::VertexArrayObject* vao = levels[ lod < levels.size() ? lod : levels.size() - 1 ];
    if ( Ogre::OT_TRIANGLE_LIST != vao->getOperationType() || vao->getVertexBuffers().empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: submesh " << subMesh << " of " << mesh.getName() << " is no list of triangles" );
        return false;
    }

    const Ogre::VertexBufferPackedVec& buffers = vao->getVertexBuffers();
    m_vertexCount = (Ogre::uint32) buffers[ 0 ]->getNumElements();
    bool ok = m_vertexCount > 0;
    for ( size_t b=0; b<buffers.size() && ok; ++b )
    {
        Ogre::AsyncTicketPtr ticket;
        const void* data = buffers[ b ]->getShadowCopy();
        if ( GUCEF_NULL == data )
        {
            ticket = buffers[ b ]->readRequest( 0, buffers[ b ]->getNumElements() );
            data = ticket->map();
        }
        ok = buffers[ b ]->getNumElements() == m_vertexCount && LoadVertices( *buffers[ b ], static_cast< const Ogre::uint8* >( data ) );
        if ( ticket )
            ticket->unmap();
    }
    if ( !ok || m_positions.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the vertices of submesh " << subMesh << " of " << mesh.getName() << " are in a format that cannot be read" );
        Clear();
        return false;
    }

    // the part of the indices that the submesh draws
    const Ogre::uint32 first = vao->getPrimitiveStart();
    const Ogre::uint32 count = vao->getPrimitiveCount();
    m_indices.resize( count );
    Ogre::IndexBufferPacked* indices = vao->getIndexBuffer();
    if ( GUCEF_NULL == indices )
    {
        for ( Ogre::uint32 i=0; i<count; ++i )
            m_indices[ i ] = first + i;
    }
    else
    {
        Ogre::AsyncTicketPtr ticket;
        const void* data = indices->getShadowCopy();
        if ( GUCEF_NULL == data )
        {
            ticket = indices->readRequest( 0, indices->getNumElements() );
            data = ticket->map();
        }
        const bool is32 = Ogre::IndexBufferPacked::IT_32BIT == indices->getIndexType();
        for ( Ogre::uint32 i=0; i<count; ++i )
            m_indices[ i ] = is32 ? static_cast< const Ogre::uint32* >( data )[ first + i ] : static_cast< const Ogre::uint16* >( data )[ first + i ];
        if ( ticket )
            ticket->unmap();
    }
    for ( size_t i=0; i<m_indices.size(); ++i )
        if ( m_indices[ i ] >= m_vertexCount )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: an index of submesh " << subMesh << " of " << mesh.getName() << " is beyond its vertices" );
            Clear();
            return false;
        }
    return !m_indices.empty();
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextParticleMeshGeometry::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TFloatVector&
COgreNextParticleMeshGeometry::GetPositions( void ) const
{GUCEF_TRACE;

    return m_positions;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TFloatVector&
COgreNextParticleMeshGeometry::GetNormals( void ) const
{GUCEF_TRACE;

    return m_normals;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TFloatVector&
COgreNextParticleMeshGeometry::GetTangents( void ) const
{GUCEF_TRACE;

    return m_tangents;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TFloatVector&
COgreNextParticleMeshGeometry::GetColours( void ) const
{GUCEF_TRACE;

    return m_colours;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Ogre::uint32 >&
COgreNextParticleMeshGeometry::GetTexCoordSizes( void ) const
{GUCEF_TRACE;

    return m_texCoordSizes;
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TFloatVector&
COgreNextParticleMeshGeometry::GetTexCoords( size_t element ) const
{GUCEF_TRACE;

    return m_texCoords[ element ];
}

/*-------------------------------------------------------------------------*/

const COgreNextParticleMeshGeometry::TIndexVector&
COgreNextParticleMeshGeometry::GetIndices( void ) const
{GUCEF_TRACE;

    return m_indices;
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
