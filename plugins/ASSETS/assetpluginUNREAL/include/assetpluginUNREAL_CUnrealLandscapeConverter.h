/*
 *  assetpluginUNREAL: Adds the landscapes of a level to the scene as terrains with their layer materials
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#include "assetpluginUNREAL_CUnrealLandscapeAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  Reads the landscape actors of a level and its external actor packages, joins the actors of one landscape (same landscape
 *  guid) into one terrain on a node of its own, and gives the layers the surfaces of the landscape material: a material per
 *  layer with the base colour, normal, roughness and occlusion textures the material reader found, and the repeat length
 *  spacing / uvPerQuad.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeConverter
{
    public:

    /**
     *  A terrain that AddToScene() added: its node, and the virtual textures (object paths, from the RuntimeVirtualTextures property of
     *  its landscape actors) that the landscape renders into. The caller that knows which volumes belong to the same placement of the
     *  level sets the range of volumes of the scene; the default is all of them.
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP STerrainLink
    {
        public:

        UInt32 node;
        CORE::CString name;
        CORE::CString::StringVector virtualTextures;
        UInt32 firstVolume;         /**< the first index in the runtimeVirtualTextureVolumes of the scene that belongs to the placement of the terrain */
        UInt32 endVolume;           /**< one past the last such index */

        STerrainLink( void );
    };
    typedef GUCEF::vector< STerrainLink > TTerrainLinkVector;

    /**
     *  @param packages the level and its external actor packages, not owned
     *  @param folder the VFS folder that receives the height, weight and texture files
     *  @param links receives per terrain added its node and virtual textures; NULL: not wanted
     *  @return the number of terrains added
     */
    static UInt32 AddToScene( const GUCEF::vector< CUnrealPackage* >& packages  ,
                              const CUnrealObjectPathResolver& resolver         ,
                              CIUnrealOodleProvider* provider                   ,
                              const CORE::CString& folder                       ,
                              Int32 parentNode                                  ,
                              ASSETCONVERTER::CAssetScene& scene                ,
                              ASSETCONVERTER::CConversionReport& report         ,
                              TTerrainLinkVector* links = GUCEF_NULL            );

    /** True when the package holds an actor of a landscape class */
    static bool HoldsLandscapeActor( const CUnrealPackage& package );

    /**
     *  The offset of a terrain layer (CAssetTerrainLayer::offset, metres) for the pan of the layer coordinates of a landscape material
     *  (MappingPanU, MappingPanV: texture repeats, added to the coordinates in texture units). The coordinates of a terrain layer are
     *  rotate( position + offset, rotation ) / repeatLength, so the offset is the pan in metres turned back by the rotation (radians).
     *  The order of the pan against the scale and the rotation is that of the Epic documentation of the node, which does not state
     *  it: the pan is taken as added to the coordinates after the scale and the rotation.
     */
    static void GetLayerOffset( const Float32 pan[ 2 ], const Float32 repeatLength[ 2 ], Float32 rotation, Float32 offset[ 2 ] );

    /**
     *  Adds to the terrain a grass map (CAssetTerrain::grassMaps) per grass output entry of the landscape material that has a
     *  grass type and a connected input. An input that is a LandscapeLayerSample of a layer of the terrain names that layer;
     *  any other input is evaluated at every vertex with the weights of all layers (CUnrealMaterialGraphEvaluator::SetLandscapeWeights(),
     *  the texture coordinate is the vertex position in quads) and written as "<folder>/<terrain>_<input>_grass.png" (8 bit grey,
     *  weight clamped to 0..1, 255: 1). The grass type asset is resolved as a dependency: its VFS path is kept in the map.
     *  Entries that cannot be evaluated are reported by name and left out.
     *
     *  @param layerWeights the weights of the terrain layers as CUnrealLandscapeAssembler::Assemble() gives them
     *  @return the number of grass maps added
     */
    static UInt32 AddGrassMaps( const CUnrealResolvedMaterial& material                                   ,
                                const CUnrealLandscapeMaterialReader::TGrassOutputVector& grassOutputs    ,
                                const CUnrealLandscapeAssembler::TLayerWeightVector& layerWeights         ,
                                CUnrealMaterialGraphEvaluator::CITextureSampler& sampler                  ,
                                const CUnrealObjectPathResolver& resolver                                 ,
                                const CORE::CString& folder                                               ,
                                ASSETCONVERTER::CAssetTerrain& terrain                                    ,
                                ASSETCONVERTER::CConversionReport& report                                 );

    private:

    CUnrealLandscapeConverter( void );      /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */
