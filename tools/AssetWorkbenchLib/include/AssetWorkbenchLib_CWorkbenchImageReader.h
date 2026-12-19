/*
 *  AssetWorkbenchLib: a picture of the VFS, read with the codecs of Ogre or of gucefIMAGE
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#define ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads pictures of the VFS for the workbench, the one reader of the background of a photo and of the thumbnails: the file is
 *  decoded by an image decoder of a stage backend (CIStageImageDecoder). The functions without a decoder use the decoder of the
 *  Ogre 1.x stage. It holds no state and can be used from any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchImageReader
{
    public:

    /**
     *  The first picture of a file of the VFS (level 0 of the first face, slice or frame) as RGBA with 8 bits per channel, the
     *  first row at the top; a picture without alpha gets alpha 255. False with the reason
     */
    static bool ReadPixelMap( const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  The first picture of the content of a picture file that is in memory, with the image codecs of gucefIMAGE chosen by the
     *  extension ("png"), as RGBA with 8 bits per channel. False with the reason
     */
    static bool ReadPixelMapOfBuffer( CORE::CDynamicBuffer& data, const CORE::CString& extension, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /** ReadPixelMap() with the decoder of a stage backend */
    static bool ReadPixelMap( CIStageImageDecoder& decoder, const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  The first picture of a decoded image as RGBA with 8 bits per channel: the first level of the first frame, or the picture
     *  of the blocks of the block formats CBlockDecoder knows. False with the reason
     */
    static bool GetFirstPixelMap( const CStageDecodedImage& decoded, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  The picture of the blocks of a decoded image (the formats CBlockDecoder knows) as RGBA with 8 bits per channel. False with
     *  the reason when the image has no blocks or the block format is not decoded
     */
    static bool DecodeBlocks( const CStageDecodedImage& decoded, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /** A pixel map of any format and data type with colour or grey channels as a new RGBA UInt8 map; false with the reason */
    static bool ConvertToRgba8( const IMAGE::CPixelMap& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  ReadPixelMap() of a path of the VFS or of the disk: a file of the disk that no mount of the VFS holds is read through a
     *  mount of its folder that is gone again afterwards
     */
    static bool ReadPixelMapOfPath( const CORE::CString& path, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /** ReadPixelMapOfPath() with the decoder of a stage backend */
    static bool ReadPixelMapOfPath( CIStageImageDecoder& decoder, const CORE::CString& path, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  The path in the VFS of a file given as a path of the VFS or as a path of the disk below a mount (or a volume root) of the
     *  VFS; false when the VFS has no such file either way
     */
    static bool ResolveVfsPath( const CORE::CString& path, CORE::CString& vfsPath );

    private:

    CWorkbenchImageReader( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */
