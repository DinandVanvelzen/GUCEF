/*
 *  assetpluginUNREAL: Describes the wind of a material: its world position offset as data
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H
#include "assetpluginUNREAL_CUnrealMaterialGraph.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Describes what moves the vertices of a material (the WorldPositionOffset output of its graph) as the material extension
 *  "GUCEF_foliage_wind", a data node with
 *    - the attributes model ("simpleGrassWind", "pivotPainter2", "speedTree" or "custom") and additionalOffset (bool),
 *    - for simpleGrassWind the attributes intensity, speed and weight (the constant, or the value of the parameter after the
 *      material instance chain) and weightSource: "constant", "vertexColor.r|g|b|a|rgb", "uv<N>.x|y|z|w", "parameter:<name>"
 *      or "expression",
 *    - the child "parameters" (attributes: the scalar parameters of the expressions of the offset, with their values), the array
 *      "parameterCollections" (object paths) and the array "functions" (names of the material functions the offset calls).
 *  The vertex colours and the texture coordinates the weights come from stay in the mesh. The engine has no wind shader yet:
 *  the description is data.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealWindDescriptor
{
    public:

    /** The name of the material extension */
    static const char* const ExtensionName;

    /** Fills 'wind' (cleared first) when the WorldPositionOffset output of the graph is connected; false when it is not */
    static bool Describe( const CUnrealMaterialGraph& graph, const CUnrealResolvedMaterial& resolved, CORE::CDataNode& wind );

    /**
     *  Describe() and stores the result as the extension of 'out'. Without an offset graph (the material extension
     *  GUCEF_material_graph with the output worldPositionOffset) one approximation is reported for the material: the
     *  description is then the only form of the wind
     */
    static bool Apply( const CUnrealMaterialGraph& graph, const CUnrealResolvedMaterial& resolved, ASSETCONVERTER::CAssetMaterial& out,
                       ASSETCONVERTER::CConversionReport& report, bool hasOffsetGraph = false );

    private:
    CUnrealWindDescriptor( void );          /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H ? */
