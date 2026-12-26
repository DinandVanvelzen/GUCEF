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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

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
 *  The textures of cooked OgreNext materials: a texture of the intermediate as it is, or one derived from it where the HLMS read
 *  another layout. Derived textures are named after the texture and what is derived, so materials share them.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialTextureDeriver
{
    public:

    /** The channels of a picture */
    enum EChannel
    {
        CHANNEL_RED = 0,
        CHANNEL_GREEN,
        CHANNEL_BLUE,
        CHANNEL_ALPHA
    };
    typedef enum EChannel TChannel;

    /** All of them must outlive the deriver */
    CMaterialTextureDeriver( const ASSETCONVERTER::CAssetScene& scene         ,
                             ASSETCONVERTER::CTextureCooker& textures         ,
                             ASSETCONVERTER::CConversionReport& report        );

    /**
     *  Gives the profile the block formats that the HLMS read: normals in BC5, because the PBS takes a BC3 normal for one with its x
     *  in alpha, and masks in BC4, because every GPU that OgreNext runs on and that has BC1 has it
     */
    static void AdaptFormats( ASSETCONVERTER::CCookProfile& profile );

    /**
     *  The texture as it is; a cube map as its six faces, with the name that OgreNext finds them by. 'alphaCutoff' is that of
     *  CTextureCooker::Cook(): the alpha from which a mask is drawn, below 0 for none
     */
    bool Cook( const ASSETCONVERTER::CAssetTextureReference& reference, ASSETCONVERTER::CTextureCooker::TReader reader, CORE::CString& name, Float32 alphaCutoff = -1.0f );

    /**
     *  One channel of a texture with data as a picture of its own: the PBS reads roughness, metalness and the weight of the detail maps from the
     *  red channel of a texture each, linear
     *  @param suffix what the channel holds, for the name of the texture
     *  @param reader READER_ROUGHNESS for a roughness
     */
    bool CookChannel( const ASSETCONVERTER::CAssetTextureReference& reference, TChannel channel, const CORE::CString& suffix, CORE::CString& name,
                      ASSETCONVERTER::CTextureCooker::TReader reader = ASSETCONVERTER::CTextureCooker::READER_RED );

    /**
     *  The roughness of a material with a normal map as a picture of its own, with the relief that the normal map loses when it is made smaller
     *  (CTextureCooker::CookRoughness()). The roughness factor is in the texels: the datablock has 1
     *  @param metalRoughness the texture with the roughness in green, drawn with the same texture coordinates as the normal map; one that is not used when the
     *         roughness is the same everywhere
     *  @param factor the roughness factor, or the roughness itself without a texture
     *  @return false when the roughness needs no such texture
     */
    bool CookRoughness( const ASSETCONVERTER::CAssetTextureReference& metalRoughness, Float32 factor, const ASSETCONVERTER::CAssetTextureReference& normal, CORE::CString& name );

    /** Whether a channel has one value to the eye over the whole picture, and that value from 0 to 1: a factor of the material can take the place of the texture */
    bool IsFlatChannel( const ASSETCONVERTER::CAssetTextureReference& reference, TChannel channel, Float32& value );

    /** The colours of an sRGB texture multiplied, in linear light, by its alpha; the texture as it is when its alpha is 1 everywhere */
    bool CookPremultiplied( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name );

    /**
     *  The red channel of a texture as every channel of a colour picture: a particle texture without transparency is a mask,
     *  whose red channel is the opacity. False when the reference is to no picture.
     */
    bool CookMask( const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& name );

    /** A round dot that fades towards its edge, for particles without a texture */
    bool CookSoftDot( CORE::CString& name );

    /** Whether the texture has no alpha channel or an alpha of 1 everywhere; true also for a reference to no picture */
    bool HasOpaqueAlpha( const ASSETCONVERTER::CAssetTextureReference& reference );

    /** The VFS paths of the files cooked so far, each once */
    const CORE::CString::StringVector& GetReferences( void ) const;

    private:

    /** The texture that a derived one starts from: the picture of the reference without its operations, which are applied to it already */
    ASSETCONVERTER::CAssetTexture MakeDerived( const ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& suffix, ASSETCONVERTER::TTextureUsage usage ) const;

    bool CookDerived( const ASSETCONVERTER::CAssetTexture& derived, ASSETCONVERTER::CTextureCooker::TReader reader, CORE::CString& name );

    void AddReference( const CORE::CString& name );

    CMaterialTextureDeriver( const CMaterialTextureDeriver& src );              /**< not implemented */
    CMaterialTextureDeriver& operator=( const CMaterialTextureDeriver& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CTextureCooker& m_textures;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString::StringVector m_references;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALTEXTUREDERIVER_H ? */
