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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H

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

#ifndef GUCEF_CORE_CTWEAKPTR_H
#include "gucefCORE_CTWeakPtr.h"
#define GUCEF_CORE_CTWEAKPTR_H
#endif /* GUCEF_CORE_CTWEAKPTR_H ? */

#ifndef GUCEF_VFS_CIVFSREMOTEBACKEND_H
#include "gucefVFS_CIVfsRemoteBackend.h"
#define GUCEF_VFS_CIVFSREMOTEBACKEND_H
#endif /* GUCEF_VFS_CIVFSREMOTEBACKEND_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#include "vfspluginPATCHER_CPatcherViewSettings.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H
#include "vfspluginPATCHER_CPatcherViewRelease.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H
#include "vfspluginPATCHER_CPatcherViewBlobStore.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOBSTORE_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H
#include "vfspluginPATCHER_CPatcherViewBlockSource.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBLOCKSOURCE_H ? */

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
 *  The release as the remote place of the generic remote archive layer of gucefVFS. Stat() and List() are answered from
 *  the index of the verified release, in memory, without a call over the network; OpenBlockSource() gives the source of the
 *  bytes of a file (CPatcherViewBlockSource). A file's revision is the SHA-256 of its content and its digest is that SHA-256
 *  as the manifest says it, so the layer verifies complete files without further code and keeps what its block cache
 *  holds of a file that a new release did not change.
 *
 *  The release that is served is switched as a whole (SetRelease()): a call works on the release that was current when it
 *  started. The reserved directory ".release" is left out of the listing of the root unless listReleaseFiles is set.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewBackend : public VFS::CIVfsRemoteBackend
{
    public:

    /** Makes a backend that knows its own shared pointer, which the sources it gives keep */
    static CPatcherViewBackendPtr Create( const CPatcherViewSettings& settings );

    virtual ~CPatcherViewBackend() GUCEF_VIRTUAL_OVERRIDE;

    void SetRelease( const CPatcherViewReleasePtr& release );
    CPatcherViewReleasePtr GetRelease( void ) const;

    const CPatcherViewSettings& GetSettings( void ) const;
    CPatcherViewBlobStore& GetBlobStore( void );
    const CPatcherViewBlobStore& GetBlobStore( void ) const;

    /** No calls are answered after this; sources fail */
    void Shutdown( void );
    bool IsShutdown( void ) const;

    /** Whether the release served now has the file at the revision */
    bool IsCurrent( const CORE::CString& path, const CORE::CString& revision ) const;

    /** Whether the file is executable in the release served now; false for what is not a file of it */
    bool IsExecutable( const CORE::CString& path ) const;

    // CIVfsRemoteBackend
    virtual bool IsLinkUp( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetPlaceDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CVfsCallResult Stat( const CORE::CString& path, VFS::CVfsRemoteEntry& entry ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CVfsCallResult List( const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VFS::CIVfsBlockSourcePtr OpenBlockSource( const CORE::CString& path, const CORE::CString& revision, VFS::CVfsCallResult& result ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetBackendStatistics( VFS::CVfsRemoteStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE;

    // counters of the sources
    void NoteRangeFetched( UInt64 bytes );
    void NoteBytesServed( UInt64 bytes );
    void NoteCorruptBlob( void );

    UInt64 GetStatCallCount( void ) const;
    UInt64 GetListCallCount( void ) const;
    UInt64 GetSourceOpenCount( void ) const;
    UInt64 GetRangeFetchCount( void ) const;      /**< runs read by range from blobs */
    UInt64 GetRangeBytesFetched( void ) const;
    UInt64 GetBytesServed( void ) const;           /**< bytes handed to the layer by the sources */
    UInt64 GetCorruptBlobCount( void ) const;      /**< found by the sources and the blob store */

    /** The revision of a file of the release: the SHA-256 of its content */
    static CORE::CString GetFileRevision( const CPatcherViewIndex::SEntry& entry );

    private:

    explicit CPatcherViewBackend( const CPatcherViewSettings& settings );
    CPatcherViewBackend( const CPatcherViewBackend& src );              /**< not implemented */
    CPatcherViewBackend& operator=( const CPatcherViewBackend& src );   /**< not implemented */

    void ToRemoteEntry( const CPatcherViewRelease& release, const CORE::CString& name, const CPatcherViewIndex::SEntry* file, VFS::CVfsRemoteEntry& entry ) const;

    CPatcherViewSettings m_settings;
    CPatcherViewBlobStore m_blobStore;
    mutable MT::CMutex m_lock;
    CPatcherViewReleasePtr m_release;
    CORE::CTWeakPtr< CPatcherViewBackend, MT::CMutex > m_self;
    MT::CTAtomic< bool > m_shutdown;
    MT::CTAtomic< UInt64 > m_statCalls;
    MT::CTAtomic< UInt64 > m_listCalls;
    MT::CTAtomic< UInt64 > m_openCalls;
    MT::CTAtomic< UInt64 > m_rangeFetches;
    MT::CTAtomic< UInt64 > m_rangeBytes;
    MT::CTAtomic< UInt64 > m_bytesServed;
    MT::CTAtomic< UInt64 > m_corruptBlobs;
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

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWBACKEND_H ? */
