/*
 *  AssetWorkbenchLib: the frames of an animated photo in all its sizes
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#include "AssetWorkbenchLib_CPhotoboothMotion.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSheetSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H ? */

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
 *  Holds the frames of an animated photo while they are made, trimmed and in the sizes that are written: the render itself is
 *  let go of once AddPicture() has made the sizes from it, so that the memory a photo takes is that of its files and not that of
 *  its renders. Pictures are RGBA with 8 bits per channel and straight alpha.
 *
 *  AddPicture() of different pictures may run at the same time on any thread; everything else is for one thread once all pictures
 *  are there.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothAnimation
{
    public:

    typedef CPhotoboothSheetSettings::SSize TSize;

    /** A picture without its transparent border */
    class SFrame
    {
        public:

        IMAGE::TPixelMapPtr picture;
        UInt32 trimX;
        UInt32 trimY;

        SFrame( void ) : picture(), trimX( 0 ), trimY( 0 ) {}
    };

    /** The motion with its frames known (CPhotoboothMotion::Resolve()), and the size of the render */
    CPhotoboothAnimation( const CPhotoboothMotion& motion, const CPhotoboothSheetSettings& sheet, UInt32 renderWidth, UInt32 renderHeight );

    ~CPhotoboothAnimation();

    const CPhotoboothMotion& GetMotion( void ) const;

    const CPhotoboothSheetSettings& GetSheetSettings( void ) const;

    UInt32 GetSizeCount( void ) const;

    const TSize& GetSize( UInt32 sizeIndex ) const;

    /** Whether the pictures have transparent pixels; only those are trimmed. True unless it is set, before the first picture */
    void SetHasAlpha( bool hasAlpha );

    bool HasAlpha( void ) const;

    /** Makes the sizes of the picture of a frame, trimmed when the settings ask for it; false with the reason */
    bool AddPicture( UInt32 frame, UInt32 direction, const IMAGE::CPixelMap& picture, CORE::CString& problem );

    /** Whether every picture was added */
    bool IsComplete( void ) const;

    /** A frame as it is kept; without a picture when it was not added */
    const SFrame& GetFrame( UInt32 sizeIndex, UInt32 frame, UInt32 direction ) const;

    /** A frame in its whole size, with the colour of the nearest covered pixel in the transparent ones when 'dilate' is set */
    bool MakeWholeFrame( UInt32 sizeIndex, UInt32 frame, UInt32 direction, bool dilate, IMAGE::TPixelMapPtr& picture ) const;

    /** The pivot in pixels of the render, which every picture has at the same place */
    void SetPivot( Float32 x, Float32 y );

    bool HasPivot( void ) const;

    /** The pivot in pixels of a whole frame of a size */
    bool GetPivot( UInt32 sizeIndex, Float32& x, Float32& y ) const;

    /** The box that the frames of a size cover together; false when they cover nothing */
    bool GetCoveredBox( UInt32 sizeIndex, UInt32& x, UInt32& y, UInt32& width, UInt32& height ) const;

    /**
     *  The memory in bytes that a photo of these settings holds at most: its frames in all sizes, the renders that are processed
     *  at the same time, and the whole frames of the gupimg file that is made
     */
    static UInt64 EstimateMemory( const CPhotoboothMotion& motion, const CPhotoboothSheetSettings& sheet, UInt32 renderWidth, UInt32 renderHeight, UInt32 rendersInFlight );

    private:

    CPhotoboothAnimation( const CPhotoboothAnimation& src );
    CPhotoboothAnimation& operator=( const CPhotoboothAnimation& src );

    typedef GUCEF::vector< SFrame > TFrameVector;
    typedef GUCEF::vector< CPhotoBackgroundCompositor::SPlacement > TPlacementVector;

    size_t GetIndex( UInt32 sizeIndex, UInt32 frame, UInt32 direction ) const;

    private:

    CPhotoboothMotion m_motion;
    CPhotoboothSheetSettings m_sheet;
    UInt32 m_renderWidth;
    UInt32 m_renderHeight;
    bool m_hasAlpha;
    CPhotoboothSheetSettings::TSizeVector m_sizes;
    TPlacementVector m_placements;      /**< per size: where the render goes in its box */
    TFrameVector m_frames;              /**< per size, per direction, per frame */
    bool m_hasPivot;
    Float32 m_pivotX;
    Float32 m_pivotY;
};

typedef CORE::CTSharedPtr< CPhotoboothAnimation, MT::CMutex > TPhotoboothAnimationPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H ? */
