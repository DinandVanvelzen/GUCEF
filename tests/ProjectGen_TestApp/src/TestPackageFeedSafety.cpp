/*
 *  ProjectGen_TestApp: Tests of ProjectGen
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

#include <stdio.h>
#include <string>
#include <vector>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#include "gucefProjectGen_CScratchGeneration.h"
#define GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#endif /* GUCEF_PROJECTGEN_CSCRATCHGENERATION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "ProjectGenRpmPackages_RepoMetadata.h"
#include "ProjectGenRpmPackages_CRpmPackageProvider.h"

#include "TestPackageFeedSafety.h"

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
using namespace GUCEF::PROJECTGEN;

namespace {

/*-------------------------------------------------------------------------*/

bool
EnsureXmlCodecIsAvailable( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal* coreGlobal = CORE::CCoreGlobal::Instance();
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr xmlCodec;
    if ( coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false ) )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    #endif

    CORE::CPluginControl& pluginControl = coreGlobal->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
    return coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false );
}

/*-------------------------------------------------------------------------*/

/** A cpio archive of the newc format, entry by entry */
class CNewcWriter
{
    public:

    std::string bytes;

    void Add( const std::string& name, CORE::UInt32 mode, const std::string& data )
    {
        char header[ 111 ];
        sprintf( header, "070701%08X%08X%08X%08X%08X%08X%08X%08X%08X%08X%08X%08X%08X",
                 ++m_inode, mode, 0u, 0u, 1u, 0u, (unsigned int) data.size(), 0u, 0u, 0u, 0u, (unsigned int) name.size() + 1, 0u );
        bytes.append( header, 110 );
        bytes.append( name );
        bytes.push_back( '\0' );
        Pad();
        bytes.append( data );
        Pad();
    }

    void File( const std::string& name, const std::string& data ) { Add( name, 0100644, data ); }
    void Dir( const std::string& name ) { Add( name, 0040755, std::string() ); }
    void Link( const std::string& name, const std::string& target ) { Add( name, 0120777, target ); }

    bool Write( const CORE::CString& path )
    {
        Add( "TRAILER!!!", 0, std::string() );
        FILE* file = fopen( path.C_String(), "wb" );
        if ( GUCEF_NULL == file )
            return false;
        const bool written = bytes.size() == fwrite( bytes.data(), 1, bytes.size(), file );
        fclose( file );
        return written;
    }

    CNewcWriter( void ) : bytes(), m_inode( 0 ) {}

    private:

    void Pad( void ) { while ( 0 != bytes.size() % 4 ) bytes.push_back( '\0' ); }

    unsigned int m_inode;
};

/*-------------------------------------------------------------------------*/

bool
CheckNewc( CNewcWriter& archive, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !archive.Write( path ) )
        return false;
    return RPMPACKAGES::CheckCpioArchive( path, problem );
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** Runs a shell command with two arguments, $1 and $2 */
bool
RunShell( const char* command, const CORE::CString& a1, const CORE::CString& a2 )
{GUCEF_TRACE;

    std::vector< CORE::CString > args;
    args.push_back( "-c" );
    args.push_back( command );
    args.push_back( "shell" );
    args.push_back( a1 );
    args.push_back( a2 );
    return CIPackageProvider::RunProgram( "sh", args );
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for curl, found first on the path: it logs every argument as ARG:<arg>, the content of a header file given
 *  as --header @<file> as HEADER:<content>, and writes "fetched" to the --output file
 */
bool
WriteFakeCurl( const CORE::CString& dir, const CORE::CString& logPath )
{GUCEF_TRACE;

    CORE::CString script =
        "#!/bin/sh\n"
        "log='" + logPath + "'\n"
        "out=''\n"
        "while [ $# -gt 0 ]; do\n"
        "  echo \"ARG:$1\" >> \"$log\"\n"
        "  case \"$1\" in\n"
        "    --output) out=\"$2\"; echo \"ARG:$2\" >> \"$log\"; shift;;\n"
        "    --header) echo \"ARG:$2\" >> \"$log\"; case \"$2\" in @*) echo \"HEADER:$(cat \"${2#@}\")\" >> \"$log\";; esac; shift;;\n"
        "  esac\n"
        "  shift\n"
        "done\n"
        "[ -n \"$out\" ] && echo fetched > \"$out\"\n"
        "exit 0\n";
    CORE::CString scriptPath = CORE::CombinePath( dir, "curl" );
    if ( !CORE::CreateDirs( dir ) || !CORE::WriteStringAsTextFile( scriptPath, script ) )
        return false;
    std::vector< CORE::CString > args;
    args.push_back( "+x" );
    args.push_back( scriptPath );
    return CIPackageProvider::RunProgram( "chmod", args );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadLog( const CORE::CString& logPath )
{GUCEF_TRACE;

    CORE::CString content;
    CORE::LoadTextFileAsString( logPath, content );
    return content;
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackageFeedSafetyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Package feeds: the origin of a URL is its scheme, host and port, and only the servers of a feed get its token" )
    try
    {
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://Feed.Example.org/repo/x.rpm" ) == "https://feed.example.org:443" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "http://feed.example.org" ) == "http://feed.example.org:80" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "HTTPS://feed.example.org:8443/x?y#z" ) == "https://feed.example.org:8443" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://feed.example.org:443/x" ) == "https://feed.example.org:443" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "sparse+https://index.example.org/" ) == "https://index.example.org:443" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://[::1]:8080/x" ) == "https://[::1]:8080" );
        // user info is not the host
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://feed.example.org@attacker.example.net/x" ) == "https://attacker.example.net:443" );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://feed.example.org\\@attacker.example.net/x" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "ftp://feed.example.org/x" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "file:///etc/passwd" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "/etc/passwd" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://feed.example.org:99999/" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https://feed.example.org:8a/" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CIPackageProvider::GetUrlOrigin( "https:///x" ).IsNULLOrEmpty() );

        CPackageFeed feed;
        feed.name = "test";
        feed.attributes[ "Url" ] = "https://feed.example.org/repo";
        feed.attributes[ "SetUrl" ] = "https://sets.example.org/{set}/set.xml";
        ASSERT_TRUE( CIPackageProvider::IsTokenOrigin( feed, "https://feed.example.org/repo/Packages/a.rpm" ) );
        ASSERT_TRUE( CIPackageProvider::IsTokenOrigin( feed, "https://FEED.example.org:443/other/path" ) );
        ASSERT_TRUE( CIPackageProvider::IsTokenOrigin( feed, "https://sets.example.org/88/set.xml" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "https://attacker.example.net/repo/a.rpm" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "http://feed.example.org/repo/a.rpm" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "https://feed.example.org:8443/repo/a.rpm" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "https://feed.example.org.attacker.example.net/a.rpm" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "https://feed.example.org@attacker.example.net/a.rpm" ) );
        feed.attributes[ "TokenOrigins" ] = "https://cdn.example.org;https://other.example.org:8443";
        ASSERT_TRUE( CIPackageProvider::IsTokenOrigin( feed, "https://cdn.example.org/blobs/a.rpm" ) );
        ASSERT_TRUE( CIPackageProvider::IsTokenOrigin( feed, "https://other.example.org:8443/a.rpm" ) );
        ASSERT_FALSE( CIPackageProvider::IsTokenOrigin( feed, "https://other.example.org/a.rpm" ) );

        ASSERT_TRUE( CIPackageProvider::IsRemoteFeed( feed ) );
        CPackageFeed local;
        local.attributes[ "Url" ] = "/srv/repo";
        ASSERT_FALSE( CIPackageProvider::IsRemoteFeed( local ) );
        local.attributes[ "Url" ] = "file:///srv/repo";
        ASSERT_FALSE( CIPackageProvider::IsRemoteFeed( local ) );
        local.attributes[ "SetUrl" ] = "https://sets.example.org/{set}/set.xml";
        ASSERT_TRUE( CIPackageProvider::IsRemoteFeed( local ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Package feeds: a feed whose metadata names another host does not send the token there, and local locations of a feed on a server are refused" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_FeedSafety" );
        CORE::DeleteDir( dir, true );
        CORE::CString binDir = CORE::CombinePath( dir, "bin" );
        CORE::CString log = CORE::CombinePath( dir, "curl.log" );
        CORE::CString work = CORE::CombinePath( dir, "work" );
        ASSERT_TRUE( CORE::CreateDirs( work ) );
        ASSERT_TRUE( WriteFakeCurl( binDir, log ) );

        const CORE::CString oldPath = CORE::GetEnv( "PATH" );
        CORE::SetEnv( "PATH", binDir + ":" + oldPath );
        CORE::SetEnv( "GUCEF_TESTAPP_FEED_TOKEN", "feed-secret-5150" );

        RPMPACKAGES::CRpmPackageProvider provider;
        CPackageFeed feed;
        feed.name = "test";
        feed.type = "rpm";
        feed.attributes[ "Url" ] = "https://feed.example.org/repo";
        feed.attributes[ "TokenEnvVar" ] = "GUCEF_TESTAPP_FEED_TOKEN";

        CPackageRecord package;
        package.name = "gucefmt";
        package.version = "1-1";

        // a location of the feed itself: the token is sent, the URL is the value of --url, only http and https
        package.location = "Packages/gucefmt.rpm";
        CORE::CString dest = CORE::CombinePath( work, "a.rpm" );
        CORE::DeleteFile( log );
        bool fetched = provider.Fetch( feed, package, dest );
        CORE::CString calls = ReadLog( log );
        ASSERT_TRUE( fetched );
        ASSERT_TRUE( calls.HasSubstr( "HEADER:Authorization: token feed-secret-5150" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "ARG:--url\nARG:https://feed.example.org/repo/Packages/gucefmt.rpm\n" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "ARG:--proto\nARG:=http,https\n" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "ARG:--proto-redir\nARG:=http,https\n" ) >= 0 );
        // the header file is gone again
        ASSERT_FALSE( CORE::FileExists( dest + ".auth" ) );

        // metadata that names another host: fetched without the token
        package.location = "https://attacker.example.net/gucefmt.rpm";
        CORE::DeleteFile( log );
        fetched = provider.Fetch( feed, package, dest );
        calls = ReadLog( log );
        ASSERT_TRUE( fetched );
        ASSERT_TRUE( calls.HasSubstr( "ARG:https://attacker.example.net/gucefmt.rpm" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "HEADER:" ) < 0 );
        ASSERT_TRUE( calls.HasSubstr( "feed-secret-5150" ) < 0 );
        ASSERT_TRUE( calls.HasSubstr( "--header" ) < 0 );

        // nor to the same host over another scheme or port
        package.location = "http://feed.example.org/repo/gucefmt.rpm";
        CORE::DeleteFile( log );
        ASSERT_TRUE( provider.Fetch( feed, package, dest ) );
        ASSERT_TRUE( ReadLog( log ).HasSubstr( "feed-secret-5150" ) < 0 );

        // a host the feed names as one of its own gets it
        feed.attributes[ "TokenOrigins" ] = "https://cdn.example.org";
        package.location = "https://cdn.example.org/blobs/gucefmt.rpm";
        CORE::DeleteFile( log );
        ASSERT_TRUE( provider.Fetch( feed, package, dest ) );
        ASSERT_TRUE( ReadLog( log ).HasSubstr( "HEADER:Authorization: token feed-secret-5150" ) >= 0 );
        feed.attributes.erase( "TokenOrigins" );

        // local paths and file URLs of the metadata of a feed on a server are refused, curl is not even started
        CORE::CString localFile = CORE::CombinePath( dir, "local-secret.txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( localFile, "local secret" ) );
        const char* localLocations[] = { "file://", "", "file://localhost" };
        for ( int i=0; i<3; ++i )
        {
            package.location = CORE::CString( localLocations[ i ] ) + localFile;
            CORE::DeleteFile( log );
            CORE::DeleteFile( dest );
            ASSERT_FALSE( provider.Fetch( feed, package, dest ) );
            ASSERT_FALSE( CORE::FileExists( dest ) );
            ASSERT_FALSE( CORE::FileExists( log ) );
        }
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, "-o/tmp/x", dest ) );
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, "ftp://feed.example.org/a.rpm", dest ) );
        ASSERT_FALSE( CORE::FileExists( log ) );

        // unless the feed says local locations are fine
        feed.attributes[ "AllowLocalLocations" ] = "true";
        package.location = localFile;
        ASSERT_TRUE( provider.Fetch( feed, package, dest ) );
        CORE::CString copied;
        ASSERT_TRUE( CORE::LoadTextFileAsString( dest, copied ) && copied == "local secret" );
        feed.attributes.erase( "AllowLocalLocations" );

        // a local SetUrl is configuration: what is in its dir is got, nothing outside it
        CORE::CString setsDir = CORE::CombinePath( dir, "sets" );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( setsDir, "7" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( setsDir, "7" ), "set.xml" ), "set" ) );
        feed.attributes[ "SetUrl" ] = setsDir + "/{set}/set.xml";
        CORE::DeleteFile( dest );
        ASSERT_TRUE( CIPackageProvider::FetchUrl( feed, setsDir + "/7/set.xml", dest ) );
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, setsDir + "/../local-secret.txt", dest ) );
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, setsDir + "/7/../../local-secret.txt", dest ) );
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, localFile, dest ) );
        ASSERT_FALSE( CIPackageProvider::FetchUrl( feed, setsDir, dest ) );
        feed.attributes.erase( "SetUrl" );

        // a feed in a local dir reads local files
        CPackageFeed localFeed;
        localFeed.name = "local";
        localFeed.type = "rpm";
        localFeed.attributes[ "Url" ] = dir;
        package.location = "local-secret.txt";
        CORE::DeleteFile( dest );
        ASSERT_TRUE( provider.Fetch( localFeed, package, dest ) );

        CORE::SetEnv( "PATH", oldPath );
        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

    GUCEF_TESTFW_TESTCASE( "Package feeds: archive member names that leave the dir or go through a link are refused" )
    try
    {
        std::vector< CORE::CString > names;
        CORE::CString problem;
        names.push_back( "pkglist.json" );
        names.push_back( "p/" );
        names.push_back( "p/h1/" );
        names.push_back( "p/h1/p/lib/libx.so" );
        names.push_back( "./p/h1/p/conanmanifest.txt" );
        ASSERT_TRUE( CIPackageProvider::ValidateArchiveMemberNames( names, problem ) );

        std::vector< CORE::CString > bad = names;
        bad.push_back( "/etc/passwd" );
        ASSERT_FALSE( CIPackageProvider::ValidateArchiveMemberNames( bad, problem ) );
        bad = names;
        bad.push_back( "p/../../outside" );
        ASSERT_FALSE( CIPackageProvider::ValidateArchiveMemberNames( bad, problem ) );
        bad = names;
        bad.push_back( "C:/Windows/x" );
        ASSERT_FALSE( CIPackageProvider::ValidateArchiveMemberNames( bad, problem ) );
        bad = names;
        bad.push_back( "p\\..\\..\\x" );
        ASSERT_FALSE( CIPackageProvider::ValidateArchiveMemberNames( bad, problem ) );
        // a member that is not a dir with a member below it: a link to write through
        bad = names;
        bad.push_back( "p/h1/link" );
        bad.push_back( "p/h1/link/x" );
        ASSERT_FALSE( CIPackageProvider::ValidateArchiveMemberNames( bad, problem ) );
        // a name with ".." in it that is not a part of its own is fine
        std::vector< CORE::CString > dots = names;
        dots.push_back( "p/a..b/c" );
        ASSERT_TRUE( CIPackageProvider::ValidateArchiveMemberNames( dots, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM provider: a payload is only unpacked when its members and links stay in the dir" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmPayload" );
        CORE::DeleteDir( dir, true );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );
        CORE::CString path = CORE::CombinePath( dir, "payload.cpio" );

        CNewcWriter good;
        good.Dir( "./opt" );
        good.Dir( "./opt/gucef" );
        good.Dir( "./opt/gucef/lib" );
        good.File( "./opt/gucef/lib/libx.so.1", "binary" );
        good.Link( "./opt/gucef/lib/libx.so", "libx.so.1" );
        good.Link( "./opt/gucef/lib/share", "../share" );
        ASSERT_TRUE( CheckNewc( good, path ) );

        CNewcWriter absoluteLink;
        absoluteLink.File( "./opt/gucef/lib/libx.so.1", "binary" );
        absoluteLink.Link( "./opt/gucef/lib/evil", "/etc/passwd" );
        ASSERT_FALSE( CheckNewc( absoluteLink, path ) );

        CNewcWriter upLink;
        upLink.Link( "./opt/gucef/up", "../../../etc" );
        ASSERT_FALSE( CheckNewc( upLink, path ) );

        CNewcWriter absoluteName;
        absoluteName.File( "/etc/cron.d/evil", "x" );
        ASSERT_FALSE( CheckNewc( absoluteName, path ) );

        CNewcWriter upName;
        upName.File( "./opt/../../outside", "x" );
        ASSERT_FALSE( CheckNewc( upName, path ) );

        CNewcWriter throughLink;
        throughLink.Link( "./opt/gucef/lib", "../gucef2" );
        throughLink.File( "./opt/gucef/lib/x", "x" );
        ASSERT_FALSE( CheckNewc( throughLink, path ) );

        CNewcWriter device;
        device.Add( "./dev/null", 0020666, std::string() );
        ASSERT_FALSE( CheckNewc( device, path ) );

        // cut off before its end
        CNewcWriter truncated;
        truncated.File( "./opt/gucef/lib/libx.so.1", "binary" );
        ASSERT_TRUE( truncated.Write( path ) );
        CORE::CString problem;
        FILE* file = fopen( path.C_String(), "wb" );
        if ( GUCEF_NULL != file )
        {
            fwrite( truncated.bytes.data(), 1, truncated.bytes.size() - 130, file );
            fclose( file );
        }
        ASSERT_FALSE( RPMPACKAGES::CheckCpioArchive( path, problem ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "not cpio at all" ) );
        ASSERT_FALSE( RPMPACKAGES::CheckCpioArchive( path, problem ) );
        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "RPM provider: unpacks an rpm, and refuses one with a link out of the dir" )
    try
    {
        std::vector< CORE::CString > probe;
        probe.push_back( "-c" );
        probe.push_back( "command -v rpmbuild && command -v rpm2cpio && command -v cpio" );
        if ( CIPackageProvider::RunProgram( "sh", probe ) )
        {
            CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmBuild" );
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            // $2 is the target of the link in the package
            const char* build =
                "cd \"$1\" && mkdir -p top/SPECS && cat > top/SPECS/t.spec <<EOF\n"
                "Name: gucefsafety\nVersion: 1\nRelease: 1\nSummary: test\nLicense: Apache-2.0\nBuildArch: noarch\n"
                "%description\ntest\n"
                "%install\nmkdir -p %{buildroot}/opt/gucef/lib\necho binary > %{buildroot}/opt/gucef/lib/libx.so.1\n"
                "ln -s $2 %{buildroot}/opt/gucef/lib/libx.so\n"
                "%files\n/opt/gucef/lib/libx.so.1\n/opt/gucef/lib/libx.so\n"
                "EOF\n"
                "rpmbuild -bb --quiet --define \"_topdir $1/top\" --define '__os_install_post %{nil}' top/SPECS/t.spec >/dev/null 2>&1 && "
                "cp top/RPMS/noarch/gucefsafety-1-1.noarch.rpm package.rpm";

            RPMPACKAGES::CRpmPackageProvider provider;
            CPackageFeed feed;
            feed.name = "test";
            feed.type = "rpm";
            CPackageRecord package;
            package.name = "gucefsafety";
            package.version = "1-1";

            CORE::CString goodDir = CORE::CombinePath( dir, "good" );
            ASSERT_TRUE( CORE::CreateDirs( goodDir ) );
            if ( RunShell( build, goodDir, "libx.so.1" ) )
            {
                CORE::CString unpacked = CORE::CombinePath( goodDir, "unpacked" );
                ASSERT_TRUE( provider.Unpack( feed, package, CORE::CombinePath( goodDir, "package.rpm" ), unpacked ) );
                ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( unpacked, "opt/gucef/lib/libx.so.1" ) ) );
                ASSERT_TRUE( CORE::IsSymbolicLink( CORE::CombinePath( unpacked, "opt/gucef/lib/libx.so" ) ) );
                ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( goodDir, "package.rpm.cpio" ) ) );

                CORE::CString badDir = CORE::CombinePath( dir, "bad" );
                ASSERT_TRUE( CORE::CreateDirs( badDir ) );
                ASSERT_TRUE( RunShell( build, badDir, "/etc/passwd" ) );
                CORE::CString badUnpacked = CORE::CombinePath( badDir, "unpacked" );
                ASSERT_FALSE( provider.Unpack( feed, package, CORE::CombinePath( badDir, "package.rpm" ), badUnpacked ) );
                ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( badUnpacked, "opt/gucef/lib/libx.so.1" ) ) );
                ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( badDir, "package.rpm.cpio" ) ) );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageFeedSafety: rpmbuild did not make the test package, the unpack of a real rpm is not tested" );
            }
            CORE::DeleteDir( dir, true );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM provider: primary metadata without a sha256 in repomd.xml is refused unless the feed allows it, and bzip2 is read" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmNoChecksum" );
        CORE::CString work = CORE::CombinePath( dir, "work" );
        CORE::DeleteDir( dir, true );
        CORE::CString repodata = CORE::CombinePath( dir, "repodata" );
        ASSERT_TRUE( CORE::CreateDirs( repodata ) && CORE::CreateDirs( work ) );

        CORE::CString primary =
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<metadata xmlns=\"http://linux.duke.edu/metadata/common\" xmlns:rpm=\"http://linux.duke.edu/metadata/rpm\" packages=\"1\">\n"
            "<package type=\"rpm\">\n"
            "  <name>gucefmt</name>\n"
            "  <arch>x86_64</arch>\n"
            "  <version epoch=\"0\" ver=\"1\" rel=\"1\"/>\n"
            "  <checksum type=\"sha256\" pkgid=\"YES\">aa01</checksum>\n"
            "  <location href=\"Packages/gucefmt.rpm\"/>\n"
            "  <format><rpm:provides><rpm:entry name=\"gucefmt\"/></rpm:provides></format>\n"
            "</package>\n"
            "</metadata>\n";
        CORE::CString primaryPath = CORE::CombinePath( repodata, "ab-primary.xml" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( primaryPath, primary ) );
        std::vector< CORE::CString > args;
        args.push_back( "-f" );
        args.push_back( primaryPath );
        if ( !CIPackageProvider::RunProgram( "bzip2", args ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackageFeedSafety: external tool \"bzip2\" is not available; skipping bzip2 RPM metadata test and continuing best effort" );
        }
        else
        {
            CORE::CString digest = CIPackageProvider::Sha256OfFile( primaryPath + ".bz2" );

            CORE::CString repomdPath = CORE::CombinePath( repodata, "repomd.xml" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( repomdPath,
                "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                "<repomd xmlns=\"http://linux.duke.edu/metadata/repo\">\n"
                "  <data type=\"primary\">\n"
                "    <location href=\"repodata/ab-primary.xml.bz2\"/>\n"
                "  </data>\n"
                "</repomd>\n" ) );

            RPMPACKAGES::CRpmPackageProvider provider;
            CPackageFeed feed;
            feed.name = "test";
            feed.type = "rpm";
            feed.attributes[ "Url" ] = dir;
            CPackageSnapshot refused;
            ASSERT_FALSE( provider.Resolve( feed, "", work, refused ) );

            feed.attributes[ "AllowUnverifiedMetadata" ] = "true";
            CPackageSnapshot allowed;
            ASSERT_TRUE( provider.Resolve( feed, "", work, allowed ) );
            ASSERT_TRUE( 1 == allowed.packages.size() );

            // with the checksum, in upper case as some tools write it, it is read without the feed allowing anything
            ASSERT_TRUE( CORE::WriteStringAsTextFile( repomdPath,
                "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                "<repomd xmlns=\"http://linux.duke.edu/metadata/repo\">\n"
                "  <data type=\"primary\">\n"
                "    <checksum type=\"SHA256\">" + digest.Uppercase() + "</checksum>\n"
                "    <location href=\"repodata/ab-primary.xml.bz2\"/>\n"
                "  </data>\n"
                "</repomd>\n" ) );
            feed.attributes.erase( "AllowUnverifiedMetadata" );
            CPackageSnapshot verified;
            ASSERT_TRUE( provider.Resolve( feed, "", work, verified ) );
            ASSERT_TRUE( 1 == verified.packages.size() );
        }
        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package feeds: the SHA-256 of a file of more than 4 GiB is the one of all of it" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_Sha256Large" );
        CORE::DeleteDir( dir, true );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );

        CORE::CString small = CORE::CombinePath( dir, "abc.txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( small, "abc" ) );
        ASSERT_TRUE( CIPackageProvider::Sha256OfFile( small ) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" );

        // sparse: 4 GiB of zeros and then text, which a hash that wraps around at 4 GiB reads as zeros again
        CORE::CString large = CORE::CombinePath( dir, "large.bin" );
        if ( RunShell( "truncate -s 4294967296 \"$1\" && printf 'the end of a large file' >> \"$1\"", large, CORE::CString::Empty ) )
        {
            std::vector< CORE::CString > args;
            args.push_back( large );
            std::string output;
            if ( CIPackageProvider::RunProgramForOutput( "sha256sum", args, CORE::CStringMap(), output ) )
            {
                ASSERT_TRUE( output.size() >= 64 );
                if ( output.size() >= 64 )
                {
                    ASSERT_TRUE( CIPackageProvider::Sha256OfFile( large ) == CORE::CString( output.substr( 0, 64 ) ) );
                }
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackageFeedSafety: external tool \"sha256sum\" is not available; skipping large-file sha256 comparison and continuing best effort" );
            }
        }
        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

    GUCEF_TESTFW_TESTCASE( "Package feeds: paths from packages are escaped for a quoted CMake argument" )
    try
    {
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "feed/prefix/opt/gucef" ) == "feed/prefix/opt/gucef" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "a\"b" ) == "a\\\"b" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "${CMAKE_COMMAND}" ) == "\\${CMAKE_COMMAND}" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "a\\b" ) == "a\\\\b" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "a;b" ) == "a\\;b" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "a\nb" ) == "a\\nb" );
        ASSERT_TRUE( CPackageManager::EscapeCMakeQuotedArgument( "x\" )\nexecute_process( COMMAND rm )\n#" ) ==
                     "x\\\" )\\nexecute_process( COMMAND rm )\\n#" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ScratchGeneration: only a scratch dir that is one is emptied, and it is not where the output goes" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        const CORE::CString base = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ScratchSafety" );
        CORE::DeleteDir( base, true );
        const CORE::CString rootDir = CORE::CombinePath( base, "tree" );
        const CORE::CString scratchDir = CORE::CombinePath( base, "scratch" );
        const CORE::CString moduleDir = CORE::CombinePath( rootDir, "LibA" );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( moduleDir, "src" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( moduleDir, "src/a.cpp" ), "/* source */\n" ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( moduleDir, "ModuleInfo.xml" ),
            "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" ?>\n"
            "<ModuleInfoEntry>\n"
            "    <Module Name=\"LibA\" Platform=\"All\" Type=\"SharedLibrary\" />\n"
            "</ModuleInfoEntry>\n" ) );

        CORE::CDataNode config( "ProjectGenerator" );
        CORE::CDataNode* platformDefs = config.AddChild( "PlatformDefinitions" );
        CORE::CDataNode* linux64 = platformDefs->AddChild( "linux64" );
        linux64->SetAttribute( "Aliases", "linux;linuxlike" );
        linux64->SetAttribute( "PlatformDirs", "linux64;linux" );
        CORE::CValueList params;
        params.Set( "projectName", "ScratchSafety" );

        PROJECTGEN::CIncrementalProjectInfo incremental;
        PROJECTGEN::TStringVector rootDirs;
        rootDirs.push_back( rootDir );
        incremental.SetConfig( config );
        incremental.SetParams( params );
        incremental.SetRootDirs( rootDirs );
        ASSERT_TRUE( incremental.Initialize() );

        CORE::CString::StringVector generators;
        generators.push_back( "xml" );
        PROJECTGEN::CScratchGeneration scratch;
        PROJECTGEN::CScratchGenerationResult result;
        CORE::CString problem;

        // a dir with files that is not a scratch dir: refused, and everything stays
        const CORE::CString foreignFile = CORE::CombinePath( scratchDir, "important.txt" );
        ASSERT_TRUE( CORE::CreateDirs( scratchDir ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( foreignFile, "keep me" ) );
        // CValueList::Set() adds a value to those of the key: every case gets its own copy of params
        CORE::CValueList generatorParams = params;
        generatorParams.Set( "outputDir", CORE::CombinePath( base, "out" ) );
        ASSERT_FALSE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "not a scratch dir" ) >= 0 );
        ASSERT_TRUE( CORE::FileExists( foreignFile ) );

        // the output dir in the scratch dir, or the scratch dir in the output dir: refused
        CORE::DeleteFile( foreignFile );
        generatorParams = params;
        generatorParams.Set( "outputDir", CORE::CombinePath( scratchDir, "out" ) );
        ASSERT_FALSE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "output dir" ) >= 0 );
        generatorParams = params;
        generatorParams.Set( "outputDir", base );
        ASSERT_FALSE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "output dir" ) >= 0 );
        generatorParams = params;
        generatorParams.Set( "outputDir", scratchDir );
        ASSERT_FALSE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );

        // an empty dir becomes a scratch dir, marked as one, and is emptied the next time
        generatorParams = params;
        generatorParams.Set( "outputDir", CORE::CombinePath( base, "out" ) );
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( scratchDir, ".projectgen-scratch" ) ) );
        const CORE::CString leftOver = CORE::CombinePath( scratchDir, "left-over.txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( leftOver, "old" ) );
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_FALSE( CORE::FileExists( leftOver ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( scratchDir, ".projectgen-scratch" ) ) );

        // a dir that does not exist yet is made and marked
        CORE::DeleteDir( scratchDir, true );
        ASSERT_TRUE( scratch.Generate( incremental, generatorParams, generators, scratchDir, result, problem ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( scratchDir, ".projectgen-scratch" ) ) );
        CORE::DeleteDir( base, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
