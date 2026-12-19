/*
 *  assetpluginBLEND: Sampling an image texture of Blender at a texture coordinate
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

#include <math.h>

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#include "assetpluginBLEND_CBlendTextureSampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Tex.type */
static const Int64 TextureTypeImage = 8;

/** Tex.extend */
static const Int64 ExtendExtend = 1;
static const Int64 ExtendClip = 2;
static const Int64 ExtendRepeat = 3;
static const Int64 ExtendClipCube = 4;
static const Int64 ExtendChecker = 5;

/** Tex.imaflag: interpolate */
static const Int64 ImageInterpolate = 1 << 0;

/** Tex.flag: colour ramp */
static const Int64 TextureColourBand = 1 << 0;

Float32
SrgbToLinear( Float32 c )
{
    return c <= 0.04045f ? c / 12.92f : powf( ( c + 0.055f ) / 1.055f, 2.4f );
}

}

/*-------------------------------------------------------------------------*/

CBlendTextureSampler::CBlendTextureSampler( void )
    : m_width( 0 )
    , m_height( 0 )
    , m_channels( 0 )
    , m_bytes()
    , m_isSrgb( true )
    , m_isInterpolated( true )
    , m_extend( ExtendRepeat )
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendTextureSampler::GetTypeName( Int64 type )
{GUCEF_TRACE;

    switch ( type )
    {
        case 1: return "clouds";
        case 2: return "wood";
        case 3: return "marble";
        case 4: return "magic";
        case 5: return "blend";
        case 6: return "stucci";
        case 7: return "noise";
        case TextureTypeImage: return "image";
        case 10: return "environment map";
        case 11: return "musgrave";
        case 12: return "voronoi";
        case 13: return "distorted noise";
        case 14: return "point density";
        case 15: return "voxel data";
        case 16: return "ocean";
        default: return "type " + CORE::Int64ToString( type );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendTextureSampler::IsImageTexture( const CBlendStructView& texture )
{GUCEF_TRACE;

    return texture.IsValid() && TextureTypeImage == texture.GetInt( "type" );
}

/*-------------------------------------------------------------------------*/

bool
CBlendTextureSampler::Load( CBlendModifierEnvironment& environment, const CBlendStructView& texture, CORE::CString& problem )
{GUCEF_TRACE;

    const CBlendStructView image = environment.ResolveObject( texture.Deref( "ima" ) );
    CORE::CString path;
    if ( !image.IsValid() || !environment.GetImagePath( image, path ) )
    {
        problem = "the image texture has no image with a file";
        return false;
    }
    IMAGE::TPixelMapPtr pixels;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( path, pixels, problem ) || GUCEF_NULL == pixels || 0 == pixels->GetWidthInPixels() || 0 == pixels->GetHeightInPixels() )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the image cannot be read";
        return false;
    }
    m_width = pixels->GetWidthInPixels();
    m_height = pixels->GetHeightInPixels();
    m_channels = pixels->GetNumberOfChannelsPerPixel();
    const UInt8* source = static_cast< const UInt8* >( pixels->GetDataPtr() );
    m_bytes.assign( source, source + (size_t) m_width * m_height * m_channels );

    const CORE::CString space = image.GetString( "colorspace_settings.name" );
    m_isSrgb = space.IsNULLOrEmpty() || "sRGB" == space;
    m_isInterpolated = 0 != ( texture.GetInt( "imaflag", ImageInterpolate ) & ImageInterpolate );
    m_extend = texture.GetInt( "extend", ExtendRepeat );

    m_notes.Clear();
    if ( ExtendClipCube == m_extend || ExtendChecker == m_extend )
        m_notes += "extension mode " + CORE::Int64ToString( m_extend ) + " (clip cube or checker; evaluated as clip or repeat), ";
    if ( texture.GetInt( "xrepeat", 1 ) > 1 || texture.GetInt( "yrepeat", 1 ) > 1 )
        m_notes += "repeat counts, ";
    if ( texture.GetFloat( "cropxmin", 0.0 ) != 0.0 || texture.GetFloat( "cropymin", 0.0 ) != 0.0 || texture.GetFloat( "cropxmax", 1.0 ) != 1.0 || texture.GetFloat( "cropymax", 1.0 ) != 1.0 )
        m_notes += "crop, ";
    if ( texture.GetFloat( "bright", 1.0 ) != 1.0 || texture.GetFloat( "contrast", 1.0 ) != 1.0 || texture.GetFloat( "saturation", 1.0 ) != 1.0 )
        m_notes += "brightness, contrast or saturation, ";
    if ( texture.GetFloat( "rfac", 1.0 ) != 1.0 || texture.GetFloat( "gfac", 1.0 ) != 1.0 || texture.GetFloat( "bfac", 1.0 ) != 1.0 )
        m_notes += "colour factors, ";
    if ( 0 != ( texture.GetInt( "flag" ) & TextureColourBand ) && 0 != texture.GetPointer( "coba" ) )
        m_notes += "colour ramp, ";
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendTextureSampler::Fetch( Int32 x, Int32 y, Float32* rgb ) const
{GUCEF_TRACE;

    // the first row of Blender is the bottom one
    const Int32 w = (Int32) m_width, h = (Int32) m_height;
    if ( ExtendRepeat == m_extend || ExtendChecker == m_extend )
    {
        x = ( ( x % w ) + w ) % w;
        y = ( ( y % h ) + h ) % h;
    }
    else
    {
        x = x < 0 ? 0 : ( x >= w ? w - 1 : x );
        y = y < 0 ? 0 : ( y >= h ? h - 1 : y );
    }
    const UInt8* texel = &m_bytes[ ( (size_t) ( h - 1 - y ) * m_width + (size_t) x ) * m_channels ];
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 value = (Float32) texel[ m_channels >= 3 ? c : 0 ] / 255.0f;
        rgb[ c ] = m_isSrgb ? SrgbToLinear( value ) : value;
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendTextureSampler::Sample( Float32 x, Float32 y, Float32* rgb, Float32& intensity ) const
{GUCEF_TRACE;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
    intensity = 0.0f;
    if ( m_bytes.empty() )
        return;
    const Float32 fx = ( x + 1.0f ) * 0.5f, fy = ( y + 1.0f ) * 0.5f;
    if ( ( ExtendClip == m_extend || ExtendClipCube == m_extend ) && ( fx < 0.0f || fx > 1.0f || fy < 0.0f || fy > 1.0f ) )
        return;
    if ( m_isInterpolated )
    {
        const Float32 u = fx * (Float32) m_width - 0.5f, v = fy * (Float32) m_height - 0.5f;
        const Int32 x0 = (Int32) floorf( u ), y0 = (Int32) floorf( v );
        const Float32 tx = u - (Float32) x0, ty = v - (Float32) y0;
        Float32 corner[ 4 ][ 3 ];
        Fetch( x0, y0, corner[ 0 ] ); Fetch( x0 + 1, y0, corner[ 1 ] ); Fetch( x0, y0 + 1, corner[ 2 ] ); Fetch( x0 + 1, y0 + 1, corner[ 3 ] );
        for ( UInt32 c=0; c<3; ++c )
            rgb[ c ] = ( corner[ 0 ][ c ] * ( 1.0f - tx ) + corner[ 1 ][ c ] * tx ) * ( 1.0f - ty ) + ( corner[ 2 ][ c ] * ( 1.0f - tx ) + corner[ 3 ][ c ] * tx ) * ty;
    }
    else
        Fetch( (Int32) floorf( fx * (Float32) m_width ), (Int32) floorf( fy * (Float32) m_height ), rgb );
    intensity = ( rgb[ 0 ] + rgb[ 1 ] + rgb[ 2 ] ) / 3.0f;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendTextureSampler::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
