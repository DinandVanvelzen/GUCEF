/*
 *  AssetConverterLib: a material of the intermediate model in glTF terms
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

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#define ASSETCONVERTERLIB_CASSETMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#include "AssetConverterLib_CAssetTextureReference.h"
#define ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALMASK_H
#include "AssetConverterLib_CAssetMaterialMask.h"
#define ASSETCONVERTERLIB_CASSETMATERIALMASK_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALMASK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

#ifndef ASSETCONVERTERLIB_CSOURCEMATERIAL_H
#include "AssetConverterLib_CSourceMaterial.h"
#define ASSETCONVERTERLIB_CSOURCEMATERIAL_H
#endif /* ASSETCONVERTERLIB_CSOURCEMATERIAL_H ? */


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
 *  A material of an asset: the resolved PBR metal-roughness values and textures in glTF terms, with the emissive
 *  strength of KHR_materials_emissive_strength, plus the source material (CSourceMaterial) with the shader name and
 *  every original property. Extensions with source data that the core has no members for (KHR_materials_specular,
 *  KHR_materials_clearcoat) are kept by their extension name in 'extensions'. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetMaterial
{
    public:

    typedef GUCEF::vector< CAssetMaterialMask > TMaskVector;

    /** What the material is for: the surface of a mesh, or the paint of a decal that is projected onto surfaces */
    enum EDomain
    {
        DOMAIN_SURFACE = 0,
        DOMAIN_DECAL
    };

    /** How a decal material combines with the surface under it */
    enum EDecalBlend
    {
        DECALBLEND_TRANSLUCENT = 0,     /**< replaces the affected properties by its own, weighted by its alpha */
        DECALBLEND_STAIN,               /**< multiplies the base colour of the surface */
        DECALBLEND_EMISSIVE,            /**< adds light */
        DECALBLEND_ALPHACOMPOSITE       /**< like translucent with a premultiplied alpha */
    };

    CORE::CString m_name;
    Float32 m_baseColorFactor[ 4 ];
    CAssetTextureReference m_baseColorTexture;
    Float32 m_metallicFactor;
    Float32 m_roughnessFactor;
    CAssetTextureReference m_metallicRoughnessTexture;   /**< G roughness, B metallic */
    CAssetTextureReference m_normalTexture;              /**< OpenGL convention, green up */
    CAssetTextureReference m_normalisedNormalTexture;    /**< the normal map for a renderer that normalises the tangent frame per pixel, see SelectTangentFrame(); unused: normalTexture is for all */
    CAssetTextureReference m_occlusionTexture;           /**< R occlusion */
    Float32 m_emissiveFactor[ 3 ];
    CAssetTextureReference m_emissiveTexture;
    TMaskVector m_masks;                                 /**< further textures by name, in the order of the source */
    Float32 m_emissiveStrength;                          /**< KHR_materials_emissive_strength, 1 without */
    TAlphaMode m_alphaMode;
    Float32 m_alphaCutoff;
    bool m_doubleSided;
    bool m_unlit;
    EDomain m_domain;
    EDecalBlend m_decalBlend;                            /**< decal materials */
    UInt32 m_decalAffects;                               /**< decal materials: the CAssetDecal::EAffects bits of the properties the decal changes */
    Float32 m_emissiveExposureWeight;                    /**< 0..1: how much the exposure applies to the emissive light (1: like everything else) */
    CORE::CDataNode m_extensions;                         /**< by extension name: an object node */
    CSourceMaterial m_source;

    CAssetMaterial( void );

    /** The name of the decal blend that the sidecar and the glTF extras use: "translucent", "stain", "emissive" or "alphaComposite" */
    static const char* GetDecalBlendName( EDecalBlend blend );

    /** The decal blend of a name that GetDecalBlendName() gives; false (and 'blend' unchanged) for another name */
    static bool FindDecalBlend( const CORE::CString& name, EDecalBlend& blend );

    /** Whether the two render the same: every resolved value, texture and extension; the names and the sources are not compared */
    bool HasSameAppearance( const CAssetMaterial& other ) const;

    /**
     *  Leaves the one normal map that is made for the tangent frame of a renderer. A normal map that was baked for a mesh gives the wanted
     *  normals only with the frame that it was baked for: a baked material can have one for each.
     *  @param isNormalised whether the pixel shader normalises the normal and the tangent (CIAssetCooker::UsesNormalisedTangentFrame()); otherwise
     *         it uses them as they are interpolated
     *  @return whether the material had a normal map for each
     */
    bool SelectTangentFrame( bool isNormalised );

    /** The further texture of a name, GUCEF_NULL for none */
    const CAssetMaterialMask* FindMask( const CORE::CString& maskName ) const;

    /** The texture references of the slots, for walks over every slot; those of the masks are the last ones. The result is valid until the masks change */
    void GetTextureReferences( GUCEF::vector< const CAssetTextureReference* >& references ) const;
    void GetTextureReferences( GUCEF::vector< CAssetTextureReference* >& references );

    /** The texture indices the textures of the material graph are bound to: "texture" of each entry of the textureBindings
     *  of the extension GUCEF_material_graph; empty without a graph */
    void GetGraphTextureIndices( GUCEF::vector< Int32 >& indices ) const;

    /** Replaces the texture index i of each entry of the textureBindings of GUCEF_material_graph by map[ i ]; an entry whose
     *  index is outside the map or maps to -1 is removed (its texture is not in the asset anymore) */
    void RemapGraphTextureIndices( const GUCEF::vector< Int32 >& map );

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */
