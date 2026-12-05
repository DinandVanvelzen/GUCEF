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

#include <string.h>

#ifndef GUCEF_IMAGE_IMAGEDATA_H
#include "gucefIMAGE_c_imagedata.h"
#define GUCEF_IMAGE_IMAGEDATA_H
#endif /* GUCEF_IMAGE_IMAGEDATA_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#include "gucefIMAGE_CTextureContainerSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CTextureContainerSource::ColourSpaceKey = "colourSpace";
const CString CTextureContainerSource::AlphaModeKey = "alphaMode";
const CString CTextureContainerSource::AlphaModeStraight = "straight";
const CString CTextureContainerSource::AlphaModePremultiplied = "premultiplied";
const CString CTextureContainerSource::AlphaModeOpaque = "opaque";
const UInt32 CTextureContainerSource::MaxLevelSize = 1073741824;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of bytes per pixel of a format that is taken, 0 for the others */
UInt32
GetSourceChannelCount( TPixelStorageFormat format )
{GUCEF_TRACE;

    switch ( format )
    {
        case PSF_RGBA :
        case PSF_BGRA : return 4;
        case PSF_RGB :
        case PSF_BGR : return 3;
        default : return 0;
    }
}

/*-------------------------------------------------------------------------*/

/** 'source' in the format to RGBA; 'source' may lie in the buffer of 'target' behind the pixels written so far */
void
ConvertToRgba( const UInt8* source, TPixelStorageFormat format, UInt32 pixelCount, UInt8* target )
{GUCEF_TRACE;

    const UInt32 channels = GetSourceChannelCount( format );
    const bool swapRedAndBlue = PSF_BGR == format || PSF_BGRA == format;
    for ( UInt32 i=0; i<pixelCount; ++i )
    {
        const UInt8 first = source[ 0 ];
        const UInt8 green = source[ 1 ];
        const UInt8 third = source[ 2 ];
        const UInt8 alpha = 4 == channels ? source[ 3 ] : 255;
        target[ 0 ] = swapRedAndBlue ? third : first;
        target[ 1 ] = green;
        target[ 2 ] = swapRedAndBlue ? first : third;
        target[ 3 ] = alpha;
        source += channels;
        target += 4;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsKnownAlphaMode( const CString& value, CString& alphaMode )
{GUCEF_TRACE;

    const CString* const known[ 3 ] = { &CTextureContainerSource::AlphaModeStraight      ,
                                        &CTextureContainerSource::AlphaModePremultiplied ,
                                        &CTextureContainerSource::AlphaModeOpaque        };
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( value.Equals( *known[ i ], false ) )
        {
            alphaMode = *known[ i ];
            return true;
        }
    }
    return false;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTextureContainerSource::CTextureContainerSource( void )
    : m_levels()
    , m_serialized( GUCEF_NULL )
    , m_metaData()
    , m_frameCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureContainerSource::~CTextureContainerSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextureContainerSource::Reset( void )
{GUCEF_TRACE;

    m_levels.clear();
    m_serialized = GUCEF_NULL;
    m_metaData.Clear();
    m_frameCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetLevelSide( UInt32 side, UInt32 level )
{GUCEF_TRACE;

    const UInt32 halved = level >= 32 ? 0 : ( side >> level );
    return halved > 0 ? halved : 1;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::CheckChain( UInt32 width       ,
                                     UInt32 height      ,
                                     UInt32 levelCount  ,
                                     CString& problem   )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height )
    {
        problem = "the picture is empty";
        return false;
    }
    // the first test keeps the product of the second one within 64 bits
    if ( width > MaxLevelSize / 4 || height > MaxLevelSize / 4 || (UInt64) width * height * 4 > MaxLevelSize )
    {
        problem = "a picture of " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) + " is too large";
        return false;
    }
    const UInt32 fullChain = CMipChainGenerator::GetLevelCount( width, height, 1 );
    if ( 0 == levelCount || levelCount > fullChain )
    {
        problem = "a picture of " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) + " cannot have " +
                  CORE::UInt32ToString( levelCount ) + " mipmap levels";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::AddLevel( UInt32 width                  ,
                                   UInt32 height                 ,
                                   TPixelStorageFormat format    ,
                                   TBuildinDataType channelType  ,
                                   const UInt8* pixels           ,
                                   CString& problem              )
{GUCEF_TRACE;

    const UInt32 levelIndex = (UInt32) m_levels.size();
    if ( DATATYPE_UINT8 != channelType || 0 == GetSourceChannelCount( format ) )
    {
        problem = "level " + CORE::UInt32ToString( levelIndex ) + " is not RGBA, BGRA, RGB or BGR with 8 bit unsigned channels";
        return false;
    }
    if ( levelIndex > 0 )
    {
        const UInt32 expectedWidth = GetLevelSide( m_levels.front().width, levelIndex );
        const UInt32 expectedHeight = GetLevelSide( m_levels.front().height, levelIndex );
        if ( expectedWidth != width || expectedHeight != height )
        {
            problem = "level " + CORE::UInt32ToString( levelIndex ) + " measures " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) +
                      " where " + CORE::UInt32ToString( expectedWidth ) + " x " + CORE::UInt32ToString( expectedHeight ) + " is expected";
            return false;
        }
    }
    SLevel level;
    level.width = width;
    level.height = height;
    level.format = format;
    level.pixels = pixels;
    level.offset = 0;
    m_levels.push_back( level );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::Attach( const CImage& image, CString& problem )
{GUCEF_TRACE;

    Reset();
    if ( !image.HasFrames() )
    {
        problem = "the image has no frames";
        return false;
    }
    const CImage::TMipMapList& levels = image.GetFrame( 0 );
    if ( levels.empty() || levels.front().IsNULL() )
    {
        problem = "the first frame of the image has no picture";
        return false;
    }
    if ( !CheckChain( levels.front()->GetWidthInPixels(), levels.front()->GetHeightInPixels(), (UInt32) levels.size(), problem ) )
        return false;
    for ( size_t i=0; i<levels.size(); ++i )
    {
        const TPixelMapPtr& pixels = levels[ i ];
        if ( pixels.IsNULL() || GUCEF_NULL == pixels->GetDataPtr() )
        {
            problem = "level " + CORE::UInt32ToString( (UInt32) i ) + " of the image has no pixels";
            Reset();
            return false;
        }
        if ( !AddLevel( pixels->GetWidthInPixels(), pixels->GetHeightInPixels(), pixels->GetPixelStorageFormat(),
                        pixels->GetPixelComponentDataType(), static_cast< const UInt8* >( pixels->GetDataPtr() ), problem ) )
        {
            Reset();
            return false;
        }
    }
    m_metaData = image.GetMetaData();
    m_frameCount = image.GetFrameCount();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::AttachSerialized( CORE::CIOAccess& source, CString& problem )
{GUCEF_TRACE;

    Reset();
    TImageInfo imageInfo;
    if ( 1 != source.Read( &imageInfo, sizeof( imageInfo ), 1 ) || GUCEF_IMAGE_TIMAGEINFO_VERSION != imageInfo.version )
    {
        problem = "the input is not a serialized image";
        return false;
    }
    if ( 0 == imageInfo.nrOfFramesInImage )
    {
        problem = "the image has no frames";
        return false;
    }

    // the infos of all frames and levels come first, the pixel data of the first frame directly after them
    for ( UInt32 frame=0; frame<imageInfo.nrOfFramesInImage; ++frame )
    {
        TImageFrameInfo frameInfo;
        if ( 1 != source.Read( &frameInfo, sizeof( frameInfo ), 1 ) || GUCEF_IMAGE_TIMAGEFRAMEINFO_VERSION != frameInfo.version )
        {
            problem = "the frame information of the serialized image is incomplete";
            Reset();
            return false;
        }
        if ( 0 == frame && 0 == frameInfo.nrOfMipmapLevels )
        {
            problem = "the first frame of the image has no picture";
            return false;
        }
        for ( UInt32 level=0; level<frameInfo.nrOfMipmapLevels; ++level )
        {
            TImageMipMapLevelInfo levelInfo;
            if ( 1 != source.Read( &levelInfo, sizeof( levelInfo ), 1 ) || GUCEF_IMAGE_TIMAGEMIPMAPLEVELINFO_VERSION != levelInfo.version )
            {
                problem = "the mipmap level information of the serialized image is incomplete";
                Reset();
                return false;
            }
            if ( 0 != frame )
                continue;
            if ( ( 0 == level && !CheckChain( levelInfo.frameWidth, levelInfo.frameHeight, frameInfo.nrOfMipmapLevels, problem ) ) ||
                 !AddLevel( levelInfo.frameWidth, levelInfo.frameHeight, (TPixelStorageFormat) levelInfo.pixelStorageFormat,
                            (TBuildinDataType) levelInfo.pixelComponentDataType, GUCEF_NULL, problem ) )
            {
                Reset();
                return false;
            }
        }
    }

    UInt64 offset = source.Tell();
    for ( size_t i=0; i<m_levels.size(); ++i )
    {
        m_levels[ i ].offset = offset;
        offset += (UInt64) m_levels[ i ].width * m_levels[ i ].height * GetSourceChannelCount( m_levels[ i ].format );
    }
    m_serialized = &source;
    m_frameCount = imageInfo.nrOfFramesInImage;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetFrameCount( void ) const
{GUCEF_TRACE;

    return m_frameCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetLevelCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_levels.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetWidth( UInt32 level ) const
{GUCEF_TRACE;

    return level < m_levels.size() ? m_levels[ level ].width : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetHeight( UInt32 level ) const
{GUCEF_TRACE;

    return level < m_levels.size() ? m_levels[ level ].height : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureContainerSource::GetLevelSize( UInt32 level ) const
{GUCEF_TRACE;

    return GetWidth( level ) * GetHeight( level ) * 4;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::HasAlpha( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_levels.size(); ++i )
    {
        if ( 4 == GetSourceChannelCount( m_levels[ i ].format ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::GetLevel( UInt32 level                  ,
                                   CORE::CDynamicBuffer& scratch ,
                                   const UInt8*& pixels          ,
                                   CString& problem              )
{GUCEF_TRACE;

    pixels = GUCEF_NULL;
    if ( level >= m_levels.size() )
    {
        problem = "there is no level " + CORE::UInt32ToString( level );
        return false;
    }
    const SLevel& entry = m_levels[ level ];
    const UInt32 pixelCount = entry.width * entry.height;

    if ( GUCEF_NULL != entry.pixels && PSF_RGBA == entry.format )
    {
        pixels = entry.pixels;
        return true;
    }

    scratch.SetDataSize( pixelCount * 4 );
    UInt8* target = static_cast< UInt8* >( scratch.GetBufferPtr() );
    if ( GUCEF_NULL != entry.pixels )
    {
        ConvertToRgba( entry.pixels, entry.format, pixelCount, target );
    }
    else
    {
        // read behind the room the conversion needs, so pixels of 3 bytes are widened in place
        const UInt32 channels = GetSourceChannelCount( entry.format );
        const UInt32 storedSize = pixelCount * channels;
        UInt8* stored = target + ( pixelCount * 4 - storedSize );
        if ( GUCEF_NULL == m_serialized || 0 != m_serialized->Setpos( entry.offset ) || 1 != m_serialized->Read( stored, storedSize, 1 ) )
        {
            problem = "the pixel data of level " + CORE::UInt32ToString( level ) + " of the serialized image is incomplete";
            return false;
        }
        if ( PSF_RGBA != entry.format )
            ConvertToRgba( stored, entry.format, pixelCount, target );
    }
    pixels = target;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureContainerSource::GetSemantics( const CORE::CValueList& params ,
                                       TColourSpace& colourSpace      ,
                                       CString& alphaMode             ,
                                       CString& problem               ) const
{GUCEF_TRACE;

    colourSpace = COLOURSPACE_SRGB;
    alphaMode = AlphaModeStraight;

    CORE::CVariant value;
    if ( params.TryGetValue( ColourSpaceKey, value ) )
    {
        if ( !FromString( value.AsString(), colourSpace ) )
        {
            problem = "\"" + value.AsString() + "\" is not a colour space, it is \"srgb\" or \"linear\"";
            return false;
        }
    }
    else
    if ( m_metaData.TryGetValue( ColourSpaceKey, value ) )
    {
        FromString( value.AsString(), colourSpace );
    }

    if ( params.TryGetValue( AlphaModeKey, value ) )
    {
        if ( !IsKnownAlphaMode( value.AsString(), alphaMode ) )
        {
            problem = "\"" + value.AsString() + "\" is not an alpha mode, it is \"straight\", \"premultiplied\" or \"opaque\"";
            return false;
        }
    }
    else
    if ( m_metaData.TryGetValue( AlphaModeKey, value ) )
    {
        IsKnownAlphaMode( value.AsString(), alphaMode );
    }

    if ( !HasAlpha() )
        alphaMode = AlphaModeOpaque;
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
