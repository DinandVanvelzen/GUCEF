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

#ifndef GUCEF_VIDEO_CVIDEOCONVERTER_H
#define GUCEF_VIDEO_CVIDEOCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H
#include "gucefVIDEO_CVideoConversionSettings.h"
#define GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H
#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H
#include "gucefVIDEO_CVideoConversionResult.h"
#define GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H
#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H ? */

#ifndef GUCEF_VIDEO_CVIDEOTRANSCODER_H
#include "gucefVIDEO_CVideoTranscoder.h"
#define GUCEF_VIDEO_CVIDEOTRANSCODER_H
#endif /* GUCEF_VIDEO_CVIDEOTRANSCODER_H ? */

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
 *  Generic media conversion pipeline supporting:
 *   - video -> video transcoding (through loaded CVideoCodecRegistry codecs)
 *   - image / animated flipbook -> video encoding (through CImageVideoSource)
 *   - video -> image / flipbook extraction (through DecodeToImage and CImageConverter::ConvertImage)
 *
 *  The converter holds no state and may be used across threads.
 */
class GUCEF_VIDEO_PUBLIC_CPP CVideoConverter
{
    public:

    CVideoConverter( void );

    CVideoConverter( const CVideoConverter& src );

    ~CVideoConverter();

    CVideoConverter& operator=( const CVideoConverter& src );

    /**
     *  Converts a stream from 'fromType' (video or image extension) to 'toType'
     *  ("<container>", "<container>:<encoding>", or image extension).
     */
    bool Convert( CORE::CIOAccess& input                    ,
                  const CORE::CString& fromType             ,
                  CORE::CIOAccess& output                   ,
                  const CORE::CString& toType               ,
                  const CVideoConversionSettings& settings  ,
                  CVideoConversionResult& result            ,
                  CIVideoTranscodeProgress* progress = GUCEF_NULL ) const;

    /**
     *  Encodes an in-memory GUCEF::IMAGE::CImage (still or animated flipbook) into the target video format.
     */
    bool ConvertFromImage( const IMAGE::CImage& image                ,
                           CORE::CIOAccess& output                   ,
                           const CORE::CString& toType               ,
                           const CVideoConversionSettings& settings  ,
                           CVideoConversionResult& result            ,
                           CIVideoTranscodeProgress* progress = GUCEF_NULL ) const;

    /**
     *  Decodes a video stream into an in-memory RGBA8 GUCEF::IMAGE::CImage with per-frame durations in milliseconds.
     *  'maxFrames' of 0 decodes all frames.
     */
    bool DecodeToImage( CORE::CIOAccess& input         ,
                        const CORE::CString& fromType  ,
                        IMAGE::CImage& outputImage     ,
                        CVideoConversionResult& result ,
                        UInt32 maxFrames = 0           ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VIDEO_CVIDEOCONVERTER_H ? */
