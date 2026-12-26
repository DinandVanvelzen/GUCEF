/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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
#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreLodStrategy.h"
#include "OgreLodStrategyManager.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#include "pluginglueOGRENEXT_COgreNextDynamicMesh.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

// the elements that a piece of a buffer has a multiple of, so that the pieces of 16 bit indices start at 4 bytes
const size_t PieceGranularity = 4;
const UInt32 OffsetBytes = 3 * sizeof( Float32 );
const size_t ShortIndexLimit = 65536;

}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMesh::CStep::CStep( void )
    : kind( KIND_VERTICES )
    , part( 0 )
    , level( 0 )
    , bytesPerElement( 0 )
    , elementCount( 0 )
    , sentCount( 0 )
    , buffer( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMesh::CState::CState( void )
    : mesh()
    , item( GUCEF_NULL )
    , parts()
    , tag( 0 )
    , size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMesh::COgreNextDynamicMesh( void )
    : CIOgreNextUpload()
    , m_sceneManager( GUCEF_NULL )
    , m_vaoManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_name()
    , m_isStatic( false )
    , m_isVisible( true )
    , m_castShadows( true )
    , m_renderQueueGroup( -1 )
    , m_visibilityFlags( 0 )
    , m_hasVisibilityFlags( false )
    , m_objectData( 0 )
    , m_shadowLevelOffset( 0 )
    , m_levelShares()
    , m_datablocks()
    , m_data()
    , m_shortIndices()
    , m_steps()
    , m_step( 0 )
    , m_pendingSize( 0 )
    , m_isBuilding( false )
    , m_isReady( false )
    , m_shown()
    , m_next()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMesh::~COgreNextDynamicMesh()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::Create( Ogre::SceneManager& sceneManager, const CORE::CString& name, const Ogre::Vector3& position, bool isStatic )
{GUCEF_TRACE;

    Destroy();
    const Ogre::SceneMemoryMgrTypes type = isStatic ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC;
    m_sceneManager = &sceneManager;
    m_vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
    m_name = name;
    m_isStatic = isStatic;
    m_node = sceneManager.getRootSceneNode( type )->createChildSceneNode( type, position );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    Discard();
    DestroyState( m_shown );
    m_sceneManager->destroySceneNode( m_node );
    m_node = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_vaoManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMesh::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetPosition( const Ogre::Vector3& position )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_node )
        return;
    m_node->setPosition( position );
    if ( m_isStatic )
        m_sceneManager->notifyStaticDirty( m_node );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::ApplySettings( CState& state ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == state.item )
        return;
    state.item->setCastShadows( m_castShadows );
    if ( m_renderQueueGroup >= 0 )
        state.item->setRenderQueueGroup( (Ogre::uint8) m_renderQueueGroup );
    if ( m_hasVisibilityFlags )
        state.item->setVisibilityFlags( m_visibilityFlags );
    for ( size_t s=0; s<state.parts.size(); ++s )
    {
        Ogre::SubItem* subItem = state.item->getSubItem( s );
        const UInt32 part = state.parts[ s ];
        if ( part < m_datablocks.size() && GUCEF_NULL != m_datablocks[ part ] && m_datablocks[ part ] != subItem->getDatablock() )
            subItem->setDatablock( m_datablocks[ part ] );
        if ( m_objectData != COgreNextObjectDataBuffer::GetIndex( *subItem ) )
            COgreNextObjectDataBuffer::Assign( *subItem, m_objectData );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetDatablock( UInt32 part, Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    if ( part >= m_datablocks.size() )
        m_datablocks.resize( (size_t) part + 1, GUCEF_NULL );
    m_datablocks[ part ] = GUCEF_NULL != datablock ? datablock : Ogre::Root::getSingleton().getHlmsManager()->getDefaultDatablock();
    ApplySettings( m_shown );
    ApplySettings( m_next );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetCastShadows( bool castShadows )
{GUCEF_TRACE;

    m_castShadows = castShadows;
    ApplySettings( m_shown );
    ApplySettings( m_next );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetRenderQueueGroup( UInt8 group )
{GUCEF_TRACE;

    m_renderQueueGroup = group;
    ApplySettings( m_shown );
    ApplySettings( m_next );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetVisibilityFlags( UInt32 flags )
{GUCEF_TRACE;

    m_visibilityFlags = flags;
    m_hasVisibilityFlags = true;
    ApplySettings( m_shown );
    ApplySettings( m_next );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetObjectData( UInt32 index )
{GUCEF_TRACE;

    m_objectData = index;
    ApplySettings( m_shown );
    ApplySettings( m_next );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetLevelScreenShares( const Float32* shares, UInt32 count )
{GUCEF_TRACE;

    m_levelShares.assign( shares, shares + count );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextDynamicMesh::GetScreenShare( const Ogre::Camera& camera, Float32 radius, Float32 distance )
{GUCEF_TRACE;

    const Ogre::Matrix4 projection = camera.getProjectionMatrix();
    const Ogre::Real ratio = distance > 0.0f ? radius / distance : 1.0e6f;
    return (Float32) ( Ogre::Math::PI * 0.25f * projection[ 0 ][ 0 ] * projection[ 1 ][ 1 ] * ratio * ratio );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetShadowLevelOffset( UInt32 levels )
{GUCEF_TRACE;

    m_shadowLevelOffset = levels;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SetVisible( bool isVisible )
{GUCEF_TRACE;

    m_isVisible = isVisible;
    if ( GUCEF_NULL != m_shown.item )
        m_shown.item->setVisible( isVisible );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::AddStep( CStep::EKind kind, UInt32 part, UInt32 level, UInt32 bytesPerElement, size_t elementCount )
{GUCEF_TRACE;

    CStep step;
    step.kind = kind;
    step.part = part;
    step.level = level;
    step.bytesPerElement = bytesPerElement;
    step.elementCount = elementCount;
    m_steps.push_back( step );
    m_pendingSize += (UInt64) bytesPerElement * elementCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMesh::Build( COgreNextDynamicMeshData& data )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager || !data.IsValid() )
        return false;
    Discard();
    m_data.Swap( data );
    m_isBuilding = true;
    for ( UInt32 p=0; p<m_data.GetPartCount(); ++p )
    {
        // a part without triangles has no sub mesh
        bool hasTriangles = false;
        for ( UInt32 l=0; l<m_data.GetLevelCount(); ++l )
            hasTriangles = hasTriangles || !m_data.GetIndices( p, l ).empty();
        if ( !hasTriangles )
            continue;
        const size_t vertexCount = m_data.GetVertices( p ).size();
        AddStep( CStep::KIND_VERTICES, p, 0, sizeof( COgreNextDynamicMeshData::SVertex ) + ( m_data.GetOffsets( p ).empty() ? 0 : OffsetBytes ), vertexCount );
        for ( UInt32 l=0; l<m_data.GetLevelCount(); ++l )
        {
            // OgreNext wants all levels of a sub mesh: an empty one has a triangle without a size
            const size_t indexCount = m_data.GetIndices( p, l ).size();
            AddStep( CStep::KIND_INDICES, p, l, vertexCount <= ShortIndexLimit ? 2 : 4, 0 == indexCount ? 3 : indexCount );
        }
    }
    m_next.size = m_pendingSize;
    m_next.tag = m_data.GetTag();
    if ( m_steps.empty() )
        Finish();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMesh::GetPendingSize( void ) const
{GUCEF_TRACE;

    return m_pendingSize;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::MakeBuffer( CStep& step )
{GUCEF_TRACE;

    // the memory of BT_DEFAULT is that of BT_IMMUTABLE, but it can be filled in pieces
    if ( CStep::KIND_INDICES == step.kind )
    {
        step.buffer = m_vaoManager->createIndexBuffer( 2 == step.bytesPerElement ? Ogre::IndexBufferPacked::IT_16BIT : Ogre::IndexBufferPacked::IT_32BIT, step.elementCount, Ogre::BT_DEFAULT, GUCEF_NULL, false );
        return;
    }
    // one buffer for all: OgreNext draws the buffers of an array object from the same first vertex, which two buffers of their own do not have
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_SHORT4_SNORM, Ogre::VES_NORMAL ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_TEXTURE_COORDINATES ) );
    if ( step.bytesPerElement > sizeof( COgreNextDynamicMeshData::SVertex ) )
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_TEXTURE_COORDINATES ) );
    step.buffer = m_vaoManager->createVertexBuffer( elements, step.elementCount, Ogre::BT_DEFAULT, GUCEF_NULL, false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::SendElements( CStep& step, size_t count )
{GUCEF_TRACE;

    const void* source = GUCEF_NULL;
    if ( CStep::KIND_VERTICES == step.kind )
    {
        const COgreNextDynamicMeshData::SVertex* vertices = &m_data.GetVertices( step.part )[ step.sentCount ];
        source = vertices;
        if ( step.bytesPerElement > sizeof( COgreNextDynamicMeshData::SVertex ) )
        {
            const Float32* offsets = &m_data.GetOffsets( step.part )[ step.sentCount * 3 ];
            m_verticesWithOffsets.resize( count * step.bytesPerElement );
            UInt8* target = &m_verticesWithOffsets[ 0 ];
            for ( size_t i=0; i<count; ++i, target+=step.bytesPerElement )
            {
                memcpy( target, vertices + i, sizeof( COgreNextDynamicMeshData::SVertex ) );
                memcpy( target + sizeof( COgreNextDynamicMeshData::SVertex ), offsets + i * 3, OffsetBytes );
            }
            source = &m_verticesWithOffsets[ 0 ];
        }
    }
    else
    {
        static const UInt32 noTriangle[ 3 ] = { 0, 0, 0 };
        const COgreNextDynamicMeshData::TIndexVector& indices = m_data.GetIndices( step.part, step.level );
        const UInt32* wide = indices.empty() ? noTriangle : &indices[ 0 ];
        source = wide + step.sentCount;
        if ( 2 == step.bytesPerElement )
        {
            m_shortIndices.resize( count );
            for ( size_t i=0; i<count; ++i )
                m_shortIndices[ i ] = (UInt16) wide[ step.sentCount + i ];
            source = &m_shortIndices[ 0 ];
        }
    }
    step.buffer->upload( source, step.sentCount, count );
    step.sentCount += count;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMesh::UploadPieces( UInt64 maxBytes, bool atLeastOne )
{GUCEF_TRACE;

    if ( !m_isBuilding || m_isReady )
        return 0;
    UInt64 sent = 0;
    try
    {
        while ( m_step < m_steps.size() )
        {
            CStep& step = m_steps[ m_step ];
            const size_t left = step.elementCount - step.sentCount;
            const UInt64 room = maxBytes > sent ? ( maxBytes - sent ) / step.bytesPerElement : 0;
            size_t count = room < (UInt64) left ? (size_t) room / PieceGranularity * PieceGranularity : left;
            if ( 0 == count )
            {
                if ( sent > 0 || !atLeastOne )
                    break;
                count = left < PieceGranularity ? left : PieceGranularity;
            }
            if ( GUCEF_NULL == step.buffer )
                MakeBuffer( step );
            SendElements( step, count );
            sent += (UInt64) count * step.bytesPerElement;
            m_pendingSize -= (UInt64) count * step.bytesPerElement;
            if ( step.sentCount == step.elementCount )
                ++m_step;
        }
        if ( m_step == m_steps.size() )
            Finish();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextDynamicMesh: the mesh of " << m_name << " cannot be made: " << e.getFullDescription().c_str() );
        Discard();
        return 0;
    }
    return sent;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::Finish( void )
{GUCEF_TRACE;

    if ( !m_steps.empty() )
    {
        // the counter of all objects makes the name unique
        static UInt32 meshCounter = 0;
        const CORE::CString meshName = m_name + "#" + CORE::ToString( ++meshCounter );
        m_next.mesh = Ogre::MeshManager::getSingleton().createManual( meshName.C_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        for ( size_t s=0; s<m_steps.size(); )
        {
            const UInt32 part = m_steps[ s ].part;
            Ogre::VertexBufferPackedVec vertexBuffers;
            for ( ; s<m_steps.size() && CStep::KIND_INDICES != m_steps[ s ].kind; ++s )
            {
                vertexBuffers.push_back( static_cast< Ogre::VertexBufferPacked* >( m_steps[ s ].buffer ) );
                m_steps[ s ].buffer = GUCEF_NULL;       // the mesh has it from here on
            }
            Ogre::SubMesh* subMesh = m_next.mesh->createSubMesh();
            Ogre::VertexArrayObjectArray& vaos = subMesh->mVao[ Ogre::VpNormal ];
            for ( ; s<m_steps.size() && CStep::KIND_INDICES == m_steps[ s ].kind; ++s )
            {
                vaos.push_back( m_vaoManager->createVertexArrayObject( vertexBuffers, static_cast< Ogre::IndexBufferPacked* >( m_steps[ s ].buffer ), Ogre::OT_TRIANGLE_LIST ) );
                m_steps[ s ].buffer = GUCEF_NULL;
            }
            // the shadow maps draw the same buffers, DestroyState() takes these out again before the mesh frees them
            for ( size_t l=0; l<vaos.size(); ++l )
                subMesh->mVao[ Ogre::VpShadow ].push_back( vaos[ l + m_shadowLevelOffset < vaos.size() ? l + m_shadowLevelOffset : vaos.size() - 1 ] );
            m_next.parts.push_back( part );
        }

        Float32 lowest[ 3 ], highest[ 3 ];
        m_data.GetBounds( lowest, highest );
        Ogre::Aabb bounds;
        bounds.setExtents( Ogre::Vector3( lowest[ 0 ], lowest[ 1 ], lowest[ 2 ] ), Ogre::Vector3( highest[ 0 ], highest[ 1 ], highest[ 2 ] ) );
        m_next.mesh->_setBounds( bounds, false );
        m_next.mesh->_setBoundingSphereRadius( bounds.getRadiusOrigin() );

        // the mesh has no function that sets the values of its levels
        Ogre::LodStrategy* strategy = Ogre::LodStrategyManager::getSingleton().getDefaultStrategy();
        Ogre::Mesh::LodValueArray& values = *const_cast< Ogre::Mesh::LodValueArray* >( m_next.mesh->_getLodValueArray() );
        values.clear();
        values.push_back( strategy->getBaseValue() );
        for ( UInt32 l=1; l<m_data.GetLevelCount() && l<=m_levelShares.size(); ++l )
            values.push_back( strategy->transformUserValue( m_levelShares[ l-1 ] ) );

        m_next.item = m_sceneManager->createItem( m_next.mesh, m_isStatic ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC );
        m_node->attachObject( m_next.item );
        if ( m_isStatic )
            m_sceneManager->notifyStaticAabbDirty( m_next.item );
        ApplySettings( m_next );
        m_next.item->setVisible( false );       // the node makes it visible when it is attached
    }
    ReleaseSteps();
    m_isReady = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMesh::IsReady( void ) const
{GUCEF_TRACE;

    return m_isReady;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMesh::Swap( void )
{GUCEF_TRACE;

    if ( !m_isReady )
        return false;
    DestroyState( m_shown );
    m_shown = m_next;
    m_next = CState();
    m_isReady = false;
    m_isBuilding = false;
    if ( GUCEF_NULL != m_shown.item )
        m_shown.item->setVisible( m_isVisible );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::ReleaseSteps( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_steps.size(); ++s )
    {
        if ( GUCEF_NULL == m_steps[ s ].buffer )
            continue;
        if ( CStep::KIND_INDICES == m_steps[ s ].kind )
            m_vaoManager->destroyIndexBuffer( static_cast< Ogre::IndexBufferPacked* >( m_steps[ s ].buffer ) );
        else
            m_vaoManager->destroyVertexBuffer( static_cast< Ogre::VertexBufferPacked* >( m_steps[ s ].buffer ) );
    }
    m_steps.clear();
    m_step = 0;
    m_pendingSize = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::DestroyState( CState& state )
{GUCEF_TRACE;

    if ( GUCEF_NULL != state.item )
    {
        state.item->detachFromParent();
        m_sceneManager->destroyItem( state.item );
    }
    if ( state.mesh )
    {
        for ( unsigned s=0; s<state.mesh->getNumSubMeshes(); ++s )
        {
            Ogre::SubMesh* subMesh = state.mesh->getSubMesh( s );
            subMesh->mVao[ Ogre::VpShadow ] = subMesh->mVao[ Ogre::VpNormal ];
        }
        Ogre::MeshManager::getSingleton().remove( state.mesh );
    }
    state = CState();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMesh::Discard( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    ReleaseSteps();
    DestroyState( m_next );
    m_isBuilding = false;
    m_isReady = false;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMesh::GetTag( void ) const
{GUCEF_TRACE;

    return m_shown.tag;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMesh::GetPendingTag( void ) const
{GUCEF_TRACE;

    return m_next.tag;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMesh::GetSize( void ) const
{GUCEF_TRACE;

    return m_shown.size;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextDynamicMesh::GetItem( void ) const
{GUCEF_TRACE;

    return m_shown.item;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextDynamicMesh::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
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
