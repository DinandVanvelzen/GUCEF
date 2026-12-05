/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "Launcher_CHeroArtPlacement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
ClampPermille( UInt32 value )
{
    return value > 1000 ? 1000 : value;
}

/*-------------------------------------------------------------------------*/

/** a * b / c without overflow, c > 0 */
static UInt64
MulDiv( UInt64 a, UInt64 b, UInt64 c )
{
    return ( a * b ) / c;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CHeroArtPlacement::ComputeCoverCrop( UInt32 imageWidth, UInt32 imageHeight, UInt32 panelWidth, UInt32 panelHeight ,
                                     UInt32 focalXPermille, UInt32 focalYPermille                                 ,
                                     Int32& cropX, Int32& cropY, UInt32& cropWidth, UInt32& cropHeight            )
{GUCEF_TRACE;

    cropX = 0;
    cropY = 0;
    cropWidth = imageWidth;
    cropHeight = imageHeight;
    if ( 0 == imageWidth || 0 == imageHeight || 0 == panelWidth || 0 == panelHeight )
        return false;

    // the image is wider than the panel when iw / ih > pw / ph
    if ( (UInt64) imageWidth * panelHeight > (UInt64) imageHeight * panelWidth )
    {
        cropHeight = imageHeight;
        cropWidth = (UInt32) MulDiv( imageHeight, panelWidth, panelHeight );
    }
    else
    {
        cropWidth = imageWidth;
        cropHeight = (UInt32) MulDiv( imageWidth, panelHeight, panelWidth );
    }
    if ( cropWidth < 1 )
        cropWidth = 1;
    if ( cropHeight < 1 )
        cropHeight = 1;
    if ( cropWidth > imageWidth )
        cropWidth = imageWidth;
    if ( cropHeight > imageHeight )
        cropHeight = imageHeight;

    const Int64 focalX = (Int64) MulDiv( imageWidth, ClampPermille( focalXPermille ), 1000 );
    const Int64 focalY = (Int64) MulDiv( imageHeight, ClampPermille( focalYPermille ), 1000 );
    Int64 left = focalX - (Int64) ( cropWidth / 2 );
    Int64 top = focalY - (Int64) ( cropHeight / 2 );
    if ( left < 0 )
        left = 0;
    if ( top < 0 )
        top = 0;
    if ( left > (Int64) ( imageWidth - cropWidth ) )
        left = (Int64) ( imageWidth - cropWidth );
    if ( top > (Int64) ( imageHeight - cropHeight ) )
        top = (Int64) ( imageHeight - cropHeight );
    cropX = (Int32) left;
    cropY = (Int32) top;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHeroArtPlacement::GetDefaultSafeArea( UInt32 panelWidth, UInt32 panelHeight, Int32& x, Int32& y, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    const UInt32 smallest = panelWidth < panelHeight ? panelWidth : panelHeight;
    const UInt32 margin = smallest / 20;
    x = (Int32) margin;
    const UInt32 right = (UInt32) MulDiv( panelWidth, 38, 100 );
    width = right > margin ? right - margin : 0;
    const UInt32 top = panelHeight / 2;
    y = (Int32) top;
    height = panelHeight > top + margin ? panelHeight - top - margin : 0;
}

/*-------------------------------------------------------------------------*/

bool
CHeroArtPlacement::MapSafeArea( const PRODMAN::CContentHeroImage& hero, UInt32 imageWidth, UInt32 imageHeight ,
                                UInt32 panelWidth, UInt32 panelHeight                                        ,
                                Int32& x, Int32& y, UInt32& width, UInt32& height                            )
{GUCEF_TRACE;

    GetDefaultSafeArea( panelWidth, panelHeight, x, y, width, height );
    if ( !hero.HasSafeArea() )
        return false;

    Int32 cropX = 0, cropY = 0;
    UInt32 cropWidth = 0, cropHeight = 0;
    if ( !ComputeCoverCrop( imageWidth, imageHeight, panelWidth, panelHeight, hero.GetFocalX(), hero.GetFocalY(), cropX, cropY, cropWidth, cropHeight ) )
        return false;

    // the safe area in image pixels, cut to the crop
    const Int64 left = (Int64) MulDiv( imageWidth, ClampPermille( hero.GetSafeX() ), 1000 );
    const Int64 top = (Int64) MulDiv( imageHeight, ClampPermille( hero.GetSafeY() ), 1000 );
    const Int64 right = left + (Int64) MulDiv( imageWidth, ClampPermille( hero.GetSafeWidth() ), 1000 );
    const Int64 bottom = top + (Int64) MulDiv( imageHeight, ClampPermille( hero.GetSafeHeight() ), 1000 );

    const Int64 cutLeft = left > cropX ? left : cropX;
    const Int64 cutTop = top > cropY ? top : cropY;
    const Int64 cutRight = right < (Int64) cropX + cropWidth ? right : (Int64) cropX + cropWidth;
    const Int64 cutBottom = bottom < (Int64) cropY + cropHeight ? bottom : (Int64) cropY + cropHeight;
    if ( cutRight <= cutLeft || cutBottom <= cutTop )
        return false;

    // into panel pixels: the crop is scaled to the panel
    Int64 panelLeft = (Int64) MulDiv( (UInt64) ( cutLeft - cropX ), panelWidth, cropWidth );
    Int64 panelTop = (Int64) MulDiv( (UInt64) ( cutTop - cropY ), panelHeight, cropHeight );
    Int64 panelRight = (Int64) MulDiv( (UInt64) ( cutRight - cropX ), panelWidth, cropWidth );
    Int64 panelBottom = (Int64) MulDiv( (UInt64) ( cutBottom - cropY ), panelHeight, cropHeight );
    if ( panelRight > (Int64) panelWidth )
        panelRight = panelWidth;
    if ( panelBottom > (Int64) panelHeight )
        panelBottom = panelHeight;
    if ( panelRight <= panelLeft || panelBottom <= panelTop )
        return false;

    x = (Int32) panelLeft;
    y = (Int32) panelTop;
    width = (UInt32) ( panelRight - panelLeft );
    height = (UInt32) ( panelBottom - panelTop );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHeroArtPlacement::SubRectText( Int32 cropX, Int32 cropY, UInt32 cropWidth, UInt32 cropHeight )
{GUCEF_TRACE;

    return CORE::Int32ToString( cropX ) + ',' + CORE::Int32ToString( cropY ) + ',' + CORE::UInt32ToString( cropWidth ) + ',' + CORE::UInt32ToString( cropHeight );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
