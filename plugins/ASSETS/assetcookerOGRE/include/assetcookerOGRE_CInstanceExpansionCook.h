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

#ifndef GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#include "assetcookerOGRE_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#include "assetcookerOGRE_CDotSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#include "assetcookerOGRE_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H ? */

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
 *  The instances are sorted into cells (CInstanceCellPartition); a cell is a node "<batch>/cell_<x>_<z>" with a child node per
 *  instance. With the expanded output and no more instances than a chunk the cells are written inline below the node of the batch;
 *  otherwise (and always for "both") they go into the chunk files "<stem>.inst<batch>_<chunk>.scene", whose root nodes are cells
 *  relative to the node of the batch. The manifest "<stem>.gupexp" (format "gupexp", version 1) lists the chunks, the static
 *  geometry groups and the instance managers; the scene userData "instanceExpansion" names it. An application reads the manifest,
 *  creates the groups and managers it names, loads the scene, loads each chunk with SceneManager::getSceneNode( parentNode )->
 *  loadChildren( file ) and builds each static geometry. No total is capped: any count is written over as many chunk files as it needs.
 *
 *  STUB: filled in by the sub work package WS22f. Until then SetSettings() reads nothing, Cook() writes nothing and fails.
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

    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SSettings
    {
        EOutput output;
        EMethod method;
        Float32 cellSize;                   /**< metres */
        UInt32 chunkInstances;              /**< instances per chunk file */
        CORE::CString technique;            /**< the instance manager technique */
        UInt32 managerBatchSize;            /**< instances per batch of an instance manager */

        SSettings( void );
    };

    typedef CFoliageCook::TFileCallback TFileCallback;

    CInstanceExpansionCook( const ASSETCONVERTER::CAssetScene& scene     ,
                            COutputNames& names                          ,
                            const CORE::CString& resourcePath            ,
                            ASSETCONVERTER::CConversionReport& report    );

    /** Reads the settings from the cook settings of the pack (the settings node of CCookSettings) */
    void SetSettings( const CORE::CDataNode& cookSettings );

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

    CInstanceExpansionCook( const CInstanceExpansionCook& src );            /**< not implemented */
    CInstanceExpansionCook& operator=( const CInstanceExpansionCook& src ); /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    SSettings m_settings;
    CORE::CString::StringVector m_files;
    CORE::CString m_manifestFile;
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
