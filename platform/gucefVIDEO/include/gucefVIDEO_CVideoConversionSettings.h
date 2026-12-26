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

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H
#define GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_VIDEO_MACROS_H
#include "gucefVIDEO_macros.h"
#define GUCEF_VIDEO_MACROS_H
#endif /* GUCEF_VIDEO_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Parameters for CVideoConverter covering sizing, frame rate, encoder options, upscaling, and loss policy.
 */
class GUCEF_VIDEO_PUBLIC_CPP CVideoConversionSettings
{
    public:

    CVideoConversionSettings( void );

    CVideoConversionSettings( const CVideoConversionSettings& src );

    ~CVideoConversionSettings();

    CVideoConversionSettings& operator=( const CVideoConversionSettings& src );

    void SetCodec( const CORE::CString& codec );
    const CORE::CString& GetCodec( void ) const;

    void SetMaxWidth( UInt32 maxWidth );
    UInt32 GetMaxWidth( void ) const;

    void SetMaxHeight( UInt32 maxHeight );
    UInt32 GetMaxHeight( void ) const;

    void SetMaxFps( Float64 maxFps );
    Float64 GetMaxFps( void ) const;

    void SetDefaultFps( UInt32 defaultFps );
    UInt32 GetDefaultFps( void ) const;

    /** Quality in [0.0, 1.0]; negative values leave the codec default unchanged */
    void SetQuality( Float64 quality );
    Float64 GetQuality( void ) const;

    /** Target video bitrate in bits per second; 0 leaves the codec default unchanged */
    void SetVideoBitrate( UInt32 videoBitrate );
    UInt32 GetVideoBitrate( void ) const;

    /** Target audio bitrate in bits per second; 0 leaves the codec default unchanged */
    void SetAudioBitrate( UInt32 audioBitrate );
    UInt32 GetAudioBitrate( void ) const;

    /** Encoder speed preset 0..10; negative values leave the codec default unchanged */
    void SetSpeed( Int32 speed );
    Int32 GetSpeed( void ) const;

    /** Encoder thread count; 0 leaves the codec default unchanged */
    void SetThreads( UInt32 threads );
    UInt32 GetThreads( void ) const;

    /** Key-frame interval in frames; 0 leaves the codec default unchanged */
    void SetKeyFrameInterval( UInt32 keyFrameInterval );
    UInt32 GetKeyFrameInterval( void ) const;

    void SetUpscaler( const CORE::CString& upscaler );
    const CORE::CString& GetUpscaler( void ) const;

    void SetUpscaleFactor( UInt32 upscaleFactor );
    UInt32 GetUpscaleFactor( void ) const;

    /** Whether lossy conversions (such as dropping alpha for an opaque video codec) are permitted */
    void SetAllowLossyConversion( bool allowLossyConversion );
    bool GetAllowLossyConversion( void ) const;

    CORE::CValueList& GetEncoderParams( void );
    const CORE::CValueList& GetEncoderParams( void ) const;

    /** Populates codec OpenSink() options from m_encoderParams and all explicitly set structured fields */
    void BuildCodecOptions( CORE::CValueList& options ) const;

    private:

    CORE::CString m_codec;
    UInt32 m_maxWidth;
    UInt32 m_maxHeight;
    Float64 m_maxFps;
    UInt32 m_defaultFps;
    Float64 m_quality;
    UInt32 m_videoBitrate;
    UInt32 m_audioBitrate;
    Int32 m_speed;
    UInt32 m_threads;
    UInt32 m_keyFrameInterval;
    CORE::CString m_upscaler;
    UInt32 m_upscaleFactor;
    bool m_allowLossyConversion;
    CORE::CValueList m_encoderParams;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H ? */
