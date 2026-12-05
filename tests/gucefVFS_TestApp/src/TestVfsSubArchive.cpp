/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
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
#include <stdexcept>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_TEST_ISOIMAGEWRITER_H
#include "gucef_test_isoimagewriter.h"
#define GUCEF_TEST_ISOIMAGEWRITER_H
#endif /* GUCEF_TEST_ISOIMAGEWRITER_H ? */

#include "TestArchiveConformanceTree.h"
#include "TestArchiveUtils.h"
#include "TestRemoteEnvironment.h"

#include "TestVfsSubArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/** A precondition: when it does not hold the case ends here, so that the lines after it do not meet what it should have made */
#define REQUIRE(t)      do { if ( !(t) ) { GUCEF_TESTFW_ASSERT_TRUE(t); throw std::runtime_error( "a precondition of the case does not hold" ); } } while (0)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEST ARCHIVES                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** One member of a pack: a name (a name with a '/' at the end is a directory) and its bytes */
struct SPackEntry
{
    CORE::CString name;
    CORE::CDynamicBuffer data;
};
typedef GUCEF::vector< SPackEntry > TPackEntries;

void
AppendU32( CORE::CDynamicBuffer& buffer, UInt32 value )
{
    buffer.Append( &value, 4, true );
}

/** The bytes of a pack file: the signature, the number of members and for each its name and its bytes */
void
BuildPack( const TPackEntries& entries, CORE::CDynamicBuffer& pack )
{
    pack.Clear( false );
    pack.Append( "TPK1", 4, true );
    AppendU32( pack, (UInt32) entries.size() );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const CORE::CString& name = entries[ i ].name;
        const UInt32 nameBytes = (UInt32) strlen( name.C_String() );
        AppendU32( pack, nameBytes );
        pack.Append( name.C_String(), nameBytes, true );
        AppendU32( pack, entries[ i ].data.GetDataSize() );
        if ( entries[ i ].data.GetDataSize() > 0 )
            pack.Append( entries[ i ].data.GetConstBufferPtr(), entries[ i ].data.GetDataSize(), true );
    }
}

void
AddEntry( TPackEntries& entries, const CORE::CString& name, const char* text )
{
    SPackEntry entry;
    entry.name = name;
    entry.data.Append( text, (UInt32) strlen( text ), true );
    entries.push_back( entry );
}

void
AddEntry( TPackEntries& entries, const CORE::CString& name, const CORE::CDynamicBuffer& data )
{
    SPackEntry entry;
    entry.name = name;
    entry.data.Append( data, true );
    entries.push_back( entry );
}

bool
WritePack( const CORE::CString& path, const TPackEntries& entries )
{
    CORE::CDynamicBuffer pack;
    BuildPack( entries, pack );
    return pack.WriteContentToFile( path, 0, true );
}

/*-------------------------------------------------------------------------*/

/**
 *  An archive type that reads the packs of this test: a signature, a number of members and for each a name and its bytes.
 *  It loads from a path and from a resource, which is what a pack inside a pack needs. A load that waits at a gate
 *  and counts the loads that began lets the case see that concurrent opens mount once.
 */
class CTestPackArchive : public VFS::CArchive
{
    public:

    static const VFS::CString TypeName;
    static MT::CTAtomic< UInt32 > loads;        /**< loads from a path that began */
    static MT::CTAtomic< UInt32 > hold;         /**< 1 holds the loads from a path at the gate */
    static TThreadId lastPathLoadThread;        /**< the thread that began the latest load from a path */
    static MT::CMutex unloadLock;
    static CORE::CString::StringVector unloaded;/**< the names of the archives in the order they were unloaded */

    CTestPackArchive( void ) : VFS::CArchive(), m_archiveName(), m_failure(), m_files(), m_dirs() {}
    virtual ~CTestPackArchive() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        lastPathLoadThread = MT::GetCurrentThreadID();
        loads.FetchAdd( 1 );
        for ( UInt32 waited=0; waited<30000 && 0 != hold.Load(); ++waited )
            MT::ThreadDelay( 1 );

        m_archiveName = settings.GetArchiveName();
        CORE::CDynamicBuffer content;
        if ( !content.LoadContentFromFile( settings.GetActualArchivePath() ) )
        {
            m_failure = "the file could not be read";
            return false;
        }
        return Parse( content );
    }

    virtual bool LoadArchive( const VFS::CString& archiveName       ,
                              VFS::TBasicVfsResourcePtr vfsResource ,
                              const bool writeableRequest           ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
            return false;

        CORE::IOAccessPtr access = vfsResource->GetAccess();
        access->Setpos( 0 );
        const UInt64 size = access->GetSize();
        CORE::CDynamicBuffer content;
        content.SetDataSize( (UInt32) size );
        if ( size > 0 && access->Read( content.GetBufferPtr(), (UInt32) size, 1 ) != 1 )
        {
            m_failure = "the resource could not be read";
            return false;
        }
        m_archiveName = archiveName;
        return Parse( content );
    }

    virtual CORE::CString GetLastLoadFailureReason( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_failure; }

    virtual bool UnloadArchive( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex lock( unloadLock );
            unloaded.push_back( m_archiveName );
        }
        m_files.clear();
        m_dirs.clear();
        return true;
    }

    virtual VFS::TBasicVfsResourcePtr GetFile( const VFS::CString& file ,
                                               const char* mode         ,
                                               const VFS::UInt32 memLoadSize ,
                                               const bool overwrite     ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        TFileMap::iterator i = m_files.find( Normalize( file ) );
        if ( i == m_files.end() )
            return VFS::TBasicVfsResourcePtr();

        CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( (*i).second ) );
        return VFS::TBasicVfsResourcePtr( VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, CORE::ExtractFilename( file ), file ) ) );
    }

    virtual bool StoreAsFile( const CORE::CString& filepath, const CORE::CDynamicBuffer& data, const CORE::UInt64 offset, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual void GetFileList( TStringVector& outputList, const VFS::CString& mountLocation, const VFS::CString& archiveLocation, bool recursive, bool includePathInFilename,
                              const VFS::CString::StringSet& nameFilters, VFS::UInt32 maxListEntries ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString dir = Normalize( archiveLocation );
        for ( TFileMap::const_iterator i = m_files.begin(); i != m_files.end(); ++i )
            AddIfBelow( outputList, (*i).first, dir, recursive, includePathInFilename, mountLocation );
    }

    virtual void GetDirList( TStringVector& outputList, const VFS::CString& mountLocation, const VFS::CString& archiveLocation, bool recursive, bool includeParentDirInName,
                             const VFS::CString::StringSet& nameFilters, VFS::UInt32 maxListEntries ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CString dir = Normalize( archiveLocation );
        for ( CORE::CString::StringSet::const_iterator i = m_dirs.begin(); i != m_dirs.end(); ++i )
            AddIfBelow( outputList, (*i), dir, recursive, includeParentDirInName, mountLocation );
    }

    virtual bool DeleteFile( const VFS::CString& filePath ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool MoveFile( const VFS::CString& oldFilePath, const VFS::CString& newFilePath, const bool overwrite ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual bool FileExists( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_files.find( Normalize( filePath ) ) != m_files.end();
    }

    virtual bool DirExists( const VFS::CString& dirPath ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString dir = Normalize( dirPath );
        return dir.IsNULLOrEmpty() || m_dirs.find( dir ) != m_dirs.end();
    }

    virtual VFS::UInt64 GetFileSize( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE
    {
        TFileMap::const_iterator i = m_files.find( Normalize( filePath ) );
        return i == m_files.end() ? 0 : (*i).second.GetDataSize();
    }

    virtual bool GetFileMetaData( const VFS::CString& filePath, CORE::CResourceMetaData& metaData ) const GUCEF_VIRTUAL_OVERRIDE
    {
        TFileMap::const_iterator i = m_files.find( Normalize( filePath ) );
        if ( i == m_files.end() )
            return false;
        metaData.resourceExists = true;
        metaData.resourceSizeInBytes = (*i).second.GetDataSize();
        metaData.hasResourceSizeInBytes = true;
        metaData.name = CORE::ExtractFilename( filePath );
        metaData.hasName = true;
        return true;
    }

    virtual VFS::CString GetFileHash( const VFS::CString& file ) const GUCEF_VIRTUAL_OVERRIDE { return VFS::CString::Empty; }
    virtual CORE::CDateTime GetFileModificationTime( const VFS::CString& filePath ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::CDateTime(); }
    virtual const VFS::CString& GetArchiveName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_archiveName; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }

    virtual void DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const GUCEF_VIRTUAL_OVERRIDE { delete objectToBeDestroyed; }

    protected:

    typedef GUCEF::map< CORE::CString, CORE::CDynamicBuffer > TFileMap;

    static CORE::CString Normalize( const CORE::CString& path )
    {
        CORE::CString result = path.ReplaceChar( '\\', '/' );
        while ( result.Length() > 0 && '/' == result[ 0 ] )
            result = result.CutChars( 1, true );
        while ( result.Length() > 0 && '/' == result[ result.Length()-1 ] )
            result = result.CutChars( 1, false );
        return result;
    }

    static void AddIfBelow( TStringVector& outputList, const CORE::CString& name, const CORE::CString& dir, bool recursive, bool includePath, const CORE::CString& mountLocation )
    {
        CORE::CString relative;
        if ( dir.IsNULLOrEmpty() )
        {
            relative = name;
        }
        else
        {
            if ( !name.StartsWith( dir + "/" ) )
                return;
            relative = name.CutChars( dir.Length() + 1, true );
        }
        if ( relative.IsNULLOrEmpty() )
            return;
        if ( !recursive && relative.HasChar( '/' ) >= 0 )
            return;
        outputList.push_back( includePath ? mountLocation + name : relative );
    }

    bool Parse( const CORE::CDynamicBuffer& content )
    {GUCEF_TRACE;

        m_files.clear();
        m_dirs.clear();
        const UInt8* data = static_cast< const UInt8* >( content.GetConstBufferPtr() );
        const UInt32 size = content.GetDataSize();
        UInt32 pos = 0;
        if ( size < 8 || 0 != memcmp( data, "TPK1", 4 ) )
        {
            m_failure = "the signature of the pack is not there";
            return false;
        }
        UInt32 count = 0;
        memcpy( &count, data + 4, 4 );
        pos = 8;
        for ( UInt32 n=0; n<count; ++n )
        {
            UInt32 nameBytes = 0;
            if ( pos + 4 > size ) { m_failure = "the pack ends inside a member"; return false; }
            memcpy( &nameBytes, data + pos, 4 );
            pos += 4;
            if ( pos + nameBytes + 4 > size ) { m_failure = "the pack ends inside a member"; return false; }
            CORE::CString name;
            name.Set( reinterpret_cast< const char* >( data + pos ), nameBytes, true );
            pos += nameBytes;
            UInt32 dataBytes = 0;
            memcpy( &dataBytes, data + pos, 4 );
            pos += 4;
            if ( pos + dataBytes > size ) { m_failure = "the pack ends inside a member"; return false; }

            const bool isDir = name.Length() > 0 && '/' == name[ name.Length()-1 ];
            const CORE::CString path = Normalize( name );
            if ( !isDir )
            {
                CORE::CDynamicBuffer& file = m_files[ path ];
                file.Clear( false );
                if ( dataBytes > 0 )
                    file.CopyFrom( dataBytes, data + pos );
            }
            pos += dataBytes;

            // the directory itself and the ones above it
            CORE::CString dir = isDir ? path : CORE::CString::Empty;
            if ( !isDir )
            {
                const Int32 slash = path.HasChar( '/', false );
                if ( slash > 0 )
                    dir = path.SubstrToIndex( (UInt32) slash, true );
            }
            while ( !dir.IsNULLOrEmpty() )
            {
                m_dirs.insert( dir );
                const Int32 slash = dir.HasChar( '/', false );
                dir = slash > 0 ? dir.SubstrToIndex( (UInt32) slash, true ) : CORE::CString::Empty;
            }
        }
        m_failure.Clear();
        return true;
    }

    VFS::CString m_archiveName;
    CORE::CString m_failure;
    TFileMap m_files;
    CORE::CString::StringSet m_dirs;
};

const VFS::CString CTestPackArchive::TypeName = "tpk";
MT::CTAtomic< UInt32 > CTestPackArchive::loads( 0 );
MT::CTAtomic< UInt32 > CTestPackArchive::hold( 0 );
TThreadId CTestPackArchive::lastPathLoadThread = 0;
MT::CMutex CTestPackArchive::unloadLock;
CORE::CString::StringVector CTestPackArchive::unloaded;

typedef CORE::CTFactory< VFS::CArchive, CTestPackArchive, MT::CMutex > TTestPackArchiveFactory;

/*-------------------------------------------------------------------------*/

/** A pack type that reads from a path only: it says it cannot load from a resource */
class CTestPathOnlyPackArchive : public CTestPackArchive
{
    public:

    static const VFS::CString TypeName;

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE { return CTestPackArchive::LoadArchive( settings ); }

    virtual bool LoadArchive( const VFS::CString& archiveName, VFS::TBasicVfsResourcePtr vfsResource, const bool writeableRequest ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual bool CanLoadFromResource( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }
};

const VFS::CString CTestPathOnlyPackArchive::TypeName = "tpp";

typedef CORE::CTFactory< VFS::CArchive, CTestPathOnlyPackArchive, MT::CMutex > TTestPathOnlyPackArchiveFactory;

/*-------------------------------------------------------------------------*/

/** A pack type that does not say that it cannot load from a resource: it only answers false and gives no reason, as a path only type of the plugins does */
class CTestSilentPackArchive : public CTestPackArchive
{
    public:

    static const VFS::CString TypeName;

    virtual bool LoadArchive( const VFS::CArchiveSettings& settings ) GUCEF_VIRTUAL_OVERRIDE { return CTestPackArchive::LoadArchive( settings ); }

    virtual bool LoadArchive( const VFS::CString& archiveName, VFS::TBasicVfsResourcePtr vfsResource, const bool writeableRequest ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }
};

const VFS::CString CTestSilentPackArchive::TypeName = "tps";

typedef CORE::CTFactory< VFS::CArchive, CTestSilentPackArchive, MT::CMutex > TTestSilentPackArchiveFactory;

/*-------------------------------------------------------------------------*/

/** A pack archive that stands for a remote one: it has the remote interface and keeps the sub archive calls it is given */
class CTestRemoteDefaultsArchive : public CTestPackArchive, public VFS::CIRemoteArchive
{
    public:

    static const VFS::CString TypeName;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }

    virtual VFS::CIRemoteArchive* GetRemoteArchiveInterface( void ) const GUCEF_VIRTUAL_OVERRIDE { return const_cast< CTestRemoteDefaultsArchive* >( this ); }

    virtual VFS::CVfsCallResult GetLastResult( void ) const GUCEF_VIRTUAL_OVERRIDE { return VFS::CVfsCallResult(); }
    virtual EMetadataState GetMetadataState( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE { return METADATA_UNKNOWN; }
    virtual void InvalidateMetadata( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void InvalidateMetadata( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void NoteFileDigest( const CORE::CString& path, const VFS::CVfsDigest& digest, const CORE::CString& revision ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void ForgetFileDigests( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetFileCacheState( const CORE::CString& path, VFS::CVfsCacheState& state ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetFilePinned( const CORE::CString& path, bool pinned ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual VFS::CVfsCallResult FetchFile( const CORE::CString& path, const VFS::CVfsFetchRequest& options, VFS::CVfsFetchProgress& progress ) GUCEF_VIRTUAL_OVERRIDE { return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED ); }
    virtual VFS::CVfsCallResult FetchDirectory( const CORE::CString& dir, bool recursive, UInt32 maxDirectories, VFS::CVfsFetchProgress& progress ) GUCEF_VIRTUAL_OVERRIDE { return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED ); }
    virtual void GetRemoteStatistics( VFS::CVfsRemoteStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE {}
};

const VFS::CString CTestRemoteDefaultsArchive::TypeName = "tpq";

typedef CORE::CTFactory< VFS::CArchive, CTestRemoteDefaultsArchive, MT::CMutex > TTestRemoteDefaultsArchiveFactory;

/*-------------------------------------------------------------------------*/

/** The remote archive that opens archives: it answers the sub archive calls as the case scripts it and notes what it was given */
class CTestRemoteForwardArchive : public CTestRemoteDefaultsArchive
{
    public:

    static const VFS::CString TypeName;
    static CORE::CString lastStatePath;
    static CORE::CString lastOpenPath;
    static CORE::CString lastOpenOwner;
    static CORE::CString lastOpenRevision;
    static CORE::CString lastClosePath;
    static CORE::CString lastCloseOwner;

    virtual const VFS::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TypeName; }

    virtual VFS::CVfsCallResult GetSubArchiveState( const CORE::CString& filePath, CORE::TSubArchiveState& state ) const GUCEF_VIRTUAL_OVERRIDE
    {
        lastStatePath = filePath;
        state = CORE::SUBARCHIVESTATE_CAN_OPEN;
        return VFS::CVfsCallResult();
    }

    virtual VFS::CVfsCallResult OpenSubArchive( const CORE::CString& filePath, const CORE::CString& leaseOwner, const CORE::CString& expectedRevision, CORE::CString& folderPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastOpenPath = filePath;
        lastOpenOwner = leaseOwner;
        lastOpenRevision = expectedRevision;
        folderPath = filePath + "/";
        return VFS::CVfsCallResult();
    }

    virtual VFS::CVfsCallResult CloseSubArchive( const CORE::CString& filePath, const CORE::CString& leaseOwner ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastClosePath = filePath;
        lastCloseOwner = leaseOwner;
        return VFS::CVfsCallResult();
    }
};

const VFS::CString CTestRemoteForwardArchive::TypeName = "tpr";
CORE::CString CTestRemoteForwardArchive::lastStatePath;
CORE::CString CTestRemoteForwardArchive::lastOpenPath;
CORE::CString CTestRemoteForwardArchive::lastOpenOwner;
CORE::CString CTestRemoteForwardArchive::lastOpenRevision;
CORE::CString CTestRemoteForwardArchive::lastClosePath;
CORE::CString CTestRemoteForwardArchive::lastCloseOwner;

typedef CORE::CTFactory< VFS::CArchive, CTestRemoteForwardArchive, MT::CMutex > TTestRemoteForwardArchiveFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

VFS::CVFS&
Vfs( void )
{
    return VFS::CVfsGlobal::Instance()->GetVfs();
}

VFS::CVfsSubArchiveHost&
Host( void )
{
    return Vfs().GetSubArchiveHost();
}

/** Everything that was open goes, the settings are the defaults again */
void
ResetHost( void )
{
    Host().UnmountAll();
    Host().SetEnabled( true );
    Host().SetOnDemandEnabled( true );
    Host().SetMaxOpenSubArchives( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchives );
    Host().SetMaxOpenSubArchivesPerOwner( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner );
    Host().SetSubArchiveIdleSeconds( VFS::CVfsSubArchiveHost::DefaultSubArchiveIdleSeconds );
    Host().SetSubArchiveRecheckMs( VFS::CVfsSubArchiveHost::DefaultSubArchiveRecheckMs );
}

CORE::CString
MountNameOf( const CORE::CString& filePath )
{
    return VFS::CVfsSubArchiveHost::MakeMountName( filePath );
}

bool
IsMountedAs( const CORE::CString& filePath )
{
    return !Vfs().GetMountedArchive( MountNameOf( filePath ) ).IsNULL();
}

bool
HasText( const CORE::CString& vfsPath, const char* text )
{
    CORE::CDynamicBuffer loaded;
    if ( !Vfs().LoadFile( loaded, vfsPath, "rb" ) )
        return false;
    return loaded.GetDataSize() == strlen( text ) && 0 == memcmp( loaded.GetConstBufferPtr(), text, strlen( text ) );
}

bool
ListHas( const VFS::CVFS::TStringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CString leaf = names[ i ];
        while ( leaf.Length() > 0 && '/' == leaf[ leaf.Length()-1 ] )
            leaf = leaf.CutChars( 1, false );
        if ( leaf == name )
            return true;
    }
    return false;
}

bool
WaitReady( const CORE::CFutureResult& future, UInt32 timeoutMs )
{
    for ( UInt32 waited=0; waited<=timeoutMs; ++waited )
    {
        if ( future.IsReady() )
            return true;
        MT::ThreadDelay( 1 );
    }
    return false;
}

CORE::CString
RootDir( void )
{
    return CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SubArchive" ), "root" );
}

CORE::CString
RootFile( const char* name )
{
    return CORE::CombinePath( RootDir(), name );
}

/*-------------------------------------------------------------------------*/

/** The folder of the zip files of the suite, next to the folder of the packs */
CORE::CString
ZipRootDir( void )
{
    return CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SubArchive" ), "zroot" );
}

/** The byte of a member at a position: position dependent, so that a shifted or wrong read is noticed */
UInt8
PatternByte( UInt32 seed, UInt64 position )
{
    return (UInt8) ( ( position * 2654435761ULL ) >> 13 ) ^ (UInt8) ( seed + ( position >> 16 ) );
}

bool
CheckPattern( UInt32 seed, UInt64 position, const UInt8* data, UInt32 length )
{
    for ( UInt32 i=0; i<length; ++i )
        if ( data[ i ] != PatternByte( seed, position + i ) )
            return false;
    return true;
}

void
FillPattern( UInt32 seed, UInt32 size, CORE::CDynamicBuffer& buffer )
{
    buffer.Clear( false );
    if ( 0 == size )
        return;
    buffer.SetDataSize( size );
    UInt8* data = static_cast< UInt8* >( buffer.GetBufferPtr() );
    for ( UInt32 i=0; i<size; ++i )
        data[ i ] = PatternByte( seed, i );
}

/** One member of a zip file that is written: a directory, or a file that is stored or deflated */
struct SZipMember
{
    SZipMember( void ) : name(), data(), deflate( false ), directory( false ) {}

    CORE::CString name;
    CORE::CDynamicBuffer data;
    bool deflate;
    bool directory;
};
typedef GUCEF::vector< SZipMember > TZipMembers;

void
AddZipFile( TZipMembers& members, const CORE::CString& name, const CORE::CDynamicBuffer& data, bool deflate )
{
    SZipMember member;
    member.name = name;
    member.data.Append( data, true );
    member.deflate = deflate;
    members.push_back( member );
}

void
AddZipDirectory( TZipMembers& members, const CORE::CString& name )
{
    SZipMember member;
    member.name = name;
    member.directory = true;
    members.push_back( member );
}

/** Writes an archive file of the given writer type ("zip", "tar", "tgz", "7z") with the archive writer of the plugin that has it */
bool
WriteArchiveFile( const CORE::CString& writerType, const CORE::CString& path, TZipMembers& members )
{
    VFS::CVFS::TArchiveWriterPtr writer = Vfs().CreateArchiveWriter( writerType );
    if ( writer.IsNULL() )
        return false;

    CORE::CFileAccess output( path, "wb" );
    if ( !output.IsValid() || !writer->Open( output ) )
        return false;

    bool ok = true;
    for ( size_t i=0; i<members.size(); ++i )
    {
        SZipMember& member = members[ i ];
        if ( member.directory )
        {
            ok = writer->AddDirectory( member.name, CORE::CDateTime::NowLocalDateTime() ) && ok;
            continue;
        }
        VFS::CArchiveWriterEntrySettings settings;
        if ( member.deflate )
            settings.compression = VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE;
        CORE::CDynamicBufferAccess access( member.data );
        ok = writer->AddFile( member.name, access, settings ) && ok;
    }
    return writer->Close() && ok;
}

bool
WriteZipFile( const CORE::CString& path, TZipMembers& members )
{
    return WriteArchiveFile( "zip", path, members );
}

/** The bytes of a VP archive: the header, the data of the files, then the index with directory entries (no offset, no size) and ".." to leave one */
struct SVpFile
{
    CORE::CString name;     /**< a name of up to 31 characters, a directory when it has no data */
    CORE::CDynamicBuffer data;
    bool directory;
    bool leaveDirectory;    /**< the ".." entry */
};
typedef GUCEF::vector< SVpFile > TVpFiles;

void
BuildVpArchive( const TVpFiles& files, CORE::CDynamicBuffer& vp )
{
    vp.Clear( false );
    vp.Append( "VPVP", 4, true );
    AppendU32( vp, 2 );
    AppendU32( vp, 0 );     // the offset of the index, filled in below
    AppendU32( vp, (UInt32) files.size() );

    GUCEF::vector< UInt32 > offsets( files.size(), 0 );
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( files[ i ].directory || files[ i ].leaveDirectory )
            continue;
        offsets[ i ] = vp.GetDataSize();
        vp.Append( files[ i ].data.GetConstBufferPtr(), files[ i ].data.GetDataSize(), true );
    }

    const UInt32 indexOffset = vp.GetDataSize();
    for ( size_t i=0; i<files.size(); ++i )
    {
        const bool isDir = files[ i ].directory || files[ i ].leaveDirectory;
        AppendU32( vp, offsets[ i ] );
        AppendU32( vp, isDir ? 0 : files[ i ].data.GetDataSize() );
        char name[ 32 ];
        memset( name, 0, sizeof( name ) );
        const CORE::CString entryName = files[ i ].leaveDirectory ? CORE::CString( ".." ) : files[ i ].name;
        memcpy( name, entryName.C_String(), strlen( entryName.C_String() ) );
        vp.Append( name, 32, true );
        AppendU32( vp, 0 );
    }
    memcpy( static_cast< UInt8* >( vp.GetBufferPtr() ) + 8, &indexOffset, 4 );
}

void
AddVpFile( TVpFiles& files, const CORE::CString& name, const CORE::CDynamicBuffer& data )
{
    SVpFile file;
    file.name = name;
    file.data.Append( data, true );
    file.directory = false;
    file.leaveDirectory = false;
    files.push_back( file );
}

void
AddVpDirectory( TVpFiles& files, const CORE::CString& name )
{
    SVpFile file;
    file.name = name;
    file.directory = true;
    file.leaveDirectory = false;
    files.push_back( file );
}

void
AddVpLeaveDirectory( TVpFiles& files )
{
    SVpFile file;
    file.directory = false;
    file.leaveDirectory = true;
    files.push_back( file );
}

/** The listing of the VP archive built by the tests (hello.txt, one.bin, two.bin and docs/readme.txt) below the given folder of the VFS */
bool
CheckVpListing( const CORE::CString& root )
{
    VFS::CVFS::TStringVector files;
    Vfs().GetFileList( files, root, false, false, CORE::CString::EmptyStringSet );
    if ( 3 != files.size() || !ListHas( files, "hello.txt" ) || !ListHas( files, "one.bin" ) || !ListHas( files, "two.bin" ) )
        return false;

    files.clear();
    Vfs().GetFileList( files, root + "docs/", false, false, CORE::CString::EmptyStringSet );
    if ( 1 != files.size() || !ListHas( files, "readme.txt" ) )
        return false;

    files.clear();
    Vfs().GetFileList( files, root, true, false, CORE::CString::EmptyStringSet );
    if ( 4 != files.size() || !ListHas( files, "readme.txt" ) )
        return false;

    VFS::CVFS::TStringVector dirs;
    Vfs().GetDirList( dirs, root, false, false, CORE::CString::EmptyStringSet );
    return 1 == dirs.size() && ListHas( dirs, "docs" );
}


/**
 *  Both the zip plugin and the libarchive plugin register the archive type "zip", and the one that registers last is the one that
 *  answers. Both load zip files from a resource: the cases of the zip files inside a zip file are for the zip plugin, so it is
 *  unloaded and loaded again, which registers it last.
 */
bool
EnsureZipPluginAnswersForZip( void )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    CORE::CString::StringSet modules;
    pluginControl.GetAvailablePluginsForGroup( "test", modules );
    for ( CORE::CString::StringSet::const_iterator i = modules.begin(); i != modules.end(); ++i )
        if ( (*i).HasSubstr( "vfspluginZIP" ) >= 0 )
            pluginControl.UnloadPlugin( "test", (*i) );
    TestArchiveUtils::LoadVfsPlugin( "vfspluginZIP" );
    return !Vfs().CreateArchive( "zip" ).IsNULL() && !Vfs().CreateArchiveWriter( "zip" ).IsNULL();
}

/** Loads a whole file into an empty buffer (loading appends to what the buffer holds) */
bool
LoadAll( VFS::CVFS& vfs, CORE::CDynamicBuffer& buffer, const CORE::CString& path, const char* mode )
{
    buffer.Clear( false );
    return vfs.LoadFile( buffer, path, mode );
}

/** Reads a member of a mounted archive from a position with the access of the file, the way a reader that seeks does */
bool
ReadAt( CORE::IOAccessPtr access, UInt64 position, UInt32 length, CORE::CDynamicBuffer& buffer )
{
    if ( access.IsNULL() || 0 != access->Seek( (Int64) position, SEEK_SET ) )
        return false;
    buffer.SetDataSize( length );
    return length == access->Read( buffer.GetBufferPtr(), 1, length );
}

/** The bytes of an ISO 9660 image (with Joliet names) with the given files, as a buffer */
bool
BuildIsoImage( const char* const* names, const CORE::CDynamicBuffer* contents, UInt32 count, CORE::CDynamicBuffer& image )
{
    TESTFW::ISO::SNode root = TESTFW::ISO::Dir( "", "" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const std::string content( static_cast< const char* >( contents[ i ].GetConstBufferPtr() ), contents[ i ].GetDataSize() );
        // the same name on the disc and in the Joliet names (upper case), so that every reader of ISO images gives the same one
        std::string isoName = std::string( names[ i ] ) + ";1";
        root.children.push_back( TESTFW::ISO::File( names[ i ], isoName, content ) );
    }
    TESTFW::ISO::SOptions options;
    options.joliet = true;
    TESTFW::ISO::CImageWriter writer( root, options, "NESTED" );
    const TESTFW::ISO::TBytes bytes = writer.Write();
    image.Clear( false );
    if ( bytes.empty() )
        return false;
    image.Append( &bytes[ 0 ], (UInt32) bytes.size(), true );
    return true;
}

/**
 *  Reads two members of a mounted archive in turns in steps of 1000 bytes, each member keeping its own position,
 *  then goes back in one of them and carries on in both
 */
bool
CheckInterleavedReads( VFS::CVFS& vfs, const CORE::CString& pathA, UInt32 seedA, const CORE::CString& pathB, UInt32 seedB )
{
    VFS::TBasicVfsResourcePtr a = vfs.GetFile( pathA, "rb", false );
    VFS::TBasicVfsResourcePtr b = vfs.GetFile( pathB, "rb", false );
    if ( a.IsNULL() || b.IsNULL() )
        return false;
    CORE::IOAccessPtr accessA = a->GetAccess();
    CORE::IOAccessPtr accessB = b->GetAccess();
    if ( accessA.IsNULL() || accessB.IsNULL() )
        return false;

    CORE::CDynamicBuffer chunk;
    chunk.SetDataSize( 1000 );
    for ( UInt32 step=0; step<40; ++step )
    {
        if ( 1000 != accessA->Read( chunk.GetBufferPtr(), 1, 1000 ) || !CheckPattern( seedA, (UInt64) step * 1000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) )
            return false;
        if ( 1000 != accessB->Read( chunk.GetBufferPtr(), 1, 1000 ) || !CheckPattern( seedB, (UInt64) step * 1000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) )
            return false;
    }
    if ( 40000 != accessA->Tell() || 40000 != accessB->Tell() )
        return false;

    // back in one of them: the other one does not move
    if ( !ReadAt( accessA, 500, 1000, chunk ) || !CheckPattern( seedA, 500, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) )
        return false;
    if ( 1000 != accessB->Read( chunk.GetBufferPtr(), 1, 1000 ) || !CheckPattern( seedB, 40000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) )
        return false;
    if ( 1000 != accessA->Read( chunk.GetBufferPtr(), 1, 1000 ) || !CheckPattern( seedA, 1500, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) )
        return false;
    return true;
}

}

/*-------------------------------------------------------------------------*/

/** Whether the pack is mounted: looking does not open it */
bool
IsOpenFolder( const CORE::CString& folderPath )
{
    return Vfs().IsMountedArchive( folderPath );
}

/** Nothing is open and nothing was loaded since 'loadsBefore' */
bool
NothingOpened( UInt32 loadsBefore )
{
    return 0 == Host().GetOpenCount() && loadsBefore == CTestPackArchive::loads.Load();
}

CORE::TFileSystemAccessResult
LastResultOfVfs( void )
{
    VFS::CVfsCallResult result;
    Vfs().GetLastResult( result );
    return result.result;
}

bool
PumpForEvents( CTestEventRecorder& recorder, const CORE::CEvent& eventId, const CORE::CString& path, UInt32 atLeast )
{
    for ( UInt32 waited=0; waited<=5000; ++waited )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        if ( recorder.Count( eventId, path ) >= atLeast )
            return true;
        MT::ThreadDelay( 1 );
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformVfsSubArchiveTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING VfsSubArchive TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "VfsSubArchive" );

    VFS::CVFS& vfs = Vfs();
    const CORE::CString rootDir = RootDir();
    CORE::DeleteDir( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SubArchive" ), true );
    CORE::CreateDirs( rootDir );

    TTestPackArchiveFactory packFactory;
    TTestPathOnlyPackArchiveFactory pathOnlyFactory;
    TTestSilentPackArchiveFactory silentFactory;
    TTestRemoteDefaultsArchiveFactory remoteDefaultsFactory;
    TTestRemoteForwardArchiveFactory remoteForwardFactory;
    vfs.RegisterArchiveFactory( CTestPackArchive::TypeName, packFactory );
    vfs.RegisterArchiveFactory( CTestPathOnlyPackArchive::TypeName, pathOnlyFactory );
    vfs.RegisterArchiveFactory( CTestSilentPackArchive::TypeName, silentFactory );
    vfs.RegisterArchiveFactory( CTestRemoteDefaultsArchive::TypeName, remoteDefaultsFactory );
    vfs.RegisterArchiveFactory( CTestRemoteForwardArchive::TypeName, remoteForwardFactory );
    CORE::CString::StringSet extensions;
    extensions.insert( "tpk" );
    vfs.SetArchiveTypeFileExtensions( CTestPackArchive::TypeName, extensions );
    extensions.clear();
    extensions.insert( "tpp" );
    vfs.SetArchiveTypeFileExtensions( CTestPathOnlyPackArchive::TypeName, extensions );
    extensions.clear();
    extensions.insert( "tps" );
    vfs.SetArchiveTypeFileExtensions( CTestSilentPackArchive::TypeName, extensions );

    // the files of the folder that is mounted at /spk
    TPackEntries small;
    AddEntry( small, "hello.txt", "hello from x" );
    AddEntry( small, "sub/a.bin", "a" );
    TPackEntries other;
    AddEntry( other, "other.txt", "other" );

    TPackEntries inner;
    AddEntry( inner, "deep.txt", "deep inside" );
    TPackEntries damaged;
    AddEntry( damaged, "never.txt", "x" );
    CORE::CDynamicBuffer innerBytes;
    BuildPack( inner, innerBytes );
    CORE::CDynamicBuffer garbage;
    garbage.Append( "this is not a pack at all", 25, true );

    TPackEntries outer;
    AddEntry( outer, "inner.tpk", innerBytes );
    AddEntry( outer, "badinner.tpk", garbage );
    AddEntry( outer, "inner.tpp", innerBytes );
    AddEntry( outer, "inner.tps", innerBytes );
    AddEntry( outer, "plain.txt", "plain text" );

    bool made = WritePack( RootFile( "x.tpk" ), small );
    made = WritePack( RootFile( "y.tpk" ), other ) && made;
    made = WritePack( RootFile( "z.tpk" ), other ) && made;
    made = WritePack( RootFile( "w.tpk" ), other ) && made;
    made = WritePack( RootFile( "outer.tpk" ), outer ) && made;
    made = WritePack( RootFile( "path.tpp" ), other ) && made;
    made = WritePack( RootFile( "silent.tps" ), other ) && made;
    made = garbage.WriteContentToFile( RootFile( "bad.tpk" ), 0, true ) && made;
    made = garbage.WriteContentToFile( RootFile( "plain.txt" ), 0, true ) && made;

    // a pack with the reference tree of the archive conformance suite
    CArchiveConformanceTree tree( false );
    TPackEntries treePack;
    CORE::CString::StringSet treeFiles;
    for ( size_t i=0; i<tree.GetEntries().size(); ++i )
    {
        const CArchiveConformanceTree::SEntry& entry = tree.GetEntries()[ i ];
        if ( entry.isDirectory )
        {
            AddEntry( treePack, entry.path + "/", "" );
        }
        else
        if ( entry.size <= 70000 )
        {
            SPackEntry member;
            member.name = entry.path;
            if ( entry.size > 0 )
            {
                member.data.SetDataSize( (UInt32) entry.size );
                CArchiveConformanceTree::FillEntryContent( entry, 0, member.data.GetBufferPtr(), (UInt32) entry.size );
            }
            treePack.push_back( member );
            treeFiles.insert( entry.path );
        }
    }
    made = WritePack( RootFile( "tree.tpk" ), treePack ) && made;

    const bool mounted = made && vfs.AddRoot( rootDir, "subarchivetestroot", false, false, "/spk" );

    GUCEF_TESTFW_TESTCASE( "Test: The files and the mount of the suite are there" )
        try
        {
            ASSERT_TRUE( made );
            ASSERT_TRUE( mounted );
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk" ) );
            ASSERT_TRUE( Host().IsEnabled() );
            ASSERT_TRUE( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchives == Host().GetMaxOpenSubArchives() );
            ASSERT_TRUE( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner == Host().GetMaxOpenSubArchivesPerOwner() );
            ASSERT_TRUE( VFS::CVfsSubArchiveHost::DefaultSubArchiveIdleSeconds == Host().GetSubArchiveIdleSeconds() );
            ASSERT_TRUE( 64 == VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchives && 16 == VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner && 600 == VFS::CVfsSubArchiveHost::DefaultSubArchiveIdleSeconds );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The state of a file is answered without mounting anything" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            const UInt32 loadsBefore = CTestPackArchive::loads.Load();

            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_OPEN;
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/x.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/plain.txt", state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == vfs.GetSubArchiveState( "/spk/missing.tpk", state ).result && CORE::SUBARCHIVESTATE_UNKNOWN == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_A_FILE == vfs.GetSubArchiveState( "/spk", state ).result );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/bad.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );

            // asking changes nothing: no mount, no load, no record
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk" ) );
            ASSERT_FALSE( IsMountedAs( "/spk/x.tpk" ) );
            ASSERT_TRUE( 0 == Host().GetOpenCount() );
            ASSERT_TRUE( loadsBefore == CTestPackArchive::loads.Load() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "local", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/x.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );
            ASSERT_TRUE( 1 == CTestPackArchive::loads.Load() - loadsBefore );
            ResetHost();
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/x.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file of the file system opens as a folder in place, read only, under the name of the file" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );

            CORE::CString folder;
            const VFS::CVfsCallResult result = vfs.OpenSubArchive( "/spk/x.tpk", "local", "", folder );
            ASSERT_TRUE( result.IsSuccess() );
            ASSERT_TRUE( "/spk/x.tpk/" == folder );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/x.tpk" ) );
            ASSERT_TRUE( IsMountedAs( "/spk/x.tpk" ) );
            ASSERT_TRUE( "subarchive:/spk/x.tpk" == MountNameOf( "/spk/x.tpk" ) );
            ASSERT_TRUE( !vfs.GetMountedArchive( MountNameOf( "/spk/x.tpk" ) ).IsNULL() && !vfs.GetMountedArchive( MountNameOf( "/spk/x.tpk" ) )->IsWriteable() );
            ASSERT_TRUE( 1 == Host().GetOpenCount() );

            // the file stays a file, the folder is its twin and holds the pack
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk" ) );
            ASSERT_TRUE( vfs.DirExists( "/spk/x.tpk/" ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) );
            ASSERT_TRUE( HasText( "/spk/x.tpk/hello.txt", "hello from x" ) );
            ASSERT_TRUE( HasText( "/spk/x.tpk/sub/a.bin", "a" ) );
            ASSERT_TRUE( vfs.DirExists( "/spk/x.tpk/sub/" ) );

            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( ListHas( files, "hello.txt" ) && 1 == files.size() );

            // the listing of the folder above has the file once
            files.clear();
            vfs.GetFileList( files, "/spk/", false, false, CORE::CString::EmptyStringSet );
            UInt32 times = 0;
            for ( size_t i=0; i<files.size(); ++i )
                if ( files[ i ] == "x.tpk" )
                    ++times;
            ASSERT_TRUE( 1 == times );

            // the twin is a mount point below the folder
            VFS::CVFS::TStringSet mountPoints;
            vfs.GetMountedArchiveList( "/spk/", CORE::CString::Empty, false, mountPoints );
            ASSERT_TRUE( mountPoints.find( "/spk/x.tpk/" ) != mountPoints.end() );

            // a second open does not mount again
            const UInt32 loads = CTestPackArchive::loads.Load();
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "other", "", folder ).IsSuccess() );
            ASSERT_TRUE( loads == CTestPackArchive::loads.Load() && 1 == Host().GetOpenCount() );

            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A listing of the directory shows the file once and, while it is open, the folder of it as its twin" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "subarchive" ) )->CreateSharedPtr();
            CORE::IFileSystemAccess& access = *accessPtr;

            // not open: the file only
            CORE::TFileSystemIteratorPtr listing;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetFileSystemIterator( "/spk", listing ) );
            UInt32 files = 0;
            UInt32 dirs = 0;
            if ( listing->FindFirst( "/spk" ) )
            {
                do
                {
                    if ( listing->GetResourceName() == "x.tpk" )
                        listing->IsADirectory() ? ++dirs : ++files;
                }
                while ( listing->FindNext() );
                listing->FindClose();
            }
            ASSERT_TRUE( 1 == files && 0 == dirs );

            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "local", "", folder ).IsSuccess() );

            listing.Unlink();
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetFileSystemIterator( "/spk", listing ) );
            files = 0;
            dirs = 0;
            CORE::CString filePath;
            CORE::CString dirPath;
            if ( listing->FindFirst( "/spk" ) )
            {
                do
                {
                    if ( listing->GetResourceName() == "x.tpk" )
                    {
                        if ( listing->IsADirectory() )
                        {
                            ++dirs;
                            dirPath = listing->GetResourcePath();
                        }
                        else
                        {
                            ++files;
                            filePath = listing->GetResourcePath();
                        }
                    }
                }
                while ( listing->FindNext() );
                listing->FindClose();
            }
            ASSERT_TRUE( 1 == files && 1 == dirs );
            ASSERT_TRUE( "/spk/x.tpk" == filePath && "/spk/x.tpk/" == dirPath );

            // the trailing separator tells the two apart
            CORE::TFileSystemEntryType entryType = CORE::FILESYSTEMENTRYTYPE_NONE;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetEntryType( "/spk/x.tpk", entryType ) && CORE::FILESYSTEMENTRYTYPE_FILE == entryType );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetEntryType( "/spk/x.tpk/", entryType ) && CORE::FILESYSTEMENTRYTYPE_DIRECTORY == entryType );
            CORE::CResourceMetaData metaData;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetMetaData( "/spk/x.tpk", metaData ) && metaData.hasResourceSizeInBytes && metaData.resourceSizeInBytes > 0 );

            // the content of the folder lists as any directory; the file is not a directory
            CORE::TFileSystemIteratorPtr content;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetFileSystemIterator( "/spk/x.tpk/", content ) );
            bool hasHello = false;
            if ( content->FindFirst( "/spk/x.tpk" ) )
            {
                do
                {
                    if ( content->GetResourceName() == "hello.txt" && content->IsAFile() )
                        hasHello = true;
                }
                while ( content->FindNext() );
                content->FindClose();
            }
            ASSERT_TRUE( hasHello );
            CORE::TFileSystemIteratorPtr notADirectory;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_A_DIRECTORY == access.TryGetFileSystemIterator( "/spk/x.tpk", notADirectory ) );

            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Leases are added and removed per owner and the pack stays open when the last one goes" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "b", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "b", "", folder ).IsSuccess() );     // again: still one lease of b
            ASSERT_TRUE( 2 == Host().GetLeaseCount( "/spk/x.tpk", "" ) );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/x.tpk", "a" ) && 1 == Host().GetLeaseCount( "/spk/x.tpk", "b" ) );

            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "a" ).IsSuccess() );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/x.tpk", "" ) && 0 == Host().GetLeaseCount( "/spk/x.tpk", "a" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "b" ).IsSuccess() );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/x.tpk", "" ) );

            // no leases left: the pack stays mounted, a quick return costs nothing
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/x.tpk/" ) && 1 == Host().GetOpenCount() );

            // a close that has nothing to close is a success
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "nobody" ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/y.tpk", "a" ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/missing.tpk", "a" ).IsSuccess() );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A pack without leases is unmounted when it has been idle for the idle time, one with a lease is not" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveIdleSeconds( 1 );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/y.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "a" ).IsSuccess() );

            // not idle for long enough yet
            ASSERT_TRUE( 0 == Host().ExpireIdle() );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );

            MT::ThreadDelay( 1300 );
            ASSERT_TRUE( 1 == Host().ExpireIdle() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );
            ASSERT_FALSE( IsMountedAs( "/spk/x.tpk" ) );

            // y is held by a lease: however long it is open, it stays
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/y.tpk/" ) );
            MT::ThreadDelay( 1300 );
            ASSERT_TRUE( 0 == Host().ExpireIdle() );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/y.tpk/" ) && 1 == Host().GetOpenCount() );

            // the file is still a file, the pack opens again
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk" ) );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() && vfs.DirExists( "/spk/x.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: At the limit the least recently used pack without leases is unmounted" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetMaxOpenSubArchives( 2 );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "a" ).IsSuccess() );
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/y.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/y.tpk", "a" ).IsSuccess() );
            MT::ThreadDelay( 20 );

            // x is the oldest
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/z.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/y.tpk/" ) && vfs.IsMountedArchive( "/spk/z.tpk/" ) );
            ASSERT_TRUE( 2 == Host().GetOpenCount() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/z.tpk", "a" ).IsSuccess() );
            MT::ThreadDelay( 20 );

            // y is used again, so z is now the oldest of the two
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/y.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/y.tpk", "a" ).IsSuccess() );
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/w.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/z.tpk/" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/y.tpk/" ) && vfs.IsMountedArchive( "/spk/w.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: At the limit with every pack held the open is refused, as it is for an owner that holds its share" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetMaxOpenSubArchives( 2 );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/y.tpk", "b", "", folder ).IsSuccess() );
            const VFS::CVfsCallResult refused = vfs.OpenSubArchive( "/spk/z.tpk", "c", "", folder );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == refused.result );
            ASSERT_TRUE( folder.IsNULLOrEmpty() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/z.tpk/" ) );
            ASSERT_TRUE( vfs.IsMountedArchive( "/spk/x.tpk/" ) && vfs.IsMountedArchive( "/spk/y.tpk/" ) );

            // when a lease goes the place can be had
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/y.tpk", "b" ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/z.tpk", "c", "", folder ).IsSuccess() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/y.tpk/" ) );

            ResetHost();
            Host().SetMaxOpenSubArchivesPerOwner( 1 );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == vfs.OpenSubArchive( "/spk/y.tpk", "a", "", folder ).result );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/y.tpk", "b", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );       // a lease it has already does not count again
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file that changed is opened again at its new revision and an expected revision that is not the current one is refused" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            const CORE::CString packPath = RootFile( "change.tpk" );
            TPackEntries first;
            AddEntry( first, "first.txt", "first" );
            REQUIRE( WritePack( packPath, first ) );

            CORE::CString folder;
            CORE::CString revision;
            ASSERT_TRUE( vfs.GetSubArchiveRevision( "/spk/change.tpk", revision ) && !revision.IsNULLOrEmpty() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/change.tpk", "a", revision, folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/change.tpk/first.txt", "first" ) );
            CORE::CString openRevision;
            ASSERT_TRUE( Host().GetOpenRevision( "/spk/change.tpk", openRevision ) && openRevision == revision );

            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == vfs.OpenSubArchive( "/spk/change.tpk", "b", "not the revision", folder ).result );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/change.tpk", "b" ) );
            ASSERT_TRUE( vfs.DirExists( "/spk/change.tpk/" ) );

            // the file changes under the open pack
            TPackEntries second;
            AddEntry( second, "second.txt", "the second content is longer than the first" );
            REQUIRE( WritePack( packPath, second ) );
            CORE::CString newRevision;
            ASSERT_TRUE( vfs.GetSubArchiveRevision( "/spk/change.tpk", newRevision ) && newRevision != revision );

            // an open that expects the old revision is refused and does not touch the pack
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == vfs.OpenSubArchive( "/spk/change.tpk", "b", revision, folder ).result );

            // the next open mounts the new revision
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/change.tpk", "b", newRevision, folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/change.tpk/second.txt", "the second content is longer than the first" ) );
            ASSERT_FALSE( vfs.FileExists( "/spk/change.tpk/first.txt" ) );
            ASSERT_TRUE( Host().GetOpenRevision( "/spk/change.tpk", openRevision ) && openRevision == newRevision );

            // the file is gone: not found, and the pack that was open goes
            ASSERT_TRUE( CORE::DeleteFile( packPath ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == vfs.OpenSubArchive( "/spk/change.tpk", "b", "", folder ).result );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/change.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack that was replaced by one with members of the same sizes is served from the new pack without an open in between, and its members have another revision" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveRecheckMs( 0 );
            const CORE::CString packPath = RootFile( "same.tpk" );
            TPackEntries first;
            AddEntry( first, "m.txt", "AAAAAAAA" );
            AddEntry( first, "sub/n.txt", "11111111" );
            REQUIRE( WritePack( packPath, first ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/same.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/same.tpk/m.txt", "AAAAAAAA" ) );
            CORE::CResourceMetaData before;
            ASSERT_TRUE( vfs.GetFileMetaData( "/spk/same.tpk/m.txt", before ) && before.hasVersion && !before.version.IsNULLOrEmpty() );

            // a file that is not inside a pack has no pack revision
            CORE::CResourceMetaData plain;
            ASSERT_TRUE( vfs.GetFileMetaData( "/spk/same.tpk", plain ) && !plain.hasVersion );

            // the file is replaced: the same sizes, other bytes
            MT::ThreadDelay( 20 );
            TPackEntries second;
            AddEntry( second, "m.txt", "BBBBBBBB" );
            AddEntry( second, "sub/n.txt", "22222222" );
            REQUIRE( WritePack( packPath, second ) );

            ASSERT_TRUE( HasText( "/spk/same.tpk/m.txt", "BBBBBBBB" ) );
            ASSERT_TRUE( HasText( "/spk/same.tpk/sub/n.txt", "22222222" ) );
            CORE::CResourceMetaData after;
            ASSERT_TRUE( vfs.GetFileMetaData( "/spk/same.tpk/m.txt", after ) && after.hasVersion && after.version != before.version );
            ASSERT_TRUE( after.hasResourceSizeInBytes && before.hasResourceSizeInBytes && after.resourceSizeInBytes == before.resourceSizeInBytes );

            // the lease of the owner went with the pack to its new mount, and there is one mount
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/same.tpk", "a" ) && 1 == Host().GetOpenCount() );
            CORE::CString openRevision;
            CORE::CString fileRevision;
            ASSERT_TRUE( Host().GetOpenRevision( "/spk/same.tpk", openRevision ) && vfs.GetSubArchiveRevision( "/spk/same.tpk", fileRevision ) && openRevision == fileRevision );

            // the file is gone: the members are not served any more
            ASSERT_TRUE( CORE::DeleteFile( packPath ) );
            ASSERT_FALSE( vfs.FileExists( "/spk/same.tpk/m.txt" ) );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/same.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        Host().SetSubArchiveRecheckMs( VFS::CVfsSubArchiveHost::DefaultSubArchiveRecheckMs );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The file of an open pack is looked at once in the recheck time by the calls that reach its members, and always by an open" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveRecheckMs( 60000 );
            const CORE::CString packPath = RootFile( "rate.tpk" );
            TPackEntries first;
            AddEntry( first, "m.txt", "AAAAAAAA" );
            REQUIRE( WritePack( packPath, first ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/rate.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/rate.tpk/m.txt", "AAAAAAAA" ) );

            MT::ThreadDelay( 20 );
            TPackEntries second;
            AddEntry( second, "m.txt", "BBBBBBBB" );
            REQUIRE( WritePack( packPath, second ) );

            // inside the recheck time the pack as it was mounted is served: it is looked at once in a while, not at every call
            ASSERT_TRUE( HasText( "/spk/rate.tpk/m.txt", "AAAAAAAA" ) );

            // an open looks at the file whatever the time, and the pack is mounted again
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/rate.tpk", "b", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/rate.tpk/m.txt", "BBBBBBBB" ) );

            // the time is a setting of the host: a short one lets the next call after it look
            Host().SetSubArchiveRecheckMs( 30 );
            MT::ThreadDelay( 20 );
            TPackEntries third;
            AddEntry( third, "m.txt", "CCCCCCCC" );
            REQUIRE( WritePack( packPath, third ) );
            MT::ThreadDelay( 80 );
            ASSERT_TRUE( HasText( "/spk/rate.tpk/m.txt", "CCCCCCCC" ) );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/rate.tpk", "b" ) && 1 == Host().GetOpenCount() );
            ResetHost();
            CORE::DeleteFile( packPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        Host().SetSubArchiveRecheckMs( VFS::CVfsSubArchiveHost::DefaultSubArchiveRecheckMs );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An open that mounts a changed pack again keeps the leases of the other owners, as the recheck does, and each owner can still close its own" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveRecheckMs( 60000 );
            const CORE::CString packPath = RootFile( "owners.tpk" );
            TPackEntries first;
            AddEntry( first, "m.txt", "AAAAAAAA" );
            REQUIRE( WritePack( packPath, first ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/owners.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/owners.tpk", "b", "", folder ).IsSuccess() );

            MT::ThreadDelay( 20 );
            TPackEntries second;
            AddEntry( second, "m.txt", "BBBBBBBB" );
            REQUIRE( WritePack( packPath, second ) );

            // owner a opens again: the pack is mounted at its new revision, and b still holds it
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/owners.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/owners.tpk/m.txt", "BBBBBBBB" ) );
            ASSERT_TRUE( 1 == Host().GetOpenCount() );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/owners.tpk", "a" ) && 1 == Host().GetLeaseCount( "/spk/owners.tpk", "b" ) && 2 == Host().GetLeaseCount( "/spk/owners.tpk", "" ) );

            // the close of b releases its lease, the one of a stays
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/owners.tpk", "b" ).IsSuccess() );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/owners.tpk", "b" ) && 1 == Host().GetLeaseCount( "/spk/owners.tpk", "a" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/owners.tpk", "a" ).IsSuccess() );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/owners.tpk", "" ) );
            ResetHost();
            CORE::DeleteFile( packPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        Host().SetSubArchiveRecheckMs( VFS::CVfsSubArchiveHost::DefaultSubArchiveRecheckMs );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack inside packs inside packs: replacing the outermost file replaces what the members at the bottom serve, the leases stay, and the revision stays short" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveRecheckMs( 0 );
            Host().SetMaxOpenSubArchivesPerOwner( 0 );
            Host().SetMaxOpenSubArchives( 0 );

            // 24 levels: each pack holds the next one as "n.tpk", the last one holds "leaf.txt"
            const UInt32 depth = 24;
            const CORE::CString packPath = RootFile( "deep.tpk" );
            CORE::CString leafPath = "/spk/deep.tpk";
            for ( UInt32 level=1; level<depth; ++level )
                leafPath += "/n.tpk";
            leafPath += "/leaf.txt";

            for ( UInt32 round=0; round<2; ++round )
            {
                TPackEntries leaf;
                AddEntry( leaf, "leaf.txt", 0 == round ? "bottom one" : "bottom two" );
                CORE::CDynamicBuffer bytes;
                BuildPack( leaf, bytes );
                for ( UInt32 level=1; level<depth; ++level )
                {
                    TPackEntries wrapper;
                    wrapper.push_back( SPackEntry() );
                    wrapper.back().name = "n.tpk";
                    wrapper.back().data = bytes;
                    BuildPack( wrapper, bytes );
                }
                REQUIRE( bytes.WriteContentToFile( packPath, 0, true ) );

                if ( 0 == round )
                {
                    CORE::CString packFile = "/spk/deep.tpk";
                    CORE::CString folder;
                    for ( UInt32 level=0; level<depth; ++level )
                    {
                        REQUIRE( vfs.OpenSubArchive( packFile, "deep", "", folder ).IsSuccess() );
                        packFile += "/n.tpk";
                    }
                    ASSERT_TRUE( depth == Host().GetOpenCount() );
                    ASSERT_TRUE( HasText( leafPath, "bottom one" ) );
                }
                else
                {
                    // same sizes, other bytes, and nobody opens anything
                    ASSERT_TRUE( HasText( leafPath, "bottom two" ) );
                    ASSERT_TRUE( depth == Host().GetOpenCount() );
                }

                CORE::CResourceMetaData meta;
                ASSERT_TRUE( vfs.GetFileMetaData( leafPath, meta ) && meta.hasVersion );
                static CORE::CString firstVersion;
                if ( 0 == round )
                {
                    firstVersion = meta.version;
                    ASSERT_TRUE( meta.version.ByteSize() - 1 <= VFS::CVfsSubArchiveHost::MaxRevisionBytes );
                }
                else
                {
                    ASSERT_TRUE( meta.version != firstVersion );
                    ASSERT_TRUE( meta.version.ByteSize() - 1 <= VFS::CVfsSubArchiveHost::MaxRevisionBytes );
                    CORE::CString lastPack = "/spk/deep.tpk";
                    for ( UInt32 level=1; level<depth; ++level )
                        lastPack += "/n.tpk";
                    ASSERT_TRUE( 1 == Host().GetLeaseCount( lastPack, "deep" ) );
                }
                MT::ThreadDelay( 20 );
            }
            ResetHost();
            CORE::DeleteFile( packPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        Host().SetMaxOpenSubArchivesPerOwner( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner );
        Host().SetMaxOpenSubArchives( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchives );
        Host().SetSubArchiveRecheckMs( VFS::CVfsSubArchiveHost::DefaultSubArchiveRecheckMs );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The revision of a member is the revision of the pack, a separator and the size and time of the member, and one that is too long is a hash of that" )
        try
        {
            CORE::CString composed = VFS::CVfsSubArchiveHost::ComposeRevision( "", 10, true, 20, true );
            ASSERT_TRUE( "10:20" == composed );
            composed = VFS::CVfsSubArchiveHost::ComposeRevision( "7:8", 10, true, 20, true );
            ASSERT_TRUE( "7:8/10:20" == composed );
            composed = VFS::CVfsSubArchiveHost::ComposeRevision( "7:8", 10, false, 0, false );
            ASSERT_TRUE( "7:8/?:?" == composed );

            // a pack revision of any length: the result stays below the limit and differs when anything of the input does
            CORE::CString longPack;
            for ( UInt32 i=0; i<100; ++i )
                longPack += "12345:67890/";
            const CORE::CString a = VFS::CVfsSubArchiveHost::ComposeRevision( longPack, 10, true, 20, true );
            const CORE::CString b = VFS::CVfsSubArchiveHost::ComposeRevision( longPack, 11, true, 20, true );
            const CORE::CString c = VFS::CVfsSubArchiveHost::ComposeRevision( longPack + "x", 10, true, 20, true );
            ASSERT_TRUE( a.ByteSize() - 1 <= VFS::CVfsSubArchiveHost::MaxRevisionBytes && b.ByteSize() - 1 <= VFS::CVfsSubArchiveHost::MaxRevisionBytes );
            ASSERT_TRUE( a != b && a != c && b != c );
            ASSERT_TRUE( a == VFS::CVfsSubArchiveHost::ComposeRevision( longPack, 10, true, 20, true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Concurrent opens of one path wait for the same mount, which happens once" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            const UInt32 loadsBefore = CTestPackArchive::loads.Load();

            // the first mount is held in the load of the archive, the second open has to wait for it
            CTestPackArchive::hold.Store( 1 );
            VFS::CVfsAsyncResultPtr first;
            VFS::CVfsAsyncResultPtr second;
            CORE::CFutureResult futureA = vfs.OpenSubArchiveAsync( "/spk/x.tpk", "owner:a", "", first );
            REQUIRE( futureA.HasAFuture() );
            for ( UInt32 waited=0; waited<10000 && loadsBefore == CTestPackArchive::loads.Load(); ++waited )
                MT::ThreadDelay( 1 );
            REQUIRE( loadsBefore + 1 == CTestPackArchive::loads.Load() );
            CORE::CFutureResult futureB = vfs.OpenSubArchiveAsync( "/spk/x.tpk", "owner:b", "", second );
            REQUIRE( futureB.HasAFuture() );
            MT::ThreadDelay( 200 );
            ASSERT_FALSE( futureA.IsReady() );
            ASSERT_FALSE( futureB.IsReady() );
            CTestPackArchive::hold.Store( 0 );

            ASSERT_TRUE( WaitReady( futureA, 20000 ) && WaitReady( futureB, 20000 ) );
            ASSERT_TRUE( first->result.IsSuccess() && second->result.IsSuccess() );
            ASSERT_TRUE( "/spk/x.tpk/" == first->folderPath && "/spk/x.tpk/" == second->folderPath );
            ASSERT_TRUE( loadsBefore + 1 == CTestPackArchive::loads.Load() );
            ASSERT_TRUE( 1 == Host().GetOpenCount() && 2 == Host().GetLeaseCount( "/spk/x.tpk", "" ) );
            ASSERT_TRUE( HasText( "/spk/x.tpk/hello.txt", "hello from x" ) );
            ResetHost();
        }
        catch ( ... )
        {
            CTestPackArchive::hold.Store( 0 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack inside a pack opens through a type that loads from a resource and goes with the pack that holds it" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.FileExists( "/spk/outer.tpk/inner.tpk" ) );

            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/outer.tpk/inner.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/outer.tpk/inner.tpk/" ) );

            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( "/spk/outer.tpk/inner.tpk/" == folder );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/outer.tpk/inner.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );
            ASSERT_TRUE( HasText( "/spk/outer.tpk/inner.tpk/deep.txt", "deep inside" ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/outer.tpk/inner.tpk" ) && vfs.DirExists( "/spk/outer.tpk/inner.tpk/" ) );
            ASSERT_TRUE( 2 == Host().GetOpenCount() );

            // unmounting the pack that holds the inner one takes the inner one first
            {
                MT::CScopeMutex lock( CTestPackArchive::unloadLock );
                CTestPackArchive::unloaded.clear();
            }
            ASSERT_TRUE( vfs.UnmountArchiveByName( MountNameOf( "/spk/outer.tpk" ) ) );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/outer.tpk/" ) || vfs.IsMountedArchive( "/spk/outer.tpk/inner.tpk/" ) );
            ASSERT_TRUE( 0 == Host().GetOpenCount() );
            {
                MT::CScopeMutex lock( CTestPackArchive::unloadLock );
                ASSERT_TRUE( 2 == CTestPackArchive::unloaded.size() );
                ASSERT_TRUE( CTestPackArchive::unloaded.size() == 2 && CTestPackArchive::unloaded[ 0 ] == MountNameOf( "/spk/outer.tpk/inner.tpk" ) && CTestPackArchive::unloaded[ 1 ] == MountNameOf( "/spk/outer.tpk" ) );
            }
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file that is no archive, that is damaged or that cannot be opened in its place gives the result that tells why" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;

            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == vfs.OpenSubArchive( "/spk/plain.txt", "a", "", folder ).result );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == vfs.OpenSubArchive( "/spk/missing.tpk", "a", "", folder ).result );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_A_FILE == vfs.OpenSubArchive( "/spk", "a", "", folder ).result );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_INVALID_PATH == vfs.OpenSubArchive( "", "a", "", folder ).result );

            // claimed by a type that could not load it
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( "/spk/bad.tpk", "a", "", folder ).result );
            ASSERT_TRUE( 0 == Host().GetOpenCount() && !vfs.IsMountedArchive( "/spk/bad.tpk" ) );

            // a type that reads from a path only: fine for a file of the file system
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/path.tpp", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/spk/path.tpp/other.txt", "other" ) );

            // inside a pack: a type that says so cannot be opened, and is not an archive in the state either
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/outer.tpk/inner.tpp", state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED == vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpp", "a", "", folder ).result );

            // a type that only answers false without a reason is told by the answer
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED == vfs.OpenSubArchive( "/spk/outer.tpk/inner.tps", "a", "", folder ).result );

            // a type that loads from a resource and says why it failed: damaged
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( "/spk/outer.tpk/badinner.tpk", "a", "", folder ).result );
            ASSERT_TRUE( 2 == Host().GetOpenCount() );

            // a plain file of a pack is no archive
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/outer.tpk/plain.txt", state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == vfs.OpenSubArchive( "/spk/outer.tpk/plain.txt", "a", "", folder ).result );
            ResetHost();

            // switched off
            Host().SetEnabled( false );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).result );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.GetSubArchiveState( "/spk/x.tpk", state ).result && CORE::SUBARCHIVESTATE_UNKNOWN == state );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack with the reference tree of the conformance suite reads back as the tree" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/tree.tpk", "a", "", folder ).IsSuccess() );

            // every file of the tree that is in the pack has its size and its content
            UInt32 checked = 0;
            bool allMatch = true;
            for ( size_t i=0; i<tree.GetEntries().size(); ++i )
            {
                const CArchiveConformanceTree::SEntry& entry = tree.GetEntries()[ i ];
                const CORE::CString path = "/spk/tree.tpk/" + entry.path;
                if ( entry.isDirectory )
                {
                    allMatch = vfs.DirExists( path + "/" ) && allMatch;
                    continue;
                }
                if ( treeFiles.find( entry.path ) == treeFiles.end() )
                    continue;
                CORE::CDynamicBuffer loaded;
                if ( !vfs.LoadFile( loaded, path, "rb" ) || loaded.GetDataSize() != entry.size ||
                     ( entry.size > 0 && !CArchiveConformanceTree::CheckEntryContent( entry, 0, loaded.GetConstBufferPtr(), loaded.GetDataSize() ) ) )
                {
                    allMatch = false;
                }
                ++checked;
            }
            ASSERT_TRUE( allMatch );
            ASSERT_TRUE( checked > 20 );

            // and the listings of a few directories are those of the tree
            const char* const dirs[] = { "", CArchiveConformanceTree::FilterDir, CArchiveConformanceTree::DupDir, CArchiveConformanceTree::ManyFilesDir };
            for ( size_t d=0; d<sizeof( dirs ) / sizeof( dirs[ 0 ] ); ++d )
            {
                CArchiveConformanceTree::TStringVector expectedFiles;
                tree.GetDescendantPaths( dirs[ d ], false, true, false, expectedFiles );
                CORE::CString::StringSet expected;
                for ( size_t e=0; e<expectedFiles.size(); ++e )
                    if ( treeFiles.find( expectedFiles[ e ] ) != treeFiles.end() )
                        expected.insert( CArchiveConformanceTree::LeafName( expectedFiles[ e ] ) );

                VFS::CVFS::TStringVector listed;
                const CORE::CString location = "" == CORE::CString( dirs[ d ] ) ? CORE::CString( "/spk/tree.tpk/" ) : "/spk/tree.tpk/" + CORE::CString( dirs[ d ] ) + "/";
                vfs.GetFileList( listed, location, false, false, CORE::CString::EmptyStringSet );
                CORE::CString::StringSet actual;
                for ( size_t l=0; l<listed.size(); ++l )
                    actual.insert( listed[ l ] );
                ASSERT_TRUE( expected == actual );
            }
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Unmounting everything takes the packs first, the one inside a pack before the pack" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( 3 == Host().GetOpenCount() );
            {
                MT::CScopeMutex lock( CTestPackArchive::unloadLock );
                CTestPackArchive::unloaded.clear();
            }

            // the root of this suite goes with everything else; the same root is mounted again for the cases after this one
            vfs.UnmountAllArchives();
            ASSERT_TRUE( 0 == Host().GetOpenCount() );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/outer.tpk" ) || vfs.IsMountedArchive( "/spk/x.tpk" ) || vfs.IsMountedArchive( "/spk/outer.tpk/inner.tpk" ) );
            {
                MT::CScopeMutex lock( CTestPackArchive::unloadLock );
                ASSERT_TRUE( 3 == CTestPackArchive::unloaded.size() );
                Int32 innerAt = -1;
                Int32 outerAt = -1;
                for ( size_t i=0; i<CTestPackArchive::unloaded.size(); ++i )
                {
                    if ( CTestPackArchive::unloaded[ i ] == MountNameOf( "/spk/outer.tpk/inner.tpk" ) )
                        innerAt = (Int32) i;
                    if ( CTestPackArchive::unloaded[ i ] == MountNameOf( "/spk/outer.tpk" ) )
                        outerAt = (Int32) i;
                }
                ASSERT_TRUE( innerAt >= 0 && outerAt >= 0 && innerAt < outerAt );
            }
            ASSERT_TRUE( vfs.AddRoot( rootDir, "subarchivetestroot", false, false, "/spk" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The settings are read from the configuration and written back" )
        try
        {
            ResetHost();
            CORE::CDataNode vfsNode( "VFS" );
            CORE::CDataNode* node = vfsNode.AddChild( "SubArchives" );
            REQUIRE( GUCEF_NULL != node );
            node->SetAttribute( "enabled", false );
            node->SetAttribute( "maxOpenSubArchives", (UInt32) 7 );
            node->SetAttribute( "maxOpenSubArchivesPerOwner", (UInt32) 3 );
            node->SetAttribute( "subArchiveIdleSeconds", (UInt32) 42 );
            ASSERT_TRUE( Host().LoadConfig( vfsNode ) );
            ASSERT_FALSE( Host().IsEnabled() );
            ASSERT_TRUE( 7 == Host().GetMaxOpenSubArchives() && 3 == Host().GetMaxOpenSubArchivesPerOwner() && 42 == Host().GetSubArchiveIdleSeconds() );

            CORE::CDataNode saved( "VFS" );
            ASSERT_TRUE( Host().SaveConfig( saved ) );
            const CORE::CDataNode* savedNode = saved.FindChild( "SubArchives", false );
            REQUIRE( GUCEF_NULL != savedNode );
            ASSERT_FALSE( savedNode->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( true, true ) );
            ASSERT_TRUE( 7 == savedNode->GetAttributeValueOrChildValueByName( "maxOpenSubArchives" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( 3 == savedNode->GetAttributeValueOrChildValueByName( "maxOpenSubArchivesPerOwner" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( 42 == savedNode->GetAttributeValueOrChildValueByName( "subArchiveIdleSeconds" ).AsUInt32( 0, true ) );

            // a configuration without the node leaves the settings as they are
            CORE::CDataNode empty( "VFS" );
            ASSERT_TRUE( Host().LoadConfig( empty ) && !Host().IsEnabled() && 7 == Host().GetMaxOpenSubArchives() );

            ResetHost();
            CORE::CDataNode defaults( "VFS" );
            ASSERT_TRUE( Host().SaveConfig( defaults ) );
            const CORE::CDataNode* defaultsNode = defaults.FindChild( "SubArchives", false );
            REQUIRE( GUCEF_NULL != defaultsNode );
            ASSERT_TRUE( defaultsNode->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( false, true ) );
            ASSERT_TRUE( 64 == defaultsNode->GetAttributeValueOrChildValueByName( "maxOpenSubArchives" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( 16 == defaultsNode->GetAttributeValueOrChildValueByName( "maxOpenSubArchivesPerOwner" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( 600 == defaultsNode->GetAttributeValueOrChildValueByName( "subArchiveIdleSeconds" ).AsUInt32( 0, true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The file system access of the VFS forwards the sub archive calls to the VFS" )
        try
        {
            REQUIRE( vfs.FileExists( "/spk/x.tpk" ) );
            ResetHost();
            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "subarchive" ) )->CreateSharedPtr();
            CORE::IFileSystemAccess& access = *accessPtr;

            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetSubArchiveState( "/spk/x.tpk", state ) && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetSubArchiveState( "/spk/plain.txt", state ) && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access.TryGetSubArchiveState( "/spk/missing.tpk", state ) );
            ASSERT_FALSE( vfs.IsMountedArchive( "/spk/x.tpk/" ) );

            CORE::CString folder;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryOpenSubArchive( "/spk/x.tpk", "fsa", "", folder ) );
            ASSERT_TRUE( "/spk/x.tpk/" == folder );
            ASSERT_TRUE( vfs.DirExists( "/spk/x.tpk/" ) && 1 == Host().GetLeaseCount( "/spk/x.tpk", "fsa" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetSubArchiveState( "/spk/x.tpk", state ) && CORE::SUBARCHIVESTATE_OPEN == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == access.TryOpenSubArchive( "/spk/x.tpk", "fsa2", "stale", folder ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == access.TryOpenSubArchive( "/spk/bad.tpk", "fsa", "", folder ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryCloseSubArchive( "/spk/x.tpk", "fsa" ) );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/x.tpk", "fsa" ) );

            // the asynchronous form of the interface runs the same call on a pool thread
            CORE::CFutureResult future( CORE::TASKSTATUS_QUEUEING_FAILED );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryOpenSubArchiveAsync( "/spk/y.tpk", "fsa", "", future ) );
            ASSERT_TRUE( WaitReady( future, 20000 ) );
            CORE::CString asyncFolder;
            ASSERT_TRUE( CORE::IFileSystemAccess::TryGetAsyncFolderPath( future, asyncFolder ) && "/spk/y.tpk/" == asyncFolder );
            ASSERT_TRUE( vfs.DirExists( "/spk/y.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file of a remote archive is opened by the remote archive, one that cannot says so" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            TPackEntries remotePack;
            AddEntry( remotePack, "docs/p.zip", "not read by the VFS" );
            REQUIRE( WritePack( RootFile( "remote.tpr" ), remotePack ) );
            REQUIRE( vfs.MountArchive( "remotefwd", RootFile( "remote.tpr" ), CTestRemoteForwardArchive::TypeName, "/rfwd", false, false, RootFile( "remote.tpr" ) ) );
            REQUIRE( vfs.MountArchive( "remotedef", RootFile( "remote.tpr" ), CTestRemoteDefaultsArchive::TypeName, "/rdef", false, false, RootFile( "remote.tpr" ) ) );

            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( "/rfwd/docs/p.zip", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( "docs/p.zip" == CTestRemoteForwardArchive::lastStatePath );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/rfwd/docs/p.zip", "peer:1", "r1", folder ).IsSuccess() );
            ASSERT_TRUE( "docs/p.zip" == CTestRemoteForwardArchive::lastOpenPath && "peer:1" == CTestRemoteForwardArchive::lastOpenOwner && "r1" == CTestRemoteForwardArchive::lastOpenRevision );
            ASSERT_TRUE( "/rfwd/docs/p.zip/" == folder );

            ASSERT_TRUE( vfs.CloseSubArchive( "/rfwd/docs/p.zip", "peer:1" ).IsSuccess() );
            ASSERT_TRUE( "docs/p.zip" == CTestRemoteForwardArchive::lastClosePath && "peer:1" == CTestRemoteForwardArchive::lastCloseOwner );

            // the host of the VFS has nothing of it
            ASSERT_TRUE( 0 == Host().GetOpenCount() );

            // the remote archive that has no sub archive calls of its own: the defaults
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.GetSubArchiveState( "/rdef/docs/p.zip", state ).result && CORE::SUBARCHIVESTATE_UNKNOWN == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.OpenSubArchive( "/rdef/docs/p.zip", "peer:1", "", folder ).result && folder.IsNULLOrEmpty() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.CloseSubArchive( "/rdef/docs/p.zip", "peer:1" ).result );

            ASSERT_TRUE( vfs.UnmountArchiveByName( "remotefwd" ) && vfs.UnmountArchiveByName( "remotedef" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END


    // ---- zip files inside a zip file, read through the zip plugin

    const bool zipTypeReady = EnsureZipPluginAnswersForZip();
    const CORE::CString zipRootDir = ZipRootDir();
    CORE::CreateDirs( zipRootDir );

    CORE::CDynamicBuffer smallText;
    smallText.Append( "hello from the inner zip", 24, true );
    CORE::CDynamicBuffer readmeText;
    readmeText.Append( "inner readme", 12, true );
    CORE::CDynamicBuffer bigStored;             // over 3 MiB, stored
    FillPattern( 11, 3 * 1024 * 1024 + 123, bigStored );
    CORE::CDynamicBuffer bigDeflated;           // over 1 MiB, deflated
    FillPattern( 12, 1500000 + 777, bigDeflated );
    CORE::CDynamicBuffer midDeflated;
    FillPattern( 13, 200000, midDeflated );

    TZipMembers innerMembers;
    AddZipFile( innerMembers, "small.txt", smallText, false );
    AddZipDirectory( innerMembers, "docs/" );
    AddZipFile( innerMembers, "docs/readme.txt", readmeText, false );
    AddZipFile( innerMembers, "big.bin", bigStored, false );
    AddZipFile( innerMembers, "bigdef.bin", bigDeflated, true );
    AddZipFile( innerMembers, "mid.bin", midDeflated, true );
    bool zipsMade = zipTypeReady && WriteZipFile( CORE::CombinePath( zipRootDir, "innerbuild.zip" ), innerMembers );

    CORE::CDynamicBuffer innerZipBytes;
    zipsMade = zipsMade && innerZipBytes.LoadContentFromFile( CORE::CombinePath( zipRootDir, "innerbuild.zip" ) );
    CORE::CDynamicBuffer truncatedZipBytes;
    if ( innerZipBytes.GetDataSize() > 100 )
        truncatedZipBytes.CopyFrom( innerZipBytes.GetDataSize() / 2, innerZipBytes.GetConstBufferPtr() );
    CORE::CDynamicBuffer notZipBytes;
    for ( UInt32 i=0; i<10; ++i )
        notZipBytes.Append( "this is not a zip file at all, ", 31, true );
    CORE::CDynamicBuffer emptyBytes;

    TZipMembers outerMembers;
    AddZipFile( outerMembers, "inner.zip", innerZipBytes, false );
    AddZipFile( outerMembers, "innerdef.zip", innerZipBytes, true );
    AddZipFile( outerMembers, "bad.zip", notZipBytes, false );
    AddZipFile( outerMembers, "trunc.zip", truncatedZipBytes, false );
    AddZipFile( outerMembers, "empty.zip", emptyBytes, false );
    AddZipFile( outerMembers, "plain.txt", smallText, false );
    zipsMade = zipsMade && WriteZipFile( CORE::CombinePath( zipRootDir, "outer.zip" ), outerMembers );
    const bool zipRootMounted = zipsMade && vfs.AddRoot( zipRootDir, "subarchivezipsroot", false, false, "/zpk" );
    CORE::CreateDirs( CORE::CombinePath( zipRootDir, "out" ) );
    const bool zipOutMounted = vfs.AddRoot( CORE::CombinePath( zipRootDir, "out" ), "subarchivezipsout", true, false, "/zout" );

    GUCEF_TESTFW_TESTCASE( "Test: A zip type answers for zip files" )
        try
        {
            ASSERT_TRUE( zipTypeReady );
            ASSERT_TRUE( zipsMade && zipRootMounted );
            CORE::CString type;
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "/zpk/outer.zip", type ) && "zip" == type );
            VFS::CVFS::TArchivePtr archive = vfs.CreateArchive( "zip" );
            ASSERT_FALSE( archive.IsNULL() );
            if ( !archive.IsNULL() )
                ASSERT_TRUE( archive->CanLoadFromResource() && "zip" == archive->GetType() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A zip inside a zip opens in place, lists, and its members read in full" )
        try
        {
            REQUIRE( zipTypeReady && zipsMade && zipRootMounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;

            ASSERT_TRUE( vfs.GetSubArchiveState( "/zpk/outer.zip", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( "/zpk/outer.zip/" == folder && vfs.FileExists( "/zpk/outer.zip/inner.zip" ) );

            // a zip inside the zip is a zip that can be opened, and nothing is mounted by asking
            ASSERT_TRUE( vfs.GetSubArchiveState( "/zpk/outer.zip/inner.zip", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/zpk/outer.zip/innerdef.zip", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/zpk/outer.zip/plain.txt", state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_FALSE( vfs.IsMountedArchive( "/zpk/outer.zip/inner.zip/" ) );
            ASSERT_TRUE( 1 == Host().GetOpenCount() );

            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip/inner.zip", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( "/zpk/outer.zip/inner.zip/" == folder );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/zpk/outer.zip/inner.zip", state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );
            ASSERT_TRUE( 2 == Host().GetOpenCount() );
            ASSERT_TRUE( vfs.DirExists( "/zpk/outer.zip/inner.zip/" ) && vfs.DirExists( "/zpk/outer.zip/inner.zip/docs/" ) );

            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "/zpk/outer.zip/inner.zip/", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 4 == files.size() && ListHas( files, "small.txt" ) && ListHas( files, "big.bin" ) && ListHas( files, "bigdef.bin" ) && ListHas( files, "mid.bin" ) );
            files.clear();
            vfs.GetFileList( files, "/zpk/outer.zip/inner.zip/docs/", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 1 == files.size() && ListHas( files, "readme.txt" ) );

            ASSERT_TRUE( HasText( "/zpk/outer.zip/inner.zip/small.txt", "hello from the inner zip" ) );
            ASSERT_TRUE( HasText( "/zpk/outer.zip/inner.zip/docs/readme.txt", "inner readme" ) );
            ASSERT_TRUE( vfs.GetFileSize( "/zpk/outer.zip/inner.zip/big.bin" ) == bigStored.GetDataSize() );

            // a member of over 1 MiB, stored and deflated, in full
            CORE::CDynamicBuffer loaded;
            ASSERT_TRUE( LoadAll( vfs, loaded, "/zpk/outer.zip/inner.zip/big.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == bigStored.GetDataSize() && CheckPattern( 11, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ASSERT_TRUE( LoadAll( vfs, loaded, "/zpk/outer.zip/inner.zip/bigdef.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == bigDeflated.GetDataSize() && CheckPattern( 12, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ASSERT_TRUE( LoadAll( vfs, loaded, "/zpk/outer.zip/inner.zip/mid.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == midDeflated.GetDataSize() && CheckPattern( 13, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );

            // the same zip, as a deflated member of the outer zip
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip/innerdef.zip", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/zpk/outer.zip/innerdef.zip/small.txt", "hello from the inner zip" ) );
            ASSERT_TRUE( LoadAll( vfs, loaded, "/zpk/outer.zip/innerdef.zip/big.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == bigStored.GetDataSize() && CheckPattern( 11, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( "/zpk/outer.zip/inner.zip/" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Seeking inside the members of a zip inside a zip reads the bytes of that position" )
        try
        {
            REQUIRE( zipTypeReady && zipsMade && zipRootMounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip/inner.zip", "a", "", folder ).IsSuccess() );

            VFS::TBasicVfsResourcePtr stored = vfs.GetFile( "/zpk/outer.zip/inner.zip/big.bin", "rb", false );
            VFS::TBasicVfsResourcePtr deflated = vfs.GetFile( "/zpk/outer.zip/inner.zip/bigdef.bin", "rb", false );
            REQUIRE( !stored.IsNULL() && !deflated.IsNULL() );
            CORE::IOAccessPtr storedAccess = stored->GetAccess();
            CORE::IOAccessPtr deflatedAccess = deflated->GetAccess();
            REQUIRE( !storedAccess.IsNULL() && !deflatedAccess.IsNULL() );
            ASSERT_TRUE( storedAccess->GetSize() == bigStored.GetDataSize() && deflatedAccess->GetSize() == bigDeflated.GetDataSize() );

            const UInt64 storedPositions[] = { 2 * 1024 * 1024 + 17, 100, 1024 * 1024 - 1, 3 * 1024 * 1024 - 4096, 0 };
            CORE::CDynamicBuffer chunk;
            for ( UInt32 i=0; i<sizeof( storedPositions ) / sizeof( storedPositions[ 0 ] ); ++i )
            {
                // the chunk and the position after it, with the reads of the other member in between
                ASSERT_TRUE( ReadAt( storedAccess, storedPositions[ i ], 4096, chunk ) );
                ASSERT_TRUE( CheckPattern( 11, storedPositions[ i ], static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 4096 ) );
                ASSERT_TRUE( storedAccess->Tell() == storedPositions[ i ] + 4096 );

                const UInt64 other = ( storedPositions[ i ] * 7 + 1000 ) % ( bigDeflated.GetDataSize() - 5000 );
                ASSERT_TRUE( ReadAt( deflatedAccess, other, 3000, chunk ) );
                ASSERT_TRUE( CheckPattern( 12, other, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 3000 ) );
            }

            // from the end, and the end itself
            ASSERT_TRUE( 0 == storedAccess->Seek( -100, SEEK_END ) );
            ASSERT_TRUE( storedAccess->Tell() == bigStored.GetDataSize() - 100 );
            chunk.SetDataSize( 200 );
            ASSERT_TRUE( 100 == storedAccess->Read( chunk.GetBufferPtr(), 1, 200 ) );
            ASSERT_TRUE( CheckPattern( 11, bigStored.GetDataSize() - 100, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 100 ) );
            ASSERT_TRUE( 0 == storedAccess->Read( chunk.GetBufferPtr(), 1, 10 ) );

            // relative to the current position
            ASSERT_TRUE( 0 == storedAccess->Seek( 5000, SEEK_SET ) && 0 == storedAccess->Seek( 1000, SEEK_CUR ) );
            ASSERT_TRUE( ReadAt( storedAccess, 6000, 16, chunk ) && CheckPattern( 11, 6000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 16 ) );
            ASSERT_TRUE( 0 == deflatedAccess->Seek( -50, SEEK_END ) );
            chunk.SetDataSize( 50 );
            ASSERT_TRUE( 50 == deflatedAccess->Read( chunk.GetBufferPtr(), 1, 50 ) );
            ASSERT_TRUE( CheckPattern( 12, bigDeflated.GetDataSize() - 50, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 50 ) );

            stored.Unlink();
            deflated.Unlink();
            storedAccess.Unlink();
            deflatedAccess.Unlink();
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A zip inside a zip that is damaged, cut short, empty or no zip gives ARCHIVE_DAMAGED and mounts nothing" )
        try
        {
            REQUIRE( zipTypeReady && zipsMade && zipRootMounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip", "a", "", folder ).IsSuccess() );

            const char* damagedFiles[] = { "bad.zip", "trunc.zip", "empty.zip" };
            for ( UInt32 i=0; i<sizeof( damagedFiles ) / sizeof( damagedFiles[ 0 ] ); ++i )
            {
                const CORE::CString path = CORE::CString( "/zpk/outer.zip/" ) + damagedFiles[ i ];
                ASSERT_TRUE( vfs.GetSubArchiveState( path, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( path, "a", "", folder ).result );
                ASSERT_FALSE( vfs.DirExists( path + "/" ) );
                ASSERT_FALSE( vfs.GetLastMountFailureDetail().IsNULLOrEmpty() );
                ASSERT_TRUE( 1 == Host().GetOpenCount() );
            }
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == vfs.OpenSubArchive( "/zpk/outer.zip/plain.txt", "a", "", folder ).result );

            // the good one still opens after the failed ones
            ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip/inner.zip", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/zpk/outer.zip/inner.zip/small.txt", "hello from the inner zip" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Members of a zip inside a zip that are open at the same time keep their own positions, and opening and closing it again is repeatable" )
        try
        {
            REQUIRE( zipTypeReady && zipsMade && zipRootMounted && zipOutMounted );
            ResetHost();
            CORE::CString folder;

            for ( UInt32 round=0; round<3; ++round )
            {
                ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip", "a", "", folder ).IsSuccess() );
                ASSERT_TRUE( vfs.OpenSubArchive( "/zpk/outer.zip/inner.zip", "a", "", folder ).IsSuccess() );

                // three members read in turns in small steps, each seen to continue where it was
                VFS::TBasicVfsResourcePtr first = vfs.GetFile( "/zpk/outer.zip/inner.zip/big.bin", "rb", false );
                VFS::TBasicVfsResourcePtr second = vfs.GetFile( "/zpk/outer.zip/inner.zip/bigdef.bin", "rb", false );
                VFS::TBasicVfsResourcePtr third = vfs.GetFile( "/zpk/outer.zip/inner.zip/mid.bin", "rb", false );
                REQUIRE( !first.IsNULL() && !second.IsNULL() && !third.IsNULL() );
                CORE::IOAccessPtr accessFirst = first->GetAccess();
                CORE::IOAccessPtr accessSecond = second->GetAccess();
                CORE::IOAccessPtr accessThird = third->GetAccess();
                CORE::CDynamicBuffer chunk;
                chunk.SetDataSize( 1000 );
                for ( UInt32 step=0; step<60; ++step )
                {
                    ASSERT_TRUE( 1000 == accessFirst->Read( chunk.GetBufferPtr(), 1, 1000 ) );
                    ASSERT_TRUE( CheckPattern( 11, (UInt64) step * 1000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) );
                    ASSERT_TRUE( 1000 == accessSecond->Read( chunk.GetBufferPtr(), 1, 1000 ) );
                    ASSERT_TRUE( CheckPattern( 12, (UInt64) step * 1000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) );
                    ASSERT_TRUE( 1000 == accessThird->Read( chunk.GetBufferPtr(), 1, 1000 ) );
                    ASSERT_TRUE( CheckPattern( 13, (UInt64) step * 1000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 1000 ) );
                }
                ASSERT_TRUE( 60000 == accessFirst->Tell() && 60000 == accessSecond->Tell() && 60000 == accessThird->Tell() );

                // a copy through the VFS reads a member to its end
                const CORE::CString target = "/zout/copy" + CORE::UInt32ToString( round ) + ".bin";
                ASSERT_TRUE( vfs.CopyFile( "/zpk/outer.zip/inner.zip/bigdef.bin", target, true ) );
                CORE::CDynamicBuffer copied;
                ASSERT_TRUE( copied.LoadContentFromFile( CORE::CombinePath( CORE::CombinePath( zipRootDir, "out" ), "copy" + CORE::UInt32ToString( round ) + ".bin" ) ) );
                ASSERT_TRUE( copied.GetDataSize() == bigDeflated.GetDataSize() && CheckPattern( 12, 0, static_cast< const UInt8* >( copied.GetConstBufferPtr() ), copied.GetDataSize() ) );

                first.Unlink();
                second.Unlink();
                third.Unlink();
                accessFirst.Unlink();
                accessSecond.Unlink();
                accessThird.Unlink();
                ResetHost();
                ASSERT_FALSE( vfs.IsMountedArchive( "/zpk/outer.zip/inner.zip/" ) || vfs.IsMountedArchive( "/zpk/outer.zip/" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ---- tar, tar.gz, 7z and VP archives inside a zip file, read through the libarchive and VP plugins

    const bool libArchiveReady = !vfs.CreateArchive( "tar" ).IsNULL() || TestArchiveUtils::LoadVfsPlugin( "vfspluginLIBARCHIVE" );
    const bool vpReady = !vfs.CreateArchive( "vp" ).IsNULL() || TestArchiveUtils::LoadVfsPlugin( "vfspluginVP" );
    const bool sevenZipReady = libArchiveReady && !vfs.CreateArchiveWriter( "7z" ).IsNULL();
    const CORE::CString nestedRootDir = CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SubArchive" ), "nroot" );
    CORE::CreateDirs( nestedRootDir );

    CORE::CDynamicBuffer helloText;
    helloText.Append( "hello from the inner archive", 28, true );
    CORE::CDynamicBuffer docText;
    docText.Append( "inner readme", 12, true );
    CORE::CDynamicBuffer dataOne;
    FillPattern( 21, 300000, dataOne );
    CORE::CDynamicBuffer dataTwo;
    FillPattern( 22, 250000, dataTwo );
    CORE::CDynamicBuffer dataBig;               // over 1 MiB
    FillPattern( 23, 1024 * 1024 + 300000 + 5, dataBig );

    TZipMembers archiveMembers;
    AddZipFile( archiveMembers, "hello.txt", helloText, false );
    AddZipDirectory( archiveMembers, "docs/" );
    AddZipFile( archiveMembers, "docs/readme.txt", docText, false );
    AddZipFile( archiveMembers, "one.bin", dataOne, false );
    AddZipFile( archiveMembers, "two.bin", dataTwo, false );
    AddZipFile( archiveMembers, "big.bin", dataBig, false );

    bool nestedMade = libArchiveReady;
    CORE::CDynamicBuffer tarBytes;
    CORE::CDynamicBuffer tgzBytes;
    CORE::CDynamicBuffer sevenZipBytes;
    nestedMade = nestedMade && WriteArchiveFile( "tar", CORE::CombinePath( nestedRootDir, "build.tar" ), archiveMembers ) && tarBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "build.tar" ) );
    nestedMade = nestedMade && WriteArchiveFile( "tgz", CORE::CombinePath( nestedRootDir, "build.tgz" ), archiveMembers ) && tgzBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "build.tgz" ) );
    if ( sevenZipReady )
        nestedMade = nestedMade && WriteArchiveFile( "7z", CORE::CombinePath( nestedRootDir, "build.7z" ), archiveMembers ) && sevenZipBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "build.7z" ) );

    CORE::CDynamicBuffer notArchiveBytes;
    for ( UInt32 i=0; i<40; ++i )
        notArchiveBytes.Append( "this is not an archive of any kind, ", 36, true );
    CORE::CDynamicBuffer truncatedTgzBytes;
    if ( tgzBytes.GetDataSize() > 1000 )
        truncatedTgzBytes.CopyFrom( tgzBytes.GetDataSize() / 2, tgzBytes.GetConstBufferPtr() );

    // the VP archive: files at the root and one directory
    TVpFiles vpFiles;
    AddVpFile( vpFiles, "hello.txt", helloText );
    AddVpFile( vpFiles, "one.bin", dataOne );
    AddVpFile( vpFiles, "two.bin", dataTwo );
    AddVpDirectory( vpFiles, "docs" );
    AddVpFile( vpFiles, "readme.txt", docText );
    AddVpLeaveDirectory( vpFiles );
    CORE::CDynamicBuffer vpBytes;
    BuildVpArchive( vpFiles, vpBytes );
    CORE::CDynamicBuffer badVpHeaderBytes;
    badVpHeaderBytes.Append( vpBytes, true );
    static_cast< UInt8* >( badVpHeaderBytes.GetBufferPtr() )[ 0 ] = 'X';
    CORE::CDynamicBuffer badVpIndexBytes;               // the index points past the end
    badVpIndexBytes.Append( vpBytes, true );
    {
        const UInt32 beyond = vpBytes.GetDataSize() + 1000;
        memcpy( static_cast< UInt8* >( badVpIndexBytes.GetBufferPtr() ) + 8, &beyond, 4 );
    }

    TZipMembers nestedOuter;
    AddZipFile( nestedOuter, "inner.tar", tarBytes, false );
    AddZipFile( nestedOuter, "innerdef.tar", tarBytes, true );
    AddZipFile( nestedOuter, "inner.tgz", tgzBytes, false );
    AddZipFile( nestedOuter, "inner.tar.gz", tgzBytes, false );
    if ( sevenZipReady )
        AddZipFile( nestedOuter, "inner.7z", sevenZipBytes, false );
    AddZipFile( nestedOuter, "bad.tar", notArchiveBytes, false );
    AddZipFile( nestedOuter, "trunc.tgz", truncatedTgzBytes, false );
    AddZipFile( nestedOuter, "inner.vp", vpBytes, false );
    AddZipFile( nestedOuter, "badheader.vp", badVpHeaderBytes, false );
    AddZipFile( nestedOuter, "badindex.vp", badVpIndexBytes, false );
    AddZipFile( nestedOuter, "plain.txt", helloText, false );
    nestedMade = nestedMade && WriteZipFile( CORE::CombinePath( nestedRootDir, "outer.zip" ), nestedOuter );
    {
        // the same archives on the file system, which are read by path
        nestedMade = nestedMade && vpBytes.WriteContentToFile( CORE::CombinePath( nestedRootDir, "direct.vp" ), 0, true );
        nestedMade = nestedMade && tarBytes.WriteContentToFile( CORE::CombinePath( nestedRootDir, "direct.tar" ), 0, true );
    }
    const bool nestedMounted = nestedMade && vfs.AddRoot( nestedRootDir, "subarchivenestedroot", false, false, "/npk" );

    GUCEF_TESTFW_TESTCASE( "Test: The libarchive, VP and zip types load from a resource" )
        try
        {
            REQUIRE( libArchiveReady && vpReady );
            const char* types[] = { "tar", "tgz", "7z", "iso", "vp", "zip" };
            for ( UInt32 i=0; i<sizeof( types ) / sizeof( types[ 0 ] ); ++i )
            {
                VFS::CVFS::TArchivePtr archive = vfs.CreateArchive( types[ i ] );
                ASSERT_FALSE( archive.IsNULL() );
                if ( !archive.IsNULL() )
                    ASSERT_TRUE( archive->CanLoadFromResource() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A tar, a tar.gz and a 7z inside a zip open in place through libarchive, list and read in full" )
        try
        {
            REQUIRE( libArchiveReady && nestedMade && nestedMounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "a", "", folder ).IsSuccess() );

            const char* inners[] = { "inner.tar", "innerdef.tar", "inner.tgz", "inner.tar.gz", "inner.7z" };
            for ( UInt32 i=0; i<sizeof( inners ) / sizeof( inners[ 0 ] ); ++i )
            {
                if ( 4 == i && !sevenZipReady )
                    continue;
                const CORE::CString inner = CORE::CString( "/npk/outer.zip/" ) + inners[ i ];
                const CORE::CString root = inner + "/";
                ASSERT_TRUE( vfs.GetSubArchiveState( inner, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
                ASSERT_FALSE( vfs.IsMountedArchive( root ) );
                ASSERT_TRUE( vfs.OpenSubArchive( inner, "a", "", folder ).IsSuccess() );
                ASSERT_TRUE( root == folder );
                ASSERT_TRUE( vfs.GetSubArchiveState( inner, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );

                VFS::CVFS::TStringVector files;
                vfs.GetFileList( files, root, false, false, CORE::CString::EmptyStringSet );
                ASSERT_TRUE( 4 == files.size() && ListHas( files, "hello.txt" ) && ListHas( files, "one.bin" ) && ListHas( files, "two.bin" ) && ListHas( files, "big.bin" ) );
                files.clear();
                vfs.GetFileList( files, root + "docs/", false, false, CORE::CString::EmptyStringSet );
                ASSERT_TRUE( 1 == files.size() && ListHas( files, "readme.txt" ) );
                ASSERT_TRUE( vfs.DirExists( root + "docs/" ) );

                ASSERT_TRUE( HasText( root + "hello.txt", "hello from the inner archive" ) );
                ASSERT_TRUE( HasText( root + "docs/readme.txt", "inner readme" ) );
                ASSERT_TRUE( vfs.GetFileSize( root + "big.bin" ) == dataBig.GetDataSize() );

                // a member of over 1 MiB, and two others, in full
                CORE::CDynamicBuffer loaded;
                ASSERT_TRUE( LoadAll( vfs, loaded, root + "big.bin", "rb" ) );
                ASSERT_TRUE( loaded.GetDataSize() == dataBig.GetDataSize() && CheckPattern( 23, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
                ASSERT_TRUE( LoadAll( vfs, loaded, root + "one.bin", "rb" ) );
                ASSERT_TRUE( loaded.GetDataSize() == dataOne.GetDataSize() && CheckPattern( 21, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
                ASSERT_TRUE( LoadAll( vfs, loaded, root + "two.bin", "rb" ) );
                ASSERT_TRUE( loaded.GetDataSize() == dataTwo.GetDataSize() && CheckPattern( 22, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
                ASSERT_FALSE( vfs.GetFileHash( root + "hello.txt" ).IsNULLOrEmpty() );
            }
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( "/npk/outer.zip/inner.tar/" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A member of a zip gives a second stream of its own, at the start, and the two keep their own positions, for a stored and for a deflated member" )
        try
        {
            REQUIRE( libArchiveReady && nestedMounted );
            ResetHost();

            TZipMembers cloneMembers;
            AddZipFile( cloneMembers, "pattern_stored.bin", dataOne, false );
            AddZipFile( cloneMembers, "pattern_deflated.bin", dataOne, true );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "clone.zip" ), cloneMembers ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/clone.zip", "a", "", folder ).IsSuccess() );
            const char* patterns[] = { "pattern_stored.bin", "pattern_deflated.bin" };
            for ( UInt32 i=0; i<2; ++i )
            {
                VFS::TBasicVfsResourcePtr resource = vfs.GetFile( CORE::CString( "/npk/clone.zip/" ) + patterns[ i ], "rb", false );
                ASSERT_FALSE( resource.IsNULL() );
                if ( resource.IsNULL() )
                    continue;
                CORE::IOAccessPtr first = resource->GetAccess();
                ASSERT_FALSE( first.IsNULL() );
                if ( first.IsNULL() )
                    continue;
                CORE::CDynamicBuffer chunk;
                chunk.SetDataSize( 5000 );
                ASSERT_TRUE( 0 == first->Seek( 100000, SEEK_SET ) && 5000 == first->Read( chunk.GetBufferPtr(), 1, 5000 ) );
                ASSERT_TRUE( CheckPattern( 21, 100000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 5000 ) );
                CORE::CICloneable* cloned = first->Clone();
                ASSERT_TRUE( GUCEF_NULL != cloned );
                CORE::CIOAccess* second = dynamic_cast< CORE::CIOAccess* >( cloned );
                ASSERT_TRUE( GUCEF_NULL != second );
                if ( GUCEF_NULL != second )
                {
                    ASSERT_TRUE( 0 == second->Tell() && first->Tell() == 105000 );
                    ASSERT_TRUE( 3000 == second->Read( chunk.GetBufferPtr(), 1, 3000 ) && CheckPattern( 21, 0, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 3000 ) );
                    ASSERT_TRUE( 5000 == first->Read( chunk.GetBufferPtr(), 1, 5000 ) && CheckPattern( 21, 105000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 5000 ) );
                    ASSERT_TRUE( 3000 == second->Tell() && 110000 == first->Tell() );
                    ASSERT_TRUE( second->GetSize() == first->GetSize() );
                    GUCEF_DELETE second;
                }
                else
                    GUCEF_DELETE cloned;
            }
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A Unity package inside a zip opens in place from a stored and from a deflated member of the zip" )
        try
        {
            REQUIRE( libArchiveReady && nestedMounted );
            // the plugin of the packages is not part of this test application: where it is there the case runs
            if ( vfs.CreateArchive( "unitypackage" ).IsNULL() )
                TestArchiveUtils::LoadVfsPlugin( "vfspluginUNITYPACKAGE" );
            if ( vfs.CreateArchive( "unitypackage" ).IsNULL() )
                GUCEF_TESTFW_SKIP( "the Unity package plugin is not loadable here" );
            ResetHost();

            // a package with one asset, and a zip that holds it twice (stored, deflated)
            CORE::CDynamicBuffer assetText;
            assetText.Append( "inner file!\n", 12, true );
            CORE::CDynamicBuffer pathText;
            pathText.Append( "Assets/Models/b.txt\n", 20, true );
            TZipMembers packageMembers;
            AddZipFile( packageMembers, "0123456789abcdef0123456789abcdef/asset", assetText, false );
            AddZipFile( packageMembers, "0123456789abcdef0123456789abcdef/pathname", pathText, false );
            const CORE::CString packagePath = CORE::CombinePath( nestedRootDir, "inner.unitypackage" );
            CORE::CDynamicBuffer packageBytes;
            REQUIRE( WriteArchiveFile( "tgz", packagePath, packageMembers ) && packageBytes.LoadContentFromFile( packagePath ) );
            TZipMembers unityOuter;
            AddZipFile( unityOuter, "stored.unitypackage", packageBytes, false );
            AddZipFile( unityOuter, "deflated.unitypackage", packageBytes, true );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "unity.zip" ), unityOuter ) );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/unity.zip", "a", "", folder ).IsSuccess() );
            const char* packages[] = { "stored.unitypackage", "deflated.unitypackage" };
            for ( UInt32 i=0; i<2; ++i )
            {
                const CORE::CString inner = CORE::CString( "/npk/unity.zip/" ) + packages[ i ];
                const VFS::CVfsCallResult opened = vfs.OpenSubArchive( inner, "a", "", folder );
                ASSERT_TRUE( opened.IsSuccess() );
                if ( !opened.IsSuccess() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The Unity package " << packages[ i ] << " in a zip does not open: " << opened.ToString() );
                ASSERT_TRUE( vfs.DirExists( inner + "/Assets/Models/" ) && HasText( inner + "/Assets/Models/b.txt", "inner file!\n" ) );
            }
            ResetHost();
        }
        catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack is closed on a thread of the pool and the lease of the owner is gone when the call is done" )
        try
        {
            REQUIRE( nestedMade && nestedMounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "owner:close", "", folder ).IsSuccess() );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/npk/outer.zip", "owner:close" ) );
            VFS::CVfsAsyncResultPtr result;
            CORE::CFutureResult future = vfs.CloseSubArchiveAsync( "/npk/outer.zip", "owner:close", result );
            ASSERT_TRUE( future.HasAFuture() && !result.IsNULL() );
            if ( future.HasAFuture() && !result.IsNULL() )
            {
                future.Await( 30000 );
                ASSERT_TRUE( future.IsReady() && result->result.IsSuccess() );
            }
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/npk/outer.zip", "owner:close" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Members of a tar, a tar.gz and a 7z inside a zip that are open at the same time keep their own positions" )
        try
        {
            REQUIRE( libArchiveReady && nestedMade && nestedMounted );
            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "a", "", folder ).IsSuccess() );

            const char* inners[] = { "inner.tar", "innerdef.tar", "inner.tgz", "inner.7z" };
            for ( UInt32 i=0; i<sizeof( inners ) / sizeof( inners[ 0 ] ); ++i )
            {
                if ( 3 == i && !sevenZipReady )
                    continue;
                const CORE::CString inner = CORE::CString( "/npk/outer.zip/" ) + inners[ i ];
                ASSERT_TRUE( vfs.OpenSubArchive( inner, "a", "", folder ).IsSuccess() );
                ASSERT_TRUE( CheckInterleavedReads( vfs, inner + "/one.bin", 21, inner + "/two.bin", 22 ) );

                // the same member opened twice reads independently as well
                ASSERT_TRUE( CheckInterleavedReads( vfs, inner + "/one.bin", 21, inner + "/one.bin", 21 ) );

                // the big member is read to its end while another one is open
                VFS::TBasicVfsResourcePtr other = vfs.GetFile( inner + "/two.bin", "rb", false );
                REQUIRE( !other.IsNULL() );
                CORE::IOAccessPtr otherAccess = other->GetAccess();
                CORE::CDynamicBuffer chunk;
                ASSERT_TRUE( ReadAt( otherAccess, 100000, 500, chunk ) && CheckPattern( 22, 100000, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 500 ) );
                CORE::CDynamicBuffer loaded;
                ASSERT_TRUE( LoadAll( vfs, loaded, inner + "/big.bin", "rb" ) );
                ASSERT_TRUE( loaded.GetDataSize() == dataBig.GetDataSize() && CheckPattern( 23, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
                chunk.SetDataSize( 500 );
                ASSERT_TRUE( 500 == otherAccess->Read( chunk.GetBufferPtr(), 1, 500 ) && CheckPattern( 22, 100500, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 500 ) );

                // from the end
                ASSERT_TRUE( 0 == otherAccess->Seek( -300, SEEK_END ) );
                chunk.SetDataSize( 400 );
                ASSERT_TRUE( 300 == otherAccess->Read( chunk.GetBufferPtr(), 1, 400 ) && CheckPattern( 22, dataTwo.GetDataSize() - 300, static_cast< const UInt8* >( chunk.GetConstBufferPtr() ), 300 ) );
                otherAccess.Unlink();
                other.Unlink();
                ResetHost();
                ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "a", "", folder ).IsSuccess() );
            }
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A tar or tar.gz inside a zip that is no archive or cut short gives ARCHIVE_DAMAGED and mounts nothing, the plugin loads it from a path as before" )
        try
        {
            REQUIRE( libArchiveReady && nestedMade && nestedMounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "a", "", folder ).IsSuccess() );

            const char* damagedFiles[] = { "bad.tar", "trunc.tgz" };
            for ( UInt32 i=0; i<sizeof( damagedFiles ) / sizeof( damagedFiles[ 0 ] ); ++i )
            {
                const CORE::CString path = CORE::CString( "/npk/outer.zip/" ) + damagedFiles[ i ];
                ASSERT_TRUE( vfs.GetSubArchiveState( path, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( path, "a", "", folder ).result );
                ASSERT_FALSE( vfs.DirExists( path + "/" ) );
                ASSERT_FALSE( vfs.GetLastMountFailureDetail().IsNULLOrEmpty() );
                ASSERT_TRUE( 1 == Host().GetOpenCount() );
            }
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == vfs.OpenSubArchive( "/npk/outer.zip/plain.txt", "a", "", folder ).result );

            // the good one still opens after the failed ones
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip/inner.tar", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/npk/outer.zip/inner.tar/hello.txt", "hello from the inner archive" ) );
            ResetHost();

            // the same tar as a file of the file system is read by path
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/direct.tar", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( HasText( "/npk/direct.tar/hello.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, "/npk/direct.tar/one.bin", 21, "/npk/direct.tar/two.bin", 22 ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A VP archive inside a zip opens in place through the VP plugin, lists and reads, one that is damaged gives ARCHIVE_DAMAGED" )
        try
        {
            REQUIRE( vpReady && nestedMade && nestedMounted );
            ResetHost();
            CORE::CString folder;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip", "a", "", folder ).IsSuccess() );

            ASSERT_TRUE( vfs.GetSubArchiveState( "/npk/outer.zip/inner.vp", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.OpenSubArchive( "/npk/outer.zip/inner.vp", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( "/npk/outer.zip/inner.vp/" == folder );

            ASSERT_TRUE( vfs.FileExists( "/npk/outer.zip/inner.vp/hello.txt" ) && vfs.FileExists( "/npk/outer.zip/inner.vp/one.bin" ) && vfs.FileExists( "/npk/outer.zip/inner.vp/two.bin" ) );
            ASSERT_TRUE( vfs.FileExists( "/npk/outer.zip/inner.vp/docs/readme.txt" ) && vfs.FileExists( "/npk/outer.zip/inner.vp/DOCS/README.TXT" ) );
            ASSERT_FALSE( vfs.FileExists( "/npk/outer.zip/inner.vp/missing.bin" ) );
            ASSERT_TRUE( vfs.GetFileSize( "/npk/outer.zip/inner.vp/one.bin" ) == dataOne.GetDataSize() );
            ASSERT_TRUE( HasText( "/npk/outer.zip/inner.vp/hello.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( HasText( "/npk/outer.zip/inner.vp/docs/readme.txt", "inner readme" ) );
            ASSERT_TRUE( CheckVpListing( "/npk/outer.zip/inner.vp/" ) );

            CORE::CDynamicBuffer loaded;
            ASSERT_TRUE( LoadAll( vfs, loaded, "/npk/outer.zip/inner.vp/one.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == dataOne.GetDataSize() && CheckPattern( 21, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );

            // two members open at the same time, each with its own position, with a seek back in one of them
            ASSERT_TRUE( CheckInterleavedReads( vfs, "/npk/outer.zip/inner.vp/one.bin", 21, "/npk/outer.zip/inner.vp/two.bin", 22 ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, "/npk/outer.zip/inner.vp/one.bin", 21, "/npk/outer.zip/inner.vp/one.bin", 21 ) );

            const char* damagedFiles[] = { "badheader.vp", "badindex.vp" };
            for ( UInt32 i=0; i<sizeof( damagedFiles ) / sizeof( damagedFiles[ 0 ] ); ++i )
            {
                const CORE::CString path = CORE::CString( "/npk/outer.zip/" ) + damagedFiles[ i ];
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( path, "a", "", folder ).result );
                ASSERT_FALSE( vfs.DirExists( path + "/" ) );
                ASSERT_FALSE( vfs.GetLastMountFailureDetail().IsNULLOrEmpty() );
            }
            ResetHost();

            // the same VP archive mounted from a path of the VFS, which is read by path as before: the archive path is the path in the VFS
            // and the actual path is the one of the file system that the VFS resolves it to, as the VFS does for its own mounts
            ASSERT_TRUE( vfs.MountArchive( "subarchivedirectvp", "/npk/direct.vp", "vp", "/directvp", false, false ) );
            ASSERT_TRUE( HasText( "/directvp/hello.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( HasText( "/directvp/docs/readme.txt", "inner readme" ) );
            ASSERT_TRUE( CheckVpListing( "/directvp/" ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, "/directvp/one.bin", 21, "/directvp/two.bin", 22 ) );
            vfs.UnmountArchiveByName( "subarchivedirectvp" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A VP archive lists the files and the directories of its root with an empty location, loaded from a path and from a stream" )
        try
        {
            REQUIRE( vpReady && nestedMade && nestedMounted );
            ResetHost();

            // the archive itself, asked for its root with an empty location as an archive that is not mounted gets asked
            VFS::CVFS::TArchivePtr byPath = vfs.CreateArchive( "vp" );
            REQUIRE( !byPath.IsNULL() );
            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "vplistbypath" );
            settings.SetArchivePath( CORE::CombinePath( nestedRootDir, "direct.vp" ) );
            settings.SetActualArchivePath( CORE::CombinePath( nestedRootDir, "direct.vp" ) );
            settings.SetArchiveType( "vp" );
            settings.SetWriteableRequested( false );
            REQUIRE( byPath->LoadArchive( settings ) );

            VFS::CVFS::TStringVector files;
            byPath->GetFileList( files, CORE::CString::Empty, CORE::CString::Empty, false, false, CORE::CString::EmptyStringSet, 1000 );
            ASSERT_TRUE( 3 == files.size() && ListHas( files, "hello.txt" ) && ListHas( files, "one.bin" ) && ListHas( files, "two.bin" ) );
            files.clear();
            byPath->GetFileList( files, CORE::CString::Empty, CORE::CString::Empty, true, true, CORE::CString::EmptyStringSet, 1000 );
            ASSERT_TRUE( 4 == files.size() );
            VFS::CVFS::TStringVector dirs;
            byPath->GetDirList( dirs, CORE::CString::Empty, CORE::CString::Empty, false, false, CORE::CString::EmptyStringSet, 1000 );
            ASSERT_TRUE( 1 == dirs.size() && ListHas( dirs, "docs" ) );

            // and from a stream: the content of the file is the stream
            CORE::CDynamicBuffer fileBytes;
            REQUIRE( fileBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "direct.vp" ) ) );
            VFS::TBasicVfsResourcePtr resource( VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( fileBytes ) ), "stream.vp", "stream.vp" ) ) );
            VFS::CVFS::TArchivePtr byStream = vfs.CreateArchive( "vp" );
            REQUIRE( !byStream.IsNULL() );
            REQUIRE( byStream->LoadArchive( "vplistbystream", resource, false ) );
            files.clear();
            byStream->GetFileList( files, CORE::CString::Empty, CORE::CString::Empty, false, false, CORE::CString::EmptyStringSet, 1000 );
            ASSERT_TRUE( 3 == files.size() && ListHas( files, "hello.txt" ) && ListHas( files, "one.bin" ) && ListHas( files, "two.bin" ) );
            dirs.clear();
            byStream->GetDirList( dirs, CORE::CString::Empty, CORE::CString::Empty, false, false, CORE::CString::EmptyStringSet, 1000 );
            ASSERT_TRUE( 1 == dirs.size() && ListHas( dirs, "docs" ) );
            byStream->UnloadArchive();
            resource.Unlink();
            byPath->UnloadArchive();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A VP archive mounted with a VFS archive path that differs from its actual path reads its members from the actual path" )
        try
        {
            REQUIRE( vpReady && nestedMade && nestedMounted );
            ResetHost();

            // the archive path is a path in the VFS and the native file lives elsewhere: reading by path has to go to the native file
            ASSERT_TRUE( vfs.MountArchive( "subarchivediffvp", "/npk/direct.vp", "vp", "/diffvp", false, false ) );
            VFS::CVFS::TArchivePtr mounted = vfs.GetMountedArchive( "subarchivediffvp" );
            REQUIRE( !mounted.IsNULL() );

            // small members are read to memory and big ones through a window on the file: both ways
            ASSERT_TRUE( HasText( "/diffvp/hello.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( HasText( "/diffvp/docs/readme.txt", "inner readme" ) );
            CORE::CDynamicBuffer loaded;
            ASSERT_TRUE( LoadAll( vfs, loaded, "/diffvp/one.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == dataOne.GetDataSize() && CheckPattern( 21, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, "/diffvp/one.bin", 21, "/diffvp/two.bin", 22 ) );

            // the archive object itself with a small and a large memory limit
            VFS::TBasicVfsResourcePtr small = mounted->GetFile( "hello.txt", "rb", 1024 * 1024, false );
            ASSERT_FALSE( small.IsNULL() );
            VFS::TBasicVfsResourcePtr big = mounted->GetFile( "one.bin", "rb", 1, false );
            ASSERT_FALSE( big.IsNULL() );
            vfs.UnmountArchiveByName( "subarchivediffvp" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Archives of mixed types nest several levels deep and each level opens in place and closes from the inside out" )
        try
        {
            REQUIRE( libArchiveReady && vpReady && nestedMade && nestedMounted );
            REQUIRE( !vfs.CreateArchive( "iso9660" ).IsNULL() );
            ResetHost();
            CORE::CString folder;

            // the libarchive plugin also claims "iso": for this case the ISO 9660 plugin answers for the images, as it did when it was mounted by name
            CORE::CString::StringSet noExtensions;
            vfs.SetArchiveTypeFileExtensions( "iso", noExtensions );
            CORE::CString::StringSet isoExtension;
            isoExtension.insert( "iso" );

            // an iso that holds a zip that holds an iso
            CORE::CDynamicBuffer innerIso;
            {
                const char* names[] = { "HELLO.TXT", "DATA.BIN" };
                const CORE::CDynamicBuffer contents[] = { helloText, dataOne };
                REQUIRE( BuildIsoImage( names, contents, 2, innerIso ) );
            }
            TZipMembers zipHoldingIso;
            AddZipFile( zipHoldingIso, "TEST.ISO", innerIso, false );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "mid_iso.zip" ), zipHoldingIso ) );
            CORE::CDynamicBuffer midZipBytes;
            REQUIRE( midZipBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "mid_iso.zip" ) ) );
            CORE::CDynamicBuffer outerIso;
            {
                // a file behind the zip: a zip at the very end of a disc image is taken for the zip archive that it is by libarchive
                CORE::CDynamicBuffer padding;
                FillPattern( 31, 100000, padding );
                const char* names[] = { "BAR.ZIP", "ZZZ.BIN" };
                const CORE::CDynamicBuffer contents[] = { midZipBytes, padding };
                REQUIRE( BuildIsoImage( names, contents, 2, outerIso ) );
            }
            REQUIRE( outerIso.WriteContentToFile( CORE::CombinePath( nestedRootDir, "foo.iso" ), 0, true ) );

            const CORE::CString foo = "/npk/foo.iso";
            const CORE::CString bar = foo + "/BAR.ZIP";
            const CORE::CString test = bar + "/TEST.ISO";
            ASSERT_TRUE( vfs.OpenSubArchive( foo, "chain", "", folder ).IsSuccess() && foo + "/" == folder );
            ASSERT_TRUE( vfs.OpenSubArchive( bar, "chain", "", folder ).IsSuccess() && bar + "/" == folder );
            ASSERT_TRUE( vfs.OpenSubArchive( test, "chain", "", folder ).IsSuccess() && test + "/" == folder );
            ASSERT_TRUE( 3 == Host().GetOpenCount() );
            ASSERT_TRUE( HasText( test + "/HELLO.TXT", "hello from the inner archive" ) );
            CORE::CDynamicBuffer loaded;
            ASSERT_TRUE( LoadAll( vfs, loaded, test + "/DATA.BIN", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == dataOne.GetDataSize() && CheckPattern( 21, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, test + "/DATA.BIN", 21, test + "/DATA.BIN", 21 ) );
            ASSERT_TRUE( vfs.CloseSubArchive( test, "chain" ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( bar, "chain" ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( foo, "chain" ).IsSuccess() );
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( test + "/" ) || vfs.IsMountedArchive( bar + "/" ) || vfs.IsMountedArchive( foo + "/" ) );

            // a zip that holds a tar that holds a zip
            TZipMembers leafZip;
            AddZipFile( leafZip, "leaf.txt", helloText, false );
            AddZipFile( leafZip, "leaf.bin", dataOne, false );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "leaf.zip" ), leafZip ) );
            CORE::CDynamicBuffer leafZipBytes;
            REQUIRE( leafZipBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "leaf.zip" ) ) );
            TZipMembers tarHoldingZip;
            AddZipFile( tarHoldingZip, "inner.zip", leafZipBytes, false );
            REQUIRE( WriteArchiveFile( "tar", CORE::CombinePath( nestedRootDir, "mid_zip.tar" ), tarHoldingZip ) );
            CORE::CDynamicBuffer midTarBytes;
            REQUIRE( midTarBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "mid_zip.tar" ) ) );
            TZipMembers zipHoldingTar;
            AddZipFile( zipHoldingTar, "mid.tar", midTarBytes, false );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "chain1.zip" ), zipHoldingTar ) );

            const CORE::CString top = "/npk/chain1.zip";
            const CORE::CString tarLevel = top + "/mid.tar";
            const CORE::CString zipLevel = tarLevel + "/inner.zip";
            ASSERT_TRUE( vfs.OpenSubArchive( top, "chain", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( tarLevel, "chain", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( zipLevel, "chain", "", folder ).IsSuccess() && zipLevel + "/" == folder );
            ASSERT_TRUE( HasText( zipLevel + "/leaf.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( LoadAll( vfs, loaded, zipLevel + "/leaf.bin", "rb" ) );
            ASSERT_TRUE( loaded.GetDataSize() == dataOne.GetDataSize() && CheckPattern( 21, 0, static_cast< const UInt8* >( loaded.GetConstBufferPtr() ), loaded.GetDataSize() ) );
            ASSERT_TRUE( vfs.CloseSubArchive( zipLevel, "chain" ).IsSuccess() && vfs.CloseSubArchive( tarLevel, "chain" ).IsSuccess() && vfs.CloseSubArchive( top, "chain" ).IsSuccess() );
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( zipLevel + "/" ) || vfs.IsMountedArchive( tarLevel + "/" ) || vfs.IsMountedArchive( top + "/" ) );

            // a tar (on disk) that holds a zip that holds a VP archive
            TZipMembers zipHoldingVp;
            AddZipFile( zipHoldingVp, "leaf.vp", vpBytes, false );
            REQUIRE( WriteZipFile( CORE::CombinePath( nestedRootDir, "leafvp.zip" ), zipHoldingVp ) );
            CORE::CDynamicBuffer leafVpZipBytes;
            REQUIRE( leafVpZipBytes.LoadContentFromFile( CORE::CombinePath( nestedRootDir, "leafvp.zip" ) ) );
            TZipMembers tarHoldingVpZip;
            AddZipFile( tarHoldingVpZip, "mid.zip", leafVpZipBytes, false );
            REQUIRE( WriteArchiveFile( "tar", CORE::CombinePath( nestedRootDir, "chain2.tar" ), tarHoldingVpZip ) );

            const CORE::CString tarTop = "/npk/chain2.tar";
            const CORE::CString zipMid = tarTop + "/mid.zip";
            const CORE::CString vpLeaf = zipMid + "/leaf.vp";
            ASSERT_TRUE( vfs.OpenSubArchive( tarTop, "chain", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( zipMid, "chain", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( vpLeaf, "chain", "", folder ).IsSuccess() && vpLeaf + "/" == folder );
            ASSERT_TRUE( HasText( vpLeaf + "/hello.txt", "hello from the inner archive" ) );
            ASSERT_TRUE( HasText( vpLeaf + "/docs/readme.txt", "inner readme" ) );
            ASSERT_TRUE( CheckInterleavedReads( vfs, vpLeaf + "/one.bin", 21, vpLeaf + "/two.bin", 22 ) );
            ASSERT_TRUE( vfs.CloseSubArchive( vpLeaf, "chain" ).IsSuccess() && vfs.CloseSubArchive( zipMid, "chain" ).IsSuccess() && vfs.CloseSubArchive( tarTop, "chain" ).IsSuccess() );
            ResetHost();
            ASSERT_FALSE( vfs.IsMountedArchive( vpLeaf + "/" ) || vfs.IsMountedArchive( zipMid + "/" ) || vfs.IsMountedArchive( tarTop + "/" ) );
            vfs.SetArchiveTypeFileExtensions( "iso", isoExtension );
        }
        catch ( ... )
        {
            CORE::CString::StringSet restore;
            restore.insert( "iso" );
            vfs.SetArchiveTypeFileExtensions( "iso", restore );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ---- opening on demand: a path that passes through an archive file

    CORE::CreateDirs( CORE::CombinePath( rootDir, "dir.tpk" ) );
    CORE::CDynamicBuffer insideText;
    insideText.Append( "in a folder", 11, true );
    bool demandMade = insideText.WriteContentToFile( CORE::CombinePath( CORE::CombinePath( rootDir, "dir.tpk" ), "inside.txt" ), 0, true );
    TPackEntries level3;
    AddEntry( level3, "bottom.txt", "at the bottom" );
    CORE::CDynamicBuffer level3Bytes;
    BuildPack( level3, level3Bytes );
    TPackEntries level2;
    AddEntry( level2, "c.tpk", level3Bytes );
    CORE::CDynamicBuffer level2Bytes;
    BuildPack( level2, level2Bytes );
    TPackEntries level1;
    AddEntry( level1, "b.tpk", level2Bytes );
    demandMade = WritePack( RootFile( "a.tpk" ), level1 ) && demandMade;
    demandMade = WritePack( RootFile( "v.tpk" ), other ) && demandMade;
    const bool demandMounted = demandMade && vfs.AddRoot( rootDir, "subarchivedemandwrite", true, false, "/spkw" );

    GUCEF_TESTFW_TESTCASE( "Test: On demand, every call that reads below an archive file opens it" )
        try
        {
            REQUIRE( mounted );
            CORE::CResourceMetaData metaData;
            VFS::CVfsDigest digest;
            VFS::CVFS::TStringVector names;
            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "ondemand" ) )->CreateSharedPtr();
            CORE::IFileSystemAccess& access = *accessPtr;
            CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
            CORE::TFileSystemIteratorPtr iterator;
            const char* const x = "/spk/x.tpk/";

            ResetHost();
            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) && IsOpenFolder( x ) );
            ASSERT_TRUE( 0 == Host().GetLeaseCount( "/spk/x.tpk", "" ) );
            ResetHost();
            ASSERT_TRUE( vfs.DirExists( "/spk/x.tpk/" ) && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( vfs.DirExists( "/spk/x.tpk/sub" ) && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( vfs.GetFileMetaData( "/spk/x.tpk/hello.txt", metaData ) && 12 == metaData.resourceSizeInBytes && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( 12 == vfs.GetFileSize( "/spk/x.tpk/hello.txt" ) && IsOpenFolder( x ) );
            ResetHost();
            vfs.GetFileModificationTime( "/spk/x.tpk/hello.txt" );
            ASSERT_TRUE( IsOpenFolder( x ) );
            ResetHost();
            vfs.GetFileHash( "/spk/x.tpk/hello.txt" );
            ASSERT_TRUE( IsOpenFolder( x ) );
            ResetHost();
            vfs.GetFileDigest( "/spk/x.tpk/hello.txt", digest );
            ASSERT_TRUE( IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( HasText( "/spk/x.tpk/hello.txt", "hello from x" ) && IsOpenFolder( x ) );
            ResetHost();
            vfs.GetFileAs( "/spk/x.tpk/hello.txt", metaData, "rb", false );
            ASSERT_TRUE( IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( vfs.GetFileList( names, "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet ) && ListHas( names, "hello.txt" ) && IsOpenFolder( x ) );
            ResetHost();
            names.clear();
            ASSERT_TRUE( vfs.GetDirList( names, "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet ) && ListHas( names, "sub" ) && IsOpenFolder( x ) );
            ResetHost();
            names.clear();
            ASSERT_TRUE( vfs.GetFileList( names, "/spk/x.tpk/", true, true, CORE::CString::EmptyStringSet ) && 2 == names.size() && IsOpenFolder( x ) );
            ResetHost();
            names.clear();
            ASSERT_TRUE( vfs.GetFileList( names, "/spk/x.tpk/sub", false, false, CORE::CString::EmptyStringSet ) && ListHas( names, "a.bin" ) && IsOpenFolder( x ) );

            // through the file system access
            ResetHost();
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetEntryType( "/spk/x.tpk/", type ) && CORE::FILESYSTEMENTRYTYPE_DIRECTORY == type && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetEntryType( "/spk/x.tpk/hello.txt", type ) && CORE::FILESYSTEMENTRYTYPE_FILE == type && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetMetaData( "/spk/x.tpk/hello.txt", metaData ) && IsOpenFolder( x ) );
            ResetHost();
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetFileSystemIterator( "/spk/x.tpk/", iterator ) && IsOpenFolder( x ) );

            // the asynchronous forms
            VFS::CVfsAsyncResultPtr result;
            ResetHost();
            CORE::CFutureResult future = vfs.GetFileMetaDataAsync( "/spk/x.tpk/hello.txt", result );
            ASSERT_TRUE( WaitReady( future, 10000 ) && !result.IsNULL() && result->result.IsSuccess() && result->exists && IsOpenFolder( x ) );
            ResetHost();
            future = vfs.GetFileListAsync( "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet, 100, result );
            ASSERT_TRUE( WaitReady( future, 10000 ) && result->result.IsSuccess() && ListHas( result->names, "hello.txt" ) && IsOpenFolder( x ) );
            ResetHost();
            future = vfs.GetFileAsync( "/spk/x.tpk/hello.txt", result );
            ASSERT_TRUE( WaitReady( future, 10000 ) && result->result.IsSuccess() && !result->resource.IsNULL() && IsOpenFolder( x ) );
            result = VFS::CVfsAsyncResultPtr();
            ResetHost();
            future = vfs.ReadFileRangeAsync( "/spk/x.tpk/hello.txt", 6, 4, result );
            ASSERT_TRUE( WaitReady( future, 10000 ) && result->result.IsSuccess() && 4 == result->data.GetDataSize() && IsOpenFolder( x ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The path of the archive file itself, a listing above it, the state and what writes open nothing" )
        try
        {
            REQUIRE( mounted && demandMounted );
            ResetHost();
            const UInt32 loads = CTestPackArchive::loads.Load();
            CORE::CResourceMetaData metaData;
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
            CORE::TFileSystemIteratorPtr iterator;
            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "ondemand" ) )->CreateSharedPtr();
            CORE::IFileSystemAccess& access = *accessPtr;
            VFS::CVFS::TStringVector names;

            ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk" ) );
            ASSERT_FALSE( vfs.DirExists( "/spk/x.tpk" ) );
            ASSERT_TRUE( vfs.GetFileMetaData( "/spk/x.tpk", metaData ) && 0 < vfs.GetFileSize( "/spk/x.tpk" ) );
            ASSERT_TRUE( !vfs.GetFile( "/spk/x.tpk", "rb", false ).IsNULL() );
            vfs.GetFileList( names, "/spk/x.tpk", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetEntryType( "/spk/x.tpk", type ) && CORE::FILESYSTEMENTRYTYPE_FILE == type );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetMetaData( "/spk/x.tpk", metaData ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_A_DIRECTORY == access.TryGetFileSystemIterator( "/spk/x.tpk", iterator ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == access.TryGetFileSystemIterator( "/spk", iterator ) );
            ASSERT_TRUE( vfs.GetSubArchiveState( "/spk/x.tpk", state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == vfs.GetSubArchiveState( "/spk/a.tpk/b.tpk", state ).result );
            vfs.GetDirList( names, "/spk/", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( NothingOpened( loads ) );

            // writes, deletes and moves
            CORE::CDynamicBuffer content;
            content.Append( "new", 3, true );
            ASSERT_FALSE( vfs.StoreAsFile( "/spkw/x.tpk/new.txt", content, 0, true ) );
            ASSERT_FALSE( vfs.StoreAsFileAtomically( "/spkw/x.tpk/new.txt", content, true ) );
            ASSERT_TRUE( vfs.GetFile( "/spkw/x.tpk/new.txt", "wb", false ).IsNULL() );
            vfs.GetFile( "/spkw/x.tpk/hello.txt", "rb+", false );
            ASSERT_FALSE( vfs.CreateDir( "/spkw/x.tpk/folder/" ) );
            ASSERT_FALSE( vfs.DeleteFile( "/spkw/x.tpk/hello.txt", false ) );
            ASSERT_FALSE( vfs.DeleteDir( "/spkw/x.tpk/sub/", true ) );
            ASSERT_FALSE( vfs.MoveFile( "/spkw/x.tpk/hello.txt", "/spkw/moved.txt", true ) );
            ASSERT_FALSE( vfs.FileExists( "/spkw/moved.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access.TryDeleteFile( "/spkw/x.tpk/hello.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == access.TryMoveFile( "/spkw/x.tpk/hello.txt", "/spkw/moved.txt", true ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS != access.TryCreateDirectory( "/spkw/x.tpk/folder", false ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS != access.TryDeleteDirectory( "/spkw/x.tpk/", true ) );
            ASSERT_TRUE( NothingOpened( loads ) );

            // ordinary misses, a folder that is named like an archive and what is below a plain file
            ASSERT_FALSE( vfs.FileExists( "/spk/missing.txt" ) || vfs.FileExists( "/spk/no.such/file.txt" ) || vfs.FileExists( "/spk/plain.txt/x" ) );
            ASSERT_FALSE( vfs.FileExists( "/spk/gone.tpk/x" ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/dir.tpk/inside.txt" ) && vfs.DirExists( "/spk/dir.tpk/" ) );
            ASSERT_FALSE( vfs.FileExists( "/spk/dir.tpk/nothing.txt" ) );
            ASSERT_TRUE( NothingOpened( loads ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A recursive listing of a folder gives the same whether or not something below it is open" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            const UInt32 loads = CTestPackArchive::loads.Load();
            VFS::CVFS::TStringVector filesBefore, dirsBefore, filesAfter, dirsAfter;
            vfs.GetFileList( filesBefore, "/spk/", true, true, CORE::CString::EmptyStringSet );
            vfs.GetDirList( dirsBefore, "/spk/", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( NothingOpened( loads ) && !filesBefore.empty() );

            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() );
            ASSERT_TRUE( vfs.FileExists( "/spk/a.tpk/b.tpk/c.tpk/bottom.txt" ) );
            vfs.GetFileList( filesAfter, "/spk/", true, true, CORE::CString::EmptyStringSet );
            vfs.GetDirList( dirsAfter, "/spk/", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( filesBefore == filesAfter && dirsBefore == dirsAfter );

            // the listing of an archive does not go into the archives inside it either, open as they are
            VFS::CVFS::TStringVector inside;
            vfs.GetFileList( inside, "/spk/a.tpk/", true, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 1 == inside.size() && ListHas( inside, "b.tpk" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Packs inside packs open on demand at any depth, and an explicit open inside a closed one opens those around it" )
        try
        {
            REQUIRE( mounted && demandMade );
            ResetHost();
            ASSERT_TRUE( HasText( "/spk/a.tpk/b.tpk/c.tpk/bottom.txt", "at the bottom" ) );
            ASSERT_TRUE( 3 == Host().GetOpenCount() && IsOpenFolder( "/spk/a.tpk/" ) && IsOpenFolder( "/spk/a.tpk/b.tpk/" ) && IsOpenFolder( "/spk/a.tpk/b.tpk/c.tpk/" ) );
            const UInt32 loads = CTestPackArchive::loads.Load();
            ASSERT_TRUE( HasText( "/spk/a.tpk/b.tpk/c.tpk/bottom.txt", "at the bottom" ) && loads == CTestPackArchive::loads.Load() );

            ResetHost();
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/a.tpk/b.tpk/c.tpk", "deep", "", folder ).IsSuccess() );
            ASSERT_TRUE( 3 == Host().GetOpenCount() && 1 == Host().GetLeaseCount( "/spk/a.tpk/b.tpk/c.tpk", "deep" ) && 0 == Host().GetLeaseCount( "/spk/a.tpk", "" ) );

            // the packs around a pack with a lease are not closed, for being idle or to make room
            Host().SetSubArchiveIdleSeconds( 1 );
            MT::ThreadDelay( 1300 );
            ASSERT_TRUE( 0 == Host().ExpireIdle() && 3 == Host().GetOpenCount() );
            Host().SetMaxOpenSubArchives( 3 );
            ASSERT_FALSE( vfs.FileExists( "/spk/y.tpk/other.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == LastResultOfVfs() && 3 == Host().GetOpenCount() );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/a.tpk/b.tpk/c.tpk", "deep" ).IsSuccess() );
            ASSERT_TRUE( vfs.FileExists( "/spk/y.tpk/other.txt" ) );
            ASSERT_TRUE( !IsOpenFolder( "/spk/a.tpk/b.tpk/c.tpk/" ) && IsOpenFolder( "/spk/a.tpk/b.tpk/" ) );
            MT::ThreadDelay( 1300 );
            ASSERT_TRUE( 3 == Host().ExpireIdle() && 0 == Host().GetOpenCount() );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: An open file below a pack opened on demand keeps it: it is neither closed for being idle nor to make room" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetMaxOpenSubArchives( 2 );
            Host().SetSubArchiveIdleSeconds( 1 );

            VFS::TBasicVfsResourcePtr held = vfs.GetFile( "/spk/x.tpk/hello.txt", "rb", false );
            REQUIRE( !held.IsNULL() && !held->GetAccess().IsNULL() );
            CORE::IOAccessPtr access = held->GetAccess();
            held.Unlink();      // the access alone holds it

            ASSERT_TRUE( vfs.FileExists( "/spk/y.tpk/other.txt" ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/z.tpk/other.txt" ) );
            ASSERT_TRUE( IsOpenFolder( "/spk/x.tpk/" ) && !IsOpenFolder( "/spk/y.tpk/" ) && IsOpenFolder( "/spk/z.tpk/" ) );
            MT::ThreadDelay( 1300 );
            ASSERT_TRUE( 1 == Host().ExpireIdle() && IsOpenFolder( "/spk/x.tpk/" ) );

            // every place in use: the next one is refused
            VFS::TBasicVfsResourcePtr second = vfs.GetFile( "/spk/y.tpk/other.txt", "rb", false );
            REQUIRE( !second.IsNULL() );
            ASSERT_TRUE( vfs.GetFile( "/spk/z.tpk/other.txt", "rb", false ).IsNULL() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == LastResultOfVfs() );
            CORE::CString folder;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == vfs.OpenSubArchive( "/spk/z.tpk", "c", "", folder ).result );

            // the access reads as it did, and once it is let go its place can be had
            char text[ 12 ];
            ASSERT_TRUE( 0 == access->Setpos( 0 ) && 12 == access->Read( text, 1, 12 ) && 0 == memcmp( text, "hello from x", 12 ) );
            access.Unlink();
            ASSERT_TRUE( vfs.FileExists( "/spk/z.tpk/other.txt" ) && !IsOpenFolder( "/spk/x.tpk/" ) );
            second.Unlink();

            // the idle time starts when the file is let go
            ResetHost();
            Host().SetSubArchiveIdleSeconds( 1 );
            held = vfs.GetFile( "/spk/x.tpk/hello.txt", "rb", false );
            MT::ThreadDelay( 1300 );
            held.Unlink();
            ASSERT_TRUE( 0 == Host().ExpireIdle() && IsOpenFolder( "/spk/x.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Packs opened on demand for a party count against its share, the one it used longest ago goes first" )
        try
        {
            REQUIRE( mounted && demandMade );
            ResetHost();
            Host().SetMaxOpenSubArchivesPerOwner( 2 );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/x.tpk/hello.txt", "peer:1" ).IsSuccess() );
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/y.tpk/", "peer:1" ).IsSuccess() );
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( 2 == Host().GetOnDemandCount( "peer:1" ) && 0 == Host().GetLeaseCount( "/spk/x.tpk", "" ) );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/z.tpk/", "peer:1" ).IsSuccess() );
            ASSERT_TRUE( 2 == Host().GetOnDemandCount( "peer:1" ) && !IsOpenFolder( "/spk/x.tpk/" ) && 2 == Host().GetOpenCount() );

            // another party has a share of its own, and a pack it has too stays when the first gives it up
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/y.tpk/", "peer:2" ).IsSuccess() );
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/z.tpk/", "peer:1" ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/w.tpk/", "peer:1" ).IsSuccess() );
            ASSERT_TRUE( IsOpenFolder( "/spk/y.tpk/" ) && 1 == Host().GetOnDemandCount( "peer:2" ) && 2 == Host().GetOnDemandCount( "peer:1" ) );

            // leases are not given up: a party that holds its share is refused
            ResetHost();
            Host().SetMaxOpenSubArchivesPerOwner( 1 );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "peer:1", "", folder ).IsSuccess() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == vfs.OpenSubArchivesOnPath( "/spk/y.tpk/", "peer:1" ).result );
            ASSERT_TRUE( !IsOpenFolder( "/spk/y.tpk/" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "peer:1" ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/y.tpk/", "peer:1" ).IsSuccess() );
            // and an explicit open takes the place of what was only counted
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/z.tpk", "peer:1", "", folder ).IsSuccess() && 0 == Host().GetOnDemandCount( "peer:1" ) );

            ResetHost();
            ASSERT_TRUE( vfs.OpenSubArchivesOnPath( "/spk/x.tpk/", "peer:1" ).IsSuccess() && 1 == Host().GetOnDemandCount( "peer:1" ) );
            vfs.ReleaseSubArchivesOnPath( "peer:1" );
            ASSERT_TRUE( 0 == Host().GetOnDemandCount( "peer:1" ) && IsOpenFolder( "/spk/x.tpk/" ) );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A damaged archive probed on demand is not loaded again before its file changes" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CORE::CDynamicBuffer broken;
            broken.Append( "this is not a pack", 18, true );
            REQUIRE( broken.WriteContentToFile( RootFile( "broken.tpk" ), 0, true ) );
            const UInt32 loads = CTestPackArchive::loads.Load();
            ASSERT_FALSE( vfs.FileExists( "/spk/broken.tpk/other.txt" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == LastResultOfVfs() && 1 == CTestPackArchive::loads.Load() - loads );
            ASSERT_FALSE( vfs.FileExists( "/spk/broken.tpk/other.txt" ) || vfs.DirExists( "/spk/broken.tpk/" ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == LastResultOfVfs() && 1 == CTestPackArchive::loads.Load() - loads );

            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "ondemand" ) )->CreateSharedPtr();
            CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == accessPtr->TryGetEntryType( "/spk/broken.tpk/", type ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == accessPtr->TryGetEntryType( "/spk/broken.tpk", type ) && CORE::FILESYSTEMENTRYTYPE_FILE == type );
            ASSERT_TRUE( 1 == CTestPackArchive::loads.Load() - loads );

            // an explicit open tries
            CORE::CString folder;
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == vfs.OpenSubArchive( "/spk/broken.tpk", "a", "", folder ).result && 2 == CTestPackArchive::loads.Load() - loads );

            REQUIRE( WritePack( RootFile( "broken.tpk" ), other ) );
            ASSERT_TRUE( vfs.FileExists( "/spk/broken.tpk/other.txt" ) && 3 == CTestPackArchive::loads.Load() - loads );
            ResetHost();
            CORE::DeleteFile( RootFile( "broken.tpk" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A thread that must not wait is answered at once and the archive is opened on the pool, an event follows" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CTestEventRecorder recorder;
            recorder.Listen( &vfs );
            const UInt32 loads = CTestPackArchive::loads.Load();
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
                ASSERT_FALSE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == LastResultOfVfs() );
            }
            MT::ThreadDelay( 50 );
            ASSERT_TRUE( NothingOpened( loads ) );

            CTestPackArchive::hold.Store( 1 );      // the load waits: the calls below must not
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                ASSERT_FALSE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == LastResultOfVfs() );
                ASSERT_TRUE( vfs.GetFile( "/spk/x.tpk/hello.txt", "rb", false ).IsNULL() );
                VFS::CVFS::TStringVector names;
                ASSERT_FALSE( vfs.GetFileList( names, "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet ) );
                ASSERT_FALSE( IsOpenFolder( "/spk/x.tpk/" ) );
                CTestPackArchive::hold.Store( 0 );
            }
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::MetadataArrivedEvent, "/spk/x.tpk/hello.txt", 1 ) );
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::ListingArrivedEvent, "/spk/x.tpk/", 1 ) );
            ASSERT_TRUE( 1 == CTestPackArchive::loads.Load() - loads && 1 == Host().GetOpenCount() );
            {
                // open now: the thread that must not wait reads it
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                ASSERT_TRUE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) && HasText( "/spk/x.tpk/hello.txt", "hello from x" ) );
                ASSERT_FALSE( vfs.FileExists( "/spk/bad.tpk/never.txt" ) );
            }
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::FetchFailedEvent, "/spk/bad.tpk/never.txt", 1 ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == recorder.Find( VFS::CRemoteArchiveEvents::FetchFailedEvent, "/spk/bad.tpk/never.txt" )[ 0 ].result );
            ResetHost();
        }
        catch ( ... )
        {
            CTestPackArchive::hold.Store( 0 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A changed pack that is open is not mounted again by a thread that must not wait: it is left as it is or mounted on the pool, an event follows" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetSubArchiveRecheckMs( 0 );
            CTestEventRecorder recorder;
            recorder.Listen( &vfs );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "test:keeper", CORE::CString::Empty, folder ).IsSuccess() );
            TPackEntries changed;
            AddEntry( changed, "hello.txt", "hello from the x that was written again" );
            ASSERT_TRUE( WritePack( RootFile( "x.tpk" ), changed ) );
            const UInt32 loads = CTestPackArchive::loads.Load();
            {
                // a thread that only wants what is local is answered with the mount as it is and starts nothing
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
                ASSERT_TRUE( HasText( "/spk/x.tpk/hello.txt", "hello from x" ) );
            }
            MT::ThreadDelay( 50 );
            ASSERT_TRUE( loads == CTestPackArchive::loads.Load() );

            CTestPackArchive::hold.Store( 1 );      // the load waits: the calls below must not
            CTestPackArchive::lastPathLoadThread = 0;
            const UInt64 began = MT::PrecisionTickCount();
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                vfs.FileExists( "/spk/x.tpk/hello.txt" );
            }
            const UInt64 tookMs = ( MT::PrecisionTickCount() - began ) * 1000 / MT::PrecisionTimerResolution();
            for ( UInt32 waited=0; waited<5000 && loads == CTestPackArchive::loads.Load(); ++waited )
                MT::ThreadDelay( 1 );
            ASSERT_TRUE( tookMs < 5000 );
            ASSERT_TRUE( 0 != CTestPackArchive::lastPathLoadThread && MT::GetCurrentThreadID() != CTestPackArchive::lastPathLoadThread );
            // the pack is being mounted again now: a call that must not wait is told that it is not there yet
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            const UInt32 told = recorder.Count( VFS::CRemoteArchiveEvents::MetadataArrivedEvent, "/spk/x.tpk/hello.txt" );
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                ASSERT_FALSE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == LastResultOfVfs() );
            }
            CTestPackArchive::hold.Store( 0 );
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::ListingArrivedEvent, "/spk/x.tpk/", 1 ) );
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::MetadataArrivedEvent, "/spk/x.tpk/hello.txt", told + 1 ) );
            ASSERT_TRUE( 1 == CTestPackArchive::loads.Load() - loads );
            ASSERT_TRUE( HasText( "/spk/x.tpk/hello.txt", "hello from the x that was written again" ) );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/x.tpk", "test:keeper" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( "/spk/x.tpk", "test:keeper" ).IsSuccess() );
            ResetHost();
            TPackEntries restored;
            AddEntry( restored, "hello.txt", "hello from x" );
            AddEntry( restored, "sub/a.bin", "a" );
            ASSERT_TRUE( WritePack( RootFile( "x.tpk" ), restored ) );
        }
        catch ( ... )
        {
            CTestPackArchive::hold.Store( 0 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An explicit open by a thread that must not wait mounts nothing on it: the archives around and the pack open on the pool with the lease, an event follows" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            CTestEventRecorder recorder;
            recorder.Listen( &vfs );
            const UInt32 loads = CTestPackArchive::loads.Load();
            CORE::CString folder;
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL ) ) );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == vfs.OpenSubArchive( "/spk/y.tpk", "test:ui", CORE::CString::Empty, folder ).result );
            }
            MT::ThreadDelay( 50 );
            ASSERT_TRUE( NothingOpened( loads ) && folder.IsNULLOrEmpty() );

            CTestPackArchive::hold.Store( 1 );
            CTestPackArchive::lastPathLoadThread = 0;
            const UInt64 began = MT::PrecisionTickCount();
            VFS::CVfsCallResult first;
            VFS::CVfsCallResult second;
            {
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                first = vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpk", "test:ui", CORE::CString::Empty, folder );
                second = vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpk", "test:ui", CORE::CString::Empty, folder );
            }
            const UInt64 tookMs = ( MT::PrecisionTickCount() - began ) * 1000 / MT::PrecisionTimerResolution();
            for ( UInt32 waited=0; waited<5000 && loads == CTestPackArchive::loads.Load(); ++waited )
                MT::ThreadDelay( 1 );
            ASSERT_TRUE( tookMs < 5000 );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == first.result && CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == second.result );
            ASSERT_TRUE( 0 != CTestPackArchive::lastPathLoadThread && MT::GetCurrentThreadID() != CTestPackArchive::lastPathLoadThread );
            CTestPackArchive::hold.Store( 0 );
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::ListingArrivedEvent, "/spk/outer.tpk/inner.tpk/", 1 ) );
            ASSERT_TRUE( 1 == Host().GetLeaseCount( "/spk/outer.tpk/inner.tpk", "test:ui" ) && 2 == Host().GetOpenCount() && 1 == CTestPackArchive::loads.Load() - loads );
            {
                // open as its file is now: the lease is added at once
                VFS::CVfsThreadPolicyScope scope( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH ) ) );
                ASSERT_TRUE( vfs.OpenSubArchive( "/spk/outer.tpk/inner.tpk", "test:second", CORE::CString::Empty, folder ).IsSuccess() );
                ASSERT_TRUE( "/spk/outer.tpk/inner.tpk/" == folder && 1 == Host().GetLeaseCount( "/spk/outer.tpk/inner.tpk", "test:second" ) );
                // what can be told without opening anything is told at once
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == vfs.OpenSubArchive( "/spk/plain.txt", "test:ui", CORE::CString::Empty, folder ).result );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == vfs.OpenSubArchive( "/spk/nothere", "test:ui", CORE::CString::Empty, folder ).result );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == vfs.OpenSubArchive( "/spk/bad.tpk", "test:ui", CORE::CString::Empty, folder ).result );
            }
            ASSERT_TRUE( PumpForEvents( recorder, VFS::CRemoteArchiveEvents::FetchFailedEvent, "/spk/bad.tpk/", 1 ) );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == recorder.Find( VFS::CRemoteArchiveEvents::FetchFailedEvent, "/spk/bad.tpk/" )[ 0 ].result );
            ResetHost();
        }
        catch ( ... )
        {
            CTestPackArchive::hold.Store( 0 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: With opening on demand switched off nothing below an archive file is found until it is opened" )
        try
        {
            REQUIRE( mounted );
            ResetHost();
            Host().SetOnDemandEnabled( false );
            const UInt32 loads = CTestPackArchive::loads.Load();
            VFS::CVFS::TStringVector names;
            CORE::TFileSystemAccessPtr accessPtr = ( GUCEF_NEW VFS::CVfsFileSystemAccess( vfs, "ondemand" ) )->CreateSharedPtr();
            CORE::TFileSystemEntryType type = CORE::FILESYSTEMENTRYTYPE_NONE;
            ASSERT_FALSE( vfs.FileExists( "/spk/x.tpk/hello.txt" ) || vfs.DirExists( "/spk/x.tpk/" ) || vfs.DirExists( "/spk/x.tpk/sub" ) );
            vfs.GetFileList( names, "/spk/x.tpk/", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( names.empty() && vfs.GetFile( "/spk/x.tpk/hello.txt", "rb", false ).IsNULL() );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == accessPtr->TryGetEntryType( "/spk/x.tpk/", type ) && CORE::FILESYSTEMENTRYTYPE_FILE == type );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_SUPPORTED == vfs.OpenSubArchivesOnPath( "/spk/x.tpk/", "peer:1" ).result );
            ASSERT_TRUE( NothingOpened( loads ) );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( "/spk/x.tpk", "a", "", folder ).IsSuccess() && vfs.FileExists( "/spk/x.tpk/hello.txt" ) );

            CORE::CDataNode config( "vfs" );
            ASSERT_TRUE( Host().SaveConfig( config ) );
            ResetHost();
            ASSERT_TRUE( Host().IsOnDemandEnabled() );
            ASSERT_TRUE( Host().LoadConfig( config ) && !Host().IsOnDemandEnabled() );
            ResetHost();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An iso inside a zip inside an iso is read without any of them having been opened" )
        try
        {
            REQUIRE( libArchiveReady && nestedMade && nestedMounted );
            ResetHost();
            CORE::CString::StringSet noExtensions;
            vfs.SetArchiveTypeFileExtensions( "iso", noExtensions );
            const CORE::CString test = "/npk/foo.iso/BAR.ZIP/TEST.ISO";
            ASSERT_TRUE( HasText( test + "/HELLO.TXT", "hello from the inner archive" ) );
            ASSERT_TRUE( 3 == Host().GetOpenCount() );
            VFS::CVFS::TStringVector names;
            ResetHost();
            ASSERT_TRUE( vfs.GetFileList( names, test + "/", false, false, CORE::CString::EmptyStringSet ) && ListHas( names, "DATA.BIN" ) );
            Host().UnmountAll();
            CORE::CString::StringSet isoExtension;
            isoExtension.insert( "iso" );
            vfs.SetArchiveTypeFileExtensions( "iso", isoExtension );
            ResetHost();
        }
        catch ( ... )
        {
            CORE::CString::StringSet restore;
            restore.insert( "iso" );
            vfs.SetArchiveTypeFileExtensions( "iso", restore );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    vfs.UnmountArchiveByName( "subarchivedemandwrite" );

    vfs.UnmountArchiveByName( "subarchivenestedroot" );

    vfs.UnmountArchiveByName( "subarchivezipsroot" );
    vfs.UnmountArchiveByName( "subarchivezipsout" );

    ResetHost();
    vfs.UnmountArchiveByName( "subarchivetestroot" );
    vfs.UnregisterArchiveFactory( CTestPackArchive::TypeName );
    vfs.UnregisterArchiveFactory( CTestPathOnlyPackArchive::TypeName );
    vfs.UnregisterArchiveFactory( CTestSilentPackArchive::TypeName );
    vfs.UnregisterArchiveFactory( CTestRemoteDefaultsArchive::TypeName );
    vfs.UnregisterArchiveFactory( CTestRemoteForwardArchive::TypeName );
    CORE::DeleteDir( CORE::CombinePath( CORE::TempDir(), "gucefVFS_TestApp_SubArchive" ), true );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL VfsSubArchive TESTS COMPLETED" );
}
