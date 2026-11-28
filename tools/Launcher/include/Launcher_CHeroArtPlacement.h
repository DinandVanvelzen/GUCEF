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

#ifndef LAUNCHER_HEROARTPLACEMENT_H
#define LAUNCHER_HEROARTPLACEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#include "gucefPRODMAN_CContentHeroImage.h"
#define GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#endif /* GUCEF_PRODMAN_CCONTENTHEROIMAGE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the hero art of a product goes in a panel (PatcherLauncher design section 6.2): the window follows the real
 *  resolution, ultrawide included, so the image covers the panel (never stretched), the focal point of the image stays
 *  visible whatever the shape of the panel, and the logo and text go in the safe area of the image, moved along with the
 *  crop. All functions are pure: sizes in pixels, positions of the content pack in permille (0 to 1000) of the image.
 */
class CHeroArtPlacement
{
    public:

    /**
     *  The part of the image that fills the panel: a crop with the aspect of the panel, as large as the image allows (the
     *  whole image when the aspects are equal), centred on the focal point as far as the image bounds allow. The crop is
     *  never larger than the image and never has a side of 0 for an image that has size.
     *  @param focalXPermille   where the point that has to stay visible is, from the left, 0 to 1000 (larger values are clamped)
     *  @param focalYPermille   the same from the top
     *  @param cropX            receives the left of the crop in image pixels
     *  @param cropY            receives the top of the crop in image pixels
     *  @param cropWidth        receives the width of the crop in image pixels
     *  @param cropHeight       receives the height of the crop in image pixels
     *  @return false for a degenerate size (an image or panel without area): the crop is then the whole image (0 for no image)
     */
    static bool ComputeCoverCrop( UInt32 imageWidth, UInt32 imageHeight, UInt32 panelWidth, UInt32 panelHeight  ,
                                  UInt32 focalXPermille, UInt32 focalYPermille                                  ,
                                  Int32& cropX, Int32& cropY, UInt32& cropWidth, UInt32& cropHeight             );

    /**
     *  The safe area of the hero image in panel pixels: the area of the image (permille) cut to the crop of
     *  ComputeCoverCrop() with the focal point of the hero, scaled to the panel and clamped to it.
     *  @return false when the hero has no safe area or the area is outside the crop; the rectangle then holds the default
     *          safe area of GetDefaultSafeArea()
     */
    static bool MapSafeArea( const PRODMAN::CContentHeroImage& hero, UInt32 imageWidth, UInt32 imageHeight  ,
                             UInt32 panelWidth, UInt32 panelHeight                                         ,
                             Int32& x, Int32& y, UInt32& width, UInt32& height                             );

    /** The safe area of art that has none, in panel pixels: the left 38 percent of the width and the lower half of the height, with a margin */
    static void GetDefaultSafeArea( UInt32 panelWidth, UInt32 panelHeight, Int32& x, Int32& y, UInt32& width, UInt32& height );

    /** The text the SubRect property of a CImageFrame wants for the crop: "left,top,width,height" in image pixels */
    static CORE::CString SubRectText( Int32 cropX, Int32 cropY, UInt32 cropWidth, UInt32 cropHeight );

    private:

    CHeroArtPlacement( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_HEROARTPLACEMENT_H ? */
