/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H
#include "assetcookerOGRENEXT_CHlmsBlockTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#include "assetcookerOGRECOMMON_CMaterialFactors.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#include "assetcookerOGRENEXT_CMaterialGraphSet.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#include "assetcookerOGRENEXT_CMaterialTextureDeriver.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the materials of an asset as one HLMS JSON document (<stem>.material.json), which the HlmsManager of OgreNext loads:
 *  a datablock of the PBS or of the Unlit per material, with the samplers, macroblocks and blendblocks they share. The
 *  members are sorted by name and the numbers have their shortest exact form: equal materials give equal bytes.
 *
 *  Lit materials (PBS, workflow "metallic"):
 *  - base colour, roughness, metalness and normal map with their factors, which the shader multiplies with the textures; the
 *    roughness and the metalness of the packed texture as a texture each (CMaterialTextureDeriver);
 *  - the emission as factor times strength, not limited to 1; a texture that a factor of 0 blacks out is not written;
 *  - alpha mode MASK as an alpha test, BLEND as the transparency mode Fade without depth write; two sided lighting;
 *  - clear coat (KHR_materials_clearcoat) with its factors; the reflectance of a dielectric (KHR_materials_ior,
 *    KHR_materials_specular) through the workflow "specular_ogre", when no part of the surface is metal;
 *  - transmission as the transparency mode Transparent, which keeps the highlights;
 *  - detail maps (GUCEF_materials_detail) as the first detail layer of the PBS, twice the detail colour multiplied;
 *  - a cube map as base colour is the reflection map of the datablock;
 *  - the blend modes of GUCEF_materials_blend and of decals as blendblocks.
 *  The PBS has no slot for occlusion: the occlusion texture is left out with a warning.
 *
 *  Unlit materials are Unlit datablocks, whose textures have the texture transform as a matrix; on skinned meshes, which the Unlit
 *  cannot draw, PBS datablocks that only emit (CMaterialPlan). Whatever has no counterpart is reported.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CHlmsMaterialWriter
{
    public:

    static const Float32 MinimumRoughness;  /**< 0.02: a smoother surface has a highlight that overflows the half floats of the shader */

    /**
     *  All of them must outlive the writer
     *  @param blockPrefix the start of the names of the state blocks, unique for the document
     */
    CHlmsMaterialWriter( const ASSETCONVERTER::CAssetScene& scene         ,
                         const CMaterialPlanTable& materialPlans          ,
                         ASSETCONVERTER::CTextureCooker& textures         ,
                         const ASSETCONVERTER::CCookProfile& profile      ,
                         const CORE::CString& blockPrefix                 ,
                         ASSETCONVERTER::CConversionReport& report        );

    /**
     *  The cooked graphs of the materials, NULL for none; they must outlive the writer. A datablock with a graph names it in its member "gucef"
     *  (COgreNextGraphMaterials) and has the plain values of the material without textures, for an application that draws no graphs.
     *  A graph that is not among them has been reported by its cook.
     */
    void SetGraphs( const CMaterialGraphSet* graphs );

    /** Adds the datablock of a material of the scene under the name; that of submeshes without material for an index outside its materials */
    void AddMaterial( const CORE::CString& materialName, Int32 materialIndex );

    /**
     *  Adds a datablock that draws nothing: no colour, no depth. The material of triangles that an active hidden face set hides.
     *  It writes no pixels, but its triangles are still processed and queued; a runtime that knows them makes them invisible
     */
    void AddHiddenMaterial( const CORE::CString& materialName );

    /**
     *  Adds the Unlit datablock that the particles of a system draw with: the texture of the material of the system (a soft
     *  round dot without one), its blend mode without depth write, both sides, and the colour that the particle colours are
     *  multiplied by (OGRECOMMON::CParticleScriptWriter::GetHdrScale())
     */
    void AddParticleMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system );

    /** Adds the datablock of particles that draw nothing: an Unlit, which needs no normals */
    void AddHiddenParticleMaterial( const CORE::CString& materialName );

    UInt32 GetMaterialCount( void ) const;

    /** The plain values of the materials that their datablocks keep as values */
    const OGRECOMMON::CMaterialFactors& GetFactors( void ) const;

    /** The document */
    CORE::CString GetText( void ) const;

    /** The VFS paths of the textures of the datablocks */
    const CORE::CString::StringVector& GetReferences( void ) const;

    private:

    enum EBlend
    {
        BLEND_NONE = 0,
        BLEND_ALPHA,                /**< the colour weighted by its alpha */
        BLEND_PREMULTIPLIED,        /**< the colour has its alpha in it */
        BLEND_ADDITIVE,
        BLEND_MODULATE,
        BLEND_HOLDOUT,              /**< the alpha removes what is behind */
        BLEND_STAIN,                /**< multiplies what is behind by the colour, weighted by its alpha */
        BLEND_TRANSMISSION          /**< see-through with full highlights */
    };
    typedef enum EBlend TBlend;

    TBlend GetBlend( const ASSETCONVERTER::CAssetMaterial& material ) const;

    void WriteLit( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan );

    void WriteUnlit( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan );

    /** The member "gucef" of a datablock that is drawn with a graph */
    static void WriteGraph( CORE::CDataNode& datablock, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph );

    /** An unlit material as a PBS datablock that reflects nothing and emits its colour */
    void WriteEmissiveOnly( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan );

    /** The macroblock, blendblock and alpha test */
    void WriteStates( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material, TBlend blend, bool isPbs );

    /** The transparency of a PBS datablock */
    void WriteTransparency( CORE::CDataNode& datablock, TBlend blend, Float32 opacity );

    /** Notes which factors of the material the datablock keeps as values */
    void AddFactors( const CORE::CDataNode& datablock, Int32 materialIndex, const ASSETCONVERTER::CAssetMaterial& material, const CMaterialPlan& plan );

    void WriteReflectance( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material );

    void WriteClearCoat( CORE::CDataNode& datablock, const ASSETCONVERTER::CAssetMaterial& material );

    void WriteDetailMaps( CORE::CDataNode& datablock, const CMaterialPlan& plan );

    /** The colour of an unlit material, with alpha */
    void GetUnlitColour( const ASSETCONVERTER::CAssetMaterial& material, TBlend blend, Float32 colour[ 4 ] ) const;

    /** Cooks the texture of a slot for the blend */
    bool CookColourTexture( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference, TBlend blend, CORE::CString& name );

    /** The members texture, sampler and uv of a texture slot */
    void WriteTexture( CORE::CDataNode& slot, const CORE::CString& textureName, const ASSETCONVERTER::CAssetTextureReference& reference, UInt32 uvSet, bool clamp = false );

    /** The sampler of the profile with the addressing modes, by its name in the document */
    CORE::CString GetSamplerName( const CORE::CString& addressU, const CORE::CString& addressV );

    void ReportExtensions( const ASSETCONVERTER::CAssetMaterial& material, bool isLit );

    /** Reports something of the material that the datablock does not carry, or carries in another way */
    void Approximate( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& message );

    CHlmsMaterialWriter( const CHlmsMaterialWriter& src );              /**< not implemented */
    CHlmsMaterialWriter& operator=( const CHlmsMaterialWriter& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    const CMaterialPlanTable& m_materialPlans;
    const CMaterialGraphSet* m_graphs;
    ASSETCONVERTER::CCookProfile m_profile;
    ASSETCONVERTER::CConversionReport& m_report;
    CMaterialTextureDeriver m_textures;
    CHlmsBlockTable m_samplers;
    CHlmsBlockTable m_macroblocks;
    CHlmsBlockTable m_blendblocks;
    CORE::CDataNode m_pbs;
    CORE::CDataNode m_unlit;
    UInt32 m_materialCount;
    OGRECOMMON::CMaterialFactors m_factors;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H ? */
