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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#include "gucefGUPPACK_CGupPackWorkers.h"
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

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

CGupPackReader::CGupPackReader( void )
    : m_source()
    , m_sourceSize( 0 )
    , m_opener()
    , m_volumesLock()
    , m_volumes()
    , m_volumeFailed()
    , m_index()
    , m_verify( false )
    , m_sourceLock()
    , m_cacheLock()
    , m_cacheSlots()
    , m_inflight()
    , m_buffers( GUCEF_NULL )
    , m_cipherPools()
    , m_decoderPools()
    , m_semaphores( GUCEF_NULL )
    , m_loaded( false )
    , m_cacheBytes( 0 )
    , m_cacheLimit( 16 * 1024 * 1024 )
    , m_stamp( 0 )
    , m_fetchCount( 0 )
    , m_decodeCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackReader::~CGupPackReader()
{GUCEF_TRACE;

    // buffers that are still out (a stream holds one) keep their pool alive until they are back
    for ( size_t i = 0; i < m_cipherPools.size(); ++i )
        m_cipherPools[ i ]->Release();
    for ( size_t i = 0; i < m_decoderPools.size(); ++i )
        m_decoderPools[ i ]->Release();
    if ( GUCEF_NULL != m_semaphores )
        m_semaphores->Release();
    if ( GUCEF_NULL != m_buffers )
        m_buffers->Release();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::Load( CORE::IOAccessPtr source, const SGupPackLimits& limits, const CGupPackTrustPolicy* policy, TGupPackVolumeOpenerPtr opener )
{GUCEF_TRACE;

    if ( source.IsNULL() )
        return false;

    m_source = source;
    m_sourceSize = source->GetSize();
    m_cacheSlots.clear();
    m_cacheBytes = 0;
    m_opener = opener;
    m_volumes.clear();
    m_volumeFailed.clear();

    if ( !m_index.Load( *source, m_sourceSize, limits, policy ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The pack cannot be loaded: " + m_index.GetErrorMessage() );
        return false;
    }
    if ( m_index.IsSplit() )
    {
        // the volumes are files next to the index file: a pack that is not one cannot have them
        if ( m_opener.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The pack has its blocks in volume files and is not mounted from a file in a directory" );
            return false;
        }
        m_volumes.resize( m_index.GetVolumeCount() );
        m_volumeFailed.resize( m_index.GetVolumeCount(), 0 );
    }

    // every block of a pack that is signed is checked against its block id each time it is fetched
    if ( m_index.IsVerified() )
        m_verify = true;

    // what reading a block needs is made once and used again: buffers, and a cipher and decoder instance per thread that reads
    m_inflight.reserve( 256 );
    m_buffers = TBufferPool::Make( 96 );
    m_semaphores = TSemaphorePool::Make( 16 );
    for ( UInt32 k = 0; GUCEF_NULL != m_index.GetKeySet( (UInt16) k ) && k < 64; ++k )
        m_cipherPools.push_back( TCipherPool::Make( 32 ) );
    for ( UInt32 c = 0; GUCEF_NULL != m_index.GetCodecDescriptorPtr( (UInt16) c ); ++c )
        m_decoderPools.push_back( TDecoderPool::Make( 32 ) );
    {
        MT::CScopeMutex lock( m_cacheLock );
        m_loaded = true;
        SizeCache();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CGupPackIndex&
CGupPackReader::GetIndex( void ) const
{GUCEF_TRACE;

    return m_index;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackReader::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_index.GetErrorMessage();
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackReader::GetSourceSize( void ) const
{GUCEF_TRACE;

    return m_sourceSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::SetBlockCacheBytes( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_cacheLock );
    m_cacheLimit = bytes;
    if ( m_loaded )
        SizeCache();
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::SizeCache( void )
{GUCEF_TRACE;

    // the places of the cache are made here and not when a block is cached: caching and evicting then allocate nothing
    m_cacheSlots.clear();
    m_cacheBytes = 0;
    UInt64 nominal = m_index.GetNominalBlockSize();
    if ( nominal < 4096 )
        nominal = 4096;
    UInt64 places = m_cacheLimit / nominal;
    if ( places > 4096 )
        places = 4096;
    m_cacheSlots.resize( (size_t) places );
}

/*-------------------------------------------------------------------------*/

int
CGupPackReader::FindCacheSlot( UInt32 blockIndex ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_cacheSlots.size(); ++i )
        if ( !m_cacheSlots[ i ].buffer.IsNULL() && m_cacheSlots[ i ].block == blockIndex )
            return (int) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

int
CGupPackReader::FindInflight( UInt32 blockIndex ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_inflight.size(); ++i )
        if ( m_inflight[ i ].block == blockIndex )
            return (int) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

CGupPackReader::TBufferPtr
CGupPackReader::AcquireBuffer( UInt32 capacity )
{GUCEF_TRACE;

    TBufferPtr buffer = m_buffers->Acquire();
    if ( buffer.IsNULL() )
        return buffer;
    buffer->SetDataSize( 0 );
    if ( buffer->GetBufferSize() < capacity && !buffer->SetBufferSize( capacity ) )
        return TBufferPtr();
    return buffer;
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::SetVerifyBlocks( bool verify )
{GUCEF_TRACE;

    m_verify = verify;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::GetVerifyBlocks( void ) const
{GUCEF_TRACE;

    return m_verify;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackReader::GetFetchCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_cacheLock );
    return m_fetchCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackReader::GetDecodeCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_cacheLock );
    return m_decodeCount;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::ReadSource( UInt64 offset, void* dest, UInt32 size )
{GUCEF_TRACE;

    if ( size == 0 )
        return true;
    if ( offset > m_sourceSize || size > m_sourceSize - offset )
        return false;

    // the source is shared by all readers and has one position: positioning and reading are one step
    MT::CScopeMutex lock( m_sourceLock );
    if ( 0 != m_source->Setpos( offset ) )
        return false;
    return size == m_source->Read( dest, 1, size );
}

/*-------------------------------------------------------------------------*/

CGupPackReader::TVolumePtr
CGupPackReader::GetVolume( UInt32 volumeIndex )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_volumesLock );
    if ( volumeIndex >= m_volumes.size() || 0 != m_volumeFailed[ volumeIndex ] )
        return TVolumePtr();
    if ( !m_volumes[ volumeIndex ].IsNULL() )
        return m_volumes[ volumeIndex ];

    // a volume that cannot be used is not tried again: the reads of its blocks fail
    m_volumeFailed[ volumeIndex ] = 1;
    const SGupPackVolume& row = m_index.GetVolume( volumeIndex );
    CORE::IOAccessPtr access = m_opener->OpenVolume( volumeIndex );
    if ( access.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The volume " << volumeIndex << " cannot be opened" );
        return TVolumePtr();
    }

    // the header of the volume has to be the one that the (signed) volume table describes
    const UInt64 size = access->GetSize();
    UInt8 head[ CGupPackFormat::VolumeHeaderSize ];
    if ( size < sizeof( head ) || 0 != access->Setpos( 0 ) || sizeof( head ) != access->Read( head, 1, sizeof( head ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The volume " << volumeIndex << " has no header" );
        return TVolumePtr();
    }
    const UInt32 headerSize = CGupPackFormat::ReadU32( head + 12 );
    if ( 0 != memcmp( head, "GUPVOL\0\0", 8 ) || CGupPackFormat::ReadU16( head + 8 ) > (UInt16) CGupPackFormat::FormatMajor ||
         headerSize < (UInt32) CGupPackFormat::VolumeHeaderSize || headerSize > (UInt32) CGupPackFormat::MaxHeaderSize || headerSize > size )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The volume " << volumeIndex << " is not a volume of a version that this reader knows" );
        return TVolumePtr();
    }
    {
        // the checksum covers the whole header, which can be longer than the part that this version defines
        CORE::CDynamicBuffer whole( headerSize, true );
        whole.SetDataSize( headerSize );
        if ( 0 != access->Setpos( 0 ) || headerSize != access->Read( whole.GetBufferPtr(), 1, headerSize ) )
            return TVolumePtr();
        UInt8* bytes = static_cast< UInt8* >( whole.GetBufferPtr() );
        const UInt32 stored = CGupPackFormat::ReadU32( bytes + 52 );
        CGupPackFormat::WriteU32( bytes + 52, 0 );
        if ( CGupPackFormat::Crc32( bytes, headerSize ) != stored )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The header of the volume " << volumeIndex << " is damaged" );
            return TVolumePtr();
        }
    }
    if ( 0 != memcmp( head + 16, m_index.GetHeader().packId, 16 ) || 0 != memcmp( head + 32, row.volumeId, 16 ) || CGupPackFormat::ReadU32( head + 48 ) != volumeIndex )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The volume " << volumeIndex << " does not belong to this pack" );
        return TVolumePtr();
    }
    if ( size < row.requiredSize )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: The volume " << volumeIndex << " is shorter than the blocks that it holds" );
        return TVolumePtr();
    }

    TVolumePtr volume( GUCEF_NEW SVolume() );
    volume->access = access;
    volume->size = size;
    m_volumes[ volumeIndex ] = volume;
    m_volumeFailed[ volumeIndex ] = 0;
    return volume;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::ReadBlockBytes( UInt32 blockIndex, UInt32 offsetInBlock, void* dest, UInt32 size )
{GUCEF_TRACE;

    const SGupPackBlock& block = m_index.GetBlock( blockIndex );
    const SGupPackBlockLocation& location = m_index.GetBlockLocation( blockIndex );
    if ( offsetInBlock > block.storedSize || size > block.storedSize - offsetInBlock )
        return false;
    if ( !m_index.IsSplit() )
        return ReadSource( location.offset + offsetInBlock, dest, size );

    TVolumePtr volume = GetVolume( location.volumeIndex );
    if ( volume.IsNULL() )
        return false;
    const UInt64 offset = location.offset + offsetInBlock;
    if ( size == 0 )
        return true;
    if ( offset > volume->size || size > volume->size - offset )
        return false;

    // the volume has one position that all readers share: positioning and reading are one step
    MT::CScopeMutex lock( volume->lock );
    if ( 0 != volume->access->Setpos( offset ) )
        return false;
    return size == volume->access->Read( dest, 1, size );
}

/*-------------------------------------------------------------------------*/

CGupPackReader::TBufferPtr
CGupPackReader::FetchStored( UInt32 blockIndex )
{GUCEF_TRACE;

    if ( blockIndex >= m_index.GetBlockCount() )
        return TBufferPtr();

    const SGupPackBlock& block = m_index.GetBlock( blockIndex );

    // the stored bytes are copied into memory of ours before anything looks at them
    TBufferPtr stored = AcquireBuffer( block.storedSize );
    if ( stored.IsNULL() )
        return stored;
    stored->SetDataSize( block.storedSize );
    if ( !ReadBlockBytes( blockIndex, 0, stored->GetBufferPtr(), block.storedSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: Block " << blockIndex << " cannot be read" );
        return TBufferPtr();
    }

    if ( m_verify )
    {
        UInt8 digest[ CORE::CSha256::DigestSize ];
        CORE::CSha256::Hash( stored->GetConstBufferPtr(), block.storedSize, digest );
        if ( !CORE::CSha256::ConstantTimeEquals( digest, block.blockId, CORE::CSha256::DigestSize ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: Block " << blockIndex << " does not match its block id" );
            return TBufferPtr();
        }
    }
    return stored;
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::AddToCache( UInt32 blockIndex, const TBufferPtr& buffer )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_cacheLock );
    if ( m_cacheLimit == 0 || m_cacheSlots.empty() || buffer->GetDataSize() > m_cacheLimit )
        return;
    if ( FindCacheSlot( blockIndex ) >= 0 )
        return;

    // make room: the least recently used blocks go first, until the block fits the byte budget and there is a place for it
    for ( ;; )
    {
        int unused = -1, oldest = -1;
        for ( size_t i = 0; i < m_cacheSlots.size(); ++i )
        {
            if ( m_cacheSlots[ i ].buffer.IsNULL() )
            {
                if ( unused < 0 )
                    unused = (int) i;
            }
            else if ( oldest < 0 || m_cacheSlots[ i ].stamp < m_cacheSlots[ oldest ].stamp )
                oldest = (int) i;
        }
        if ( unused >= 0 && m_cacheBytes + buffer->GetDataSize() <= m_cacheLimit )
        {
            SCacheSlot& slot = m_cacheSlots[ unused ];
            slot.block = blockIndex;
            slot.stamp = ++m_stamp;
            slot.buffer = buffer;
            m_cacheBytes += buffer->GetDataSize();
            return;
        }
        if ( oldest < 0 )
            return;
        m_cacheBytes -= m_cacheSlots[ oldest ].buffer->GetDataSize();
        m_cacheSlots[ oldest ].buffer.Unlink();
    }
}

/*-------------------------------------------------------------------------*/

CGupPackReader::TBufferPtr
CGupPackReader::GetBlock( UInt32 blockIndex )
{GUCEF_TRACE;

    // a block is made once: when another thread is making it this one waits for that thread, when it is queued but not started this one makes it
    m_cacheLock.Lock();
    for ( ;; )
    {
        const int slot = FindCacheSlot( blockIndex );
        if ( slot >= 0 )
        {
            m_cacheSlots[ slot ].stamp = ++m_stamp;
            TBufferPtr hit = m_cacheSlots[ slot ].buffer;
            m_cacheLock.Unlock();
            return hit;
        }
        const int inflight = FindInflight( blockIndex );
        if ( inflight < 0 )
        {
            SInflight claim;
            claim.block = blockIndex;
            claim.state = SInflight::STATE_RUNNING;
            m_inflight.push_back( claim );
            break;
        }
        if ( m_inflight[ inflight ].state == SInflight::STATE_PENDING )
        {
            m_inflight[ inflight ].state = SInflight::STATE_RUNNING;
            break;
        }
        if ( m_inflight[ inflight ].done.IsNULL() )
            m_inflight[ inflight ].done = m_semaphores->Acquire();
        ++m_inflight[ inflight ].waiters;
        TWaitRef done = m_inflight[ inflight ].done;
        m_cacheLock.Unlock();
        done->semaphore.Wait();
        m_cacheLock.Lock();
    }
    m_cacheLock.Unlock();

    TBufferPtr result = DecodeBlock( blockIndex );
    FinishInflight( blockIndex );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::FinishInflight( UInt32 blockIndex )
{GUCEF_TRACE;

    UInt32 waiters = 0;
    TWaitRef done;
    {
        MT::CScopeMutex lock( m_cacheLock );
        const int inflight = FindInflight( blockIndex );
        if ( inflight < 0 )
            return;
        waiters = m_inflight[ inflight ].waiters;
        done = m_inflight[ inflight ].done;
        m_inflight.erase( m_inflight.begin() + inflight );
    }
    for ( UInt32 i = 0; i < waiters && !done.IsNULL(); ++i )
        done->semaphore.Post();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::BlockNeedsWork( UInt32 blockIndex ) const
{GUCEF_TRACE;

    const SGupPackBlock& block = m_index.GetBlock( blockIndex );
    return m_verify || block.cipherIdx != CGupPackFormat::NoIndex16 || block.codecIdx != CGupPackFormat::NoIndex16;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackReader::GetPrefetchWindow( void ) const
{GUCEF_TRACE;

    UInt32 window = CGupPackWorkers::Instance().GetWorkerCount() * 2;
    if ( window > 16 )
        window = 16;

    // what is made ahead has to fit in the cache next to what is in use
    UInt64 limit;
    {
        MT::CScopeMutex lock( m_cacheLock );
        limit = m_cacheLimit;
    }
    const UInt64 blockSize = (UInt64) m_index.GetNominalBlockSize();
    const UInt64 fits = blockSize > 0 ? limit / ( blockSize * 4 ) : 0;
    if ( window > fits )
        window = (UInt32) fits;
    return window;
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::PrefetchBlocks( const TGupPackReaderPtr& reader, UInt32 firstBlock, UInt32 count )
{GUCEF_TRACE;

    if ( reader.IsNULL() || count == 0 )
        return;
    CGupPackWorkers& workers = CGupPackWorkers::Instance();
    if ( workers.GetWorkerCount() == 0 )
        return;

    TGupPackReaderPtr handle( reader );
    CGupPackReader* self = handle.GetPointerAlways();
    const UInt32 blockCount = self->m_index.GetBlockCount();
    for ( UInt32 b = firstBlock; b < firstBlock + count && b < blockCount; ++b )
    {
        if ( !self->BlockNeedsWork( b ) )
            continue;
        {
            MT::CScopeMutex lock( self->m_cacheLock );
            if ( self->m_cacheLimit == 0 || self->FindCacheSlot( b ) >= 0 || self->FindInflight( b ) >= 0 )
                continue;
            SInflight pending;
            pending.block = b;
            self->m_inflight.push_back( pending );
        }
        if ( !workers.Submit( handle, b ) )
            self->FinishInflight( b );          // the queue is full: whoever needs the block makes it
    }
}

/*-------------------------------------------------------------------------*/

void
CGupPackReader::RunPrefetch( UInt32 blockIndex )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_cacheLock );
        const int inflight = FindInflight( blockIndex );
        if ( inflight < 0 || m_inflight[ inflight ].state != SInflight::STATE_PENDING )
            return;             // a reader made the block itself in the meantime
        m_inflight[ inflight ].state = SInflight::STATE_RUNNING;
    }
    DecodeBlock( blockIndex );
    FinishInflight( blockIndex );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::OpenSealedBlock( UInt32 blockIndex, TBufferPtr& stored, bool& refused )
{GUCEF_TRACE;

    refused = false;
    const SGupPackBlock& block = m_index.GetBlock( blockIndex );
    const SGupPackKeySet* keys = m_index.GetKeySet( block.keyIdx );
    if ( GUCEF_NULL == keys || block.keyIdx >= m_cipherPools.size() )
        return false;
    const CORE::CString* codecName = &CORE::CString::Empty;
    UInt8 noDigest[ 32 ];
    memset( noDigest, 0, sizeof( noDigest ) );
    const UInt8* paramsDigest = noDigest;
    if ( block.codecIdx != CGupPackFormat::NoIndex16 )
    {
        const CGupPackCodecDescriptor* descriptor = m_index.GetCodecDescriptorPtr( block.codecIdx );
        codecName = m_index.GetCodecNamePtr( block.codecIdx );
        if ( GUCEF_NULL == descriptor || GUCEF_NULL == codecName )
            return false;
        paramsDigest = descriptor->paramsDigest;
    }

    // the cipher of a thread is made once and used for every block that the thread opens
    CORE::CTPooledRef< CGupPackCipher > cipher = m_cipherPools[ block.keyIdx ]->Acquire();
    if ( cipher.IsNULL() || ( !cipher->IsReady() && !cipher->Init( keys->blockKey ) ) )
        return false;
    CORE::CDynamicBuffer& aad = cipher->GetAadScratch();
    CGupPackCrypto::MakeBlockAad( aad, *keys, *codecName, paramsDigest, block.dictIdx, block.plainSize, block.flags );
    TBufferPtr opened = AcquireBuffer( block.storedSize );
    if ( opened.IsNULL() )
        return false;
    if ( !cipher->Open( aad.GetConstBufferPtr(), aad.GetDataSize(), stored->GetConstBufferPtr(), stored->GetDataSize(), *opened ) )
    {
        refused = true;
        return false;
    }
    stored = opened;            // the buffer of the stored bytes goes back to the pool
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::CheckContentKeys( CORE::CString& error )
{GUCEF_TRACE;

    // the smallest sealed block of every key that is there
    GUCEF::map< UInt16, UInt32 > smallest;
    for ( UInt32 i=0; i<m_index.GetBlockCount(); ++i )
    {
        const SGupPackBlock& block = m_index.GetBlock( i );
        if ( block.cipherIdx == CGupPackFormat::NoIndex16 || GUCEF_NULL == m_index.GetKeySet( block.keyIdx ) )
            continue;
        GUCEF::map< UInt16, UInt32 >::iterator known = smallest.find( block.keyIdx );
        if ( known == smallest.end() )
            smallest[ block.keyIdx ] = i;
        else
        if ( block.storedSize < m_index.GetBlock( (*known).second ).storedSize )
            (*known).second = i;
    }
    for ( GUCEF::map< UInt16, UInt32 >::const_iterator i=smallest.begin(); i!=smallest.end(); ++i )
    {
        // a block that is damaged or is not there says nothing about the key: the reads of it fail
        TBufferPtr stored = AcquireBuffer( m_index.GetBlock( (*i).second ).storedSize );
        bool refused = false;
        if ( stored.IsNULL() || !ReadStoredBlock( (*i).second, *stored ) )
            continue;
        if ( !OpenSealedBlock( (*i).second, stored, refused ) && refused )
        {
            error = "The content key that the key provider gives does not open the blocks of the pack";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CGupPackReader::TBufferPtr
CGupPackReader::DecodeBlock( UInt32 blockIndex )
{GUCEF_TRACE;

    TBufferPtr stored = FetchStored( blockIndex );
    if ( stored.IsNULL() )
        return TBufferPtr();
    {
        MT::CScopeMutex lock( m_cacheLock );
        ++m_fetchCount;
    }

    const SGupPackBlock& block = m_index.GetBlock( blockIndex );

    // an encrypted block is opened with the key of its row, and its place in the pack is part of what is authenticated
    bool isRefused = false;
    if ( block.cipherIdx != CGupPackFormat::NoIndex16 && !OpenSealedBlock( blockIndex, stored, isRefused ) )
    {
        if ( isRefused )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: Block " << blockIndex << " does not authenticate with its key" );
        return TBufferPtr();
    }

    if ( block.codecIdx == CGupPackFormat::NoIndex16 )
    {
        if ( stored->GetDataSize() != block.plainSize )
            return TBufferPtr();
        AddToCache( blockIndex, stored );
        return stored;
    }

    const CGupPackCodecDescriptor* descriptor = m_index.GetCodecDescriptorPtr( block.codecIdx );
    if ( GUCEF_NULL == descriptor || block.codecIdx >= m_decoderPools.size() )
        return TBufferPtr();

    // the decoder of a thread is made once, with the memory that its codec needs, and used for every block of that codec
    CORE::CTPooledRef< CGupPackDecoder > decoder = m_decoderPools[ block.codecIdx ]->Acquire();
    if ( decoder.IsNULL() || ( !decoder->IsReady() && !decoder->Init( *descriptor ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: Block " << blockIndex << " has a codec that cannot be made" );
        return TBufferPtr();
    }
    TBufferPtr plain = AcquireBuffer( block.plainSize );
    if ( plain.IsNULL() )
        return TBufferPtr();
    if ( !decoder->DecodeWhole( stored->GetConstBufferPtr(), stored->GetDataSize(), block.plainSize, *plain ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackReader: Block " << blockIndex << " cannot be decoded: " + decoder->GetError() );
        return TBufferPtr();
    }
    {
        MT::CScopeMutex lock( m_cacheLock );
        ++m_decodeCount;
    }
    AddToCache( blockIndex, plain );
    return plain;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    if ( blockIndex >= m_index.GetBlockCount() )
        return false;
    const SGupPackBlock& block = m_index.GetBlock( blockIndex );
    stored.Clear( true );
    stored.SetBufferSize( block.storedSize );
    stored.SetDataSize( block.storedSize );
    if ( !ReadBlockBytes( blockIndex, 0, stored.GetBufferPtr(), block.storedSize ) )
        return false;
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( stored.GetConstBufferPtr(), block.storedSize, digest );
    return CORE::CSha256::ConstantTimeEquals( digest, block.blockId, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackReader::ReadRaw( UInt32 blockIndex, UInt32 offsetInBlock, void* dest, UInt32 size )
{GUCEF_TRACE;

    if ( blockIndex >= m_index.GetBlockCount() )
        return false;
    const SGupPackBlock& block = m_index.GetBlock( blockIndex );
    if ( block.codecIdx != CGupPackFormat::NoIndex16 || offsetInBlock > block.plainSize || size > block.plainSize - offsetInBlock )
        return false;

    // a block that is verified or encrypted is read and opened as a whole
    if ( m_verify || block.cipherIdx != CGupPackFormat::NoIndex16 )
    {
        // a verified read is a read of the whole block
        TBufferPtr whole = GetBlock( blockIndex );
        if ( whole.IsNULL() )
            return false;
        memcpy( dest, static_cast< const UInt8* >( whole->GetConstBufferPtr() ) + offsetInBlock, size );
        return true;
    }
    return ReadBlockBytes( blockIndex, offsetInBlock, dest, size );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
