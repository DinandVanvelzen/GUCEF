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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#include "ProjectGenConanPackages_CConanPackageProvider.h"

#include "TestConanPackages.h"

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

static bool
HasPackage( const std::vector< CPackageRecord >& packages, const CORE::CString& name, CPackageRecord& found )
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

/** A package set as ci_package_set.py write-conan makes it: Conan references with recipe revision, package id and package revision */
static const char*
ConanSetManifest( void )
{GUCEF_TRACE;

    return
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<PackageSet Snapshot=\"88\" SourceRevision=\"abc\" Feed=\"conan\">\n"
        "  <Package Name=\"gucefcore\" Version=\"0.1.0+200.gbbbb\" "
        "Location=\"gucefcore/0.1.0+200.gbbbb#1a2b3c:9f8e7d6c5b4a#4d5e6f\" Checksum=\"conan-prev:4d5e6f\" "
        "Modules=\"gucefCORE\" Depends=\"gucefmt;gucef-cmake-dev\" Provides=\"\" />\n"
        "  <Package Name=\"gucefmt\" Version=\"0.1.0+200.gbbbb\" "
        "Location=\"gucefmt/0.1.0+200.gbbbb#7a8b9c:0123456789ab#cdef01\" Checksum=\"conan-prev:cdef01\" "
        "Modules=\"gucefMT\" Depends=\"\" Provides=\"\" Tool=\"true\" />\n"
        "</PackageSet>\n";
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/**
 *  A stand-in for the conan program. "conan cache save" makes a tgz with the reference (as pkglist.json) and
 *  p/h1/p with the files of a package and their conanmanifest.txt; "conan cache restore" unpacks it into the Conan home;
 *  "conan cache path" succeeds for the reference that was restored; "conan cache check-integrity" compares the files with
 *  the manifest. Every call is logged with the Conan home and the credentials it was given.
 */
static bool
WriteFakeConan( const CORE::CString& scriptPath, const CORE::CString& logPath )
{GUCEF_TRACE;

    CORE::CString script =
        "#!/bin/sh\n"
        "echo \"home=$CONAN_HOME args=$* user=$CONAN_LOGIN_USERNAME_TEST_FEED pw=$CONAN_PASSWORD_TEST_FEED noninteractive=$CONAN_NON_INTERACTIVE\" >> '" + logPath + "'\n"
        "case \"$1 $2\" in\n"
        "  \"remote remove\") mkdir -p \"$CONAN_HOME\"; exit 0;;\n"
        "  \"remote add\") mkdir -p \"$CONAN_HOME\" && echo '[]' > \"$CONAN_HOME/remotes.json\"; [ \"$4\" = \"test-feed\" ] && exit 0; exit 1;;\n"
        "  \"download \"*) [ \"$3\" = \"-r\" ] && [ \"$4\" = \"test-feed\" ] && exit 0; exit 1;;\n"
        "  \"cache save\")\n"
        "      t=$(mktemp -d) || exit 1\n"
        "      d=\"$t/p/h1/p\"\n"
        "      mkdir -p \"$d/lib/cmake\" \"$d/share/gucef/modules/gucefMT\" || exit 1\n"
        "      echo lib > \"$d/lib/libgucefMT.so\"\n"
        "      echo cmake > \"$d/lib/cmake/gucefMTConfig.cmake\"\n"
        "      echo xml > \"$d/share/gucef/modules/gucefMT/ModuleInfo.xml\"\n"
        "      ( cd \"$d\" && echo 1700000000 && for f in lib/cmake/gucefMTConfig.cmake lib/libgucefMT.so share/gucef/modules/gucefMT/ModuleInfo.xml; do echo \"$f: $(md5sum < \"$f\" | cut -d' ' -f1)\"; done ) > \"$t/manifest\" || exit 1\n"
        "      mv \"$t/manifest\" \"$d/conanmanifest.txt\" && echo \"$3\" > \"$t/pkglist.json\" || exit 1\n"
        "      tar -czf \"$5\" -C \"$t\" pkglist.json p; r=$?; rm -rf \"$t\"; exit $r;;\n"
        "  \"cache restore\")\n"
        "      mkdir -p \"$CONAN_HOME\" && tar -xzf \"$3\" -C \"$CONAN_HOME\" || exit 1\n"
        "      cp \"$CONAN_HOME/pkglist.json\" \"$CONAN_HOME/restored\"; exit $?;;\n"
        "  \"cache path\") [ \"$(cat \"$CONAN_HOME/restored\" 2>/dev/null)\" = \"$3\" ] && exit 0; exit 1;;\n"
        "  \"cache check-integrity\")\n"
        "      d=\"$CONAN_HOME/p/h1/p\"\n"
        "      tail -n +2 \"$d/conanmanifest.txt\" | while IFS= read -r line; do\n"
        "          [ \"$(md5sum < \"$d/${line%%: *}\" | cut -d' ' -f1)\" = \"${line##*: }\" ] || exit 1\n"
        "      done; exit $?;;\n"
        "esac\n"
        "exit 1\n";
    if ( !CORE::WriteStringAsTextFile( scriptPath, script ) )
        return false;
    std::vector< CORE::CString > args;
    args.push_back( "+x" );
    args.push_back( scriptPath );
    return CIPackageProvider::RunProgram( "chmod", args );
}

/** Runs a shell command with three arguments, $1 to $3 */
static bool
RunShell( const char* command, const CORE::CString& a1, const CORE::CString& a2, const CORE::CString& a3 )
{GUCEF_TRACE;

    std::vector< CORE::CString > args;
    args.push_back( "-c" );
    args.push_back( command );
    args.push_back( "shell" );
    args.push_back( a1 );
    args.push_back( a2 );
    args.push_back( a3 );
    return CIPackageProvider::RunProgram( "sh", args );
}

#endif

/*-------------------------------------------------------------------------*/

/** The md5 of a text in lower case hex */
static CORE::CString
Md5Hex( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::UInt8 digest[ 16 ];
    CORE::md5fromstring( text.C_String(), digest );
    return CORE::Base16Encode( digest, 16 ).Lowercase();
}

/*-------------------------------------------------------------------------*/

void
PerformConanPackagesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Conan provider: resolves a package set manifest with Conan references" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanSets" );
        CORE::CString work = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanSetsWork" );
        ASSERT_TRUE( CORE::CreateDirs( work ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "latest-conan" ) ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "88" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( dir, "latest-conan" ), "set-conan.xml" ), ConanSetManifest() ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( CORE::CombinePath( dir, "88" ), "set-conan.xml" ), ConanSetManifest() ) );

        CONANPACKAGES::CConanPackageProvider provider;
        ASSERT_TRUE( provider.GetFeedType() == "conan" );

        CPackageFeed feed;
        feed.name = "test";
        feed.type = "conan";
        feed.attributes[ "Url" ] = "http://localhost/api/packages/owner/conan";

        // a Conan remote has no list of what belongs together: without a set there is nothing to resolve
        CPackageSnapshot none;
        ASSERT_FALSE( provider.Resolve( feed, "", work, none ) );

        feed.attributes[ "SetUrl" ] = dir + "/{set}/set-conan.xml";
        CPackageSnapshot snapshot;
        ASSERT_TRUE( provider.Resolve( feed, "", work, snapshot ) );
        ASSERT_TRUE( snapshot.id == "88" );
        ASSERT_TRUE( 2 == snapshot.packages.size() );

        CPackageRecord core;
        ASSERT_TRUE( HasPackage( snapshot.packages, "gucefcore", core ) );
        ASSERT_TRUE( core.version == "0.1.0+200.gbbbb" );
        ASSERT_TRUE( core.location == "gucefcore/0.1.0+200.gbbbb#1a2b3c:9f8e7d6c5b4a#4d5e6f" );
        ASSERT_TRUE( core.checksum == "conan-prev:4d5e6f" );
        ASSERT_TRUE( core.modules.count( "gucefCORE" ) == 1 );
        ASSERT_TRUE( core.dependencies.size() == 2 );
        ASSERT_TRUE( core.dependencies.count( "gucef-cmake-dev" ) == 1 );
        ASSERT_FALSE( core.isBuildTool );

        CPackageRecord mt;
        ASSERT_TRUE( HasPackage( snapshot.packages, "gucefmt", mt ) );
        ASSERT_TRUE( mt.isBuildTool );
        ASSERT_TRUE( provider.GetPackageFileName( mt ) == "gucefmt_0.1.0+200.gbbbb.conan.tgz" );

        CPackageSnapshot picked;
        ASSERT_TRUE( provider.Resolve( feed, "88", work, picked ) );
        ASSERT_TRUE( picked.id == "88" );

        CPackageSnapshot unknown;
        ASSERT_FALSE( provider.Resolve( feed, "89", work, unknown ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package providers: URLs, absolute paths and drive letter paths are not joined to the base of a feed" )
    try
    {
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "https://host/pool/a.deb" ) );
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "file:///dir/a.deb" ) );
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "/dir/a.deb" ) );
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "C:\\dir\\a.deb" ) );
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "d:/dir/a.deb" ) );
        ASSERT_TRUE( CIPackageProvider::IsAbsoluteLocation( "\\\\server\\share\\a.deb" ) );
        ASSERT_FALSE( CIPackageProvider::IsAbsoluteLocation( "pool/a.deb" ) );
        ASSERT_FALSE( CIPackageProvider::IsAbsoluteLocation( "a.deb" ) );
        ASSERT_FALSE( CIPackageProvider::IsAbsoluteLocation( "1:/not-a-drive" ) );
        ASSERT_FALSE( CIPackageProvider::IsAbsoluteLocation( "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Conan provider: the conan-prev checksum has to name the package revision of the reference" )
    try
    {
        CONANPACKAGES::CConanPackageProvider provider;
        CPackageFeed feed;
        feed.name = "test";
        feed.type = "conan";

        // the checksum disagrees with the reference: refused before conan is asked anything
        CPackageRecord package;
        package.name = "gucefmt";
        package.version = "0.1.0+200.gbbbb";
        package.location = "gucefmt/0.1.0+200.gbbbb#7a8b9c:0123456789ab#cdef01";
        package.checksum = "conan-prev:ffffff";
        CORE::CString noFile = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanNoSuchFile.tgz" );
        ASSERT_FALSE( provider.Verify( feed, package, noFile ) );

        package.checksum = "conan-prev:";
        ASSERT_FALSE( provider.Verify( feed, package, noFile ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Conan provider: Describe reports the layout of an unpacked prefix" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanDescribe" );
        CORE::DeleteDir( dir, true );
        CORE::CString prefix = CORE::CombinePath( dir, CONANPACKAGES::CConanPackageProvider::GetPrefixDirName() );
        CORE::CString moduleDir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefix, "share" ), "gucef" ), "modules" ), "gucefMT" );
        ASSERT_TRUE( CORE::CreateDirs( moduleDir ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( prefix, "lib" ) ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( prefix, "plugins" ) ) );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( prefix, "debug" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( moduleDir, "ModuleInfo.xml" ), "<ModuleInfoEntry/>" ) );

        CONANPACKAGES::CConanPackageProvider provider;
        CPackageFeed feed;
        CPackageContent content;
        ASSERT_TRUE( provider.Describe( feed, dir, content ) );
        ASSERT_TRUE( content.cmakePrefixDirs.count( prefix ) == 1 );
        ASSERT_TRUE( content.runtimeLibraryDirs.count( CORE::CombinePath( prefix, "lib" ) ) == 1 );
        ASSERT_TRUE( content.runtimeLibraryDirs.count( CORE::CombinePath( prefix, "plugins" ) ) == 1 );
        ASSERT_TRUE( content.debugSymbolDirs.count( CORE::CombinePath( prefix, "debug" ) ) == 1 );
        ASSERT_TRUE( content.moduleDefinitionFiles.count( CORE::CombinePath( moduleDir, "ModuleInfo.xml" ) ) == 1 );

        // nothing unpacked: nothing to report, and no failure
        CPackageContent empty;
        ASSERT_TRUE( provider.Describe( feed, CORE::CombinePath( dir, "nothing-here" ), empty ) );
        ASSERT_TRUE( empty.cmakePrefixDirs.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    GUCEF_TESTFW_TESTCASE( "Conan provider: fetches, verifies and unpacks with a conan stand-in" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanFake" );
        CORE::DeleteDir( dir, true );
        CORE::CString downloads = CORE::CombinePath( dir, "downloads" );
        CORE::CString unpacked = CORE::CombinePath( dir, "unpacked" );
        ASSERT_TRUE( CORE::CreateDirs( downloads ) );
        ASSERT_TRUE( CORE::CreateDirs( unpacked ) );

        CORE::CString fake = CORE::CombinePath( dir, "fake-conan.sh" );
        CORE::CString log = CORE::CombinePath( dir, "calls.log" );
        ASSERT_TRUE( WriteFakeConan( fake, log ) );

        CORE::SetEnv( "GUCEF_TESTAPP_CONAN_TOKEN", "test-token-value" );

        CONANPACKAGES::CConanPackageProvider provider;
        CPackageFeed feed;
        feed.name = "test";
        feed.type = "conan";
        feed.attributes[ "Url" ] = "http://localhost/api/packages/owner/conan";
        feed.attributes[ "Remote" ] = "test-feed";
        feed.attributes[ "Conan" ] = fake;
        feed.attributes[ "User" ] = "tester";
        feed.attributes[ "TokenEnvVar" ] = "GUCEF_TESTAPP_CONAN_TOKEN";

        // the package revision of the files the stand-in packs, as Conan computes it from the manifest
        const CORE::CString manifestLines = "lib/cmake/gucefMTConfig.cmake: " + Md5Hex( "cmake\n" ) + "\n"
                                            "lib/libgucefMT.so: " + Md5Hex( "lib\n" ) + "\n"
                                            "share/gucef/modules/gucefMT/ModuleInfo.xml: " + Md5Hex( "xml\n" ) + "\n";
        const CORE::CString prev = Md5Hex( manifestLines );

        CPackageRecord package;
        package.name = "gucefmt";
        package.version = "0.1.0+200.gbbbb";
        package.location = "gucefmt/0.1.0+200.gbbbb#7a8b9c:0123456789ab#" + prev;
        package.checksum = "conan-prev:" + prev;

        CORE::CString archive = CORE::CombinePath( downloads, provider.GetPackageFileName( package ) );
        ASSERT_TRUE( provider.Fetch( feed, package, archive ) );
        ASSERT_TRUE( CORE::FileExists( archive ) );
        ASSERT_TRUE( provider.Verify( feed, package, archive ) );

        // the credentials went to the conan processes only, this process never had them
        ASSERT_TRUE( CORE::GetEnv( "CONAN_PASSWORD_TEST_FEED" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CORE::GetEnv( "CONAN_HOME" ).IsNULLOrEmpty() );

        // an archive with a file changed after its manifest was made is refused
        CORE::CString tamperDir = CORE::CombinePath( dir, "tamper" );
        CORE::CString tampered = CORE::CombinePath( downloads, "tampered.conan.tgz" );
        ASSERT_TRUE( RunShell( "mkdir -p \"$1\" && tar -xzf \"$2\" -C \"$1\" && echo evil > \"$1/p/h1/p/lib/libgucefMT.so\" && "
                               "tar -czf \"$3\" -C \"$1\" pkglist.json p", tamperDir, archive, tampered ) );
        ASSERT_FALSE( provider.Verify( feed, package, tampered ) );

        // so is one whose manifest was made again to match the changed file: it is not the manifest of the revision
        CORE::DeleteDir( tamperDir, true );
        ASSERT_TRUE( RunShell( "mkdir -p \"$1\" && tar -xzf \"$2\" -C \"$1\" && cd \"$1/p/h1/p\" && echo evil > lib/libgucefMT.so && "
                               "( echo 1700000001; for f in lib/cmake/gucefMTConfig.cmake lib/libgucefMT.so share/gucef/modules/gucefMT/ModuleInfo.xml; "
                               "do echo \"$f: $(md5sum < $f | cut -d' ' -f1)\"; done ) > ../m && mv ../m conanmanifest.txt && "
                               "tar -czf \"$3\" -C \"$1\" pkglist.json p", tamperDir, archive, tampered ) );
        ASSERT_FALSE( provider.Verify( feed, package, tampered ) );

        // and one with a member that leaves the Conan home is not given to conan at all
        CORE::DeleteDir( tamperDir, true );
        CORE::DeleteFile( "/tmp/gucef_conan_escape_probe" );
        ASSERT_TRUE( RunShell( "mkdir -p \"$1/x\" \"$1/y/p/h1/link\" && tar -xzf \"$2\" -C \"$1/x\" && ln -s /tmp \"$1/x/p/h1/link\" && "
                               "echo x > \"$1/y/p/h1/link/gucef_conan_escape_probe\" && tar -cf \"$1/t.tar\" -C \"$1/x\" pkglist.json p && "
                               "tar -rf \"$1/t.tar\" -C \"$1/y\" p/h1/link/gucef_conan_escape_probe && gzip -c \"$1/t.tar\" > \"$3\"",
                               tamperDir, archive, tampered ) );
        ASSERT_FALSE( provider.Verify( feed, package, tampered ) );
        ASSERT_FALSE( CORE::FileExists( "/tmp/gucef_conan_escape_probe" ) );
        CORE::DeleteDir( tamperDir, true );
        CORE::DeleteFile( tampered );

        // an archive of another package revision is refused
        CPackageRecord other = package;
        other.location = "gucefmt/0.1.0+200.gbbbb#7a8b9c:0123456789ab#aaaaaa";
        ASSERT_TRUE( other.location != package.location );
        other.checksum = "conan-prev:aaaaaa";
        ASSERT_FALSE( provider.Verify( feed, other, archive ) );

        ASSERT_TRUE( provider.Unpack( feed, package, archive, unpacked ) );
        CORE::CString prefix = CORE::CombinePath( unpacked, "conan" );
        CORE::CString libDir = CORE::CombinePath( prefix, "lib" );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( libDir, "libgucefMT.so" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( libDir, "cmake" ), "gucefMTConfig.cmake" ) ) );
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( unpacked, ".conan-gucefmt" ) ) );

        // the Conan home is private to the feed, the credentials go through the environment, and nothing is asked
        CORE::CString calls;
        ASSERT_TRUE( CORE::LoadTextFileAsString( log, calls ) );
        ASSERT_TRUE( calls.HasSubstr( "home=" + CORE::CombinePath( downloads, ".conan-downloads" ) ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "user=tester pw=test-token-value" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "noninteractive=1" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "args=download " + package.location + " -r test-feed" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "args=remote remove conancenter" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "args=remote add --force test-feed http://localhost/api/packages/owner/conan" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "args=cache save " + package.location ) >= 0 );

        // the stand-in refuses a remote it does not know: the download fails
        CPackageFeed wrongRemote = feed;
        wrongRemote.attributes[ "Remote" ] = "other-feed";
        ASSERT_FALSE( provider.Fetch( wrongRemote, package, CORE::CombinePath( downloads, "wrong.conan.tgz" ) ) );

        // a conan that is not there
        CPackageFeed noConan = feed;
        noConan.attributes[ "Conan" ] = CORE::CombinePath( dir, "no-such-conan" );
        ASSERT_FALSE( provider.Fetch( noConan, package, CORE::CombinePath( downloads, "none.conan.tgz" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */
}

/*-------------------------------------------------------------------------*/
