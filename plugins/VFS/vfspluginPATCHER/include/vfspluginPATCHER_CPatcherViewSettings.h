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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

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
 *  The settings of a release view mount (archive type "patcher"), read from the archive specific settings of the archive
 *  ("ArchiveSpecificSetting.<key>" in a configuration). The keys and what they mean are in the README of the plugin.
 *
 *  What is released: exactly one of pointerUri (a channel pointer, the usual case: the view follows the channel) and
 *  manifestUri (one fixed release). When product and channel are given, pointerUri names the root of the repository and
 *  the pointer is found there with PATCHER::CRepositoryLayout; else pointerUri is the pointer document itself.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewSettings
{
    public:

    static const char* KeyPointerUri;
    static const char* KeyManifestUri;
    static const char* KeySignatureUri;
    static const char* KeyProduct;
    static const char* KeyChannel;
    static const char* KeyTrustedKeys;
    static const char* KeyTrustedKeysFile;
    static const char* KeyBlobBase;
    static const char* KeyMinimumSequence;
    static const char* KeyMaxDocumentBytes;
    static const char* KeyDocumentCodec;
    static const char* KeyMaxFiles;
    static const char* KeyVerifyBlobs;
    static const char* KeyVerifyInMemoryMaxBytes;
    static const char* KeyMaxDecodedBlobBytes;
    static const char* KeyBlobMemoryMaxBytes;
    static const char* KeyListReleaseFiles;
    static const char* KeyMetadataTtlMs;
    static const char* KeyMaxCachedEntries;
    static const char* KeyBlockCacheFolder;
    static const char* KeyBlockCacheMaxBytes;
    static const char* KeyBlockCacheBlockBytes;
    static const char* KeyCacheIdentity;
    static const char* KeyReadAheadAfterBlocks;
    static const char* KeyReadAheadBlocks;
    static const char* KeyMaxBlocksPerFetch;
    static const char* KeyMaxBackgroundFetches;
    static const char* KeyMaxQueuedFetches;
    static const char* KeyFetchThreadPool;
    static const char* KeyRefetchPinned;
    static const char* KeyOfflineListings;

    /** The largest blob the view holds in memory to decode or verify it whole: CDynamicBuffer counts in 32 bits */
    static const UInt32 MaxBlobBytesInMemory = 1024 * 1024 * 1024;

    // what is released, and who is trusted to say so
    CORE::CString pointerUri;               /**< a channel pointer, or the repository root when product and channel are given */
    CORE::CString manifestUri;              /**< a fixed manifest; exactly one of pointerUri and manifestUri */
    CORE::CString signatureUri;             /**< of the document pointerUri or manifestUri names; empty: that URI + ".sig" */
    CORE::CString product;                  /**< with channel: pointerUri is the repository root; also checked against the documents */
    CORE::CString channel;
    CORE::CString trustedKeys;              /**< Ed25519 public keys as 64 hex digits, ';' separated */
    CORE::CString trustedKeysFile;          /**< a VFS path of a text file with one public key (hex) per line */
    CORE::CString blobBase;                 /**< the URI of the blobs directory; empty: "blobs/" below the repository root when that is known */
    UInt64 minimumSequence;                 /**< the lowest sequence accepted (anti-rollback floor), 0 for none */
    UInt32 maxDocumentBytes;                /**< the largest pointer or manifest accepted (default PATCHER::CSignedDocument::DefaultMaxDocumentSize) */
    CORE::CString documentCodec;            /**< the data store codec of the documents (default "json") */
    UInt32 maxFiles;                        /**< the most files a manifest may have (default PATCHER::CReleaseDocumentRules::MaxFiles) */

    // how the bytes are served
    bool verifyBlobs;                       /**< every file is checked against the SHA-256 of the manifest (default true) */
    UInt32 verifyInMemoryMaxBytes;          /**< identity blobs up to this size are fetched whole and verified before a byte is served (default 64 MiB); 0: every identity blob is read by range */
    UInt32 maxDecodedBlobBytes;             /**< the largest blob that is decoded (zlib) or verified in memory (default 512 MiB, at most MaxBlobBytesInMemory) */
    UInt64 blobMemoryMaxBytes;              /**< the bytes of verified blobs kept in memory for reuse, least recently used go first (default 128 MiB) */
    bool listReleaseFiles;                  /**< whether the reserved directory ".release" shows in the listing of the root (default false: it is reached by its path) */

    // the generic remote archive layer of gucefVFS
    UInt32 metadataTtlMs;                   /**< how long the layer takes its metadata as current (default 600000: the view changes only by Refresh(), which drops it) */
    UInt32 maxCachedEntries;                /**< records and listings the layer keeps in memory (default 16384) */
    CORE::CString blockCacheFolder;         /**< the folder of the persistent block cache; empty: the default block cache of the VFS, if any */
    UInt64 blockCacheMaxBytes;              /**< the bound of the block cache when this mount opens its folder first; 0 is no bound */
    UInt32 blockCacheBlockBytes;            /**< the block size of the block cache when this mount opens its folder first; 0 is the default */
    CORE::CString cacheIdentity;            /**< the name of the release in the block cache; empty: "patcher:" and the URI of the document mounted */
    UInt32 readAheadAfterBlocks;            /**< default 2 */
    UInt32 readAheadBlocks;                 /**< default 8 */
    UInt32 maxBlocksPerFetch;               /**< default 16 */
    UInt32 maxBackgroundFetches;            /**< default 8, at least 1 */
    UInt32 maxQueuedFetches;                /**< default 256 */
    CORE::CString fetchThreadPool;          /**< default VFS::CVfsFetchScheduler::DefaultThreadPoolName */
    bool refetchPinned;                     /**< default true */
    bool offlineListings;                   /**< default true */

    CPatcherViewSettings( void );
    CPatcherViewSettings( const CPatcherViewSettings& src );
    CPatcherViewSettings& operator=( const CPatcherViewSettings& src );

    /** Takes the keys that are there (a value that cannot be read keeps the default), then Normalize(). Always true */
    bool LoadFromValueList( const CORE::CValueList& values );

    bool LoadFromArchiveSettings( const VFS::CArchiveSettings& settings );

    /** Writes every key, so that a mount can be configured in code through CArchiveSettings */
    void SaveToValueList( CORE::CValueList& values ) const;

    void SaveToArchiveSettings( VFS::CArchiveSettings& settings ) const;

    /** Brings values into their range: at least 1 background fetch, a blob size within MaxBlobBytesInMemory */
    void Normalize( void );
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

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H ? */
