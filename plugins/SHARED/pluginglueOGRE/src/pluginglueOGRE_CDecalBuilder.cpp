/*
 *  pluginglueOGRE: builds the decal geometry of a loaded scene from its decal nodes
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
#include <algorithm>

#include "OgreComponents.h"
#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSceneQuery.h"
#include "OgreSubEntity.h"

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#include "OgreTerrain.h"
#include "OgreTerrainGroup.h"
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#include "pluginglueOGRE_CDecalBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bits of "decalAffects" */
const UInt32 AffectsBaseColour = 1;
const UInt32 AffectsEmissive = 32;

/*-------------------------------------------------------------------------*/

/** The receiver vertices of 'submesh' transformed by 'transform' (positions) into world space, appended to 'out' */
void
TransformVertices( const CDecalClipper::TVertexVector& vertices, const Ogre::Affine3& transform, CDecalClipper::TVertexVector& out )
{GUCEF_TRACE;

    const Ogre::Matrix3 linear = transform.linear();
    const Ogre::Matrix3 normalMatrix = linear.Inverse().Transpose();
    out.resize( vertices.size() );
    for ( size_t v=0; v<vertices.size(); ++v )
    {
        const CDecalClipper::SVertex& in = vertices[ v ];
        CDecalClipper::SVertex& target = out[ v ];
        target = in;
        const Ogre::Vector3 p = transform * Ogre::Vector3( in.position[ 0 ], in.position[ 1 ], in.position[ 2 ] );
        Ogre::Vector3 n = normalMatrix * Ogre::Vector3( in.normal[ 0 ], in.normal[ 1 ], in.normal[ 2 ] );
        Ogre::Vector3 t = linear * Ogre::Vector3( in.tangent[ 0 ], in.tangent[ 1 ], in.tangent[ 2 ] );
        n.normalise();
        t.normalise();
        for ( UInt32 i=0; i<3; ++i )
        {
            target.position[ i ] = p[ i ];
            target.normal[ i ] = n[ i ];
            target.tangent[ i ] = t[ i ];
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Clips the triangles of a receiver in world space and appends them */
bool
ClipReceiver( const CDecalClipper::SDecalBox& box, const CDecalClipper::TVertexVector& localVertices, const CDecalClipper::TIndexVector& indices,
              const Ogre::Affine3& transform, CDecalClipper::TVertexVector& vertices, CDecalClipper::TIndexVector& outIndices, CORE::CString& problem )
{GUCEF_TRACE;

    if ( indices.empty() )
        return true;
    CDecalClipper::TVertexVector world;
    TransformVertices( localVertices, transform, world );
    return CDecalClipper::Clip( box, world, indices, vertices, outIndices, problem );
}

/*-------------------------------------------------------------------------*/

bool
IsLeftOut( const Ogre::SceneNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return false;
    const Ogre::UserObjectBindings& bindings = node->getUserObjectBindings();
    return !GetUserDataFlag( bindings, "receivesDecals", true ) || GetUserDataFlag( bindings, "skyMesh", false );
}

/*-------------------------------------------------------------------------*/

bool
IsTransparent( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    return material && material->isTransparent();
}

/*-------------------------------------------------------------------------*/

void
CollectDecalNodes( Ogre::SceneNode* node, GUCEF::vector< Ogre::SceneNode* >& out )
{GUCEF_TRACE;

    CORE::CString material;
    if ( GetUserDataText( node->getUserObjectBindings(), "decalMaterial", material ) && !material.IsNULLOrEmpty() )
        out.push_back( node );
    const Ogre::Node::ChildNodeMap& children = node->getChildren();
    for ( size_t c=0; c<children.size(); ++c )
        CollectDecalNodes( static_cast< Ogre::SceneNode* >( children[ c ] ), out );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDecalBuilder::CDecalBuilder( void )
    : m_sceneManager( GUCEF_NULL )
    , m_meshCache()
    , m_decalObjects()
    , m_terrainGroups()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDecalBuilder::~CDecalBuilder()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CDecalBuilder::AddTerrainGroup( Ogre::TerrainGroup* terrainGroup )
{GUCEF_TRACE;

    if ( GUCEF_NULL != terrainGroup && m_terrainGroups.end() == std::find( m_terrainGroups.begin(), m_terrainGroups.end(), terrainGroup ) )
        m_terrainGroups.push_back( terrainGroup );
}

/*-------------------------------------------------------------------------*/

bool
CDecalBuilder::CollectTriangles( const CDecalClipper::SDecalBox& box, const Ogre::AxisAlignedBox& bounds, bool affectsTransparency,
                                 CInstanceBatchBuilder* instanceBuilder, CDecalClipper::TVertexVector& vertices,
                                 CDecalClipper::TIndexVector& indices, CORE::CString& problem )
{GUCEF_TRACE;

    // entities
    Ogre::AxisAlignedBoxSceneQuery* query = m_sceneManager->createAABBQuery( bounds );
    Ogre::SceneQueryResult& found = query->execute();
    GUCEF::vector< Ogre::Entity* > entities;
    for ( Ogre::SceneQueryResultMovableList::iterator i = found.movables.begin(); i != found.movables.end(); ++i )
    {
        if ( ( *i )->getMovableType() == "Entity" )
            entities.push_back( static_cast< Ogre::Entity* >( *i ) );
    }
    m_sceneManager->destroyQuery( query );

    for ( size_t e=0; e<entities.size(); ++e )
    {
        Ogre::Entity* entity = entities[ e ];
        if ( !entity->isVisible() || IsLeftOut( entity->getParentSceneNode() ) )
            continue;
        const CMeshTriangleCache::TSubMeshVector* submeshes = GUCEF_NULL;
        CORE::CString failure;
        if ( !m_meshCache.GetTriangles( entity->getMesh()->getName(), entity->getMesh()->getGroup(), submeshes, failure ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDecalBuilder: The entity " << entity->getName() << " receives no decals: " << failure );
            continue;
        }
        const Ogre::Affine3& transform = entity->_getParentNodeFullTransform();
        for ( size_t s=0; s<submeshes->size() && s<entity->getNumSubEntities(); ++s )
        {
            if ( !affectsTransparency && IsTransparent( entity->getSubEntity( s )->getMaterial() ) )
                continue;
            if ( !ClipReceiver( box, ( *submeshes )[ s ].vertices, ( *submeshes )[ s ].indices, transform, vertices, indices, problem ) )
                return false;
        }
    }

    // the instances of the instance batches
    if ( GUCEF_NULL != instanceBuilder )
    {
        for ( UInt32 b=0; b<instanceBuilder->GetBuiltBatchCount(); ++b )
        {
            Ogre::SceneNode* parent = GUCEF_NULL;
            const SFX::CInstanceBatchFile::SBatch* batch = GUCEF_NULL;
            if ( !instanceBuilder->GetBuiltBatch( b, parent, batch ) || GUCEF_NULL == parent || IsLeftOut( parent ) )
                continue;
            const Ogre::Affine3 batchTransform = parent->_getFullTransform() *
                Ogre::Affine3::getTrans( (Ogre::Real) batch->origin[ 0 ], (Ogre::Real) batch->origin[ 1 ], (Ogre::Real) batch->origin[ 2 ] );
            for ( UInt32 n=0; n<instanceBuilder->GetBuiltEntityCount( b ); ++n )
            {
                Ogre::MeshPtr mesh;
                Float32 entityRows[ 12 ];
                GUCEF::vector< Ogre::MaterialPtr > materials;
                if ( !instanceBuilder->GetBuiltEntity( b, n, mesh, entityRows, materials ) || !mesh )
                    continue;
                const CMeshTriangleCache::TSubMeshVector* submeshes = GUCEF_NULL;
                CORE::CString failure;
                if ( !m_meshCache.GetTriangles( mesh->getName(), mesh->getGroup(), submeshes, failure ) )
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDecalBuilder: The instances of " << mesh->getName() << " receive no decals: " << failure );
                    continue;
                }
                const Ogre::Real meshRadius = mesh->getBoundingSphereRadius();
                for ( UInt32 i=0; i<batch->GetInstanceCount(); ++i )
                {
                    const Float32* t = &batch->transforms[ (size_t) i * SFX::CInstanceBatchFile::FloatsPerInstance ];
                    Float32 instanceRows[ 12 ];
                    Float32 rows[ 12 ];
                    CInstanceCellPartition::MakeRows( t, t + 3, t + 7, instanceRows );
                    CInstanceCellPartition::MultiplyRows( instanceRows, entityRows, rows );
                    Ogre::Real rowValues[ 12 ];
                    for ( UInt32 r=0; r<12; ++r )
                        rowValues[ r ] = rows[ r ];
                    const Ogre::Affine3 transform = batchTransform * Ogre::Affine3( rowValues );
                    // the bounding sphere of the instance against the bounds of the decal
                    const Ogre::Vector3 centre = transform.getTrans();
                    const Ogre::Real scale = std::max( std::max( fabs( t[ 7 ] ), fabs( t[ 8 ] ) ), fabs( t[ 9 ] ) );
                    const Ogre::Real radius = meshRadius * scale + Ogre::Vector3( entityRows[ 3 ], entityRows[ 7 ], entityRows[ 11 ] ).length() * scale;
                    if ( !bounds.intersects( Ogre::Sphere( centre, radius ) ) )
                        continue;
                    for ( size_t s=0; s<submeshes->size(); ++s )
                    {
                        if ( !affectsTransparency && s < materials.size() && IsTransparent( materials[ s ] ) )
                            continue;
                        if ( !ClipReceiver( box, ( *submeshes )[ s ].vertices, ( *submeshes )[ s ].indices, transform, vertices, indices, problem ) )
                            return false;
                    }
                }
            }
        }
    }

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN
    // the terrains: the triangles Ogre draws at the full resolution of the height grid
    for ( size_t g=0; g<m_terrainGroups.size(); ++g )
    {
        Ogre::TerrainGroup::TerrainIterator it = m_terrainGroups[ g ]->getTerrainIterator();
        while ( it.hasMoreElements() )
        {
            Ogre::TerrainGroup::TerrainSlot* slot = it.getNext();
            Ogre::Terrain* terrain = GUCEF_NULL != slot ? slot->instance : GUCEF_NULL;
            if ( GUCEF_NULL == terrain || !terrain->isLoaded() || !terrain->getWorldAABB().intersects( bounds ) )
                continue;
            const UInt32 size = terrain->getSize();
            if ( size < 2 )
                continue;
            // the grid range under the bounds
            Ogre::Real minX = 1.0f, minY = 1.0f, maxX = 0.0f, maxY = 0.0f;
            for ( UInt32 c=0; c<8; ++c )
            {
                Ogre::Vector3 terrainPosition;
                terrain->getTerrainPosition( bounds.getAllCorners()[ c ], &terrainPosition );
                minX = std::min( minX, terrainPosition.x );
                maxX = std::max( maxX, terrainPosition.x );
                minY = std::min( minY, terrainPosition.y );
                maxY = std::max( maxY, terrainPosition.y );
            }
            const Ogre::Real last = (Ogre::Real) ( size - 1 );
            const Int32 x0 = std::max( 0, (Int32) floor( minX * last ) );
            const Int32 y0 = std::max( 0, (Int32) floor( minY * last ) );
            const Int32 x1 = std::min( (Int32) size - 1, (Int32) ceil( maxX * last ) );
            const Int32 y1 = std::min( (Int32) size - 1, (Int32) ceil( maxY * last ) );
            if ( x1 <= x0 || y1 <= y0 )
                continue;

            const Ogre::Vector3 origin = terrain->getPosition();
            Ogre::Vector3 upBase, upTop;
            terrain->getPoint( 0, 0, 0.0f, &upBase );
            terrain->getPoint( 0, 0, 1.0f, &upTop );
            const Ogre::Vector3 up = ( upTop - upBase ).normalisedCopy();
            CDecalClipper::TVertexVector grid;
            CDecalClipper::TIndexVector gridIndices;
            for ( Int32 y=y0; y<y1; ++y )
            {
                for ( Int32 x=x0; x<x1; ++x )
                {
                    // the corners 0 ( x, y ), 1 ( x + 1, y ), 2 ( x + 1, y + 1 ), 3 ( x, y + 1 ) and the diagonal of the row parity (Terrain::getHeightAtTerrainPosition)
                    const Int32 cx[ 4 ] = { x, x + 1, x + 1, x };
                    const Int32 cy[ 4 ] = { y, y, y + 1, y + 1 };
                    Ogre::Vector3 corner[ 4 ];
                    for ( UInt32 c=0; c<4; ++c )
                    {
                        terrain->getPoint( (Ogre::uint32) cx[ c ], (Ogre::uint32) cy[ c ], terrain->getHeightAtPoint( (Ogre::uint32) cx[ c ], (Ogre::uint32) cy[ c ] ), &corner[ c ] );
                        corner[ c ] += origin;
                    }
                    const UInt32 odd[ 6 ] = { 0, 1, 3, 1, 2, 3 };
                    const UInt32 even[ 6 ] = { 0, 1, 2, 0, 2, 3 };
                    const UInt32* triangles = ( y % 2 ) ? odd : even;
                    for ( UInt32 tri=0; tri<2; ++tri )
                    {
                        const Ogre::Vector3& a = corner[ triangles[ tri * 3 ] ];
                        const Ogre::Vector3& b = corner[ triangles[ tri * 3 + 1 ] ];
                        const Ogre::Vector3& c = corner[ triangles[ tri * 3 + 2 ] ];
                        Ogre::Vector3 normal = ( b - a ).crossProduct( c - a );
                        if ( normal.dotProduct( up ) < 0.0f )
                            normal = -normal;
                        normal.normalise();
                        Ogre::Vector3 tangent = corner[ 1 ] - corner[ 0 ];
                        tangent.normalise();
                        for ( UInt32 k=0; k<3; ++k )
                        {
                            const UInt32 index = triangles[ tri * 3 + k ];
                            CDecalClipper::SVertex vertex;
                            for ( UInt32 i=0; i<3; ++i )
                            {
                                vertex.position[ i ] = corner[ index ][ i ];
                                vertex.normal[ i ] = normal[ i ];
                                vertex.tangent[ i ] = tangent[ i ];
                            }
                            vertex.tangent[ 3 ] = 1.0f;
                            vertex.uv0[ 0 ] = (Float32) cx[ index ] / last;
                            vertex.uv0[ 1 ] = 1.0f - (Float32) cy[ index ] / last;
                            gridIndices.push_back( (UInt32) grid.size() );
                            grid.push_back( vertex );
                        }
                    }
                }
            }
            if ( !CDecalClipper::Clip( box, grid, gridIndices, vertices, indices, problem ) )
                return false;
        }
    }
    #endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDecalBuilder::BuildFromSceneNodes( Ogre::SceneManager* sceneManager, Ogre::SceneNode* root, const CORE::CString& resourceGroup,
                                    CInstanceBatchBuilder* instanceBuilder, CORE::CString& problem )
{GUCEF_TRACE;

    TTerrainGroupVector terrainGroups = m_terrainGroups;
    Clear();
    m_terrainGroups = terrainGroups;
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == root )
    {
        problem = "CDecalBuilder::BuildFromSceneNodes: a scene manager and a root node are needed";
        return false;
    }
    m_sceneManager = sceneManager;

    // the world transforms and bounds of the nodes, which the scene query and the decal boxes use, before the first frame too
    sceneManager->getRootSceneNode()->_update( true, false );

    GUCEF::vector< Ogre::SceneNode* > decalNodes;
    CollectDecalNodes( root, decalNodes );

    // the rank of each sort order among those of the decals: the render queue priority
    GUCEF::vector< Int32 > sortOrders;
    for ( size_t d=0; d<decalNodes.size(); ++d )
    {
        Float32 order = 0.0f;
        GetUserDataNumbers( decalNodes[ d ]->getUserObjectBindings(), "decalSortOrder", &order, 1 );
        sortOrders.push_back( (Int32) floor( order + 0.5f ) );
    }
    GUCEF::vector< Int32 > ranks( sortOrders );
    std::sort( ranks.begin(), ranks.end() );
    ranks.erase( std::unique( ranks.begin(), ranks.end() ), ranks.end() );

    bool success = true;
    static UInt32 counter = 0;
    for ( size_t d=0; d<decalNodes.size(); ++d )
    {
        Ogre::SceneNode* node = decalNodes[ d ];
        const Ogre::UserObjectBindings& bindings = node->getUserObjectBindings();
        CORE::CString materialName;
        GetUserDataText( bindings, "decalMaterial", materialName );
        Float32 size[ 3 ] = { 1.0f, 1.0f, 1.0f };
        Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 uv[ 4 ] = { 1.0f, 1.0f, 0.0f, 0.0f };
        Float32 opacity = 1.0f;
        Float32 fade[ 5 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        Float32 angleFade[ 2 ] = { 180.0f, 180.0f };
        Float32 affects = (Float32) AffectsBaseColour;
        GetUserDataNumbers( bindings, "decalSize", size, 3 );
        GetUserDataNumbers( bindings, "decalOffset", offset, 3 );
        GetUserDataNumbers( bindings, "decalUv", uv, 4 );
        GetUserDataNumbers( bindings, "decalOpacity", &opacity, 1 );
        GetUserDataNumbers( bindings, "decalFade", fade, 5 );
        GetUserDataNumbers( bindings, "decalAngleFade", angleFade, 2 );
        GetUserDataNumbers( bindings, "decalAffects", &affects, 1 );
        const bool affectsTransparency = GetUserDataFlag( bindings, "decalAffectsTransparency", false );
        const UInt32 affectBits = (UInt32) ( affects < 0.0f ? 0.0f : affects );
        if ( 0 == ( affectBits & ( AffectsBaseColour | AffectsEmissive ) ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDecalBuilder: The decal " << node->getName() << " only changes the normal or the roughness (affects "
                << affectBits << "): that needs a clone of the receiver material and is not made" );
            continue;
        }

        // the box in world space: right +X, up +Y, the projection along -Z of the node, sized by the scale of the node
        const Ogre::Quaternion& orientation = node->_getDerivedOrientation();
        const Ogre::Vector3& scale = node->_getDerivedScale();
        const Ogre::Vector3 right = orientation * Ogre::Vector3::UNIT_X;
        const Ogre::Vector3 up = orientation * Ogre::Vector3::UNIT_Y;
        const Ogre::Vector3 forward = orientation * Ogre::Vector3::NEGATIVE_UNIT_Z;
        const Ogre::Vector3 boxSize( size[ 0 ] * fabs( scale.x ), size[ 1 ] * fabs( scale.y ), size[ 2 ] * fabs( scale.z ) );
        const Ogre::Vector3 centre = node->_getDerivedPosition() + right * ( offset[ 0 ] * fabs( scale.x ) ) + up * ( offset[ 1 ] * fabs( scale.y ) ) +
                                     forward * ( offset[ 2 ] * fabs( scale.z ) );
        CDecalClipper::SDecalBox box;
        for ( UInt32 i=0; i<3; ++i )
        {
            box.centre[ i ] = centre[ i ];
            box.right[ i ] = right[ i ];
            box.up[ i ] = up[ i ];
            box.forward[ i ] = forward[ i ];
            box.size[ i ] = boxSize[ i ];
        }
        box.uvScale[ 0 ] = uv[ 0 ];
        box.uvScale[ 1 ] = uv[ 1 ];
        box.uvOffset[ 0 ] = uv[ 2 ];
        box.uvOffset[ 1 ] = uv[ 3 ];
        box.opacity = opacity;
        box.startAngleFade = angleFade[ 0 ];
        box.endAngleFade = angleFade[ 1 ];
        const Ogre::Vector3 halfExtent( 0.5f * ( fabs( right.x ) * boxSize.x + fabs( up.x ) * boxSize.y + fabs( forward.x ) * boxSize.z ),
                                        0.5f * ( fabs( right.y ) * boxSize.x + fabs( up.y ) * boxSize.y + fabs( forward.y ) * boxSize.z ),
                                        0.5f * ( fabs( right.z ) * boxSize.x + fabs( up.z ) * boxSize.y + fabs( forward.z ) * boxSize.z ) );
        const Ogre::AxisAlignedBox bounds( centre - halfExtent, centre + halfExtent );

        CDecalClipper::TVertexVector vertices;
        CDecalClipper::TIndexVector indices;
        CORE::CString failure;
        if ( !CollectTriangles( box, bounds, affectsTransparency, instanceBuilder, vertices, indices, failure ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDecalBuilder: The decal " << node->getName() << " is not made: " << failure );
            if ( success )
                problem = "CDecalBuilder: the decal " + CORE::CString( node->getName() ) + ": " + failure;
            success = false;
            continue;
        }
        if ( indices.empty() )
            continue;

        // into the space of the decal node, which the object follows
        const Ogre::Affine3 toLocal = node->_getFullTransform().inverse();
        const Ogre::Matrix3 linear = toLocal.linear();
        const Ogre::Matrix3 normalMatrix = linear.Inverse().Transpose();
        for ( size_t v=0; v<vertices.size(); ++v )
        {
            CDecalClipper::SVertex& vertex = vertices[ v ];
            const Ogre::Vector3 p = toLocal * Ogre::Vector3( vertex.position[ 0 ], vertex.position[ 1 ], vertex.position[ 2 ] );
            Ogre::Vector3 n = normalMatrix * Ogre::Vector3( vertex.normal[ 0 ], vertex.normal[ 1 ], vertex.normal[ 2 ] );
            Ogre::Vector3 t = linear * Ogre::Vector3( vertex.tangent[ 0 ], vertex.tangent[ 1 ], vertex.tangent[ 2 ] );
            n.normalise();
            t.normalise();
            for ( UInt32 i=0; i<3; ++i )
            {
                vertex.position[ i ] = p[ i ];
                vertex.normal[ i ] = n[ i ];
                vertex.tangent[ i ] = t[ i ];
            }
        }

        CDecalObject* object = OGRE_NEW CDecalObject( "GucefDecal/" + CORE::ToString( ++counter ) );
        if ( !object->SetGeometry( vertices, indices, materialName, resourceGroup, sortOrders[ d ], failure ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CDecalBuilder: The decal " << node->getName() << " is not made: " << failure );
            if ( success )
                problem = "CDecalBuilder: the decal " + CORE::CString( node->getName() ) + ": " + failure;
            success = false;
            OGRE_DELETE object;
            continue;
        }
        const size_t rank = std::lower_bound( ranks.begin(), ranks.end(), sortOrders[ d ] ) - ranks.begin();
        object->setRenderQueueGroupAndPriority( (Ogre::uint8) ( Ogre::RENDER_QUEUE_MAIN + 1 ), (Ogre::ushort) rank );
        object->SetFadeParameters( fade[ 0 ], fade[ 1 ], fade[ 2 ], fade[ 3 ], fade[ 4 ] );
        object->_notifyManager( sceneManager );
        node->attachObject( object );
        m_decalObjects.push_back( object );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CDecalBuilder: Made " << (UInt32) m_decalObjects.size() << " decals of " << (UInt32) decalNodes.size() << " decal nodes" );
    return success;
}

/*-------------------------------------------------------------------------*/

void
CDecalBuilder::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_decalObjects.size(); ++i )
    {
        CDecalObject* object = m_decalObjects[ i ];
        if ( object->isAttached() )
            object->detachFromParent();
        OGRE_DELETE object;
    }
    m_decalObjects.clear();
    m_terrainGroups.clear();
    m_meshCache.Clear();
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalBuilder::GetDecalObjectCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_decalObjects.size();
}

/*-------------------------------------------------------------------------*/

CDecalObject*
CDecalBuilder::GetDecalObject( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_decalObjects.size() ? m_decalObjects[ index ] : GUCEF_NULL;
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
