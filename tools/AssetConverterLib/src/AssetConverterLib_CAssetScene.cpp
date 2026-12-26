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
        const UInt32 influences = subMesh.influencesPerVertex;
        if ( 0 == influences || subMesh.joints.size() != subMesh.weights.size() )
            continue;
        const size_t vertexCount = subMesh.joints.size() / influences;
        for ( size_t v=0; v<vertexCount; ++v )
        {
            bool lost = false;
            Float32 sum = 0.0f;
            for ( UInt32 k=0; k<influences; ++k )
            {
                const size_t at = v * influences + k;
                const Int32 joint = Remap( jointMap, (Int32) subMesh.joints[ at ] );
                if ( joint < 0 )
                {
                    if ( subMesh.weights[ at ] > 0.0f )
                        lost = true;
                    subMesh.joints[ at ] = 0;
                    subMesh.weights[ at ] = 0.0f;
                }
                else
                {
                    subMesh.joints[ at ] = (UInt32) joint;
                }
                sum += subMesh.weights[ at ];
            }
            if ( lost && sum > 0.0f )
            {
                for ( UInt32 k=0; k<influences; ++k )
                    subMesh.weights[ v * influences + k ] /= sum;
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
    : name()
    , provenance()
    , coordinateSystem( MATH::CCoordinateSystem::GucefDefault() )
    , normalMapConvention( NORMALMAPCONVENTION_OPENGL )
    , nodes()
    , rootNodes()
    , meshes()
    , skins()
    , animations()
    , materials()
    , textures()
    , lights()
    , cameras()
    , sequences()
    , lodGroups()
    , prefabs()
    , particleSystems()
    , terrains()
    , sockets()
    , animationGraphs()
    , audioEffects()
    , soundEmitters()
    , foliageTypes()
    , grassTypes()
    , instanceBatches()
    , environment()
    , hiddenFaceSets()
    , dataObjects()
    , decals()
    , physicalMaterials()
    , subsurfaceProfiles()
    , lightProfiles()
    , parameterCollections()
    , curves()
    , materialGraphs()
    , lookVolumes()
    , runtimeVirtualTextureVolumes()
    , rigDocuments()
    , cloths()
    , grooms()
    , rigLogics()
    , bakedLighting()
    , dependencies()
    , references()
    , settings( "settings", GUCEF_DATATYPE_OBJECT )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
    , normalisation( "normalisation", GUCEF_DATATYPE_OBJECT )
    , surfaceTransferSource()
    , rig( "rig", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::AddNode( const CORE::CString& nodeName, Int32 parentNode )
{GUCEF_TRACE;

    const UInt32 index = (UInt32) nodes.size();
    CAssetNode node;
    node.name = nodeName;
    if ( parentNode >= 0 && (size_t) parentNode < nodes.size() )
    {
        node.parent = parentNode;
        nodes.push_back( node );
        nodes[ parentNode ].children.push_back( index );
    }
    else
    {
        nodes.push_back( node );
        rootNodes.push_back( index );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetScene::FindNode( const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].name == nodeName )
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
    while ( current >= 0 && (size_t) current < nodes.size() && guard <= nodes.size() )
    {
        world = nodes[ current ].transform.ToMatrix() * world;
        current = nodes[ current ].parent;
        ++guard;
    }
    return world;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::AddDependency( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    for ( size_t i=0; i<dependencies.size(); ++i )
        if ( dependencies[ i ] == vfsPath )
            return;
    dependencies.push_back( vfsPath );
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
    for ( size_t i=0; i<references.size(); ++i )
        if ( references[ i ] == reference )
            return;
    references.push_back( reference );
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::AddUnresolvedReference( const CORE::CString& kind, const CORE::CString& via, bool optional )
{GUCEF_TRACE;

    if ( via.IsNULLOrEmpty() )
        return;
    const CAssetReference reference( kind, CORE::CString::Empty, via, optional );
    for ( size_t i=0; i<references.size(); ++i )
        if ( references[ i ] == reference )
            return;
    references.push_back( reference );
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::MergeDependenciesOf( const CAssetScene& nested )
{GUCEF_TRACE;

    for ( size_t d=0; d<nested.dependencies.size(); ++d )
        AddDependency( nested.dependencies[ d ] );
    for ( size_t r=0; r<nested.references.size(); ++r )
    {
        const CAssetReference& reference = nested.references[ r ];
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

    for ( size_t s=0; s<skins.size(); ++s )
    {
        if ( skins[ s ].skeletonRoot == (Int32) node )
            return true;
        for ( size_t j=0; j<skins[ s ].joints.size(); ++j )
            if ( skins[ s ].joints[ j ] == node )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsAnimationTarget( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<animations.size(); ++a )
        for ( size_t c=0; c<animations[ a ].channels.size(); ++c )
            if ( animations[ a ].channels[ c ].targetNode == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsLodLevel( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<lodGroups.size(); ++g )
        for ( size_t l=0; l<lodGroups[ g ].levels.size(); ++l )
            if ( lodGroups[ g ].levels[ l ].node == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsPrefabNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t p=0; p<prefabs.size(); ++p )
    {
        if ( prefabs[ p ].rootNode == node )
            return true;
        for ( size_t i=0; i<prefabs[ p ].instances.size(); ++i )
            if ( prefabs[ p ].instances[ i ].node == node )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsInstanceBatchNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<instanceBatches.size(); ++b )
        if ( instanceBatches[ b ].node == node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsGroomNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<grooms.size(); ++g )
        if ( grooms[ g ].node == (Int32) node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsClothColliderNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<cloths.size(); ++c )
        for ( size_t n=0; n<cloths[ c ].colliderNodes.size(); ++n )
            if ( cloths[ c ].colliderNodes[ n ] == node )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsBakedLightingNode( UInt32 node ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<bakedLighting.bindings.size(); ++b )
        if ( bakedLighting.bindings[ b ].node == (Int32) node )
            return true;
    for ( size_t r=0; r<bakedLighting.reflectionProbes.size(); ++r )
        if ( bakedLighting.reflectionProbes[ r ].node == (Int32) node )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsInSubtree( UInt32 node, UInt32 ancestor ) const
{GUCEF_TRACE;

    Int32 current = (Int32) node;
    UInt32 guard = 0;
    while ( current >= 0 && (size_t) current < nodes.size() && guard <= nodes.size() )
    {
        if ( (UInt32) current == ancestor )
            return true;
        current = nodes[ current ].parent;
        ++guard;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::CloneSubtree( UInt32 root, Int32 newParent, UInt32& newRoot )
{GUCEF_TRACE;

    if ( (size_t) root >= nodes.size() )
        return false;
    if ( newParent >= 0 && (size_t) newParent >= nodes.size() )
        return false;

    // the subtree in the order of a depth first walk, the root first
    TUInt32Vector order;
    TUInt32Vector pending;
    pending.push_back( root );
    while ( !pending.empty() )
    {
        const UInt32 current = pending.back();
        pending.pop_back();
        if ( order.size() >= nodes.size() )
            return false;
        order.push_back( current );
        const TUInt32Vector& children = nodes[ current ].children;
        for ( size_t c=children.size(); c>0; --c )
            pending.push_back( children[ c-1 ] );
    }

    TIndexMap map( nodes.size(), -1 );
    const UInt32 base = (UInt32) nodes.size();
    for ( size_t i=0; i<order.size(); ++i )
    {
        if ( nodes[ order[ i ] ].skin >= 0 )
            return false;
        map[ order[ i ] ] = (Int32) ( base + i );
    }

    TNodeVector copies;
    copies.reserve( order.size() );
    for ( size_t i=0; i<order.size(); ++i )
    {
        CAssetNode copy = nodes[ order[ i ] ];
        copy.parent = 0 == i ? newParent : Remap( map, copy.parent );
        RemapList( map, copy.children );
        copies.push_back( copy );
    }

    // a LOD group with a level in the subtree is copied; the levels in the subtree follow the copied nodes
    TIndexMap groupMap( lodGroups.size(), -1 );
    const size_t groupCount = lodGroups.size();
    for ( size_t g=0; g<groupCount; ++g )
    {
        bool inSubtree = false;
        for ( size_t l=0; l<lodGroups[ g ].levels.size(); ++l )
            if ( Remap( map, (Int32) lodGroups[ g ].levels[ l ].node ) >= 0 )
                inSubtree = true;
        if ( !inSubtree )
            continue;
        CAssetLodGroup group = lodGroups[ g ];
        for ( size_t l=0; l<group.levels.size(); ++l )
        {
            const Int32 index = Remap( map, (Int32) group.levels[ l ].node );
            if ( index >= 0 )
                group.levels[ l ].node = (UInt32) index;
        }
        groupMap[ g ] = (Int32) lodGroups.size();
        lodGroups.push_back( group );
    }
    for ( size_t i=0; i<copies.size(); ++i )
        if ( copies[ i ].lodGroup >= 0 && (size_t) copies[ i ].lodGroup < groupMap.size() && groupMap[ copies[ i ].lodGroup ] >= 0 )
            copies[ i ].lodGroup = groupMap[ copies[ i ].lodGroup ];

    // the overrides of the prefab instances in the subtree go with the copies
    for ( size_t p=0; p<prefabs.size(); ++p )
    {
        const size_t instanceCount = prefabs[ p ].instances.size();
        for ( size_t i=0; i<instanceCount; ++i )
        {
            const Int32 node = Remap( map, (Int32) prefabs[ p ].instances[ i ].node );
            if ( node < 0 )
                continue;
            CAssetPrefabInstance instance = prefabs[ p ].instances[ i ];
            instance.node = (UInt32) node;
            prefabs[ p ].instances.push_back( instance );
        }
    }

    for ( size_t i=0; i<copies.size(); ++i )
        nodes.push_back( copies[ i ] );
    if ( newParent >= 0 )
        nodes[ newParent ].children.push_back( base );
    else
        rootNodes.push_back( base );
    newRoot = base;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::SetParent( UInt32 node, Int32 newParent )
{GUCEF_TRACE;

    if ( (size_t) node >= nodes.size() )
        return;
    if ( newParent >= 0 && ( (size_t) newParent >= nodes.size() || IsInSubtree( (UInt32) newParent, node ) ) )
        return;

    const Int32 oldParent = nodes[ node ].parent;
    TUInt32Vector& oldList = oldParent >= 0 && (size_t) oldParent < nodes.size() ? nodes[ oldParent ].children : rootNodes;
    for ( size_t i=0; i<oldList.size(); ++i )
    {
        if ( oldList[ i ] == node )
        {
            oldList.erase( oldList.begin() + i );
            break;
        }
    }
    nodes[ node ].parent = newParent;
    if ( newParent >= 0 )
        nodes[ newParent ].children.push_back( node );
    else
        rootNodes.push_back( node );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveNodes( const TUInt32Set& nodesToRemove )
{GUCEF_TRACE;

    if ( nodesToRemove.empty() )
        return 0;

    // the nodes to remove with everything below them
    GUCEF::vector< bool > removed( nodes.size(), false );
    for ( size_t n=0; n<nodes.size(); ++n )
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

    TIndexMap map( nodes.size(), -1 );
    TNodeVector kept;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        if ( removed[ n ] )
            continue;
        map[ n ] = (Int32) kept.size();
        kept.push_back( nodes[ n ] );
    }
    const UInt32 removedCount = (UInt32) ( nodes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;

    for ( size_t n=0; n<kept.size(); ++n )
    {
        kept[ n ].parent = Remap( map, kept[ n ].parent );
        RemapList( map, kept[ n ].children );
    }
    nodes = kept;
    RemapList( map, rootNodes );

    GUCEF::vector< TIndexMap > jointMaps( skins.size() );
    GUCEF::vector< bool > jointsRemoved( skins.size(), false );
    for ( size_t s=0; s<skins.size(); ++s )
    {
        // the joints keep their order; a removed joint leaves the skin together with its bind matrix
        CAssetSkin& skin = skins[ s ];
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
    GUCEF::vector< bool > meshDone( meshes.size(), false );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const Int32 meshIndex = nodes[ n ].mesh;
        const Int32 skinIndex = nodes[ n ].skin;
        if ( meshIndex < 0 || (size_t) meshIndex >= meshes.size() || skinIndex < 0 || (size_t) skinIndex >= skins.size() )
            continue;
        if ( meshDone[ meshIndex ] || !jointsRemoved[ skinIndex ] )
            continue;
        meshDone[ meshIndex ] = true;
        const TIndexMap& jointMap = jointMaps[ skinIndex ];
        RemapMeshJoints( jointMap, meshes[ meshIndex ] );
        CAssetMesh* source = surfaceTransferSource.FindMesh( (UInt32) meshIndex );
        if ( GUCEF_NULL != source )
            RemapMeshJoints( jointMap, *source );
    }

    for ( size_t a=0; a<animations.size(); ++a )
    {
        CAssetAnimation::TChannelVector channels;
        for ( size_t c=0; c<animations[ a ].channels.size(); ++c )
        {
            const Int32 index = Remap( map, (Int32) animations[ a ].channels[ c ].targetNode );
            if ( index < 0 )
                continue;
            channels.push_back( animations[ a ].channels[ c ] );
            channels.back().targetNode = (UInt32) index;
        }
        animations[ a ].channels = channels;
    }

    for ( size_t g=0; g<lodGroups.size(); ++g )
    {
        CAssetLodGroup::TLevelVector levels;
        for ( size_t l=0; l<lodGroups[ g ].levels.size(); ++l )
        {
            const Int32 index = Remap( map, (Int32) lodGroups[ g ].levels[ l ].node );
            if ( index < 0 )
                continue;
            levels.push_back( lodGroups[ g ].levels[ l ] );
            levels.back().node = (UInt32) index;
        }
        lodGroups[ g ].levels = levels;
    }

    TPrefabVector prefabsKept;
    for ( size_t p=0; p<prefabs.size(); ++p )
    {
        const Int32 root = Remap( map, (Int32) prefabs[ p ].rootNode );
        if ( root < 0 )
            continue;
        CAssetPrefab prefab = prefabs[ p ];
        prefab.rootNode = (UInt32) root;
        prefab.instances.clear();
        for ( size_t i=0; i<prefabs[ p ].instances.size(); ++i )
        {
            const Int32 node = Remap( map, (Int32) prefabs[ p ].instances[ i ].node );
            if ( node < 0 )
                continue;
            prefab.instances.push_back( prefabs[ p ].instances[ i ] );
            prefab.instances.back().node = (UInt32) node;
        }
        prefabsKept.push_back( prefab );
    }
    prefabs = prefabsKept;

    // an instance batch of a removed node goes with it; the others follow the node indices
    CAssetInstanceBatch::TInstanceBatchVector batchesKept;
    TIndexMap batchMap( instanceBatches.size(), -1 );
    for ( size_t b=0; b<instanceBatches.size(); ++b )
    {
        const Int32 node = Remap( map, (Int32) instanceBatches[ b ].node );
        if ( node < 0 )
            continue;
        batchMap[ b ] = (Int32) batchesKept.size();
        batchesKept.push_back( instanceBatches[ b ] );
        batchesKept.back().node = (UInt32) node;
    }
    instanceBatches = batchesKept;

    // the baked lighting of a removed node or instance batch goes with it; the others follow the indices
    {
        CAssetLightmapBinding::TLightmapBindingVector bindingsKept;
        for ( size_t b=0; b<bakedLighting.bindings.size(); ++b )
        {
            CAssetLightmapBinding binding = bakedLighting.bindings[ b ];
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
        bakedLighting.bindings = bindingsKept;
        CAssetReflectionProbe::TReflectionProbeVector probesKept;
        for ( size_t r=0; r<bakedLighting.reflectionProbes.size(); ++r )
        {
            const Int32 node = Remap( map, bakedLighting.reflectionProbes[ r ].node );
            if ( node < 0 )
                continue;
            probesKept.push_back( bakedLighting.reflectionProbes[ r ] );
            probesKept.back().node = node;
        }
        bakedLighting.reflectionProbes = probesKept;
    }

    // a look volume of a removed node goes with it; the others follow the node indices
    CAssetLookVolume::TLookVolumeVector volumesKept;
    for ( size_t v=0; v<lookVolumes.size(); ++v )
    {
        const Int32 node = Remap( map, lookVolumes[ v ].node );
        if ( node < 0 )
            continue;
        volumesKept.push_back( lookVolumes[ v ] );
        volumesKept.back().node = node;
    }
    lookVolumes = volumesKept;

    // a runtime virtual texture volume of a removed node goes with it; one whose terrain node is removed has no terrain
    CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector rvtKept;
    for ( size_t v=0; v<runtimeVirtualTextureVolumes.size(); ++v )
    {
        const Int32 node = Remap( map, runtimeVirtualTextureVolumes[ v ].node );
        if ( node < 0 )
            continue;
        rvtKept.push_back( runtimeVirtualTextureVolumes[ v ] );
        rvtKept.back().node = node;
        rvtKept.back().terrainNode = Remap( map, runtimeVirtualTextureVolumes[ v ].terrainNode );
    }
    runtimeVirtualTextureVolumes = rvtKept;

    // cloths: the collider nodes follow the node indices (those of removed nodes go), the joints of the simulation
    // skinning follow the joints of the skin
    for ( size_t c=0; c<cloths.size(); ++c )
    {
        RemapList( map, cloths[ c ].colliderNodes );
        const Int32 skinIndex = cloths[ c ].skin;
        if ( skinIndex >= 0 && (size_t) skinIndex < skins.size() )
            cloths[ c ].RemapJoints( jointMaps[ skinIndex ] );
    }

    // a groom of a removed node goes with it; the others follow the node indices and the joints of their skin
    CAssetGroom::TGroomVector groomsKept;
    for ( size_t g=0; g<grooms.size(); ++g )
    {
        CAssetGroom groom = grooms[ g ];
        if ( groom.node >= 0 )
        {
            groom.node = Remap( map, groom.node );
            if ( groom.node < 0 )
                continue;
        }
        if ( groom.skin >= 0 && (size_t) groom.skin < skins.size() )
            for ( size_t q=0; q<groom.groups.size(); ++q )
                groom.groups[ q ].RemapJoints( jointMaps[ groom.skin ] );
        groomsKept.push_back( groom );
    }
    grooms = groomsKept;

    // the joints of the outputs of a rig follow the joints of the skin
    for ( size_t r=0; r<rigLogics.size(); ++r )
    {
        const Int32 skinIndex = rigLogics[ r ].skin;
        if ( skinIndex >= 0 && (size_t) skinIndex < skins.size() )
            rigLogics[ r ].RemapJoints( jointMaps[ skinIndex ] );
    }

    // a socket of a removed node goes with it; the others follow the node indices
    CAssetSocket::TSocketVector socketsKept;
    for ( size_t s=0; s<sockets.size(); ++s )
    {
        const Int32 node = Remap( map, (Int32) sockets[ s ].node );
        if ( node < 0 )
            continue;
        socketsKept.push_back( sockets[ s ] );
        socketsKept.back().node = (UInt32) node;
    }
    sockets = socketsKept;

    // a sound emitter of a removed node goes with it; the others follow the node indices
    CAssetSoundEmitter::TSoundEmitterVector emittersKept;
    for ( size_t e=0; e<soundEmitters.size(); ++e )
    {
        CAssetSoundEmitter emitter = soundEmitters[ e ];
        if ( emitter.node >= 0 )
        {
            emitter.node = Remap( map, emitter.node );
            if ( emitter.node < 0 )
                continue;
        }
        emittersKept.push_back( emitter );
    }
    soundEmitters = emittersKept;

    // the tracks of a sequence follow the node indices; those of removed nodes go
    for ( size_t q=0; q<sequences.size(); ++q )
        sequences[ q ].RemapNodes( map );

    // the sun of the environment follows the node indices
    if ( environment.sunNode >= 0 )
        environment.sunNode = Remap( map, environment.sunNode );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveMeshes( const TUInt32Set& meshesToRemove )
{GUCEF_TRACE;

    TIndexMap map( meshes.size(), -1 );
    TMeshVector kept;
    for ( size_t m=0; m<meshes.size(); ++m )
    {
        if ( meshesToRemove.find( (UInt32) m ) != meshesToRemove.end() )
            continue;
        map[ m ] = (Int32) kept.size();
        kept.push_back( meshes[ m ] );
    }
    const UInt32 removedCount = (UInt32) ( meshes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    meshes = kept;
    surfaceTransferSource.RemapMeshes( map );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        nodes[ n ].mesh = Remap( map, nodes[ n ].mesh );
        for ( size_t c=0; c<nodes[ n ].colliders.size(); ++c )
            nodes[ n ].colliders[ c ].meshIndex = Remap( map, nodes[ n ].colliders[ c ].meshIndex );
    }
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        particleSystems[ p ].renderer.mesh = Remap( map, particleSystems[ p ].renderer.mesh );
        particleSystems[ p ].shape.mesh = Remap( map, particleSystems[ p ].shape.mesh );
        for ( size_t e=0; e<particleSystems[ p ].meshParticles.meshes.size(); ++e )
            particleSystems[ p ].meshParticles.meshes[ e ].mesh = Remap( map, particleSystems[ p ].meshParticles.meshes[ e ].mesh );
    }
    for ( size_t b=0; b<instanceBatches.size(); ++b )
        instanceBatches[ b ].mesh = Remap( map, instanceBatches[ b ].mesh );

    // a cloth of a removed mesh goes with it
    CAssetCloth::TClothVector clothsKept;
    for ( size_t c=0; c<cloths.size(); ++c )
    {
        if ( cloths[ c ].mesh < 0 )
        {
            clothsKept.push_back( cloths[ c ] );
            continue;
        }
        const Int32 index = Remap( map, cloths[ c ].mesh );
        if ( index < 0 )
            continue;
        clothsKept.push_back( cloths[ c ] );
        clothsKept.back().mesh = index;
    }
    cloths = clothsKept;

    // a groom keeps its strands: the cards and helmet meshes follow, a removed one is none, and a binding to a removed mesh is dropped
    for ( size_t g=0; g<grooms.size(); ++g )
    {
        CAssetGroom& groom = grooms[ g ];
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

    for ( size_t n=0; n<nodes.size(); ++n )
    {
        if ( nodes[ n ].mesh == (Int32) mesh )
            return true;
        for ( size_t c=0; c<nodes[ n ].colliders.size(); ++c )
            if ( nodes[ n ].colliders[ c ].meshIndex == (Int32) mesh )
                return true;
    }
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        if ( particleSystems[ p ].renderer.mesh == (Int32) mesh || particleSystems[ p ].shape.mesh == (Int32) mesh )
            return true;
        for ( size_t e=0; e<particleSystems[ p ].meshParticles.meshes.size(); ++e )
            if ( particleSystems[ p ].meshParticles.meshes[ e ].mesh == (Int32) mesh )
                return true;
    }
    for ( size_t b=0; b<instanceBatches.size(); ++b )
        if ( instanceBatches[ b ].mesh == (Int32) mesh )
            return true;
    for ( size_t c=0; c<cloths.size(); ++c )
        if ( cloths[ c ].mesh == (Int32) mesh )
            return true;
    for ( size_t g=0; g<grooms.size(); ++g )
    {
        if ( grooms[ g ].bindMesh == (Int32) mesh )
            return true;
        for ( size_t l=0; l<grooms[ g ].lods.size(); ++l )
            for ( size_t m=0; m<grooms[ g ].lods[ l ].groupMeshes.size(); ++m )
                if ( grooms[ g ].lods[ l ].groupMeshes[ m ] == (Int32) mesh )
                    return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMeshes( void )
{GUCEF_TRACE;

    TUInt32Set unused;
    for ( size_t m=0; m<meshes.size(); ++m )
        if ( !IsMeshUsed( (UInt32) m ) )
            unused.insert( (UInt32) m );
    return RemoveMeshes( unused );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveMaterials( const TUInt32Set& materialsToRemove )
{GUCEF_TRACE;

    TIndexMap map( materials.size(), -1 );
    TMaterialVector kept;
    for ( size_t i=0; i<materials.size(); ++i )
    {
        if ( materialsToRemove.find( (UInt32) i ) != materialsToRemove.end() )
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( materials[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( materials.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    materials = kept;
    for ( size_t m=0; m<meshes.size(); ++m )
        for ( size_t s=0; s<meshes[ m ].subMeshes.size(); ++s )
            meshes[ m ].subMeshes[ s ].materialIndex = Remap( map, meshes[ m ].subMeshes[ s ].materialIndex );
    surfaceTransferSource.RemapMaterials( map );
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        particleSystems[ p ].renderer.material = Remap( map, particleSystems[ p ].renderer.material );
        particleSystems[ p ].renderer.trailMaterial = Remap( map, particleSystems[ p ].renderer.trailMaterial );
        for ( size_t o=0; o<particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
            particleSystems[ p ].meshParticles.overrideMaterials[ o ] = Remap( map, particleSystems[ p ].meshParticles.overrideMaterials[ o ] );
    }
    for ( size_t t=0; t<terrains.size(); ++t )
        for ( size_t l=0; l<terrains[ t ].layers.size(); ++l )
            terrains[ t ].layers[ l ].material = Remap( map, terrains[ t ].layers[ l ].material );
    for ( size_t d=0; d<decals.size(); ++d )
        decals[ d ].material = Remap( map, decals[ d ].material );
    for ( size_t g=0; g<grooms.size(); ++g )
        for ( size_t q=0; q<grooms[ g ].groups.size(); ++q )
            grooms[ g ].groups[ q ].material = Remap( map, grooms[ g ].groups[ q ].material );
    for ( size_t l=0; l<lights.size(); ++l )
        lights[ l ].lightFunctionMaterial = Remap( map, lights[ l ].lightFunctionMaterial );
    for ( size_t q=0; q<sequences.size(); ++q )
        sequences[ q ].RemapMaterials( map );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveGrassTypes( const TUInt32Set& grassTypesToRemove )
{GUCEF_TRACE;

    TIndexMap map( grassTypes.size(), -1 );
    CAssetGrassType::TGrassTypeVector kept;
    for ( size_t i=0; i<grassTypes.size(); ++i )
    {
        if ( grassTypesToRemove.find( (UInt32) i ) != grassTypesToRemove.end() )
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( grassTypes[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( grassTypes.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    grassTypes = kept;
    for ( size_t t=0; t<terrains.size(); ++t )
        for ( size_t d=0; d<terrains[ t ].details.size(); ++d )
            terrains[ t ].details[ d ].grassType = Remap( map, terrains[ t ].details[ d ].grassType );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMaterials( void )
{GUCEF_TRACE;

    GUCEF::vector< bool > used( materials.size(), false );
    for ( size_t m=0; m<meshes.size(); ++m )
        for ( size_t s=0; s<meshes[ m ].subMeshes.size(); ++s )
        {
            const Int32 material = meshes[ m ].subMeshes[ s ].materialIndex;
            if ( material >= 0 && (size_t) material < materials.size() )
                used[ material ] = true;
        }
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        const Int32 refs[ 2 ] = { particleSystems[ p ].renderer.material, particleSystems[ p ].renderer.trailMaterial };
        for ( UInt32 r=0; r<2; ++r )
            if ( refs[ r ] >= 0 && (size_t) refs[ r ] < materials.size() )
                used[ refs[ r ] ] = true;
        for ( size_t o=0; o<particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
        {
            const Int32 material = particleSystems[ p ].meshParticles.overrideMaterials[ o ];
            if ( material >= 0 && (size_t) material < materials.size() )
                used[ material ] = true;
        }
    }
    for ( size_t t=0; t<terrains.size(); ++t )
        for ( size_t l=0; l<terrains[ t ].layers.size(); ++l )
        {
            const Int32 material = terrains[ t ].layers[ l ].material;
            if ( material >= 0 && (size_t) material < materials.size() )
                used[ material ] = true;
        }
    for ( size_t d=0; d<decals.size(); ++d )
        if ( decals[ d ].material >= 0 && (size_t) decals[ d ].material < materials.size() )
            used[ decals[ d ].material ] = true;
    for ( size_t g=0; g<grooms.size(); ++g )
        for ( size_t q=0; q<grooms[ g ].groups.size(); ++q )
        {
            const Int32 material = grooms[ g ].groups[ q ].material;
            if ( material >= 0 && (size_t) material < materials.size() )
                used[ material ] = true;
        }
    for ( size_t l=0; l<lights.size(); ++l )
        if ( lights[ l ].lightFunctionMaterial >= 0 && (size_t) lights[ l ].lightFunctionMaterial < materials.size() )
            used[ lights[ l ].lightFunctionMaterial ] = true;
    TUInt32Set unused;
    for ( size_t i=0; i<materials.size(); ++i )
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

    GUCEF::vector< bool > used( subsurfaceProfiles.size(), false );
    for ( size_t m=0; m<materials.size(); ++m )
        for ( UInt32 e=0; e<SubsurfaceProfileExtensionCount; ++e )
        {
            const CORE::CDataNode* extension = materials[ m ].extensions.FindChild( SubsurfaceProfileExtensions[ e ] );
            if ( GUCEF_NULL == extension )
                continue;
            const Int32 profile = extension->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 );
            if ( profile >= 0 && (size_t) profile < used.size() )
                used[ profile ] = true;
        }
    TIndexMap map( subsurfaceProfiles.size(), -1 );
    GUCEF::vector< CAssetSubsurfaceProfile > kept;
    for ( size_t i=0; i<subsurfaceProfiles.size(); ++i )
        if ( used[ i ] )
        {
            map[ i ] = (Int32) kept.size();
            kept.push_back( subsurfaceProfiles[ i ] );
        }
    const UInt32 removedCount = (UInt32) ( subsurfaceProfiles.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    subsurfaceProfiles = kept;
    for ( size_t m=0; m<materials.size(); ++m )
        for ( UInt32 e=0; e<SubsurfaceProfileExtensionCount; ++e )
        {
            CORE::CDataNode* extension = materials[ m ].extensions.FindChild( SubsurfaceProfileExtensions[ e ] );
            if ( GUCEF_NULL == extension )
                continue;
            const Int32 profile = extension->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 );
            if ( profile >= 0 )
                extension->SetAttribute( "subsurfaceProfile", Remap( map, profile ) );
        }
    // the graphs that give the profile as the constant of the output diffusionProfile
    for ( size_t g=0; g<materialGraphs.size(); ++g )
    {
        GUCEF::map< CORE::CString, Int32 >::const_iterator o = materialGraphs[ g ].outputs.find( "diffusionProfile" );
        if ( o == materialGraphs[ g ].outputs.end() || (*o).second < 0 || (size_t) (*o).second >= materialGraphs[ g ].nodes.size() )
            continue;
        CAssetMaterialGraph::SNode& node = materialGraphs[ g ].nodes[ (*o).second ];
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

    GUCEF::vector< bool > used( lightProfiles.size(), false );
    for ( size_t l=0; l<lights.size(); ++l )
        if ( lights[ l ].lightProfile >= 0 && (size_t) lights[ l ].lightProfile < used.size() )
            used[ lights[ l ].lightProfile ] = true;
    TIndexMap map( lightProfiles.size(), -1 );
    GUCEF::vector< CAssetLightProfile > kept;
    for ( size_t i=0; i<lightProfiles.size(); ++i )
        if ( used[ i ] )
        {
            map[ i ] = (Int32) kept.size();
            kept.push_back( lightProfiles[ i ] );
        }
    const UInt32 removedCount = (UInt32) ( lightProfiles.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    lightProfiles = kept;
    for ( size_t l=0; l<lights.size(); ++l )
        lights[ l ].lightProfile = Remap( map, lights[ l ].lightProfile );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedMaterialGraphs( void )
{GUCEF_TRACE;

    CORE::CString::StringSet named;
    for ( size_t m=0; m<materials.size(); ++m )
    {
        const CORE::CDataNode* extension = materials[ m ].extensions.FindChild( "GUCEF_material_graph" );
        if ( GUCEF_NULL != extension )
            named.insert( extension->GetAttributeValueOrChildValueByName( "hash" ).AsString() );
        if ( GUCEF_NULL != extension )
            named.insert( extension->GetAttributeValueOrChildValueByName( "graph" ).AsString() );
    }
    GUCEF::vector< CAssetMaterialGraph > kept;
    for ( size_t g=0; g<materialGraphs.size(); ++g )
        if ( named.find( materialGraphs[ g ].GetHash() ) != named.end() )
            kept.push_back( materialGraphs[ g ] );
    const UInt32 removedCount = (UInt32) ( materialGraphs.size() - kept.size() );
    materialGraphs = kept;
    return removedCount;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetScene::AddMaterialGraph( const CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    const CORE::CString hash = graph.GetHash();
    for ( size_t g=0; g<materialGraphs.size(); ++g )
        if ( materialGraphs[ g ].GetHash() == hash )
            return hash;
    materialGraphs.push_back( graph );
    return hash;
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::SetMaterialGraph( UInt32 material, const CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    if ( material >= materials.size() )
        return false;
    const CORE::CString hash = AddMaterialGraph( graph );
    CORE::CDataNode* extension = materials[ material ].extensions.FindChild( "GUCEF_material_graph" );
    if ( GUCEF_NULL == extension )
        extension = materials[ material ].extensions.AddChild( "GUCEF_material_graph", GUCEF_DATATYPE_OBJECT );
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
    slots.push_back( &environment.sky.skyLightCubemap );
    for ( size_t v=0; v<volumes.size(); ++v )
        slots.push_back( &volumes[ v ].settings.gradingLut );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::RemoveUnusedTextures( void )
{GUCEF_TRACE;

    GUCEF::vector< Int32* > environmentSlots;
    GetEnvironmentTextureSlots( environment, lookVolumes, environmentSlots );
    GUCEF::vector< bool > used( textures.size(), false );
    for ( size_t e=0; e<environmentSlots.size(); ++e )
        if ( *environmentSlots[ e ] >= 0 && (size_t) *environmentSlots[ e ] < textures.size() )
            used[ *environmentSlots[ e ] ] = true;
    for ( size_t m=0; m<materials.size(); ++m )
    {
        GUCEF::vector< const CAssetTextureReference* > references;
        materials[ m ].GetTextureReferences( references );
        for ( size_t r=0; r<references.size(); ++r )
            if ( references[ r ]->IsUsed() && (size_t) references[ r ]->textureIndex < textures.size() )
                used[ references[ r ]->textureIndex ] = true;
        GUCEF::vector< Int32 > graphTextures;
        materials[ m ].GetGraphTextureIndices( graphTextures );
        for ( size_t g=0; g<graphTextures.size(); ++g )
            if ( graphTextures[ g ] >= 0 && (size_t) graphTextures[ g ] < textures.size() )
                used[ graphTextures[ g ] ] = true;
    }
    TIndexMap map( textures.size(), -1 );
    TTextureVector kept;
    for ( size_t i=0; i<textures.size(); ++i )
    {
        if ( !used[ i ] && !textures[ i ].IsCube() )    // no material slot takes a cube: it is kept
            continue;
        map[ i ] = (Int32) kept.size();
        kept.push_back( textures[ i ] );
    }
    const UInt32 removedCount = (UInt32) ( textures.size() - kept.size() );
    if ( 0 == removedCount )
        return 0;
    textures = kept;
    for ( size_t m=0; m<materials.size(); ++m )
    {
        GUCEF::vector< CAssetTextureReference* > references;
        materials[ m ].GetTextureReferences( references );
        for ( size_t r=0; r<references.size(); ++r )
            if ( references[ r ]->IsUsed() )
                references[ r ]->textureIndex = Remap( map, references[ r ]->textureIndex );
        materials[ m ].RemapGraphTextureIndices( map );
    }
    for ( size_t e=0; e<environmentSlots.size(); ++e )
        *environmentSlots[ e ] = Remap( map, *environmentSlots[ e ] );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

void
CAssetScene::ReplaceMaterial( UInt32 from, UInt32 to )
{GUCEF_TRACE;

    for ( size_t m=0; m<meshes.size(); ++m )
        for ( size_t s=0; s<meshes[ m ].subMeshes.size(); ++s )
            if ( meshes[ m ].subMeshes[ s ].materialIndex == (Int32) from )
                meshes[ m ].subMeshes[ s ].materialIndex = (Int32) to;
    surfaceTransferSource.ReplaceMaterial( from, to );
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        if ( particleSystems[ p ].renderer.material == (Int32) from )
            particleSystems[ p ].renderer.material = (Int32) to;
        if ( particleSystems[ p ].renderer.trailMaterial == (Int32) from )
            particleSystems[ p ].renderer.trailMaterial = (Int32) to;
        for ( size_t o=0; o<particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
            if ( particleSystems[ p ].meshParticles.overrideMaterials[ o ] == (Int32) from )
                particleSystems[ p ].meshParticles.overrideMaterials[ o ] = (Int32) to;
    }
    for ( size_t t=0; t<terrains.size(); ++t )
        for ( size_t l=0; l<terrains[ t ].layers.size(); ++l )
            if ( terrains[ t ].layers[ l ].material == (Int32) from )
                terrains[ t ].layers[ l ].material = (Int32) to;
    for ( size_t d=0; d<decals.size(); ++d )
        if ( decals[ d ].material == (Int32) from )
            decals[ d ].material = (Int32) to;
    for ( size_t g=0; g<grooms.size(); ++g )
        for ( size_t q=0; q<grooms[ g ].groups.size(); ++q )
            if ( grooms[ g ].groups[ q ].material == (Int32) from )
                grooms[ g ].groups[ q ].material = (Int32) to;
    for ( size_t l=0; l<lights.size(); ++l )
        if ( lights[ l ].lightFunctionMaterial == (Int32) from )
            lights[ l ].lightFunctionMaterial = (Int32) to;
    for ( size_t q=0; q<sequences.size(); ++q )
        for ( size_t t=0; t<sequences[ q ].materials.size(); ++t )
            if ( sequences[ q ].materials[ t ].material == (Int32) from )
                sequences[ q ].materials[ t ].material = (Int32) to;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetTriangleCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t m=0; m<meshes.size(); ++m )
        count += meshes[ m ].GetTriangleCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetVertexCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t m=0; m<meshes.size(); ++m )
        count += meshes[ m ].GetVertexCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetScene::GetActiveHiddenFaceMask( void ) const
{GUCEF_TRACE;

    return CAssetHiddenFaceSet::GetActiveMask( hiddenFaceSets );
}

/*-------------------------------------------------------------------------*/

bool
CAssetScene::IsHiddenByActiveSet( const CAssetSubMesh& subMesh ) const
{GUCEF_TRACE;

    return 0 != ( subMesh.hiddenBy & GetActiveHiddenFaceMask() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
