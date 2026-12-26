/*
 *  assetpluginUNREAL: Texture2D assets to image files and textures of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H
#include "assetpluginUNREAL_CUnrealTextureReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTUREREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the source image of a Texture2D and writes it as an image file below a folder of the VFS (the intermediate of the pack),
 *  as the other importers do with their textures, and adds it to the scene. The source forms:
 *
 *   - TSCF_PNG and TSCF_JPEG: the file as it is stored (its sizes and channels are read from its header; the texture baker decodes it
 *     with the image codecs of gucefIMAGE), except the PNG file of a TSF_BGRA8 source, which holds red and blue exchanged (see
 *     CUnrealTextureReader::STextureSource::HasSwappedRedAndBlue()): it is decoded with the image codecs and written with red first.
 *     One whose red and blue are equal in every pixel is kept as it is stored. Without a codec for PNG it is not converted.
 *   - TSCF_None with the formats TSF_G8, TSF_BGRA8, TSF_RGBA8, TSF_RGBA16, TSF_G16, TSF_RGBA16F, TSF_BGRE8 and TSF_RGBE8: raw pixels,
 *     written as a PNG file; 16 bit and shared exponent channels are reduced to 8 bits (values above 1 are clipped) and the
 *     report says so. TSF_RGBA16F follows what the engine builds: a curve atlas and a texture whose compression settings keep
 *     floats (HDR, see CUnrealTextureReader::STextureSource::IsBuiltWith8Bits()) are written as a half float DDS file that holds
 *     every value (SResult::halfFloat), and the pixels of ConvertWithPixels() are its linear 8 bit reduction; any other texture
 *     is a PNG file, its colour channels sRGB encoded when the texture is an sRGB one.
 *   - TSCF_UEDELTA, the form of the MetaHuman textures of UE 5.6 and later: raw pixels behind a row prediction, reversed by
 *     CUnrealDeltaTextureDecoder and then written as the raw formats are. Formats and sizes whose layout is not established are
 *     reported as unsupported with the reason, before the payload is read.
 *   - Four 8 bit channels whose colour channels are equal in every pixel and whose alpha is opaque (masks stored as BGRA8, such
 *     as the hidden face map of an outfit) are written as one grey channel; this is lossless and the report says so.
 *
 *   - Legacy bulk data compressed with zlib in blocks (the engines before UE 5.0, flag 0x2): not supported, reported as such.
 *
 *  A payload that is compressed with Oodle is read through the provider. Without the tool the texture carries the reason
 *  "needs the oodle provider: tool not found at ..." in its report and nothing fails.
 *
 *  Not done: reducing very large sources while decoding (no source is reduced), and the mips of a platform (an editor package
 *  holds the source only).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealTextureConverter
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SResult
    {
        public:

        CORE::CString file;             /**< the VFS path of the image file */
        CORE::CString textureName;
        CORE::CString sourceFormat;     /**< for example "TSCF_PNG/TSF_BGRA8" */
        UInt32 width;
        UInt32 height;
        UInt32 channels;
        UInt32 bitsPerChannel;
        UInt32 fileChecksum;            /**< CRC-32 of the image file */
        UInt64 fileSize;
        bool reducedTo8Bit;
        bool greyAsOneChannel;          /**< four equal 8 bit channels with opaque alpha were written as one grey channel */
        bool halfFloat;                 /**< the image file is a DDS file of half floats (R16G16B16A16_FLOAT) that holds every value of a TSF_RGBA16F source */
        bool unsupported;               /**< the source is a form this reader does not decode (see error) */
        bool providerMissing;           /**< the oodle tool or the zlib codec is not there (see error) */
        bool cancelled;
        Int32 toolCode;
        CORE::CString error;            /**< why no file was made */

        SResult( void );
    };

    /** Reads the source of an export and writes the image file into the folder (a VFS folder that exists or is made) */
    static bool Convert( CUnrealPackage& package                       ,
                         UInt32 exportIndex                            ,
                         CIUnrealOodleProvider* provider               ,
                         const ASSETCONVERTER::CConversionReport* cancellation ,
                         const CORE::CString& folder                   ,
                         SResult& result                               );

    /**
     *  As Convert(), and 'pixels' receives the pixels of a raw source (TSCF_UEDELTA, TSCF_None) as the image file holds them:
     *  result.channels 8 bit samples per pixel, rows from the top. 'pixels' stays empty for sources that are PNG or JPEG files.
     *  With an empty folder no file is written; the pixels are decoded all the same.
     */
    static bool ConvertWithPixels( CUnrealPackage& package                       ,
                                   UInt32 exportIndex                            ,
                                   CIUnrealOodleProvider* provider               ,
                                   const ASSETCONVERTER::CConversionReport* cancellation ,
                                   const CORE::CString& folder                   ,
                                   SResult& result                               ,
                                   GUCEF::vector< UInt8 >& pixels                );

    /**
     *  Converts the texture and adds it to the scene, with the usage the settings of the texture say (normal map, linear mask, colour).
     *  Failures go to the report of the asset; the texture index is -1 then. The first Texture2D of the package is used when exportIndex is -1.
     *  A source that cannot be read is a warning (a texture a material names), or an error with 'readFailureIsError' (the texture is
     *  the asset itself); a source form that is not supported and a missing provider are skips either way.
     *  'channels' receives the number of channels of the image file when given.
     */
    static bool AddToScene( CUnrealPackage& package                    ,
                            Int32 exportIndex                          ,
                            CIUnrealOodleProvider* provider            ,
                            const CORE::CString& folder                ,
                            ASSETCONVERTER::CAssetScene& scene         ,
                            ASSETCONVERTER::CConversionReport& report  ,
                            Int32& textureIndex                        ,
                            bool readFailureIsError = false            ,
                            UInt32* channels = GUCEF_NULL              );

    /** The slot of a source texture entry that is a texture of the material graph */
    static const char* const MaterialGraphSlot;

    /**
     *  Gives the materials of the scene the textures the material mapper recorded: an object path and the slot or slots it is
     *  meant for (baseColorTexture, normalTexture, whose green flip is the normaliser's, emissiveTexture, occlusionTexture,
     *  metallicRoughnessTexture). A texture is resolved in the pack and converted once. An entry with "channels" is a texture
     *  built from channels of others ({ "target", "object", "channel", "scale", "bias" }, a channel without an object is the
     *  constant "bias"). A texture that cannot be read leaves the slot empty, or is 1 in a built texture, and is reported.
     *  An entry with the slot MaterialGraphSlot is a texture of the material graph (attribute "graphTexture": its name in
     *  the graph): it is added to the textureBindings of the GUCEF_material_graph extension ({ "name", "texture" }).
     *  @return the number of entries that got a texture
     */
    static UInt32 AttachToMaterials( const CUnrealObjectPathResolver& resolver ,
                                     CIUnrealOodleProvider* provider           ,
                                     const CORE::CString& folder               ,
                                     ASSETCONVERTER::CAssetScene& scene        ,
                                     ASSETCONVERTER::CConversionReport& report );

    /**
     *  The bytes of the source of a texture export, as the package stores them: all slices and mips of a raw source, or the file of a
     *  PNG or JPEG source. The failures are described in result.error, result.providerMissing, result.cancelled and result.toolCode.
     */
    static bool ReadSourceBytes( CUnrealPackage& package                       ,
                                 const CUnrealTextureReader::STextureSource& source ,
                                 CIUnrealOodleProvider* provider               ,
                                 const ASSETCONVERTER::CConversionReport* cancellation ,
                                 CORE::CDynamicBuffer& data                    ,
                                 SResult& result                               );

    /**
     *  Raw pixels of one image of the source (width x height of the source) to the channels and bits of a PNG file: 8 bit samples, red
     *  first, one channel for the grey formats, else four. 16 bit and floating point formats are reduced to 8 bits (reducedTo8Bit).
     *  False for the formats that are not handled.
     */
    static bool DecodeRawPixels( const CUnrealTextureReader::STextureSource& source, const UInt8* data, GUCEF::vector< UInt8 >& pixels, UInt32& channels, UInt32& bitsPerChannel, bool& reducedTo8Bit );

    private:

    static bool ConvertSource( CUnrealPackage& package                       ,
                               UInt32 exportIndex                            ,
                               CIUnrealOodleProvider* provider               ,
                               const ASSETCONVERTER::CConversionReport* cancellation ,
                               const CORE::CString& folder                   ,
                               SResult& result                               ,
                               GUCEF::vector< UInt8 >* pixelsOut             );

    CUnrealTextureConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */
