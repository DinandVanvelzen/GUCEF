/*
 *  assetpluginUNREAL: Bakes the surface of one landscape layer by evaluating the landscape material in the layer mode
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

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
 *  Evaluates a landscape material for one layer (CUnrealMaterialGraphEvaluator::SetLandscapeLayer) over one repeat of the
 *  layer texture and writes the result as textures of the scene: the base colour (sRGB), the normal (tangent space, the
 *  convention of Unreal) and a packed map with occlusion in R, roughness in G and metallic in B. The tints, masks, detail
 *  multiplies and parameter values of the graph are in the pixels. The texture coordinate of the evaluation is the position
 *  in landscape quads: the picture covers 1 / uvPerQuad quads along each axis.
 *
 *  The size is chosen by the caller, 128 texels when it gives none.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeLayerBaker
{
    public:

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SBaked
    {
        Int32 baseColorTexture;             /**< index into the textures of the scene */
        Int32 normalTexture;                /**< -1 when the material has no normal for the layer */
        Int32 packedTexture;                /**< occlusion, roughness, metallic; -1 when the material gives none of them */
        bool hasOcclusion;
        bool hasRoughness;
        bool hasMetallic;
        UInt32 size;
        CORE::CString::StringSet approximations;

        SBaked( void );
    };

    /**
     *  @param sampler reads the textures of the pack
     *  @param size the side of the baked pictures in texels, 0 for 128
     *  @return false with 'error' when the graph cannot be evaluated for the layer
     */
    static bool Bake( const CUnrealResolvedMaterial& material                                ,
                      const CORE::CString& layerName                                          ,
                      const Float32 uvPerQuad[ 2 ]                                            ,
                      CUnrealMaterialGraphEvaluator::CITextureSampler& sampler                ,
                      UInt32 size                                                             ,
                      const CORE::CString& folder                                             ,
                      const CORE::CString& baseName                                           ,
                      ASSETCONVERTER::CAssetScene& scene                                      ,
                      ASSETCONVERTER::CConversionReport& report                               ,
                      SBaked& out                                                             ,
                      CORE::CString& error                                                    );

    private:

    CUnrealLandscapeLayerBaker( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H ? */
