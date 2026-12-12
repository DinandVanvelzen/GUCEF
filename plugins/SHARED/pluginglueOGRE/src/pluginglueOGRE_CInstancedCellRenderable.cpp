/*
 *  pluginglueOGRE: One spatial cell of an instance batch drawn with hardware instancing: one draw call per submesh for all instances of the cell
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreCamera.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh.h"
#include "OgreRenderQueue.h"
#include "OgreRenderOperation.h"
#include "OgreHardwareBufferManager.h"
#include "OgreVertexIndexData.h"
#include "OgreLodStrategy.h"
#include "OgreMaterial.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#include "pluginglueOGRE_CInstancedCellRenderable.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CInstancedCellRenderable::MaxMeshTexCoordSets;

namespace {

const UInt32 InstanceVertexSize = 3 * 4 * sizeof( Float32 );        /**< three float4 */

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The drawing of one submesh at one level of detail: what Ogre puts in the render queue */
class CInstancedCellRenderable::CPart : public Ogre::Renderable
{
    public:

    CPart( CInstancedCellRenderable& owner, const Ogre::MaterialPtr& material, Ogre::VertexData* vertexData,
           Ogre::IndexData* indexData, Ogre::RenderOperation::OperationType type, UInt32 instanceCount )
        : Ogre::Renderable()
        , m_owner( owner )
        , m_material( material )
        , m_operation()
    {GUCEF_TRACE;

        m_operation.vertexData = vertexData;
        m_operation.indexData = indexData;
        m_operation.useIndexes = GUCEF_NULL != indexData && indexData->indexCount > 0;
        m_operation.operationType = type;
        m_operation.numberOfInstances = instanceCount;
        m_operation.srcRenderable = this;
    }

    virtual ~CPart() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_material;
    }

    void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        op = m_operation;
    }

    /** The instance matrices are world matrices */
    void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        *xform = Ogre::Matrix4::IDENTITY;
    }

    Ogre::Real getSquaredViewDepth( const Ogre::Camera* camera ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const Ogre::Node* node = m_owner.getParentNode();
        return GUCEF_NULL == node ? 0.0f : node->getSquaredViewDepth( camera->getLodCamera() );
    }

    const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_owner.queryLights();
    }

    bool getCastsShadows( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_owner.getCastShadows();
    }

    private:

    CPart( const CPart& src );
    CPart& operator=( const CPart& src );

    CInstancedCellRenderable& m_owner;
    Ogre::MaterialPtr m_material;
    Ogre::RenderOperation m_operation;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CInstancedCellRenderable::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName( "GucefInstancedCell" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::GetInstanceTexCoord( const Ogre::Mesh& mesh, UInt32& texCoord )
{GUCEF_TRACE;

    // index 0 stands for 'not instanced' in the shader stage
    UInt32 first = 1;
    if ( GUCEF_NULL != mesh.sharedVertexData )
        first = std::max< UInt32 >( first, mesh.sharedVertexData->vertexDeclaration->getNextFreeTextureCoordinate() );
    for ( size_t i=0; i<mesh.getNumSubMeshes(); ++i )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( i );
        if ( subMesh->useSharedVertices || GUCEF_NULL == subMesh->vertexData )
            continue;
        const UInt32 next = subMesh->vertexData->vertexDeclaration->getNextFreeTextureCoordinate();
        if ( next > first )
            first = next;
    }
    texCoord = first;
    return first <= MaxMeshTexCoordSets;
}

/*-------------------------------------------------------------------------*/

CInstancedCellRenderable::CInstancedCellRenderable( const Ogre::String& name )
    : Ogre::MovableObject( name )
    , m_mesh()
    , m_instanceBuffer()
    , m_vertexData()
    , m_parts()
    , m_partsPerLod()
    , m_localRows()
    , m_bufferWritten( false )
    , m_instanceCount( 0 )
    , m_lodCount( 1 )
    , m_lod( 0 )
    , m_bufferWriteCount( 0 )
    , m_inRange( true )
    , m_visibleFrom( 0.0f )
    , m_visibleTo( 0.0f )
    , m_bounds()
    , m_radius( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<12; ++i )
        m_lastWorld[ i ] = 0.0f;
    m_bounds.setNull();
}

/*-------------------------------------------------------------------------*/

CInstancedCellRenderable::~CInstancedCellRenderable()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_parts.size(); ++i )
        delete m_parts[ i ];
    m_parts.clear();
    for ( size_t i=0; i<m_vertexData.size(); ++i )
        delete m_vertexData[ i ];
    m_vertexData.clear();
}

/*-------------------------------------------------------------------------*/

namespace {

/** A copy of vertex data that shares the buffers of the original and has the instance matrices as a further buffer */
Ogre::VertexData*
MakeInstancedVertexData( const Ogre::VertexData& original, bool removeBlendData, const Ogre::HardwareVertexBufferSharedPtr& instanceBuffer, UInt32 texCoord )
{GUCEF_TRACE;

    Ogre::VertexData* data = removeBlendData ? original._cloneRemovingBlendData() : original.clone( false );
    const unsigned short source = (unsigned short) ( data->vertexDeclaration->getMaxSource() + 1 );
    size_t offset = 0;
    for ( UInt32 i=0; i<3; ++i )
    {
        data->vertexDeclaration->addElement( source, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( texCoord + i ) );
        offset = data->vertexDeclaration->getVertexSize( source );
    }
    data->vertexBufferBinding->setBinding( source, instanceBuffer );
    return data;
}

}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::Initialize( const Ogre::MeshPtr& mesh, const TMaterialVector& materials, const Float32 rowsOfMesh[ 12 ],
                                      const Float32* instanceRows, UInt32 instanceCount, const Float32 boundsMin[ 3 ], const Float32 boundsMax[ 3 ],
                                      Float32 visibleFrom, Float32 visibleTo, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_parts.empty() )
    {
        problem = "the object is set up already";
        return false;
    }
    if ( !mesh || 0 == mesh->getNumSubMeshes() || materials.size() < mesh->getNumSubMeshes() )
    {
        problem = "the mesh has no submeshes or there is not a material for each";
        return false;
    }
    if ( 0 == instanceCount || GUCEF_NULL == instanceRows )
    {
        problem = "there are no instances";
        return false;
    }
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    if ( GUCEF_NULL == renderSystem || !renderSystem->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA ) )
    {
        problem = "the render system cannot draw instances from a vertex buffer";
        return false;
    }
    UInt32 texCoord = 0;
    if ( !GetInstanceTexCoord( *mesh, texCoord ) )
    {
        problem = "the mesh " + CORE::CString( mesh->getName().c_str() ) + " uses too many texture coordinate sets to have the instance matrix beside them";
        return false;
    }

    // the vertex data of every submesh, shared vertices once
    const bool removeBlendData = mesh->hasSkeleton();
    m_instanceBuffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( InstanceVertexSize, instanceCount, Ogre::HBU_CPU_TO_GPU );
    m_instanceBuffer->setIsInstanceData( true );
    m_instanceBuffer->setInstanceDataStepRate( 1 );
    Ogre::VertexData* shared = GUCEF_NULL;
    if ( GUCEF_NULL != mesh->sharedVertexData )
    {
        shared = MakeInstancedVertexData( *mesh->sharedVertexData, removeBlendData, m_instanceBuffer, texCoord );
        m_vertexData.push_back( shared );
    }
    GUCEF::vector< Ogre::VertexData* > dataOfSubMesh( mesh->getNumSubMeshes(), (Ogre::VertexData*) GUCEF_NULL );
    UInt32 lodCount = mesh->getNumLodLevels() > 0 ? (UInt32) mesh->getNumLodLevels() : 1;
    for ( size_t s=0; s<mesh->getNumSubMeshes(); ++s )
    {
        const Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
        if ( subMesh->useSharedVertices )
            dataOfSubMesh[ s ] = shared;
        else if ( GUCEF_NULL != subMesh->vertexData )
        {
            dataOfSubMesh[ s ] = MakeInstancedVertexData( *subMesh->vertexData, removeBlendData, m_instanceBuffer, texCoord );
            m_vertexData.push_back( dataOfSubMesh[ s ] );
        }
        if ( GUCEF_NULL == dataOfSubMesh[ s ] )
        {
            problem = "a submesh of the mesh " + CORE::CString( mesh->getName().c_str() ) + " has no vertices";
            return false;
        }
        const UInt32 levels = (UInt32) subMesh->mLodFaceList.size() + 1;
        if ( levels < lodCount )
            lodCount = levels;
    }

    // the renderables: first those of level 0 for every submesh, then of level 1, ...
    m_lodCount = lodCount;
    for ( UInt32 lod=0; lod<lodCount; ++lod )
    {
        for ( size_t s=0; s<mesh->getNumSubMeshes(); ++s )
        {
            Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
            Ogre::IndexData* indexData = 0 == lod ? subMesh->indexData : subMesh->mLodFaceList[ lod - 1 ];
            if ( !materials[ s ] )
            {
                problem = "a submesh of the mesh " + CORE::CString( mesh->getName().c_str() ) + " has no material";
                return false;
            }
            materials[ s ]->load();
            m_parts.push_back( GUCEF_NEW CPart( *this, materials[ s ], dataOfSubMesh[ s ], indexData, subMesh->operationType, instanceCount ) );
        }
        m_partsPerLod.push_back( (UInt32) mesh->getNumSubMeshes() );
    }

    // the matrices of the instances with the placement of the mesh in them
    m_localRows.resize( (size_t) instanceCount * 12 );
    for ( UInt32 i=0; i<instanceCount; ++i )
        CInstanceCellPartition::MultiplyRows( &instanceRows[ (size_t) i * 12 ], rowsOfMesh, &m_localRows[ (size_t) i * 12 ] );

    m_mesh = mesh;
    m_instanceCount = instanceCount;
    m_visibleFrom = visibleFrom;
    m_visibleTo = visibleTo;
    m_bounds.setExtents( boundsMin[ 0 ], boundsMin[ 1 ], boundsMin[ 2 ], boundsMax[ 0 ], boundsMax[ 1 ], boundsMax[ 2 ] );
    const Ogre::Vector3 extent( std::max( fabsf( boundsMin[ 0 ] ), fabsf( boundsMax[ 0 ] ) ),
                                std::max( fabsf( boundsMin[ 1 ] ), fabsf( boundsMax[ 1 ] ) ),
                                std::max( fabsf( boundsMin[ 2 ] ), fabsf( boundsMax[ 2 ] ) ) );
    m_radius = extent.length();
    // Ogre measures the distance to the node, which is the centre of the cell, and adds the bounding radius
    setRenderingDistance( visibleTo );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_instanceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetLodCount( void ) const
{GUCEF_TRACE;

    return m_lodCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return m_lod;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetRenderableCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_parts.size();
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::IsInVisibleRange( void ) const
{GUCEF_TRACE;

    return m_inRange;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetBufferWriteCount( void ) const
{GUCEF_TRACE;

    return m_bufferWriteCount;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CInstancedCellRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CInstancedCellRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CInstancedCellRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    Ogre::MovableObject::_notifyCurrentCamera( camera );
    if ( GUCEF_NULL == mParentNode || m_parts.empty() )
        return;

    const Ogre::Real distance = sqrtf( mParentNode->getSquaredViewDepth( camera->getLodCamera() ) );
    m_inRange = CInstanceCellPartition::IsInVisibleRange( distance, getBoundingRadiusScaled(), m_visibleFrom, m_visibleTo );
    if ( m_inRange && m_lodCount > 1 )
    {
        const Ogre::Real value = m_mesh->getLodStrategy()->getValue( this, camera );
        m_lod = CInstanceCellPartition::ClampLodIndex( m_mesh->getLodIndex( value ), m_lodCount );
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::isVisible( void ) const
{GUCEF_TRACE;

    return m_inRange && Ogre::MovableObject::isVisible();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::WriteInstanceBuffer( void )
{GUCEF_TRACE;

    const Ogre::Affine3& full = _getParentNodeFullTransform();
    Float32 world[ 12 ];
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<4; ++c )
            world[ r * 4 + c ] = full[ r ][ c ];

    if ( m_bufferWritten && 0 == memcmp( world, m_lastWorld, sizeof( world ) ) )
        return;

    Ogre::HardwareBufferLockGuard lock( m_instanceBuffer.get(), Ogre::HardwareBuffer::HBL_DISCARD );
    Float32* dest = static_cast< Float32* >( lock.pData );
    for ( UInt32 i=0; i<m_instanceCount; ++i )
        CInstanceCellPartition::MultiplyRows( world, &m_localRows[ (size_t) i * 12 ], dest + (size_t) i * 12 );
    memcpy( m_lastWorld, world, sizeof( world ) );
    m_bufferWritten = true;
    ++m_bufferWriteCount;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( m_parts.empty() || GUCEF_NULL == mParentNode || !isVisible() )
        return;

    WriteInstanceBuffer();

    size_t first = 0;
    for ( UInt32 lod=0; lod<m_lod && lod<m_partsPerLod.size(); ++lod )
        first += m_partsPerLod[ lod ];
    const size_t end = first + m_partsPerLod[ m_lod < m_partsPerLod.size() ? m_lod : 0 ];
    for ( size_t i=first; i<end && i<m_parts.size(); ++i )
    {
        if ( mRenderQueueIDSet )
            queue->addRenderable( m_parts[ i ], mRenderQueueID, mRenderQueuePriority );
        else
            queue->addRenderable( m_parts[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    size_t index = 0;
    for ( UInt32 lod=0; lod<m_partsPerLod.size(); ++lod )
    {
        for ( UInt32 s=0; s<m_partsPerLod[ lod ] && index<m_parts.size(); ++s, ++index )
            visitor->visit( m_parts[ index ], (ushort) lod, false );
    }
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
