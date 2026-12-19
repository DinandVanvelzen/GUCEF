/*
 *  assetpluginBLEND: The materials of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#include "assetpluginBLEND_CBlendImageReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H
#include "assetpluginBLEND_CBlendNodeGraph.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#include "assetpluginBLEND_CBlendNodeValue.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEVALUE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#include "assetpluginBLEND_CBlendNodeEvaluator.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNODEEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H
#include "assetpluginBLEND_CBlendShaderResult.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSHADERRESULT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a Material struct into a material of the model.
 *
 *  A material with nodes is read from the node tree: the shader that feeds the Surface of the active Material Output
 *  node (a tree without an output node gives its first Principled BSDF) is turned into the slots of a metallic-roughness
 *  material by CBlendShaderRules: base colour, alpha, metallic, roughness, normal map (strength as the normal scale),
 *  occlusion (the Occlusion input of a "glTF Material Output" or "glTF Settings" group), emission with its strength,
 *  and as extensions the IOR, specular, transmission, clearcoat, sheen and anisotropy of the layers of the Principled
 *  BSDF and, from the Displacement input of the output, the height map as "GUCEF_displacement" (texture, channel,
 *  scale, midlevel). Images come from Image Texture nodes with their Mapping (as a texture transform), extension (wrap
 *  mode) and alpha mode; channels from Separate Color nodes and constants through Math, Invert and Mix nodes are folded
 *  into one texture per slot where one slot or two take channels of images (metallic and roughness are packed as
 *  glTF has them, the baker writes the texture). Node groups are entered. What is not carried over (a bump map, a
 *  colour ramp, a procedural texture ...) is named per node type in the source properties and in the report; the
 *  socket value stands in for it. A material without nodes has its viewport colour. Every Material struct becomes
 *  one material of the scene.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMaterialReader
{
    public:

    CBlendMaterialReader( CBlendImageReader& images, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The index of the material in the scene; the material is added the first time */
    Int32 Read( const CBlendStructView& material );

    private:

    CBlendMaterialReader( const CBlendMaterialReader& src );                /**< not implemented */
    CBlendMaterialReader& operator=( const CBlendMaterialReader& src );     /**< not implemented */

    void ReadNodeTree( const CBlendStructView& material, const CBlendStructView& tree, ASSETCONVERTER::CAssetMaterial& result );
    CBlendNodeValue ReadOcclusion( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator ) const;
    void ReadDisplacement( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator, const CBlendStructView& output, ASSETCONVERTER::CAssetMaterial& result );
    void ApplyShader( const CBlendStructView& material, const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result );
    void ReportInternalSettings( const CBlendStructView& material, const CORE::CString& materialName );
    void ApplyAlphaMode( const CBlendStructView& material, bool isAlphaUsed, ASSETCONVERTER::CAssetMaterial& result );
    void ApplyLayers( const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result );
    void ApplyEmission( const CBlendShaderResult& shader, ASSETCONVERTER::CAssetMaterial& result );

    /**
     *  The texture of a slot: the channels (R, G, B, A of the result) as the values that feed them, NULL for a channel
     *  that is not used. Gives the index of the texture of the scene, -1 for no image. 'reference' gets the texture
     *  transform of the first image.
     */
    Int32 MakeTexture( const CBlendNodeValue* channels[ 4 ], ASSETCONVERTER::TTextureUsage usage, const CORE::CString& suffix, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& materialName );

    void ReadMapping( const CBlendNodeValue& value, const CORE::CString& materialName, ASSETCONVERTER::CAssetTextureReference& reference );

    private:

    typedef GUCEF::map< UInt64, Int32 > TMaterialMap;
    typedef GUCEF::map< CORE::CString, Int32 > TTextureMap;

    CBlendImageReader& m_images;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TMaterialMap m_materials;
    TTextureMap m_textures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H ? */
