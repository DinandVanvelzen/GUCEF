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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchLib_CPhotoContactSheet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoContactSheet::Gap;
const UInt32 CPhotoContactSheet::MaxSide;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 FrameCells = 3;

void
CopyCell( const IMAGE::CPixelMap& cell, UInt32 left, UInt32 top, IMAGE::CPixelMap& sheet )
{
    const UInt32 width = cell.GetWidthInPixels();
    const UInt32 height = cell.GetHeightInPixels();
    const UInt32 sheetWidth = sheet.GetWidthInPixels();
    const UInt8* from = static_cast< const UInt8* >( cell.GetDataPtr() );
    UInt8* to = static_cast< UInt8* >( sheet.GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        memcpy( to + ( (size_t) ( top + y ) * sheetWidth + left ) * 4, from + (size_t) y * width * 4, (size_t) width * 4 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CPhotoContactSheet::GetFrameOfCell( UInt32 frames, UInt32 cell )
{GUCEF_TRACE;

    if ( 0 == frames || 0 == cell )
        return 0;
    return 1 == cell ? frames / 2 : frames - 1;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoContactSheet::MakeDifference( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b, IMAGE::TPixelMapPtr& difference )
{GUCEF_TRACE;

    const UInt32 width = a.GetWidthInPixels();
    const UInt32 height = a.GetHeightInPixels();
    if ( IMAGE::PSF_RGBA != a.GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != a.GetPixelComponentDataType() ||
         IMAGE::PSF_RGBA != b.GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != b.GetPixelComponentDataType() ||
         width != b.GetWidthInPixels() || height != b.GetHeightInPixels() )
        return false;
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    const UInt8* pa = static_cast< const UInt8* >( a.GetDataPtr() );
    const UInt8* pb = static_cast< const UInt8* >( b.GetDataPtr() );
    UInt8* out = static_cast< UInt8* >( result->GetDataPtr() );
    const size_t count = (size_t) width * height;
    for ( size_t i=0; i<count; ++i, pa += 4, pb += 4, out += 4 )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 first = ( (Int32) pa[ c ] * pa[ 3 ] + 127 ) / 255;
            const Int32 second = ( (Int32) pb[ c ] * pb[ 3 ] + 127 ) / 255;
            out[ c ] = (UInt8) ( first > second ? first - second : second - first );
        }
        out[ 3 ] = 255;
    }
    difference = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoContactSheet::Make( const CPhotoboothAnimation& animation, UInt32 sizeIndex, IMAGE::TPixelMapPtr& sheet, CORE::CString& problem )
{GUCEF_TRACE;

    const CPhotoboothMotion& motion = animation.GetMotion();
    const CPhotoboothAnimation::TSize& size = animation.GetSize( sizeIndex );
    const UInt32 cells = FrameCells + ( motion.loop ? 1 : 0 );
    const UInt64 width = (UInt64) cells * ( size.width + Gap ) + Gap;
    const UInt64 height = (UInt64) motion.directions * ( size.height + Gap ) + Gap;
    if ( 0 == size.width || 0 == size.height || width > MaxSide || height > MaxSide )
    {
        problem = "The contact sheet of " + CPhotoboothSheetSettings::GetSizeText( size ) + " in " + CORE::UInt32ToString( motion.directions ) + " directions is larger than " +
                  CORE::UInt32ToString( MaxSide ) + " pixels: name a smaller size first";
        return false;
    }
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, (UInt32) width, (UInt32) height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    memset( result->GetDataPtr(), 0, (size_t) ( width * height ) * 4 );
    for ( UInt32 d=0; d<motion.directions; ++d )
    {
        const UInt32 top = Gap + d * ( size.height + Gap );
        IMAGE::TPixelMapPtr first, last;
        for ( UInt32 cell=0; cell<FrameCells; ++cell )
        {
            IMAGE::TPixelMapPtr picture;
            if ( !animation.MakeWholeFrame( sizeIndex, GetFrameOfCell( motion.frames, cell ), d, false, picture ) )
            {
                problem = "A frame of the contact sheet is missing";
                return false;
            }
            CopyCell( *picture, Gap + cell * ( size.width + Gap ), top, *result );
            if ( 0 == cell )
                first = picture;
            last = picture;
        }
        IMAGE::TPixelMapPtr seam;
        if ( motion.loop )
        {
            if ( !MakeDifference( *last, *first, seam ) )
            {
                problem = "The seam of the loop cannot be drawn";
                return false;
            }
            CopyCell( *seam, Gap + FrameCells * ( size.width + Gap ), top, *result );
        }
    }
    sheet = result;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
