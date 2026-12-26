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

#include "gucefVIDEO_CVideoConversionResult.h"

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

CVideoConversionResult::CVideoConversionResult( void )
    : m_success( false )
    , m_problem()
    , m_width( 0 )
    , m_height( 0 )
    , m_framesWritten( 0 )
    , m_framesPerSecond( 0.0 )
    , m_audioTracks( 0 )
    , m_durationInMs( 0 )
    , m_notes()
    , m_hasLoss( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionResult::CVideoConversionResult( const CVideoConversionResult& src )
    : m_success( src.m_success )
    , m_problem( src.m_problem )
    , m_width( src.m_width )
    , m_height( src.m_height )
    , m_framesWritten( src.m_framesWritten )
    , m_framesPerSecond( src.m_framesPerSecond )
    , m_audioTracks( src.m_audioTracks )
    , m_durationInMs( src.m_durationInMs )
    , m_notes( src.m_notes )
    , m_hasLoss( src.m_hasLoss )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionResult::~CVideoConversionResult()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConversionResult&
CVideoConversionResult::operator=( const CVideoConversionResult& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_success = src.m_success;
        m_problem = src.m_problem;
        m_width = src.m_width;
        m_height = src.m_height;
        m_framesWritten = src.m_framesWritten;
        m_framesPerSecond = src.m_framesPerSecond;
        m_audioTracks = src.m_audioTracks;
        m_durationInMs = src.m_durationInMs;
        m_notes = src.m_notes;
        m_hasLoss = src.m_hasLoss;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::Clear( void )
{GUCEF_TRACE;

    m_success = false;
    m_problem.Clear();
    m_width = 0;
    m_height = 0;
    m_framesWritten = 0;
    m_framesPerSecond = 0.0;
    m_audioTracks = 0;
    m_durationInMs = 0;
    m_notes.clear();
    m_hasLoss = false;
}

/*-------------------------------------------------------------------------*/

bool
CVideoConversionResult::IsSuccess( void ) const
{GUCEF_TRACE;

    return m_success;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CVideoConversionResult::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionResult::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionResult::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

UInt64
CVideoConversionResult::GetFramesWritten( void ) const
{GUCEF_TRACE;

    return m_framesWritten;
}

/*-------------------------------------------------------------------------*/

Float64
CVideoConversionResult::GetFramesPerSecond( void ) const
{GUCEF_TRACE;

    return m_framesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt32
CVideoConversionResult::GetAudioTracks( void ) const
{GUCEF_TRACE;

    return m_audioTracks;
}

/*-------------------------------------------------------------------------*/

UInt64
CVideoConversionResult::GetDurationInMs( void ) const
{GUCEF_TRACE;

    return m_durationInMs;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CVideoConversionResult::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

bool
CVideoConversionResult::HasLoss( void ) const
{GUCEF_TRACE;

    return m_hasLoss;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetSuccess( void )
{GUCEF_TRACE;

    m_success = true;
    m_problem.Clear();
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetFailed( const CORE::CString& problem )
{GUCEF_TRACE;

    m_success = false;
    m_problem = problem;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetWidth( UInt32 width )
{GUCEF_TRACE;

    m_width = width;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetHeight( UInt32 height )
{GUCEF_TRACE;

    m_height = height;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetFramesWritten( UInt64 framesWritten )
{GUCEF_TRACE;

    m_framesWritten = framesWritten;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetFramesPerSecond( Float64 framesPerSecond )
{GUCEF_TRACE;

    m_framesPerSecond = framesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetAudioTracks( UInt32 audioTracks )
{GUCEF_TRACE;

    m_audioTracks = audioTracks;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::SetDurationInMs( UInt64 durationInMs )
{GUCEF_TRACE;

    m_durationInMs = durationInMs;
}

/*-------------------------------------------------------------------------*/

void
CVideoConversionResult::AddNote( const CORE::CString& note, bool lossy )
{GUCEF_TRACE;

    m_notes.push_back( note );
    if ( lossy )
        m_hasLoss = true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
