/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackDeltaStatistics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackDeltaStatistics::CGupPackDeltaStatistics( void )
    : m_filesAdded( 0 )
    , m_filesDeleted( 0 )
    , m_filesChanged( 0 )
    , m_filesAttributesOnly( 0 )
    , m_filesUnchanged( 0 )
    , m_directoriesAdded( 0 )
    , m_directoriesDeleted( 0 )
    , m_blocksNew( 0 )
    , m_blocksReused( 0 )
    , m_blockRefsNew( 0 )
    , m_bytesNewStored( 0 )
    , m_bytesNewPlain( 0 )
    , m_bytesReusedStored( 0 )
    , m_bytesReusedPlain( 0 )
    , m_bytesResultPlain( 0 )
    , m_bytesChangedPlain( 0 )
    , m_bytesBasePlain( 0 )
    , m_filesComparedByBlocks( 0 )
    , m_filesComparedByContent( 0 )
    , m_bytesRead( 0 )
    , m_deltaFileSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaStatistics::CGupPackDeltaStatistics( const CGupPackDeltaStatistics& src )
    : m_filesAdded( src.m_filesAdded )
    , m_filesDeleted( src.m_filesDeleted )
    , m_filesChanged( src.m_filesChanged )
    , m_filesAttributesOnly( src.m_filesAttributesOnly )
    , m_filesUnchanged( src.m_filesUnchanged )
    , m_directoriesAdded( src.m_directoriesAdded )
    , m_directoriesDeleted( src.m_directoriesDeleted )
    , m_blocksNew( src.m_blocksNew )
    , m_blocksReused( src.m_blocksReused )
    , m_blockRefsNew( src.m_blockRefsNew )
    , m_bytesNewStored( src.m_bytesNewStored )
    , m_bytesNewPlain( src.m_bytesNewPlain )
    , m_bytesReusedStored( src.m_bytesReusedStored )
    , m_bytesReusedPlain( src.m_bytesReusedPlain )
    , m_bytesResultPlain( src.m_bytesResultPlain )
    , m_bytesChangedPlain( src.m_bytesChangedPlain )
    , m_bytesBasePlain( src.m_bytesBasePlain )
    , m_filesComparedByBlocks( src.m_filesComparedByBlocks )
    , m_filesComparedByContent( src.m_filesComparedByContent )
    , m_bytesRead( src.m_bytesRead )
    , m_deltaFileSize( src.m_deltaFileSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaStatistics&
CGupPackDeltaStatistics::operator=( const CGupPackDeltaStatistics& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_filesAdded = src.m_filesAdded;
        m_filesDeleted = src.m_filesDeleted;
        m_filesChanged = src.m_filesChanged;
        m_filesAttributesOnly = src.m_filesAttributesOnly;
        m_filesUnchanged = src.m_filesUnchanged;
        m_directoriesAdded = src.m_directoriesAdded;
        m_directoriesDeleted = src.m_directoriesDeleted;
        m_blocksNew = src.m_blocksNew;
        m_blocksReused = src.m_blocksReused;
        m_blockRefsNew = src.m_blockRefsNew;
        m_bytesNewStored = src.m_bytesNewStored;
        m_bytesNewPlain = src.m_bytesNewPlain;
        m_bytesReusedStored = src.m_bytesReusedStored;
        m_bytesReusedPlain = src.m_bytesReusedPlain;
        m_bytesResultPlain = src.m_bytesResultPlain;
        m_bytesChangedPlain = src.m_bytesChangedPlain;
        m_bytesBasePlain = src.m_bytesBasePlain;
        m_filesComparedByBlocks = src.m_filesComparedByBlocks;
        m_filesComparedByContent = src.m_filesComparedByContent;
        m_bytesRead = src.m_bytesRead;
        m_deltaFileSize = src.m_deltaFileSize;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaStatistics::~CGupPackDeltaStatistics()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesAdded( void ) const
{GUCEF_TRACE;

    return m_filesAdded;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesAdded( UInt32 value )
{GUCEF_TRACE;

    m_filesAdded = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesDeleted( void ) const
{GUCEF_TRACE;

    return m_filesDeleted;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesDeleted( UInt32 value )
{GUCEF_TRACE;

    m_filesDeleted = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesChanged( void ) const
{GUCEF_TRACE;

    return m_filesChanged;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesChanged( UInt32 value )
{GUCEF_TRACE;

    m_filesChanged = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesAttributesOnly( void ) const
{GUCEF_TRACE;

    return m_filesAttributesOnly;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesAttributesOnly( UInt32 value )
{GUCEF_TRACE;

    m_filesAttributesOnly = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesUnchanged( void ) const
{GUCEF_TRACE;

    return m_filesUnchanged;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesUnchanged( UInt32 value )
{GUCEF_TRACE;

    m_filesUnchanged = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetDirectoriesAdded( void ) const
{GUCEF_TRACE;

    return m_directoriesAdded;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetDirectoriesAdded( UInt32 value )
{GUCEF_TRACE;

    m_directoriesAdded = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetDirectoriesDeleted( void ) const
{GUCEF_TRACE;

    return m_directoriesDeleted;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetDirectoriesDeleted( UInt32 value )
{GUCEF_TRACE;

    m_directoriesDeleted = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetBlocksNew( void ) const
{GUCEF_TRACE;

    return m_blocksNew;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBlocksNew( UInt32 value )
{GUCEF_TRACE;

    m_blocksNew = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetBlocksReused( void ) const
{GUCEF_TRACE;

    return m_blocksReused;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBlocksReused( UInt32 value )
{GUCEF_TRACE;

    m_blocksReused = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetBlockRefsNew( void ) const
{GUCEF_TRACE;

    return m_blockRefsNew;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBlockRefsNew( UInt32 value )
{GUCEF_TRACE;

    m_blockRefsNew = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesNewStored( void ) const
{GUCEF_TRACE;

    return m_bytesNewStored;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesNewStored( UInt64 value )
{GUCEF_TRACE;

    m_bytesNewStored = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesNewPlain( void ) const
{GUCEF_TRACE;

    return m_bytesNewPlain;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesNewPlain( UInt64 value )
{GUCEF_TRACE;

    m_bytesNewPlain = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesReusedStored( void ) const
{GUCEF_TRACE;

    return m_bytesReusedStored;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesReusedStored( UInt64 value )
{GUCEF_TRACE;

    m_bytesReusedStored = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesReusedPlain( void ) const
{GUCEF_TRACE;

    return m_bytesReusedPlain;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesReusedPlain( UInt64 value )
{GUCEF_TRACE;

    m_bytesReusedPlain = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesResultPlain( void ) const
{GUCEF_TRACE;

    return m_bytesResultPlain;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesResultPlain( UInt64 value )
{GUCEF_TRACE;

    m_bytesResultPlain = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesChangedPlain( void ) const
{GUCEF_TRACE;

    return m_bytesChangedPlain;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesChangedPlain( UInt64 value )
{GUCEF_TRACE;

    m_bytesChangedPlain = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesBasePlain( void ) const
{GUCEF_TRACE;

    return m_bytesBasePlain;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesBasePlain( UInt64 value )
{GUCEF_TRACE;

    m_bytesBasePlain = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesComparedByBlocks( void ) const
{GUCEF_TRACE;

    return m_filesComparedByBlocks;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesComparedByBlocks( UInt32 value )
{GUCEF_TRACE;

    m_filesComparedByBlocks = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaStatistics::GetFilesComparedByContent( void ) const
{GUCEF_TRACE;

    return m_filesComparedByContent;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetFilesComparedByContent( UInt32 value )
{GUCEF_TRACE;

    m_filesComparedByContent = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetBytesRead( void ) const
{GUCEF_TRACE;

    return m_bytesRead;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetBytesRead( UInt64 value )
{GUCEF_TRACE;

    m_bytesRead = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaStatistics::GetDeltaFileSize( void ) const
{GUCEF_TRACE;

    return m_deltaFileSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaStatistics::SetDeltaFileSize( UInt64 value )
{GUCEF_TRACE;

    m_deltaFileSize = value;
}

/*-------------------------------------------------------------------------*/

double
CGupPackDeltaStatistics::GetReuseRatio( void ) const
{GUCEF_TRACE;

    const double total = (double) m_bytesNewPlain + (double) m_bytesReusedPlain;
    return total > 0.0 ? (double) m_bytesReusedPlain / total : 0.0;
}

/*-------------------------------------------------------------------------*/

double
CGupPackDeltaStatistics::GetSavingsRatio( void ) const
{GUCEF_TRACE;

    if ( m_bytesResultPlain == 0 )
        return 0.0;
    const double ratio = 1.0 - (double) m_deltaFileSize / (double) m_bytesResultPlain;
    return ratio < 0.0 ? 0.0 : ratio;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaStatistics::Describe( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    text += "files: " + CORE::UInt32ToString( m_filesAdded ) + " added, " + CORE::UInt32ToString( m_filesDeleted ) + " deleted, " +
            CORE::UInt32ToString( m_filesChanged ) + " changed, " + CORE::UInt32ToString( m_filesAttributesOnly ) + " attributes only, " +
            CORE::UInt32ToString( m_filesUnchanged ) + " unchanged\n";
    text += "directories: " + CORE::UInt32ToString( m_directoriesAdded ) + " added, " + CORE::UInt32ToString( m_directoriesDeleted ) + " deleted\n";
    text += "blocks carried by the delta: " + CORE::UInt32ToString( m_blocksNew ) + " (" + CORE::UInt64ToString( m_bytesNewStored ) + " stored bytes, " + CORE::UInt64ToString( m_bytesNewPlain ) + " plain bytes)\n";
    text += "blocks reused from the base: " + CORE::UInt32ToString( m_blocksReused ) + " (" + CORE::UInt64ToString( m_bytesReusedStored ) + " stored bytes, " + CORE::UInt64ToString( m_bytesReusedPlain ) + " plain bytes)\n";
    if ( m_bytesResultPlain > 0 )
        text += "content of the result: " + CORE::UInt64ToString( m_bytesResultPlain ) + " bytes, of the files that change: " + CORE::UInt64ToString( m_bytesChangedPlain ) + " bytes, of the base: " + CORE::UInt64ToString( m_bytesBasePlain ) + " bytes\n";
    else
        text += "content of the files that change: " + CORE::UInt64ToString( m_bytesChangedPlain ) + " bytes in the result, " + CORE::UInt64ToString( m_bytesBasePlain ) + " bytes in the base\n";
    if ( m_filesComparedByBlocks > 0 || m_filesComparedByContent > 0 )
        text += "compared through block tables: " + CORE::UInt32ToString( m_filesComparedByBlocks ) + " files, by content: " + CORE::UInt32ToString( m_filesComparedByContent ) + " files, bytes read: " + CORE::UInt64ToString( m_bytesRead ) + "\n";
    text += "delta pack: " + CORE::UInt64ToString( m_deltaFileSize ) + " bytes, reuse " + CORE::UInt32ToString( (UInt32) ( GetReuseRatio() * 100.0 ) ) + " percent";
    if ( m_bytesResultPlain > 0 )
        text += ", saving " + CORE::UInt32ToString( (UInt32) ( GetSavingsRatio() * 100.0 ) ) + " percent of the result";
    return text;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
