/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "vfspluginGIT_CGitBlockSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitBlockSource::CGitBlockSource( const CGitRepositoryPtr& repository ,
                                  const CORE::CString& blobId         ,
                                  UInt64 size                         ,
                                  const TGitShutdownFlagPtr& shutdown )
    : VFS::CIVfsBlockSource()
    , m_repository( repository )
    , m_blobId( blobId )
    , m_size( size )
    , m_shutdown( shutdown )
    , m_reader( GUCEF_NULL )
    , m_position( 0 )
    , m_startCount( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitBlockSource::~CGitBlockSource()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

UInt32
CGitBlockSource::GetStartCount( void ) const
{GUCEF_TRACE;

    return m_startCount;
}

/*-------------------------------------------------------------------------*/

void
CGitBlockSource::Stop( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_reader;
    m_reader = GUCEF_NULL;
    m_position = 0;
}

/*-------------------------------------------------------------------------*/

bool
CGitBlockSource::Restart( VFS::CVfsCallResult& result )
{GUCEF_TRACE;

    Stop();
    m_reader = m_repository->OpenBlobReader( m_blobId );
    if ( GUCEF_NULL == m_reader )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the content of the file cannot be opened in the repository" );
        return false;
    }
    ++m_startCount;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGitBlockSource::ReadStream( void* buffer, UInt32 length, VFS::CVfsCallResult& result )
{GUCEF_TRACE;

    CGitBlobReader::EStatus status = CGitBlobReader::STATUS_OK;
    const UInt32 got = m_reader->Read( buffer, length, m_shutdown, status );
    if ( CGitBlobReader::STATUS_CANCELLED == status )
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_CANCELLED, "the git archive is unloaded" );
    else
    if ( CGitBlobReader::STATUS_TIMEOUT == status )
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_TIMEOUT, "git delivered no data in time" );
    return got;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CGitBlockSource::FetchRange( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead )
{GUCEF_TRACE;

    bytesRead = 0;
    if ( 0 == length )
        return VFS::CVfsCallResult();
    if ( GUCEF_NULL == buffer )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "no buffer to read into" );
    if ( offset >= m_size )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the read starts at or after the end of the file" );
    if ( !m_shutdown.IsNULL() && 0 != m_shutdown->Load() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_CANCELLED, "the git archive is unloaded" );

    VFS::CVfsCallResult result;
    if ( GUCEF_NULL == m_reader || offset < m_position )
    {
        if ( !Restart( result ) )
            return result;
    }

    // what lies between the end of the previous read and this one is read and dropped
    char skipBuffer[ 16384 ];
    while ( m_position < offset )
    {
        const UInt32 want = (UInt32) ( offset - m_position < sizeof( skipBuffer ) ? offset - m_position : sizeof( skipBuffer ) );
        const UInt32 got = ReadStream( skipBuffer, want, result );
        m_position += got;
        if ( got < want )
        {
            if ( result.IsSuccess() )
                result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the blob ended early: " + m_reader->GetErrorText() );
            Stop();
            return result;
        }
    }

    UInt32 want = length;
    if ( offset + want > m_size )
        want = (UInt32) ( m_size - offset );
    const UInt32 got = ReadStream( buffer, want, result );
    m_position += got;
    bytesRead = got;
    if ( got < want )
    {
        if ( result.IsSuccess() )
            result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the blob ended early: " + m_reader->GetErrorText() );
        Stop();
        return result;
    }
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
