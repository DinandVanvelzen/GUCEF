/*
 *  AssetWorkbenchLib: packs the frames of an animation on sheets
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

#ifndef ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H
#define ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H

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
 *  Packs pictures (RGBA with 8 bits per channel) on as few sheets as it can. AddFrame() takes the frames, Pack() places them, and
 *  MakeSheet() draws a sheet, one at a time.
 *
 *  Frames are placed in rows, the highest first, at several widths of the sheet, and the width that takes the fewest sheets and
 *  then the fewest pixels is kept. Frames with the same pixels are placed once. A free border, the gutter, lies between the
 *  frames and around them. What does not fit on a sheet of the largest size goes on the next one. The result depends on the
 *  frames and their order alone: the same frames always give the same sheets.
 *
 *  Trim() cuts the transparent border of a picture; what was cut is kept with the frame, so that it can be put back.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSpriteSheetPacker
{
    public:

    /** Where a frame is: its rectangle on the sheet, and that rectangle in the picture it was cut from */
    class SPlacement
    {
        public:

        UInt32 sheet;
        UInt32 x;
        UInt32 y;
        UInt32 width;
        UInt32 height;
        UInt32 trimX;                   /**< the columns that were cut at the left */
        UInt32 trimY;                   /**< the rows that were cut at the top */
        UInt32 sourceWidth;             /**< the size of the picture before it was trimmed */
        UInt32 sourceHeight;
        UInt32 sharedWith;              /**< the first frame with the same pixels, which is this one unless it is shared */

        SPlacement( void ) : sheet( 0 ), x( 0 ), y( 0 ), width( 0 ), height( 0 ), trimX( 0 ), trimY( 0 ), sourceWidth( 0 ), sourceHeight( 0 ), sharedWith( 0 ) {}
    };

    /** A gutter of that many pixels, sheets with sides of at most 'maxSide', with powers of two when that is asked for */
    CSpriteSheetPacker( UInt32 gutter, bool powerOfTwo, UInt32 maxSide );

    ~CSpriteSheetPacker();

    /**
     *  The part of a picture that is not fully transparent, and where it was. A picture with nothing in it gives its first pixel,
     *  so that every frame has a place. False for another kind of picture
     */
    static bool Trim( const IMAGE::CPixelMap& picture, IMAGE::TPixelMapPtr& trimmed, UInt32& trimX, UInt32& trimY );

    /** Puts a trimmed picture back into a transparent one of the size it had; false when it does not fit */
    static bool Untrim( const IMAGE::CPixelMap& trimmed, UInt32 trimX, UInt32 trimY, UInt32 sourceWidth, UInt32 sourceHeight, IMAGE::TPixelMapPtr& picture );

    /** Adds a whole picture; it is not copied and has to stay as it is. False for another kind of picture */
    bool AddFrame( const IMAGE::TPixelMapPtr& picture );

    /** Adds a trimmed picture with what Trim() said of it */
    bool AddFrame( const IMAGE::TPixelMapPtr& trimmed, UInt32 trimX, UInt32 trimY, UInt32 sourceWidth, UInt32 sourceHeight );

    UInt32 GetFrameCount( void ) const;

    /** Places the frames; false with the reason when there is none or one does not fit on a sheet */
    bool Pack( CORE::CString& problem );

    UInt32 GetSheetCount( void ) const;

    bool GetSheetSize( UInt32 sheet, UInt32& width, UInt32& height ) const;

    /** The place of a frame in the order they were added */
    const SPlacement& GetPlacement( UInt32 frame ) const;

    /**
     *  Draws a sheet. With 'dilate' every transparent pixel, the gutter among them, has the colour of the nearest covered one, so
     *  that a filtered or scaled sheet shows no dark edges; its alpha stays 0
     */
    bool MakeSheet( UInt32 sheet, bool dilate, IMAGE::TPixelMapPtr& picture ) const;

    private:

    CSpriteSheetPacker( const CSpriteSheetPacker& src );
    CSpriteSheetPacker& operator=( const CSpriteSheetPacker& src );

    class SSheet
    {
        public:

        UInt32 width;
        UInt32 height;

        SSheet( void ) : width( 0 ), height( 0 ) {}
    };
    typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPictureVector;
    typedef GUCEF::vector< SPlacement > TPlacementVector;
    typedef GUCEF::vector< SSheet > TSheetVector;
    typedef GUCEF::vector< UInt32 > TIndexVector;

    void FindShared( void );

    void GetCandidateWidths( const TIndexVector& order, TIndexVector& widths ) const;

    /** Places the frames of 'order' in rows on sheets of this width */
    void PlaceRows( const TIndexVector& order, UInt32 sheetWidth, TPlacementVector& placements, TSheetVector& sheets ) const;

    private:

    UInt32 m_gutter;
    bool m_powerOfTwo;
    UInt32 m_maxSide;
    TPictureVector m_pictures;
    TPlacementVector m_placements;
    TSheetVector m_sheets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H ? */
