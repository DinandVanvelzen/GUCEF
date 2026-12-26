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

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H
#define GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  Outcome of a CVideoConverter operation: success flag, error description, output metrics, and conversion notes.
 */
class GUCEF_VIDEO_PUBLIC_CPP CVideoConversionResult
{
    public:

    CVideoConversionResult( void );

    CVideoConversionResult( const CVideoConversionResult& src );

    ~CVideoConversionResult();

    CVideoConversionResult& operator=( const CVideoConversionResult& src );

    void Clear( void );

    bool IsSuccess( void ) const;

    const CORE::CString& GetProblem( void ) const;

    UInt32 GetWidth( void ) const;

    UInt32 GetHeight( void ) const;

    UInt64 GetFramesWritten( void ) const;

    Float64 GetFramesPerSecond( void ) const;

    UInt32 GetAudioTracks( void ) const;

    UInt64 GetDurationInMs( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    bool HasLoss( void ) const;

    void SetSuccess( void );

    void SetFailed( const CORE::CString& problem );

    void SetWidth( UInt32 width );

    void SetHeight( UInt32 height );

    void SetFramesWritten( UInt64 framesWritten );

    void SetFramesPerSecond( Float64 framesPerSecond );

    void SetAudioTracks( UInt32 audioTracks );

    void SetDurationInMs( UInt64 durationInMs );

    void AddNote( const CORE::CString& note, bool lossy );

    private:

    bool m_success;
    CORE::CString m_problem;
    UInt32 m_width;
    UInt32 m_height;
    UInt64 m_framesWritten;
    Float64 m_framesPerSecond;
    UInt32 m_audioTracks;
    UInt64 m_durationInMs;
    CORE::CString::StringVector m_notes;
    bool m_hasLoss;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H ? */
