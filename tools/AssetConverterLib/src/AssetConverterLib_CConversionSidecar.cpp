/*
 *  AssetConverterLib: the sidecar of an asset of the intermediate: what glTF cannot hold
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

#ifndef ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#include "AssetConverterLib_CAssetSceneSummary.h"
#define ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#endif /* ASSETCONVERTERLIB_CASSETSCENESUMMARY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CConversionSidecar.h"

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

/** A VFS path as a path in the pack when it is in the source, else as it is */
CORE::CString
InPack( const CAssetPackContext& context, const CORE::CString& vfsPath )
{
    CORE::CString assetPath;
    if ( context.ToAssetPath( vfsPath, assetPath ) )
        return assetPath;
    return CVfsPaths::Normalize( vfsPath );
}

CORE::CString
NodeName( const CAssetScene& scene, Int32 node )
{
    if ( node < 0 || (size_t) node >= scene.m_nodes.size() )
        return CORE::CString::Empty;
    return scene.m_nodes[ node ].name;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CConversionSidecar::GetPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath )
{GUCEF_TRACE;

    return CVfsPaths::Join( intermediateDir, CVfsPaths::WithoutExtension( assetPath ) + ".conversion.json" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CConversionSidecar::GetIntermediateDir( const CORE::CString& sidecarPath, const CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString path = CVfsPaths::Normalize( sidecarPath );
    const CORE::CString ending = "/" + CVfsPaths::Normalize( GetPath( CORE::CString::Empty, assetPath ) );
    return path.EndsWith( ending ) ? path.CutChars( ending.Length(), false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CConversionSidecar::Build( const CAssetScene& scene                     ,
                           const CConversionReportEntry& entry          ,
                           const CORE::CString::StringVector& layers    ,
                           const CORE::CString& licenceRecordId         ,
                           const CAssetPackContext& context             ,
                           const CORE::CString& intermediateDir         ,
                           CORE::CDataNode& sidecar                     )
{GUCEF_TRACE;

    sidecar = CORE::CDataNode( "sidecar", GUCEF_DATATYPE_OBJECT );
    scene.m_provenance.Serialize( *sidecar.AddChild( "provenance", GUCEF_DATATYPE_OBJECT ) );
    sidecar.SetAttribute( "licenceRecord", licenceRecordId );

    CORE::CDataNode* settings = sidecar.AddChild( scene.m_settings );
    settings->SetName( "settings" );
    sidecar.SetValuesOfChildByName( "settingsLayers", layers );
    CORE::CDataNode* normalisation = sidecar.AddChild( scene.m_normalisation );
    normalisation->SetName( "normalisation" );

    CORE::CDataNode* materials = sidecar.AddChild( "materials", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<scene.m_materials.size(); ++i )
        scene.m_materials[ i ].Serialize( *materials->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );

    CORE::CDataNode* textures = sidecar.AddChild( "textures", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<scene.m_textures.size(); ++i )
    {
        CAssetTexture texture = scene.m_textures[ i ];
        for ( size_t s=0; s<texture.m_sources.size(); ++s )
            texture.m_sources[ s ] = InPack( context, texture.m_sources[ s ] );
        CORE::CString baked;
        if ( !texture.m_bakedPath.IsNULLOrEmpty() && CVfsPaths::MakeRelative( intermediateDir, texture.m_bakedPath, baked ) )
            texture.m_bakedPath = baked;
        for ( size_t f=0; f<texture.m_faceFiles.size(); ++f )
        {
            CORE::CString face;
            if ( CVfsPaths::MakeRelative( intermediateDir, texture.m_faceFiles[ f ], face ) )
                texture.m_faceFiles[ f ] = face;
        }
        texture.Serialize( *textures->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    CORE::CDataNode* lights = sidecar.AddChild( "lights", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<scene.m_lights.size(); ++i )
    {
        CORE::CDataNode* entry = lights->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        scene.m_lights[ i ].Serialize( *entry );
        const Int32 functionMaterial = scene.m_lights[ i ].lightFunctionMaterial;
        if ( functionMaterial >= 0 && (size_t) functionMaterial < scene.m_materials.size() )
            entry->SetAttribute( "lightFunctionMaterialName", scene.m_materials[ functionMaterial ].m_name );
    }

    CORE::CDataNode* colliders = sidecar.AddChild( "colliders", GUCEF_DATATYPE_ARRAY );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        for ( size_t c=0; c<scene.m_nodes[ n ].colliders.size(); ++c )
        {
            CORE::CDataNode* collider = colliders->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            collider->SetAttribute( "node", scene.m_nodes[ n ].name );
            scene.m_nodes[ n ].colliders[ c ].Serialize( *collider );
        }
    }

    CORE::CDataNode* lodGroups = sidecar.AddChild( "lodGroups", GUCEF_DATATYPE_ARRAY );
    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
    {
        CORE::CDataNode* group = lodGroups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        group->SetAttribute( "name", scene.m_lodGroups[ g ].m_name );
        CORE::CDataNode* levels = group->AddChild( "levels", GUCEF_DATATYPE_ARRAY );
        for ( size_t l=0; l<scene.m_lodGroups[ g ].m_levels.size(); ++l )
        {
            CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            level->SetAttribute( "node", NodeName( scene, (Int32) scene.m_lodGroups[ g ].m_levels[ l ].node ) );
            level->SetAttribute( "nodeIndex", scene.m_lodGroups[ g ].m_levels[ l ].node );
            level->SetAttribute( "screenRelativeHeight", scene.m_lodGroups[ g ].m_levels[ l ].screenRelativeHeight );
        }
        scene.m_lodGroups[ g ].SerializeSettings( *group );
    }

    CORE::CDataNode* prefabs = sidecar.AddChild( "prefabs", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<scene.m_prefabs.size(); ++p )
    {
        CORE::CDataNode* prefab = prefabs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        prefab->SetAttribute( "name", scene.m_prefabs[ p ].name );
        prefab->SetAttribute( "root", NodeName( scene, (Int32) scene.m_prefabs[ p ].rootNode ) );
        CORE::CDataNode* instances = prefab->AddChild( "instances", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<scene.m_prefabs[ p ].instances.size(); ++i )
        {
            const CAssetPrefabInstance& instance = scene.m_prefabs[ p ].instances[ i ];
            CORE::CDataNode* node = instances->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "node", NodeName( scene, (Int32) instance.node ) );
            node->SetAttribute( "sourcePrefab", instance.sourcePrefab );
            CORE::CDataNode* overrides = node->AddChild( instance.overrides );
            overrides->SetName( "overrides" );
        }
    }

    if ( !scene.m_particleSystems.empty() )
    {
        // the node each system is attached to: the first node that names it
        GUCEF::vector< Int32 > attachedTo( scene.m_particleSystems.size(), -1 );
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 system = scene.m_nodes[ n ].particleSystem;
            if ( system >= 0 && (size_t) system < attachedTo.size() && attachedTo[ system ] < 0 )
                attachedTo[ system ] = (Int32) n;
        }
        CORE::CDataNode* particles = sidecar.AddChild( "particles", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<scene.m_particleSystems.size(); ++p )
        {
            CORE::CDataNode* entry = particles->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "node", NodeName( scene, attachedTo[ p ] ) );
            entry->SetAttribute( "nodeIndex", attachedTo[ p ] );
            const Int32 material = scene.m_particleSystems[ p ].renderer.material;
            if ( material >= 0 && (size_t) material < scene.m_materials.size() )
                entry->SetAttribute( "materialName", scene.m_materials[ material ].m_name );
            scene.m_particleSystems[ p ].Serialize( *entry );
        }
    }

    if ( !scene.m_gasSimulations.empty() )
    {
        // the node each simulation is attached to: the first node that names it
        GUCEF::vector< Int32 > attachedTo( scene.m_gasSimulations.size(), -1 );
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 gas = scene.m_nodes[ n ].gasSimulation;
            if ( gas >= 0 && (size_t) gas < attachedTo.size() && attachedTo[ gas ] < 0 )
                attachedTo[ gas ] = (Int32) n;
        }
        CORE::CDataNode* gases = sidecar.AddChild( "gasSimulations", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<scene.m_gasSimulations.size(); ++g )
        {
            CORE::CDataNode* entry = gases->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "node", NodeName( scene, attachedTo[ g ] ) );
            entry->SetAttribute( "nodeIndex", attachedTo[ g ] );
            scene.m_gasSimulations[ g ].Serialize( *entry );
        }
    }

    if ( !scene.m_terrains.empty() )
    {
        // the node each terrain is attached to: the first node that names it
        GUCEF::vector< Int32 > attachedTo( scene.m_terrains.size(), -1 );
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 terrain = scene.m_nodes[ n ].terrain;
            if ( terrain >= 0 && (size_t) terrain < attachedTo.size() && attachedTo[ terrain ] < 0 )
                attachedTo[ terrain ] = (Int32) n;
        }
        CORE::CDataNode* terrains = sidecar.AddChild( "terrains", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<scene.m_terrains.size(); ++t )
        {
            CORE::CDataNode* entry = terrains->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "node", NodeName( scene, attachedTo[ t ] ) );
            entry->SetAttribute( "nodeIndex", attachedTo[ t ] );
            // the layers name their material, which finds it again after the glTF round trip
            CAssetTerrain terrain = scene.m_terrains[ t ];
            for ( size_t l=0; l<terrain.layers.size(); ++l )
            {
                const Int32 material = terrain.layers[ l ].material;
                if ( material >= 0 && (size_t) material < scene.m_materials.size() )
                    terrain.layers[ l ].materialName = scene.m_materials[ material ].m_name;
            }
            for ( size_t d=0; d<terrain.details.size(); ++d )
            {
                const Int32 grassType = terrain.details[ d ].grassType;
                if ( grassType >= 0 && (size_t) grassType < scene.m_grassTypes.size() )
                    terrain.details[ d ].grassTypeName = scene.m_grassTypes[ grassType ].name;
            }
            terrain.Serialize( *entry );
        }
    }

    if ( !scene.m_foliageTypes.empty() )
    {
        CORE::CDataNode* types = sidecar.AddChild( "foliageTypes", GUCEF_DATATYPE_ARRAY );
        for ( size_t f=0; f<scene.m_foliageTypes.size(); ++f )
            scene.m_foliageTypes[ f ].Serialize( *types->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_grassTypes.empty() )
    {
        CORE::CDataNode* grassTypes = sidecar.AddChild( "grassTypes", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<scene.m_grassTypes.size(); ++g )
            scene.m_grassTypes[ g ].Serialize( *grassTypes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_instanceBatches.empty() )
    {
        CORE::CDataNode* batches = sidecar.AddChild( "instanceBatches", GUCEF_DATATYPE_ARRAY );
        for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
        {
            CORE::CDataNode* entry = batches->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_instanceBatches[ b ].SerializeMetadata( *entry );
            entry->SetAttribute( "nodeName", NodeName( scene, (Int32) scene.m_instanceBatches[ b ].node ) );
        }
    }

    if ( !scene.m_cameras.empty() )
    {
        // the glTF camera list and this list have the same order; "node" names the first node that carries the camera
        GUCEF::vector< Int32 > carriedBy( scene.m_cameras.size(), -1 );
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 camera = scene.m_nodes[ n ].camera;
            if ( camera >= 0 && (size_t) camera < carriedBy.size() && carriedBy[ camera ] < 0 )
                carriedBy[ camera ] = (Int32) n;
        }
        CORE::CDataNode* cameras = sidecar.AddChild( "cameras", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<scene.m_cameras.size(); ++c )
        {
            CORE::CDataNode* entry = cameras->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_cameras[ c ].Serialize( *entry );
            entry->SetAttribute( "node", NodeName( scene, carriedBy[ c ] ) );
            entry->SetAttribute( "nodeIndex", carriedBy[ c ] );
        }
    }

    if ( !scene.m_sequences.empty() )
    {
        // glTF has no sequences: the transform channels of a sequence are the glTF animation it names, the rest is here; nodes are
        // indices into the nodes of the scene, "nodeName" names the node of the sequence actor
        CORE::CDataNode* sequences = sidecar.AddChild( "sequences", GUCEF_DATATYPE_ARRAY );
        for ( size_t q=0; q<scene.m_sequences.size(); ++q )
        {
            CORE::CDataNode* entry = sequences->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_sequences[ q ].Serialize( *entry );
            entry->SetAttribute( "nodeName", NodeName( scene, scene.m_sequences[ q ].m_node ) );
        }
    }

    if ( !scene.m_decals.empty() )
    {
        // the glTF node extension GUCEF_decal holds the index into this list; the material is named so that it is found again
        CORE::CDataNode* decals = sidecar.AddChild( "decals", GUCEF_DATATYPE_ARRAY );
        for ( size_t d=0; d<scene.m_decals.size(); ++d )
        {
            CORE::CDataNode* entry = decals->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_decals[ d ].Serialize( *entry );
            const Int32 material = scene.m_decals[ d ].material;
            if ( material >= 0 && (size_t) material < scene.m_materials.size() )
                entry->SetAttribute( "materialName", scene.m_materials[ material ].m_name );
        }
    }

    // the data of the materials and the lights that the cookers read: the subsurface profiles that GUCEF_materials_shading names, the IES
    // profiles that CAssetLight::lightProfile indexes, the parameter collections and the curves
    #define GUCEF_ASSETCONVERTER_SIDECAR_LIST( member, listName ) \
    if ( !scene.member.empty() ) \
    { \
        CORE::CDataNode* list = sidecar.AddChild( listName, GUCEF_DATATYPE_ARRAY ); \
        for ( size_t i=0; i<scene.member.size(); ++i ) \
            scene.member[ i ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) ); \
    }
    GUCEF_ASSETCONVERTER_SIDECAR_LIST( m_physicalMaterials, "physicalMaterials" )
    GUCEF_ASSETCONVERTER_SIDECAR_LIST( m_subsurfaceProfiles, "subsurfaceProfiles" )
    GUCEF_ASSETCONVERTER_SIDECAR_LIST( m_lightProfiles, "lightProfiles" )
    GUCEF_ASSETCONVERTER_SIDECAR_LIST( m_parameterCollections, "parameterCollections" )
    GUCEF_ASSETCONVERTER_SIDECAR_LIST( m_curves, "curves" )
    #undef GUCEF_ASSETCONVERTER_SIDECAR_LIST

    if ( !scene.m_lookVolumes.empty() )
    {
        CORE::CDataNode* volumes = sidecar.AddChild( "lookVolumes", GUCEF_DATATYPE_ARRAY );
        for ( size_t v=0; v<scene.m_lookVolumes.size(); ++v )
        {
            CORE::CDataNode* entry = volumes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_lookVolumes[ v ].Serialize( *entry );
            entry->SetAttribute( "nodeName", NodeName( scene, scene.m_lookVolumes[ v ].node ) );
        }
    }

    if ( !scene.m_runtimeVirtualTextureVolumes.empty() )
    {
        CORE::CDataNode* volumes = sidecar.AddChild( "runtimeVirtualTextureVolumes", GUCEF_DATATYPE_ARRAY );
        for ( size_t v=0; v<scene.m_runtimeVirtualTextureVolumes.size(); ++v )
        {
            CORE::CDataNode* entry = volumes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_runtimeVirtualTextureVolumes[ v ].Serialize( *entry );
            entry->SetAttribute( "nodeName", NodeName( scene, scene.m_runtimeVirtualTextureVolumes[ v ].m_node ) );
            if ( scene.m_runtimeVirtualTextureVolumes[ v ].m_terrainNode >= 0 )
                entry->SetAttribute( "terrainNodeName", NodeName( scene, scene.m_runtimeVirtualTextureVolumes[ v ].m_terrainNode ) );
        }
    }

    if ( !scene.m_environment.IsEmpty() )
    {
        CORE::CDataNode* environment = sidecar.AddChild( "environment", GUCEF_DATATYPE_OBJECT );
        scene.m_environment.Serialize( *environment );
        environment->SetAttribute( "sunNodeName", NodeName( scene, scene.m_environment.sunNode ) );
    }

    if ( !scene.m_sockets.empty() )
    {
        CORE::CDataNode* sockets = sidecar.AddChild( "sockets", GUCEF_DATATYPE_ARRAY );
        for ( size_t k=0; k<scene.m_sockets.size(); ++k )
        {
            const CAssetSocket& socket = scene.m_sockets[ k ];
            CORE::CDataNode* entry = sockets->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", socket.name );
            entry->SetAttribute( "node", NodeName( scene, (Int32) socket.node ) );
            CORE::CDataNode* translation = entry->AddChild( "translation", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 i=0; i<3; ++i )
                translation->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( socket.translation[ i ] ) );
            CORE::CDataNode* rotation = entry->AddChild( "rotation", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 i=0; i<4; ++i )
                rotation->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( socket.rotation[ i ] ) );
            CORE::CDataNode* scale = entry->AddChild( "scale", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 i=0; i<3; ++i )
                scale->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( socket.scale[ i ] ) );
        }
    }

    if ( !scene.m_animationGraphs.empty() )
    {
        CORE::CDataNode* graphs = sidecar.AddChild( "animationGraphs", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<scene.m_animationGraphs.size(); ++g )
            scene.m_animationGraphs[ g ].Serialize( *graphs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_rigDocuments.empty() )
    {
        // IK rigs, retargeters and rig programs: the facts, the documents are the files they were exported to
        CORE::CDataNode* documents = sidecar.AddChild( "rigDocuments", GUCEF_DATATYPE_ARRAY );
        for ( size_t r=0; r<scene.m_rigDocuments.size(); ++r )
            scene.m_rigDocuments[ r ].SerializeFacts( *documents->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_cloths.empty() )
    {
        // the facts of every cloth; the arrays travel as glTF buffers
        CORE::CDataNode* cloths = sidecar.AddChild( "cloths", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<scene.m_cloths.size(); ++c )
            scene.m_cloths[ c ].Serialize( *cloths->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_grooms.empty() )
    {
        CORE::CDataNode* grooms = sidecar.AddChild( "grooms", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<scene.m_grooms.size(); ++g )
            scene.m_grooms[ g ].Serialize( *grooms->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_rigLogics.empty() )
    {
        CORE::CDataNode* rigLogics = sidecar.AddChild( "rigLogics", GUCEF_DATATYPE_ARRAY );
        for ( size_t r=0; r<scene.m_rigLogics.size(); ++r )
            scene.m_rigLogics[ r ].Serialize( *rigLogics->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    if ( !scene.m_bakedLighting.IsEmpty() )
    {
        CORE::CDataNode* baked = sidecar.AddChild( "bakedLighting", GUCEF_DATATYPE_OBJECT );
        scene.m_bakedLighting.Serialize( *baked );
    }

    if ( !scene.m_audioEffects.empty() )
    {
        CORE::CDataNode* sounds = sidecar.AddChild( "audioEffects", GUCEF_DATATYPE_ARRAY );
        for ( size_t a=0; a<scene.m_audioEffects.size(); ++a )
        {
            // the definition only writes with an id; the cooker sets the final one
            CAssetAudioEffect effect = scene.m_audioEffects[ a ];
            if ( effect.definition.id.IsNULLOrEmpty() )
                effect.definition.id = effect.name.IsNULLOrEmpty() ? "audio" + CORE::UInt32ToString( (UInt32) a ) : effect.name;
            GUCEF::vector< CORE::CString > clips;
            effect.definition.GetClips( clips );
            for ( size_t c=0; c<clips.size(); ++c )
            {
                CORE::CString relative;
                if ( CVfsPaths::MakeRelative( intermediateDir, clips[ c ], relative ) && !relative.IsNULLOrEmpty() )
                    effect.definition.ReplaceClip( clips[ c ], relative );
            }
            effect.Serialize( *sounds->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
        }
    }

    if ( !scene.m_soundEmitters.empty() )
    {
        CORE::CDataNode* emitters = sidecar.AddChild( "soundEmitters", GUCEF_DATATYPE_ARRAY );
        for ( size_t e=0; e<scene.m_soundEmitters.size(); ++e )
        {
            CORE::CDataNode* entry = emitters->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            scene.m_soundEmitters[ e ].Serialize( *entry );
            entry->SetAttribute( "nodeName", NodeName( scene, scene.m_soundEmitters[ e ].node ) );
        }
    }

    if ( !scene.m_hiddenFaceSets.empty() )
    {
        // the outfits whose faces of the body are hidden while they are worn; each submesh names its sets in the glTF extras
        CORE::CDataNode* sets = sidecar.AddChild( "hiddenFaceSets", GUCEF_DATATYPE_ARRAY );
        CAssetHiddenFaceSet::SerializeList( scene.m_hiddenFaceSets, *sets );
    }

    if ( !scene.m_dataObjects.empty() )
    {
        // the objects as they are, the files their references name as paths in the pack
        CAssetDataObject::TDataObjectVector objects( scene.m_dataObjects );
        for ( size_t d=0; d<objects.size(); ++d )
            for ( size_t r=0; r<objects[ d ].m_references.size(); ++r )
                if ( objects[ d ].m_references[ r ].IsResolved() )
                    objects[ d ].m_references[ r ].target = InPack( context, objects[ d ].m_references[ r ].target );
        CAssetDataObject::SerializeList( objects, sidecar, "dataObjects" );
    }

    CORE::CDataNode* extras = sidecar.AddChild( scene.m_extras );
    extras->SetName( "extras" );

    CORE::CDataNode* lossy = sidecar.AddChild( "lossySteps", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<entry.items.size(); ++i )
    {
        if ( REPORTITEM_APPROXIMATION == entry.items[ i ].kind || REPORTITEM_SKIPPED == entry.items[ i ].kind )
            entry.items[ i ].Serialize( *lossy->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }

    // the rig facts that are no glTF data: the roles of bones and what the rig edits did
    if ( 0 != scene.m_rig.GetAttCount() || scene.m_rig.HasChildren() )
    {
        CORE::CDataNode* rig = sidecar.AddChild( scene.m_rig );
        rig->SetName( "rig" );
        rig->SetNodeType( GUCEF_DATATYPE_OBJECT );
    }

    CAssetSceneSummary summary;
    summary.Compute( scene );
    summary.Serialize( *sidecar.AddChild( "summary", GUCEF_DATATYPE_OBJECT ) );

    CORE::CString::StringVector dependencies;
    for ( size_t i=0; i<scene.m_dependencies.size(); ++i )
        dependencies.push_back( InPack( context, scene.m_dependencies[ i ] ) );
    sidecar.SetValuesOfChildByName( "dependencies", dependencies );

    CAssetReference::TReferenceVector relations;
    BuildRelations( scene, context, entry.assetPath, relations );
    CAssetReference::SerializeList( relations, sidecar, "relations" );
}

/*-------------------------------------------------------------------------*/

void
CConversionSidecar::BuildRelations( const CAssetScene& scene                    ,
                                    const CAssetPackContext& context            ,
                                    const CORE::CString& assetPath              ,
                                    CAssetReference::TReferenceVector& relations )
{GUCEF_TRACE;

    relations.clear();
    const CORE::CString self = CVfsPaths::Normalize( assetPath );
    CORE::CString::StringSet recorded;

    // the relations the importer recorded and the files the data objects of the scene name
    CAssetReference::TReferenceVector found( scene.m_references );
    for ( size_t d=0; d<scene.m_dataObjects.size(); ++d )
        found.insert( found.end(), scene.m_dataObjects[ d ].m_references.begin(), scene.m_dataObjects[ d ].m_references.end() );
    for ( size_t i=0; i<found.size(); ++i )
    {
        CAssetReference relation = found[ i ];
        if ( relation.IsResolved() )
        {
            CORE::CString inPack;
            if ( !context.ToAssetPath( relation.target, inPack ) )
                continue;                                   // not a file of the pack: no relation of the pack
            inPack = CVfsPaths::Normalize( inPack );
            if ( inPack == self )
                continue;
            relation.target = inPack;
            recorded.insert( inPack );
        }
        relations.push_back( relation );
    }

    // the safety net: a file the import read that the importer did not record as a relation is one all the same
    for ( size_t i=0; i<scene.m_dependencies.size(); ++i )
    {
        CORE::CString inPack;
        if ( !context.ToAssetPath( scene.m_dependencies[ i ], inPack ) )
            continue;
        inPack = CVfsPaths::Normalize( inPack );
        if ( inPack == self || recorded.find( inPack ) != recorded.end() )
            continue;
        relations.push_back( CAssetReference( CAssetReference::GetKindOfDependency( inPack ), inPack, CORE::CString::Empty, false ) );
        recorded.insert( inPack );
    }
    CAssetReference::Normalise( relations );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadRelations( const CORE::CDataNode& sidecar, CAssetReference::TReferenceVector& relations )
{GUCEF_TRACE;

    return CAssetReference::DeserializeList( sidecar, "relations", relations );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadParticleSystems( const CORE::CDataNode& sidecar                ,
                                         GUCEF::vector< CAssetParticleSystem >& systems ,
                                         GUCEF::vector< Int32 >& nodes                  )
{GUCEF_TRACE;

    systems.clear();
    nodes.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "particles" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetParticleSystem system;
        if ( !system.Deserialize( *entry ) )
            ok = false;
        systems.push_back( system );
        nodes.push_back( entry->GetAttributeValueOrChildValueByName( "nodeIndex" ).AsInt32( -1 ) );
    }
    return ok;
}

bool
CConversionSidecar::ReadGasSimulations( const CORE::CDataNode& sidecar                   ,
                                        GUCEF::vector< CAssetGasSimulation >& simulations ,
                                        GUCEF::vector< Int32 >& nodes                    )
{GUCEF_TRACE;

    simulations.clear();
    nodes.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "gasSimulations" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetGasSimulation gas;
        if ( !gas.Deserialize( *entry ) )
            ok = false;
        simulations.push_back( gas );
        nodes.push_back( entry->GetAttributeValueOrChildValueByName( "nodeIndex" ).AsInt32( -1 ) );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadLodGroups( const CORE::CDataNode& sidecar, const CAssetScene& scene, GUCEF::vector< CAssetLodGroup >& groups )
{GUCEF_TRACE;

    groups.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "lodGroups" );
    if ( GUCEF_NULL == list )
        return true;
    GUCEF::map< CORE::CString, UInt32 > nodeByName;
    for ( size_t n=scene.m_nodes.size(); n>0; --n )
        nodeByName[ scene.m_nodes[ n - 1 ].name ] = (UInt32) ( n - 1 );
    // names are not unique: the root of a mesh asset has the name of the node that shows the mesh, and a level is what shows a mesh
    for ( size_t n=scene.m_nodes.size(); n>0; --n )
        if ( scene.m_nodes[ n - 1 ].mesh >= 0 )
            nodeByName[ scene.m_nodes[ n - 1 ].name ] = (UInt32) ( n - 1 );
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetLodGroup group;
        group.m_name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString();
        const CORE::CDataNode* levels = entry->FindChild( "levels" );
        if ( GUCEF_NULL != levels )
        {
            for ( const CORE::CDataNode* level = levels->GetFirstChild(); GUCEF_NULL != level; level = level->GetNext() )
            {
                const CORE::CString nodeName = level->GetAttributeValueOrChildValueByName( "node" ).AsString();
                const Float32 height = level->GetAttributeValueOrChildValueByName( "screenRelativeHeight" ).AsFloat32( -1.0f );
                // the index counts when the node there has the name: the scene can hold other nodes than the one that was written
                const Int32 index = level->GetAttributeValueOrChildValueByName( "nodeIndex" ).AsInt32( -1 );
                GUCEF::map< CORE::CString, UInt32 >::const_iterator found = nodeByName.find( nodeName );
                if ( index >= 0 && (size_t) index < scene.m_nodes.size() && scene.m_nodes[ (size_t) index ].name == nodeName )
                    group.AddLevel( (UInt32) index, height );
                else
                if ( found != nodeByName.end() )
                    group.AddLevel( (*found).second, height );
            }
        }
        group.DeserializeSettings( *entry );
        if ( !group.m_levels.empty() )
            groups.push_back( group );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadFoliageTypes( const CORE::CDataNode& sidecar                ,
                                      CAssetFoliageType::TFoliageTypeVector& types  ,
                                      CAssetGrassType::TGrassTypeVector& grassTypes )
{GUCEF_TRACE;

    types.clear();
    grassTypes.clear();
    bool ok = true;
    const CORE::CDataNode* typeList = sidecar.FindChild( "foliageTypes" );
    if ( GUCEF_NULL != typeList )
    {
        for ( const CORE::CDataNode* entry = typeList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetFoliageType type;
            if ( !type.Deserialize( *entry ) )
                ok = false;
            types.push_back( type );
        }
    }
    const CORE::CDataNode* grassList = sidecar.FindChild( "grassTypes" );
    if ( GUCEF_NULL != grassList )
    {
        for ( const CORE::CDataNode* entry = grassList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetGrassType grass;
            if ( !grass.Deserialize( *entry ) )
                ok = false;
            grassTypes.push_back( grass );
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadDataObjects( const CORE::CDataNode& sidecar, CAssetDataObject::TDataObjectVector& objects )
{GUCEF_TRACE;

    return CAssetDataObject::DeserializeList( sidecar, "dataObjects", objects );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadInstanceBatches( const CORE::CDataNode& sidecar                     ,
                                         CAssetInstanceBatch::TInstanceBatchVector& batches )
{GUCEF_TRACE;

    batches.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "instanceBatches" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetInstanceBatch batch;
        if ( !batch.DeserializeMetadata( *entry ) )
            ok = false;
        batches.push_back( batch );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadDecals( const CORE::CDataNode& sidecar, CAssetDecal::TDecalVector& decals )
{GUCEF_TRACE;

    decals.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "decals" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetDecal decal;
        if ( !decal.Deserialize( *entry ) )
            ok = false;
        decals.push_back( decal );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadSockets( const CORE::CDataNode& sidecar, const CAssetScene& scene, CAssetSocket::TSocketVector& sockets )
{GUCEF_TRACE;

    sockets.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "sockets" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const Int32 node = scene.FindNode( entry->GetAttributeValueOrChildValueByName( "node" ).AsString() );
        if ( node < 0 )
        {
            ok = false;
            continue;
        }
        CAssetSocket socket;
        socket.name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString();
        socket.node = (UInt32) node;
        CORE::CDataNode::TVariantVector values;
        if ( entry->GetValuesOfChildByName( "translation", values ) && 3 == values.size() )
            for ( UInt32 i=0; i<3; ++i )
                socket.translation[ i ] = values[ i ].AsFloat32( socket.translation[ i ] );
        values.clear();
        if ( entry->GetValuesOfChildByName( "rotation", values ) && 4 == values.size() )
            for ( UInt32 i=0; i<4; ++i )
                socket.rotation[ i ] = values[ i ].AsFloat32( socket.rotation[ i ] );
        values.clear();
        if ( entry->GetValuesOfChildByName( "scale", values ) && 3 == values.size() )
            for ( UInt32 i=0; i<3; ++i )
                socket.scale[ i ] = values[ i ].AsFloat32( socket.scale[ i ] );
        sockets.push_back( socket );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

template< typename T >
static bool
ReadSidecarList( const CORE::CDataNode& sidecar, const char* listName, GUCEF::vector< T >& items )
{GUCEF_TRACE;

    items.clear();
    const CORE::CDataNode* list = sidecar.FindChild( listName );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        T item;
        if ( !item.Deserialize( *entry ) )
            ok = false;
        items.push_back( item );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Reads a list whose entries hold the members that Serialize always writes ('required'); an entry without one of them is damaged */
template< typename T >
static bool
ReadSidecarFactList( const CORE::CDataNode& sidecar, const char* listName, const char* const* required, size_t requiredCount, GUCEF::vector< T >& items )
{GUCEF_TRACE;

    items.clear();
    const CORE::CDataNode* list = sidecar.FindChild( listName );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        T item;
        bool isComplete = true;
        for ( size_t r=0; r<requiredCount; ++r )
            if ( !entry->IsAttribute( required[ r ] ) && GUCEF_NULL == entry->FindChild( required[ r ] ) )
                isComplete = false;
        if ( !isComplete || !item.Deserialize( *entry ) )
            ok = false;
        items.push_back( item );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadCloths( const CORE::CDataNode& sidecar, CAssetCloth::TClothVector& cloths )
{GUCEF_TRACE;

    static const char* const required[] = { "name", "mapping", "simVertexCount", "renderVertexCount" };
    return ReadSidecarFactList( sidecar, "cloths", required, sizeof( required ) / sizeof( required[ 0 ] ), cloths );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadGrooms( const CORE::CDataNode& sidecar, CAssetGroom::TGroomVector& grooms )
{GUCEF_TRACE;

    static const char* const required[] = { "name", "groups", "lods", "strandCount", "pointCount" };
    return ReadSidecarFactList( sidecar, "grooms", required, sizeof( required ) / sizeof( required[ 0 ] ), grooms );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadRigLogics( const CORE::CDataNode& sidecar, CAssetRigLogic::TRigLogicVector& rigLogics )
{GUCEF_TRACE;

    static const char* const required[] = { "name", "jointGroupCount", "psdEntryCount", "guiToRawCount", "rawToAnimatedMapCount", "blendShapeEntryCount" };
    return ReadSidecarFactList( sidecar, "rigLogics", required, sizeof( required ) / sizeof( required[ 0 ] ), rigLogics );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadBakedLighting( const CORE::CDataNode& sidecar, CAssetBakedLighting& bakedLighting )
{GUCEF_TRACE;

    bakedLighting = CAssetBakedLighting();
    const CORE::CDataNode* entry = sidecar.FindChild( "bakedLighting" );
    if ( GUCEF_NULL == entry )
        return true;
    return bakedLighting.Deserialize( *entry );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadPhysicalMaterials( const CORE::CDataNode& sidecar, CAssetPhysicalMaterial::TPhysicalMaterialVector& materials )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "physicalMaterials", materials );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadSubsurfaceProfiles( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetSubsurfaceProfile >& profiles )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "subsurfaceProfiles", profiles );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadLightProfiles( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetLightProfile >& profiles )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "lightProfiles", profiles );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadParameterCollections( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetParameterCollection >& collections )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "parameterCollections", collections );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadCurves( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetCurve >& curves )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "curves", curves );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadLookVolumes( const CORE::CDataNode& sidecar, CAssetLookVolume::TLookVolumeVector& volumes )
{GUCEF_TRACE;

    volumes.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "lookVolumes" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetLookVolume volume;
        if ( !volume.Deserialize( *entry ) )
            ok = false;
        volumes.push_back( volume );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadRuntimeVirtualTextureVolumes( const CORE::CDataNode& sidecar, CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector& volumes )
{GUCEF_TRACE;

    volumes.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "runtimeVirtualTextureVolumes" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetRuntimeVirtualTextureVolume volume;
        if ( !volume.Deserialize( *entry ) )
            ok = false;
        volumes.push_back( volume );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadLights( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetLight >& lights )
{GUCEF_TRACE;

    lights.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "lights" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetLight light;
        if ( !light.Deserialize( *entry ) )
            ok = false;
        lights.push_back( light );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadCameras( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetCamera >& cameras )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "cameras", cameras );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadSequences( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetSequence >& sequences )
{GUCEF_TRACE;

    return ReadSidecarList( sidecar, "sequences", sequences );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadEnvironment( const CORE::CDataNode& sidecar, CAssetEnvironment& environment )
{GUCEF_TRACE;

    environment = CAssetEnvironment();
    const CORE::CDataNode* entry = sidecar.FindChild( "environment" );
    if ( GUCEF_NULL == entry )
        return true;
    return environment.Deserialize( *entry );
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadTerrains( const CORE::CDataNode& sidecar           ,
                                  GUCEF::vector< CAssetTerrain >& terrains ,
                                  GUCEF::vector< Int32 >& nodes            )
{GUCEF_TRACE;

    terrains.clear();
    nodes.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "terrains" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetTerrain terrain;
        if ( !terrain.Deserialize( *entry ) )
            ok = false;
        terrains.push_back( terrain );
        nodes.push_back( entry->GetAttributeValueOrChildValueByName( "nodeIndex" ).AsInt32( -1 ) );
    }
    return ok;
}

bool
CConversionSidecar::ReadAudioEffects( const CORE::CDataNode& sidecar, CAssetAudioEffect::TAudioEffectVector& effects, const CORE::CString& intermediateDir )
{GUCEF_TRACE;

    effects.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "audioEffects" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetAudioEffect effect;
        if ( !effect.Deserialize( *entry ) )
            ok = false;
        GUCEF::vector< CORE::CString > clips;
        if ( !intermediateDir.IsNULLOrEmpty() )
            effect.definition.GetClips( clips );
        for ( size_t c=0; c<clips.size(); ++c )
        {
            const CORE::CString located = LocateFile( intermediateDir, clips[ c ] );
            if ( !located.IsNULLOrEmpty() )
                effect.definition.ReplaceClip( clips[ c ], located );
        }
        effects.push_back( effect );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CConversionSidecar::LocateFile( const CORE::CString& intermediateDir, const CORE::CString& recordedPath )
{GUCEF_TRACE;

    const VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = CVfsPaths::Normalize( recordedPath );
    CORE::CString relative;
    if ( CVfsPaths::MakeRelative( intermediateDir, path, relative ) && !relative.IsNULLOrEmpty() )
        return vfs.FileExists( path ) ? path : CORE::CString::Empty;
    CORE::CString rest = path;
    while ( !rest.IsNULLOrEmpty() )
    {
        const CORE::CString candidate = CVfsPaths::Join( intermediateDir, rest );
        if ( vfs.FileExists( candidate ) )
            return candidate;
        const Int32 separator = rest.HasChar( '/', true );
        if ( separator < 0 )
            break;
        rest = rest.CutChars( (UInt32) separator + 1, true );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CConversionSidecar::ReadSoundEmitters( const CORE::CDataNode& sidecar, CAssetSoundEmitter::TSoundEmitterVector& emitters )
{GUCEF_TRACE;

    emitters.clear();
    const CORE::CDataNode* list = sidecar.FindChild( "soundEmitters" );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetSoundEmitter emitter;
        if ( !emitter.Deserialize( *entry ) )
            ok = false;
        emitters.push_back( emitter );
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
