/*
 *  AssetConverterLib: an asset in the engine-neutral intermediate model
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

#include "AssetConverterLib_CAssetScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The new index of every old index, -1 for a removed one */
typedef GUCEF::vector< Int32 > TIndexMap;

Int32
Remap( const TIndexMap& map, Int32 index )
{
    if ( index < 0 || (size_t) index >= map.size() )
        return -1;
    return map[ index ];
}

void
RemapList( const TIndexMap& map, GUCEF::vector< UInt32 >& list )
{
    GUCEF::vector< UInt32 > result;
    result.reserve( list.size() );
    for ( size_t i=0; i<list.size(); ++i )
    {
        const Int32 index = Remap( map, (Int32) list[ i ] );
        if ( index >= 0 )
            result.push_back( (UInt32) index );
    }
    list = result;
}

/**
 *  Gives the influences of the vertices the new joints. An influence of a removed joint goes (joint 0, weight 0), and a vertex that lost
 *  weight that way is normalised again
 */
void
RemapMeshJoints( const TIndexMap& jointMap, CAssetMesh& mesh )
{
    for ( size_t sm=0; sm<mesh.subMeshes.size(); ++sm )
    {
        CAssetSubMesh& subMesh = mesh.subMeshes[ sm ];
        const UInt32 influences = subMesh.m_influencesPerVertex;
        if ( 0 == influences || subMesh.m_joints.size() != subMesh.m_weights.size() )
            continue;
        const size_t vertexCount = subMesh.m_joints.size() / influences;
        for ( size_t v=0; v<vertexCount; ++v )
        {
            bool lost = false;
            Float32 sum = 0.0f;
            for ( UInt32 k=0; k<influences; ++k )
            {
                const size_t at = v * influences + k;
                const Int32 joint = Remap( jointMap, (Int32) subMesh.m_joints[ at ] );
                if ( joint < 0 )
                {
                    if ( subMesh.m_weights[ at ] > 0.0f )
                        lost = true;
                    subMesh.m_joints[ at ] = 0;
                    subMesh.m_weights[ at ] = 0.0f;
                }
                else
                {
                    subMesh.m_joints[ at ] = (UInt32) joint;
                }
                sum += subMesh.m_weights[ at ];
            }
            if ( lost && sum > 0.0f )
            {
                for ( UInt32 k=0; k<influences; ++k )
                    subMesh.m_weights[ v * influences + k ] /= sum;
            }
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetScene::CAssetScene( void )
    : m_name()
    , m_provenance()
    , m_coordinateSystem( MATH::CCoordinateSystem::GucefDefault() )
    , m_normalMapConvention( NORMALMAPCONVENTION_OPENGL )
    , m_nodes()
    , m_rootNodes()
    , m_meshes()
    , m_skins()
    , m_animations()
    , m_materials()
    , m_textures()
    , m_lights()
    , m_cameras()
    , m_sequences()
    , m_lodGroups()
    , m_prefabs()
    , m_particleSystems()
    , m_terrains()
    , m_sockets()
    , m_animationGraphs()
    , m_audioEffects()
    , m_soundEmitters()
    , m_foliageTypes()
    , m_grassTypes()
    , m_instanceBatches()
    , m_environment()
    , m_hiddenFaceSets()
    , m_dataObjects()
    , m_decals()
    , m_physicalMaterials()
    , m_subsurfaceProfiles()
    , m_lightProfiles()
    , m_parameterCollections()
    , m_curves()
    , m_materialGraphs()
    , m_lookVolumes()
    , m_runtimeVirtualTextureVolumes()
    , m_rigDocuments()
    , m_cloths()
    , m_grooms()
    , m_rigLogics()
    , m_bakedLighting()
    , m_dependencies()
    , m_references()
    , m_settings( "settings", GUCEF_DATATYPE_OBJECT )
    , m_extras( "extras", GUCEF_DATATYPE_OBJECT )
    , m_normalisation( "normalisation", GUCEF_DATATYPE_OBJECT )
    , m_surfaceTransferSource()
    , m_rig( "rig", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::AddNode( const CORE::CString& nodeName, Int32 parentNode )
{GUCEF_TRACE;

    const UInt32 index = (UInt32) m_nodes.size();
    CAssetNode node;
    node.name = nodeName;
    if ( parentNode >= 0 && (size_t) parentNode < m_nodes.size() )
    {
        node.parent = parentNode;
        m_nodes.push_back( node );
        m_nodes[ parentNode ].children.push_back( index );
    }
    else
    {
        m_nodes.push_back( node );
        m_rootNodes.push_back( index );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetScene::FindNode( const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nodes.size(); ++i )
        if ( m_nodes[ i ].name == nodeName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix4D
CAssetScene::GetWorldMatrix( UInt32 node ) const
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D world = MATH::TFloat32Matrix4D::Identity();
    Int32 current = (Int32) node;
    UInt32 guard = 0;
    while ( current >= 0 && (size_t) current < m_nodes.size() && guard <= m_nodes.size() )
    {
        world = m_nodes[ current ].transform.ToMatrix() * world;
        current = m_nodes[ current ].parent;
        ++guard;
    }
    return world;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::AddDependency( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_dependencies.size(); ++i )
        if ( m_dependencies[ i ] == vfsPath )
            return;
    m_dependencies.push_back( vfsPath );
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::AddReference( const CORE::CString& kind, const CORE::CString& vfsPath, const CORE::CString& via, bool optional )
{GUCEF_TRACE;

    if ( vfsPath.IsNULLOrEmpty() )
    {
        AddUnresolvedReference( kind, via, optional );
        return;
    }
    const CAssetReference reference( kind, vfsPath, via, optional );
    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ] == reference )
            return;
    m_references.push_back( reference );
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::AddUnresolvedReference( const CORE::CString& kind, const CORE::CString& via, bool optional )
{GUCEF_TRACE;

    if ( via.IsNULLOrEmpty() )
        return;
    const CAssetReference reference( kind, CORE::CString::Empty, via, optional );
    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ] == reference )
            return;
    m_references.push_back( reference );
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::MergeDependenciesOf( const CAssetScene& nested )
{GUCEF_TRACE;

    for ( size_t d=0; d<nested.m_dependencies.size(); ++d )
        AddDependency( nested.m_dependencies[ d ] );
    for ( size_t r=0; r<nested.m_references.size(); ++r )
    {
        const CAssetReference& reference = nested.m_references[ r ];
        if ( reference.IsResolved() )
            AddReference( reference.kind, reference.target, reference.via, reference.optional );
        else
            AddUnresolvedReference( reference.kind, reference.via, reference.optional );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsJoint( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_skins.size(); ++s )
    {
        if ( m_skins[ s ].skeletonRoot == (Int32) node )
            return true;
        for ( size_t j=0; j<m_skins[ s ].joints.size(); ++j )
            if ( m_skins[ s ].joints[ j ] == node )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsAnimationTarget( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<m_animations.size(); ++a )
        for ( size_t c=0; c<m_animations[ a ].channels.size(); ++c )
            if ( m_animations[ a ].channels[ c ].targetNode == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsLodLevel( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<m_lodGroups.size(); ++g )
        for ( size_t l=0; l<m_lodGroups[ g ].m_levels.size(); ++l )
            if ( m_lodGroups[ g ].m_levels[ l ].node == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsPrefabNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t p=0; p<m_prefabs.size(); ++p )
    {
        if ( m_prefabs[ p ].rootNode == node )
            return true;
        for ( size_t i=0; i<m_prefabs[ p ].instances.size(); ++i )
            if ( m_prefabs[ p ].instances[ i ].node == node )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsInstanceBatchNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_instanceBatches.size(); ++b )
        if ( m_instanceBatches[ b ].node == node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsGroomNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<m_grooms.size(); ++g )
        if ( m_grooms[ g ].node == (Int32) node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsClothColliderNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_cloths.size(); ++c )
        for ( size_t n=0; n<m_cloths[ c ].colliderNodes.size(); ++n )
            if ( m_cloths[ c ].colliderNodes[ n ] == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsBakedLightingNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_bakedLighting.bindings.size(); ++b )
        if ( m_bakedLighting.bindings[ b ].node == (Int32) node )
            return true;
    for ( size_t r=0; r<m_bakedLighting.reflectionProbes.size(); ++r )
        if ( m_bakedLighting.reflectionProbes[ r ].node == (Int32) node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsInSubtree( UInt32 node, UInt32 ancestor ) const
{GUCEF_TRACE;

    Int32 current = (Int32) node;
    UInt32 guard = 0;
    while ( current >= 0 && (size_t) current < m_nodes.size() && guard <= m_nodes.size() )
    {
        if ( (UInt32) current == ancestor )
            return true;
        current = m_nodes[ current ].parent;
        ++guard;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::CloneSubtree( UInt32 root, Int32 newParent, UInt32& newRoot )
{GUCEF_TRACE;

    if ( (size_t) root >= m_nodes.size() )
        return false;
    if ( newParent >= 0 && (size_t) newParent >= m_nodes.size() )
        return false;

    // the subtree in the order of a depth first walk, the root first
    TUInt32Vector order;
    TUInt32Vector pending;
    pending.push_back( root );
    while ( !pending.empty() )
    {
        const UInt32 current = pending.back();
        pending.pop_back();
        if ( order.size() >= m_nodes.size() )
            return false;
        order.push_back( current );
        const TUInt32Vector& children = m_nodes[ current ].children;
        for ( size_t c=children.size(); c>0; --c )
            pending.push_back( children[ c-1 ] );
    }

    TIndexMap map( m_nodes.size(), -1 );
    const UInt32 base = (UInt32) m_nodes.size();
    for ( size_t i=0; i<order.size(); ++i )
    {
        if ( m_nodes[ order[ i ] ].skin >= 0 )
            return false;
        map[ order[ i ] ] = (Int32) ( base + i );
    }

    TNodeVector copies;
    copies.reserve( order.size() );
    for ( size_t i=0; i<order.size(); ++i )
    {
        CAssetNode copy = m_nodes[ order[ i ] ];
        copy.parent = 0 == i ? newParent : Remap( map, copy.parent );
        RemapList( map, copy.children );
        copies.push_back( copy );
    }

    // a LOD group with a level in the subtree is copied; the levels in the subtree follow the copied nodes
    TIndexMap groupMap( m_lodGroups.size(), -1 );
    const size_t groupCount = m_lodGroups.size();
    for ( size_t g=0; g<groupCount; ++g )
    {
        bool inSubtree = false;
        for ( size_t l=0; l<m_lodGroups[ g ].m_levels.size(); ++l )
            if ( Remap( map, (Int32) m_lodGroups[ g ].m_levels[ l ].node ) >= 0 )
                inSubtree = true;
        if ( !inSubtree )
            continue;
        CAssetLodGroup group = m_lodGroups[ g ];
        for ( size_t l=0; l<group.m_levels.size(); ++l )
        {
            const Int32 index = Remap( map, (Int32) group.m_levels[ l ].node );
            if ( index >= 0 )
                group.m_levels[ l ].node = (UInt32) index;
        }
        groupMap[ g ] = (Int32) m_lodGroups.size();
        m_lodGroups.push_back( group );
    }
    for ( size_t i=0; i<copies.size(); ++i )
        if ( copies[ i ].lodGroup >= 0 && (size_t) copies[ i ].lodGroup < groupMap.size() && groupMap[ copies[ i ].lodGroup ] >= 0 )
            copies[ i ].lodGroup = groupMap[ copies[ i ].lodGroup ];

    // the overrides of the prefab instances in the subtree go with the copies
    for ( size_t p=0; p<m_prefabs.size(); ++p )
    {
        const size_t instanceCount = m_prefabs[ p ].instances.size();
        for ( size_t i=0; i<instanceCount; ++i )
        {
            const Int32 node = Remap( map, (Int32) m_prefabs[ p ].instances[ i ].node );
            if ( node < 0 )
                continue;
            CAssetPrefabInstance instance = m_prefabs[ p ].instances[ i ];
            instance.node = (UInt32) node;
            m_prefabs[ p ].instances.push_back( instance );
        }
    }

    for ( size_t i=0; i<copies.size(); ++i )
        m_nodes.push_back( copies[ i ] );
    if ( newParent >= 0 )
        m_nodes[ newParent ].children.push_back( base );
    else
        m_rootNodes.push_back( base );
    newRoot = base;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::SetParent( UInt32 node, Int32 newParent )
{GUCEF_TRACE;

    if ( (size_t) node >= m_nodes.size() )
        return;
    if ( newParent >= 0 && ( (size_t) newParent >= m_nodes.size() || IsInSubtree( (UInt32) newParent, node ) ) )
        return;

    const Int32 oldParent = m_nodes[ node ].parent;
    TUInt32Vector& oldList = oldParent >= 0 && (size_t) oldParent < m_nodes.size() ? m_nodes[ oldParent ].children : m_rootNodes;
    for ( size_t i=0; i<oldList.size(); ++i )
    {
        if ( oldList[ i ] == node )
        {
            oldList.erase( oldList.begin() + i );
            break;
        }
    }
    m_nodes[ node ].parent = newParent;
    if ( newParent >= 0 )
        m_nodes[ newParent ].children.push_back( node );
    else
        m_rootNodes.push_back( node );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveNodes( const TUInt32Set& nodesToRemove )
{GUCEF_TRACE;

    if ( nodesToRemove.empty() )
        return 0;

    // the nodes to remove with everything below them
    GUCEF::vector< bool > removed( m_nodes.size(), false );
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        TUInt32Set::const_iterator i = nodesToRemove.begin();
        while ( i != nodesToRemove.end() )
        {
            if ( IsInSubtree( (UInt32) n, *i ) )
            {
                removed[ n ] = true;
                break;
            }
            ++i;
        }
    }

    TIndexMap map( m_nodes.size(), -1 );
    TNodeVector kept;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( removed[ n ] )
            continue;
        map[ n ] = (Int32) kept.size();
        kept.push_back( m_nodes[ n ] );
    }
    const UInt32 removedCount = (UInt32) ( m_nodes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;

    for ( size_t n=0; n<kept.size(); ++n )
    {
        kept[ n ].parent = Remap( map, kept[ n ].parent );
        RemapList( map, kept[ n ].children );
    }
    m_nodes = kept;
    RemapList( map, m_rootNodes );

    GUCEF::vector< TIndexMap > jointMaps( m_skins.size() );
    GUCEF::vector< bool > jointsRemoved( m_skins.size(), false );
    for ( size_t s=0; s<m_skins.size(); ++s )
    {
        // the joints keep their order; a removed joint leaves the skin together with its bind matrix
        CAssetSkin& skin = m_skins[ s ];
        CAssetSkin::TUInt32Vector joints;
        CAssetSkin::TMatrixVector matrices;
        jointMaps[ s ].assign( skin.joints.size(), -1 );
        for ( size_t j=0; j<skin.joints.size(); ++j )
        {
            const Int32 index = Remap( map, (Int32) skin.joints[ j ] );
            if ( index < 0 )
            {
                jointsRemoved[ s ] = true;
                continue;
            }
            jointMaps[ s ][ j ] = (Int32) joints.size();
            joints.push_back( (UInt32) index );
            if ( j < skin.inverseBindMatrices.size() )
                matrices.push_back( skin.inverseBindMatrices[ j ] );
        }
        skin.joints = joints;
        skin.inverseBindMatrices = matrices;
        skin.skeletonRoot = Remap( map, skin.skeletonRoot );
    }

    // the joint indices of the submeshes of a skinned mesh, and of its source, follow the joints of its skin
    GUCEF::vector< bool > meshDone( m_meshes.size(), false );
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const Int32 meshIndex = m_nodes[ n ].mesh;
        const Int32 skinIndex = m_nodes[ n ].skin;
        if ( meshIndex < 0 || (size_t) meshIndex >= m_meshes.size() || skinIndex < 0 || (size_t) skinIndex >= m_skins.size() )
            continue;
        if ( meshDone[ meshIndex ] || !jointsRemoved[ skinIndex ] )
            continue;
        meshDone[ meshIndex ] = true;
        const TIndexMap& jointMap = jointMaps[ skinIndex ];
        RemapMeshJoints( jointMap, m_meshes[ meshIndex ] );
        CAssetMesh* source = m_surfaceTransferSource.FindMesh( (UInt32) meshIndex );
        if ( GUCEF_NULL != source )
            RemapMeshJoints( jointMap, *source );
    }

    for ( size_t a=0; a<m_animations.size(); ++a )
    {
        CAssetAnimation::TChannelVector channels;
        for ( size_t c=0; c<m_animations[ a ].channels.size(); ++c )
        {
            const Int32 index = Remap( map, (Int32) m_animations[ a ].channels[ c ].targetNode );
            if ( index < 0 )
                continue;
            channels.push_back( m_animations[ a ].channels[ c ] );
            channels.back().targetNode = (UInt32) index;
        }
        m_animations[ a ].channels = channels;
    }

    for ( size_t g=0; g<m_lodGroups.size(); ++g )
    {
        CAssetLodGroup::TLevelVector levels;
        for ( size_t l=0; l<m_lodGroups[ g ].m_levels.size(); ++l )
        {
            const Int32 index = Remap( map, (Int32) m_lodGroups[ g ].m_levels[ l ].node );
            if ( index < 0 )
                continue;
            levels.push_back( m_lodGroups[ g ].m_levels[ l ] );
            levels.back().node = (UInt32) index;
        }
        m_lodGroups[ g ].m_levels = levels;
    }

    TPrefabVector prefabsKept;
    for ( size_t p=0; p<m_prefabs.size(); ++p )
    {
        const Int32 root = Remap( map, (Int32) m_prefabs[ p ].rootNode );
        if ( root < 0 )
            continue;
        CAssetPrefab prefab = m_prefabs[ p ];
        prefab.rootNode = (UInt32) root;
        prefab.instances.clear();
        for ( size_t i=0; i<m_prefabs[ p ].instances.size(); ++i )
        {
            const Int32 node = Remap( map, (Int32) m_prefabs[ p ].instances[ i ].node );
            if ( node < 0 )
                continue;
            prefab.instances.push_back( m_prefabs[ p ].instances[ i ] );
            prefab.instances.back().node = (UInt32) node;
        }
        prefabsKept.push_back( prefab );
    }
    m_prefabs = prefabsKept;

    // an instance batch of a removed node goes with it; the others follow the node indices
    CAssetInstanceBatch::TInstanceBatchVector batchesKept;
    TIndexMap batchMap( m_instanceBatches.size(), -1 );
    for ( size_t b=0; b<m_instanceBatches.size(); ++b )
    {
        const Int32 node = Remap( map, (Int32) m_instanceBatches[ b ].node );
        if ( node < 0 )
            continue;
        batchMap[ b ] = (Int32) batchesKept.size();
        batchesKept.push_back( m_instanceBatches[ b ] );
        batchesKept.back().node = (UInt32) node;
    }
    m_instanceBatches = batchesKept;

    // the baked lighting of a removed node or instance batch goes with it; the others follow the indices
    {
        CAssetLightmapBinding::TLightmapBindingVector bindingsKept;
        for ( size_t b=0; b<m_bakedLighting.bindings.size(); ++b )
        {
            CAssetLightmapBinding binding = m_bakedLighting.bindings[ b ];
            if ( binding.node >= 0 )
            {
                binding.node = Remap( map, binding.node );
                if ( binding.node < 0 )
                    continue;
            }
            if ( binding.instanceBatch >= 0 )
            {
                binding.instanceBatch = Remap( batchMap, binding.instanceBatch );
                if ( binding.instanceBatch < 0 )
                    continue;
            }
            bindingsKept.push_back( binding );
        }
        m_bakedLighting.bindings = bindingsKept;
        CAssetReflectionProbe::TReflectionProbeVector probesKept;
        for ( size_t r=0; r<m_bakedLighting.reflectionProbes.size(); ++r )
        {
            const Int32 node = Remap( map, m_bakedLighting.reflectionProbes[ r ].node );
            if ( node < 0 )
                continue;
            probesKept.push_back( m_bakedLighting.reflectionProbes[ r ] );
            probesKept.back().node = node;
        }
        m_bakedLighting.reflectionProbes = probesKept;
    }

    // a look volume of a removed node goes with it; the others follow the node indices
    CAssetLookVolume::TLookVolumeVector volumesKept;
    for ( size_t v=0; v<m_lookVolumes.size(); ++v )
    {
        const Int32 node = Remap( map, m_lookVolumes[ v ].node );
        if ( node < 0 )
            continue;
        volumesKept.push_back( m_lookVolumes[ v ] );
        volumesKept.back().node = node;
    }
    m_lookVolumes = volumesKept;

    // a runtime virtual texture volume of a removed node goes with it; one whose terrain node is removed has no terrain
    CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector rvtKept;
    for ( size_t v=0; v<m_runtimeVirtualTextureVolumes.size(); ++v )
    {
        const Int32 node = Remap( map, m_runtimeVirtualTextureVolumes[ v ].m_node );
        if ( node < 0 )
            continue;
        rvtKept.push_back( m_runtimeVirtualTextureVolumes[ v ] );
        rvtKept.back().m_node = node;
        rvtKept.back().m_terrainNode = Remap( map, m_runtimeVirtualTextureVolumes[ v ].m_terrainNode );
    }
    m_runtimeVirtualTextureVolumes = rvtKept;

    // cloths: the collider nodes follow the node indices (those of removed nodes go), the joints of the simulation
    // skinning follow the joints of the skin
    for ( size_t c=0; c<m_cloths.size(); ++c )
    {
        RemapList( map, m_cloths[ c ].colliderNodes );
        const Int32 skinIndex = m_cloths[ c ].skin;
        if ( skinIndex >= 0 && (size_t) skinIndex < m_skins.size() )
            m_cloths[ c ].RemapJoints( jointMaps[ skinIndex ] );
    }

    // a groom of a removed node goes with it; the others follow the node indices and the joints of their skin
    CAssetGroom::TGroomVector groomsKept;
    for ( size_t g=0; g<m_grooms.size(); ++g )
    {
        CAssetGroom groom = m_grooms[ g ];
        if ( groom.node >= 0 )
        {
            groom.node = Remap( map, groom.node );
            if ( groom.node < 0 )
                continue;
        }
        if ( groom.skin >= 0 && (size_t) groom.skin < m_skins.size() )
            for ( size_t q=0; q<groom.groups.size(); ++q )
                groom.groups[ q ].RemapJoints( jointMaps[ groom.skin ] );
        groomsKept.push_back( groom );
    }
    m_grooms = groomsKept;

    // the joints of the outputs of a rig follow the joints of the skin
    for ( size_t r=0; r<m_rigLogics.size(); ++r )
    {
        const Int32 skinIndex = m_rigLogics[ r ].skin;
        if ( skinIndex >= 0 && (size_t) skinIndex < m_skins.size() )
            m_rigLogics[ r ].RemapJoints( jointMaps[ skinIndex ] );
    }

    // a socket of a removed node goes with it; the others follow the node indices
    CAssetSocket::TSocketVector socketsKept;
    for ( size_t s=0; s<m_sockets.size(); ++s )
    {
        const Int32 node = Remap( map, (Int32) m_sockets[ s ].node );
        if ( node < 0 )
            continue;
        socketsKept.push_back( m_sockets[ s ] );
        socketsKept.back().node = (UInt32) node;
    }
    m_sockets = socketsKept;

    // a sound emitter of a removed node goes with it; the others follow the node indices
    CAssetSoundEmitter::TSoundEmitterVector emittersKept;
    for ( size_t e=0; e<m_soundEmitters.size(); ++e )
    {
        CAssetSoundEmitter emitter = m_soundEmitters[ e ];
        if ( emitter.node >= 0 )
        {
            emitter.node = Remap( map, emitter.node );
            if ( emitter.node < 0 )
                continue;
        }
        emittersKept.push_back( emitter );
    }
    m_soundEmitters = emittersKept;

    // the tracks of a sequence follow the node indices; those of removed nodes go
    for ( size_t q=0; q<m_sequences.size(); ++q )
        m_sequences[ q ].RemapNodes( map );

    // the sun of the environment follows the node indices
    if ( m_environment.sunNode >= 0 )
        m_environment.sunNode = Remap( map, m_environment.sunNode );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveMeshes( const TUInt32Set& meshesToRemove )
{GUCEF_TRACE;

    TIndexMap map( m_meshes.size(), -1 );
    TMeshVector kept;
    for ( size_t m=0; m<m_meshes.size(); ++m )
    {
        if ( meshesToRemove.find( (UInt32) m ) != meshesToRemove.end() )
            continue;
        map[ m ] = (Int32) kept.size();
        kept.push_back( m_meshes[ m ] );
    }
    const UInt32 removedCount = (UInt32) ( m_meshes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_meshes = kept;
    m_surfaceTransferSource.RemapMeshes( map );
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        m_nodes[ n ].mesh = Remap( map, m_nodes[ n ].mesh );
        for ( size_t c=0; c<m_nodes[ n ].colliders.size(); ++c )
            m_nodes[ n ].colliders[ c ].meshIndex = Remap( map, m_nodes[ n ].colliders[ c ].meshIndex );
    }
    for ( size_t p=0; p<m_particleSystems.size(); ++p )
    {
        m_particleSystems[ p ].renderer.mesh = Remap( map, m_particleSystems[ p ].renderer.mesh );
        m_particleSystems[ p ].shape.mesh = Remap( map, m_particleSystems[ p ].shape.mesh );
        for ( size_t e=0; e<m_particleSystems[ p ].meshParticles.meshes.size(); ++e )
            m_particleSystems[ p ].meshParticles.meshes[ e ].mesh = Remap( map, m_particleSystems[ p ].meshParticles.meshes[ e ].mesh );
    }
    for ( size_t b=0; b<m_instanceBatches.size(); ++b )
        m_instanceBatches[ b ].mesh = Remap( map, m_instanceBatches[ b ].mesh );

    // a cloth of a removed mesh goes with it
    CAssetCloth::TClothVector clothsKept;
    for ( size_t c=0; c<m_cloths.size(); ++c )
    {
        if ( m_cloths[ c ].mesh < 0 )
        {
            clothsKept.push_back( m_cloths[ c ] );
            continue;
        }
        const Int32 index = Remap( map, m_cloths[ c ].mesh );
        if ( index < 0 )
            continue;
        clothsKept.push_back( m_cloths[ c ] );
        clothsKept.back().mesh = index;
    }
    m_cloths = clothsKept;

    // a groom keeps its strands: the cards and helmet meshes follow, a removed one is none, and a binding to a removed mesh is dropped
    for ( size_t g=0; g<m_grooms.size(); ++g )
    {
        CAssetGroom& groom = m_grooms[ g ];
        for ( size_t l=0; l<groom.lods.size(); ++l )
            for ( size_t m=0; m<groom.lods[ l ].groupMeshes.size(); ++m )
                groom.lods[ l ].groupMeshes[ m ] = Remap( map, groom.lods[ l ].groupMeshes[ m ] );
        if ( groom.bindMesh >= 0 )
        {
            groom.bindMesh = Remap( map, groom.bindMesh );
            if ( groom.bindMesh < 0 )
            {
                groom.bindSubMesh = -1;
                for ( size_t q=0; q<groom.groups.size(); ++q )
                {
                    CAssetGroomGroup& group = groom.groups[ q ];
                    group.bindTriangles.clear();
                    group.bindBarycentrics.clear();
                    group.bindJoints.clear();
                    group.bindWeights.clear();
                    group.bindInfluences = 0;
                }
            }
        }
    }
    return removedCount;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsMeshUsed( UInt32 mesh ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( m_nodes[ n ].mesh == (Int32) mesh )
            return true;
        for ( size_t c=0; c<m_nodes[ n ].colliders.size(); ++c )
            if ( m_nodes[ n ].colliders[ c ].meshIndex == (Int32) mesh )
                return true;
    }
    for ( size_t p=0; p<m_particleSystems.size(); ++p )
    {
        if ( m_particleSystems[ p ].renderer.mesh == (Int32) mesh || m_particleSystems[ p ].shape.mesh == (Int32) mesh )
            return true;
        for ( size_t e=0; e<m_particleSystems[ p ].meshParticles.meshes.size(); ++e )
            if ( m_particleSystems[ p ].meshParticles.meshes[ e ].mesh == (Int32) mesh )
                return true;
    }
    for ( size_t b=0; b<m_instanceBatches.size(); ++b )
        if ( m_instanceBatches[ b ].mesh == (Int32) mesh )
            return true;
    for ( size_t c=0; c<m_cloths.size(); ++c )
        if ( m_cloths[ c ].mesh == (Int32) mesh )
            return true;
    for ( size_t g=0; g<m_grooms.size(); ++g )
    {
        if ( m_grooms[ g ].bindMesh == (Int32) mesh )
            return true;
        for ( size_t l=0; l<m_grooms[ g ].lods.size(); ++l )
            for ( size_t m=0; m<m_grooms[ g ].lods[ l ].groupMeshes.size(); ++m )
                if ( m_grooms[ g ].lods[ l ].groupMeshes[ m ] == (Int32) mesh )
                    return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMeshes( void )
{GUCEF_TRACE;

    TUInt32Set unused;
    for ( size_t m=0; m<m_meshes.size(); ++m )
        if ( !IsMeshUsed( (UInt32) m ) )
            unused.insert( (UInt32) m );
    return RemoveMeshes( unused );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveMaterials( const TUInt32Set& materialsToRemove )
{GUCEF_TRACE;

    TIndexMap map( m_materials.size(), -1 );
    TMaterialVector kept;
    for ( size_t i=0; i<m_materials.size(); ++i )
    {
        if ( materialsToRemove.find( (UInt32) i ) != materialsToRemove.end() )
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( m_materials[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( m_materials.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_materials = kept;
    for ( size_t m=0; m<m_meshes.size(); ++m )
        for ( size_t s=0; s<m_meshes[ m ].subMeshes.size(); ++s )
            m_meshes[ m ].subMeshes[ s ].m_materialIndex = Remap( map, m_meshes[ m ].subMeshes[ s ].m_materialIndex );
    m_surfaceTransferSource.RemapMaterials( map );
    for ( size_t p=0; p<m_particleSystems.size(); ++p )
    {
        m_particleSystems[ p ].renderer.material = Remap( map, m_particleSystems[ p ].renderer.material );
        m_particleSystems[ p ].renderer.trailMaterial = Remap( map, m_particleSystems[ p ].renderer.trailMaterial );
        for ( size_t o=0; o<m_particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
            m_particleSystems[ p ].meshParticles.overrideMaterials[ o ] = Remap( map, m_particleSystems[ p ].meshParticles.overrideMaterials[ o ] );
    }
    for ( size_t t=0; t<m_terrains.size(); ++t )
        for ( size_t l=0; l<m_terrains[ t ].layers.size(); ++l )
            m_terrains[ t ].layers[ l ].material = Remap( map, m_terrains[ t ].layers[ l ].material );
    for ( size_t d=0; d<m_decals.size(); ++d )
        m_decals[ d ].material = Remap( map, m_decals[ d ].material );
    for ( size_t g=0; g<m_grooms.size(); ++g )
        for ( size_t q=0; q<m_grooms[ g ].groups.size(); ++q )
            m_grooms[ g ].groups[ q ].material = Remap( map, m_grooms[ g ].groups[ q ].material );
    for ( size_t l=0; l<m_lights.size(); ++l )
        m_lights[ l ].lightFunctionMaterial = Remap( map, m_lights[ l ].lightFunctionMaterial );
    for ( size_t q=0; q<m_sequences.size(); ++q )
        m_sequences[ q ].RemapMaterials( map );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveGrassTypes( const TUInt32Set& grassTypesToRemove )
{GUCEF_TRACE;

    TIndexMap map( m_grassTypes.size(), -1 );
    CAssetGrassType::TGrassTypeVector kept;
    for ( size_t i=0; i<m_grassTypes.size(); ++i )
    {
        if ( grassTypesToRemove.find( (UInt32) i ) != grassTypesToRemove.end() )
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( m_grassTypes[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( m_grassTypes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_grassTypes = kept;
    for ( size_t t=0; t<m_terrains.size(); ++t )
        for ( size_t d=0; d<m_terrains[ t ].details.size(); ++d )
            m_terrains[ t ].details[ d ].grassType = Remap( map, m_terrains[ t ].details[ d ].grassType );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMaterials( void )
{GUCEF_TRACE;

    GUCEF::vector< bool > used( m_materials.size(), false );
    for ( size_t m=0; m<m_meshes.size(); ++m )
        for ( size_t s=0; s<m_meshes[ m ].subMeshes.size(); ++s )
        {
            const Int32 material = m_meshes[ m ].subMeshes[ s ].m_materialIndex;
            if ( material >= 0 && (size_t) material < m_materials.size() )
                used[ material ] = true;
        }
    for ( size_t p=0; p<m_particleSystems.size(); ++p )
    {
        const Int32 refs[ 2 ] = { m_particleSystems[ p ].renderer.material, m_particleSystems[ p ].renderer.trailMaterial };
        for ( UInt32 r=0; r<2; ++r )
            if ( refs[ r ] >= 0 && (size_t) refs[ r ] < m_materials.size() )
                used[ refs[ r ] ] = true;
        for ( size_t o=0; o<m_particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
        {
            const Int32 material = m_particleSystems[ p ].meshParticles.overrideMaterials[ o ];
            if ( material >= 0 && (size_t) material < m_materials.size() )
                used[ material ] = true;
        }
    }
    for ( size_t t=0; t<m_terrains.size(); ++t )
        for ( size_t l=0; l<m_terrains[ t ].layers.size(); ++l )
        {
            const Int32 material = m_terrains[ t ].layers[ l ].material;
            if ( material >= 0 && (size_t) material < m_materials.size() )
                used[ material ] = true;
        }
    for ( size_t d=0; d<m_decals.size(); ++d )
        if ( m_decals[ d ].material >= 0 && (size_t) m_decals[ d ].material < m_materials.size() )
            used[ m_decals[ d ].material ] = true;
    for ( size_t g=0; g<m_grooms.size(); ++g )
        for ( size_t q=0; q<m_grooms[ g ].groups.size(); ++q )
        {
            const Int32 material = m_grooms[ g ].groups[ q ].material;
            if ( material >= 0 && (size_t) material < m_materials.size() )
                used[ material ] = true;
        }
    for ( size_t l=0; l<m_lights.size(); ++l )
        if ( m_lights[ l ].lightFunctionMaterial >= 0 && (size_t) m_lights[ l ].lightFunctionMaterial < m_materials.size() )
            used[ m_lights[ l ].lightFunctionMaterial ] = true;
    TUInt32Set unused;
    for ( size_t i=0; i<m_materials.size(); ++i )
        if ( !used[ i ] )
            unused.insert( (UInt32) i );
    return RemoveMaterials( unused );
}

/*-------------------------------------------------------------------------*/

/** The extensions of a material that name a subsurface profile by index */
static const char* const SubsurfaceProfileExtensions[] = { "GUCEF_materials_shading", "GUCEF_material_graph" };
static const UInt32 SubsurfaceProfileExtensionCount = sizeof( SubsurfaceProfileExtensions ) / sizeof( SubsurfaceProfileExtensions[ 0 ] );

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedSubsurfaceProfiles( void )
{GUCEF_TRACE;

    GUCEF::vector< bool > used( m_subsurfaceProfiles.size(), false );
    for ( size_t m=0; m<m_materials.size(); ++m )
        for ( UInt32 e=0; e<SubsurfaceProfileExtensionCount; ++e )
        {
            const CORE::CDataNode* extension = m_materials[ m ].m_extensions.FindChild( SubsurfaceProfileExtensions[ e ] );
            if ( GUCEF_NULL == extension )
                continue;
            const Int32 profile = extension->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 );
            if ( profile >= 0 && (size_t) profile < used.size() )
                used[ profile ] = true;
        }
    TIndexMap map( m_subsurfaceProfiles.size(), -1 );
    GUCEF::vector< CAssetSubsurfaceProfile > kept;
    for ( size_t i=0; i<m_subsurfaceProfiles.size(); ++i )
        if ( used[ i ] )
        {
            map[ i ] = (Int32) kept.size();
            kept.push_back( m_subsurfaceProfiles[ i ] );
        }
    const UInt32 removedCount = (UInt32) ( m_subsurfaceProfiles.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_subsurfaceProfiles = kept;
    for ( size_t m=0; m<m_materials.size(); ++m )
        for ( UInt32 e=0; e<SubsurfaceProfileExtensionCount; ++e )
        {
            CORE::CDataNode* extension = m_materials[ m ].m_extensions.FindChild( SubsurfaceProfileExtensions[ e ] );
            if ( GUCEF_NULL == extension )
                continue;
            const Int32 profile = extension->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 );
            if ( profile >= 0 )
                extension->SetAttribute( "subsurfaceProfile", Remap( map, profile ) );
        }
    // the graphs that give the profile as the constant of the output diffusionProfile
    for ( size_t g=0; g<m_materialGraphs.size(); ++g )
    {
        GUCEF::map< CORE::CString, Int32 >::const_iterator o = m_materialGraphs[ g ].outputs.find( "diffusionProfile" );
        if ( o == m_materialGraphs[ g ].outputs.end() || (*o).second < 0 || (size_t) (*o).second >= m_materialGraphs[ g ].nodes.size() )
            continue;
        CAssetMaterialGraph::SNode& node = m_materialGraphs[ g ].nodes[ (*o).second ];
        if ( "const" != node.op )
            continue;
        CORE::CDataNode::TVariantVector values;
        if ( node.attributes.GetValuesOfChildByName( "value", values ) && !values.empty() )
        {
            values[ 0 ] = CORE::CVariant( (Float32) Remap( map, (Int32) ( values[ 0 ].AsFloat32( -1.0f ) + 0.5f ) ) );
            node.attributes.DelChild( "value" );
            node.attributes.SetValuesOfChildByName( "value", values );
        }
    }
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedLightProfiles( void )
{GUCEF_TRACE;

    GUCEF::vector< bool > used( m_lightProfiles.size(), false );
    for ( size_t l=0; l<m_lights.size(); ++l )
        if ( m_lights[ l ].lightProfile >= 0 && (size_t) m_lights[ l ].lightProfile < used.size() )
            used[ m_lights[ l ].lightProfile ] = true;
    TIndexMap map( m_lightProfiles.size(), -1 );
    GUCEF::vector< CAssetLightProfile > kept;
    for ( size_t i=0; i<m_lightProfiles.size(); ++i )
        if ( used[ i ] )
        {
            map[ i ] = (Int32) kept.size();
            kept.push_back( m_lightProfiles[ i ] );
        }
    const UInt32 removedCount = (UInt32) ( m_lightProfiles.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_lightProfiles = kept;
    for ( size_t l=0; l<m_lights.size(); ++l )
        m_lights[ l ].lightProfile = Remap( map, m_lights[ l ].lightProfile );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMaterialGraphs( void )
{GUCEF_TRACE;

    CORE::CString::StringSet named;
    for ( size_t m=0; m<m_materials.size(); ++m )
    {
        const CORE::CDataNode* extension = m_materials[ m ].m_extensions.FindChild( "GUCEF_material_graph" );
        if ( GUCEF_NULL != extension )
            named.insert( extension->GetAttributeValueOrChildValueByName( "hash" ).AsString() );
        if ( GUCEF_NULL != extension )
            named.insert( extension->GetAttributeValueOrChildValueByName( "graph" ).AsString() );
    }
    GUCEF::vector< CAssetMaterialGraph > kept;
    for ( size_t g=0; g<m_materialGraphs.size(); ++g )
        if ( named.find( m_materialGraphs[ g ].GetHash() ) != named.end() )
            kept.push_back( m_materialGraphs[ g ] );
    const UInt32 removedCount = (UInt32) ( m_materialGraphs.size() - kept.size() );
    m_materialGraphs = kept;
    return removedCount;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetScene::AddMaterialGraph( const CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    const CORE::CString hash = graph.GetHash();
    for ( size_t g=0; g<m_materialGraphs.size(); ++g )
        if ( m_materialGraphs[ g ].GetHash() == hash )
            return hash;
    m_materialGraphs.push_back( graph );
    return hash;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::SetMaterialGraph( UInt32 material, const CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    if ( material >= m_materials.size() )
        return false;
    const CORE::CString hash = AddMaterialGraph( graph );
    CORE::CDataNode* extension = m_materials[ material ].m_extensions.FindChild( "GUCEF_material_graph" );
    if ( GUCEF_NULL == extension )
        extension = m_materials[ material ].m_extensions.AddChild( "GUCEF_material_graph", GUCEF_DATATYPE_OBJECT );
    extension->SetAttribute( "graph", hash );
    extension->SetAttribute( "hash", hash );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The texture indices of the environment and of the look volumes: the sky texture and the grading lookup tables */
static void
GetEnvironmentTextureSlots( CAssetEnvironment& environment, CAssetLookVolume::TLookVolumeVector& volumes, GUCEF::vector< Int32* >& slots )
{GUCEF_TRACE;

    slots.push_back( &environment.skyTexture );
    slots.push_back( &environment.look.gradingLut );
    slots.push_back( &environment.sky.m_skyLightCubemap );
    for ( size_t v=0; v<volumes.size(); ++v )
        slots.push_back( &volumes[ v ].settings.gradingLut );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedTextures( void )
{GUCEF_TRACE;

    GUCEF::vector< Int32* > environmentSlots;
    GetEnvironmentTextureSlots( m_environment, m_lookVolumes, environmentSlots );
    GUCEF::vector< bool > used( m_textures.size(), false );
    for ( size_t e=0; e<environmentSlots.size(); ++e )
        if ( *environmentSlots[ e ] >= 0 && (size_t) *environmentSlots[ e ] < m_textures.size() )
            used[ *environmentSlots[ e ] ] = true;
    for ( size_t m=0; m<m_materials.size(); ++m )
    {
        GUCEF::vector< const CAssetTextureReference* > m_references;
        m_materials[ m ].GetTextureReferences( m_references );
        for ( size_t r=0; r<m_references.size(); ++r )
            if ( m_references[ r ]->IsUsed() && (size_t) m_references[ r ]->textureIndex < m_textures.size() )
                used[ m_references[ r ]->textureIndex ] = true;
        GUCEF::vector< Int32 > graphTextures;
        m_materials[ m ].GetGraphTextureIndices( graphTextures );
        for ( size_t g=0; g<graphTextures.size(); ++g )
            if ( graphTextures[ g ] >= 0 && (size_t) graphTextures[ g ] < m_textures.size() )
                used[ graphTextures[ g ] ] = true;
    }
    TIndexMap map( m_textures.size(), -1 );
    TTextureVector kept;
    for ( size_t i=0; i<m_textures.size(); ++i )
    {
        if ( !used[ i ] && !m_textures[ i ].IsCube() )    // no material slot takes a cube: it is kept
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( m_textures[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( m_textures.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    m_textures = kept;
    for ( size_t m=0; m<m_materials.size(); ++m )
    {
        GUCEF::vector< CAssetTextureReference* > m_references;
        m_materials[ m ].GetTextureReferences( m_references );
        for ( size_t r=0; r<m_references.size(); ++r )
            if ( m_references[ r ]->IsUsed() )
                m_references[ r ]->textureIndex = Remap( map, m_references[ r ]->textureIndex );
        m_materials[ m ].RemapGraphTextureIndices( map );
    }
    for ( size_t e=0; e<environmentSlots.size(); ++e )
        *environmentSlots[ e ] = Remap( map, *environmentSlots[ e ] );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::ReplaceMaterial( UInt32 from, UInt32 to )
{GUCEF_TRACE;

    for ( size_t m=0; m<m_meshes.size(); ++m )
        for ( size_t s=0; s<m_meshes[ m ].subMeshes.size(); ++s )
            if ( m_meshes[ m ].subMeshes[ s ].m_materialIndex == (Int32) from )
                m_meshes[ m ].subMeshes[ s ].m_materialIndex = (Int32) to;
    m_surfaceTransferSource.ReplaceMaterial( from, to );
    for ( size_t p=0; p<m_particleSystems.size(); ++p )
    {
        if ( m_particleSystems[ p ].renderer.material == (Int32) from )
            m_particleSystems[ p ].renderer.material = (Int32) to;
        if ( m_particleSystems[ p ].renderer.trailMaterial == (Int32) from )
            m_particleSystems[ p ].renderer.trailMaterial = (Int32) to;
        for ( size_t o=0; o<m_particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
            if ( m_particleSystems[ p ].meshParticles.overrideMaterials[ o ] == (Int32) from )
                m_particleSystems[ p ].meshParticles.overrideMaterials[ o ] = (Int32) to;
    }
    for ( size_t t=0; t<m_terrains.size(); ++t )
        for ( size_t l=0; l<m_terrains[ t ].layers.size(); ++l )
            if ( m_terrains[ t ].layers[ l ].material == (Int32) from )
                m_terrains[ t ].layers[ l ].material = (Int32) to;
    for ( size_t d=0; d<m_decals.size(); ++d )
        if ( m_decals[ d ].material == (Int32) from )
            m_decals[ d ].material = (Int32) to;
    for ( size_t g=0; g<m_grooms.size(); ++g )
        for ( size_t q=0; q<m_grooms[ g ].groups.size(); ++q )
            if ( m_grooms[ g ].groups[ q ].material == (Int32) from )
                m_grooms[ g ].groups[ q ].material = (Int32) to;
    for ( size_t l=0; l<m_lights.size(); ++l )
        if ( m_lights[ l ].lightFunctionMaterial == (Int32) from )
            m_lights[ l ].lightFunctionMaterial = (Int32) to;
    for ( size_t q=0; q<m_sequences.size(); ++q )
        for ( size_t t=0; t<m_sequences[ q ].m_materials.size(); ++t )
            if ( m_sequences[ q ].m_materials[ t ].material == (Int32) from )
                m_sequences[ q ].m_materials[ t ].material = (Int32) to;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetTriangleCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t m=0; m<m_meshes.size(); ++m )
        count += m_meshes[ m ].GetTriangleCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetVertexCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t m=0; m<m_meshes.size(); ++m )
        count += m_meshes[ m ].GetVertexCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetActiveHiddenFaceMask( void ) const
{GUCEF_TRACE;

    return CAssetHiddenFaceSet::GetActiveMask( m_hiddenFaceSets );
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsHiddenByActiveSet( const CAssetSubMesh& subMesh ) const
{GUCEF_TRACE;

    return 0 != ( subMesh.m_hiddenBy & GetActiveHiddenFaceMask() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
