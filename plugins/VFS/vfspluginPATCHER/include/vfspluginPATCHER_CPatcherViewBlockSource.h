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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFS_CIVFSBLOCKSOURCE_H
#include "gucefVFS_CIVfsBlockSource.h"
#define GUCEF_VFS_CIVFSBLOCKSOURCE_H
#endif /* GUCEF_VFS_CIVFSBLOCKSOURCE_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H
#include "vfspluginPATCHER_CPatcherViewBlobStore.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H ? */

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

class CPatcherViewBackend;
typedef CORE::CTSharedPtr< CPatcherViewBackend, MT::CMutex > CPatcherViewBackendPtr;

/**
 *  The bytes of one file of a release view at one revision (the SHA-256 of its content), for the remote archive layer.
 *  How they are served depends on the blob:
 *
 *  - MODE_WHOLE: a zlib blob, an identity blob of at most verifyInMemoryMaxBytes and the manifest document: the content is
 *    taken from the blob store of the view, which fetches, decodes and verifies it whole before the first byte is served.
 *    A blob that is not what the manifest says is never served.
 *  - MODE_RANGE: a larger identity blob (or any identity blob without verifyBlobs): a run maps onto the same bytes of the
 *    blob, read through the URI layer with GetPartialResource(). With verifyBlobs the runs that are read in order from the
 *    start are hashed as they pass, and the run that completes the file is withheld (RESOURCE_CORRUPT) when the content
 *    does not have the SHA-256 of the manifest; with a block cache the layer verifies the complete file as well.
 *  - MODE_MEMORY: a document the view holds (the pointer and the summary).
 *
 *  Every run first checks that the release the view serves still has the file at this revision: after a refresh to a
 *  release in which the file changed or is gone a run fails with FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED.
 *  Used by one thread at a time, as the layer does.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewBlockSource : public VFS::CIVfsBlockSource
{
    public:

    enum TMode
    {
        MODE_WHOLE = 0  ,
        MODE_RANGE      ,
        MODE_MEMORY
    };

    /** A source of content held in memory or by the blob store; 'blob' says where to get it when it is not held */
    CPatcherViewBlockSource( const CPatcherViewBackendPtr& backend              ,
                             const CORE::CString& path                          ,
                             const CORE::CString& revision                      ,
                             UInt64 size                                        ,
                             TMode mode                                         ,
                             const CPatcherViewBlobStore::SRequest& blob        ,
                             const CPatcherViewBlobStore::TContentPtr& memory   );

    virtual ~CPatcherViewBlockSource() GUCEF_VIRTUAL_OVERRIDE;

    virtual VFS::CVfsCallResult FetchRange( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead ) GUCEF_VIRTUAL_OVERRIDE;

    TMode GetMode( void ) const;

    private:

    CPatcherViewBlockSource( const CPatcherViewBlockSource& src );              /**< not implemented */
    CPatcherViewBlockSource& operator=( const CPatcherViewBlockSource& src );   /**< not implemented */

    VFS::CVfsCallResult FetchFromContent( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead );
    VFS::CVfsCallResult FetchFromBlob( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead );

    CPatcherViewBackendPtr m_backend;
    CORE::CString m_path;
    CORE::CString m_revision;
    UInt64 m_size;
    TMode m_mode;
    CPatcherViewBlobStore::SRequest m_blob;
    CPatcherViewBlobStore::TContentPtr m_content;
    CORE::CSha256 m_hash;               /**< MODE_RANGE with verification: of the bytes read in order from the start */
    UInt64 m_hashedBytes;
    bool m_hashing;                     /**< false once a run did not continue where the hashed bytes end */
    bool m_corrupt;                     /**< the content was found not to be the one of the manifest: nothing more is served */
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

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H ? */
