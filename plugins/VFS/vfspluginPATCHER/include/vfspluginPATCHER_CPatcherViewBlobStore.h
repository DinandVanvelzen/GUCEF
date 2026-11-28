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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSCALLRESULT_H
#include "gucefVFS_CVfsCallResult.h"
#define GUCEF_VFS_CVFSCALLRESULT_H
#endif /* GUCEF_VFS_CVFSCALLRESULT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#include "vfspluginPATCHER_macros.h"
#define GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The blobs of a view that are held in memory whole: a zlib blob, which has to be decoded whole before a range of the file
 *  can be served, an identity blob that is small enough to be verified whole before a byte of it is served, and the
 *  manifest document. Each is fetched once (readers of the same content at once wait for the one fetch), checked against
 *  the size and the SHA-256 of the manifest, and kept by the SHA-256 of its content: files that share content, in one
 *  release or across releases, share the copy.
 *
 *  What is kept is bounded (maxHeldBytes): the least recently used content goes first; content larger than the bound is
 *  handed to the reader and not kept. A reader that holds content keeps it alive after it was dropped from the store.
 *  Content above maxBlobBytes is never fetched: the result says so.
 *
 *  The calls block (they fetch through the URI layer): they are made on threads that may wait, which the remote archive
 *  layer sees to. Thread safe.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewBlobStore
{
    public:

    typedef CORE::CTSharedPtr< CORE::CDynamicBuffer, MT::CMutex > TContentPtr;

    /** What content is wanted and where it is */
    struct GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP SRequest
    {
        CORE::CString sha256;           /**< of the content: the key, 64 lower case hex digits */
        CORE::CString uri;              /**< of the stored form */
        bool zlib;                      /**< the stored form is zlib encoded */
        UInt64 storedSize;
        UInt64 size;                    /**< of the content */
        bool verify;                    /**< the content is checked against sha256 */

        SRequest( void );
    };

    CPatcherViewBlobStore( UInt64 maxHeldBytes, UInt32 maxBlobBytes );
    ~CPatcherViewBlobStore();

    /** The content: held, or fetched, decoded and checked now. FILESYSTEMACCESS_RESOURCE_CORRUPT when it is not what the request says */
    VFS::CVfsCallResult Acquire( const SRequest& request, TContentPtr& content );

    /** Keeps content that was verified elsewhere (the manifest a mount verified) under its digest, as far as the bound allows */
    void Put( const CORE::CString& sha256, const CORE::CDynamicBuffer& content );

    /** Whether content of the digest is held now */
    bool IsHeld( const CORE::CString& sha256 ) const;

    void Clear( void );

    UInt64 GetHeldBytes( void ) const;
    UInt32 GetHeldCount( void ) const;
    UInt64 GetFetchCount( void ) const;         /**< blobs fetched from their URI */
    UInt64 GetBytesFetched( void ) const;       /**< stored bytes of those */
    UInt64 GetHitCount( void ) const;           /**< requests answered with what was held */
    UInt64 GetCorruptCount( void ) const;       /**< blobs that were not what the manifest says */

    private:

    CPatcherViewBlobStore( const CPatcherViewBlobStore& src );              /**< not implemented */
    CPatcherViewBlobStore& operator=( const CPatcherViewBlobStore& src );   /**< not implemented */

    struct SSlot
    {
        MT::CMutex fetchLock;           /**< held by the one reader that fetches the content */
        TContentPtr content;            /**< empty while it is fetched */
        UInt64 lastUse;

        SSlot( void );
    };
    typedef CORE::CTSharedPtr< SSlot, MT::CMutex > TSlotPtr;
    typedef GUCEF::map< CORE::CString, TSlotPtr > TSlotMap;

    VFS::CVfsCallResult Fetch( const SRequest& request, TContentPtr& content );

    /** Keeps the content in the slot of the key, or drops the slot when the content is larger than the bound; then evicts to the bound. With m_lock held */
    void Keep( const CORE::CString& sha256, TSlotPtr slot, const TContentPtr& content );

    void EvictToBound( const CORE::CString& keep );

    mutable MT::CMutex m_lock;
    TSlotMap m_slots;
    UInt64 m_maxHeldBytes;
    UInt32 m_maxBlobBytes;
    UInt64 m_heldBytes;
    UInt32 m_heldCount;
    UInt64 m_useCounter;
    MT::CTAtomic< UInt64 > m_fetchCount;
    MT::CTAtomic< UInt64 > m_bytesFetched;
    MT::CTAtomic< UInt64 > m_hitCount;
    MT::CTAtomic< UInt64 > m_corruptCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H ? */
