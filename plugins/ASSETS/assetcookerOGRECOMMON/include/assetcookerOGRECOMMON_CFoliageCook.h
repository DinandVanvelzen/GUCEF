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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks the foliage of one asset of the intermediate (lengths in metres, angles in degrees, as the normaliser leaves
 *  them) into:
 *
 *    - <stem>.gupfoliage.<codec> (SFX::CFoliageDefinition; the data node codec of SetCodec(), the last extension names it) when the asset has foliage types, grass types, a procedural foliage spawner
 *      or a material with the extension GUCEF_foliage_wind: the types with the cooked scene of their mesh asset, the
 *      spawner as data and the wind descriptions by the cooked name of their material;
 *    - <stem>.gupinst (SFX::CInstanceBatchFile) when the asset has instance batches: every batch in the order of the scene,
 *      with the cooked scene of its mesh asset (CCookedAssetNames), the transforms relative to an origin of whole metres.
 *
 *  The node of a batch gets the properties "instanceBatchFile" (the resource name of the .gupinst),
 *  "instanceBatch" (the index in that file) and "instanceCount". A batch whose mesh asset cannot be named is kept with
 *  an empty mesh and reported. The foliage data of a scene read back from glTF is in the sidecar (SetSidecar()).
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CFoliageCook
{
    public:

    /**
     *  Receives a cooked file: the resource name, its bytes and the resource names of the files it references. False when
     *  it cannot be written.
     */
    typedef bool ( *TFileCallback )( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    CFoliageCook( const ASSETCONVERTER::CAssetScene& scene     ,
                  COutputNames& names                          ,
                  const CORE::CString& resourcePath            ,
                  ASSETCONVERTER::CConversionReport& report ,
                  const CORE::CString& sourceName        );

    /**
     *  The foliage types and grass types of the sidecar when the scene has none, the metadata of its instance batches (by
     *  index; the node and the transforms stay those of the scene) and a spawner of its extras when the scene has none.
     */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /**
     *  Writes the files through 'addFile' and sets the node properties of the batches on 'sceneSink' (before it writes).
     *  'materialNames' are the cooked names of the materials of the scene. False when a file cannot be made.
     */
    bool Cook( const CORE::CString::StringVector& materialNames, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context );

    /**
     *  Whether Cook() writes the .gupinst of the batches (by default). The batch nodes get the properties "instanceBatch" and
     *  "instanceCount" either way; "instanceBatchFile" only comes with the file. The instance expansion output "expanded" leaves it out.
     */
    void SetBatchFileWanted( bool wanted );

    /** The mesh file of a mesh of the scene (by its index), for the batches that show it; without one such a batch is kept with an empty mesh and reported */
    void SetMeshFiles( const CIScenePropertySink::TNameMap& meshFiles );

    /** The data node codec of the .gupfoliage file (the cook setting dataObjectCodec); CDataObjectCook::DefaultCodec until set. Before Cook() */
    void SetCodec( const CORE::CString& codec );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    /** The resource name of the .gupfoliage.<codec> the last Cook() wrote; empty when it wrote none */
    const CORE::CString& GetFoliageFile( void ) const;

    /** The grass types of the definition (those of the scene, else of the sidecar), as the definition lists them */
    const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& GetGrassTypes( void ) const;

    private:

    typedef GUCEF::vector< CORE::CDataNode > TDataNodeVector;

    bool WriteDefinition( const CORE::CString::StringVector& materialNames, TFileCallback addFile, void* context );

    bool WriteBatches( CIScenePropertySink& sceneSink, const CORE::CString::StringVector& materialNames, TFileCallback addFile, void* context );

    CORE::CString MeshOf( const CORE::CString& source, const CORE::CString& prefab, Int32 mesh, const CORE::CString& subject );

    CFoliageCook( const CFoliageCook& src );              /**< not implemented */
    CFoliageCook& operator=( const CFoliageCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    ASSETCONVERTER::CAssetFoliageType::TFoliageTypeVector m_foliageTypes;
    ASSETCONVERTER::CAssetGrassType::TGrassTypeVector m_grassTypes;
    ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector m_batchMetadata;
    TDataNodeVector m_spawners;
    CORE::CString::StringVector m_files;
    CORE::CString m_foliageFile;
    CORE::CString m_batchFile;
    bool m_isBatchFileWanted;
    CIScenePropertySink::TNameMap m_meshFiles;
    CORE::CString m_codec;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */
