/*
 *  vfspluginCFB_TestApp: tests of the compound file VFS plugin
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

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_CILOGGER_H
#include "CILogger.h"
#define GUCEF_CORE_CILOGGER_H
#endif /* GUCEF_CORE_CILOGGER_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCfbWriter.h"
#include "TestCfb.h"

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

/*-------------------------------------------------------------------------*/

/** binary content of a given size with a recognizable seed so contents of different streams differ */
static CORE::CDynamicBuffer
MakeBinaryContent( UInt32 size, UInt8 seed )
{
    CORE::CDynamicBuffer content;
    content.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    for ( UInt32 i=0; i<size; ++i )
    {
        UInt8 value = (UInt8) ( seed + i * 7 + ( i >> 8 ) + ( i >> 13 ) * 3 );
        content.Append( &value, 1 );
    }
    return content;
}

/*-------------------------------------------------------------------------*/

static bool
ReadAll( VFS::CVFS& vfs, const CORE::CString& path, CORE::CDynamicBuffer& content )
{
    VFS::TBasicVfsResourcePtr file = vfs.GetFile( path, "rb", false );
    if ( file.IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( access.IsNULL() )
        return false;
    content.Clear();
    return content.Append( *access ) == access->GetSize();
}

/*-------------------------------------------------------------------------*/

static bool
ReadEquals( VFS::CVFS& vfs, const CORE::CString& path, const CORE::CDynamicBuffer& expected )
{
    CORE::CDynamicBuffer content;
    return ReadAll( vfs, path, content ) && content == expected;
}

/*-------------------------------------------------------------------------*/

static bool
HasName( const VFS::CVFS::TStringVector& list, const CORE::CString& name )
{
    for ( VFS::CVFS::TStringVector::const_iterator i = list.begin(); i != list.end(); ++i )
        if ( (*i) == name )
            return true;
    return false;
}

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

/*-------------------------------------------------------------------------*/

/** Keeps the last message of the plugin about a container that could not be loaded */
class CLoadErrorCapture : public CORE::CILogger
{
    public:

    CLoadErrorCapture( void ) : CORE::CILogger(), m_last(), m_lock()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
    }

    virtual ~CLoadErrorCapture()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    void Reset( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        m_last.Clear();
    }

    CORE::CString GetLast( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        return m_last;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( logMessage.HasSubstr( "CfbArchive: Failed to load compound file" ) < 0 )
            return;
        MT::CScopeMutex lock( m_lock );
        m_last = logMessage;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    CORE::CString m_last;
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

static bool
WriteImage( const CORE::CString& path, CORE::CDynamicBuffer& image )
{
    CORE::CFileAccess output( path, "wb" );
    return output.IsValid() && image.GetDataSize() == output.Write( image.GetConstBufferPtr(), 1, image.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

static const char* const MountDirName = "cfbtemp";
static const UInt32 EndOfChainSector = 0xFFFFFFFE;

/** writes the image to the work folder and mounts it under its name as a compound file */
static bool
MountImage( VFS::CVFS& vfs, const CORE::CString& dir, const CORE::CString& name, CORE::CDynamicBuffer& image )
{
    if ( !WriteImage( CORE::CombinePath( dir, name + ".bin" ), image ) )
        return false;
    return vfs.MountArchive( name, CORE::CString( MountDirName ) + "/" + name + ".bin", "cfb", name, false, false );
}

/*-------------------------------------------------------------------------*/

static void
PatchLE32( CORE::CDynamicBuffer& image, UInt64 offset, UInt32 value )
{
    UInt8* p = static_cast< UInt8* >( image.GetBufferPtr( (UInt32) offset ) );
    p[ 0 ] = (UInt8) ( value & 0xFF );
    p[ 1 ] = (UInt8) ( ( value >> 8 ) & 0xFF );
    p[ 2 ] = (UInt8) ( ( value >> 16 ) & 0xFF );
    p[ 3 ] = (UInt8) ( ( value >> 24 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

static void
PatchLE16( CORE::CDynamicBuffer& image, UInt64 offset, UInt16 value )
{
    UInt8* p = static_cast< UInt8* >( image.GetBufferPtr( (UInt32) offset ) );
    p[ 0 ] = (UInt8) ( value & 0xFF );
    p[ 1 ] = (UInt8) ( ( value >> 8 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

/** Mounts a damaged image, which has to be refused, and reports the reason the plugin logged if it contains the text */
static bool
IsRefused( VFS::CVFS& vfs, CLoadErrorCapture& capture, const CORE::CString& dir, const CORE::CString& name, CORE::CDynamicBuffer& image, const char* reasonText )
{
    capture.Reset();
    const bool mounted = MountImage( vfs, dir, name, image );
    if ( mounted )
    {
        vfs.UnmountArchiveByName( name );
        return false;
    }
    if ( GUCEF_NULL == reasonText )
        return true;
    const CORE::CString logged = capture.GetLast();
    if ( logged.HasSubstr( reasonText ) < 0 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Refusal of \"" << name << "\" has a different reason than \"" << reasonText << "\": " << logged );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SAMPLE TREE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const NameSummary = "\x05" "SummaryInformation";
static const char* const NameSlash = "Has/Slash";
static const char* const NameSlashEscaped = "Has%2FSlash";
static const char* const NameBackslash = "Back\\Slash";
static const char* const NameBackslashEscaped = "Back%5CSlash";
// a umlaut, a katakana letter and a character outside of the basic multilingual plane (two UTF-16 units)
static const char* const NameUnicode = "Uni" "\xC3\xBC" "\xE3\x83\x95" "\xF0\x9F\x98\x80";

static const UInt32 ManyCount = 40;

static CORE::CDynamicBuffer SceneData = MakeBinaryContent( 70000, 3 );
static CORE::CDynamicBuffer ConfigData = MakeBinaryContent( 9000, 5 );
static CORE::CDynamicBuffer SummaryData = MakeBinaryContent( 300, 7 );
static CORE::CDynamicBuffer SmallData = MakeBinaryContent( 64, 9 );
static CORE::CDynamicBuffer TinyData = MakeBinaryContent( 1, 11 );
static CORE::CDynamicBuffer BelowData = MakeBinaryContent( 4095, 13 );
static CORE::CDynamicBuffer AtCutoffData = MakeBinaryContent( 4096, 15 );
static CORE::CDynamicBuffer SlashData = MakeBinaryContent( 130, 17 );
static CORE::CDynamicBuffer BackslashData = MakeBinaryContent( 70, 19 );
static CORE::CDynamicBuffer UnicodeData = MakeBinaryContent( 200, 21 );
static CORE::CDynamicBuffer InnerData = MakeBinaryContent( 100, 23 );
static CORE::CDynamicBuffer LeafData = MakeBinaryContent( 5000, 25 );
static CORE::CDynamicBuffer ZetaData = MakeBinaryContent( 10, 27 );

static CORE::CString
ManyName( UInt32 index )
{
    return CORE::CString( index < 10 ? "File0" : "File" ) + CORE::UInt32ToString( index );
}

static CORE::CDynamicBuffer
ManyData( UInt32 index )
{
    return MakeBinaryContent( 16 + index, (UInt8) ( 100 + index ) );
}

/** the entry indexes of the sample tree in the image */
struct SSample
{
    UInt32 scene, config, summary, small, tiny, empty, below, atCutoff, slash, backslash, unicode;
    UInt32 sub, inner, deepDir, leaf, zeta, many, firstMany;
};

/*-------------------------------------------------------------------------*/

static void
PopulateSample( CTestCfbWriter& writer, SSample& s )
{
    s.scene = writer.AddStream( 0, "Scene", SceneData );
    s.config = writer.AddStream( 0, "Config", ConfigData );
    s.summary = writer.AddStream( 0, NameSummary, SummaryData );
    s.small = writer.AddStream( 0, "Small", SmallData );
    s.tiny = writer.AddStream( 0, "Tiny", TinyData );
    s.empty = writer.AddStream( 0, "Empty", CORE::CDynamicBuffer() );
    s.below = writer.AddStream( 0, "BelowCutoff", BelowData );
    s.atCutoff = writer.AddStream( 0, "AtCutoff", AtCutoffData );
    s.slash = writer.AddStream( 0, NameSlash, SlashData );
    s.backslash = writer.AddStream( 0, NameBackslash, BackslashData );
    s.unicode = writer.AddStream( 0, NameUnicode, UnicodeData );

    s.sub = writer.AddStorage( 0, "Sub" );
    s.inner = writer.AddStream( s.sub, "Inner", InnerData );
    s.deepDir = writer.AddStorage( s.sub, "Deep" );
    s.leaf = writer.AddStream( s.deepDir, "Leaf", LeafData );
    s.zeta = writer.AddStream( s.deepDir, "Zeta", ZetaData );

    s.many = writer.AddStorage( 0, "Many" );
    s.firstMany = 0;
    for ( UInt32 i=0; i<ManyCount; ++i )
    {
        UInt32 index = writer.AddStream( s.many, ManyName( i ), ManyData( i ) );
        if ( 0 == i )
            s.firstMany = index;
    }
}

/*-------------------------------------------------------------------------*/

/** random access reads of a stream compared with the data it holds */
static bool
RangesMatch( VFS::CVFS& vfs, const CORE::CString& path, const CORE::CDynamicBuffer& expected )
{
    VFS::TBasicVfsResourcePtr file = vfs.GetFile( path, "rb", false );
    if ( file.IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( access.IsNULL() || access->GetSize() != expected.GetDataSize() )
        return false;

    static const UInt32 starts[] = { 0, 1, 63, 64, 290, 510, 511, 512, 513, 4094, 4096, 4097, 30000, 69990, 69995 };
    for ( UInt32 i=0; i<sizeof( starts ) / sizeof( starts[ 0 ] ); ++i )
    {
        const UInt32 start = starts[ i ];
        if ( start >= expected.GetDataSize() )
            continue;
        UInt8 chunk[ 10 ];
        const UInt32 wanted = expected.GetDataSize() - start < 10 ? expected.GetDataSize() - start : 10;
        memset( chunk, 0xEE, sizeof( chunk ) );
        if ( 0 != access->Seek( start, SEEK_SET ) || wanted != access->Read( chunk, 1, 10 ) )
            return false;
        if ( 0 != memcmp( chunk, expected.GetConstBufferPtr( start ), wanted ) || access->Tell() != start + wanted )
            return false;
    }

    // from the end and relative to the position
    UInt8 last = 0;
    if ( expected.GetDataSize() > 0 )
    {
        if ( 0 != access->Seek( -1, SEEK_END ) || 1 != access->Read( &last, 1, 1 ) || last != *static_cast< const UInt8* >( expected.GetConstBufferPtr( expected.GetDataSize() - 1 ) ) )
            return false;
        if ( !access->Eof() || 0 != access->Read( &last, 1, 1 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** every property of the sample tree seen through the VFS under the mount name */
static void
VerifySample( VFS::CVFS& vfs, const CORE::CString& mount )
{
    const CORE::CString root = mount + "/";

    // existence and sizes
    ASSERT_TRUE( vfs.FileExists( root + "Scene" ) );
    ASSERT_TRUE( vfs.FileExists( root + "scene" ) );                         // names are looked up ignoring case
    ASSERT_TRUE( vfs.FileExists( root + NameSummary ) );
    ASSERT_TRUE( vfs.FileExists( root + NameSlashEscaped ) );
    ASSERT_TRUE( vfs.FileExists( root + "Back%5CSlash" ) );
    ASSERT_TRUE( vfs.FileExists( root + NameUnicode ) );
    ASSERT_TRUE( vfs.FileExists( root + "Empty" ) );
    ASSERT_TRUE( vfs.FileExists( root + "Sub/Inner" ) );
    ASSERT_TRUE( vfs.FileExists( root + "sub/deep/LEAF" ) );
    ASSERT_TRUE( vfs.FileExists( root + "Many/File39" ) );
    ASSERT_FALSE( vfs.FileExists( root + "Missing" ) );
    ASSERT_FALSE( vfs.FileExists( root + "Sub" ) );                          // a storage is not a stream
    ASSERT_FALSE( vfs.FileExists( root + "Sub/Missing" ) );
    ASSERT_FALSE( vfs.FileExists( root + "Root Entry" ) );                   // the root storage is the archive itself
    ASSERT_FALSE( vfs.FileExists( root + NameSlash ) );                      // the slash of a name is escaped

    ASSERT_TRUE( vfs.DirExists( root + "Sub" ) );
    ASSERT_TRUE( vfs.DirExists( root + "Sub/Deep" ) );
    ASSERT_TRUE( vfs.DirExists( root + "many" ) );
    ASSERT_FALSE( vfs.DirExists( root + "Scene" ) );
    ASSERT_FALSE( vfs.DirExists( root + "Nothing" ) );

    ASSERT_TRUE( SceneData.GetDataSize() == vfs.GetFileSize( root + "Scene" ) );
    ASSERT_TRUE( ConfigData.GetDataSize() == vfs.GetFileSize( root + "Config" ) );
    ASSERT_TRUE( SummaryData.GetDataSize() == vfs.GetFileSize( root + NameSummary ) );
    ASSERT_TRUE( 0 == vfs.GetFileSize( root + "Empty" ) );
    ASSERT_TRUE( 1 == vfs.GetFileSize( root + "Tiny" ) );
    ASSERT_TRUE( 4095 == vfs.GetFileSize( root + "BelowCutoff" ) );
    ASSERT_TRUE( 4096 == vfs.GetFileSize( root + "AtCutoff" ) );
    ASSERT_TRUE( LeafData.GetDataSize() == vfs.GetFileSize( root + "Sub/Deep/Leaf" ) );

    // content
    ASSERT_TRUE( ReadEquals( vfs, root + "Scene", SceneData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Config", ConfigData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + NameSummary, SummaryData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Small", SmallData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Tiny", TinyData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Empty", CORE::CDynamicBuffer() ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "BelowCutoff", BelowData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "AtCutoff", AtCutoffData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + NameSlashEscaped, SlashData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + NameBackslashEscaped, BackslashData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + NameUnicode, UnicodeData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Sub/Inner", InnerData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Sub/Deep/Leaf", LeafData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Sub/Deep/Zeta", ZetaData ) );
    for ( UInt32 i=0; i<ManyCount; ++i )
        ASSERT_TRUE( ReadEquals( vfs, root + "Many/" + ManyName( i ), ManyData( i ) ) );

    // read again in another order
    ASSERT_TRUE( ReadEquals( vfs, root + "Sub/Deep/Leaf", LeafData ) );
    ASSERT_TRUE( ReadEquals( vfs, root + "Scene", SceneData ) );

    // random access in a stream of regular sectors and in streams of the mini stream
    ASSERT_TRUE( RangesMatch( vfs, root + "Scene", SceneData ) );
    ASSERT_TRUE( RangesMatch( vfs, root + NameSummary, SummaryData ) );
    ASSERT_TRUE( RangesMatch( vfs, root + "BelowCutoff", BelowData ) );
    ASSERT_TRUE( RangesMatch( vfs, root + "Sub/Deep/Leaf", LeafData ) );

    // two handles open at once and read in turns
    {
        VFS::TBasicVfsResourcePtr first = vfs.GetFile( root + "Scene", "rb", false );
        VFS::TBasicVfsResourcePtr second = vfs.GetFile( root + "Scene", "rb", false );
        VFS::TBasicVfsResourcePtr third = vfs.GetFile( root + "Config", "rb", false );
        ASSERT_FALSE( first.IsNULL() || second.IsNULL() || third.IsNULL() );
        if ( !first.IsNULL() && !second.IsNULL() && !third.IsNULL() )
        {
            CORE::IOAccessPtr a = first->GetAccess();
            CORE::IOAccessPtr b = second->GetAccess();
            CORE::IOAccessPtr c = third->GetAccess();
            UInt8 bufferA[ 1000 ], bufferB[ 1000 ], bufferC[ 1000 ];
            ASSERT_TRUE( 0 == b->Seek( 40000, SEEK_SET ) );
            for ( UInt32 round=0; round<5; ++round )
            {
                ASSERT_TRUE( 1000 == a->Read( bufferA, 1, 1000 ) );
                ASSERT_TRUE( 1000 == b->Read( bufferB, 1, 1000 ) );
                ASSERT_TRUE( 1000 == c->Read( bufferC, 1, 1000 ) );
                ASSERT_TRUE( 0 == memcmp( bufferA, SceneData.GetConstBufferPtr( round * 1000 ), 1000 ) );
                ASSERT_TRUE( 0 == memcmp( bufferB, SceneData.GetConstBufferPtr( 40000 + round * 1000 ), 1000 ) );
                ASSERT_TRUE( 0 == memcmp( bufferC, ConfigData.GetConstBufferPtr( round * 1000 ), 1000 ) );
            }
        }
    }

    // listings
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, mount, false, false, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( 11 == files.size() );
    ASSERT_TRUE( HasName( files, "Scene" ) && HasName( files, NameSummary ) && HasName( files, NameSlashEscaped ) );
    ASSERT_TRUE( HasName( files, NameBackslashEscaped ) && HasName( files, NameUnicode ) && HasName( files, "Empty" ) );

    VFS::CVFS::TStringVector dirs;
    vfs.GetDirList( dirs, mount, false, false, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( 2 == dirs.size() );
    ASSERT_TRUE( HasName( dirs, "Sub/" ) && HasName( dirs, "Many/" ) );

    files.clear();
    vfs.GetFileList( files, mount + "/Sub", false, false, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( 1 == files.size() && HasName( files, "Inner" ) );

    dirs.clear();
    vfs.GetDirList( dirs, mount, true, false, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( 3 == dirs.size() );
    ASSERT_TRUE( HasName( dirs, "Sub/Deep/" ) );

    files.clear();
    vfs.GetFileList( files, mount, true, true, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( 11 + 1 + 2 + (UInt32) ManyCount == files.size() );
    ASSERT_TRUE( HasName( files, CORE::CString( "/" ) + mount + "/Sub/Deep/Leaf" ) );
    ASSERT_TRUE( HasName( files, CORE::CString( "/" ) + mount + "/Many/File07" ) );

    files.clear();
    vfs.GetFileList( files, mount + "/Many", false, false, CORE::CString( "File0*" ) );
    ASSERT_TRUE( 10 == files.size() );

    files.clear();
    vfs.GetFileList( files, mount + "/Many", true, false, CORE::CString::EmptyStringSet );
    ASSERT_TRUE( ManyCount == files.size() );

    // the hash is that of the content, the time that of the directory entry
    ASSERT_FALSE( vfs.GetFileHash( root + "Scene" ).IsNULLOrEmpty() );
    ASSERT_TRUE( vfs.GetFileHash( root + "Scene" ) != vfs.GetFileHash( root + "Config" ) );
    ASSERT_TRUE( vfs.GetFileHash( root + "Scene" ) == vfs.GetFileHash( root + "scene" ) );
    const CORE::CDateTime expectedTime( 2021, 6, 15, 12, 34, 56, 0, 0 );
    ASSERT_TRUE( expectedTime.ToWallClockSecondsSinceUnixEpoch() == vfs.GetFileModificationTime( root + "Sub/Deep/Leaf" ).ToWallClockSecondsSinceUnixEpoch() );

    // a missing stream does not open
    ASSERT_TRUE( vfs.GetFile( root + "Missing", "rb", false ).IsNULL() );
    ASSERT_TRUE( vfs.GetFile( root + "Sub", "rb", false ).IsNULL() );
}

/*-------------------------------------------------------------------------*/

/** builds the sample tree with the settings, mounts it, verifies it and unmounts it */
static bool
MountAndVerifySample( VFS::CVFS& vfs, const CORE::CString& dir, const CORE::CString& name, UInt16 version, CTestCfbWriter::EFragmentation fragmentation, UInt32 extraFatSectors, UInt32 cutoff )
{
    CTestCfbWriter writer( version );
    writer.SetFragmentation( fragmentation );
    writer.SetExtraFatSectors( extraFatSectors );
    writer.SetMiniStreamCutoff( cutoff );
    SSample sample;
    PopulateSample( writer, sample );

    CORE::CDynamicBuffer image;
    if ( !writer.Build( image ) )
        return false;
    if ( !MountImage( vfs, dir, name, image ) )
        return false;

    VerifySample( vfs, name );
    return vfs.UnmountArchiveByName( name );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCfbTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING compound file plugin TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "Cfb" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool pluginLoaded = LoadPlugin( "vfspluginCFB" );
    const bool zipPluginLoaded = LoadPlugin( "vfspluginZIP" );

    CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "vfspluginCFB_TestApp" );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "CfbTempDir", false, false, MountDirName );

    CLoadErrorCapture capture;

    GUCEF_TESTFW_TESTCASE( "Test: The plugin loads and registers the cfb archive type without file extensions" )
        try
        {
            ASSERT_TRUE( pluginLoaded );
            ASSERT_TRUE( zipPluginLoaded );

            VFS::CVFS::TAbstractArchiveFactory::TKeySet types;
            vfs.GetListOfSupportedArchiveTypes( types );
            ASSERT_TRUE( types.find( "cfb" ) != types.end() );

            // a compound file is not recognized by its extension: .max and the like are not claimed as archives
            CORE::CString::StringSet extensions;
            vfs.GetArchiveFileExtensions( extensions );
            ASSERT_TRUE( extensions.find( "max" ) == extensions.end() );
            ASSERT_TRUE( extensions.find( "cfb" ) == extensions.end() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Version 3 file (512 byte sectors) with contiguous chains" )
        try
        {
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v3none", 3, CTestCfbWriter::FRAGMENTATION_NONE, 0, 4096 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Version 3 file with interleaved chains" )
        try
        {
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v3inter", 3, CTestCfbWriter::FRAGMENTATION_INTERLEAVED, 0, 4096 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Version 3 file with chains in shuffled sector order" )
        try
        {
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v3shuf", 3, CTestCfbWriter::FRAGMENTATION_SHUFFLED, 0, 4096 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Version 4 file (4096 byte sectors) with contiguous chains" )
        try
        {
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v4none", 4, CTestCfbWriter::FRAGMENTATION_NONE, 0, 4096 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Version 4 file with interleaved and with shuffled chains" )
        try
        {
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v4inter", 4, CTestCfbWriter::FRAGMENTATION_INTERLEAVED, 0, 4096 ) );
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "v4shuf", 4, CTestCfbWriter::FRAGMENTATION_SHUFFLED, 0, 4096 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The mini stream cutoff of the header decides what lives in the mini stream" )
        try
        {
            // with a cutoff of 1000 the streams from 1000 bytes up are in regular sectors, with 100000 even the largest one is in the mini stream
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "cutlow", 3, CTestCfbWriter::FRAGMENTATION_SHUFFLED, 0, 1000 ) );
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "cuthigh", 3, CTestCfbWriter::FRAGMENTATION_INTERLEAVED, 0, 100000 ) );
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "cutzero", 4, CTestCfbWriter::FRAGMENTATION_NONE, 0, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: More than 109 FAT sectors are found through the DIFAT sector chain" )
        try
        {
            // 109 FAT sectors are in the header; version 3: 127 more per DIFAT sector, version 4: 1023 more
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "difat1", 3, CTestCfbWriter::FRAGMENTATION_SHUFFLED, 150, 4096 ) );
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "difat3", 3, CTestCfbWriter::FRAGMENTATION_NONE, 400, 4096 ) );
            ASSERT_TRUE( MountAndVerifySample( vfs, dir, "difat4", 4, CTestCfbWriter::FRAGMENTATION_INTERLEAVED, 130, 4096 ) );

            CTestCfbWriter writer( 3 );
            writer.SetExtraFatSectors( 400 );
            SSample sample;
            PopulateSample( writer, sample );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            ASSERT_TRUE( writer.GetFatSectors().size() > 109 + 127 * 2 );
            ASSERT_TRUE( writer.GetDifatSectors().size() >= 3 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A stream of many megabytes reads back identically" )
        try
        {
            // 17 MB needs 272 FAT sectors with 512 byte sectors: over the 109 of the header and the 127 of one DIFAT sector
            CORE::CDynamicBuffer bigData = MakeBinaryContent( 17 * 1024 * 1024 + 123, 41 );
            CTestCfbWriter writer( 3 );
            writer.SetFragmentation( CTestCfbWriter::FRAGMENTATION_SHUFFLED );
            writer.AddStream( 0, "Big", bigData );
            writer.AddStream( 0, "After", MakeBinaryContent( 5000, 43 ) );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            ASSERT_TRUE( writer.GetDifatSectors().size() >= 2 );
            ASSERT_TRUE( MountImage( vfs, dir, "big", image ) );

            ASSERT_TRUE( bigData.GetDataSize() == vfs.GetFileSize( "big/Big" ) );
            ASSERT_TRUE( ReadEquals( vfs, "big/Big", bigData ) );
            ASSERT_TRUE( RangesMatch( vfs, "big/Big", bigData ) );
            ASSERT_TRUE( ReadEquals( vfs, "big/After", MakeBinaryContent( 5000, 43 ) ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "big" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file with only a root storage and a file with an empty storage mount" )
        try
        {
            CTestCfbWriter empty( 3 );
            CORE::CDynamicBuffer emptyImage;
            ASSERT_TRUE( empty.Build( emptyImage ) );
            ASSERT_TRUE( MountImage( vfs, dir, "emptycfb", emptyImage ) );
            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "emptycfb", true, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( files.empty() );
            ASSERT_FALSE( vfs.FileExists( "emptycfb/anything" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "emptycfb" ) );

            CTestCfbWriter storages( 4 );
            UInt32 a = storages.AddStorage( 0, "A" );
            storages.AddStorage( a, "B" );
            storages.AddStream( a, "OnlyMini", MakeBinaryContent( 10, 1 ) );
            CORE::CDynamicBuffer storagesImage;
            ASSERT_TRUE( storages.Build( storagesImage ) );
            ASSERT_TRUE( MountImage( vfs, dir, "storagescfb", storagesImage ) );
            ASSERT_TRUE( vfs.DirExists( "storagescfb/A/B" ) );
            ASSERT_TRUE( vfs.FileExists( "storagescfb/A/OnlyMini" ) );
            files.clear();
            vfs.GetFileList( files, "storagescfb/A/B", true, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( files.empty() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "storagescfb" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Writing to a mounted compound file is refused" )
        try
        {
            CTestCfbWriter writer( 3 );
            SSample sample;
            PopulateSample( writer, sample );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            ASSERT_TRUE( WriteImage( CORE::CombinePath( dir, "ro.bin" ), image ) );
            ASSERT_TRUE( vfs.MountArchive( "ro", "cfbtemp/ro.bin", "cfb", "ro", false, false ) );

            ASSERT_TRUE( vfs.GetFile( "ro/Scene", "wb", true ).IsNULL() );
            ASSERT_TRUE( vfs.GetFile( "ro/Scene", "r+b", false ).IsNULL() );
            ASSERT_TRUE( vfs.GetFile( "ro/New", "wb", true ).IsNULL() );

            CORE::CDynamicBuffer data = MakeBinaryContent( 10, 1 );
            ASSERT_FALSE( vfs.StoreAsFile( "ro/New", data, 0, true ) );
            ASSERT_FALSE( vfs.StoreAsFile( "ro/Scene", data, 0, true ) );
            ASSERT_FALSE( vfs.DeleteFile( "ro/Scene", false ) );
            ASSERT_FALSE( vfs.MoveFile( "ro/Scene", "ro/Scene2", true ) );
            ASSERT_FALSE( vfs.FileExists( "ro/New" ) );
            ASSERT_TRUE( ReadEquals( vfs, "ro/Scene", SceneData ) );

            // and it cannot be mounted for writing
            ASSERT_FALSE( vfs.MountArchive( "rowrite", "cfbtemp/ro.bin", "cfb", "rowrite", true, false ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "ro" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A compound file mounts from a resource and from inside a zip archive" )
        try
        {
            CTestCfbWriter writer( 4 );
            writer.SetFragmentation( CTestCfbWriter::FRAGMENTATION_SHUFFLED );
            SSample sample;
            PopulateSample( writer, sample );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            ASSERT_TRUE( WriteImage( CORE::CombinePath( dir, "scene.dat" ), image ) );

            // a file of a mount
            VFS::TBasicVfsResourcePtr localResource = vfs.GetFile( "cfbtemp/scene.dat", "rb", false );
            ASSERT_FALSE( localResource.IsNULL() );
            ASSERT_FALSE( vfs.MountArchive( "cfbreswrite", localResource, "cfb", "cfbreswrite", true ) );
            ASSERT_TRUE( vfs.MountArchive( "cfbres", localResource, "cfb", "cfbres", false ) );
            localResource = VFS::TBasicVfsResourcePtr();
            VerifySample( vfs, "cfbres" );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "cfbres" ) );

            // inside a zip archive, as 3ds Max scene files are found in store downloads
            CORE::CString zipPath = CORE::CombinePath( dir, "outer.zip" );
            {
                CORE::CFileAccess output( zipPath, "wb" );
                VFS::CVFS::TArchiveWriterPtr zipWriter = vfs.CreateArchiveWriter( "zip" );
                ASSERT_FALSE( zipWriter.IsNULL() );
                if ( !zipWriter.IsNULL() )
                {
                    ASSERT_TRUE( zipWriter->Open( output ) );
                    VFS::CArchiveWriterEntrySettings settings;
                    ASSERT_TRUE( zipWriter->AddFileFromPath( "models/scene.dat", CORE::CombinePath( dir, "scene.dat" ), settings ) );
                    ASSERT_TRUE( zipWriter->Close() );
                }
            }
            ASSERT_TRUE( vfs.MountArchive( "cfbouter", "cfbtemp/outer.zip", "zip", "cfbouter", false, false ) );
            VFS::TBasicVfsResourcePtr inner = vfs.GetFile( "cfbouter/models/scene.dat", "rb", false );
            ASSERT_FALSE( inner.IsNULL() );
            ASSERT_TRUE( vfs.MountArchive( "cfbinner", inner, "cfb", "cfbinner", false ) );
            inner = VFS::TBasicVfsResourcePtr();
            VerifySample( vfs, "cfbinner" );

            // the access object of a stream keeps the container structure alive after the handle is released and the archive unmounted
            CORE::IOAccessPtr keptAccess;
            {
                VFS::TBasicVfsResourcePtr openStream = vfs.GetFile( "cfbinner/Scene", "rb", false );
                ASSERT_FALSE( openStream.IsNULL() );
                if ( !openStream.IsNULL() )
                    keptAccess = openStream->GetAccess();
            }
            ASSERT_TRUE( vfs.UnmountArchiveByName( "cfbinner" ) );
            ASSERT_FALSE( keptAccess.IsNULL() );
            if ( !keptAccess.IsNULL() )
            {
                CORE::CDynamicBuffer content;
                ASSERT_TRUE( content.Append( *keptAccess ) == SceneData.GetDataSize() );
                ASSERT_TRUE( content == SceneData );
            }
            keptAccess.Unlink();
            ASSERT_TRUE( vfs.UnmountArchiveByName( "cfbouter" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Files that are not compound files do not mount" )
        try
        {
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "text.bin" ), "this is not a compound file" ) );
            capture.Reset();
            ASSERT_FALSE( vfs.MountArchive( "cfbtext", "cfbtemp/text.bin", "cfb", "cfbtext", false, false ) );
            ASSERT_TRUE( capture.GetLast().HasSubstr( "too small" ) >= 0 );

            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "empty.bin" ), "" ) );
            ASSERT_FALSE( vfs.MountArchive( "cfbempty", "cfbtemp/empty.bin", "cfb", "cfbempty", false, false ) );
            ASSERT_FALSE( vfs.MountArchive( "cfbmissing", "cfbtemp/doesnotexist.bin", "cfb", "cfbmissing", false, false ) );

            // large enough, with a wrong signature
            CTestCfbWriter writer( 3 );
            SSample sample;
            PopulateSample( writer, sample );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            CORE::CDynamicBuffer wrongSignature = image;
            static_cast< UInt8* >( wrongSignature.GetBufferPtr() )[ 3 ] ^= 0x55;
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "badsig", wrongSignature, "signature" ) );

            // header fields
            CORE::CDynamicBuffer wrongMajor = image;
            PatchLE16( wrongMajor, 26, 5 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "badmajor", wrongMajor, "major version" ) );

            CORE::CDynamicBuffer wrongByteOrder = image;
            PatchLE16( wrongByteOrder, 28, 0xFEFF );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "badorder", wrongByteOrder, "byte order" ) );

            CORE::CDynamicBuffer wrongShift = image;
            PatchLE16( wrongShift, 30, 10 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "badshift", wrongShift, "sector shift" ) );

            // cut off: in the header, in the FAT region and in the data
            for ( UInt32 keep = 100; keep < image.GetDataSize(); keep += ( image.GetDataSize() / 7 ) )
            {
                CORE::CDynamicBuffer cut;
                cut.CopyFrom( keep, image.GetConstBufferPtr() );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "cutoff", cut, GUCEF_NULL ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Damaged sector chains are refused with the reason" )
        try
        {
            // version 3 and 4 differ in sector size only, so each damage is made in both
            for ( UInt16 version = 3; version <= 4; ++version )
            {
                CTestCfbWriter writer( version );
                writer.SetFragmentation( CTestCfbWriter::FRAGMENTATION_INTERLEAVED );
                SSample s;
                PopulateSample( writer, s );
                CORE::CDynamicBuffer image;
                ASSERT_TRUE( writer.Build( image ) );

                const vector< UInt32 >& sceneChain = writer.GetChain( s.scene );
                const vector< UInt32 >& configChain = writer.GetChain( s.config );
                const vector< UInt32 >& summaryChain = writer.GetChain( s.summary );
                ASSERT_TRUE( sceneChain.size() >= 4 || 4 == version );
                ASSERT_TRUE( configChain.size() >= 3 || 4 == version );
                ASSERT_TRUE( summaryChain.size() >= 4 );

                // 3: Scene has 137 sectors, Config 18; 4: Scene has 18, Config 3
                CORE::CDynamicBuffer loop = image;
                PatchLE32( loop, writer.GetFatEntryOffset( sceneChain[ 2 ] ), sceneChain[ 0 ] );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "loop", loop, "reached twice" ) );

                CORE::CDynamicBuffer miniLoop = image;
                PatchLE32( miniLoop, writer.GetMiniFatEntryOffset( summaryChain[ 3 ] ), summaryChain[ 1 ] );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "miniloop", miniLoop, "reached twice" ) );

                CORE::CDynamicBuffer outOfRange = image;
                PatchLE32( outOfRange, writer.GetFatEntryOffset( sceneChain[ 1 ] ), 0x00F00000 );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "range", outOfRange, "not a sector of the file" ) );

                CORE::CDynamicBuffer miniOutOfRange = image;
                PatchLE32( miniOutOfRange, writer.GetMiniFatEntryOffset( summaryChain[ 1 ] ), 0x00F00000 );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "minirange", miniOutOfRange, "not a sector of the mini stream" ) );

                CORE::CDynamicBuffer shortChain = image;
                PatchLE32( shortChain, writer.GetFatEntryOffset( configChain[ 1 ] ), EndOfChainSector );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "short", shortChain, "while the size needs" ) );

                CORE::CDynamicBuffer miniShort = image;
                PatchLE32( miniShort, writer.GetMiniFatEntryOffset( summaryChain[ 2 ] ), EndOfChainSector );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "minishort", miniShort, "while the size needs" ) );

                CORE::CDynamicBuffer crossLinked = image;
                PatchLE32( crossLinked, writer.GetFatEntryOffset( configChain[ 1 ] ), sceneChain[ 3 ] );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "cross", crossLinked, "reached twice" ) );

                CORE::CDynamicBuffer freeSector = image;
                PatchLE32( freeSector, writer.GetFatEntryOffset( sceneChain[ 1 ] ), 0xFFFFFFFF );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "free", freeSector, "free" ) );

                CORE::CDynamicBuffer intoFat = image;
                PatchLE32( intoFat, writer.GetFatEntryOffset( sceneChain[ 1 ] ), writer.GetFatSectors()[ 0 ] );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "intofat", intoFat, "FAT structure sector" ) );

                // a stream whose size does not fit in the file, in the 32 bit of version 3 and the 64 bit of version 4
                CORE::CDynamicBuffer hugeSize = image;
                PatchLE32( hugeSize, writer.GetDirEntryOffset( s.scene ) + 120, 0x7FFFFFFF );
                PatchLE32( hugeSize, writer.GetDirEntryOffset( s.scene ) + 124, 0x3FFFFFFF );   // ignored in version 3
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "hugesize", hugeSize, "does not fit in the file" ) );

                // the mini stream is shorter than the mini streams in it
                CORE::CDynamicBuffer shortMiniStream = image;
                PatchLE32( shortMiniStream, writer.GetDirEntryOffset( 0 ) + 120, 128 );
                ASSERT_TRUE( IsRefused( vfs, capture, dir, "shortmini", shortMiniStream, "beyond the end of the mini stream" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A damaged directory is refused with the reason" )
        try
        {
            CTestCfbWriter writer( 3 );
            writer.SetFragmentation( CTestCfbWriter::FRAGMENTATION_SHUFFLED );
            SSample s;
            PopulateSample( writer, s );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            const vector< UInt32 >& dirSectors = writer.GetDirectorySectors();
            ASSERT_TRUE( dirSectors.size() >= 3 );

            CORE::CDynamicBuffer dirLoop = image;
            PatchLE32( dirLoop, writer.GetFatEntryOffset( dirSectors[ 1 ] ), dirSectors[ 0 ] );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "dirloop", dirLoop, "reached twice" ) );

            CORE::CDynamicBuffer treeLoop = image;
            PatchLE32( treeLoop, writer.GetDirEntryOffset( s.scene ) + 72, s.scene );
            PatchLE32( treeLoop, writer.GetDirEntryOffset( s.scene ) + 68, s.scene );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "treeloop", treeLoop, "reached twice" ) );

            CORE::CDynamicBuffer sharedEntry = image;
            PatchLE32( sharedEntry, writer.GetDirEntryOffset( s.sub ) + 76, s.scene );   // a second parent of the same entry
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "shared", sharedEntry, "reached twice" ) );

            CORE::CDynamicBuffer siblingOutOfRange = image;
            PatchLE32( siblingOutOfRange, writer.GetDirEntryOffset( s.config ) + 76, 99999 );
            PatchLE32( siblingOutOfRange, writer.GetDirEntryOffset( s.sub ) + 76, 99999 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "sibrange", siblingOutOfRange, "does not exist" ) );

            CORE::CDynamicBuffer unknownType = image;
            static_cast< UInt8* >( unknownType.GetBufferPtr( (UInt32) writer.GetDirEntryOffset( s.tiny ) + 66 ) )[ 0 ] = 9;
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "badtype", unknownType, "unknown object type" ) );

            CORE::CDynamicBuffer rootTwice = image;
            static_cast< UInt8* >( rootTwice.GetBufferPtr( (UInt32) writer.GetDirEntryOffset( s.tiny ) + 66 ) )[ 0 ] = 5;
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "roottwice", rootTwice, "only entry 0 is the root storage" ) );

            CORE::CDynamicBuffer noRoot = image;
            static_cast< UInt8* >( noRoot.GetBufferPtr( (UInt32) writer.GetDirEntryOffset( 0 ) + 66 ) )[ 0 ] = 1;
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "noroot", noRoot, "only entry 0 is the root storage" ) );

            CORE::CDynamicBuffer longName = image;
            PatchLE16( longName, writer.GetDirEntryOffset( s.tiny ) + 64, 200 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "longname", longName, "name length" ) );

            // the root points at the unallocated rest of the directory
            CORE::CDynamicBuffer childUnallocated = image;
            PatchLE32( childUnallocated, writer.GetDirEntryOffset( 0 ) + 76, 60 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "unalloc", childUnallocated, GUCEF_NULL ) );

            // two entries of one storage with names that are equal when the case is ignored
            CTestCfbWriter duplicates( 3 );
            duplicates.AddStream( 0, "Same", MakeBinaryContent( 10, 1 ) );
            duplicates.AddStream( 0, "SAME", MakeBinaryContent( 11, 2 ) );
            CORE::CDynamicBuffer duplicatesImage;
            ASSERT_TRUE( duplicates.Build( duplicatesImage ) );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "dupnames", duplicatesImage, "same name" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A damaged DIFAT and FAT are refused with the reason" )
        try
        {
            CTestCfbWriter writer( 3 );
            writer.SetExtraFatSectors( 300 );
            SSample s;
            PopulateSample( writer, s );
            CORE::CDynamicBuffer image;
            ASSERT_TRUE( writer.Build( image ) );
            ASSERT_TRUE( writer.GetDifatSectors().size() >= 2 );

            const UInt32 perFat = writer.GetSectorSize() / 4;
            const UInt32 firstDifat = writer.GetDifatSectors()[ 0 ];

            CORE::CDynamicBuffer difatLoop = image;
            PatchLE32( difatLoop, writer.GetSectorOffset( firstDifat ) + ( perFat - 1 ) * 4, firstDifat );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "difatloop", difatLoop, "DIFAT sector chain loops" ) );

            CORE::CDynamicBuffer difatOutOfRange = image;
            PatchLE32( difatOutOfRange, writer.GetSectorOffset( firstDifat ) + ( perFat - 1 ) * 4, 0x00F00000 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "difatrange", difatOutOfRange, "outside of the image" ) );

            CORE::CDynamicBuffer fatOutOfRange = image;
            PatchLE32( fatOutOfRange, 76, 0x00F00000 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "fatrange", fatOutOfRange, "outside of the image" ) );

            CORE::CDynamicBuffer noFat = image;
            for ( UInt32 i=0; i<109; ++i )
                PatchLE32( noFat, 76 + i * 4, 0xFFFFFFFF );
            PatchLE32( noFat, 68, 0xFFFFFFFE );
            PatchLE32( noFat, 72, 0 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "nofat", noFat, "no FAT sectors" ) );

            CORE::CDynamicBuffer difatCount = image;
            PatchLE32( difatCount, 72, 50 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "difatcount", difatCount, "header counts" ) );

            // a start of the directory outside of the file
            CORE::CDynamicBuffer dirOutside = image;
            PatchLE32( dirOutside, 48, 0x00F00000 );
            ASSERT_TRUE( IsRefused( vfs, capture, dir, "diroutside", dirOutside, "not a sector of the file" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Names that do not fit in a compound file are refused by the test writer" )
        try
        {
            CTestCfbWriter writer( 3 );
            writer.AddStream( 0, "ThisNameHasMoreThanThirtyOneCharacters", MakeBinaryContent( 10, 1 ) );
            CORE::CDynamicBuffer image;
            ASSERT_FALSE( writer.Build( image ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
