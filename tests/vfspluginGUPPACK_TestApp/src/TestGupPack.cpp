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
#include <stdlib.h>
#include <dlfcn.h>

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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H
#include "vfspluginGUPPACK_CGupPackBuilder.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#include "vfspluginGUPPACK_CGupPackArchiveWriter.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "vfspluginGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "vfspluginGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "vfspluginGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H
#include "vfspluginGUPPACK_CGupPackWorkers.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKWORKERS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H
#include "vfspluginGUPPACK_CGupPackMemoryStateStore.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMEMORYSTATESTORE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H
#include "vfspluginGUPPACK_CGupPackCatalog.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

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

using namespace GUCEF;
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

/** reads a range of a file through the VFS and compares it with the same range of the expected content */
static bool
RangeEquals( VFS::CVFS& vfs, const CORE::CString& path, const CORE::CDynamicBuffer& expected, UInt32 offset, UInt32 size )
{
    VFS::TBasicVfsResourcePtr file = vfs.GetFile( path, "rb", false );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( 0 != access->Setpos( offset ) )
        return false;
    CORE::CDynamicBuffer got( size, true );
    got.SetDataSize( size );
    if ( size != access->Read( got.GetBufferPtr(), 1, size ) )
        return false;
    return 0 == memcmp( got.GetConstBufferPtr(), static_cast< const UInt8* >( expected.GetConstBufferPtr() ) + offset, size );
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
static UInt64 GetU64( const CORE::CDynamicBuffer& b, UInt32 at ) { return (UInt64) GetU32( b, at ) | ( (UInt64) GetU32( b, at + 4 ) << 32 ); }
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
           const SGupPackBuilderSettings& packSettings                  ,
           const GUCEF::vector< CORE::CString >& names                  ,
           const GUCEF::vector< CORE::CDynamicBuffer >& data           ,
           const GUCEF::vector< SGupPackEntrySettings >& settings       )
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

static SGupPackEntrySettings
Scope( EGupPackCompressionScope scope )
{
    SGupPackEntrySettings settings;
    settings.scope = scope;
    return settings;
}

/*-------------------------------------------------------------------------*/

static void
Add( GUCEF::vector< CORE::CString >& names, GUCEF::vector< CORE::CDynamicBuffer >& data, GUCEF::vector< SGupPackEntrySettings >& settings,
     const CORE::CString& name, const CORE::CDynamicBuffer& content, const SGupPackEntrySettings& entrySettings )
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
static SGupPackBuilderSettings
SecureSettings( const STestKeys& keys, const CORE::CString& name, UInt32 profile )
{
    SGupPackBuilderSettings settings;
    settings.packName = name;
    memcpy( settings.titleId, keys.titleId, 16 );
    settings.generation = 5;
    settings.security.sign = profile >= 1;
    memcpy( settings.security.signingSeed, keys.seed, 32 );
    settings.security.channel = 1;
    settings.security.claimedProfile = profile;
    memcpy( settings.security.keyId, keys.keyId, 16 );
    memcpy( settings.security.contentDomainId, keys.domainId, 16 );
    memcpy( settings.security.contentKey, keys.contentKey, 32 );
    settings.security.encryptBlocks = profile >= 2;
    settings.security.protectSections = profile >= 3;
    settings.security.hiddenNames = profile >= 3;
    return settings;
}

static void
FillSecureEntries( GUCEF::vector< CORE::CString >& names, GUCEF::vector< CORE::CDynamicBuffer >& data, GUCEF::vector< SGupPackEntrySettings >& settings )
{
    Add( names, data, settings, "secret/readme.txt", MakeText( 14, 21 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "secret/config.json", MakeText( 30000, 22 ), Scope( GUPPACK_SCOPE_BLOCK ) );
    Add( names, data, settings, "secret/random.bin", MakeRandom( 150000, 23 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "secret/stream.txt", MakeText( 90000, 24 ), Scope( GUPPACK_SCOPE_STREAM ) );
    Add( names, data, settings, "other/empty.dat", CORE::CDynamicBuffer(), Scope( GUPPACK_SCOPE_BLOCK ) );
}

/** puts the volumes of a split pack next to its index file */
class CTestVolumeSink : public IGupPackVolumeSink
{
    public:

    explicit CTestVolumeSink( const CORE::CString& indexPath ) : m_opener( indexPath ) {}

    virtual CORE::IOAccessPtr CreateVolume( UInt32 volumeIndex ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( m_opener.GetVolumePath( volumeIndex ), "wb" ) );
        if ( !access->Opened() )
            return CORE::IOAccessPtr();
        return access;
    }

    CORE::CString GetVolumePath( UInt32 volumeIndex ) const { return m_opener.GetVolumePath( volumeIndex ); }

    private:

    CGupPackFileVolumeOpener m_opener;
};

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
static SGupPackBuilderSettings
ChainSettings( const STestKeys& keys, const CORE::CString& name, UInt8 packIdByte, UInt64 generation, const UInt8* basePackId, const UInt8* baseRootDigest )
{
    SGupPackBuilderSettings settings = SecureSettings( keys, name, 1 );
    memset( settings.packId, 0, 16 );
    settings.packId[ 0 ] = packIdByte;
    settings.generation = generation;
    if ( GUCEF_NULL != basePackId )
    {
        settings.overlay = true;
        memcpy( settings.basePackId, basePackId, 16 );
        memcpy( settings.baseRootDigest, baseRootDigest, 32 );
    }
    return settings;
}

/** builds a signed pack with entries and tombstones and gives its root digest */
static bool
BuildChainPack( const CORE::CString& path, const SGupPackBuilderSettings& settings, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data,
                const GUCEF::vector< CORE::CString >& tombstones, UInt8* rootDigest )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < names.size(); ++i )
        if ( !builder.AddEntry( names[ i ], data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), SGupPackEntrySettings() ) )
            return false;
    for ( size_t i = 0; i < tombstones.size(); ++i )
        if ( !builder.AddTombstone( tombstones[ i ] ) )
            return false;
    return builder.Finish() && builder.GetRootDigest( rootDigest );
}

/** the entries of the reference packs: every way of storing an entry that the format has, in sizes that keep the files small */
static void
FillVectorEntries( GUCEF::vector< CORE::CString >& names, GUCEF::vector< CORE::CDynamicBuffer >& data, GUCEF::vector< SGupPackEntrySettings >& settings )
{
    Add( names, data, settings, "docs/readme.txt", MakeText( 300, 101 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "docs/config.json", MakeText( 6000, 102 ), Scope( GUPPACK_SCOPE_BLOCK ) );
    Add( names, data, settings, "docs/stream.json", MakeText( 20000, 103 ), Scope( GUPPACK_SCOPE_STREAM ) );
    Add( names, data, settings, "bin/random.dat", MakeRandom( 5000, 104 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "small/a.txt", MakeText( 40, 105 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "small/b.txt", MakeText( 60, 106 ), Scope( GUPPACK_SCOPE_NONE ) );
    Add( names, data, settings, "small/c.txt", MakeText( 80, 107 ), Scope( GUPPACK_SCOPE_NONE ) );
}

static CORE::CString
HexText( const UInt8* bytes, UInt32 size )
{
    static const char* hex = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < size; ++i )
    {
        text += hex[ bytes[ i ] >> 4 ];
        text += hex[ bytes[ i ] & 0x0F ];
    }
    return text;
}

/** the digest of a file as hexadecimal text, empty if the file cannot be read */
static CORE::CString
FileDigestText( const CORE::CString& path )
{
    CORE::CDynamicBuffer bytes;
    if ( !ReadFileBytes( path, bytes ) )
        return CORE::CString::Empty;
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    static const char* hex = "0123456789abcdef";
    char text[ 65 ];
    for ( UInt32 i = 0; i < 32; ++i )
    {
        text[ i * 2 ] = hex[ digest[ i ] >> 4 ];
        text[ i * 2 + 1 ] = hex[ digest[ i ] & 0x0F ];
    }
    text[ 64 ] = 0;
    return CORE::CString( text );
}

/**
 *  Builds the reference packs into a directory: an open pack, a signed pack, an encrypted pack, and a pack with
 *  hidden names in the split layout. Everything is derived from the fixed test values of STestKeys, so the files are
 *  the same on every run and on every platform that has the same deflate implementation.
 */
static bool
BuildReferencePacks( const STestKeys& keys, const CORE::CString& directory, GUCEF::vector< CORE::CString >& files )
{
    GUCEF::vector< CORE::CString > names;
    GUCEF::vector< CORE::CDynamicBuffer > data;
    GUCEF::vector< SGupPackEntrySettings > settings;
    FillVectorEntries( names, data, settings );

    // a pack inside the pack, stored as it is so that it can be mounted without being copied
    {
        CORE::CDynamicBuffer innerBytes;
        {
            const CORE::CString innerPath = CORE::CombinePath( directory, "vec_inner.guppack" );
            GUCEF::vector< CORE::CString > innerNames;
            GUCEF::vector< CORE::CDynamicBuffer > innerData;
            GUCEF::vector< SGupPackEntrySettings > innerSettings;
            Add( innerNames, innerData, innerSettings, "inner.txt", MakeText( 200, 110 ), Scope( GUPPACK_SCOPE_NONE ) );
            if ( !BuildPack( innerPath, SGupPackBuilderSettings(), innerNames, innerData, innerSettings ) || !ReadFileBytes( innerPath, innerBytes ) )
                return false;
            CORE::DeleteFile( innerPath );
        }
        SGupPackEntrySettings nested;
        nested.passthrough = true;
        nested.isArchive = true;
        nested.archiveType = "guppack";
        Add( names, data, settings, "nested/inner.guppack", innerBytes, nested );
    }

    const char* const profileNames[ 4 ] = { "vec_p0", "vec_p1", "vec_p2", "vec_p3" };
    for ( UInt32 profile = 0; profile < 4; ++profile )
    {
        const CORE::CString indexPath = CORE::CombinePath( directory, CORE::CString( profileNames[ profile ] ) + ".guppack" );
        SGupPackBuilderSettings packSettings = SecureSettings( keys, profileNames[ profile ], profile );
        memset( packSettings.packId, 0, 16 );
        packSettings.packId[ 0 ] = (UInt8) ( 0xA0 + profile );
        packSettings.generation = 1;
        packSettings.useSolidBlocks = true;
        packSettings.creatorTool = "guppack reference";
        if ( profile == 0 )
            packSettings.security.sign = false;
        CTestVolumeSink sink( indexPath );
        if ( profile == 3 )
        {
            packSettings.volumeSink = &sink;
            packSettings.maxVolumeSize = 16384;
        }
        if ( !BuildPack( indexPath, packSettings, names, data, settings ) )
            return false;
        files.push_back( indexPath );
        for ( UInt32 v = 0; profile == 3 && CORE::FileExists( sink.GetVolumePath( v ) ); ++v )
            files.push_back( sink.GetVolumePath( v ) );
    }
    return true;
}

/** a task of the task manager that reads entries of a mounted pack, in whole and in pieces at other places, and counts what it got wrong */
class CPackReaderTask : public CORE::CTaskConsumer
{
    public:

    CPackReaderTask( VFS::CVFS& vfs, const CORE::CString& mountName, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data, UInt32 seed )
        : CORE::CTaskConsumer(), m_vfs( vfs ), m_mount( mountName ), m_names( names ), m_data( data ), m_seed( seed ), m_reads( 0 ), m_wrong( 0 ), m_done( false ) {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestGupPack::CPackReaderTask"; }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE { m_done.Store( true ); }

    bool IsDone( void ) const { return m_done.Load(); }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt32 x = m_seed;
        for ( int round = 0; round < 3; ++round )
        {
            for ( size_t i = 0; i < m_names.size(); ++i )
            {
                // the whole entry, in steps that are not the size of a block
                VFS::TBasicVfsResourcePtr file = m_vfs.GetFile( m_mount + "/" + m_names[ i ], "rb", false );
                if ( file.IsNULL() ) { ++m_wrong; continue; }
                CORE::IOAccessPtr access = file->GetAccess();
                CORE::CDynamicBuffer got( true );
                UInt8 step[ 50000 ];
                UInt32 n = 0;
                while ( 0 != ( n = access->Read( step, 1, sizeof( step ) ) ) )
                    got.Append( step, n );
                ++m_reads;
                if ( !( got == m_data[ i ] ) )
                    ++m_wrong;

                // pieces at places in the entry
                for ( int piece = 0; piece < 20 && m_data[ i ].GetDataSize() > 10; ++piece )
                {
                    x = x * 1664525u + 1013904223u;
                    const UInt32 size = m_data[ i ].GetDataSize();
                    const UInt32 offset = ( x >> 4 ) % size;
                    x = x * 1664525u + 1013904223u;
                    UInt32 length = 1 + ( ( x >> 4 ) % 150000 );
                    if ( length > size - offset )
                        length = size - offset;
                    CORE::CDynamicBuffer part( length, true );
                    part.SetDataSize( length );
                    if ( 0 != access->Setpos( offset ) || length != access->Read( part.GetBufferPtr(), 1, length ) ||
                         0 != memcmp( part.GetConstBufferPtr(), static_cast< const UInt8* >( m_data[ i ].GetConstBufferPtr() ) + offset, length ) )
                        ++m_wrong;
                    ++m_reads;
                }
            }
        }
        return true;
    }

    VFS::CVFS& m_vfs;
    CORE::CString m_mount;
    const GUCEF::vector< CORE::CString >& m_names;
    const GUCEF::vector< CORE::CDynamicBuffer >& m_data;
    UInt32 m_seed;
    UInt32 m_reads;
    UInt32 m_wrong;
    MT::CTAtomic< bool > m_done;
};

typedef CORE::CTSharedPtr< CPackReaderTask, MT::CMutex > TPackReaderTaskPtr;

/** the outcome of reading every entry of a mounted pack */
struct SReadOutcome
{
    SReadOutcome( void ) : succeeded( 0 ), failed( 0 ), wrong( 0 ) {}
    UInt32 succeeded;
    UInt32 failed;
    UInt32 wrong;
};

static SReadOutcome
ReadEverything( VFS::CVFS& vfs, const CORE::CString& mountName, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data )
{
    SReadOutcome outcome;
    for ( size_t i = 0; i < names.size(); ++i )
    {
        CORE::CDynamicBuffer content;
        if ( vfs.FileExists( mountName + "/" + names[ i ] ) && ReadAll( vfs, mountName + "/" + names[ i ], content ) )
        {
            if ( content == data[ i ] )
                ++outcome.succeeded;
            else
                ++outcome.wrong;
        }
        else
            ++outcome.failed;
    }
    return outcome;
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

static bool
Contains( const CORE::CDynamicBuffer& haystack, const CORE::CDynamicBuffer& needle )
{
    if ( needle.GetDataSize() == 0 || haystack.GetDataSize() < needle.GetDataSize() )
        return false;
    const UInt8* h = static_cast< const UInt8* >( haystack.GetConstBufferPtr() );
    const UInt8* n = static_cast< const UInt8* >( needle.GetConstBufferPtr() );
    for ( UInt32 i = 0; i + needle.GetDataSize() <= haystack.GetDataSize(); ++i )
        if ( h[ i ] == n[ 0 ] && 0 == memcmp( h + i, n, needle.GetDataSize() ) )
            return true;
    return false;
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

    GUCEF_TESTFW_TESTCASE( "Test: A pack with every compression mode is built" )
        try
        {
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > settings;
            Add( names, data, settings, "readme.txt", readmeText, Scope( GUPPACK_SCOPE_NONE ) );
            Add( names, data, settings, "data/config.json", configJson, Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, settings, "data/random.bin", randomBin, Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, settings, "docs/big.txt", bigText, Scope( GUPPACK_SCOPE_NONE ) );
            Add( names, data, settings, "docs/stream.json", streamJson, Scope( GUPPACK_SCOPE_STREAM ) );
            Add( names, data, settings, "data/sub/deep/file.bin", deepBin, Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, settings, "empty.dat", emptyData, Scope( GUPPACK_SCOPE_BLOCK ) );

            SGupPackBuilderSettings packSettings;
            packSettings.packName = "basic";
            ASSERT_TRUE( BuildPack( basicPath, packSettings, names, data, settings ) );

            // the compressed entries are smaller than the content, the random entry is stored raw
            CORE::CDynamicBuffer pack;
            ASSERT_TRUE( ReadFileBytes( basicPath, pack ) );
            ASSERT_TRUE( pack.GetDataSize() < readmeText.GetDataSize() + configJson.GetDataSize() + randomBin.GetDataSize() + bigText.GetDataSize() + streamJson.GetDataSize() + deepBin.GetDataSize() );
            ASSERT_TRUE( 0 == memcmp( pack.GetConstBufferPtr(), "GUPPACK\0", 8 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The pack mounts and shows its entries, sizes and directories" )
        try
        {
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

    GUCEF_TESTFW_TESTCASE( "Test: The content of every entry reads back identically in every compression mode" )
        try
        {
            ASSERT_TRUE( ReadEquals( vfs, "gp1/readme.txt", readmeText ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/data/config.json", configJson ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/data/random.bin", randomBin ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/docs/big.txt", bigText ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/docs/stream.json", streamJson ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/data/sub/deep/file.bin", deepBin ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/empty.dat", emptyData ) );
            // again, in another order, to read from what the cache holds
            ASSERT_TRUE( ReadEquals( vfs, "gp1/data/sub/deep/file.bin", deepBin ) );
            ASSERT_TRUE( ReadEquals( vfs, "gp1/data/config.json", configJson ) );

            // the digest of the content is SHA-256
            VFS::CVfsDigest digest;
            ASSERT_TRUE( vfs.GetFileDigest( "gp1/data/config.json", digest ) );
            ASSERT_TRUE( VFS::CVfsDigest::ALGORITHM_SHA256 == digest.algorithm );
            UInt8 expected[ 32 ];
            CORE::CSha256::Hash( configJson.GetConstBufferPtr(), configJson.GetDataSize(), expected );
            static const char* hex = "0123456789abcdef";
            CORE::CString expectedHex;
            for ( int i = 0; i < 32; ++i )
            {
                expectedHex += hex[ expected[ i ] >> 4 ];
                expectedHex += hex[ expected[ i ] & 0x0F ];
            }
            ASSERT_TRUE( digest.value == expectedHex );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Ranges that cross block boundaries read correctly with seeking" )
        try
        {
            // block size is 64 KiB: ranges around the boundaries of blocks of compressed, raw and stream entries
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/random.bin", randomBin, 65530, 20 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/random.bin", randomBin, 100, 200000 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/random.bin", randomBin, 299990, 10 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/config.json", configJson, 29980, 20 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/config.json", configJson, 0, 30000 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/data/sub/deep/file.bin", deepBin, 65536, 34464 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/docs/big.txt", bigText, 131070, 10 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/docs/big.txt", bigText, 5, 190000 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/docs/stream.json", streamJson, 70000, 5000 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gp1/docs/stream.json", streamJson, 1, 149998 ) );

            // seeking forward, backward and from the end in one open file
            VFS::TBasicVfsResourcePtr file = vfs.GetFile( "gp1/docs/stream.json", "rb", false );
            ASSERT_FALSE( file.IsNULL() );
            if ( !file.IsNULL() )
            {
                CORE::IOAccessPtr access = file->GetAccess();
                ASSERT_TRUE( streamJson.GetDataSize() == access->GetSize() );
                UInt8 buffer[ 100 ];
                ASSERT_TRUE( 0 == access->Seek( 120000, SEEK_SET ) );
                ASSERT_TRUE( 100 == access->Read( buffer, 1, 100 ) );
                ASSERT_TRUE( 0 == memcmp( buffer, static_cast< const UInt8* >( streamJson.GetConstBufferPtr() ) + 120000, 100 ) );
                ASSERT_TRUE( 0 == access->Seek( 10, SEEK_SET ) );
                ASSERT_TRUE( 100 == access->Read( buffer, 1, 100 ) );
                ASSERT_TRUE( 0 == memcmp( buffer, static_cast< const UInt8* >( streamJson.GetConstBufferPtr() ) + 10, 100 ) );
                ASSERT_TRUE( 0 == access->Seek( -100, SEEK_END ) );
                ASSERT_TRUE( 100 == access->Read( buffer, 1, 100 ) );
                ASSERT_TRUE( 0 == memcmp( buffer, static_cast< const UInt8* >( streamJson.GetConstBufferPtr() ) + streamJson.GetDataSize() - 100, 100 ) );
                ASSERT_TRUE( access->Eof() );
                ASSERT_TRUE( 0 == access->Read( buffer, 1, 1 ) );
                ASSERT_TRUE( 0 != access->Seek( 1, SEEK_END ) );
            }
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

    GUCEF_TESTFW_TESTCASE( "Test: Small entries share solid blocks and read back identically" )
        try
        {
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > settings;
            for ( UInt32 i = 0; i < 100; ++i )
            {
                const CORE::CString name = "small/file_" + CORE::UInt32ToString( i ) + ".txt";
                Add( names, data, settings, name, MakeText( 100 + i * 13, i ), Scope( i < 50 ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_NONE ) );
            }
            SGupPackBuilderSettings packSettings;
            packSettings.packName = "solid";
            packSettings.useSolidBlocks = true;
            const CORE::CString solidPath = CORE::CombinePath( dir, "solid.guppack" );
            ASSERT_TRUE( BuildPack( solidPath, packSettings, names, data, settings ) );

            CORE::CDynamicBuffer pack;
            ASSERT_TRUE( ReadFileBytes( solidPath, pack ) );
            ASSERT_TRUE( 0 != ( GetU64( pack, 40 ) & ( (UInt64) 1 << 4 ) ) );          // the solid blocks feature bit
            // 100 entries in solid blocks do not need a block each: the whole pack is a few blocks of 4 KiB alignment
            ASSERT_TRUE( pack.GetDataSize() < 30 * 4096 );

            ASSERT_TRUE( vfs.MountArchive( "gpsolid", "gptemp/solid.guppack", "guppack", "gpsolid", false, false ) );
            for ( UInt32 i = 0; i < 100; ++i )
                ASSERT_TRUE( ReadEquals( vfs, "gpsolid/" + names[ i ], data[ i ] ) );
            ASSERT_TRUE( RangeEquals( vfs, "gpsolid/small/file_51.txt", data[ 51 ], 100, 300 ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsolid" ) );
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
                const SGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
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
            const SGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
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

    GUCEF_TESTFW_TESTCASE( "Test: The builder refuses names that are not canonical, duplicates and impossible settings" )
        try
        {
            CORE::CDynamicBuffer sink;
            CORE::CDynamicBufferAccess output( sink );
            CGupPackBuilder builder( output );
            const char* text = "x";
            const SGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
            ASSERT_TRUE( builder.AddEntry( "ok/file.txt", text, 1, none ) );
            ASSERT_TRUE( builder.AddEntry( "/leading/slash/is/a/vfs/path.txt", text, 1, none ) );
            ASSERT_FALSE( builder.AddEntry( "ok/file.txt", text, 1, none ) );                 // duplicate
            // an error stays: the builder refuses everything after it, make a new one for the next checks
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        static const char* badNames[] = { "../escape.txt", "a//b.txt", "a/./b.txt", "con.txt", "dir/NUL", "trailing/", "a\\b:c.txt", "space /x.txt", "dot./x.txt", "Ok/File.TXT", GUCEF_NULL };
        for ( int i = 0; badNames[ i ] != GUCEF_NULL; ++i )
        {
            try
            {
                CORE::CDynamicBuffer sink;
                CORE::CDynamicBufferAccess output( sink );
                CGupPackBuilder builder( output );
                const char* text = "x";
                const SGupPackEntrySettings none = Scope( GUPPACK_SCOPE_NONE );
                if ( CORE::CString( badNames[ i ] ) == "Ok/File.TXT" )
                {
                    // fine on its own, refused next to a name that differs only in case
                    ASSERT_TRUE( builder.AddEntry( "ok/file.txt", text, 1, none ) );
                    ASSERT_FALSE( builder.AddEntry( badNames[ i ], text, 1, none ) );
                }
                else
                {
                    ASSERT_FALSE( builder.AddEntry( badNames[ i ], text, 1, none ) );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Packs that break the rules of the specification do not mount" )
        try
        {
            CORE::CDynamicBuffer good;
            ASSERT_TRUE( ReadFileBytes( basicPath, good ) );
            const UInt32 tableOffset = (UInt32) GetU64( good, 88 );
            const UInt32 localOffset = (UInt32) GetU64( good, 112 );

            for ( int kind = 0; kind < 11; ++kind )
            {
                CORE::CDynamicBuffer bad( good );
                switch ( kind )
                {
                    case 0:  static_cast< UInt8* >( bad.GetBufferPtr() )[ 0 ] ^= 0x01; break;                       // the magic
                    case 1:  static_cast< UInt8* >( bad.GetBufferPtr() )[ 80 ] ^= 0x01; break;                      // a header field, the CRC no longer matches
                    case 2:  bad.SetDataSize( bad.GetDataSize() - 100 ); break;                                     // truncated: the section table is cut off
                    case 3:  PutU32( bad, 40, GetU32( bad, 40 ) | ( 1u << 20 ) ); FixHeaderCrc( bad ); break;       // an incompat feature that does not exist
                    case 4:  PutU32( bad, 24, GetU32( bad, 24 ) | 1u ); FixHeaderCrc( bad ); break;                 // signed, which this reader does not do yet
                    case 5:  PutU32( bad, tableOffset + 6, 0x8001u ); break;                                        // undefined section flag bits
                    case 6:  PutU32( bad, tableOffset + 48, GetU32( bad, tableOffset ) ); break;                    // two sections of one type
                    case 7:  PutU32( bad, localOffset + 56 + 8, 16 ); PutU32( bad, localOffset + 56 + 12, 0 ); break;    // a block inside the header
                    case 8:  PutU32( bad, 8, 2u ); FixHeaderCrc( bad ); break;                                      // a newer major version
                    case 9:  PutU32( bad, 16, 0x04030201u ); FixHeaderCrc( bad ); break;                            // the wrong byte order marker
                    case 10: bad.SetDataSize( 100 ); break;                                                         // too small to be a pack
                }
                const CORE::CString badPath = CORE::CombinePath( dir, "bad.guppack" );
                ASSERT_TRUE( WriteFileBytes( badPath, bad ) );
                const bool mounted = vfs.MountArchive( "gpbad", "gptemp/bad.guppack", "guppack", "gpbad", false, false );
                if ( mounted )
                    vfs.UnmountArchiveByName( "gpbad" );
                ASSERT_FALSE( mounted );
            }
            ASSERT_FALSE( vfs.MountArchive( "gpmissing", "gptemp/doesnotexist.guppack", "guppack", "gpmissing", false, false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Block verification detects a changed block when it is switched on" )
        try
        {
            CORE::CDynamicBuffer pack;
            ASSERT_TRUE( ReadFileBytes( basicPath, pack ) );
            // the first block of the pack (the readme) is at the first aligned offset after the header
            static_cast< UInt8* >( pack.GetBufferPtr() )[ 4096 ] ^= 0xFF;
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "flipped.guppack" ), pack ) );

            // without verification a pack of profile P0 serves what is there
            ASSERT_TRUE( vfs.MountArchive( "gpflip", "gptemp/flipped.guppack", "guppack", "gpflip", false, false ) );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadAll( vfs, "gpflip/readme.txt", content ) );
            ASSERT_FALSE( content == readmeText );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpflip" ) );

            // with verification the read fails
            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "gpflip" );
            settings.SetArchivePath( "gptemp/flipped.guppack" );
            settings.SetArchiveType( "guppack" );
            settings.SetMountPath( "gpflip" );
            settings.GetArchiveSpecificSettings().Set( "verifyBlocks", CORE::CVariant( "always" ) );
            ASSERT_TRUE( vfs.MountArchive( settings ) );
            ASSERT_FALSE( ReadAll( vfs, "gpflip/readme.txt", content ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpflip/data/config.json", configJson ) );     // other blocks are fine
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpflip" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Packs inside packs mount recursively, compressed or as passthrough, up to the depth limit" )
        try
        {
            // level 4 inside 3 inside 2 inside 1 inside 0, each with a file of its own
            CORE::CDynamicBuffer inner;
            CORE::CString innerName;
            for ( int level = 4; level >= 0; --level )
            {
                GUCEF::vector< CORE::CString > names;
                GUCEF::vector< CORE::CDynamicBuffer > data;
                GUCEF::vector< SGupPackEntrySettings > settings;
                const CORE::CString levelText = "level " + CORE::UInt32ToString( (UInt32) level );
                Add( names, data, settings, "f.txt", MakeText( 2000, (UInt32) level ), Scope( GUPPACK_SCOPE_BLOCK ) );
                if ( level < 4 )
                {
                    SGupPackEntrySettings archive = Scope( GUPPACK_SCOPE_NONE );
                    archive.isArchive = true;
                    archive.archiveType = "guppack";
                    archive.passthrough = ( level % 2 ) == 0;               // alternate raw and block compressed nested packs
                    if ( !archive.passthrough )
                        archive.scope = GUPPACK_SCOPE_BLOCK;
                    Add( names, data, settings, "nested/inner.guppack", inner, archive );
                }
                SGupPackBuilderSettings packSettings;
                packSettings.packName = levelText;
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
            GUCEF::vector< SGupPackEntrySettings > settings;
            Add( names, data, settings, "text/block.txt", MakeText( 3000, 7 ), Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, settings, "text/stream.txt", MakeText( 4000, 8 ), Scope( GUPPACK_SCOPE_STREAM ) );
            Add( names, data, settings, "bin/raw.bin", MakeRandom( 5000, 9 ), Scope( GUPPACK_SCOPE_NONE ) );
            for ( UInt32 i = 0; i < 12; ++i )
                Add( names, data, settings, "solid/f" + CORE::UInt32ToString( i ) + ".txt", MakeText( 150 + i, i ), Scope( ( i % 2 ) == 0 ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_NONE ) );
            SGupPackEntrySettings archive = Scope( GUPPACK_SCOPE_NONE );
            archive.isArchive = true;
            archive.archiveType = "guppack";
            archive.passthrough = true;
            CORE::CDynamicBuffer miniPack;
            {
                GUCEF::vector< CORE::CString > miniNames;
                GUCEF::vector< CORE::CDynamicBuffer > miniData;
                GUCEF::vector< SGupPackEntrySettings > miniSettings;
                Add( miniNames, miniData, miniSettings, "mini.txt", MakeText( 500, 3 ), Scope( GUPPACK_SCOPE_BLOCK ) );
                ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "mini.guppack" ), SGupPackBuilderSettings(), miniNames, miniData, miniSettings ) );
                ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "mini.guppack" ), miniPack ) );
            }
            Add( names, data, settings, "nested/mini.guppack", miniPack, archive );
            SGupPackBuilderSettings packSettings;
            packSettings.packName = "fuzz";
            packSettings.useSolidBlocks = true;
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
    GUCEF::vector< SGupPackEntrySettings > secureSettings;
    FillSecureEntries( secureNames, secureData, secureSettings );

    const CORE::CString signedPath = CORE::CombinePath( dir, "signed.guppack" );
    const CORE::CString sealedPath = CORE::CombinePath( dir, "sealed.guppack" );
    const CORE::CString hiddenPath = CORE::CombinePath( dir, "hidden.guppack" );

    GUCEF_TESTFW_TESTCASE( "Test: Packs of the profiles signed, encrypted and hidden are built, in the same bytes every time" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded );
            ASSERT_TRUE( keys.ready );
            ASSERT_TRUE( BuildPack( signedPath, SecureSettings( keys, "signed", 1 ), secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( BuildPack( sealedPath, SecureSettings( keys, "sealed", 2 ), secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( BuildPack( hiddenPath, SecureSettings( keys, "hidden", 3 ), secureNames, secureData, secureSettings ) );

            // the same inputs give the same bytes: the nonces are derived, not drawn, and the signature is deterministic
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "sealed2.guppack" ), SecureSettings( keys, "sealed", 2 ), secureNames, secureData, secureSettings ) );
            CORE::CDynamicBuffer first, second;
            ASSERT_TRUE( ReadFileBytes( sealedPath, first ) );
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "sealed2.guppack" ), second ) );
            ASSERT_TRUE( first == second );

            // what is protected does not show in the file, what is not protected does
            CORE::CDynamicBuffer sealedBytes, signedBytes, hiddenBytes;
            ASSERT_TRUE( ReadFileBytes( signedPath, signedBytes ) );
            ASSERT_TRUE( ReadFileBytes( hiddenPath, hiddenBytes ) );
            const CORE::CDynamicBuffer plainMarker = secureData[ 0 ];
            CORE::CDynamicBuffer randomMarker;
            randomMarker.Append( static_cast< const UInt8* >( secureData[ 2 ].GetConstBufferPtr() ) + 1000, 64 );
            ASSERT_TRUE( Contains( signedBytes, randomMarker ) );
            ASSERT_FALSE( Contains( first, randomMarker ) );
            ASSERT_FALSE( Contains( hiddenBytes, randomMarker ) );
            const CORE::CString secretName = "secret/random.bin";
            CORE::CDynamicBuffer nameBytes;
            nameBytes.Append( secretName.C_String(), secretName.Length() );
            ASSERT_TRUE( Contains( signedBytes, nameBytes ) );                      // names are open in profiles 1 and 2
            ASSERT_TRUE( Contains( first, nameBytes ) );
            ASSERT_FALSE( Contains( hiddenBytes, nameBytes ) );                     // not in profile 3
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A signed pack mounts under a policy that trusts its key and reads back, every block verified" )
        try
        {
            SetPolicy( keys, &provider, "/gpsig", 1 );
            ASSERT_TRUE( vfs.MountArchive( "gpsig", "gptemp/signed.guppack", "guppack", "gpsig", false, false ) );
            for ( size_t i = 0; i < secureNames.size(); ++i )
                ASSERT_TRUE( ReadEquals( vfs, "gpsig/" + secureNames[ i ], secureData[ i ] ) );
            ASSERT_TRUE( RangeEquals( vfs, "gpsig/secret/random.bin", secureData[ 2 ], 65530, 20 ) );
            ASSERT_TRUE( vfs.DirExists( "gpsig/secret" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsig" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The policy decides: no policy, no trust, another title, another pack, an older generation, another channel and a missing signature are refused" )
        try
        {
            // a signed pack where the application has no policy
            ASSERT_FALSE( vfs.MountArchive( "gpnopolicy", "gptemp/signed.guppack", "guppack", "gpnopolicy", false, false ) );

            // a policy that trusts another key
            CGupPackTrustPolicy other;
            other.SetRequiredProfile( 1 );
            other.AddTrustAnchor( keys.otherPublicKey, 1 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpother", other );
            ASSERT_FALSE( vfs.MountArchive( "gpother", "gptemp/signed.guppack", "guppack", "gpother", false, false ) );

            // the right key for another channel
            CGupPackTrustPolicy channel;
            channel.SetRequiredProfile( 1 );
            channel.AddTrustAnchor( keys.publicKey, 2 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpchannel", channel );
            ASSERT_FALSE( vfs.MountArchive( "gpchannel", "gptemp/signed.guppack", "guppack", "gpchannel", false, false ) );

            // another title with the same key
            CGupPackTrustPolicy title;
            title.SetRequiredProfile( 1 );
            title.AddTrustAnchor( keys.publicKey, 1 );
            title.RestrictToTitle( keys.otherTitleId );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gptitle", title );
            ASSERT_FALSE( vfs.MountArchive( "gptitle", "gptemp/signed.guppack", "guppack", "gptitle", false, false ) );

            // a pack id that is not in the list
            CGupPackTrustPolicy packs;
            packs.SetRequiredProfile( 1 );
            packs.AddTrustAnchor( keys.publicKey, 1 );
            packs.AddAllowedPackId( keys.titleId );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gppacks", packs );
            ASSERT_FALSE( vfs.MountArchive( "gppacks", "gptemp/signed.guppack", "guppack", "gppacks", false, false ) );

            // rollback: the generation is below what the application accepts
            CGupPackTrustPolicy rollback;
            rollback.SetRequiredProfile( 1 );
            rollback.AddTrustAnchor( keys.publicKey, 1 );
            rollback.SetMinimumGeneration( 6 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gprollback", rollback );
            ASSERT_FALSE( vfs.MountArchive( "gprollback", "gptemp/signed.guppack", "guppack", "gprollback", false, false ) );
            rollback.SetMinimumGeneration( 5 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gprollback", rollback );
            ASSERT_TRUE( vfs.MountArchive( "gprollback", "gptemp/signed.guppack", "guppack", "gprollback", false, false ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gprollback" ) );

            // a pack without a signature where the policy wants one
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gp1unsigned", other );
            ASSERT_FALSE( vfs.MountArchive( "gp1unsigned", "gptemp/basic.guppack", "guppack", "gp1unsigned", false, false ) );
            // the same pack where the application does not ask for protection
            CGupPackTrustPolicy open;
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpopen", open );
            ASSERT_TRUE( vfs.MountArchive( "gpopen", "gptemp/basic.guppack", "guppack", "gpopen", false, false ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpopen" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A signed pack that was changed anywhere that counts is refused or fails its reads" )
        try
        {
            SetPolicy( keys, &provider, "/gptamper", 1 );
            CORE::CDynamicBuffer good;
            ASSERT_TRUE( ReadFileBytes( signedPath, good ) );
            const UInt32 tableOffset = (UInt32) GetU64( good, 88 );
            const UInt32 sectionCount = GetU32( good, 96 );
            const UInt32 localOffset = (UInt32) GetU64( good, 112 );

            // the position of a section of a type in the file
            UInt32 sectionOf[ 16 ];
            memset( sectionOf, 0, sizeof( sectionOf ) );
            UInt32 sizeOf[ 16 ];
            memset( sizeOf, 0, sizeof( sizeOf ) );
            for ( UInt32 i = 0; i < sectionCount; ++i )
            {
                const UInt32 type = GetU32( good, tableOffset + i * 48 );
                if ( type < 16 )
                {
                    sectionOf[ type ] = (UInt32) GetU64( good, tableOffset + i * 48 + 16 );
                    sizeOf[ type ] = (UInt32) GetU64( good, tableOffset + i * 48 + 24 );
                }
            }
            ASSERT_TRUE( sectionOf[ 1 ] != 0 && sectionOf[ 2 ] != 0 && sectionOf[ 10 ] != 0 && sectionOf[ 9 ] != 0 );

            // every one of these is a change that has to be noticed when the pack is mounted
            const char* const mountKinds[] = { "signature", "signed root", "entry table", "block table", "manifest", "string table", "generation in the header, checksum repaired", "signed flag cleared, checksum repaired", "incompat bit added, checksum repaired", GUCEF_NULL };
            for ( int kind = 0; mountKinds[ kind ] != GUCEF_NULL; ++kind )
            {
                CORE::CDynamicBuffer bad( good );
                UInt8* b = static_cast< UInt8* >( bad.GetBufferPtr() );
                switch ( kind )
                {
                    case 0: b[ sectionOf[ 2 ] + 50 ] ^= 0x01; break;
                    case 1: b[ sectionOf[ 1 ] + 100 ] ^= 0x01; break;
                    case 2: b[ sectionOf[ 10 ] + 3 ] ^= 0x01; break;
                    case 3: b[ sectionOf[ 9 ] + 10 ] ^= 0x01; break;
                    case 4: b[ sectionOf[ 3 ] + 2 ] ^= 0x01; break;
                    case 5: b[ sectionOf[ 4 ] + 2 ] ^= 0x01; break;
                    case 6: PutU32( bad, 80, GetU32( bad, 80 ) + 1 ); FixHeaderCrc( bad ); break;
                    case 7: PutU32( bad, 24, GetU32( bad, 24 ) & ~1u ); FixHeaderCrc( bad ); break;
                    case 8: PutU32( bad, 44, GetU32( bad, 44 ) | 1u ); FixHeaderCrc( bad ); break;
                }
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "tampered.guppack" ), bad ) );
                const bool mounted = vfs.MountArchive( "gptamper", "gptemp/tampered.guppack", "guppack", "gptamper", false, false );
                if ( mounted )
                    vfs.UnmountArchiveByName( "gptamper" );
                if ( mounted )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "A change that was not noticed at mount time: " ) + mountKinds[ kind ] );
                ASSERT_FALSE( mounted );
            }

            // a changed block mounts (the index is whole) and fails on the read of exactly that block, never returns other content
            {
                CORE::CDynamicBuffer bad( good );
                static_cast< UInt8* >( bad.GetBufferPtr() )[ 4096 + 2 ] ^= 0x40;                 // inside the first block, the readme
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "tampered.guppack" ), bad ) );
                ASSERT_TRUE( vfs.MountArchive( "gptamper", "gptemp/tampered.guppack", "guppack", "gptamper", false, false ) );
                CORE::CDynamicBuffer ignored;
                ASSERT_FALSE( ReadAll( vfs, "gptamper/secret/readme.txt", ignored ) );
                ASSERT_TRUE( ReadEquals( vfs, "gptamper/secret/config.json", secureData[ 1 ] ) );
                ASSERT_TRUE( vfs.UnmountArchiveByName( "gptamper" ) );
            }

            // the location map is not signed, and redirecting a block to other bytes does not help an attacker: the block id catches it
            {
                CORE::CDynamicBuffer bad( good );
                const UInt64 secondBlock = GetU64( good, localOffset + 56 + 16 + 8 );          // where block 1 is
                PutU32( bad, localOffset + 56 + 8, (UInt32) secondBlock );                       // block 0 now points at block 1
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "tampered.guppack" ), bad ) );
                const bool mounted = vfs.MountArchive( "gptamper", "gptemp/tampered.guppack", "guppack", "gptamper", false, false );
                if ( mounted )
                {
                    CORE::CDynamicBuffer ignored;
                    ASSERT_FALSE( ReadAll( vfs, "gptamper/secret/readme.txt", ignored ) );
                    vfs.UnmountArchiveByName( "gptamper" );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Encrypted blocks need the key, and the key of another pack or a missing key give nothing" )
        try
        {
            SetPolicy( keys, &provider, "/gpseal", 2 );
            ASSERT_TRUE( vfs.MountArchive( "gpseal", "gptemp/sealed.guppack", "guppack", "gpseal", false, false ) );
            for ( size_t i = 0; i < secureNames.size(); ++i )
                ASSERT_TRUE( ReadEquals( vfs, "gpseal/" + secureNames[ i ], secureData[ i ] ) );
            ASSERT_TRUE( RangeEquals( vfs, "gpseal/secret/random.bin", secureData[ 2 ], 65530, 20 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gpseal/secret/stream.txt", secureData[ 3 ], 40000, 100 ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpseal" ) );

            // a key that is not the one of the pack: the pack mounts (the index is open) and no block opens
            SetPolicy( keys, &wrongProvider, "/gpwrongkey", 2 );
            ASSERT_TRUE( vfs.MountArchive( "gpwrongkey", "gptemp/sealed.guppack", "guppack", "gpwrongkey", false, false ) );
            CORE::CDynamicBuffer ignored;
            ASSERT_FALSE( ReadAll( vfs, "gpwrongkey/secret/readme.txt", ignored ) );
            ASSERT_FALSE( ReadAll( vfs, "gpwrongkey/secret/config.json", ignored ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpwrongkey" ) );

            // a key provider that does not have the key
            SetPolicy( keys, &emptyProvider, "/gpnokey", 2 );
            ASSERT_FALSE( vfs.MountArchive( "gpnokey", "gptemp/sealed.guppack", "guppack", "gpnokey", false, false ) );

            // a policy without a provider
            CGupPackTrustPolicy noProvider;
            noProvider.SetRequiredProfile( 2 );
            noProvider.AddTrustAnchor( keys.publicKey, 1 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpnoprovider", noProvider );
            ASSERT_FALSE( vfs.MountArchive( "gpnoprovider", "gptemp/sealed.guppack", "guppack", "gpnoprovider", false, false ) );

            // a policy that wants encrypted blocks does not accept a pack that is only signed
            SetPolicy( keys, &provider, "/gpdowngrade", 2 );
            ASSERT_FALSE( vfs.MountArchive( "gpdowngrade", "gptemp/signed.guppack", "guppack", "gpdowngrade", false, false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack with hidden names has no names in it, is found by its tags, and cannot be listed" )
        try
        {
            SetPolicy( keys, &provider, "/gphidden", 3 );
            ASSERT_TRUE( vfs.MountArchive( "gphidden", "gptemp/hidden.guppack", "guppack", "gphidden", false, false ) );
            for ( size_t i = 0; i < secureNames.size(); ++i )
                ASSERT_TRUE( ReadEquals( vfs, "gphidden/" + secureNames[ i ], secureData[ i ] ) );
            ASSERT_TRUE( vfs.FileExists( "gphidden/secret/config.json" ) );
            ASSERT_FALSE( vfs.FileExists( "gphidden/secret/config.JSON" ) );
            ASSERT_FALSE( vfs.FileExists( "gphidden/secret/missing.bin" ) );
            ASSERT_TRUE( secureData[ 1 ].GetDataSize() == vfs.GetFileSize( "gphidden/secret/config.json" ) );
            VFS::CVFS::TStringVector listed;
            vfs.GetFileList( listed, "gphidden", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( listed.empty() );                  // the pack does not say what it holds
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gphidden" ) );

            // a policy of profile 3 does not accept a pack that has open names, a policy of profile 2 accepts the hidden one
            SetPolicy( keys, &provider, "/gpopennames", 3 );
            ASSERT_FALSE( vfs.MountArchive( "gpopennames", "gptemp/sealed.guppack", "guppack", "gpopennames", false, false ) );
            SetPolicy( keys, &provider, "/gpp2", 2 );
            ASSERT_TRUE( vfs.MountArchive( "gpp2", "gptemp/hidden.guppack", "guppack", "gpp2", false, false ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpp2" ) );

            // the names can be kept for those who have the key
            SGupPackBuilderSettings listable = SecureSettings( keys, "listable", 3 );
            listable.security.listable = true;
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "listable.guppack" ), listable, secureNames, secureData, secureSettings ) );
            CORE::CDynamicBuffer listableBytes;
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "listable.guppack" ), listableBytes ) );
            CORE::CDynamicBuffer nameBytes;
            nameBytes.Append( "secret/config.json", 18 );
            ASSERT_FALSE( Contains( listableBytes, nameBytes ) );
            SetPolicy( keys, &provider, "/gplist", 3 );
            ASSERT_TRUE( vfs.MountArchive( "gplist", "gptemp/listable.guppack", "guppack", "gplist", false, false ) );
            listed.clear();
            vfs.GetFileList( listed, "gplist", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 5 == listed.size() );
            ASSERT_TRUE( HasName( listed, "/gplist/secret/config.json" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gplist" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack signed by a signer that does not hold the key in the builder (detached signing) mounts" )
        try
        {
            class CTestSigner : public IGupPackSigner
            {
                public:
                explicit CTestSigner( const STestKeys& k ) : m_keys( k ), m_calls( 0 ) {}
                virtual bool Sign( const UInt8* input, UInt32 size, UInt8* signature64, UInt8* publicKey32 ) GUCEF_VIRTUAL_OVERRIDE
                {
                    ++m_calls;
                    memcpy( publicKey32, m_keys.publicKey, 32 );
                    return CGupPackCrypto::Sign( m_keys.seed, input, size, signature64 );
                }
                const STestKeys& m_keys;
                int m_calls;
            };
            CTestSigner signer( keys );
            SGupPackBuilderSettings detached = SecureSettings( keys, "detached", 1 );
            memset( detached.security.signingSeed, 0, 32 );             // the builder does not have the key
            detached.security.signer = &signer;
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "detached.guppack" ), detached, secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( 1 == signer.m_calls );
            SetPolicy( keys, &provider, "/gpdetached", 1 );
            ASSERT_TRUE( vfs.MountArchive( "gpdetached", "gptemp/detached.guppack", "guppack", "gpdetached", false, false ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpdetached/secret/config.json", secureData[ 1 ] ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpdetached" ) );

            // a signer that signs with another key makes a pack that the application does not trust
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "forged.guppack" ), SecureSettings( keys, "forged", 1 ), secureNames, secureData, secureSettings ) );
            SGupPackBuilderSettings forgedSettings = SecureSettings( keys, "forged", 1 );
            memcpy( forgedSettings.security.signingSeed, keys.otherSeed, 32 );
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "forged.guppack" ), forgedSettings, secureNames, secureData, secureSettings ) );
            ASSERT_FALSE( vfs.MountArchive( "gpdetached", "gptemp/forged.guppack", "guppack", "gpdetached", false, false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A damaged protected pack is refused or returns exactly what the builder put in, never anything else" )
        try
        {
            SetPolicy( keys, &provider, "/gpsecfuzz", 3 );
            CORE::CDynamicBuffer good;
            ASSERT_TRUE( ReadFileBytes( hiddenPath, good ) );

            UInt32 x = 0x2468ACEu;
            UInt32 mounted = 0, readsFine = 0, wrong = 0;
            const UInt32 rounds = 500;
            for ( UInt32 round = 0; round < rounds; ++round )
            {
                CORE::CDynamicBuffer bad( good );
                UInt8* bytes = static_cast< UInt8* >( bad.GetBufferPtr() );
                x = x * 1664525u + 1013904223u;
                const UInt32 kind = ( x >> 24 ) % 10;
                const UInt32 changes = 1 + ( ( x >> 16 ) % 4 );
                for ( UInt32 c = 0; c < changes; ++c )
                {
                    x = x * 1664525u + 1013904223u;
                    UInt32 position;
                    if ( kind < 3 )
                        position = ( x >> 8 ) % 320;
                    else if ( kind < 7 )
                        position = bad.GetDataSize() - 1 - ( ( x >> 8 ) % ( bad.GetDataSize() / 3 ) );
                    else
                        position = ( x >> 8 ) % bad.GetDataSize();
                    x = x * 1664525u + 1013904223u;
                    bytes[ position ] ^= (UInt8) ( 1u << ( ( x >> 20 ) % 8 ) );
                }
                if ( kind == 1 || kind == 2 )
                    FixHeaderCrc( bad );

                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "secfuzz.guppack" ), bad ) );
                if ( vfs.MountArchive( "gpsecfuzz", "gptemp/secfuzz.guppack", "guppack", "gpsecfuzz", false, false ) )
                {
                    ++mounted;
                    for ( size_t i = 0; i < secureNames.size(); ++i )
                    {
                        CORE::CDynamicBuffer content;
                        if ( vfs.FileExists( "gpsecfuzz/" + secureNames[ i ] ) && ReadAll( vfs, "gpsecfuzz/" + secureNames[ i ], content ) )
                        {
                            ++readsFine;
                            if ( !( content == secureData[ i ] ) )
                                ++wrong;            // a read that succeeds has to be the content that was signed and sealed
                        }
                    }
                    vfs.UnmountArchiveByName( "gpsecfuzz" );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Damaged protected pack rounds: " + CORE::UInt32ToString( rounds ) + ", mounted: " + CORE::UInt32ToString( mounted ) +
                                              ", reads that succeeded: " + CORE::UInt32ToString( readsFine ) + ", of which wrong: " + CORE::UInt32ToString( wrong ) );
            ASSERT_TRUE( 0 == wrong );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the split layout: the index in one file, the blocks in volume files next to it
    // ------------------------------------------------------------------------------------------------

    const CORE::CString splitPath = CORE::CombinePath( dir, "split.guppack" );
    const CORE::CString splitSigPath = CORE::CombinePath( dir, "splitsig.guppack" );
    const CORE::CString splitHiddenPath = CORE::CombinePath( dir, "splithidden.guppack" );
    const CORE::CString splitOtherPath = CORE::CombinePath( dir, "splitother.guppack" );

    GUCEF_TESTFW_TESTCASE( "Test: A pack is built in volumes of a limited size and the index file holds no blocks" )
        try
        {
            CTestVolumeSink sink( splitPath );
            SGupPackBuilderSettings settings = SecureSettings( keys, "split", 0 );
            settings.volumeSink = &sink;
            settings.maxVolumeSize = 40000;
            ASSERT_TRUE( BuildPack( splitPath, settings, secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( CORE::FileExists( sink.GetVolumePath( 0 ) ) );
            ASSERT_TRUE( CORE::FileExists( sink.GetVolumePath( 1 ) ) );
            ASSERT_TRUE( CORE::FileExists( sink.GetVolumePath( 2 ) ) );
            ASSERT_FALSE( CORE::FileExists( sink.GetVolumePath( 20 ) ) );
            ASSERT_TRUE( CORE::FileSize( splitPath ) < 20000 );              // the index only

            // the bytes are the same again when the pack is built again
            CORE::CDynamicBuffer first, second;
            ASSERT_TRUE( ReadFileBytes( sink.GetVolumePath( 1 ), first ) );
            CTestVolumeSink again( CORE::CombinePath( dir, "split2.guppack" ) );
            settings.volumeSink = &again;
            ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, "split2.guppack" ), settings, secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( ReadFileBytes( again.GetVolumePath( 1 ), second ) );
            ASSERT_TRUE( first == second );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A split pack mounts and every entry reads back, whole and in ranges" )
        try
        {
            ASSERT_TRUE( vfs.MountArchive( "gpsplit", "gptemp/split.guppack", "guppack", "gpsplit", false, false ) );
            const SReadOutcome outcome = ReadEverything( vfs, "gpsplit", secureNames, secureData );
            ASSERT_TRUE( secureNames.size() == outcome.succeeded );
            ASSERT_TRUE( RangeEquals( vfs, "gpsplit/secret/random.bin", secureData[ 2 ], 65530, 20 ) );
            ASSERT_TRUE( RangeEquals( vfs, "gpsplit/secret/random.bin", secureData[ 2 ], 99990, 40000 ) );    // across volumes
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsplit" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A signed, encrypted split pack with hidden names builds, mounts and reads under a policy" )
        try
        {
            CTestVolumeSink sink( splitHiddenPath );
            SGupPackBuilderSettings settings = SecureSettings( keys, "splithidden", 3 );
            settings.volumeSink = &sink;
            settings.maxVolumeSize = 40000;
            ASSERT_TRUE( BuildPack( splitHiddenPath, settings, secureNames, secureData, secureSettings ) );
            ASSERT_TRUE( CORE::FileExists( sink.GetVolumePath( 2 ) ) );

            // the volumes hold no readable payload either
            CORE::CDynamicBuffer volume, marker;
            ASSERT_TRUE( ReadFileBytes( sink.GetVolumePath( 1 ), volume ) );
            marker.Append( static_cast< const UInt8* >( secureData[ 2 ].GetConstBufferPtr() ) + 1000, 64 );
            ASSERT_FALSE( Contains( volume, marker ) );

            SetPolicy( keys, &provider, "/gpsplithidden", 3 );
            ASSERT_TRUE( vfs.MountArchive( "gpsplithidden", "gptemp/splithidden.guppack", "guppack", "gpsplithidden", false, false ) );
            ASSERT_TRUE( secureNames.size() == ReadEverything( vfs, "gpsplithidden", secureNames, secureData ).succeeded );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsplithidden" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Damaged, missing, swapped and foreign volumes of a signed split pack never give wrong content" )
        try
        {
            CTestVolumeSink sink( splitSigPath );
            SGupPackBuilderSettings settings = SecureSettings( keys, "splitsig", 1 );
            settings.volumeSink = &sink;
            settings.maxVolumeSize = 40000;
            ASSERT_TRUE( BuildPack( splitSigPath, settings, secureNames, secureData, secureSettings ) );
            CTestVolumeSink otherSink( splitOtherPath );
            SGupPackBuilderSettings otherSettings = SecureSettings( keys, "splitother", 1 );
            otherSettings.volumeSink = &otherSink;
            otherSettings.maxVolumeSize = 40000;
            otherSettings.packId[ 0 ] = 77;
            ASSERT_TRUE( BuildPack( splitOtherPath, otherSettings, secureNames, secureData, secureSettings ) );

            SetPolicy( keys, &provider, "/gpsplitsig", 1 );
            CORE::CDynamicBuffer original[ 3 ];
            for ( UInt32 v = 0; v < 3; ++v )
                ASSERT_TRUE( ReadFileBytes( sink.GetVolumePath( v ), original[ v ] ) );

            // the pack as built reads fine
            ASSERT_TRUE( vfs.MountArchive( "gpsplitsig", "gptemp/splitsig.guppack", "guppack", "gpsplitsig", false, false ) );
            ASSERT_TRUE( secureNames.size() == ReadEverything( vfs, "gpsplitsig", secureNames, secureData ).succeeded );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsplitsig" ) );

            const char* const kinds[] = { "a flipped byte in a block", "a volume that is shorter", "the pack id in a volume header, checksum repaired",
                                          "volumes 0 and 1 swapped", "a volume that is missing", "a volume of another pack", "a volume that is not a volume", GUCEF_NULL };
            for ( int kind = 0; kinds[ kind ] != GUCEF_NULL; ++kind )
            {
                CORE::CDynamicBuffer bad( original[ 1 ] );
                switch ( kind )
                {
                    case 0: static_cast< UInt8* >( bad.GetBufferPtr() )[ 4096 + 10 ] ^= 0x20; break;
                    case 1: bad.SetDataSize( bad.GetDataSize() - 100 ); break;
                    case 2:
                    {
                        UInt8* b = static_cast< UInt8* >( bad.GetBufferPtr() );
                        b[ 16 ] ^= 0x01;
                        PutU32( bad, 52, 0 );
                        PutU32( bad, 52, Crc32( b, 64 ) );
                        break;
                    }
                    default: break;
                }
                ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( 1 ), bad ) );
                if ( kind == 3 )
                {
                    ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( 0 ), original[ 1 ] ) );
                    ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( 1 ), original[ 0 ] ) );
                }
                else if ( kind == 4 )
                    CORE::DeleteFile( sink.GetVolumePath( 1 ) );
                else if ( kind == 5 )
                {
                    CORE::CDynamicBuffer foreign;
                    ASSERT_TRUE( ReadFileBytes( otherSink.GetVolumePath( 1 ), foreign ) );
                    ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( 1 ), foreign ) );
                }
                else if ( kind == 6 )
                {
                    CORE::CDynamicBuffer garbage;
                    for ( UInt32 i = 0; i < 70000; ++i )
                        CGupPackFormat::PutU8( garbage, (UInt8) ( i * 31 ) );
                    ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( 1 ), garbage ) );
                }

                // the pack mounts (volumes are opened when they are needed) and what cannot be trusted does not read
                const bool mounted = vfs.MountArchive( "gpsplitsig", "gptemp/splitsig.guppack", "guppack", "gpsplitsig", false, false );
                if ( mounted )
                {
                    const SReadOutcome outcome = ReadEverything( vfs, "gpsplitsig", secureNames, secureData );
                    if ( 0 != outcome.wrong || 0 == outcome.failed )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "A damaged volume was not noticed: " ) + kinds[ kind ] );
                    ASSERT_TRUE( 0 == outcome.wrong );
                    ASSERT_TRUE( outcome.failed > 0 );
                    vfs.UnmountArchiveByName( "gpsplitsig" );
                }

                // put the volumes back
                for ( UInt32 v = 0; v < 3; ++v )
                    ASSERT_TRUE( WriteFileBytes( sink.GetVolumePath( v ), original[ v ] ) );
            }

            // and the pack is whole again
            ASSERT_TRUE( vfs.MountArchive( "gpsplitsig", "gptemp/splitsig.guppack", "guppack", "gpsplitsig", false, false ) );
            ASSERT_TRUE( secureNames.size() == ReadEverything( vfs, "gpsplitsig", secureNames, secureData ).succeeded );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpsplitsig" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A split pack that is not mounted from a file in a directory is refused" )
        try
        {
            CORE::CDynamicBuffer indexBytes;
            ASSERT_TRUE( ReadFileBytes( splitPath, indexBytes ) );
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > settings;
            SGupPackEntrySettings archive;
            archive.isArchive = true;
            archive.archiveType = "guppack";
            Add( names, data, settings, "nested/split.guppack", indexBytes, archive );
            const CORE::CString outerPath = CORE::CombinePath( dir, "splitouter.guppack" );
            ASSERT_TRUE( BuildPack( outerPath, SGupPackBuilderSettings(), names, data, settings ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: A base and two patch packs are built, each binding the exact pack before it" )
        try
        {
            GUCEF::vector< CORE::CString > names, none;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "game/a.txt" ); data.push_back( ovA0 );
            names.push_back( "game/b.txt" ); data.push_back( ovB0 );
            names.push_back( "game/c.bin" ); data.push_back( ovC0 );
            names.push_back( "game/sub/d.txt" ); data.push_back( ovD0 );
            names.push_back( "data/old.dat" ); data.push_back( ovOld0 );
            ASSERT_TRUE( BuildChainPack( ovBasePath, ChainSettings( keys, "ovbase", 1, 1, GUCEF_NULL, GUCEF_NULL ), names, data, none, ovBaseDigest ) );

            // the first patch replaces a file, adds one and hides one
            names.clear(); data.clear();
            names.push_back( "game/a.txt" ); data.push_back( ovA1 );
            names.push_back( "game/new.txt" ); data.push_back( ovNew1 );
            GUCEF::vector< CORE::CString > tombstones;
            tombstones.push_back( "game/b.txt" );
            ASSERT_TRUE( BuildChainPack( ovPatch1Path, ChainSettings( keys, "ovp1", 2, 2, ovBaseId, ovBaseDigest ), names, data, tombstones, ovP1Digest ) );

            // the second one replaces what the first added, brings back what the first hid and hides another
            names.clear(); data.clear(); tombstones.clear();
            names.push_back( "game/new.txt" ); data.push_back( ovNew2 );
            names.push_back( "game/b.txt" ); data.push_back( ovB2 );
            tombstones.push_back( "game/sub/d.txt" );
            ASSERT_TRUE( BuildChainPack( ovPatch2Path, ChainSettings( keys, "ovp2", 3, 3, ovP1Id, ovP1Digest ), names, data, tombstones, ovP2Digest ) );
            ASSERT_FALSE( 0 == memcmp( ovBaseDigest, ovP1Digest, 32 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Builders refuse tombstones and base bindings where they do not belong" )
        try
        {
            // a tombstone in a pack that binds no base
            CORE::CDynamicBuffer sink;
            {
                CORE::CFileAccess output( CORE::CombinePath( dir, "ovbad.guppack" ), "wb" );
                CGupPackBuilder builder( output, SecureSettings( keys, "ovbad", 1 ) );
                ASSERT_FALSE( builder.AddTombstone( "game/x.txt" ) );
                ASSERT_TRUE( builder.AddEntry( "game/y.txt", "abc", 3, SGupPackEntrySettings() ) );      // the builder is still usable
                ASSERT_TRUE( builder.Finish() );
            }
            // a patch pack that is not signed
            {
                CORE::CFileAccess output( CORE::CombinePath( dir, "ovbad.guppack" ), "wb" );
                SGupPackBuilderSettings settings = ChainSettings( keys, "ovbad", 5, 2, ovBaseId, ovBaseDigest );
                settings.security.sign = false;
                CGupPackBuilder builder( output, settings );
                ASSERT_FALSE( builder.AddEntry( "game/y.txt", "abc", 3, SGupPackEntrySettings() ) );
            }
            // a patch pack that does not name its base
            {
                CORE::CFileAccess output( CORE::CombinePath( dir, "ovbad.guppack" ), "wb" );
                UInt8 zeros[ 32 ];
                memset( zeros, 0, sizeof( zeros ) );
                CGupPackBuilder builder( output, ChainSettings( keys, "ovbad", 5, 2, zeros, zeros ) );
                ASSERT_FALSE( builder.AddEntry( "game/y.txt", "abc", 3, SGupPackEntrySettings() ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A chain of packs serves the latest version of a path and hides what a tombstone hides" )
        try
        {
            SetPolicy( keys, &provider, "/gpov", 1 );
            ASSERT_TRUE( vfs.MountArchive( OverlaySettings( "ovp1.guppack, ovp2.guppack" ) ) );

            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/a.txt", ovA1 ) );              // replaced by the first patch
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/b.txt", ovB2 ) );              // hidden by the first, back in the second
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/c.bin", ovC0 ) );              // as in the base
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/new.txt", ovNew2 ) );          // added by the first, replaced by the second
            ASSERT_TRUE( ReadEquals( vfs, "gpov/data/old.dat", ovOld0 ) );
            ASSERT_FALSE( vfs.FileExists( "gpov/game/sub/d.txt" ) );                // hidden by the second
            ASSERT_FALSE( vfs.DirExists( "gpov/game/sub" ) );
            ASSERT_TRUE( ovA1.GetDataSize() == vfs.GetFileSize( "gpov/game/a.txt" ) );

            VFS::CVFS::TStringVector listed;
            vfs.GetFileList( listed, "gpov/game", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( 4 == listed.size() );                                      // a, b, c, new
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpov" ) );

            // with only the first patch the file that it hides is gone and the second patch's additions are not there
            ASSERT_TRUE( vfs.MountArchive( OverlaySettings( "ovp1.guppack" ) ) );
            ASSERT_FALSE( vfs.FileExists( "gpov/game/b.txt" ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/new.txt", ovNew1 ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/sub/d.txt", ovD0 ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpov" ) );

            // the base alone is as it was
            ASSERT_TRUE( vfs.MountArchive( OverlaySettings( "" ) ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/a.txt", ovA0 ) );
            ASSERT_TRUE( ReadEquals( vfs, "gpov/game/b.txt", ovB0 ) );
            ASSERT_FALSE( vfs.FileExists( "gpov/game/new.txt" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpov" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A chain that is not the chain of the packs is refused: wrong order, other base, old generation, other signer, unsigned, a path as a name" )
        try
        {
            SetPolicy( keys, &provider, "/gpov", 1 );

            // the second patch before the first, the second patch right after the base
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovp2.guppack,ovp1.guppack" ) ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovp2.guppack" ) ) );
            // a pack that is listed twice
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovp1.guppack,ovp1.guppack" ) ) );

            GUCEF::vector< CORE::CString > names, none;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "game/evil.txt" ); data.push_back( MakeText( 100, 61 ) );
            UInt8 digest[ 32 ], wrongDigest[ 32 ];
            memset( wrongDigest, 9, sizeof( wrongDigest ) );

            // made for another base
            ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "ovwrongbase.guppack" ), ChainSettings( keys, "x", 7, 2, ovBaseId, wrongDigest ), names, data, none, digest ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovwrongbase.guppack" ) ) );

            // not a later generation
            ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "ovoldgen.guppack" ), ChainSettings( keys, "x", 8, 1, ovBaseId, ovBaseDigest ), names, data, none, digest ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovoldgen.guppack" ) ) );

            // the pack id of the base again
            ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "ovsameid.guppack" ), ChainSettings( keys, "x", 1, 2, ovBaseId, ovBaseDigest ), names, data, none, digest ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovsameid.guppack" ) ) );

            // signed by a key that the policy does not trust
            {
                SGupPackBuilderSettings forged = ChainSettings( keys, "x", 9, 2, ovBaseId, ovBaseDigest );
                memcpy( forged.security.signingSeed, keys.otherSeed, 32 );
                ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "ovforged.guppack" ), forged, names, data, none, digest ) );
                ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovforged.guppack" ) ) );
            }

            // a pack that is not signed
            {
                CORE::CFileAccess output( CORE::CombinePath( dir, "ovunsigned.guppack" ), "wb" );
                CGupPackBuilder builder( output, SGupPackBuilderSettings() );
                ASSERT_TRUE( builder.AddEntry( "game/evil.txt", "abc", 3, SGupPackEntrySettings() ) );
                ASSERT_TRUE( builder.Finish() );
            }
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovunsigned.guppack" ) ) );

            // the signed pack of a base that is not a patch
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "ovbase.guppack" ) ) );

            // names that reach outside of the directory of the base
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "../vfspluginGUPPACK_TestApp/ovp1.guppack" ) ) );
            ASSERT_FALSE( vfs.MountArchive( OverlaySettings( "missing.guppack" ) ) );

            // and nothing of the refused mounts is left behind
            ASSERT_FALSE( vfs.FileExists( "gpov/game/a.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // sealed prefixes: nothing else can serve the paths of a protected tree
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A sealed prefix is served by the pack that it is sealed for and by nothing that shadows it" )
        try
        {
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

    GUCEF_TESTFW_TESTCASE( "Test: A pack that is older than one that was accepted before is refused, and an accepted pack sets the record" )
        try
        {
            GUCEF::vector< CORE::CString > names, none;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "game/rb.txt" ); data.push_back( MakeText( 400, 71 ) );
            UInt8 digest[ 32 ];
            for ( UInt32 g = 4; g <= 6; ++g )
                ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "rb" + CORE::UInt32ToString( g ) + ".guppack" ), ChainSettings( keys, "rb", 31, g, GUCEF_NULL, GUCEF_NULL ), names, data, none, digest ) );

            CGupPackMemoryStateStore store;
            CGupPackTrustPolicy policy;
            policy.SetRequiredProfile( 1 );
            policy.AddTrustAnchor( keys.publicKey, 1 );
            policy.SetStateStore( &store );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gprb", policy );

            ASSERT_TRUE( vfs.MountArchive( "gprb", "gptemp/rb5.guppack", "guppack", "gprb", false, false ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gprb" ) );
            UInt8 packId[ 16 ];
            memset( packId, 0, 16 );
            packId[ 0 ] = 31;
            UInt64 recorded = 0;
            ASSERT_TRUE( store.GetHighWater( packId, recorded ) );
            ASSERT_TRUE( 5 == recorded );

            ASSERT_FALSE( vfs.MountArchive( "gprb", "gptemp/rb4.guppack", "guppack", "gprb", false, false ) );     // older
            ASSERT_TRUE( vfs.MountArchive( "gprb", "gptemp/rb5.guppack", "guppack", "gprb", false, false ) );      // as it was
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gprb" ) );
            ASSERT_TRUE( vfs.MountArchive( "gprb", "gptemp/rb6.guppack", "guppack", "gprb", false, false ) );      // newer, and it sets the record
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gprb" ) );
            ASSERT_FALSE( vfs.MountArchive( "gprb", "gptemp/rb5.guppack", "guppack", "gprb", false, false ) );     // what was fine is now old
            ASSERT_TRUE( store.GetHighWater( packId, recorded ) );
            ASSERT_TRUE( 6 == recorded );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A release catalog is accepted only when it is signed by a trusted key, current, and of the title and channel" )
        try
        {
            const UInt64 now = 1700000000000ull;
            CGupPackTrustPolicy policy;
            policy.AddTrustAnchor( keys.publicKey, 1 );
            CGupPackMemoryStateStore store;

            CGupPackCatalog source;
            source.SetTitleId( keys.titleId );
            source.SetChannel( 1 );
            source.SetCatalogVersion( 3 );
            source.SetValidity( now - 1000, now + 86400000 );
            SGupPackCatalogEntry entry;
            entry.packId[ 0 ] = 40;
            entry.generation = 7;
            entry.minGeneration = 5;
            source.AddEntry( entry );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( source.Save( keys.seed, bytes ) );

            CORE::CString error;
            CGupPackCatalog loaded;
            ASSERT_TRUE( loaded.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), policy, 1, keys.titleId, now, &store, error ) );
            ASSERT_TRUE( 1 == loaded.GetEntryCount() );
            ASSERT_TRUE( 3 == loaded.GetCatalogVersion() );
            ASSERT_TRUE( GUCEF_NULL != loaded.Find( entry.packId ) );
            UInt8 other[ 16 ];
            memset( other, 7, 16 );
            ASSERT_TRUE( GUCEF_NULL == loaded.Find( other ) );

            // every one of these is a catalog that must not be used
            CGupPackCatalog refused;
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), policy, 2, keys.titleId, now, &store, error ) );             // other channel
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), policy, 1, keys.otherTitleId, now, &store, error ) );        // other title
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), policy, 1, keys.titleId, now + 86400000, &store, error ) );  // expired
            CGupPackTrustPolicy otherAnchor;
            otherAnchor.AddTrustAnchor( keys.otherPublicKey, 1 );
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), otherAnchor, 1, keys.titleId, now, &store, error ) );       // not trusted
            CGupPackTrustPolicy noAnchor;
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), noAnchor, 1, keys.titleId, now, &store, error ) );
            CGupPackTrustPolicy wrongChannelAnchor;
            wrongChannelAnchor.AddTrustAnchor( keys.publicKey, 2 );
            ASSERT_FALSE( refused.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), wrongChannelAnchor, 1, keys.titleId, now, &store, error ) ); // trusted for another channel

            // an older catalog than one seen before
            source.SetCatalogVersion( 2 );
            CORE::CDynamicBuffer older;
            ASSERT_TRUE( source.Save( keys.seed, older ) );
            ASSERT_FALSE( refused.Load( older.GetConstBufferPtr(), older.GetDataSize(), policy, 1, keys.titleId, now, &store, error ) );
            ASSERT_TRUE( refused.Load( older.GetConstBufferPtr(), older.GetDataSize(), policy, 1, keys.titleId, now, GUCEF_NULL, error ) );        // without a record it is as good as any

            // damage: a flipped byte anywhere, a truncated catalog, signatures that do not fit
            for ( UInt32 position = 0; position < bytes.GetDataSize(); position += 7 )
            {
                CORE::CDynamicBuffer bad( bytes );
                static_cast< UInt8* >( bad.GetBufferPtr() )[ position ] ^= 0x10;
                CGupPackCatalog damaged;
                const bool accepted = damaged.Load( bad.GetConstBufferPtr(), bad.GetDataSize(), policy, 1, keys.titleId, now, GUCEF_NULL, error );
                if ( accepted )
                {
                    // the bytes of the reserved fields, of the signature record that is not used and of the key hint do not matter to the signature
                    ASSERT_TRUE( damaged.GetEntryCount() == 1 && GUCEF_NULL != damaged.Find( entry.packId ) );
                    ASSERT_TRUE( damaged.GetCatalogVersion() == 3 );
                }
            }
            for ( UInt32 cut = 1; cut < bytes.GetDataSize(); cut += 13 )
            {
                CGupPackCatalog truncated;
                ASSERT_FALSE( truncated.Load( bytes.GetConstBufferPtr(), bytes.GetDataSize() - cut, policy, 1, keys.titleId, now, GUCEF_NULL, error ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A policy with a catalog accepts the pack that the catalog lists and nothing else" )
        try
        {
            const UInt64 now = 1700000000000ull;
            GUCEF::vector< CORE::CString > names, none;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            names.push_back( "game/c.txt" ); data.push_back( MakeText( 300, 81 ) );

            // packs: 41 current, 42 revoked, 43 not listed, 44 below the minimum, 45 newer than the catalog, 46 listed with another digest, 47 an older generation that is still acceptable
            UInt8 digest[ 32 ], digests[ 8 ][ 32 ];
            const UInt8 ids[ 7 ] = { 41, 42, 43, 44, 45, 46, 47 };
            const UInt64 generations[ 7 ] = { 7, 7, 7, 3, 9, 7, 6 };
            for ( int i = 0; i < 7; ++i )
            {
                ASSERT_TRUE( BuildChainPack( CORE::CombinePath( dir, "cat" + CORE::UInt32ToString( ids[ i ] ) + ".guppack" ), ChainSettings( keys, "cat", ids[ i ], generations[ i ], GUCEF_NULL, GUCEF_NULL ), names, data, none, digest ) );
                memcpy( digests[ i ], digest, 32 );
            }

            CGupPackCatalog source;
            source.SetTitleId( keys.titleId );
            source.SetChannel( 1 );
            source.SetCatalogVersion( 10 );
            source.SetValidity( now - 1000, now + 86400000 );
            for ( int i = 0; i < 7; ++i )
            {
                if ( ids[ i ] == 43 )
                    continue;
                SGupPackCatalogEntry entry;
                entry.packId[ 0 ] = ids[ i ];
                entry.generation = 7;
                entry.minGeneration = 4;
                memcpy( entry.rootDigest, digests[ i ], 32 );
                if ( ids[ i ] == 42 )
                    entry.flags = CGupPackCatalog::FlagRevoked;
                if ( ids[ i ] == 46 )
                    entry.rootDigest[ 0 ] ^= 1;
                source.AddEntry( entry );
            }
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( source.Save( keys.seed, bytes ) );

            CGupPackTrustPolicy policy;
            policy.SetRequiredProfile( 1 );
            policy.AddTrustAnchor( keys.publicKey, 1 );
            TGupPackCatalogPtr catalog( GUCEF_NEW CGupPackCatalog() );
            CORE::CString error;
            ASSERT_TRUE( catalog->Load( bytes.GetConstBufferPtr(), bytes.GetDataSize(), policy, 1, keys.titleId, now, GUCEF_NULL, error ) );
            policy.SetCatalog( catalog );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpcat", policy );

            ASSERT_TRUE( vfs.MountArchive( "gpcat", "gptemp/cat41.guppack", "guppack", "gpcat", false, false ) );          // listed, its generation
            ASSERT_TRUE( ReadEquals( vfs, "gpcat/game/c.txt", data[ 0 ] ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpcat" ) );
            ASSERT_TRUE( vfs.MountArchive( "gpcat", "gptemp/cat47.guppack", "guppack", "gpcat", false, false ) );          // older than current, above the minimum
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpcat" ) );
            ASSERT_FALSE( vfs.MountArchive( "gpcat", "gptemp/cat42.guppack", "guppack", "gpcat", false, false ) );         // revoked
            ASSERT_FALSE( vfs.MountArchive( "gpcat", "gptemp/cat43.guppack", "guppack", "gpcat", false, false ) );         // not listed
            ASSERT_FALSE( vfs.MountArchive( "gpcat", "gptemp/cat44.guppack", "guppack", "gpcat", false, false ) );         // below the minimum
            ASSERT_FALSE( vfs.MountArchive( "gpcat", "gptemp/cat45.guppack", "guppack", "gpcat", false, false ) );         // newer than the catalog knows
            ASSERT_FALSE( vfs.MountArchive( "gpcat", "gptemp/cat46.guppack", "guppack", "gpcat", false, false ) );         // not the pack that the catalog lists
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the reference packs: their bytes are pinned, so that the format cannot change unnoticed
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The reference packs have the bytes that were published, and read back under the keys that were published" )
        try
        {
            // the SHA-256 of every file of the reference packs. A change of the format, of a default of the builder or of the deflate
            // implementation changes these: the files published with the specification are made again, and the digests here with them
            static const char* const pinned[][ 2 ] =
            {
                { "vec_p0.guppack",     "1d2ac1983b7211efe90679dfc1f51d48523349716944ee4225f1a06e834d41c8" },
                { "vec_p1.guppack",     "4c3128b848cd96e1561ab27ce6dea7747eea009f6264645653099f35d0e716a2" },
                { "vec_p2.guppack",     "0cb1c18a7460ca74840927fc21f86d02b3ffee1f37a4792fa14209cdf315de47" },
                { "vec_p3.guppack",     "e0d965519b983d1ee2a89101728d593c9e717f364723ddf3c0dd3d57fb98a39a" },
                { "vec_p3.000.gupvol",  "65557d1ce57100d2e36eab3f19b424a65300e2903e31eede2df2e0bcceeddd9f" },
                { "vec_p3.001.gupvol",  "75a97a16f0f0b2c94a9c5cc2ea8e0e836755a4d6540678a83ef5c841e824dd73" },
                { "vec_p3.002.gupvol",  "90b7489a78c582cb8b91bfa70191e80616bc0ffcbaeeb2c6016f79c0b8bc69bc" }
            };

            const CORE::CString vectorDir = CORE::CombinePath( dir, "vectors" );
            CORE::CreateDirs( vectorDir );
            GUCEF::vector< CORE::CString > files;
            ASSERT_TRUE( BuildReferencePacks( keys, vectorDir, files ) );

            const char* const publishDir = getenv( "GUCEF_GUPPACK_WRITE_VECTORS" );
            for ( size_t i = 0; i < files.size(); ++i )
            {
                const CORE::CString name = CORE::ExtractFilename( files[ i ] );
                const CORE::CString digest = FileDigestText( files[ i ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Reference pack file " + name + " sha256 " + digest );
                bool found = false;
                for ( size_t p = 0; p < sizeof( pinned ) / sizeof( pinned[ 0 ] ); ++p )
                    if ( name == pinned[ p ][ 0 ] )
                    {
                        found = true;
                        ASSERT_TRUE( digest == pinned[ p ][ 1 ] );
                    }
                ASSERT_TRUE( found );
                if ( GUCEF_NULL != publishDir )
                {
                    CORE::CDynamicBuffer bytes;
                    ASSERT_TRUE( ReadFileBytes( files[ i ], bytes ) );
                    ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, name ), bytes ) );
                }
            }
            ASSERT_TRUE( files.size() == sizeof( pinned ) / sizeof( pinned[ 0 ] ) );

            // every reference pack mounts under the policy that fits it, and every entry has the content that was put in
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > entrySettings;
            FillVectorEntries( names, data, entrySettings );

            // what a reader of the published files needs to check them: the keys, and the digest of the content of every entry
            if ( GUCEF_NULL != publishDir )
            {
                CORE::CString expected;
                for ( size_t i = 0; i < names.size(); ++i )
                {
                    UInt8 digest[ 32 ];
                    CORE::CSha256::Hash( data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), digest );
                    expected += HexText( digest, 32 ) + "  " + CORE::UInt32ToString( data[ i ].GetDataSize() ) + "  " + names[ i ] + "\n";
                }
                CORE::CDynamicBuffer expectedBytes;
                expectedBytes.Append( expected.C_String(), expected.Length() );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "expected_entries.txt" ), expectedBytes ) );

                CORE::CString keyText;
                keyText += "signing seed (Ed25519, 32 bytes):  " + HexText( keys.seed, 32 ) + "\n";
                keyText += "signing public key:                " + HexText( keys.publicKey, 32 ) + "\n";
                keyText += "content key (32 bytes):            " + HexText( keys.contentKey, 32 ) + "\n";
                keyText += "key id (16 bytes):                 " + HexText( keys.keyId, 16 ) + "\n";
                keyText += "content domain id (16 bytes):      " + HexText( keys.domainId, 16 ) + "\n";
                keyText += "title id (16 bytes):               " + HexText( keys.titleId, 16 ) + "\n";
                keyText += "key generation:                    1\n";
                keyText += "channel:                           1\n";
                CORE::CDynamicBuffer keyBytes;
                keyBytes.Append( keyText.C_String(), keyText.Length() );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "test_keys.txt" ), keyBytes ) );
            }
            for ( UInt32 profile = 0; profile < 4; ++profile )
            {
                const CORE::CString packName = "vec_p" + CORE::UInt32ToString( profile );
                if ( profile > 0 )
                    SetPolicy( keys, &provider, "/" + packName, profile );
                ASSERT_TRUE( vfs.MountArchive( packName, "gptemp/vectors/" + packName + ".guppack", "guppack", packName, false, false ) );
                ASSERT_TRUE( names.size() == ReadEverything( vfs, packName, names, data ).succeeded );
                ASSERT_TRUE( vfs.UnmountArchiveByName( packName ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // as-built numbers: only when asked for with GUCEF_GUPPACK_BENCH=<megabytes>
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: Throughput of packs of every profile (only measures when GUCEF_GUPPACK_BENCH is set)" )
        try
        {
            const char* const benchSize = getenv( "GUCEF_GUPPACK_BENCH" );
            if ( GUCEF_NULL != benchSize )
            {
                const UInt32 megabytes = (UInt32) atoi( benchSize ) > 0 ? (UInt32) atoi( benchSize ) : 64;
                const UInt32 total = megabytes * 1024 * 1024;
                CORE::CDynamicBuffer random = MakeRandom( 4 * 1024 * 1024, 201 );          // a few MiB repeated: the speed of reading, not of making the data
                CORE::CDynamicBuffer text = MakeText( 4 * 1024 * 1024, 202 );

                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Benchmark workers: " + CORE::UInt32ToString( CGupPackWorkers::Instance().GetWorkerCount() ) );

                // the parts that a protected read is made of, each on its own: 64 KiB blocks, as the reader fetches them
                {
                    const UInt32 blockSize = 65536;
                    const UInt32 blocks = total / blockSize;
                    const double perSecond = (double) MT::PrecisionTimerResolution();
                    UInt8 digest[ 32 ];
                    UInt64 start = MT::PrecisionTickCount();
                    for ( UInt32 b = 0; b < blocks; ++b )
                        CORE::CSha256::Hash( static_cast< const UInt8* >( random.GetConstBufferPtr() ) + ( b % 60 ) * blockSize, blockSize, digest );
                    double seconds = (double) ( MT::PrecisionTickCount() - start ) / perSecond;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "Benchmark part sha256: " ) + CORE::UInt32ToString( (UInt32) ( (double) megabytes / seconds ) ) + " MiB/s" );

                    SGupPackKeySet keySet;
                    if ( CGupPackCrypto::DeriveKeys( keys.contentKey, keys.titleId, keys.keyId, keys.domainId, 1, CGupPackCrypto::CipherTypeName(), keySet ) )
                    {
                        CORE::CDynamicBuffer sealed( true ), opened( true );
                        const UInt8 aad[ 4 ] = { 1, 2, 3, 4 };
                        CGupPackCrypto::Seal( keySet.blockKey, keySet.blockSivKey, aad, 4, random.GetConstBufferPtr(), blockSize, sealed );
                        start = MT::PrecisionTickCount();
                        for ( UInt32 b = 0; b < blocks; ++b )
                        {
                            opened.Clear( false );
                            CGupPackCrypto::Open( keySet.blockKey, aad, 4, sealed.GetConstBufferPtr(), sealed.GetDataSize(), opened );
                        }
                        seconds = (double) ( MT::PrecisionTickCount() - start ) / perSecond;
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "Benchmark part open: " ) + CORE::UInt32ToString( (UInt32) ( (double) megabytes / seconds ) ) + " MiB/s" );
                        start = MT::PrecisionTickCount();
                        for ( UInt32 b = 0; b < blocks; ++b )
                        {
                            sealed.Clear( false );
                            CGupPackCrypto::Seal( keySet.blockKey, keySet.blockSivKey, aad, 4, random.GetConstBufferPtr(), blockSize, sealed );
                        }
                        seconds = (double) ( MT::PrecisionTickCount() - start ) / perSecond;
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "Benchmark part seal: " ) + CORE::UInt32ToString( (UInt32) ( (double) megabytes / seconds ) ) + " MiB/s" );
                    }
                }

                struct SCase { const char* name; UInt32 profile; bool compressed; };
                const SCase cases[] = { { "p0 raw", 0, false }, { "p0 deflate blocks", 0, true }, { "p1 raw", 1, false }, { "p2 raw", 2, false }, { "p2 deflate blocks", 2, true } };
                for ( size_t c = 0; c < sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
                {
                    const CORE::CString file = CORE::CombinePath( dir, "bench.guppack" );
                    SGupPackBuilderSettings settings = SecureSettings( keys, "bench", cases[ c ].profile );
                    if ( cases[ c ].profile == 0 )
                        settings.security.sign = false;
                    const CORE::CDynamicBuffer& source = cases[ c ].compressed ? text : random;

                    // build
                    const UInt64 buildStart = MT::PrecisionTickCount();
                    {
                        CORE::CFileAccess output( file, "wb" );
                        CGupPackBuilder builder( output, settings );
                        SGupPackEntrySettings entry = Scope( cases[ c ].compressed ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_NONE );
                        ASSERT_TRUE( builder.AddEntry( "bench/data.bin", source.GetConstBufferPtr(), source.GetDataSize(), entry ) );
                        for ( UInt32 written = source.GetDataSize(); written < total; written += source.GetDataSize() )
                            ASSERT_TRUE( builder.AddEntry( "bench/data" + CORE::UInt32ToString( written ) + ".bin", source.GetConstBufferPtr(), source.GetDataSize(), entry ) );
                        ASSERT_TRUE( builder.Finish() );
                    }
                    const UInt64 buildEnd = MT::PrecisionTickCount();

                    // mount and read every entry in whole, in 1 MiB steps
                    if ( cases[ c ].profile > 0 )
                        SetPolicy( keys, &provider, "/gpbench", cases[ c ].profile );
                    else
                    {
                        CGupPackTrustPolicy open;
                        CGupPackPolicyRegistry::Instance().SetPolicy( "/gpbench", open );
                    }
                    const UInt64 mountStart = MT::PrecisionTickCount();
                    ASSERT_TRUE( vfs.MountArchive( "gpbench", "gptemp/bench.guppack", "guppack", "gpbench", false, false ) );
                    const UInt64 mountEnd = MT::PrecisionTickCount();
                    UInt64 bytesRead = 0;

                    // when an allocation counter is preloaded (a measurement helper, not part of the plugin) the allocations of the read are reported
                    typedef unsigned long long ( *TCounterFunction )( void );
                    TCounterFunction allocCalls = (TCounterFunction) dlsym( RTLD_DEFAULT, "alloccount_calls" );
                    TCounterFunction allocBytes = (TCounterFunction) dlsym( RTLD_DEFAULT, "alloccount_bytes" );
                    const unsigned long long callsBefore = GUCEF_NULL != allocCalls ? allocCalls() : 0;
                    const unsigned long long bytesBefore = GUCEF_NULL != allocBytes ? allocBytes() : 0;
                    const UInt64 readStart = MT::PrecisionTickCount();
                    VFS::CVFS::TStringVector entries;
                    vfs.GetFileList( entries, "gpbench/bench", false, false, CORE::CString::EmptyStringSet );
                    CORE::CDynamicBuffer chunk( 1024 * 1024, true );
                    for ( size_t e = 0; e < entries.size(); ++e )
                    {
                        VFS::TBasicVfsResourcePtr resource = vfs.GetFile( "gpbench/bench/" + entries[ e ], "rb", false );
                        if ( resource.IsNULL() )
                            continue;
                        CORE::IOAccessPtr access = resource->GetAccess();
                        chunk.SetDataSize( 0 );
                        UInt32 got = 0;
                        while ( 0 != ( got = access->Read( chunk.GetBufferPtr(), 1, 1024 * 1024 ) ) )
                            bytesRead += got;
                    }
                    const UInt64 readEnd = MT::PrecisionTickCount();
                    if ( GUCEF_NULL != allocCalls && GUCEF_NULL != allocBytes )
                    {
                        const UInt32 blocksRead = (UInt32) ( bytesRead / 65536 );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "Benchmark allocations " ) + cases[ c ].name + ": " + CORE::UInt32ToString( (UInt32) ( ( allocCalls() - callsBefore ) / ( blocksRead > 0 ? blocksRead : 1 ) ) ) +
                            " per 64 KiB block, " + CORE::UInt32ToString( (UInt32) ( ( allocBytes() - bytesBefore ) / ( blocksRead > 0 ? blocksRead : 1 ) ) ) + " bytes per block" );
                    }
                    ASSERT_TRUE( vfs.UnmountArchiveByName( "gpbench" ) );

                    const double perSecond = (double) MT::PrecisionTimerResolution();
                    const double buildSeconds = (double) ( buildEnd - buildStart ) / perSecond;
                    const double readSeconds = (double) ( readEnd - readStart ) / perSecond;
                    const double mountMs = 1000.0 * (double) ( mountEnd - mountStart ) / perSecond;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "Benchmark " ) + cases[ c ].name + ": " + CORE::UInt32ToString( megabytes ) + " MiB, build " +
                        CORE::UInt32ToString( (UInt32) ( megabytes / ( buildSeconds > 0 ? buildSeconds : 1 ) ) ) + " MiB/s, mount " + CORE::UInt32ToString( (UInt32) mountMs ) +
                        " ms, sequential read " + CORE::UInt32ToString( (UInt32) ( (double) ( bytesRead / ( 1024 * 1024 ) ) / ( readSeconds > 0 ? readSeconds : 1 ) ) ) + " MiB/s" );
                    ASSERT_TRUE( bytesRead >= total );
                }
                CORE::DeleteFile( CORE::CombinePath( dir, "bench.guppack" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Many threads reading the same protected pack, while blocks are made ahead by the workers, get exactly the content" )
        try
        {
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > entrySettings;
            Add( names, data, entrySettings, "big/random.bin", MakeRandom( 3 * 1024 * 1024 + 777, 301 ), Scope( GUPPACK_SCOPE_NONE ) );
            Add( names, data, entrySettings, "big/text.txt", MakeText( 2 * 1024 * 1024 + 5, 302 ), Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, entrySettings, "big/stream.txt", MakeText( 1500000, 303 ), Scope( GUPPACK_SCOPE_STREAM ) );
            Add( names, data, entrySettings, "big/tiny.txt", MakeText( 100, 304 ), Scope( GUPPACK_SCOPE_NONE ) );

            for ( UInt32 profile = 1; profile <= 3; ++profile )
            {
                const CORE::CString packName = "gpmt" + CORE::UInt32ToString( profile );
                const CORE::CString path = CORE::CombinePath( dir, packName + ".guppack" );
                ASSERT_TRUE( BuildPack( path, SecureSettings( keys, packName, profile ), names, data, entrySettings ) );
                SetPolicy( keys, &provider, "/" + packName, profile );
                ASSERT_TRUE( vfs.MountArchive( packName, "gptemp/" + packName + ".guppack", "guppack", packName, false, false ) );

                // the reading threads are tasks of the task manager, like every thread
                CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "GupPackTests" );
                const UInt32 threadCount = 8;
                TPackReaderTaskPtr tasks[ threadCount ];
                for ( UInt32 i = 0; i < threadCount; ++i )
                {
                    tasks[ i ] = TPackReaderTaskPtr( GUCEF_NEW CPackReaderTask( vfs, packName, names, data, 100 + i * 7 ) );
                    ASSERT_FALSE( threadPool->StartTaskWithConsumer( tasks[ i ] ).HasNoFuture() );
                }
                UInt32 reads = 0, wrong = 0;
                for ( UInt32 i = 0; i < threadCount; ++i )
                {
                    for ( Int32 waited = 0; !tasks[ i ]->IsDone() && waited < 300000; waited += 5 )
                        MT::PrecisionDelay( 5 );
                    ASSERT_TRUE( tasks[ i ]->IsDone() );
                    reads += tasks[ i ]->m_reads;
                    wrong += tasks[ i ]->m_wrong;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Concurrent reads of profile " + CORE::UInt32ToString( profile ) + ": " + CORE::UInt32ToString( reads ) + " reads, wrong: " + CORE::UInt32ToString( wrong ) );
                ASSERT_TRUE( reads > 0 );
                ASSERT_TRUE( 0 == wrong );
                ASSERT_TRUE( vfs.UnmountArchiveByName( packName ) );
                CORE::DeleteFile( path );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack that is built on the workers has the bytes of a pack that is built on one thread, in every profile and layout" )
        try
        {
            // more blocks than the window of tasks holds, in every way of storing, and small entries that share solid blocks
            GUCEF::vector< CORE::CString > names;
            GUCEF::vector< CORE::CDynamicBuffer > data;
            GUCEF::vector< SGupPackEntrySettings > entrySettings;
            Add( names, data, entrySettings, "big/random.bin", MakeRandom( 2 * 1024 * 1024 + 321, 401 ), Scope( GUPPACK_SCOPE_NONE ) );
            Add( names, data, entrySettings, "big/text.txt", MakeText( 3 * 1024 * 1024 + 17, 402 ), Scope( GUPPACK_SCOPE_BLOCK ) );
            Add( names, data, entrySettings, "big/stream.txt", MakeText( 1200000, 403 ), Scope( GUPPACK_SCOPE_STREAM ) );
            for ( UInt32 i = 0; i < 60; ++i )
                Add( names, data, entrySettings, "small/file" + CORE::UInt32ToString( i ) + ".txt", MakeText( 100 + i * 37, 410 + i ), Scope( i % 2 == 0 ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_NONE ) );
            Add( names, data, entrySettings, "other/empty.dat", CORE::CDynamicBuffer(), Scope( GUPPACK_SCOPE_BLOCK ) );

            ASSERT_TRUE( CGupPackWorkers::Instance().GetWorkerCount() > 0 );
            const CORE::CString singlePath = CORE::CombinePath( dir, "gpone.guppack" );
            const CORE::CString parallelPath = CORE::CombinePath( dir, "gpmany.guppack" );
            for ( UInt32 profile = 0; profile <= 3; ++profile )
            {
                SGupPackBuilderSettings single = SecureSettings( keys, "workers", profile );
                single.useSolidBlocks = true;
                single.useWorkers = false;
                SGupPackBuilderSettings parallel = single;
                parallel.useWorkers = true;
                ASSERT_TRUE( BuildPack( singlePath, single, names, data, entrySettings ) );
                ASSERT_TRUE( BuildPack( parallelPath, parallel, names, data, entrySettings ) );
                CORE::CDynamicBuffer first, second;
                ASSERT_TRUE( ReadFileBytes( singlePath, first ) );
                ASSERT_TRUE( ReadFileBytes( parallelPath, second ) );
                ASSERT_TRUE( first.GetDataSize() > 1000000 );
                ASSERT_TRUE( first == second );
            }

            // the split layout, where the volume of a block is chosen when it is written
            SGupPackBuilderSettings single = SecureSettings( keys, "workers", 2 );
            single.maxVolumeSize = 700000;
            single.useWorkers = false;
            SGupPackBuilderSettings parallel = single;
            parallel.useWorkers = true;
            CTestVolumeSink singleSink( singlePath );
            CTestVolumeSink parallelSink( parallelPath );
            single.volumeSink = &singleSink;
            parallel.volumeSink = &parallelSink;
            ASSERT_TRUE( BuildPack( singlePath, single, names, data, entrySettings ) );
            ASSERT_TRUE( BuildPack( parallelPath, parallel, names, data, entrySettings ) );
            for ( UInt32 volume = 0; volume < 3; ++volume )
            {
                ASSERT_TRUE( CORE::FileExists( singleSink.GetVolumePath( volume ) ) );
                CORE::CDynamicBuffer first, second;
                ASSERT_TRUE( ReadFileBytes( singleSink.GetVolumePath( volume ), first ) );
                ASSERT_TRUE( ReadFileBytes( parallelSink.GetVolumePath( volume ), second ) );
                ASSERT_TRUE( first == second );
            }
            ASSERT_TRUE( CORE::FileExists( parallelSink.GetVolumePath( 2 ) ) );
            ASSERT_FALSE( CORE::FileExists( parallelSink.GetVolumePath( 40 ) ) );
            CORE::CDynamicBuffer firstIndex, secondIndex;
            ASSERT_TRUE( ReadFileBytes( singlePath, firstIndex ) );
            ASSERT_TRUE( ReadFileBytes( parallelPath, secondIndex ) );
            ASSERT_TRUE( firstIndex == secondIndex );

            // a builder that is dropped with blocks in flight leaves nothing running
            {
                CORE::CFileAccess output( parallelPath, "wb" );
                ASSERT_TRUE( output.Opened() );
                SGupPackBuilderSettings abandoned = SecureSettings( keys, "workers", 2 );
                CGupPackBuilder builder( output, abandoned );
                ASSERT_TRUE( builder.AddEntry( "big/text.txt", data[ 1 ].GetConstBufferPtr(), data[ 1 ].GetDataSize(), entrySettings[ 1 ] ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Entries compressed with the gzip and zlib codecs, per block and as a stream, read back like deflate ones" )
        try
        {
            const char* const codecTypes[] = { "gzip", "zlib", "deflate", GUCEF_NULL };
            for ( int c = 0; codecTypes[ c ] != GUCEF_NULL; ++c )
            {
                GUCEF::vector< CORE::CString > names;
                GUCEF::vector< CORE::CDynamicBuffer > data;
                GUCEF::vector< SGupPackEntrySettings > entrySettings;
                for ( int scope = 1; scope <= 2; ++scope )
                {
                    SGupPackEntrySettings entry = Scope( scope == 1 ? GUPPACK_SCOPE_BLOCK : GUPPACK_SCOPE_STREAM );
                    entry.codecType = codecTypes[ c ];
                    Add( names, data, entrySettings, "z/text" + CORE::UInt32ToString( scope ) + ".txt", MakeText( 300000, 400 + scope ), entry );
                    Add( names, data, entrySettings, "z/small" + CORE::UInt32ToString( scope ) + ".txt", MakeText( 700, 410 + scope ), entry );
                    Add( names, data, entrySettings, "z/random" + CORE::UInt32ToString( scope ) + ".bin", MakeRandom( 100000, 420 + scope ), entry );
                }
                const CORE::CString packName = CORE::CString( "gpzc" ) + codecTypes[ c ];
                ASSERT_TRUE( BuildPack( CORE::CombinePath( dir, packName + ".guppack" ), SGupPackBuilderSettings(), names, data, entrySettings ) );
                ASSERT_TRUE( vfs.MountArchive( packName, "gptemp/" + packName + ".guppack", "guppack", packName, false, false ) );
                ASSERT_TRUE( names.size() == ReadEverything( vfs, packName, names, data ).succeeded );
                ASSERT_TRUE( RangeEquals( vfs, packName + "/z/text1.txt", data[ 0 ], 70000, 90000 ) );
                ASSERT_TRUE( RangeEquals( vfs, packName + "/z/text2.txt", data[ 3 ], 123456, 4000 ) );
                ASSERT_TRUE( vfs.UnmountArchiveByName( packName ) );
            }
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
