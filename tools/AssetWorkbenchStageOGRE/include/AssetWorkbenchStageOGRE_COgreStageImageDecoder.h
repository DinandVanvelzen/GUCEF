/*
 *  AssetWorkbenchStageOGRE: the picture decoder of the Ogre 1.x stage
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgrePixelFormat.h>

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads pictures of the VFS with the image codecs of Ogre 1.x by the extension of the file (DDS, KTX, PNG, JPEG and what its
 *  codec plugins add), and with the codecs of gucefIMAGE when Ogre has none for it. Block compressed data of the formats BC1 to
 *  BC5 is decoded with CBlockDecoder into 8 bit RGBA pictures; the other compressed formats give the facts and no picture
 *  (the block format is STAGEBLOCKFORMAT_OTHER). It holds no state and can be used from any thread.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageImageDecoder : public ASSETWORKBENCH::CIStageImageDecoder
{
    public:

    COgreStageImageDecoder( void );

    virtual ~COgreStageImageDecoder() GUCEF_VIRTUAL_OVERRIDE;

    /** An instance for the callers that have no stage backend to ask for its image decoder */
    static COgreStageImageDecoder& GetDefault( void );

    /**
     *  The pixels of a two dimensional box of an Ogre image as an RGBA UInt8 pixel map; block compressed data of the formats
     *  CBlockDecoder knows is decoded. False with the reason; the reason stays empty when the block decoder refuses the data
     */
    static bool ConvertPixelBox( const Ogre::PixelBox& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem );

    virtual bool Read( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadFirstPicture( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageImageDecoder( const COgreStageImageDecoder& src );
    COgreStageImageDecoder& operator=( const COgreStageImageDecoder& src );

    bool Decode( const CORE::CString& vfsPath, bool firstPictureOnly, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H ? */
