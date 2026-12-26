/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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
#include <algorithm>
#include "OgreSubMesh.h"
#include "OgrePose.h"
#include "OgreHardwareBufferManager.h"
#include "OgrePixelCountLodStrategy.h"

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#include "assetcookerOGRENEXT_CV1MeshBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Adds an element behind those the vertex has, and its size to that of the vertex */
static void
AddElement( Ogre::v1::VertexDeclaration& declaration, size_t& vertexSize, Ogre::VertexElementType type, Ogre::VertexElementSemantic semantic, unsigned short index = 0 )
{GUCEF_TRACE;

    declaration.addElement( 0, vertexSize, type, semantic, index );
    vertexSize += Ogre::v1::VertexElement::getTypeSize( type );
}

/*-------------------------------------------------------------------------*/

static UInt8*
WriteFloats( UInt8* destination, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    memcpy( destination, values, count * sizeof( Float32 ) );
    return destination + count * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

/** The vector of a vertex in a stream of three values per vertex; zero beyond its end */
static Ogre::Vector3
ReadDelta( const ASSETCONVERTER::CAssetSubMesh::TFloatVector& stream, size_t vertex )
{GUCEF_TRACE;

    if ( ( vertex + 1 ) * 3 > stream.size() )
        return Ogre::Vector3( 0.0f, 0.0f, 0.0f );
    return Ogre::Vector3( stream[ vertex * 3 ], stream[ vertex * 3 + 1 ], stream[ vertex * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

/** Whether Pose::addVertex() keeps the offset */
static bool
IsPoseOffset( const Ogre::Vector3& offset )
{GUCEF_TRACE;

    return offset.squaredLength() >= 1e-6f;
}

/*-------------------------------------------------------------------------*/

/** Four bytes of values from 0 to 1; those that are not there are 1 */
static UInt8*
WriteNormalisedBytes( UInt8* destination, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 value = c < count ? std::min( std::max( values[ c ], 0.0f ), 1.0f ) : 1.0f;
        destination[ c ] = (UInt8) ( value * 255.0f + 0.5f );
    }
    return destination + 4;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CV1MeshBuilder::CV1MeshBuilder( const Ogre::v1::MeshPtr& mesh )
    : m_mesh( mesh )
    , m_bounds()
    , m_positions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CV1MeshBuilder::AddSubMesh( const ASSETCONVERTER::CAssetSubMesh& source, const CORE::CString& materialName, bool skinned, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 vertexCount = source.GetVertexCount();
    if ( 0 == vertexCount || source.m_indices.empty() || 0 != source.m_indices.size() % 3 )
    {
        problem = "it has no triangles";
        return false;
    }
    for ( size_t i=0; i<source.m_indices.size(); ++i )
    {
        if ( source.m_indices[ i ] >= vertexCount )
        {
            problem = "it has an index beyond its vertices";
            return false;
        }
    }

    Ogre::v1::SubMesh* subMesh = m_mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    subMesh->operationType = Ogre::OT_TRIANGLE_LIST;
    subMesh->setMaterialName( materialName.STL_String() );
    AddVertices( *subMesh, source );
    WriteIndices( *subMesh->indexData[ Ogre::VpNormal ], source.m_indices, vertexCount );
    if ( skinned && source.IsSkinned() )
        AddBoneAssignments( *subMesh, source );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::AddVertices( Ogre::v1::SubMesh& subMesh, const ASSETCONVERTER::CAssetSubMesh& source )
{GUCEF_TRACE;

    const UInt32 vertexCount = source.GetVertexCount();
    Ogre::v1::HardwareBufferManagerBase* buffers = m_mesh->getHardwareBufferManager();
    Ogre::v1::VertexData* data = OGRE_NEW Ogre::v1::VertexData( buffers );
    subMesh.vertexData[ Ogre::VpNormal ] = data;
    data->vertexCount = vertexCount;
    Ogre::v1::VertexDeclaration* declaration = data->vertexDeclaration;

    size_t vertexSize = 0;
    const bool normals = source.HasNormals();
    const bool tangents = source.m_tangents.size() >= (size_t) vertexCount * 4;
    const UInt32 colourComponents = (UInt32) ( source.m_colours.size() / vertexCount );
    const bool masks = source.m_masks.size() == (size_t) vertexCount * 4;
    const UInt32 uvSets = source.GetUvSetCount();
    AddElement( *declaration, vertexSize, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    if ( normals )
        AddElement( *declaration, vertexSize, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    if ( tangents )
        AddElement( *declaration, vertexSize, Ogre::VET_FLOAT4, Ogre::VES_TANGENT );
    if ( colourComponents >= 3 )
        AddElement( *declaration, vertexSize, Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
    if ( masks )
        AddElement( *declaration, vertexSize, Ogre::VET_UBYTE4_NORM, Ogre::VES_SPECULAR );
    for ( UInt32 u=0; u<uvSets; ++u )
        AddElement( *declaration, vertexSize, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) u );

    GUCEF::vector< UInt8 > bytes( vertexSize * vertexCount, 0 );
    UInt8* at = &bytes[ 0 ];
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const Float32* position = &source.m_positions[ (size_t) v * 3 ];
        m_bounds.merge( Ogre::Vector3( position[ 0 ], position[ 1 ], position[ 2 ] ) );
        at = WriteFloats( at, position, 3 );
        if ( normals )
            at = WriteFloats( at, &source.m_normals[ (size_t) v * 3 ], 3 );
        if ( tangents )
            at = WriteFloats( at, &source.m_tangents[ (size_t) v * 4 ], 4 );
        if ( colourComponents >= 3 )
            at = WriteNormalisedBytes( at, &source.m_colours[ (size_t) v * colourComponents ], std::min( colourComponents, (UInt32) 4 ) );
        if ( masks )
            at = WriteNormalisedBytes( at, &source.m_masks[ (size_t) v * 4 ], 4 );
        for ( UInt32 u=0; u<uvSets; ++u )
            at = WriteFloats( at, &source.m_uvSets[ u ][ (size_t) v * 2 ], 2 );
    }
    m_positions.insert( m_positions.end(), source.m_positions.begin(), source.m_positions.begin() + (size_t) vertexCount * 3 );

    Ogre::v1::HardwareVertexBufferSharedPtr buffer = buffers->createVertexBuffer( vertexSize, vertexCount, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    buffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, buffer );
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::WriteIndices( Ogre::v1::IndexData& data, const TUInt32Vector& indices, size_t vertexCount )
{GUCEF_TRACE;

    const bool wide = vertexCount > 65535;
    data.indexStart = 0;
    data.indexCount = indices.size();
    data.indexBuffer = m_mesh->getHardwareBufferManager()->createIndexBuffer( wide ? Ogre::v1::HardwareIndexBuffer::IT_32BIT : Ogre::v1::HardwareIndexBuffer::IT_16BIT, indices.size(),
                                                                              Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    if ( wide )
    {
        data.indexBuffer->writeData( 0, indices.size() * sizeof( UInt32 ), &indices[ 0 ], true );
        return;
    }
    GUCEF::vector< UInt16 > narrow( indices.size() );
    for ( size_t i=0; i<narrow.size(); ++i )
        narrow[ i ] = (UInt16) indices[ i ];
    data.indexBuffer->writeData( 0, narrow.size() * sizeof( UInt16 ), &narrow[ 0 ], true );
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::AddBoneAssignments( Ogre::v1::SubMesh& subMesh, const ASSETCONVERTER::CAssetSubMesh& source )
{GUCEF_TRACE;

    ASSETCONVERTER::CMeshPreparation::TSkinInfluenceVector influences;
    const UInt32 vertexCount = source.GetVertexCount();
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        ASSETCONVERTER::CMeshPreparation::GatherInfluences( source, v, influences );
        if ( influences.size() > MaxInfluences )
            influences.resize( MaxInfluences );
        Float32 total = 0.0f;
        for ( size_t i=0; i<influences.size(); ++i )
            total += influences[ i ].GetWeight();
        for ( size_t i=0; i<influences.size(); ++i )
        {
            Ogre::v1::VertexBoneAssignment assignment;
            assignment.vertexIndex = v;
            assignment.boneIndex = (unsigned short) influences[ i ].GetJoint();
            assignment.weight = total > 0.0f ? influences[ i ].GetWeight() / total : 0.0f;
            subMesh.addBoneAssignment( assignment );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CV1MeshBuilder::IsPose( const ASSETCONVERTER::CAssetSubMesh& source, UInt32 morphTarget )
{GUCEF_TRACE;

    if ( morphTarget >= source.m_morphTargets.size() )
        return false;
    const ASSETCONVERTER::CAssetMorphTarget& target = source.m_morphTargets[ morphTarget ];
    const size_t vertexCount = source.GetVertexCount();
    for ( size_t v=0; v<vertexCount; ++v )
        if ( IsPoseOffset( ReadDelta( target.positionDeltas, v ) ) || ( source.HasNormals() && IsPoseOffset( ReadDelta( target.normalDeltas, v ) ) ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::AddPoses( const ASSETCONVERTER::CAssetSubMesh& source, const TUInt32Vector& morphTargets, const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    // the poses of one submesh all have normals or all have none: the import reads that from the first
    bool normals = false;
    for ( size_t i=0; i<morphTargets.size() && !normals; ++i )
        normals = source.HasNormals() && !source.m_morphTargets[ morphTargets[ i ] ].normalDeltas.empty();

    const size_t vertexCount = source.GetVertexCount();
    for ( size_t i=0; i<morphTargets.size(); ++i )
    {
        const ASSETCONVERTER::CAssetMorphTarget& target = source.m_morphTargets[ morphTargets[ i ] ];
        // target 0 of a pose is the shared geometry of the mesh, those of the submeshes follow
        Ogre::v1::Pose* pose = m_mesh->createPose( (Ogre::ushort) m_mesh->getNumSubMeshes(), names[ morphTargets[ i ] ].STL_String() );
        for ( size_t v=0; v<vertexCount; ++v )
        {
            const Ogre::Vector3 offset = ReadDelta( target.positionDeltas, v );
            if ( normals )
                pose->addVertex( v, offset, ReadDelta( target.normalDeltas, v ) );
            else
                pose->addVertex( v, offset );
            if ( !IsPoseOffset( offset ) )
                continue;
            const Ogre::Vector3 position = ReadDelta( source.m_positions, v ) + offset;
            m_bounds.merge( position );
            m_positions.push_back( position.x );
            m_positions.push_back( position.y );
            m_positions.push_back( position.z );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::SetLevels( const TFloatVector& strategyValues )
{GUCEF_TRACE;

    const Ogre::LodStrategy* strategy = Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr();
    m_mesh->setLodStrategyName( strategy->getName() );
    m_mesh->_setLodInfo( (unsigned short) ( strategyValues.size() + 1 ) );
    for ( size_t l=0; l<strategyValues.size(); ++l )
    {
        Ogre::v1::MeshLodUsage usage;
        usage.userValue = strategyValues[ l ];
        usage.value = strategy->transformUserValue( usage.userValue );
        usage.edgeData = GUCEF_NULL;
        m_mesh->_setLodUsage( (unsigned short) ( l + 1 ), usage );
    }
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::SetLevelIndices( UInt32 subMesh, UInt32 level, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Ogre::v1::SubMesh* target = m_mesh->getSubMesh( subMesh );
    Ogre::v1::IndexData* data = OGRE_NEW Ogre::v1::IndexData();
    target->mLodFaceList[ Ogre::VpNormal ][ level ] = data;
    WriteIndices( *data, indices, target->vertexData[ Ogre::VpNormal ]->vertexCount );
}

/*-------------------------------------------------------------------------*/

void
CV1MeshBuilder::Finish( void )
{GUCEF_TRACE;

    if ( m_bounds.isNull() )
        m_bounds.setExtents( Ogre::Vector3::ZERO, Ogre::Vector3::ZERO );
    const Ogre::Vector3 centre = m_bounds.getCenter();
    Ogre::Real farthest = 0.0f;
    for ( size_t p=0; p+2<m_positions.size(); p+=3 )
        farthest = std::max( farthest, centre.squaredDistance( Ogre::Vector3( m_positions[ p ], m_positions[ p+1 ], m_positions[ p+2 ] ) ) );
    m_mesh->_setBounds( m_bounds, false );
    m_mesh->_setBoundingSphereRadius( (Ogre::Real) sqrt( farthest ) );

    // the import needs the buffers of the shadow pass; they are those of the normal pass
    m_mesh->prepareForShadowMapping( true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
