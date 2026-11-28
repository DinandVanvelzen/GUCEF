/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_PATCHER_TESTAPP_TESTRELEASESOURCE_H
#define GUCEF_PATCHER_TESTAPP_TESTRELEASESOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#include "gucefPATCHER_ITransferReadHook.h"
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H
#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

#include "TestScratchInstall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;

/** A file of a test release */
struct SReleaseFile
{
    CORE::CString path;
    CORE::CString content;
    bool executable;

    SReleaseFile( void ) : path(), content(), executable( false ) {}
    SReleaseFile( const CORE::CString& p, const CORE::CString& c, bool x = false ) : path( p ), content( c ), executable( x ) {}
};
typedef GUCEF::vector< SReleaseFile > TReleaseFileVector;

/** A manifest of the product and channel with one launcher-owned component "main" that holds the files */
PATCHER::CReleaseManifest MakeRelease( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files );

/** The files as the snapshot of an install would show them */
SDiskTree ExpectedTree( const TReleaseFileVector& files );

/** Text of the given length, letters chosen by the seed: built in one piece, not by appending characters */
CORE::CString MakePattern( UInt32 length, UInt32 seed );

/** Writes a file of the given size with a pattern of the seed in chunks and gives its SHA-256, without holding it in memory */
bool WritePatternFile( const CORE::CString& diskPath, UInt64 size, UInt32 seed, CORE::CString& sha256Hex );

/** Whether a file whose name ends with the suffix is below the directory of the file system */
bool HasFileWithSuffix( const CORE::CString& diskDir, const CORE::CString& suffix );

/** The files below a directory of the file system */
UInt32 CountFiles( const CORE::CString& diskDir );

/**
 *  A release view for the tests: a plain directory mounted into the VFS that holds the files of a release by their
 *  path and the manifest at .release/manifest.json (with .release/pointer.json), as vfspluginPATCHER presents one
 */
class CTestReleaseSource
{
    public:

    explicit CTestReleaseSource( const CORE::CString& name );

    bool IsMounted( void ) const;

    /** The VFS path prefix of the view */
    const CORE::CString& GetPrefix( void ) const;

    CScratchInstall& Dir( void );

    /** Writes the files and the documents of the release */
    bool Publish( const PATCHER::CReleaseManifest& manifest, const TReleaseFileVector& files, bool withPointer = true );

    /** Writes only the documents */
    bool WriteDocuments( const PATCHER::CReleaseManifest& manifest, bool withPointer = true );

    private:

    CScratchInstall m_dir;
};

/** A read hook that fails reads: the first 'failures' reads from the prefix (empty: any source) */
class CFailingReadHook : public PATCHER::ITransferReadHook
{
    public:

    CFailingReadHook( UInt32 failures, const CORE::CString& prefix );

    virtual bool OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetReads( void ) const;
    UInt32 GetFailed( void ) const;
    /** The distinct paths that were read */
    UInt32 GetDistinctPaths( void ) const;

    private:

    UInt32 m_failuresLeft;
    CORE::CString m_prefix;
    UInt32 m_reads;
    UInt32 m_failed;
    CORE::CString::StringSet m_paths;
    mutable MT::CMutex m_lock;
};

/** A read hook that calls a cancellation after the given number of reads */
class CCancellingReadHook : public PATCHER::ITransferReadHook
{
    public:

    class ICancel
    {
        public:
        virtual ~ICancel() {}
        virtual void Cancel( void ) = 0;
    };

    CCancellingReadHook( UInt32 readsBeforeCancel, ICancel* cancel );

    virtual bool OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetReads( void ) const;

    private:

    UInt32 m_readsBeforeCancel;
    ICancel* m_cancel;
    UInt32 m_reads;
    mutable MT::CMutex m_lock;
};

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_TESTAPP_TESTRELEASESOURCE_H ? */
