/*
 *  assetpluginUNREAL: Joins the landscape sections of the packages of one landscape into a terrain of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#include "assetpluginUNREAL_CUnrealLandscapeSection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#include "AssetConverterLib_CAssetTerrain.h"
#define ASSETCONVERTERLIB_CASSETTERRAIN_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */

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
 *  Joins the sections of one landscape (all with the same landscape guid) into one CAssetTerrain, in the axes and centimetres of
 *  Unreal (the normaliser converts them). The grid is the union of all components: its origin is the smallest section base, a
 *  vertex shared by components takes the value of the first component that holds it. Vertices of cells that no component covers
 *  are filled with the height of the nearest vertex of their row (of the nearest filled row when the row holds none), get no
 *  weight and become holes; the assembler reports the cells.
 *
 *  Written below 'folder' (a VFS folder, made when needed), with the actor name as prefix: "<name>_height.r16" (16 bit little
 *  endian), "<name>_<layer>_weight.png" per layer that has weight (8 bit grey, one texel per vertex, rows from the top) and
 *  "<name>_holes.png" when the landscape has holes (the visibility layer, and the vertices of missing cells; 255 is a hole).
 *
 *  The layer names come from the layer info package when the resolver finds it (LayerName, else the object name without the
 *  suffix "_LayerInfo"), else from the object path in the same way. A layer info that is the visibility layer of the engine
 *  becomes the holes. heightScale = scale Z / 128 and heightBias = -32768 * scale Z / 128 (a sample s is
 *  (s - 32768) / 128 landscape units of scale Z), spacing = scale X and Y of the root component. The node of the terrain sits at
 *  root location + root rotation * (root scale * smallest section base) and has the rotation of the root component.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeAssembler
{
    public:

    /** Whether a layer info path is the visibility layer of the engine (the hole mask) */
    static bool IsVisibilityLayer( const CORE::CString& layerInfoPath );

    /** The weights of the layers of a terrain: per layer of CAssetTerrain::layers one byte per vertex (columns x rows, row 0 first), 255: weight 1 */
    typedef GUCEF::vector< GUCEF::vector< UInt8 > > TLayerWeightVector;

    /** 'layerWeights', when given, receives the weights that the weight pictures of the layers hold */
    static bool Assemble( const GUCEF::vector< CUnrealLandscapeSection >& sections ,
                          const CUnrealObjectPathResolver& resolver                ,
                          const CORE::CString& folder                              ,
                          ASSETCONVERTER::CAssetTerrain& terrain                   ,
                          Float64 nodeTranslation[ 3 ]                             ,
                          Float64 nodeQuat[ 4 ]                                    ,
                          ASSETCONVERTER::CConversionReport& report                ,
                          TLayerWeightVector* layerWeights = GUCEF_NULL            );

    private:
    CUnrealLandscapeAssembler( void );  /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H ? */
