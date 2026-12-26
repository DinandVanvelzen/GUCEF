/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_DRN_CDRNBULKPARTIALFILE_H
#include "gucefDRN_CDRNBulkPartialFile.h"
#define GUCEF_DRN_CDRNBULKPARTIALFILE_H
#endif /* GUCEF_DRN_CDRNBULKPARTIALFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

const UInt32 CDRNBulkPartialFile::RecordSize;
const UInt32 CDRNBulkPartialFile::RecordInterval;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CDRNBulkPartialFile::GetPartPath( const CORE::CString& targetPath )
{GUCEF_TRACE;

    return targetPath + ".drnbulkpart";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNBulkPartialFile::GetRecordPath( const CORE::CString& targetPath )
{GUCEF_TRACE;

    return targetPath + ".drnbulkrecord";
}

/*-------------------------------------------------------------------------*/

CDRNBulkPartialFile::CDRNBulkPartialFile( void )
    : m_targetPath()
    , m_partPath()
    , m_recordPath()
    , m_part()
    , m_record()
    , m_size( 0 )
    , m_kept( 0 )
{GUCEF_TRACE;

    memset( m_sha256, 0, sizeof( m_sha256 ) );
}

/*-------------------------------------------------------------------------*/

CDRNBulkPartialFile::~CDRNBulkPartialFile()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkPartialFile::EncodeRecord( UInt64 prefix, UInt8* record ) const
{GUCEF_TRACE;

    static const UInt8 header[ 5 ] = { 'D', 'R', 'B', 'K', 1 };
    UInt32 offset = sizeof( header );
    memcpy( record, header, sizeof( header ) );
    for ( UInt32 i=0; i<8; ++i )
        record[ offset++ ] = (UInt8) ( m_size >> ( 8*i ) );
    memcpy( record + offset, m_sha256, sizeof( m_sha256 ) );
    offset += sizeof( m_sha256 );
    for ( UInt32 i=0; i<8; ++i )
        record[ offset++ ] = (UInt8) ( prefix >> ( 8*i ) );
    CORE::CSha256 sha;
    sha.Update( record, offset );
    sha.Final( record + offset );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkPartialFile::ReadRecord( void ) const
{GUCEF_TRACE;

    if ( !CORE::FileExists( m_recordPath ) )
        return 0;
    CORE::CFileAccess file( m_recordPath, "rb" );
    UInt8 record[ RecordSize ];
    if ( !file.Opened() || RecordSize != file.Read( record, 1, RecordSize ) )
        return 0;

    const UInt32 prefixOffset = RecordSize - CORE::CSha256::DigestSize - 8;
    UInt64 prefix = 0;
    for ( UInt32 i=0; i<8; ++i )
        prefix |= (UInt64) record[ prefixOffset+i ] << ( 8*i );

    // a record of this content reads exactly as one that is made of it
    UInt8 expected[ RecordSize ];
    EncodeRecord( prefix, expected );
    if ( 0 != memcmp( expected, record, RecordSize ) || prefix > m_size )
        return 0;
    return prefix;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::WriteRecord( UInt64 prefix )
{GUCEF_TRACE;

    UInt8 record[ RecordSize ];
    EncodeRecord( prefix, record );
    if ( 0 != m_record.Setpos( 0 ) || RecordSize != m_record.Write( record, 1, RecordSize ) )
        return false;
    m_record.Flush();
    m_kept = prefix;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkPartialFile::PeekResumeOffset( const CORE::CString& targetPath, UInt64 size, const UInt8* sha256 )
{GUCEF_TRACE;

    CDRNBulkPartialFile partial;
    partial.m_partPath = GetPartPath( targetPath );
    partial.m_recordPath = GetRecordPath( targetPath );
    partial.m_size = size;
    memcpy( partial.m_sha256, sha256, sizeof( partial.m_sha256 ) );
    if ( CORE::IsSymbolicLink( partial.m_partPath ) || CORE::IsSymbolicLink( partial.m_recordPath ) )
        return 0;
    const UInt64 recorded = partial.ReadRecord();
    if ( 0 == recorded || !CORE::FileExists( partial.m_partPath ) || !partial.m_part.Open( partial.m_partPath, "rb" ) )
        return 0;
    const UInt64 partSize = partial.m_part.GetSize();
    return partSize >= recorded && partSize <= size ? recorded : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::Open( const CORE::CString& targetPath, UInt64 size, const UInt8* sha256, UInt64& resumeOffset )
{GUCEF_TRACE;

    Close();
    resumeOffset = 0;
    m_targetPath = targetPath;
    m_partPath = GetPartPath( targetPath );
    m_recordPath = GetRecordPath( targetPath );
    m_size = size;
    m_kept = 0;
    memcpy( m_sha256, sha256, sizeof( m_sha256 ) );

    if ( targetPath.IsNULLOrEmpty() || CORE::DirExists( targetPath ) )
        return false;

    // a link that somebody put at these names would lead the bytes elsewhere
    if ( CORE::IsSymbolicLink( m_partPath ) )
        CORE::DeleteLink( m_partPath );
    if ( CORE::IsSymbolicLink( m_recordPath ) )
        CORE::DeleteLink( m_recordPath );

    UInt64 recorded = ReadRecord();
    if ( recorded > 0 && CORE::FileExists( m_partPath ) && m_part.Open( m_partPath, "r+b" ) )
    {
        const UInt64 partSize = m_part.GetSize();
        if ( partSize >= recorded && partSize <= size )
            resumeOffset = recorded;
        else
            m_part.Close();
    }
    if ( !m_part.Opened() )
    {
        // the record goes first: it must not count bytes of a part file that was emptied
        if ( CORE::FileExists( m_recordPath ) )
            CORE::DeleteFile( m_recordPath );
        if ( !m_part.Open( m_partPath, "w+b" ) )
            return false;
    }

    const bool hasRecord = CORE::FileExists( m_recordPath );
    if ( !m_record.Open( m_recordPath, hasRecord ? "r+b" : "w+b" ) || !WriteRecord( resumeOffset ) )
    {
        Close();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::IsOpen( void ) const
{GUCEF_TRACE;

    return m_part.Opened();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::Write( UInt64 offset, const void* data, UInt32 size )
{GUCEF_TRACE;

    return m_part.Opened() && 0 == m_part.Setpos( offset ) && size == m_part.Write( data, 1, size );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::Keep( UInt64 prefix )
{GUCEF_TRACE;

    if ( !m_part.Opened() )
        return false;
    // a write that was only buffered can still fail, on a full disk: the file is then shorter than what was written
    m_part.Flush();
    if ( m_part.GetSize() < prefix )
        return false;
    return WriteRecord( prefix );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkPartialFile::GetKept( void ) const
{GUCEF_TRACE;

    return m_kept;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkPartialFile::Close( void )
{GUCEF_TRACE;

    m_part.Close();
    m_record.Close();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkPartialFile::Publish( void )
{GUCEF_TRACE;

    Close();
    if ( !CORE::MoveFileAtomically( m_partPath, m_targetPath, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkPartialFile: Cannot move the received file into place at \"" << m_targetPath << "\"" );
        return false;
    }
    if ( CORE::FileExists( m_recordPath ) )
        CORE::DeleteFile( m_recordPath );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkPartialFile::Discard( void )
{GUCEF_TRACE;

    Close();
    if ( CORE::FileExists( m_recordPath ) )
        CORE::DeleteFile( m_recordPath );
    if ( CORE::FileExists( m_partPath ) )
        CORE::DeleteFile( m_partPath );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBulkPartialFile::GetPartPath( void ) const
{GUCEF_TRACE;

    return m_partPath;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
