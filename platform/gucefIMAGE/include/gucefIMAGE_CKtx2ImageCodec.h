/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CKTX2IMAGECODEC_H
#define GUCEF_IMAGE_CKTX2IMAGECODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CIIMAGECODEC_H
#include "gucefIMAGE_CIImageCodec.h"
#define GUCEF_IMAGE_CIIMAGECODEC_H
#endif /* GUCEF_IMAGE_CIIMAGECODEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CTextureContainerSource;

/*-------------------------------------------------------------------------*/

/**
 *  Built-in KTX 2.0 codec for uncompressed 32 bit textures with their mipmap levels, image codec "ktx2" of the codec
 *  family "ImageCodec". It needs no image library.
 *
 *  Written: RGBA 8 bit (VK_FORMAT_R8G8B8A8_SRGB or _UNORM) without supercompression, rows top to bottom
 *  ("KTXorientation" = "rd"), with a basic data format descriptor, the level data smallest level first. Pictures in
 *  RGBA, BGRA, RGB and BGR with 8 bit unsigned channels are taken, RGB and BGR get an alpha of 255; other formats are
 *  refused with a reason. A KTX2 file holds one picture here: of an image with more frames the first one is written
 *  and the log says so.
 *
 *  Parameters of the writer (Encode with parameters):
 *    "colourSpace"  "srgb" (default) or "linear"
 *    "alphaMode"    "straight" (default) or "premultiplied"; the format has no word for "opaque", it is written as straight
 *  Without them the image meta-data with these keys is used when there.
 *
 *  Read: the R8G8B8A8 and B8G8R8A8 formats, UNORM and SRGB, and the block compressed formats BC1 to BC7, ETC2 and EAC
 *  (decoded with CBlockCompression into PSF_RGBA with 8 bit channels, with 32 bit float channels for BC6H), two
 *  dimensional, one layer, one face, without supercompression or with Zstandard or zlib supercompression, which is undone
 *  with the codec "zstd" or "zlib" of the compression codec family (the plugins codecspluginZSTD and codecspluginZLIB).
 *  The result is one frame with all levels, rows top to
 *  bottom (a file with "KTXorientation" "ru" is turned over), with the meta-data "colourSpace" and "alphaMode" from the
 *  data format descriptor and "ktx2.<key>" for every other key of the file whose value is text. Other formats,
 *  the BasisLZ supercompression and the Basis Universal formats (they need a transcoder), cubemaps, arrays, three
 *  dimensional textures and sizes or offsets that do not add up are refused with a reason.
 *
 *  The module registers an instance in the codec registry of gucefCORE with CCodecRegistry::SoftwareCodecPriority,
 *  so a "ktx2" codec of an image plugin takes its place while that plugin is loaded. It is not registered in the
 *  image codec registry. Call this class directly where exactly this container has to be written.
 *
 *  The codec has no state: its members may be called from several threads at once.
 */
class GUCEF_IMAGE_EXPORT_CPP CKtx2ImageCodec : public CIImageCodec
{
    public:

    static const CString CodecFamilyName;       /**< "ImageCodec" */
    static const CString CodecTypeName;         /**< "ktx2" */
    static const CString WriterName;            /**< the value written as "KTXwriter" */
    static const CString MetaDataKeyPrefix;     /**< "ktx2.": what the meta-data keys of the other keys of a file start with */

    CKtx2ImageCodec( void );

    CKtx2ImageCodec( const CKtx2ImageCodec& src );

    virtual ~CKtx2ImageCodec() GUCEF_VIRTUAL_OVERRIDE;

    CKtx2ImageCodec& operator=( const CKtx2ImageCodec& src );

    /** Writes all levels of the first frame of the image with the default settings */
    virtual bool Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes all levels of the first frame of the image, see the parameters of the writer */
    virtual bool Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ,
                         const CORE::CValueList& params ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file from the current position of the input into the image, which is only touched when all of it could be read */
    virtual bool Decode( CORE::CIOAccess& encodedInput ,
                         CImage& outputImage           ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the header, the level index, the data format descriptor and the key/value data only, no pixels */
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the serialized image that CIMGCodec makes, from the current position of 'source', which has to be able to seek */
    virtual bool Encode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file into the serialized image of CIMGCodec */
    virtual bool Decode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Encode( source, dest ) with the parameters of the writer; the outcome is recorded for GetLastStatus() */
    virtual bool Encode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Decode( source, dest ), the reader takes no parameters; the outcome is recorded for GetLastStatus() */
    virtual bool Decode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   ) GUCEF_VIRTUAL_OVERRIDE;

    /** GUCEF_CODEC_CAPABILITY_ENCODE, _DECODE, _DETERMINISTIC and _MIP_LEVELS */
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** IMAGECAPABILITY_MIP_LEVELS */
    virtual UInt32 GetImageCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** Writes the file of the source, false with the reason in 'problem' */
    static bool Write( CTextureContainerSource& source ,
                       CORE::CIOAccess& output         ,
                       const CORE::CValueList& params  ,
                       CString& problem                );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CKTX2IMAGECODEC_H ? */
