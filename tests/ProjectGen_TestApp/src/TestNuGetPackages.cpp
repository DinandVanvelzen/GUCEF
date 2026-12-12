/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "ProjectGenNuGetPackages_CJsonValue.h"
#include "ProjectGenNuGetPackages_CNuGetUtils.h"
#include "ProjectGenNuGetPackages_CNuGetPackageProvider.h"

#include "TestNuGetPackages.h"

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
using namespace GUCEF::PROJECTGEN::NUGETPACKAGES;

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

/** A file of a fixture archive */
struct SFixtureFile
{
    std::string name;
    std::string data;
    bool isSymbolicLink;
};
typedef std::vector< SFixtureFile > TFixtureFileVector;

static SFixtureFile
File( const std::string& name, const std::string& data )
{GUCEF_TRACE;

    SFixtureFile file;
    file.name = name;
    file.data = data;
    file.isSymbolicLink = false;
    return file;
}

static SFixtureFile
Link( const std::string& name, const std::string& target )
{GUCEF_TRACE;

    SFixtureFile file = File( name, target );
    file.isSymbolicLink = true;
    return file;
}

/*-------------------------------------------------------------------------*/

static void
PutLe16( std::string& out, unsigned long value )
{GUCEF_TRACE;

    out += (char) ( value & 0xFF );
    out += (char) ( ( value >> 8 ) & 0xFF );
}

static void
PutLe32( std::string& out, unsigned long value )
{GUCEF_TRACE;

    PutLe16( out, value & 0xFFFF );
    PutLe16( out, ( value >> 16 ) & 0xFFFF );
}

static unsigned long
Crc32( const std::string& data )
{GUCEF_TRACE;

    unsigned long crc = 0xFFFFFFFFUL;
    for ( size_t i=0; i<data.size(); ++i )
    {
        crc ^= (unsigned char) data[ i ];
        for ( int k=0; k<8; ++k )
            crc = ( crc >> 1 ) ^ ( 0xEDB88320UL & ( 0UL - ( crc & 1UL ) ) );
    }
    return ( ~crc ) & 0xFFFFFFFFUL;
}

/** Writes a zip file whose entries are stored, which is all a fixture needs */
static bool
WriteZip( const CORE::CString& path, const TFixtureFileVector& files )
{GUCEF_TRACE;

    std::string body, directory;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const SFixtureFile& file = files[ i ];
        const unsigned long crc = Crc32( file.data );
        const unsigned long offset = (unsigned long) body.size();

        PutLe32( body, 0x04034b50UL ); PutLe16( body, 20 ); PutLe16( body, 0 ); PutLe16( body, 0 );
        PutLe16( body, 0 ); PutLe16( body, 0x21 ); PutLe32( body, crc );
        PutLe32( body, (unsigned long) file.data.size() ); PutLe32( body, (unsigned long) file.data.size() );
        PutLe16( body, (unsigned long) file.name.size() ); PutLe16( body, 0 );
        body += file.name; body += file.data;

        PutLe32( directory, 0x02014b50UL ); PutLe16( directory, ( 3 << 8 ) | 20 ); PutLe16( directory, 20 ); PutLe16( directory, 0 );
        PutLe16( directory, 0 ); PutLe16( directory, 0 ); PutLe16( directory, 0x21 ); PutLe32( directory, crc );
        PutLe32( directory, (unsigned long) file.data.size() ); PutLe32( directory, (unsigned long) file.data.size() );
        PutLe16( directory, (unsigned long) file.name.size() ); PutLe16( directory, 0 ); PutLe16( directory, 0 );
        PutLe16( directory, 0 ); PutLe16( directory, 0 );
        PutLe32( directory, ( file.isSymbolicLink ? 0120777UL : 0100644UL ) << 16 );
        PutLe32( directory, offset );
        directory += file.name;
    }
    std::string zip = body + directory;
    PutLe32( zip, 0x06054b50UL ); PutLe16( zip, 0 ); PutLe16( zip, 0 );
    PutLe16( zip, (unsigned long) files.size() ); PutLe16( zip, (unsigned long) files.size() );
    PutLe32( zip, (unsigned long) directory.size() ); PutLe32( zip, (unsigned long) body.size() ); PutLe16( zip, 0 );

    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    return CORE::WriteFileAtomically( path, zip.data(), (CORE::UInt32) zip.size(), true );
}

/*-------------------------------------------------------------------------*/

static std::string
Slashes( const CORE::CString& path )
{GUCEF_TRACE;

    std::string result = path.C_String();
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] == '\\' )
            result[ i ] = '/';
    return result;
}

static bool
WriteText( const CORE::CString& path, const std::string& text )
{GUCEF_TRACE;

    return CORE::CreateDirs( CORE::StripFilename( path ) ) && CORE::WriteStringAsTextFile( path, text.c_str() );
}

/** The dir tree of a feed which serves the files of a dir as the NuGet v3 resources of the feed */
struct SFeedFixture
{
    CORE::CString root;

    std::string Url( void ) const { return "file://" + Slashes( CORE::CombinePath( root, "index.json" ) ); }
    std::string Dir( const std::string& relative ) const { return "file://" + Slashes( root ) + "/" + relative; }
    CORE::CString NupkgPath( const std::string& id, const std::string& version ) const
    {
        return CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( root, "flat" ), id.c_str() ), version.c_str() ), ( id + "." + version + ".nupkg" ).c_str() );
    }
};

static std::string
RegistrationFor( const std::string& id, const std::string& version, const std::string& dependencies, const std::string& hash )
{GUCEF_TRACE;

    std::string entry = "{\"catalogEntry\":{\"id\":\"" + id + "\",\"version\":\"" + version + "\",\"listed\":true,";
    if ( !hash.empty() )
        entry += "\"packageHash\":\"" + hash + "\",\"packageHashAlgorithm\":\"SHA512\",";
    entry += "\"dependencyGroups\":[{\"dependencies\":[" + dependencies + "]}]}}";
    return "{\"count\":1,\"items\":[{\"count\":1,\"items\":[" + entry + "]}]}";
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CPackageFeed
MakeFeed( const SFeedFixture& fixture, const std::string& extra )
{GUCEF_TRACE;

    PROJECTGEN::CPackageFeed feed;
    feed.name = "nugettest";
    feed.type = "nuget";
    feed.attributes[ "Url" ] = fixture.Url().c_str();
    feed.attributes[ "RuntimeId" ] = "linux-x64";
    if ( !extra.empty() )
        feed.attributes[ "Prerelease" ] = extra.c_str();
    return feed;
}

/*-------------------------------------------------------------------------*/

static bool
HasPackage( const PROJECTGEN::CPackageSnapshot& snapshot, const CORE::CString& name, const CORE::CString& version, CORE::CString* checksum = GUCEF_NULL )
{GUCEF_TRACE;

    for ( size_t i=0; i<snapshot.packages.size(); ++i )
    {
        if ( snapshot.packages[ i ].name == name && ( version.IsNULLOrEmpty() || snapshot.packages[ i ].version == version ) )
        {
            if ( GUCEF_NULL != checksum )
                *checksum = snapshot.packages[ i ].checksum;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformNuGetPackagesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "NuGetPackages" );

    GUCEF_TESTFW_TESTCASE( "NuGet: JSON reader" )
    try
    {
        CJsonValue json;
        ASSERT_TRUE( CJsonValue::Parse( "{\"a\":[1,2.5e3,true,null,\"x\\n\\u00e9\\ud83d\\ude00\"],\"B\":{\"c\":\"d\"},\"e\":{}}", json ) );
        ASSERT_TRUE( json.Get( "a" ).Items().size() == 5 );
        ASSERT_TRUE( json.Get( "a" ).Items()[ 1 ].AsString() == "2.5e3" );
        ASSERT_TRUE( json.Get( "a" ).Items()[ 2 ].AsBool() );
        ASSERT_TRUE( json.Get( "a" ).Items()[ 3 ].IsNull() );
        ASSERT_TRUE( json.Get( "a" ).Items()[ 4 ].AsString() == "x\n\xC3\xA9\xF0\x9F\x98\x80" );
        ASSERT_TRUE( json.GetIgnoreCase( "b" ).Get( "c" ).AsString() == "d" );
        ASSERT_TRUE( json.Get( "missing" ).Get( "deeper" ).IsNull() );
        ASSERT_TRUE( json.Get( "e" ).Members().empty() );

        CJsonValue broken;
        ASSERT_FALSE( CJsonValue::Parse( "{\"a\":}", broken ) );
        ASSERT_FALSE( CJsonValue::Parse( "{\"a\":1} x", broken ) );
        ASSERT_FALSE( CJsonValue::Parse( "[1,2", broken ) );
        ASSERT_FALSE( CJsonValue::Parse( "\"\\ud800\"", broken ) );
        ASSERT_FALSE( CJsonValue::Parse( "", broken ) );
        ASSERT_FALSE( CJsonValue::Parse( std::string( 100, '[' ) + std::string( 100, ']' ), broken ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuGet: versions are normalized and ordered as SemVer 2 says" )
    try
    {
        ASSERT_TRUE( CNuGetUtils::NormalizeVersion( "1.0" ) == "1.0.0" );
        ASSERT_TRUE( CNuGetUtils::NormalizeVersion( "01.2.3.0" ) == "1.2.3" );
        ASSERT_TRUE( CNuGetUtils::NormalizeVersion( "1.2.3.4+Build" ) == "1.2.3.4" );
        ASSERT_TRUE( CNuGetUtils::NormalizeVersion( "1.0.0-Beta.1" ) == "1.0.0-beta.1" );

        ASSERT_TRUE( CNuGetUtils::CompareVersions( "0.1.1730000000", "0.1.1729999999" ) > 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "0.1.10", "0.1.9" ) > 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0", "1.0.0.0" ) == 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0.0+a", "1.0.0+b" ) == 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0.0-alpha", "1.0.0" ) < 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0.0-alpha.2", "1.0.0-alpha.10" ) < 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0.0-alpha.1", "1.0.0-alpha" ) > 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "1.0.0-1", "1.0.0-a" ) < 0 );
        ASSERT_TRUE( CNuGetUtils::CompareVersions( "0.0.0-scratch12.gabc", "0.1.1" ) < 0 );
        ASSERT_TRUE( CNuGetUtils::IsPrerelease( "0.0.0-scratch12.gabc" ) );
        ASSERT_FALSE( CNuGetUtils::IsPrerelease( "0.1.1730000000+g1" ) );

        ASSERT_TRUE( CNuGetPackageProvider::GetPackageLocation( "GucefCORE.Dev", "0.1.5.0" ) == "gucefcore.dev/0.1.5/gucefcore.dev.0.1.5.nupkg" );
        ASSERT_TRUE( CNuGetUtils::IsPlainName( "gucefcore.dev" ) );
        ASSERT_FALSE( CNuGetUtils::IsPlainName( "../x" ) );
        ASSERT_FALSE( CNuGetUtils::IsPlainName( ".hidden" ) );
        ASSERT_FALSE( CNuGetUtils::IsPlainName( "a/b" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuGet: service index and registration resources" )
    try
    {
        CJsonValue index;
        ASSERT_TRUE( CJsonValue::Parse(
            "{\"version\":\"3.0.0\",\"resources\":["
            "{\"@id\":\"http://h/reg-gz/\",\"@type\":\"RegistrationsBaseUrl/3.4.0\"},"
            "{\"@id\":\"http://h/flat/\",\"@type\":\"PackageBaseAddress/3.0.0\"},"
            "{\"@id\":\"http://h/reg/\",\"@type\":[\"Other\",\"RegistrationsBaseUrl/3.6.0\"]}]}", index ) );
        std::vector< std::string > types;
        types.push_back( "RegistrationsBaseUrl/3.6.0" );
        types.push_back( "RegistrationsBaseUrl" );
        std::string url;
        ASSERT_TRUE( CNuGetPackageProvider::FindResource( index, types, url ) );
        ASSERT_TRUE( url == "http://h/reg/" );
        types.clear();
        types.push_back( "SearchQueryService" );
        ASSERT_FALSE( CNuGetPackageProvider::FindResource( index, types, url ) );

        CJsonValue registration;
        ASSERT_TRUE( CJsonValue::Parse(
            "{\"count\":3,\"items\":["
            "{\"@id\":\"http://h/reg/p/page1.json\",\"count\":1},"
            "{\"count\":2,\"items\":["
            "{\"catalogEntry\":{\"id\":\"P\",\"version\":\"1.0.0\",\"dependencyGroups\":[{\"dependencies\":[{\"id\":\"Q\",\"range\":\"[1,)\"}]},{\"dependencies\":[{\"id\":\"Q\"},{\"id\":\"R\"}]}]}},"
            "{\"catalogEntry\":{\"id\":\"P\",\"version\":\"2.0.0-beta\",\"packageHash\":\"aGk=\",\"packageHashAlgorithm\":\"SHA512\"}}]}]}", registration ) );
        TRegistrationEntryVector entries;
        std::vector< std::string > pages;
        CNuGetPackageProvider::CollectRegistrationEntries( registration, entries, pages );
        ASSERT_TRUE( entries.size() == 2 );
        ASSERT_TRUE( pages.size() == 1 && pages[ 0 ] == "http://h/reg/p/page1.json" );
        ASSERT_TRUE( entries[ 0 ].dependencies.size() == 2 );
        ASSERT_TRUE( entries[ 1 ].hashAlgorithm == "SHA512" );

        SRegistrationEntry selected;
        ASSERT_TRUE( CNuGetPackageProvider::SelectNewest( entries, false, selected ) );
        ASSERT_TRUE( selected.version == "1.0.0" );
        ASSERT_TRUE( CNuGetPackageProvider::SelectNewest( entries, true, selected ) );
        ASSERT_TRUE( selected.version == "2.0.0-beta" );

        entries[ 0 ].listed = false;
        ASSERT_FALSE( CNuGetPackageProvider::SelectNewest( entries, false, selected ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuGet: an archive must stay inside the dir it is unpacked into" )
    try
    {
        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_NuGetZip" );
        CORE::DeleteDir( dir, true );
        CORE::CString problem;

        TFixtureFileVector good;
        good.push_back( File( "[Content_Types].xml", "<Types/>" ) );
        good.push_back( File( "runtimes/linux-x64/native/libx.so.1.2", "ELF" ) );
        good.push_back( Link( "runtimes/linux-x64/native/libx.so.1", "libx.so.1.2" ) );
        ASSERT_TRUE( WriteZip( CORE::CombinePath( dir, "good.nupkg" ), good ) );
        TZipEntryVector entries;
        ASSERT_TRUE( CNuGetUtils::ReadZipEntries( CORE::CombinePath( dir, "good.nupkg" ), entries ) );
        ASSERT_TRUE( entries.size() == 3 );
        ASSERT_TRUE( entries[ 2 ].isSymbolicLink && !entries[ 1 ].isSymbolicLink );
        ASSERT_TRUE( CNuGetUtils::ValidateZipEntries( entries, problem ) );

        const char* badNames[] = { "../evil.txt", "a/../../evil.txt", "/etc/passwd", "C:/evil.txt", "a\\..\\..\\evil.txt", GUCEF_NULL };
        for ( int i=0; GUCEF_NULL != badNames[ i ]; ++i )
        {
            TFixtureFileVector bad;
            bad.push_back( File( badNames[ i ], "x" ) );
            ASSERT_TRUE( WriteZip( CORE::CombinePath( dir, "bad.nupkg" ), bad ) );
            ASSERT_TRUE( CNuGetUtils::ReadZipEntries( CORE::CombinePath( dir, "bad.nupkg" ), entries ) );
            ASSERT_FALSE( CNuGetUtils::ValidateZipEntries( entries, problem ) );
        }

        TFixtureFileVector links;
        links.push_back( Link( "evil", "/etc" ) );
        ASSERT_TRUE( WriteZip( CORE::CombinePath( dir, "link.nupkg" ), links ) );
        ASSERT_TRUE( CNuGetUtils::ReadZipEntries( CORE::CombinePath( dir, "link.nupkg" ), entries ) );
        ASSERT_FALSE( CNuGetUtils::ValidateZipEntries( entries, problem ) );

        links.clear();
        links.push_back( Link( "lib/libx.so", "libx.so.1" ) );
        links.push_back( File( "lib/libx.so/payload", "x" ) );
        ASSERT_TRUE( WriteZip( CORE::CombinePath( dir, "through.nupkg" ), links ) );
        ASSERT_TRUE( CNuGetUtils::ReadZipEntries( CORE::CombinePath( dir, "through.nupkg" ), entries ) );
        ASSERT_FALSE( CNuGetUtils::ValidateZipEntries( entries, problem ) );

        ASSERT_TRUE( WriteText( CORE::CombinePath( dir, "notzip.nupkg" ), "this is not a zip file at all, not even close" ) );
        ASSERT_FALSE( CNuGetUtils::ReadZipEntries( CORE::CombinePath( dir, "notzip.nupkg" ), entries ) );

        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuGet: resolve, fetch, verify, unpack and describe packages of a feed" )
    try
    {
        SFeedFixture fixture;
        fixture.root = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_NuGetFeed" );
        CORE::DeleteDir( fixture.root, true );
        ASSERT_TRUE( CORE::CreateDirs( fixture.root ) );

        // gucefcore: the runtime package; gucefcore.dev: headers, CMake package, module definition and symbols
        TFixtureFileVector runtime;
        runtime.push_back( File( "[Content_Types].xml", "<Types/>" ) );
        runtime.push_back( File( "gucefcore.nuspec", "<package/>" ) );
        runtime.push_back( File( "runtimes/linux-x64/native/libgucefCORE.so.0.1.0.0", "ELF-core" ) );
        runtime.push_back( File( "runtimes/linux-x64/native/plugins/libplugin.so", "ELF-plugin" ) );
        runtime.push_back( File( "runtimes/win-x64/native/gucefCORE.dll", "MZ" ) );
        #if GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN
        runtime.push_back( Link( "runtimes/linux-x64/native/libgucefCORE.so.0", "libgucefCORE.so.0.1.0.0" ) );
        #endif
        TFixtureFileVector dev;
        dev.push_back( File( "gucefcore.dev.nuspec", "<package/>" ) );
        dev.push_back( File( "build/native/include/gucefCORE/gucefCORE.h", "/* header */" ) );
        dev.push_back( File( "build/native/lib/cmake/gucefCORE/gucefCOREConfig.cmake", "# config" ) );
        dev.push_back( File( "build/native/share/gucef/modules/gucefCORE/ModuleInfo.xml", "<ModuleInfoEntry/>" ) );
        dev.push_back( File( "build/native/share/gucef/projects/CMake/GUCEFBuildSetup.cmake", "# build files" ) );
        dev.push_back( File( "lib/native/linux-x64/libsupport.a", "AR" ) );
        dev.push_back( File( "lib/native/win-x64/support.lib", "LIB" ) );
        dev.push_back( File( "include/support/support.h", "/* support */" ) );
        dev.push_back( File( "debug/linux-x64/.build-id/ab/cdef.debug", "DEBUG" ) );
        // an older and a newer version, and a version with a label
        ASSERT_TRUE( WriteZip( fixture.NupkgPath( "gucefcore", "0.1.100" ), runtime ) );
        ASSERT_TRUE( WriteZip( fixture.NupkgPath( "gucefcore", "0.1.200" ), runtime ) );
        ASSERT_TRUE( WriteZip( fixture.NupkgPath( "gucefcore", "0.0.0-scratch9.gabc" ), runtime ) );
        ASSERT_TRUE( WriteZip( fixture.NupkgPath( "gucefcore.dev", "0.1.200" ), dev ) );

        const CORE::CString newestRuntime = fixture.NupkgPath( "gucefcore", "0.1.200" );
        const CORE::CString runtimeSha512 = CNuGetUtils::Sha512OfFile( newestRuntime );
        ASSERT_TRUE( runtimeSha512.Length() == 128 );
        CORE::UInt8 digest[ 64 ];
        CORE::UInt32 used = 0;
        ASSERT_TRUE( CORE::Base16Decode( runtimeSha512, false, digest, 64, used ) && 64 == used );
        const std::string runtimeHash = CORE::Base64Encode( digest, 64 ).C_String();
        ASSERT_TRUE( CNuGetUtils::Base64ToHex( runtimeHash ) == runtimeSha512 );

        const std::string flat = fixture.Dir( "flat/" );
        ASSERT_TRUE( WriteText( CORE::CombinePath( fixture.root, "index.json" ),
            "{\"version\":\"3.0.0\",\"resources\":["
            "{\"@id\":\"" + flat + "\",\"@type\":\"PackageBaseAddress/3.0.0\"},"
            "{\"@id\":\"" + fixture.Dir( "registration/" ) + "\",\"@type\":\"RegistrationsBaseUrl/3.6.0\"}]}" ) );

        // the registration of gucefcore has one page by reference, one inline; the first entry has a sha512 hash
        const std::string gucefcorePage2 = "{\"count\":2,\"items\":[" +
            std::string( "{\"catalogEntry\":{\"id\":\"gucefcore\",\"version\":\"0.1.200\",\"packageHash\":\"" ) + runtimeHash + "\",\"packageHashAlgorithm\":\"SHA512\"}}," +
            "{\"catalogEntry\":{\"id\":\"gucefcore\",\"version\":\"0.0.0-scratch9.gabc\"}}]}";
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( fixture.root, "registration" ), "gucefcore" ), "page2.json" ), gucefcorePage2 ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( fixture.root, "registration" ), "gucefcore" ), "index.json" ),
            "{\"count\":2,\"items\":[{\"@id\":\"" + fixture.Dir( "registration/gucefcore/page2.json" ) + "\",\"count\":2},"
            "{\"count\":1,\"items\":[{\"catalogEntry\":{\"id\":\"gucefcore\",\"version\":\"0.1.100\"}}]}]}" ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( fixture.root, "registration" ), "gucefcore.dev" ), "index.json" ),
            RegistrationFor( "gucefcore.dev", "0.1.200", "{\"id\":\"gucefcore\",\"range\":\"[0.1.200]\"},{\"id\":\"not-in-this-feed\"}", "" ) ) );

        CORE::CString workDir = CORE::CombinePath( fixture.root, "work" );
        ASSERT_TRUE( CORE::CreateDirs( workDir ) );
        CORE::CString destDir = CORE::CombinePath( fixture.root, "unpacked" );
        ASSERT_TRUE( CORE::CreateDirs( destDir ) );

        CNuGetPackageProvider provider;
        ASSERT_TRUE( provider.GetFeedType() == "nuget" );

        // a requirement by module names the runtime and the dev package; the newest stable version is taken
        PROJECTGEN::CPackageFeed feed = MakeFeed( fixture, "" );
        PROJECTGEN::CPackageFeed::SRequirement requirement;
        requirement.moduleName = "gucefCORE";
        feed.requirements.push_back( requirement );
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider.Resolve( feed, "", workDir, snapshot ) );
        ASSERT_TRUE( snapshot.packages.size() == 2 );
        CORE::CString runtimeChecksum, devChecksum;
        ASSERT_TRUE( HasPackage( snapshot, "gucefcore", "0.1.200", &runtimeChecksum ) );
        ASSERT_TRUE( HasPackage( snapshot, "gucefcore.dev", "0.1.200", &devChecksum ) );
        ASSERT_FALSE( HasPackage( snapshot, "not-in-this-feed", "" ) );
        // the feed has the hash of the first, the second gets the sha256 of the file
        ASSERT_TRUE( runtimeChecksum == "sha512:" + runtimeSha512 );
        ASSERT_TRUE( devChecksum == "sha256:" + PROJECTGEN::CIPackageProvider::Sha256OfFile( fixture.NupkgPath( "gucefcore.dev", "0.1.200" ) ) );
        const PROJECTGEN::CPackageRecord* devRecord = GUCEF_NULL;
        for ( size_t i=0; i<snapshot.packages.size(); ++i )
            if ( snapshot.packages[ i ].name == "gucefcore.dev" )
                devRecord = &snapshot.packages[ i ];
        ASSERT_TRUE( GUCEF_NULL != devRecord );
        ASSERT_TRUE( devRecord->dependencies.size() == 1 && devRecord->dependencies.find( "gucefcore" ) != devRecord->dependencies.end() );
        ASSERT_TRUE( devRecord->modules.find( "gucefCORE" ) != devRecord->modules.end() );
        ASSERT_TRUE( devRecord->location == "gucefcore.dev/0.1.200/gucefcore.dev.0.1.200.nupkg" );

        // with Prerelease the version with a label is a candidate, and loses against the higher stable one
        PROJECTGEN::CPackageFeed prereleaseFeed = MakeFeed( fixture, "true" );
        prereleaseFeed.requirements.push_back( requirement );
        PROJECTGEN::CPackageSnapshot prereleaseSnapshot;
        ASSERT_TRUE( provider.Resolve( prereleaseFeed, "", workDir, prereleaseSnapshot ) );
        ASSERT_TRUE( HasPackage( prereleaseSnapshot, "gucefcore", "0.1.200" ) );

        // a module and a package the feed does not have
        PROJECTGEN::CPackageFeed missingFeed = MakeFeed( fixture, "" );
        PROJECTGEN::CPackageFeed::SRequirement missing;
        missing.packageName = "no.such.package";
        missingFeed.requirements.push_back( missing );
        PROJECTGEN::CPackageSnapshot missingSnapshot;
        ASSERT_FALSE( provider.Resolve( missingFeed, "", workDir, missingSnapshot ) );

        // fetch, verify, unpack
        for ( size_t i=0; i<snapshot.packages.size(); ++i )
        {
            const PROJECTGEN::CPackageRecord& package = snapshot.packages[ i ];
            CORE::CString file = CORE::CombinePath( workDir, provider.GetPackageFileName( package ) );
            ASSERT_TRUE( provider.Fetch( feed, package, file ) );
            ASSERT_TRUE( provider.Verify( feed, package, file ) );
            ASSERT_TRUE( provider.Unpack( feed, package, file, destDir ) );
        }

        // a damaged download is refused, for both kinds of checksum
        CORE::CString damaged = CORE::CombinePath( workDir, "damaged.nupkg" );
        ASSERT_TRUE( CORE::CopyFile( newestRuntime, damaged, true ) );
        ASSERT_TRUE( provider.Verify( feed, snapshot.packages[ 0 ].name == "gucefcore" ? snapshot.packages[ 0 ] : snapshot.packages[ 1 ], damaged ) );
        ASSERT_TRUE( WriteText( damaged, "damaged" ) );
        for ( size_t i=0; i<snapshot.packages.size(); ++i )
            ASSERT_FALSE( provider.Verify( feed, snapshot.packages[ i ], damaged ) );

        // a package that holds a path outside the dir it is unpacked into is refused before anything is written
        PROJECTGEN::CPackageRecord evil;
        evil.name = "evil";
        evil.version = "1.0.0";
        TFixtureFileVector evilFiles;
        evilFiles.push_back( File( "../../escaped.txt", "x" ) );
        ASSERT_TRUE( WriteZip( CORE::CombinePath( workDir, "evil.nupkg" ), evilFiles ) );
        ASSERT_FALSE( provider.Unpack( feed, evil, CORE::CombinePath( workDir, "evil.nupkg" ), destDir ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( destDir, ".." ), "escaped.txt" ) ) );

        PROJECTGEN::CPackageContent content;
        ASSERT_TRUE( provider.Describe( feed, destDir, content ) );
        CORE::CString prefix = CORE::CombinePath( destDir, "nuget" );
        ASSERT_TRUE( content.cmakePrefixDirs.size() == 1 && content.cmakePrefixDirs.find( prefix ) != content.cmakePrefixDirs.end() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "libgucefCORE.so.0.1.0.0" ) ) );
        #if GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN
        ASSERT_TRUE( CORE::IsSymbolicLink( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "libgucefCORE.so.0" ) ) );
        #endif
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "libsupport.a" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "gucefCORE.dll" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "support.lib" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( prefix, "plugins" ), "libplugin.so" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefix, "include" ), "gucefCORE" ), "gucefCORE.h" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefix, "include" ), "support" ), "support.h" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefix, "lib" ), "cmake" ), "gucefCORE" ), "gucefCOREConfig.cmake" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( prefix, "[Content_Types].xml" ) ) );
        ASSERT_TRUE( content.runtimeLibraryDirs.find( CORE::CombinePath( prefix, "lib" ) ) != content.runtimeLibraryDirs.end() );
        ASSERT_TRUE( content.runtimeLibraryDirs.find( CORE::CombinePath( prefix, "plugins" ) ) != content.runtimeLibraryDirs.end() );
        ASSERT_TRUE( content.debugSymbolDirs.find( CORE::CombinePath( prefix, "debug" ) ) != content.debugSymbolDirs.end() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefix, "debug" ), ".build-id" ), "ab" ), "cdef.debug" ) ) );
        ASSERT_TRUE( content.moduleDefinitionFiles.size() == 1 );
        ASSERT_TRUE( content.buildFilesDir == CORE::CombinePath( CORE::CombinePath( prefix, "share" ), "gucef" ) );

        // describing again gives the same result
        PROJECTGEN::CPackageContent again;
        ASSERT_TRUE( provider.Describe( feed, destDir, again ) );
        ASSERT_TRUE( again.cmakePrefixDirs == content.cmakePrefixDirs );

        CORE::DeleteDir( fixture.root, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuGet: a package set manifest names the packages of the feed" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_NuGetSet" );
        CORE::DeleteDir( dir, true );
        ASSERT_TRUE( WriteText( CORE::CombinePath( dir, "set-nuget.xml" ),
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<PackageSet Snapshot=\"42\" SourceRevision=\"abc\" Feed=\"nuget\">\n"
            "  <Package Name=\"gucefcore\" Version=\"0.1.200\" Location=\"gucefcore/0.1.200/gucefcore.0.1.200.nupkg\" Checksum=\"sha256:00\" Modules=\"gucefCORE\" Depends=\"\" Provides=\"\" />\n"
            "  <Package Name=\"gucefcore.dev\" Version=\"0.1.200\" Location=\"gucefcore.dev/0.1.200/gucefcore.dev.0.1.200.nupkg\" Checksum=\"sha256:11\" Modules=\"gucefCORE\" Depends=\"gucefcore\" Provides=\"\" />\n"
            "</PackageSet>\n" ) );

        PROJECTGEN::CPackageFeed feed;
        feed.name = "nugettest";
        feed.type = "nuget";
        feed.attributes[ "SetUrl" ] = ( "file://" + Slashes( dir ) + "/set-{set}.xml" ).c_str();
        CNuGetPackageProvider provider;
        PROJECTGEN::CPackageSnapshot snapshot;
        ASSERT_TRUE( provider.Resolve( feed, "nuget", dir, snapshot ) );
        ASSERT_TRUE( snapshot.id == "42" && snapshot.packages.size() == 2 );
        ASSERT_TRUE( HasPackage( snapshot, "gucefcore.dev", "0.1.200" ) );
        ASSERT_TRUE( snapshot.packages[ 1 ].dependencies.find( "gucefcore" ) != snapshot.packages[ 1 ].dependencies.end() );
        ASSERT_TRUE( snapshot.packages[ 0 ].modules.find( "gucefCORE" ) != snapshot.packages[ 0 ].modules.end() );
        ASSERT_TRUE( snapshot.packages[ 0 ].checksum == "sha256:00" );

        // the newest set has the id latest-nuget, which is the file the test does not have
        PROJECTGEN::CPackageSnapshot none;
        ASSERT_FALSE( provider.Resolve( feed, "", dir, none ) );

        CORE::DeleteDir( dir, true );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
