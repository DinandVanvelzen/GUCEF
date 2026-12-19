/*
 *  pluginglueOGRE: the triangles of meshes on the CPU, loaded once per mesh name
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

#include "OgreBitwise.h"
#include "OgreException.h"
#include "OgreHardwareBuffer.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"
#include "OgreMeshSerializer.h"
#include "OgreResourceGroupManager.h"
#include "OgreSubMesh.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#include "pluginglueOGRE_CMeshTriangleCache.h"
#define GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads up to 'count' values of an element of a vertex into 'out'; the float, half float and packed types of normals, tangents and texture coordinates, false for others */
bool
ReadElement( const Ogre::VertexElement& element, const UInt8* vertex, Float32* out, UInt32 count )
{GUCEF_TRACE;

    const UInt8* data = vertex + element.getOffset();
    const UInt32 available = (UInt32) Ogre::VertexElement::getTypeCount( element.getType() );
    const UInt32 n = available < count ? available : count;
    switch ( element.getType() )
    {
        case Ogre::VET_FLOAT1:
        case Ogre::VET_FLOAT2:
        case Ogre::VET_FLOAT3:
        case Ogre::VET_FLOAT4:
        {
            const float* f = reinterpret_cast< const float* >( data );
            for ( UInt32 i=0; i<n; ++i )
                out[ i ] = f[ i ];
            return true;
        }
        case Ogre::VET_HALF1:
        case Ogre::VET_HALF2:
        case Ogre::VET_HALF3:
        case Ogre::VET_HALF4:
        {
            const Ogre::uint16* h = reinterpret_cast< const Ogre::uint16* >( data );
            for ( UInt32 i=0; i<n; ++i )
                out[ i ] = Ogre::Bitwise::halfToFloat( h[ i ] );
            return true;
        }
        case Ogre::VET_SHORT2_NORM:
        case Ogre::VET_USHORT2_NORM:
        {
            for ( UInt32 i=0; i<n; ++i )
            {
                UInt16 bits = 0;
                memcpy( &bits, data + i * sizeof( bits ), sizeof( bits ) );
                out[ i ] = Ogre::VET_USHORT2_NORM == element.getType() ? (Float32) bits / 65535.0f : Ogre::Math::Clamp( (Float32) (Int16) bits / 32767.0f, -1.0f, 1.0f );
            }
            return true;
        }
        case Ogre::VET_INT_10_10_10_2_NORM:
        {
            UInt32 bits = 0;
            memcpy( &bits, data, sizeof( bits ) );
            for ( UInt32 i=0; i<3 && i<count; ++i )
            {
                const Int32 value = (Int32) ( bits << ( 22 - 10 * i ) ) >> 22;
                out[ i ] = Ogre::Math::Clamp( (Float32) value / 511.0f, -1.0f, 1.0f );
            }
            if ( count > 3 )
                out[ 3 ] = 0 != ( bits & 0x80000000u ) ? -1.0f : 1.0f;
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

/** The vertices of 'vertexData' that 'indices' (of a triangle list) use, appended to 'submesh' with remapped indices */
bool
CopyTriangles( const Ogre::VertexData& vertexData, const Ogre::IndexData* indexData, CMeshTriangleCache::SSubMesh& submesh, CORE::CString& problem )
{GUCEF_TRACE;

    const Ogre::VertexDeclaration* declaration = vertexData.vertexDeclaration;
    const Ogre::VertexElement* position = declaration->findElementBySemantic( Ogre::VES_POSITION );
    if ( GUCEF_NULL == position )
    {
        problem = "a submesh has no positions";
        return false;
    }
    const Ogre::VertexElement* normal = declaration->findElementBySemantic( Ogre::VES_NORMAL );
    const Ogre::VertexElement* tangent = declaration->findElementBySemantic( Ogre::VES_TANGENT );
    const Ogre::VertexElement* uv = declaration->findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, 0 );
    const Ogre::VertexElement* elements[ 4 ] = { position, normal, tangent, uv };

    // the buffers of the elements, read once
    GUCEF::vector< GUCEF::vector< UInt8 > > bufferData( 4 );
    for ( UInt32 e=0; e<4; ++e )
    {
        if ( GUCEF_NULL == elements[ e ] )
            continue;
        const Ogre::HardwareVertexBufferSharedPtr& buffer = vertexData.vertexBufferBinding->getBuffer( elements[ e ]->getSource() );
        bufferData[ e ].resize( buffer->getSizeInBytes() );
        if ( !bufferData[ e ].empty() )
            buffer->readData( 0, buffer->getSizeInBytes(), &bufferData[ e ][ 0 ] );
    }

    const size_t base = submesh.vertices.size();
    submesh.vertices.resize( base + vertexData.vertexCount );
    for ( size_t v=0; v<vertexData.vertexCount; ++v )
    {
        CDecalClipper::SVertex& out = submesh.vertices[ base + v ];
        for ( UInt32 e=0; e<4; ++e )
        {
            if ( GUCEF_NULL == elements[ e ] )
                continue;
            const Ogre::HardwareVertexBufferSharedPtr& buffer = vertexData.vertexBufferBinding->getBuffer( elements[ e ]->getSource() );
            const UInt8* vertex = &bufferData[ e ][ 0 ] + ( vertexData.vertexStart + v ) * buffer->getVertexSize();
            Float32* target = 0 == e ? out.position : ( 1 == e ? out.normal : ( 2 == e ? out.tangent : out.uv0 ) );
            ReadElement( *elements[ e ], vertex, target, 0 == e || 1 == e ? 3 : ( 2 == e ? 4 : 2 ) );
        }
    }

    if ( GUCEF_NULL == indexData || 0 == indexData->indexCount )
    {
        // not indexed: the vertices in order
        for ( size_t v=0; v + 2 < vertexData.vertexCount; v += 3 )
        {
            submesh.indices.push_back( (UInt32) ( base + v ) );
            submesh.indices.push_back( (UInt32) ( base + v + 1 ) );
            submesh.indices.push_back( (UInt32) ( base + v + 2 ) );
        }
        return true;
    }
    const Ogre::HardwareIndexBufferSharedPtr& buffer = indexData->indexBuffer;
    GUCEF::vector< UInt8 > indexBytes( indexData->indexCount * buffer->getIndexSize() );
    buffer->readData( indexData->indexStart * buffer->getIndexSize(), indexBytes.size(), &indexBytes[ 0 ] );
    const bool is32 = Ogre::HardwareIndexBuffer::IT_32BIT == buffer->getType();
    for ( size_t i=0; i + 2 < indexData->indexCount; i += 3 )
    {
        for ( UInt32 k=0; k<3; ++k )
        {
            const size_t at = i + k;
            const UInt32 index = is32 ? reinterpret_cast< const Ogre::uint32* >( &indexBytes[ 0 ] )[ at ]
                                      : reinterpret_cast< const Ogre::uint16* >( &indexBytes[ 0 ] )[ at ];
            if ( index >= vertexData.vertexCount )
            {
                problem = "an index is beyond the vertices of its submesh";
                return false;
            }
            submesh.indices.push_back( (UInt32) ( base + index ) );
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshTriangleCache::CMeshTriangleCache( void )
    : m_meshes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshTriangleCache::~CMeshTriangleCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMeshTriangleCache::GetTriangles( const CORE::CString& meshName, const CORE::CString& resourceGroup, const TSubMeshVector*& submeshes, CORE::CString& problem )
{GUCEF_TRACE;

    submeshes = GUCEF_NULL;
    const CORE::CString key = meshName + "|" + resourceGroup;
    TMeshMap::const_iterator found = m_meshes.find( key );
    if ( found != m_meshes.end() )
    {
        submeshes = &found->second;
        return true;
    }

    if ( GUCEF_NULL == Ogre::ResourceGroupManager::getSingletonPtr() || GUCEF_NULL == Ogre::MeshManager::getSingletonPtr() )
    {
        problem = "CMeshTriangleCache::GetTriangles: the mesh " + meshName + " cannot be read: there is no Ogre Root";
        return false;
    }

    static UInt32 counter = 0;
    const Ogre::String tempName = ( "GucefMeshTriangleCache/" + CORE::ToString( ++counter ) + "/" + meshName ).STL_String();
    Ogre::MeshPtr mesh;
    TSubMeshVector result;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( meshName.STL_String(), resourceGroup.STL_String() );
        mesh = Ogre::MeshManager::getSingleton().createManual( tempName, resourceGroup.STL_String() );
        // CPU only buffers: no render system is needed and nothing goes to the GPU
        mesh->setVertexBufferPolicy( Ogre::HBU_CPU_ONLY, false );
        mesh->setIndexBufferPolicy( Ogre::HBU_CPU_ONLY, false );
        Ogre::MeshSerializer serializer;
        serializer.importMesh( stream, mesh.get() );

        for ( UInt16 s=0; s<mesh->getNumSubMeshes(); ++s )
        {
            const Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
            SSubMesh submesh;
            submesh.materialName = subMesh->getMaterialName();
            const Ogre::VertexData* vertexData = subMesh->useSharedVertices ? mesh->sharedVertexData : subMesh->vertexData;
            if ( Ogre::RenderOperation::OT_TRIANGLE_LIST != subMesh->operationType || GUCEF_NULL == vertexData )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CMeshTriangleCache: Submesh " << s << " of " << meshName << " is not a triangle list: decals leave it out" );
                result.push_back( submesh );
                continue;
            }
            CORE::CString failure;
            if ( !CopyTriangles( *vertexData, subMesh->indexData, submesh, failure ) )
            {
                problem = "CMeshTriangleCache::GetTriangles: the mesh " + meshName + ": " + failure;
                Ogre::MeshManager::getSingleton().remove( mesh );
                return false;
            }
            result.push_back( submesh );
        }
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CMeshTriangleCache::GetTriangles: the mesh " + meshName + " cannot be read: " + CORE::CString( e.getDescription() );
        if ( mesh )
            Ogre::MeshManager::getSingleton().remove( mesh );
        return false;
    }
    TSubMeshVector& stored = m_meshes[ key ];
    stored.swap( result );
    submeshes = &stored;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshTriangleCache::Clear( void )
{GUCEF_TRACE;

    m_meshes.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshTriangleCache::GetCachedMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_meshes.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
