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

#include "TestGupPackDeltaMount.h"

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

static bool
HasName( const VFS::CVFS::TStringVector& names, const CORE::CString& name )
{
    for ( size_t i = 0; i < names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** a pack of files, built in one go */
static bool
BuildPack( const CORE::CString& path, const CGupPackBuilderSettings& settings, const GUCEF::vector< CORE::CString >& names, const GUCEF::vector< CORE::CDynamicBuffer >& data, bool emptyDirectory )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < names.size(); ++i )
        if ( !builder.AddEntry( names[ i ], data[ i ].GetConstBufferPtr(), data[ i ].GetDataSize(), CGupPackEntrySettings() ) )
            return false;
    if ( emptyDirectory && !builder.AddDirectory( "emptynew" ) )
        return false;
    return builder.Finish();
}

/*-------------------------------------------------------------------------*/

static CGupPackBuilderSettings
Settings( const UInt8* seed, UInt64 generation, bool sign )
{
    CGupPackBuilderSettings settings;
    settings.SetPackName( "deltamount" );
    settings.SetGeneration( generation );
    settings.SetBlockSizeLog2( 14 );
    UInt8 title[ 16 ];
    for ( int i = 0; i < 16; ++i )
        title[ i ] = (UInt8) ( 70 + i );
    settings.SetTitleId( title );
    settings.GetSecurity().SetSign( sign );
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackDeltaMountTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack delta mount TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackDeltaMount" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool packPluginLoaded = LoadPlugin( "vfspluginGUPPACK" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );

    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "vfspluginGUPPACK_TestApp_Delta" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "GupPackDeltaTempDir", false, false, "gpdtemp" );

    UInt8 seed[ 32 ], otherSeed[ 32 ], publicKey[ 32 ], otherPublicKey[ 32 ];
    for ( int i = 0; i < 32; ++i )
    {
        seed[ i ] = (UInt8) ( 5 + i );
        otherSeed[ i ] = (UInt8) ( 150 - i );
    }
    const bool keysReady = cryptoPluginLoaded && CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );

    // two versions of a pack: a file that changes in the middle, one that is added, one that is deleted, one that stays
    const CORE::CDynamicBuffer shared = MakeRandom( 300000, 1 );
    const CORE::CDynamicBuffer changedOld = MakeRandom( 200000, 2 );
    const CORE::CDynamicBuffer changedNew = MakeRandom( 220000, 3 );
    const CORE::CDynamicBuffer addedData = MakeRandom( 50000, 4 );
    const CORE::CDynamicBuffer goneData = MakeRandom( 40000, 5 );
    GUCEF::vector< CORE::CString > names1, names2;
    GUCEF::vector< CORE::CDynamicBuffer > data1, data2;
    names1.push_back( "keep/shared.bin" ); data1.push_back( shared );
    names1.push_back( "dyn/changed.bin" ); data1.push_back( changedOld );
    names1.push_back( "gone/old.bin" ); data1.push_back( goneData );
    names2.push_back( "keep/shared.bin" ); data2.push_back( shared );
    names2.push_back( "dyn/changed.bin" ); data2.push_back( changedNew );
    names2.push_back( "dyn/added.bin" ); data2.push_back( addedData );

    const CORE::CString base1 = CORE::CombinePath( dir, "base1.guppack" );
    const CORE::CString base2 = CORE::CombinePath( dir, "base2.guppack" );
    const CORE::CString deltaPath = CORE::CombinePath( dir, "one.guppackdelta" );
    CGupPackTrustPolicy generatePolicy;
    generatePolicy.SetRequiredProfile( 1 );
    generatePolicy.AddTrustAnchor( publicKey, 1 );
    CGupPackTrustPolicy mountPolicy = generatePolicy;

    GUCEF_TESTFW_TESTCASE( "Test: The plugin registers the guppackdelta archive type with its file extension" )
        try
        {
            ASSERT_TRUE( packPluginLoaded );
            VFS::CVFS::TAbstractArchiveFactory::TKeySet readerTypes;
            vfs.GetListOfSupportedArchiveTypes( readerTypes );
            ASSERT_TRUE( readerTypes.find( "guppackdelta" ) != readerTypes.end() );
            ASSERT_TRUE( readerTypes.find( "guppack" ) != readerTypes.end() );
            CORE::CString type;
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "something/patch.guppackdelta", type ) );
            ASSERT_TRUE( type == "guppackdelta" );
            ASSERT_TRUE( vfs.TryGetArchiveTypeForFile( "something/data.guppack", type ) );
            ASSERT_TRUE( type == "guppack" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta pack is mounted for inspection: the added and changed files, the deleted ones in their own folder, the header and the instructions as texts" )
        try
        {
            ASSERT_TRUE( keysReady );
            ASSERT_TRUE( BuildPack( base1, Settings( seed, 1, true ), names1, data1, false ) );
            ASSERT_TRUE( BuildPack( base2, Settings( seed, 2, true ), names2, data2, true ) );
            ASSERT_TRUE( Generate( base1, base2, generatePolicy, seed, true, deltaPath ) );

            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpd", mountPolicy );
            ASSERT_TRUE( vfs.MountArchive( "gpd", "gpdtemp/one.guppackdelta", "guppackdelta", "gpd", false, false ) );

            // what the delta adds and changes is listed as files with the size they have in the result
            ASSERT_TRUE( vfs.FileExists( "gpd/dyn/changed.bin" ) );
            ASSERT_TRUE( vfs.FileExists( "gpd/dyn/added.bin" ) );
            ASSERT_FALSE( vfs.FileExists( "gpd/keep/shared.bin" ) );                // unchanged: not in the delta
            ASSERT_TRUE( vfs.GetFileSize( "gpd/dyn/changed.bin" ) == changedNew.GetDataSize() );
            ASSERT_TRUE( vfs.GetFileSize( "gpd/dyn/added.bin" ) == addedData.GetDataSize() );
            ASSERT_TRUE( vfs.DirExists( "gpd/dyn" ) );
            ASSERT_TRUE( vfs.DirExists( "gpd/emptynew" ) );

            VFS::CVFS::TStringVector files;
            vfs.GetFileList( files, "gpd/dyn", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( files.size() == 2 && HasName( files, "changed.bin" ) && HasName( files, "added.bin" ) );

            // the deleted entries are in the documented folder: the files with the size they had, the directories as directories
            ASSERT_TRUE( vfs.FileExists( "gpd/.deleted/gone/old.bin" ) );
            ASSERT_TRUE( vfs.GetFileSize( "gpd/.deleted/gone/old.bin" ) == goneData.GetDataSize() );
            ASSERT_TRUE( vfs.DirExists( "gpd/.deleted/gone" ) );
            files.clear();
            vfs.GetFileList( files, "gpd/.deleted", true, true, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( HasName( files, "/gpd/.deleted/gone/old.bin" ) );
            VFS::CVFS::TStringVector dirs;
            vfs.GetDirList( dirs, "gpd", false, false, CORE::CString::EmptyStringSet );
            ASSERT_TRUE( HasName( dirs, ".deleted/" ) && HasName( dirs, ".guppackdelta/" ) && HasName( dirs, "dyn/" ) && HasName( dirs, "emptynew/" ) );

            // the texts: the header with the binding and the instructions with their sizes and blocks
            CORE::CDynamicBuffer info, entries;
            ASSERT_TRUE( ReadAll( vfs, "gpd/.guppackdelta/info.txt", info ) );
            ASSERT_TRUE( ReadAll( vfs, "gpd/.guppackdelta/entries.txt", entries ) );
            const CORE::CString infoText( static_cast< const char* >( info.GetConstBufferPtr() ), info.GetDataSize() );
            const CORE::CString entriesText( static_cast< const char* >( entries.GetConstBufferPtr() ), entries.GetDataSize() );
            ASSERT_TRUE( infoText.HasSubstr( "base generation: 1, identified by signed root" ) >= 0 );
            ASSERT_TRUE( infoText.HasSubstr( "result generation: 2" ) >= 0 );
            ASSERT_TRUE( infoText.HasSubstr( "signed: yes, verified: yes" ) >= 0 );
            ASSERT_TRUE( entriesText.HasSubstr( "add\tfile\tdyn/added.bin\t0\t50000\t" ) >= 0 );
            ASSERT_TRUE( entriesText.HasSubstr( "change\tfile\tdyn/changed.bin\t200000\t220000\t" ) >= 0 );
            ASSERT_TRUE( entriesText.HasSubstr( "delete\tfile\tgone/old.bin\t40000\t0\t0\t0" ) >= 0 );
            ASSERT_TRUE( vfs.GetFileSize( "gpd/.guppackdelta/entries.txt" ) == entries.GetDataSize() );

            // nothing can be written
            ASSERT_FALSE( vfs.DeleteFile( "gpd/dyn/added.bin", false ) );
            ASSERT_FALSE( vfs.MountArchive( "gpdw", "gpdtemp/one.guppackdelta", "guppackdelta", "gpdw", true, false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file that the delta carries whole reads as it is, one that refers to the base is refused with a reason until the base is supplied" )
        try
        {
            ASSERT_TRUE( vfs.FileExists( "gpd/dyn/added.bin" ) );

            // the added file has all its blocks in the delta; the changed file shares none with its base (random content) and is whole too
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadAll( vfs, "gpd/dyn/added.bin", content ) );
            ASSERT_TRUE( content == addedData );
            ASSERT_TRUE( ReadAll( vfs, "gpd/dyn/changed.bin", content ) );
            ASSERT_TRUE( content == changedNew );

            // a file that shares blocks with the base: a delta of a file that is changed at its end
            GUCEF::vector< CORE::CString > n1, n2;
            GUCEF::vector< CORE::CDynamicBuffer > d1, d2;
            n1.push_back( "grow.bin" ); d1.push_back( shared );
            CORE::CDynamicBuffer grown = shared;
            const CORE::CDynamicBuffer tail = MakeRandom( 40000, 9 );
            grown.Append( tail.GetConstBufferPtr(), tail.GetDataSize() );
            n2.push_back( "grow.bin" ); d2.push_back( grown );
            const CORE::CString growBase = CORE::CombinePath( dir, "grow1.guppack" );
            const CORE::CString growResult = CORE::CombinePath( dir, "grow2.guppack" );
            const CORE::CString growDelta = CORE::CombinePath( dir, "grow.guppackdelta" );
            ASSERT_TRUE( BuildPack( growBase, Settings( seed, 1, true ), n1, d1, false ) );
            ASSERT_TRUE( BuildPack( growResult, Settings( seed, 2, true ), n2, d2, false ) );
            ASSERT_TRUE( Generate( growBase, growResult, generatePolicy, seed, true, growDelta ) );

            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpg", mountPolicy );
            ASSERT_TRUE( vfs.MountArchive( "gpg", "gpdtemp/grow.guppackdelta", "guppackdelta", "gpg", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gpg/grow.bin" ) );
            ASSERT_TRUE( vfs.GetFileSize( "gpg/grow.bin" ) == grown.GetDataSize() );
            ASSERT_TRUE( vfs.GetFile( "gpg/grow.bin", "rb", false ).IsNULL() );                    // refused: the base is not supplied
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpg" ) );

            // with the base supplied the content is put together from the blocks of both
            VFS::CArchiveSettings settings;
            settings.SetArchiveName( "gpgb" );
            settings.SetArchivePath( "gpdtemp/grow.guppackdelta" );
            settings.SetArchiveType( "guppackdelta" );
            settings.SetMountPath( "gpgb" );
            settings.GetArchiveSpecificSettings().Set( "guppackdelta.base", CORE::CVariant( growBase ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpgb", mountPolicy );
            ASSERT_TRUE( vfs.MountArchive( settings ) );
            ASSERT_TRUE( ReadAll( vfs, "gpgb/grow.bin", content ) );
            ASSERT_TRUE( content == grown );
            VFS::TBasicVfsResourcePtr file = vfs.GetFile( "gpgb/grow.bin", "rb", false );
            ASSERT_FALSE( file.IsNULL() );
            CORE::IOAccessPtr access = file->GetAccess();
            CORE::CDynamicBuffer part( 5000, true );
            part.SetDataSize( 5000 );
            ASSERT_TRUE( 0 == access->Setpos( 290000 ) );
            ASSERT_TRUE( 5000 == access->Read( part.GetBufferPtr(), 1, 5000 ) );         // across the end of the shared part and the start of the tail
            ASSERT_TRUE( 0 == memcmp( part.GetConstBufferPtr(), static_cast< const UInt8* >( grown.GetConstBufferPtr() ) + 290000, 5000 ) );
            file = VFS::TBasicVfsResourcePtr();
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpgb" ) );

            // a base that is not the one the delta applies to refuses the mount, with the reason
            VFS::CArchiveSettings wrong;
            wrong.SetArchiveName( "gpgw" );
            wrong.SetArchivePath( "gpdtemp/grow.guppackdelta" );
            wrong.SetArchiveType( "guppackdelta" );
            wrong.SetMountPath( "gpgw" );
            wrong.GetArchiveSpecificSettings().Set( "guppackdelta.base", CORE::CVariant( growResult ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpgw", mountPolicy );
            ASSERT_FALSE( vfs.MountArchive( wrong ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "not the one the delta pack applies to" ) >= 0 );
            VFS::CArchiveSettings other;
            other.SetArchiveName( "gpgo" );
            other.SetArchivePath( "gpdtemp/grow.guppackdelta" );
            other.SetArchiveType( "guppackdelta" );
            other.SetMountPath( "gpgo" );
            other.GetArchiveSpecificSettings().Set( "guppackdelta.base", CORE::CVariant( base1 ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpgo", mountPolicy );
            ASSERT_FALSE( vfs.MountArchive( other ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "not the one the delta pack applies to" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The deleted files and the attribute changes have no content, and what is not in the delta does not exist" )
        try
        {
            ASSERT_TRUE( vfs.FileExists( "gpd/dyn/added.bin" ) );
            ASSERT_TRUE( vfs.GetFile( "gpd/.deleted/gone/old.bin", "rb", false ).IsNULL() );
            ASSERT_TRUE( vfs.GetFile( "gpd/nothing.bin", "rb", false ).IsNULL() );
            ASSERT_TRUE( vfs.GetFile( "gpd/dyn/added.bin", "wb", false ).IsNULL() );
            ASSERT_FALSE( vfs.DirExists( "gpd/nothing" ) );
            ASSERT_FALSE( vfs.FileExists( "gpd/dyn" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta pack that is not trusted, damaged or of an unknown format is not mounted, and the reason is given" )
        try
        {
            // no policy: a signed delta cannot be checked
            ASSERT_FALSE( vfs.MountArchive( "gpn", "gpdtemp/one.guppackdelta", "guppackdelta", "gpn", false, false ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "no trust anchor" ) >= 0 );

            // a policy for another key
            CGupPackTrustPolicy other;
            other.SetRequiredProfile( 1 );
            other.AddTrustAnchor( otherPublicKey, 1 );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpo", other );
            ASSERT_FALSE( vfs.MountArchive( "gpo", "gpdtemp/one.guppackdelta", "guppackdelta", "gpo", false, false ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "No signature of the delta pack verifies" ) >= 0 );

            // damaged: a byte in a signed section
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ReadFileBytes( deltaPath, bytes ) );
            static_cast< UInt8* >( bytes.GetBufferPtr() )[ bytes.GetDataSize() / 2 ] ^= 0x10;
            const CORE::CString damagedPath = CORE::CombinePath( dir, "damaged.guppackdelta" );
            ASSERT_TRUE( WriteFileBytes( damagedPath, bytes ) );
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpdm", mountPolicy );
            const bool mounted = vfs.MountArchive( "gpdm", "gpdtemp/damaged.guppackdelta", "guppackdelta", "gpdm", false, false );
            if ( mounted )
            {
                // the damage was in the carried blocks, which are checked when they are read
                CORE::CDynamicBuffer content;
                const bool a = ReadAll( vfs, "gpdm/dyn/added.bin", content ) && content == addedData;
                const bool c = ReadAll( vfs, "gpdm/dyn/changed.bin", content ) && content == changedNew;
                ASSERT_FALSE( a && c );
                ASSERT_TRUE( vfs.UnmountArchiveByName( "gpdm" ) );
            }
            else
                ASSERT_FALSE( vfs.GetLastMountFailureReason().IsNULLOrEmpty() );

            // not a delta pack at all, and a pack where a delta pack is named
            CORE::CDynamicBuffer text;
            text.Append( "this is not a delta pack at all, it is much too small", 53 );
            text.Append( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), 200 );
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( dir, "text.guppackdelta" ), text ) );
            ASSERT_FALSE( vfs.MountArchive( "gptext", "gpdtemp/text.guppackdelta", "guppackdelta", "gptext", false, false ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "not a delta pack" ) >= 0 );
            ASSERT_FALSE( vfs.MountArchive( "gpwrongtype", "gpdtemp/base1.guppack", "guppackdelta", "gpwrongtype", false, false ) );
            ASSERT_FALSE( vfs.MountArchive( "gpwrongtype2", "gpdtemp/one.guppackdelta", "guppack", "gpwrongtype2", false, false ) );

            // an unsigned delta needs no policy
            const CORE::CString unsignedPath = CORE::CombinePath( dir, "unsigned.guppackdelta" );
            ASSERT_TRUE( Generate( base1, base2, generatePolicy, seed, false, unsignedPath ) );
            ASSERT_TRUE( vfs.MountArchive( "gpu", "gpdtemp/unsigned.guppackdelta", "guppackdelta", "gpu", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gpu/dyn/added.bin" ) );
            CORE::CDynamicBuffer unsignedInfo;
            ASSERT_TRUE( ReadAll( vfs, "gpu/.guppackdelta/info.txt", unsignedInfo ) );
            ASSERT_TRUE( CORE::CString( static_cast< const char* >( unsignedInfo.GetConstBufferPtr() ), unsignedInfo.GetDataSize() ).HasSubstr( "signed: no" ) >= 0 );

            // and a policy that wants a signature refuses it
            CGupPackPolicyRegistry::Instance().SetPolicy( "/gpus", mountPolicy );
            ASSERT_FALSE( vfs.MountArchive( "gpus", "gpdtemp/unsigned.guppackdelta", "guppackdelta", "gpus", false, false ) );
            ASSERT_TRUE( vfs.GetLastMountFailureReason().HasSubstr( "signed" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta pack inside an archive is mounted from the resource" )
        try
        {
            // an unsigned delta pack stored in a pack as an entry of its own, which is then mounted as an archive from the resource
            CORE::CDynamicBuffer deltaBytes;
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "unsigned.guppackdelta" ), deltaBytes ) );
            const CORE::CString outerPath = CORE::CombinePath( dir, "outer.guppack" );
            {
                CORE::CFileAccess output( outerPath, "wb" );
                CGupPackBuilder builder( output, CGupPackBuilderSettings() );
                CGupPackEntrySettings archive;
                archive.SetIsArchive( true );
                archive.SetArchiveType( "guppackdelta" );
                ASSERT_TRUE( builder.AddEntry( "patches/one.guppackdelta", deltaBytes.GetConstBufferPtr(), deltaBytes.GetDataSize(), archive ) );
                ASSERT_TRUE( builder.Finish() );
            }
            ASSERT_TRUE( vfs.MountArchive( "gpouter", "gpdtemp/outer.guppack", "guppack", "gpouter", false, false ) );
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( "gpouter/patches/one.guppackdelta", "rb", false );
            ASSERT_FALSE( resource.IsNULL() );
            ASSERT_TRUE( vfs.MountArchive( "gpinner", resource, "guppackdelta", "gpinner", false ) );
            resource = VFS::TBasicVfsResourcePtr();
            ASSERT_TRUE( vfs.FileExists( "gpinner/dyn/changed.bin" ) );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( ReadAll( vfs, "gpinner/dyn/added.bin", content ) );
            ASSERT_TRUE( content == addedData );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpinner" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpouter" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The same delta can be mounted again after it was unmounted, and the unmount leaves nothing behind" )
        try
        {
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpd" ) );
            ASSERT_FALSE( vfs.FileExists( "gpd/dyn/added.bin" ) );
            ASSERT_TRUE( vfs.MountArchive( "gpd", "gpdtemp/one.guppackdelta", "guppackdelta", "gpd", false, false ) );
            ASSERT_TRUE( vfs.FileExists( "gpd/dyn/added.bin" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpd" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpu" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CGupPackWorkers::Deinstance();
    CORE::DeleteDir( dir, true );
}
