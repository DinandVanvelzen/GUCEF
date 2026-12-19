/*
 *  animpluginOGRE: the movable object that draws the strand ribbons of one hair group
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

#include <float.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreHardwareBufferManager.h"
#include "OgreMaterial.h"
#include "OgreSceneNode.h"
#include "OgreRenderQueue.h"
#include "OgreCamera.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

#include "animpluginOGRE_COgreHairGroupRenderable.h"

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

const Ogre::String&
COgreHairGroupRenderable::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name( "GucefHairGroup" );
    return name;
}

/*-------------------------------------------------------------------------*/

COgreHairGroupRenderable::COgreHairGroupRenderable( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_material()
    , m_vertexData( GUCEF_NULL )
    , m_indexData()
    , m_vertexBuffer()
    , m_vertices()
    , m_indices()
    , m_strandPointCounts()
    , m_bounds()
    , m_emptyBounds()
    , m_radius( 0.0f )
    , m_writeCount( 0 )
    , m_rebuildCount( 0 )
{GUCEF_TRACE;

    setCastShadows( true );
    m_bounds.setNull();
    m_emptyBounds.setNull();
    SetShadowDensity( 1.0f );
}

/*-------------------------------------------------------------------------*/

COgreHairGroupRenderable::~COgreHairGroupRenderable()
{GUCEF_TRACE;

    ReleaseBuffers();
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::ReleaseBuffers( void )
{GUCEF_TRACE;

    m_vertexData.vertexBufferBinding->unsetAllBindings();
    m_vertexData.vertexDeclaration->removeAllElements();
    m_vertexData.vertexCount = 0;
    m_indexData.indexBuffer.reset();
    m_indexData.indexCount = 0;
    m_vertexBuffer.reset();
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::SetShadowDensity( Float32 density )
{GUCEF_TRACE;

    const Float32 clamped = density < 0.0f ? 0.0f : ( density > 1.0f ? 1.0f : density );
    setCustomParameter( (size_t) PLUGINGLUE::OGRE::CHairRibbonSubRenderState::GetShadowDensityCustomIndex(), Ogre::Vector4( clamped, 0.0f, 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

Float32
COgreHairGroupRenderable::GetShadowDensity( void ) const
{GUCEF_TRACE;

    return getCustomParameter( (size_t) PLUGINGLUE::OGRE::CHairRibbonSubRenderState::GetShadowDensityCustomIndex() ).x;
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::SetEmptyBounds( const Ogre::AxisAlignedBox& bounds )
{GUCEF_TRACE;

    m_emptyBounds = bounds;
    if ( 0 == m_vertexData.vertexCount )
    {
        m_bounds = bounds;
        m_radius = m_bounds.isNull() ? 0.0f : m_bounds.getHalfSize().length();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::SetMaterial( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    m_material = material;
}

/*-------------------------------------------------------------------------*/

bool
COgreHairGroupRenderable::Refresh( const COgreHairAttacher::SGroupStrands& strands, CORE::CString& problem )
{GUCEF_TRACE;

    Float32 minimum[ 3 ] = { FLT_MAX, FLT_MAX, FLT_MAX };
    Float32 maximum[ 3 ] = { -FLT_MAX, -FLT_MAX, -FLT_MAX };
    COgreHairRibbonGeometry::BuildVertices( strands, m_vertices, minimum, maximum );
    const UInt32 vertexCount = (UInt32) ( m_vertices.size() / COgreHairRibbonGeometry::VertexFloats );
    const UInt32 stride = COgreHairRibbonGeometry::VertexFloats * (UInt32) sizeof( Float32 );

    // another layout of strands: the indices, and when the number of vertices changed the vertex buffer, are made again
    const bool isLayoutChanged = strands.strandPointCount != m_strandPointCounts;
    const bool isBufferChanged = !m_vertexBuffer || m_vertexData.vertexCount != vertexCount;
    if ( 0 == vertexCount )
    {
        ReleaseBuffers();
        m_strandPointCounts.clear();
        m_indices.clear();
        m_bounds = m_emptyBounds;
        m_radius = m_bounds.isNull() ? 0.0f : m_bounds.getHalfSize().length();
        ++m_rebuildCount;
        if ( GUCEF_NULL != mParentNode )
            mParentNode->needUpdate();
        return true;
    }
    try
    {
        Ogre::HardwareBufferManagerBase& manager = Ogre::HardwareBufferManager::getSingleton();
        if ( isBufferChanged )
        {
            ReleaseBuffers();
            Ogre::VertexDeclaration* declaration = m_vertexData.vertexDeclaration;
            size_t offset = 0;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
            offset += 12;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
            offset += 12;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
            offset += 8;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 1 );
            offset += 8;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, 2 );
            offset += 16;
            declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, 3 );
            m_vertexBuffer = manager.createVertexBuffer( stride, vertexCount, Ogre::HBU_CPU_TO_GPU, false );
            m_vertexData.vertexBufferBinding->setBinding( 0, m_vertexBuffer );
            m_vertexData.vertexStart = 0;
            m_vertexData.vertexCount = vertexCount;
        }
        if ( isLayoutChanged || isBufferChanged )
        {
            COgreHairRibbonGeometry::BuildIndices( strands, m_indices );
            // strands of one point have vertices and no triangle: no index buffer, nothing to draw
            m_indexData.indexBuffer.reset();
            if ( !m_indices.empty() )
            {
                m_indexData.indexBuffer = manager.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_32BIT, m_indices.size(), Ogre::HBU_CPU_TO_GPU, false );
                m_indexData.indexBuffer->writeData( 0, m_indices.size() * sizeof( UInt32 ), &m_indices[ 0 ], true );
            }
            m_indexData.indexStart = 0;
            m_indexData.indexCount = m_indices.size();
            m_strandPointCounts = strands.strandPointCount;
            ++m_rebuildCount;
        }
        m_vertexBuffer->writeData( 0, m_vertices.size() * sizeof( Float32 ), &m_vertices[ 0 ], true );
        ++m_writeCount;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the buffers of the hair group " + CORE::CString( mName.c_str() ) + " cannot be made: " + CORE::CString( e.getFullDescription().c_str() );
        ReleaseBuffers();
        return false;
    }

    m_bounds.setExtents( minimum[ 0 ], minimum[ 1 ], minimum[ 2 ], maximum[ 0 ], maximum[ 1 ], maximum[ 2 ] );
    m_radius = m_bounds.getHalfSize().length();
    if ( GUCEF_NULL != mParentNode )
        mParentNode->needUpdate();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairGroupRenderable::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexData.vertexCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairGroupRenderable::GetIndexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_indexData.indexCount;
}

/*-------------------------------------------------------------------------*/

const COgreHairRibbonGeometry::TFloat32Vector&
COgreHairGroupRenderable::GetVertices( void ) const
{GUCEF_TRACE;

    return m_vertices;
}

/*-------------------------------------------------------------------------*/

const COgreHairRibbonGeometry::TUInt32Vector&
COgreHairGroupRenderable::GetIndices( void ) const
{GUCEF_TRACE;

    return m_indices;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairGroupRenderable::GetWriteCount( void ) const
{GUCEF_TRACE;

    return m_writeCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairGroupRenderable::GetRebuildCount( void ) const
{GUCEF_TRACE;

    return m_rebuildCount;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreHairGroupRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    return GetMovableTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
COgreHairGroupRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
COgreHairGroupRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( m_indexData.indexCount > 0 && m_material )
        queue->addRenderable( this, mRenderQueueID, mRenderQueuePriority );
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool /*debugRenderables*/ )
{GUCEF_TRACE;

    if ( m_indexData.indexCount > 0 )
        visitor->visit( this, 0, false );
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
COgreHairGroupRenderable::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    op.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    op.useIndexes = true;
    op.vertexData = &m_vertexData;
    op.indexData = &m_indexData;
}

/*-------------------------------------------------------------------------*/

void
COgreHairGroupRenderable::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = _getParentNodeFullTransform();
}

/*-------------------------------------------------------------------------*/

Ogre::Real
COgreHairGroupRenderable::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == mParentNode )
        return 0.0f;
    return mParentNode->getSquaredViewDepth( cam );
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
COgreHairGroupRenderable::getLights( void ) const
{GUCEF_TRACE;

    return queryLights();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
