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

#ifndef GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#include "assetcookerOGRE_CDotSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Expands the instance batches of one asset of the intermediate into DotScene nodes, for applications that load the cooked scene
 *  with a stock Ogre DotScene loader. The cook settings (the rules of the pack manifest) choose what is written:
 *
 *    - instanceBatchOutput: "batches" (the .gupinst only), "expanded" (the expansion only) or "both"
 *    - instanceExpansion: "entities" (a node and an entity per instance), "staticGeometry" (entities with static="<group>") or
 *      "instanceManager" (entities with instanced="<manager>", one per sub mesh)
 *    - instanceExpansionCellSize (metres, 64), instanceExpansionChunkInstances (16384), instanceManagerTechnique
 *      ("HWInstancingBasic", "ShaderBased", "TextureVTF", "HWInstancingVTF"), instanceManagerBatchSize (512)
 *
 *  The instances are sorted into cells (CInstanceCellPartition::SortIntoCells, cells of instanceExpansionCellSize metres counted
 *  from the node of the batch); a cell is a node "<stem>/<batch>/cell_<x>_<z>" (a cell above the ground plane is "cell_<x>_<y>_<z>", the
 *  parts of a cell that holds more instances than a chunk end in ".p<n>") with a child node "<stem>/<batch>/<index>" per instance,
 *  <batch> being the index of the batch. With the expanded output and no more instances in the scene than a chunk the cells are
 *  written inline below the node of the batch (CDotSceneWriter::SetNodeChildXml); otherwise (and always for "both") they go into the
 *  chunk files "<stem>.inst<batch>_<chunk>.scene", whose root nodes are cells relative to the node of the batch; a chunk holds whole
 *  cells up to instanceExpansionChunkInstances instances, a cell with more instances is split by index ranges. The entity of an
 *  instance has the unique name "<stem>/<batch>/<index>" (instanced entities have none: an instance manager names them).
 *  The manifest "<stem>.gupexp.<codec>" (format "gupexp", version 1; the codec is that of the cook setting "dataCodec", "json" by
 *  default) lists the chunks, the static geometry groups and the instance managers; the scene userData "instanceExpansion" names
 *  it. An application reads the manifest, creates the groups and managers it names, loads the scene, loads each chunk with
 *  SceneManager::getSceneNode( parentNode )->loadChildren( file ) and builds each static geometry (CInstanceExpansionLoader of
 *  pluginglueOGRE does this). No total is capped: any count is written over as many chunk files as it needs.
 *
 *  A batch of a mesh asset that is no single mesh (a prefab) gets nodes with the properties "prefabInstance" and "prefabScene" and
 *  no entity: stock loaders cannot draw it, and the report says so. The sub meshes of a mesh of another asset are not known to this
 *  cook: its instance manager is the first sub mesh and the report says so; the sub meshes of a mesh of this scene are those the
 *  mesh cooker makes (equal materials merged). An instance manager draws no mesh levels of detail and no material per instance.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CInstanceExpansionCook
{
    public:

    enum EOutput
    {
        OUTPUT_BATCHES = 0  ,
        OUTPUT_EXPANDED     ,
        OUTPUT_BOTH
    };

    enum EMethod
    {
        METHOD_ENTITIES = 0     ,
        METHOD_STATICGEOMETRY   ,
        METHOD_INSTANCEMANAGER
    };

    static const UInt32 DefaultChunkInstances = 16384;
    static const UInt32 DefaultManagerBatchSize = 512;

    class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SSettings
    {
        public:

        EOutput output;
        EMethod method;
        Float32 cellSize;                   /**< metres */
        UInt32 chunkInstances;              /**< instances per chunk file */
        CORE::CString technique;            /**< the instance manager technique */
        UInt32 managerBatchSize;            /**< instances per batch of an instance manager */

        SSettings( void );
    };

    typedef OGRECOMMON::CFoliageCook::TFileCallback TFileCallback;

    CInstanceExpansionCook( const ASSETCONVERTER::CAssetScene& scene     ,
                            OGRECOMMON::COutputNames& names                          ,
                            const CORE::CString& resourcePath            ,
                            ASSETCONVERTER::CConversionReport& report    );

    /**
     *  Reads the settings from the cook settings of the pack (the settings node of CCookSettings); a value that is not valid keeps
     *  the default and is reported. Also takes the codec of the manifest from "dataCodec".
     */
    void SetSettings( const CORE::CDataNode& cookSettings );

    /** The metadata of the instance batches (by index) and the foliage types of the sidecar, as OGRECOMMON::CFoliageCook::SetSidecar() reads them */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The resource names of the cooked meshes of the scene, by mesh index of the scene; an empty entry is a mesh that was not cooked (as a single mesh) */
    void SetSceneMeshNames( const CORE::CString::StringVector& meshNames );

    /** The asset paths known to be no single mesh (nested prefabs) */
    void SetNotMeshAssets( const CORE::CString::StringVector& assets );

    /** The names the DotScene writer gives the nodes of the scene (CDotSceneWriter::PreviewNodeNames()): the chunks name the node of their batch */
    void SetNodeNames( const CDotSceneWriter::TNameMap& nodeNames );

    const SSettings& GetSettings( void ) const;

    /** Whether the .gupinst of the batches is written: the output is "batches" or "both" */
    bool IsBatchFileWanted( void ) const;

    /** Whether the expansion is written: the output is "expanded" or "both" */
    bool IsExpansionWanted( void ) const;

    /**
     *  Writes the expansion through 'addFile' and sets the node properties on 'dotScene' (before it writes). 'materialNames' are the
     *  cooked names of the materials of the scene. False when a file cannot be made.
     */
    bool Cook( const CORE::CString::StringVector& materialNames, CDotSceneWriter& dotScene, TFileCallback addFile, void* context );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    /** The resource name of the .gupexp the last Cook() wrote; empty when it wrote none */
    const CORE::CString& GetManifestFile( void ) const;

    private:

    /** Everything one batch needs: where its mesh is, the sub meshes of the manager, the materials */
    class CBatchPlan;

    bool ResolveBatch( UInt32 index, const CORE::CString::StringVector& materialNames, CBatchPlan& plan );

    CInstanceExpansionCook( const CInstanceExpansionCook& src );            /**< not implemented */
    CInstanceExpansionCook& operator=( const CInstanceExpansionCook& src ); /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    SSettings m_settings;
    CORE::CString::StringVector m_files;
    CORE::CString m_manifestFile;
    CORE::CString m_codec;
    ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector m_batchMetadata;
    ASSETCONVERTER::CAssetFoliageType::TFoliageTypeVector m_foliageTypes;
    CORE::CString::StringVector m_sceneMeshNames;
    CORE::CString::StringVector m_notMeshAssets;
    CDotSceneWriter::TNameMap m_nodeNames;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H ? */
