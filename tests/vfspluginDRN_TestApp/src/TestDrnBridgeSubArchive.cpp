/*
 *  vfspluginDRN_TestApp: tests of the DRN VFS plugin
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

#include <exception>

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDrnBridgeFixture.h"
#include "TestDrnBridgeSubArchive.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNBRIDGETEST;
using namespace VFSPLUGIN::DRNBRIDGE;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

/** Where the serving side mounts the directory it shares, and where the client mounts the share */
const char* const ServedMount = "drnsubsrv";
const char* const ClientMount = "drnsubclient";
const char* const ClientArchiveName = "DrnSubClient";

typedef GUCEF::vector< CORE::CString > TStrings;

/*-------------------------------------------------------------------------*/

CORE::CString
BedDirectory( const CORE::CString& name )
{
    CORE::CString base = CORE::GetEnv( "GUCEF_TEST_SCRATCH_DIR" );
    if ( base.IsNULLOrEmpty() )
        base = CORE::TempDir();
    CORE::CString dir = CORE::CombinePath( base, "vfsdrn-subarchive-" + CORE::UInt32ToString( MT::GetProcessID() ) + "-" + name );
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    return dir;
}

/*-------------------------------------------------------------------------*/

bool
LoadZipPlugin( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.CreateArchiveWriter( "zip" ).IsNULL() )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/vfspluginZIP_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/vfspluginZIP";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/vfspluginZIP";
    CORE::CString secondPluginPath = "$MODULEDIR$/vfspluginZIP_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
    return !vfs.CreateArchiveWriter( "zip" ).IsNULL();
}

/*-------------------------------------------------------------------------*/

/** Bytes that do not compress: a pack is mostly made of these, so that reading the pack file would show in the bytes the client fetched */
void
FillNoise( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
{
    buffer.SetDataSize( 0 );
    buffer.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    UInt32 state = seed * 2654435761u + 12345u;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        UInt8 value = (UInt8) ( state >> 24 );
        buffer.Append( &value, 1 );
    }
}

/*-------------------------------------------------------------------------*/

class CZipMember
{
    public:

    CORE::CString name;
    CORE::CDynamicBuffer data;

    CZipMember( const CORE::CString& memberName, const CORE::CString& text ) : name( memberName ), data() { data.CopyFrom( text.ByteSize()-1, text.C_String() ); }
    CZipMember( const CORE::CString& memberName, const CORE::CDynamicBuffer& content ) : name( memberName ), data( content ) {}
    CZipMember( const CORE::CString& memberName, UInt32 noiseSize, UInt32 seed ) : name( memberName ), data() { FillNoise( data, noiseSize, seed ); }
};

typedef GUCEF::vector< CZipMember > TZipMembers;

bool
WriteZip( const CORE::CString& zipPath, const TZipMembers& members )
{
    VFS::CVFS::TArchiveWriterPtr writer = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() )
        return false;
    CORE::CFileAccess output( zipPath, "wb" );
    if ( !output.IsValid() || !writer->Open( output ) )
        return false;
    VFS::CArchiveWriterEntrySettings settings;
    for ( size_t i=0; i<members.size(); ++i )
    {
        CORE::CDynamicBuffer copy( members[ i ].data );
        CORE::CDynamicBufferAccess access( copy );
        if ( !writer->AddFile( members[ i ].name, access, settings ) )
            return false;
    }
    return writer->Close();
}

bool
WriteText( const CORE::CString& path, const CORE::CString& text )
{
    return CORE::WriteStringAsTextFile( path, text );
}

/** The first bytes of a file as a file of its own: what a pack looks like when its end is missing */
bool
WriteTruncatedCopy( const CORE::CString& source, const CORE::CString& target, UInt32 bytes )
{
    CORE::CDynamicBuffer all;
    if ( !all.LoadContentFromFile( source ) || all.GetDataSize() < bytes )
        return false;
    CORE::CFileAccess output( target, "wb" );
    if ( !output.IsValid() )
        return false;
    const bool written = bytes == output.Write( all.GetConstBufferPtr(), 1, bytes );
    output.Flush();
    return written;
}

/*-------------------------------------------------------------------------*/

bool
WaitReady( CORE::CFutureResult& future, UInt32 timeoutMs )
{
    for ( UInt32 waited=0; waited<timeoutMs; waited+=2 )
    {
        if ( future.IsReady() )
            return true;
        MT::ThreadDelay( 2 );
    }
    return future.IsReady();
}

/** The names a file system access lists in a folder, a directory with a trailing separator */
bool
ListNames( const CORE::CString& dirPath, TStrings& names )
{
    names.clear();
    CORE::TFileSystemAccessPtr access = ( GUCEF_NEW VFS::CVfsFileSystemAccess() )->CreateSharedPtr();
    CORE::TFileSystemIteratorPtr iterator;
    if ( CORE::FILESYSTEMACCESS_SUCCESS != access->TryGetFileSystemIterator( dirPath, iterator ) || iterator.IsNULL() )
        return false;
    if ( iterator->FindFirst( dirPath ) )
    {
        do
        {
            names.push_back( iterator->GetResourceName() + ( iterator->IsADirectory() ? "/" : "" ) );
        }
        while ( iterator->FindNext() );
        iterator->FindClose();
    }
    return true;
}

UInt32
CountOf( const TStrings& names, const CORE::CString& name )
{
    UInt32 count = 0;
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            ++count;
    return count;
}

bool
HasName( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/**
 *  The calls of the mounted archive itself, without the lock of the virtual file system that a call through the VFS holds while it waits for the remote
 *  place: here the serving side shares the virtual file system of the client (one process), and what it mounts for a pack needs that lock. A client and a server
 *  in separate processes have no such coupling.
 */
bool
ListMembers( CDrnBridgeArchive& bridge, const CORE::CString& dir, CORE::CString::StringVector& names )
{
    names.clear();
    bridge.GetFileList( names, CORE::CString::Empty, dir, false, false, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
    return bridge.GetLastResult().IsOk();
}

bool
ReadMember( CDrnBridgeArchive& bridge, const CORE::CString& path, CORE::CString& content )
{
    VFS::TBasicVfsResourcePtr resource = bridge.GetFile( path, "rb", 0, false );
    if ( resource.IsNULL() || GUCEF_NULL == resource->GetAccess() )
        return false;
    CORE::CIOAccess& access = *resource->GetAccess();
    const UInt64 size = access.GetSize();
    CORE::CDynamicBuffer buffer( (UInt32) size + 1, true );
    if ( 0 != access.Setpos( 0 ) || size != access.Read( buffer.GetBufferPtr(), 1, (UInt32) size ) )
        return false;
    static_cast< char* >( buffer.GetBufferPtr() )[ size ] = '\0';
    content = static_cast< const char* >( buffer.GetConstBufferPtr() );
    return true;
}

/** The content of a file of the VFS, empty and false when it cannot be read */
bool
ReadVfsFile( const CORE::CString& path, CORE::CString& content )
{
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path );
    if ( resource.IsNULL() || resource->GetAccess() == GUCEF_NULL )
        return false;
    CORE::CIOAccess& access = *resource->GetAccess();
    const UInt64 size = access.GetSize();
    CORE::CDynamicBuffer buffer( (UInt32) size + 1, true );
    if ( 0 != access.Setpos( 0 ) )
        return false;
    const UInt32 got = access.Read( buffer.GetBufferPtr(), 1, (UInt32) size );
    if ( got != size )
        return false;
    static_cast< char* >( buffer.GetBufferPtr() )[ got ] = '\0';
    content = static_cast< const char* >( buffer.GetConstBufferPtr() );
    return true;
}

/** The events of the nodes are delivered on the thread that pumps the pulse generator, as the main loop of an application does */
void
Pump( void )
{
    CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
}

VFS::CVfsThreadPolicy
UiThreadPolicy( void )
{
    return VFS::CVfsThreadPolicy( VFS::MISSACTION_FAIL_AND_FETCH );
}

/*-------------------------------------------------------------------------*/

/** The serving side's provider of the virtual file system, whose answer to a close of a pack can be held back: a serving side that is linked and does not answer in time */
class CStallingProvider : public DRN::CDRNFileSystemAccessResourceProvider
{
    public:

    MT::CTAtomic< UInt32 > closeStallMs;
    MT::CTAtomic< UInt32 > closesAnswered;

    CStallingProvider( const CORE::TFileSystemAccessPtr& fileSystem, const CORE::CString& rootPath, const CORE::CUri& bytesBase )
        : DRN::CDRNFileSystemAccessResourceProvider( fileSystem, rootPath, bytesBase ), closeStallMs( 0 ), closesAnswered( 0 ) {}

    virtual DRN::TDRNResourceStatus CloseSubArchive( const CORE::CString& name, const CORE::CString& leaseOwner, DRN::CDRNNamespaceEntry& entry ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 stallMs = closeStallMs.Load();
        if ( 0 != stallMs )
            MT::ThreadDelay( stallMs );
        const DRN::TDRNResourceStatus status = DRN::CDRNFileSystemAccessResourceProvider::CloseSubArchive( name, leaseOwner, entry );
        closesAnswered.FetchAdd( 1 );
        return status;
    }
};

/**
 *  A directory with packs, served by a serving node through the virtual file system (which opens the packs) or, for a serving side that cannot open them, from the
 *  native file system; the share is mounted in the same virtual file system as a "drn" archive. The packs are opened and listed by the paths of the client mount
 */
class CSubBed
{
    public:

    CORE::CString name;
    CORE::CString root;
    CORE::CString connectionId;
    CORE::CString servedArchiveName;
    CLoopbackShare* share;
    CDrnBridgeConnectionPtr connection;
    bool servedMounted;
    bool clientMounted;
    CStallingProvider* stalling;        /**< the provider of the serving side when it is shared through the virtual file system: owned by the share */
    CORE::CString extraSettingKey;      /**< a setting of the client's archive besides the options, before Start() */
    CORE::CString extraSettingValue;

    explicit CSubBed( const CORE::CString& bedName )
        : name( bedName ), root(), connectionId(), servedArchiveName( "DrnSubServed_" + bedName ), share( GUCEF_NULL ), connection(), servedMounted( false ), clientMounted( false )
        , stalling( GUCEF_NULL ), extraSettingKey(), extraSettingValue() {}

    ~CSubBed()
    {
        Stop();
    }

    CORE::CString MakeRoot( void )
    {
        root = BedDirectory( name );
        return root;
    }

    CORE::CString Path( const CORE::CString& relative ) const
    {
        return CORE::CombinePath( root, relative );
    }

    VFS::CVFS& Vfs( void ) const
    {
        return VFS::CVfsGlobal::Instance()->GetVfs();
    }

    /** @param servedByVfs the serving side shares a directory of the virtual file system, which can open packs; else the directory of the native file system */
    bool Start( bool servedByVfs, const CBridgeMountOptions& options )
    {
        if ( root.IsNULLOrEmpty() )
            MakeRoot();

        DRN::CIDRNResourceProviderPtr provider;
        if ( servedByVfs )
        {
            servedMounted = Vfs().AddRoot( root, servedArchiveName, false, false, ServedMount );
            if ( !servedMounted )
                return false;
            CORE::TFileSystemAccessPtr access = ( GUCEF_NEW VFS::CVfsFileSystemAccess() )->CreateSharedPtr();
            stalling = GUCEF_NEW CStallingProvider( access, CORE::CString( "/" ) + ServedMount, CORE::CUri( CORE::CString( "vfs://" ) + ServedMount ) );
            provider = DRN::CIDRNResourceProviderPtr( stalling );
        }

        share = GUCEF_NEW CLoopbackShare( "vfsdrn_sub_" + name + "_" + CORE::UInt32ToString( MT::GetProcessID() ) );
        share->SetClientOwnThread( options.clientOwnThread );
        if ( !share->Start( root, provider ) )
            return false;
        connectionId = share->GetSessionName();
        connection = CDrnBridgeGlobal::Instance()->RegisterConnection( connectionId, share->Client(), share->GetServerPeerId() );
        if ( connection.IsNULL() )
            return false;

        clientMounted = Vfs().MountArchive( MakeBridgeArchiveSettings( ClientArchiveName, connectionId + "|" + CLoopbackShare::ShareName, ClientMount, options, extraSettingKey, extraSettingValue ) );
        return clientMounted;
    }

    /** The client's mount goes: what it holds open on the serving side is given up */
    void UnmountClient( void )
    {
        if ( clientMounted )
        {
            // the leases are given up by the unload of the archive; it is done here, outside the lock of the virtual file system (see ListMembers())
            CDrnBridgeArchive* bridge = Bridge();
            if ( GUCEF_NULL != bridge )
                bridge->UnloadArchive();
            clientMounted = false;
            Vfs().UnmountArchiveByName( ClientArchiveName );
        }
    }

    void Stop( void )
    {
        UnmountClient();
        if ( !connectionId.IsNULLOrEmpty() )
        {
            CDrnBridgeGlobal::Instance()->UnregisterConnection( connectionId );
            connectionId.Clear();
        }
        connection.Unlink();
        if ( GUCEF_NULL != share )
        {
            share->Stop();
            GUCEF_DELETE share;
            share = GUCEF_NULL;
            stalling = GUCEF_NULL;
        }
        if ( servedMounted )
        {
            servedMounted = false;
            Vfs().GetSubArchiveHost().UnmountAll();
            Vfs().UnmountArchiveByName( servedArchiveName );
        }
        if ( !root.IsNULLOrEmpty() )
        {
            CORE::DeleteDir( root, true );
            root.Clear();
        }
    }

    CDrnBridgeArchive* Bridge( void ) const
    {
        VFS::CVFS::TArchivePtr archive = Vfs().GetMountedArchive( ClientArchiveName );
        return static_cast< CDrnBridgeArchive* >( archive.GetPointerAlways() );
    }

    /** The paths of the client mount */
    static CORE::CString ClientPath( const CORE::CString& relative )
    {
        return CORE::CString( ClientMount ) + "/" + relative;
    }

    /** What the serving side holds for the clients of the share, in leases */
    UInt32 ServedLeases( void )
    {
        return share->Server().GetResources().GetArchiveLeaseCount( 0 );
    }

    /** The state of an archive file as the serving side itself sees it */
    CORE::TSubArchiveState ServedState( const CORE::CString& relative )
    {
        CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
        Vfs().GetSubArchiveState( CORE::CString( ServedMount ) + "/" + relative, state );
        return state;
    }

    /** The serving side loses what it had open, as a restart of it would */
    void LoseServedPacks( void )
    {
        Vfs().GetSubArchiveHost().UnmountAll();
    }
};

/** The pack of most cases: a few small members, a directory, a large member that nobody reads */
bool
MakePack( const CSubBed& bed, const CORE::CString& relative )
{
    TZipMembers members;
    members.push_back( CZipMember( "a.txt", "hello pack" ) );
    members.push_back( CZipMember( "dir/b.txt", "member in a directory" ) );
    members.push_back( CZipMember( "big.bin", 400000, 7 ) );
    return WriteZip( bed.Path( relative ), members );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestOpenAndTwin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: state, open, the folder beside the file exactly once, list and read below it without the client reading the pack, close" )
        CSubBed bed( "basic" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( WriteText( bed.Path( "plain.txt" ), "just text" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            const UInt64 packSize = CORE::FileSize( bed.Path( "pack.zip" ) );
            ASSERT_TRUE( packSize > 300000 );

            // the state of a file never opens anything
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( packPath, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            ASSERT_TRUE( vfs.GetSubArchiveState( CSubBed::ClientPath( "plain.txt" ), state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_CAN_OPEN == bed.ServedState( "pack.zip" ) );

            // before the open there is the file; the path without the separator is the file and opens nothing
            TStrings names;
            REQUIRE_TRUE( ListNames( CORE::CString( "/" ) + ClientMount, names ) );
            ASSERT_TRUE( 1 == CountOf( names, "pack.zip" ) && 0 == CountOf( names, "pack.zip/" ) && 1 == CountOf( names, "plain.txt" ) );
            ASSERT_FALSE( vfs.DirExists( packPath ) );
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_CAN_OPEN == bed.ServedState( "pack.zip" ) );
            const UInt64 listsBefore = bed.connection->GetListCallCount();
            REQUIRE_TRUE( GUCEF_NULL != bed.Bridge() && !bed.Bridge()->GetCore().IsNULL() );
            const UInt64 coreListsBefore = bed.Bridge()->GetCore()->GetCounters().listCalls.Load();

            // open
            CORE::CString folder;
            const VFS::CVfsCallResult opened = vfs.OpenSubArchive( packPath, "test:one", CORE::CString::Empty, folder );
            ASSERT_TRUE( opened.IsSuccess() );
            ASSERT_TRUE( folder.EndsWith( "pack.zip/" ) );
            ASSERT_TRUE( 1 == bed.connection->GetArchiveCallCount() );
            ASSERT_TRUE( 1 == bed.ServedLeases() && CORE::SUBARCHIVESTATE_OPEN == bed.ServedState( "pack.zip" ) );
            ASSERT_TRUE( vfs.GetSubArchiveState( packPath, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );

            // the file stays, the folder is its twin, each once, and the listing of the directory was patched: it was not fetched again
            ASSERT_TRUE( vfs.FileExists( packPath ) );
            ASSERT_TRUE( vfs.DirExists( packPath + "/" ) );
            REQUIRE_TRUE( ListNames( CORE::CString( "/" ) + ClientMount, names ) );
            ASSERT_TRUE( 1 == CountOf( names, "pack.zip" ) && 1 == CountOf( names, "pack.zip/" ) && 1 == CountOf( names, "plain.txt" ) );
            ASSERT_TRUE( listsBefore == bed.connection->GetListCallCount() );
            ASSERT_TRUE( coreListsBefore == bed.Bridge()->GetCore()->GetCounters().listCalls.Load() );

            // the folder lists the content of the pack with one list of its own
            names.clear();
            REQUIRE_TRUE( ListNames( CORE::CString( "/" ) + ClientMount + "/pack.zip/", names ) );
            ASSERT_TRUE( 1 == CountOf( names, "a.txt" ) && 1 == CountOf( names, "big.bin" ) && 1 == CountOf( names, "dir/" ) );
            ASSERT_TRUE( listsBefore + 1 == bed.connection->GetListCallCount() );
            CORE::CString::StringVector members;
            vfs.GetFileList( members, packPath, false, false, CORE::CString::Empty );
            ASSERT_TRUE( 2 == members.size() && HasName( members, "a.txt" ) && HasName( members, "big.bin" ) );
            members.clear();
            vfs.GetDirList( members, packPath, false, false, CORE::CString::Empty );
            ASSERT_TRUE( 1 == members.size() );

            // members are read through the share, one chunk of the small ones, and never a byte of the pack file itself
            CORE::CString text;
            ASSERT_TRUE( ReadVfsFile( packPath + "/a.txt", text ) && "hello pack" == text );
            ASSERT_TRUE( ReadVfsFile( packPath + "/dir/b.txt", text ) && "member in a directory" == text );
            CDrnBridgeArchive* bridge = bed.Bridge();
            REQUIRE_TRUE( GUCEF_NULL != bridge );
            const DRN::CDRNResourceTransferStats served = bed.share->GetServerStats();
            ASSERT_TRUE( 2 == served.opensServed );
            ASSERT_TRUE( served.bytesServed > 0 && served.bytesServed < 1024 && served.bytesServed < packSize / 100 );
            VFS::CVfsCacheState packCache;
            ASSERT_TRUE( !bridge->GetCore()->GetFileCacheState( "pack.zip", packCache ) || !packCache.cached );
            ASSERT_TRUE( ReadVfsFile( packPath + "/missing.txt", text ) == false );

            // close: the lease of the member ends, the file is still there
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "test:one" ).IsSuccess() );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
            ASSERT_TRUE( vfs.FileExists( packPath ) );
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "test:one" ).IsSuccess() );     // again: nothing held, nothing wrong
            ASSERT_TRUE( 2 == bed.connection->GetArchiveCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: owners are counted here and the serving side is told once: the lease ends with the last owner" )
        CSubBed bed( "owners" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( packPath, "owner:a", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( packPath, "owner:b", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( 1 == bed.ServedLeases() );
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "owner:a" ).IsSuccess() );
            ASSERT_TRUE( 1 == bed.ServedLeases() );
            ASSERT_TRUE( vfs.DirExists( packPath + "/" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "owner:b" ).IsSuccess() );
            ASSERT_TRUE( 0 == bed.ServedLeases() );

            // an expected revision that is not the current one is refused, and nothing is held
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED == vfs.OpenSubArchive( packPath, "owner:a", "not-the-revision", folder ).result );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRefusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: a file that is not an archive, a damaged archive and a missing file are refused with their own result" )
        CSubBed bed( "refusals" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( WriteText( bed.Path( "plain.txt" ), "just text" ) );
            REQUIRE_TRUE( WriteTruncatedCopy( bed.Path( "pack.zip" ), bed.Path( "broken.zip" ), 2000 ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            CORE::CString folder;

            VFS::CVfsCallResult result = vfs.OpenSubArchive( CSubBed::ClientPath( "plain.txt" ), "test:r", CORE::CString::Empty, folder );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_AN_ARCHIVE == result.result );
            ASSERT_TRUE( folder.IsNULLOrEmpty() );
            ASSERT_FALSE( vfs.DirExists( CSubBed::ClientPath( "plain.txt/" ) ) );

            result = vfs.OpenSubArchive( CSubBed::ClientPath( "broken.zip" ), "test:r", CORE::CString::Empty, folder );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == result.result );
            ASSERT_TRUE( folder.IsNULLOrEmpty() );

            result = vfs.OpenSubArchive( CSubBed::ClientPath( "nothere.zip" ), "test:r", CORE::CString::Empty, folder );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_NOT_FOUND == result.result || CORE::FILESYSTEMACCESS_INVALID_PATH == result.result );

            // nothing is held after any of them
            ASSERT_TRUE( 0 == bed.ServedLeases() );
            ASSERT_TRUE( vfs.CloseSubArchive( CSubBed::ClientPath( "plain.txt" ), "test:r" ).IsSuccess() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: a serving side that cannot open packs says so in words, and the client never opens the pack itself" )
        CSubBed bed( "nocap" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( false, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );

            // to the serving side it is a plain file
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( packPath, state ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == state );

            CORE::CString folder;
            const VFS::CVfsCallResult result = vfs.OpenSubArchive( packPath, "test:c", CORE::CString::Empty, folder );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_TYPE_UNSUPPORTED == result.result );
            ASSERT_TRUE( "the server cannot open packs; update the server" == result.message );
            ASSERT_FALSE( vfs.DirExists( packPath + "/" ) );
            ASSERT_TRUE( 0 == bed.Bridge()->GetBytesFetched() );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSelfHealing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: the serving side lost the pack (a restart): the first call below it finds that, opens it again once and carries on" )
        CSubBed bed( "heal" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "other.zip" ) );
            CBridgeMountOptions options;
            options.metadataTtlMs = 150;
            options.negativeTtlMs = 150;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            // a serving side that does not open on demand: what the client holds a lease on is what it can read
            vfs.GetSubArchiveHost().SetOnDemandEnabled( false );
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( packPath, "test:h", CORE::CString::Empty, folder ).IsSuccess() );
            CDrnBridgeArchive& bridge = *bed.Bridge();
            CORE::CString::StringVector members;
            ASSERT_TRUE( ListMembers( bridge, "pack.zip", members ) && 2 == members.size() );
            const UInt64 archiveCalls = bed.connection->GetArchiveCallCount();

            // the serving side forgets its packs, what the client knows has aged
            bed.LoseServedPacks();
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_CAN_OPEN == bed.ServedState( "pack.zip" ) );
            MT::ThreadDelay( 300 );

            // a list below the pack, and a read: the pack is opened again, once
            ASSERT_TRUE( ListMembers( bridge, "pack.zip", members ) && 2 == members.size() && HasName( members, "a.txt" ) );
            ASSERT_TRUE( archiveCalls + 1 == bed.connection->GetArchiveCallCount() );
            ASSERT_TRUE( 1 == bed.ServedLeases() && CORE::SUBARCHIVESTATE_OPEN == bed.ServedState( "pack.zip" ) );
            CORE::CString text;
            ASSERT_TRUE( ReadMember( bridge, "pack.zip/a.txt", text ) && "hello pack" == text );

            // a stat below it, through the virtual file system while the serving side, which is in this process and mounts the pack in the same
            // virtual file system, needs the lock of that for the mount: the call must not hold it while it waits for the serving side
            bed.LoseServedPacks();
            MT::ThreadDelay( 1100 );
            CORE::TSubArchiveState memberState = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( packPath + "/dir/b.txt", memberState ).IsSuccess() && CORE::SUBARCHIVESTATE_NOT_ARCHIVE == memberState );
            ASSERT_TRUE( archiveCalls + 2 == bed.connection->GetArchiveCallCount() );
            ASSERT_TRUE( 1 == bed.ServedLeases() );

            // a pack this client never opened is not opened for it
            const UInt64 callsNow = bed.connection->GetArchiveCallCount();
            ASSERT_FALSE( bridge.FileExists( "other.zip/a.txt" ) );
            ASSERT_FALSE( ListMembers( bridge, "other.zip", members ) && !members.empty() );
            ASSERT_TRUE( callsNow == bed.connection->GetArchiveCallCount() );

            // a name that is not in the pack costs no call to open it again each time
            ASSERT_FALSE( bridge.FileExists( "pack.zip/nothere.txt" ) );
            const UInt64 afterOne = bed.connection->GetArchiveCallCount();
            ASSERT_FALSE( bridge.FileExists( "pack.zip/nothere2.txt" ) );
            ASSERT_FALSE( bridge.FileExists( "pack.zip/nothere3.txt" ) );
            ASSERT_TRUE( afterOne == bed.connection->GetArchiveCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetOnDemandEnabled( true );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: after a reconnect the pack is opened again when it is next used, not before" )
        CSubBed bed( "reconnect" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            CBridgeMountOptions options;
            options.metadataTtlMs = 150;
            options.negativeTtlMs = 150;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( packPath, "test:l", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( 1 == bed.ServedLeases() );
            const UInt64 archiveCalls = bed.connection->GetArchiveCallCount();

            // the member leaves: the serving side lets go of what it held for it
            bed.share->DropClient();
            for ( UInt32 waited=0; waited<3000 && 0 != bed.ServedLeases(); waited+=10 )
                MT::ThreadDelay( 10 );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
            Pump();
            REQUIRE_TRUE( bed.share->RejoinClient() );
            Pump();
            MT::ThreadDelay( 300 );

            // nothing was opened by the reconnect itself
            ASSERT_TRUE( archiveCalls == bed.connection->GetArchiveCallCount() );
            ASSERT_TRUE( 0 == bed.ServedLeases() );

            // the next use does: a look at the pack through the virtual file system, while the serving side, which is in this process, mounts the pack in
            // the same virtual file system: the call must not hold the lock of that while it waits for the serving side
            CORE::TSubArchiveState packState = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( packPath, packState ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == packState );
            ASSERT_TRUE( archiveCalls + 1 == bed.connection->GetArchiveCallCount() );
            ASSERT_TRUE( 1 == bed.ServedLeases() );
            CORE::CString::StringVector members;
            ASSERT_TRUE( ListMembers( *bed.Bridge(), "pack.zip", members ) && 2 == members.size() );
            ASSERT_TRUE( archiveCalls + 1 == bed.connection->GetArchiveCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUnloadAndThreads( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: the mount going away gives up every lease of this client" )
        CSubBed bed( "unload" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "second.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( CSubBed::ClientPath( "pack.zip" ), "test:u", CORE::CString::Empty, folder ).IsSuccess() );
            REQUIRE_TRUE( vfs.OpenSubArchive( CSubBed::ClientPath( "second.zip" ), "test:u", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( 2 == bed.ServedLeases() );

            // the unload sends the closes and returns; the serving side releases the leases when the closes reach it
            bed.UnmountClient();
            for ( UInt32 waited=0; waited<3000 && 0 != bed.ServedLeases(); waited+=10 )
                MT::ThreadDelay( 10 );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "SubArchive: the mount going away does not wait for a serving side that is linked and does not answer; its leases go when the answers come" )
        CSubBed bed( "unloadstall" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "second.zip" ) );
            CBridgeMountOptions options;
            bed.extraSettingKey = "callTimeoutMs";
            bed.extraSettingValue = "10000";
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( CSubBed::ClientPath( "pack.zip" ), "test:s", CORE::CString::Empty, folder ).IsSuccess() );
            REQUIRE_TRUE( vfs.OpenSubArchive( CSubBed::ClientPath( "second.zip" ), "test:s", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( 2 == bed.ServedLeases() );
            REQUIRE_TRUE( GUCEF_NULL != bed.stalling );

            // each close takes the serving side 1.5 s: waiting for them would take 3 s, and 10 s is what a call is given
            bed.stalling->closeStallMs.Store( 1500 );
            const UInt64 start = MT::PrecisionTickCount();
            bed.UnmountClient();
            const UInt64 tookMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
            ASSERT_TRUE( tookMs < 1000 );

            // nothing of the unloaded mount is referenced when the answers arrive: they are taken, the leases are gone
            for ( UInt32 waited=0; waited<8000 && ( 0 != bed.ServedLeases() || 2 != bed.stalling->closesAnswered.Load() ); waited+=10 )
                MT::ThreadDelay( 10 );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
            ASSERT_TRUE( 2 == bed.stalling->closesAnswered.Load() );
            bed.stalling->closeStallMs.Store( 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: a thread that must not wait is answered as a stat miss is and nothing is sent; the asynchronous open is the call for it" )
        CSubBed bed( "ui" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            const UInt64 callsBefore = bed.connection->GetArchiveCallCount();
            {
                VFS::CVfsThreadPolicyScope marked( UiThreadPolicy() );

                // nothing is known of the file yet: a miss, answered at once without a call to the serving side, and a background stat is started
                CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
                ASSERT_FALSE( vfs.GetSubArchiveState( packPath, state ).IsSuccess() );
                ASSERT_TRUE( CORE::SUBARCHIVESTATE_UNKNOWN == state );
                CORE::CString folder;
                ASSERT_FALSE( vfs.OpenSubArchive( packPath, "test:ui", CORE::CString::Empty, folder ).IsSuccess() );
                ASSERT_TRUE( callsBefore == bed.connection->GetArchiveCallCount() );

                // the background stat arrives: the file is known, so is its state, answered from memory
                bool known = false;
                for ( UInt32 waited=0; waited<5000 && !known; waited+=10 )
                {
                    MT::ThreadDelay( 10 );
                    known = vfs.FileExists( packPath );
                }
                ASSERT_TRUE( known );
                ASSERT_TRUE( vfs.GetSubArchiveState( packPath, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );

                // opening is a call that waits for the serving side: this thread is told that it is not done, and nothing is sent
                const VFS::CVfsCallResult result = vfs.OpenSubArchive( packPath, "test:ui", CORE::CString::Empty, folder );
                ASSERT_TRUE( CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE == result.result && result.IsTemporary() );
                ASSERT_TRUE( folder.IsNULLOrEmpty() );
                ASSERT_TRUE( callsBefore == bed.connection->GetArchiveCallCount() );
                ASSERT_TRUE( 0 == bed.ServedLeases() );
            }

            // the user interface opens it with the asynchronous call
            VFS::CVfsAsyncResultPtr asyncResult;
            CORE::CFutureResult future = vfs.OpenSubArchiveAsync( packPath, "test:ui", CORE::CString::Empty, asyncResult );
            REQUIRE_TRUE( future.HasAFuture() );
            ASSERT_TRUE( WaitReady( future, 20000 ) );
            REQUIRE_TRUE( !asyncResult.IsNULL() );
            ASSERT_TRUE( asyncResult->result.IsSuccess() && asyncResult->folderPath.EndsWith( "pack.zip/" ) );
            ASSERT_TRUE( 1 == bed.ServedLeases() );
            ASSERT_TRUE( callsBefore + 1 == bed.connection->GetArchiveCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNested( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: a pack inside a pack opens through the share, lists and reads" )
        CSubBed bed( "nested" );
        bool nestedSupported = false;
        try
        {
            bed.MakeRoot();
            const CORE::CString innerPath = bed.Path( "inner-source.zip" );
            TZipMembers innerMembers;
            innerMembers.push_back( CZipMember( "deep.txt", "deep inside" ) );
            REQUIRE_TRUE( WriteZip( innerPath, innerMembers ) );
            CORE::CDynamicBuffer innerBytes;
            REQUIRE_TRUE( innerBytes.LoadContentFromFile( innerPath ) );
            CORE::DeleteFile( innerPath );
            TZipMembers outerMembers;
            outerMembers.push_back( CZipMember( "a.txt", "hello pack" ) );
            outerMembers.push_back( CZipMember( "inner.zip", innerBytes ) );
            REQUIRE_TRUE( WriteZip( bed.Path( "outer.zip" ), outerMembers ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();

            // the serving side can open a pack from inside a pack only when the zip type loads from a resource
            CORE::CString probeFolder;
            CORE::CString outerFolder;
            REQUIRE_TRUE( vfs.OpenSubArchive( CORE::CString( ServedMount ) + "/outer.zip", "probe", CORE::CString::Empty, outerFolder ).IsSuccess() );
            const VFS::CVfsCallResult probe = vfs.OpenSubArchive( CORE::CString( ServedMount ) + "/outer.zip/inner.zip", "probe", CORE::CString::Empty, probeFolder );
            nestedSupported = probe.IsSuccess();
            vfs.CloseSubArchive( CORE::CString( ServedMount ) + "/outer.zip/inner.zip", "probe" );
            vfs.CloseSubArchive( CORE::CString( ServedMount ) + "/outer.zip", "probe" );
            bed.LoseServedPacks();
            if ( !nestedSupported )
            {
                bed.Stop();
                GUCEF_TESTFW_SKIP( "the zip type does not open an archive from a resource yet, so the serving side cannot open a pack inside a pack" );
            }

            const CORE::CString outerPath = CSubBed::ClientPath( "outer.zip" );
            const CORE::CString innerClientPath = CSubBed::ClientPath( "outer.zip/inner.zip" );
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( outerPath, "test:n", CORE::CString::Empty, folder ).IsSuccess() );
            CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
            ASSERT_TRUE( vfs.GetSubArchiveState( innerClientPath, state ).IsSuccess() && CORE::SUBARCHIVESTATE_CAN_OPEN == state );
            REQUIRE_TRUE( vfs.OpenSubArchive( innerClientPath, "test:n", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( folder.EndsWith( "outer.zip/inner.zip/" ) );
            ASSERT_TRUE( vfs.DirExists( innerClientPath + "/" ) );
            CORE::CString text;
            ASSERT_TRUE( ReadVfsFile( innerClientPath + "/deep.txt", text ) && "deep inside" == text );
            ASSERT_TRUE( 2 == bed.ServedLeases() );
            ASSERT_TRUE( vfs.CloseSubArchive( innerClientPath, "test:n" ).IsSuccess() );
            ASSERT_TRUE( vfs.CloseSubArchive( outerPath, "test:n" ).IsSuccess() );
            ASSERT_TRUE( 0 == bed.ServedLeases() );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: a pack replaced on the serving side by one with members of the same sizes: the client never reads the old bytes again, and a new open gets the new ones" )
        CSubBed bed( "stale" );
        try
        {
            bed.MakeRoot();
            TZipMembers first;
            first.push_back( CZipMember( "a.txt", "hello pack" ) );
            first.push_back( CZipMember( "dir/b.txt", "1111111111" ) );
            REQUIRE_TRUE( WriteZip( bed.Path( "pack.zip" ), first ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            vfs.GetSubArchiveHost().SetSubArchiveRecheckMs( 0 );
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            CORE::CString folder;
            REQUIRE_TRUE( vfs.OpenSubArchive( packPath, "test:s", CORE::CString::Empty, folder ).IsSuccess() );
            CORE::CString text;
            ASSERT_TRUE( ReadVfsFile( packPath + "/a.txt", text ) && "hello pack" == text );
            ASSERT_TRUE( ReadVfsFile( packPath + "/dir/b.txt", text ) && "1111111111" == text );
            CORE::CResourceMetaData before;
            REQUIRE_TRUE( vfs.GetFileMetaData( packPath + "/a.txt", before ) );

            // the pack is replaced on the serving side: the same names and sizes, other bytes
            MT::ThreadDelay( 30 );
            REQUIRE_TRUE( CORE::DeleteFile( bed.Path( "pack.zip" ) ) );
            TZipMembers second;
            second.push_back( CZipMember( "a.txt", "HELLO PACK" ) );
            second.push_back( CZipMember( "dir/b.txt", "2222222222" ) );
            REQUIRE_TRUE( WriteZip( bed.Path( "pack.zip" ), second ) );

            // the serving side serves the new pack on its own
            ASSERT_TRUE( ReadVfsFile( CORE::CString( ServedMount ) + "/pack.zip/a.txt", text ) && "HELLO PACK" == text );

            // the client forgets what it was told; it may be told the change or find it, it is never given the old bytes
            vfs.InvalidateRemoteMetadata();
            vfs.ForgetFileDigests( packPath );
            bool gotNew = false;
            for ( UInt32 attempt=0; attempt<4 && !gotNew; ++attempt )
            {
                text.Clear();
                const bool read = ReadVfsFile( packPath + "/a.txt", text );
                ASSERT_FALSE( read && "hello pack" == text );
                gotNew = read && "HELLO PACK" == text;
                if ( !gotNew )
                {
                    vfs.InvalidateRemoteMetadata();
                    MT::ThreadDelay( 50 );
                }
            }
            ASSERT_TRUE( gotNew );

            // a close and an open of the pack: the new bytes, for each member, and the members have another revision
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "test:s" ).IsSuccess() );
            ASSERT_TRUE( vfs.OpenSubArchive( packPath, "test:s", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( ReadVfsFile( packPath + "/a.txt", text ) && "HELLO PACK" == text );
            ASSERT_TRUE( ReadVfsFile( packPath + "/dir/b.txt", text ) && "2222222222" == text );
            CORE::CResourceMetaData after;
            ASSERT_TRUE( vfs.GetFileMetaData( packPath + "/a.txt", after ) );
            ASSERT_TRUE( after.hasResourceSizeInBytes && before.hasResourceSizeInBytes && after.resourceSizeInBytes == before.resourceSizeInBytes );
            ASSERT_TRUE( after.hasVersion && ( !before.hasVersion || after.version != before.version ) );
            ASSERT_TRUE( vfs.CloseSubArchive( packPath, "test:s" ).IsSuccess() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The name the serving side counts what it opens on demand for the client under */
static CORE::CString
OwnerOfClient( CSubBed& bed )
{
    return "peer:" + CORE::UInt32ToString( bed.share->GetClientPeerId() );
}

/** Hides one archive file from the member when it is asked about as a file, and nothing else */
class CHidingPolicy : public DRN::CIDRNAccessPolicy
{
    public:

    CORE::CString hidden;

    explicit CHidingPolicy( const CORE::CString& hiddenFile ) : DRN::CIDRNAccessPolicy(), hidden( hiddenFile ) {}

    virtual bool MayJoin( const DRN::CDRNPeerLink& /* link */, const CORE::CString& /* sessionName */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool MaySubscribe( UInt32 /* peerId */, const CORE::CString& /* itemName */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool MayWrite( UInt32 /* peerId */, const CORE::CString& /* itemName */, UInt32 /* keyIndex */ ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual bool MayListEntryAs( UInt32 /* peerId */, const DRN::CDRNAuthResult& /* auth */, const CORE::CString& /* providerName */, const CORE::CString& entryName, bool isDirectory ) GUCEF_VIRTUAL_OVERRIDE
    {
        return isDirectory || entryName != hidden;
    }
};

static void
TestOnDemand( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SubArchive: a client reads below packs it never opened, at any depth; the serving side opens them for it without a lease" )
        CSubBed bed( "ondemand" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "pack.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "second.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "third.zip" ) );
            REQUIRE_TRUE( WriteTruncatedCopy( bed.Path( "pack.zip" ), bed.Path( "broken.zip" ), 2000 ) );
            const CORE::CString innerPath = bed.Path( "inner-source.zip" );
            TZipMembers innerMembers;
            innerMembers.push_back( CZipMember( "deep.txt", "deep inside" ) );
            REQUIRE_TRUE( WriteZip( innerPath, innerMembers ) );
            CORE::CDynamicBuffer innerBytes;
            REQUIRE_TRUE( innerBytes.LoadContentFromFile( innerPath ) );
            CORE::DeleteFile( innerPath );
            TZipMembers outerMembers;
            outerMembers.push_back( CZipMember( "inner.zip", innerBytes ) );
            REQUIRE_TRUE( WriteZip( bed.Path( "outer.zip" ), outerMembers ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();
            const CORE::CString packPath = CSubBed::ClientPath( "pack.zip" );
            const CORE::CString rootPath = CORE::CString( "/" ) + ClientMount + "/";

            // the files themselves, and a listing above them, open nothing
            CORE::CString::StringVector before;
            vfs.GetFileList( before, rootPath, true, true, CORE::CString::Empty );
            ASSERT_TRUE( vfs.FileExists( packPath ) );
            ASSERT_FALSE( vfs.DirExists( packPath ) );
            ASSERT_TRUE( 0 == host.GetOpenCount() && 5 == before.size() );

            CORE::CString text;
            ASSERT_TRUE( ReadVfsFile( packPath + "/dir/b.txt", text ) && "member in a directory" == text );
            ASSERT_TRUE( 0 == bed.connection->GetArchiveCallCount() && 0 == bed.ServedLeases() );
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_OPEN == bed.ServedState( "pack.zip" ) && 1 == host.GetOnDemandCount( OwnerOfClient( bed ) ) );

            // a read of a pack the serving side closed meanwhile, from what the client knows already: the open of the resource opens it
            bed.LoseServedPacks();
            ASSERT_TRUE( ReadVfsFile( packPath + "/a.txt", text ) && "hello pack" == text );
            ASSERT_TRUE( 1 == host.GetOnDemandCount( OwnerOfClient( bed ) ) );

            // a listing of the content and the question whether it is a folder
            TStrings names;
            ASSERT_TRUE( ListNames( CORE::CString( "/" ) + ClientMount + "/second.zip/", names ) );
            ASSERT_TRUE( 1 == CountOf( names, "a.txt" ) && 1 == CountOf( names, "dir/" ) );
            ASSERT_TRUE( vfs.DirExists( CSubBed::ClientPath( "third.zip/" ) ) );
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_OPEN == bed.ServedState( "third.zip" ) );

            // inside a pack inside a pack
            ASSERT_TRUE( ReadVfsFile( CSubBed::ClientPath( "outer.zip/inner.zip/deep.txt" ), text ) && "deep inside" == text );
            CORE::CString::StringVector members;
            vfs.GetFileList( members, CSubBed::ClientPath( "outer.zip/inner.zip/" ), false, false, CORE::CString::Empty );
            ASSERT_TRUE( 1 == members.size() && HasName( members, "deep.txt" ) );

            // the recursive listing of the share is what it was
            vfs.InvalidateRemoteMetadata();
            CORE::CString::StringVector after;
            vfs.GetFileList( after, rootPath, true, true, CORE::CString::Empty );
            ASSERT_TRUE( before == after );

            // a damaged pack says so
            ASSERT_FALSE( vfs.FileExists( CSubBed::ClientPath( "broken.zip/a.txt" ) ) );
            VFS::CVfsCallResult last;
            vfs.GetLastResult( last );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_DAMAGED == last.result );
            ASSERT_TRUE( 0 == bed.connection->GetArchiveCallCount() && 0 == bed.ServedLeases() );

            // the member leaves: nothing is counted for it any more
            const CORE::CString owner = OwnerOfClient( bed );
            ASSERT_TRUE( host.GetOnDemandCount( owner ) > 0 );
            bed.share->DropClient();
            for ( UInt32 waited=0; waited<10000 && 0 != host.GetOnDemandCount( owner ); waited+=5 )
            {
                Pump();
                MT::ThreadDelay( 5 );
            }
            ASSERT_TRUE( 0 == host.GetOnDemandCount( owner ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: what the serving side opens on demand for a member counts against the share of the member" )
        CSubBed bed( "ondemandlimit" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( MakePack( bed, "one.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "two.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "three.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();
            host.SetMaxOpenSubArchivesPerOwner( 2 );
            CORE::CString text;
            ASSERT_TRUE( ReadVfsFile( CSubBed::ClientPath( "one.zip/a.txt" ), text ) );
            ASSERT_TRUE( ReadVfsFile( CSubBed::ClientPath( "two.zip/a.txt" ), text ) );
            ASSERT_TRUE( ReadVfsFile( CSubBed::ClientPath( "three.zip/a.txt" ), text ) );
            ASSERT_TRUE( 2 == host.GetOnDemandCount( OwnerOfClient( bed ) ) && 2 == host.GetOpenCount() );

            // a member that holds its share with leases gets no more
            bed.LoseServedPacks();
            vfs.InvalidateRemoteMetadata();
            host.SetMaxOpenSubArchivesPerOwner( 1 );
            CORE::CString folder;
            ASSERT_TRUE( vfs.OpenSubArchive( CSubBed::ClientPath( "one.zip" ), "test:q", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_FALSE( vfs.FileExists( CSubBed::ClientPath( "two.zip/a.txt" ) ) );
            VFS::CVfsCallResult last;
            vfs.GetLastResult( last );
            ASSERT_TRUE( CORE::FILESYSTEMACCESS_ARCHIVE_LIMIT_REACHED == last.result );
            ASSERT_TRUE( CORE::SUBARCHIVESTATE_CAN_OPEN == bed.ServedState( "two.zip" ) );
            ASSERT_TRUE( vfs.CloseSubArchive( CSubBed::ClientPath( "one.zip" ), "test:q" ).IsSuccess() );
            vfs.InvalidateRemoteMetadata();
            ASSERT_TRUE( vfs.FileExists( CSubBed::ClientPath( "two.zip/a.txt" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        bed.Stop();
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetMaxOpenSubArchivesPerOwner( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SubArchive: a member that the share rules or the access policy refuse causes no open" )
        CSubBed bed( "ondemandrefused" );
        CHidingPolicy policy( "public/hidden.zip" );
        try
        {
            bed.MakeRoot();
            REQUIRE_TRUE( CORE::CreateDirs( bed.Path( "public" ) ) && CORE::CreateDirs( bed.Path( "private" ) ) );
            REQUIRE_TRUE( MakePack( bed, "public/p.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "public/hidden.zip" ) );
            REQUIRE_TRUE( MakePack( bed, "private/s.zip" ) );
            CBridgeMountOptions options;
            REQUIRE_TRUE( bed.Start( true, options ) );
            VFS::CVFS& vfs = bed.Vfs();
            VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();

            // the share is narrowed to one folder
            CORE::TFileSystemAccessPtr access = ( GUCEF_NEW VFS::CVfsFileSystemAccess() )->CreateSharedPtr();
            DRN::CIDRNResourceProviderPtr narrowed( GUCEF_NEW DRN::CDRNFileSystemAccessResourceProvider( access, CORE::CString( "/" ) + ServedMount, CORE::CUri( CORE::CString( "vfs://" ) + ServedMount ) ) );
            bed.share->Server().GetResources().UnregisterProvider( CLoopbackShare::ShareName );
            REQUIRE_TRUE( bed.share->Server().GetResources().RegisterProvider( CLoopbackShare::ShareName, narrowed, DRN::CDRNResourceShareRules( "public", DRN::CDRNResourceShareRules::AnyRole ) ) );
            bed.share->Server().GetNode().SetAccessPolicy( &policy );

            CORE::CString text;
            TStrings names;
            ASSERT_FALSE( ReadVfsFile( CSubBed::ClientPath( "private/s.zip/a.txt" ), text ) );
            ASSERT_FALSE( vfs.DirExists( CSubBed::ClientPath( "private/s.zip/" ) ) );
            ASSERT_FALSE( ReadVfsFile( CSubBed::ClientPath( "public/hidden.zip/a.txt" ), text ) );
            ASSERT_FALSE( vfs.DirExists( CSubBed::ClientPath( "public/hidden.zip/" ) ) );
            CORE::CString folder;
            ASSERT_FALSE( vfs.OpenSubArchive( CSubBed::ClientPath( "private/s.zip" ), "test:x", CORE::CString::Empty, folder ).IsSuccess() );
            ASSERT_TRUE( 0 == host.GetOpenCount() );

            // what is shared reads
            ASSERT_TRUE( ReadVfsFile( CSubBed::ClientPath( "public/p.zip/a.txt" ), text ) && "hello pack" == text );
            ASSERT_TRUE( 1 == host.GetOpenCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != bed.share )
            bed.share->Server().GetNode().SetAccessPolicy( GUCEF_NULL );
        bed.Stop();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDrnBridgeSubArchiveTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "DrnBridge: sub archives" );

    if ( !LoadZipPlugin() )
    {
        GUCEF_TESTFW_TESTCASE( "SubArchive: the zip plugin is available to make packs" )
            ERRORHERE;
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    TestOpenAndTwin();
    TestRefusals();
    TestSelfHealing();
    TestUnloadAndThreads();
    TestNested();
    TestOnDemand();
}

/*-------------------------------------------------------------------------*/
