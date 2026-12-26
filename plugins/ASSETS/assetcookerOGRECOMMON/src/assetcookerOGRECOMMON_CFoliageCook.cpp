/*
 *  assetcookerOGRECOMMON: Cooks the foliage types, the grass types and the instance batches of an asset of the intermediate into .gupfoliage and .gupinst files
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#include "assetcookerOGRECOMMON_CFoliageCook.h"

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SpawnerName = "proceduralFoliageSpawner";
static const char* const WindExtensionName = "GUCEF_foliage_wind";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The placement rule of the engine file for a rule of the intermediate, with the cooked scene of its mesh asset */
static SFX::CFoliageDefinition::SType
MakeType( const ASSETCONVERTER::CAssetFoliageType& source, const CORE::CString& resourcePath, const CORE::CString& sceneExtension )
{GUCEF_TRACE;

    SFX::CFoliageDefinition::SType type;
    type.name = source.name;
    type.source = source.mesh;
    type.mesh = CCookedAssetNames::SceneOf( resourcePath, source.mesh, sceneExtension );
    type.densityPerSquareMetre = source.density;
    type.radius = source.radius;
    type.scaling = (SFX::TFoliageScaling) source.scaling;
    for ( UInt32 a=0; a<3; ++a )
    {
        type.scaleMin[ a ] = source.scaleMin[ a ];
        type.scaleMax[ a ] = source.scaleMax[ a ];
    }
    type.alignToNormal = source.alignToNormal;
    type.alignMaxAngle = source.alignMaxAngle;
    type.randomYaw = source.randomYaw;
    type.randomPitchAngle = source.randomPitchAngle;
    type.groundSlopeMin = source.groundSlopeMin;
    type.groundSlopeMax = source.groundSlopeMax;
    type.heightMin = source.heightMin;
    type.heightMax = source.heightMax;
    type.zOffsetMin = source.zOffsetMin;
    type.zOffsetMax = source.zOffsetMax;
    type.visibleFrom = source.cullStart;
    type.visibleTo = source.cullEnd;
    type.windDisableDistance = source.windDisableDistance;
    type.castShadows = source.castShadows;
    type.collisionProfile = source.collisionProfile;
    type.includeLayers = source.includeLayers;
    type.excludeLayers = source.excludeLayers;
    type.minimumLayerWeight = source.minimumLayerWeight;
    type.minimumExclusionLayerWeight = source.minimumExclusionLayerWeight;
    type.useGrid = source.useGrid;
    type.placementJitter = source.placementJitter;
    type.extras = source.extras;
    return type;
}

/*-------------------------------------------------------------------------*/

/** Adds the spawners of a node (children named after SpawnerName) to 'spawners' */
static void
CollectSpawners( const CORE::CDataNode& extras, GUCEF::vector< CORE::CDataNode >& spawners )
{GUCEF_TRACE;

    const CORE::CString prefix = SpawnerName;
    for ( const CORE::CDataNode* child = extras.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetName().Length() >= prefix.Length() && child->GetName().SubstrFromRange( 0, prefix.Length() ) == prefix )
            spawners.push_back( *child );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFoliageCook::CFoliageCook( const ASSETCONVERTER::CAssetScene& scene     ,
                            COutputNames& names                          ,
                            const CORE::CString& resourcePath            ,
                            ASSETCONVERTER::CConversionReport& report ,
                            const CORE::CString& sourceName        )
    : m_scene( scene )
    , m_names( names )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_foliageTypes( scene.m_foliageTypes )
    , m_grassTypes( scene.m_grassTypes )
    , m_batchMetadata()
    , m_spawners()
    , m_files()
    , m_foliageFile()
    , m_batchFile()
    , m_isBatchFileWanted( true )
    , m_meshFiles()
    , m_codec( CDataObjectCook::DefaultCodec )
{GUCEF_TRACE;

    CollectSpawners( scene.m_extras, m_spawners );
}

/*-------------------------------------------------------------------------*/

void
CFoliageCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    if ( m_foliageTypes.empty() && m_grassTypes.empty() )
    {
        if ( !ASSETCONVERTER::CConversionSidecar::ReadFoliageTypes( sidecar, m_foliageTypes, m_grassTypes ) )
            m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "a foliage type or grass type of the sidecar cannot be read" );
    }
    if ( !ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, m_batchMetadata ) )
        m_report.AddWarning( m_sourceName, m_names.GetAssetStem(), "the metadata of an instance batch of the sidecar cannot be read" );
    if ( m_spawners.empty() )
    {
        const CORE::CDataNode* extras = sidecar.FindChild( "extras" );
        if ( GUCEF_NULL != extras )
            CollectSpawners( *extras, m_spawners );
    }
}

/*-------------------------------------------------------------------------*/

void
CFoliageCook::SetBatchFileWanted( bool wanted )
{GUCEF_TRACE;

    m_isBatchFileWanted = wanted;
}

/*-------------------------------------------------------------------------*/

void
CFoliageCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CFoliageCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFoliageCook::GetFoliageFile( void ) const
{GUCEF_TRACE;

    return m_foliageFile;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector&
CFoliageCook::GetGrassTypes( void ) const
{GUCEF_TRACE;

    return m_grassTypes;
}

/*-------------------------------------------------------------------------*/

void
CFoliageCook::SetMeshFiles( const CIScenePropertySink::TNameMap& meshFiles )
{GUCEF_TRACE;

    m_meshFiles = meshFiles;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFoliageCook::MeshOf( const CORE::CString& source, const CORE::CString& prefab, Int32 mesh, const CORE::CString& subject )
{GUCEF_TRACE;

    // a prefab of this scene (an embedded mesh template) is cooked to a scene file next to the scene of the asset
    if ( !prefab.IsNULLOrEmpty() )
    {
        const CORE::CString stem = COutputNames::PrefabSceneStem( prefab );
        if ( !stem.IsNULLOrEmpty() )
            return ASSETCONVERTER::CVfsPaths::Join( m_names.GetAssetFolder(), stem + "." + m_names.GetSceneExtension() );
    }
    if ( !source.IsNULLOrEmpty() )
    {
        const CORE::CString scene = CCookedAssetNames::SceneOf( m_resourcePath, source, m_names.GetSceneExtension() );
        if ( !scene.IsNULLOrEmpty() )
            return scene;
    }
    if ( mesh >= 0 )
    {
        CIScenePropertySink::TNameMap::const_iterator meshFile = m_meshFiles.find( (UInt32) mesh );
        if ( meshFile != m_meshFiles.end() )
            return (*meshFile).second;
    }
    m_report.AddWarning( m_sourceName, subject, "the mesh asset of the instances cannot be named: kept with an empty mesh" );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageCook::WriteDefinition( const CORE::CString::StringVector& materialNames, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    SFX::CFoliageDefinition definition;
    CORE::CString::StringVector references;
    for ( size_t t=0; t<m_foliageTypes.size(); ++t )
    {
        definition.types.push_back( MakeType( m_foliageTypes[ t ], m_resourcePath, m_names.GetSceneExtension() ) );
        if ( definition.types.back().mesh.IsNULLOrEmpty() )
            m_report.AddWarning( m_sourceName, m_foliageTypes[ t ].name, "the mesh asset of the foliage type cannot be named: kept with an empty mesh" );
        else
            references.push_back( definition.types.back().mesh );
    }
    for ( size_t g=0; g<m_grassTypes.size(); ++g )
    {
        SFX::CFoliageDefinition::SGrassType grass;
        grass.name = m_grassTypes[ g ].name;
        grass.extras = m_grassTypes[ g ].extras;
        for ( size_t v=0; v<m_grassTypes[ g ].varieties.size(); ++v )
        {
            grass.varieties.push_back( MakeType( m_grassTypes[ g ].varieties[ v ], m_resourcePath, m_names.GetSceneExtension() ) );
            if ( grass.varieties.back().mesh.IsNULLOrEmpty() )
                m_report.AddWarning( m_sourceName, m_grassTypes[ g ].name, "the mesh asset of a variety of the grass type cannot be named: kept with an empty mesh" );
            else
                references.push_back( grass.varieties.back().mesh );
        }
        definition.grassTypes.push_back( grass );
    }
    for ( size_t s=0; s<m_spawners.size(); ++s )
        definition.spawners.AddChild( m_spawners[ s ] );
    for ( size_t m=0; m<m_scene.m_materials.size() && m<materialNames.size(); ++m )
    {
        const CORE::CDataNode* extension = m_scene.m_materials[ m ].m_extensions.FindChild( WindExtensionName );
        if ( GUCEF_NULL == extension )
            continue;
        CORE::CDataNode* wind = definition.wind.AddChild( *extension );
        if ( GUCEF_NULL != wind )
            wind->SetName( materialNames[ m ] );
    }

    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, m_names.GetAssetStem(), "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the foliage definition is not written" );
        return false;
    }
    const CORE::CString file = m_names.MakeFileName( m_names.GetAssetStem(), CORE::CString( SFX::CFoliageDefinition::FileExtension ) + "." + m_codec, "asset" );
    CORE::CString problem;
    CORE::CDataNode document;
    if ( !definition.Validate( problem ) || !definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        m_report.AddError( m_sourceName, file, "the foliage definition cannot be made: " + problem );
        return false;
    }
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ASSETCONVERTER::CDataFileCodec::ToBuffer( document, file, bytes ) )
    {
        m_report.AddError( m_sourceName, file, "the file cannot be written with the codec \"" + m_codec + "\"" );
        return false;
    }
    if ( !addFile( context, file, bytes, references ) )
        return false;
    m_foliageFile = file;
    m_files.push_back( file );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageCook::WriteBatches( CIScenePropertySink& sceneSink, const CORE::CString::StringVector& materialNames, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    const CORE::CString file = m_names.MakeFileName( m_names.GetAssetStem(), SFX::CInstanceBatchFile::FileExtension, "asset" );
    SFX::CInstanceBatchFile batchFile;
    CORE::CString::StringVector references;
    GUCEF::map< UInt32, UInt32 > perNode;
    for ( size_t b=0; b<m_scene.m_instanceBatches.size(); ++b )
    {
        const ASSETCONVERTER::CAssetInstanceBatch& own = m_scene.m_instanceBatches[ b ];
        const ASSETCONVERTER::CAssetInstanceBatch& batch = b < m_batchMetadata.size() ? m_batchMetadata[ b ] : own;
        const CORE::CString nodeName = own.node < m_scene.m_nodes.size() ? m_scene.m_nodes[ own.node ].name : CORE::CString::Empty;

        SFX::CInstanceBatchFile::SBatch out;
        out.name = batch.name.IsNULLOrEmpty() ? nodeName : batch.name;
        out.source = batch.source;
        CORE::CString meshSource = batch.source;
        if ( meshSource.IsNULLOrEmpty() && batch.foliageType >= 0 && (size_t) batch.foliageType < m_foliageTypes.size() )
            meshSource = m_foliageTypes[ batch.foliageType ].mesh;
        if ( out.source.IsNULLOrEmpty() )
            out.source = meshSource;
        out.mesh = MeshOf( meshSource, batch.prefab, batch.mesh, out.name.IsNULLOrEmpty() ? CORE::CString( "instance batch " + CORE::UInt32ToString( (UInt32) b ) ) : out.name );
        if ( !out.mesh.IsNULLOrEmpty() )
            references.push_back( out.mesh );
        for ( size_t o=0; o<batch.overrideMaterials.size(); ++o )
        {
            CORE::CString cooked;
            for ( size_t m=0; m<m_scene.m_materials.size() && m<materialNames.size() && cooked.IsNULLOrEmpty(); ++m )
                if ( !batch.overrideMaterials[ o ].IsNULLOrEmpty() && m_scene.m_materials[ m ].m_name == batch.overrideMaterials[ o ] )
                    cooked = materialNames[ m ];
            if ( cooked.IsNULLOrEmpty() && !batch.overrideMaterials[ o ].IsNULLOrEmpty() )
                m_report.AddApproximation( m_sourceName, out.name, "the material " + batch.overrideMaterials[ o ] + " of the instances is not a material of this asset: the instances keep the material of their mesh" );
            out.materials.push_back( cooked );
        }
        out.visibleFrom = batch.cullStart;
        out.visibleTo = batch.cullEnd;
        out.windDisableDistance = batch.windDisableDistance;
        out.castShadows = batch.castShadows;
        out.foliageType = batch.foliageType >= 0 && (size_t) batch.foliageType < m_foliageTypes.size() ? batch.foliageType : -1;
        out.transforms = own.transforms;
        SFX::CInstanceBatchFile::ComputeOriginAndBounds( out );
        batchFile.batches.push_back( out );

        const UInt32 count = own.GetInstanceCount();
        UInt32& seen = perNode[ own.node ];
        const CORE::CString suffix = seen > 0 ? "_" + CORE::UInt32ToString( seen + 1 ) : CORE::CString::Empty;
        ++seen;
        if ( m_isBatchFileWanted )
            sceneSink.SetNodeProperty( own.node, "str", "instanceBatchFile" + suffix, file );
        sceneSink.SetNodeProperty( own.node, "int", "instanceBatch" + suffix, CORE::UInt32ToString( (UInt32) b ) );
        sceneSink.SetNodeProperty( own.node, "int", "instanceCount" + suffix, CORE::UInt32ToString( count ) );
    }

    if ( !m_isBatchFileWanted )
        return true;
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( bytes );
    if ( !batchFile.Save( access ) )
    {
        m_report.AddError( m_sourceName, file, "the instance batches cannot be made" );
        return false;
    }
    if ( !addFile( context, file, bytes, references ) )
        return false;
    m_batchFile = file;
    m_files.push_back( file );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageCook::Cook( const CORE::CString::StringVector& materialNames, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    m_foliageFile.Clear();
    m_batchFile.Clear();

    bool hasWind = false;
    for ( size_t m=0; m<m_scene.m_materials.size() && !hasWind; ++m )
        hasWind = GUCEF_NULL != m_scene.m_materials[ m ].m_extensions.FindChild( WindExtensionName );
    const bool hasDefinition = !m_foliageTypes.empty() || !m_grassTypes.empty() || !m_spawners.empty() || hasWind;
    const bool hasBatches = !m_scene.m_instanceBatches.empty();
    if ( !hasDefinition && !hasBatches )
        return true;

    bool ok = true;
    if ( hasDefinition && !WriteDefinition( materialNames, addFile, context ) )
        ok = false;
    if ( hasBatches && !WriteBatches( sceneSink, materialNames, addFile, context ) )
        ok = false;

    UInt32 instances = 0;
    for ( size_t b=0; b<m_scene.m_instanceBatches.size(); ++b )
        instances += m_scene.m_instanceBatches[ b ].GetInstanceCount();
    m_report.AddInfo( m_sourceName, m_names.GetAssetStem(), CORE::UInt32ToString( (UInt32) m_scene.m_instanceBatches.size() ) + " instance batches, " + CORE::UInt32ToString( instances ) +
                      " instances, " + CORE::UInt32ToString( (UInt32) m_foliageTypes.size() ) + " foliage types" );
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
