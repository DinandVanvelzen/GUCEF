/*
 *  AssetConverterLib: half float DDS textures over IMAGE::CDdsFile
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

#ifndef ASSETCONVERTERLIB_CDDSIMAGEWRITER_H
#define ASSETCONVERTERLIB_CDDSIMAGEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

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
 *  Makes the half float textures that the intermediate carries for data the 8 bit textures cannot hold (curve atlases,
 *  light profiles, HDR images): a DDS file of the format R16G16B16A16_FLOAT with one mip level, which the Ogre DDS codec
 *  loads. A thin layer over IMAGE::CDdsFile, which does the DDS format; this converts float pixels to half floats
 *  (MATH::CFloat16) and stores the bytes in the VFS.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CDdsImageWriter
{
    public:

    /** Makes the texture from 'width' x 'height' pixels of four floats (red, green, blue, alpha), the top row first */
    static bool MakeRgba16F( UInt32 width, UInt32 height, const Float32* rgba, IMAGE::CDdsFile& dds );

    /** The bytes of the file of MakeRgba16F() */
    static bool ToBuffer( UInt32 width, UInt32 height, const Float32* rgba, CORE::CDynamicBuffer& bytes );

    /** Writes the file of MakeRgba16F() to a file of the VFS, replacing it; the folder is made when it is not there */
    static bool Store( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* rgba );

    private:

    CDdsImageWriter( void );
    ~CDdsImageWriter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CDDSIMAGEWRITER_H ? */
