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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const FitNames[ CPhotoBackgroundCompositor::IMAGEFIT_COUNT ] = { "fit", "fill", "stretch", "centre" };

/** Texels of the source beside the visible part that the filter may reach, at scale 1 and above */
const UInt32 FilterMargin = 4;

inline Float32
Clamp01( Float32 value )
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

inline UInt8
ToByte( Float32 value )
{
    return (UInt8) ( Clamp01( value ) * 255.0f + 0.5f );
}

/** value * numerator / denominator, rounded, at least 1 */
UInt64
ScaleSide( UInt32 value, UInt32 numerator, UInt32 denominator )
{
    const UInt64 scaled = ( (UInt64) value * numerator + denominator / 2 ) / denominator;
    return scaled < 1 ? 1 : scaled;
}

/** Half of the difference, rounded down also when the picture is larger than the photo */
Int32
CentredOffset( UInt32 outer, UInt64 inner )
{
    const Int64 difference = (Int64) outer - (Int64) inner;
    return (Int32) ( difference >= 0 ? difference / 2 : -( ( -difference + 1 ) / 2 ) );
}

/** The visible texels of the source along one axis, with the reach of the filter, and where they go */
void
CropAxis( UInt32 sourceSize, Int32 start, UInt32 size, Int64 visibleStart, Int64 visibleEnd,
          UInt32& first, UInt32& count, Int64& cropStart, UInt32& cropSize )
{
    const Float64 scale = (Float64) size / (Float64) sourceSize;
    const Int64 margin = (Int64) ceil( (Float64) FilterMargin / ( scale < 1.0 ? scale : 1.0 ) );
    Int64 low = (Int64) floor( (Float64) ( visibleStart - start ) / scale ) - margin;
    Int64 high = (Int64) ceil( (Float64) ( visibleEnd - start ) / scale ) + margin;
    low = low < 0 ? 0 : low;
    high = high > (Int64) sourceSize ? (Int64) sourceSize : high;
    first = (UInt32) low;
    count = (UInt32) ( high - low );
    if ( count == sourceSize )
    {
        cropStart = start;
        cropSize = size;
        return;
    }
    // a crop: its place and size round to whole pixels of the photo
    cropStart = start + (Int64) floor( (Float64) first * scale + 0.5 );
    const Int64 cropEnd = start + (Int64) floor( (Float64) ( first + count ) * scale + 0.5 );
    cropSize = (UInt32) ( cropEnd > cropStart ? cropEnd - cropStart : 1 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CPhotoBackgroundCompositor::GetFitName( EImageFit fit )
{GUCEF_TRACE;

    return (Int32) fit >= 0 && (Int32) fit < (Int32) IMAGEFIT_COUNT ? FitNames[ fit ] : FitNames[ IMAGEFIT_FILL ];
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::TryGetFit( const CORE::CString& name, EImageFit& fit )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) IMAGEFIT_COUNT; ++i )
    {
        if ( name == FitNames[ i ] )
        {
            fit = static_cast< EImageFit >( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::ComputePlacement( UInt32 imageWidth, UInt32 imageHeight, UInt32 outputWidth, UInt32 outputHeight, EImageFit fit, SPlacement& placement )
{GUCEF_TRACE;

    if ( 0 == imageWidth || 0 == imageHeight || 0 == outputWidth || 0 == outputHeight )
        return false;
    UInt64 width = imageWidth;
    UInt64 height = imageHeight;
    if ( IMAGEFIT_STRETCH == fit )
    {
        width = outputWidth;
        height = outputHeight;
    }
    else
    if ( IMAGEFIT_CENTRE != fit )
    {
        // the width decides when the scale of the width, W / Wi, is the smaller one (fit) or the larger one (fill)
        const UInt64 byWidth = (UInt64) outputWidth * imageHeight;
        const UInt64 byHeight = (UInt64) outputHeight * imageWidth;
        const bool widthDecides = IMAGEFIT_FIT == fit ? byWidth <= byHeight : byWidth >= byHeight;
        if ( widthDecides )
        {
            width = outputWidth;
            height = ScaleSide( imageHeight, outputWidth, imageWidth );
        }
        else
        {
            width = ScaleSide( imageWidth, outputHeight, imageHeight );
            height = outputHeight;
        }
    }
    if ( width > 0x7FFFFFFFu || height > 0x7FFFFFFFu )
        return false;
    placement.width = (UInt32) width;
    placement.height = (UInt32) height;
    placement.left = CentredOffset( outputWidth, width );
    placement.top = CentredOffset( outputHeight, height );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::DrawImage( const IMAGE::CPixelMap& image, const SPlacement& placement, IMAGE::CPixelMap& target )
{GUCEF_TRACE;

    if ( IMAGE::PSF_RGBA != image.GetPixelStorageFormat() || DATATYPE_UINT8 != image.GetPixelComponentDataType() ||
         IMAGE::PSF_RGBA != target.GetPixelStorageFormat() || DATATYPE_UINT8 != target.GetPixelComponentDataType() ||
         0 == placement.width || 0 == placement.height )
        return false;
    const UInt32 imageWidth = image.GetWidthInPixels();
    const UInt32 imageHeight = image.GetHeightInPixels();
    const UInt32 targetWidth = target.GetWidthInPixels();
    const UInt32 targetHeight = target.GetHeightInPixels();

    // the part of the target the picture covers
    const Int64 x0 = placement.left > 0 ? placement.left : 0;
    const Int64 y0 = placement.top > 0 ? placement.top : 0;
    Int64 x1 = (Int64) placement.left + placement.width;
    Int64 y1 = (Int64) placement.top + placement.height;
    x1 = x1 > (Int64) targetWidth ? (Int64) targetWidth : x1;
    y1 = y1 > (Int64) targetHeight ? (Int64) targetHeight : y1;
    if ( x1 <= x0 || y1 <= y0 )
        return true;

    const UInt8* source = static_cast< const UInt8* >( image.GetDataPtr() );
    UInt8* out = static_cast< UInt8* >( target.GetDataPtr() );
    if ( placement.width == imageWidth && placement.height == imageHeight )
    {
        for ( Int64 y=y0; y<y1; ++y )
            memcpy( out + (size_t) ( y * targetWidth + x0 ) * 4, source + (size_t) ( ( y - placement.top ) * imageWidth + ( x0 - placement.left ) ) * 4, (size_t) ( x1 - x0 ) * 4 );
        return true;
    }

    // only the texels that reach the visible part are filtered: a picture that is filled far past the photo costs no memory for it
    UInt32 firstColumn = 0, columns = 0, firstRow = 0, rows = 0, scaledWidth = 0, scaledHeight = 0;
    Int64 scaledLeft = 0, scaledTop = 0;
    CropAxis( imageWidth, placement.left, placement.width, x0, x1, firstColumn, columns, scaledLeft, scaledWidth );
    CropAxis( imageHeight, placement.top, placement.height, y0, y1, firstRow, rows, scaledTop, scaledHeight );

    Float32 linear[ 256 ];
    for ( UInt32 i=0; i<256; ++i )
        linear[ i ] = IMAGE::CPixelMapChannelAccess::SrgbToLinear( (Float32) i / 255.0f );
    IMAGE::CPixelMapChannelAccess::TFloatVector premultiplied;
    premultiplied.resize( (size_t) columns * rows * 4 );
    for ( UInt32 y=0; y<rows; ++y )
    {
        const UInt8* row = source + ( (size_t) ( firstRow + y ) * imageWidth + firstColumn ) * 4;
        Float32* p = &premultiplied[ (size_t) y * columns * 4 ];
        for ( UInt32 x=0; x<columns; ++x, row += 4, p += 4 )
        {
            const Float32 a = (Float32) row[ 3 ] / 255.0f;
            p[ 0 ] = linear[ row[ 0 ] ] * a;
            p[ 1 ] = linear[ row[ 1 ] ] * a;
            p[ 2 ] = linear[ row[ 2 ] ] * a;
            p[ 3 ] = a;
        }
    }
    IMAGE::CPixelMapChannelAccess::TFloatVector scaled;
    if ( !IMAGE::CPixelMapResampler::ResampleChannels( &premultiplied[ 0 ], columns, rows, 4, scaledWidth, scaledHeight, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::WRAPMODE_CLAMP, scaled ) )
        return false;

    for ( Int64 y=y0; y<y1; ++y )
    {
        Int64 sy = y - scaledTop;
        sy = sy < 0 ? 0 : ( sy >= (Int64) scaledHeight ? (Int64) scaledHeight - 1 : sy );
        UInt8* pixel = out + (size_t) ( y * targetWidth + x0 ) * 4;
        for ( Int64 x=x0; x<x1; ++x, pixel += 4 )
        {
            Int64 sx = x - scaledLeft;
            sx = sx < 0 ? 0 : ( sx >= (Int64) scaledWidth ? (Int64) scaledWidth - 1 : sx );
            const Float32* p = &scaled[ (size_t) ( sy * scaledWidth + sx ) * 4 ];
            const Float32 a = Clamp01( p[ 3 ] );
            const UInt8 alpha = ToByte( a );
            for ( UInt32 c=0; c<3; ++c )
                pixel[ c ] = 0 == alpha ? 0 : ToByte( IMAGE::CPixelMapChannelAccess::LinearToSrgb( Clamp01( p[ c ] / a ) ) );
            pixel[ 3 ] = alpha;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CPhotoBackgroundCompositor::CPhotoBackgroundCompositor( void )
    : m_mode( MODE_TRANSPARENT )
    , m_canvas()
    , m_canvasHasAlpha( false )
{GUCEF_TRACE;

    m_colour[ 0 ] = m_colour[ 1 ] = m_colour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CPhotoBackgroundCompositor::SetTransparent( void )
{GUCEF_TRACE;

    m_mode = MODE_TRANSPARENT;
    m_canvas.Unlink();
    m_canvasHasAlpha = false;
}

/*-------------------------------------------------------------------------*/

void
CPhotoBackgroundCompositor::SetColour( const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    SetTransparent();
    m_mode = MODE_COLOUR;
    for ( UInt32 c=0; c<3; ++c )
        m_colour[ c ] = Clamp01( colour[ c ] );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::SetImage( const IMAGE::CPixelMap& image, UInt32 outputWidth, UInt32 outputHeight, EImageFit fit, const Float32 uncovered[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    SPlacement placement;
    if ( !ComputePlacement( image.GetWidthInPixels(), image.GetHeightInPixels(), outputWidth, outputHeight, fit, placement ) )
    {
        problem = "The background picture cannot be placed in a photo of " + CORE::UInt32ToString( outputWidth ) + " x " + CORE::UInt32ToString( outputHeight ) + " pixels";
        return false;
    }
    IMAGE::TPixelMapPtr canvas( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, outputWidth, outputHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( canvas->GetDataPtr() );
    const UInt8 fill[ 4 ] = { ToByte( uncovered[ 0 ] ), ToByte( uncovered[ 1 ] ), ToByte( uncovered[ 2 ] ), 255 };
    const size_t count = (size_t) outputWidth * outputHeight;
    for ( size_t i=0; i<count; ++i )
        memcpy( data + i * 4, fill, 4 );
    if ( !DrawImage( image, placement, *canvas ) )
    {
        problem = "The background picture cannot be fitted to the photo; it has to be RGBA with 8 bits per channel";
        return false;
    }
    bool alpha = false;
    for ( size_t i=0; !alpha && i<count; ++i )
        alpha = 255 != data[ i * 4 + 3 ];
    SetTransparent();
    m_mode = MODE_IMAGE;
    for ( UInt32 c=0; c<3; ++c )
        m_colour[ c ] = Clamp01( uncovered[ c ] );
    m_canvas = canvas;
    m_canvasHasAlpha = alpha;
    return true;
}

/*-------------------------------------------------------------------------*/

CPhotoBackgroundCompositor::EMode
CPhotoBackgroundCompositor::GetMode( void ) const
{GUCEF_TRACE;

    return m_mode;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::HasAlpha( void ) const
{GUCEF_TRACE;

    return MODE_TRANSPARENT == m_mode || ( MODE_IMAGE == m_mode && m_canvasHasAlpha );
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
CPhotoBackgroundCompositor::GetCanvas( void ) const
{GUCEF_TRACE;

    return m_canvas;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoBackgroundCompositor::Composite( const IMAGE::CPixelMap& outputTile, IMAGE::CPixelMap& picture, UInt32 x, UInt32 y, IMAGE::CPixelMap* coverage ) const
{GUCEF_TRACE;

    const IMAGE::TPixelStorageFormat format = picture.GetPixelStorageFormat();
    const bool rgb = IMAGE::PSF_RGB == format;
    if ( ( !rgb && IMAGE::PSF_RGBA != format ) || DATATYPE_UINT8 != picture.GetPixelComponentDataType() ||
         IMAGE::PSF_RGBA != outputTile.GetPixelStorageFormat() || static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) != outputTile.GetPixelComponentDataType() )
        return false;
    if ( rgb && HasAlpha() )
        return false;
    const UInt32 width = outputTile.GetWidthInPixels();
    const UInt32 height = outputTile.GetHeightInPixels();
    const UInt32 pictureWidth = picture.GetWidthInPixels();
    const UInt32 pictureHeight = picture.GetHeightInPixels();
    if ( (UInt64) x + width > pictureWidth || (UInt64) y + height > pictureHeight )
        return false;
    if ( MODE_IMAGE == m_mode && ( m_canvas->GetWidthInPixels() != pictureWidth || m_canvas->GetHeightInPixels() != pictureHeight ) )
        return false;
    if ( GUCEF_NULL != coverage && ( IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE != coverage->GetPixelStorageFormat() || DATATYPE_UINT8 != coverage->GetPixelComponentDataType() ||
                                     coverage->GetWidthInPixels() != pictureWidth || coverage->GetHeightInPixels() != pictureHeight ) )
        return false;

    const UInt32 channels = rgb ? 3 : 4;
    const Float32* source = static_cast< const Float32* >( outputTile.GetDataPtr() );
    const UInt8* canvas = MODE_IMAGE == m_mode ? static_cast< const UInt8* >( m_canvas->GetDataPtr() ) : GUCEF_NULL;
    UInt8* target = static_cast< UInt8* >( picture.GetDataPtr() );
    UInt8* mask = GUCEF_NULL != coverage ? static_cast< UInt8* >( coverage->GetDataPtr() ) : GUCEF_NULL;
    for ( UInt32 row=0; row<height; ++row )
    {
        for ( UInt32 column=0; column<width; ++column )
        {
            const Float32* p = source + ( (size_t) row * width + column ) * 4;
            const size_t index = (size_t) ( y + row ) * pictureWidth + x + column;
            UInt8* out = target + index * channels;
            const Float32 a = p[ 3 ];
            if ( GUCEF_NULL != mask )
                mask[ index ] = ToByte( a );

            // straight colour in the stored space
            Float32 straight[ 3 ] = { 0.0f, 0.0f, 0.0f };
            if ( a > 0.0f )
                for ( UInt32 c=0; c<3; ++c )
                    straight[ c ] = IMAGE::CPixelMapChannelAccess::LinearToSrgb( Clamp01( p[ c ] / a ) );

            if ( MODE_TRANSPARENT == m_mode )
            {
                const UInt8 alpha = ToByte( a );
                for ( UInt32 c=0; c<3; ++c )
                    out[ c ] = 0 == alpha ? 0 : ToByte( straight[ c ] );
                out[ 3 ] = alpha;
                continue;
            }

            Float32 background[ 4 ] = { m_colour[ 0 ], m_colour[ 1 ], m_colour[ 2 ], 1.0f };
            if ( GUCEF_NULL != canvas )
                for ( UInt32 c=0; c<4; ++c )
                    background[ c ] = (Float32) canvas[ index * 4 + c ] / 255.0f;
            if ( background[ 3 ] >= 1.0f )
            {
                for ( UInt32 c=0; c<3; ++c )
                    out[ c ] = ToByte( straight[ c ] * a + ( 1.0f - a ) * background[ c ] );
                if ( !rgb )
                    out[ 3 ] = 255;
            }
            else
            {
                const Float32 behind = ( 1.0f - a ) * background[ 3 ];
                const Float32 total = a + behind;
                const UInt8 alpha = ToByte( total );
                for ( UInt32 c=0; c<3; ++c )
                    out[ c ] = 0 == alpha ? 0 : ToByte( ( straight[ c ] * a + behind * background[ c ] ) / total );
                out[ 3 ] = alpha;
            }
        }
    }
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
