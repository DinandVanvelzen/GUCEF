/*
 *  AssetConverterLib: the summary of an asset for the sidecar and the fidelity tests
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

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#include "AssetConverterLib_CAssetSceneSummary.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetSceneSummary::CAssetSceneSummary( void )
    : nodeCount( 0 )
    , meshCount( 0 )
    , subMeshCount( 0 )
    , vertexCount( 0 )
    , triangleCount( 0 )
    , materialCount( 0 )
    , textureCount( 0 )
    , skinCount( 0 )
    , boneCount( 0 )
    , morphTargetCount( 0 )
    , colliderCount( 0 )
    , lodGroupCount( 0 )
    , lodLevelCount( 0 )
    , lightCount( 0 )
    , prefabCount( 0 )
    , particleSystemCount( 0 )
    , audioEffectCount( 0 )
    , terrainCount( 0 )
    , terrainLayerCount( 0 )
    , terrainDetailLayerCount( 0 )
    , terrainGrassMapCount( 0 )
    , foliageTypeCount( 0 )
    , grassTypeCount( 0 )
    , instanceBatchCount( 0 )
    , instanceCount( 0 )
    , cameraCount( 0 )
    , sequenceCount( 0 )
    , decalCount( 0 )
    , physicalMaterialCount( 0 )
    , subsurfaceProfileCount( 0 )
    , lightProfileCount( 0 )
    , parameterCollectionCount( 0 )
    , curveCount( 0 )
    , materialGraphCount( 0 )
    , lookVolumeCount( 0 )
    , runtimeVirtualTextureVolumeCount( 0 )
    , clothCount( 0 )
    , groomCount( 0 )
    , groomStrandCount( 0 )
    , rigLogicCount( 0 )
    , lightmapPageCount( 0 )
    , lightmapBindingCount( 0 )
    , lightProbeFieldCount( 0 )
    , lightProbeCount( 0 )
    , reflectionProbeCount( 0 )
    , dataObjectCount( 0 )
    , dataObjectKinds()
    , hasBounds( false )
    , clips()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        boundsMin[ i ] = boundsMax[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CAssetSceneSummary::Compute( const CAssetScene& scene )
{GUCEF_TRACE;

    *this = CAssetSceneSummary();
    nodeCount = (UInt32) scene.m_nodes.size();
    meshCount = (UInt32) scene.m_meshes.size();
    materialCount = (UInt32) scene.m_materials.size();
    textureCount = (UInt32) scene.m_textures.size();
    skinCount = (UInt32) scene.m_skins.size();
    lodGroupCount = (UInt32) scene.m_lodGroups.size();
    lightCount = (UInt32) scene.m_lights.size();
    prefabCount = (UInt32) scene.m_prefabs.size();
    particleSystemCount = (UInt32) scene.m_particleSystems.size();
    audioEffectCount = (UInt32) scene.m_audioEffects.size();
    terrainCount = (UInt32) scene.m_terrains.size();
    for ( size_t t=0; t<scene.m_terrains.size(); ++t )
    {
        terrainLayerCount += (UInt32) scene.m_terrains[ t ].layers.size();
        terrainDetailLayerCount += (UInt32) scene.m_terrains[ t ].details.size();
        terrainGrassMapCount += (UInt32) scene.m_terrains[ t ].grassMaps.size();
    }
    foliageTypeCount = (UInt32) scene.m_foliageTypes.size();
    grassTypeCount = (UInt32) scene.m_grassTypes.size();
    instanceBatchCount = (UInt32) scene.m_instanceBatches.size();
    for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
        instanceCount += scene.m_instanceBatches[ b ].GetInstanceCount();
    cameraCount = (UInt32) scene.m_cameras.size();
    sequenceCount = (UInt32) scene.m_sequences.size();
    decalCount = (UInt32) scene.m_decals.size();
    physicalMaterialCount = (UInt32) scene.m_physicalMaterials.size();
    subsurfaceProfileCount = (UInt32) scene.m_subsurfaceProfiles.size();
    lightProfileCount = (UInt32) scene.m_lightProfiles.size();
    parameterCollectionCount = (UInt32) scene.m_parameterCollections.size();
    curveCount = (UInt32) scene.m_curves.size();
    materialGraphCount = (UInt32) scene.m_materialGraphs.size();
    lookVolumeCount = (UInt32) scene.m_lookVolumes.size();
    runtimeVirtualTextureVolumeCount = (UInt32) scene.m_runtimeVirtualTextureVolumes.size();
    clothCount = (UInt32) scene.m_cloths.size();
    groomCount = (UInt32) scene.m_grooms.size();
    for ( size_t g=0; g<scene.m_grooms.size(); ++g )
        groomStrandCount += scene.m_grooms[ g ].GetStrandCount();
    rigLogicCount = (UInt32) scene.m_rigLogics.size();
    lightmapPageCount = (UInt32) scene.m_bakedLighting.pages.size();
    lightmapBindingCount = (UInt32) scene.m_bakedLighting.bindings.size();
    lightProbeFieldCount = (UInt32) scene.m_bakedLighting.probeFields.size();
    for ( size_t f=0; f<scene.m_bakedLighting.probeFields.size(); ++f )
        lightProbeCount += scene.m_bakedLighting.probeFields[ f ].GetProbeCount();
    reflectionProbeCount = (UInt32) scene.m_bakedLighting.reflectionProbes.size();
    dataObjectCount = (UInt32) scene.m_dataObjects.size();
    for ( size_t d=0; d<scene.m_dataObjects.size(); ++d )
        ++dataObjectKinds[ scene.m_dataObjects[ d ].m_kind ];

    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        subMeshCount += (UInt32) scene.m_meshes[ m ].subMeshes.size();
        vertexCount += scene.m_meshes[ m ].GetVertexCount();
        triangleCount += scene.m_meshes[ m ].GetTriangleCount();
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            morphTargetCount += (UInt32) scene.m_meshes[ m ].subMeshes[ s ].m_morphTargets.size();
    }

    GUCEF::set< UInt32 > bones;
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
        for ( size_t j=0; j<scene.m_skins[ s ].joints.size(); ++j )
            bones.insert( scene.m_skins[ s ].joints[ j ] );
    boneCount = (UInt32) bones.size();

    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
        lodLevelCount += (UInt32) scene.m_lodGroups[ g ].m_levels.size();

    // the bounds of the vertices where the nodes put them
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        colliderCount += (UInt32) scene.m_nodes[ n ].colliders.size();
        const Int32 meshIndex = scene.m_nodes[ n ].mesh;
        if ( meshIndex < 0 || (size_t) meshIndex >= scene.m_meshes.size() )
            continue;
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( (UInt32) n );
        const CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh::TFloatVector& positions = mesh.subMeshes[ s ].m_positions;
            for ( size_t v=0; v+2<positions.size(); v+=3 )
            {
                const MATH::TFloat32Point3D p = world.TransformPoint( MATH::TFloat32Point3D( positions[ v ], positions[ v+1 ], positions[ v+2 ] ) );
                const Float32 c[ 3 ] = { p.x, p.y, p.z };
                for ( UInt32 i=0; i<3; ++i )
                {
                    if ( !hasBounds || c[ i ] < boundsMin[ i ] )
                        boundsMin[ i ] = c[ i ];
                    if ( !hasBounds || c[ i ] > boundsMax[ i ] )
                        boundsMax[ i ] = c[ i ];
                }
                hasBounds = true;
            }
        }
    }

    for ( size_t a=0; a<scene.m_animations.size(); ++a )
    {
        SClip clip;
        clip.name = scene.m_animations[ a ].name;
        clip.duration = scene.m_animations[ a ].GetDuration();
        clip.loop = scene.m_animations[ a ].loop;
        clip.eventCount = (UInt32) scene.m_animations[ a ].events.size();
        clip.syncMarkerCount = (UInt32) scene.m_animations[ a ].syncMarkers.size();
        clips.push_back( clip );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetSceneSummary::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "nodes", nodeCount );
    node.SetAttribute( "meshes", meshCount );
    node.SetAttribute( "subMeshes", subMeshCount );
    node.SetAttribute( "vertices", vertexCount );
    node.SetAttribute( "triangles", triangleCount );
    node.SetAttribute( "materials", materialCount );
    node.SetAttribute( "textures", textureCount );
    node.SetAttribute( "skins", skinCount );
    node.SetAttribute( "bones", boneCount );
    node.SetAttribute( "morphTargets", morphTargetCount );
    node.SetAttribute( "colliders", colliderCount );
    node.SetAttribute( "lodGroups", lodGroupCount );
    node.SetAttribute( "lodLevels", lodLevelCount );
    node.SetAttribute( "lights", lightCount );
    node.SetAttribute( "prefabs", prefabCount );
    if ( particleSystemCount > 0 )
        node.SetAttribute( "particleSystems", particleSystemCount );
    if ( audioEffectCount > 0 )
        node.SetAttribute( "audioEffects", audioEffectCount );
    if ( terrainCount > 0 )
    {
        node.SetAttribute( "terrains", terrainCount );
        node.SetAttribute( "terrainLayers", terrainLayerCount );
        if ( terrainDetailLayerCount > 0 )
            node.SetAttribute( "terrainDetailLayers", terrainDetailLayerCount );
        if ( terrainGrassMapCount > 0 )
            node.SetAttribute( "terrainGrassMaps", terrainGrassMapCount );
    }
    if ( foliageTypeCount > 0 )
        node.SetAttribute( "foliageTypes", foliageTypeCount );
    if ( grassTypeCount > 0 )
        node.SetAttribute( "grassTypes", grassTypeCount );
    if ( instanceBatchCount > 0 )
    {
        node.SetAttribute( "instanceBatches", instanceBatchCount );
        node.SetAttribute( "instances", instanceCount );
    }
    if ( cameraCount > 0 )
        node.SetAttribute( "cameras", cameraCount );
    if ( sequenceCount > 0 )
        node.SetAttribute( "sequences", sequenceCount );
    if ( decalCount > 0 )
        node.SetAttribute( "decals", decalCount );
    if ( physicalMaterialCount > 0 )
        node.SetAttribute( "physicalMaterials", physicalMaterialCount );
    if ( subsurfaceProfileCount > 0 )
        node.SetAttribute( "subsurfaceProfiles", subsurfaceProfileCount );
    if ( lightProfileCount > 0 )
        node.SetAttribute( "lightProfiles", lightProfileCount );
    if ( parameterCollectionCount > 0 )
        node.SetAttribute( "parameterCollections", parameterCollectionCount );
    if ( curveCount > 0 )
        node.SetAttribute( "curves", curveCount );
    if ( materialGraphCount > 0 )
        node.SetAttribute( "materialGraphs", materialGraphCount );
    if ( lookVolumeCount > 0 )
        node.SetAttribute( "lookVolumes", lookVolumeCount );
    if ( runtimeVirtualTextureVolumeCount > 0 )
        node.SetAttribute( "runtimeVirtualTextureVolumes", runtimeVirtualTextureVolumeCount );
    if ( clothCount > 0 )
        node.SetAttribute( "cloths", clothCount );
    if ( groomCount > 0 )
    {
        node.SetAttribute( "grooms", groomCount );
        node.SetAttribute( "groomStrands", groomStrandCount );
    }
    if ( rigLogicCount > 0 )
        node.SetAttribute( "rigLogics", rigLogicCount );
    if ( lightmapPageCount > 0 )
        node.SetAttribute( "lightmapPages", lightmapPageCount );
    if ( lightmapBindingCount > 0 )
        node.SetAttribute( "lightmapBindings", lightmapBindingCount );
    if ( lightProbeFieldCount > 0 )
    {
        node.SetAttribute( "lightProbeFields", lightProbeFieldCount );
        node.SetAttribute( "lightProbes", lightProbeCount );
    }
    if ( reflectionProbeCount > 0 )
        node.SetAttribute( "reflectionProbes", reflectionProbeCount );
    if ( dataObjectCount > 0 )
    {
        node.SetAttribute( "dataObjects", dataObjectCount );
        CORE::CDataNode* kinds = node.AddChild( "dataObjectKinds", GUCEF_DATATYPE_OBJECT );
        for ( TKindCountMap::const_iterator i = dataObjectKinds.begin(); i != dataObjectKinds.end(); ++i )
            kinds->SetAttribute( i->first, i->second );
    }
    if ( hasBounds )
    {
        CORE::CDataNode* bounds = node.AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode::TVariantVector values;
        for ( UInt32 i=0; i<3; ++i )
            values.push_back( CORE::CVariant( boundsMin[ i ] ) );
        bounds->SetValuesOfChildByName( "min", values );
        values.clear();
        for ( UInt32 i=0; i<3; ++i )
            values.push_back( CORE::CVariant( boundsMax[ i ] ) );
        bounds->SetValuesOfChildByName( "max", values );
    }
    CORE::CDataNode* clipList = node.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<clips.size(); ++i )
    {
        CORE::CDataNode* clip = clipList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        clip->SetAttribute( "name", clips[ i ].name );
        clip->SetAttribute( "duration", clips[ i ].duration );
        clip->SetAttribute( "loop", clips[ i ].loop );
        if ( clips[ i ].eventCount > 0 )
            clip->SetAttribute( "events", clips[ i ].eventCount );
        if ( clips[ i ].syncMarkerCount > 0 )
            clip->SetAttribute( "syncMarkers", clips[ i ].syncMarkerCount );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
