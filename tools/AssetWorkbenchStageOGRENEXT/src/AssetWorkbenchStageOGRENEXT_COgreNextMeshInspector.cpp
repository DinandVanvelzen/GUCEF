/*
 *  AssetWorkbenchStageOGRENEXT: the mesh inspector of the cook target "ogrenext"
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreBitwise.h>
#include <OgreMesh2.h>
#include <OgreSubMesh2.h>
#include <OgreHlmsManager.h>
#include <OgreHlms.h>
#include <OgreHlmsDatablock.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreHlmsUnlitDatablock.h>
#include <OgreTextureGpu.h>
#include <Animation/OgreSkeletonDef.h>
#include <Vao/OgreVertexArrayObject.h>
#include <Vao/OgreVertexBufferPacked.h>
#include <Vao/OgreIndexBufferPacked.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextMeshInspector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The most datablock names that one mesh statistics call looks at, so that a mesh with a huge sub mesh count stays cheap */
const UInt32 MaxMaterialsRead = 1024;

Float32
ReadHalf( const UInt8* source )
{
    UInt16 half = 0;
    ::memcpy( &half, source, sizeof( half ) );
    return Ogre::Bitwise::halfToFloat( half );
}

Float32
ReadSnorm16( const UInt8* source )
{
    Int16 value = 0;
    ::memcpy( &value, source, sizeof( value ) );
    const Float32 scaled = (Float32) value / 32767.0f;
    return scaled < -1.0f ? -1.0f : scaled;
}

Float32
ReadUnorm16( const UInt8* source )
{
    UInt16 value = 0;
    ::memcpy( &value, source, sizeof( value ) );
    return (Float32) value / 65535.0f;
}

/** The rotated x axis of a quaternion (the normal of a QTangent) or its rotated y axis (the tangent) */
void
QTangentAxis( const Float32 q[ 4 ], bool xAxis, Float32 out[ 3 ] )
{
    const Float32 length = sqrtf( q[ 0 ] * q[ 0 ] + q[ 1 ] * q[ 1 ] + q[ 2 ] * q[ 2 ] + q[ 3 ] * q[ 3 ] );
    const Float32 scale = length > 1e-12f ? 1.0f / length : 1.0f;
    const Float32 x = q[ 0 ] * scale, y = q[ 1 ] * scale, z = q[ 2 ] * scale, w = q[ 3 ] * scale;
    if ( xAxis )
    {
        out[ 0 ] = 1.0f - 2.0f * ( y * y + z * z );
        out[ 1 ] = 2.0f * ( x * y + w * z );
        out[ 2 ] = 2.0f * ( x * z - w * y );
    }
    else
    {
        out[ 0 ] = 2.0f * ( x * y - w * z );
        out[ 1 ] = 1.0f - 2.0f * ( x * x + z * z );
        out[ 2 ] = 2.0f * ( y * z + w * x );
    }
}

/**
 *  The floats of one element of every vertex of a vao, 'components' of them. A normal or tangent element of the type short4 snorm is
 *  a QTangent and gives the axis it stands for. False when the element is missing, has too few components, is of a type that is
 *  not converted or its buffer has no copy in memory
 */
bool
ReadFloatElement( const Ogre::VertexArrayObject& vao, Ogre::VertexElementSemantic semantic, size_t index, UInt32 components, GUCEF::vector< Float32 >& out )
{
    size_t bufferIndex = 0, offset = 0;
    const Ogre::VertexElement2* element = vao.findBySemantic( semantic, bufferIndex, offset, index );
    if ( GUCEF_NULL == element || bufferIndex >= vao.getVertexBuffers().size() )
        return false;
    const Ogre::VertexBufferPacked* buffer = vao.getVertexBuffers()[ bufferIndex ];
    const UInt8* base = static_cast< const UInt8* >( buffer->getShadowCopy() );
    if ( GUCEF_NULL == base )
        return false;
    const size_t stride = buffer->getBytesPerElement();
    const size_t count = buffer->getNumElements();

    UInt32 available = 0;
    UInt32 width = 0;
    switch ( element->mType )
    {
        case Ogre::VET_FLOAT1:          available = 1; width = 4; break;
        case Ogre::VET_FLOAT2:          available = 2; width = 8; break;
        case Ogre::VET_FLOAT3:          available = 3; width = 12; break;
        case Ogre::VET_FLOAT4:          available = 4; width = 16; break;
        case Ogre::VET_HALF2:           available = 2; width = 4; break;
        case Ogre::VET_HALF4:           available = 4; width = 8; break;
        case Ogre::VET_SHORT2_SNORM:    available = 2; width = 4; break;
        case Ogre::VET_SHORT4_SNORM:    available = 4; width = 8; break;
        case Ogre::VET_USHORT2_NORM:    available = 2; width = 4; break;
        case Ogre::VET_USHORT4_NORM:    available = 4; width = 8; break;
        default:                        return false;
    }
    const bool qtangent = Ogre::VET_SHORT4_SNORM == element->mType && ( Ogre::VES_NORMAL == semantic || Ogre::VES_TANGENT == semantic );
    if ( !qtangent && available < components )
        return false;
    if ( qtangent && components > 3 )
        return false;
    if ( offset + width > stride )
        return false;

    out.resize( count * components );
    for ( size_t v=0; v<count; ++v )
    {
        const UInt8* source = base + v * stride + offset;
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        for ( UInt32 c=0; c<available; ++c )
        {
            switch ( element->mType )
            {
                case Ogre::VET_FLOAT1:
                case Ogre::VET_FLOAT2:
                case Ogre::VET_FLOAT3:
                case Ogre::VET_FLOAT4:          ::memcpy( &value[ c ], source + c * 4, 4 ); break;
                case Ogre::VET_HALF2:
                case Ogre::VET_HALF4:           value[ c ] = ReadHalf( source + c * 2 ); break;
                case Ogre::VET_SHORT2_SNORM:
                case Ogre::VET_SHORT4_SNORM:    value[ c ] = ReadSnorm16( source + c * 2 ); break;
                default:                        value[ c ] = ReadUnorm16( source + c * 2 ); break;
            }
        }
        if ( qtangent )
        {
            Float32 axis[ 3 ];
            QTangentAxis( value, Ogre::VES_NORMAL == semantic, axis );
            for ( UInt32 c=0; c<components; ++c )
                out[ v * components + c ] = axis[ c ];
        }
        else
        {
            for ( UInt32 c=0; c<components; ++c )
                out[ v * components + c ] = value[ c ];
        }
    }
    return true;
}

bool
HasElement( const Ogre::VertexArrayObject& vao, Ogre::VertexElementSemantic semantic, size_t index )
{
    size_t bufferIndex = 0, offset = 0;
    return GUCEF_NULL != vao.findBySemantic( semantic, bufferIndex, offset, index );
}

/** Whether the element is there and its vertices can be read with ReadFloatElement() */
bool
CanReadElement( const Ogre::VertexArrayObject& vao, Ogre::VertexElementSemantic semantic, size_t index )
{
    size_t bufferIndex = 0, offset = 0;
    const Ogre::VertexElement2* element = vao.findBySemantic( semantic, bufferIndex, offset, index );
    return GUCEF_NULL != element && bufferIndex < vao.getVertexBuffers().size() && GUCEF_NULL != vao.getVertexBuffers()[ bufferIndex ]->getShadowCopy();
}

/** The tangents of a vao whose normal element is a QTangent (a short4 snorm element holds both axes); empty for any other normal element */
void
ReadQTangentTangents( const Ogre::VertexArrayObject& vao, GUCEF::vector< Float32 >& tangents )
{
    tangents.clear();
    size_t bufferIndex = 0, offset = 0;
    const Ogre::VertexElement2* element = vao.findBySemantic( Ogre::VES_NORMAL, bufferIndex, offset, 0 );
    if ( GUCEF_NULL == element || Ogre::VET_SHORT4_SNORM != element->mType || bufferIndex >= vao.getVertexBuffers().size() )
        return;
    const Ogre::VertexBufferPacked* buffer = vao.getVertexBuffers()[ bufferIndex ];
    const UInt8* base = static_cast< const UInt8* >( buffer->getShadowCopy() );
    if ( GUCEF_NULL == base )
        return;
    tangents.resize( buffer->getNumElements() * 3 );
    for ( size_t v=0; v<buffer->getNumElements(); ++v )
    {
        Float32 q[ 4 ];
        for ( UInt32 c=0; c<4; ++c )
            q[ c ] = ReadSnorm16( base + v * buffer->getBytesPerElement() + offset + c * 2 );
        QTangentAxis( q, false, &tangents[ v * 3 ] );
    }
}

/** The indices of the index buffer of a vao as 32 bit values, or one per vertex when the vao has no index buffer */
bool
ReadIndices( const Ogre::VertexArrayObject& vao, GUCEF::vector< UInt32 >& indices )
{
    const Ogre::IndexBufferPacked* buffer = vao.getIndexBuffer();
    if ( GUCEF_NULL == buffer )
    {
        const UInt32 count = GUCEF_NULL == vao.getBaseVertexBuffer() ? 0 : (UInt32) vao.getBaseVertexBuffer()->getNumElements();
        indices.resize( count );
        for ( UInt32 i=0; i<count; ++i )
            indices[ i ] = i;
        return true;
    }
    const UInt8* base = static_cast< const UInt8* >( buffer->getShadowCopy() );
    if ( GUCEF_NULL == base )
        return false;
    const size_t start = vao.getPrimitiveStart();
    size_t count = vao.getPrimitiveCount();
    if ( start + count > buffer->getNumElements() )
        count = start < buffer->getNumElements() ? buffer->getNumElements() - start : 0;
    const bool is32 = 4 == buffer->getBytesPerElement();
    indices.resize( count );
    for ( size_t i=0; i<count; ++i )
    {
        if ( is32 )
        {
            UInt32 value = 0;
            ::memcpy( &value, base + ( start + i ) * 4, 4 );
            indices[ i ] = value;
        }
        else
        {
            UInt16 value = 0;
            ::memcpy( &value, base + ( start + i ) * 2, 2 );
            indices[ i ] = value;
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

const Ogre::VertexArrayObject*
COgreNextMeshInspector::GetVao( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex )
{GUCEF_TRACE;

    if ( !mesh || subMeshIndex >= mesh->getNumSubMeshes() )
        return GUCEF_NULL;
    const Ogre::SubMesh* subMesh = mesh->getSubMesh( subMeshIndex );
    if ( subMesh->mVao[ Ogre::VpNormal ].empty() )
        return GUCEF_NULL;
    return subMesh->mVao[ Ogre::VpNormal ][ 0 ];
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextMeshInspector::CountTriangles( Ogre::OperationType operationType, UInt32 indexCount )
{GUCEF_TRACE;

    switch ( operationType )
    {
        case Ogre::OT_TRIANGLE_LIST:    return indexCount / 3;
        case Ogre::OT_TRIANGLE_STRIP:
        case Ogre::OT_TRIANGLE_FAN:     return indexCount >= 3 ? indexCount - 2 : 0;
        default:                        return 0;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshInspector::GetStatistics( const Ogre::MeshPtr& mesh, SMeshStatistics& statistics )
{GUCEF_TRACE;

    statistics = SMeshStatistics();
    if ( !mesh )
        return;

    statistics.subMeshCount = mesh->getNumSubMeshes();
    statistics.lodLevelCount = mesh->getNumLodLevels();
    statistics.hasNormals = statistics.subMeshCount > 0;
    statistics.hasTangents = statistics.subMeshCount > 0;
    GUCEF::set< CORE::CString > materials;
    for ( UInt32 i=0; i<statistics.subMeshCount; ++i )
    {
        const Ogre::SubMesh* subMesh = mesh->getSubMesh( i );
        const Ogre::VertexArrayObject* vao = GetVao( mesh, i );
        UInt32 vertices = 0;
        UInt32 triangles = 0;
        if ( GUCEF_NULL != vao )
        {
            vertices = GUCEF_NULL == vao->getBaseVertexBuffer() ? 0 : (UInt32) vao->getBaseVertexBuffer()->getNumElements();
            const UInt32 indices = GUCEF_NULL == vao->getIndexBuffer() ? vertices : vao->getPrimitiveCount();
            triangles = CountTriangles( vao->getOperationType(), indices );
            statistics.vertexCount += vertices;
            statistics.triangleCount += triangles;
            // a QTangent element stands for the normal and the tangent
            size_t bufferIndex = 0, offset = 0;
            const Ogre::VertexElement2* normal = vao->findBySemantic( Ogre::VES_NORMAL, bufferIndex, offset, 0 );
            const bool isQTangent = GUCEF_NULL != normal && Ogre::VET_SHORT4_SNORM == normal->mType;
            statistics.hasNormals = statistics.hasNormals && HasElement( *vao, Ogre::VES_NORMAL, 0 );
            statistics.hasTangents = statistics.hasTangents && ( HasElement( *vao, Ogre::VES_TANGENT, 0 ) || isQTangent );
            statistics.hasVertexColours = statistics.hasVertexColours || HasElement( *vao, Ogre::VES_DIFFUSE, 0 );
            UInt32 sets = 0;
            while ( HasElement( *vao, Ogre::VES_TEXTURE_COORDINATES, sets ) )
                ++sets;
            if ( sets > statistics.uvSetCount )
                statistics.uvSetCount = sets;
        }
        else
        {
            statistics.hasNormals = false;
            statistics.hasTangents = false;
        }
        statistics.subMeshVertexCounts.push_back( vertices );
        statistics.subMeshTriangleCounts.push_back( triangles );
        materials.insert( CORE::CString( subMesh->getMaterialName().c_str() ) );
    }

    statistics.hasSkeleton = mesh->hasSkeleton();
    if ( mesh->hasSkeleton() && mesh->getSkeleton() )
    {
        statistics.boneCount = (UInt32) mesh->getSkeleton()->getBones().size();
        statistics.animationCount = (UInt32) mesh->getSkeleton()->getAnimationDefs().size();
    }

    // the bounds of the vertices when they can be read, else those of the mesh (with the padding of OgreNext)
    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
    if ( GetGeometryBounds( mesh, bounds ) )
    {
        statistics.boundsMin[ 0 ] = bounds.min.x;
        statistics.boundsMin[ 1 ] = bounds.min.y;
        statistics.boundsMin[ 2 ] = bounds.min.z;
        statistics.boundsMax[ 0 ] = bounds.max.x;
        statistics.boundsMax[ 1 ] = bounds.max.y;
        statistics.boundsMax[ 2 ] = bounds.max.z;
    }
    else
    {
        const Ogre::Aabb& box = mesh->getAabb();
        const Ogre::Vector3 low = box.getMinimum();
        const Ogre::Vector3 high = box.getMaximum();
        statistics.boundsMin[ 0 ] = low.x;
        statistics.boundsMin[ 1 ] = low.y;
        statistics.boundsMin[ 2 ] = low.z;
        statistics.boundsMax[ 0 ] = high.x;
        statistics.boundsMax[ 1 ] = high.y;
        statistics.boundsMax[ 2 ] = high.z;
    }
    statistics.boundingRadius = mesh->getBoundingSphereRadius();

    const CORE::CString::StringVector materialNames( materials.begin(), materials.end() );
    GetMaterialStatistics( materialNames, statistics );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshInspector::GetMaterialStatistics( const CORE::CString::StringVector& materialNames, SMeshStatistics& statistics )
{GUCEF_TRACE;

    statistics.materialNames.clear();
    statistics.textureNames.clear();
    statistics.textureMemory = 0;

    GUCEF::set< CORE::CString > materials;
    for ( size_t i=0; i<materialNames.size() && materials.size() < MaxMaterialsRead; ++i )
        if ( !materialNames[ i ].IsNULLOrEmpty() )
            materials.insert( materialNames[ i ] );

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::HlmsManager* hlmsManager = GUCEF_NULL == root ? GUCEF_NULL : root->getHlmsManager();

    // a texture counts once however many datablocks use it
    GUCEF::map< CORE::CString, UInt64 > textures;
    GUCEF::set< CORE::CString >::const_iterator m = materials.begin();
    while ( m != materials.end() )
    {
        statistics.materialNames.push_back( *m );
        const Ogre::HlmsDatablock* datablock = GUCEF_NULL == hlmsManager ? GUCEF_NULL : hlmsManager->getDatablockNoDefault( Ogre::IdString( (*m).STL_String() ) );
        if ( GUCEF_NULL != datablock )
        {
            UInt8 slots = 0;
            const Ogre::HlmsPbsDatablock* pbs = Ogre::HLMS_PBS == datablock->getCreator()->getType() ? static_cast< const Ogre::HlmsPbsDatablock* >( datablock ) : GUCEF_NULL;
            const Ogre::HlmsUnlitDatablock* unlit = Ogre::HLMS_UNLIT == datablock->getCreator()->getType() ? static_cast< const Ogre::HlmsUnlitDatablock* >( datablock ) : GUCEF_NULL;
            slots = GUCEF_NULL != pbs ? (UInt8) Ogre::NUM_PBSM_TEXTURE_TYPES : ( GUCEF_NULL != unlit ? (UInt8) Ogre::NUM_UNLIT_TEXTURE_TYPES : (UInt8) 0 );
            for ( UInt8 s=0; s<slots; ++s )
            {
                const Ogre::TextureGpu* texture = GUCEF_NULL != pbs ? pbs->getTexture( s ) : unlit->getTexture( s );
                if ( GUCEF_NULL != texture )
                    textures[ CORE::CString( texture->getNameStr().c_str() ) ] = (UInt64) texture->getSizeBytes();
            }
        }
        ++m;
    }
    statistics.materialCount = (UInt32) statistics.materialNames.size();

    GUCEF::map< CORE::CString, UInt64 >::const_iterator t = textures.begin();
    while ( t != textures.end() )
    {
        statistics.textureNames.push_back( (*t).first );
        statistics.textureMemory += (*t).second;
        ++t;
    }
    statistics.textureCount = (UInt32) statistics.textureNames.size();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMeshInspector::GetGeometryBounds( const Ogre::MeshPtr& mesh, GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                           GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                           CORE::CString::StringVector* partNames )
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL != partBounds )
        partBounds->clear();
    if ( GUCEF_NULL != partNames )
        partNames->clear();
    if ( !mesh || !mesh->isVertexBufferShadowed() )
        return false;

    GUCEF::vector< CORE::CString > subMeshNames( mesh->getNumSubMeshes() );
    for ( Ogre::unordered_map< Ogre::String, Ogre::ushort >::type::const_iterator n = mesh->getSubMeshNameMap().begin(); n != mesh->getSubMeshNameMap().end(); ++n )
        if ( n->second < subMeshNames.size() )
            subMeshNames[ n->second ] = CORE::CString( n->first.c_str() );

    bool any = false;
    GUCEF::vector< Float32 > positions;
    try
    {
        for ( UInt32 i=0; i<(UInt32) mesh->getNumSubMeshes(); ++i )
        {
            const Ogre::VertexArrayObject* vao = GetVao( mesh, i );
            if ( GUCEF_NULL == vao || !ReadFloatElement( *vao, Ogre::VES_POSITION, 0, 3, positions ) || positions.size() < 3 )
                continue;
            // positions that are not finite numbers are no positions: the bounds of the mesh are the answer of the callers then
            for ( size_t v=0; v<positions.size(); ++v )
            {
                if ( !( positions[ v ] - positions[ v ] == 0.0f ) )
                {
                    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextMeshInspector: The vertex positions of " << mesh->getName() << " hold a value that is not a finite number" );
                    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
                    if ( GUCEF_NULL != partBounds )
                        partBounds->clear();
                    if ( GUCEF_NULL != partNames )
                        partNames->clear();
                    return false;
                }
            }
            MATH::CTPoint3D< Float32 > low( positions[ 0 ], positions[ 1 ], positions[ 2 ] );
            MATH::CTPoint3D< Float32 > high = low;
            for ( size_t v=3; v+2<positions.size(); v+=3 )
            {
                if ( positions[ v ] < low.x )   low.x = positions[ v ];
                if ( positions[ v+1 ] < low.y ) low.y = positions[ v+1 ];
                if ( positions[ v+2 ] < low.z ) low.z = positions[ v+2 ];
                if ( positions[ v ] > high.x )   high.x = positions[ v ];
                if ( positions[ v+1 ] > high.y ) high.y = positions[ v+1 ];
                if ( positions[ v+2 ] > high.z ) high.z = positions[ v+2 ];
            }
            const GEOMETRY::CTAxisAlignedBox3D< Float32 > part( low, high );
            if ( !any )
            {
                bounds = part;
                any = true;
            }
            else
            {
                if ( low.x < bounds.min.x ) bounds.min.x = low.x;
                if ( low.y < bounds.min.y ) bounds.min.y = low.y;
                if ( low.z < bounds.min.z ) bounds.min.z = low.z;
                if ( high.x > bounds.max.x ) bounds.max.x = high.x;
                if ( high.y > bounds.max.y ) bounds.max.y = high.y;
                if ( high.z > bounds.max.z ) bounds.max.z = high.z;
            }
            if ( GUCEF_NULL != partBounds )
            {
                partBounds->push_back( part );
                if ( GUCEF_NULL != partNames )
                    partNames->push_back( subMeshNames[ i ] );
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextMeshInspector: The vertex positions of " << mesh->getName() << " cannot be read: " << e.getDescription() );
        bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
        if ( GUCEF_NULL != partBounds )
            partBounds->clear();
        if ( GUCEF_NULL != partNames )
            partNames->clear();
        return false;
    }
    return any;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMeshInspector::ReadSubMesh( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, SSubMeshGeometry& geometry )
{GUCEF_TRACE;

    geometry = SSubMeshGeometry();
    const Ogre::VertexArrayObject* vao = GetVao( mesh, subMeshIndex );
    if ( GUCEF_NULL == vao )
        return false;
    try
    {
        if ( !ReadFloatElement( *vao, Ogre::VES_POSITION, 0, 3, geometry.positions ) )
            return false;
        geometry.vertexCount = (UInt32) ( geometry.positions.size() / 3 );
        if ( CanReadElement( *vao, Ogre::VES_NORMAL, 0 ) )
            ReadFloatElement( *vao, Ogre::VES_NORMAL, 0, 3, geometry.normals );
        if ( CanReadElement( *vao, Ogre::VES_TANGENT, 0 ) )
            ReadFloatElement( *vao, Ogre::VES_TANGENT, 0, 3, geometry.tangents );
        else
            ReadQTangentTangents( *vao, geometry.tangents );
        if ( CanReadElement( *vao, Ogre::VES_TEXTURE_COORDINATES, 0 ) )
            ReadFloatElement( *vao, Ogre::VES_TEXTURE_COORDINATES, 0, 2, geometry.texCoords );

        GUCEF::vector< UInt32 > raw;
        if ( !ReadIndices( *vao, raw ) )
        {
            geometry = SSubMeshGeometry();
            return false;
        }
        switch ( vao->getOperationType() )
        {
            case Ogre::OT_TRIANGLE_LIST:
            {
                geometry.indices = raw;
                geometry.indices.resize( ( raw.size() / 3 ) * 3 );
                break;
            }
            case Ogre::OT_TRIANGLE_STRIP:
            {
                for ( size_t i=2; i<raw.size(); ++i )
                {
                    // every second triangle of a strip has the opposite winding
                    geometry.indices.push_back( 0 == ( i & 1 ) ? raw[ i-2 ] : raw[ i-1 ] );
                    geometry.indices.push_back( 0 == ( i & 1 ) ? raw[ i-1 ] : raw[ i-2 ] );
                    geometry.indices.push_back( raw[ i ] );
                }
                break;
            }
            case Ogre::OT_TRIANGLE_FAN:
            {
                for ( size_t i=2; i<raw.size(); ++i )
                {
                    geometry.indices.push_back( raw[ 0 ] );
                    geometry.indices.push_back( raw[ i-1 ] );
                    geometry.indices.push_back( raw[ i ] );
                }
                break;
            }
            default:
            {
                break;  // lines and points have no triangles
            }
        }
        geometry.triangleCount = (UInt32) ( geometry.indices.size() / 3 );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextMeshInspector: The geometry of sub mesh " << subMeshIndex << " cannot be read: " << e.getDescription() );
        geometry = SSubMeshGeometry();
        return false;
    }
}

bool
COgreNextMeshInspector::ReadBoneAssignments( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, CStageBoneAssignments& assignments )
{GUCEF_TRACE;

    assignments = CStageBoneAssignments();
    const Ogre::VertexArrayObject* vao = GetVao( mesh, subMeshIndex );
    if ( GUCEF_NULL == vao )
        return false;
    try
    {
        size_t indexBuffer = 0, indexOffset = 0, weightBuffer = 0, weightOffset = 0;
        const Ogre::VertexElement2* indexElement = vao->findBySemantic( Ogre::VES_BLEND_INDICES, indexBuffer, indexOffset );
        const Ogre::VertexElement2* weightElement = vao->findBySemantic( Ogre::VES_BLEND_WEIGHTS, weightBuffer, weightOffset );
        if ( GUCEF_NULL == indexElement || GUCEF_NULL == weightElement || indexBuffer != weightBuffer || indexBuffer >= vao->getVertexBuffers().size() )
            return false;
        const Ogre::VertexBufferPacked* buffer = vao->getVertexBuffers()[ indexBuffer ];
        const UInt8* base = static_cast< const UInt8* >( buffer->getShadowCopy() );
        if ( GUCEF_NULL == base )
            return false;

        UInt32 perVertex = 0;
        UInt32 weightWidth = 0;
        switch ( weightElement->mType )
        {
            case Ogre::VET_FLOAT1:          perVertex = 1; weightWidth = 4; break;
            case Ogre::VET_FLOAT2:          perVertex = 2; weightWidth = 8; break;
            case Ogre::VET_FLOAT3:          perVertex = 3; weightWidth = 12; break;
            case Ogre::VET_FLOAT4:          perVertex = 4; weightWidth = 16; break;
            case Ogre::VET_USHORT2_NORM:    perVertex = 2; weightWidth = 4; break;
            case Ogre::VET_USHORT4_NORM:    perVertex = 4; weightWidth = 8; break;
            case Ogre::VET_UBYTE4_NORM:     perVertex = 4; weightWidth = 4; break;
            default:                        return false;
        }
        const size_t stride = buffer->getBytesPerElement();
        if ( indexOffset + perVertex > stride || weightOffset + weightWidth > stride )
            return false;

        const Ogre::SubMesh* subMesh = mesh->getSubMesh( (unsigned short) subMeshIndex );
        const Ogre::SubMesh::IndexMap& indexMap = subMesh->mBlendIndexToBoneIndexMap;
        const UInt32 vertexCount = (UInt32) buffer->getNumElements();
        assignments.Reset( vertexCount, perVertex );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const UInt8* vertex = base + (size_t) v * stride;
            for ( UInt32 k=0; k<perVertex; ++k )
            {
                Float32 weight = 0.0f;
                switch ( weightElement->mType )
                {
                    case Ogre::VET_USHORT2_NORM:
                    case Ogre::VET_USHORT4_NORM:    weight = ReadUnorm16( vertex + weightOffset + k * 2 ); break;
                    case Ogre::VET_UBYTE4_NORM:     weight = (Float32) vertex[ weightOffset + k ] / 255.0f; break;
                    default:                        ::memcpy( &weight, vertex + weightOffset + k * 4, 4 ); break;
                }
                if ( !( weight > 0.0f ) )
                    continue;
                const UInt32 blend = vertex[ indexOffset + k ];
                const UInt32 bone = indexMap.empty() ? blend : ( blend < (UInt32) indexMap.size() ? (UInt32) indexMap[ blend ] : blend );
                assignments.SetInfluence( v, k, (UInt16) bone, weight );
            }
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextMeshInspector: The bone assignments of sub mesh " << subMeshIndex << " cannot be read: " << e.getDescription() );
        assignments = CStageBoneAssignments();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
