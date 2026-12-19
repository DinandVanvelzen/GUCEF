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

#ifndef GUCEF_IMAGE_CDDSIMAGECODEC_H
#define GUCEF_IMAGE_CDDSIMAGECODEC_H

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
 *  Built-in DDS codec for uncompressed 32 bit textures with their mipmap levels, image codec "dds" of the codec
 *  family "ImageCodec". It needs no image library.
 *
 *  Written: RGBA 8 bit, rows top to bottom and tightly packed, level 0 first. Pictures in RGBA, BGRA, RGB and BGR
 *  with 8 bit unsigned channels are taken, RGB and BGR get an alpha of 255; other formats are refused with a reason.
 *  A DDS file holds one picture here: of an image with more frames the first one is written and the log says so.
 *
 *  Parameters of the writer (Encode with parameters):
 *    "header"       "dx10" (default): the header with the DX10 extension, which states the colour space and the alpha
 *                   mode. "legacy": the header without it, which cannot state either
 *    "colourSpace"  "srgb" (default) or "linear"
 *    "alphaMode"    "straight" (default), "premultiplied" or "opaque"; a picture without alpha is always opaque
 *  Without the parameters "colourSpace" and "alphaMode" the image meta-data with these keys is used when there.
 *
 *  Read: what is written here, legacy headers with 32 bit RGB or BGR masks with or without alpha, and DX10 headers
 *  with the R8G8B8A8 and B8G8R8A8 formats, UNORM and UNORM_SRGB. The result is one frame with all levels, PSF_RGBA or
 *  PSF_BGRA with 8 bit channels as stored, with the meta-data "colourSpace" and "alphaMode" where the file states
 *  them. The block compressed formats BC1 to BC7 (legacy FourCC codes and DX10 headers, see CDdsFile) are decoded
 *  with CBlockCompression: PSF_RGBA with 8 bit channels, with 32 bit float channels for BC6H; the sRGB variants give the
 *  meta-data "colourSpace" "srgb". Cubemaps, volumes, arrays, other formats and truncated files are refused with a reason.
 *
 *  The module registers an instance in the codec registry of gucefCORE with CCodecRegistry::SoftwareCodecPriority,
 *  so a "dds" codec of an image plugin takes its place while that plugin is loaded. It is not registered in the
 *  image codec registry. Call this class directly where exactly this container has to be written.
 *
 *  The codec has no state: its members may be called from several threads at once.
 */
class GUCEF_IMAGE_EXPORT_CPP CDdsImageCodec : public CIImageCodec
{
    public:

    static const CString CodecFamilyName;       /**< "ImageCodec" */
    static const CString CodecTypeName;         /**< "dds" */
    static const CString HeaderParamName;       /**< "header" */
    static const CString HeaderDx10;            /**< "dx10" */
    static const CString HeaderLegacy;          /**< "legacy" */

    CDdsImageCodec( void );

    CDdsImageCodec( const CDdsImageCodec& src );

    virtual ~CDdsImageCodec() GUCEF_VIRTUAL_OVERRIDE;

    CDdsImageCodec& operator=( const CDdsImageCodec& src );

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

    /** Reads the headers only, no pixels */
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the serialized image that CIMGCodec makes, from the current position of 'source' */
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

#endif /* GUCEF_IMAGE_CDDSIMAGECODEC_H ? */
