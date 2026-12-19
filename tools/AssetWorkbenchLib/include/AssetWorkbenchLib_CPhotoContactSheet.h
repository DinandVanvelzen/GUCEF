/*
 *  AssetWorkbenchLib: the contact sheet of an animated photo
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

#ifndef ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H
#define ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#include "AssetWorkbenchLib_CPhotoboothAnimation.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H ? */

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
 *  One picture to judge an animation by: a row per direction with its first, its middle and its last frame, and for a motion that
 *  loops a fourth cell with the seam, the difference between the last frame and the first one that follows it on black. The
 *  seam of a good loop looks like the step between any two frames; a jump stands out bright.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoContactSheet
{
    public:

    static const UInt32 Gap = 4;            /**< transparent pixels between the cells */
    static const UInt32 MaxSide = 16384;

    /** Draws the sheet of a size, RGBA with 8 bits per channel; false with the reason */
    static bool Make( const CPhotoboothAnimation& animation, UInt32 sizeIndex, IMAGE::TPixelMapPtr& sheet, CORE::CString& problem );

    /** The frame of a cell of a row: 0, the one in the middle, the last */
    static UInt32 GetFrameOfCell( UInt32 frames, UInt32 cell );

    /** The difference of two pictures of one size, each over black: opaque, black where they are the same */
    static bool MakeDifference( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b, IMAGE::TPixelMapPtr& difference );

    private:

    CPhotoContactSheet( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H ? */
