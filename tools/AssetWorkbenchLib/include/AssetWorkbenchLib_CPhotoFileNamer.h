/*
 *  AssetWorkbenchLib: the names of the files of a photo of the photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOFILENAMER_H
#define ASSETWORKBENCHLIB_CPHOTOFILENAMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/**
 *  The names of the files of a shot: "<model>_<rig>_<number>" followed by a suffix. The model is the stem of the file of the model
 *  and the rig the name of the light rig, both reduced to [A-Za-z0-9_-]; long names are shortened so that every file name of a
 *  shot fits in CAssetCapture::MaxSheetFileNameBytes bytes, whatever its number becomes. The number is one above the highest that
 *  any file of a shot of the same prefix has in the folder, with at least four digits.
 *
 *  Files of a shot: "<base>.png", "<base>_mask.png", "<base>_mip<level>.png" with the index "<base>.mips.json",
 *  "<base>.gupimg", "<base>.dds", "<base>.ktx2" and the sidecar "<base>.json".
 *
 *  The base name of an animated photo has the name of the animation before the number, "<model>_<rig>_<animation>_<number>", and
 *  every file says its size: "<base>_<width>x<height>_d<direction>.gupimg", "<base>_<width>x<height>_sheet<number>.png",
 *  "<base>_<width>x<height>_contact.png" and the sidecar "<base>_<width>x<height>.json".
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoFileNamer
{
    public:

    static const UInt32 MinNumberDigits = 4;
    static const UInt32 ReservedNumberDigits = 10;  /**< the room a number is given when the names are shortened */
    static const UInt32 LongestSuffixBytes = 10;    /**< ".mips.json" and "_mip32.png" */
    static const UInt32 MaxRigNameBytes = 64;
    static const UInt32 LongestAnimationSuffixBytes = 28;   /**< "_16384x16384_sheet99999.png" */
    static const UInt32 MaxAnimationNameBytes = 32;

    static const CORE::CString MainSuffix;          /**< ".png" */
    static const CORE::CString MaskSuffix;          /**< "_mask.png" */
    static const CORE::CString SidecarSuffix;       /**< ".json" */
    static const CORE::CString GupImgSuffix;        /**< ".gupimg" */
    static const CORE::CString DdsSuffix;           /**< ".dds" */
    static const CORE::CString Ktx2Suffix;          /**< ".ktx2" */

    /** Every code point outside [A-Za-z0-9_-] becomes '_', and runs of '_' become one; empty stays empty */
    static CORE::CString Sanitise( const CORE::CString& text );

    /** The file name of a path without its folders and its last extension */
    static CORE::CString GetModelStem( const CORE::CString& modelPath );

    /** "<model>_<rig>_" of a model and a light rig, sanitised and shortened */
    static CORE::CString MakePrefix( const CORE::CString& modelPath, const CORE::CString& rigName );

    /** "<model>_<rig>_<animation>_" of an animated photo */
    static CORE::CString MakeAnimationPrefix( const CORE::CString& modelPath, const CORE::CString& rigName, const CORE::CString& animationName );

    /** "_<width>x<height>", which starts the suffix of the files of a size */
    static CORE::CString MakeSizeSuffix( UInt32 width, UInt32 height );

    /** "_d<direction>.gupimg" with at least two digits, "_sheet<number>.png" and "_contact.png" */
    static CORE::CString MakeDirectionSuffix( UInt32 direction );
    static CORE::CString MakeSheetSuffix( UInt32 sheet );
    static const CORE::CString ContactSuffix;

    /** The prefix followed by the number */
    static CORE::CString MakeBaseName( const CORE::CString& prefix, UInt64 number );

    /** The number of a file name that is a file of a shot of the prefix; letters compare without case, as some file systems do */
    static bool TryGetNumber( const CORE::CString& fileName, const CORE::CString& prefix, UInt64& number );

    /** One above the highest number of the prefix among these file names; 1 when there is none */
    static UInt64 GetNextNumber( const CORE::CString::StringVector& fileNames, const CORE::CString& prefix );

    /** GetNextNumber() of the files of a folder of the VFS */
    static UInt64 GetNextNumberInFolder( const CORE::CString& vfsFolder, const CORE::CString& prefix );

    private:

    CPhotoFileNamer( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOFILENAMER_H ? */
