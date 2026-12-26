/*
 *  assetcookerOGRE: Cooks instance batches into plain DotScene nodes for loaders that know nothing of .gupinst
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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#include "assetcookerOGRE_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H
#include "assetcookerOGRE_CInstanceExpansionCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";
static const char* const ManifestFormat = "gupexp";
static const UInt32 ManifestVersion = 1;
static const UInt32 AllVisibilityFlags = 0xFFFFFFFF;        /**< the default visibility flags of an Ogre movable object */

const UInt32 CInstanceExpansionCook::DefaultChunkInstances;
const UInt32 CInstanceExpansionCook::DefaultManagerBatchSize;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Number( Float32 value )
{
    return ASSETCONVERTER::CCanonicalJson::FormatFloat32( value );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attribute( const char* name, const CORE::CString& value )
{
    return CORE::CString( " " ) + name + "=\"" + CDotSceneWriter::Escape( value ) + "\"";
}

/*-------------------------------------------------------------------------*/

static void
Line( CORE::CDynamicBuffer& text, UInt32 depth, const CORE::CString& line )
{
    for ( UInt32 i=0; i<depth; ++i )
        text.Append( "    ", 4 );
    if ( !line.IsNULLOrEmpty() )
        text.Append( line.C_String(), line.ByteSize() - 1 );
    text.Append( "\n", 1 );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Property( const char* type, const char* name, const CORE::CString& data )
{
    return "<property" + Attribute( "type", type ) + Attribute( "name", name ) + Attribute( "data", data ) + " />";
}

/*-------------------------------------------------------------------------*/

/** The name of a cell node: "<token>/cell_<x>_<z>", with the y of the cell between when it is not 0, and ".p<part>" for a part after the first */
static CORE::CString
MakeCellName( const CORE::CString& token, const PLUGINGLUE::OGRE::CInstanceCellPartition::SCellKey& key, UInt32 part )
{
    CORE::CString name = token + "/cell_" + CORE::Int32ToString( key.x ) + "_";
    if ( 0 != key.y )
        name += CORE::Int32ToString( key.y ) + "_";
    name += CORE::Int32ToString( key.z );
    if ( part > 0 )
        name += ".p" + CORE::UInt32ToString( part );
    return name;
}

/*-------------------------------------------------------------------------*/

static bool
IsWord( const CORE::CString& value, const char* word )
{
    return value.Equals( word, false );
}

/*-------------------------------------------------------------------------*/

/** A run of the instances of one cell: a cell with more instances than a chunk is split into several */
class CCellPart
{
    public:

    CCellPart( const PLUGINGLUE::OGRE::CInstanceCellPartition::SCellKey& key, UInt32 part, const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector& indices, size_t begin, size_t end )
        : m_key( key ), m_part( part ), m_indices( &indices ), m_begin( begin ), m_end( end ) {}

    const PLUGINGLUE::OGRE::CInstanceCellPartition::SCellKey& GetKey( void ) const { return m_key; }
    UInt32 GetPart( void ) const { return m_part; }
    size_t GetBegin( void ) const { return m_begin; }
    size_t GetEnd( void ) const { return m_end; }
    UInt32 GetIndex( size_t position ) const { return (*m_indices)[ position ]; }
    UInt32 GetInstanceCount( void ) const { return (UInt32) ( m_end - m_begin ); }

    private:

    PLUGINGLUE::OGRE::CInstanceCellPartition::SCellKey m_key;
    UInt32 m_part;
    const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* m_indices;
    size_t m_begin;
    size_t m_end;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Everything one batch needs: where its mesh is, the sub meshes of the managers, the materials; writes the node of an instance */
class CInstanceExpansionCook::CBatchPlan
{
    public:

    CBatchPlan( void ) : m_index( 0 ), m_node( 0 ), m_cullStart( 0.0f ), m_cullEnd( 0.0f ), m_castShadows( true ) {}

    /** The node of an instance: its transform, then its entity (or entities, one per sub mesh for an instance manager) or its prefab properties */
    void WriteInstance( CORE::CDynamicBuffer& text, UInt32 depth, EMethod method, const Float32* transform, UInt32 index ) const;

    private:

    friend class CInstanceExpansionCook;

    UInt32 m_index;
    UInt32 m_node;                                  /**< the node of the batch in the scene */
    CORE::CString m_token;                          /**< "<stem>/<batch index>": the name of the group and the base of the names of nodes and entities */
    CORE::CString m_mesh;                           /**< the cooked mesh the entities show; empty for the instances of a prefab asset */
    CORE::CString m_prefabAsset;                    /**< the asset path of a prefab asset the instances show; empty for a mesh */
    CORE::CString m_prefabScene;
    CORE::CString m_materialOfAllSlots;             /**< the material of every slot when all slots share one */
    CORE::CString m_materialList;                   /**< the ";" separated materials when the slots differ */
    Float32 m_cullStart;
    Float32 m_cullEnd;
    bool m_castShadows;
    CORE::CString::StringVector m_managerNames;     /**< per sub mesh the name of its instance manager */
    CORE::CString::StringVector m_managerMaterials; /**< per sub mesh its material */
};

/*-------------------------------------------------------------------------*/

CInstanceExpansionCook::SSettings::SSettings( void )
    : output( OUTPUT_BATCHES )
    , method( METHOD_ENTITIES )
    , cellSize( 64.0f )
    , chunkInstances( DefaultChunkInstances )
    , technique( "HWInstancingBasic" )
    , managerBatchSize( DefaultManagerBatchSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceExpansionCook::CInstanceExpansionCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                                OGRECOMMON::COutputNames& names                          ,
                                                const CORE::CString& resourcePath            ,
                                                ASSETCONVERTER::CConversionReport& report    )
    : m_scene( scene )
    , m_names( names )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_settings()
    , m_files()
    , m_manifestFile()
    , m_codec( OGRECOMMON::CDataObjectCook::DefaultCodec )
    , m_batchMetadata()
    , m_foliageTypes( scene.m_foliageTypes )
    , m_sceneMeshNames()
    , m_notMeshAssets()
    , m_nodeNames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetSettings( const CORE::CDataNode& cookSettings )
{GUCEF_TRACE;

    const CORE::CString subject = m_names.GetAssetStem();

    const CORE::CVariant& output = cookSettings.GetAttributeValueOrChildValueByName( "instanceBatchOutput" );
    if ( !output.IsNULLOrEmpty() )
    {
        const CORE::CString value = output.AsString();
        if ( IsWord( value, "batches" ) )
            m_settings.output = OUTPUT_BATCHES;
        else
        if ( IsWord( value, "expanded" ) )
            m_settings.output = OUTPUT_EXPANDED;
        else
        if ( IsWord( value, "both" ) )
            m_settings.output = OUTPUT_BOTH;
        else
            m_report.AddWarning( SourceName, subject, "the setting instanceBatchOutput is \"" + value + "\", not batches, expanded or both: the default (batches) stays" );
    }

    const CORE::CVariant& method = cookSettings.GetAttributeValueOrChildValueByName( "instanceExpansion" );
    if ( !method.IsNULLOrEmpty() )
    {
        const CORE::CString value = method.AsString();
        if ( IsWord( value, "entities" ) )
            m_settings.method = METHOD_ENTITIES;
        else
        if ( IsWord( value, "staticGeometry" ) )
            m_settings.method = METHOD_STATICGEOMETRY;
        else
        if ( IsWord( value, "instanceManager" ) )
            m_settings.method = METHOD_INSTANCEMANAGER;
        else
            m_report.AddWarning( SourceName, subject, "the setting instanceExpansion is \"" + value + "\", not entities, staticGeometry or instanceManager: the default (entities) stays" );
    }

    const CORE::CVariant& cellSize = cookSettings.GetAttributeValueOrChildValueByName( "instanceExpansionCellSize" );
    if ( !cellSize.IsNULLOrEmpty() )
    {
        const Float32 value = cellSize.AsFloat32( 0.0f );
        if ( value > 0.0f )
            m_settings.cellSize = value;
        else
            m_report.AddWarning( SourceName, subject, "the setting instanceExpansionCellSize is not above 0: the default (64) stays" );
    }

    const CORE::CVariant& chunk = cookSettings.GetAttributeValueOrChildValueByName( "instanceExpansionChunkInstances" );
    if ( !chunk.IsNULLOrEmpty() )
    {
        const UInt32 value = chunk.AsUInt32( 0 );
        if ( value > 0 )
            m_settings.chunkInstances = value;
        else
            m_report.AddWarning( SourceName, subject, "the setting instanceExpansionChunkInstances is not above 0: the default (16384) stays" );
    }

    const CORE::CVariant& technique = cookSettings.GetAttributeValueOrChildValueByName( "instanceManagerTechnique" );
    if ( !technique.IsNULLOrEmpty() )
    {
        static const char* const techniques[] = { "ShaderBased", "TextureVTF", "HWInstancingBasic", "HWInstancingVTF" };
        const CORE::CString value = technique.AsString();
        bool known = false;
        for ( UInt32 t=0; t<4 && !known; ++t )
            if ( IsWord( value, techniques[ t ] ) )
            {
                m_settings.technique = techniques[ t ];
                known = true;
            }
        if ( !known )
            m_report.AddWarning( SourceName, subject, "the setting instanceManagerTechnique is \"" + value + "\", not ShaderBased, TextureVTF, HWInstancingBasic or HWInstancingVTF: the default (HWInstancingBasic) stays" );
    }

    const CORE::CVariant& batchSize = cookSettings.GetAttributeValueOrChildValueByName( "instanceManagerBatchSize" );
    if ( !batchSize.IsNULLOrEmpty() )
    {
        const UInt32 value = batchSize.AsUInt32( 0 );
        if ( value > 0 )
            m_settings.managerBatchSize = value;
        else
            m_report.AddWarning( SourceName, subject, "the setting instanceManagerBatchSize is not above 0: the default (512) stays" );
    }

    m_codec = cookSettings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ).Lowercase();
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    if ( m_foliageTypes.empty() )
    {
        ASSETCONVERTER::CAssetGrassType::TGrassTypeVector grassTypes;
        if ( !ASSETCONVERTER::CConversionSidecar::ReadFoliageTypes( sidecar, m_foliageTypes, grassTypes ) )
            m_report.AddWarning( SourceName, m_names.GetAssetStem(), "a foliage type of the sidecar cannot be read" );
    }
    if ( !ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, m_batchMetadata ) )
        m_report.AddWarning( SourceName, m_names.GetAssetStem(), "the metadata of an instance batch of the sidecar cannot be read" );
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetSceneMeshNames( const CORE::CString::StringVector& meshNames )
{GUCEF_TRACE;

    m_sceneMeshNames = meshNames;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetNotMeshAssets( const CORE::CString::StringVector& assets )
{GUCEF_TRACE;

    m_notMeshAssets = assets;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetNodeNames( const CDotSceneWriter::TNameMap& nodeNames )
{GUCEF_TRACE;

    m_nodeNames = nodeNames;
}

/*-------------------------------------------------------------------------*/

const CInstanceExpansionCook::SSettings&
CInstanceExpansionCook::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::IsBatchFileWanted( void ) const
{GUCEF_TRACE;

    return OUTPUT_EXPANDED != m_settings.output;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::IsExpansionWanted( void ) const
{GUCEF_TRACE;

    return OUTPUT_BATCHES != m_settings.output;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::ResolveBatch( UInt32 index, const CORE::CString::StringVector& materialNames, CBatchPlan& plan )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetInstanceBatch& own = m_scene.m_instanceBatches[ index ];
    const ASSETCONVERTER::CAssetInstanceBatch& batch = index < m_batchMetadata.size() ? m_batchMetadata[ index ] : own;
    const CORE::CString subject = batch.name.IsNULLOrEmpty() ? CORE::CString( "instance batch " + CORE::UInt32ToString( index ) ) : batch.name;

    plan.m_index = index;
    plan.m_node = own.node;
    plan.m_token = m_names.GetAssetStem() + "/" + CORE::UInt32ToString( index );
    plan.m_cullStart = batch.cullStart;
    plan.m_cullEnd = batch.cullEnd;
    plan.m_castShadows = batch.castShadows;

    // the cooked materials that replace those of the mesh, per slot
    CORE::CString::StringVector overrides;
    for ( size_t o=0; o<batch.overrideMaterials.size(); ++o )
    {
        CORE::CString cooked;
        for ( size_t m=0; m<m_scene.m_materials.size() && m<materialNames.size() && cooked.IsNULLOrEmpty(); ++m )
            if ( !batch.overrideMaterials[ o ].IsNULLOrEmpty() && m_scene.m_materials[ m ].m_name == batch.overrideMaterials[ o ] )
                cooked = materialNames[ m ];
        if ( cooked.IsNULLOrEmpty() && !batch.overrideMaterials[ o ].IsNULLOrEmpty() )
            m_report.AddApproximation( SourceName, subject, "the material " + batch.overrideMaterials[ o ] + " of the instances is not a material of this asset: the instances keep the material of their mesh" );
        overrides.push_back( cooked );
    }
    bool same = !overrides.empty();
    for ( size_t o=1; o<overrides.size() && same; ++o )
        same = overrides[ o ] == overrides[ 0 ];
    if ( same )
        plan.m_materialOfAllSlots = overrides[ 0 ];
    else
        for ( size_t o=0; o<overrides.size(); ++o )
            plan.m_materialList += ( 0 == o ? "" : ";" ) + overrides[ o ];

    // what the instances show: a mesh of another asset, a prefab asset, or a mesh of this scene
    CORE::CString source = batch.source;
    if ( source.IsNULLOrEmpty() && batch.foliageType >= 0 && (size_t) batch.foliageType < m_foliageTypes.size() )
        source = m_foliageTypes[ batch.foliageType ].mesh;
    bool ofThisScene = false;
    const CORE::CString prefabStem = OGRECOMMON::COutputNames::PrefabSceneStem( batch.prefab );
    if ( !prefabStem.IsNULLOrEmpty() )
    {
        // an embedded mesh template of this scene: the instances show the scene file of its prefab
        plan.m_prefabAsset = batch.prefab;
        plan.m_prefabScene = ASSETCONVERTER::CVfsPaths::Join( m_names.GetAssetFolder(), prefabStem + ".scene" );
    }
    else
    if ( !source.IsNULLOrEmpty() )
    {
        bool isMesh = true;
        for ( size_t a=0; a<m_notMeshAssets.size() && isMesh; ++a )
            isMesh = !( m_notMeshAssets[ a ] == source );
        if ( isMesh )
        {
            plan.m_mesh = OGRECOMMON::CCookedAssetNames::MeshOf( m_resourcePath, source, CORE::CString::Empty );
        }
        else
        {
            plan.m_prefabAsset = source;
            plan.m_prefabScene = OGRECOMMON::CCookedAssetNames::SceneOf( m_resourcePath, source );
        }
        if ( plan.m_mesh.IsNULLOrEmpty() && plan.m_prefabScene.IsNULLOrEmpty() )
        {
            m_report.AddWarning( SourceName, subject, "the mesh asset of the instances cannot be named: the instances are not expanded" );
            return false;
        }
    }
    else
    if ( batch.mesh >= 0 && (size_t) batch.mesh < m_scene.m_meshes.size() && (size_t) batch.mesh < m_sceneMeshNames.size() && !m_sceneMeshNames[ batch.mesh ].IsNULLOrEmpty() )
    {
        plan.m_mesh = m_sceneMeshNames[ batch.mesh ];
        ofThisScene = true;
    }
    else
    {
        m_report.AddWarning( SourceName, subject, "the mesh of the instances cannot be named: the instances are not expanded" );
        return false;
    }

    if ( !plan.m_prefabScene.IsNULLOrEmpty() )
    {
        m_report.AddWarning( SourceName, subject, "the instances show the prefab asset " + plan.m_prefabAsset + ", which a stock DotScene loader cannot draw: they are nodes with the properties prefabInstance and prefabScene" );
        return true;
    }

    if ( METHOD_INSTANCEMANAGER == m_settings.method )
    {
        if ( ofThisScene )
        {
            ASSETCONVERTER::CAssetMesh merged;
            ASSETCONVERTER::CMeshPreparation::MergeSubMeshesByMaterial( m_scene.m_meshes[ batch.mesh ], merged );
            for ( size_t s=0; s<merged.subMeshes.size(); ++s )
            {
                CORE::CString material = s < overrides.size() ? overrides[ s ] : CORE::CString::Empty;
                const Int32 slot = merged.subMeshes[ s ].m_materialIndex;
                if ( material.IsNULLOrEmpty() && slot >= 0 && (size_t) slot < materialNames.size() )
                    material = CMeshCooker::GetTintedMaterialName( materialNames[ slot ], merged.subMeshes[ s ] );
                plan.m_managerNames.push_back( plan.m_token + "/" + CORE::UInt32ToString( (UInt32) s ) );
                plan.m_managerMaterials.push_back( material );
            }
        }
        else
        {
            plan.m_managerNames.push_back( plan.m_token + "/0" );
            plan.m_managerMaterials.push_back( overrides.empty() ? CORE::CString::Empty : overrides[ 0 ] );
            m_report.AddApproximation( SourceName, subject, "the sub meshes of the mesh asset " + source + " are not known to this cook: only its first sub mesh is drawn by the instance manager" );
        }
        m_report.AddApproximation( SourceName, subject, "instance manager: the instances have no mesh levels of detail and no material of their own" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::CBatchPlan::WriteInstance( CORE::CDynamicBuffer& text, UInt32 depth, EMethod method, const Float32* transform, UInt32 index ) const
{GUCEF_TRACE;

    const CORE::CString name = m_token + "/" + CORE::UInt32ToString( index );
    Line( text, depth, "<node" + Attribute( "name", name ) + ">" );
    const Float32* position = transform;
    const Float32* rotation = transform + 3;
    const Float32* scale = transform + 7;
    if ( 0.0f != position[ 0 ] || 0.0f != position[ 1 ] || 0.0f != position[ 2 ] )
        Line( text, depth+1, "<position x=\"" + Number( position[ 0 ] ) + "\" y=\"" + Number( position[ 1 ] ) + "\" z=\"" + Number( position[ 2 ] ) + "\" />" );
    if ( 0.0f != rotation[ 0 ] || 0.0f != rotation[ 1 ] || 0.0f != rotation[ 2 ] || 1.0f != rotation[ 3 ] )
        Line( text, depth+1, "<rotation qx=\"" + Number( rotation[ 0 ] ) + "\" qy=\"" + Number( rotation[ 1 ] ) + "\" qz=\"" + Number( rotation[ 2 ] ) + "\" qw=\"" + Number( rotation[ 3 ] ) + "\" />" );
    if ( 1.0f != scale[ 0 ] || 1.0f != scale[ 1 ] || 1.0f != scale[ 2 ] )
        Line( text, depth+1, "<scale x=\"" + Number( scale[ 0 ] ) + "\" y=\"" + Number( scale[ 1 ] ) + "\" z=\"" + Number( scale[ 2 ] ) + "\" />" );

    if ( !m_prefabScene.IsNULLOrEmpty() )
    {
        Line( text, depth+1, "<userData>" );
        Line( text, depth+2, Property( "str", "prefabInstance", m_prefabAsset ) );
        Line( text, depth+2, Property( "str", "prefabScene", m_prefabScene ) );
        Line( text, depth+1, "</userData>" );
    }
    else
    if ( METHOD_INSTANCEMANAGER == method )
    {
        for ( size_t s=0; s<m_managerNames.size(); ++s )
        {
            CORE::CString entity = "<entity" + Attribute( "meshFile", m_mesh ) + Attribute( "instanced", m_managerNames[ s ] );
            if ( !m_managerMaterials[ s ].IsNULLOrEmpty() )
                entity += Attribute( "material", m_managerMaterials[ s ] );
            Line( text, depth+1, entity + " />" );
        }
    }
    else
    {
        CORE::CString entity = "<entity" + Attribute( "name", name ) + Attribute( "meshFile", m_mesh );
        if ( !m_castShadows )
            entity += Attribute( "castShadows", "false" );
        if ( METHOD_STATICGEOMETRY == method )
            entity += Attribute( "static", m_token );
        if ( !m_materialOfAllSlots.IsNULLOrEmpty() )
            entity += Attribute( "material", m_materialOfAllSlots );
        CORE::CString::StringVector properties;
        if ( !m_materialList.IsNULLOrEmpty() )
            properties.push_back( Property( "str", "materials", m_materialList ) );
        if ( m_cullEnd > 0.0f )
            properties.push_back( Property( "float", "renderingDistance", Number( m_cullEnd ) ) );
        if ( m_cullStart > 0.0f )
            properties.push_back( Property( "float", "renderingStart", Number( m_cullStart ) ) );
        if ( properties.empty() )
        {
            Line( text, depth+1, entity + " />" );
        }
        else
        {
            Line( text, depth+1, entity + ">" );
            Line( text, depth+2, "<userData>" );
            for ( size_t p=0; p<properties.size(); ++p )
                Line( text, depth+3, properties[ p ] );
            Line( text, depth+2, "</userData>" );
            Line( text, depth+1, "</entity>" );
        }
    }
    Line( text, depth, "</node>" );
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::Cook( const CORE::CString::StringVector& materialNames, CDotSceneWriter& dotScene, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    m_manifestFile = CORE::CString::Empty;
    if ( !IsExpansionWanted() || m_scene.m_instanceBatches.empty() )
        return true;

    const CORE::CString stem = m_names.GetAssetStem();
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( SourceName, stem, "the data node codec \"" + m_codec + "\" of the setting " + OGRECOMMON::CDataObjectCook::CodecSetting +
                           " is not registered: the instance expansion manifest is not written" );
        return false;
    }

    UInt32 total = 0;
    for ( size_t b=0; b<m_scene.m_instanceBatches.size(); ++b )
        total += m_scene.m_instanceBatches[ b ].GetInstanceCount();
    const bool inlineCells = OUTPUT_EXPANDED == m_settings.output && total <= m_settings.chunkInstances;

    CORE::CDataNode manifest( ManifestFormat, GUCEF_DATATYPE_OBJECT );
    manifest.SetAttribute( "format", CORE::CString( ManifestFormat ) );
    manifest.SetAttribute( "version", ManifestVersion );
    manifest.SetAttribute( "output", CORE::CString( OUTPUT_BOTH == m_settings.output ? "both" : "expanded" ) );
    manifest.SetAttribute( "method", CORE::CString( METHOD_ENTITIES == m_settings.method ? "entities" : ( METHOD_STATICGEOMETRY == m_settings.method ? "staticGeometry" : "instanceManager" ) ) );
    CORE::CDataNode* chunkList = manifest.AddChild( "chunks", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* groupList = manifest.AddChild( "staticGeometry", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* managerList = manifest.AddChild( "instanceManagers", GUCEF_DATATYPE_ARRAY );

    typedef PLUGINGLUE::OGRE::CInstanceCellPartition TPartition;
    bool ok = true;
    UInt32 expanded = 0;
    UInt32 chunkCount = 0;
    CORE::CString::StringVector chunkFiles;
    for ( size_t b=0; b<m_scene.m_instanceBatches.size(); ++b )
    {
        const ASSETCONVERTER::CAssetInstanceBatch& own = m_scene.m_instanceBatches[ b ];
        if ( 0 == own.GetInstanceCount() )
            continue;
        CBatchPlan plan;
        if ( !ResolveBatch( (UInt32) b, materialNames, plan ) )
            continue;
        CDotSceneWriter::TNameMap::const_iterator parent = m_nodeNames.find( plan.m_node );
        if ( !m_nodeNames.empty() && parent == m_nodeNames.end() )
        {
            m_report.AddWarning( SourceName, plan.m_token, "the node of the instance batch is not part of the cooked scene: the instances are not expanded" );
            continue;
        }

        SFX::CInstanceBatchFile::SBatch partitioned;
        partitioned.transforms = own.transforms;
        TPartition::TCellMap cells;
        if ( !TPartition::SortIntoCells( partitioned, m_settings.cellSize, cells ) )
        {
            m_report.AddError( SourceName, plan.m_token, "the instances cannot be sorted into cells" );
            ok = false;
            continue;
        }

        // the groups and managers of the batch
        if ( METHOD_STATICGEOMETRY == m_settings.method && plan.m_prefabScene.IsNULLOrEmpty() )
        {
            CORE::CDataNode* entry = groupList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", plan.m_token );
            entry->SetAttribute( "regionSize", m_settings.cellSize );
            entry->SetAttribute( "renderingDistance", plan.m_cullEnd );
            entry->SetAttribute( "castShadows", plan.m_castShadows );
            entry->SetAttribute( "visibilityFlags", AllVisibilityFlags );
        }
        for ( size_t m=0; m<plan.m_managerNames.size(); ++m )
        {
            // the sub mesh index of a manager is its place in the cooked mesh: the managers are made in that order
            CORE::CDataNode* entry = managerList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", plan.m_managerNames[ m ] );
            entry->SetAttribute( "mesh", plan.m_mesh );
            entry->SetAttribute( "subMesh", (UInt32) m );
            entry->SetAttribute( "technique", m_settings.technique );
            entry->SetAttribute( "instancesPerBatch", m_settings.managerBatchSize );
        }

        // the parts of the cells: a cell with more instances than a chunk is split by index ranges
        GUCEF::vector< CCellPart > parts;
        for ( TPartition::TCellMap::const_iterator c = cells.begin(); c != cells.end(); ++c )
        {
            const size_t count = (*c).second.size();
            UInt32 part = 0;
            for ( size_t begin=0; begin<count; begin+=m_settings.chunkInstances, ++part )
            {
                const size_t end = begin + m_settings.chunkInstances < count ? begin + m_settings.chunkInstances : count;
                const CCellPart item( (*c).first, part, (*c).second, begin, end );
                parts.push_back( item );
            }
        }

        CORE::CString::StringVector references;
        if ( !plan.m_mesh.IsNULLOrEmpty() )
            references.push_back( plan.m_mesh );
        CORE::CDynamicBuffer text;     // a string grows by what is appended: the many lines of a chunk need geometric growth
        text.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
        UInt32 chunkInstances = 0;
        UInt32 batchChunks = 0;
        const UInt32 cellDepth = inlineCells ? 0 : 2;
        for ( size_t p=0; p<=parts.size(); ++p )
        {
            const UInt32 count = p < parts.size() ? parts[ p ].GetInstanceCount() : 0;
            if ( !inlineCells && chunkInstances > 0 && ( p == parts.size() || chunkInstances + count > m_settings.chunkInstances ) )
            {
                // the chunk is complete: a scene file of cells relative to the node of the batch
                CORE::CDynamicBuffer document;
                document.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
                Line( document, 0, "<scene formatVersion=\"1.1\">" );
                Line( document, 1, "<nodes>" );
                document.Append( text );
                Line( document, 1, "</nodes>" );
                Line( document, 0, "</scene>" );
                const CORE::CString file = m_names.MakeFileName( stem + ".inst" + CORE::UInt32ToString( plan.m_index ) + "_" + CORE::UInt32ToString( batchChunks ), "scene", "expansion" );
                if ( !addFile( context, file, document, references ) )
                {
                    ok = false;
                }
                else
                {
                    m_files.push_back( file );
                    chunkFiles.push_back( file );
                    CORE::CDataNode* entry = chunkList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    entry->SetAttribute( "file", file );
                    entry->SetAttribute( "parentNode", m_nodeNames.empty() ? CORE::CString::Empty : (*parent).second );
                    entry->SetAttribute( "instances", chunkInstances );
                    ++chunkCount;
                }
                ++batchChunks;
                text.Clear();
                chunkInstances = 0;
            }
            if ( p == parts.size() )
                break;

            const CCellPart& item = parts[ p ];
            Line( text, cellDepth, "<node" + Attribute( "name", MakeCellName( plan.m_token, item.GetKey(), item.GetPart() ) ) + ">" );
            for ( size_t i=item.GetBegin(); i<item.GetEnd(); ++i )
            {
                const UInt32 index = item.GetIndex( i );
                plan.WriteInstance( text, cellDepth+1, m_settings.method, &own.transforms[ (size_t) index * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance ], index );
            }
            Line( text, cellDepth, "</node>" );
            chunkInstances += count;
        }
        if ( inlineCells )
            dotScene.SetNodeChildXml( plan.m_node, CORE::CString( static_cast< const char* >( text.GetConstBufferPtr() ), text.GetDataSize() ) );
        expanded += own.GetInstanceCount();
    }

    // the manifest
    const CORE::CString manifestFile = m_names.MakeFileName( stem, CORE::CString( ManifestFormat ) + "." + m_codec, "expansion" );
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ASSETCONVERTER::CDataFileCodec::ToBuffer( manifest, manifestFile, bytes ) )
    {
        m_report.AddError( SourceName, manifestFile, "the instance expansion manifest cannot be written with the codec \"" + m_codec + "\"" );
        return false;
    }
    if ( !addFile( context, manifestFile, bytes, chunkFiles ) )
        return false;
    m_manifestFile = manifestFile;
    m_files.push_back( manifestFile );
    dotScene.SetSceneProperty( "str", "instanceExpansion", manifestFile );
    m_report.AddInfo( SourceName, stem, CORE::UInt32ToString( expanded ) + " instances expanded as " + ( METHOD_ENTITIES == m_settings.method ? "entities" : ( METHOD_STATICGEOMETRY == m_settings.method ? "static geometry" : "instance manager entities" ) ) +
                      ( inlineCells ? " inline in the scene" : " in " + CORE::UInt32ToString( chunkCount ) + " chunk file(s)" ) );
    return ok;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CInstanceExpansionCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionCook::GetManifestFile( void ) const
{GUCEF_TRACE;

    return m_manifestFile;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
