/*
 *  AssetWorkbenchStageOGRENEXT: the image decoder of the cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The picture reader of the OgreNext line: a file of the VFS is read with the codecs of Image2 (the DDS and other GPU ready
 *  formats of OgreNext, and every format of gucefIMAGE through OgreNextCodec_GucefIMAGE), and with the image codecs of gucefIMAGE
 *  directly when no codec of OgreNext knows the file. Block compressed pictures give their blocks and, for the formats of
 *  CBlockDecoder, their pixels as 8 bit RGBA. Any thread; it touches no state of the Root
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageImageDecoder : public ASSETWORKBENCH::CIStageImageDecoder
{
    public:

    COgreNextStageImageDecoder( void );

    virtual ~COgreNextStageImageDecoder() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Read( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadFirstPicture( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool Decode( const CORE::CString& vfsPath, bool firstPictureOnly, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem );

    COgreNextStageImageDecoder( const COgreNextStageImageDecoder& src );
    COgreNextStageImageDecoder& operator=( const COgreNextStageImageDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H ? */
