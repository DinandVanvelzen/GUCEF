/*
 *  animpluginOGRE: the renderable of a cloth: a clone of the cloth submeshes of an entity whose positions and normals are written every update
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

#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreMeshManager.h"
#include "OgreSkeletonManager.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreVertexIndexData.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreClothRenderable.h"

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

COgreClothRenderable::COgreClothRenderable( void )
    : m_source( GUCEF_NULL )
    , m_entity( GUCEF_NULL )
    , m_mesh()
    , m_identitySkeleton()
    , m_subMeshes()
    , m_bytes()
    , m_vertexCount( 0 )
    , m_isHidden( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreClothRenderable::~COgreClothRenderable()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreClothRenderable::GetVertexDataOwners( const Ogre::Mesh& mesh, const TUInt32Vector& subMeshes, TUInt32Vector& owners )
{GUCEF_TRACE;

    owners.clear();
    bool isSharedTaken = false;
    for ( size_t s=0; s<subMeshes.size(); ++s )
    {
        const bool isShared = subMeshes[ s ] < mesh.getNumSubMeshes() && mesh.getSubMesh( (unsigned short) subMeshes[ s ] )->useSharedVertices;
        if ( isShared && isSharedTaken )
            continue;
        isSharedTaken = isSharedTaken || isShared;
        owners.push_back( subMeshes[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::Create( Ogre::Entity& source, const TUInt32Vector& subMeshes, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    Ogre::SceneNode* node = source.getParentSceneNode();
    Ogre::SceneManager* manager = source._getManager();
    const Ogre::MeshPtr& sourceMesh = source.getMesh();
    if ( GUCEF_NULL == node || GUCEF_NULL == manager || !sourceMesh )
    {
        problem = "the entity " + CORE::CString( source.getName().c_str() ) + " is not attached to a scene node";
        return false;
    }
    if ( subMeshes.empty() )
    {
        problem = "no submesh is named";
        return false;
    }

    static UInt32 counter = 0;
    const Ogre::String name = ( "gucefCloth/" + CORE::UInt32ToString( ++counter ) + "/" + CORE::CString( source.getName().c_str() ) ).STL_String();
    Ogre::MeshPtr mesh;
    Ogre::SkeletonPtr identitySkeleton;
    TSubMeshBytesVector bytes;
    bool isOgreLayout = false;
    try
    {
        mesh = Ogre::MeshManager::getSingleton().createManual( name, sourceMesh->getGroup() );
        Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
        UInt32 first = 0;
        for ( size_t s=0; s<subMeshes.size(); ++s )
        {
            if ( subMeshes[ s ] >= sourceMesh->getNumSubMeshes() )
            {
                problem = "the mesh " + CORE::CString( sourceMesh->getName().c_str() ) + " has no submesh " + CORE::UInt32ToString( subMeshes[ s ] );
                Ogre::MeshManager::getSingleton().remove( mesh );
                return false;
            }
            const Ogre::SubMesh* original = sourceMesh->getSubMesh( (unsigned short) subMeshes[ s ] );
            const bool isShared = original->useSharedVertices;
            const Ogre::VertexData* sourceData = isShared ? sourceMesh->sharedVertexData : original->vertexData;
            if ( GUCEF_NULL == sourceData || Ogre::RenderOperation::OT_TRIANGLE_LIST != original->operationType )
            {
                problem = "the submesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " of the mesh " + CORE::CString( sourceMesh->getName().c_str() ) + " is not a triangle list with vertex data";
                Ogre::MeshManager::getSingleton().remove( mesh );
                return false;
            }
            const Ogre::VertexData& data = *sourceData;
            const Ogre::VertexElement* position = data.vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
            if ( GUCEF_NULL == position || Ogre::VET_FLOAT3 != position->getType() )
            {
                problem = "the submesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " has no position as 3 floats";
                Ogre::MeshManager::getSingleton().remove( mesh );
                return false;
            }
            const Ogre::VertexElement* normal = data.vertexDeclaration->findElementBySemantic( Ogre::VES_NORMAL );
            if ( GUCEF_NULL != normal && Ogre::VET_FLOAT3 != normal->getType() )
                normal = GUCEF_NULL;

            // every named submesh is cloned with its indices and material; the vertex data is cloned once: the shared vertex data of the mesh
            // by the first named submesh that uses it
            Ogre::SubMesh* clone = mesh->createSubMesh();
            clone->useSharedVertices = isShared;
            clone->operationType = original->operationType;
            OGRE_DELETE clone->indexData;
            clone->indexData = original->indexData->clone( true, &buffers );
            clone->setMaterialName( source.getSubEntity( subMeshes[ s ] )->getMaterialName(), sourceMesh->getGroup() );
            if ( isShared && GUCEF_NULL != mesh->sharedVertexData )
                continue;
            Ogre::VertexData* target = OGRE_NEW Ogre::VertexData( &buffers );
            if ( isShared )
                mesh->sharedVertexData = target;
            else
                clone->vertexData = target;
            target->vertexCount = data.vertexCount;
            target->vertexStart = data.vertexStart;
            const Ogre::VertexDeclaration::VertexElementList& elements = data.vertexDeclaration->getElements();
            for ( Ogre::VertexDeclaration::VertexElementList::const_iterator e = elements.begin(); e != elements.end(); ++e )
                target->vertexDeclaration->addElement( e->getSource(), e->getOffset(), e->getType(), e->getSemantic(), e->getIndex() );

            SSubMeshBytes entry;
            entry.target = target;
            entry.firstVertex = first;
            entry.vertexCount = (UInt32) data.vertexCount;
            entry.positionSource = position->getSource();
            entry.positionOffset = (UInt16) position->getOffset();
            entry.hasNormal = GUCEF_NULL != normal;
            entry.normalSource = GUCEF_NULL != normal ? normal->getSource() : 0;
            entry.normalOffset = GUCEF_NULL != normal ? (UInt16) normal->getOffset() : 0;
            entry.strideOfPosition = 0;
            entry.strideOfNormal = 0;
            // the contents of the source buffers
            const Ogre::VertexBufferBinding::VertexBufferBindingMap& bindings = data.vertexBufferBinding->getBindings();
            for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator b = bindings.begin(); b != bindings.end(); ++b )
            {
                const Ogre::HardwareVertexBufferSharedPtr& sourceBuffer = b->second;
                if ( entry.sources.size() <= b->first )
                    entry.sources.resize( b->first + 1 );
                GUCEF::vector< UInt8 >& content = entry.sources[ b->first ];
                content.resize( sourceBuffer->getSizeInBytes() );
                try
                {
                    sourceBuffer->readData( 0, content.size(), &content[ 0 ] );
                }
                catch ( const Ogre::Exception& e )
                {
                    problem = "the vertex buffer at source " + CORE::UInt32ToString( b->first ) + " of the submesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " of the mesh " +
                              CORE::CString( sourceMesh->getName().c_str() ) + " cannot be read (a write only buffer without a shadow buffer cannot be read back by every render system): " + e.getDescription().c_str();
                    Ogre::MeshManager::getSingleton().remove( mesh );
                    return false;
                }
                if ( b->first == entry.positionSource )
                    entry.strideOfPosition = (UInt16) sourceBuffer->getVertexSize();
                if ( b->first == entry.normalSource )
                    entry.strideOfNormal = (UInt16) sourceBuffer->getVertexSize();
            }

            // the layout of Ogre: the clone is skinned by its skeleton of one bone, with that bone as the only influence of every vertex
            const Ogre::VertexElement* blendIndices = data.vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_INDICES );
            const Ogre::VertexElement* blendWeights = data.vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_WEIGHTS );
            if ( GUCEF_NULL != blendIndices && GUCEF_NULL != blendWeights && Ogre::VET_UBYTE4 == blendIndices->getType() )
            {
                const Ogre::VertexElementType weightType = blendWeights->getType();
                if ( Ogre::VET_UBYTE4_NORM != weightType && Ogre::VET_FLOAT1 != weightType && Ogre::VET_FLOAT2 != weightType && Ogre::VET_FLOAT3 != weightType && Ogre::VET_FLOAT4 != weightType )
                {
                    problem = "the blend weights of the submesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " of the mesh " + CORE::CString( sourceMesh->getName().c_str() ) + " are neither floats nor 4 normalised bytes";
                    Ogre::MeshManager::getSingleton().remove( mesh );
                    return false;
                }
                const size_t indexStride = data.vertexBufferBinding->getBuffer( blendIndices->getSource() )->getVertexSize();
                const size_t weightStride = data.vertexBufferBinding->getBuffer( blendWeights->getSource() )->getVertexSize();
                for ( UInt32 v=0; v<entry.vertexCount; ++v )
                {
                    UInt8* indexAt = &entry.sources[ blendIndices->getSource() ][ (size_t) v * indexStride + blendIndices->getOffset() ];
                    UInt8* weightAt = &entry.sources[ blendWeights->getSource() ][ (size_t) v * weightStride + blendWeights->getOffset() ];
                    memset( indexAt, 0, 4 );
                    memset( weightAt, 0, Ogre::VertexElement::getTypeSize( weightType ) );
                    const Float32 one = 1.0f;
                    if ( Ogre::VET_UBYTE4_NORM == weightType )
                        weightAt[ 0 ] = 255;
                    else
                        memcpy( weightAt, &one, 4 );
                }
                ( isShared ? mesh->sharedBlendIndexToBoneIndexMap : clone->blendIndexToBoneIndexMap ).assign( 1, 0 );
                isOgreLayout = true;
            }

            for ( size_t b=0; b<entry.sources.size(); ++b )
            {
                if ( entry.sources[ b ].empty() )
                    continue;
                const Ogre::HardwareVertexBufferSharedPtr& sourceBuffer = data.vertexBufferBinding->getBuffer( (unsigned short) b );
                Ogre::HardwareVertexBufferSharedPtr copy = buffers.createVertexBuffer( sourceBuffer->getVertexSize(), sourceBuffer->getNumVertices(), Ogre::HBU_CPU_TO_GPU, true );
                copy->writeData( 0, entry.sources[ b ].size(), &entry.sources[ b ][ 0 ], true );
                target->vertexBufferBinding->setBinding( (unsigned short) b, copy );
            }
            bytes.push_back( entry );
            first += entry.vertexCount;
        }
        if ( isOgreLayout )
        {
            identitySkeleton = Ogre::SkeletonManager::getSingleton().create( name + "/identity", sourceMesh->getGroup(), true );
            identitySkeleton->createBone( "root", 0 );
            identitySkeleton->setBindingPose();
            mesh->_notifySkeleton( identitySkeleton );
        }
        // the cloth moves the vertices: the bounds are those of the source with room around them
        const Ogre::AxisAlignedBox& bounds = sourceMesh->getBounds();
        const Ogre::Vector3 size = bounds.getSize();
        mesh->_setBounds( Ogre::AxisAlignedBox( bounds.getMinimum() - size, bounds.getMaximum() + size ), false );
        mesh->_setBoundingSphereRadius( sourceMesh->getBoundingSphereRadius() * 3.0f );

        Ogre::Entity* entity = manager->createEntity( name, mesh );
        entity->setRenderQueueGroup( source.getRenderQueueGroup() );
        entity->setCastShadows( source.getCastShadows() );
        entity->setVisibilityFlags( source.getVisibilityFlags() );
        entity->setQueryFlags( source.getQueryFlags() );
        node->attachObject( entity );
        m_entity = entity;
        m_vertexCount = first;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( "the cloth geometry of the entity " ) + source.getName().c_str() + " cannot be made: " + e.getDescription().c_str();
        if ( mesh )
            Ogre::MeshManager::getSingleton().remove( mesh );
        if ( identitySkeleton )
            Ogre::SkeletonManager::getSingleton().remove( identitySkeleton );
        return false;
    }
    m_source = &source;
    m_mesh = mesh;
    m_identitySkeleton = identitySkeleton;
    m_subMeshes = subMeshes;
    m_bytes = bytes;
    SetSourceHidden( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreClothRenderable::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_source )
        SetSourceHidden( false );
    if ( GUCEF_NULL != m_entity )
    {
        Ogre::SceneManager* manager = m_entity->_getManager();
        if ( GUCEF_NULL != m_entity->getParentSceneNode() )
            m_entity->getParentSceneNode()->detachObject( m_entity );
        if ( GUCEF_NULL != manager )
            manager->destroyEntity( m_entity );
        m_entity = GUCEF_NULL;
    }
    if ( m_mesh )
    {
        Ogre::MeshManager::getSingleton().remove( m_mesh );
        m_mesh.reset();
    }
    if ( m_identitySkeleton )
    {
        Ogre::SkeletonManager::getSingleton().remove( m_identitySkeleton );
        m_identitySkeleton.reset();
    }
    m_source = GUCEF_NULL;
    m_subMeshes.clear();
    m_bytes.clear();
    m_vertexCount = 0;
    m_isHidden = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
COgreClothRenderable::GetEntity( void ) const
{GUCEF_TRACE;

    return m_entity;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreClothRenderable::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::HasIdentitySkeleton( void ) const
{GUCEF_TRACE;

    return m_identitySkeleton ? true : false;
}

/*-------------------------------------------------------------------------*/

const COgreClothRenderable::TUInt32Vector&
COgreClothRenderable::GetSubMeshes( void ) const
{GUCEF_TRACE;

    return m_subMeshes;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::IsSourceHidden( void ) const
{GUCEF_TRACE;

    return m_isHidden;
}

/*-------------------------------------------------------------------------*/

void
COgreClothRenderable::SetSourceHidden( bool isHidden )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_source )
        return;
    for ( size_t s=0; s<m_subMeshes.size(); ++s )
        if ( m_subMeshes[ s ] < m_source->getNumSubEntities() )
            m_source->getSubEntity( m_subMeshes[ s ] )->setVisible( !isHidden );
    m_isHidden = isHidden;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::Write( const TFloat32Vector& positions, const TFloat32Vector& normals )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity || positions.size() != (size_t) m_vertexCount * 3 || ( !normals.empty() && normals.size() != positions.size() ) )
        return false;
    for ( size_t s=0; s<m_bytes.size(); ++s )
    {
        SSubMeshBytes& entry = m_bytes[ s ];
        for ( UInt32 v=0; v<entry.vertexCount; ++v )
        {
            const size_t at = (size_t) ( entry.firstVertex + v ) * 3;
            memcpy( &entry.sources[ entry.positionSource ][ (size_t) v * entry.strideOfPosition + entry.positionOffset ], &positions[ at ], 12 );
            if ( entry.hasNormal && !normals.empty() )
                memcpy( &entry.sources[ entry.normalSource ][ (size_t) v * entry.strideOfNormal + entry.normalOffset ], &normals[ at ], 12 );
        }
        // only the buffers that hold a written element are uploaded
        for ( size_t b=0; b<entry.sources.size(); ++b )
        {
            const bool isWritten = b == entry.positionSource || ( entry.hasNormal && !normals.empty() && b == entry.normalSource );
            if ( isWritten && !entry.sources[ b ].empty() )
                entry.target->vertexBufferBinding->getBuffer( (unsigned short) b )->writeData( 0, entry.sources[ b ].size(), &entry.sources[ b ][ 0 ], true );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreClothRenderable::Read( TFloat32Vector& positions, TFloat32Vector& normals ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return false;
    positions.assign( (size_t) m_vertexCount * 3, 0.0f );
    normals.assign( (size_t) m_vertexCount * 3, 0.0f );
    for ( size_t s=0; s<m_bytes.size(); ++s )
    {
        const SSubMeshBytes& entry = m_bytes[ s ];
        const Ogre::VertexData& data = *entry.target;
        GUCEF::vector< GUCEF::vector< UInt8 > > content( entry.sources.size() );
        for ( size_t b=0; b<entry.sources.size(); ++b )
        {
            if ( b != entry.positionSource && !( entry.hasNormal && b == entry.normalSource ) )
                continue;
            const Ogre::HardwareVertexBufferSharedPtr& buffer = data.vertexBufferBinding->getBuffer( (unsigned short) b );
            content[ b ].resize( buffer->getSizeInBytes() );
            buffer->readData( 0, content[ b ].size(), &content[ b ][ 0 ] );
        }
        for ( UInt32 v=0; v<entry.vertexCount; ++v )
        {
            const size_t at = (size_t) ( entry.firstVertex + v ) * 3;
            memcpy( &positions[ at ], &content[ entry.positionSource ][ (size_t) v * entry.strideOfPosition + entry.positionOffset ], 12 );
            if ( entry.hasNormal )
                memcpy( &normals[ at ], &content[ entry.normalSource ][ (size_t) v * entry.strideOfNormal + entry.normalOffset ], 12 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
