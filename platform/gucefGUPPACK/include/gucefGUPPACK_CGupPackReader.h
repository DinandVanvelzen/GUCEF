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

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#define GUCEF_GUPPACK_CGUPPACKREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_CORE_CTREFCOUNTEDPOOL_H
#include "gucefCORE_CTRefCountedPool.h"
#define GUCEF_CORE_CTREFCOUNTEDPOOL_H
#endif /* GUCEF_CORE_CTREFCOUNTEDPOOL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCIPHER_H
#include "gucefGUPPACK_CGupPackCipher.h"
#define GUCEF_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDECODER_H
#include "gucefGUPPACK_CGupPackDecoder.h"
#define GUCEF_GUPPACK_CGUPPACKDECODER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDECODER_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#include "gucefGUPPACK_IGupPackVolumeOpener.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The shared state of a mounted pack: the source, the index and the cache of decoded blocks.
 *  Archives and the entry streams that they hand out share one reader, so a stream stays valid when the archive
 *  that made it is unloaded. All members are safe to call from several threads.
 *
 *  Every fetch of the stored bytes of a block can be verified against the block id of the index (SHA-256 of the
 *  stored bytes), before the bytes are used. The bytes are copied into memory of the reader first.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackReader
{
    public:

    /** a counted reference to a buffer of the pool of the reader: copying it allocates nothing, the buffer goes back to the pool with its memory */
    typedef CORE::CTPooledRef< CORE::CDynamicBuffer > TBufferPtr;

    CGupPackReader( void );
    ~CGupPackReader();

    /**
     *  reads the index from the source; the reader keeps the source until it is destroyed.
     *  A pack in the split layout needs an opener for its volumes, it is refused without one.
     */
    bool Load( CORE::IOAccessPtr source                                       ,
               const SGupPackLimits& limits = SGupPackLimits()                ,
               const CGupPackTrustPolicy* policy = GUCEF_NULL                 ,
               TGupPackVolumeOpenerPtr opener = TGupPackVolumeOpenerPtr()     );

    const CGupPackIndex& GetIndex( void ) const;
    const CORE::CString& GetErrorMessage( void ) const;
    UInt64 GetSourceSize( void ) const;

    /** the byte budget of the cache of decoded blocks, 0 switches the cache off */
    void SetBlockCacheBytes( UInt64 bytes );

    /** verifies the block id on every fetch, default off (profile P0), on for signed packs */
    void SetVerifyBlocks( bool verify );
    bool GetVerifyBlocks( void ) const;

    /**
     *  Whether the content keys that the key provider gave open the pack, tried with the smallest block of each key. A block
     *  that is damaged or cannot be read does not count against its key.
     */
    bool CheckContentKeys( CORE::CString& error );

    /** the decoded bytes of a block, a NULL pointer if the block cannot be read or decoded */
    TBufferPtr GetBlock( UInt32 blockIndex );

    /**
     *  Asks the workers of the library to make the blocks ready (read, verified, decrypted, decoded, in the cache) that
     *  a sequential reader is going to need. Nothing is waited for and nothing fails: a block that is not ready when it
     *  is asked for is made by the one that asks. Blocks that cost nothing to get (not verified, not encrypted, not
     *  compressed) are left alone. The reader that is passed is kept alive by the work that is queued.
     */
    static void PrefetchBlocks( const CORE::CTSharedPtr< CGupPackReader, MT::CMutex >& reader, UInt32 firstBlock, UInt32 count );

    /** how many blocks ahead a sequential reader should ask for: 0 when the reader has no workers or no room in its cache */
    UInt32 GetPrefetchWindow( void ) const;

    /** runs a prefetch of one block, for the workers */
    void RunPrefetch( UInt32 blockIndex );

    /** a part of the bytes of a block that is stored raw, without decoding or caching the whole block */
    bool ReadRaw( UInt32 blockIndex, UInt32 offsetInBlock, void* dest, UInt32 size );

    /** the stored bytes of a block as they lie in the pack (sealed when the pack is encrypted), checked against the block id whatever the verification setting is */
    bool ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored );

    /** bytes of the source at an absolute position */
    bool ReadSource( UInt64 offset, void* dest, UInt32 size );

    /** the statistics, for tests and tools */
    UInt64 GetFetchCount( void ) const;
    UInt64 GetDecodeCount( void ) const;

    private:

    CGupPackReader( const CGupPackReader& src );
    CGupPackReader& operator=( const CGupPackReader& src );

    /** a place in the cache of decoded blocks; the places are made once, an unused one has no buffer */
    class SCacheSlot
    {
        public:

        UInt32 block;
        UInt64 stamp;
        TBufferPtr buffer;
        SCacheSlot( void ) : block( 0 ), stamp( 0 ), buffer() {}
    };
    typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer >  TBufferPool;
    typedef CORE::CTRefCountedPool< CGupPackCipher >        TCipherPool;
    typedef CORE::CTRefCountedPool< CGupPackDecoder >       TDecoderPool;

    /** what a thread waits on while another thread makes a block; it is back at zero when all waiters are through, so it can be used again */
    class SWaitSemaphore
    {
        public:

        MT::CSemaphore semaphore;
        SWaitSemaphore( void ) : semaphore( 0 ) {}
    };
    typedef CORE::CTRefCountedPool< SWaitSemaphore >        TSemaphorePool;
    typedef CORE::CTPooledRef< SWaitSemaphore >             TWaitRef;

    /** an empty buffer from the pool with room for at least the given number of bytes, a NULL reference if there is no memory */
    TBufferPtr AcquireBuffer( UInt32 capacity );

    /** makes the places of the cache for the byte budget; to be called with the cache lock held or before the reader is shared */
    void SizeCache( void );
    int FindCacheSlot( UInt32 blockIndex ) const;
    int FindInflight( UInt32 blockIndex ) const;

    /** a volume that is open and checked, or NULL; volumes are opened when they are first needed */
    class SVolume
    {
        public:

        CORE::IOAccessPtr access;
        UInt64 size;
        MT::CMutex lock;
        SVolume( void ) : access(), size( 0 ), lock() {}
    };
    typedef CORE::CTSharedPtr< SVolume, MT::CMutex > TVolumePtr;
    TVolumePtr GetVolume( UInt32 volumeIndex );

    /** reads bytes of a block as they are stored: from the index file or from a volume */
    bool ReadBlockBytes( UInt32 blockIndex, UInt32 offsetInBlock, void* dest, UInt32 size );

    TBufferPtr FetchStored( UInt32 blockIndex );

    /** replaces the stored bytes of an encrypted block with the opened ones; 'refused' when the key does not fit them */
    bool OpenSealedBlock( UInt32 blockIndex, TBufferPtr& stored, bool& refused );

    /** the work of GetBlock for a block that is not in the cache: read, verify, open, decode, cache */
    TBufferPtr DecodeBlock( UInt32 blockIndex );

    /** whether getting the block is more than a read of its bytes */
    bool BlockNeedsWork( UInt32 blockIndex ) const;

    /** a block that is being made, or is queued to be made */
    class SInflight
    {
        public:

        enum EState { STATE_PENDING = 0, STATE_RUNNING = 1 };
        UInt32 block;
        EState state;
        UInt32 waiters;
        TWaitRef done;                                              /**< from the pool when somebody has to wait */
        SInflight( void ) : block( 0 ), state( STATE_PENDING ), waiters( 0 ), done() {}
    };
    typedef GUCEF::vector< SInflight > TInflightVector;

    /** ends the work on a block and wakes the ones that wait for it */
    void FinishInflight( UInt32 blockIndex );
    void AddToCache( UInt32 blockIndex, const TBufferPtr& buffer );

    private:

    CORE::IOAccessPtr m_source;
    UInt64 m_sourceSize;
    TGupPackVolumeOpenerPtr m_opener;
    MT::CMutex m_volumesLock;
    GUCEF::vector< TVolumePtr > m_volumes;          /**< one slot per volume of the pack, NULL until the volume has been opened */
    GUCEF::vector< UInt8 > m_volumeFailed;          /**< volumes that were tried and are not usable */
    CGupPackIndex m_index;
    bool m_verify;
    mutable MT::CMutex m_sourceLock;
    mutable MT::CMutex m_cacheLock;
    GUCEF::vector< SCacheSlot > m_cacheSlots;
    TInflightVector m_inflight;                     /**< reserved when the reader is made: a block that is made is a push and an erase, no allocation */
    TBufferPool* m_buffers;                         /**< the buffers for stored, opened and decoded blocks */
    GUCEF::vector< TCipherPool* > m_cipherPools;    /**< one per key of the key table: the cipher instances of the threads that read */
    GUCEF::vector< TDecoderPool* > m_decoderPools;  /**< one per codec of the codec table */
    TSemaphorePool* m_semaphores;
    bool m_loaded;
    UInt64 m_cacheBytes;
    UInt64 m_cacheLimit;
    UInt64 m_stamp;
    UInt64 m_fetchCount;
    UInt64 m_decodeCount;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CGupPackReader, MT::CMutex > TGupPackReaderPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */
