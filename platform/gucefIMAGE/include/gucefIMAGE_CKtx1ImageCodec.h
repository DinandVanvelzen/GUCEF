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

/**
 *  Built-in reader of KTX 1.1 texture files, image codec "ktx" of the codec family "ImageCodec". It needs no image
 *  library and cannot write: KTX 2.0 is the format to write, see CKtx2ImageCodec.
 *
 *  Read: two dimensional textures with one layer and one face, in little and big endian files, with the mipmap levels
 *  that are stored (a file that asks for generated levels has its one stored level).
 *    - uncompressed: GL_UNSIGNED_BYTE with GL_RGBA, GL_RGB, GL_BGRA and GL_BGR, with the rows padded to 4 bytes as the
 *      format says; the result is PSF_RGBA or PSF_BGRA with 8 bit channels, a picture without alpha gets 255
 *    - block compressed: the S3TC (BC1 to BC3), RGTC (BC4, BC5) and BPTC (BC6H, BC7) formats of OpenGL, and ETC1, ETC2 and
 *      EAC; the result is the picture CBlockCompression gives, PSF_RGBA with 8 bit channels or floats for BC6H
 *  Rows run top to bottom as the file says with the key "KTXorientation": a value of "T=u" is turned over, "T=d" and a file
 *  without the key are taken as they are. The meta-data of the image has "colourSpace" from the sRGB variants of the formats and
 *  "ktx.<key>" for every key of the file whose value is text. Cubemaps, arrays, three dimensional textures, other formats and
 *  sizes or offsets that do not add up are refused with a reason.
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

    CKtx1ImageCodec( void );

    CKtx1ImageCodec( const CKtx1ImageCodec& src );

    virtual ~CKtx1ImageCodec() GUCEF_VIRTUAL_OVERRIDE;

    CKtx1ImageCodec& operator=( const CKtx1ImageCodec& src );

    /** KTX 1.1 files are not written: false */
    virtual bool Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file from the current position of the input into the image, which is only touched when all of it could be read */
    virtual bool Decode( CORE::CIOAccess& encodedInput ,
                         CImage& outputImage           ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the header and the key/value data only, no pixels */
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    ) GUCEF_VIRTUAL_OVERRIDE;

    /** KTX 1.1 files are not written: false */
    virtual bool Encode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a file into the serialized image of CIMGCodec */
    virtual bool Decode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   ) GUCEF_VIRTUAL_OVERRIDE;

    /** KTX 1.1 files are not written: false, recorded for GetLastStatus() */
    virtual bool Encode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   ) GUCEF_VIRTUAL_OVERRIDE;

    /** As Decode( source, dest ), the reader takes no parameters; the outcome is recorded for GetLastStatus() */
    virtual bool Decode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   ) GUCEF_VIRTUAL_OVERRIDE;

    /** GUCEF_CODEC_CAPABILITY_DECODE, _DETERMINISTIC and _MIP_LEVELS */
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** IMAGECAPABILITY_MIP_LEVELS */
    virtual UInt32 GetImageCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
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
