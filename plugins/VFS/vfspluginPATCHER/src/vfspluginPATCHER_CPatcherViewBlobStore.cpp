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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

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

#include "vfspluginPATCHER_CPatcherViewBlobStore.h"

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

CPatcherViewBlobStore::SRequest::SRequest( void )
    : sha256()
    , uri()
    , zlib( false )
    , storedSize( 0 )
    , size( 0 )
    , verify( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBlobStore::SSlot::SSlot( void )
    : fetchLock()
    , content()
    , lastUse( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBlobStore::CPatcherViewBlobStore( UInt64 maxHeldBytes, UInt32 maxBlobBytes )
    : m_lock()
    , m_slots()
    , m_maxHeldBytes( maxHeldBytes )
    , m_maxBlobBytes( maxBlobBytes )
    , m_heldBytes( 0 )
    , m_heldCount( 0 )
    , m_useCounter( 0 )
    , m_fetchCount( 0 )
    , m_bytesFetched( 0 )
    , m_hitCount( 0 )
    , m_corruptCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewBlobStore::~CPatcherViewBlobStore()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBlobStore::Acquire( const SRequest& request, TContentPtr& content )
{GUCEF_TRACE;

    content.Unlink();

    TSlotPtr slot;
    {
        MT::CScopeMutex lock( m_lock );
        TSlotMap::iterator i = m_slots.find( request.sha256 );
        if ( i != m_slots.end() )
        {
            slot = (*i).second;
            if ( !slot->content.IsNULL() )
            {
                slot->lastUse = ++m_useCounter;
                content = slot->content;
                m_hitCount.FetchAdd( 1 );
                return VFS::CVfsCallResult();
            }
        }
        else
        {
            slot = TSlotPtr( GUCEF_NEW SSlot() );
            m_slots[ request.sha256 ] = slot;
        }
    }

    // one reader fetches, the others of the same content wait for it here and then take what it got
    MT::CScopeMutex fetchLock( slot->fetchLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    {
        MT::CScopeMutex lock( m_lock );
        if ( !slot->content.IsNULL() )
        {
            slot->lastUse = ++m_useCounter;
            content = slot->content;
            m_hitCount.FetchAdd( 1 );
            return VFS::CVfsCallResult();
        }
    }

    TContentPtr fetched;
    const VFS::CVfsCallResult result = Fetch( request, fetched );

    MT::CScopeMutex lock( m_lock );
    if ( result.IsSuccess() )
    {
        Keep( request.sha256, slot, fetched );
        content = fetched;
    }
    else
    {
        // a failure is not remembered: the next reader tries again
        TSlotMap::iterator i = m_slots.find( request.sha256 );
        if ( i != m_slots.end() && (*i).second == slot && slot->content.IsNULL() )
            m_slots.erase( i );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewBlobStore::Fetch( const SRequest& request, TContentPtr& content )
{GUCEF_TRACE;

    if ( request.size > m_maxBlobBytes || request.storedSize > m_maxBlobBytes )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "the blob \"" + request.uri + "\" (" + CORE::ToString( request.zlib ? request.storedSize : request.size ) +
                                    " bytes stored, " + CORE::ToString( request.size ) + " bytes of content) is larger than the " + CORE::ToString( m_maxBlobBytes ) +
                                    " bytes the view holds in memory to decode or verify a blob (maxDecodedBlobBytes)" );

    // the stored form, which may not be longer than the manifest says: one byte more is asked for to see that
    TContentPtr stored( GUCEF_NEW CORE::CDynamicBuffer( true ) );
    bool tooLarge = false;
    VFS::CVfsCallResult read = CPatcherViewUriReader::ReadWhole( request.uri, (UInt32) request.storedSize, *stored, tooLarge );
    m_fetchCount.FetchAdd( 1 );
    if ( !read.IsSuccess() )
    {
        if ( tooLarge )
        {
            m_corruptCount.FetchAdd( 1 );
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the blob \"" + request.uri + "\" is longer than the " + CORE::ToString( request.storedSize ) + " bytes the manifest says" );
        }
        return VFS::CVfsCallResult( read.result, "the blob of the content " + request.sha256 + " cannot be read: " + read.message );
    }
    m_bytesFetched.FetchAdd( stored->GetDataSize() );
    if ( (UInt64) stored->GetDataSize() != request.storedSize )
    {
        m_corruptCount.FetchAdd( 1 );
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the blob \"" + request.uri + "\" has " + CORE::ToString( stored->GetDataSize() ) +
                                    " bytes, the manifest says " + CORE::ToString( request.storedSize ) );
    }

    TContentPtr decoded;
    if ( request.zlib )
    {
        CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, "zlib" );
        if ( codec.IsNULL() )
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "there is no zlib codec to decode the blob \"" + request.uri + "\" (codecspluginZLIB is not loaded)" );

        // the output cannot grow past the size the manifest says: a blob that decodes to more fails instead of taking memory
        decoded = TContentPtr( GUCEF_NEW CORE::CDynamicBuffer( (UInt32) request.size, false ) );
        CORE::CDynamicBufferAccess input( *stored );
        CORE::CDynamicBufferAccess output( *decoded );
        const bool decodedOk = codec->Decode( input, output );
        if ( !decodedOk || (UInt64) decoded->GetDataSize() != request.size )
        {
            m_corruptCount.FetchAdd( 1 );
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the blob \"" + request.uri + "\" does not decode to the " + CORE::ToString( request.size ) +
                                        " bytes the manifest says" );
        }
    }
    else
    {
        if ( request.storedSize != request.size )
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the identity blob \"" + request.uri + "\" has a stored size that is not its size" );
        decoded = stored;
    }

    if ( request.verify )
    {
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( decoded->GetConstBufferPtr(), decoded->GetDataSize(), digest );
        const VFS::CVfsDigest actual = VFS::CVfsDigest::FromBytes( VFS::CVfsDigest::ALGORITHM_SHA256, digest, sizeof( digest ) );
        if ( actual.value != request.sha256 )
        {
            m_corruptCount.FetchAdd( 1 );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PatcherViewBlobStore: The content of the blob \"" << request.uri << "\" has the SHA-256 " << actual.value << ", the manifest says " << request.sha256 << ": it is not served" );
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_RESOURCE_CORRUPT, "the content of the blob \"" + request.uri + "\" does not have the SHA-256 of the manifest" );
        }
    }

    content = decoded;
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBlobStore::Keep( const CORE::CString& sha256, TSlotPtr slot, const TContentPtr& content )
{GUCEF_TRACE;

    const UInt64 bytes = content->GetDataSize();
    TSlotMap::iterator i = m_slots.find( sha256 );
    if ( bytes > m_maxHeldBytes )
    {
        // handed to the reader only
        if ( i != m_slots.end() && (*i).second == slot )
            m_slots.erase( i );
        return;
    }
    if ( i == m_slots.end() )
        m_slots[ sha256 ] = slot;
    else
    if ( (*i).second != slot )
        return;     // another copy took the place meanwhile: this one goes to the reader only

    slot->content = content;
    slot->lastUse = ++m_useCounter;
    m_heldBytes += bytes;
    ++m_heldCount;
    EvictToBound( sha256 );
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBlobStore::EvictToBound( const CORE::CString& keep )
{GUCEF_TRACE;

    while ( m_heldBytes > m_maxHeldBytes )
    {
        TSlotMap::iterator oldest = m_slots.end();
        for ( TSlotMap::iterator i = m_slots.begin(); i != m_slots.end(); ++i )
        {
            if ( (*i).second->content.IsNULL() || (*i).first == keep )
                continue;
            if ( oldest == m_slots.end() || (*i).second->lastUse < (*oldest).second->lastUse )
                oldest = i;
        }
        if ( oldest == m_slots.end() )
            return;
        m_heldBytes -= (*oldest).second->content->GetDataSize();
        --m_heldCount;
        m_slots.erase( oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBlobStore::Put( const CORE::CString& sha256, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    if ( (UInt64) content.GetDataSize() > m_maxHeldBytes )
        return;

    TContentPtr copy( GUCEF_NEW CORE::CDynamicBuffer( content ) );
    MT::CScopeMutex lock( m_lock );
    TSlotMap::iterator i = m_slots.find( sha256 );
    if ( i != m_slots.end() )
        return;     // held, or being fetched
    TSlotPtr slot( GUCEF_NEW SSlot() );
    m_slots[ sha256 ] = slot;
    Keep( sha256, slot, copy );
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewBlobStore::IsHeld( const CORE::CString& sha256 ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TSlotMap::const_iterator i = m_slots.find( sha256 );
    return i != m_slots.end() && !(*i).second->content.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CPatcherViewBlobStore::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    // slots that are being fetched stay: their reader finishes and keeps what it got
    TSlotMap::iterator i = m_slots.begin();
    while ( i != m_slots.end() )
    {
        if ( !(*i).second->content.IsNULL() )
        {
            m_slots.erase( i++ );
        }
        else
        {
            ++i;
        }
    }
    m_heldBytes = 0;
    m_heldCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBlobStore::GetHeldBytes( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_heldBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CPatcherViewBlobStore::GetHeldCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_heldCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBlobStore::GetFetchCount( void ) const
{GUCEF_TRACE;

    return m_fetchCount.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBlobStore::GetBytesFetched( void ) const
{GUCEF_TRACE;

    return m_bytesFetched.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBlobStore::GetHitCount( void ) const
{GUCEF_TRACE;

    return m_hitCount.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatcherViewBlobStore::GetCorruptCount( void ) const
{GUCEF_TRACE;

    return m_corruptCount.Load();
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
