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

#ifndef GUCEF_IMAGE_CKTX1IMAGECODEC_H
#define GUCEF_IMAGE_CKTX1IMAGECODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  Built-in codec of KTX 1.1 texture files, image codec "ktx" of the codec family "ImageCodec". It needs no image
 *  library. KTX 1.1 is for consumers that read no KTX 2.0, see CKtx2ImageCodec.
 *
 *  Read: two dimensional textures with one layer and one face, in little and big endian files, with the mipmap levels
 *  that are stored (a file that asks for generated levels has its one stored level).
 *    - uncompressed: GL_UNSIGNED_BYTE with GL_RGBA, GL_RGB, GL_BGRA and GL_BGR, with the rows padded to 4 bytes as the
 *      format says; the result is PSF_RGBA or PSF_BGRA with 8 bit channels, a picture without alpha gets 255
 *    - block compressed: the S3TC (BC1 to BC3), RGTC (BC4, BC5) and BPTC (BC6H, BC7) formats of OpenGL, and ETC1, ETC2 and
 *      EAC; the result is the picture CBlockCompression gives, PSF_RGBA with 8 bit channels or floats for BC6H
 *    - ASTC, linear and sRGB, with the Decompress() of the registered image compressor that has the format; without one the
 *      file is refused
 *  Rows run top to bottom as the file says with the key "KTXorientation": a value of "T=u" is turned over, "T=d" and a file
 *  without the key are taken as they are. The meta-data of the image has "colourSpace" from the sRGB variants of the formats and
 *  "ktx.<key>" for every key of the file whose value is text. Cubemaps, arrays, three dimensional textures, other formats and
 *  sizes or offsets that do not add up are refused with a reason.
 *
 *  Written: little endian two dimensional textures with one layer and one face, "KTXorientation" = "S=r,T=d" (rows top to
 *  bottom), the largest level first. Encode() writes pictures with 8 bit unsigned channels in RGBA, BGRA, RGB and BGR
 *  uncompressed as GL_RGBA with GL_UNSIGNED_BYTE (GL_SRGB8_ALPHA8 or GL_RGBA8), RGB and BGR get an alpha of 255; of an
 *  image with more frames the first one is written and the log says so. WriteBlockLevels() writes levels that are block
 *  compressed already. The format has no field for the alpha mode, none is written.
 *
 *  Parameter of the writer:
 *    "colourSpace"  "srgb" or "linear": which of the two internal formats of OpenGL is written. Without it the picture
 *                   writer takes the image meta-data with this key, and else sRGB; the block writer takes sRGB for the
 *                   formats that have an sRGB internal format and linear for the others
 *
 *  What the KTX codec of OGRE 1.x reads of the files written here: "BC1", "BC2", "BC3", "ETC1", "ETC2_RGB",
 *  "ETC2_RGB_A1", "ETC2_RGBA" and "ASTC_4x4" to "ASTC_12x12", all with a linear internal format only, so sRGB data
 *  for it is written with "colourSpace" "linear" and sampled with the hardware gamma setting of the texture. It reads no
 *  "BC4", "BC5", "BC6H", "BC7", EAC and uncompressed files and no sRGB internal format.
 *
 *  The module registers an instance in the codec registry of gucefCORE with CCodecRegistry::SoftwareCodecPriority,
 *  so a "ktx" codec of an image plugin takes its place while that plugin is loaded. It is not registered in the
 *  image codec registry.
 *
 *  The codec has no state: its members may be called from several threads at once.
 */
class GUCEF_IMAGE_EXPORT_CPP CKtx1ImageCodec : public CIImageCodec
{
    public:

    static const CString CodecFamilyName;       /**< "ImageCodec" */
    static const CString CodecTypeName;         /**< "ktx" */
    static const CString MetaDataKeyPrefix;     /**< "ktx.": what the meta-data keys of the other keys of a file start with */

    /** The blocks of each mipmap level of a block compressed texture, level 0 first */
    typedef GUCEF::vector< const CORE::CDynamicBuffer* > TLevelBufferVector;

    /**
     *  Writes a file of a block compressed texture from the current position of the output. The formats are "BC1" (the
     *  RGBA variant of DXT1), "BC2", "BC3", "BC4", "BC4_SNORM", "BC5", "BC5_SNORM", "BC6H" (unsigned), "BC6H_SIGNED",
     *  "BC7", "ETC1", "ETC2_RGB", "ETC2_RGB_A1", "ETC2_RGBA", "EAC_R11", "EAC_R11_SNORM", "EAC_RG11", "EAC_RG11_SNORM"
     *  and "ASTC_4x4" to "ASTC_12x12". The blocks are written as they are.
     *
     *  @param width width of level 0 in pixels
     *  @param height height of level 0 in pixels
     *  @param levels 1 up to the full chain; level L measures max( 1, floor( size / 2^L ) ) and holds exactly the whole blocks of that size
     *  @param params see the parameter of the writer. "srgb" is refused for a format without an sRGB internal format
     *  @return false with the reason in the log; nothing is written when the input is refused
     */
    static bool WriteBlockLevels( const CString& format            ,
                                  UInt32 width                     ,
                                  UInt32 height                    ,
                                  const TLevelBufferVector& levels ,
                                  CORE::CIOAccess& output          ,
                                  const CORE::CValueList& params   );

    CKtx1ImageCodec( void );

    CKtx1ImageCodec( const CKtx1ImageCodec& src );

    virtual ~CKtx1ImageCodec() GUCEF_VIRTUAL_OVERRIDE;

    CKtx1ImageCodec& operator=( const CKtx1ImageCodec& src );

    /** Writes all levels of the first frame of the image uncompressed, see the class description */
    virtual bool Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Encode( inputImage, encodedOutput ) with the parameter of the writer */
    virtual bool Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ,
                         const CORE::CValueList& params ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file from the current position of the input into the image, which is only touched when all of it could be read */
    virtual bool Decode( CORE::CIOAccess& encodedInput ,
                         CImage& outputImage           ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the header and the key/value data only, no pixels */
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the serialized image that CIMGCodec makes, from the current position of 'source', which has to be able to seek */
    virtual bool Encode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file into the serialized image of CIMGCodec */
    virtual bool Decode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Encode( source, dest ) with the parameter of the writer; the outcome is recorded for GetLastStatus() */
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

#endif /* GUCEF_IMAGE_CKTX1IMAGECODEC_H ? */
