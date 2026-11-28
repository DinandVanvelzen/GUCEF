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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#include "vfspluginPATCHER_CPatcherViewIndex.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWINDEX_H ? */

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
 *  A release that passed every check of the mount: what the documents said, where its bytes are, and its file tree. It is
 *  made by CPatcherViewReleaseLoader and not changed afterwards; a refresh makes another one and the view switches to it,
 *  so a reader that holds this one keeps a consistent release.
 *
 *  The manifest bytes are not held here (they can be many megabytes): the view keeps them in its blob store, from which they
 *  can be dropped, and fetches and verifies them again from manifestUri when they are read after that.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewRelease
{
    public:

    CORE::CString product;
    CORE::CString channel;
    UInt64 sequence;
    CORE::CString version;
    UInt64 createdUtc;
    UInt64 expiresUtc;
    UInt32 fileCount;                       /**< files of the manifest */
    UInt64 totalSize;                       /**< the sum of their sizes */
    CORE::CString manifestSha256;           /**< of the manifest bytes as verified */
    CORE::CString manifestUri;
    CORE::CString pointerUri;               /**< the URI of the pointer document, empty for the mount of a fixed manifest */
    CORE::CString blobBase;                 /**< ends with '/' */
    CORE::CDynamicBuffer pointerBytes;      /**< the pointer as verified, empty for the mount of a fixed manifest */
    CORE::CDynamicBuffer summaryBytes;      /**< the summary of ".release/release.json" */
    CPatcherViewIndex index;

    CPatcherViewRelease( void );
    ~CPatcherViewRelease();

    /** Whether the release came through a channel pointer */
    bool HasPointer( void ) const;

    /** The revision of the release as a whole: "<sequence>-<manifest sha256>", for its directories */
    CORE::CString GetRevision( void ) const;

    /** Where the blob of a file of the release is: blobBase and the blob path of PATCHER::CRepositoryLayout below "blobs/" */
    bool GetBlobUri( const CPatcherViewIndex::SEntry& entry, CORE::CString& uri ) const;

    private:

    CPatcherViewRelease( const CPatcherViewRelease& src );              /**< not implemented */
    CPatcherViewRelease& operator=( const CPatcherViewRelease& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CPatcherViewRelease, MT::CMutex > CPatcherViewReleasePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H ? */
