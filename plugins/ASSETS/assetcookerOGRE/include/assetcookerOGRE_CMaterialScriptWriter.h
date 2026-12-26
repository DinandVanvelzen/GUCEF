/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H
#define GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#include "assetcookerOGRECOMMON_CMaterialFactors.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the materials of an asset as one Ogre material script for the run time shader system (RTSS) of Ogre 14.6.3.
 *  The syntax follows the RTSS script translators of 14.6.3 (OgreShaderCookTorranceLighting.cpp,
 *  OgreShaderExNormalMapLighting.cpp, OgreShaderFFPTexturing.cpp) and its RTSS manual (rtss.md): every material has
 *  one technique with one pass:
 *
 *      material "<name>"
 *      {
 *          technique
 *          {
 *              pass
 *              {
 *                  diffuse <base colour factor, alpha included>
 *                  specular <roughness> <metallic> 0 1 0        roughness and metalness of metal_roughness without texture
 *                  emissive <emissive factor * strength>        when there is no emissive texture
 *                  scene_blend alpha_blend + depth_write off    alpha mode BLEND
 *                  alpha_rejection greater_equal <cutoff * 255> alpha mode MASK
 *                  alpha_to_coverage on                         alpha mode MASK, with alphaToCoverage in the profile
 *                  cull_hardware none                           double sided
 *                  lighting off                                 KHR_materials_unlit
 *                  texture_unit BaseColour { texture "<name>" gamma ... }
 *                  texture_unit NormalMap { texture "<name>" ... rtshader_system { normal_map tangent_space } }
 *                  texture_unit Emissive { texture "<name>" gamma ... colour_op add }
 *                  rtshader_system
 *                  {
 *                      lighting_stage metal_roughness [texture "<name>" [occlusion]] or
 *                      lighting_stage metal_roughness texture_unit MetalRoughness [occlusion]
 *                      gucef_two_sided on                       double sided: the back is lit from its own side (pluginglueOGRE)
 *                      texturing_stage late_add_blend           with an emissive texture: added after the lighting
 *                  }
 *              }
 *          }
 *      }
 *
 *  A texture unit carries tex_coord_set, tex_address_mode (glTF sampler wrap modes) and, for KHR_texture_transform,
 *  scale, scroll and rotate (the scale and the rotation of Ogre work around the centre of the texture, which the scroll
 *  compensates). A metal-roughness texture with a UV set, wrap mode or transform of its own is a texture unit that the stage names;
 *  the stages of Ogre read the transforms and that unit with the edits of dependencies/Ogre. A normal scale other than 1 is baked
 *  into a derived normal map, the strength of an occlusion texture into the derived metal-roughness texture, and an unlit
 *  material multiplies its colour factor in the colour_op_ex and alpha_op_ex of its texture unit.
 *  The metal-roughness stage reads roughness from G, metalness from B and, with "occlusion",
 *  ambient occlusion from R, and ignores the factors when it has a texture: a separate occlusion texture or factors
 *  other than 1 are therefore baked into a derived texture (CTextureCooker::CookDerived) that packs occlusion, roughness
 *  and metalness with the factors folded in. With a normal map on the same texture coordinates the roughness of that texture
 *  also has the relief that the normal map loses when it is made smaller (CTextureCooker::CookRoughness), and a material with
 *  one roughness everywhere gets a texture when that is worth it and no sequence moves its factors. An emissive texture with a factor other than 1 is derived the same way
 *  (the factor applied to the sRGB values with an exponent of 1/2.2; values above 1 clamp, which is reported).
 *  A base colour texture that is a cube texture (the six faces of CTextureCooker::CookCube) is written as a texture unit with
 *  'texture "<base>.png" cubic' and 'env_map cubic_reflection' (no UV set, wrap mode or transform); a normal, metal-roughness,
 *  occlusion or emissive texture that is a cube cannot be read by its stage and is left out, which is reported.
 *  Extensions without a counterpart in the RTSS (clearcoat, specular, sheen, transmission, ...) are reported.
 *
 *  A material with a material graph (SetGraphCook(), OGRECOMMON::CMaterialGraphCook) gets the states of pluginglueOGRE in its rtshader_system
 *  section. With a vertex or a surface output that applies:
 *
 *      rtshader_system
 *      {
 *          gucef_transform graph "<res>.gupmatgraph.<codec>" graph_param "<name>=<v0> <v1>" wind_disable <metres> lod_dither true
 *          gucef_material_graph "<res>.gupmatgraph.<codec>"            surface outputs only
 *          gucef_material_param "<name>" <v0> [<v1> <v2> <v3>]         surface outputs only, one line per parameter value
 *          gucef_lighting defaultLit|unlit|subsurface|twoSidedFoliage|cloth    surface outputs only
 *      }
 *
 *  A graph of the shading model subsurfaceProfile with a profile (and the blend opaque or masked) gets ' split on' after the
 *  profile when SetSubsurfaceSplitAvailable( true ) was called: the diffuse and specular light then leave the pass separately
 *  and the screen space subsurface compositor of pluginglueOGRE (CSubsurfaceCompositor) blurs the diffuse light only. The
 *  cooker has no render system and cannot ask the runtime; the host that knows the runtime has the compositor (CAssetCook:
 *  the cook setting SubsurfaceSplitSetting) confirms it. Without that confirmation the option is not written and the
 *  profile light is the summed light of the plain pass, which any runtime can draw.
 *
 *  A graph with surface outputs replaces the base colour, normal, emissive and metal-roughness stages: the pass holds one
 *  texture unit per texture of the graph, named after it, and the blend, depth write and cull lines come from the blend and the
 *  two sidedness of the graph (opaque and masked write none, translucent alpha_blend, additive add, modulate, alphaComposite
 *  'one one_minus_src_alpha', alphaHoldout 'zero one_minus_src_alpha'; every blend but those two stops the depth write). A graph
 *  with a vertex output and no surface output keeps the plain PBR pass of the material and adds gucef_transform. A graph
 *  with a vertex output also gets the material "<name>/caster" (shadow_caster_material of the technique): a pass with
 *  gucef_transform, the alpha rejection and the base colour texture of masked materials, so shadows sway with the wind.
 *
 *  A masked material gets such a caster too: the default caster of Ogre keeps the programs it was made with first and casts no holes.
 *  A skinned material (AddSkinnedMaterial()) that Ogre skins gets one when it is masked or two sided: the casters
 *  that the runtime gives skinned materials by itself are opaque and cull. A caster has the skinning line of its material, and for a
 *  mask whose opacity takes part in the vertex colours the line 'gucef_vertex_colour alpha'.
 *
 *  Materials of the decal domain (CAssetMaterial::domain) write the lines CDecalBuilder expects of a decal pass: depth_write off,
 *  depth_func less_equal, depth_bias 1 1 and by blend: translucent 'scene_blend alpha_blend', alphaComposite 'scene_blend one
 *  one_minus_src_alpha', emissive 'scene_blend src_alpha one' (unlit), stain 'scene_blend dest_colour zero' (unlit, the
 *  colour blended to white by the texture alpha and by the vertex alpha: two texture units with colour_op_ex). The decal texture
 *  coordinate of CDecalClipper has v = 0 at the top of the decal, as the V of the intermediate (glTF) and of the cooked meshes
 *  and textures (no flip): the texture units of a decal are written as they are.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CMaterialScriptWriter
{
    public:

    /** The cook setting (a bool, default false) with which the host confirms that the runtime has the subsurface compositor, see SetSubsurfaceSplitAvailable() */
    static const char* const SubsurfaceSplitSetting;

    CMaterialScriptWriter( const ASSETCONVERTER::CAssetScene& scene      ,
                           ASSETCONVERTER::CTextureCooker& textures                       ,
                           const ASSETCONVERTER::CCookProfile& profile    ,
                           ASSETCONVERTER::CConversionReport& report      );

    /** Whether a material is cut out and has no shine at all (KHR_materials_specular with the factor 0), as leaves are: written with full roughness and without metalness for the metal roughness stage */
    static bool IsMatteCutOut( const ASSETCONVERTER::CAssetMaterial& material );

    /** Appends the script of a material under the name */
    void AddMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material );

    /**
     *  Appends the script of a material for a skinned mesh: that of AddMaterial() with the line 'skinningScript' (a 'gucef_skinning ...' or
     *  'hardware_skinning ...' line, CMeshCooker::GetSkinningScript()) in its rtshader_system block. A skinned material has that
     *  block also when it is unlit. An empty line gives the material of AddMaterial().
     *  'hasVertexTint': the material is for submeshes whose vertex colours belong to the base colour
     *  (CAssetSubMesh::HasBaseColourTint()): the line 'gucef_vertex_colour on' multiplies them in. Decals and graphs with surface
     *  outputs do not get it: the vertices of a decal fade it, and a graph reads the vertex colours with its own nodes.
     */
    void AddSkinnedMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& skinningScript, bool hasVertexTint = false );

    /**
     *  Adds a material that draws nothing: one technique without passes (Ogre queues no pass of it, so the triangles are neither
     *  drawn nor cast shadows). The material of body triangles that an active hidden face set hides; 'reason' becomes a comment.
     */
    void AddHiddenMaterial( const CORE::CString& materialName, const CORE::CString& reason );

    /**
     *  Adds the material a particle system draws with: unlit, the particle colour as the vertex
     *  colour (when the system uses it) times the base colour texture, decoded as sRGB like every colour texture of the
     *  cooked materials (Ogre refuses one texture with and without the gamma flag). The particle colours of the script are as
     *  authored (sRGB encoded): 'colour_stage ffp linear' decodes them as well and encodes the product for a target
     *  without sRGB writes. No depth writes for blended particles, both sides, and the blend mode of the system. Sprite
     *  sheets clamp their texture.
     */
    void AddParticleMaterial( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system );

    /**
     *  Adds the material of a submesh of a mesh particle (renderer gucef_mesh): unlit, the blend mode of the system, the base
     *  colour texture of the source material (-1: none), the vertex colours of the mesh when they belong to its base colour ('meshHasVertexTint'). The pass reads the
     *  per particle matrix from the texture coordinates 'texCoord' to texCoord + 2 (transform_stage instanced) and the sub image
     *  rectangle, the colour and with sub image blending the blend values from the sets after them (gucef_particle_instance); a colour
     *  curve with an HDR scale adds 'hdr'. Triangles are culled when the source material is single sided; a mirrored entry turns the winding.
     */
    void AddMeshParticleMaterial( const CORE::CString& materialName, Int32 sourceMaterial, const ASSETCONVERTER::CAssetParticleSystem& system,
                                  UInt32 texCoord, bool meshHasVertexTint, bool mirrored );

    /** The cook of material graphs; none (the default): the graph of a material is not applied. Not owned, valid while the writer is used */
    void SetGraphCook( OGRECOMMON::CMaterialGraphCook* graphCook );

    /** The sequences of the asset, whose material tracks move factors: those stay values of the material. Without this call no factor is moved */
    void SetSequences( const ASSETCONVERTER::CAssetSequence::TSequenceVector& sequences );

    /**
     *  Whether the runtime that loads the cooked materials has the subsurface compositor (pluginglueOGRE CSubsurfaceCompositor::IsSupported()).
     *  Only then the materials with a subsurface profile are written with 'split on'. false (the default): the option is not written
     */
    void SetSubsurfaceSplitAvailable( bool available );

    bool IsSubsurfaceSplitAvailable( void ) const;

    /** The resource names of the graph files (and parameter collection files) the script references */
    const CORE::CString::StringVector& GetGraphFiles( void ) const;

    UInt32 GetMaterialCount( void ) const;

    const CORE::CString& GetText( void ) const;

    /** The plain values of the materials that their scripts keep as values */
    const OGRECOMMON::CMaterialFactors& GetFactors( void ) const;

    /** The VFS paths of the textures the script references */
    const CORE::CString::StringVector& GetReferences( void ) const;

    /** A quoted string of the script language */
    static CORE::CString Quote( const CORE::CString& text );

    static CORE::CString FormatNumber( Float32 value );

    private:

    bool IsCubeReference( const ASSETCONVERTER::CAssetTextureReference& reference ) const;

    /** The scene_blend, depth write and alpha rejection lines of a particle pass */
    void WriteParticleBlend( const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system );

    bool CookTexture( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name, ASSETCONVERTER::CTextureCooker::TReader reader, Float32 alphaCutoff = -1.0f );

    /** The colour of a surface: its alpha is an opacity when the material blends or cuts out by it */
    bool CookColour( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name );

    bool CookDerived( const ASSETCONVERTER::CAssetTexture& derived, CORE::CString& name, ASSETCONVERTER::CTextureCooker::TReader reader );

    void WriteTextureUnit( const CORE::CString& unitName                              ,
                           const CORE::CString& textureName                           ,
                           const ASSETCONVERTER::CAssetTextureReference& reference    ,
                           bool sRgb                                                  ,
                           const CORE::CString& extraLines                            ,
                           const CORE::CString& materialName                          );

    /** The cooked metal-roughness texture, empty for none, with the reference that has its UV set and transform */
    CORE::CString GetMetalRoughness( const ASSETCONVERTER::CAssetMaterial& material, bool& occlusion, ASSETCONVERTER::CAssetTextureReference& reference );

    /** Whether the normal map of the material is a picture with the texture coordinates, transform and wrap modes of the reference */
    bool IsPairOfNormalMap( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTextureReference& reference ) const;

    /** The metal-roughness texture with the relief in its roughness that the normal map of the material loses when it is made smaller; false when there is no such texture */
    bool CookRelief( const ASSETCONVERTER::CAssetMaterial& material, const ASSETCONVERTER::CAssetTexture& surface, const Float32* flatValues, CORE::CString& name );

    /** The cooked normal map with the scale of the reference applied; false when there is none */
    bool CookNormal( const ASSETCONVERTER::CAssetMaterial& material, CORE::CString& name );

    /** Whether the reference is to a picture that is there and no cube texture */
    bool IsPicture( const ASSETCONVERTER::CAssetTextureReference& reference ) const;

    /** The alpha of the base colour texture from which a masked material is drawn, below 0 for another one */
    static Float32 GetTextureCutoff( const ASSETCONVERTER::CAssetMaterial& material );

    /** The lines of a texture unit that multiply the texture by a colour, empty for white */
    static CORE::CString GetFactorLines( const Float32 rgba[ 4 ], const char* colourSource );

    CORE::CString GetEmissive( const ASSETCONVERTER::CAssetMaterial& material );

    void AddReference( const CORE::CString& textureName );

    void Line( UInt32 depth, const CORE::CString& text );

    /** A line for every line of the text */
    void WriteLines( UInt32 depth, const CORE::CString& text );

    /** The texture units of a graph: one per texture, named after the graph texture; 'only' (when not empty) lists the names to write */
    void WriteGraphTextures( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph, const CORE::CString::StringVector& only );

    /** The blend and depth lines of the blend of a graph */
    void WriteGraphBlend( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph );

    /** The lines of the rtshader_system section for the states of pluginglueOGRE */
    void GetGraphStates( const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph, bool isSurface, CORE::CString::StringVector& lines ) const;

    /** Whether the material needs a shadow caster of its own (see the class description); 'graph' is empty for a material without one */
    bool NeedsCaster( const ASSETCONVERTER::CAssetMaterial& material, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph ) const;

    /** The material "<name>/caster": the vertex output of the graph, the skinning, the mask and both sides of the material */
    void AddCaster( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const OGRECOMMON::CMaterialGraphCook::SCookedGraph& graph );

    /** Notes which factors of a material of the scene its pass keeps as values */
    void AddFactors( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, bool hasMetalRoughness, bool hasEmission );

    /** The blend, depth and texture units of the pass of a material of the decal domain; 'unlit' is set when the pass is not lit */
    void WriteDecalPass( const ASSETCONVERTER::CAssetMaterial& material, bool& isUnlit );

    CMaterialScriptWriter( const CMaterialScriptWriter& src );              /**< not implemented */
    CMaterialScriptWriter& operator=( const CMaterialScriptWriter& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CTextureCooker& m_textures;
    ASSETCONVERTER::CCookProfile m_profile;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_text;
    CORE::CString::StringVector m_references;
    CORE::CString::StringVector m_graphFiles;
    OGRECOMMON::CMaterialGraphCook* m_graphCook;
    bool m_subsurfaceSplitAvailable;
    UInt32 m_materialCount;
    CORE::CString m_skinning;           /**< the gucef_skinning line of the material being added, empty for none */
    bool m_hasVertexTint;               /**< the base colour of the material being added is multiplied with the vertex colours */
    OGRECOMMON::CMaterialFactors m_factors;
    GUCEF::vector< UInt32 > m_movedMaterials;   /**< the materials of the scene that have a track in a sequence */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H ? */
