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

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#include "AssetConverterLib_CTextureEncodeSettings.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODESETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  Writes the textures of one cook profile, each once per Cook() call, however many assets use it.
 *
 *  Names (relative to the root of the resource group that loads the files; also the Ogre texture names; the files are
 *  written below 'profileDir', the output folder, which is the resource path below that root):
 *    - a file of the intermediate (baked textures, extracted images): <resource path>/<its path in the intermediate>;
 *    - a file of the source of the pack: <resource path>/<its path in the pack>;
 *    - another file: <resource path>/textures/<its file name>.
 *  The resource path is the folder of the cooked files of the pack below that root (CCookSettings::resourcePath).
 *  PNG and JPEG files are copied as they are. A file in another format, and a file larger than the largest texture
 *  size of the profile, is written as PNG (resampled to fit, in linear light for colour). A file that is written in another
 *  format has the extension of that format, and that of its source with an underscore before it unless the source is a PNG:
 *  "a.tga" becomes "a_tga.png". So "a.tga" and "a.png" never share a name, also when different assets use them.
 *
 *  The blocks of a block compressed DDS source are copied where the profile asks for their format, or for BC7 and they are BC1 or
 *  BC3 (CTextureEncoder::GetCopyFormat()): they are not decoded and encoded a second time.
 *
 *  A caller whose reader is the GPU says so with a TReader. It gets the block format of the profile with its mipmaps
 *  (CTextureEncoder) as <name>[.<kind>].dds or .ktx, where the kind tells apart what one source is used for: "normal",
 *  "normalxyz", "normalag", "mask", "red", "roughness", "opacity", "cut<cutoff of 0 to 255>", the name of the format where the usage of the texture asks for another one than the kind
 *  has, and the wrap modes "clamp" and "mirror". A texture that needs less than the profile gives (CAssetTexture::maxSize) has its side before
 *  the kind (".s512"), as another asset can need the same source larger. A name follows from the texture, its use and the profile alone, not from the order
 *  in which assets are cooked. The format depends on the usage of the
 *  texture, on what the reader needs and on whether the picture has alpha. Without the compressor plugin of the format the
 *  picture is written as for READER_PICTURE, which is reported.
 *
 *  Derived textures, which the material mapping makes (a metal-roughness texture with the occlusion packed into red
 *  and the factors folded in, an emissive texture with its factor folded in), are baked with CTextureBaker into
 *  <resource path>/textures/derived/ (the folder textures/derived of the output folder), named after the hash of the sources and the operations, so the
 *  same derivation is written once, within a run and across runs.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTextureCooker
{
    public:

    /** 'reportSource' is the name under which the texture cooker reports: that of the cooker it works for */
    CTextureCooker( const CORE::CString& profileDir      ,
                    const CORE::CString& resourcePath    ,
                    const CORE::CString& intermediateDir ,
                    const CORE::CString& sourceRoot      ,
                    const CCookProfile& profile          ,
                    const CORE::CString& reportSource    );

    ~CTextureCooker();

    /**
     *  Whether the engine finds the six files of a cube texture when they are block compressed (true by default). Without it a cube is block
     *  compressed only in a format whose file holds all faces, and is six pictures otherwise
     */
    void SetCompressedFaceFiles( bool hasCompressedFaceFiles );

    /** The profile the textures are cooked for */
    const CCookProfile& GetProfile( void ) const;

    /** What reads the cooked texture */
    enum EReader
    {
        READER_PICTURE = 0  ,   /**< code that reads pixels (terrain layers, look up tables, light maps): PNG, JPEG or half floats, never block compressed */
        READER_ALL_CHANNELS ,   /**< a shader that uses every channel */
        READER_OPACITY      ,   /**< a shader that uses the alpha of the texture as opacity */
        READER_NORMAL_XY    ,   /**< a normal map stage that computes z from x and y */
        READER_RED          ,   /**< a shader that uses the red channel only */
        READER_ROUGHNESS    ,   /**< as READER_RED, of a channel with a perceptual roughness: its mipmaps average the width of the lobe and not the number */
        READER_NORMAL_XA_Y      /**< as READER_NORMAL_XY, of a stage that takes x from red times alpha: a format with blocks for alpha has x there (CTextureEncodeSettings::isNormalInAlpha) */
    };
    typedef enum EReader TReader;

    /**
     *  The texture as the profile needs it; its resource name in 'name'. False, reported, when it cannot be written.
     *  'alphaCutoff' is for READER_OPACITY: the alpha from which the reader draws a texel, below 0 when it blends. The mipmaps of
     *  a block compressed texture then cover the same part of the surface as the picture
     */
    bool Cook( const CAssetTexture& texture, CORE::CString& name, CConversionReport& report, TReader reader = READER_PICTURE, Float32 alphaCutoff = -1.0f );

    /**
     *  The block format of a texture that this object wrote ("BC7"); empty for a picture and for a name it did not write. A
     *  normal map in a format of two channels needs a stage that computes z
     */
    CORE::CString GetBlockFormat( const CORE::CString& name ) const;

    /** Whether a texture that this object wrote has x in alpha, see READER_NORMAL_XA_Y: its stage has to compute z */
    bool IsNormalInAlpha( const CORE::CString& name ) const;

    /** The block format the profile gives a texture for the reader; empty when it asks for a picture */
    CORE::CString SelectBlockFormat( TTextureUsage usage, TReader reader, bool hasAlpha ) const;

    /** As SelectBlockFormat(), with the compressor for the format there; a compressor that is missing is reported once per format */
    bool CanCompress( TTextureUsage usage, TReader reader, bool hasAlpha, CORE::CString& format, CConversionReport& report );

    /**
     *  Writes the six faces of a cube texture (TEXTURESHAPE_CUBE) as PNG files <base>_rt.png, <base>_lf.png, <base>_up.png,
     *  <base>_dn.png, <base>_fr.png and <base>_bk.png, the suffixes Ogre appends to the name of a cube texture to find its faces
     *  (faces 0 to 5 are +X, -X, +Y, -Y, +Z, -Z of the render system, the order of faceFiles: right, left, up, down, forward,
     *  backward). The faces are written as they are: the orientation of the faces of the intermediate is that of Direct3D cube maps,
     *  which is the layout of the face files of Ogre. 'name' is <base>.png, the name of the texture of a texture unit with the
     *  type 'cubic'; the file of that name is not written. For another reader than READER_PICTURE the faces are block compressed:
     *  in the one file <base>.cube.dds of a format that has DDS files, else in six files with the extension of their format.
     *
     *  Six faces with floating point channels (EXR, HDR) keep their range: they become one file, <base>.cube.dds, with all faces,
     *  their mipmaps and the format of GetLightFormat(), whoever reads it. Both render engines load a cube from such a file.
     *
     *  False, reported, when a face is missing, unreadable or the faces differ in size.
     */
    bool CookCube( const CAssetTexture& texture, CORE::CString& name, CConversionReport& report, TReader reader = READER_PICTURE );

    /** The suffix Ogre appends to the base name of a cube texture for the face (0 to 5): "_rt", "_lf", "_up", "_dn", "_fr", "_bk" */
    static const char* GetCubeFaceSuffix( UInt32 face );

    /** The resource names of the files of the cube texture with the name that CookCube() gave: its six faces, or the one file of a <base>.cube.dds */
    static void GetCubeFaceNames( const CORE::CString& name, CORE::CString::StringVector& faces );

    /**
     *  Writes a picture with floating point channels (EXR, HDR) as a DDS file of half floats (R16G16B16A16_FLOAT, one level,
     *  alpha 1 for a picture without alpha, a single channel picture in all three colour channels): the values are kept, not
     *  clamped to 0..1 (values beyond the range of a half float are limited to it, not a number becomes 0). The name is that of
     *  the source below the resource path with the extension ".dds"; 'width' and 'height' are the size of the picture as
     *  the file has it. A picture is written once per cook. The profile limit on the texture size does not apply: the
     *  linear light of a lightmap is not resampled. 'isLight': the texels are light, written in the format of GetLightFormat()
     *  instead. 'withMips': with the whole chain of mipmaps. False, reported under 'label', when the file cannot be read or written.
     */
    bool CookFloatPicture( const CORE::CString& source, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, CConversionReport& report, bool isLight = false, bool withMips = false );

    /**
     *  The format for a texture with this light: that of the profile for TEXTUREUSAGE_HDR when it can hold the texels, else "RGBA16F".
     *  "R11G11B10F" and "BC6H" hold no value below 0 and no alpha but 1. "BC6H" also needs its image compressor and a texture whose
     *  size, 'width' x 'height' of the largest level, is a multiple of 4.
     */
    static CORE::CString GetLightFormat( const CCookProfile& profile, const GUCEF::vector< Float32 >& rgba, UInt32 width, UInt32 height );

    /** The format of one texture for light with both formats of GetLightFormat(); an empty one stands for no light yet */
    static CORE::CString CombineLightFormats( const CORE::CString& first, const CORE::CString& second );

    static IMAGE::CDdsFile::TFormat GetLightDdsFormat( const CORE::CString& format );

    /**
     *  Writes one level at 'target' in a format of GetLightFormat(). Values beyond the range get the largest of the format, and are
     *  counted in 'limited'; not a number becomes 0. False when the level does not have 'targetSize' bytes or cannot be compressed
     */
    static bool StoreLight( const GUCEF::vector< Float32 >& rgba, UInt32 width, UInt32 height, const CORE::CString& format, Float32 quality, void* target, UInt64 targetSize, UInt32& limited );

    /** The next smaller level of RGBA texels: half the size, at least 1, every texel the average of what it covers */
    static void HalveFloatPicture( GUCEF::vector< Float32 >& rgba, UInt32& width, UInt32& height );

    /** Reads the picture of the VFS with its floating point channels as RGBA; false, with the reason in 'problem', when it has other channels or cannot be read */
    static bool LoadFloatPicture( const CORE::CString& vfsPath, UInt32& width, UInt32& height, GUCEF::vector< Float32 >& rgba, CORE::CString& problem );

    /** A texture made with the operations of the texture from its sources; its resource name in 'name'. 'alphaCutoff' as for Cook() */
    bool CookDerived( const CAssetTexture& derived, CORE::CString& name, CConversionReport& report, TReader reader = READER_PICTURE, Float32 alphaCutoff = -1.0f );

    /**
     *  A texture with a roughness in one channel, for a surface that is drawn with a normal map. What the normal map loses when it is made smaller,
     *  for the profile and in its mipmaps, goes into the roughness of the level that lacks it (IMAGE::CNormalVariance), so that highlights
     *  get wider instead of glittering. Both sources are decoded in their full size, also block compressed ones, whose own mipmaps know
     *  nothing of each other. The texture has the size of the larger of the two as they are cooked, and a name that follows from both.
     *
     *  A surface with one roughness everywhere gets a texture only when the relief adds more than LeastRoughnessGain somewhere, and so does
     *  a texture that is written without mipmaps.
     *
     *  @param surface the texture as for CookDerived(), with every factor in its operations: the factors of the reader have to be 1. Without
     *         sources: the surface is the same everywhere and has the values of 'flatValues'
     *  @param flatValues red, green, blue and alpha for a surface without sources, else NULL
     *  @param roughnessChannel 0 to 3; 0 for a surface whose operations leave one channel
     *  @param normals the normal map: a picture that is drawn with the same texture coordinates
     *  @param normalScale the scale of the normal map in the material
     *  @return false, with 'name' unchanged, when there is no texture: the relief adds too little, or a source cannot be read. The caller cooks the
     *          material as if there was no normal map
     */
    bool CookRoughness( const CAssetTexture& surface, const Float32* flatValues, UInt32 roughnessChannel, const CAssetTexture& normals, Float32 normalScale,
                        TReader reader, CORE::CString& name, CConversionReport& report );

    /** What a relief has to add to a roughness, from 0 to 1, to be worth a texture that would not be there without it */
    static const Float32 LeastRoughnessGain;

    /** Whether the main source of the texture has no alpha channel or an alpha of 1 everywhere (results are kept per source) */
    bool HasOpaqueAlpha( const CAssetTexture& texture );

    /**
     *  Whether a channel (0 to 3) of the main source of the texture has one value to the eye: its values differ by 4 of 255 at most. 'value', 0 to 1, is then the
     *  one in the middle: a material can have it in the place of the texture (results are kept per source)
     */
    bool IsFlatChannel( const CAssetTexture& texture, UInt32 channel, Float32& value );

    /**
     *  Writes, once per cook, a generated round dot (white, colour and alpha falling off smoothly to the edge) and gives its
     *  resource name: what a particle draws when its material has no texture the cooker can use
     */
    bool CookSoftDot( CORE::CString& name, CConversionReport& report );

    /** The VFS path of a resource name */
    CORE::CString ToVfsPath( const CORE::CString& name ) const;

    /** The resource name of a VFS path below the output folder; false for a path outside it */
    bool ToResourceName( const CORE::CString& vfsPath, CORE::CString& name ) const;

    /** The number of files written in this Cook() call */
    UInt32 GetWrittenCount( void ) const;

    private:

    CORE::CString GetOutputName( const CORE::CString& sourcePath ) const;

    /** The name without its extension of a source that is written in another format: "<name>_tga" for a .tga, "<name>" for a .png */
    CORE::CString GetConvertedStem( const CORE::CString& sourcePath ) const;

    /** One remark per format the profile asks for and there is no compressor for. Not an approximation: the pictures lose nothing */
    void ReportMissingFormat( const CORE::CString& format, const CORE::CString& writtenAs, CConversionReport& report );

    /** The size in which a texture is cooked whose picture has the given one */
    void GetFittedSize( const CAssetTexture& texture, UInt32 width, UInt32 height, UInt32& fittedWidth, UInt32& fittedHeight ) const;

    /** The largest side in which a texture is cooked whose picture has the given size, 0 when that is the size of the picture */
    UInt32 GetSideLimit( const CAssetTexture& texture, UInt32 width, UInt32 height ) const;

    /** Whether the profile or the texture can ask for another size than that of the picture */
    bool MayChangeSize( const CAssetTexture& texture ) const;

    /** ".s512" for a texture that is cooked smaller than the profile asks for, as another model can need the same source larger; else empty */
    CORE::CString GetSizeSuffix( const CAssetTexture& texture, UInt32 width, UInt32 height ) const;

    /** Brings the picture to the size of GetFittedSize() as its content asks for, colour weighed by an alpha that is opacity; false, reported, when that fails */
    bool FitPicture( IMAGE::TPixelMapPtr& picture, const CAssetTexture& texture, IMAGE::TImageContent content, bool isAlphaOpacity, CConversionReport& report ) const;

    /** What the pixels of a texture are for the reader */
    static IMAGE::TImageContent GetContent( const CAssetTexture& texture, TReader reader );

    /** "", ".normal", ".mask.clamp": what tells the files of one source apart that are encoded in another way */
    CORE::CString GetKindSuffix( const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, bool hasAlpha, const CORE::CString& format ) const;

    CTextureEncodeSettings GetEncodeSettings( const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& format ) const;

    /** The file with the format of the settings: 'blocks' as they are when they fit (CTextureEncoder::GetCopyFormat()), else the picture encoded. NULL: no blocks */
    bool EncodePicture( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                        CORE::CDynamicBuffer& file, CORE::CString& problem, CConversionReport& report ) const;

    /** Reads the blocks of a source of the VFS that is a block compressed DDS file; false for another file */
    static bool LoadSourceBlocks( const CORE::CString& source, IMAGE::CDdsFile& blocks );

    /** Writes the picture with the settings, once per process for the same contents. 'contentKey' identifies the picture */
    bool WriteBlocks( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                      const CORE::CString& contentKey, const CORE::CString& outputName, CConversionReport& report );

    /** As WriteBlocks() for the six faces of a cube in one DDS file. The pictures are released */
    bool WriteCubeBlocks( GUCEF::vector< IMAGE::TPixelMapPtr >& faces, const GUCEF::vector< IMAGE::CDdsFile >& blocks, const CAssetTexture& texture, const CTextureEncodeSettings& settings,
                          const CORE::CString& contentKey, const CORE::CString& outputName, CConversionReport& report );

    /**
     *  The block compressed file of a picture under 'stem' (a resource name without extension). 'isHandled' is false when the
     *  profile asks for a picture or there is no compressor: the caller writes the picture. 'blocks' are those of the source, NULL
     *  for a source that has none and for a picture that is made of its sources
     */
    bool CookBlocks( const IMAGE::TPixelMapPtr& picture, const IMAGE::CDdsFile* blocks, const CAssetTexture& texture, TReader reader, Float32 alphaCutoff, const CORE::CString& cookKey,
                     const CORE::CString& contentKey, const CORE::CString& stem, bool& isHandled, CORE::CString& name, CConversionReport& report );

    /** CookCube() for six faces with floating point channels. 'key' identifies the cube */
    bool CookFloatCube( const CAssetTexture& texture, const CORE::CString::StringVector& sources, const CORE::CString& key, CORE::CString& name, CConversionReport& report );

    /** Reports once that there is no image compressor for the format of the profile for light */
    void CheckLightFormat( CConversionReport& report );

    bool FitToProfile( const CORE::CString& vfsPath, const CAssetTexture& texture, TReader reader, CConversionReport& report );

    CTextureCooker( const CTextureCooker& src );              /**< not implemented */
    CTextureCooker& operator=( const CTextureCooker& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;

    CORE::CString m_profileDir;
    CORE::CString m_resourcePath;
    CORE::CString m_intermediateDir;
    CORE::CString m_sourceRoot;
    CCookProfile m_profile;
    CORE::CString m_reportSource;
    bool m_hasCompressedFaceFiles;
    CTextureBaker m_baker;
    TStringMap m_cooked;            /**< source VFS path to the resource name written for it */
    GUCEF::map< CORE::CString, bool > m_opaqueAlpha;    /**< HasOpaqueAlpha() per source */
    GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > m_flatChannels;   /**< IsFlatChannel() per source: the values of the four channels, below 0 for one that varies */
    typedef GUCEF::map< CORE::CString, std::pair< UInt32, UInt32 > > TSizeMap;
    TSizeMap m_floatSizes;          /**< the size of the pictures CookFloatPicture() wrote, per source and kind */
    TStringMap m_owners;            /**< lower case resource name to what it was written from: the source VFS path, or the contents and settings of block compressed files */
    TStringMap m_blockFormats;      /**< the resource names of block compressed textures to their format */
    GUCEF::set< CORE::CString > m_normalsInAlpha;       /**< the resource names of the textures with x of a normal in alpha */
    GUCEF::set< CORE::CString > m_withoutRelief;        /**< the keys of CookRoughness() that gave no texture */
    GUCEF::set< CORE::CString > m_missingFormats;       /**< the formats ReportMissingFormat() has reported */
    UInt32 m_written;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */
