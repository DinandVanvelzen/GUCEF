/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <cstring>

#include "OgreHardwareBufferManager.h"
#include "OgreHardwareIndexBuffer.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgrePlugin_GucefParticleFX_CMeshParticleBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const unsigned int RecordBaseSize = 68;         /**< 3 float4 rows, the float4 rectangle and the colour */
const unsigned int RecordBlendSize = 16;

/** The number of records that fit 'rows', a power of two, at least 16 */
unsigned int
GrowCapacity( unsigned int current, unsigned int needed )
{
    unsigned int capacity = std::max( 16u, current );
    while ( capacity < needed )
        capacity *= 2;
    return capacity;
}

bool
HasBlendData( const Ogre::VertexData& data )
{
    return GUCEF_NULL != data.vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_INDICES, 0 ) ||
           GUCEF_NULL != data.vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_WEIGHTS, 0 );
}

/** Declares the record on the source: matrix rows, rectangle, colour and the blend values */
void
DeclareRecord( Ogre::VertexDeclaration& declaration, unsigned short source, unsigned int texCoord, bool blend )
{
    size_t offset = 0;
    for ( unsigned int i=0; i<4; ++i )
    {
        declaration.addElement( source, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( texCoord + i ) );
        offset += 16;
    }
    declaration.addElement( source, offset, Ogre::VET_UBYTE4_NORM, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( texCoord + 4 ) );
    offset += 4;
    if ( blend )
        declaration.addElement( source, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( texCoord + 5 ) );
}

}


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

unsigned int
CMeshParticleBatch::GetFirstFreeTexCoord( const Ogre::Mesh& mesh )
{GUCEF_TRACE;

    unsigned int first = 1;
    if ( GUCEF_NULL != mesh.sharedVertexData )
        first = std::max< unsigned int >( first, (unsigned int) mesh.sharedVertexData->vertexDeclaration->getNextFreeTextureCoordinate() );
    for ( size_t i=0; i<mesh.getNumSubMeshes(); ++i )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( i );
        if ( subMesh->useSharedVertices || GUCEF_NULL == subMesh->vertexData )
            continue;
        first = std::max< unsigned int >( first, (unsigned int) subMesh->vertexData->vertexDeclaration->getNextFreeTextureCoordinate() );
    }
    return first;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::FitsTexCoords( unsigned int texCoord, bool blend )
{GUCEF_TRACE;

    return texCoord + ( blend ? 6 : 5 ) <= MaxTexCoordSets;
}

/*-------------------------------------------------------------------------*/

CMeshParticleBatch::CMeshParticleBatch( const Ogre::MeshPtr& mesh, unsigned int subMesh, unsigned int lod, unsigned int texCoord, bool blend, bool forceCpuExpansion )
    : Ogre::Renderable()
    , m_mesh( mesh )
    , m_material()
    , m_operation()
    , m_vertexData( GUCEF_NULL )
    , m_indexData( GUCEF_NULL )
    , m_source()
    , m_subMesh( subMesh )
    , m_lod( lod )
    , m_texCoord( texCoord )
    , m_blend( blend )
    , m_cpu( forceCpuExpansion )
    , m_valid( false )
    , m_instanceSource( 0 )
    , m_recordSize( RecordBaseSize + ( blend ? RecordBlendSize : 0 ) )
    , m_sourceVertexCount( 0 )
    , m_sourceIndexCount( 0 )
    , m_capacity( 0 )
    , m_count( 0 )
    , m_recordBuffer()
    , m_records()
    , m_node( GUCEF_NULL )
    , m_isLocal( false )
    , m_centre( Ogre::Vector3::ZERO )
    , m_castShadows( false )
{GUCEF_TRACE;

    if ( !mesh || subMesh >= mesh->getNumSubMeshes() || !FitsTexCoords( texCoord, blend ) )
        return;
    try
    {
        Ogre::SubMesh* sub = mesh->getSubMesh( subMesh );
        const unsigned short lodCount = (unsigned short) mesh->getNumLodLevels();
        sub->_getRenderOperation( m_source, (unsigned short) std::min< unsigned int >( lod, lodCount > 0 ? lodCount - 1 : 0 ) );
        if ( GUCEF_NULL == m_source.vertexData )
            return;
        if ( !m_cpu && GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != Ogre::Root::getSingleton().getRenderSystem() )
            m_cpu = !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA );
        m_valid = m_cpu ? BuildExpanded( m_source ) : BuildInstanced( m_source );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMeshParticleBatch: the mesh " << mesh->getName() << " cannot be drawn per particle: " << e.getDescription() );
        m_valid = false;
    }
}

/*-------------------------------------------------------------------------*/

CMeshParticleBatch::~CMeshParticleBatch()
{GUCEF_TRACE;

    OGRE_DELETE m_vertexData;
    if ( m_cpu )
        OGRE_DELETE m_indexData;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::BuildInstanced( const Ogre::RenderOperation& source )
{GUCEF_TRACE;

    m_vertexData = HasBlendData( *source.vertexData ) ? source.vertexData->_cloneRemovingBlendData() : source.vertexData->clone( false );
    m_instanceSource = (unsigned short) ( m_vertexData->vertexDeclaration->getMaxSource() + 1 );
    DeclareRecord( *m_vertexData->vertexDeclaration, m_instanceSource, m_texCoord, m_blend );
    m_indexData = source.indexData;
    m_operation.vertexData = m_vertexData;
    m_operation.indexData = source.useIndexes ? m_indexData : GUCEF_NULL;
    m_operation.useIndexes = source.useIndexes && GUCEF_NULL != m_indexData;
    m_operation.operationType = source.operationType;
    m_operation.numberOfInstances = 0;
    m_operation.srcRenderable = this;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::BuildExpanded( const Ogre::RenderOperation& source )
{GUCEF_TRACE;

    if ( Ogre::RenderOperation::OT_TRIANGLE_LIST != source.operationType && Ogre::RenderOperation::OT_LINE_LIST != source.operationType &&
         Ogre::RenderOperation::OT_POINT_LIST != source.operationType )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMeshParticleBatch: a mesh of strips or fans cannot be copied per particle without instance data: refused" );
        return false;
    }
    m_sourceVertexCount = (unsigned int) source.vertexData->vertexCount;
    m_sourceIndexCount = source.useIndexes && GUCEF_NULL != source.indexData ? (unsigned int) source.indexData->indexCount : 0;
    if ( 0 == m_sourceVertexCount )
        return false;
    m_operation.operationType = source.operationType;
    m_operation.useIndexes = m_sourceIndexCount > 0;
    m_operation.numberOfInstances = 1;
    m_operation.srcRenderable = this;
    return GrowExpansion( 16 );
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::GrowExpansion( unsigned int capacity )
{GUCEF_TRACE;

    const Ogre::VertexData& original = *m_source.vertexData;
    Ogre::HardwareBufferManager& manager = Ogre::HardwareBufferManager::getSingleton();
    OGRE_DELETE m_vertexData;
    m_vertexData = OGRE_NEW Ogre::VertexData();
    m_vertexData->vertexDeclaration = original.vertexDeclaration->clone();
    const unsigned int copied = m_sourceVertexCount;
    for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator it = original.vertexBufferBinding->getBindings().begin();
          it != original.vertexBufferBinding->getBindings().end(); ++it )
    {
        const Ogre::HardwareVertexBufferSharedPtr& buffer = it->second;
        const size_t vertexSize = buffer->getVertexSize();
        GUCEF::vector< UInt8 > one( vertexSize * copied );
        buffer->readData( vertexSize * original.vertexStart, vertexSize * copied, &one[ 0 ] );
        GUCEF::vector< UInt8 > all( one.size() * capacity );
        for ( unsigned int k=0; k<capacity; ++k )
            ::memcpy( &all[ k * one.size() ], &one[ 0 ], one.size() );
        Ogre::HardwareVertexBufferSharedPtr target = manager.createVertexBuffer( vertexSize, (size_t) copied * capacity, Ogre::HBU_GPU_ONLY );
        target->writeData( 0, all.size(), &all[ 0 ], true );
        m_vertexData->vertexBufferBinding->setBinding( it->first, target );
    }
    m_instanceSource = (unsigned short) ( m_vertexData->vertexDeclaration->getMaxSource() + 1 );
    DeclareRecord( *m_vertexData->vertexDeclaration, m_instanceSource, m_texCoord, m_blend );
    m_vertexData->vertexStart = 0;
    m_vertexData->vertexCount = 0;

    if ( m_sourceIndexCount > 0 )
    {
        OGRE_DELETE m_indexData;
        m_indexData = OGRE_NEW Ogre::IndexData();
        const Ogre::HardwareIndexBufferSharedPtr& indices = m_source.indexData->indexBuffer;
        const bool is32 = Ogre::HardwareIndexBuffer::IT_32BIT == indices->getType();
        GUCEF::vector< UInt32 > one( m_sourceIndexCount );
        if ( is32 )
            indices->readData( m_source.indexData->indexStart * 4, m_sourceIndexCount * 4, &one[ 0 ] );
        else
        {
            GUCEF::vector< UInt16 > small( m_sourceIndexCount );
            indices->readData( m_source.indexData->indexStart * 2, m_sourceIndexCount * 2, &small[ 0 ] );
            for ( unsigned int i=0; i<m_sourceIndexCount; ++i )
                one[ i ] = small[ i ];
        }
        GUCEF::vector< UInt32 > all( (size_t) m_sourceIndexCount * capacity );
        for ( unsigned int k=0; k<capacity; ++k )
            for ( unsigned int i=0; i<m_sourceIndexCount; ++i )
                all[ (size_t) k * m_sourceIndexCount + i ] = one[ i ] - (unsigned int) original.vertexStart + k * copied;
        m_indexData->indexBuffer = manager.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_32BIT, all.size(), Ogre::HBU_GPU_ONLY );
        m_indexData->indexBuffer->writeData( 0, all.size() * 4, &all[ 0 ], true );
        m_indexData->indexStart = 0;
        m_indexData->indexCount = 0;
        m_operation.indexData = m_indexData;
    }
    m_operation.vertexData = m_vertexData;
    m_capacity = capacity;
    m_recordBuffer.reset();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::EnsureRecordBuffer( unsigned int rows )
{GUCEF_TRACE;

    if ( m_recordBuffer && m_recordBuffer->getNumVertices() >= rows )
        return;
    const unsigned int capacity = GrowCapacity( m_recordBuffer ? (unsigned int) m_recordBuffer->getNumVertices() : 0, rows );
    m_recordBuffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( m_recordSize, capacity, Ogre::HBU_CPU_TO_GPU );
    if ( !m_cpu )
    {
        m_recordBuffer->setIsInstanceData( true );
        m_recordBuffer->setInstanceDataStepRate( 1 );
    }
    m_vertexData->vertexBufferBinding->setBinding( m_instanceSource, m_recordBuffer );
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::IsCpuExpanded( void ) const
{GUCEF_TRACE;

    return m_cpu;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::Begin( void )
{GUCEF_TRACE;

    m_count = 0;
    m_records.clear();
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::Add( const float rows[ 12 ], const float uvRect[ 4 ], const float blend[ 4 ], unsigned int colour )
{GUCEF_TRACE;

    const size_t base = m_records.size();
    m_records.resize( base + m_recordSize );
    unsigned char* record = &m_records[ base ];
    ::memcpy( record, rows, 48 );
    ::memcpy( record + 48, uvRect, 16 );
    ::memcpy( record + 64, &colour, 4 );
    if ( m_blend )
        ::memcpy( record + 68, blend, 16 );
    ++m_count;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::End( void )
{GUCEF_TRACE;

    if ( !m_valid || 0 == m_count )
    {
        m_operation.numberOfInstances = m_cpu ? 1 : 0;
        if ( m_valid && m_cpu )
        {
            m_vertexData->vertexCount = 0;
            if ( GUCEF_NULL != m_indexData && m_operation.useIndexes )
                m_indexData->indexCount = 0;
        }
        return;
    }
    try
    {
        if ( !m_cpu )
        {
            EnsureRecordBuffer( m_count );
            m_recordBuffer->writeData( 0, m_records.size(), &m_records[ 0 ], true );
            m_operation.numberOfInstances = m_count;
            return;
        }

        if ( m_count > m_capacity )
            GrowExpansion( GrowCapacity( m_capacity, m_count ) );
        // the record of a particle once for every vertex of its copy
        const unsigned int rows = m_count * m_sourceVertexCount;
        EnsureRecordBuffer( rows );
        GUCEF::vector< UInt8 > expanded( (size_t) rows * m_recordSize );
        for ( unsigned int p=0; p<m_count; ++p )
            for ( unsigned int v=0; v<m_sourceVertexCount; ++v )
                ::memcpy( &expanded[ ( (size_t) p * m_sourceVertexCount + v ) * m_recordSize ], &m_records[ (size_t) p * m_recordSize ], m_recordSize );
        m_recordBuffer->writeData( 0, expanded.size(), &expanded[ 0 ], true );
        m_vertexData->vertexCount = rows;
        if ( m_operation.useIndexes )
            m_indexData->indexCount = (size_t) m_count * m_sourceIndexCount;
        m_operation.numberOfInstances = 1;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMeshParticleBatch: cannot write the particle records: " << e.getDescription() );
        m_valid = false;
    }
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleBatch::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleBatch::GetVertexCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_vertexData && m_cpu ? (unsigned int) m_vertexData->vertexCount : m_sourceVertexCount > 0 ? m_sourceVertexCount : ( GUCEF_NULL != m_source.vertexData ? (unsigned int) m_source.vertexData->vertexCount : 0 );
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleBatch::GetSubMeshIndex( void ) const
{GUCEF_TRACE;

    return m_subMesh;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::SetMaterialPtr( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    m_material = material;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::SetSpace( const Ogre::Node* node, bool isLocal )
{GUCEF_TRACE;

    m_node = node;
    m_isLocal = isLocal;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::SetViewCentre( const Ogre::Vector3& worldCentre )
{GUCEF_TRACE;

    m_centre = worldCentre;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::SetCastShadows( bool castShadows )
{GUCEF_TRACE;

    m_castShadows = castShadows;
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CMeshParticleBatch::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    op = m_operation;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleBatch::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    // the matrices of the records take a vertex to the space of the particles
    if ( m_isLocal && GUCEF_NULL != m_node )
        *xform = m_node->_getFullTransform();
    else
        *xform = Ogre::Matrix4::IDENTITY;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CMeshParticleBatch::getSquaredViewDepth( const Ogre::Camera* camera ) const
{GUCEF_TRACE;

    return ( m_centre - camera->getLodCamera()->getDerivedPosition() ).squaredLength();
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CMeshParticleBatch::getLights( void ) const
{GUCEF_TRACE;

    static const Ogre::LightList noLights;
    return noLights;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleBatch::getCastsShadows( void ) const
{GUCEF_TRACE;

    return m_castShadows;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
