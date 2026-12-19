/*
 *  assetpluginUNITY: the reader of Unity materials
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAINLAYER_H
#include "AssetConverterLib_CAssetTerrainLayer.h"
#define ASSETCONVERTERLIB_CASSETTERRAINLAYER_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAINLAYER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H
#include "assetpluginUNITY_CUnityBuiltins.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

class CUnityModel;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads Unity materials (.mat, Material class 21) into materials of the scene of the project, with their textures:
 *
 *  - the shader is identified by m_Shader only (materials keep the properties of every shader they had): the
 *    built-in ids of CUnityBuiltins, the URP Lit shader by its GUID, a .shader or .shadergraph of the package by its
 *    GUID; a shader outside the package is "missing", and with the HDRP Lit property set (_BaseColorMap, _MaskMap) it
 *    is taken as HDRP Lit (inferred);
 *  - Standard, Standard specular, legacy diffuse, URP Lit and HDRP Lit are mapped by their tables:
 *    smoothness to roughness, the metallic-gloss map repacked (B = R, G = 1 - A * _GlossMapScale), occlusion
 *    from G, emission only with the _EMISSION keyword (its HDR intensity as KHR_materials_emissive_strength), the
 *    alpha modes, tiling and offset as KHR_texture_transform;
 *  - custom shaders and shader graphs (and unknown built-ins) by a heuristic on the property names, limited to the
 *    properties the shader declares and typed by its declaration; the manifest rule "shaderPropertyMaps"
 *    { "<shader name>": { "<property>": "<slot>" } } overrides it;
 *  - the colour space of a texture is that of the slot that uses it (colour for base colour and emission, linear
 *    for the rest), not the flag of its texture importer; colours are converted from sRGB to linear;
 *  - textures are linked only through the GUIDs of the material, never through the paths a model file names.
 *
 *  Every property goes into the source material; the slots used are recorded in its "mapping".
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityMaterialReader
{
    public:

    explicit CUnityMaterialReader( CUnityProject& project );

    /**
     *  The material of the scene for a renderer slot: a .mat ({fileID: 2100000, guid, type: 2}), the built-in
     *  default material, or the default for what cannot be resolved (with a warning). -1 for a null reference.
     */
    Int32 GetMaterial( const CUnityReference& reference, const CORE::CString& user );

    /** The material of a .mat file of the VFS; -1 when it cannot be read */
    Int32 ReadMaterialFile( const CORE::CString& vfsPath, Int64 fileId );

    /**
     *  The material of the scene for a material of a model file, as Unity assigns it to the model's own objects: the
     *  default material when the .meta imports none; else the .mat of externalObjects or of Unity's search (by
     *  texture or material name, in Materials folders up from the model or anywhere, per materialName and
     *  materialSearch); else the material of the file with its factors only (texture paths of model files are never
     *  followed). Made once per model material.
     */
    Int32 GetModelMaterial( const CUnityModel& model, UInt32 materialIndex );

    /** The default material of the editor, made once per scene */
    Int32 GetDefaultMaterial( void );

    /** Unity's default particle material (built-in Default-Particle, URP's ParticlesUnlit), made once per scene */
    Int32 GetDefaultParticleMaterial( void );

    /** Maps the object of a Material document; 'vfsPath' is its file */
    bool MapMaterial( const CORE::CDataNode& materialObject, const CORE::CString& vfsPath, ASSETCONVERTER::CAssetMaterial& material );

    /** What the material template of a Terrain decides for its layers */
    class STerrainSurface
    {
        public:
        bool heightBlend;               /**< _EnableHeightBlend of the template */
        Float32 heightTransition;       /**< _HeightTransition of the template */
        CORE::CString shaderName;       /**< the shader of the template, empty when it is not known */
        bool templateFound;             /**< the template is a .mat of the package or a known default */
        STerrainSurface( void );
    };

    /**
     *  Reads the material template of a Terrain: a .mat of the package (its _EnableHeightBlend and _HeightTransition) or a
     *  default of the render pipeline packages (CUnityBuiltins::FindDefaultTerrainMaterial). A null reference gives the
     *  defaults of Unity without a report; a template that is neither gives the defaults with an info. False when the
     *  template is not found.
     */
    bool ReadTerrainTemplate( const CUnityReference& materialTemplate, STerrainSurface& surface );

    /**
     *  Maps a TerrainLayer (the mapping of a .terrainlayer, or a SplatPrototype of a TerrainData before 2018.3) to a
     *  material and to the surface members of the terrain layer: repeatLength (m_TileSize), offset (m_TileOffset), the
     *  height picture (B of the mask map) and the blend mode. The diffuse map is the base colour with the remap tint,
     *  the normal map has m_NormalScale, a mask map (R metallic, G occlusion, B height, A smoothness) gives the
     *  metallic-roughness texture, the occlusion texture and the height with its remap; without a mask map the metallic
     *  is m_Metallic and the smoothness m_Smoothness times the alpha of the diffuse map. The blend mode is the height
     *  transition when the template has height blend and the layer a height. 'vfsPath' is the file of the layer.
     */
    bool MapTerrainLayer( const CORE::CDataNode& layer, bool isLegacySplat, const CORE::CString& vfsPath, const STerrainSurface& surface,
                          ASSETCONVERTER::CAssetMaterial& material, ASSETCONVERTER::CAssetTerrainLayer& terrainLayer );

    /** sRGB to linear for one colour component (values above 1 of HDR colours follow the same curve) */
    static Float32 SrgbToLinear( Float32 value );

    private:

    class CGraphContext;

    struct STexEnv
    {
        CUnityReference texture;
        Float32 scale[ 2 ];
        Float32 offset[ 2 ];
    };
    typedef GUCEF::map< CORE::CString, STexEnv > TTexEnvMap;
    typedef GUCEF::map< CORE::CString, Float32 > TFloatMap;
    typedef GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > TColourMap;

    /** The values of one material while it is mapped */
    struct SValues
    {
        CORE::CString name;
        CORE::CString subject;
        CORE::CString::StringSet keywords;
        TTexEnvMap textures;
        TFloatMap floats;
        TColourMap colours;
        CUnityBuiltins::TShaderKind kind;
        CORE::CString shaderName;
        const CUnityShaderInfo* shader;
        CORE::CString shaderPath;               /**< the VFS path of the .shader or .shadergraph of the package */
        CORE::CDataNode* mapping;
    };

    void ReadValues( const CORE::CDataNode& materialObject, SValues& values );
    void RecordSource( const SValues& values, const CUnityReference& shaderReference, ASSETCONVERTER::CAssetMaterial& material );

    void MapStandard( SValues& values, ASSETCONVERTER::CAssetMaterial& material, bool specular );
    void MapLegacyDiffuse( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    void MapUrpLit( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    /** Base colour and map, surface, alpha clip and culling of the URP shaders; 'particles': the particle reader carries the blend mode */
    void MapUrpSurface( SValues& values, ASSETCONVERTER::CAssetMaterial& material, bool particles );
    void MapUrpSimpleLit( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    void MapUrpUnlit( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    void MapUrpParticles( SValues& values, ASSETCONVERTER::CAssetMaterial& material, bool lit );
    void MapHdrpLit( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    void MapHdrpUnlit( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    /** A built-in shader of the table of CUnityBuiltins: the blend, colour and lighting the shader defines, whatever left-over properties the material holds */
    void MapBuiltinShader( SValues& values, ASSETCONVERTER::CAssetMaterial& material, const CUnityBuiltins::SBuiltinShader& shader );
    void MapByHeuristic( SValues& values, ASSETCONVERTER::CAssetMaterial& material );

    /**
     *  The node graph of a .shadergraph of the package, lowered to a material graph (CUnityShaderGraphLowering) with the
     *  keywords, values and textures of the material: the extension GUCEF_material_graph of the material names it, with the
     *  values of the parameters and the bindings of the textures. A graph that cannot be read or lowered is named in the
     *  report and leaves the material with the mapping of its properties by name.
     */
    void MapShaderGraph( SValues& values, ASSETCONVERTER::CAssetMaterial& material );
    /**
     *  A decal material (HDRP/Decal, or a shader whose properties are those of the decal shaders of the render pipelines:
     *  _AffectAlbedo, _DecalMeshBiasType, _DecalMeshDepthBias) gets the domain decal, the alpha mode blend and the properties
     *  it changes: _AffectAlbedo, _AffectNormal, _AffectAO, _AffectMetal, _AffectSmoothness and _AffectEmission (the defaults of
     *  HDRP/Decal, not measured: 1, 1, 0, 1, 1, 0, for the ones a material does not hold). Only emission: an emissive decal
     */
    void MarkDecalDomain( const SValues& values, ASSETCONVERTER::CAssetMaterial& material );

    bool HasTexture( const SValues& values, const CORE::CString& property ) const;
    Float32 GetFloat( const SValues& values, const CORE::CString& property, Float32 defaultValue ) const;
    bool GetColour( const SValues& values, const CORE::CString& property, Float32 linear[ 4 ] ) const;

    /**
     *  A texture of the scene for the property, its reference with the tiling and offset of 'transformProperty' (the
     *  property itself when empty: Standard and URP Lit use those of the main texture for all their maps); unused
     *  when the slot has no texture
     */
    ASSETCONVERTER::CAssetTextureReference UseTexture( SValues& values, const CORE::CString& property, ASSETCONVERTER::TTextureUsage usage, const CORE::CString& slot,
                                                       const CORE::CString& transformProperty = CORE::CString::Empty );

    /** The metallic-roughness texture packed from a metallic map (R) and the smoothness of 'smoothnessProperty' (alpha) */
    ASSETCONVERTER::CAssetTextureReference UseMetallicGloss( SValues& values, const CORE::CString& metallicProperty, const CORE::CString& smoothnessProperty,
                                                             Float32 smoothnessScale, bool metallicFromRed, const CORE::CString& transformProperty = CORE::CString::Empty );

    /** Sets the tiling and offset of the texture environment of the property on the reference */
    void SetTransform( const SValues& values, const CORE::CString& property, ASSETCONVERTER::CAssetTextureReference& reference ) const;

    /** A texture with the operations; its index (textures with the same sources and chain are shared) */
    Int32 AddTexture( const CORE::CString::StringVector& sources, const ASSETCONVERTER::CAssetTexture::TOperationVector& operations,
                      ASSETCONVERTER::TTextureUsage usage, const CORE::CString& name, const CORE::CString& slot, const CORE::CString& subject );

    bool ResolveTexture( SValues& values, const CORE::CString& property, CORE::CString& vfsPath );

    void SetEmission( SValues& values, ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& mapProperty, const CORE::CString& colourProperty, bool needsKeyword,
                      const CORE::CString& transformProperty = CORE::CString::Empty );

    CUnityMaterialReader( const CUnityMaterialReader& src );            /**< not implemented */
    CUnityMaterialReader& operator=( const CUnityMaterialReader& src ); /**< not implemented */

    CUnityProject& m_project;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */
