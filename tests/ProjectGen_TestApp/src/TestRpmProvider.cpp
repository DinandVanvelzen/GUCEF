/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "ProjectGenRpmPackages_RepoMetadata.h"
#include "ProjectGenRpmPackages_CRpmPackageProvider.h"

#include "TestRpmProvider.h"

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

/*-------------------------------------------------------------------------*/

static bool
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

static const char* g_repomd =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<repomd xmlns=\"http://linux.duke.edu/metadata/repo\" xmlns:rpm=\"http://linux.duke.edu/metadata/rpm\">\n"
    "  <revision>1700000000</revision>\n"
    "  <data type=\"filelists\">\n"
    "    <checksum type=\"sha256\">1111</checksum>\n"
    "    <location href=\"repodata/filelists.xml.gz\"/>\n"
    "  </data>\n"
    "  <data type=\"primary\">\n"
    "    <checksum type=\"sha256\">ABCDEF0123</checksum>\n"
    "    <open-checksum type=\"sha256\">2222</open-checksum>\n"
    "    <location href=\"repodata/ab12-primary.xml.gz\"/>\n"
    "    <timestamp>1700000000</timestamp>\n"
    "  </data>\n"
    "</repomd>\n";

/*-------------------------------------------------------------------------*/

static CORE::CString
PrimaryPackage( const CORE::CString& name    ,
                const CORE::CString& arch    ,
                const CORE::CString& epoch   ,
                const CORE::CString& ver     ,
                const CORE::CString& rel     ,
                const CORE::CString& location,
                const CORE::CString& sha256  ,
                const CORE::CString& extra   )
{GUCEF_TRACE;

    // the provides of the package itself, unless the caller brings the list
    CORE::CString ownProvides = extra.HasSubstr( "rpm:provides" ) >= 0 ? CORE::CString::Empty :
           "    <rpm:provides>\n"
           "      <rpm:entry name=\"" + name + "\" flags=\"EQ\" epoch=\"" + epoch + "\" ver=\"" + ver + "\" rel=\"" + rel + "\"/>\n"
           "    </rpm:provides>\n";

    return "<package type=\"rpm\">\n"
           "  <name>" + name + "</name>\n"
           "  <arch>" + arch + "</arch>\n"
           "  <version epoch=\"" + epoch + "\" ver=\"" + ver + "\" rel=\"" + rel + "\"/>\n"
           "  <checksum type=\"sha256\" pkgid=\"YES\">" + sha256 + "</checksum>\n"
           "  <summary>" + name + "</summary>\n"
           "  <location href=\"" + location + "\"/>\n"
           "  <format>\n"
           "    <rpm:license>Apache-2.0</rpm:license>\n"
           + ownProvides + extra +
           "    <file>/opt/gucef/lib/lib" + name + ".so</file>\n"
           "  </format>\n"
           "</package>\n";
}

/*-------------------------------------------------------------------------*/

static CORE::CString
PrimaryDocument( const CORE::CString& packages )
{GUCEF_TRACE;

    return "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
           "<metadata xmlns=\"http://linux.duke.edu/metadata/common\" xmlns:rpm=\"http://linux.duke.edu/metadata/rpm\" packages=\"6\">\n" +
           packages + "</metadata>\n";
}

/*-------------------------------------------------------------------------*/

static const char* g_requiresAndModules =
    "    <rpm:requires>\n"
    "      <rpm:entry name=\"gucefcore\" flags=\"GE\" epoch=\"0\" ver=\"0.1.0\"/>\n"
    "      <rpm:entry name=\"libc.so.6()(64bit)\"/>\n"
    "      <rpm:entry name=\"rpmlib(CompressedFileNames)\" flags=\"LE\" epoch=\"0\" ver=\"3.0.4\" rel=\"1\"/>\n"
    "      <rpm:entry name=\"/bin/sh\"/>\n"
    "    </rpm:requires>\n";

/*-------------------------------------------------------------------------*/

static CORE::CString
SixPackagePrimary( void )
{GUCEF_TRACE;

    // two versions of gucefcore, a noarch package, a package of another architecture and a source package
    CORE::CString modules =
        "    <rpm:provides>\n"
        "      <rpm:entry name=\"gucefmt\" flags=\"EQ\" epoch=\"0\" ver=\"1\" rel=\"1\"/>\n"
        "      <rpm:entry name=\"gucef-module(gucefMT)\"/>\n"
        "      <rpm:entry name=\"gucefmt-abi-abc123\"/>\n"
        "    </rpm:provides>\n";

    return PrimaryDocument(
        PrimaryPackage( "gucefcore", "x86_64", "0", "0.1.0+100.gaaaa", "1", "Packages/gucefcore-old.rpm", "aa01", g_requiresAndModules ) +
        PrimaryPackage( "gucefcore", "x86_64", "0", "0.1.0+200.gbbbb", "1", "Packages/gucefcore-new.rpm", "aa02", "" ) +
        PrimaryPackage( "gucef-cmake-dev", "noarch", "0", "0.1.0", "1", "Packages/cmake-dev.rpm", "aa03", "" ) +
        PrimaryPackage( "gucefmt", "x86_64", "2", "1", "1", "Packages/gucefmt.rpm", "aa04", modules ) +
        PrimaryPackage( "gucefother", "aarch64", "0", "1", "1", "Packages/other.rpm", "aa05", "" ) +
        PrimaryPackage( "gucefcore", "src", "0", "0.1.0+300.gcccc", "1", "Packages/gucefcore.src.rpm", "aa06", "" ) );
}

/*-------------------------------------------------------------------------*/

template < typename TPackageVec >
static bool
HasPackage( const TPackageVec& packages, const CORE::CString& name, CPackageRecord& found )
{GUCEF_TRACE;

    for ( size_t i=0; i<packages.size(); ++i )
    {
        if ( packages[ i ].name == name )
        {
            found = packages[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Makes a repository in a local dir. The primary.xml is compressed with the gzip codec plugin (codecspluginZLIB) */
static bool
CreateLocalRepository( const CORE::CString& dir, const CORE::CString& primaryXml, bool correctChecksum )
{GUCEF_TRACE;

    CORE::CString repodata = CORE::CombinePath( dir, "repodata" );
    CORE::CString packages = CORE::CombinePath( dir, "Packages" );
    if ( !CORE::CreateDirs( repodata ) || !CORE::CreateDirs( packages ) )
        return false;

    CORE::CString primaryPath = CORE::CombinePath( repodata, "abcd-primary.xml" );
    if ( !CORE::WriteStringAsTextFile( primaryPath, primaryXml ) )
        return false;
    CORE::CString gzPath = primaryPath + ".gz";
    if ( !CIPackageProvider::CompressFileWithCodec( "gzip", primaryPath, gzPath ) )
        return false;
    CORE::DeleteFile( primaryPath );

    CORE::CString digest = CIPackageProvider::Sha256OfFile( gzPath );
    if ( digest.IsNULLOrEmpty() )
        return false;
    if ( !correctChecksum )
        digest = "0000" + digest.SubstrFromRange( 4, digest.Length() );

    CORE::CString repomd =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<repomd xmlns=\"http://linux.duke.edu/metadata/repo\">\n"
        "  <data type=\"primary\">\n"
        "    <checksum type=\"sha256\">" + digest + "</checksum>\n"
        "    <location href=\"repodata/abcd-primary.xml.gz\"/>\n"
        "  </data>\n"
        "</repomd>\n";
    return CORE::WriteStringAsTextFile( CORE::CombinePath( repodata, "repomd.xml" ), repomd );
}

/*-------------------------------------------------------------------------*/

void
PerformRpmProviderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RPM: versions are ordered the way rpm orders them" )
    try
    {
        using RPMPACKAGES::CompareVersions;
        ASSERT_TRUE( 0 == CompareVersions( "1.0-1", "1.0-1" ) );
        ASSERT_TRUE( 0 == CompareVersions( "0:1.0-1", "1.0-1" ) );
        ASSERT_TRUE( CompareVersions( "1.0-1", "1.0-2" ) < 0 );
        ASSERT_TRUE( CompareVersions( "1.10-1", "1.9-1" ) > 0 );
        ASSERT_TRUE( CompareVersions( "1.0.1-1", "1.0-1" ) > 0 );
        // the epoch comes before the version
        ASSERT_TRUE( CompareVersions( "1:0.1-1", "9.9-1" ) > 0 );
        // leading zeros do not count
        ASSERT_TRUE( 0 == CompareVersions( "1.01-1", "1.1-1" ) );
        // a tilde sorts before the release, a caret after it
        ASSERT_TRUE( CompareVersions( "1.0~rc1-1", "1.0-1" ) < 0 );
        ASSERT_TRUE( CompareVersions( "1.0^git1-1", "1.0-1" ) > 0 );
        ASSERT_TRUE( CompareVersions( "1.0^git1-1", "1.0.1-1" ) < 0 );
        // a number is newer than letters
        ASSERT_TRUE( CompareVersions( "1.0a-1", "1.0.1-1" ) < 0 );
        ASSERT_TRUE( CompareVersions( "1.0.a-1", "1.0.1-1" ) < 0 );
        // the versions of the packages of CI: the time of the commit decides
        ASSERT_TRUE( CompareVersions( "0.1.0+200.gbbbb-1", "0.1.0+100.gaaaa-1" ) > 0 );
        ASSERT_TRUE( CompareVersions( "0.1.0+1700000000.gabc-1", "0.0.0~scratch5.gabc-1" ) > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM: repomd.xml gives the location and the checksum of the primary metadata" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmRepomd" );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );
        CORE::CString path = CORE::CombinePath( dir, "repomd.xml" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, g_repomd ) );

        RPMPACKAGES::SRepoDataFile file;
        ASSERT_TRUE( RPMPACKAGES::ReadRepomd( path, "primary", file ) );
        ASSERT_TRUE( file.location == "repodata/ab12-primary.xml.gz" );
        ASSERT_TRUE( file.checksum == "sha256:abcdef0123" );

        ASSERT_TRUE( RPMPACKAGES::ReadRepomd( path, "filelists", file ) );
        ASSERT_TRUE( file.location == "repodata/filelists.xml.gz" );

        RPMPACKAGES::SRepoDataFile none;
        ASSERT_FALSE( RPMPACKAGES::ReadRepomd( path, "other", none ) );

        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "<notrepomd/>" ) );
        ASSERT_FALSE( RPMPACKAGES::ReadRepomd( path, "primary", none ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM: primary.xml gives the packages of the architecture, with dependencies, modules and checksums" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmPrimary" );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );
        CORE::CString path = CORE::CombinePath( dir, "primary.xml" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, SixPackagePrimary() ) );

        RPMPACKAGES::TPackageRecordVector packages;
        ASSERT_TRUE( RPMPACKAGES::ReadPrimary( path, "x86_64", packages ) );
        // source and other architectures are left out, noarch is in
        ASSERT_TRUE( 4 == packages.size() );

        CPackageRecord found;
        ASSERT_FALSE( HasPackage( packages, "gucefother", found ) );

        ASSERT_TRUE( HasPackage( packages, "gucef-cmake-dev", found ) );
        ASSERT_TRUE( found.version == "0.1.0-1" );
        ASSERT_TRUE( found.location == "Packages/cmake-dev.rpm" );

        // an epoch is part of the version
        ASSERT_TRUE( HasPackage( packages, "gucefmt", found ) );
        ASSERT_TRUE( found.version == "2:1-1" );
        ASSERT_TRUE( found.checksum == "sha256:aa04" );
        ASSERT_TRUE( found.modules.size() == 1 && found.modules.count( "gucefMT" ) == 1 );
        ASSERT_TRUE( found.provides.count( "gucefmt-abi-abc123" ) == 1 );
        // the package does not provide itself, and the module name is not a plain provide
        ASSERT_TRUE( found.provides.count( "gucefmt" ) == 0 );
        ASSERT_TRUE( found.provides.count( "gucef-module(gucefMT)" ) == 0 );

        // requirements: no rpm internals and no file paths
        RPMPACKAGES::TPackageRecordVector::const_iterator i = packages.begin();
        bool sawRequires = false;
        while ( i != packages.end() )
        {
            if ( (*i).name == "gucefcore" && (*i).version == "0.1.0+100.gaaaa-1" )
            {
                sawRequires = true;
                ASSERT_TRUE( (*i).dependencies.size() == 2 );
                ASSERT_TRUE( (*i).dependencies.count( "gucefcore" ) == 1 );
                ASSERT_TRUE( (*i).dependencies.count( "libc.so.6()(64bit)" ) == 1 );
            }
            ++i;
        }
        ASSERT_TRUE( sawRequires );

        // of the two versions of a package the newest is taken
        RPMPACKAGES::TPackageRecordVector newest = RPMPACKAGES::SelectNewest( packages );
        ASSERT_TRUE( 3 == newest.size() );
        ASSERT_TRUE( HasPackage( newest, "gucefcore", found ) );
        ASSERT_TRUE( found.version == "0.1.0+200.gbbbb-1" );
        ASSERT_TRUE( found.location == "Packages/gucefcore-new.rpm" );

        // a repository for another architecture
        RPMPACKAGES::TPackageRecordVector arm;
        ASSERT_TRUE( RPMPACKAGES::ReadPrimary( path, "aarch64", arm ) );
        ASSERT_TRUE( 2 == arm.size() );
        ASSERT_TRUE( HasPackage( arm, "gucefother", found ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM provider: resolves, fetches and verifies against a repository in a local dir" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmRepo" );
        CORE::CString work = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmRepoWork" );
        ASSERT_TRUE( CORE::CreateDirs( work ) );
        if ( CIPackageProvider::GetCompressionCodec( "gzip" ).IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestRpmProvider: Compression codec \"gzip\" is not registered; skipping local RPM repository test and continuing best effort" );
        }
        else
        if ( !CreateLocalRepository( dir, SixPackagePrimary(), true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestRpmProvider: external tool \"gzip\" is not available (or repository creation failed); skipping local RPM repository test and continuing best effort" );
        }
        else
        {
            CORE::CString newPackagePath = CORE::CombinePath( CORE::CombinePath( dir, "Packages" ), "gucefcore-new.rpm" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( newPackagePath, "not really an rpm" ) );

            RPMPACKAGES::CRpmPackageProvider provider;
            ASSERT_TRUE( provider.GetFeedType() == "rpm" );

            CPackageFeed feed;
            feed.name = "test";
            feed.type = "rpm";
            feed.attributes[ "Url" ] = dir;

            CPackageSnapshot snapshot;
            ASSERT_TRUE( provider.Resolve( feed, "", work, snapshot ) );
            ASSERT_TRUE( 3 == snapshot.packages.size() );
            CPackageRecord core;
            ASSERT_TRUE( HasPackage( snapshot.packages, "gucefcore", core ) );
            ASSERT_TRUE( core.version == "0.1.0+200.gbbbb-1" );

            // a repository has no snapshots to pick from
            CPackageSnapshot none;
            ASSERT_FALSE( provider.Resolve( feed, "someset", work, none ) );

            // fetch and verify: the checksum of the metadata says aa02, the file does not have it
            CORE::CString fetched = CORE::CombinePath( work, "fetched.rpm" );
            ASSERT_TRUE( provider.Fetch( feed, core, fetched ) );
            ASSERT_TRUE( CORE::FileExists( fetched ) );
            ASSERT_FALSE( provider.Verify( feed, core, fetched ) );
            core.checksum = "sha256:" + CIPackageProvider::Sha256OfFile( fetched );
            ASSERT_TRUE( provider.Verify( feed, core, fetched ) );

            // a package the repository does not have
            CPackageRecord missing = core;
            missing.location = "Packages/missing.rpm";
            ASSERT_FALSE( provider.Fetch( feed, missing, CORE::CombinePath( work, "missing.rpm" ) ) );

            // a repository whose metadata does not match its repomd.xml
            CORE::CString badDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmRepoBad" );
            ASSERT_TRUE( CreateLocalRepository( badDir, SixPackagePrimary(), false ) );
            CPackageFeed badFeed = feed;
            badFeed.attributes[ "Url" ] = badDir;
            CPackageSnapshot badSnapshot;
            ASSERT_FALSE( provider.Resolve( badFeed, "", work, badSnapshot ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RPM provider: resolves from a package set manifest" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmSets" );
        CORE::CString work = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_RpmSetsWork" );
        ASSERT_TRUE( CORE::CreateDirs( work ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "latest-rpm" ) ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "77" ) ) );
        CORE::CString manifest =
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<PackageSet Snapshot=\"77\" SourceRevision=\"abc\" Distribution=\"rpm\">\n"
            "  <Package Name=\"gucefcore\" Version=\"0.1.0+200.gbbbb-1\" Location=\"package/gucefcore/0.1.0+200.gbbbb-1/x86_64\" "
            "Checksum=\"sha256:aa02\" Modules=\"gucefCORE\" Depends=\"gucefmt;gucef-cmake-dev\" Provides=\"gucefcore-abi-1\" />\n"
            "  <Package Name=\"gucefmt\" Version=\"1-1\" Location=\"package/gucefmt/1-1/x86_64\" Checksum=\"sha256:aa04\" "
            "Modules=\"gucefMT\" Depends=\"\" Provides=\"\" Tool=\"true\" />\n"
            "</PackageSet>\n";
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( dir, "latest-rpm" ), "set-rpm.xml" ), manifest ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( dir, "77" ), "set-rpm.xml" ), manifest ) );

        RPMPACKAGES::CRpmPackageProvider provider;
        CPackageFeed feed;
        feed.name = "test";
        feed.type = "rpm";
        feed.attributes[ "Url" ] = "http://localhost/api/packages/owner/rpm";
        feed.attributes[ "SetUrl" ] = dir + "/{set}/set-rpm.xml";

        // the newest set, and one picked by id
        CPackageSnapshot snapshot;
        ASSERT_TRUE( provider.Resolve( feed, "", work, snapshot ) );
        ASSERT_TRUE( snapshot.id == "77" );
        ASSERT_TRUE( 2 == snapshot.packages.size() );
        CPackageRecord core;
        ASSERT_TRUE( HasPackage( snapshot.packages, "gucefcore", core ) );
        ASSERT_TRUE( core.checksum == "sha256:aa02" );
        ASSERT_TRUE( core.dependencies.size() == 2 );
        ASSERT_TRUE( core.modules.count( "gucefCORE" ) == 1 );

        CPackageSnapshot picked;
        ASSERT_TRUE( provider.Resolve( feed, "77", work, picked ) );
        ASSERT_TRUE( picked.id == "77" );

        CPackageSnapshot unknown;
        ASSERT_FALSE( provider.Resolve( feed, "78", work, unknown ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
