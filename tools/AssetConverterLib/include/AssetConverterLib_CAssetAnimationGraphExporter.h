/*
 *  AssetConverterLib: writes the animation graphs of a scene into the intermediate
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

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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
 *  The animation graph step of a conversion, run by the pipeline for a scene that has animation graphs, after the
 *  animation exporter and before the sidecar. It writes per graph
 *  "<stem>.animgraphs/<graph name>.animgraph.json" (the file name made by CAssetAnimationExporter::MakeFileName, a name
 *  that is taken gets a numeric suffix), the form ANIMATION::CAnimationGraphDefinition reads.
 *
 *  The clip tokens of a graph are replaced by absolute VFS paths of the intermediate. A clip of another asset is the file
 *  that asset's conversion writes (PredictClipPath(): the clip exporter names a clip file after the animation name and
 *  numbers duplicates within one asset, so a duplicate name of another asset is not predicted). A clip of this asset is
 *  the file the clip exporter recorded in the "animation"/"clips" facts of the scene rig (a facts entry whose "name" or
 *  "take" is the animation name), else the prediction. Every clip path is a reference of the graph file in the report.
 *  A clip file that is not written (skeleton missing, conversion failed) shows when the graph is loaded with its clips.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetAnimationGraphExporter
{
    public:

    static const CORE::CString FolderSuffix;        /**< ".animgraphs" */
    static const CORE::CString FileSuffix;          /**< ".animgraph.json" */
    static const UInt32 Version = 1;

    /** Whether the scene has graphs */
    static bool AppliesTo( const CAssetScene& scene );

    /** The clip file the clip exporter writes for the animation 'animationName' of the asset 'assetPath' */
    static CORE::CString PredictClipPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& animationName );

    /**
     *  The graph file that Export() writes for the graph 'graphName' of the asset 'assetPath': the first graph of that
     *  name in the asset (a name that is taken within one asset gets a numeric suffix, which is not predicted).
     *  An empty 'intermediateDir' gives the path relative to the intermediate root.
     */
    static CORE::CString PredictGraphPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& graphName );

    /**
     *  Writes every graph of the scene. A graph that the runtime does not accept (CAnimationGraphDefinition::Read) is an
     *  error of the asset that names the problem, and nothing is written for it. Sets exportedPath of the graphs written.
     *  @return false when a file cannot be written or a graph is invalid
     */
    static bool Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report );

    private:

    CAssetAnimationGraphExporter( void );
    ~CAssetAnimationGraphExporter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H ? */
