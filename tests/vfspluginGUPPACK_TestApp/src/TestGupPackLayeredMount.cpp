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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#include "gucefGUPPACK_CGupPackDeltaGenerator.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#include "gucefGUPPACK_CGupPackSingleFileSink.h"
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPackLayeredMount.h"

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
using namespace GUCEF::GUPPACK;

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

static CORE::CDynamicBuffer
Splice( const CORE::CDynamicBuffer& content, UInt32 at, const CORE::CDynamicBuffer& insert )
{
    CORE::CDynamicBuffer result( content.GetDataSize() + insert.GetDataSize(), true );
    const UInt8* bytes = static_cast< const UInt8* >( content.GetConstBufferPtr() );
    result.Append( bytes, at );
    result.Append( insert.GetConstBufferPtr(), insert.GetDataSize() );
    result.Append( bytes + at, content.GetDataSize() - at );
    return result;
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
WriteFileBytes( const CORE::CString& path, const CORE::CDynamicBuffer& bytes )
{
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return bytes.GetDataSize() == file.Write( bytes.GetConstBufferPtr(), 1, bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

static bool
HasName( const VFS::CVFS::TStringVector& names, const CORE::CString& name )
{
    for ( size_t i = 0; i < names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
BuildPack( const CORE::CString& path, const CGupPackBuilderSettings& settings, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data, const char* emptyDirectory )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < names.size(); ++i )
        if ( !builder.AddEntry( names[ i ], data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), CGupPackEntrySettings() ) )
            return false;
    if ( GUCEF_NULL != emptyDirectory && !builder.AddDirectory( emptyDirectory ) )
        return false;
    return builder.Finish();
}

/*-------------------------------------------------------------------------*/

static CGupPackBuilderSettings
Settings( const UInt8* seed, UInt64 generation )
{
    CGupPackBuilderSettings settings;
    settings.SetPackName( "layeredmount" );
    settings.SetGeneration( generation );
    settings.SetBlockSizeLog2( 14 );
    UInt8 title[ 16 ], pack[ 16 ];
    for ( int i = 0; i < 16; ++i )
    {
        title[ i ] = (UInt8) ( 70 + i );
        pack[ i ] = (UInt8) ( 120 + i );
    }
    settings.SetTitleId( title );
    settings.SetPackId( pack );
    settings.GetSecurity().SetSign( true );
    settings.GetSecurity().SetSigningSeed( seed );
    settings.GetSecurity().SetChannel( 1 );
    return settings;
}

/*-------------------------------------------------------------------------*/

static bool
Generate( const CORE::CString& basePath, const CORE::CString& resultPath, const CGupPackTrustPolicy& policy, const UInt8* seed, bool sign, const CORE::CString& deltaPath )
{
    CORE::IOAccessPtr baseFile = CGupPackNativeFileAccess::Make()->OpenForRead( basePath );
    CORE::IOAccessPtr resultFile = CGupPackNativeFileAccess::Make()->OpenForRead( resultPath );
    if ( baseFile.IsNULL() || resultFile.IsNULL() )
        return false;
    TGupPackReaderPtr base( GUCEF_NEW CGupPackReader() );
    TGupPackReaderPtr result( GUCEF_NEW CGupPackReader() );
    if ( !base->Load( baseFile, SGupPackLimits(), &policy ) || !result->Load( resultFile, SGupPackLimits(), &policy ) )
        return false;
    CGupPackPackRootSource baseRoot( base, "base" );
    CGupPackPackRootSource resultRoot( result, "result" );
    CGupPackDeltaSettings settings;
    settings.GetBuilder().GetSecurity().SetSign( sign );
    settings.GetBuilder().GetSecurity().SetSigningSeed( seed );
    settings.GetBuilder().GetSecurity().SetChannel( 1 );
    CGupPackSingleFileSink sink( deltaPath );
    CGupPackDeltaGenerator generator;
    CGupPackDeltaStatistics stats;
    return generator.Generate( baseRoot, resultRoot, settings, sink, stats );
}

/*-------------------------------------------------------------------------*/

static VFS::CArchiveSettings
LayeredSettings( const CORE::CString& name, const CORE::CString& packPath, const CORE::CString& layers, const CORE::CString& type = "guppack" )
{
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( name );
    settings.SetArchivePath( packPath );
    settings.SetArchiveType( type );
    settings.SetMountPath( name );
    settings.GetArchiveSpecificSettings().Set( "guppack.layers", CORE::CVariant( layers ) );
    return settings;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackLayeredMountTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack layered mount TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackLayeredMount" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool packPluginLoaded = LoadPlugin( "vfspluginGUPPACK" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );

    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "vfspluginGUPPACK_TestApp_Layers" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "GupPackLayersTempDir", false, false, "gplt" );

    UInt8 seed[ 32 ], otherSeed[ 32 ], publicKey[ 32 ], otherPublicKey[ 32 ];
    for ( int i = 0; i < 32; ++i )
    {
        seed[ i ] = (UInt8) ( 5 + i );
        otherSeed[ i ] = (UInt8) ( 150 - i );
    }
    const bool keysReady = cryptoPluginLoaded && CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );

    // three versions: a file that changes in the middle, one that grows, files that come and go, a directory that is deleted whole and one that is added empty
    const CORE::CDynamicBuffer shared = MakeRandom( 300000, 1 );
    const CORE::CDynamicBuffer changedOld = MakeRandom( 200000, 2 );
    const CORE::CDynamicBuffer changedNew = Splice( changedOld, 100000, MakeRandom( 120, 3 ) );
    const CORE::CDynamicBuffer addedData = MakeRandom( 50000, 4 );
    const CORE::CDynamicBuffer goneData = MakeRandom( 40000, 5 );
    const CORE::CDynamicBuffer reAdded = MakeRandom( 30000, 6 );
    const CORE::CDynamicBuffer grown = Splice( shared, 300000, MakeRandom( 10000, 7 ) );
    GUCEF::vector< CORE::CString > names1, names2, names3;
    GUCEF::vector< CORE::CDynamicBuffer > data1, data2, data3;
    names1.push_back( "keep/shared.bin" ); data1.push_back( shared );
    names1.push_back( "dyn/changed.bin" ); data1.push_back( changedOld );
    names1.push_back( "gone/old.bin" ); data1.push_back( goneData );
    names2.push_back( "keep/shared.bin" ); data2.push_back( shared );
    names2.push_back( "dyn/changed.bin" ); data2.push_back( changedNew );
    names2.push_back( "dyn/added.bin" ); data2.push_back( addedData );
    names3.push_back( "keep/shared.bin" ); data3.push_back( grown );
    names3.push_back( "dyn/changed.bin" ); data3.push_back( changedNew );
    names3.push_back( "gone/old.bin" ); data3.push_back( reAdded );

    const CORE::CString pack1 = CORE::CombinePath( dir, "base1.guppack" );
    const CORE::CString pack2 = CORE::CombinePath( dir, "base2.guppack" );
    const CORE::CString pack3 = CORE::CombinePath( dir, "base3.guppack" );
    const CORE::CString layer1 = CORE::CombinePath( dir, "l1.guppackdelta" );
    const CORE::CString layer2 = CORE::CombinePath( dir, "l2.guppackdelta" );
    CGupPackTrustPolicy policy;
    policy.SetRequiredProfile( 1 );
    policy.AddTrustAnchor( publicKey, 1 );
    bool prepared = false;
    if ( keysReady )
    {
        prepared = BuildPack( pack1, Settings( seed, 1 ), names1, data1, GUCEF_NULL ) &&
                   BuildPack( pack2, Settings( seed, 2 ), names2, data2, "emptynew" ) &&
                   BuildPack( pack3, Settings( seed, 3 ), names3, data3, "emptynew" ) &&
                   Generate( pack1, pack2, policy, seed, true, layer1 ) &&
                   Generate( pack2, pack3, policy, seed, true, layer2 );
    }

    GUCEF_TESTFW_TESTCASE( "Test: The plugin registers the guppacklayers archive type" )
        try
        {
            ASSERT_TRUE( packPluginLoaded );
            VFS::CVFS::TAbstractArchiveFactory::TKeySet readerTypes;
            vfs.GetListOfSupportedArchiveTypes( readerTypes );
            ASSERT_TRUE( readerTypes.find( "guppacklayers" ) != readerTypes.end() );
            ASSERT_TRUE( readerTypes.find( "guppack" ) != readerTypes.end() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack with two delta packs over it mounts as one tree: the files of the last version, the deleted ones gone, the directories merged, the reads served by the layers" )
        try
        {
            ASSERT_TRUE( prepared );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpl", policy );
            ASSERT_TRUE( vfs.MountArchive( LayeredSettings( "gpl", "gplt/base1.guppack", "l1.guppackdelta,l2.guppackdelta" ) ) );

            // the files of the third version, with their sizes
            ASSERT_TRUE( vfs.FileExists( "gpl/keep/shared.bin" ) && vfs.GetFileSize( "gpl/keep/shared.bin" ) == grown.GetDataSize() );
            ASSERT_TRUE( vfs.FileExists( "gpl/dyn/changed.bin" ) && vfs.GetFileSize( "gpl/dyn/changed.bin" ) == changedNew.GetDataSize() );
            ASSERT_TRUE( vfs.FileExists( "gpl/gone/old.bin" ) && vfs.GetFileSize( "gpl/gone/old.bin" ) == reAdded.GetDataSize() );

            // whiteouts: added by the first layer, deleted by the second
            ASSERT_FALSE( vfs.FileExists( "gpl/dyn/added.bin" ) );
            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "gpl/dyn", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( files.size() == 1 && HasName( files, "changed.bin" ) );

            // directories: the ones that hold files, the one that a layer added empty
            ASSERT_TRUE( vfs.DirExists( "gpl/keep" ) && vfs.DirExists( "gpl/dyn" ) && vfs.DirExists( "gpl/gone" ) && vfs.DirExists( "gpl/emptynew" ) );
            ASSERT_FALSE( vfs.DirExists( "gpl/nothere" ) );
            VFS::CVFS::TStringVector dirs;
            vfs.GetDirList( dirs, "gpl", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( dirs.size() == 4 && HasName( dirs, "keep/" ) && HasName( dirs, "dyn/" ) && HasName( dirs, "gone/" ) && HasName( dirs, "emptynew/" ) );
            VFS::CVFS::TStringVector all;
            vfs.GetFileList( all, "gpl", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( all.size() == 3 );

            // the content, whole and across the blocks of the layers
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadAll( vfs, "gpl/keep/shared.bin", content ) && content == grown );
            ASSERT_TRUE( ReadAll( vfs, "gpl/dyn/changed.bin", content ) && content == changedNew );
            ASSERT_TRUE( ReadAll( vfs, "gpl/gone/old.bin", content ) && content == reAdded );
            VFS::TBasicVfsResourcePtr file = vfs.GetFile( "gpl/dyn/changed.bin", "rb", false );
            ASSERT_FALSE( file.IsNULL() );
            CORE::IOAccessPtr access = file->GetAccess();
            CORE::CDynamicBuffer part( 6000, true );
            part.SetDataSize( 6000 );
            ASSERT_TRUE( 0 == access->Setpos( 97000 ) );
            ASSERT_TRUE( 6000 == access->Read( part.GetBufferPtr(), 1, 6000 ) );
            ASSERT_TRUE( 0 == memcmp( part.GetConstBufferPtr(), static_cast< const UInt8* >( changedNew.GetConstBufferPtr() ) + 97000, 6000 ) );
            file = VFS::TBasicVfsResourcePtr();

            // the mount is read only
            ASSERT_TRUE( vfs.GetFile( "gpl/keep/new.bin", "wb", true ).IsNULL() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpl" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: With the first layer only the tree is the second version, with no layers it is the base, and the type guppacklayers is the same mount" )
        try
        {
            ASSERT_TRUE( prepared );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpm", policy );
            ASSERT_TRUE( vfs.MountArchive( LayeredSettings( "gpm", "gplt/base1.guppack", "l1.guppackdelta" ) ) );
            ASSERT_TRUE( vfs.FileExists( "gpm/dyn/added.bin" ) && vfs.GetFileSize( "gpm/dyn/added.bin" ) == addedData.GetDataSize() );
            ASSERT_FALSE( vfs.FileExists( "gpm/gone/old.bin" ) );
            ASSERT_FALSE( vfs.DirExists( "gpm/gone" ) );
            ASSERT_TRUE( vfs.GetFileSize( "gpm/keep/shared.bin" ) == shared.GetDataSize() );
            ASSERT_TRUE( vfs.DirExists( "gpm/emptynew" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpm" ) );

            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpn", policy );
            ASSERT_TRUE( vfs.MountArchive( LayeredSettings( "gpn", "gplt/base1.guppack", "" ) ) );
            ASSERT_TRUE( vfs.FileExists( "gpn/gone/old.bin" ) && vfs.GetFileSize( "gpn/gone/old.bin" ) == goneData.GetDataSize() );
            ASSERT_FALSE( vfs.DirExists( "gpn/emptynew" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpn" ) );

            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpo", policy );
            ASSERT_TRUE( vfs.MountArchive( LayeredSettings( "gpo", "gplt/base1.guppack", "l1.guppackdelta,l2.guppackdelta", "guppacklayers" ) ) );
            ASSERT_TRUE( vfs.GetFileSize( "gpo/keep/shared.bin" ) == grown.GetDataSize() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpo" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A chain that is out of order, has a missing, repeated or foreign layer, or names a path, is refused with the reason, and nothing of it is mounted" )
        try
        {
            ASSERT_TRUE( prepared );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpb", policy );
            const char* broken[] = { "l2.guppackdelta,l1.guppackdelta", "l2.guppackdelta", "l1.guppackdelta,l1.guppackdelta", "l1.guppackdelta,missing.guppackdelta",
                                     "sub/l1.guppackdelta", "../l1.guppackdelta", "l1.guppackdelta,,l2.guppackdelta", "base2.guppack", ".." };
            for ( UInt32 i = 0; i < 9; ++i )
            {
                ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpb", "gplt/base1.guppack", broken[ i ] ) ) );
                ASSERT_FALSE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );
                ASSERT_FALSE( vfs.FileExists( "gpb/keep/shared.bin" ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "layers \"" << broken[ i ] << "\": " << vfs.GetLastMountFailureReason() );
            }

            // the reason says what is wrong
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpb", "gplt/base1.guppack", "l2.guppackdelta" ) ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "layer 1" ) >= 0 );
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpb", "gplt/base1.guppack", "sub/l1.guppackdelta" ) ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "never by a path" ) >= 0 );

            // the layers of a mount are not combined with patch packs, and a mount that asks to write is refused
            VFS::CArchiveSettings both = LayeredSettings( "gpb", "gplt/base1.guppack", "l1.guppackdelta" );
            both.GetArchiveSpecificSettings().Set( "guppack.patches", CORE::CVariant( "something.guppack" ) );
            ASSERT_FALSE( vfs.MountArchive( both ) );
            VFS::CArchiveSettings writable = LayeredSettings( "gpb", "gplt/base1.guppack", "l1.guppackdelta" );
            writable.SetWriteableRequested( true );
            ASSERT_FALSE( vfs.MountArchive( writable ) );
            ASSERT_FALSE( vfs.UnmountArchiveByName( "gpb" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A layer that the policy does not accept refuses the mount: signed with another key, unsigned under a profile that needs a signature, or damaged" )
        try
        {
            ASSERT_TRUE( prepared );
            // a layer from the same two packs, signed with a key that the policy does not trust
            const CORE::CString foreign = CORE::CombinePath( dir, "foreign.guppackdelta" );
            CGupPackTrustPolicy generatePolicy = policy;
            ASSERT_TRUE( Generate( pack1, pack2, generatePolicy, otherSeed, true, foreign ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpf", policy );
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpf", "gplt/base1.guppack", "foreign.guppackdelta" ) ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "layer 1" ) >= 0 );

            // unsigned
            const CORE::CString unsignedLayer = CORE::CombinePath( dir, "unsigned.guppackdelta" );
            ASSERT_TRUE( Generate( pack1, pack2, generatePolicy, seed, false, unsignedLayer ) );
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpf", "gplt/base1.guppack", "unsigned.guppackdelta" ) ) );
            ASSERT_FALSE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );

            // a layer with a byte changed in the part that is signed
            CORE::CDynamicBuffer bytes;
            CORE::CFileAccess file( layer1, "rb" );
            ASSERT_TRUE( file.Opened() );
            bytes.Append( file );
            static_cast< UInt8* >( bytes.GetBufferPtr() )[ bytes.GetDataSize() - 100 ] ^= 0x20;
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "damaged.guppackdelta" ), bytes ) );
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpf", "gplt/base1.guppack", "damaged.guppackdelta" ) ) );

            // a base pack that is not accepted: the policy does not know the key it was signed with
            CGupPackTrustPolicy other;
            other.SetRequiredProfile( 1 );
            other.AddTrustAnchor( otherPublicKey, 1 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpf2", other );
            ASSERT_FALSE( vfs.MountArchive( LayeredSettings( "gpf2", "gplt/base1.guppack", "l1.guppackdelta" ) ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "base pack" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A mount of a pack with layers can be unmounted and mounted again, also with the layers of a later version, and the mounts of the other types still work" )
        try
        {
            ASSERT_TRUE( prepared );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpr", policy );
            for ( UInt32 round = 0; round < 3; ++round )
            {
                ASSERT_TRUE( vfs.MountArchive( LayeredSettings( "gpr", "gplt/base1.guppack", round == 1 ? "l1.guppackdelta" : "l1.guppackdelta,l2.guppackdelta" ) ) );
                ASSERT_TRUE( vfs.GetFileSize( "gpr/keep/shared.bin" ) == ( round == 1 ? shared.GetDataSize() : grown.GetDataSize() ) );
                ASSERT_TRUE( vfs.UnmountArchiveByName( "gpr" ) );
                ASSERT_FALSE( vfs.FileExists( "gpr/keep/shared.bin" ) );
            }

            // a pack on its own and a delta pack for inspection mount as they did
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gps", policy );
            ASSERT_TRUE( vfs.MountArchive( "gps", "gplt/base2.guppack", "guppack", "gps", false, false ) );
            ASSERT_TRUE( vfs.GetFileSize( "gps/dyn/added.bin" ) == addedData.GetDataSize() );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gps" ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpi", policy );
            ASSERT_TRUE( vfs.MountArchive( "gpi", "gplt/l1.guppackdelta", "guppackdelta", "gpi", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gpi/dyn/added.bin" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpi" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( dir, true );
}
