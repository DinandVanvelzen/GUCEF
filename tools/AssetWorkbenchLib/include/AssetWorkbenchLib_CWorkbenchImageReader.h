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

#include <OgreImage.h>
#include <OgrePixelFormat.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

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
 *  Reads pictures of the VFS for the workbench, the one reader of the texture view and of the background of a photo: the
 *  image codecs of Ogre by the extension of the file (DDS, KTX, PNG, JPEG and what its codec plugins add), and the codecs of
 *  gucefIMAGE when Ogre has none for it. It holds no state and can be used from any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchImageReader
{
    public:

    /** Which codecs read a file */
    enum EDecoder
    {
        DECODER_NONE = 0 ,  /**< the file was not read */
        DECODER_OGRE     ,  /**< the Ogre image holds the file */
        DECODER_GUCEFIMAGE  /**< the gucefIMAGE image holds the file */
    };

    /**
     *  Reads and decodes a file of the VFS: 'ogreImage' or 'image' receives it, as the returned decoder says. DECODER_NONE with
     *  the reason in 'problem' when the file cannot be read or no codec reads it
     */
    static EDecoder Read( const CORE::CString& vfsPath, Ogre::Image& ogreImage, IMAGE::CImage& image, CORE::CString& problem );

    /**
     *  The first picture of a file of the VFS (level 0 of the first face, slice or frame) as RGBA with 8 bits per channel, the
     *  first row at the top; a picture without alpha gets alpha 255. False with the reason
     */
    static bool ReadPixelMap( const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  The pixels of a two dimensional box of an Ogre image as an RGBA UInt8 pixel map; block compressed data of the formats
     *  CBlockDecoder knows is decoded. False with the reason; the reason stays empty when the block decoder refuses the data
     */
    static bool ConvertPixelBox( const Ogre::PixelBox& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /** A pixel map of any format and data type with colour or grey channels as a new RGBA UInt8 map; false with the reason */
    static bool ConvertToRgba8( const IMAGE::CPixelMap& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    /**
     *  ReadPixelMap() of a path of the VFS or of the disk: a file of the disk that no mount of the VFS holds is read through a
     *  mount of its folder that is gone again afterwards
     */
    static bool ReadPixelMapOfPath( const CORE::CString& path, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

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
