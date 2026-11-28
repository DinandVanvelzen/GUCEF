/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSDIGEST_H
#include "gucefVFS_CVfsDigest.h"
#define GUCEF_VFS_CVFSDIGEST_H
#endif /* GUCEF_VFS_CVFSDIGEST_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#include "vfspluginPATCHER_CPatcherViewUriReader.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H
#include "vfspluginPATCHER_CPatcherViewBackend.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H ? */

#include "vfspluginPATCHER_CPatcherViewBlockSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewBlockSource::CPatcherViewBlockSource( const CPatcherViewBackendPtr& backend              ,
                                                  const CORE::CString& path                          ,
                                                  const CORE::CString& revision                      ,
                                                  UInt64 size                                        ,
                                                  TMode mode                                         ,
                                                  const CPatcherViewBlobStore::SRequest& blob        ,
                                                  const CPatcherViewBlobStore::TContentPtr& memory   )
    : VFS::CIVfsBlockSource()
    , m_backend( backend )
    , m_path( path )
    , m_revision( revision )
    , m_size( size )
    , m_mode( mode )
    , m_blob( blob )
    , m_content( memory )
    , m_hash()
    , m_hashedBytes( 0 )
    , m_hashing( MODE_RANGE == mode && blob.verify )
    , m_corrupt( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBlockSource::~CPatcherViewBlockSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBlockSource::TMode
CPatcherViewBlockSource::GetMode( void ) const
{GUCEF_TRACE;

    return m_mode;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBlockSource::FetchRange( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead )
{GUCEF_TRACE;

    bytesRead = 0;
    if ( 0 == length )
        return VFS::CVfsCallResult();
    if ( GUCEF_NULL == buffer )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "no buffer to read into" );
    if ( m_backend.IsNULL() || m_backend->IsShutdown() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the release view is unloaded" );
    if ( m_corrupt )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "\"" + m_path + "\": the content does not have the SHA-256 of the manifest" );

    // the file has to be what it was when the source was made: a refresh may have switched to a release in which it changed
    if ( !m_backend->IsCurrent( m_path, m_revision ) )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "\"" + m_path + "\" changed: the release the view serves now has another version of it or none" );

    if ( offset >= m_size )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the range starts past the end of \"" + m_path + "\"" );
    if ( (UInt64) length > m_size - offset )
        length = (UInt32) ( m_size - offset );

    if ( MODE_RANGE == m_mode )
        return FetchFromBlob( offset, length, buffer, bytesRead );
    return FetchFromContent( offset, length, buffer, bytesRead );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBlockSource::FetchFromContent( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead )
{GUCEF_TRACE;

    if ( m_content.IsNULL() )
    {
        VFS::CVfsCallResult acquired = m_backend->GetBlobStore().Acquire( m_blob, m_content );
        if ( !acquired.IsSuccess() )
        {
            if ( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT == acquired.result )
                m_corrupt = true;
            return acquired;
        }
    }
    if ( (UInt64) m_content->GetDataSize() != m_size )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "\"" + m_path + "\": the content held does not have the size of the file" );

    ::memcpy( buffer, m_content->GetConstBufferPtr( (UInt32) offset ), length );
    bytesRead = length;
    m_backend->NoteBytesServed( length );
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBlockSource::FetchFromBlob( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead )
{GUCEF_TRACE;

    UInt32 got = 0;
    VFS::CVfsCallResult read = CPatcherViewUriReader::ReadRange( m_blob.uri, offset, length, buffer, got );
    m_backend->NoteRangeFetched( got );
    if ( !read.IsSuccess() )
        return VFS::CVfsCallResult( read.result, "the blob of \"" + m_path + "\" cannot be read: " + read.message );
    if ( got < length )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the blob of \"" + m_path + "\" ends at " + CORE::ToString( offset + got ) +
                                    ", the manifest says it has " + CORE::ToString( m_size ) + " bytes" );

    if ( m_hashing )
    {
        if ( offset != m_hashedBytes )
        {
            // a run out of order: this source cannot check the content as it passes (the block cache of the layer still checks a complete file)
            m_hashing = false;
        }
        else
        {
            m_hash.Update( buffer, got );
            m_hashedBytes += got;
            if ( m_hashedBytes == m_size )
            {
                m_hashing = false;
                UInt8 digest[ 32 ];
                m_hash.Final( digest );
                const VFS::CVfsDigest actual = VFS::CVfsDigest::FromBytes( VFS::CVfsDigest::ALGORITHM_SHA256, digest, sizeof( digest ) );
                if ( actual.value != m_blob.sha256 )
                {
                    // the run that completes the file is withheld: a reader in order never gets the whole of a wrong file
                    m_corrupt = true;
                    ::memset( buffer, 0, got );
                    m_backend->NoteCorruptBlob();
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewBlockSource: The content of \"" << m_path << "\" read from \"" << m_blob.uri << "\" has the SHA-256 " <<
                        actual.value << ", the manifest says " << m_blob.sha256 << ": the end of the file is not served" );
                    return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "\"" + m_path + "\": the content does not have the SHA-256 of the manifest" );
                }
            }
        }
    }

    bytesRead = got;
    m_backend->NoteBytesServed( got );
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
