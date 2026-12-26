/*
 *  vfspluginGUPPACK_TestApp: tests of the guppack VFS plugin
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

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H
#include "vfspluginGUPPACK_CGupPackVfsFileAccess.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKVFSFILEACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#include "vfspluginGUPPACK_CGupPackArchiveWriter.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "gucefGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#include "gucefGUPPACK_CGupPackFileVolumeSink.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPack.h"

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

/*-------------------------------------------------------------------------*/

/**
 *  Switches the opening of archives because a path passes through them off for the scope, so that only the mounts that
 *  the mount settings ask for serve a path
 */
class COnDemandOpeningOffScope
{
    public:

    explicit COnDemandOpeningOffScope( GUCEF::VFS::CVFS& vfs )
        : m_vfs( vfs )
        , m_wasEnabled( vfs.GetSubArchiveHost().IsOnDemandEnabled() )
    {GUCEF_TRACE;

        m_vfs.GetSubArchiveHost().SetOnDemandEnabled( false );
    }

    ~COnDemandOpeningOffScope()
    {GUCEF_TRACE;

        m_vfs.GetSubArchiveHost().SetOnDemandEnabled( m_wasEnabled );
    }

    private:

    COnDemandOpeningOffScope( const COnDemandOpeningOffScope& src );
    COnDemandOpeningOffScope& operator=( const COnDemandOpeningOffScope& src );

    GUCEF::VFS::CVFS& m_vfs;
    bool m_wasEnabled;
};

using namespace GUCEF;
using namespace GUCEF::GUPPACK;
using namespace GUCEF::VFSPLUGIN::GUPPACK;

/*-------------------------------------------------------------------------*/

/** text that compresses well and differs per salt */
static CORE::CDynamicBuffer
MakeText( UInt32 size, UInt32 salt )
{
    CORE::CDynamicBuffer buffer;
    UInt32 line = 0;
    while ( buffer.GetDataSize() < size )
    {
        const CORE::CString text = "line " + CORE::UInt32ToString( line ) + " of the guppack test text, salt " + CORE::UInt32ToString( salt ) + "\n";
        buffer.Append( text.C_String(), text.Length() );
        ++line;
    }
    buffer.SetDataSize( size );
    return buffer;
}

/*-------------------------------------------------------------------------*/

/** bytes that do not compress */
static CORE::CDynamicBuffer
MakeRandom( UInt32 size, UInt32 seed )
{
    CORE::CDynamicBuffer buffer( size, true );
    UInt32 x = seed * 2654435761u + 12345u;
    for ( UInt32 i = 0; i < size; ++i )
    {
        x = x * 1664525u + 1013904223u;
        const UInt8 byte = (UInt8) ( x >> 24 );
        buffer.Append( &byte, 1 );
    }
    return buffer;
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
        headerSize = 160;           // a damaged header size: the checksum is then wrong for the reader too, which is fine
    PutU32( pack, 20, 0 );
    PutU32( pack, 20, Crc32( pack.GetConstBufferPtr(), headerSize ) );
}

/*-------------------------------------------------------------------------*/

/** writes a pack with the builder: all given entries with the same settings */
static bool
BuildPack( const CORE::CString& path                                   ,
           const CGupPackBuilderSettings& packSettings                  ,
           const GUCEF::vector< CORE::CString >& names                  ,
           const GUCEF::vector< CORE::CDynamicBuffer >& data           ,
           const GUCEF::vector< CGupPackEntrySettings >& settings       )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BuildPack: The pack file cannot be opened for writing: " + path );
        return false;
    }
    CGupPackBuilder builder( output, packSettings );
    for ( size_t i = 0; i < names.size(); ++i )
        if ( !builder.AddEntry( names[ i ], data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), settings[ i ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BuildPack: " + builder.GetError() );
            return false;
        }
    if ( !builder.Finish() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BuildPack: Finish failed: " + builder.GetError() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CGupPackEntrySettings
Scope( EGupPackCompressionScope scope )
{
    CGupPackEntrySettings settings;
    settings.SetScope( scope );
    return settings;
}

/*-------------------------------------------------------------------------*/

static void
Add( GUCEF::vector< CORE::CString >& names, GUCEF::vector< CORE::CDynamicBuffer >& data, GUCEF::vector< CGupPackEntrySettings >& settings,
     const CORE::CString& name, const CORE::CDynamicBuffer& content, const CGupPackEntrySettings& entrySettings )
{
    names.push_back( name );
    data.push_back( content );
    settings.push_back( entrySettings );
}

/*-------------------------------------------------------------------------*/

/** the keys of the security tests: fixed values, they protect nothing */
struct STestKeys
{
    UInt8 seed[ 32 ];
    UInt8 publicKey[ 32 ];
    UInt8 otherSeed[ 32 ];
    UInt8 otherPublicKey[ 32 ];
    UInt8 contentKey[ 32 ];
    UInt8 otherContentKey[ 32 ];
    UInt8 keyId[ 16 ];
    UInt8 domainId[ 16 ];
    UInt8 titleId[ 16 ];
    UInt8 otherTitleId[ 16 ];
    bool ready;

    STestKeys( void ) : ready( false )
    {
        for ( int i = 0; i < 32; ++i )
        {
            seed[ i ] = (UInt8) ( 11 + i );
            otherSeed[ i ] = (UInt8) ( 77 + 3 * i );
            contentKey[ i ] = (UInt8) ( 200 - i );
            otherContentKey[ i ] = (UInt8) ( 5 + 7 * i );
        }
        for ( int i = 0; i < 16; ++i )
        {
            keyId[ i ] = (UInt8) ( 1 + i );
            domainId[ i ] = (UInt8) ( 40 + i );
            titleId[ i ] = (UInt8) ( 90 + i );
            otherTitleId[ i ] = (UInt8) ( 120 + i );
        }
        ready = CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );
    }
};

/** the settings of a pack of a profile: 1 signed, 2 and encrypted blocks, 3 and protected sections with hidden names */
static CGupPackBuilderSettings
SecureSettings( const STestKeys& keys, const CORE::CString& name, UInt32 profile )
{
    CGupPackBuilderSettings settings;
    settings.SetPackName( name );
    settings.SetTitleId( keys.titleId );
    settings.SetGeneration( 5 );
    settings.GetSecurity().SetSign( profile >= 1 );
    settings.GetSecurity().SetSigningSeed( keys.seed );
    settings.GetSecurity().SetChannel( 1 );
    settings.GetSecurity().SetClaimedProfile( profile );
    settings.GetSecurity().SetKeyId( keys.keyId );
    settings.GetSecurity().SetContentDomainId( keys.domainId );
    settings.GetSecurity().SetContentKey( keys.contentKey );
    settings.GetSecurity().SetEncryptBlocks( profile >= 2 );
    settings.GetSecurity().SetProtectSections( profile >= 3 );
    settings.GetSecurity().SetHiddenNames( profile >= 3 );
    return settings;
}

static void
FillSecureEntries( GUCEF::vector< CORE::CString >& names, GUCEF::vector< CORE::CDynamicBuffer >& data, GUCEF::vector< CGupPackEntrySettings >& settings )
{
    Add( names, data, settings, "secret/readme.txt", MakeText( 14, 21 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "secret/config.json", MakeText( 30000, 22 ), Scope( GUPPACK_SCOPE_BLOCK ) );
    Add( names, data, settings, "secret/random.bin", MakeRandom( 150000, 23 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "secret/stream.txt", MakeText( 90000, 24 ), Scope( GUPPACK_SCOPE_STREAM ) );
    Add( names, data, settings, "other/empty.dat", CORE::CDynamicBuffer(), Scope( GUPPACK_SCOPE_BLOCK ) );
}

/** puts the volumes of a split pack next to its index file */
typedef CGupPackFileVolumeSink CTestVolumeSink;

/** the settings that mount the overlay base with a list of patch packs */
static VFS::CArchiveSettings
OverlaySettings( const CORE::CString& patches )
{
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( "gpov" );
    settings.SetArchivePath( "gptemp/ovbase.guppack" );
    settings.SetArchiveType( "guppack" );
    settings.SetMountPath( "gpov" );
    settings.GetArchiveSpecificSettings().Set( "guppack.patches", CORE::CVariant( patches ) );
    return settings;
}

/** a signed pack that is a member of a chain: its pack id is a byte, its generation and its base are given */
static CGupPackBuilderSettings
ChainSettings( const STestKeys& keys, const CORE::CString& name, UInt8 packIdByte, UInt64 generation, const UInt8* basePackId, const UInt8* baseRootDigest )
{
    CGupPackBuilderSettings settings = SecureSettings( keys, name, 1 );
    UInt8 packId[ 16 ];
    memset( packId, 0, 16 );
    packId[ 0 ] = packIdByte;
    settings.SetPackId( packId );
    settings.SetGeneration( generation );
    if ( GUCEF_NULL != basePackId )
    {
        settings.SetOverlay( true );
        settings.SetBasePackId( basePackId );
        settings.SetBaseRootDigest( baseRootDigest );
    }
    return settings;
}

/** builds a signed pack with entries and tombstones and gives its root digest */
static bool
BuildChainPack( const CORE::CString& path, const CGupPackBuilderSettings& settings, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data,
                const GUCEF::vector< CORE::CString >& tombstones, UInt8* rootDigest )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < names.size(); ++i )
        if ( !builder.AddEntry( names[ i ], data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), CGupPackEntrySettings() ) )
            return false;
    for ( size_t i = 0; i < tombstones.size(); ++i )
        if ( !builder.AddTombstone( tombstones[ i ] ) )
            return false;
    return builder.Finish() && builder.GetRootDigest( rootDigest );
}

/** the policy of an application for packs mounted below a path */
static void
SetPolicy( const STestKeys& keys, IGupPackKeyProvider* provider, const CORE::CString& prefix, UInt32 profile )
{
    CGupPackTrustPolicy policy;
    policy.SetRequiredProfile( profile );
    policy.AddTrustAnchor( keys.publicKey, 1 );
    policy.SetKeyProvider( provider );
    CGupPackPolicyRegistry::Instance().SetPolicy( prefix, policy );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack plugin TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPack" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    const bool packPluginLoaded = LoadPlugin( "vfspluginGUPPACK" );
    const bool zlibPluginLoaded = LoadPlugin( "codecspluginZLIB" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );

    CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "vfspluginGUPPACK_TestApp" );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "GupPackTempDir", false, false, "gptemp" );

    // the content of the basic pack
    const CORE::CDynamicBuffer readmeText = MakeText( 14, 1 );
    const CORE::CDynamicBuffer configJson = MakeText( 30000, 2 );
    const CORE::CDynamicBuffer randomBin = MakeRandom( 300000, 3 );
    const CORE::CDynamicBuffer bigText = MakeText( 200000, 4 );
    const CORE::CDynamicBuffer streamJson = MakeText( 150000, 5 );
    const CORE::CDynamicBuffer deepBin = MakeText( 100000, 6 );
    const CORE::CDynamicBuffer emptyData;

    const CORE::CString basicPath = CORE::CombinePath( dir, "basic.guppack" );

    GUCEF_TESTFW_TESTCASE( "Test: The plugin loads and registers the guppack archive type and writer" )
        try
        {
            ASSERT_TRUE( packPluginLoaded );
            ASSERT_TRUE( zlibPluginLoaded );
            VFS::CVFS::TAbstractArchiveFactory::TKeySet readerTypes;
            vfs.GetListOfSupportedArchiveTypes( readerTypes );
            ASSERT_TRUE( readerTypes.find( "guppack" ) != readerTypes.end() );
            ASSERT_FALSE( vfs.CreateArchiveWriter( "guppack" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The pack mounts and shows its entries, sizes and directories" )
        try
        {
            {
                GUCEF::vector< CORE::CString > names;
                GUCEF::vector< CORE::CDynamicBuffer > data;
                GUCEF::vector< CGupPackEntrySettings > settings;
                Add( names, data, settings, "readme.txt", readmeText, Scope( GUPPACK_SCOPE_NONE ) );
                Add( names, data, settings, "data/config.json", configJson, Scope( GUPPACK_SCOPE_BLOCK ) );
                Add( names, data, settings, "data/random.bin", randomBin, Scope( GUPPACK_SCOPE_BLOCK ) );
                Add( names, data, settings, "docs/big.txt", bigText, Scope( GUPPACK_SCOPE_NONE ) );
                Add( names, data, settings, "docs/stream.json", streamJson, Scope( GUPPACK_SCOPE_STREAM ) );
                Add( names, data, settings, "data/sub/deep/file.bin", deepBin, Scope( GUPPACK_SCOPE_BLOCK ) );
                Add( names, data, settings, "empty.dat", emptyData, Scope( GUPPACK_SCOPE_BLOCK ) );
                CGupPackBuilderSettings packSettings;
                packSettings.SetPackName( "basic" );
                ASSERT_TRUE( BuildPack( basicPath, packSettings, names, data, settings ) );
            }
            ASSERT_TRUE( vfs.MountArchive( "gp1", "gptemp/basic.guppack", "guppack", "gp1", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/readme.txt" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/data/config.json" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/data/random.bin" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/docs/big.txt" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/docs/stream.json" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/data/sub/deep/file.bin" ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/empty.dat" ) );
            ASSERT_FALSE( vfs.FileExists( "gp1/missing.txt" ) );
            ASSERT_FALSE( vfs.FileExists( "gp1/data" ) );                       // a directory is not a file
            ASSERT_FALSE( vfs.FileExists( "gp1/README.TXT" ) );                 // lookups are case sensitive
            ASSERT_TRUE( vfs.DirExists( "gp1/data" ) );
            ASSERT_TRUE( vfs.DirExists( "gp1/data/sub/deep" ) );
            ASSERT_FALSE( vfs.DirExists( "gp1/data/nothing" ) );

            ASSERT_TRUE( readmeText.GetDataSize() == vfs.GetFileSize( "gp1/readme.txt" ) );
            ASSERT_TRUE( configJson.GetDataSize() == vfs.GetFileSize( "gp1/data/config.json" ) );
            ASSERT_TRUE( randomBin.GetDataSize() == vfs.GetFileSize( "gp1/data/random.bin" ) );
            ASSERT_TRUE( streamJson.GetDataSize() == vfs.GetFileSize( "gp1/docs/stream.json" ) );
            ASSERT_TRUE( 0 == vfs.GetFileSize( "gp1/empty.dat" ) );

            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "gp1/data", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 2 == files.size() );
            ASSERT_TRUE( HasName( files, "config.json" ) && HasName( files, "random.bin" ) );

            VFS::CVFS::TStringVector dirs;
            vfs.GetDirList( dirs, "gp1", true, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( HasName( dirs, "data/" ) && HasName( dirs, "docs/" ) );
            ASSERT_TRUE( HasName( dirs, "data/sub/deep/" ) );

            files.clear();
            vfs.GetFileList( files, "gp1", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 7 == files.size() );
            ASSERT_TRUE( HasName( files, "/gp1/data/sub/deep/file.bin" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Writing to a mounted pack is refused" )
        try
        {
            ASSERT_FALSE( vfs.DeleteFile( "gp1/readme.txt", false ) );
            ASSERT_FALSE( vfs.MountArchive( "gpwrite", "gptemp/basic.guppack", "guppack", "gpwrite", true, false ) );
            ASSERT_TRUE( vfs.FileExists( "gp1/readme.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Empty directories exist in a pack, and a file cannot also be a directory" )
        try
        {
            const CORE::CString dirPackPath = CORE::CombinePath( dir, "dirs.guppack" );
            {
                CORE::CFileAccess output( dirPackPath, "wb" );
                CGupPackBuilder builder( output );
                const CGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
                ASSERT_TRUE( builder.AddEntry( "a/file.txt", "x", 1, none ) );
                ASSERT_TRUE( builder.AddDirectory( "empty/leaf" ) );
                ASSERT_TRUE( builder.AddDirectory( "a" ) );                       // a directory that has entries too
                ASSERT_FALSE( builder.AddDirectory( "a/file.txt" ) );             // a file of that name exists
                ASSERT_FALSE( builder.AddDirectory( "A" ) );                      // differs only in case from a
                ASSERT_TRUE( builder.Finish() );
            }
            ASSERT_TRUE( vfs.MountArchive( "gpdir", "gptemp/dirs.guppack", "guppack", "gpdir", false, false ) );
            ASSERT_TRUE( vfs.DirExists( "gpdir/empty" ) );
            ASSERT_TRUE( vfs.DirExists( "gpdir/empty/leaf" ) );
            ASSERT_TRUE( vfs.DirExists( "gpdir/a" ) );
            ASSERT_FALSE( vfs.FileExists( "gpdir/empty/leaf" ) );             // a directory is not a file
            ASSERT_FALSE( vfs.FileExists( "gpdir/a" ) );
            ASSERT_TRUE( vfs.FileExists( "gpdir/a/file.txt" ) );
            VFS::CVFS::TStringVector listed;
            vfs.GetFileList( listed, "gpdir/empty/leaf", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( listed.empty() );
            listed.clear();
            vfs.GetDirList( listed, "gpdir/empty", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 1 == listed.size() && HasName( listed, "leaf/" ) );
            ASSERT_TRUE( vfs.GetFile( "gpdir/empty/leaf", "rb", false ).IsNULL() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpdir" ) );

            // a file and a directory under one name is refused by the builder
            CORE::CDynamicBuffer sink;
            CORE::CDynamicBufferAccess sinkAccess( sink );
            CGupPackBuilder conflicting( sinkAccess );
            const CGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
            ASSERT_TRUE( conflicting.AddEntry( "same", "x", 1, none ) );
            ASSERT_TRUE( conflicting.AddEntry( "same/child", "x", 1, none ) );
            ASSERT_FALSE( conflicting.Finish() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Packs written with the archive writer interface read back, with a chosen codec scope" )
        try
        {
            const CORE::CString writerPath = CORE::CombinePath( dir, "writer.guppack" );
            {
                CORE::CFileAccess output( writerPath, "wb" );
                VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "guppack" );
                ASSERT_FALSE( writer.IsNULL() );
                ASSERT_TRUE( writer->Open( output ) );

                VFS::CArchiveWriterEntrySettings plain;
                {
                    CORE::CMFileAccess source( configJson.GetConstBufferPtr(), configJson.GetDataSize() );
                    ASSERT_TRUE( writer->AddFile( "a/plain.json", source, plain ) );
                }
                VFS::CArchiveWriterEntrySettings deflated;
                deflated.compression = VFS::CArchiveWriterEntrySettings::COMPRESSION_DEFLATE;
                deflated.compressionLevel = 9;
                {
                    CORE::CMFileAccess source( configJson.GetConstBufferPtr(), configJson.GetDataSize() );
                    ASSERT_TRUE( writer->AddFile( "a/deflated.json", source, deflated ) );
                }
                VFS::CArchiveWriterEntrySettings streamed;
                streamed.compressionCodecName = "CompressionCodec/deflate";
                streamed.compressionCodecParameters[ "guppack.scope" ] = "stream";
                {
                    CORE::CMFileAccess source( bigText.GetConstBufferPtr(), bigText.GetDataSize() );
                    ASSERT_TRUE( writer->AddFile( "b/streamed.txt", source, streamed ) );
                }
                VFS::CArchiveWriterEntrySettings missingCodec;
                missingCodec.compressionCodecName = "CompressionCodec/doesnotexist";
                {
                    CORE::CMFileAccess source( configJson.GetConstBufferPtr(), configJson.GetDataSize() );
                    ASSERT_FALSE( writer->AddFile( "c/never.json", source, missingCodec ) );
                }
                ASSERT_TRUE( writer->Close() );
            }
            ASSERT_TRUE( vfs.MountArchive( "gpw", "gptemp/writer.guppack", "guppack", "gpw", false, false ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpw/a/plain.json", configJson ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpw/a/deflated.json", configJson ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpw/b/streamed.txt", bigText ) );
            ASSERT_FALSE( vfs.FileExists( "gpw/c/never.json" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpw" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Packs inside packs mount recursively, compressed or as passthrough, up to the depth limit" )
        try
        {
            const COnDemandOpeningOffScope onDemandOff( vfs );
            // level 4 inside 3 inside 2 inside 1 inside 0, each with a file of its own
            CORE::CDynamicBuffer inner;
            CORE::CString innerName;
            for ( int level = 4; level >= 0; --level )
            {
                GUCEF::vector< CORE::CString > names;
                GUCEF::vector< CORE::CDynamicBuffer > data;
                GUCEF::vector< CGupPackEntrySettings > settings;
                const CORE::CString levelText = "level " + CORE::UInt32ToString( (UInt32) level );
                Add( names, data, settings, "f.txt", MakeText( 2000, (UInt32) level ), Scope( GUPPACK_SCOPE_BLOCK ) );
                if ( level < 4 )
                {
                    CGupPackEntrySettings archive = Scope( GUPPACK_SCOPE_NONE );
                    archive.SetIsArchive( true );
                    archive.SetArchiveType( "guppack" );
                    archive.SetPassthrough( ( level % 2 ) == 0 );               // alternate raw and block compressed nested packs
                    if ( !archive.GetPassthrough() )
                        archive.SetScope( GUPPACK_SCOPE_BLOCK );
                    Add( names, data, settings, "nested/inner.guppack", inner, archive );
                }
                CGupPackBuilderSettings packSettings;
                packSettings.SetPackName( levelText );
                const CORE::CString levelPath = CORE::CombinePath( dir, "level" + CORE::UInt32ToString( (UInt32) level ) + ".guppack" );
                ASSERT_TRUE( BuildPack( levelPath, packSettings, names, data, settings ) );
                ASSERT_TRUE( ReadFileBytes( levelPath, inner ) );
            }

            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "gpnest" );
            settings.SetArchivePath( "gptemp/level0.guppack" );
            settings.SetArchiveType( "guppack" );
            settings.SetMountPath( "gpnest" );
            settings.SetAutoMountSubArchives( true );
            settings.SetAutoMountSubArchivesIsRecursive( true );
            ASSERT_TRUE( vfs.MountArchive( settings ) );

            ASSERT_TRUE( ReadEquals( vfs, "gpnest/f.txt", MakeText( 2000, 0 ) ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpnest/nested/inner.guppack/f.txt", MakeText( 2000, 1 ) ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpnest/nested/inner.guppack/nested/inner.guppack/f.txt", MakeText( 2000, 2 ) ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpnest/nested/inner.guppack/nested/inner.guppack/nested/inner.guppack/f.txt", MakeText( 2000, 3 ) ) );
            // the fourth level is beyond the depth limit of three levels of nesting
            ASSERT_FALSE( vfs.FileExists( "gpnest/nested/inner.guppack/nested/inner.guppack/nested/inner.guppack/nested/inner.guppack/f.txt" ) );

            // the nested pack file itself is an entry of its parent too
            ASSERT_TRUE( vfs.FileExists( "gpnest/nested/inner.guppack" ) );

            // unmounting the top unmounts what it mounted
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpnest" ) );
            ASSERT_FALSE( vfs.FileExists( "gpnest/f.txt" ) );
            ASSERT_FALSE( vfs.FileExists( "gpnest/nested/inner.guppack/f.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack inside a pack mounts from a resource without recursion when the settings do not ask for it" )
        try
        {
            const COnDemandOpeningOffScope onDemandOff( vfs );
            ASSERT_TRUE( vfs.MountArchive( "gpouter", "gptemp/level2.guppack", "guppack", "gpouter", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gpouter/nested/inner.guppack" ) );
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( "gpouter/nested/inner.guppack", "rb", false );
            ASSERT_FALSE( resource.IsNULL() );
            ASSERT_TRUE( vfs.MountArchive( "gpinner", resource, "guppack", "gpinner", false ) );
            resource = VFS::TBasicVfsResourcePtr();
            ASSERT_TRUE( ReadEquals( vfs, "gpinner/f.txt", MakeText( 2000, 3 ) ) );
            ASSERT_FALSE( vfs.FileExists( "gpinner/nested/inner.guppack/f.txt" ) );        // no recursion without settings
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpinner" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpouter" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Randomly damaged packs never crash the reader and never leave the VFS unusable" )
        try
        {
            // a small pack that uses every kind of entry
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< CGupPackEntrySettings > settings;
            Add( names, data, settings, "text/block.txt", MakeText( 3000, 7 ), Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, settings, "text/stream.txt", MakeText( 4000, 8 ), Scope( GUPPACK_SCOPE_STREAM ) );
            Add( names, data, settings, "bin/raw.bin", MakeRandom( 5000, 9 ), Scope( GUPPACK_SCOPE_NONE ) );
            for ( UInt32 i = 0; i < 12; ++i )
                Add( names, data, settings, "solid/f" + CORE::UInt32ToString( i ) + ".txt", MakeText( 150 + i, i ), Scope( ( i % 2 ) == 0 ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_NONE ) );
            CGupPackEntrySettings archive = Scope( GUPPACK_SCOPE_NONE );
            archive.SetIsArchive( true );
            archive.SetArchiveType( "guppack" );
            archive.SetPassthrough( true );
            CORE::CDynamicBuffer miniPack;
            {
                GUCEF::vector< CORE::CString > miniNames;
                GUCEF::vector< CORE::CDynamicBuffer > miniData;
                GUCEF::vector< CGupPackEntrySettings > miniSettings;
                Add( miniNames, miniData, miniSettings, "mini.txt", MakeText( 500, 3 ), Scope( GUPPACK_SCOPE_BLOCK ) );
                ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "mini.guppack" ), CGupPackBuilderSettings(), miniNames, miniData, miniSettings ) );
                ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "mini.guppack" ), miniPack ) );
            }
            Add( names, data, settings, "nested/mini.guppack", miniPack, archive );
            CGupPackBuilderSettings packSettings;
            packSettings.SetPackName( "fuzz" );
            packSettings.SetUseSolidBlocks( true );
            const CORE::CString goodPath = CORE::CombinePath( dir, "fuzzbase.guppack" );
            ASSERT_TRUE( BuildPack( goodPath, packSettings, names, data, settings ) );
            CORE::CDynamicBuffer good;
            ASSERT_TRUE( ReadFileBytes( goodPath, good ) );

            UInt32 x = 0x1234567u;
            UInt32 mounted = 0;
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
                        // most damage goes where the structure is: the header, the tables at the end of the file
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
                    // damage to the header is only interesting when the checksum does not stop it
                    if ( kind == 2 || kind == 3 )
                        FixHeaderCrc( bad );
                }

                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "fuzz.guppack" ), bad ) );
                VFS::CArchiveSettings mountSettings;
                mountSettings.SetArchiveName( "gpfuzz" );
                mountSettings.SetArchivePath( "gptemp/fuzz.guppack" );
                mountSettings.SetArchiveType( "guppack" );
                mountSettings.SetMountPath( "gpfuzz" );
                mountSettings.SetAutoMountSubArchives( true );
                mountSettings.SetAutoMountSubArchivesIsRecursive( true );
                if ( vfs.MountArchive( mountSettings ) )
                {
                    ++mounted;
                    VFS::CVFS::TStringVector files;
                    vfs.GetFileList( files, "gpfuzz", true, true, CORE::CString::EmptyStringSet );
                    for ( VFS::CVFS::TStringVector::const_iterator f = files.begin(); f != files.end(); ++f )
                    {
                        CORE::CDynamicBuffer ignored;
                        ReadAll( vfs, (*f), ignored );        // the content of a damaged pack may or may not read: it must not crash
                    }
                    vfs.UnmountArchiveByName( "gpfuzz" );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Damaged pack rounds: " + CORE::UInt32ToString( rounds ) + ", still mounted: " + CORE::UInt32ToString( mounted ) );

            // the VFS still works afterwards
            ASSERT_TRUE( vfs.MountArchive( "gpfuzzgood", "gptemp/fuzzbase.guppack", "guppack", "gpfuzzgood", false, false ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpfuzzgood/text/block.txt", MakeText( 3000, 7 ) ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpfuzzgood" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // protection: signed packs, encrypted blocks, protected sections with hidden names
    // ------------------------------------------------------------------------------------------------

    STestKeys keys;
    CGupPackStaticKeyProvider provider;
    provider.AddKey( keys.keyId, keys.domainId, 1, keys.contentKey );
    CGupPackStaticKeyProvider wrongProvider;
    wrongProvider.AddKey( keys.keyId, keys.domainId, 1, keys.otherContentKey );
    CGupPackStaticKeyProvider emptyProvider;

    GUCEF::vector< CORE::CString > secureNames;
    GUCEF::vector< CORE::CDynamicBuffer > secureData;
    GUCEF::vector< CGupPackEntrySettings > secureSettings;
    FillSecureEntries( secureNames, secureData, secureSettings );

    const CORE::CString signedPath = CORE::CombinePath( dir, "signed.guppack" );
    const CORE::CString sealedPath = CORE::CombinePath( dir, "sealed.guppack" );
    const CORE::CString hiddenPath = CORE::CombinePath( dir, "hidden.guppack" );

    // ------------------------------------------------------------------------------------------------
    // the split layout: the index in one file, the blocks in volume files next to it
    // ------------------------------------------------------------------------------------------------

    const CORE::CString splitPath = CORE::CombinePath( dir, "split.guppack" );
    const CORE::CString splitSigPath = CORE::CombinePath( dir, "splitsig.guppack" );
    const CORE::CString splitHiddenPath = CORE::CombinePath( dir, "splithidden.guppack" );
    const CORE::CString splitOtherPath = CORE::CombinePath( dir, "splitother.guppack" );

    GUCEF_TESTFW_TESTCASE( "Test: A split pack that is not mounted from a file in a directory is refused" )
        try
        {
            {
                CTestVolumeSink sink( splitPath );
                CGupPackBuilderSettings settings = SecureSettings( keys, "split", 0 );
                settings.SetVolumeSink( &sink );
                settings.SetMaxVolumeSize( 40000 );
                ASSERT_TRUE( BuildPack( splitPath, settings, secureNames, secureData, secureSettings ) );
                ASSERT_TRUE( CORE::FileExists( sink.GetVolumePath( 1 ) ) );
            }
            CORE::CDynamicBuffer indexBytes;
            ASSERT_TRUE( ReadFileBytes( splitPath, indexBytes ) );
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< CGupPackEntrySettings > settings;
            CGupPackEntrySettings archive;
            archive.SetIsArchive( true );
            archive.SetArchiveType( "guppack" );
            Add( names, data, settings, "nested/split.guppack", indexBytes, archive );
            const CORE::CString outerPath = CORE::CombinePath( dir, "splitouter.guppack" );
            ASSERT_TRUE( BuildPack( outerPath, CGupPackBuilderSettings(), names, data, settings ) );
            ASSERT_TRUE( vfs.MountArchive( "gpsplitouter", "gptemp/splitouter.guppack", "guppack", "gpsplitouter", false, false ) );
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( "gpsplitouter/nested/split.guppack", "rb", false );
            ASSERT_FALSE( resource.IsNULL() );
            ASSERT_FALSE( vfs.MountArchive( "gpsplitinner", resource, "guppack", "gpsplitinner", false ) );
            resource = VFS::TBasicVfsResourcePtr();
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsplitouter" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // overlays: a base and patch packs that replace, add and hide entries
    // ------------------------------------------------------------------------------------------------

    const CORE::CString ovBasePath = CORE::CombinePath( dir, "ovbase.guppack" );
    const CORE::CString ovPatch1Path = CORE::CombinePath( dir, "ovp1.guppack" );
    const CORE::CString ovPatch2Path = CORE::CombinePath( dir, "ovp2.guppack" );
    const CORE::CDynamicBuffer ovA0 = MakeText( 1000, 31 ), ovB0 = MakeText( 2000, 32 ), ovC0 = MakeRandom( 70000, 33 ), ovD0 = MakeText( 500, 34 ), ovOld0 = MakeText( 700, 35 );
    const CORE::CDynamicBuffer ovA1 = MakeText( 1500, 41 ), ovNew1 = MakeText( 900, 42 );
    const CORE::CDynamicBuffer ovNew2 = MakeText( 1200, 51 ), ovB2 = MakeText( 300, 52 );
    UInt8 ovBaseDigest[ 32 ], ovP1Digest[ 32 ], ovP2Digest[ 32 ];
    UInt8 ovBaseId[ 16 ], ovP1Id[ 16 ], ovP2Id[ 16 ];
    memset( ovBaseId, 0, 16 ); ovBaseId[ 0 ] = 1;
    memset( ovP1Id, 0, 16 ); ovP1Id[ 0 ] = 2;
    memset( ovP2Id, 0, 16 ); ovP2Id[ 0 ] = 3;

    // ------------------------------------------------------------------------------------------------
    // sealed prefixes: nothing else can serve the paths of a protected tree
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A sealed prefix is served by the pack that it is sealed for and by nothing that shadows it" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded );
            ASSERT_TRUE( keys.ready );
            ASSERT_TRUE( BuildPack( signedPath, SecureSettings( keys, "signed", 1 ), secureNames, secureData, secureSettings ) );
            SetPolicy( keys, &provider, "/gpsealed", 1 );
            ASSERT_FALSE( vfs.IsPrefixSealed( "gpsealed" ) );
            ASSERT_TRUE( vfs.SealPrefix( "/gpsealed/", "guppack" ) );
            ASSERT_TRUE( vfs.IsPrefixSealed( "gpsealed" ) );
            ASSERT_TRUE( vfs.IsPrefixSealed( "GPSealed//" ) );                     // the variants of the prefix are the prefix

            // the pack that it is sealed for mounts there
            ASSERT_TRUE( vfs.MountArchive( "gpsealed", "gptemp/signed.guppack", "guppack", "gpsealed", false, false ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpsealed/secret/config.json", secureData[ 1 ] ) );

            // loose files of the file system and any other archive type do not, at the prefix, below it, in a variant of it or above it
            ASSERT_FALSE( vfs.MountArchive( "gpshadow1", "gptemp", "FileSystem", "gpsealed", false, false, dir ) );
            ASSERT_FALSE( vfs.MountArchive( "gpshadow2", "gptemp", "FileSystem", "gpsealed/secret", false, false, dir ) );
            ASSERT_FALSE( vfs.MountArchive( "gpshadow3", "gptemp", "FileSystem", "GPSEALED", false, false, dir ) );
            ASSERT_FALSE( vfs.MountArchive( "gpshadow4", "gptemp", "FileSystem", "/gpsealed//", false, false, dir ) );
            ASSERT_FALSE( vfs.MountArchive( "gpshadow5", "gptemp", "FileSystem", "", false, false, dir ) );       // the root of the VFS serves every path
            ASSERT_FALSE( vfs.MountArchive( "gpshadow6", "gptemp", "FileSystem", "/", false, false, dir ) );
            // a pack of the type that has the prefix sealed but is at a place that serves it is not a way around the policy: the policy of the application decides about the pack
            ASSERT_FALSE( vfs.FileExists( "gpsealed/signed.guppack" ) );
            ASSERT_FALSE( vfs.FileExists( "gpsealed/secret/signed.guppack" ) );

            // an alias for another mount that would make it serve the prefix is refused
            VFS::CVFS::TStringVector aliasOfTemp;
            ASSERT_FALSE( vfs.AddMountAlias( "gptemp", "gpsealed" ) );
            ASSERT_FALSE( vfs.FileExists( "gpsealed/signed.guppack" ) );

            // what is outside of the prefix is as it was
            ASSERT_TRUE( vfs.MountArchive( "gpoutside", "gptemp", "FileSystem", "gpoutside", false, false, dir ) );
            ASSERT_TRUE( vfs.FileExists( "gpoutside/signed.guppack" ) );
            ASSERT_TRUE( vfs.MountArchive( "gpsealedlike", "gptemp", "FileSystem", "gpsealedlike", false, false, dir ) );      // another name that starts the same
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsealedlike" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpoutside" ) );

            // after the seal is lifted the prefix is a path like any other
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsealed" ) );
            ASSERT_TRUE( vfs.UnsealPrefix( "gpsealed" ) );
            ASSERT_FALSE( vfs.IsPrefixSealed( "gpsealed" ) );
            ASSERT_TRUE( vfs.MountArchive( "gpshadow1", "gptemp", "FileSystem", "gpsealed", false, false, dir ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpshadow1" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        vfs.UnsealPrefix( "gpsealed" );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A prefix can be sealed for the type of the archive that is mounted above it" )
        try
        {
            ASSERT_TRUE( vfs.MountArchive( "gpabove", "gptemp", "FileSystem", "gpabove", false, false, dir ) );
            ASSERT_FALSE( vfs.SealPrefix( "gpabove/data", "guppack" ) );
            ASSERT_TRUE( vfs.SealPrefix( "gpabove/data", "FileSystem" ) );
            ASSERT_TRUE( vfs.IsPrefixSealed( "gpabove/data" ) );
            ASSERT_TRUE( vfs.FileExists( "gpabove/signed.guppack" ) );                                                    // what is mounted goes on
            ASSERT_FALSE( vfs.MountArchive( "gpabove2", "gptemp", "FileSystem", "gpabove", false, false, dir ) );       // nothing comes above it later
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        vfs.UnsealPrefix( "gpabove/data" );
        vfs.UnmountArchiveByName( "gpabove" );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A prefix cannot be sealed while something else already serves it" )
        try
        {
            ASSERT_TRUE( vfs.MountArchive( "gpcollide", "gptemp", "FileSystem", "gpcollide", false, false, dir ) );
            ASSERT_FALSE( vfs.SealPrefix( "gpcollide", "guppack" ) );
            ASSERT_FALSE( vfs.SealPrefix( "gpcollide/sub", "guppack" ) );
            ASSERT_FALSE( vfs.IsPrefixSealed( "gpcollide" ) );
            ASSERT_TRUE( vfs.SealPrefix( "gpcollide", "FileSystem" ) );              // sealed for the type that serves it
            ASSERT_TRUE( vfs.UnsealPrefix( "gpcollide" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpcollide" ) );
            ASSERT_FALSE( vfs.SealPrefix( "", "guppack" ) );
            ASSERT_FALSE( vfs.SealPrefix( "gpx", "" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        vfs.UnsealPrefix( "gpcollide" );
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // rollback: the record of what was accepted, and the release catalog
    // ------------------------------------------------------------------------------------------------

    // ------------------------------------------------------------------------------------------------
    // the reference packs: their bytes are pinned, so that the format cannot change unnoticed
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The mount settings reach the library: the policy is looked up by the mount path, blocks are verified when asked, and the cache budget is accepted" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded );
            ASSERT_TRUE( keys.ready );
            ASSERT_TRUE( BuildPack( signedPath, SecureSettings( keys, "signed", 1 ), secureNames, secureData, secureSettings ) );

            // the policy that applies is the one of the mount path, not the one of the name of the archive
            SetPolicy( keys, &provider, "/gpmountpath", 1 );
            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "gpmountname" );
            settings.SetArchivePath( "gptemp/signed.guppack" );
            settings.SetArchiveType( "guppack" );
            settings.SetMountPath( "gpmountpath" );
            ASSERT_TRUE( vfs.MountArchive( settings ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpmountpath/secret/config.json", secureData[ 1 ] ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmountname" ) );

            settings.SetArchiveName( "gpmountpath" );                      // named like the policy, mounted somewhere else
            settings.SetMountPath( "gpelsewhere" );
            ASSERT_FALSE( vfs.MountArchive( settings ) );

            // a pack of profile 0 that has a damaged block: served as it is, unless the mount asks for verification
            CORE::CDynamicBuffer pack;
            ASSERT_TRUE( ReadFileBytes( basicPath, pack ) );
            static_cast< UInt8* >( pack.GetBufferPtr() )[ 4096 ] ^= 0xFF;
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "mflipped.guppack" ), pack ) );
            CORE::CDynamicBuffer content;
            VFS::CArchiveSettings plain;
            plain.SetArchiveName( "gpmflip" );
            plain.SetArchivePath( "gptemp/mflipped.guppack" );
            plain.SetArchiveType( "guppack" );
            plain.SetMountPath( "gpmflip" );
            ASSERT_TRUE( vfs.MountArchive( plain ) );
            ASSERT_TRUE( ReadAll( vfs, "gpmflip/readme.txt", content ) );
            ASSERT_FALSE( content == readmeText );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmflip" ) );

            VFS::CArchiveSettings verified = plain;
            verified.GetArchiveSpecificSettings().Set( "verifyBlocks", CORE::CVariant( "always" ) );
            ASSERT_TRUE( vfs.MountArchive( verified ) );
            ASSERT_FALSE( ReadAll( vfs, "gpmflip/readme.txt", content ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpmflip/data/config.json", configJson ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmflip" ) );

            // a cache of no size reads as well, a cache of a few blocks too
            VFS::CArchiveSettings noCache = plain;
            noCache.GetArchiveSpecificSettings().Set( "blockCacheBytes", CORE::CVariant( "0" ) );
            noCache.SetArchivePath( "gptemp/basic.guppack" );
            ASSERT_TRUE( vfs.MountArchive( noCache ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpmflip/data/config.json", configJson ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpmflip/docs/big.txt", bigText ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmflip" ) );
            VFS::CArchiveSettings smallCache = noCache;
            smallCache.GetArchiveSpecificSettings().Set( "blockCacheBytes", CORE::CVariant( "200000" ) );
            ASSERT_TRUE( vfs.MountArchive( smallCache ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpmflip/data/random.bin", randomBin ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmflip" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The patch packs of a mount are served through the settings of the mount, listed as one tree, and a name that is a path is refused" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded );
            ASSERT_TRUE( keys.ready );
            GUCEF::vector< CORE::CString > names, none;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "game/a.txt" ); data.push_back( ovA0 );
            names.push_back( "game/b.txt" ); data.push_back( ovB0 );
            names.push_back( "game/sub/d.txt" ); data.push_back( ovD0 );
            ASSERT_TRUE( BuildChainPack( ovBasePath, ChainSettings( keys, "ovbase", 1, 1, GUCEF_NULL, GUCEF_NULL ), names, data, none, ovBaseDigest ) );
            names.clear(); data.clear();
            names.push_back( "game/a.txt" ); data.push_back( ovA1 );
            names.push_back( "game/new.txt" ); data.push_back( ovNew1 );
            GUCEF::vector< CORE::CString > tombstones;
            tombstones.push_back( "game/b.txt" );
            ASSERT_TRUE( BuildChainPack( ovPatch1Path, ChainSettings( keys, "ovp1", 2, 2, ovBaseId, ovBaseDigest ), names, data, tombstones, ovP1Digest ) );

            SetPolicy( keys, &provider, "/gpov", 1 );
            ASSERT_TRUE( vfs.MountArchive( OverlaySettings( "ovp1.guppack" ) ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/a.txt", ovA1 ) );              // replaced by the patch
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/new.txt", ovNew1 ) );          // added by the patch
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/sub/d.txt", ovD0 ) );          // as in the base
            ASSERT_FALSE( vfs.FileExists( "gpov/game/b.txt" ) );                    // hidden by the patch
            VFS::CVFS::TStringVector listed;
            vfs.GetFileList( listed, "gpov/game", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 2 == listed.size() );                                      // a and new
            ASSERT_TRUE( HasName( listed, "a.txt" ) && HasName( listed, "new.txt" ) );
            listed.clear();
            vfs.GetFileList( listed, "gpov", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 3 == listed.size() );
            ASSERT_TRUE( HasName( listed, "/gpov/game/sub/d.txt" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpov" ) );

            // names that are paths, and packs that are not there or not of the chain
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "../vfspluginGUPPACK_TestApp/ovp1.guppack" ) ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "sub/ovp1.guppack" ) ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "missing.guppack" ) ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovbase.guppack" ) ) );
            ASSERT_FALSE( vfs.FileExists( "gpov/game/a.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The VFS file access of the plugin lets the library load, read and write packs through VFS paths" )
        try
        {
            CORE::DeleteFile( CORE::CombinePath( dir, "vfsaccess.bin" ) );
            ASSERT_TRUE( vfs.AddRoot( dir, "GupPackWritableDir", true, false, "gpwritable" ) );
            CGupPackVfsFileAccess access( vfs );

            // a file is made, written and found through VFS paths only
            ASSERT_FALSE( access.FileExists( "gpwritable/vfsaccess.bin" ) );
            ASSERT_TRUE( access.OpenForRead( "gpwritable/vfsaccess.bin" ).IsNULL() );
            {
                CORE::IOAccessPtr created = access.Create( "gpwritable/vfsaccess.bin" );
                ASSERT_FALSE( created.IsNULL() );
                ASSERT_TRUE( 5 == created->Write( "guppk", 1, 5 ) );
            }
            ASSERT_TRUE( access.FileExists( "gpwritable/vfsaccess.bin" ) );
            {
                CORE::IOAccessPtr opened = access.OpenForRead( "gpwritable/vfsaccess.bin" );
                ASSERT_FALSE( opened.IsNULL() );
                char back[ 6 ];
                ASSERT_TRUE( 5 == opened->Read( back, 1, 5 ) );
                ASSERT_TRUE( 0 == memcmp( back, "guppk", 5 ) );
            }

            // a pack in the split layout is built, and loaded again, with VFS paths: the volumes are found next to the index
            TGupPackFileAccessPtr shared( GUCEF_NEW CGupPackVfsFileAccess( vfs ) );
            {
                CGupPackFileVolumeSink sink( "gpwritable/vfssplit.guppack", shared );
                CGupPackBuilderSettings settings;
                settings.SetVolumeSink( &sink );
                settings.SetMaxVolumeSize( 40000 );
                CORE::IOAccessPtr output = shared->Create( "gpwritable/vfssplit.guppack" );
                ASSERT_FALSE( output.IsNULL() );
                CGupPackBuilder builder( *output, settings );
                ASSERT_TRUE( builder.AddEntry( "big.bin", randomBin.GetConstBufferPtr(), randomBin.GetDataSize(), Scope( GUPPACK_SCOPE_NONE ) ) );
                ASSERT_TRUE( builder.AddEntry( "readme.txt", readmeText.GetConstBufferPtr(), readmeText.GetDataSize(), Scope( GUPPACK_SCOPE_BLOCK ) ) );
                ASSERT_TRUE( builder.Finish() );
                ASSERT_TRUE( access.FileExists( "gpwritable/vfssplit.001.gupvol" ) );
            }
            CGupPackLoader loader( shared );
            CGupPackSet set;
            ASSERT_TRUE( loader.LoadSet( "gpwritable/vfssplit.guppack", CORE::CString::StringVector(), set ) );
            UInt32 id = 0, local = 0;
            ASSERT_TRUE( set.ResolveFile( "big.bin", id ) );
            TGupPackReaderPtr bigReader = set.GetReaderOf( id, local );
            CGupPackEntryIOAccess stream( bigReader, local );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( content.Append( stream ) == randomBin.GetDataSize() );
            ASSERT_TRUE( content == randomBin );
            ASSERT_TRUE( set.ResolveFile( "readme.txt", id ) );
            TGupPackReaderPtr readmeReader = set.GetReaderOf( id, local );
            CGupPackEntryIOAccess readme( readmeReader, local );
            content.Clear();
            ASSERT_TRUE( content.Append( readme ) == readmeText.GetDataSize() );
            ASSERT_TRUE( content == readmeText );
            ASSERT_TRUE( loader.LoadSet( "gpwritable/nothing.guppack", CORE::CString::StringVector(), set ) == false );

            // and the plugin's own VFS can mount the pack that the library wrote through it
            ASSERT_TRUE( vfs.MountArchive( "gpvfssplit", "gptemp/vfssplit.guppack", "guppack", "gpvfssplit", false, false ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpvfssplit/big.bin", randomBin ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpvfssplit" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "GupPackWritableDir" ) );
            CORE::DeleteFile( CORE::CombinePath( dir, "vfsaccess.bin" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Unmounting a pack that has been used" )
        try
        {
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gp1" ) );
            ASSERT_FALSE( vfs.FileExists( "gp1/readme.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
