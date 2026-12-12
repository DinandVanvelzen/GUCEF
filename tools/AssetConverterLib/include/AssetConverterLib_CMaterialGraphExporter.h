/*
 *  AssetConverterLib: the material graph step of a conversion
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

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The material graph step of a conversion, run by the pipeline before the exporter writes the intermediate, so the glTF
 *  carries the final extension. It
 *  - builds the graph of a material that has extensions the plain PBR path lacks (CMaterialGraphTemplateBuilder), when the
 *    setting "materialGraphTemplates" of the asset is true; the extension GUCEF_material_graph of that material then names the
 *    graph, with "textureBindings": for each texture name of the graph the index of the texture of the scene;
 *  - writes every graph of the scene as "<stem>.materialgraphs/<hash>.gupmatgraph.<codec>" (the codec is "json"; the file is
 *    read by the codec of its last extension, CDataFileCodec) and sets "graph" of the extensions that name it to the path of
 *    the file ("hash" keeps the hash).
 *  A graph that does not validate is an error of the asset and is not written.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMaterialGraphExporter
{
    public:

    static const CORE::CString FolderSuffix;        /**< ".materialgraphs" */
    static const CORE::CString KindExtension;       /**< "gupmatgraph" */
    static const CORE::CString CodecName;           /**< "json" */
    static const UInt32 Version = 1;

    /** Whether the scene has graphs, or the setting "materialGraphTemplates" asks for the graphs of the materials */
    static bool AppliesTo( const CAssetScene& scene );

    /** The file that Export() writes for the graph with the hash; an empty 'intermediateDir' gives the path relative to the intermediate root */
    static CORE::CString GetGraphPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& hash );

    /**
     *  Builds the template graph of every material that needs one and has none, and names it in the extension of the
     *  material. What the graph does not carry of the material is reported as approximation. The number of graphs made
     */
    static UInt32 AddTemplateGraphs( CAssetScene& scene, CConversionReport& report );

    /**
     *  Writes the graphs. A graph that does not validate is an error and is not written.
     *  @return false when a graph is invalid or a file cannot be written
     */
    static bool Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report );

    private:

    CMaterialGraphExporter( void );
    ~CMaterialGraphExporter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */
