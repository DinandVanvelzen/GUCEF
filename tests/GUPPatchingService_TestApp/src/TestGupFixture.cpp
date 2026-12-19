/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CPROCESSPIPE_H
#include "gucefCORE_CProcessPipe.h"
#define GUCEF_CORE_CPROCESSPIPE_H
#endif /* GUCEF_CORE_CPROCESSPIPE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#include "TestGupFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GupTest {

namespace {

const char* Channel = "stable";

UInt32
ByteLength( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const CORE::CString& pluginName )
{
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + pluginName + "_d";
    const CORE::CString second = "$MODULEDIR$/" + pluginName;
    #else
    const CORE::CString first = "$MODULEDIR$/" + pluginName;
    const CORE::CString second = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( first, "test", true ) )
        return true;
    return pluginControl.AddPluginFromDir( second, "test", true );
}

/*-------------------------------------------------------------------------*/

bool
IsCodecAvailable( const char* codecName )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** The text as a JSON string, with its quotes */
CORE::CString
Json( const CORE::CString& text )
{
    CORE::CString result = "\"";
    const UInt32 bytes = ByteLength( text );
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        if ( '"' == chars[ i ] || '\\' == chars[ i ] )
            result += '\\';
        result += chars[ i ];
    }
    return result + "\"";
}

/*-------------------------------------------------------------------------*/

CORE::CString
JsonList( const CORE::CString::StringVector& items )
{
    CORE::CString result = "[";
    for ( size_t i=0; i<items.size(); ++i )
        result += ( 0 == i ? " " : ", " ) + Json( items[ i ] );
    return result + " ]";
}

/*-------------------------------------------------------------------------*/

CORE::CString
FileUriOf( const CORE::CString& path )
{
    const CORE::CString forward = path.ReplaceChar( '\\', '/' );
    if ( !forward.IsNULLOrEmpty() && '/' != forward.C_String()[ 0 ] )
        return "file:///" + forward;
    return "file://" + forward;
}

/*-------------------------------------------------------------------------*/

void
ListFiles( const CORE::CString& diskDir, const CORE::CString& relativeDir, CORE::CString::StringVector& files )
{
    CORE::CString::StringVector subDirs;
    CORE::CFileSystemIterator it;
    if ( it.FindFirst( diskDir ) )
    {
        do
        {
            const CORE::CString name = it.GetResourceName();
            if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
                continue;
            if ( it.IsADirectory() )
                subDirs.push_back( name );
            else
                files.push_back( relativeDir.IsNULLOrEmpty() ? name : relativeDir + '/' + name );
        }
        while ( it.FindNext() );
        it.FindClose();
    }
    for ( size_t i=0; i<subDirs.size(); ++i )
        ListFiles( CORE::CombinePath( diskDir, subDirs[ i ] ), relativeDir.IsNULLOrEmpty() ? subDirs[ i ] : relativeDir + '/' + subDirs[ i ], files );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ToDiskPath( const CORE::CString& base, const CORE::CString& relativePath )
{
    return CORE::CombinePath( base, relativePath.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

void
ReadAvailable( CORE::CProcessPipe* pipe, CORE::CString& output, bool& open )
{
    if ( !open || GUCEF_NULL == pipe )
    {
        open = false;
        return;
    }
    char buffer[ 4096 ];
    while ( pipe->WaitForData( 0 ) )
    {
        const UInt32 read = pipe->ReadSome( buffer, sizeof( buffer ) );
        if ( 0 == read )
        {
            open = false;
            return;
        }
        CORE::CString piece;
        piece.Set( buffer, read );
        output += piece;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
PrepareCodecs( void )
{
    VFS::CVfsGlobal::Instance();
    if ( !IsCodecAvailable( "json" ) )
        LoadTestPlugin( "dstorepluginJSONPARSER" );
    LoadTestPlugin( "codecspluginMONOCYPHER" );
    LoadTestPlugin( "codecspluginZLIB" );
    CORE::CString seed;
    CORE::CString key;
    if ( !IsCodecAvailable( "json" ) || !PATCHER::CReleaseSigningKey::GenerateKeyPair( seed, key ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: the JSON or the ed25519 codec is not there" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindTool( void )
{
    const CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const char* names[] = { "GUPPatchingService_d.exe", "GUPPatchingService.exe" };
    #else
    const char* names[] = { "GUPPatchingService_d", "GUPPatchingService" };
    #endif
    for ( int i=0; i<2; ++i )
    {
        const CORE::CString candidate = CORE::CombinePath( dir, names[ i ] );
        if ( CORE::FileExists( candidate ) )
            return candidate;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
SToolRun::Has( const CORE::CString& text ) const
{
    if ( output.HasSubstr( text ) >= 0 )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: \"" << text << "\" is not in the output of the tool: " << output );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindNamedTool( const CORE::CString& name )
{
    const CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const CORE::CString names[] = { name + "_d.exe", name + ".exe" };
    #else
    const CORE::CString names[] = { name + "_d", name };
    #endif
    for ( int i=0; i<2; ++i )
    {
        const CORE::CString candidate = CORE::CombinePath( dir, names[ i ] );
        if ( CORE::FileExists( candidate ) )
            return candidate;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
RunTool( const CORE::CProcess::TStringVector& arguments, SToolRun& run, UInt32 timeoutMs, CIToolWaitPump* pump )
{
    const CORE::CString tool = FindTool();
    if ( tool.IsNULLOrEmpty() )
    {
        run = SToolRun();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: the tool GUPPatchingService is not beside the test application" );
        return false;
    }
    return RunToolFile( tool, arguments, run, timeoutMs, pump );
}

/*-------------------------------------------------------------------------*/

bool
RunToolFile( const CORE::CString& tool, const CORE::CProcess::TStringVector& arguments, SToolRun& run, UInt32 timeoutMs, CIToolWaitPump* pump )
{
    run = SToolRun();
    CORE::CProcess::TStringMap environment;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
    TESTFW::KeepChildExitCodeUnderSanitizers( environment );

    CORE::CProcess child;
    if ( !child.LaunchWithPipes( tool, arguments, false, true, true, CORE::CString(), environment ) )
        return false;

    bool outOpen = true;
    bool errOpen = true;
    const UInt64 start = MT::PrecisionTickCount();
    for ( ;; )
    {
        ReadAvailable( child.GetStdoutPipe(), run.output, outOpen );
        ReadAvailable( child.GetStderrPipe(), run.output, errOpen );
        if ( !outOpen && !errOpen )
            break;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutMs )
        {
            child.Terminate( false );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: the tool did not end in time; its output: " << run.output );
            return false;
        }
        if ( GUCEF_NULL != pump )
            pump->Pump();
        MT::PrecisionDelay( GUCEF_NULL != pump ? 1 : 5 );
    }
    Int32 exitCode = -1000;
    if ( !child.WaitForExit( 30000, exitCode ) )
    {
        child.Terminate( false );
        return false;
    }
    run.exitCode = exitCode;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: the tool ended with " << exitCode << ", its output: " << run.output );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadTextFile( const CORE::CString& path )
{
    CORE::CDynamicBuffer bytes;
    if ( !CORE::FileExists( path ) )
        return CORE::CString::Empty;
    if ( 0 == CORE::FileSize( path ) || !bytes.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    CORE::CString text;
    text.Set( (const char*) bytes.GetConstBufferPtr(), bytes.GetDataSize() );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
WriteTextFile( const CORE::CString& path, const CORE::CString& text )
{
    const CORE::CString dir = CORE::StripFilename( path );
    if ( !dir.IsNULLOrEmpty() && !CORE::DirExists( dir ) && !CORE::CreateDirs( dir ) )
        return false;
    if ( CORE::FileExists( path ) && !CORE::DeleteFile( path ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    const UInt32 size = ByteLength( text );
    const bool ok = 0 == size || size == file.Write( text.C_String(), 1, size );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
HasFileEndingWith( const CORE::CString& directory, const CORE::CString& suffix )
{
    CORE::CString::StringVector files;
    ListFiles( directory, CORE::CString::Empty, files );
    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].EndsWith( suffix ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
ParseJsonOutput( const CORE::CString& output, CORE::CDataNode& root )
{
    const UInt32 bytes = ByteLength( output );
    const char* chars = output.C_String();
    UInt32 first = bytes;
    UInt32 last = 0;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        if ( '{' == chars[ i ] && first == bytes )
            first = i;
        if ( '}' == chars[ i ] )
            last = i;
    }
    if ( first >= bytes || last <= first )
        return false;
    CORE::CDynamicBuffer json;
    json.Append( chars + first, last - first + 1 );
    root.Clear();
    return PATCHER::CVfsDocumentFile::BytesToNode( json, "json", root );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
FindStatusTarget( const CORE::CDataNode& status, const CORE::CString& targetId )
{
    const CORE::CDataNode* targets = status.FindChild( "targets" );
    if ( GUCEF_NULL == targets )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator i = targets->ConstBegin(); i != targets->ConstEnd(); ++i )
        if ( (*i)->GetAttributeValueOrChildValueByName( "id" ).AsString() == targetId )
            return (*i);
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CServiceWorld::CServiceWorld( const CORE::CString& name )
    : m_dir( "GUPPatchingService_TestApp_" GUPTEST_CAFE "_" + name )
    , m_root( m_dir.GetPath() )
    , m_publicKeyHex()
    , m_configPath()
    , m_runs( 0 )
    , m_ready( false )
{
    ::memset( m_seed, 0, sizeof( m_seed ) );
    m_configPath = CORE::CombinePath( m_root, "settings " GUPTEST_CAFE ".json" );

    CORE::CString seedHex;
    CORE::CString error;
    const CORE::CString keyFile = CORE::CombinePath( m_root, "release.key" );
    CORE::CString readKey;
    const bool keyMade = PATCHER::CReleaseSigningKey::GenerateKeyPair( seedHex, m_publicKeyHex ) &&
                         PATCHER::CReleaseSigningKey::WritePrivateKeyFile( keyFile, seedHex, error ) &&
                         PATCHER::CReleaseSigningKey::ReadPrivateKeyFile( keyFile, m_seed, readKey, error );
    const bool dirsMade = CORE::CreateDirs( GetRepositoryDir() ) && CORE::CreateDirs( CORE::CombinePath( m_root, "services" ) );
    m_ready = keyMade && dirsMade && WriteFakeSystemctl();
}

/*-------------------------------------------------------------------------*/

CServiceWorld::~CServiceWorld()
{
    CORE::SecureWipe( m_seed, sizeof( m_seed ) );
}

/*-------------------------------------------------------------------------*/

bool CServiceWorld::IsReady( void ) const { return m_ready; }
const CORE::CString& CServiceWorld::GetRoot( void ) const { return m_root; }
const CORE::CString& CServiceWorld::GetPublicKeyHex( void ) const { return m_publicKeyHex; }
const CORE::CString& CServiceWorld::GetConfigPath( void ) const { return m_configPath; }
CORE::CString CServiceWorld::GetRepositoryDir( void ) const { return CORE::CombinePath( m_root, "r" GUPTEST_CAFE "po" ); }
CORE::CString CServiceWorld::GetRepositoryUri( void ) const { return FileUriOf( GetRepositoryDir() ) + "/"; }
CORE::CString CServiceWorld::GetInstallDir( const CORE::CString& targetId ) const { return CORE::CombinePath( m_root, "install " GUPTEST_CAFE " " + targetId ); }

/*-------------------------------------------------------------------------*/

CORE::CString
CServiceWorld::GetInstalledFile( const CORE::CString& targetId, const CORE::CString& relativePath ) const
{
    return ToDiskPath( CORE::CombinePath( GetInstallDir( targetId ), "current" ), relativePath );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CServiceWorld::ConfigTextOf( const CORE::CString& product, UInt64 sequence )
{
    return "the configuration of " + product + " release " + CORE::ToString( sequence );
}

/*-------------------------------------------------------------------------*/

void
CServiceWorld::GetReleaseFilePaths( CORE::CString::StringVector& paths )
{
    paths.clear();
    paths.push_back( "bin/service" );
    paths.push_back( "data/config.txt" );
    paths.push_back( GUPTEST_CAFE "/men\xC3\xBC \xE2\x82\xAC.txt" );
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::Publish( const CORE::CString& product, UInt64 sequence, CORE::CString* manifestSha256 )
{
    const CORE::CString seq = CORE::ToString( sequence );
    const CORE::CString sourceDir = CORE::CombinePath( m_root, "source " + product + " " + seq );
    if ( !WriteTextFile( ToDiskPath( sourceDir, "bin/service" ), "#!/bin/sh\necho " + product + " " + seq + "\n" ) ||
         !WriteTextFile( ToDiskPath( sourceDir, "data/config.txt" ), ConfigTextOf( product, sequence ) ) ||
         !WriteTextFile( ToDiskPath( sourceDir, GUPTEST_CAFE "/men\xC3\xBC \xE2\x82\xAC.txt" ), "pri\xC3\xA8re " + product + " " + seq ) )
        return false;
    CORE::CResourceMetaData executable;
    executable.hasIsExecutable = true;
    executable.isExecutable = true;
    CORE::SetFileMetaData( ToDiskPath( sourceDir, "bin/service" ), executable );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString sourceMount = TESTFW::UniqueTestName( "gupsource" );
    const CORE::CString repositoryMount = TESTFW::UniqueTestName( "guprepository" );
    if ( !vfs.AddRoot( sourceDir, sourceMount, false, false, sourceMount ) )
        return false;
    if ( !vfs.AddRoot( GetRepositoryDir(), repositoryMount, true, false, repositoryMount ) )
    {
        vfs.UnmountArchiveByName( sourceMount );
        return false;
    }

    PATCHER::CReleasePublisherSettings settings;
    settings.sourcePath = sourceMount;
    settings.repositoryPath = repositoryMount;
    settings.product = product;
    settings.channel = Channel;
    settings.sequence = sequence;
    settings.version = "1.0." + seq;
    settings.cpuThreadPoolName = "gup.test.cpu";
    settings.cpuThreads = 2;
    settings.jobThreadPoolName = "gup.test.job";
    PATCHER::CReleasePublishResult result;
    PATCHER::CReleasePublisher publisher( vfs );
    const bool published = publisher.Publish( settings, m_seed, result );
    vfs.UnmountArchiveByName( sourceMount );
    vfs.UnmountArchiveByName( repositoryMount );
    if ( !published )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: the release " << product << " " << seq << " was not published" );
    if ( published && GUCEF_NULL != manifestSha256 )
        *manifestSha256 = result.manifestSha256;
    return published;
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::PublishWithPack( const CORE::CString& product, UInt64 sequence, const CORE::CDynamicBuffer& pack, const PATCHER::CContentUpdateRegistry* registry,
                                const PATCHER::CPackDeltaPublishSettings& packDelta, PATCHER::CReleasePublishResult& result )
{
    const CORE::CString seq = CORE::ToString( sequence );
    const CORE::CString sourceDir = CORE::CombinePath( m_root, "source " + product + " " + seq );
    if ( !WriteTextFile( ToDiskPath( sourceDir, "bin/service" ), "#!/bin/sh\necho " + product + " " + seq + "\n" ) ||
         !WriteTextFile( ToDiskPath( sourceDir, "data/config.txt" ), ConfigTextOf( product, sequence ) ) ||
         !WriteTextFile( ToDiskPath( sourceDir, GUPTEST_CAFE "/men\xC3\xBC \xE2\x82\xAC.txt" ), "pri\xC3\xA8re " + product + " " + seq ) )
        return false;
    {
        CORE::CFileAccess file( ToDiskPath( sourceDir, "data/game.guppack" ), "wb" );
        if ( !file.IsValid() || pack.GetDataSize() != file.Write( pack.GetConstBufferPtr(), 1, pack.GetDataSize() ) )
            return false;
    }
    CORE::CResourceMetaData executable;
    executable.hasIsExecutable = true;
    executable.isExecutable = true;
    CORE::SetFileMetaData( ToDiskPath( sourceDir, "bin/service" ), executable );
    const CORE::CString scratchDir = CORE::CombinePath( m_root, "pack scratch" );
    CORE::CreateDirs( scratchDir );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString sourceMount = TESTFW::UniqueTestName( "gupsource" );
    const CORE::CString repositoryMount = TESTFW::UniqueTestName( "guprepository" );
    const CORE::CString scratchMount = TESTFW::UniqueTestName( "gupscratch" );
    if ( !vfs.AddRoot( sourceDir, sourceMount, false, false, sourceMount ) )
        return false;
    if ( !vfs.AddRoot( GetRepositoryDir(), repositoryMount, true, false, repositoryMount ) )
    {
        vfs.UnmountArchiveByName( sourceMount );
        return false;
    }
    if ( !vfs.AddRoot( scratchDir, scratchMount, true, false, scratchMount ) )
    {
        vfs.UnmountArchiveByName( sourceMount );
        vfs.UnmountArchiveByName( repositoryMount );
        return false;
    }

    PATCHER::CReleasePublisherSettings settings;
    settings.sourcePath = sourceMount;
    settings.repositoryPath = repositoryMount;
    settings.product = product;
    settings.channel = Channel;
    settings.sequence = sequence;
    settings.version = "1.0." + seq;
    settings.cpuThreadPoolName = "gup.test.cpu";
    settings.cpuThreads = 2;
    settings.jobThreadPoolName = "gup.test.job";
    settings.packDelta = packDelta;
    settings.packDelta.scratchPath = scratchMount;
    PATCHER::CReleasePublisher publisher( vfs );
    publisher.SetContentUpdateRegistry( registry );
    const bool published = publisher.Publish( settings, m_seed, result );
    vfs.UnmountArchiveByName( sourceMount );
    vfs.UnmountArchiveByName( repositoryMount );
    vfs.UnmountArchiveByName( scratchMount );
    if ( !published )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: the release " << product << " " << seq << " with a pack was not published: " << result.GetFirstError() );
    return published;
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::HasInstalledRelease( const CORE::CString& targetId, const CORE::CString& product, UInt64 sequence ) const
{
    const CORE::CString seq = CORE::ToString( sequence );
    const bool matches = ReadTextFile( GetInstalledFile( targetId, "bin/service" ) ) == "#!/bin/sh\necho " + product + " " + seq + "\n" &&
                         ReadTextFile( GetInstalledFile( targetId, "data/config.txt" ) ) == ConfigTextOf( product, sequence ) &&
                         ReadTextFile( GetInstalledFile( targetId, GUPTEST_CAFE "/men\xC3\xBC \xE2\x82\xAC.txt" ) ) == "pri\xC3\xA8re " + product + " " + seq;
    if ( !matches )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: the install of " << targetId << " does not hold " << product << " " << seq << ": " <<
            ReadTextFile( GetInstalledFile( targetId, "data/config.txt" ) ) );
    return matches;
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::WriteFakeSystemctl( void )
{
    const CORE::CString stateDir = CORE::CombinePath( m_root, "services" );
    const CORE::CString script = CORE::CombinePath( m_root, "fake systemctl" );
    const CORE::CString text =
        "#!/bin/sh\n"
        "S=\"" + stateDir + "\"\n"
        "if [ \"$1\" = \"--user\" ]; then shift; fi\n"
        "verb=$1; shift\n"
        "case $verb in\n"
        "  show)\n"
        "    while [ \"$1\" = \"-p\" ]; do shift 2; done\n"
        "    name=$1\n"
        "    if [ ! -f \"$S/$name.unit\" ]; then echo LoadState=not-found; echo ActiveState=inactive; echo MainPID=0; exit 0; fi\n"
        "    active=inactive; [ -f \"$S/$name.state\" ] && active=$(cat \"$S/$name.state\")\n"
        "    echo LoadState=loaded; echo ActiveState=$active; echo MainPID=0\n"
        "    ;;\n"
        "  start)\n"
        "    name=$1; echo \"start:$name\" >> \"$S/calls.log\"; echo active > \"$S/$name.state\"\n"
        "    ;;\n"
        "  stop)\n"
        "    name=$1; echo \"stop:$name\" >> \"$S/calls.log\"; echo inactive > \"$S/$name.state\"\n"
        "    ;;\n"
        "  print)\n"                                       // launchctl, which macOS has instead: <domain>/<name>
        "    name=${1##*/}\n"
        "    if [ ! -f \"$S/$name.unit\" ]; then exit 113; fi\n"
        "    if [ \"$(cat \"$S/$name.state\" 2>/dev/null)\" = active ]; then echo 'state = running'; else echo 'state = not running'; fi\n"
        "    ;;\n"
        "  kickstart)\n"
        "    name=${1##*/}; echo \"start:$name\" >> \"$S/calls.log\"; echo active > \"$S/$name.state\"\n"
        "    ;;\n"
        "  *) exit 3 ;;\n"
        "esac\n";
    if ( !WriteTextFile( script, text ) )
        return false;
    CORE::CResourceMetaData executable;
    executable.hasIsExecutable = true;
    executable.isExecutable = true;
    return CORE::SetFileMetaData( script, executable );
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::AddService( const CORE::CString& name, bool running )
{
    const CORE::CString stateDir = CORE::CombinePath( m_root, "services" );
    return WriteTextFile( CORE::CombinePath( stateDir, name + ".unit" ), "plain" ) &&
           WriteTextFile( CORE::CombinePath( stateDir, name + ".state" ), running ? "active\n" : "inactive\n" );
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::IsServiceRunning( const CORE::CString& name ) const
{
    return ReadTextFile( CORE::CombinePath( CORE::CombinePath( m_root, "services" ), name + ".state" ) ).StartsWith( "active" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CServiceWorld::GetControlCalls( void ) const
{
    const CORE::CString text = ReadTextFile( CORE::CombinePath( CORE::CombinePath( m_root, "services" ), "calls.log" ) );
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    CORE::CString calls;
    for ( size_t i=0; i<lines.size(); ++i )
        calls += ( calls.IsNULLOrEmpty() ? "" : "," ) + lines[ i ].Trim( true ).Trim( false );
    return calls;
}

/*-------------------------------------------------------------------------*/

void
CServiceWorld::ClearControlCalls( void )
{
    CORE::DeleteFile( CORE::CombinePath( CORE::CombinePath( m_root, "services" ), "calls.log" ) );
}

/*-------------------------------------------------------------------------*/

bool
CServiceWorld::WriteConfig( const SConfigSpec& spec )
{
    const CORE::CString key = spec.trustedKey.IsNULLOrEmpty() ? m_publicKeyHex : spec.trustedKey;
    const CORE::CString uri = spec.repositoryUri.IsNULLOrEmpty() ? GetRepositoryUri() : spec.repositoryUri;

    // a repository per product, all in the repository of the world
    CORE::CString::StringSet products;
    CORE::CString repositories;
    for ( size_t i=0; i<spec.targets.size(); ++i )
    {
        const STargetSpec& target = spec.targets[ i ];
        if ( !products.insert( target.product ).second )
            continue;
        repositories += CORE::CString( repositories.IsNULLOrEmpty() ? "" : "," ) +
            "{ \"id\": " + Json( "r" GUPTEST_CAFE "po-" + target.product ) + ", \"type\": \"patcher\", \"pointerUri\": " + Json( uri ) +
            ", \"product\": " + Json( target.product ) + ", \"channel\": \"stable\", \"trustedKeys\": " + Json( key ) +
            ", \"refreshIntervalMs\": " + CORE::ToString( spec.refreshIntervalMs ) + ", \"retryInitialMs\": " + CORE::ToString( spec.retryInitialMs ) +
            ", \"retryMaxMs\": " + CORE::ToString( spec.retryInitialMs * 4 ) + " }";
    }

    CORE::CString targets;
    for ( size_t i=0; i<spec.targets.size(); ++i )
    {
        const STargetSpec& target = spec.targets[ i ];
        CORE::CString::StringVector repositoryIds;
        repositoryIds.push_back( "r" GUPTEST_CAFE "po-" + target.product );
        targets += CORE::CString( 0 == i ? "" : "," ) +
            "{ \"id\": " + Json( target.id ) + ", \"installPath\": " + Json( GetInstallDir( target.id ) ) + ", \"repositories\": " + JsonList( repositoryIds ) +
            ", \"kind\": " + Json( target.serviceName.IsNULLOrEmpty() ? "none" : "service" ) + ", \"serviceName\": " + Json( target.serviceName ) +
            ", \"dependsOn\": " + JsonList( target.dependsOn ) + ", \"gracefulStopTimeoutMs\": 5000, \"startTimeoutMs\": 5000, \"policy\": " + Json( target.policy ) +
            ( target.forcePush.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"forcePush\": " + Json( target.forcePush ) ) +
            ", \"healthType\": " + Json( target.healthFile.IsNULLOrEmpty() ? "none" : "file" ) +
            ( target.healthFile.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"healthParams\": { \"relativePath\": " + Json( target.healthFile ) + " }" ) +
            ", \"healthTimeoutMs\": " + CORE::ToString( target.healthTimeoutMs ) + ", \"updateOnStart\": " + ( target.updateOnStart ? "true" : "false" ) +
            ( target.selfUpdate ? ", \"selfUpdate\": true" : CORE::CString::Empty ) +
            ( target.launch.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"launch\": " + target.launch ) +
            ( target.engineJson.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"engine\": " + target.engineJson ) + " }";
    }

    const CORE::CString json =
        "{ \"GUPPatchingService\": {\n"
        "  \"pulseIntervalMs\": 20,\n"
        "  \"shutdownApplyWaitMs\": 20000,\n"
        "  \"Pools\": { \"maxParallelPrepares\": 2, \"cpuPool\": \"gup.cpu\", \"ioPool\": \"gup.io\", \"jobPool\": \"gup.job\" },\n"
        "  \"Repositories\": [ " + repositories + " ],\n"
        "  \"Targets\": [ " + targets + " ],\n"
        "  \"ServiceControl\": { \"command\": " + Json( CORE::CombinePath( m_root, "fake systemctl" ) ) + ", \"scope\": \"system\" },\n"
        "  \"Health\": { \"httpEnabled\": " + ( spec.healthHttp ? "true" : "false" ) + ", \"bindAddress\": \"127.0.0.1\", \"port\": " + CORE::ToString( (UInt32) spec.healthPort ) +
        ", \"checkIntervalMs\": 100, \"stalenessMs\": 5000 },\n" +
        ( spec.hubSection.IsNULLOrEmpty() ? CORE::CString::Empty : "  \"Hub\": " + spec.hubSection + ",\n" ) +
        ( spec.selfUpdateSection.IsNULLOrEmpty() ? CORE::CString::Empty : "  \"SelfUpdate\": " + spec.selfUpdateSection + ",\n" ) +
        ( spec.contentUpdateSection.IsNULLOrEmpty() ? CORE::CString::Empty : "  \"contentUpdate\": " + spec.contentUpdateSection + ",\n" ) +
        "  \"Logging\": { \"minimalLogLevel\": 0 }\n"
        "} }\n";
    return WriteTextFile( m_configPath, json );
}

/*-------------------------------------------------------------------------*/

CORE::CProcess::TStringVector
CServiceWorld::Arguments( const char* verb, const CORE::CString& target )
{
    CORE::CProcess::TStringVector arguments;
    if ( GUCEF_NULL != verb && '\0' != verb[ 0 ] )
        arguments.push_back( verb );
    if ( !target.IsNULLOrEmpty() )
        arguments.push_back( target );
    arguments.push_back( "configPath=" + m_configPath );
    ++m_runs;
    arguments.push_back( "logFile=" + CORE::CombinePath( m_root, "run " + CORE::ToString( m_runs ) + " " + ( GUCEF_NULL != verb && '\0' != verb[ 0 ] ? verb : "service" ) + ".log" ) );
    return arguments;
}

/*-------------------------------------------------------------------------*/

Int32
CServiceWorld::Run( const char* verb, const CORE::CString& target, SToolRun& run )
{
    if ( !RunTool( Arguments( verb, target ), run ) )
        return -1000;
    return run.exitCode;
}

} /* namespace GupTest */

/*-------------------------------------------------------------------------*/
