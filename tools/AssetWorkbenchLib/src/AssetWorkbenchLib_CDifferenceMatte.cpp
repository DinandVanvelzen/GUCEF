/*
 *  AssetWorkbenchLib: coverage and premultiplied colour from a render over black and one over white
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

#include "AssetWorkbenchLib_CDifferenceMatte.h"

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

const Float32 CDifferenceMatte::GlowThreshold = 0.5f / 255.0f;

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

/** A new RGBA Float32 map with the values of an RGB or RGBA map; NULL for other formats */
IMAGE::TPixelMapPtr
ToRgbaFloat( const IMAGE::CPixelMap& source )
{
    const IMAGE::TPixelStorageFormat format = source.GetPixelStorageFormat();
    if ( ( IMAGE::PSF_RGBA != format && IMAGE::PSF_RGB != format ) || !IMAGE::CPixelMapChannelAccess::IsSupported( source ) )
        return IMAGE::TPixelMapPtr();
    const TBuildinDataType floatType = static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 );
    const UInt32 width = source.GetWidthInPixels();
    const UInt32 height = source.GetHeightInPixels();
    IMAGE::TPixelMapPtr result( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, floatType ) );
    Float32* target = static_cast< Float32* >( result->GetDataPtr() );
    const UInt32 pixelCount = width * height;
    if ( IMAGE::PSF_RGBA == format && floatType == source.GetPixelComponentDataType() )
    {
        memcpy( target, source.GetDataPtr(), (size_t) pixelCount * 4 * sizeof( Float32 ) );
        return result;
    }
    IMAGE::CPixelMapChannelAccess::TFloatVector values;
    if ( !IMAGE::CPixelMapChannelAccess::Read( source, values ) )
        return IMAGE::TPixelMapPtr();
    const UInt32 channels = IMAGE::PSF_RGBA == format ? 4 : 3;
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        target[ i*4 ] = values[ i*channels ];
        target[ i*4+1 ] = values[ i*channels+1 ];
        target[ i*4+2 ] = values[ i*channels+2 ];
        target[ i*4+3 ] = 4 == channels ? values[ i*channels+3 ] : 1.0f;
    }
    return result;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CDifferenceMatte::Solve( Float32* overBlack, const Float32* overWhite, UInt32 pixelCount, bool keepGlow, UInt32& glowPixels )
{GUCEF_TRACE;

    glowPixels = 0;
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* f = overBlack + (size_t) i * 4;
        const Float32* w = overWhite + (size_t) i * 4;

        // per channel 1 - ( C1 - C0 ), averaged
        const Float32 coverage = 1.0f - ( ( w[ 0 ] - f[ 0 ] ) + ( w[ 1 ] - f[ 1 ] ) + ( w[ 2 ] - f[ 2 ] ) ) / 3.0f;
        Float32 a = Clamp01( coverage );
        f[ 0 ] = Clamp01( f[ 0 ] );
        f[ 1 ] = Clamp01( f[ 1 ] );
        f[ 2 ] = Clamp01( f[ 2 ] );
        Float32 brightest = f[ 0 ] > f[ 1 ] ? f[ 0 ] : f[ 1 ];
        brightest = f[ 2 ] > brightest ? f[ 2 ] : brightest;

        if ( a < GlowThreshold && brightest > GlowThreshold )
            ++glowPixels;
        if ( keepGlow )
        {
            a = brightest > a ? brightest : a;
        }
        else
        if ( a < GlowThreshold )
        {
            // light without coverage: straight alpha cannot hold it, it is dropped
            a = 0.0f;
            f[ 0 ] = f[ 1 ] = f[ 2 ] = 0.0f;
        }
        f[ 3 ] = a;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDifferenceMatte::Solve( const IMAGE::CPixelMap& overBlack, const IMAGE::CPixelMap& overWhite, bool keepGlow, IMAGE::TPixelMapPtr& matte, UInt32& glowPixels )
{GUCEF_TRACE;

    glowPixels = 0;
    if ( overBlack.GetWidthInPixels() != overWhite.GetWidthInPixels() || overBlack.GetHeightInPixels() != overWhite.GetHeightInPixels() )
        return false;
    matte = ToRgbaFloat( overBlack );
    IMAGE::TPixelMapPtr white = ToRgbaFloat( overWhite );
    if ( matte.IsNULL() || white.IsNULL() )
    {
        matte.Unlink();
        return false;
    }
    Solve( static_cast< Float32* >( matte->GetDataPtr() ), static_cast< const Float32* >( white->GetDataPtr() ), matte->GetPixelCount(), keepGlow, glowPixels );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDifferenceMatte::FromOpaque( const IMAGE::CPixelMap& render, IMAGE::TPixelMapPtr& matte )
{GUCEF_TRACE;

    matte = ToRgbaFloat( render );
    if ( matte.IsNULL() )
        return false;
    Float32* values = static_cast< Float32* >( matte->GetDataPtr() );
    const UInt32 pixelCount = matte->GetPixelCount();
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        values[ i*4 ] = Clamp01( values[ i*4 ] );
        values[ i*4+1 ] = Clamp01( values[ i*4+1 ] );
        values[ i*4+2 ] = Clamp01( values[ i*4+2 ] );
        values[ i*4+3 ] = 1.0f;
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
