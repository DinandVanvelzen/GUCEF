/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefPATCHER_CReleasePublishProgress.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePublishProgress::SCounters::SCounters( void )
    : phase( PHASE_IDLE )
    , filesTotal( 0 )
    , filesDone( 0 )
    , bytesTotal( 0 )
    , bytesHashed( 0 )
    , blobsWritten( 0 )
    , blobsReused( 0 )
    , blobBytesWritten( 0 )
    , treesWritten( 0 )
    , peakChunkBufferBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress::CReleasePublishProgress( void )
    : m_lock()
    , m_counters()
    , m_cancellationRequested( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress::~CReleasePublishProgress()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::Reset( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_counters = SCounters();
    m_cancellationRequested = false;
}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress::SCounters
CReleasePublishProgress::GetCounters( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_counters;
}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress::TPhase
CReleasePublishProgress::GetPhase( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_counters.phase;
}

/*-------------------------------------------------------------------------*/

const char*
CReleasePublishProgress::PhaseToString( TPhase phase )
{GUCEF_TRACE;

    switch ( phase )
    {
        case PHASE_IDLE:                return "idle";
        case PHASE_SCANNING:            return "scanning";
        case PHASE_HASHING:             return "hashing";
        case PHASE_WRITING_MANIFEST:    return "writing manifest";
        case PHASE_WRITING_POINTER:     return "writing pointer";
        case PHASE_DONE:                return "done";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancellationRequested = true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublishProgress::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancellationRequested;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::SetPhase( TPhase phase )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_counters.phase = phase;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::SetTotals( UInt64 files, UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_counters.filesTotal = files;
    m_counters.bytesTotal = bytes;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::AddFileDone( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_counters.filesDone;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::AddBytesHashed( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_counters.bytesHashed += bytes;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::AddBlobWritten( UInt64 storedBytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_counters.blobsWritten;
    m_counters.blobBytesWritten += storedBytes;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::AddBlobReused( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_counters.blobsReused;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::AddTreeWritten( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_counters.treesWritten;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublishProgress::NoteChunkBuffer( UInt64 bufferBytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( bufferBytes > m_counters.peakChunkBufferBytes )
        m_counters.peakChunkBufferBytes = bufferBytes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
