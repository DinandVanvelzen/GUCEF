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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVIDEO_CVideoConversionSettings.h"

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

CVideoConversionSettings::CVideoConversionSettings( void )
    : m_codec()
    , m_maxWidth( 0 )
    , m_maxHeight( 0 )
    , m_maxFps( 0.0 )
    , m_defaultFps( 24 )
    , m_quality( -1.0 )
    , m_videoBitrate( 0 )
    , m_audioBitrate( 0 )
    , m_speed( -1 )
    , m_threads( 0 )
    , m_keyFrameInterval( 0 )
    , m_upscaler()
    , m_upscaleFactor( 1 )
    , m_allowLossyConversion( true )
    , m_encoderParams()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionSettings::CVideoConversionSettings( const CVideoConversionSettings& src )
    : m_codec( src.m_codec )
    , m_maxWidth( src.m_maxWidth )
    , m_maxHeight( src.m_maxHeight )
    , m_maxFps( src.m_maxFps )
    , m_defaultFps( src.m_defaultFps )
    , m_quality( src.m_quality )
    , m_videoBitrate( src.m_videoBitrate )
    , m_audioBitrate( src.m_audioBitrate )
    , m_speed( src.m_speed )
    , m_threads( src.m_threads )
    , m_keyFrameInterval( src.m_keyFrameInterval )
    , m_upscaler( src.m_upscaler )
    , m_upscaleFactor( src.m_upscaleFactor )
    , m_allowLossyConversion( src.m_allowLossyConversion )
    , m_encoderParams( src.m_encoderParams )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionSettings::~CVideoConversionSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionSettings&
CVideoConversionSettings::operator=( const CVideoConversionSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_codec = src.m_codec;
        m_maxWidth = src.m_maxWidth;
        m_maxHeight = src.m_maxHeight;
        m_maxFps = src.m_maxFps;
        m_defaultFps = src.m_defaultFps;
        m_quality = src.m_quality;
        m_videoBitrate = src.m_videoBitrate;
        m_audioBitrate = src.m_audioBitrate;
        m_speed = src.m_speed;
        m_threads = src.m_threads;
        m_keyFrameInterval = src.m_keyFrameInterval;
        m_upscaler = src.m_upscaler;
        m_upscaleFactor = src.m_upscaleFactor;
        m_allowLossyConversion = src.m_allowLossyConversion;
        m_encoderParams = src.m_encoderParams;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CVideoConversionSettings::GetCodec( void ) const
{GUCEF_TRACE;

    return m_codec;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetMaxWidth( UInt32 maxWidth )
{GUCEF_TRACE;

    m_maxWidth = maxWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetMaxWidth( void ) const
{GUCEF_TRACE;

    return m_maxWidth;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetMaxHeight( UInt32 maxHeight )
{GUCEF_TRACE;

    m_maxHeight = maxHeight;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetMaxHeight( void ) const
{GUCEF_TRACE;

    return m_maxHeight;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetMaxFps( Float64 maxFps )
{GUCEF_TRACE;

    m_maxFps = maxFps;
}

/*-------------------------------------------------------------------------*/

Float64
CVideoConversionSettings::GetMaxFps( void ) const
{GUCEF_TRACE;

    return m_maxFps;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetDefaultFps( UInt32 defaultFps )
{GUCEF_TRACE;

    m_defaultFps = 0 == defaultFps ? 24 : defaultFps;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetDefaultFps( void ) const
{GUCEF_TRACE;

    return m_defaultFps;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetQuality( Float64 quality )
{GUCEF_TRACE;

    m_quality = quality;
}

/*-------------------------------------------------------------------------*/

Float64
CVideoConversionSettings::GetQuality( void ) const
{GUCEF_TRACE;

    return m_quality;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetVideoBitrate( UInt32 videoBitrate )
{GUCEF_TRACE;

    m_videoBitrate = videoBitrate;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetVideoBitrate( void ) const
{GUCEF_TRACE;

    return m_videoBitrate;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetAudioBitrate( UInt32 audioBitrate )
{GUCEF_TRACE;

    m_audioBitrate = audioBitrate;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetAudioBitrate( void ) const
{GUCEF_TRACE;

    return m_audioBitrate;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetSpeed( Int32 speed )
{GUCEF_TRACE;

    m_speed = speed;
}

/*-------------------------------------------------------------------------*/

Int32
CVideoConversionSettings::GetSpeed( void ) const
{GUCEF_TRACE;

    return m_speed;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetThreads( UInt32 threads )
{GUCEF_TRACE;

    m_threads = threads;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetThreads( void ) const
{GUCEF_TRACE;

    return m_threads;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetKeyFrameInterval( UInt32 keyFrameInterval )
{GUCEF_TRACE;

    m_keyFrameInterval = keyFrameInterval;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetKeyFrameInterval( void ) const
{GUCEF_TRACE;

    return m_keyFrameInterval;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetUpscaler( const CORE::CString& upscaler )
{GUCEF_TRACE;

    m_upscaler = upscaler;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CVideoConversionSettings::GetUpscaler( void ) const
{GUCEF_TRACE;

    return m_upscaler;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetUpscaleFactor( UInt32 upscaleFactor )
{GUCEF_TRACE;

    m_upscaleFactor = 0 == upscaleFactor ? 1 : upscaleFactor;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionSettings::GetUpscaleFactor( void ) const
{GUCEF_TRACE;

    return m_upscaleFactor;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::SetAllowLossyConversion( bool allowLossyConversion )
{GUCEF_TRACE;

    m_allowLossyConversion = allowLossyConversion;
}

/*-------------------------------------------------------------------------*/

bool
CVideoConversionSettings::GetAllowLossyConversion( void ) const
{GUCEF_TRACE;

    return m_allowLossyConversion;
}

/*-------------------------------------------------------------------------*/

CORE::CValueList&
CVideoConversionSettings::GetEncoderParams( void )
{GUCEF_TRACE;

    return m_encoderParams;
}

/*-------------------------------------------------------------------------*/

const CORE::CValueList&
CVideoConversionSettings::GetEncoderParams( void ) const
{GUCEF_TRACE;

    return m_encoderParams;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionSettings::BuildCodecOptions( CORE::CValueList& options ) const
{GUCEF_TRACE;

    options = m_encoderParams;
    options.SetAllowDuplicates( false );
    options.SetAllowMultipleValues( false );
    if ( m_threads > 0 )
        options.Set( "threads", CORE::ToString( m_threads ) );
    if ( !m_codec.IsNULLOrEmpty() )
        options.Set( "codec", m_codec );
    if ( m_quality >= 0.0 )
    {
        Float64 clamped = m_quality;
        if ( clamped > 1.0 )
            clamped = 1.0;
        options.Set( "quality", CORE::ToString( (Int32) ( clamped * 100.0 + 0.5 ) ) );
    }
    if ( m_videoBitrate > 0 )
        options.Set( "videoBitrate", CORE::ToString( m_videoBitrate ) );
    if ( m_audioBitrate > 0 )
        options.Set( "audioBitrate", CORE::ToString( m_audioBitrate ) );
    if ( m_speed >= 0 )
        options.Set( "speed", CORE::ToString( (UInt32) m_speed ) );
    if ( m_keyFrameInterval > 0 )
        options.Set( "keyFrameInterval", CORE::ToString( m_keyFrameInterval ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
