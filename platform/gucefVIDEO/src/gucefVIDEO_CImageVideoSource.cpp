/*
 *  gucefVIDEO: GUCEF module providing video decoding and playback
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

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "gucefVIDEO_CImageVideoSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
PixelMapHasNonOpaqueAlpha( const IMAGE::CPixelMap& pixelMap )
{GUCEF_TRACE;

    if ( !pixelMap.GetHasAlpha() )
        return false;

    const IMAGE::TPixelStorageFormat format = pixelMap.GetPixelStorageFormat();
    const TBuildinDataType dataType = pixelMap.GetPixelComponentDataType();
    if ( ( IMAGE::PSF_RGBA == format || IMAGE::PSF_BGRA == format ) && DATATYPE_UINT8 == dataType )
    {
        const UInt32 count = pixelMap.GetPixelCount();
        const UInt8* pixels = static_cast< const UInt8* >( pixelMap.GetDataPtr() );
        if ( GUCEF_NULL == pixels )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( pixels[ (size_t) i * 4 + 3 ] < 255 )
                return true;
        }
        return false;
    }

    // conservatively treat other alpha formats as potentially translucent
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CImageVideoSource::ComputeGcd( UInt32 a, UInt32 b )
{GUCEF_TRACE;

    while ( 0 != b )
    {
        const UInt32 remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

/*-------------------------------------------------------------------------*/

CImageVideoSource::CImageVideoSource( const IMAGE::CImage& image ,
                                      UInt32 defaultFps          ,
                                      Float64 maxFps             )
    : IVideoSource()
    , m_sourceFrames()
    , m_frameSchedule()
    , m_format()
    , m_position( 0 )
    , m_isAtEnd( true )
    , m_hasFailed( true )
    , m_hasNonOpaqueAlpha( false )
    , m_cachedSourceIndex( 0 )
    , m_hasCachedFrame( false )
    , m_cachedRgba()
{GUCEF_TRACE;

    const UInt32 frameCount = image.GetFrameCount();
    if ( 0 == frameCount )
        return;

    const UInt32 safeDefaultFps = 0 == defaultFps ? 24 : defaultFps;
    UInt32 defaultDurationMs = (UInt32) ( 1000.0 / safeDefaultFps + 0.5 );
    if ( 0 == defaultDurationMs )
        defaultDurationMs = 1;

    GUCEF::vector< UInt32 > durationsMs;
    durationsMs.reserve( frameCount );
    m_sourceFrames.reserve( frameCount );

    UInt32 width = 0;
    UInt32 height = 0;
    bool allUniform = true;
    UInt32 firstDurationMs = 0;
    UInt32 gcdDurationMs = 0;
    UInt64 totalDurationMs = 0;

    for ( UInt32 f=0; f<frameCount; ++f )
    {
        IMAGE::TPixelMapPtr pixels;
        if ( !image.TryGetPixelMap( f, 0, pixels ) || pixels.IsNULL() || 0 == pixels->GetWidthInPixels() || 0 == pixels->GetHeightInPixels() )
            return;

        if ( 0 == f )
        {
            width = pixels->GetWidthInPixels();
            height = pixels->GetHeightInPixels();
        }
        if ( !m_hasNonOpaqueAlpha && PixelMapHasNonOpaqueAlpha( *pixels ) )
            m_hasNonOpaqueAlpha = true;

        UInt32 durationMs = image.GetFrameDurationInMs( f );
        if ( 0 == durationMs )
            durationMs = defaultDurationMs;

        if ( 0 == f )
        {
            firstDurationMs = durationMs;
            gcdDurationMs = durationMs;
        }
        else
        {
            if ( durationMs != firstDurationMs )
                allUniform = false;
            gcdDurationMs = ComputeGcd( gcdDurationMs, durationMs );
        }

        totalDurationMs += durationMs;
        m_sourceFrames.push_back( pixels );
        durationsMs.push_back( durationMs );
    }

    if ( 0 == width || 0 == height || 0 == gcdDurationMs )
        return;

    const Float64 fpsCap = maxFps > 0.0 ? maxFps : 60.0;
    UInt32 rateNum = 0;
    UInt32 rateDen = 1;

    if ( allUniform )
    {
        const UInt32 g = ComputeGcd( 1000, firstDurationMs );
        rateNum = 1000 / g;
        rateDen = firstDurationMs / g;
        m_frameSchedule.reserve( frameCount );
        for ( UInt32 f=0; f<frameCount; ++f )
            m_frameSchedule.push_back( f );
    }
    else
    {
        const Float64 gcdFps = 1000.0 / gcdDurationMs;
        if ( gcdFps <= fpsCap + 1e-6 )
        {
            const UInt32 g = ComputeGcd( 1000, gcdDurationMs );
            rateNum = 1000 / g;
            rateDen = gcdDurationMs / g;
            for ( UInt32 f=0; f<frameCount; ++f )
            {
                UInt32 repeats = durationsMs[ f ] / gcdDurationMs;
                if ( 0 == repeats )
                    repeats = 1;
                for ( UInt32 r=0; r<repeats; ++r )
                    m_frameSchedule.push_back( f );
            }
        }
        else
        {
            UInt32 targetFps = (UInt32) fpsCap;
            if ( 0 == targetFps )
                targetFps = 1;
            rateNum = targetFps;
            rateDen = 1;
            UInt64 elapsedMs = 0;
            UInt64 slotIndex = 0;
            for ( UInt32 f=0; f<frameCount; ++f )
            {
                elapsedMs += durationsMs[ f ];
                while ( (Float64) slotIndex * 1000.0 / targetFps < (Float64) elapsedMs )
                {
                    m_frameSchedule.push_back( f );
                    ++slotIndex;
                }
            }
            if ( m_frameSchedule.empty() )
                m_frameSchedule.push_back( 0 );
        }
    }

    if ( 0 == totalDurationMs || m_frameSchedule.empty() )
        return;

    m_format = CVideoFormat( width, height, IMAGE::PSF_RGBA, rateNum, rateDen, (UInt64) m_frameSchedule.size() );
    m_isAtEnd = false;
    m_hasFailed = false;
}

/*-------------------------------------------------------------------------*/

CImageVideoSource::~CImageVideoSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::HasNonOpaqueAlpha( void ) const
{GUCEF_TRACE;

    return m_hasNonOpaqueAlpha;
}

/*-------------------------------------------------------------------------*/

const CVideoFormat&
CImageVideoSource::GetFormat( void ) const
{GUCEF_TRACE;

    return m_format;
}

/*-------------------------------------------------------------------------*/

UInt32
CImageVideoSource::GetAudioTrackCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::GetAudioTrackFormat( UInt32 track, AUDIO::CAudioFormat& format ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::DecodeNextFrame( CVideoFrame& frame, IVideoAudioSink* audioSink )
{GUCEF_TRACE;

    if ( m_isAtEnd || m_hasFailed || m_position >= m_frameSchedule.size() )
    {
        m_isAtEnd = true;
        return false;
    }

    const UInt32 sourceIndex = m_frameSchedule[ (size_t) m_position ];
    if ( sourceIndex >= m_sourceFrames.size() || m_sourceFrames[ sourceIndex ].IsNULL() )
    {
        m_hasFailed = true;
        return false;
    }

    if ( !m_hasCachedFrame || m_cachedSourceIndex != sourceIndex || m_cachedRgba.IsNULL() )
    {
        IMAGE::TPixelMapPtr srcPixels = m_sourceFrames[ sourceIndex ];
        IMAGE::TPixelMapPtr rgba;
        if ( IMAGE::PSF_RGBA == srcPixels->GetPixelStorageFormat() && DATATYPE_UINT8 == srcPixels->GetPixelComponentDataType() )
        {
            rgba = srcPixels;
        }
        else
        {
            if ( !srcPixels->ConvertFormatTo( IMAGE::PSF_RGBA, DATATYPE_UINT8, rgba ) || rgba.IsNULL() )
            {
                m_hasFailed = true;
                return false;
            }
        }

        if ( rgba->GetWidthInPixels() != m_format.GetWidth() || rgba->GetHeightInPixels() != m_format.GetHeight() )
        {
            IMAGE::TPixelMapPtr resampled;
            if ( !IMAGE::CPixelMapResampler::Resample( *rgba, m_format.GetWidth(), m_format.GetHeight(), IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, resampled ) || resampled.IsNULL() )
            {
                m_hasFailed = true;
                return false;
            }
            rgba = resampled;
        }

        m_cachedRgba = rgba;
        m_cachedSourceIndex = sourceIndex;
        m_hasCachedFrame = true;
    }

    if ( !frame.Prepare( m_format ) )
    {
        m_hasFailed = true;
        return false;
    }

    const UInt32 rowBytes = m_format.GetWidth() * 4;
    const UInt8* source = static_cast< const UInt8* >( m_cachedRgba->GetDataPtr() );
    UInt8* target = static_cast< UInt8* >( frame.GetPicture().GetDataPtr() );
    for ( UInt32 y=0; y<m_format.GetHeight(); ++y )
        memcpy( target + (size_t) y * frame.GetPitch(), source + (size_t) y * rowBytes, rowBytes );

    frame.SetPaletteChanged( false );
    frame.SetFrameIndex( m_position );
    frame.SetTimeInMicroSeconds( m_format.GetFrameTimeInMicroSeconds( m_position ) );
    ++m_position;
    if ( m_position >= m_frameSchedule.size() )
        m_isAtEnd = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::IsEndOfStream( void ) const
{GUCEF_TRACE;

    return m_isAtEnd;
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::HasFailed( void ) const
{GUCEF_TRACE;

    return m_hasFailed;
}

/*-------------------------------------------------------------------------*/

UInt64
CImageVideoSource::GetPositionInFrames( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::IsSeekable( void ) const
{GUCEF_TRACE;

    return !m_hasFailed && !m_frameSchedule.empty();
}

/*-------------------------------------------------------------------------*/

bool
CImageVideoSource::SeekToFrame( UInt64 frame )
{GUCEF_TRACE;

    if ( m_hasFailed || frame > m_frameSchedule.size() )
        return false;

    m_position = frame;
    m_isAtEnd = ( m_position >= m_frameSchedule.size() );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
