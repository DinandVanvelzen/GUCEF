/*
 *  vfspluginLIBARCHIVE: Generic GUCEF VFS plugin for archives handled by libarchive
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

#include <stdio.h>

#include "archive.h"

#include "vfspluginLIBARCHIVE_CLibArchiveResourceReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace LIBARCHIVE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes that is read from the stream at a time */
static const UInt32 ReadBufferSize = 64 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static la_ssize_t
ReadCallback( struct archive* reader, void* clientData, const void** buffer )
{
    return (la_ssize_t) static_cast< CLibArchiveResourceReader* >( clientData )->ReadNext( buffer );
}

/*-------------------------------------------------------------------------*/

static la_int64_t
SkipCallback( struct archive* reader, void* clientData, la_int64_t request )
{
    return (la_int64_t) static_cast< CLibArchiveResourceReader* >( clientData )->Skip( (Int64) request );
}

/*-------------------------------------------------------------------------*/

static la_int64_t
SeekCallback( struct archive* reader, void* clientData, la_int64_t offset, int whence )
{
    const Int64 position = static_cast< CLibArchiveResourceReader* >( clientData )->Seek( (Int64) offset, (Int32) whence );
    return position < 0 ? (la_int64_t) ARCHIVE_FATAL : (la_int64_t) position;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLibArchiveResourceReader::CLibArchiveResourceReader( void )
    : m_archive( GUCEF_NULL )
    , m_resource()
    , m_window()
    , m_buffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLibArchiveResourceReader::~CLibArchiveResourceReader()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CLibArchiveResourceReader::Open( const VFS::TBasicVfsResourcePtr& resource ,
                                 CORE::CString& failure                    )
{GUCEF_TRACE;

    Close();
    failure.Clear();

    if ( resource.IsNULL() )
    {
        failure = "there is no resource to read the archive from";
        return false;
    }
    m_resource = resource;
    CORE::IOAccessPtr access = m_resource->GetAccess();
    if ( access.IsNULL() || !access->IsValid() || !m_window.Load( access, 0, access->GetSize() ) )
    {
        failure = "the resource to read the archive from cannot be read";
        Close();
        return false;
    }
    m_buffer.resize( ReadBufferSize );

    m_archive = archive_read_new();
    if ( GUCEF_NULL == m_archive )
    {
        failure = "libarchive could not create a reader";
        Close();
        return false;
    }

    // The format is detected from the content, an ISO image whose last bytes are a zip archive is read as that zip (see CLibArchiveArchive)
    archive_read_support_filter_all( m_archive );
    archive_read_support_format_all( m_archive );
    archive_read_set_read_callback( m_archive, &ReadCallback );
    archive_read_set_skip_callback( m_archive, &SkipCallback );
    archive_read_set_seek_callback( m_archive, &SeekCallback );
    archive_read_set_callback_data( m_archive, this );
    if ( ARCHIVE_OK != archive_read_open1( m_archive ) )
    {
        const char* error = archive_error_string( m_archive );
        failure = CORE::CString( "libarchive cannot read the archive: " ) + ( GUCEF_NULL != error ? error : "unknown error" );
        Close();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLibArchiveResourceReader::Close( void )
{GUCEF_TRACE;

    // the reader goes first: it may still read from the stream while it is freed
    if ( GUCEF_NULL != m_archive )
    {
        archive_read_free( m_archive );
        m_archive = GUCEF_NULL;
    }
    m_window.Close();
    m_resource.Unlink();
}

/*-------------------------------------------------------------------------*/

struct archive*
CLibArchiveResourceReader::GetArchive( void ) const
{GUCEF_TRACE;

    return m_archive;
}

/*-------------------------------------------------------------------------*/

Int64
CLibArchiveResourceReader::ReadNext( const void** buffer )
{GUCEF_TRACE;

    *buffer = GUCEF_NULL;
    if ( m_buffer.empty() )
        return 0;

    const UInt32 bytesRead = m_window.Read( &m_buffer[ 0 ], 1, (UInt32) m_buffer.size() );
    *buffer = &m_buffer[ 0 ];
    return (Int64) bytesRead;
}

/*-------------------------------------------------------------------------*/

Int64
CLibArchiveResourceReader::Skip( Int64 request )
{GUCEF_TRACE;

    // a skip of nothing, or past the end, makes libarchive read instead
    const UInt64 position = m_window.Tell();
    const UInt64 size = m_window.GetSize();
    if ( request <= 0 || position >= size )
        return 0;

    const UInt64 left = size - position;
    const Int64 skipped = (UInt64) request > left ? (Int64) left : request;
    if ( 0 != m_window.Seek( skipped, SEEK_CUR ) )
        return 0;
    return skipped;
}

/*-------------------------------------------------------------------------*/

Int64
CLibArchiveResourceReader::Seek( Int64 offset, Int32 whence )
{GUCEF_TRACE;

    if ( 0 != m_window.Seek( offset, whence ) )
        return -1;
    return (Int64) m_window.Tell();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LIBARCHIVE */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
