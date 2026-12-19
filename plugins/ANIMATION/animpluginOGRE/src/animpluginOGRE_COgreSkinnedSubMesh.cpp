/*
 *  animpluginOGRE: skins the vertices of a submesh on the CPU with the matrices of the skeleton of an entity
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

#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreVertexIndexData.h"
#include "OgreHardwareVertexBuffer.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreSkinnedSubMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes of a vertex buffer, read once per source */
class SSourceBytes
{
    public:

    GUCEF::vector< UInt8 > bytes;
    size_t stride;
    bool isRead;

    SSourceBytes( void ) : stride( 0 ), isRead( false ) {}
};

/** The bytes of the buffer bound to 'source'; false when the buffer cannot be read */
bool
GetSource( const Ogre::VertexData& data, unsigned short source, GUCEF::vector< SSourceBytes >& sources, const SSourceBytes*& found, CORE::CString& problem )
{GUCEF_TRACE;

    if ( sources.size() <= source )
        sources.resize( source + 1 );
    SSourceBytes& entry = sources[ source ];
    if ( !entry.isRead )
    {
        if ( !data.vertexBufferBinding->isBufferBound( source ) )
        {
            problem = "the vertex data has no buffer at source " + CORE::UInt32ToString( source );
            return false;
        }
        const Ogre::HardwareVertexBufferSharedPtr& buffer = data.vertexBufferBinding->getBuffer( source );
        entry.stride = buffer->getVertexSize();
        entry.bytes.resize( buffer->getSizeInBytes() );
        try
        {
            buffer->readData( 0, entry.bytes.size(), &entry.bytes[ 0 ] );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = CORE::CString( "the vertex buffer at source " ) + CORE::UInt32ToString( source ) + " cannot be read: " + e.getDescription().c_str();
            return false;
        }
        entry.isRead = true;
    }
    found = &entry;
    return true;
}

/** The address of an element of vertex 'vertex' */
const UInt8*
ElementAt( const SSourceBytes& source, const Ogre::VertexElement& element, UInt32 vertex )
{GUCEF_TRACE;

    return &source.bytes[ vertex * source.stride + element.getOffset() ];
}

}

/*-------------------------------------------------------------------------*/

COgreSkinnedSubMesh::COgreSkinnedSubMesh( void )
    : m_vertexCount( 0 )
    , m_influences( 0 )
    , m_hasNormals( false )
    , m_isRead( false )
    , m_positions()
    , m_normals()
    , m_handles()
    , m_weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreSkinnedSubMesh::Read( const Ogre::Mesh& mesh, UInt32 subMeshIndex, CORE::CString& problem )
{GUCEF_TRACE;

    m_isRead = false;
    m_vertexCount = 0;
    m_influences = 0;
    m_hasNormals = false;
    m_positions.clear();
    m_normals.clear();
    m_handles.clear();
    m_weights.clear();
    if ( subMeshIndex >= mesh.getNumSubMeshes() )
    {
        problem = "the mesh " + CORE::CString( mesh.getName().c_str() ) + " has no submesh " + CORE::UInt32ToString( subMeshIndex );
        return false;
    }
    const Ogre::SubMesh* subMesh = mesh.getSubMesh( (unsigned short) subMeshIndex );
    const Ogre::VertexData* sourceData = subMesh->useSharedVertices ? mesh.sharedVertexData : subMesh->vertexData;
    if ( GUCEF_NULL == sourceData )
    {
        problem = "the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + " has no vertex data";
        return false;
    }
    const Ogre::VertexData& data = *sourceData;
    const Ogre::VertexElement* position = data.vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
    if ( GUCEF_NULL == position || Ogre::VET_FLOAT3 != position->getType() )
    {
        problem = "the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + " has no position as 3 floats";
        return false;
    }
    const Ogre::VertexElement* normal = data.vertexDeclaration->findElementBySemantic( Ogre::VES_NORMAL );
    if ( GUCEF_NULL != normal && Ogre::VET_FLOAT3 != normal->getType() )
        normal = GUCEF_NULL;

    const UInt32 count = (UInt32) data.vertexCount;
    GUCEF::vector< SSourceBytes > sources;
    const SSourceBytes* source = GUCEF_NULL;
    const CORE::CString where = "the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + ": ";
    if ( !GetSource( data, position->getSource(), sources, source, problem ) )
    {
        problem = where + problem;
        return false;
    }
    m_positions.resize( (size_t) count * 3 );
    for ( UInt32 v=0; v<count; ++v )
        memcpy( &m_positions[ (size_t) v * 3 ], ElementAt( *source, *position, v ), 12 );
    m_normals.assign( (size_t) count * 3, 0.0f );
    if ( GUCEF_NULL != normal )
    {
        if ( !GetSource( data, normal->getSource(), sources, source, problem ) )
        {
            problem = where + problem;
            return false;
        }
        for ( UInt32 v=0; v<count; ++v )
            memcpy( &m_normals[ (size_t) v * 3 ], ElementAt( *source, *normal, v ), 12 );
        m_hasNormals = true;
    }
    m_vertexCount = count;
    if ( !ReadSkin( mesh, subMeshIndex, data, problem ) )
        return false;
    m_isRead = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinnedSubMesh::ReadSkin( const Ogre::Mesh& mesh, UInt32 subMeshIndex, const Ogre::VertexData& data, CORE::CString& problem )
{GUCEF_TRACE;

    const Ogre::VertexDeclaration& declaration = *data.vertexDeclaration;
    const Ogre::VertexElement* indices = declaration.findElementBySemantic( Ogre::VES_BLEND_INDICES );
    const Ogre::VertexElement* weights = declaration.findElementBySemantic( Ogre::VES_BLEND_WEIGHTS );
    if ( GUCEF_NULL == indices || GUCEF_NULL == weights )
        return true;
    if ( Ogre::VET_UBYTE4_NORM != weights->getType() && Ogre::VET_FLOAT4 != weights->getType() && Ogre::VET_FLOAT3 != weights->getType() && Ogre::VET_FLOAT2 != weights->getType() && Ogre::VET_FLOAT1 != weights->getType() )
    {
        problem = "the blend weights of the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + " are neither floats nor 4 normalised bytes";
        return false;
    }
    const bool isHandles = Ogre::VET_USHORT4 == indices->getType();
    if ( !isHandles && Ogre::VET_UBYTE4 != indices->getType() )
    {
        problem = "the blend indices of the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + " are neither 4 unsigned shorts (GUCEF_Skinning) nor 4 bytes (Ogre)";
        return false;
    }
    const Ogre::SubMesh* subMesh = mesh.getSubMesh( (unsigned short) subMeshIndex );
    // the vertices of a submesh that uses the shared vertex data of the mesh are skinned through the map of the mesh
    const Ogre::Mesh::IndexMap& blendMap = subMesh->useSharedVertices ? mesh.sharedBlendIndexToBoneIndexMap : subMesh->blendIndexToBoneIndexMap;

    // the groups: the first in the blend elements, then the pairs of texture coordinate sets of 4 unsigned shorts and 4 floats
    struct SGroup { const Ogre::VertexElement* indices; const Ogre::VertexElement* weights; };
    GUCEF::vector< SGroup > groups;
    SGroup first = { indices, weights };
    groups.push_back( first );
    if ( isHandles )
    {
        for ( unsigned short set=0; set+1<8; ++set )
        {
            const Ogre::VertexElement* handles = declaration.findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, set );
            const Ogre::VertexElement* groupWeights = declaration.findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( set + 1 ) );
            if ( GUCEF_NULL != handles && GUCEF_NULL != groupWeights && Ogre::VET_USHORT4 == handles->getType() && Ogre::VET_FLOAT4 == groupWeights->getType() && groups.size() < 4 )
            {
                SGroup group = { handles, groupWeights };
                groups.push_back( group );
                ++set;
            }
        }
    }
    m_influences = (UInt32) groups.size() * 4;
    m_handles.assign( (size_t) m_vertexCount * m_influences, 0 );
    m_weights.assign( (size_t) m_vertexCount * m_influences, 0.0f );

    GUCEF::vector< SSourceBytes > sources;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        const SSourceBytes* handleSource = GUCEF_NULL;
        const SSourceBytes* weightSource = GUCEF_NULL;
        if ( !GetSource( data, groups[ g ].indices->getSource(), sources, handleSource, problem ) || !GetSource( data, groups[ g ].weights->getSource(), sources, weightSource, problem ) )
        {
            problem = "the submesh " + CORE::UInt32ToString( subMeshIndex ) + " of the mesh " + CORE::CString( mesh.getName().c_str() ) + ": " + problem;
            return false;
        }
        const UInt32 weightCount = (UInt32) Ogre::VertexElement::getTypeCount( groups[ g ].weights->getType() );
        const bool isByteWeight = Ogre::VET_UBYTE4_NORM == groups[ g ].weights->getType();
        for ( UInt32 v=0; v<m_vertexCount; ++v )
        {
            const UInt8* handleAt = ElementAt( *handleSource, *groups[ g ].indices, v );
            const UInt8* weightAt = ElementAt( *weightSource, *groups[ g ].weights, v );
            for ( UInt32 k=0; k<4; ++k )
            {
                Float32 weight = 0.0f;
                if ( isByteWeight )
                    weight = weightAt[ k ] / 255.0f;
                else
                if ( k < weightCount )
                    memcpy( &weight, weightAt + k * 4, 4 );
                UInt16 handle = 0;
                if ( isHandles )
                    memcpy( &handle, handleAt + k * 2, 2 );
                else
                {
                    // Ogre: the byte indexes the map of the submesh, which gives the bone handle
                    const size_t index = handleAt[ k ];
                    handle = index < blendMap.size() ? blendMap[ index ] : (UInt16) 0xFFFF;
                }
                m_handles[ (size_t) v * m_influences + g * 4 + k ] = handle;
                m_weights[ (size_t) v * m_influences + g * 4 + k ] = weight;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinnedSubMesh::IsRead( void ) const
{GUCEF_TRACE;

    return m_isRead;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinnedSubMesh::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinnedSubMesh::IsSkinned( void ) const
{GUCEF_TRACE;

    return m_influences > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreSkinnedSubMesh::GetInfluenceCount( void ) const
{GUCEF_TRACE;

    return m_influences;
}

/*-------------------------------------------------------------------------*/

UInt16
COgreSkinnedSubMesh::GetBoneHandle( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * m_influences + influence;
    return influence < m_influences && at < m_handles.size() ? m_handles[ at ] : (UInt16) 0;
}

/*-------------------------------------------------------------------------*/

Float32
COgreSkinnedSubMesh::GetWeight( UInt32 vertex, UInt32 influence ) const
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * m_influences + influence;
    return influence < m_influences && at < m_weights.size() ? m_weights[ at ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

const COgreSkinnedSubMesh::TFloat32Vector&
COgreSkinnedSubMesh::GetPositions( void ) const
{GUCEF_TRACE;

    return m_positions;
}

/*-------------------------------------------------------------------------*/

const COgreSkinnedSubMesh::TFloat32Vector&
COgreSkinnedSubMesh::GetNormals( void ) const
{GUCEF_TRACE;

    return m_normals;
}

/*-------------------------------------------------------------------------*/

bool
COgreSkinnedSubMesh::HasNormals( void ) const
{GUCEF_TRACE;

    return m_hasNormals;
}

/*-------------------------------------------------------------------------*/

void
COgreSkinnedSubMesh::Skin( const Ogre::Affine3* matrices, UInt32 matrixCount, TFloat32Vector& positions, TFloat32Vector& normals ) const
{GUCEF_TRACE;

    positions.resize( m_positions.size() );
    normals.resize( m_normals.size() );
    for ( UInt32 v=0; v<m_vertexCount; ++v )
    {
        const Float32* p = &m_positions[ (size_t) v * 3 ];
        const Float32* n = &m_normals[ (size_t) v * 3 ];
        Float32 sp[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 sn[ 3 ] = { 0.0f, 0.0f, 0.0f };
        bool influenced = false;
        for ( UInt32 k=0; k<m_influences; ++k )
        {
            const Float32 weight = m_weights[ (size_t) v * m_influences + k ];
            const UInt32 handle = m_handles[ (size_t) v * m_influences + k ];
            if ( 0.0f == weight || handle >= matrixCount )
                continue;
            const Ogre::Affine3& m = matrices[ handle ];
            for ( UInt32 r=0; r<3; ++r )
            {
                sp[ r ] += weight * (Float32) ( m[ r ][ 0 ] * p[ 0 ] + m[ r ][ 1 ] * p[ 1 ] + m[ r ][ 2 ] * p[ 2 ] + m[ r ][ 3 ] );
                sn[ r ] += weight * (Float32) ( m[ r ][ 0 ] * n[ 0 ] + m[ r ][ 1 ] * n[ 1 ] + m[ r ][ 2 ] * n[ 2 ] );
            }
            influenced = true;
        }
        Float32* outP = &positions[ (size_t) v * 3 ];
        Float32* outN = &normals[ (size_t) v * 3 ];
        if ( !influenced )
        {
            memcpy( outP, p, 12 );
            memcpy( outN, n, 12 );
            continue;
        }
        const Float32 length = sqrtf( sn[ 0 ] * sn[ 0 ] + sn[ 1 ] * sn[ 1 ] + sn[ 2 ] * sn[ 2 ] );
        const Float32 scale = length > 0.0f ? 1.0f / length : 0.0f;
        for ( UInt32 r=0; r<3; ++r )
        {
            outP[ r ] = sp[ r ];
            outN[ r ] = sn[ r ] * scale;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
