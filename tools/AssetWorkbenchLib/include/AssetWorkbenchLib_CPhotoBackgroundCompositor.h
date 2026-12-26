/*
 *  AssetWorkbenchLib: the background of a photo: the fit of a picture and the composite of the rendered tiles over it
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H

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
 *  The background of a photo and the conversion of the processed tiles (CPhotoTileProcessor: RGBA Float32, premultiplied linear)
 *  into the stored picture of 8 bits per channel. One of three backgrounds:
 *
 *    - transparent: the picture has the straight sRGB colour and the coverage as alpha, colour 0 where alpha is 0;
 *    - a colour: the tile over the opaque colour, F + ( 1 - a ) * B in the stored space, so that it equals a direct render over
 *      that colour;
 *    - a picture, fitted to the size of the photo (SetImage()): the same operator against the fitted picture; where the picture
 *      has alpha the photo has alpha a + ( 1 - a ) * bg.a, and what the picture leaves uncovered is a colour.
 *
 *  ComputePlacement() is the geometry of the fit modes, used for the photo and for the preview of the stage alike. After it is set
 *  up the compositor is not changed by Composite(), which may run on any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoBackgroundCompositor
{
    public:

    enum EImageFit
    {
        IMAGEFIT_FIT = 0 ,  /**< the whole picture inside the photo, centred */
        IMAGEFIT_FILL    ,  /**< the photo covered, the picture centred and cropped (the default) */
        IMAGEFIT_STRETCH ,  /**< the whole picture on the whole photo */
        IMAGEFIT_CENTRE  ,  /**< a pixel of the picture is a pixel of the photo, centred, cropped when larger */
        IMAGEFIT_COUNT
    };

    enum EMode
    {
        MODE_TRANSPARENT = 0 ,
        MODE_COLOUR          ,
        MODE_IMAGE
    };

    /** The rectangle a picture takes in a photo, in pixels of the photo from its top left; it may reach past the edges */
    class SPlacement
    {
        public:

        Int32 left;
        Int32 top;
        UInt32 width;
        UInt32 height;

        SPlacement( void ) : left( 0 ), top( 0 ), width( 0 ), height( 0 ) {}
    };

    /** "fit", "fill", "stretch" or "centre" */
    static const char* GetFitName( EImageFit fit );

    /** The fit mode of a name; false (the mode stays) for another text */
    static bool TryGetFit( const CORE::CString& name, EImageFit& fit );

    /** Where a picture of this size goes in a photo of this size; false for a size of 0 or a placement past 2^31 pixels */
    static bool ComputePlacement( UInt32 imageWidth, UInt32 imageHeight, UInt32 outputWidth, UInt32 outputHeight, EImageFit fit, SPlacement& placement );

    /**
     *  Draws the part of an RGBA UInt8 picture (sRGB colour, straight alpha) that the placement puts inside the target, an RGBA
     *  UInt8 map, over what the target holds: the pixels of that part are replaced. The picture is resampled with a Kaiser filter
     *  of its premultiplied linear values, so colour of transparent texels does not bleed into the edges
     */
    static bool DrawImage( const IMAGE::CPixelMap& image, const SPlacement& placement, IMAGE::CPixelMap& target );

    CPhotoBackgroundCompositor( void );     /**< a transparent background */

    void SetTransparent( void );

    /** An opaque colour, sRGB values 0 to 1 */
    void SetColour( const Float32 colour[ 3 ] );

    /**
     *  A picture (RGBA UInt8) fitted to a photo of this size; what it does not cover is the opaque colour. False with the reason,
     *  the background stays as it was then
     */
    bool SetImage( const IMAGE::CPixelMap& image, UInt32 outputWidth, UInt32 outputHeight, EImageFit fit, const Float32 uncovered[ 3 ], CORE::CString& problem );

    EMode GetMode( void ) const;

    /** Whether the photo has alpha over this background: transparent, or a picture that lets through somewhere */
    bool HasAlpha( void ) const;

    /** The fitted picture of the size of the photo (RGBA UInt8) of MODE_IMAGE; NULL otherwise */
    IMAGE::TPixelMapPtr GetCanvas( void ) const;

    /**
     *  Writes an output tile (RGBA Float32, premultiplied linear) over the background into the picture at ( x, y ): an RGBA UInt8
     *  picture gets straight sRGB colour with alpha, an RGB UInt8 picture needs a background without alpha. 'coverage', when
     *  given (single channel UInt8, the size of the picture), receives the alpha of the tile, the mask of the model. False for
     *  other pictures or a tile that does not fit
     */
    bool Composite( const IMAGE::CPixelMap& outputTile, IMAGE::CPixelMap& picture, UInt32 x, UInt32 y, IMAGE::CPixelMap* coverage = GUCEF_NULL ) const;

    private:

    EMode m_mode;
    Float32 m_colour[ 3 ];
    IMAGE::TPixelMapPtr m_canvas;
    bool m_canvasHasAlpha;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */
