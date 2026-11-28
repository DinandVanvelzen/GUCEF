/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#define GUCEF_PATCHER_CRELEASEBLOBIO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCEHASHTREE_H
#include "gucefDRN_CDRNResourceHashTree.h"
#define GUCEF_DRN_CDRNRESOURCEHASHTREE_H
#endif /* GUCEF_DRN_CDRNRESOURCEHASHTREE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#include "gucefPATCHER_CReleasePublishProgress.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The reads and writes of file content of the publisher and the repository checks: through the VFS only, in chunks of
 *  a bounded size whatever the size of the file (64 bit offsets), hashing as they go. The hashes are those of the
 *  manifest: the SHA-256 of the content and the leaves of DRN::CDRNResourceHashTree (SHA-256( 0x00 || 64 KiB chunk )).
 *
 *  Every function opens its own handles, so calls for one file may run on several threads at once. With a progress
 *  object they count the bytes they read, note the size of their buffers and stop between two chunks when a
 *  cancellation is requested (the error is then CancelledError). A failure gives false with the reason in 'error'.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseBlobIO
{
    public:

    static const UInt32 LeafSize;                   /**< the chunk of the DRN hash tree: 64 KiB */
    static const UInt32 HashSize = DRN::CDRNResourceHashTree::HashSize;
    static const char* CancelledError;              /**< the error text of a call that stopped for a cancellation */
    static const CORE::CString CompressionCodecFamily;  /**< "CompressionCodec" */
    static const CORE::CString ZlibCodecName;       /**< "zlib" */

    /** The leaves of a file of this size */
    static UInt64 GetLeafCount( UInt64 size );

    /** Whether a codec can encode zlib in steps (a codec instance of the registry) */
    static bool IsZlibAvailable( void );

    /**
     *  One pass over a whole file: its SHA-256 and, when leafHashes is given, the hashes of all its leaves
     *  (GetLeafCount( expectedSize ) * HashSize bytes). Fails when the file is not of the expected size
     */
    static bool HashFile( VFS::CVFS& vfs                         ,
                          const CORE::CString& path              ,
                          UInt64 expectedSize                    ,
                          UInt32 chunkBytes                      ,
                          UInt8* sha256                          ,
                          UInt8* leafHashes                      ,
                          CReleasePublishProgress* progress      ,
                          CORE::CString& error                   );

    /** The hashes of the leaves firstLeaf to firstLeaf + leafCount of a file of the expected size, into leafHashes */
    static bool HashLeafRange( VFS::CVFS& vfs                    ,
                               const CORE::CString& path         ,
                               UInt64 expectedSize               ,
                               UInt64 firstLeaf                  ,
                               UInt64 leafCount                  ,
                               UInt32 chunkBytes                 ,
                               UInt8* leafHashes                 ,
                               CReleasePublishProgress* progress ,
                               CORE::CString& error              );

    /**
     *  Copies a file into a new file (overwritten when there is one), hashing what it reads. The caller compares the
     *  SHA-256 with the one it expects: a file that changed between two reads gives another one
     */
    static bool CopyContent( VFS::CVFS& vfs                      ,
                             const CORE::CString& sourcePath     ,
                             const CORE::CString& targetPath     ,
                             UInt64 expectedSize                 ,
                             UInt32 chunkBytes                   ,
                             UInt8* sha256                       ,
                             CReleasePublishProgress* progress   ,
                             CORE::CString& error                );

    /** Encodes a file with zlib into a new file, hashing what it reads; storedSize receives the size of the new file */
    static bool ZlibEncodeFile( VFS::CVFS& vfs                    ,
                                const CORE::CString& sourcePath   ,
                                const CORE::CString& targetPath   ,
                                UInt64 expectedSize               ,
                                UInt32 chunkBytes                 ,
                                UInt8* sha256                     ,
                                UInt64& storedSize                ,
                                CReleasePublishProgress* progress ,
                                CORE::CString& error              );

    /**
     *  Reads a blob as stored ("identity" or "zlib") and hashes the content it holds: the SHA-256, the content size and,
     *  when leafHashes is given, the hashes of all leaves (resized to fit). For a zlib blob the content is decoded
     *  in steps, never whole in memory
     */
    static bool HashBlob( VFS::CVFS& vfs                         ,
                          const CORE::CString& blobPath          ,
                          const CORE::CString& encoding          ,
                          UInt32 chunkBytes                      ,
                          UInt8* sha256                          ,
                          UInt64& contentSize                    ,
                          CORE::CDynamicBuffer* leafHashes       ,
                          CReleasePublishProgress* progress      ,
                          CORE::CString& error                   );

    /** Decodes a zlib blob into a new file, for checks and for tools */
    static bool ZlibDecodeFile( VFS::CVFS& vfs                    ,
                                const CORE::CString& blobPath     ,
                                const CORE::CString& targetPath   ,
                                UInt32 chunkBytes                 ,
                                CORE::CString& error              );

    /** The root of the DRN hash tree of a file of the size with these leaf hashes, as 64 lower case hex digits */
    static bool ComputeMerkleRoot( UInt64 size, const UInt8* leafHashes, CORE::CString& merkleRootHex );

    private:

    CReleaseBlobIO( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */
