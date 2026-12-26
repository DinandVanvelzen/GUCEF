/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#define ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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
 *  How CTextureEncoder makes a block compressed texture of a picture. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTextureEncodeSettings
{
    public:

    CORE::CString m_format;               /**< a block format of the image compressors: "BC7", "BC5", "ASTC_6x6", "ETC2_RGB", ... */
    CORE::CString m_container;            /**< "dds" or "ktx", see CTextureEncoder::GetContainer() */
    Float32 m_quality;                    /**< 0 (fast) to 1 (best), default 0.5 */
    IMAGE::TColourSpace m_colourSpace;    /**< of the pixels, default sRGB */
    IMAGE::TImageContent m_content;       /**< how the mipmaps are filtered, default colour */
    IMAGE::TWrapMode m_wrapMode;          /**< default repeat */
    bool m_generateMips;                  /**< the full chain of mipmaps, else one level; default true */
    bool m_isAlphaOpacity;                /**< the alpha of colour is how much a texel covers: the mipmaps take the colour of what is visible; default false */
    Float32 m_alphaCutoff;                /**< with isAlphaOpacity: the alpha from which a texel is drawn. Every mipmap covers as much as the picture; below 0 (the default): off */
    bool m_isNormalInAlpha;               /**< normals in a format with an alpha that has blocks of its own (BC3, ETC2_RGBA): x is stored in alpha, y in green, red is 1 and blue 0. A stage that takes x = red * alpha and y = green reads this layout and a format of two channels alike, and computes z; default false */

    CTextureEncodeSettings( void );

    /** The settings as text, for keys */
    CORE::CString GetKeyText( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H ? */
