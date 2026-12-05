/*
 *  gucefGUPPACK_TestApp: tests of the guppack library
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#ifndef md5_INCLUDED
#include "md5.h"
#define md5_INCLUDED
#endif /* md5_INCLUDED ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPackLibApi.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUPPACK;

/*-------------------------------------------------------------------------*/

/** text that compresses well and differs per salt */
static CORE::CDynamicBuffer
MakeText( UInt32 size, UInt32 salt )
{
    CORE::CDynamicBuffer buffer;
    UInt32 line = 0;
    while ( buffer.GetDataSize() < size )
    {
        const CORE::CString text = "line " + CORE::UInt32ToString( line ) + " of the guppack library test text, salt " + CORE::UInt32ToString( salt ) + "\n";
        buffer.Append( text.C_String(), text.Length() );
        ++line;
    }
    buffer.SetDataSize( size );
    return buffer;
}

/*-------------------------------------------------------------------------*/

static bool
ReadFileBytes( const CORE::CString& path, CORE::CDynamicBuffer& bytes )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() )
        return false;
    bytes.Clear();
    return bytes.Append( file ) == file.GetSize();
}

/*-------------------------------------------------------------------------*/

static bool
WriteFileBytes( const CORE::CString& path, const CORE::CDynamicBuffer& bytes )
{
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return bytes.GetDataSize() == file.Write( bytes.GetConstBufferPtr(), 1, bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

static UInt32
Crc32( const void* data, UInt32 size )
{
    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt32 crc = 0xFFFFFFFFu;
    for ( UInt32 i = 0; i < size; ++i )
    {
        crc ^= bytes[ i ];
        for ( int bit = 0; bit < 8; ++bit )
            crc = ( crc & 1 ) ? ( crc >> 1 ) ^ 0xEDB88320u : ( crc >> 1 );
    }
    return crc ^ 0xFFFFFFFFu;
}

static UInt32 GetU32( const CORE::CDynamicBuffer& b, UInt32 at ) { const UInt8* p = static_cast< const UInt8* >( b.GetConstBufferPtr() ) + at; return (UInt32) p[0] | ( (UInt32) p[1] << 8 ) | ( (UInt32) p[2] << 16 ) | ( (UInt32) p[3] << 24 ); }
static void PutU32( CORE::CDynamicBuffer& b, UInt32 at, UInt32 v ) { UInt8* p = static_cast< UInt8* >( b.GetBufferPtr() ) + at; p[0] = (UInt8) v; p[1] = (UInt8) ( v >> 8 ); p[2] = (UInt8) ( v >> 16 ); p[3] = (UInt8) ( v >> 24 ); }

/** the header CRC after a change of the header, as the specification defines it */
static void
FixHeaderCrc( CORE::CDynamicBuffer& pack )
{
    UInt32 headerSize = GetU32( pack, 12 );
    if ( headerSize < 160 || headerSize > pack.GetDataSize() )
        headerSize = 160;
    PutU32( pack, 20, 0 );
    PutU32( pack, 20, Crc32( pack.GetConstBufferPtr(), headerSize ) );
}

/*-------------------------------------------------------------------------*/

/** builds a pack of a few entries into a file; the entries are the ones that the tests of this file know */
static bool
BuildSmallPack( const CORE::CString& path, const CGupPackBuilderSettings& packSettings )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, packSettings );
    CGupPackEntrySettings none;
    none.SetScope( GUPPACK_SCOPE_NONE );
    CGupPackEntrySettings block;
    block.SetScope( GUPPACK_SCOPE_BLOCK );
    CGupPackEntrySettings stream;
    stream.SetScope( GUPPACK_SCOPE_STREAM );
    CGupPackEntrySettings timed = block;
    timed.SetModificationTimeMs( 1700000123456ull );
    const CORE::CDynamicBuffer a = MakeText( 500, 1 ), b = MakeText( 90000, 2 ), c = MakeText( 20000, 3 ), d = MakeText( 700, 4 );
    return builder.AddEntry( "readme.txt", a.GetConstBufferPtr(), a.GetDataSize(), none ) &&
           builder.AddEntry( "data/big.txt", b.GetConstBufferPtr(), b.GetDataSize(), timed ) &&
           builder.AddEntry( "data/sub/stream.txt", c.GetConstBufferPtr(), c.GetDataSize(), stream ) &&
           builder.AddEntry( "/data/sub/deep/last.txt", d.GetConstBufferPtr(), d.GetDataSize(), none ) &&
           builder.AddDirectory( "empty/leaf" ) &&
           builder.Finish();
}

/*-------------------------------------------------------------------------*/

/** a file access that counts what the library asks of it and passes the calls on to the native one */
class CCountingFileAccess : public IGupPackFileAccess
{
    public:

    CCountingFileAccess( void ) : m_inner( CGupPackNativeFileAccess::Make() ), m_lock(), m_reads(), m_creates( 0 ), m_exists( 0 ) {}

    virtual CORE::IOAccessPtr OpenForRead( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        m_reads.push_back( path );
        return m_inner->OpenForRead( path );
    }

    virtual CORE::IOAccessPtr Create( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        ++m_creates;
        return m_inner->Create( path );
    }

    virtual bool FileExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        ++m_exists;
        return m_inner->FileExists( path );
    }

    UInt32 ReadCount( void ) const { MT::CScopeMutex lock( m_lock ); return (UInt32) m_reads.size(); }
    UInt32 CreateCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_creates; }
    bool WasRead( const CORE::CString& path ) const
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i = 0; i < m_reads.size(); ++i )
            if ( m_reads[ i ] == path )
                return true;
        return false;
    }

    private:

    TGupPackFileAccessPtr m_inner;
    mutable MT::CMutex m_lock;
    GUCEF::vector< CORE::CString > m_reads;
    UInt32 m_creates;
    UInt32 m_exists;
};

/*-------------------------------------------------------------------------*/

static bool
LoadPlugin( const CORE::CString& pluginName )
{
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        return true;
    return pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackLibApiTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack library API TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackLibApi" );

    const bool zlibPluginLoaded = LoadPlugin( "codecspluginZLIB" );

    CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefGUPPACK_TestApp_Api" );
    CORE::CreateDirs( dir );
    const CORE::CString smallPath = CORE::CombinePath( dir, "small.guppack" );

    GUCEF_TESTFW_TESTCASE( "Test: The native file access creates files, opens plain files, and refuses directories and files that are not there" )
        try
        {
            TGupPackFileAccessPtr access = CGupPackNativeFileAccess::Make();
            ASSERT_FALSE( access.IsNULL() );
            const CORE::CString path = CORE::CombinePath( dir, "native.bin" );
            ASSERT_FALSE( access->FileExists( path ) );
            ASSERT_TRUE( access->OpenForRead( path ).IsNULL() );

            CORE::IOAccessPtr created = access->Create( path );
            ASSERT_FALSE( created.IsNULL() );
            const char text[] = "guppack";
            ASSERT_TRUE( 7 == created->Write( text, 1, 7 ) );
            created.Unlink();
            ASSERT_TRUE( access->FileExists( path ) );

            CORE::IOAccessPtr opened = access->OpenForRead( path );
            ASSERT_FALSE( opened.IsNULL() );
            ASSERT_TRUE( 7 == opened->GetSize() );
            char back[ 8 ];
            ASSERT_TRUE( 7 == opened->Read( back, 1, 7 ) );
            ASSERT_TRUE( 0 == memcmp( back, text, 7 ) );
            opened.Unlink();

            // creating again empties the file
            created = access->Create( path );
            ASSERT_FALSE( created.IsNULL() );
            created.Unlink();
            opened = access->OpenForRead( path );
            ASSERT_FALSE( opened.IsNULL() );
            ASSERT_TRUE( 0 == opened->GetSize() );
            opened.Unlink();

            // a directory is not a plain file
            const CORE::CString subDir = CORE::CombinePath( dir, "native_dir" );
            CORE::CreateDirs( subDir );
            ASSERT_FALSE( access->FileExists( subDir ) );
            ASSERT_TRUE( access->OpenForRead( subDir ).IsNULL() );
            CORE::DeleteFile( path );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The native file access moves, removes and replaces files and directories for the updater, and finds a file of the working directory by a bare name" )
        try
        {
            TGupPackFileAccessPtr access = CGupPackNativeFileAccess::Make();
            const CORE::CString from = CORE::CombinePath( dir, "move_from.bin" );
            const CORE::CString to = CORE::CombinePath( dir, "move/deeper/move_to.bin" );
            CORE::DeleteDir( CORE::CombinePath( dir, "move" ), true );
            ASSERT_TRUE( access->WriteAtomically( from, "first", 5 ) );
            ASSERT_TRUE( access->FileExists( from ) );

            // a move makes the directories of the new path and replaces a file that is there
            ASSERT_TRUE( access->Rename( from, to ) );
            ASSERT_FALSE( access->FileExists( from ) );
            ASSERT_TRUE( access->FileExists( to ) );
            ASSERT_TRUE( access->WriteAtomically( from, "second", 6 ) );
            ASSERT_TRUE( access->Rename( from, to ) );
            CORE::IOAccessPtr moved = access->OpenForRead( to );
            ASSERT_FALSE( moved.IsNULL() );
            ASSERT_TRUE( moved->GetSize() == 6 );
            moved.Unlink();
            ASSERT_FALSE( access->Rename( from, to ) );                     // nothing to move
            ASSERT_FALSE( access->Rename( CORE::CombinePath( dir, "move" ), CORE::CombinePath( dir, "moved" ) ) );     // not a plain file

            // directories
            ASSERT_TRUE( access->DirectoryExists( CORE::CombinePath( dir, "move/deeper" ) ) );
            ASSERT_FALSE( access->DirectoryExists( to ) );
            ASSERT_TRUE( access->MakeDirectory( CORE::CombinePath( dir, "made/a/b" ) ) && access->DirectoryExists( CORE::CombinePath( dir, "made/a/b" ) ) );
            ASSERT_TRUE( access->DeleteDirectory( CORE::CombinePath( dir, "made/a/b" ), false ) );
            ASSERT_FALSE( access->DirectoryExists( CORE::CombinePath( dir, "made/a/b" ) ) );
            ASSERT_FALSE( access->DeleteDirectory( CORE::CombinePath( dir, "move/deeper" ), false ) );              // it holds a file: not removed
            ASSERT_TRUE( access->FileExists( to ) );
            ASSERT_TRUE( access->DeleteDirectory( CORE::CombinePath( dir, "move" ), true ) );
            ASSERT_FALSE( access->DirectoryExists( CORE::CombinePath( dir, "move" ) ) );
            ASSERT_TRUE( access->DeleteDirectory( CORE::CombinePath( dir, "made" ), true ) );
            ASSERT_TRUE( access->DeleteDirectory( CORE::CombinePath( dir, "never_there" ), true ) );                 // gone is gone

            // a file is removed, also one that is not there, and a directory is not a file
            ASSERT_TRUE( access->WriteAtomically( from, "x", 1 ) );
            ASSERT_TRUE( access->Delete( from ) && !access->FileExists( from ) );
            ASSERT_TRUE( access->Delete( from ) );
            ASSERT_FALSE( access->Delete( dir ) );

            // a name without a directory is a file of the working directory
            const CORE::CString bare = "guppack_bare_name_test.bin";
            ASSERT_TRUE( access->WriteAtomically( bare, "bare", 4 ) );
            ASSERT_TRUE( access->FileExists( bare ) );
            CORE::IOAccessPtr opened = access->OpenForRead( bare );
            ASSERT_FALSE( opened.IsNULL() );
            ASSERT_TRUE( opened->GetSize() == 4 );
            opened.Unlink();
            ASSERT_TRUE( access->Delete( bare ) && !access->FileExists( bare ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The names of the volumes of a split pack are the same for the sink that creates them and the opener that reads them" )
        try
        {
            CGupPackFileVolumeSink sink( CORE::CombinePath( dir, "named.guppack" ) );
            CGupPackFileVolumeOpener opener( CORE::CombinePath( dir, "named.guppack" ) );
            for ( UInt32 v = 0; v < 1500; v += 7 )
                ASSERT_TRUE( sink.GetVolumePath( v ) == opener.GetVolumePath( v ) );
            ASSERT_TRUE( CORE::ExtractFilename( sink.GetVolumePath( 0 ) ) == "named.000.gupvol" );
            ASSERT_TRUE( CORE::ExtractFilename( sink.GetVolumePath( 1234 ) ) == "named.1234.gupvol" );

            CORE::IOAccessPtr volume = sink.CreateVolume( 3 );
            ASSERT_FALSE( volume.IsNULL() );
            ASSERT_TRUE( 4 == volume->Write( "abcd", 1, 4 ) );
            volume.Unlink();
            CORE::IOAccessPtr opened = opener.OpenVolume( 3 );
            ASSERT_FALSE( opened.IsNULL() );
            ASSERT_TRUE( 4 == opened->GetSize() );
            opened.Unlink();
            ASSERT_TRUE( opener.OpenVolume( 4 ).IsNULL() );
            CORE::DeleteFile( sink.GetVolumePath( 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The loader reaches every file of a split pack through the file access that it was given" )
        try
        {
            ASSERT_TRUE( zlibPluginLoaded );
            const CORE::CString splitPath = CORE::CombinePath( dir, "counted.guppack" );
            TGupPackFileAccessPtr counting( GUCEF_NEW CCountingFileAccess() );
            CCountingFileAccess& counter = static_cast< CCountingFileAccess& >( *counting );

            // the builder writes the volumes through the sink, which creates them through the file access
            {
                CGupPackFileVolumeSink sink( splitPath, counting );
                CGupPackBuilderSettings settings;
                settings.SetVolumeSink( &sink );
                settings.SetMaxVolumeSize( 30000 );
                CORE::IOAccessPtr output = counting->Create( splitPath );
                ASSERT_FALSE( output.IsNULL() );
                CGupPackBuilder builder( *output, settings );
                const CORE::CDynamicBuffer big = MakeText( 100000, 7 );
                CGupPackEntrySettings entry;
                entry.SetScope( GUPPACK_SCOPE_NONE );
                ASSERT_TRUE( builder.AddEntry( "big.txt", big.GetConstBufferPtr(), big.GetDataSize(), entry ) );
                ASSERT_TRUE( builder.Finish() );
                ASSERT_TRUE( counter.CreateCount() >= 3 );              // the index file and at least two volumes
            }

            CGupPackLoader loader( counting );
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( splitPath, CORE::CString::StringVector(), set ) );
            ASSERT_TRUE( 1 == set.GetPackCount() );
            ASSERT_TRUE( counter.WasRead( splitPath ) );

            // the volumes are opened when their blocks are needed, and through the same access
            UInt32 id = 0;
            ASSERT_TRUE( set.ResolveFile( "big.txt", id ) );
            UInt32 local = 0;
            TGupPackReaderPtr reader = set.GetReaderOf( id, local );
            CGupPackEntryIOAccess stream( reader, local );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( content.Append( stream ) == 100000 );
            ASSERT_TRUE( content == MakeText( 100000, 7 ) );
            ASSERT_TRUE( counter.WasRead( CORE::CombinePath( dir, "counted.000.gupvol" ) ) );
            ASSERT_TRUE( counter.WasRead( CORE::CombinePath( dir, "counted.001.gupvol" ) ) );

            // patch packs are named as files next to the base and reached through it too: one that is not there is refused
            CORE::CString::StringVector patches;
            patches.push_back( "counted_patch.guppack" );
            const UInt32 before = counter.ReadCount();
            ASSERT_FALSE( loader.LoadSet( splitPath, patches, set ) );
            ASSERT_TRUE( 0 == set.GetPackCount() );
            ASSERT_TRUE( counter.WasRead( CORE::CombinePath( dir, "counted_patch.guppack" ) ) );
            ASSERT_TRUE( counter.ReadCount() > before );
            ASSERT_FALSE( loader.GetErrorMessage().IsNULLOrEmpty() );

            // names that are paths are refused before anything is opened
            const UInt32 beforePaths = counter.ReadCount();
            const char* const badNames[] = { "../x.guppack", "sub/x.guppack", "sub\\x.guppack", "c:x.guppack", "..", ".", GUCEF_NULL };
            for ( int i = 0; badNames[ i ] != GUCEF_NULL; ++i )
            {
                CORE::CString::StringVector names;
                names.push_back( badNames[ i ] );
                // the base is read again for every try, the patch pack never
                ASSERT_FALSE( loader.LoadSet( splitPath, names, set ) );
            }
            ASSERT_TRUE( counter.ReadCount() - beforePaths == 6 );      // the base file, once per try

            for ( UInt32 v = 0; v < 8; ++v )
                CORE::DeleteFile( CGupPackFileVolumeOpener( splitPath ).GetVolumePath( v ) );
            CORE::DeleteFile( splitPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The loader gives the options of its consumer to the readers that it makes, and says why a pack is not loaded" )
        try
        {
            ASSERT_TRUE( BuildSmallPack( smallPath, CGupPackBuilderSettings() ) );

            CGupPackLoader loader;
            TGupPackReaderPtr plain = loader.LoadReaderFromFile( smallPath );
            ASSERT_FALSE( plain.IsNULL() );
            ASSERT_FALSE( plain->GetVerifyBlocks() );
            ASSERT_TRUE( plain->GetIndex().GetEntryCount() >= 4 );

            loader.SetVerifyBlocks( true );
            loader.SetBlockCacheBytes( 0 );
            TGupPackReaderPtr verifying = loader.LoadReaderFromFile( smallPath );
            ASSERT_FALSE( verifying.IsNULL() );
            ASSERT_TRUE( verifying->GetVerifyBlocks() );

            // through an access that the caller made, without a file at all
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ReadFileBytes( smallPath, bytes ) );
            CORE::IOAccessPtr memory( GUCEF_NEW CORE::CDynamicBufferAccess( bytes ) );
            CGupPackLoader memoryLoader;
            ASSERT_FALSE( memoryLoader.LoadReader( memory ).IsNULL() );

            // a pack that is not there, one that is not a pack, and a missing access say why
            ASSERT_TRUE( loader.LoadReaderFromFile( CORE::CombinePath( dir, "nothing.guppack" ) ).IsNULL() );
            ASSERT_FALSE( loader.GetErrorMessage().IsNULLOrEmpty() );
            CORE::CDynamicBuffer garbage;
            for ( UInt32 i = 0; i < 5000; ++i )
            {
                const UInt8 byte = (UInt8) ( i * 31 );
                garbage.Append( &byte, 1 );
            }
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "garbage.guppack" ), garbage ) );
            ASSERT_TRUE( loader.LoadReaderFromFile( CORE::CombinePath( dir, "garbage.guppack" ) ).IsNULL() );
            ASSERT_FALSE( loader.GetErrorMessage().IsNULLOrEmpty() );
            ASSERT_TRUE( loader.LoadReader( CORE::IOAccessPtr() ).IsNULL() );
            ASSERT_FALSE( loader.GetErrorMessage().IsNULLOrEmpty() );
            CORE::DeleteFile( CORE::CombinePath( dir, "garbage.guppack" ) );

            // a set of one pack, and the base replaced when the loader loads a base again
            CGupPackSet set;
            CORE::IOAccessPtr file = loader.GetFileAccess()->OpenForRead( smallPath );
            ASSERT_FALSE( file.IsNULL() );
            ASSERT_TRUE( loader.LoadBase( file, TGupPackVolumeOpenerPtr(), set ) );
            ASSERT_TRUE( 1 == set.GetPackCount() );
            file = loader.GetFileAccess()->OpenForRead( smallPath );
            ASSERT_TRUE( loader.LoadBase( file, TGupPackVolumeOpenerPtr(), set ) );
            ASSERT_TRUE( 1 == set.GetPackCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A set resolves the paths of its files as a consumer writes them, and never a directory or a missing file" )
        try
        {
            CGupPackLoader loader;
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( smallPath, CORE::CString::StringVector(), set ) );
            UInt32 id = 0;
            ASSERT_TRUE( set.ResolveFile( "readme.txt", id ) );
            ASSERT_TRUE( 500 == set.GetEntry( id ).size );
            ASSERT_TRUE( set.ResolveFile( "/readme.txt", id ) );
            ASSERT_TRUE( set.ResolveFile( "data\\sub\\deep\\last.txt", id ) );
            ASSERT_TRUE( set.ResolveFile( "/data/sub/deep/last.txt", id ) );
            ASSERT_TRUE( 700 == set.GetEntry( id ).size );
            ASSERT_FALSE( set.ResolveFile( "data", id ) );                   // a directory
            ASSERT_FALSE( set.ResolveFile( "empty/leaf", id ) );             // an empty directory entry
            ASSERT_FALSE( set.ResolveFile( "README.TXT", id ) );             // names are case sensitive
            ASSERT_FALSE( set.ResolveFile( "../readme.txt", id ) );          // not a canonical path
            ASSERT_FALSE( set.ResolveFile( "missing.txt", id ) );
            ASSERT_FALSE( set.ResolveFile( "", id ) );

            // an empty set resolves nothing
            CGupPackSet empty;
            ASSERT_FALSE( empty.ResolveFile( "readme.txt", id ) );

            // the modification time that the builder stored, in milliseconds since the Unix epoch
            ASSERT_TRUE( set.ResolveFile( "data/big.txt", id ) );
            UInt64 time = 0;
            ASSERT_TRUE( set.GetIndexOf( id ).GetEntryModificationTimeMs( set.GetEntry( id ), time ) );
            ASSERT_TRUE( 1700000123456ull == time );
            ASSERT_TRUE( set.ResolveFile( "readme.txt", id ) );
            ASSERT_FALSE( set.GetIndexOf( id ).GetEntryModificationTimeMs( set.GetEntry( id ), time ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The directory tree of a set holds the directories on the way to the entries, the empty directories and the files, in the order of the set" )
        try
        {
            CGupPackLoader loader;
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( smallPath, CORE::CString::StringVector(), set ) );
            CGupPackDirectoryTree tree;
            ASSERT_FALSE( tree.DirectoryExists( "" ) );                      // nothing built yet
            ASSERT_TRUE( GUCEF_NULL == tree.GetChildren( "" ) );
            tree.Build( set );

            ASSERT_TRUE( tree.DirectoryExists( "" ) );
            ASSERT_TRUE( tree.DirectoryExists( "data" ) );
            ASSERT_TRUE( tree.DirectoryExists( "/data/" ) );                 // leading and trailing separators do not matter
            ASSERT_TRUE( tree.DirectoryExists( "data\\sub" ) );
            ASSERT_TRUE( tree.DirectoryExists( "data/sub/deep" ) );
            ASSERT_TRUE( tree.DirectoryExists( "empty" ) );
            ASSERT_TRUE( tree.DirectoryExists( "empty/leaf" ) );
            ASSERT_FALSE( tree.DirectoryExists( "readme.txt" ) );            // a file is not a directory
            ASSERT_FALSE( tree.DirectoryExists( "data/nothing" ) );

            const CGupPackDirectoryTree::TChildVector* root = tree.GetChildren( "" );
            ASSERT_TRUE( GUCEF_NULL != root );
            UInt32 dirs = 0, files = 0;
            for ( CGupPackDirectoryTree::TChildVector::const_iterator c = root->begin(); c != root->end(); ++c )
            {
                if ( (*c).IsDirectory() )
                {
                    ++dirs;
                    ASSERT_TRUE( 0 == (*c).GetEntryId() );
                    ASSERT_TRUE( (*c).GetName() == "data" || (*c).GetName() == "empty" );
                }
                else
                {
                    ++files;
                    ASSERT_TRUE( (*c).GetName() == "readme.txt" );
                    UInt32 id = 0;
                    ASSERT_TRUE( set.ResolveFile( "readme.txt", id ) );
                    ASSERT_TRUE( id == (*c).GetEntryId() );
                }
            }
            ASSERT_TRUE( 2 == dirs && 1 == files );

            const CGupPackDirectoryTree::TChildVector* data = tree.GetChildren( "data" );
            ASSERT_TRUE( GUCEF_NULL != data && 2 == data->size() );          // big.txt and sub
            ASSERT_TRUE( GUCEF_NULL == tree.GetChildren( "data/nothing" ) );
            const CGupPackDirectoryTree::TChildVector* leaf = tree.GetChildren( "empty/leaf" );
            ASSERT_TRUE( GUCEF_NULL != leaf && leaf->empty() );

            ASSERT_TRUE( CGupPackDirectoryTree::NormalizeDirectoryPath( "\\a\\b//" ) == "a/b" );
            ASSERT_TRUE( CGupPackDirectoryTree::NormalizeDirectoryPath( "/" ).IsNULLOrEmpty() );

            tree.Clear();
            ASSERT_FALSE( tree.DirectoryExists( "data" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The SHA-256 and the MD5 of the content of an entry are those of the bytes that were put in" )
        try
        {
            CGupPackLoader loader;
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( smallPath, CORE::CString::StringVector(), set ) );
            const CORE::CDynamicBuffer expectedBytes = MakeText( 90000, 2 );        // data/big.txt, stored in blocks that are compressed
            UInt32 id = 0, local = 0;
            ASSERT_TRUE( set.ResolveFile( "data/big.txt", id ) );
            TGupPackReaderPtr reader = set.GetReaderOf( id, local );

            UInt8 sha[ 32 ], expectedSha[ 32 ];
            ASSERT_TRUE( CGupPackEntryDigest::Sha256( reader, local, sha ) );
            CORE::CSha256::Hash( expectedBytes.GetConstBufferPtr(), expectedBytes.GetDataSize(), expectedSha );
            ASSERT_TRUE( 0 == memcmp( sha, expectedSha, 32 ) );

            UInt8 md5[ 16 ], expectedMd5[ 16 ];
            ASSERT_TRUE( CGupPackEntryDigest::Md5( reader, local, md5 ) );
            md5_state_t state;
            md5_init( &state );
            md5_append( &state, static_cast< const md5_byte_t* >( expectedBytes.GetConstBufferPtr() ), (int) expectedBytes.GetDataSize() );
            md5_finish( &state, expectedMd5 );
            ASSERT_TRUE( 0 == memcmp( md5, expectedMd5, 16 ) );

            // the entry that is compressed as a stream gives the digest of the plain bytes too
            ASSERT_TRUE( set.ResolveFile( "data/sub/stream.txt", id ) );
            reader = set.GetReaderOf( id, local );
            const CORE::CDynamicBuffer streamBytes = MakeText( 20000, 3 );
            ASSERT_TRUE( CGupPackEntryDigest::Sha256( reader, local, sha ) );
            CORE::CSha256::Hash( streamBytes.GetConstBufferPtr(), streamBytes.GetDataSize(), expectedSha );
            ASSERT_TRUE( 0 == memcmp( sha, expectedSha, 32 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Damaged packs loaded from files never crash the library and what reads is what was written" )
        try
        {
            CORE::CDynamicBuffer good;
            ASSERT_TRUE( ReadFileBytes( smallPath, good ) );
            const CORE::CString damagedPath = CORE::CombinePath( dir, "damaged.guppack" );

            // the entries that were written, by name
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "readme.txt" ); data.push_back( MakeText( 500, 1 ) );
            names.push_back( "data/big.txt" ); data.push_back( MakeText( 90000, 2 ) );
            names.push_back( "data/sub/stream.txt" ); data.push_back( MakeText( 20000, 3 ) );
            names.push_back( "data/sub/deep/last.txt" ); data.push_back( MakeText( 700, 4 ) );

            UInt32 x = 0x7654321u;
            UInt32 loaded = 0, readsFine = 0, wrong = 0;
            const UInt32 rounds = 400;
            for ( UInt32 round = 0; round < rounds; ++round )
            {
                CORE::CDynamicBuffer bad( good );
                UInt8* bytes = static_cast< UInt8* >( bad.GetBufferPtr() );
                x = x * 1664525u + 1013904223u;
                const UInt32 kind = ( x >> 24 ) % 10;
                if ( kind == 0 )
                {
                    x = x * 1664525u + 1013904223u;
                    bad.SetDataSize( ( x >> 8 ) % bad.GetDataSize() );
                }
                else
                {
                    const UInt32 changes = 1 + ( ( x >> 16 ) % 6 );
                    for ( UInt32 c = 0; c < changes; ++c )
                    {
                        x = x * 1664525u + 1013904223u;
                        UInt32 position;
                        if ( kind < 4 )
                            position = ( x >> 8 ) % 256;
                        else if ( kind < 8 )
                            position = bad.GetDataSize() - 1 - ( ( x >> 8 ) % ( bad.GetDataSize() / 4 ) );
                        else
                            position = ( x >> 8 ) % bad.GetDataSize();
                        x = x * 1664525u + 1013904223u;
                        bytes[ position ] = ( kind & 1 ) ? (UInt8) ( x >> 16 ) : (UInt8) ( bytes[ position ] ^ ( 1u << ( ( x >> 20 ) % 8 ) ) );
                    }
                    if ( kind == 2 || kind == 3 )
                        FixHeaderCrc( bad );
                }

                ASSERT_TRUE( WriteFileBytes( damagedPath, bad ) );
                CGupPackLoader loader;
                loader.SetVerifyBlocks( ( round % 2 ) == 0 );
                CGupPackSet set;
                if ( !loader.LoadSet( damagedPath, CORE::CString::StringVector(), set ) )
                    continue;
                ++loaded;
                CGupPackDirectoryTree tree;
                tree.Build( set );
                for ( size_t i = 0; i < names.size(); ++i )
                {
                    UInt32 id = 0, local = 0;
                    if ( !set.ResolveFile( names[ i ], id ) )
                        continue;
                    TGupPackReaderPtr reader = set.GetReaderOf( id, local );
                    CGupPackEntryIOAccess stream( reader, local );
                    CORE::CDynamicBuffer content;
                    content.Append( stream );
                    // with verification on, a read that gives all of the bytes gives the right ones
                    if ( ( round % 2 ) == 0 && content.GetDataSize() == data[ i ].GetDataSize() && stream.Eof() )
                    {
                        ++readsFine;
                        if ( !( content == data[ i ] ) )
                            ++wrong;
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Damaged pack rounds of the library: " + CORE::UInt32ToString( rounds ) + ", loaded: " + CORE::UInt32ToString( loaded ) +
                                              ", verified reads: " + CORE::UInt32ToString( readsFine ) + ", of which wrong: " + CORE::UInt32ToString( wrong ) );
            ASSERT_TRUE( 0 == wrong );

            // the library is still fine afterwards
            CGupPackLoader loader;
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( smallPath, CORE::CString::StringVector(), set ) );
            CORE::DeleteFile( damagedPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The workers are made on demand, stopped on their own, and the policies of the application stay until the global of the library ends" )
        try
        {
            ASSERT_TRUE( CGupPackWorkers::Instance().GetWorkerCount() > 0 );
            CGupPackWorkers* first = &CGupPackWorkers::Instance();
            ASSERT_TRUE( first == &CGupPackWorkers::Instance() );
            ASSERT_TRUE( &CGupPackGlobal::Instance().GetWorkers() == first );
            ASSERT_TRUE( &CGupPackGlobal::Instance().GetPolicyRegistry() == &CGupPackPolicyRegistry::Instance() );

            CGupPackTrustPolicy policy;
            policy.SetRequiredProfile( 1 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpglobal", policy );
            CGupPackTrustPolicy found;
            ASSERT_TRUE( CGupPackPolicyRegistry::Instance().FindPolicy( "/gpglobal/x", found ) );

            // stopping the workers leaves the policies, and the next use makes workers again
            CGupPackWorkers::Deinstance();
            ASSERT_TRUE( CGupPackPolicyRegistry::Instance().FindPolicy( "/gpglobal/x", found ) );
            ASSERT_TRUE( CGupPackWorkers::Instance().GetWorkerCount() > 0 );

            // a pack is still built on the new workers
            CGupPackBuilderSettings settings;
            settings.SetUseWorkers( true );
            ASSERT_TRUE( BuildSmallPack( CORE::CombinePath( dir, "after_restart.guppack" ), settings ) );
            CORE::DeleteFile( CORE::CombinePath( dir, "after_restart.guppack" ) );

            // ending the global ends the workers and drops the policies; the library makes them again when it is used
            CGupPackGlobal::Deinstance();
            ASSERT_FALSE( CGupPackPolicyRegistry::Instance().FindPolicy( "/gpglobal/x", found ) );
            ASSERT_TRUE( CGupPackWorkers::Instance().GetWorkerCount() > 0 );
            ASSERT_TRUE( BuildSmallPack( CORE::CombinePath( dir, "after_restart.guppack" ), settings ) );
            CORE::DeleteFile( CORE::CombinePath( dir, "after_restart.guppack" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteFile( smallPath );
}

/*-------------------------------------------------------------------------*/
