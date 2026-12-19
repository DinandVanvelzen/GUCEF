/*
 *  AssetWorkbenchStageOGRENEXT: a copy of sub meshes of a model with vertices that are given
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreItem.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreSubMesh2.h>
#include <Vao/OgreVaoManager.h>
#include <Vao/OgreVertexBufferPacked.h>
#include <Vao/OgreIndexBufferPacked.h>
#include <Vao/OgreVertexArrayObject.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageDeformedSurface.h"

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

/** The part of a tangent that is at a right angle to the normal, one long; the tangent as it is when nothing of it is left */
void
LevelTangent( const Float32* tangent, const Float32* normal, Float32* out )
{GUCEF_TRACE;

    const Ogre::Vector3 t( tangent[ 0 ], tangent[ 1 ], tangent[ 2 ] );
    const Ogre::Vector3 n( normal[ 0 ], normal[ 1 ], normal[ 2 ] );
    Ogre::Vector3 level = t - n * n.dotProduct( t );
    if ( level.squaredLength() < 1e-12f )
        level = t;
    level.normalise();
    out[ 0 ] = level.x;
    out[ 1 ] = level.y;
    out[ 2 ] = level.z;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageDeformedSurface::COgreNextStageDeformedSurface( COgreNextStageModel& model )
    : CIStageDeformedSurface()
    , m_model( model )
    , m_mesh()
    , m_item( GUCEF_NULL )
    , m_subMeshes()
    , m_parts()
    , m_vertexCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageDeformedSurface::~COgreNextStageDeformedSurface()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDeformedSurface::Attach( const TUInt32Vector& subMeshes, CORE::CString& problem )
{GUCEF_TRACE;

    Detach();
    if ( GUCEF_NULL == m_model.GetItem() || GUCEF_NULL == m_model.GetNode() || subMeshes.empty() )
    {
        problem = subMeshes.empty() ? "no sub mesh is named" : "no model is shown";
        return false;
    }
    bool made = false;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        made = Make( subMeshes, problem );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription().c_str();
    }
    if ( !made )
    {
        Destroy();
        return false;
    }
    m_model.OnSurfaceChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDeformedSurface::Make( const TUInt32Vector& subMeshes, CORE::CString& problem )
{GUCEF_TRACE;

    static UInt32 serial = 0;
    const Ogre::MeshPtr& source = m_model.GetMesh();
    Ogre::VaoManager* vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
    const CORE::CString name = "AssetWorkbench/DeformedSurface/" + CORE::UInt32ToString( ++serial );
    m_mesh = Ogre::MeshManager::getSingleton().createManual( name.STL_String(), source->getGroup() );
    m_parts.resize( subMeshes.size() );
    for ( size_t s=0; s<subMeshes.size(); ++s )
    {
        SSubMeshGeometry geometry;
        if ( !m_model.ReadSubMesh( subMeshes[ s ], geometry ) || 0 == geometry.vertexCount || geometry.indices.empty() )
        {
            problem = "the triangles of the sub mesh " + CORE::UInt32ToString( subMeshes[ s ] ) + " cannot be read";
            return false;
        }
        const UInt32 count = geometry.vertexCount;
        const bool hasNormals = geometry.normals.size() == (size_t) count * 3;
        const bool hasTangents = hasNormals && geometry.tangents.size() == (size_t) count * 3;
        const bool hasTexCoords = geometry.texCoords.size() == (size_t) count * 2;

        CPart& part = m_parts[ s ];
        part.firstVertex = m_vertexCount;
        part.vertexCount = count;
        part.stride = 6;
        part.tangentOffset = 0;
        Ogre::VertexElement2Vec declaration;
        declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
        declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_NORMAL ) );
        if ( hasTangents )
        {
            declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_TANGENT ) );
            part.tangentOffset = part.stride;
            part.stride += 3;
            part.tangents = geometry.tangents;
        }
        const UInt32 texCoordOffset = part.stride;
        if ( hasTexCoords )
        {
            declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
            part.stride += 2;
        }
        part.records.assign( (size_t) count * part.stride, 0.0f );
        for ( UInt32 v=0; v<count; ++v )
        {
            Float32* record = &part.records[ (size_t) v * part.stride ];
            memcpy( record, &geometry.positions[ (size_t) v * 3 ], 3 * sizeof( Float32 ) );
            if ( hasNormals )
                memcpy( record + 3, &geometry.normals[ (size_t) v * 3 ], 3 * sizeof( Float32 ) );
            else
                record[ 4 ] = 1.0f;
            if ( hasTangents )
                memcpy( record + part.tangentOffset, &geometry.tangents[ (size_t) v * 3 ], 3 * sizeof( Float32 ) );
            if ( hasTexCoords )
                memcpy( record + texCoordOffset, &geometry.texCoords[ (size_t) v * 2 ], 2 * sizeof( Float32 ) );
        }

        const size_t vertexBytes = part.records.size() * sizeof( Float32 );
        void* vertexData = OGRE_MALLOC_SIMD( vertexBytes, Ogre::MEMCATEGORY_GEOMETRY );
        Ogre::FreeOnDestructor vertexGuard( vertexData );
        memcpy( vertexData, &part.records[ 0 ], vertexBytes );
        part.buffer = vaoManager->createVertexBuffer( declaration, count, Ogre::BT_DEFAULT, vertexData, true );
        vertexGuard.ptr = GUCEF_NULL;   // the buffer keeps the data as its copy in memory

        const size_t indexBytes = geometry.indices.size() * sizeof( UInt32 );
        void* indexData = OGRE_MALLOC_SIMD( indexBytes, Ogre::MEMCATEGORY_GEOMETRY );
        Ogre::FreeOnDestructor indexGuard( indexData );
        memcpy( indexData, &geometry.indices[ 0 ], indexBytes );
        Ogre::IndexBufferPacked* indexBuffer = GUCEF_NULL;
        try
        {
            indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_32BIT, geometry.indices.size(), Ogre::BT_IMMUTABLE, indexData, false );
        }
        catch ( ... )
        {
            vaoManager->destroyVertexBuffer( part.buffer );
            throw;
        }
        Ogre::VertexArrayObject* vao = vaoManager->createVertexArrayObject( Ogre::VertexBufferPackedVec( 1, part.buffer ), indexBuffer, Ogre::OT_TRIANGLE_LIST );
        Ogre::SubMesh* subMesh = m_mesh->createSubMesh();
        subMesh->mVao[ Ogre::VpNormal ].push_back( vao );
        subMesh->mVao[ Ogre::VpShadow ].push_back( vao );
        m_vertexCount += count;
    }
    m_mesh->_setBounds( source->getAabb(), false );
    m_mesh->_setBoundingSphereRadius( source->getBoundingSphereRadius() );
    m_item = m_model.GetItem()->_getManager()->createItem( m_mesh, Ogre::SCENE_DYNAMIC );
    m_item->setCastShadows( m_model.GetItem()->getCastShadows() );
    m_item->setVisibilityFlags( m_model.GetItem()->getVisibilityFlags() );
    m_item->setQueryFlags( m_model.GetItem()->getQueryFlags() );
    m_model.GetNode()->attachObject( m_item );
    m_subMeshes = subMeshes;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDeformedSurface::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( GUCEF_NULL != m_item )
            {
                if ( GUCEF_NULL != m_item->getParentSceneNode() )
                    m_item->getParentSceneNode()->detachObject( m_item );
                m_item->_getManager()->destroyItem( m_item );
            }
            if ( m_mesh )
                Ogre::MeshManager::getSingleton().remove( m_mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageDeformedSurface: The copy cannot be taken away: " << e.getDescription() );
        }
    }
    m_item = GUCEF_NULL;
    m_mesh.reset();
    m_parts.clear();
    m_subMeshes.clear();
    m_vertexCount = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDeformedSurface::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return;
    Destroy();
    m_model.OnSurfaceChanged();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDeformedSurface::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_item;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageDeformedSurface::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDeformedSurface::Write( const TFloat32Vector& positions, const TFloat32Vector& normals )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item || positions.size() != (size_t) m_vertexCount * 3 || ( !normals.empty() && normals.size() != positions.size() ) )
        return false;
    Ogre::Vector3 low( positions[ 0 ], positions[ 1 ], positions[ 2 ] );
    Ogre::Vector3 high( low );
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        for ( size_t s=0; s<m_parts.size(); ++s )
        {
            CPart& part = m_parts[ s ];
            for ( UInt32 v=0; v<part.vertexCount; ++v )
            {
                const size_t at = (size_t) ( part.firstVertex + v ) * 3;
                Float32* record = &part.records[ (size_t) v * part.stride ];
                memcpy( record, &positions[ at ], 3 * sizeof( Float32 ) );
                if ( !normals.empty() )
                    memcpy( record + 3, &normals[ at ], 3 * sizeof( Float32 ) );
                if ( part.tangentOffset > 0 )
                    LevelTangent( &part.tangents[ (size_t) v * 3 ], record + 3, record + part.tangentOffset );
                const Ogre::Vector3 position( record[ 0 ], record[ 1 ], record[ 2 ] );
                low.makeFloor( position );
                high.makeCeil( position );
            }
            part.buffer->upload( &part.records[ 0 ], 0, part.vertexCount );
        }
        m_item->setLocalAabb( Ogre::Aabb::newFromExtents( low, high ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageDeformedSurface: The vertices cannot be written: " << e.getDescription() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDeformedSurface::Read( TFloat32Vector& positions, TFloat32Vector& normals ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_item )
        return false;
    positions.resize( (size_t) m_vertexCount * 3 );
    normals.resize( positions.size() );
    for ( size_t s=0; s<m_parts.size(); ++s )
    {
        const CPart& part = m_parts[ s ];
        const Float32* data = static_cast< const Float32* >( part.buffer->getShadowCopy() );
        if ( GUCEF_NULL == data )
            return false;
        for ( UInt32 v=0; v<part.vertexCount; ++v )
        {
            const Float32* record = data + (size_t) v * part.stride;
            memcpy( &positions[ (size_t) ( part.firstVertex + v ) * 3 ], record, 3 * sizeof( Float32 ) );
            memcpy( &normals[ (size_t) ( part.firstVertex + v ) * 3 ], record + 3, 3 * sizeof( Float32 ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
COgreNextStageDeformedSurface::GetItem( void ) const
{GUCEF_TRACE;

    return m_item;
}

/*-------------------------------------------------------------------------*/

const COgreNextStageDeformedSurface::TUInt32Vector&
COgreNextStageDeformedSurface::GetSubMeshes( void ) const
{GUCEF_TRACE;

    return m_subMeshes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
