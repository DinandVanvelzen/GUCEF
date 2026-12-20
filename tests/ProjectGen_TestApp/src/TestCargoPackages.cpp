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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "TestZipFixture.h"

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

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr xmlCodec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false );
}

/*-------------------------------------------------------------------------*/

/** Returns the registered cargo package provider (loaded via bootstrap config / CPluginControl) */
static PROJECTGEN::CPackageProviderLease
GetCargoProvider( void )
{GUCEF_TRACE;

    PROJECTGEN::CPackageProviderManager& manager = PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager();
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
    if ( !PROJECTGEN::CIPackageProvider::CreateArchiveFromDir( sourceDir, name + "-" + version, crateFile, "tgz" ) )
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
 *      gucefDemo  1.2.0, 1.3.0 and 1.4.0 (yanked). 1.3.0 needs hel ^0.2, an optional crate, a dev crate and a crate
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
        CORE::CString dir = CORE::CombinePath( sourceDir, "gucefDemo-" + version );
        if ( !WriteTestFile( CORE::CombinePath( dir, "Cargo.toml" ),
                 "[package]\n"
                 "name = \"gucefDemo\"\n"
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
        if ( !MakeCrate( sourceDir, registryDir, "gucefDemo", version, deps, version == "1.4.0", line ) )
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
                          "{\"dl\":\"" + CORE::CombinePath( registryDir, "crates" ).ReplaceChar( '\\', '/' ) + "/{crate}-{version}.crate\",\"api\":\"http://localhost/\"}\n" );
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

static bool
WriteDeflatedZip( const CORE::CString& path, const std::string& entryName, const std::string& data )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr deflateCodec = PROJECTGEN::CIPackageProvider::GetCompressionCodec( "deflate" );
    if ( deflateCodec.IsNULL() )
        return false;

    CORE::CDynamicBuffer rawBuf;
    if ( !data.empty() )
        rawBuf.CopyFrom( (CORE::UInt32) data.size(), data.data() );
    CORE::CDynamicBufferAccess rawAccess( rawBuf );
    CORE::CDynamicBuffer compBuf;
    CORE::CDynamicBufferAccess compAccess( compBuf );
    if ( !deflateCodec->Encode( rawAccess, compAccess ) )
        return false;

    const unsigned long crc = PROJECTGEN::TESTFIXTURE::Crc32( data );
    const unsigned long compSize = (unsigned long) compBuf.GetDataSize();
    const unsigned long rawSize = (unsigned long) data.size();

    std::string body, directory;
    PROJECTGEN::TESTFIXTURE::PutLe32( body, 0x04034b50UL );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 20 );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 8 ); // deflate
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 0x21 );
    PROJECTGEN::TESTFIXTURE::PutLe32( body, crc );
    PROJECTGEN::TESTFIXTURE::PutLe32( body, compSize );
    PROJECTGEN::TESTFIXTURE::PutLe32( body, rawSize );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, (unsigned long) entryName.size() );
    PROJECTGEN::TESTFIXTURE::PutLe16( body, 0 );
    body += entryName;
    if ( compSize > 0 )
        body.append( static_cast< const char* >( compBuf.GetConstBufferPtr() ), compSize );

    PROJECTGEN::TESTFIXTURE::PutLe32( directory, 0x02014b50UL );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, ( 3 << 8 ) | 20 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 20 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 8 ); // deflate
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0x21 );
    PROJECTGEN::TESTFIXTURE::PutLe32( directory, crc );
    PROJECTGEN::TESTFIXTURE::PutLe32( directory, compSize );
    PROJECTGEN::TESTFIXTURE::PutLe32( directory, rawSize );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, (unsigned long) entryName.size() );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( directory, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe32( directory, 0100644UL << 16 );
    PROJECTGEN::TESTFIXTURE::PutLe32( directory, 0 );
    directory += entryName;

    std::string zip = body + directory;
    PROJECTGEN::TESTFIXTURE::PutLe32( zip, 0x06054b50UL );
    PROJECTGEN::TESTFIXTURE::PutLe16( zip, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( zip, 0 );
    PROJECTGEN::TESTFIXTURE::PutLe16( zip, 1 );
    PROJECTGEN::TESTFIXTURE::PutLe16( zip, 1 );
    PROJECTGEN::TESTFIXTURE::PutLe32( zip, (unsigned long) directory.size() );
    PROJECTGEN::TESTFIXTURE::PutLe32( zip, (unsigned long) body.size() );
    PROJECTGEN::TESTFIXTURE::PutLe16( zip, 0 );

    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    return CORE::WriteFileAtomically( path, zip.data(), (CORE::UInt32) zip.size(), true );
}

/*-------------------------------------------------------------------------*/

void
PerformCargoPackageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "CargoPackages" );

    CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_CargoPackages" );
    CORE::CString registryDir = CORE::CombinePath( rootDir, "registry" );
    CORE::CString workDir = CORE::CombinePath( rootDir, "work" );

    bool hasGzipCodec = false;
    bool hasRegistry = false;

    GUCEF_TESTFW_TESTCASE( "Cargo packages: the plugin registers a provider for the cargo feed type" )
    try
    {
        PROJECTGEN::CPackageProviderLease provider = GetCargoProvider();
        ASSERT_TRUE( GUCEF_NULL != provider );
        if ( GUCEF_NULL != provider )
        {
            ASSERT_TRUE( provider->GetFeedType() == "cargo" );
        }
        hasGzipCodec = !PROJECTGEN::CIPackageProvider::GetCompressionCodec( "gzip" ).IsNULL();
        if ( !hasGzipCodec )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestCargoPackages: Compression codec \"gzip\" is not registered; skipping codec-dependent Cargo/archive tests and continuing best effort" );
        }
        else
        {
            hasRegistry = CreateCargoTestRegistry( rootDir );
            ASSERT_TRUE( hasRegistry );
            ASSERT_TRUE( CORE::CreateDirs( workDir ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PROJECTGEN::CPackageProviderLease provider = GetCargoProvider();
    if ( GUCEF_NULL == provider || !hasGzipCodec || !hasRegistry )
    {
        CORE::DeleteDir( rootDir, true );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Cargo packages: the newest version that is not yanked is taken, with the newest dependencies that fit" )
    try
    {
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( MakeFeed( registryDir, "gucefDemo" ), "", workDir, snapshot ) );

        // 1.4.0 is yanked. hel 0.3.0 does not fit ^0.2. x 2.0.0 does not fit >=1.0, <2. Optional, dev and target crates are not needed
        ASSERT_TRUE( snapshot.packages.size() == 3 );
        const PROJECTGEN::CPackageRecord* demo = FindPackage( snapshot, "gucefDemo" );
        const PROJECTGEN::CPackageRecord* hel = FindPackage( snapshot, "hel" );
        const PROJECTGEN::CPackageRecord* x = FindPackage( snapshot, "x" );
        ASSERT_TRUE( GUCEF_NULL != demo && GUCEF_NULL != hel && GUCEF_NULL != x );
        if ( GUCEF_NULL != demo && GUCEF_NULL != hel && GUCEF_NULL != x )
        {
            ASSERT_TRUE( demo->version == "1.3.0" );
            ASSERT_TRUE( hel->version == "0.2.5" );
            ASSERT_TRUE( x->version == "1.9.0" );
            ASSERT_TRUE( demo->location == "gucefDemo/1.3.0" );
            ASSERT_TRUE( demo->checksum.StartsWith( "sha256:" ) && demo->checksum.ByteSize() == 7+64+1 );
            ASSERT_TRUE( demo->dependencies.size() == 1 && demo->dependencies.find( "hel" ) != demo->dependencies.end() );
            ASSERT_TRUE( hel->dependencies.size() == 1 && hel->dependencies.find( "x" ) != hel->dependencies.end() );
            ASSERT_TRUE( x->dependencies.empty() );
        }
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
        if ( snapshot.packages.size() >= 1 )
        {
            ASSERT_TRUE( snapshot.packages[ 0 ].name == "x" );
            ASSERT_TRUE( snapshot.packages[ 0 ].version == "2.0.0" );
        }

        // resolving by module preserves casing and populates package.modules
        PROJECTGEN::CPackageFeed moduleFeed = MakeFeed( registryDir, "" );
        PROJECTGEN::CPackageFeed::SRequirement moduleReq;
        moduleReq.moduleName = "gucefDemo";
        moduleFeed.requirements.push_back( moduleReq );
        PROJECTGEN::CPackageSnapshot moduleSnapshot;
        ASSERT_TRUE( provider->Resolve( moduleFeed, "", workDir, moduleSnapshot ) );
        const PROJECTGEN::CPackageRecord* demo = FindPackage( moduleSnapshot, "gucefDemo" );
        ASSERT_TRUE( GUCEF_NULL != demo );
        if ( GUCEF_NULL != demo )
        {
            ASSERT_TRUE( demo->version == "1.3.0" );
            ASSERT_TRUE( demo->modules.find( "gucefDemo" ) != demo->modules.end() );
        }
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

        PROJECTGEN::CPackageFeed feed = MakeFeed( registryDir, "gucefDemo" );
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
        const PROJECTGEN::CPackageRecord* xPkg = FindPackage( snapshot, "x" );
        ASSERT_TRUE( GUCEF_NULL != xPkg );
        if ( GUCEF_NULL != xPkg )
        {
            PROJECTGEN::CPackageRecord tampered = *xPkg;
            tampered.checksum = "sha256:0000000000000000000000000000000000000000000000000000000000000000";
            ASSERT_FALSE( provider->Verify( feed, tampered, CORE::CombinePath( downloadDir, provider->GetPackageFileName( tampered ) ) ) );
        }

        PROJECTGEN::CPackageContent content;
        ASSERT_TRUE( provider->Describe( feed, packagesDir, content ) );

        CORE::CString demoDir = CORE::CombinePath( packagesDir, "gucefDemo-1.3.0" );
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
        ASSERT_TRUE( PROJECTGEN::CIPackageProvider::CreateArchiveFromDir( CORE::CombinePath( rootDir, "bad" ), "bad-1.0.0", archive, "tgz" ) );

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
            "  <Package Name=\"gucefDemo\" Version=\"1.2.0\" Location=\"gucefDemo/1.2.0\" Checksum=\"sha256:00\" Modules=\"gucefDemo\" Depends=\"hel\" Provides=\"\" />\n"
            "</PackageSet>\n" ) );
        PROJECTGEN::CPackageFeed feed = MakeFeed( registryDir, "" );
        feed.attributes[ "SetUrl" ] = CORE::CombinePath( setDir, "{set}" ) + "/set-cargo.xml";
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider->Resolve( feed, "", workDir, snapshot ) );
        ASSERT_TRUE( snapshot.id == "42" );
        ASSERT_TRUE( snapshot.packages.size() == 1 );
        if ( snapshot.packages.size() >= 1 )
        {
            ASSERT_TRUE( snapshot.packages[ 0 ].location == "gucefDemo/1.2.0" );
            ASSERT_TRUE( snapshot.packages[ 0 ].modules.find( "gucefDemo" ) != snapshot.packages[ 0 ].modules.end() );
            ASSERT_TRUE( snapshot.packages[ 0 ].dependencies.find( "hel" ) != snapshot.packages[ 0 ].dependencies.end() );

            // the download of a package of a set goes through the registry as well
            CORE::CString file = CORE::CombinePath( CORE::CombinePath( rootDir, "download" ), "from-set.crate" );
            ASSERT_TRUE( provider->Fetch( feed, snapshot.packages[ 0 ], file ) );
            ASSERT_TRUE( CORE::FileExists( file ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Archives: deflated zip extracts via compression codec and tar rejects path traversal" )
    try
    {
        const std::string payload = "hello deflated world! hello deflated world! hello deflated world! hello deflated world!\n";
        CORE::CString zipPath = CORE::CombinePath( rootDir, "deflated.zip" );
        CORE::CString zipOutDir = CORE::CombinePath( rootDir, "deflated-out" );
        ASSERT_TRUE( WriteDeflatedZip( zipPath, "sub/hello.txt", payload ) );
        ASSERT_TRUE( PROJECTGEN::CIPackageProvider::ExtractArchive( zipPath, "zip", zipOutDir ) );
        CORE::CString extracted;
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( CORE::CombinePath( zipOutDir, "sub" ), "hello.txt" ), extracted, true, "\n" ) );
        ASSERT_TRUE( extracted == payload.c_str() );

        // packages unpack into one prefix: what an earlier archive put there stays
        CORE::CString secondZipPath = CORE::CombinePath( rootDir, "second.zip" );
        ASSERT_TRUE( WriteDeflatedZip( secondZipPath, "sub/second.txt", payload ) );
        ASSERT_TRUE( PROJECTGEN::CIPackageProvider::ExtractArchive( secondZipPath, "zip", zipOutDir ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( zipOutDir, "sub" ), "hello.txt" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( zipOutDir, "sub" ), "second.txt" ) ) );

        // Build a minimal ustar tar containing "../escape.txt" and verify ExtractArchive rejects it
        unsigned char header[ 512 ];
        memset( header, 0, sizeof( header ) );
        const char badName[] = "../escape.txt";
        memcpy( header, badName, sizeof( badName ) - 1 );
        memcpy( header + 100, "0000644", 7 );
        memcpy( header + 108, "0000000", 7 );
        memcpy( header + 116, "0000000", 7 );
        memcpy( header + 124, "00000000005", 11 );
        memcpy( header + 136, "00000000000", 11 );
        header[ 156 ] = '0';
        memcpy( header + 257, "ustar", 5 );
        memcpy( header + 263, "00", 2 );
        memset( header + 148, ' ', 8 );
        unsigned int sum = 0;
        for ( int i=0; i<512; ++i )
            sum += (unsigned int) header[ i ];
        char csum[ 9 ];
        sprintf( csum, "%06o", sum );
        memcpy( header + 148, csum, 6 );
        header[ 154 ] = '\0';
        header[ 155 ] = ' ';

        std::string evilTar;
        evilTar.append( reinterpret_cast< const char* >( header ), 512 );
        evilTar.append( "hello", 5 );
        evilTar.append( 512 - 5, '\0' );
        evilTar.append( 1024, '\0' );

        CORE::CString evilTarPath = CORE::CombinePath( rootDir, "evil.tar" );
        CORE::CString evilOutDir = CORE::CombinePath( rootDir, "evil-out" );
        ASSERT_TRUE( CORE::WriteFileAtomically( evilTarPath, evilTar.data(), (CORE::UInt32) evilTar.size(), true ) );
        ASSERT_FALSE( PROJECTGEN::CIPackageProvider::ExtractArchive( evilTarPath, "tar", evilOutDir ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( rootDir, "escape.txt" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( rootDir, true );
}

/*-------------------------------------------------------------------------*/
