/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#include "gucefProjectGen_CPackageProviderManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCargoPackages.h"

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

/** Loads the plugin if its provider is not registered yet and gives the provider */
static PROJECTGEN::CPackageProviderLease
GetCargoProvider( void )
{GUCEF_TRACE;

    PROJECTGEN::CPackageProviderManager& manager = PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager();
    PROJECTGEN::CPackageProviderLease provider = manager.GetPackageProvider( "cargo" );
    if ( GUCEF_NULL != provider )
        return provider;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/ProjectGenCargoPackages_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/ProjectGenCargoPackages";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/ProjectGenCargoPackages";
    CORE::CString secondPluginPath = "$MODULEDIR$/ProjectGenCargoPackages_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
    return manager.GetPackageProvider( "cargo" );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTestFile( const CORE::CString& path, const CORE::CString& content )
{GUCEF_TRACE;

    return CORE::CreateDirs( CORE::StripFilename( path ) ) && CORE::WriteStringAsTextFile( path, content );
}

/*-------------------------------------------------------------------------*/

/** Where the index file of a crate is in a sparse registry */
static CORE::CString
IndexPathOf( const CORE::CString& registryDir, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::UInt32 length = name.ByteSize() - 1;
    if ( length == 1 ) return CORE::CombinePath( CORE::CombinePath( registryDir, "1" ), name );
    if ( length == 2 ) return CORE::CombinePath( CORE::CombinePath( registryDir, "2" ), name );
    if ( length == 3 ) return CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( registryDir, "3" ), name.SubstrFromRange( 0, 1 ) ), name );
    return CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( registryDir, name.SubstrFromRange( 0, 2 ) ), name.SubstrFromRange( 2, 4 ) ), name );
}

/*-------------------------------------------------------------------------*/

/**
 *  Makes a crate archive of the files in sourceDir/<name>-<version> as registry/crates/<name>-<version>.crate and gives
 *  the line that the index has for it
 */
static bool
MakeCrate( const CORE::CString& sourceDir   ,
           const CORE::CString& registryDir ,
           const CORE::CString& name        ,
           const CORE::CString& version     ,
           const CORE::CString& depsJson    ,
           bool yanked                      ,
           CORE::CString& indexLine         )
{GUCEF_TRACE;

    CORE::CString crateFile = CORE::CombinePath( CORE::CombinePath( registryDir, "crates" ), name + "-" + version + ".crate" );
    if ( !CORE::CreateDirs( CORE::StripFilename( crateFile ) ) )
        return false;
    std::vector< CORE::CString > args;
    args.push_back( "-czf" ); args.push_back( crateFile ); args.push_back( "-C" ); args.push_back( sourceDir ); args.push_back( name + "-" + version );
    if ( !PROJECTGEN::CIPackageProvider::RunProgram( "tar", args ) )
        return false;
    CORE::CString checksum = PROJECTGEN::CIPackageProvider::Sha256OfFile( crateFile );
    indexLine = "{\"name\":\"" + name + "\",\"vers\":\"" + version + "\",\"deps\":[" + depsJson + "],\"cksum\":\"" + checksum +
                "\",\"features\":{},\"yanked\":" + ( yanked ? "true" : "false" ) + ",\"links\":null,\"v\":2}\n";
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Dep( const CORE::CString& name, const CORE::CString& req, const CORE::CString& extra )
{GUCEF_TRACE;

    return "{\"name\":\"" + name + "\",\"req\":\"" + req + "\",\"features\":[],\"optional\":false,\"default_features\":true,\"target\":null,\"kind\":\"normal\"" + extra + "}";
}

/*-------------------------------------------------------------------------*/

/**
 *  Makes a registry in rootDir/registry:
 *      gucefdemo 1.2.0, 1.3.0 and 1.4.0 (yanked). 1.3.0 needs hel ^0.2, an optional crate, a dev crate and a crate
 *                 for one target only. It has a CMake package and the gucef metadata
 *      hel        0.2.5, 0.3.0: a Rust library with a C interface (cdylib) which has headers and a lib of cargo build,
 *                 and the dependency x >=1.0, <2
 *      x          1.0.0, 1.9.0, 2.0.0
 */
static bool
CreateCargoTestRegistry( const CORE::CString& rootDir )
{GUCEF_TRACE;

    CORE::DeleteDir( rootDir, true );
    CORE::CString sourceDir = CORE::CombinePath( rootDir, "sources" );
    CORE::CString registryDir = CORE::CombinePath( rootDir, "registry" );
    CORE::CString line;
    CORE::CString demoIndex, helIndex, xIndex;

    const char* demoVersions[] = { "1.2.0", "1.3.0", "1.4.0" };
    for ( int i=0; i<3; ++i )
    {
        CORE::CString version = demoVersions[ i ];
        CORE::CString dir = CORE::CombinePath( sourceDir, "gucefdemo-" + version );
        if ( !WriteTestFile( CORE::CombinePath( dir, "Cargo.toml" ),
                 "[package]\n"
                 "name = \"gucefdemo\"\n"
                 "version = \"" + version + "\"\n"
                 "\n"
                 "[package.metadata.gucef]\n"
                 "module = \"gucefDemo\"\n"
                 "include-dirs = [\"include\"]   # headers\n"
                 "lib-dirs = [\n"
                 "    \"lib\",\n"
                 "]\n"
                 "runtime-lib-dirs = [\"lib\", \"../outside\"]\n"
                 "cmake-prefix = \".\"\n"
                 "module-info = [\"share/gucef/modules/gucefDemo/ModuleInfo.xml\"]\n"
                 "build-files-dir = \"share/gucef\"\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( dir, "include" ), "demo.h" ), "/* header */\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( dir, "lib" ), "libgucefDemo.so" ), "not a library\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "lib" ), "cmake" ), "gucefDemo" ), "gucefDemoConfig.cmake" ), "# config\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "share" ), "gucef" ), "modules" ), "gucefDemo" ), "ModuleInfo.xml" ), "<ModuleInfoEntry />\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "share" ), "gucef" ), "projects" ), "readme.txt" ), "build files\n" ) )
            return false;
        CORE::CString deps;
        if ( version == "1.3.0" )
        {
            deps = Dep( "hel", "^0.2", "" ) + "," +
                   Dep( "optionalcrate", "^1", "" ).ReplaceSubstr( "\"optional\":false", "\"optional\":true" ) + "," +
                   Dep( "devcrate", "^1", "" ).ReplaceSubstr( "\"normal\"", "\"dev\"" ) + "," +
                   Dep( "targetcrate", "^1", "" ).ReplaceSubstr( "\"target\":null", "\"target\":\"cfg(windows)\"" );
        }
        if ( !MakeCrate( sourceDir, registryDir, "gucefdemo", version, deps, version == "1.4.0", line ) )
            return false;
        demoIndex += line;
    }

    const char* helVersions[] = { "0.2.5", "0.3.0" };
    for ( int i=0; i<2; ++i )
    {
        CORE::CString version = helVersions[ i ];
        CORE::CString dir = CORE::CombinePath( sourceDir, "hel-" + version );
        if ( !WriteTestFile( CORE::CombinePath( dir, "Cargo.toml" ),
                 "[package]\nname = \"hel\"\nversion = \"" + version + "\"\n\n[lib]\ncrate-type = [\"cdylib\", \"staticlib\"]\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( dir, "include" ), "hel.h" ), "/* cbindgen */\n" ) ||
             !WriteTestFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "target" ), "release" ), "libhel.so" ), "not a library\n" ) )
            return false;
        if ( !MakeCrate( sourceDir, registryDir, "hel", version, Dep( "x", ">=1.0, <2", "" ), false, line ) )
            return false;
        helIndex += line;
    }

    const char* xVersions[] = { "1.0.0", "1.9.0", "2.0.0" };
    for ( int i=0; i<3; ++i )
    {
        CORE::CString version = xVersions[ i ];
        CORE::CString dir = CORE::CombinePath( sourceDir, "x-" + version );
        if ( !WriteTestFile( CORE::CombinePath( dir, "Cargo.toml" ), "[package]\nname = \"x\"\nversion = \"" + version + "\"\n" ) )
            return false;
        if ( !MakeCrate( sourceDir, registryDir, "x", version, "", false, line ) )
            return false;
        xIndex += line;
    }

    return WriteTestFile( IndexPathOf( registryDir, "gucefdemo" ), demoIndex ) &&
           WriteTestFile( IndexPathOf( registryDir, "hel" ), helIndex ) &&
           WriteTestFile( IndexPathOf( registryDir, "x" ), xIndex ) &&
           WriteTestFile( CORE::CombinePath( registryDir, "config.json" ),
                          "{\"dl\":\"" + CORE::CombinePath( registryDir, "crates" ) + "/{crate}-{version}.crate\",\"api\":\"http://localhost/\"}\n" );
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CPackageFeed
MakeFeed( const CORE::CString& registryDir, const CORE::CString& crates )
{GUCEF_TRACE;

    PROJECTGEN::CPackageFeed feed;
    feed.name = "cargotest";
    feed.type = "cargo";
    feed.attributes[ "Url" ] = "sparse+" + registryDir;
    if ( !crates.IsNULLOrEmpty() )
        feed.attributes[ "Crates" ] = crates;
    return feed;
}

/*-------------------------------------------------------------------------*/

static const PROJECTGEN::CPackageRecord*
FindPackage( const PROJECTGEN::CPackageSnapshot& snapshot, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<snapshot.packages.size(); ++i )
        if ( snapshot.packages[ i ].name == name )
            return &snapshot.packages[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
PerformCargoPackageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "CargoPackages" );

    CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_CargoPackages" );
    CORE::CString registryDir = CORE::CombinePath( rootDir, "registry" );
    CORE::CString workDir = CORE::CombinePath( rootDir, "work" );

    GUCEF_TESTFW_TESTCASE( "Cargo packages: the plugin registers a provider for the cargo feed type" )
    try
    {
        PROJECTGEN::CPackageProviderLease provider = GetCargoProvider();
        ASSERT_TRUE( GUCEF_NULL != provider );
        ASSERT_TRUE( provider->GetFeedType() == "cargo" );
        ASSERT_TRUE( CreateCargoTestRegistry( rootDir ) );
        ASSERT_TRUE( CORE::CreateDirs( workDir ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PROJECTGEN::CPackageProviderLease provider = GetCargoProvider();
    if ( GUCEF_NULL == provider )
        return;

    GUCEF_TESTFW_TESTCASE( "Cargo packages: the newest version that is not yanked is taken, with the newest dependencies that fit" )
    try
    {
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( MakeFeed( registryDir, "gucefdemo" ), "", workDir, snapshot ) );

        // 1.4.0 is yanked. hel 0.3.0 does not fit ^0.2. x 2.0.0 does not fit >=1.0, <2. Optional, dev and target crates are not needed
        ASSERT_TRUE( snapshot.packages.size() == 3 );
        const PROJECTGEN::CPackageRecord* demo = FindPackage( snapshot, "gucefdemo" );
        const PROJECTGEN::CPackageRecord* hel = FindPackage( snapshot, "hel" );
        const PROJECTGEN::CPackageRecord* x = FindPackage( snapshot, "x" );
        ASSERT_TRUE( GUCEF_NULL != demo && GUCEF_NULL != hel && GUCEF_NULL != x );
        ASSERT_TRUE( demo->version == "1.3.0" );
        ASSERT_TRUE( hel->version == "0.2.5" );
        ASSERT_TRUE( x->version == "1.9.0" );
        ASSERT_TRUE( demo->location == "gucefdemo/1.3.0" );
        ASSERT_TRUE( demo->checksum.StartsWith( "sha256:" ) && demo->checksum.ByteSize() == 7+64+1 );
        ASSERT_TRUE( demo->dependencies.size() == 1 && demo->dependencies.find( "hel" ) != demo->dependencies.end() );
        ASSERT_TRUE( hel->dependencies.size() == 1 && hel->dependencies.find( "x" ) != hel->dependencies.end() );
        ASSERT_TRUE( x->dependencies.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cargo packages: crates are named by the feed requirements as well, and a name is looked up in any case" )
    try
    {
        PROJECTGEN::CPackageFeed feed = MakeFeed( registryDir, "" );
        PROJECTGEN::CPackageFeed::SRequirement requirement;
        requirement.packageName = "X";
        feed.requirements.push_back( requirement );
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( feed, "", workDir, snapshot ) );
        ASSERT_TRUE( snapshot.packages.size() == 1 );
        ASSERT_TRUE( snapshot.packages[ 0 ].name == "x" );
        ASSERT_TRUE( snapshot.packages[ 0 ].version == "2.0.0" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cargo packages: a feed without crates, an unknown crate and a snapshot id without a set are errors" )
    try
    {
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_FALSE( provider->Resolve( MakeFeed( registryDir, "" ), "", workDir, snapshot ) );
        ASSERT_FALSE( provider->Resolve( MakeFeed( registryDir, "nonexistent" ), "", workDir, snapshot ) );
        ASSERT_FALSE( provider->Resolve( MakeFeed( registryDir, "../x" ), "", workDir, snapshot ) );
        ASSERT_FALSE( provider->Resolve( MakeFeed( registryDir, "x" ), "someset", workDir, snapshot ) );
        ASSERT_TRUE( snapshot.packages.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cargo packages: download, verify, unpack and describe what a crate offers to a C++ build" )
    try
    {
        CORE::CString downloadDir = CORE::CombinePath( rootDir, "download" );
        CORE::CString packagesDir = CORE::CombinePath( rootDir, "packages" );
        ASSERT_TRUE( CORE::CreateDirs( downloadDir ) );
        ASSERT_TRUE( CORE::CreateDirs( packagesDir ) );

        PROJECTGEN::CPackageFeed feed = MakeFeed( registryDir, "gucefdemo" );
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( feed, "", workDir, snapshot ) );
        for ( size_t i=0; i<snapshot.packages.size(); ++i )
        {
            const PROJECTGEN::CPackageRecord& package = snapshot.packages[ i ];
            CORE::CString file = CORE::CombinePath( downloadDir, provider->GetPackageFileName( package ) );
            ASSERT_TRUE( file.EndsWith( ".crate" ) );
            ASSERT_TRUE( provider->Fetch( feed, package, file ) );
            ASSERT_TRUE( provider->Verify( feed, package, file ) );
            ASSERT_TRUE( provider->Unpack( feed, package, file, packagesDir ) );
        }

        // a changed archive does not pass
        PROJECTGEN::CPackageRecord tampered = *FindPackage( snapshot, "x" );
        tampered.checksum = "sha256:0000000000000000000000000000000000000000000000000000000000000000";
        ASSERT_FALSE( provider->Verify( feed, tampered, CORE::CombinePath( downloadDir, provider->GetPackageFileName( tampered ) ) ) );

        PROJECTGEN::CPackageContent content;
        ASSERT_TRUE( provider->Describe( feed, packagesDir, content ) );

        CORE::CString demoDir = CORE::CombinePath( packagesDir, "gucefdemo-1.3.0" );
        CORE::CString helDir = CORE::CombinePath( packagesDir, "hel-0.2.5" );

        // gucefdemo: the CMake package it has, its libraries, its module definition and its build files
        ASSERT_TRUE( content.cmakePrefixDirs.find( demoDir ) != content.cmakePrefixDirs.end() );
        ASSERT_TRUE( content.runtimeLibraryDirs.find( CORE::CombinePath( demoDir, "lib" ) ) != content.runtimeLibraryDirs.end() );
        ASSERT_TRUE( content.moduleDefinitionFiles.size() == 1 );
        ASSERT_TRUE( content.moduleDefinitionFiles.find( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( demoDir, "share" ), "gucef" ), "modules" ), "gucefDemo" ), "ModuleInfo.xml" ) ) != content.moduleDefinitionFiles.end() );
        ASSERT_TRUE( content.buildFilesDir == CORE::CombinePath( CORE::CombinePath( demoDir, "share" ), "gucef" ) );
        // a path that leaves the crate is ignored
        ASSERT_TRUE( content.runtimeLibraryDirs.size() == 2 );

        // hel: a cdylib without metadata: the library of cargo build and a CMake package made for it
        CORE::CString releaseDir = CORE::CombinePath( CORE::CombinePath( helDir, "target" ), "release" );
        ASSERT_TRUE( content.runtimeLibraryDirs.find( releaseDir ) != content.runtimeLibraryDirs.end() );
        CORE::CString generatedPrefix = CORE::CombinePath( CORE::CombinePath( packagesDir, ".gucef-cargo" ), "hel-0.2.5" );
        ASSERT_TRUE( content.cmakePrefixDirs.find( generatedPrefix ) != content.cmakePrefixDirs.end() );
        CORE::CString config;
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( generatedPrefix, "lib" ), "cmake" ), "hel" ), "helConfig.cmake" ), config, true, "\n" ) );
        ASSERT_TRUE( config.HasSubstr( "add_library(hel INTERFACE IMPORTED)" ) >= 0 );
        ASSERT_TRUE( config.HasSubstr( CORE::CombinePath( helDir, "include" ) ) >= 0 );
        ASSERT_TRUE( config.HasSubstr( "NAMES hel" ) >= 0 );
        ASSERT_TRUE( config.HasSubstr( releaseDir ) >= 0 );

        // x offers nothing
        ASSERT_TRUE( content.cmakePrefixDirs.size() == 2 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cargo packages: an archive without Cargo.toml is not unpacked" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::CombinePath( rootDir, "bad" ), "bad-1.0.0" );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( dir, "readme.txt" ), "no manifest\n" ) );
        CORE::CString archive = CORE::CombinePath( rootDir, "bad-1.0.0.crate" );
        std::vector< CORE::CString > args;
        args.push_back( "-czf" ); args.push_back( archive ); args.push_back( "-C" ); args.push_back( CORE::CombinePath( rootDir, "bad" ) ); args.push_back( "bad-1.0.0" );
        ASSERT_TRUE( PROJECTGEN::CIPackageProvider::RunProgram( "tar", args ) );

        PROJECTGEN::CPackageRecord package;
        package.name = "bad";
        package.version = "1.0.0";
        CORE::CString packagesDir = CORE::CombinePath( rootDir, "packages-bad" );
        ASSERT_TRUE( CORE::CreateDirs( packagesDir ) );
        ASSERT_FALSE( provider->Unpack( MakeFeed( registryDir, "" ), package, archive, packagesDir ) );
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( packagesDir, "bad-1.0.0" ) ) );

        // a name that would leave the dir is refused
        package.name = "..";
        ASSERT_FALSE( provider->Unpack( MakeFeed( registryDir, "" ), package, archive, packagesDir ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cargo packages: a feed with a SetUrl takes its packages from the package set" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );
        CORE::CString setDir = CORE::CombinePath( rootDir, "sets" );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( setDir, "latest-cargo" ), "set-cargo.xml" ),
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<PackageSet Snapshot=\"42\" SourceRevision=\"abc\">\n"
            "  <Package Name=\"gucefdemo\" Version=\"1.2.0\" Location=\"gucefdemo/1.2.0\" Checksum=\"sha256:00\" Modules=\"gucefDemo\" Depends=\"hel\" Provides=\"\" />\n"
            "</PackageSet>\n" ) );
        PROJECTGEN::CPackageFeed feed = MakeFeed( registryDir, "" );
        feed.attributes[ "SetUrl" ] = CORE::CombinePath( setDir, "{set}" ) + "/set-cargo.xml";
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( feed, "", workDir, snapshot ) );
        ASSERT_TRUE( snapshot.id == "42" );
        ASSERT_TRUE( snapshot.packages.size() == 1 );
        ASSERT_TRUE( snapshot.packages[ 0 ].location == "gucefdemo/1.2.0" );
        ASSERT_TRUE( snapshot.packages[ 0 ].modules.find( "gucefDemo" ) != snapshot.packages[ 0 ].modules.end() );
        ASSERT_TRUE( snapshot.packages[ 0 ].dependencies.find( "hel" ) != snapshot.packages[ 0 ].dependencies.end() );

        // the download of a package of a set goes through the registry as well
        CORE::CString file = CORE::CombinePath( CORE::CombinePath( rootDir, "download" ), "from-set.crate" );
        ASSERT_TRUE( provider->Fetch( feed, snapshot.packages[ 0 ], file ) );
        ASSERT_TRUE( CORE::FileExists( file ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( rootDir, true );
}

/*-------------------------------------------------------------------------*/
