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

#ifndef GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H
#define GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VIDEO_IVIDEOSOURCE_H
#include "gucefVIDEO_IVideoSource.h"
#define GUCEF_VIDEO_IVIDEOSOURCE_H
#endif /* GUCEF_VIDEO_IVIDEOSOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace IMAGE { class CImage; }

namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Exposes the frames of a GUCEF::IMAGE::CImage (still picture or animated flipbook) as an IVideoSource.
 *
 *  Shares the source frame pixel maps via smart pointers so the caller need not keep the CImage alive.
 *  Uniform frame durations map to their exact rational frame rate; variable durations are expanded by
 *  holding frames on a GCD tick grid capped at maxFps (or 60 fps when maxFps is 0).
 */
class GUCEF_VIDEO_PUBLIC_CPP CImageVideoSource : public IVideoSource
{
    public:

    /**
     *  Builds a video source from an image.
     *  @param image       source still image or animation
     *  @param defaultFps  frame rate used when a frame has duration 0 ms (defaults to 24)
     *  @param maxFps      upper bound on the derived frame rate; 0 uses a default cap of 60 fps for variable timing
     */
    CImageVideoSource( const IMAGE::CImage& image ,
                       UInt32 defaultFps = 24     ,
                       Float64 maxFps = 0.0       );

    virtual ~CImageVideoSource() GUCEF_VIRTUAL_OVERRIDE;

    /** True if any source frame contains an alpha channel with at least one pixel having alpha < 255 */
    bool HasNonOpaqueAlpha( void ) const;

    virtual const CVideoFormat& GetFormat( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetAudioTrackCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetAudioTrackFormat( UInt32 track, AUDIO::CAudioFormat& format ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DecodeNextFrame( CVideoFrame& frame, IVideoAudioSink* audioSink ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsEndOfStream( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasFailed( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 GetPositionInFrames( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsSeekable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SeekToFrame( UInt64 frame ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    static UInt32 ComputeGcd( UInt32 a, UInt32 b );

    CImageVideoSource( const CImageVideoSource& src );              /**< not implemented */
    CImageVideoSource& operator=( const CImageVideoSource& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPixelMapVector;
    typedef GUCEF::vector< UInt32 > TFrameIndexVector;

    TPixelMapVector m_sourceFrames;
    TFrameIndexVector m_frameSchedule;
    CVideoFormat m_format;
    UInt64 m_position;
    bool m_isAtEnd;
    bool m_hasFailed;
    bool m_hasNonOpaqueAlpha;
    UInt32 m_cachedSourceIndex;
    bool m_hasCachedFrame;
    IMAGE::TPixelMapPtr m_cachedRgba;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H ? */
