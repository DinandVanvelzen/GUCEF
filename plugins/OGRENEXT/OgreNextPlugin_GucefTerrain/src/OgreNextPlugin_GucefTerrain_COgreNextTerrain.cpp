/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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
#include "OgreHlmsManager.h"
#include "OgreItem.h"
#include "OgreMovableObject.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainMaps.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrain.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 PatchVertexFloats = 12;    // position, normal, tangent with its sign, one set of texture coordinates
const UInt32 MissingRecord = 0;
const UInt8 DefaultRenderQueueGroup = 10;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrain::COgreNextTerrain( void )
    : m_sceneManager( GUCEF_NULL )
    , m_hlms( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_patch()
    , m_datablockName()
    , m_field()
    , m_grid()
    , m_cells()
    , m_nextCells()
    , m_items()
    , m_records()
    , m_textures()
    , m_material()
    , m_castShadows( false )
    , m_isVisible( true )
    , m_renderQueueGroup( DefaultRenderQueueGroup )
    , m_visibilityFlags( Ogre::MovableObject::getDefaultVisibilityFlags() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrain::~COgreNextTerrain()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrain::Create( Ogre::SceneManager& sceneManager, const CORE::CString& name, CTerrainHeightField& field, UInt32 pageQuads, UInt32 layerCount, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( field.IsEmpty() )
    {
        problem = "the terrain " + name + " has no heights";
        return false;
    }
    Ogre::HlmsManager* const manager = Ogre::Root::getSingleton().getHlmsManager();
    COgreNextHlmsPbs* const hlms = COgreNextHlmsPbs::Get( manager );
    if ( GUCEF_NULL == hlms )
    {
        problem = "a terrain needs the PBS of GUCEF";
        return false;
    }
    m_sceneManager = &sceneManager;
    m_hlms = hlms;
    try
    {
        const UInt32 columns = field.GetColumns() - 1, rows = field.GetRows() - 1;
        const UInt32 side = pageQuads > 0 ? pageQuads : ( columns > rows ? columns : rows );
        const UInt32 pageCount = ( ( columns + side - 1 ) / side ) * ( ( rows + side - 1 ) / side );
        Ogre::HlmsPbsDatablock* const datablock = static_cast< Ogre::HlmsPbsDatablock* >( hlms->createDatablock( name.C_String(), name.C_String(), Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
        m_datablockName = name;
        bool isDone = m_material.Create( *hlms, *datablock, pageCount, layerCount, problem );
        Ogre::TextureGpu* const heights = isDone ? COgreNextTerrainMaps::CreateHeights( name + "/heights", field, problem ) : GUCEF_NULL;
        OwnTexture( heights );
        Ogre::TextureGpu* const normals = GUCEF_NULL != heights ? COgreNextTerrainMaps::CreateNormals( name + "/normals", field, problem ) : GUCEF_NULL;
        OwnTexture( normals );
        isDone = GUCEF_NULL != normals;
        if ( !isDone )
        {
            Destroy();
            return false;
        }
        m_material.SetGround( field, side );
        m_material.SetGroundTextures( heights, normals );
        m_grid.SetSize( columns, rows );
        CTerrainHeightField::THeightVector values( field.GetHeights(), field.GetHeights() + (size_t) field.GetColumns() * field.GetRows() );
        m_field.SetPlace( field.GetX(), field.GetY(), field.GetZ(), field.GetRange(), field.GetSpacing() );
        m_field.Set( field.GetColumns(), field.GetRows(), values );
        field.Clear();
        CreatePatch( name );
        m_node = sceneManager.getRootSceneNode()->createChildSceneNode();
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the terrain " + name + " cannot be made: " + CORE::CString( e.getFullDescription().c_str() );
        Destroy();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::CreatePatch( const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 quads = CTerrainLevelGrid::CellQuads, side = quads + 1;
    Float32* const vertices = reinterpret_cast< Float32* >( OGRE_MALLOC_SIMD( side * side * PatchVertexFloats * sizeof( Float32 ), Ogre::MEMCATEGORY_GEOMETRY ) );
    Float32* vertex = vertices;
    for ( UInt32 z=0; z<side; ++z )
        for ( UInt32 x=0; x<side; ++x, vertex+=PatchVertexFloats )
        {
            const Float32 values[ PatchVertexFloats ] = { (Float32) x, 0.0f, (Float32) z, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, (Float32) x / (Float32) quads, (Float32) z / (Float32) quads };
            memcpy( vertex, values, sizeof( values ) );
        }
    // the diagonal of all quads goes from the first to the last corner, as the way to the coarser grid needs it
    UInt16* const indices = reinterpret_cast< UInt16* >( OGRE_MALLOC_SIMD( quads * quads * 6 * sizeof( UInt16 ), Ogre::MEMCATEGORY_GEOMETRY ) );
    UInt16* index = indices;
    for ( UInt32 z=0; z<quads; ++z )
        for ( UInt32 x=0; x<quads; ++x )
        {
            const UInt16 corner = (UInt16) ( z * side + x );
            *index++ = corner;
            *index++ = (UInt16) ( corner + side );
            *index++ = (UInt16) ( corner + side + 1 );
            *index++ = corner;
            *index++ = (UInt16) ( corner + side + 1 );
            *index++ = (UInt16) ( corner + 1 );
        }
    Ogre::VaoManager* const vaoManager = m_sceneManager->getDestinationRenderSystem()->getVaoManager();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_NORMAL ) );
    // the stock HLMS takes textures in the slots of its normal maps only with tangents: the graphs of layers can have those slots
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT4, Ogre::VES_TANGENT ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    Ogre::VertexBufferPackedVec vertexBuffers;
    vertexBuffers.push_back( vaoManager->createVertexBuffer( elements, side * side, Ogre::BT_IMMUTABLE, vertices, true ) );
    Ogre::IndexBufferPacked* const indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, quads * quads * 6, Ogre::BT_IMMUTABLE, indices, true );
    Ogre::VertexArrayObject* const vao = vaoManager->createVertexArrayObject( vertexBuffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
    m_patch = Ogre::MeshManager::getSingleton().createManual( ( name + "/patch" ).C_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
    Ogre::SubMesh* const subMesh = m_patch->createSubMesh();
    subMesh->mVao[ Ogre::VpNormal ].push_back( vao );
    subMesh->mVao[ Ogre::VpShadow ].push_back( vao );
    m_patch->_setBounds( Ogre::Aabb( Ogre::Vector3::ZERO, Ogre::Vector3( (Ogre::Real) quads, 1.0f, (Ogre::Real) quads ) ), false );
    m_patch->_setBoundingSphereRadius( (Ogre::Real) ( quads * 2 ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::Destroy( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_items.size(); ++i )
    {
        m_items[ i ]->detachFromParent();
        m_sceneManager->destroyItem( m_items[ i ] );
        if ( MissingRecord != m_records[ i ] )
            m_hlms->GetObjectData().Release( m_records[ i ] );
    }
    m_items.clear();
    m_records.clear();
    m_cells.clear();
    if ( GUCEF_NULL != m_node )
        m_sceneManager->destroySceneNode( m_node );
    m_node = GUCEF_NULL;
    if ( m_patch )
    {
        // both lists of the mesh have the same buffers, which it frees once
        m_patch->getSubMesh( 0 )->mVao[ Ogre::VpShadow ].clear();
        Ogre::MeshManager::getSingleton().remove( m_patch->getHandle() );
        m_patch.reset();
    }
    m_material.Release();
    if ( !m_datablockName.IsNULLOrEmpty() && GUCEF_NULL != m_hlms->getDatablock( m_datablockName.C_String() ) )
        m_hlms->destroyDatablock( m_datablockName.C_String() );
    m_datablockName = CORE::CString();
    for ( size_t i=0; i<m_textures.size(); ++i )
        COgreNextTerrainMaps::Destroy( m_textures[ i ] );
    m_textures.clear();
    m_field.Clear();
    m_sceneManager = GUCEF_NULL;
    m_hlms = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrain::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_node;
}

/*-------------------------------------------------------------------------*/

COgreNextTerrainMaterial&
COgreNextTerrain::GetMaterial( void )
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

const CTerrainHeightField&
COgreNextTerrain::GetHeights( void ) const
{GUCEF_TRACE;

    return m_field;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::OwnTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    if ( GUCEF_NULL != texture )
        m_textures.push_back( texture );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::ApplySettings( Ogre::Item& item ) const
{GUCEF_TRACE;

    item.setCastShadows( m_castShadows );
    item.setRenderQueueGroup( m_renderQueueGroup );
    item.setVisibilityFlags( m_visibilityFlags );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrain::AddItem( void )
{GUCEF_TRACE;

    const UInt32 record = m_hlms->GetObjectData().Create( COgreNextObjectData() );
    if ( MissingRecord == record )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextTerrain: there is no object record left for a cell of " << m_datablockName );
        return false;
    }
    Ogre::Item* const item = m_sceneManager->createItem( m_patch, Ogre::SCENE_DYNAMIC );
    item->setDatablock( m_material.GetDatablock() );
    COgreNextObjectDataBuffer::Assign( *item->getSubItem( 0 ), record );
    ApplySettings( *item );
    m_node->attachObject( item );
    m_items.push_back( item );
    m_records.push_back( record );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::Update( const Ogre::Camera& camera )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    const Ogre::Vector3 eye = camera.getDerivedPosition();
    const Float32 spacing = m_field.GetSpacing();
    const Float32 above = ( (Float32) eye.y - m_field.GetHeightAt( (Float32) eye.x, (Float32) eye.z ) ) / spacing;
    const Float32 x = ( (Float32) eye.x - m_field.GetX() ) / spacing, z = ( (Float32) eye.z - m_field.GetZ() ) / spacing, height = above > 0.0f ? above : 0.0f;
    m_material.SetEye( x, z, height );
    m_grid.Select( x, z, height, m_nextCells );

    while ( m_items.size() < m_nextCells.size() )
        if ( !AddItem() )
            break;
    for ( size_t i=0; i<m_items.size(); ++i )
    {
        if ( i >= m_nextCells.size() )
        {
            m_items[ i ]->setVisible( false );
            continue;
        }
        const CTerrainCell& cell = m_nextCells[ i ];
        m_items[ i ]->setVisible( m_isVisible );
        if ( i < m_cells.size() && cell == m_cells[ i ] )
            continue;
        Float32 lowest = 0.0f, highest = 0.0f;
        m_field.GetBounds( cell, lowest, highest );
        const Float32 size = (Float32) CTerrainLevelGrid::GetCellSize( cell.GetLevel() ) * spacing;
        const Ogre::Vector3 corner( m_field.GetX() + (Float32) cell.GetX() * spacing, lowest, m_field.GetZ() + (Float32) cell.GetZ() * spacing );
        Ogre::Aabb bounds;
        bounds.setExtents( corner, Ogre::Vector3( corner.x + size, highest, corner.z + size ) );
        m_items[ i ]->setLocalAabb( bounds );

        const Float32 start = m_grid.GetMorphStart( cell.GetLevel() ), end = m_grid.GetMorphEnd( cell.GetLevel() );
        COgreNextObjectData data;
        data.SetUserValue( 0, (Float32) cell.GetX() );
        data.SetUserValue( 1, (Float32) cell.GetZ() );
        data.SetUserValue( 2, (Float32) ( 1u << cell.GetLevel() ) );
        data.SetUserValue( 3, start );
        data.SetUserValue( 4, end > start ? 1.0f / ( end - start ) : 0.0f );
        m_hlms->GetObjectData().Update( m_records[ i ], data );
    }
    m_cells.swap( m_nextCells );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::SetRingFactor( UInt32 factor )
{GUCEF_TRACE;

    m_grid.SetRingFactor( factor );
    m_cells.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::SetCastShadows( bool castShadows )
{GUCEF_TRACE;

    m_castShadows = castShadows;
    for ( size_t i=0; i<m_items.size(); ++i )
        ApplySettings( *m_items[ i ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::SetVisible( bool isVisible )
{GUCEF_TRACE;

    m_isVisible = isVisible;
    for ( size_t i=0; i<m_items.size(); ++i )
        m_items[ i ]->setVisible( isVisible && i < m_cells.size() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::SetRenderQueueGroup( UInt8 group )
{GUCEF_TRACE;

    m_renderQueueGroup = group;
    for ( size_t i=0; i<m_items.size(); ++i )
        ApplySettings( *m_items[ i ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrain::SetVisibilityFlags( UInt32 flags )
{GUCEF_TRACE;

    m_visibilityFlags = flags;
    for ( size_t i=0; i<m_items.size(); ++i )
        ApplySettings( *m_items[ i ] );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrain::GetCellCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_cells.size();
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
