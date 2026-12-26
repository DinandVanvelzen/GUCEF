/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#include "AssetConverterLib_CWeightChannelSampler.h"
#define ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#endif /* ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CSceneExtrasWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

namespace {

void
AddFloats( CORE::CDataNode& node, const CORE::CString& name, const Float32* values, UInt32 count )
{
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

}

/*-------------------------------------------------------------------------*/

CSceneExtrasWriter::CSceneExtrasWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_properties()
    , m_sceneProperties()
    , m_animationPrefixes()
    , m_virtualTextureVolumes()
    , m_particles()
    , m_morphTargets()
    , m_levelMeshes()
    , m_environment()
    , m_skyTextureFiles()
    , m_cameras()
    , m_decals()
    , m_decalArrays( GUCEF_NULL )
    , m_sockets()
    , m_materialNames()
    , m_resourcePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetNodeProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_properties[ node ][ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    SetNodeProperty( node, name, value );
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetLightProfile( UInt32 light, const CORE::CString& resourceName )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
        if ( m_scene.m_nodes[ n ].light == (Int32) light )
            SetNodeProperty( (UInt32) n, "lightProfile", resourceName );
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    m_sceneProperties[ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix )
{GUCEF_TRACE;

    m_animationPrefixes[ clip ] = prefix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneExtrasWriter::GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    TNameMap::const_iterator prefix = m_animationPrefixes.find( clip );
    const CORE::CString& ownName = m_scene.m_animations[ clip ].name;
    const CORE::CString clipName = ownName.IsNULLOrEmpty() ? "clip" + CORE::UInt32ToString( clip ) : ownName;
    return ( prefix == m_animationPrefixes.end() || (*prefix).second.IsNULLOrEmpty() ? CORE::CString::Empty : (*prefix).second + "/" ) + clipName + "/" + nodeName;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetRuntimeVirtualTextureVolumes( const OGRECOMMON::CRuntimeVirtualTexturePlan::TVolumeVector& volumes )
{GUCEF_TRACE;

    m_virtualTextureVolumes = volumes;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake )
{GUCEF_TRACE;

    SParticles& particles = m_particles[ node ];
    particles.templateName = templateName;
    particles.prewarm = prewarm;
    particles.startDelay = startDelay;
    particles.playOnAwake = playOnAwake;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetMorphTargets( UInt32 node, const CORE::CString& meshName, const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& restWeights )
{GUCEF_TRACE;

    SMorphTargets& targets = m_morphTargets[ node ];
    targets.meshName = meshName;
    targets.names = names;
    targets.restWeights = restWeights;
    targets.restWeights.resize( names.size(), 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetLevelMeshes( UInt32 node, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias, UInt32 shadowLevel )
{GUCEF_TRACE;

    SLevelMeshes& meshes = m_levelMeshes[ node ];
    meshes.levels = levels;
    OGRECOMMON::CLodTable::SortByHeight( meshes.levels );
    meshes.lodBias = lodBias;
    meshes.shadowLevel = shadowLevel;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetSkyTextureFiles( const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    m_skyTextureFiles = files;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment )
{GUCEF_TRACE;

    m_environment = environment;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras )
{GUCEF_TRACE;

    m_cameras = cameras;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetSockets( const ASSETCONVERTER::CAssetSocket::TSocketVector& sockets )
{GUCEF_TRACE;

    m_sockets = sockets;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CDecalArrayCook& arrays )
{GUCEF_TRACE;

    m_decals = decals;
    m_decalArrays = &arrays;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetMaterialNames( const CORE::CString::StringVector& materialNames )
{GUCEF_TRACE;

    m_materialNames = materialNames;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::SetResourcePath( const CORE::CString& resourcePath )
{GUCEF_TRACE;

    m_resourcePath = resourcePath;
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::WriteMorphTargets( UInt32 node, const CORE::CString& nodeName, CORE::CDataNode& entry )
{GUCEF_TRACE;

    GUCEF::map< UInt32, SMorphTargets >::const_iterator found = m_morphTargets.find( node );
    if ( found == m_morphTargets.end() || (*found).second.names.empty() )
        return;
    const SMorphTargets& targets = (*found).second;
    const UInt32 count = (UInt32) targets.names.size();
    CORE::CDataNode* morph = entry.AddChild( "morph", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* names = morph->AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 t=0; t<count; ++t )
        names->AddValueAsChild( CORE::CVariant( targets.names[ t ] ) );
    AddFloats( *morph, "weights", &targets.restWeights[ 0 ], count );

    CORE::CDataNode animations( "animations", GUCEF_DATATYPE_ARRAY );
    const ASSETCONVERTER::CMeshPreparation::TUInt32Vector nodes( 1, node );
    for ( size_t c=0; c<m_scene.m_animations.size(); ++c )
    {
        const ASSETCONVERTER::CAssetAnimation& clip = m_scene.m_animations[ c ];
        const ASSETCONVERTER::CAssetAnimationChannel* channel = ASSETCONVERTER::CMeshPreparation::FindWeightsChannel( clip, nodes );
        if ( GUCEF_NULL == channel )
            continue;
        CORE::CDataNode* animation = animations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        animation->SetAttribute( "name", GetAnimationName( (UInt32) c, nodeName ) );
        animation->SetAttribute( "length", clip.GetDuration() > 0.0f ? clip.GetDuration() : 0.0f );
        animation->SetAttribute( "loop", clip.loop );
        CORE::CDataNode* keys = animation->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        const ASSETCONVERTER::CWeightChannelSampler sampler( *channel, count );
        ASSETCONVERTER::CWeightChannelSampler::TFloatVector times;
        sampler.GetPlaybackTimes( times );
        GUCEF::vector< Float32 > weights( count, 0.0f );
        for ( size_t k=0; k<times.size(); ++k )
        {
            sampler.Sample( times[ k ], &weights[ 0 ] );
            CORE::CDataNode* key = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            key->SetAttribute( "time", times[ k ] < 0.0f ? 0.0f : times[ k ] );
            AddFloats( *key, "weights", &weights[ 0 ], count );
        }
    }
    if ( animations.HasChildren() )
        morph->AddChild( animations );
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::WriteAnimations( UInt32 node, const CORE::CString& nodeName, CORE::CDataNode& entry )
{GUCEF_TRACE;

    if ( m_scene.IsJoint( node ) )
        return;
    CORE::CDataNode animations( "animations", GUCEF_DATATYPE_ARRAY );
    const MATH::TFloat32Transform3D& rest = m_scene.m_nodes[ node ].transform;
    bool stepKeys = false;
    for ( size_t c=0; c<m_scene.m_animations.size(); ++c )
    {
        const ASSETCONVERTER::CAssetAnimation& clip = m_scene.m_animations[ c ];
        ASSETCONVERTER::CNodeAnimationSampler sampler( m_scene, clip, node );
        if ( !sampler.IsAnimated() )
            continue;
        stepKeys = stepKeys || sampler.HasStepKeys();
        CORE::CDataNode* animation = animations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        animation->SetAttribute( "name", GetAnimationName( (UInt32) c, nodeName ) );
        animation->SetAttribute( "length", clip.GetDuration() > 0.0f ? clip.GetDuration() : 0.0f );
        animation->SetAttribute( "loop", clip.loop );
        CORE::CDataNode* keys = animation->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
        ASSETCONVERTER::CNodeAnimationSampler::TFloatVector times;
        sampler.GetKeyTimes( times );
        sampler.AddCurveTimes( times );
        for ( size_t k=0; k<times.size(); ++k )
        {
            const MATH::TFloat32Transform3D offset = ASSETCONVERTER::CSceneMath::GetOffset( rest, sampler.Sample( times[ k ] ) );
            const Float32 position[ 3 ] = { offset.position.x, offset.position.y, offset.position.z };
            const Float32 rotation[ 4 ] = { offset.rotation.w, offset.rotation.x, offset.rotation.y, offset.rotation.z };
            const Float32 scale[ 3 ] = { offset.scale.x, offset.scale.y, offset.scale.z };
            CORE::CDataNode* key = keys->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            key->SetAttribute( "time", times[ k ] < 0.0f ? 0.0f : times[ k ] );
            AddFloats( *key, "position", position, 3 );
            AddFloats( *key, "rotation", rotation, 4 );
            AddFloats( *key, "scale", scale, 3 );
        }
    }
    if ( !animations.HasChildren() )
        return;
    entry.AddChild( animations );
    if ( stepKeys )
        m_report.AddApproximation( COgreNextCooker::TargetName, m_scene.m_nodes[ node ].name, "step keys of the node are played back linearly between their values" );
}

/*-------------------------------------------------------------------------*/

void
CSceneExtrasWriter::WriteNode( UInt32 node, const CSceneFormatWriter& format, const ASSETCONVERTER::CAssetPrefab* prefab, CORE::CDataNode& entry )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = m_scene.m_nodes[ node ];

    CORE::CDataNode userData( source.extras );
    userData.SetName( "userData" );
    GUCEF::map< UInt32, TPropertyMap >::const_iterator properties = m_properties.find( node );
    if ( properties != m_properties.end() )
        for ( TPropertyMap::const_iterator p = (*properties).second.begin(); p != (*properties).second.end(); ++p )
            userData.SetAttribute( (*p).first, (*p).second );
    if ( userData.GetAttCount() > 0 || userData.HasChildren() )
        entry.AddChild( userData );

    CORE::CString instance = source.prefabInstance;
    if ( instance.IsNULLOrEmpty() && GUCEF_NULL != prefab )
        for ( size_t i=0; i<prefab->instances.size() && instance.IsNULLOrEmpty(); ++i )
            if ( prefab->instances[ i ].node == node )
                instance = prefab->instances[ i ].sourcePrefab;
    if ( !instance.IsNULLOrEmpty() )
        entry.SetAttribute( "prefabInstance", instance );
    const CORE::CString referenced = format.GetReferencedMeshAsset( node );
    if ( !referenced.IsNULLOrEmpty() )
    {
        const CORE::CString sceneFile = OGRECOMMON::CCookedAssetNames::SceneOf( m_resourcePath, referenced, "scene.json" );
        if ( !sceneFile.IsNULLOrEmpty() )
            entry.SetAttribute( "prefabScene", sceneFile );
    }
    const CORE::CString skinNode = format.GetSkinNodeName( node );
    if ( !skinNode.IsNULLOrEmpty() )
        entry.SetAttribute( "skinNode", skinNode );

    GUCEF::map< UInt32, SParticles >::const_iterator particles = m_particles.find( node );
    if ( particles != m_particles.end() )
    {
        CORE::CDataNode* system = entry.AddChild( "particleSystem", GUCEF_DATATYPE_OBJECT );
        system->SetAttribute( "template", (*particles).second.templateName );
        system->SetAttribute( "prewarm", (*particles).second.prewarm );
        system->SetAttribute( "startDelay", (*particles).second.startDelay );
        system->SetAttribute( "playOnAwake", (*particles).second.playOnAwake );
    }

    const CORE::CString nodeName = (*format.GetNodeNames().find( node )).second;
    WriteMorphTargets( node, nodeName, entry );
    GUCEF::map< UInt32, SLevelMeshes >::const_iterator levelMeshes = m_levelMeshes.find( node );
    if ( levelMeshes != m_levelMeshes.end() )
    {
        if ( (*levelMeshes).second.shadowLevel > 0 )
            entry.SetAttribute( "shadowLevel", (*levelMeshes).second.shadowLevel );
        CORE::CDataNode* levels = entry.AddChild( "lodMeshes", GUCEF_DATATYPE_ARRAY );
        for ( size_t l=0; l<(*levelMeshes).second.levels.size(); ++l )
        {
            const OGRECOMMON::CLodLevel& level = (*levelMeshes).second.levels[ l ];
            CORE::CDataNode* data = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            data->SetAttribute( "mesh", level.GetManualMeshName() );
            data->SetAttribute( "screenRelativeHeight", level.GetScreenRelativeHeight() );
            data->SetAttribute( "strategyValue", OGRECOMMON::CLodTable::ToStrategyValue( level.GetScreenRelativeHeight(), (*levelMeshes).second.lodBias ) );
        }
    }

    WriteAnimations( node, nodeName, entry );

    if ( source.camera >= 0 && (size_t) source.camera < m_scene.m_cameras.size() )
    {
        const ASSETCONVERTER::CAssetCamera& camera = m_cameras.size() == m_scene.m_cameras.size() ? m_cameras[ source.camera ] : m_scene.m_cameras[ source.camera ];
        CORE::CDataNode data( "camera", GUCEF_DATATYPE_OBJECT );
        if ( camera.Serialize( data ) )
        {
            data.SetName( "camera" );
            entry.AddChild( data );
        }
    }
    if ( source.decal >= 0 && (size_t) source.decal < m_decals.size() )
    {
        const ASSETCONVERTER::CAssetDecal& decal = m_decals[ source.decal ];
        CORE::CDataNode data( "decal", GUCEF_DATATYPE_OBJECT );
        if ( decal.Serialize( data ) )
        {
            data.SetName( "decal" );
            if ( decal.material >= 0 && (size_t) decal.material < m_materialNames.size() )
                data.SetAttribute( "datablock", m_materialNames[ decal.material ] );
            const CORE::CString objectName = format.GetDecalName( node );
            const CDecalArrayCook::CPlacement* placement = GUCEF_NULL != m_decalArrays ? m_decalArrays->GetPlacement( (size_t) source.decal, node ) : GUCEF_NULL;
            if ( !objectName.IsNULLOrEmpty() && GUCEF_NULL != placement )
            {
                data.SetAttribute( "object", objectName );
                data.SetAttribute( "roughness", placement->GetRoughness() );
                data.SetAttribute( "metalness", placement->GetMetalness() );
                data.SetAttribute( "ignoreAlphaDiffuse", placement->IgnoresAlphaDiffuse() );
                data.SetAttribute( "changes", placement->GetChanges() );
                data.SetAttribute( "multiplies", placement->Multiplies() );
            }
            entry.AddChild( data );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneExtrasWriter::Write( const CSceneFormatWriter& format            ,
                           const ASSETCONVERTER::CAssetPrefab* prefab  ,
                           bool isScene                                ,
                           CORE::CDataNode& document                   )
{GUCEF_TRACE;

    document.Clear();
    document.SetName( "scene" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );

    CORE::CDataNode nodes( "nodes", GUCEF_DATATYPE_OBJECT );
    const CSceneFormatWriter::TNameMap& names = format.GetNodeNames();
    for ( CSceneFormatWriter::TNameMap::const_iterator i = names.begin(); i != names.end(); ++i )
    {
        CORE::CDataNode entry( (*i).second, GUCEF_DATATYPE_OBJECT );
        WriteNode( (*i).first, format, prefab, entry );
        if ( entry.GetAttCount() > 0 || entry.HasChildren() )
            nodes.AddChild( entry );
    }
    bool hasContent = nodes.HasChildren();
    if ( hasContent )
        document.AddChild( nodes );

    CORE::CString::StringSet v1Meshes;
    for ( GUCEF::map< UInt32, SMorphTargets >::const_iterator m = m_morphTargets.begin(); m != m_morphTargets.end(); ++m )
        if ( names.find( (*m).first ) != names.end() )
            v1Meshes.insert( (*m).second.meshName );
    if ( !v1Meshes.empty() )
    {
        CORE::CDataNode* list = document.AddChild( "v1Meshes", GUCEF_DATATYPE_ARRAY );
        for ( CORE::CString::StringSet::const_iterator m = v1Meshes.begin(); m != v1Meshes.end(); ++m )
            list->AddValueAsChild( CORE::CVariant( *m ) );
        hasContent = true;
    }

    CSceneFormatWriter::TInstancesVector batches;
    GUCEF::vector< CORE::CString::StringVector > instanceNodes;
    format.GetPrefabInstances( batches, instanceNodes );
    if ( !batches.empty() )
    {
        CORE::CDataNode* list = document.AddChild( "instanceBatches", GUCEF_DATATYPE_ARRAY );
        for ( size_t b=0; b<batches.size(); ++b )
        {
            CORE::CDataNode* data = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            data->SetAttribute( "prefabInstance", batches[ b ].prefabAsset );
            data->SetAttribute( "prefabScene", batches[ b ].prefabScene );
            CORE::CDataNode* nodeList = data->AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
            for ( size_t i=0; i<instanceNodes[ b ].size(); ++i )
                nodeList->AddValueAsChild( CORE::CVariant( instanceNodes[ b ][ i ] ) );
        }
        hasContent = true;
    }

    if ( isScene && !m_sockets.empty() )
    {
        CORE::CDataNode* sockets = document.AddChild( "sockets", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<m_sockets.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSocket& socket = m_sockets[ s ];
            CSceneFormatWriter::TNameMap::const_iterator node = names.find( socket.node );
            CORE::CDataNode* data = sockets->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            data->SetAttribute( "name", socket.name );
            data->SetAttribute( "node", node != names.end() ? (*node).second :
                                        ( socket.node < m_scene.m_nodes.size() ? m_scene.m_nodes[ socket.node ].name : CORE::CString::Empty ) );
            AddFloats( *data, "translation", socket.translation, 3 );
            AddFloats( *data, "rotation", socket.rotation, 4 );
            AddFloats( *data, "scale", socket.scale, 3 );
        }
        hasContent = true;
    }
    if ( isScene && !m_environment.IsEmpty() )
    {
        CORE::CDataNode environment( "environment", GUCEF_DATATYPE_OBJECT );
        if ( m_environment.Serialize( environment ) )
        {
            environment.SetName( "environment" );
            if ( !m_skyTextureFiles.empty() )
            {
                CORE::CDataNode files( "skyTextureFiles", GUCEF_DATATYPE_ARRAY );
                for ( size_t i=0; i<m_skyTextureFiles.size(); ++i )
                {
                    CORE::CDataNode file( "file", GUCEF_DATATYPE_STRING );
                    file.SetValue( m_skyTextureFiles[ i ] );
                    files.AddChild( file );
                }
                environment.AddChild( files );
            }
            document.AddChild( environment );
            hasContent = true;
        }
    }
    if ( isScene && !m_sceneProperties.empty() )
    {
        CORE::CDataNode* userData = document.AddChild( "userData", GUCEF_DATATYPE_OBJECT );
        for ( TPropertyMap::const_iterator p = m_sceneProperties.begin(); p != m_sceneProperties.end(); ++p )
            userData->SetAttribute( (*p).first, (*p).second );
        hasContent = true;
    }
    if ( isScene && !m_virtualTextureVolumes.empty() )
    {
        CORE::CDataNode* list = document.AddChild( "runtimeVirtualTextureVolumes", GUCEF_DATATYPE_ARRAY );
        for ( size_t v=0; v<m_virtualTextureVolumes.size(); ++v )
        {
            const OGRECOMMON::CRuntimeVirtualTextureVolume& volume = m_virtualTextureVolumes[ v ];
            CORE::CDataNode* data = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            data->SetAttribute( "name", volume.name );
            data->SetAttribute( "node", volume.nodeName );
            data->SetAttribute( "kind", volume.GetKindName() );
            if ( volume.resolution > 0 )
                data->SetAttribute( "resolution", volume.resolution );
            if ( volume.levels > 0 )
                data->SetAttribute( "levels", volume.levels );
            if ( volume.firstLevelSide > 0.0f )
                data->SetAttribute( "firstLevelSide", volume.firstLevelSide );
            if ( volume.mipCount > 0 )
                data->SetAttribute( "mips", volume.mipCount );
            if ( !volume.isCompressed )
                data->SetAttribute( "compressed", false );
            if ( !volume.terrainNodeName.IsNULLOrEmpty() )
                data->SetAttribute( "terrainNode", volume.terrainNodeName );
            AddFloats( *data, "size", volume.size, 3 );
            AddFloats( *data, "worldSize", volume.worldSize, 3 );
        }
        hasContent = true;
    }
    if ( hasContent )
        document.SetAttribute( "version", (UInt32) 1 );
    return hasContent;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
