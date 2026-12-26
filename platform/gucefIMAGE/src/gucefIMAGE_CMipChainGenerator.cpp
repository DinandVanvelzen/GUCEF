/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "gucefIMAGE_CMipChainGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline UInt32
HalveSide( UInt32 side, UInt32 level )
{
    UInt32 halved = level >= 32 ? 0 : ( side >> level );
    return halved > 0 ? halved : 1;
}

/** The number of texels whose alpha, scaled, is above the cutoff */
UInt32
CountAboveCutoff( const Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 alphaIndex, Float32 scale, Float32 cutoff )
{
    UInt32 count = 0;
    for ( UInt32 i=0; i<pixelCount; ++i )
        if ( values[ (size_t) i * channelCount + alphaIndex ] * scale > cutoff )
            ++count;
    return count;
}

/** Finds the scale of the alpha for which the number of texels above the cutoff is closest to 'wantedCount'; of the scales with the same number the one closest to 1 */
Float32
FindAlphaScale( const Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 alphaIndex, Float32 cutoff, UInt32 wantedCount )
{
    Float32 low = 0.0f, high = 64.0f;
    for ( UInt32 i=0; i<32; ++i )
    {
        Float32 middle = ( low + high ) * 0.5f;
        if ( CountAboveCutoff( values, pixelCount, channelCount, alphaIndex, middle, cutoff ) < wantedCount )
            low = middle;
        else
            high = middle;
    }
    UInt32 lowCount = CountAboveCutoff( values, pixelCount, channelCount, alphaIndex, low, cutoff );
    UInt32 highCount = CountAboveCutoff( values, pixelCount, channelCount, alphaIndex, high, cutoff );
    UInt32 lowError = wantedCount > lowCount ? wantedCount - lowCount : lowCount - wantedCount;
    UInt32 highError = wantedCount > highCount ? wantedCount - highCount : highCount - wantedCount;
    Float32 found = lowError < highError ? low : high;

    // opaque texels stay opaque where the cutoff alone would allow less
    const UInt32 foundCount = lowError < highError ? lowCount : highCount;
    Float32 other = 1.0f;
    if ( CountAboveCutoff( values, pixelCount, channelCount, alphaIndex, other, cutoff ) == foundCount )
        return other;
    for ( UInt32 i=0; i<24; ++i )
    {
        const Float32 middle = ( found + other ) * 0.5f;
        if ( CountAboveCutoff( values, pixelCount, channelCount, alphaIndex, middle, cutoff ) == foundCount )
            found = middle;
        else
            other = middle;
    }
    return found;
}

/** Filtered alpha at or below this is none: what is left of it is rounding of the filter weights */
const Float32 NoAlpha = 1e-6f;

/** Multiplies the colour channels, which are the first ones of a texel, by the alpha */
void
PremultiplyByAlpha( Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 colourChannels, UInt32 alphaIndex )
{
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* texel = values + (size_t) i * channelCount;
        for ( UInt32 c=0; c<colourChannels; ++c )
            texel[ c ] *= texel[ alphaIndex ];
    }
}

/** The opposite of PremultiplyByAlpha(); a texel without alpha has no colour left */
void
UnpremultiplyByAlpha( Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 colourChannels, UInt32 alphaIndex )
{
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* texel = values + (size_t) i * channelCount;
        const Float32 alpha = texel[ alphaIndex ];
        for ( UInt32 c=0; c<colourChannels; ++c )
            texel[ c ] = alpha > NoAlpha ? texel[ c ] / alpha : 0.0f;
    }
}

/** Gives a normal map with two channels its z: one whose z is the lowest value in every texel, which no normal of a surface has, as the block formats of two channels are decoded */
void
RestoreNormalDepth( Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 xIndex, UInt32 yIndex, UInt32 zIndex, bool signedValues )
{
    const Float32 scale = signedValues ? 1.0f : 2.0f;
    const Float32 bias = signedValues ? 0.0f : -1.0f;
    for ( UInt32 i=0; i<pixelCount; ++i )
        if ( values[ (size_t) i * channelCount + zIndex ] * scale + bias > -0.999f )
            return;
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* texel = values + (size_t) i * channelCount;
        const Float32 x = texel[ xIndex ] * scale + bias;
        const Float32 y = texel[ yIndex ] * scale + bias;
        const Float32 rest = 1.0f - x * x - y * y;
        texel[ zIndex ] = ( ( rest > 0.0f ? (Float32) sqrt( (Float64) rest ) : 0.0f ) - bias ) / scale;
    }
}

/** Makes every texel of a normal map unit length again; 'signedValues' tells if the components are -1..1 or 0..1 */
void
RenormaliseNormals( Float32* values, UInt32 pixelCount, UInt32 channelCount, UInt32 xIndex, UInt32 yIndex, UInt32 zIndex, bool signedValues )
{
    const Float32 scale = signedValues ? 1.0f : 2.0f;
    const Float32 bias = signedValues ? 0.0f : -1.0f;
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        Float32* texel = values + (size_t) i * channelCount;
        Float32 x = texel[ xIndex ] * scale + bias;
        Float32 y = texel[ yIndex ] * scale + bias;
        Float32 z = texel[ zIndex ] * scale + bias;
        Float32 length = (Float32) sqrt( (Float64) x * x + (Float64) y * y + (Float64) z * z );
        if ( length > 1e-6f )
        {
            x /= length; y /= length; z /= length;
        }
        else
        {
            x = 0.0f; y = 0.0f; z = 1.0f;
        }
        if ( signedValues )
        {
            texel[ xIndex ] = x; texel[ yIndex ] = y; texel[ zIndex ] = z;
        }
        else
        {
            texel[ xIndex ] = x * 0.5f + 0.5f; texel[ yIndex ] = y * 0.5f + 0.5f; texel[ zIndex ] = z * 0.5f + 0.5f;
        }
    }
}

/** Perceptual roughness to the square of the width of the lobe, which is what adds up over a surface */
void
ToLobeVariance( Float32* values, size_t valueCount )
{
    for ( size_t i=0; i<valueCount; ++i )
    {
        const Float32 squared = values[ i ] * values[ i ];
        values[ i ] = squared * squared;
    }
}

/** The opposite of ToLobeVariance() */
void
FromLobeVariance( Float32* values, size_t valueCount )
{
    for ( size_t i=0; i<valueCount; ++i )
        values[ i ] = values[ i ] > 0.0f ? (Float32) sqrt( sqrt( (Float64) values[ i ] ) ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

/** Makes smaller pictures of one picture as its content asks for */
class CLevelMaker
{
    public:

    CLevelMaker( const CPixelMap& picture, const CMipChainSettings& settings )
        : m_picture( picture )
        , m_settings( settings )
        , m_format( picture.GetPixelStorageFormat() )
        , m_channelCount( 0 )
        , m_colourChannels( 0 )
        , m_alphaIndex( -1 )
        , m_xIndex( 0 )
        , m_zIndex( 2 )
        , m_space( COLOURSPACE_LINEAR )
        , m_isWeighted( false )
        , m_keepsCoverage( false )
        , m_coverage( 0.0 )
        , m_source()
        , m_plain()
    {GUCEF_TRACE;

    }

    /** False, with the reason in the log, for a picture that no levels can be made of */
    bool IsUsable( void )
    {GUCEF_TRACE;

        if ( PSF_PALETTE_INDICES == m_format )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipChainGenerator: Palette pictures cannot get a mip chain, convert them to RGB or RGBA first" );
            return false;
        }
        if ( !CPixelMapChannelAccess::IsSupported( m_picture ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipChainGenerator: The storage format or data type of the picture is not supported" );
            return false;
        }
        // The channels of a normal map: red, green and blue are x, y and z
        if ( IMAGECONTENT_NORMALMAP == m_settings.content )
        {
            if ( 0 == CPixelMapChannelAccess::GetColourChannelCount( m_format ) || CPixelMapChannelAccess::IsHueBased( m_format ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipChainGenerator: A normal map needs a picture with red, green and blue channels" );
                return false;
            }
            if ( PSF_BGR == m_format || PSF_BGRA == m_format )
            {
                m_xIndex = 2;
                m_zIndex = 0;
            }
        }
        m_channelCount = CPixelMap::GetChannelCountForFormat( m_format );
        m_colourChannels = CPixelMapChannelAccess::GetColourChannelCount( m_format );
        m_alphaIndex = CPixelMapChannelAccess::GetAlphaChannelIndex( m_format );
        // Colour is filtered in linear light when it is stored as sRGB; normal maps and data are linear
        m_space = IMAGECONTENT_COLOUR == m_settings.content ? m_settings.colourSpace : COLOURSPACE_LINEAR;
        m_keepsCoverage = m_settings.alphaCoverageCutoff >= 0.0f && m_alphaIndex >= 0;
        m_isWeighted = m_settings.alphaWeighted && IMAGECONTENT_COLOUR == m_settings.content && m_alphaIndex >= 0 && m_colourChannels > 0;
        return true;
    }

    /** Reads the picture. With 'keepPlain' its colour without the weights of the alpha stays available for Make() */
    bool Prepare( bool keepPlain = false )
    {GUCEF_TRACE;

        const UInt32 pixelCount = m_picture.GetPixelCount();
        if ( 0 == pixelCount || !CPixelMapChannelAccess::Read( m_picture, m_source ) )
            return false;
        if ( m_keepsCoverage )
            m_coverage = (Float64) CountAboveCutoff( &m_source[ 0 ], pixelCount, m_channelCount, (UInt32) m_alphaIndex, 1.0f, m_settings.alphaCoverageCutoff ) / (Float64) pixelCount;
        CPixelMapChannelAccess::ToWorkingSpace( &m_source[ 0 ], pixelCount, m_format, m_space );
        if ( IMAGECONTENT_NORMALMAP == m_settings.content )
            RestoreNormalDepth( &m_source[ 0 ], pixelCount, m_channelCount, m_xIndex, 1, m_zIndex, m_settings.normalMapSigned );
        if ( IMAGECONTENT_ROUGHNESS == m_settings.content )
            ToLobeVariance( &m_source[ 0 ], m_source.size() );
        // in the working space the colour is red, green and blue, in linear light when it is stored as sRGB
        if ( m_isWeighted )
        {
            if ( keepPlain )
                m_plain = m_source;
            PremultiplyByAlpha( &m_source[ 0 ], pixelCount, m_channelCount, m_colourChannels, (UInt32) m_alphaIndex );
        }
        return true;
    }

    bool Make( UInt32 width, UInt32 height, TPixelMapPtr& result ) const
    {GUCEF_TRACE;

        CPixelMapChannelAccess::TFloatVector filtered;
        if ( !Filter( m_source, width, height, filtered ) )
            return false;
        const UInt32 pixelCount = width * height;
        if ( m_isWeighted )
        {
            UnpremultiplyByAlpha( &filtered[ 0 ], pixelCount, m_channelCount, m_colourChannels, (UInt32) m_alphaIndex );
            if ( !m_plain.empty() )
            {
                CPixelMapChannelAccess::TFloatVector plain;
                if ( !Filter( m_plain, width, height, plain ) )
                    return false;
                for ( size_t p=0; p<filtered.size(); p+=m_channelCount )
                    if ( filtered[ p + m_alphaIndex ] <= NoAlpha )
                        for ( UInt32 c=0; c<m_colourChannels; ++c )
                            filtered[ p + c ] = plain[ p + c ];
            }
        }
        if ( IMAGECONTENT_NORMALMAP == m_settings.content )
            RenormaliseNormals( &filtered[ 0 ], pixelCount, m_channelCount, m_xIndex, 1, m_zIndex, m_settings.normalMapSigned );
        if ( IMAGECONTENT_ROUGHNESS == m_settings.content )
            FromLobeVariance( &filtered[ 0 ], filtered.size() );
        if ( m_keepsCoverage )
        {
            const UInt32 wantedCount = (UInt32) floor( m_coverage * (Float64) pixelCount + 0.5 );
            const Float32 scale = FindAlphaScale( &filtered[ 0 ], pixelCount, m_channelCount, (UInt32) m_alphaIndex, m_settings.alphaCoverageCutoff, wantedCount );
            for ( UInt32 i=0; i<pixelCount; ++i )
            {
                Float32& alpha = filtered[ (size_t) i * m_channelCount + m_alphaIndex ];
                alpha *= scale;
                if ( alpha > 1.0f )
                    alpha = 1.0f;
            }
        }
        CPixelMapChannelAccess::FromWorkingSpace( &filtered[ 0 ], pixelCount, m_format, m_space );
        TPixelMapPtr level( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, m_format, m_picture.GetPixelComponentDataType() ) );
        if ( !CPixelMapChannelAccess::Write( &filtered[ 0 ], *level ) )
            return false;
        result = level;
        return true;
    }

    private:

    bool Filter( const CPixelMapChannelAccess::TFloatVector& values, UInt32 width, UInt32 height, CPixelMapChannelAccess::TFloatVector& filtered ) const
    {GUCEF_TRACE;

        return CPixelMapResampler::ResampleChannels( &values[ 0 ], m_picture.GetWidthInPixels(), m_picture.GetHeightInPixels(), m_channelCount, width, height,
                                                     IMAGECONTENT_ROUGHNESS == m_settings.content ? CPixelMapResampler::GetFilterWithoutRinging( m_settings.filter ) : m_settings.filter, m_settings.wrapMode, filtered );
    }

    CLevelMaker( const CLevelMaker& src );               /**< not implemented */
    CLevelMaker& operator=( const CLevelMaker& src );    /**< not implemented */

    const CPixelMap& m_picture;
    const CMipChainSettings& m_settings;
    TPixelStorageFormat m_format;
    UInt32 m_channelCount;
    UInt32 m_colourChannels;
    Int32 m_alphaIndex;
    UInt32 m_xIndex;
    UInt32 m_zIndex;
    TColourSpace m_space;
    bool m_isWeighted;
    bool m_keepsCoverage;
    Float64 m_coverage;
    CPixelMapChannelAccess::TFloatVector m_source;
    CPixelMapChannelAccess::TFloatVector m_plain;       /**< empty unless asked for: the source without the weights of the alpha */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CMipChainGenerator::GetLevelCount( UInt32 width, UInt32 height, UInt32 minimumSize )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height )
        return 0;

    UInt32 count = 1;
    for ( UInt32 level=1; level<33; ++level )
    {
        UInt32 levelWidth = HalveSide( width, level ), levelHeight = HalveSide( height, level );
        UInt32 previousWidth = HalveSide( width, level - 1 ), previousHeight = HalveSide( height, level - 1 );
        if ( levelWidth == previousWidth && levelHeight == previousHeight )
            break; // both sides are 1 already
        UInt32 larger = levelWidth > levelHeight ? levelWidth : levelHeight;
        if ( larger < minimumSize )
            break;
        ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CMipChainGenerator::Generate( const CPixelMap& level0, const CMipChainSettings& settings, TPixelMapPtrVector& levels )
{GUCEF_TRACE;

    levels.clear();
    const UInt32 width = level0.GetWidthInPixels();
    const UInt32 height = level0.GetHeightInPixels();
    CLevelMaker maker( level0, settings );
    if ( !maker.IsUsable() )
        return false;

    // Level 0 is kept as it is
    TPixelMapPtrVector result;
    result.push_back( TPixelMapPtr( GUCEF_NEW CPixelMap( level0 ) ) );
    const UInt32 levelCount = GetLevelCount( width, height, settings.minimumSize );
    if ( levelCount > 1 )
    {
        if ( !maker.Prepare() )
            return false;
        for ( UInt32 level=1; level<levelCount; ++level )
        {
            TPixelMapPtr levelMap;
            if ( !maker.Make( HalveSide( width, level ), HalveSide( height, level ), levelMap ) )
                return false;
            result.push_back( levelMap );
        }
    }

    levels = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMipChainGenerator::Resize( const CPixelMap& picture, UInt32 width, UInt32 height, const CMipChainSettings& settings, TPixelMapPtr& result )
{GUCEF_TRACE;

    CLevelMaker maker( picture, settings );
    return width > 0 && height > 0 && maker.IsUsable() && maker.Prepare( true ) && maker.Make( width, height, result );
}

/*-------------------------------------------------------------------------*/

bool
CMipChainGenerator::Generate( CImage& image, const CMipChainSettings& settings )
{GUCEF_TRACE;

    const UInt32 frameCount = image.GetFrameCount();
    if ( 0 == frameCount )
        return false;

    GUCEF::vector< TPixelMapPtrVector > frames;
    frames.resize( frameCount );
    for ( UInt32 frame=0; frame<frameCount; ++frame )
    {
        TPixelMapPtr level0;
        if ( !image.TryGetPixelMap( frame, 0, level0 ) || level0.IsNULL() )
            return false;
        if ( !Generate( *level0, settings, frames[ frame ] ) )
            return false;
    }

    for ( UInt32 frame=0; frame<frameCount; ++frame )
    {
        CImage::TMipMapList& mipLevels = image.GetFrame( frame );
        mipLevels.clear();
        for ( size_t i=0; i<frames[ frame ].size(); ++i )
            mipLevels.push_back( frames[ frame ][ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
