/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
 *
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#include "TestVfsMountLocking.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A thread that mounts a directory of the file system as an archive, once */
class CMountThread : public MT::CActiveObject
{
    public:

    CMountThread( const CORE::CString& directory, const CORE::CString& archiveName, const CORE::CString& mountPath )
        : MT::CActiveObject()
        , m_directory( directory )
        , m_archiveName( archiveName )
        , m_mountPath( mountPath )
        , m_started( 0 )
        , m_done( 0 )
        , m_mounted( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CMountThread() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsStarted( void ) const { return 0 != m_started.Load(); }
    bool IsDone( void ) const { return 0 != m_done.Load(); }
    bool IsMounted( void ) const { return 0 != m_mounted.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_started.Store( 1 );
        const bool mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_directory, m_archiveName, false, false, m_mountPath );
        m_mounted.Store( mounted ? 1 : 0 );
        m_done.Store( 1 );
        return true;
    }

    private:

    CORE::CString m_directory;
    CORE::CString m_archiveName;
    CORE::CString m_mountPath;
    MT::CTAtomic< UInt32 > m_started;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_mounted;
};

/** An archive of the file system whose load can be held at a gate, or made to fail, to stand for an archive of a remote place */
class CGatedLoadArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > entered;      /**< loads of an archive named "gated" that began */
    static MT::CTAtomic< UInt32 > open;         /**< 0 holds the loads of "gated" */
    static MT::CTAtomic< UInt32 > failLoads;    /**< 1 makes every load fail, after the gate */

    CGatedLoadArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CGatedLoadArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( settings.GetArchiveName() == "gated" )
        {
            entered.FetchAdd( 1 );
            for ( UInt32 waited=0; waited<30000 && 0 == open.Load(); ++waited )
                MT::ThreadDelay( 1 );
        }
        if ( 0 != failLoads.Load() )
            return false;
        return VFS::CFileSystemArchive::LoadArchive( settings );
    }

    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0 != failLoads.Load() ? CORE::CString( "the scripted source does not verify" ) : CORE::CString::Empty;
    }
};

MT::CTAtomic< UInt32 > CGatedLoadArchive::entered( 0 );
MT::CTAtomic< UInt32 > CGatedLoadArchive::open( 0 );
MT::CTAtomic< UInt32 > CGatedLoadArchive::failLoads( 0 );

typedef CORE::CTFactory< VFS::CArchive, CGatedLoadArchive, MT::CMutex > TGatedLoadArchiveFactory;

/** An archive of the file system that says its source is stale when it is refreshed, and counts the refreshes */
class CRefreshingArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > refreshes;
    static MT::CTAtomic< UInt32 > upToDate;

    CRefreshingArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CRefreshingArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Refresh( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        refreshes.FetchAdd( 1 );
        if ( 0 == upToDate.Load() )
        {
            failureReason = "the source is stale";
            return false;
        }
        failureReason.Clear();
        return true;
    }
};

MT::CTAtomic< UInt32 > CRefreshingArchive::refreshes( 0 );
MT::CTAtomic< UInt32 > CRefreshingArchive::upToDate( 0 );

typedef CORE::CTFactory< VFS::CArchive, CRefreshingArchive, MT::CMutex > TRefreshingArchiveFactory;

/** An archive of the file system that follows a source and says what a refresh did as a script tells it to */
class CScriptedRefreshArchive : public VFS::CFileSystemArchive
{
    public:

    static MT::CTAtomic< UInt32 > next;         /**< the VFS::TRefreshResult the next refresh answers */
    static MT::CTAtomic< UInt32 > refreshes;

    CScriptedRefreshArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CScriptedRefreshArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual VFS::TRefreshResult RefreshWithResult( CORE::CString& failureReason ) GUCEF_VIRTUAL_OVERRIDE
    {
        refreshes.FetchAdd( 1 );
        const VFS::TRefreshResult result = (VFS::TRefreshResult) next.Load();
        if ( VFS::REFRESH_FAILED == result )
            failureReason = "the scripted source cannot be reached";
        else
            failureReason.Clear();
        return result;
    }
};

MT::CTAtomic< UInt32 > CScriptedRefreshArchive::next( 0 );
MT::CTAtomic< UInt32 > CScriptedRefreshArchive::refreshes( 0 );

typedef CORE::CTFactory< VFS::CArchive, CScriptedRefreshArchive, MT::CMutex > TScriptedRefreshArchiveFactory;

/** An archive of the file system that stores a document the generic way of the archive base class: a temporary sibling and a move */
class CGenericAtomicStoreArchive : public VFS::CFileSystemArchive
{
    public:

    CGenericAtomicStoreArchive( void ) : VFS::CFileSystemArchive() {}
    virtual ~CGenericAtomicStoreArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool StoreAsFileAtomically( const VFS::CString& filePath          ,
                                        const CORE::CDynamicBuffer& data      ,
                                        const bool overwrite                  ) GUCEF_VIRTUAL_OVERRIDE
    {
        return VFS::CArchive::StoreAsFileAtomically( filePath, data, overwrite );
    }
};

typedef CORE::CTFactory< VFS::CArchive, CGenericAtomicStoreArchive, MT::CMutex > TGenericAtomicStoreArchiveFactory;

/** A thread that mounts an archive of the gated type, once */
class CGatedMountThread : public MT::CActiveObject
{
    public:

    CGatedMountThread( const CORE::CString& directory, const CORE::CString& archiveName, const CORE::CString& archiveType, const CORE::CString& mountPath )
        : MT::CActiveObject()
        , m_directory( directory )
        , m_archiveName( archiveName )
        , m_archiveType( archiveType )
        , m_mountPath( mountPath )
        , m_done( 0 )
        , m_mounted( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CGatedMountThread() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Deactivate( false, true );
    }

    bool IsDone( void ) const { return 0 != m_done.Load(); }
    bool IsMounted( void ) const { return 0 != m_mounted.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CArchiveSettings settings;
        settings.SetArchiveName( m_archiveName );
        settings.SetArchiveType( m_archiveType );
        settings.SetArchivePath( m_directory );
        settings.SetActualArchivePath( m_directory );
        settings.SetMountPath( m_mountPath );
        settings.SetWriteableRequested( true );
        m_mounted.Store( VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings ) ? 1 : 0 );
        m_done.Store( 1 );
        return true;
    }

    private:

    CORE::CString m_directory;
    CORE::CString m_archiveName;
    CORE::CString m_archiveType;
    CORE::CString m_mountPath;
    MT::CTAtomic< UInt32 > m_done;
    MT::CTAtomic< UInt32 > m_mounted;
};

/** A directory of its own in the temporary directory, removed with the object */
class CTempDir
{
    public:

    explicit CTempDir( const CORE::CString& tag )
        : m_path( CORE::CombinePath( CORE::TempDir(), "gucefvfs-" + tag + "-" + CORE::ToString( (UInt32) MT::PrecisionTickCount() ) ) )
    {
        CORE::CreateDirs( m_path );
    }
    ~CTempDir() { CORE::DeleteDir( m_path, true ); }
    const CORE::CString& GetPath( void ) const { return m_path; }

    private:

    CORE::CString m_path;
};

UInt32
CountEntries( const CORE::CString& directory )
{
    UInt32 count = 0;
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( directory ) )
    {
        do
        {
            const CORE::CString name = iterator.GetResourceName();
            if ( name != "." && name != ".." )
                ++count;
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    return count;
}

UInt64
NowMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/** The number of names the writers of the no-replace race meet at, one after the other */
const UInt32 NoReplaceRaceRounds = 40;

/**
 *  A task of the task manager that stores a document of its own under each name of a row, without overwrite: all
 *  writers wait for each other before each name, so that they store under the same name at the same time
 */
class CNoReplaceStoreWriter : public CORE::CTaskConsumer
{
    public:

    CNoReplaceStoreWriter( const CORE::CString& vfsDir, UInt32 writerId, UInt32 writerCount, MT::CTAtomic< UInt32 >* arrivals, MT::CTAtomic< UInt32 >* stores, MT::CTAtomic< UInt32 >* winners )
        : CORE::CTaskConsumer()
        , m_vfsDir( vfsDir )
        , m_writerId( writerId )
        , m_writerCount( writerCount )
        , m_arrivals( arrivals )
        , m_stores( stores )
        , m_winners( winners )
        , m_errors( 0 )
        , m_done( false )
    {GUCEF_TRACE;

    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestVfsMountLocking::CNoReplaceStoreWriter"; }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE { m_done.Store( true ); }

    static void FillDocument( CORE::CDynamicBuffer& document, UInt32 writerId )
    {GUCEF_TRACE;

        // big enough that writing and syncing it takes a while, every byte names the writer
        UInt8 block[ 1024 ];
        memset( block, (int) ( 'A' + writerId ), sizeof( block ) );
        document.Clear( true );
        for ( UInt32 i=0; i<64; ++i )
            document.Append( block, sizeof( block ) );
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CDynamicBuffer document;
        FillDocument( document, m_writerId );

        for ( UInt32 round=0; round<NoReplaceRaceRounds; ++round )
        {
            // all writers arrive before any of them stores under the name of the round
            m_arrivals[ round ].FetchAdd( 1 );
            const UInt64 deadline = NowMs() + 30000;
            UInt32 spins = 0;
            while ( m_arrivals[ round ].Load() < m_writerCount )
            {
                if ( 0 == ( ++spins % 4096 ) && NowMs() > deadline )
                {
                    m_errors.FetchAdd( 1 );
                    return true;
                }
            }

            const CORE::CString path = m_vfsDir + "race" + CORE::ToString( round ) + ".bin";
            if ( vfs.StoreAsFileAtomically( path, document, false ) )
            {
                m_stores[ round ].FetchAdd( 1 );
                m_winners[ round ].Store( m_writerId + 1 );
            }
        }
        return true;
    }

    CORE::CString m_vfsDir;
    UInt32 m_writerId;
    UInt32 m_writerCount;
    MT::CTAtomic< UInt32 >* m_arrivals;
    MT::CTAtomic< UInt32 >* m_stores;
    MT::CTAtomic< UInt32 >* m_winners;
    MT::CTAtomic< UInt32 > m_errors;
    MT::CTAtomic< bool > m_done;
};

typedef CORE::CTSharedPtr< CNoReplaceStoreWriter, MT::CMutex > TNoReplaceStoreWriterPtr;

/** An archive of the file system that stands for one of a remote place: it has the remote interface and its calls can be held at a gate, as a call waits for the network */
class CGatedRemoteArchive : public VFS::CFileSystemArchive, public VFS::CIRemoteArchive
{
    public:

    static const VFS::CString TypeName;
    static MT::CTAtomic< UInt32 > entered;      /**< the calls that reached the gate while it was closed */
    static MT::CTAtomic< UInt32 > closed;       /**< 1 holds the calls at the gate, at most 8 seconds */

    CGatedRemoteArchive( void ) : VFS::CFileSystemArchive(), VFS::CIRemoteArchive() {}
    virtual ~CGatedRemoteArchive() GUCEF_VIRTUAL_OVERRIDE {}

    static void PassGate( void )
    {
        if ( 0 == closed.Load() )
            return;
        entered.FetchAdd( 1 );
        for ( UInt32 waited=0; waited<8000 && 0 != closed.Load(); ++waited )
            MT::ThreadDelay( 1 );
    }

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }
    virtual VFS::CIRemoteArchive* GetRemoteArchiveInterface( void ) const GUCEF_VIRTUAL_OVERRIDE { return const_cast< CGatedRemoteArchive* >( this ); }

    virtual bool FileExists( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::FileExists( filePath ); }
    virtual bool DirExists( const VFS::CString& dirPath ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::DirExists( dirPath ); }
    virtual UInt64 GetFileSize( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::GetFileSize( filePath ); }
    virtual VFS::CString GetFileHash( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::GetFileHash( file ); }
    virtual VFS::CVfsDigest GetFileDigest( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::GetFileDigest( file ); }
    virtual CORE::CDateTime GetFileModificationTime( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::GetFileModificationTime( filePath ); }

    virtual bool GetFileMetaData( const VFS::CString& filePath, CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::GetFileMetaData( filePath, metaData );
    }

    virtual bool SetFileMetaData( const VFS::CString& filePath, const CORE::CResourceMetaData& metaData ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::SetFileMetaData( filePath, metaData );
    }

    virtual void GetFileList( TStringVector& outputList, const VFS::CString& mountLocation, const VFS::CString& archiveLocation, bool recursive, bool includePathInFilename, const VFS::CString::StringSet& nameFilters, UInt32 maxListEntries ) const GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        VFS::CFileSystemArchive::GetFileList( outputList, mountLocation, archiveLocation, recursive, includePathInFilename, nameFilters, maxListEntries );
    }

    virtual void GetDirList( TStringVector& outputList, const VFS::CString& mountLocation, const VFS::CString& archiveLocation, bool recursive, bool includeParentDirInName, const VFS::CString::StringSet& nameFilters, UInt32 maxListEntries ) const GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        VFS::CFileSystemArchive::GetDirList( outputList, mountLocation, archiveLocation, recursive, includeParentDirInName, nameFilters, maxListEntries );
    }

    virtual VFS::TBasicVfsResourcePtr GetFile( const VFS::CString& file, const char* mode, const UInt32 memLoadSize, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::GetFile( file, mode, memLoadSize, overwrite );
    }

    virtual VFS::TBasicVfsResourcePtr GetFileAs( const VFS::CString& file, const CORE::CResourceMetaData& metaData, const char* mode, const UInt32 memLoadSize, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::GetFileAs( file, metaData, mode, memLoadSize, overwrite );
    }

    virtual bool StoreAsFile( const CORE::CString& filepath, const CORE::CDynamicBuffer& data, const CORE::UInt64 offset, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::StoreAsFile( filepath, data, offset, overwrite );
    }

    virtual bool StoreAsFileAtomically( const VFS::CString& filePath, const CORE::CDynamicBuffer& data, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CFileSystemArchive::StoreAsFileAtomically( filePath, data, overwrite );
    }

    virtual bool DeleteFile( const VFS::CString& filePath ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::DeleteFile( filePath ); }
    virtual bool MoveFile( const VFS::CString& oldFilePath, const VFS::CString& newFilePath, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::MoveFile( oldFilePath, newFilePath, overwrite ); }
    virtual bool MoveFileAtomically( const VFS::CString& oldFilePath, const VFS::CString& newFilePath, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::MoveFileAtomically( oldFilePath, newFilePath, overwrite ); }
    virtual bool CreateDir( const VFS::CString& dirPath ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::CreateDir( dirPath ); }
    virtual bool DeleteDir( const VFS::CString& dirPath, bool deleteContents ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::DeleteDir( dirPath, deleteContents ); }
    virtual bool MoveDir( const VFS::CString& oldDirPath, const VFS::CString& newDirPath ) GUCEF_VIRTUAL_OVERRIDE { PassGate(); return VFS::CFileSystemArchive::MoveDir( oldDirPath, newDirPath ); }

    virtual VFS::CVfsCallResult FetchFile( const CORE::CString& path, const VFS::CVfsFetchRequest& options, VFS::CVfsFetchProgress& progress ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND );
    }

    virtual VFS::CVfsCallResult FetchDirectory( const CORE::CString& dir, bool recursive, UInt32 maxDirectories, VFS::CVfsFetchProgress& progress ) GUCEF_VIRTUAL_OVERRIDE
    {
        PassGate();
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND );
    }

    virtual VFS::CVfsCallResult GetLastResult( void ) const GUCEF_VIRTUAL_OVERRIDE { return VFS::CVfsCallResult(); }
    virtual EMetadataState GetMetadataState( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE { return METADATA_UNKNOWN; }
    virtual void InvalidateMetadata( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void InvalidateMetadata( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void NoteFileDigest( const CORE::CString& path, const VFS::CVfsDigest& digest, const CORE::CString& revision ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void ForgetFileDigests( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetFileCacheState( const CORE::CString& path, VFS::CVfsCacheState& state ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetFilePinned( const CORE::CString& path, bool pinned ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void GetRemoteStatistics( VFS::CVfsRemoteStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE {}
};

const VFS::CString CGatedRemoteArchive::TypeName = "gatedremotearchive";
MT::CTAtomic< UInt32 > CGatedRemoteArchive::entered( 0 );
MT::CTAtomic< UInt32 > CGatedRemoteArchive::closed( 0 );

typedef CORE::CTFactory< VFS::CArchive, CGatedRemoteArchive, MT::CMutex > TGatedRemoteArchiveFactory;

/** One synchronous call of the VFS on the files of the gated archive, run on a thread of a pool of the task manager */
class CSyncVfsCall : public VFS::CIVfsAsyncCall
{
    public:

    enum EKind
    {
        KIND_FILEEXISTS = 0,
        KIND_DIREXISTS,
        KIND_FILESIZE,
        KIND_FILEHASH,
        KIND_FILEDIGEST,
        KIND_MODIFICATIONTIME,
        KIND_GETMETADATA,
        KIND_SETMETADATA,
        KIND_GETFILELIST,
        KIND_GETDIRLIST,
        KIND_GETFILE,
        KIND_GETFILEAS,
        KIND_FETCHFILE,
        KIND_FETCHDIRECTORY,
        KIND_STOREASFILE,
        KIND_STOREASFILEATOMICALLY,
        KIND_MOVEFILE,
        KIND_DELETEFILE,
        KIND_CREATEDIR,
        KIND_DELETEDIR,
        KIND_MOVEDIR
    };

    static const char* NameOf( EKind kind )
    {
        static const char* const names[] = { "FileExists", "DirExists", "GetFileSize", "GetFileHash", "GetFileDigest", "GetFileModificationTime",
                                             "GetFileMetaData", "SetFileMetaData", "GetFileList", "GetDirList", "GetFile", "GetFileAs", "FetchFile",
                                             "FetchDirectory", "StoreAsFile", "StoreAsFileAtomically", "MoveFile", "DeleteFile", "CreateDir",
                                             "DeleteDir", "MoveDir" };
        return names[ kind ];
    }

    MT::CTAtomic< UInt32 > finished;
    MT::CTAtomic< UInt32 > succeeded;       /**< what the call of the VFS says, as the case defines it for the call */

    explicit CSyncVfsCall( EKind kind ) : VFS::CIVfsAsyncCall(), finished( 0 ), succeeded( 0 ), m_kind( kind ) {}

    virtual void Run( const VFS::CIVfsCancelSource& cancel ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString file = "/gatedremote/a.txt";
        const CORE::CString dir = "/gatedremote/sub/";
        bool ok = false;
        try
        {
            switch ( m_kind )
            {
                case KIND_FILEEXISTS: ok = vfs.FileExists( file ); break;
                case KIND_DIREXISTS: ok = vfs.DirExists( dir ); break;
                case KIND_FILESIZE: ok = 5 == vfs.GetFileSize( file ); break;
                case KIND_FILEHASH: ok = !vfs.GetFileHash( file ).IsNULLOrEmpty(); break;
                case KIND_FILEDIGEST: { VFS::CVfsDigest digest; ok = vfs.GetFileDigest( file, digest ); break; }
                case KIND_MODIFICATIONTIME: ok = vfs.GetFileModificationTime( file ).ToUnixEpochBasedTicksInMillisecs() != CORE::CDateTime().ToUnixEpochBasedTicksInMillisecs(); break;
                case KIND_GETMETADATA: { CORE::CResourceMetaData metaData; ok = vfs.GetFileMetaData( file, metaData ); break; }
                case KIND_SETMETADATA: { CORE::CResourceMetaData metaData; vfs.SetFileMetaData( file, metaData ); ok = true; break; }
                case KIND_GETFILELIST:
                {
                    VFS::CVFS::TStringVector names;
                    vfs.GetFileList( names, "/gatedremote/", false, false, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
                    ok = ContainsName( names, "a.txt" );
                    break;
                }
                case KIND_GETDIRLIST:
                {
                    VFS::CVFS::TStringVector names;
                    vfs.GetDirList( names, "/gatedremote/", false, false, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
                    ok = ContainsName( names, "sub" );
                    break;
                }
                case KIND_GETFILE: { VFS::TBasicVfsResourcePtr resource = vfs.GetFile( file, "rb", false ); ok = !resource.IsNULL(); break; }
                case KIND_GETFILEAS: { CORE::CResourceMetaData metaData; VFS::TBasicVfsResourcePtr resource = vfs.GetFileAs( file, metaData, "rb", false ); ok = true; break; }
                case KIND_FETCHFILE: { VFS::CVfsFetchRequest request; VFS::CVfsFetchProgress progress; vfs.FetchFile( file, request, progress ); ok = true; break; }
                case KIND_FETCHDIRECTORY: { VFS::CVfsFetchProgress progress; vfs.FetchDirectory( dir, false, 1, progress ); ok = true; break; }
                case KIND_STOREASFILE: { CORE::CDynamicBuffer data; data.CopyFrom( 4, "data" ); ok = vfs.StoreAsFile( "/gatedremote/stored.bin", data, 0, true ); break; }
                case KIND_STOREASFILEATOMICALLY: { CORE::CDynamicBuffer data; data.CopyFrom( 4, "data" ); ok = vfs.StoreAsFileAtomically( "/gatedremote/atomic.bin", data, true ); break; }
                case KIND_MOVEFILE: ok = vfs.MoveFile( file, "/gatedremote/moved.txt", true ); break;
                case KIND_DELETEFILE: ok = vfs.DeleteFile( file, false ); break;
                case KIND_CREATEDIR: ok = vfs.CreateDir( "/gatedremote/newdir/" ); break;
                case KIND_DELETEDIR: ok = vfs.DeleteDir( dir, true ); break;
                case KIND_MOVEDIR: ok = vfs.MoveDir( dir, "/gatedremote/sub2/" ); break;
            }
        }
        catch ( ... )
        {
            ok = false;
        }
        succeeded.Store( ok ? 1 : 0 );
        finished.Store( 1 );
    }

    private:

    static bool ContainsName( const VFS::CVFS::TStringVector& names, const CORE::CString& name )
    {
        for ( size_t i=0; i<names.size(); ++i )
            if ( names[ i ].HasSubstr( name ) >= 0 )
                return true;
        return false;
    }

    EKind m_kind;
};

typedef CORE::CTSharedPtr< CSyncVfsCall, MT::CMutex > CSyncVfsCallPtr;

/** What happened to a mount and an unmount while a synchronous call of the VFS waited in a remote archive */
struct SBlockedCallOutcome
{
    SBlockedCallOutcome( void ) : reachedGate( false ), mounted( false ), unmounted( false ), elapsedMs( 0 ), ended( false ), succeeded( false ) {}

    bool reachedGate;       /**< the call is inside the remote archive, held at its gate */
    bool mounted;           /**< another archive was mounted meanwhile */
    bool unmounted;         /**< and unmounted again */
    UInt64 elapsedMs;       /**< what both took */
    bool ended;             /**< the call ended after the gate opened */
    bool succeeded;
};

/**
 *  Mounts a gated remote archive on a directory with a file, a directory and a file in it, holds its calls at the gate, runs the call
 *  on a thread of a pool and, while it waits there, mounts and unmounts another archive on this thread
 */
SBlockedCallOutcome
RunCallAtGate( CSyncVfsCall::EKind kind )
{
    SBlockedCallOutcome outcome;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    CTempDir remoteDir( "gatedremote" );
    CTempDir otherDir( "gatedother" );
    CORE::WriteStringAsTextFile( CORE::CombinePath( remoteDir.GetPath(), "a.txt" ), "hello" );
    CORE::CreateDirs( CORE::CombinePath( remoteDir.GetPath(), "sub" ) );
    CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( remoteDir.GetPath(), "sub" ), "b.txt" ), "world" );

    VFS::CArchiveSettings settings;
    settings.SetArchiveName( "GatedRemote" );
    settings.SetArchiveType( CGatedRemoteArchive::TypeName );
    settings.SetArchivePath( remoteDir.GetPath() );
    settings.SetActualArchivePath( remoteDir.GetPath() );
    settings.SetMountPath( "/gatedremote/" );
    settings.SetWriteableRequested( true );
    if ( !vfs.MountArchive( settings ) )
        return outcome;

    CGatedRemoteArchive::entered.Store( 0 );
    CGatedRemoteArchive::closed.Store( 1 );

    CSyncVfsCallPtr call( GUCEF_NEW CSyncVfsCall( kind ) );
    CORE::CFutureResult future = VFS::CVfsAsyncCallTaskConsumer::Queue( "gucefvfs-mountlocking-calls", 1, call );
    if ( future.HasAFuture() )
    {
        for ( UInt32 waited=0; waited<5000 && 0 == CGatedRemoteArchive::entered.Load(); ++waited )
            MT::ThreadDelay( 1 );
        outcome.reachedGate = CGatedRemoteArchive::entered.Load() > 0;

        if ( outcome.reachedGate )
        {
            // the call waits in the remote archive: a mount and an unmount, which need the writer lock, must not wait for it
            const UInt64 start = NowMs();
            outcome.mounted = vfs.AddRoot( otherDir.GetPath(), "GatedOther", false, false, "gatedother" );
            outcome.unmounted = vfs.UnmountArchiveByName( "GatedOther" );
            outcome.elapsedMs = NowMs() - start;
        }

        CGatedRemoteArchive::closed.Store( 0 );
        for ( UInt32 waited=0; waited<10000 && 0 == call->finished.Load(); ++waited )
            MT::ThreadDelay( 1 );
        outcome.ended = 0 != call->finished.Load();
        outcome.succeeded = 0 != call->succeeded.Load();
        for ( UInt32 waited=0; waited<10000 && !future.IsReady(); ++waited )
            MT::ThreadDelay( 1 );
    }
    CGatedRemoteArchive::closed.Store( 0 );
    vfs.UnmountArchiveByName( "GatedOther" );
    vfs.UnmountArchiveByName( "GatedRemote" );
    return outcome;
}

/** The checks of one call: it reached the gate, a mount and an unmount went through promptly while it waited there, and it ended well */
void
CheckCallAtGate( CSyncVfsCall::EKind kind, bool expectSuccess )
{
    const SBlockedCallOutcome outcome = RunCallAtGate( kind );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsMountLocking: " << CSyncVfsCall::NameOf( kind ) << ": a mount and an unmount took " << outcome.elapsedMs << " ms while the call waited in a remote archive" );
    ASSERT_TRUE( outcome.reachedGate );
    ASSERT_TRUE( outcome.mounted );
    ASSERT_TRUE( outcome.unmounted );
    ASSERT_TRUE( outcome.elapsedMs < 2000 );
    ASSERT_TRUE( outcome.ended );
    if ( expectSuccess )
        ASSERT_TRUE( outcome.succeeded );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformVfsMountLockingTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "VfsMountLocking" );

    GUCEF_TESTFW_TESTCASE( "Mount: a file system archive whose directory watcher waits for the pulse generator does not hold the VFS; the thread that holds the pulse generator reads the VFS meanwhile, and the mount completes once it lets go" )
    try
    {
        const CORE::CString directory = CORE::CombinePath( CORE::TempDir(), "gucefvfs-mountlocking-" + CORE::ToString( (UInt32) MT::PrecisionTickCount() ) );
        ASSERT_TRUE( CORE::CreateDirs( directory ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        CMountThread mount( directory, "MountLockingTest", "mountlockingtest" );
        UInt64 readMs = 0;
        bool otherMountFound = true;
        {
            // this thread holds the pulse generator as the pulse thread does while it notifies
            CORE::CNotifierScopeLock pulseLock( pulse.GetPointerAlways() );
            ASSERT_TRUE( mount.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && !mount.IsStarted(); waited += 5 )
                MT::ThreadDelay( 5 );
            // the mount is now making its archive, whose watcher waits for the lock this thread holds
            MT::ThreadDelay( 300 );
            ASSERT_FALSE( mount.IsDone() );
            const UInt64 start = NowMs();
            otherMountFound = vfs.IsMountedArchive( "/nosuchmountlockingtest/" );
            readMs = NowMs() - start;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsMountLocking: a read of the VFS while a mount waited for the pulse generator took " << readMs << " ms" );
        ASSERT_FALSE( otherMountFound );
        ASSERT_TRUE( readMs < 5000 );

        // let go: the mount completes
        for ( UInt32 waited=0; waited<30000 && !mount.IsDone(); waited += 5 )
            MT::ThreadDelay( 5 );
        ASSERT_TRUE( mount.IsDone() && mount.IsMounted() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountLockingTest" ) );
        CORE::DeleteDir( directory, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: an archive that is slow to load does not hold the VFS: another mount completes and the VFS is read meanwhile, the slow one is published when it has loaded" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::entered.Store( 0 );
        CGatedLoadArchive::open.Store( 0 );
        CGatedLoadArchive::failLoads.Store( 0 );
        CTempDir slowDir( "slowmount" );
        CTempDir fastDir( "fastmount" );

        {
            CGatedMountThread slowMount( slowDir.GetPath(), "gated", "gatedloadarchive", "/gatedmount/" );
            ASSERT_TRUE( slowMount.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && 0 == CGatedLoadArchive::entered.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( 1 == CGatedLoadArchive::entered.Load() );

            // the slow archive is loading and holds the gate: it is on its way, not mounted
            ASSERT_TRUE( 1 == vfs.GetPendingMountCount() );
            ASSERT_FALSE( slowMount.IsDone() );

            // the other mount completes meanwhile, and so do reads and an unmount of it
            const UInt64 start = NowMs();
            ASSERT_TRUE( vfs.AddRoot( fastDir.GetPath(), "FastWhileSlow", false, false, "fastwhileslow" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/fastwhileslow/" ) );
            ASSERT_FALSE( vfs.IsMountedArchive( "/gatedmount/" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "FastWhileSlow" ) );
            const UInt64 elapsedMs = NowMs() - start;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VfsMountLocking: a mount, a read and an unmount took " << elapsedMs << " ms while another mount was loading" );
            ASSERT_TRUE( elapsedMs < 5000 );
            ASSERT_FALSE( slowMount.IsDone() );
            ASSERT_TRUE( 1 == vfs.GetPendingMountCount() );

            // the gate opens: the slow archive is published
            CGatedLoadArchive::open.Store( 1 );
            for ( UInt32 waited=0; waited<30000 && !slowMount.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( slowMount.IsDone() && slowMount.IsMounted() );
            ASSERT_TRUE( 0 == vfs.GetPendingMountCount() );
            ASSERT_TRUE( vfs.IsMountedArchive( "/gatedmount/" ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        }
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gated" ) );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: two mounts that load at the same time both complete, and a mount whose load fails is not mounted" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::entered.Store( 0 );
        CGatedLoadArchive::open.Store( 0 );
        CGatedLoadArchive::failLoads.Store( 0 );
        CTempDir dirOne( "twomounts1" );
        CTempDir dirTwo( "twomounts2" );

        {
            // both of the same type, both held at the gate by their name; the second is not named "gated" and loads at once
            CGatedMountThread first( dirOne.GetPath(), "gated", "gatedloadarchive", "/gatedfirst/" );
            ASSERT_TRUE( first.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && 0 == CGatedLoadArchive::entered.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            CGatedMountThread second( dirTwo.GetPath(), "notgated", "gatedloadarchive", "/gatedsecond/" );
            ASSERT_TRUE( second.Activate( GUCEF_NULL, 1, 1 ) );
            for ( UInt32 waited=0; waited<5000 && !second.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( second.IsDone() && second.IsMounted() );
            ASSERT_FALSE( first.IsDone() );
            CGatedLoadArchive::open.Store( 1 );
            for ( UInt32 waited=0; waited<30000 && !first.IsDone(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( first.IsDone() && first.IsMounted() );
        }
        ASSERT_TRUE( vfs.IsMountedArchive( "/gatedfirst/" ) && vfs.IsMountedArchive( "/gatedsecond/" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gated" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "notgated" ) );

        // a load that fails: nothing is mounted, nothing stays pending, the reason is kept
        CGatedLoadArchive::failLoads.Store( 1 );
        CTempDir dirFail( "failmount" );
        CGatedMountThread failing( dirFail.GetPath(), "notgated", "gatedloadarchive", "/gatedfail/" );
        ASSERT_TRUE( failing.Activate( GUCEF_NULL, 1, 1 ) );
        for ( UInt32 waited=0; waited<5000 && !failing.IsDone(); waited += 2 )
            MT::ThreadDelay( 2 );
        ASSERT_TRUE( failing.IsDone() && !failing.IsMounted() );
        ASSERT_FALSE( vfs.IsMountedArchive( "/gatedfail/" ) );
        ASSERT_TRUE( 0 == vfs.GetPendingMountCount() );
        CGatedLoadArchive::failLoads.Store( 0 );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: the reason of a refused mount is kept: no factory, a load that fails, a sealed prefix; a mount that succeeds clears it" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "mountreason" );

        // nothing yet
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "MountReasonFirst", false, false, "mountreasonfirst" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountReasonFirst" ) );

        // an archive type nobody made a factory for
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonNoFactory", false, false, "mountreasonnofactory", "no-such-archive-type" ) );
        const CORE::CString noFactory = vfs.GetLastMountFailureReason();
        ASSERT_TRUE( noFactory.HasSubstr( "no-such-archive-type" ) >= 0 );

        // an archive that does not load
        TGatedLoadArchiveFactory factory;
        vfs.RegisterArchiveFactory( "gatedloadarchive", factory );
        CGatedLoadArchive::failLoads.Store( 1 );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonFails", false, false, "mountreasonfails", "gatedloadarchive" ) );
        const CORE::CString loadFailed = vfs.GetLastMountFailureReason();
        ASSERT_TRUE( loadFailed.HasSubstr( "Failed to load" ) >= 0 && loadFailed.HasSubstr( "gatedloadarchive" ) >= 0 );
        ASSERT_TRUE( loadFailed != noFactory );
        // what the archive knows of its own failure is part of the reason
        ASSERT_TRUE( loadFailed.HasSubstr( "the scripted source does not verify" ) >= 0 );
        CGatedLoadArchive::failLoads.Store( 0 );

        // a path that is sealed for another type
        ASSERT_TRUE( vfs.SealPrefix( "/mountreasonsealed/", "somethingelse" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "MountReasonSealed", false, false, "mountreasonsealed/inside" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "sealed" ) >= 0 );
        ASSERT_TRUE( vfs.UnsealPrefix( "/mountreasonsealed/" ) );

        // a mount that works clears it
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "MountReasonLast", false, false, "mountreasonlast" ) );
        ASSERT_TRUE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "MountReasonLast" ) );
        vfs.UnregisterArchiveFactory( "gatedloadarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Refresh: an archive without a source to follow succeeds, an archive that cannot bring itself up to date says why, an unknown mount is refused" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "refresh" );
        TRefreshingArchiveFactory factory;
        vfs.RegisterArchiveFactory( "refreshingarchive", factory );

        // the file system has nothing to re-index
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "RefreshPlain", false, false, "refreshplain" ) );
        CORE::CString reason( "stale text" );
        ASSERT_TRUE( vfs.RefreshArchive( "RefreshPlain", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "RefreshPlain" ) );

        // an archive that follows a source
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "RefreshFollowing", false, false, "refreshfollowing", "refreshingarchive" ) );
        CRefreshingArchive::refreshes.Store( 0 );
        CRefreshingArchive::upToDate.Store( 0 );
        ASSERT_FALSE( vfs.RefreshArchive( "RefreshFollowing", reason ) );
        ASSERT_TRUE( reason == "the source is stale" );
        ASSERT_TRUE( 1 == CRefreshingArchive::refreshes.Load() );
        CRefreshingArchive::upToDate.Store( 1 );
        ASSERT_TRUE( vfs.RefreshArchive( "RefreshFollowing", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == CRefreshingArchive::refreshes.Load() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "RefreshFollowing" ) );

        // a mount that is not there
        ASSERT_FALSE( vfs.RefreshArchive( "RefreshNotMounted", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "RefreshNotMounted" ) >= 0 );
        vfs.UnregisterArchiveFactory( "refreshingarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RefreshWithResult: unsupported, unchanged, changed and failed are told apart, the bool form maps them, an archive that only has the bool form is still asked" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "refreshresult" );
        TScriptedRefreshArchiveFactory scriptedFactory;
        vfs.RegisterArchiveFactory( "scriptedrefresharchive", scriptedFactory );
        TRefreshingArchiveFactory legacyFactory;
        vfs.RegisterArchiveFactory( "refreshingarchive", legacyFactory );

        // an archive that follows no source
        CORE::CString reason( "stale text" );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultPlain", false, false, "resultplain" ) );
        ASSERT_TRUE( VFS::REFRESH_UNSUPPORTED == vfs.RefreshArchiveWithResult( "ResultPlain", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultPlain" ) );

        // an archive that follows a source, with every answer it has
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultScripted", false, false, "resultscripted", "scriptedrefresharchive" ) );
        CScriptedRefreshArchive::refreshes.Store( 0 );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_UNCHANGED );
        ASSERT_TRUE( VFS::REFRESH_UNCHANGED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_CHANGED );
        ASSERT_TRUE( VFS::REFRESH_CHANGED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_UNSUPPORTED );
        ASSERT_TRUE( VFS::REFRESH_UNSUPPORTED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( vfs.RefreshArchive( "ResultScripted", reason ) );
        CScriptedRefreshArchive::next.Store( VFS::REFRESH_FAILED );
        ASSERT_TRUE( VFS::REFRESH_FAILED == vfs.RefreshArchiveWithResult( "ResultScripted", reason ) );
        ASSERT_TRUE( reason == "the scripted source cannot be reached" );
        ASSERT_FALSE( vfs.RefreshArchive( "ResultScripted", reason ) );
        ASSERT_TRUE( reason == "the scripted source cannot be reached" );
        ASSERT_TRUE( 8 == CScriptedRefreshArchive::refreshes.Load() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultScripted" ) );

        // an archive that only has the bool form: it is asked through it and a failure stays a failure
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "ResultLegacy", false, false, "resultlegacy", "refreshingarchive" ) );
        CRefreshingArchive::upToDate.Store( 0 );
        ASSERT_FALSE( vfs.RefreshArchive( "ResultLegacy", reason ) );
        ASSERT_TRUE( reason == "the source is stale" );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "ResultLegacy" ) );

        // a mount that is not there
        ASSERT_TRUE( VFS::REFRESH_FAILED == vfs.RefreshArchiveWithResult( "ResultNotMounted", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "ResultNotMounted" ) >= 0 );
        vfs.UnregisterArchiveFactory( "scriptedrefresharchive" );
        vfs.UnregisterArchiveFactory( "refreshingarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StoreAsFileAtomically: a document is stored whole, replaced whole, an existing file is kept without overwrite, nothing else is left in the directory" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGenericAtomicStoreArchiveFactory genericFactory;
        vfs.RegisterArchiveFactory( "genericatomicarchive", genericFactory );

        // the file system archive (a temporary file beside the target, synced, renamed) and the generic way of the archive
        // base class (a temporary sibling written through StoreAsFile and moved) give the same outcome
        const char* archiveTypes[ 2 ] = { "filesystem", "genericatomicarchive" };
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CTempDir directory( "atomicstore" );
            const CORE::CString name = CORE::CString( "AtomicStore" ) + CORE::ToString( variant );
            const CORE::CString mount = CORE::CString( "atomicstore" ) + CORE::ToString( variant ) + "/";
            ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), name, true, false, mount, ( 0 == variant ? VFS::CVFS::FileSystemArchiveTypeName : CORE::CString( archiveTypes[ variant ] ) ) ) );

            CORE::CDynamicBuffer first;
            first.Append( "first version", 13 );
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", first ) );
            CORE::CDynamicBuffer loaded;
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 13 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "first version", 13 ) );

            CORE::CDynamicBuffer second;
            second.Append( "second", 6 );
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", second ) );
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 6 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "second", 6 ) );

            // an existing file is not replaced when that is not wanted
            CORE::CDynamicBuffer third;
            third.Append( "third", 5 );
            ASSERT_FALSE( vfs.StoreAsFileAtomically( "/" + mount + "docs/target.json", third, false ) );
            loaded.Clear( true );
            ASSERT_TRUE( vfs.LoadFile( loaded, "/" + mount + "docs/target.json", "rb" ) && 6 == loaded.GetDataSize() && 0 == memcmp( loaded.GetConstBufferPtr(), "second", 6 ) );

            // a new file without overwrite
            ASSERT_TRUE( vfs.StoreAsFileAtomically( "/" + mount + "docs/other.json", third, false ) );
            ASSERT_TRUE( vfs.FileExists( "/" + mount + "docs/other.json" ) );

            // only the two documents are in the directory: no temporary file is left
            ASSERT_TRUE( 2 == CountEntries( CORE::CombinePath( directory.GetPath(), "docs" ) ) );

            // a path that no writeable mount serves
            ASSERT_FALSE( vfs.StoreAsFileAtomically( "/nosuchatomicmount/file.json", first ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( name ) );
        }
        vfs.UnregisterArchiveFactory( "genericatomicarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StoreAsFileAtomically without overwrite: of writers that store under one name at the same time exactly one succeeds and the file is its document, whole" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGenericAtomicStoreArchiveFactory genericFactory;
        vfs.RegisterArchiveFactory( "genericatomicarchive", genericFactory );

        // the threads are tasks of the task manager, like every thread
        CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "VfsNoReplaceRace" );
        ASSERT_FALSE( threadPool.IsNULL() );

        const UInt32 writerCount = 4;
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CTempDir directory( "noreplacerace" );
            const CORE::CString name = CORE::CString( "NoReplaceRace" ) + CORE::ToString( variant );
            const CORE::CString mount = CORE::CString( "noreplacerace" ) + CORE::ToString( variant ) + "/";
            ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), name, true, false, mount, ( 0 == variant ? VFS::CVFS::FileSystemArchiveTypeName : CORE::CString( "genericatomicarchive" ) ) ) );

            MT::CTAtomic< UInt32 > arrivals[ NoReplaceRaceRounds ];
            MT::CTAtomic< UInt32 > stores[ NoReplaceRaceRounds ];
            MT::CTAtomic< UInt32 > winners[ NoReplaceRaceRounds ];
            TNoReplaceStoreWriterPtr writers[ writerCount ];
            for ( UInt32 i=0; i<writerCount; ++i )
            {
                writers[ i ] = TNoReplaceStoreWriterPtr( GUCEF_NEW CNoReplaceStoreWriter( "/" + mount, i, writerCount, arrivals, stores, winners ) );
                ASSERT_FALSE( threadPool->StartTaskWithConsumer( writers[ i ] ).HasNoFuture() );
            }
            for ( UInt32 i=0; i<writerCount; ++i )
            {
                for ( Int32 waited=0; !writers[ i ]->m_done.Load() && waited<120000; waited+=5 )
                    MT::PrecisionDelay( 5 );
                ASSERT_TRUE( writers[ i ]->m_done.Load() );
                ASSERT_TRUE( 0 == writers[ i ]->m_errors.Load() );
            }

            UInt32 roundsWithMoreThanOneStore = 0;
            UInt32 roundsWithForeignContent = 0;
            for ( UInt32 round=0; round<NoReplaceRaceRounds; ++round )
            {
                if ( 1 != stores[ round ].Load() )
                    ++roundsWithMoreThanOneStore;

                // the file holds the document of the writer that was told it stored it
                CORE::CDynamicBuffer expected;
                const UInt32 winner = winners[ round ].Load();
                CNoReplaceStoreWriter::FillDocument( expected, 0 < winner ? winner - 1 : 0 );
                CORE::CDynamicBuffer loaded;
                if ( 0 == winner || !vfs.LoadFile( loaded, "/" + mount + "race" + CORE::ToString( round ) + ".bin", "rb" ) ||
                     loaded.GetDataSize() != expected.GetDataSize() || 0 != memcmp( loaded.GetConstBufferPtr(), expected.GetConstBufferPtr(), expected.GetDataSize() ) )
                    ++roundsWithForeignContent;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "No-replace race, variant " << variant << ": " << roundsWithMoreThanOneStore << " of " << NoReplaceRaceRounds <<
                       " names were stored by more than one writer, " << roundsWithForeignContent << " hold another document than the one of the writer told it stored it" );
            ASSERT_TRUE( 0 == roundsWithMoreThanOneStore );
            ASSERT_TRUE( 0 == roundsWithForeignContent );

            // only the documents are in the directory: no temporary file is left by the writers that lost
            ASSERT_TRUE( NoReplaceRaceRounds == CountEntries( directory.GetPath() ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( name ) );
        }
        vfs.UnregisterArchiveFactory( "genericatomicarchive" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Storage: the free space and the volume of a VFS path that a file system archive serves, also for a path that is not there yet" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "storage" );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "StorageProbe", true, false, "storageprobe" ) );

        CORE::CString nativePath;
        ASSERT_TRUE( vfs.GetNativePath( "/storageprobe/not/yet/there.bin", nativePath, true ) );
        ASSERT_TRUE( nativePath.HasSubstr( directory.GetPath() ) == 0 );
        ASSERT_TRUE( nativePath.HasSubstr( "there.bin" ) >= 0 );

        UInt64 freeBytes = 0;
        ASSERT_TRUE( vfs.GetFreeStorageSpace( "/storageprobe/not/yet/there.bin", freeBytes ) );
        ASSERT_TRUE( freeBytes > 0 );

        // the same volume as the directory itself
        CORE::CString volumeOfPath;
        CORE::CString volumeOfDirectory;
        ASSERT_TRUE( vfs.GetStorageVolumeId( "/storageprobe/not/yet/there.bin", volumeOfPath ) );
        ASSERT_TRUE( CORE::GetStorageVolumeIdOfPath( directory.GetPath(), volumeOfDirectory ) );
        ASSERT_TRUE( volumeOfPath == volumeOfDirectory );

        // a read only mount is no place to write to, the root of the mount is a directory
        ASSERT_TRUE( vfs.GetStorageVolumeId( "/storageprobe/", volumeOfPath ) && volumeOfPath == volumeOfDirectory );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "StorageProbe" ) );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "StorageProbeReadOnly", false, false, "storageprobero" ) );
        ASSERT_FALSE( vfs.GetFreeStorageSpace( "/storageprobero/not/yet/there.bin", freeBytes, true ) );
        ASSERT_TRUE( vfs.GetFreeStorageSpace( "/storageprobero/not/yet/there.bin", freeBytes, false ) && freeBytes > 0 );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "StorageProbeReadOnly" ) );

        // nothing serves it
        ASSERT_FALSE( vfs.GetFreeStorageSpace( "/nosuchstoragemount/file.bin", freeBytes ) );
        ASSERT_TRUE( 0 == freeBytes );
        ASSERT_FALSE( vfs.GetStorageVolumeId( "/nosuchstoragemount/file.bin", volumeOfPath ) );
        ASSERT_TRUE( volumeOfPath.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Seal: a sealed prefix with a character that is more than one byte is matched by its bytes" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CTempDir directory( "sealutf8" );

        // the prefix has a two byte character: inside it a mount of another type is refused, beside it one is accepted
        ASSERT_TRUE( vfs.SealPrefix( "/s\xC3\xA9" "al/", "somethingelse" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "SealUtf8Inside", false, false, "s\xC3\xA9" "al/a" ) );
        ASSERT_FALSE( vfs.AddRoot( directory.GetPath(), "SealUtf8Deep", false, false, "s\xC3\xA9" "al/a/b" ) );
        ASSERT_TRUE( vfs.AddRoot( directory.GetPath(), "SealUtf8Beside", false, false, "s\xC3\xA9" "alx" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "SealUtf8Beside" ) );
        ASSERT_TRUE( vfs.UnsealPrefix( "/s\xC3\xA9" "al/" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote archive calls: a synchronous existence, size, hash, digest, time or meta data call that waits in a remote archive does not hold the VFS: a mount and an unmount complete meanwhile" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedRemoteArchiveFactory factory;
        vfs.RegisterArchiveFactory( CGatedRemoteArchive::TypeName, factory );
        CheckCallAtGate( CSyncVfsCall::KIND_FILEEXISTS, true );
        CheckCallAtGate( CSyncVfsCall::KIND_DIREXISTS, true );
        CheckCallAtGate( CSyncVfsCall::KIND_FILESIZE, true );
        CheckCallAtGate( CSyncVfsCall::KIND_FILEHASH, true );
        CheckCallAtGate( CSyncVfsCall::KIND_FILEDIGEST, true );
        CheckCallAtGate( CSyncVfsCall::KIND_MODIFICATIONTIME, true );
        CheckCallAtGate( CSyncVfsCall::KIND_GETMETADATA, true );
        CheckCallAtGate( CSyncVfsCall::KIND_SETMETADATA, false );
        vfs.UnregisterArchiveFactory( CGatedRemoteArchive::TypeName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote archive calls: a synchronous list call that waits in a remote archive does not hold the VFS: a mount and an unmount complete meanwhile, and the list is complete when the call ends" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedRemoteArchiveFactory factory;
        vfs.RegisterArchiveFactory( CGatedRemoteArchive::TypeName, factory );
        CheckCallAtGate( CSyncVfsCall::KIND_GETFILELIST, true );
        CheckCallAtGate( CSyncVfsCall::KIND_GETDIRLIST, true );
        CheckCallAtGate( CSyncVfsCall::KIND_FETCHDIRECTORY, false );
        vfs.UnregisterArchiveFactory( CGatedRemoteArchive::TypeName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote archive calls: a synchronous call that gets or fetches a file and waits in a remote archive does not hold the VFS: a mount and an unmount complete meanwhile, and the file is delivered when the call ends" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedRemoteArchiveFactory factory;
        vfs.RegisterArchiveFactory( CGatedRemoteArchive::TypeName, factory );
        CheckCallAtGate( CSyncVfsCall::KIND_GETFILE, true );
        CheckCallAtGate( CSyncVfsCall::KIND_GETFILEAS, false );
        CheckCallAtGate( CSyncVfsCall::KIND_FETCHFILE, false );
        vfs.UnregisterArchiveFactory( CGatedRemoteArchive::TypeName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Remote archive calls: a synchronous store, move, delete or directory call that waits in a remote archive does not hold the VFS: a mount and an unmount complete meanwhile, and the change is made when the call ends" )
    try
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TGatedRemoteArchiveFactory factory;
        vfs.RegisterArchiveFactory( CGatedRemoteArchive::TypeName, factory );
        CheckCallAtGate( CSyncVfsCall::KIND_STOREASFILE, true );
        CheckCallAtGate( CSyncVfsCall::KIND_STOREASFILEATOMICALLY, true );
        CheckCallAtGate( CSyncVfsCall::KIND_MOVEFILE, true );
        CheckCallAtGate( CSyncVfsCall::KIND_DELETEFILE, true );
        CheckCallAtGate( CSyncVfsCall::KIND_CREATEDIR, true );
        CheckCallAtGate( CSyncVfsCall::KIND_DELETEDIR, true );
        CheckCallAtGate( CSyncVfsCall::KIND_MOVEDIR, true );
        vfs.UnregisterArchiveFactory( CGatedRemoteArchive::TypeName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
