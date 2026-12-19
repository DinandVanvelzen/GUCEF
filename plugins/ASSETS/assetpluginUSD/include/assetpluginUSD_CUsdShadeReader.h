/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#include "assetpluginUSD_CUsdImportContext.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts the materials of a stage: the surface shader a material connects to. UsdPreviewSurface becomes the
 *  metallic-roughness material of the intermediate model with its textures (UsdUVTexture with the wrap modes, the
 *  scale and the bias, the texture coordinates of UsdPrimvarReader_float2 and the transform of UsdTransform2d);
 *  other shaders are reported and keep their name in the source of the material.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdShadeReader
{
    public:

    explicit CUsdShadeReader( CUsdImportContext& context );

    /** The path of the material that the prim is bound to: the binding of the prim or of its closest ancestor that has one; empty when there is none */
    CORE::CString FindBoundMaterialPath( const CUsdPrim& prim ) const;

    /** The index of the material in the scene: converted when it is asked for the first time; -1 when the path is no material */
    Int32 ReadMaterial( const CORE::CString& materialPath );

    private:

    CUsdShadeReader( const CUsdShadeReader& src );              /**< not implemented */
    CUsdShadeReader& operator=( const CUsdShadeReader& src );   /**< not implemented */

    bool FindSurfaceShader( const CUsdPrim& material, CUsdPrim& shader ) const;

    /** What an input of a shader is: a value, or the output of another shader it connects to; interface inputs of the material are followed */
    bool ResolveInput( const CUsdPrim& shader, const CORE::CString& input, CUsdValue& value, CORE::CString& layerIdentifier, CUsdPrim& source, CORE::CString& sourceOutput ) const;

    bool ResolveProperty( const CUsdPrim& prim, const CORE::CString& property, UInt32 depth, CUsdValue& value, CORE::CString& layerIdentifier, CUsdPrim& source, CORE::CString& sourceOutput ) const;

    void ConvertPreviewSurface( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material );

    /** A colour or vector input: the factor from the value and the texture it connects to */
    void ReadColourInput( const CUsdPrim& shader, const char* input, Float32* factor, UInt32 count, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString* file = GUCEF_NULL );

    /** The texture an output of a UsdUVTexture shader is, as a file; false when it has none. 'channel' is 0 to 3 for r, g, b, a and -1 for rgb. */
    bool ReadTexture( const CUsdPrim& texture, const CORE::CString& output, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& file, Int32& channel, Float32* scale, Float32* bias );

    Int32 AddTexture( const CORE::CString& file, ASSETCONVERTER::TTextureUsage usage, IMAGE::TWrapMode wrapS, IMAGE::TWrapMode wrapT );

    Int32 AddDerivedTexture( const CORE::CString::StringVector& sources, const GUCEF::vector< ASSETCONVERTER::CTextureOperation >& operations, const CORE::CString& name );

    void ConvertMetallicRoughness( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material );

    void ConvertOcclusion( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material );

    void ConvertOpacity( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& diffuseFile );

    void AddSourceProperties( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material ) const;

    CUsdImportContext* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSHADEREADER_H ? */
