/*
 *  AssetWorkbenchLib: the processing of a render tile of a photo into output pixels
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

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H
#include "AssetWorkbenchLib_CDifferenceMatte.h"
#define ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H
#endif /* ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#include "AssetWorkbenchLib_CPhotoTileProcessor.h"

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

inline Float32
Clamp01( Float32 value )
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhotoTileProcessor::ToPremultipliedLinear( Float32* rgba, UInt32 pixelCount )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* p = rgba + (size_t) i * 4;
        const Float32 a = p[ 3 ];
        if ( a <= 0.0f )
        {
            p[ 0 ] = p[ 1 ] = p[ 2 ] = p[ 3 ] = 0.0f;
            continue;
        }
        for ( UInt32 c=0; c<3; ++c )
            p[ c ] = IMAGE::CPixelMapChannelAccess::SrgbToLinear( Clamp01( p[ c ] / a ) ) * a;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPhotoTileProcessor::Process( const IMAGE::CPixelMap& overBlack          ,
                              const IMAGE::CPixelMap* overWhite          ,
                              const CPhotoTilePlan::STile& tile          ,
                              UInt32 supersample                         ,
                              bool keepGlow                              ,
                              IMAGE::TPixelMapPtr& outputTile            ,
                              UInt32& glowPixels                         )
{GUCEF_TRACE;

    glowPixels = 0;
    const UInt32 renderWidth = tile.GetRenderWidth();
    const UInt32 renderHeight = tile.GetRenderHeight();
    if ( 0 == supersample || overBlack.GetWidthInPixels() != renderWidth || overBlack.GetHeightInPixels() != renderHeight ||
         0 != renderWidth % supersample || 0 != renderHeight % supersample )
        return false;

    // 1: the matte, display space, premultiplied
    IMAGE::TPixelMapPtr matte;
    if ( GUCEF_NULL != overWhite )
    {
        if ( !CDifferenceMatte::Solve( overBlack, *overWhite, keepGlow, matte, glowPixels ) )
            return false;
    }
    else
    if ( !CDifferenceMatte::FromOpaque( overBlack, matte ) )
        return false;

    // 2: premultiplied linear
    Float32* values = static_cast< Float32* >( matte->GetDataPtr() );
    ToPremultipliedLinear( values, matte->GetPixelCount() );

    // 3: down to output resolution
    UInt32 width = renderWidth;
    UInt32 height = renderHeight;
    IMAGE::CPixelMapChannelAccess::TFloatVector filtered;
    const Float32* source = values;
    if ( supersample > 1 )
    {
        width = renderWidth / supersample;
        height = renderHeight / supersample;
        if ( !IMAGE::CPixelMapResampler::ResampleChannels( values, renderWidth, renderHeight, 4, width, height, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::WRAPMODE_CLAMP, filtered ) )
            return false;
        source = &filtered[ 0 ];
    }

    // 4: the guard band cropped
    const UInt32 outputWidth = tile.GetOutputWidth();
    const UInt32 outputHeight = tile.GetOutputHeight();
    if ( tile.cropLeft + outputWidth > width || tile.cropTop + outputHeight > height )
        return false;
    outputTile = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, outputWidth, outputHeight, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );
    Float32* target = static_cast< Float32* >( outputTile->GetDataPtr() );
    for ( UInt32 y=0; y<outputHeight; ++y )
    {
        const Float32* row = source + ( (size_t) ( tile.cropTop + y ) * width + tile.cropLeft ) * 4;
        memcpy( target + (size_t) y * outputWidth * 4, row, (size_t) outputWidth * 4 * sizeof( Float32 ) );
    }
    // the filter rings a little past [0, 1] at hard edges: coverage above 1 is scaled back with its colour, so the straight
    // colour stays that of the surface, coverage below 0 is none
    const UInt32 count = outputWidth * outputHeight;
    for ( UInt32 i=0; i<count; ++i )
    {
        Float32* p = target + (size_t) i * 4;
        if ( p[ 3 ] <= 0.0f )
        {
            p[ 0 ] = p[ 1 ] = p[ 2 ] = p[ 3 ] = 0.0f;
            continue;
        }
        if ( p[ 3 ] > 1.0f )
        {
            const Float32 scale = 1.0f / p[ 3 ];
            p[ 0 ] *= scale;
            p[ 1 ] *= scale;
            p[ 2 ] *= scale;
            p[ 3 ] = 1.0f;
        }
        for ( UInt32 c=0; c<3; ++c )
            p[ c ] = p[ c ] < 0.0f ? 0.0f : ( p[ c ] > p[ 3 ] ? p[ 3 ] : p[ c ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoTileProcessor::WriteOutput( const IMAGE::CPixelMap& outputTile, const Float32 background[ 3 ], IMAGE::CPixelMap& picture, UInt32 x, UInt32 y )
{GUCEF_TRACE;

    CPhotoBackgroundCompositor compositor;
    if ( IMAGE::PSF_RGB == picture.GetPixelStorageFormat() )
        compositor.SetColour( background );
    return compositor.Composite( outputTile, picture, x, y );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
