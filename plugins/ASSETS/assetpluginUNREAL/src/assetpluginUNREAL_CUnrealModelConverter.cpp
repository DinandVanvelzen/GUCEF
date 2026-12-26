/*
 *  assetpluginUNREAL: Converts the BSP model of a level into meshes of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H
#include "assetpluginUNREAL_CUnrealModelConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H ? */

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "unreal";

static const UInt32 PolyInvisible = 0x00000001;
static const UInt32 PolyNotSolid = 0x00000008;
static const UInt32 PolyTwoSided = 0x00000100;
static const UInt32 PolyPortal = 0x04000000;

/** The vector with the index in a flat array of triples; false for an index outside the array */
bool
GetTriple( const GUCEF::vector< Float32 >& values, Int32 index, Float64 out[ 3 ] )
{GUCEF_TRACE;

    if ( index < 0 || (size_t) index * 3 + 2 >= values.size() )
        return false;
    for ( UInt32 a=0; a<3; ++a )
        out[ a ] = values[ (size_t) index * 3 + a ];
    return true;
}

bool
Normalise( Float64 v[ 3 ] )
{GUCEF_TRACE;

    const Float64 length = sqrt( v[ 0 ] * v[ 0 ] + v[ 1 ] * v[ 1 ] + v[ 2 ] * v[ 2 ] );
    if ( length < 1e-12 )
        return false;
    for ( UInt32 a=0; a<3; ++a )
        v[ a ] /= length;
    return true;
}

/** What the nodes of one material of one component add up to */
struct SPart
{
    CORE::CString materialPath;
    ASSETCONVERTER::CAssetSubMesh render;
    UInt32 polyFlags;

    SPart( void ) : materialPath(), render(), polyFlags( 0 ) {}
};

/** Appends one vertex to the sub mesh */
void
AddVertex( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealModel::SVertex& vertex, const Float64 normal[ 3 ], const Float64 tangent[ 3 ], Float32 handedness )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        subMesh.m_positions.push_back( vertex.position[ a ] );
        subMesh.m_normals.push_back( (Float32) normal[ a ] );
        subMesh.m_tangents.push_back( (Float32) tangent[ a ] );
    }
    subMesh.m_tangents.push_back( handedness );
    subMesh.m_uvSets[ 0 ].push_back( vertex.uv[ 0 ] );
    subMesh.m_uvSets[ 0 ].push_back( vertex.uv[ 1 ] );
    subMesh.m_uvSets[ 1 ].push_back( vertex.lightMapUv[ 0 ] );
    subMesh.m_uvSets[ 1 ].push_back( vertex.lightMapUv[ 1 ] );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnrealModelConverter::AddToScene( const CUnrealModel& model, UInt32 levelNode, CUnrealSceneAssetCache& cache, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( model.IsEmpty() )
        return false;

    // the polygons of the nodes by component, then by material in the order they first appear
    GUCEF::map< UInt32, GUCEF::vector< SPart > > components;
    GUCEF::map< UInt32, ASSETCONVERTER::CAssetSubMesh > collisions;
    UInt32 badNodes = 0;
    UInt32 invisible = 0;
    UInt32 portals = 0;
    UInt32 notSolid = 0;
    UInt32 twoSided = 0;
    UInt32 withoutMaterial = 0;
    UInt32 triangles = 0;
    for ( size_t n=0; n<model.nodes.size(); ++n )
    {
        const CUnrealModel::SNode& node = model.nodes[ n ];
        if ( node.numVertices < 3 )
            continue;
        if ( node.iSurf < 0 || (size_t) node.iSurf >= model.surfs.size() || node.iVertexIndex < 0 ||
             (size_t) node.iVertexIndex + node.numVertices > model.vertices.size() )
        {
            ++badNodes;
            continue;
        }
        const CUnrealModel::SSurf& surf = model.surfs[ (size_t) node.iSurf ];
        if ( surf.polyFlags & PolyPortal )
        {
            ++portals;
            continue;
        }
        Float64 normal[ 3 ];
        Float64 tangent[ 3 ];
        Float64 vTexture[ 3 ];
        if ( !GetTriple( model.vectors, surf.vNormal, normal ) || !Normalise( normal ) )
        {
            for ( UInt32 a=0; a<3; ++a )
                normal[ a ] = node.plane[ a ];
            if ( !Normalise( normal ) )
            {
                ++badNodes;
                continue;
            }
        }
        if ( !GetTriple( model.vectors, surf.vTextureU, tangent ) || !GetTriple( model.vectors, surf.vTextureV, vTexture ) )
        {
            ++badNodes;
            continue;
        }
        // the tangent is the U axis of the texture orthogonalised against the normal, its sign says which way V runs
        const Float64 along = tangent[ 0 ] * normal[ 0 ] + tangent[ 1 ] * normal[ 1 ] + tangent[ 2 ] * normal[ 2 ];
        for ( UInt32 a=0; a<3; ++a )
            tangent[ a ] -= along * normal[ a ];
        if ( !Normalise( tangent ) )
        {
            ++badNodes;
            continue;
        }
        const Float64 cross[ 3 ] = { normal[ 1 ] * tangent[ 2 ] - normal[ 2 ] * tangent[ 1 ], normal[ 2 ] * tangent[ 0 ] - normal[ 0 ] * tangent[ 2 ], normal[ 0 ] * tangent[ 1 ] - normal[ 1 ] * tangent[ 0 ] };
        const Float32 handedness = cross[ 0 ] * vTexture[ 0 ] + cross[ 1 ] * vTexture[ 1 ] + cross[ 2 ] * vTexture[ 2 ] < 0.0 ? -1.0f : 1.0f;

        // the fan ( 0, k, k-1 ) is the front face in the index order of the source
        const bool drawn = 0 == ( surf.polyFlags & PolyInvisible );
        const bool solid = 0 == ( surf.polyFlags & PolyNotSolid );
        const bool both = 0 != ( surf.polyFlags & PolyTwoSided );
        if ( !drawn ) ++invisible;
        if ( !solid ) ++notSolid;
        if ( both ) ++twoSided;
        if ( surf.materialPath.IsNULLOrEmpty() ) ++withoutMaterial;

        if ( drawn )
        {
            GUCEF::vector< SPart >& parts = components[ node.componentIndex ];
            size_t part = 0;
            while ( part < parts.size() && parts[ part ].materialPath != surf.materialPath )
                ++part;
            if ( part == parts.size() )
            {
                parts.push_back( SPart() );
                parts.back().materialPath = surf.materialPath;
            }
            SPart& target = parts[ part ];
            target.polyFlags |= surf.polyFlags;
            ASSETCONVERTER::CAssetSubMesh& subMesh = target.render;
            const UInt32 front = subMesh.GetVertexCount();
            for ( UInt32 k=0; k<node.numVertices; ++k )
                AddVertex( subMesh, model.vertices[ (size_t) node.iVertexIndex + k ], normal, tangent, handedness );
            for ( UInt32 k=2; k<node.numVertices; ++k )
            {
                subMesh.m_indices.push_back( front );
                subMesh.m_indices.push_back( front + k );
                subMesh.m_indices.push_back( front + k - 1 );
                ++triangles;
            }
            if ( both )
            {
                const UInt32 back = subMesh.GetVertexCount();
                const Float64 flipped[ 3 ] = { -normal[ 0 ], -normal[ 1 ], -normal[ 2 ] };
                for ( UInt32 k=0; k<node.numVertices; ++k )
                    AddVertex( subMesh, model.vertices[ (size_t) node.iVertexIndex + k ], flipped, tangent, -handedness );
                for ( UInt32 k=2; k<node.numVertices; ++k )
                {
                    subMesh.m_indices.push_back( back );
                    subMesh.m_indices.push_back( back + k - 1 );
                    subMesh.m_indices.push_back( back + k );
                    ++triangles;
                }
            }
        }
        if ( solid )
        {
            ASSETCONVERTER::CAssetSubMesh& collision = collisions[ node.componentIndex ];
            const UInt32 first = collision.GetVertexCount();
            for ( UInt32 k=0; k<node.numVertices; ++k )
                for ( UInt32 a=0; a<3; ++a )
                    collision.m_positions.push_back( model.vertices[ (size_t) node.iVertexIndex + k ].position[ a ] );
            for ( UInt32 k=2; k<node.numVertices; ++k )
            {
                collision.m_indices.push_back( first );
                collision.m_indices.push_back( first + k );
                collision.m_indices.push_back( first + k - 1 );
            }
        }
    }

    if ( components.empty() && collisions.empty() )
    {
        if ( badNodes > 0 )
            report.AddWarning( SourceName, model.name, CORE::UInt32ToString( badNodes ) + " BSP nodes refer to surfaces or vertices outside the model: they are left out" );
        return false;
    }

    const UInt32 root = scene.AddNode( "BSP", (Int32) levelNode );
    Int32 defaultMaterial = -1;
    UInt32 meshCount = 0;
    GUCEF::set< UInt32 > indices;
    for ( GUCEF::map< UInt32, GUCEF::vector< SPart > >::const_iterator c = components.begin(); c != components.end(); ++c )
        indices.insert( (*c).first );
    for ( GUCEF::map< UInt32, ASSETCONVERTER::CAssetSubMesh >::const_iterator c = collisions.begin(); c != collisions.end(); ++c )
        indices.insert( (*c).first );
    for ( GUCEF::set< UInt32 >::const_iterator c = indices.begin(); c != indices.end(); ++c )
    {
        const UInt32 componentIndex = *c;
        const UInt32 node = scene.AddNode( "BSP_" + CORE::UInt32ToString( componentIndex ), (Int32) root );
        GUCEF::map< UInt32, GUCEF::vector< SPart > >::iterator found = components.find( componentIndex );
        if ( found != components.end() )
        {
            ASSETCONVERTER::CAssetMesh mesh;
            mesh.name = "BSP_" + CORE::UInt32ToString( componentIndex );
            UInt32 flags = 0;
            for ( size_t p=0; p<(*found).second.size(); ++p )
            {
                SPart& part = (*found).second[ p ];
                if ( part.materialPath.IsNULLOrEmpty() )
                {
                    if ( defaultMaterial < 0 )
                    {
                        ASSETCONVERTER::CAssetMaterial material;
                        material.m_name = "WorldGridMaterial";
                        material.m_baseColorFactor[ 0 ] = material.m_baseColorFactor[ 1 ] = material.m_baseColorFactor[ 2 ] = 0.5f;
                        scene.m_materials.push_back( material );
                        defaultMaterial = (Int32) scene.m_materials.size() - 1;
                    }
                    part.render.m_materialIndex = defaultMaterial;
                }
                else
                    part.render.m_materialIndex = cache.GetMaterial( part.materialPath );
                if ( CUnrealStaticMeshConverter::TurnsTriangles() )
                    part.render.ReverseWinding();
                flags |= part.polyFlags;
                mesh.subMeshes.push_back( part.render );
            }
            scene.m_meshes.push_back( mesh );
            scene.m_nodes[ node ].mesh = (Int32) scene.m_meshes.size() - 1;
            scene.m_nodes[ node ].extras.SetAttribute( "polyFlags", (Int32) flags );
            ++meshCount;
        }
        GUCEF::map< UInt32, ASSETCONVERTER::CAssetSubMesh >::iterator collision = collisions.find( componentIndex );
        if ( collision != collisions.end() )
        {
            if ( CUnrealStaticMeshConverter::TurnsTriangles() )
                (*collision).second.ReverseWinding();
            ASSETCONVERTER::CAssetMesh shape;
            shape.name = "BSP_" + CORE::UInt32ToString( componentIndex ) + "_collision";
            shape.subMeshes.push_back( (*collision).second );
            scene.m_meshes.push_back( shape );
            ASSETCONVERTER::CAssetCollider collider;
            collider.name = shape.name;
            collider.shape = ASSETCONVERTER::COLLIDERSHAPE_TRIMESH;
            collider.meshIndex = (Int32) scene.m_meshes.size() - 1;
            scene.m_nodes[ node ].colliders.push_back( collider );
        }
    }

    report.AddInfo( SourceName, model.name, "BSP: " + CORE::UInt64ToString( model.nodes.size() ) + " nodes, " + CORE::UInt32ToString( triangles ) + " triangles drawn in " + CORE::UInt32ToString( meshCount ) + " meshes, " +
                    CORE::UInt64ToString( collisions.size() ) + " triangle mesh colliders (" + CORE::UInt32ToString( invisible ) + " invisible surfaces are collision only, " + CORE::UInt32ToString( notSolid ) + " not solid surfaces are drawn only, " +
                    CORE::UInt32ToString( twoSided ) + " two sided surfaces are drawn in both windings, " + CORE::UInt32ToString( portals ) + " portal surfaces are left out)" );
    if ( withoutMaterial > 0 )
        report.AddInfo( SourceName, model.name, CORE::UInt32ToString( withoutMaterial ) + " BSP surfaces name no material: they use the engine default surface material (a grey material named WorldGridMaterial)" );
    if ( badNodes > 0 )
        report.AddWarning( SourceName, model.name, CORE::UInt32ToString( badNodes ) + " BSP nodes refer to surfaces, texture vectors or vertices outside the model: they are left out" );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
