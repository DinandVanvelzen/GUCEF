/*
 *  AssetWorkbenchLib: the picture decoder of a backend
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

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#define ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** Reads a picture file of the VFS with the image codecs of the line (from the engine part of CWorkbenchImageReader and CTextureView) */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageImageDecoder
{
    public:

    virtual ~CIStageImageDecoder();

    /**
     *  On any thread: the facts and the pictures or blocks of a file; false with the reason in 'problem' when the file cannot be read
     *  or no codec reads it. True with a reason in 'problem' when the facts are valid and the pixels could not be made
     */
    virtual bool Read( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem ) = 0;

    /**
     *  On any thread: the facts and the first picture only (level 0 of the first face, slice or frame as 8 bit RGBA, or the blocks of
     *  it), for a caller that needs no other level. False with the reason in 'problem' when there is no such picture
     */
    virtual bool ReadFirstPicture( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem ) = 0;

    protected:

    CIStageImageDecoder( void );

    private:

    CIStageImageDecoder( const CIStageImageDecoder& src );
    CIStageImageDecoder& operator=( const CIStageImageDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */
