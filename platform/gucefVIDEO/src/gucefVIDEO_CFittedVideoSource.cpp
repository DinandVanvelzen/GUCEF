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

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "gucefVIDEO_CFittedVideoSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CFittedVideoSource::FitSize( UInt32& width    ,
                             UInt32& height   ,
                             UInt32 maxWidth  ,
                             UInt32 maxHeight )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height )
        return;

    Float64 factor = 1.0;
    if ( maxWidth > 0 && width > maxWidth )
        factor = (Float64) maxWidth / width;
    if ( maxHeight > 0 && height * factor > maxHeight )
        factor = (Float64) maxHeight / height;

    if ( factor < 1.0 )
    {
        width = (UInt32) ( width * factor * 0.5 + 0.5 ) * 2;
        height = (UInt32) ( height * factor * 0.5 + 0.5 ) * 2;
        if ( maxWidth > 0 && width > maxWidth )
            width = width >= 2 ? width - 2 : 2;
        if ( maxHeight > 0 && height > maxHeight )
            height = height >= 2 ? height - 2 : 2;
    }
    else
    {
        if ( 0 != ( width & 1 ) )
            width = ( maxWidth > 0 && width + 1 > maxWidth && width >= 3 ) ? width - 1 : width + 1;
        if ( 0 != ( height & 1 ) )
            height = ( maxHeight > 0 && height + 1 > maxHeight && height >= 3 ) ? height - 1 : height + 1;
    }

    if ( width < 2 )
        width = 2;
    if ( height < 2 )
        height = 2;
}

/*-------------------------------------------------------------------------*/

CFittedVideoSource::CFittedVideoSource( const TVideoSourcePtr& source ,
                                        UInt32 width                  ,
                                        UInt32 height                 ,
                                        UInt32 divisor                )
    : IVideoSource()
    , m_source( source )
    , m_format()
    , m_divisor( 0 == divisor ? 1 : divisor )
    , m_position( 0 )
    , m_isAtEnd( source.IsNULL() )
    , m_hasFailed( source.IsNULL() )
    , m_sourceFrame()
    , m_picture()
{GUCEF_TRACE;

    if ( !m_source.IsNULL() )
    {
        const CVideoFormat& format = m_source->GetFormat();
        const UInt64 frames = GUCEF_VIDEO_FRAMECOUNT_UNKNOWN == format.GetFrameCount()
            ? format.GetFrameCount()
            : ( format.GetFrameCount() + m_divisor - 1 ) / m_divisor;
        m_format = CVideoFormat( width, height, IMAGE::PSF_RGBA, format.GetFrameRateNumerator(), format.GetFrameRateDenominator() * m_divisor, frames );
    }
}

/*-------------------------------------------------------------------------*/

CFittedVideoSource::~CFittedVideoSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CVideoFormat&
CFittedVideoSource::GetFormat( void ) const
{GUCEF_TRACE;

    return m_format;
}

/*-------------------------------------------------------------------------*/

UInt32
CFittedVideoSource::GetAudioTrackCount( void ) const
{GUCEF_TRACE;

    return m_source.IsNULL() ? 0 : m_source->GetAudioTrackCount();
}

/*-------------------------------------------------------------------------*/

bool
CFittedVideoSource::GetAudioTrackFormat( UInt32 track, AUDIO::CAudioFormat& format ) const
{GUCEF_TRACE;

    return !m_source.IsNULL() && m_source->GetAudioTrackFormat( track, format );
}

/*-------------------------------------------------------------------------*/

bool
CFittedVideoSource::DecodeNextFrame( CVideoFrame& frame, IVideoAudioSink* audioSink )
{GUCEF_TRACE;

    if ( m_isAtEnd || m_hasFailed )
        return false;
    if ( !DecodeSourceFrame( audioSink ) )
        return false;
    if ( !m_sourceFrame.ConvertTo32Bit( IMAGE::PSF_RGBA, m_picture ) || m_picture.IsNULL() || !frame.Prepare( m_format ) )
    {
        m_hasFailed = true;
        return false;
    }

    IMAGE::TPixelMapPtr fitted = m_picture;
    if ( m_picture->GetWidthInPixels() != m_format.GetWidth() || m_picture->GetHeightInPixels() != m_format.GetHeight() )
    {
        if ( !IMAGE::CPixelMapResampler::Resample( *m_picture, m_format.GetWidth(), m_format.GetHeight(), IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, fitted ) || fitted.IsNULL() )
        {
            m_hasFailed = true;
            return false;
        }
    }
    const UInt32 rowBytes = m_format.GetWidth() * 4;
    const UInt8* source = static_cast< const UInt8* >( fitted->GetDataPtr() );
    UInt8* target = static_cast< UInt8* >( frame.GetPicture().GetDataPtr() );
    for ( UInt32 y=0; y<m_format.GetHeight(); ++y )
        memcpy( target + (size_t) y * frame.GetPitch(), source + (size_t) y * rowBytes, rowBytes );
    frame.SetPaletteChanged( false );
    frame.SetFrameIndex( m_position );
    frame.SetTimeInMicroSeconds( m_format.GetFrameTimeInMicroSeconds( m_position ) );
    ++m_position;

    // intermediate frames still forward their audio; codecs with delta frames decode them anyway
    for ( UInt32 i=1; i<m_divisor && !m_isAtEnd && !m_hasFailed; ++i )
        DecodeSourceFrame( audioSink );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFittedVideoSource::IsEndOfStream( void ) const
{GUCEF_TRACE;

    return m_isAtEnd || m_source.IsNULL() || m_source->IsEndOfStream();
}

/*-------------------------------------------------------------------------*/

bool
CFittedVideoSource::HasFailed( void ) const
{GUCEF_TRACE;

    return m_hasFailed;
}

/*-------------------------------------------------------------------------*/

UInt64
CFittedVideoSource::GetPositionInFrames( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

bool
CFittedVideoSource::DecodeSourceFrame( IVideoAudioSink* audioSink )
{GUCEF_TRACE;

    if ( !m_source.IsNULL() && m_source->DecodeNextFrame( m_sourceFrame, audioSink ) )
        return true;
    if ( !m_source.IsNULL() && m_source->HasFailed() )
        m_hasFailed = true;
    else
        m_isAtEnd = true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
