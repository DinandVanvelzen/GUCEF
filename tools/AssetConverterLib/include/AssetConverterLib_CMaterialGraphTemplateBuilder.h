/*
 *  AssetConverterLib: the graph of a material without a graph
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

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#define ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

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

/**
 *  Makes the graph of a material that has no graph of its own: the PBR values, the textures and the extensions of the
 *  material (CAssetMaterial) as the nodes of a CAssetMaterialGraph, so the runtime shades it with the same path as the
 *  materials that came with a graph.
 *
 *  What goes into the graph:
 *  - the base colour, metallic-roughness, normal (with its scale), occlusion (with its strength) and emissive slots, with the
 *    KHR_texture_transform values, the emissive strength, the alpha mode and cutoff, double sidedness and unlit;
 *  - KHR_materials_clearcoat (factor, roughness, normal and the textures: shading model clearCoat), KHR_materials_anisotropy
 *    (strength, rotation, texture: the outputs anisotropy and tangent), KHR_materials_sheen (shading model cloth, the
 *    sheen colour as subsurfaceColor and customData0 1; the sheen roughness has no counterpart and is reported),
 *    KHR_materials_specular (the factor and its texture; a specular colour other than white is reported) with
 *    KHR_materials_ior (the specular from the reflectance at normal incidence ( ( ior - 1 ) / ( ior + 1 ) )^2 / 0.08),
 *    KHR_materials_transmission (blend translucent, opacity 1 - transmission, refraction the ior) and KHR_materials_volume
 *    (thickness, and the transmission tint attenuationColor^( thickness / attenuationDistance ));
 *  - GUCEF_materials_shading (model, subsurfaceColor, subsurfaceProfile as the output diffusionProfile, opacityAsThickness),
 *    GUCEF_materials_blend (mode), GUCEF_materials_parallax (a texture of heights, offset or occlusion) and
 *    GUCEF_materials_detail (albedo, normal and mask textures with tiling and scales).
 *  The textures are named after their slot ("BaseColorTexture", "ClearcoatTexture", ...) and the parameters after the
 *  values ("BaseColorFactor", "RoughnessFactor", ...), with the values of the material as defaults; the bindings tell
 *  which texture of the scene each name is.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMaterialGraphTemplateBuilder
{
    public:

    /** A texture of the graph and the texture of the scene it is */
    class ASSETCONVERTERLIB_PUBLIC_CPP STextureBinding
    {
        public:

        CORE::CString name;
        Int32 textureIndex;

        STextureBinding( void );
    };
    typedef GUCEF::vector< STextureBinding > TTextureBindingVector;

    /**
     *  Whether the material needs the graph path of the runtime: it has an extension that the plain PBR path lacks
     *  (clearcoat, anisotropy, sheen, specular, transmission, volume, ior, or one of the GUCEF ones) or a normal scale
     *  other than 1
     */
    static bool NeedsGraph( const CAssetMaterial& material );

    /**
     *  Builds the graph. 'bindings' gets the textures the graph uses; 'problems' gets what the material has and the graph
     *  does not carry. False when the material already has a graph (the extension GUCEF_material_graph) or the graph
     *  does not validate (the reason is in 'problems').
     */
    static bool Build( const CAssetMaterial& material, CAssetMaterialGraph& graph, TTextureBindingVector& bindings, CORE::CString::StringVector& problems );

    private:

    CMaterialGraphTemplateBuilder( void );
    ~CMaterialGraphTemplateBuilder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H ? */
