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

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#include "AssetConverterLib_CTextureEncodeSettings.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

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
 *  Makes a block compressed texture file with its mipmaps of a picture: the mipmaps with CMipChainGenerator, the blocks
 *  with the image compressors that are registered with gucefIMAGE (the plugins imgcompressplugin...), and the file with
 *  CDdsFile or CKtx1ImageCodec.
 *
 *  - A DDS file has the DX10 header and the sRGB variant of the format for sRGB pixels.
 *  - A KTX file (version 1.1) always has the linear format code: the KTX readers of Ogre and OgreNext know no sRGB code of
 *    ETC2, and Ogre none of ASTC either. Both select sRGB sampling by the texture setting of the material ("gamma" in a
 *    script, the colour slots of a datablock). ASTC blocks of sRGB pixels are encoded with the sRGB profile.
 *  - The BC formats need sides of a multiple of 4 on Direct3D and WebGL: another size is resampled to the next multiple.
 *
 *  The calls return when the work is done. A large picture is compressed in pieces, which threads of the default pool of the task
 *  manager help with; the blocks are the same as of one piece. The members have no state and may be called from several threads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTextureEncoder
{
    public:

    /** Raised when the encoder makes other files of the same input */
    static const UInt32 Version;

    /** Whether the name is that of a block format this class can put in a file */
    static bool IsBlockFormat( const CORE::CString& format );

    /** Whether a compressor for the format is registered */
    static bool IsAvailable( const CORE::CString& format );

    /**
     *  The version of a cooker for the cache of a pipeline: the version of the cooker itself without any compressor, and
     *  another number for every other set of compressors that is registered, whose textures differ
     */
    static UInt32 GetCacheVersion( UInt32 cookerVersion );

    /** The name of the plugin that has the compressor of the format; empty for a name that is no block format */
    static CORE::CString GetPluginName( const CORE::CString& format );

    /** The channels of a texel that the format keeps: 1 (BC4, EAC_R11), 2 (BC5, EAC_RG11), 3 (BC1, BC6H, ETC2_RGB) or 4; 0 for a name that is no block format */
    static UInt32 GetChannelCount( const CORE::CString& format );

    /** The file format for the block format: "ktx" for ASTC, ETC2 and EAC; BC1 and BC3 go where 'preferred' says ("dds" or "ktx"), the other BC formats in "dds" */
    static CORE::CString GetContainer( const CORE::CString& format, const CORE::CString& preferred );

    /** Whether the format has a block of its own for the alpha of 4 x 4 texels, which holds x of a normal better than red, see CTextureEncodeSettings::isNormalInAlpha */
    static bool HasAlphaBlocks( const CORE::CString& format );

    /** Whether the picture has no alpha channel or an alpha of 1 everywhere */
    static bool IsOpaque( const IMAGE::CPixelMap& picture );

    /** The file of the picture in 'file'; false with the reason in 'problem' */
    static bool Encode( const IMAGE::CPixelMap& picture         ,
                        const CTextureEncodeSettings& settings  ,
                        CORE::CDynamicBuffer& file              ,
                        CORE::CString& problem                  );

    /** Brings a picture to another size as its content asks for: normals of unit length, colour by its opacity, data and roughness without ringing */
    static bool Resize( const IMAGE::CPixelMap& picture, UInt32 width, UInt32 height, const CTextureEncodeSettings& settings, IMAGE::TPixelMapPtr& resized );

    /**
     *  The levels of a texture with a roughness in one channel, made for the normal map that it is drawn with: every level has the relief in
     *  its roughness that the normals lose at the size of the level, see IMAGE::CNormalVariance. The other channels are data
     *  @param surface the picture with the roughness, in the largest size that there is; one texel for a surface that is the same everywhere
     *  @param roughnessChannel 0 to 3 for red, green, blue and alpha; 0 for a picture of one channel
     *  @param normals the normal map in the largest size that there is, of the same texture coordinates
     *  @param width the size of the first level; for a BC format it is brought to a multiple of 4
     *  @param settings the format, the wrap mode and whether there are mipmaps count
     *  @param levels for EncodeLevels()
     *  @param largestGain the most that the relief adds to the roughness of a texel of the levels
     */
    static bool MakeRoughnessLevels( const IMAGE::CPixelMap& surface                        ,
                                     UInt32 roughnessChannel                                ,
                                     const IMAGE::CPixelMap& normals                        ,
                                     Float32 normalScale                                    ,
                                     UInt32 width                                           ,
                                     UInt32 height                                          ,
                                     const CTextureEncodeSettings& settings                 ,
                                     IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels  ,
                                     Float32& largestGain                                   ,
                                     CORE::CString& problem                                 );

    /**
     *  As Encode(), of levels that are made already: RGBA with 8 bits per channel, the largest first. The members of the settings
     *  that say how levels are made are not used. For a BC format the sides of the first level have to be a multiple of 4
     */
    static bool EncodeLevels( const IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels ,
                              const CTextureEncodeSettings& settings                      ,
                              CORE::CDynamicBuffer& file                                  ,
                              CORE::CString& problem                                      );

    /**
     *  The block format in which the blocks of the DDS file can serve as a texture with these settings, so that they need not be
     *  decoded and encoded again: the format of the settings, or BC1 or BC3 where the settings ask for BC7, which would hold the
     *  same picture in as much or more memory. Empty when there is none: another format or container, levels that are missing,
     *  a size that is no multiple of 4, no level of 'maxSize' or less (0: any size), an alpha cutoff, whose mipmaps are
     *  made for it, or normals in alpha. 'isOpaque' is whether the picture has no alpha.
     */
    static CORE::CString GetCopyFormat( const IMAGE::CDdsFile& source, const CTextureEncodeSettings& settings, UInt32 maxSize, bool isOpaque );

    /** The file with the blocks of a DDS file as they are, for settings with the format that GetCopyFormat() gave. False when that gives none */
    static bool CopyBlocks( const IMAGE::CDdsFile& source, const CTextureEncodeSettings& settings, UInt32 maxSize, bool isOpaque, CORE::CDynamicBuffer& file );

    private:

    static bool MakeLevels( const IMAGE::CPixelMap& picture, const CTextureEncodeSettings& settings, IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels, CORE::CString& problem );

    CTextureEncoder( void );
    ~CTextureEncoder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */
