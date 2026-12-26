/*
 *  gucefGUPPACK_TestApp: tests of the guppack library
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

#ifndef GUCEF_CORE_CMFILEACCESS_H
#include "CMFileAccess.h"
#define GUCEF_CORE_CMFILEACCESS_H
#endif /* GUCEF_CORE_CMFILEACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#include "gucefGUPPACK_CGupPackChunker.h"
#define GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCHUNKER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#include "gucefGUPPACK_CGupPackDeltaGenerator.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#include "gucefGUPPACK_CGupPackNativeRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#include "gucefGUPPACK_CGupPackSingleFileSink.h"
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPackDelta.h"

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
MakeText( UInt32 size, UInt32 salt )
{
    CORE::CDynamicBuffer buffer;
    UInt32 line = 0;
    while ( buffer.GetDataSize() < size )
    {
        const CORE::CString text = "line " + CORE::UInt32ToString( line ) + " of the delta test text, salt " + CORE::UInt32ToString( salt ) + "\n";
        buffer.Append( text.C_String(), text.Length() );
        ++line;
    }
    buffer.SetDataSize( size );
    return buffer;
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

/** the bytes of the content with others inserted at a place, or removed from it */
static CORE::CDynamicBuffer
Splice( const CORE::CDynamicBuffer& content, UInt32 at, const CORE::CDynamicBuffer& insert, UInt32 remove )
{
    CORE::CDynamicBuffer result( content.GetDataSize() + insert.GetDataSize(), true );
    const UInt8* bytes = static_cast< const UInt8* >( content.GetConstBufferPtr() );
    result.Append( bytes, at );
    if ( insert.GetDataSize() > 0 )
        result.Append( insert.GetConstBufferPtr(), insert.GetDataSize() );
    result.Append( bytes + at + remove, content.GetDataSize() - at - remove );
    return result;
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
    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return bytes.GetDataSize() == file.Write( bytes.GetConstBufferPtr(), 1, bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
HexText( const UInt8* bytes, UInt32 count )
{
    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < count; ++i )
    {
        text += CORE::CString( digits + ( bytes[ i ] >> 4 ), 1 );
        text += CORE::CString( digits + ( bytes[ i ] & 15 ), 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

static UInt32 GetU32( const CORE::CDynamicBuffer& b, UInt32 at ) { const UInt8* p = static_cast< const UInt8* >( b.GetConstBufferPtr() ) + at; return (UInt32) p[0] | ( (UInt32) p[1] << 8 ) | ( (UInt32) p[2] << 16 ) | ( (UInt32) p[3] << 24 ); }

/*-------------------------------------------------------------------------*/

/** the keys of the tests: fixed values, they protect nothing */
struct SDeltaTestKeys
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
    UInt8 packId[ 16 ];
    bool ready;

    SDeltaTestKeys( void ) : ready( false )
    {
        for ( int i = 0; i < 32; ++i )
        {
            seed[ i ] = (UInt8) ( 31 + i );
            otherSeed[ i ] = (UInt8) ( 97 + 3 * i );
            contentKey[ i ] = (UInt8) ( 180 - i );
            otherContentKey[ i ] = (UInt8) ( 15 + 7 * i );
        }
        for ( int i = 0; i < 16; ++i )
        {
            keyId[ i ] = (UInt8) ( 3 + i );
            domainId[ i ] = (UInt8) ( 60 + i );
            titleId[ i ] = (UInt8) ( 110 + i );
            packId[ i ] = (UInt8) ( 200 + i );
        }
        ready = CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );
    }
};

/*-------------------------------------------------------------------------*/

struct SDeltaFile
{
    CORE::CString path;
    CORE::CDynamicBuffer data;
    EGupPackCompressionScope scope;
    UInt64 modified;
};

typedef GUCEF::vector< SDeltaFile > TDeltaFiles;
typedef GUCEF::vector< CORE::CString > TDeltaNames;

static void
AddFile( TDeltaFiles& files, const CORE::CString& path, const CORE::CDynamicBuffer& data, EGupPackCompressionScope scope = GUPPACK_SCOPE_NONE, UInt64 modified = 0 )
{
    SDeltaFile file;
    file.path = path;
    file.data = data;
    file.scope = scope;
    file.modified = modified;
    files.push_back( file );
}

/*-------------------------------------------------------------------------*/

/** the settings of a pack of a profile: 0 open, 1 signed, 2 and encrypted blocks, 3 and protected sections */
static CGupPackBuilderSettings
PackSettings( const SDeltaTestKeys& keys, UInt32 profile, UInt64 generation, bool contentDefined, UInt32 blockSizeLog2 )
{
    CGupPackBuilderSettings settings;
    settings.SetPackName( "deltatest" );
    settings.SetPackId( keys.packId );
    settings.SetTitleId( keys.titleId );
    settings.SetGeneration( generation );
    settings.SetBlockSizeLog2( blockSizeLog2 );
    if ( contentDefined )
        settings.SetChunkingMode( GUPPACK_CHUNKING_CONTENT_DEFINED );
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
    settings.GetSecurity().SetListable( profile >= 3 );
    return settings;
}

/*-------------------------------------------------------------------------*/

static bool
BuildPackFiles( const CORE::CString& path, const CGupPackBuilderSettings& settings, const TDeltaFiles& files, const TDeltaNames& emptyDirs )
{
    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    CGupPackBuilder builder( output, settings );
    for ( size_t i = 0; i < files.size(); ++i )
    {
        CGupPackEntrySettings entry;
        entry.SetScope( files[ i ].scope );
        entry.SetModificationTimeMs( files[ i ].modified );
        if ( !builder.AddEntry( files[ i ].path, files[ i ].data.GetConstBufferPtr(), files[ i ].data.GetDataSize(), entry ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BuildPackFiles: " + builder.GetError() + builder.GetRefusal() );
            return false;
        }
    }
    for ( size_t i = 0; i < emptyDirs.size(); ++i )
        if ( !builder.AddDirectory( emptyDirs[ i ] ) )
            return false;
    return builder.Finish();
}

/*-------------------------------------------------------------------------*/

static bool
WriteDirectory( const CORE::CString& root, const TDeltaFiles& files, const TDeltaNames& emptyDirs )
{
    CORE::DeleteDir( root, true );
    CORE::CreateDirs( root );
    for ( size_t i = 0; i < files.size(); ++i )
        if ( !WriteFileBytes( CORE::CombinePath( root, files[ i ].path ), files[ i ].data ) )
            return false;
    for ( size_t i = 0; i < emptyDirs.size(); ++i )
        CORE::CreateDirs( CORE::CombinePath( root, emptyDirs[ i ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

static TGupPackReaderPtr
OpenPack( const CORE::CString& path, const CGupPackTrustPolicy* policy )
{
    CORE::IOAccessPtr file = CGupPackNativeFileAccess::Make()->OpenForRead( path );
    if ( file.IsNULL() )
        return TGupPackReaderPtr();
    TGupPackReaderPtr reader( GUCEF_NEW CGupPackReader() );
    if ( !reader->Load( file, SGupPackLimits(), policy ) )
        return TGupPackReaderPtr();
    return reader;
}

/*-------------------------------------------------------------------------*/

struct SDeltaGenerated
{
    CGupPackDeltaStatistics stats;
    CORE::CString error;
    bool ok;
};

static SDeltaGenerated
Generate( IGupPackRootSource& base, IGupPackRootSource& result, const CGupPackDeltaSettings& settings, const CORE::CString& path )
{
    SDeltaGenerated generated;
    CGupPackSingleFileSink sink( path );
    CGupPackDeltaGenerator generator;
    generated.ok = generator.Generate( base, result, settings, sink, generated.stats );
    generated.error = generator.GetErrorMessage();
    if ( !generated.ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Generate: " << generated.error );
    return generated;
}

/*-------------------------------------------------------------------------*/

static CGupPackDeltaSettings
DeltaSettings( const SDeltaTestKeys& keys, bool sign, bool protect )
{
    CGupPackDeltaSettings settings;
    settings.GetBuilder().SetPackId( keys.packId );
    settings.GetBuilder().SetTitleId( keys.titleId );
    settings.GetBuilder().GetSecurity().SetSign( sign );
    settings.GetBuilder().GetSecurity().SetSigningSeed( keys.seed );
    settings.GetBuilder().GetSecurity().SetChannel( 1 );
    settings.GetBuilder().GetSecurity().SetKeyId( keys.keyId );
    settings.GetBuilder().GetSecurity().SetContentDomainId( keys.domainId );
    settings.GetBuilder().GetSecurity().SetContentKey( keys.contentKey );
    settings.GetBuilder().GetSecurity().SetProtectSections( protect );
    return settings;
}

/*-------------------------------------------------------------------------*/

static CGupPackTrustPolicy
Policy( const SDeltaTestKeys& keys, IGupPackKeyProvider* provider, UInt32 profile )
{
    CGupPackTrustPolicy policy;
    policy.SetRequiredProfile( profile );
    if ( profile >= 1 )
        policy.AddTrustAnchor( keys.publicKey, 1 );
    policy.SetKeyProvider( provider );
    return policy;
}

/*-------------------------------------------------------------------------*/

/** the number of instructions with an operation and a kind */
static UInt32
Count( const CGupPackDeltaReader& reader, CGupPackDeltaFormat::EOperation operation, bool directory )
{
    UInt32 count = 0;
    for ( UInt32 i = 0; i < reader.GetEntryCount(); ++i )
        if ( reader.GetEntry( i ).GetOperation() == operation && reader.GetEntry( i ).GetDirectory() == directory )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static bool
HasEntry( const CGupPackDeltaReader& reader, const CORE::CString& name, CGupPackDeltaFormat::EOperation operation )
{
    UInt32 index = 0;
    return reader.FindEntry( name, index ) && reader.GetEntry( index ).GetOperation() == operation;
}

/*-------------------------------------------------------------------------*/

/** the content that the delta describes for a file of its result: the blocks, from the base pack and from the delta, put together and decoded */
static bool
ResolveContent( CGupPackDeltaReader& delta, const CGupPackDeltaEntry& entry, TGupPackReaderPtr base, CORE::CDynamicBuffer& content )
{
    content.Clear( true );
    CGupPackDecoder decoder;
    for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
    {
        const SGupPackDeltaBlockRef& ref = delta.GetBlockRef( entry.GetFirstBlockRef() + b );
        if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
        {
            // a carried block is stored raw or compressed with a codec of the delta; the tests that use this carry raw ones
            const SGupPackDeltaNewBlock& block = delta.GetNewBlock( ref.index );
            if ( block.cipherIdx != CGupPackFormat::NoIndex16 || block.codecIdx != CGupPackFormat::NoIndex16 )
                return false;
            CORE::CDynamicBuffer stored( true );
            if ( !delta.ReadNewBlock( ref.index, stored ) )
                return false;
            content.Append( stored.GetConstBufferPtr(), stored.GetDataSize() );
        }
        else
        {
            if ( base.IsNULL() || ref.index == CGupPackDeltaFormat::NoBlock )
                return false;
            CGupPackReader::TBufferPtr plain = base->GetBlock( ref.index );
            if ( plain.IsNULL() )
                return false;
            content.Append( plain->GetConstBufferPtr(), plain->GetDataSize() );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackDeltaTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack delta TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackDelta" );

    const bool zlibPluginLoaded = LoadPlugin( "codecspluginZLIB" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );
    SDeltaTestKeys keys;
    CGupPackStaticKeyProvider provider;
    provider.AddKey( keys.keyId, keys.domainId, 1, keys.contentKey );
    CGupPackStaticKeyProvider wrongProvider;
    wrongProvider.AddKey( keys.keyId, keys.domainId, 1, keys.otherContentKey );
    CGupPackStaticKeyProvider emptyProvider;

    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefGUPPACK_Delta" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );

    // ------------------------------------------------------------------------------------------------
    // content defined chunking
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The chunker cuts at the same places however the bytes are delivered, within its sizes, and has the published gear table" )
        try
        {
            CGupPackChunker chunker( 2048, 8192, 32768 );
            ASSERT_TRUE( chunker.IsValid() );
            ASSERT_FALSE( CGupPackChunker( 2048, 8192, 8192 ).IsValid() );
            ASSERT_FALSE( CGupPackChunker( 10, 8192, 32768 ).IsValid() );
            ASSERT_FALSE( CGupPackChunker( 2048, 8192, 8 * 1024 * 1024 ).IsValid() );

            // the gear table of the specification: SplitMix64 from the seed GUPPAK01
            UInt64 state = 0x47555050414B3031ull;
            for ( UInt32 i = 0; i < 4; ++i )
            {
                state += 0x9E3779B97F4A7C15ull;
                UInt64 z = state;
                z = ( z ^ ( z >> 30 ) ) * 0xBF58476D1CE4E5B9ull;
                z = ( z ^ ( z >> 27 ) ) * 0x94D049BB133111EBull;
                ASSERT_TRUE( chunker.GetGear( i ) == ( z ^ ( z >> 31 ) ) );
            }

            const CORE::CDynamicBuffer data = MakeRandom( 1000000, 5 );
            const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );

            // all in one piece, then the way a reader that holds the maximum at a time sees it
            GUCEF::vector< UInt32 > whole;
            UInt32 pos = 0;
            while ( pos < data.GetDataSize() )
            {
                const UInt32 cut = chunker.NextCut( bytes + pos, data.GetDataSize() - pos );
                ASSERT_TRUE( cut > 0 && cut <= 32768 );
                ASSERT_TRUE( cut >= 2048 || pos + cut == data.GetDataSize() );
                whole.push_back( cut );
                pos += cut;
            }
            GUCEF::vector< UInt32 > windowed;
            pos = 0;
            while ( pos < data.GetDataSize() )
            {
                const UInt32 available = data.GetDataSize() - pos > 32768 ? 32768 : data.GetDataSize() - pos;
                const UInt32 cut = chunker.NextCut( bytes + pos, available );
                windowed.push_back( cut );
                pos += cut;
            }
            ASSERT_TRUE( whole.size() == windowed.size() );
            for ( size_t i = 0; i < whole.size(); ++i )
                ASSERT_TRUE( whole[ i ] == windowed[ i ] );

            // the vector of the specification: the first chunks of the first million bytes of the stream of the test generator
            CORE::CString vectorText;
            for ( size_t i = 0; i < 6; ++i )
                vectorText += CORE::UInt32ToString( whole[ i ] ) + " ";
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "chunk vector: " << vectorText << "of " << (UInt32) whole.size() );
            ASSERT_TRUE( whole.size() == 108 );
            ASSERT_TRUE( vectorText == "10411 4315 2197 10600 8518 9574 " );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An insertion in the middle moves few chunks with content defined chunking and all later ones with fixed blocks" )
        try
        {
            const CORE::CDynamicBuffer a = MakeRandom( 800000, 9 );
            const CORE::CDynamicBuffer b = Splice( a, 300000, MakeRandom( 100, 10 ), 0 );
            CGupPackChunker chunker( 4096, 16384, 65536 );

            // the chunks of both as sets of digests
            GUCEF::set< CORE::CString > chunksOfA;
            UInt32 total = 0;
            for ( UInt32 pos = 0; pos < a.GetDataSize(); )
            {
                const UInt32 cut = chunker.NextCut( static_cast< const UInt8* >( a.GetConstBufferPtr() ) + pos, a.GetDataSize() - pos );
                UInt8 digest[ 32 ];
                CORE::CSha256::Hash( static_cast< const UInt8* >( a.GetConstBufferPtr() ) + pos, cut, digest );
                chunksOfA.insert( CORE::CString( reinterpret_cast< const char* >( digest ), 32 ) );
                pos += cut;
            }
            UInt32 changed = 0;
            for ( UInt32 pos = 0; pos < b.GetDataSize(); )
            {
                const UInt32 cut = chunker.NextCut( static_cast< const UInt8* >( b.GetConstBufferPtr() ) + pos, b.GetDataSize() - pos );
                UInt8 digest[ 32 ];
                CORE::CSha256::Hash( static_cast< const UInt8* >( b.GetConstBufferPtr() ) + pos, cut, digest );
                if ( chunksOfA.find( CORE::CString( reinterpret_cast< const char* >( digest ), 32 ) ) == chunksOfA.end() )
                    ++changed;
                ++total;
                pos += cut;
            }
            ASSERT_TRUE( total > 30 );
            ASSERT_TRUE( changed >= 1 && changed <= 3 );

            // fixed blocks of the same size: everything after the insertion differs
            GUCEF::set< CORE::CString > fixedOfA;
            for ( UInt32 pos = 0; pos < a.GetDataSize(); pos += 16384 )
            {
                const UInt32 size = a.GetDataSize() - pos > 16384 ? 16384 : a.GetDataSize() - pos;
                UInt8 digest[ 32 ];
                CORE::CSha256::Hash( static_cast< const UInt8* >( a.GetConstBufferPtr() ) + pos, size, digest );
                fixedOfA.insert( CORE::CString( reinterpret_cast< const char* >( digest ), 32 ) );
            }
            UInt32 fixedChanged = 0, fixedTotal = 0;
            for ( UInt32 pos = 0; pos < b.GetDataSize(); pos += 16384 )
            {
                const UInt32 size = b.GetDataSize() - pos > 16384 ? 16384 : b.GetDataSize() - pos;
                UInt8 digest[ 32 ];
                CORE::CSha256::Hash( static_cast< const UInt8* >( b.GetConstBufferPtr() ) + pos, size, digest );
                if ( fixedOfA.find( CORE::CString( reinterpret_cast< const char* >( digest ), 32 ) ) == fixedOfA.end() )
                    ++fixedChanged;
                ++fixedTotal;
            }
            ASSERT_TRUE( fixedChanged > fixedTotal / 2 );
            ASSERT_TRUE( fixedChanged > changed * 5 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack built with content defined chunking reads back, says so in its manifest and has blocks of variable sizes within the limits" )
        try
        {
            ASSERT_TRUE( zlibPluginLoaded );
            TDeltaFiles files;
            AddFile( files, "data/random.bin", MakeRandom( 700000, 21 ) );
            AddFile( files, "data/text.txt", MakeText( 300000, 22 ), GUPPACK_SCOPE_BLOCK );
            AddFile( files, "data/stream.txt", MakeText( 100000, 23 ), GUPPACK_SCOPE_STREAM );
            AddFile( files, "data/tiny.txt", MakeText( 10, 24 ) );
            AddFile( files, "data/empty.bin", CORE::CDynamicBuffer() );
            const CORE::CString path = CORE::CombinePath( dir, "cdc.guppack" );
            CGupPackBuilderSettings settings = PackSettings( keys, 0, 1, true, 14 );
            settings.SetUseSolidBlocks( true );
            ASSERT_TRUE( BuildPackFiles( path, settings, files, TDeltaNames() ) );

            TGupPackReaderPtr reader = OpenPack( path, GUCEF_NULL );
            ASSERT_FALSE( reader.IsNULL() );
            const CGupPackIndex& index = reader->GetIndex();
            ASSERT_TRUE( index.HasVariableBlocks() );
            ASSERT_TRUE( index.HasIncompat( CGupPackFormat::IncompatVariableBlocks ) );
            ASSERT_TRUE( index.GetCdcMinSize() == 4096 && index.GetCdcMaxSize() == 65536 );
            for ( size_t i = 0; i < files.size(); ++i )
            {
                UInt32 entryIndex = 0;
                ASSERT_TRUE( index.FindEntry( files[ i ].path, entryIndex ) );
                CGupPackEntryIOAccess stream( reader, entryIndex );
                CORE::CDynamicBuffer got( true );
                got.SetBufferSize( files[ i ].data.GetDataSize() + 1 );
                const UInt32 n = stream.Read( got.GetBufferPtr(), 1, files[ i ].data.GetDataSize() + 1 );
                got.SetDataSize( n );
                ASSERT_TRUE( got == files[ i ].data );
            }

            // the blocks of the random entry vary in size, and none is outside of the limits
            UInt32 entryIndex = 0;
            ASSERT_TRUE( index.FindEntry( "data/random.bin", entryIndex ) );
            const SGupPackEntry& entry = index.GetEntry( entryIndex );
            UInt32 smallest = 0xFFFFFFFFu, largest = 0;
            for ( UInt32 b = 0; b < entry.blockCount; ++b )
            {
                const UInt32 size = index.GetBlock( entry.firstBlock + b ).plainSize;
                if ( b + 1 < entry.blockCount )
                {
                    ASSERT_TRUE( size >= 4096 && size <= 65536 );
                    if ( size < smallest ) smallest = size;
                }
                if ( size > largest ) largest = size;
            }
            ASSERT_TRUE( entry.blockCount > 10 );
            ASSERT_TRUE( smallest != largest );

            // the same input gives the same bytes
            const CORE::CString again = CORE::CombinePath( dir, "cdc2.guppack" );
            ASSERT_TRUE( BuildPackFiles( again, settings, files, TDeltaNames() ) );
            CORE::CDynamicBuffer first, second;
            ASSERT_TRUE( ReadFileBytes( path, first ) && ReadFileBytes( again, second ) );
            ASSERT_TRUE( first == second );

            // sizes that do not fit are refused
            CGupPackBuilderSettings bad = PackSettings( keys, 0, 1, true, 14 );
            bad.SetCdcMinSize( 70000 );
            CORE::CFileAccess output( CORE::CombinePath( dir, "badcdc.guppack" ), "wb" );
            CGupPackBuilder badBuilder( output, bad );
            ASSERT_FALSE( badBuilder.AddEntry( "a.txt", "abc", 3, CGupPackEntrySettings() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the delta between two packs
    // ------------------------------------------------------------------------------------------------

    // the two versions of the content: every kind of change is in it
    const CORE::CDynamicBuffer big = MakeRandom( 1200000, 31 );
    const CORE::CDynamicBuffer mid = MakeRandom( 500000, 32 );
    TDeltaFiles v1, v2;
    AddFile( v1, "a/readme.txt", MakeText( 5000, 33 ), GUPPACK_SCOPE_NONE, 1000000 );
    AddFile( v1, "a/big.bin", big );
    AddFile( v1, "a/mid.bin", mid );
    AddFile( v1, "b/keep.dat", MakeRandom( 70000, 34 ), GUPPACK_SCOPE_NONE, 2000000 );
    AddFile( v1, "b/gone.dat", MakeRandom( 90000, 35 ) );
    AddFile( v1, "gonedir/x.dat", MakeRandom( 20000, 36 ) );
    AddFile( v1, "stamp.txt", MakeText( 3000, 37 ), GUPPACK_SCOPE_NONE, 3000000 );
    AddFile( v2, "a/readme.txt", Splice( MakeText( 5000, 33 ), 5000, MakeText( 300, 38 ), 0 ), GUPPACK_SCOPE_NONE, 1000000 );
    AddFile( v2, "a/big.bin", big );
    AddFile( v2, "a/mid.bin", Splice( mid, 200000, MakeRandom( 100, 39 ), 0 ) );
    AddFile( v2, "b/keep.dat", MakeRandom( 70000, 34 ), GUPPACK_SCOPE_NONE, 2000000 );
    AddFile( v2, "c/new.bin", MakeRandom( 200000, 40 ) );
    AddFile( v2, "stamp.txt", MakeText( 3000, 37 ), GUPPACK_SCOPE_NONE, 3999999 );
    TDeltaNames emptyV1, emptyV2;
    emptyV1.push_back( "oldempty" );
    emptyV2.push_back( "newempty" );

    const CORE::CString fixed1 = CORE::CombinePath( dir, "fixed1.guppack" );
    const CORE::CString fixed2 = CORE::CombinePath( dir, "fixed2.guppack" );
    const CORE::CString cdc1 = CORE::CombinePath( dir, "cdc_v1.guppack" );
    const CORE::CString cdc2 = CORE::CombinePath( dir, "cdc_v2.guppack" );
    CGupPackDeltaStatistics fixedStats, cdcStats;
    CGupPackTrustPolicy policy1 = Policy( keys, &provider, 1 );

    GUCEF_TESTFW_TESTCASE( "Test: A delta between two signed packs of fixed blocks has an instruction for every kind of change and reuses the blocks that are the same" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded && keys.ready );
            ASSERT_TRUE( BuildPackFiles( fixed1, PackSettings( keys, 1, 1, false, 14 ), v1, emptyV1 ) );
            ASSERT_TRUE( BuildPackFiles( fixed2, PackSettings( keys, 1, 2, false, 14 ), v2, emptyV2 ) );
            TGupPackReaderPtr base = OpenPack( fixed1, &policy1 );
            TGupPackReaderPtr result = OpenPack( fixed2, &policy1 );
            ASSERT_FALSE( base.IsNULL() || result.IsNULL() );

            CGupPackPackRootSource baseRoot( base, "fixed base" );
            CGupPackPackRootSource resultRoot( result, "fixed result" );
            const CORE::CString deltaPath = CORE::CombinePath( dir, "fixed.guppackdelta" );
            const SDeltaGenerated generated = Generate( baseRoot, resultRoot, DeltaSettings( keys, true, false ), deltaPath );
            ASSERT_TRUE( generated.ok );
            fixedStats = generated.stats;

            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            ASSERT_TRUE( delta.IsSigned() && delta.IsVerified() && !delta.IsProtected() && !delta.HasVariableBlocks() && delta.HasResultIndex() );
            ASSERT_TRUE( delta.GetBaseVersion().GetGeneration() == 1 && delta.GetResultVersion().GetGeneration() == 2 );
            ASSERT_TRUE( delta.GetBaseVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT && delta.GetResultVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT );
            ASSERT_TRUE( 0 == memcmp( delta.GetBaseVersion().GetPackId(), keys.packId, 16 ) );

            // the binding is the root digest of the two packs
            UInt8 digest[ 32 ];
            ASSERT_TRUE( base->GetIndex().GetRootDigest( digest ) );
            ASSERT_TRUE( 0 == memcmp( digest, delta.GetBaseVersion().GetDigest(), 32 ) );
            ASSERT_TRUE( result->GetIndex().GetRootDigest( digest ) );
            ASSERT_TRUE( 0 == memcmp( digest, delta.GetResultVersion().GetDigest(), 32 ) );

            // every kind of instruction
            ASSERT_TRUE( HasEntry( delta, "c/new.bin", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "b/gone.dat", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "gonedir/x.dat", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "gonedir", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "oldempty", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "c", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "newempty", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "a/readme.txt", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( HasEntry( delta, "a/mid.bin", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( HasEntry( delta, "stamp.txt", CGupPackDeltaFormat::OpAttributes ) );
            ASSERT_FALSE( HasEntry( delta, "a/big.bin", CGupPackDeltaFormat::OpChange ) );
            UInt32 index = 0;
            ASSERT_FALSE( delta.FindEntry( "a/big.bin", index ) );
            ASSERT_FALSE( delta.FindEntry( "b/keep.dat", index ) );
            ASSERT_TRUE( delta.FindEntry( "newempty", index ) );
            ASSERT_TRUE( delta.GetEntry( index ).GetExplicitDirectory() );
            ASSERT_TRUE( delta.FindEntry( "c", index ) );
            ASSERT_FALSE( delta.GetEntry( index ).GetExplicitDirectory() );

            // the instructions are in the order of their paths
            for ( UInt32 i = 1; i < delta.GetEntryCount(); ++i )
                ASSERT_TRUE( CGupPackRootVersion::ComparePaths( delta.GetEntry( i - 1 ).GetName(), delta.GetEntry( i ).GetName() ) < 0 );

            // the changed file in the middle: the blocks before the change are references, the rest is carried
            ASSERT_TRUE( delta.FindEntry( "a/mid.bin", index ) );
            const CGupPackDeltaEntry& mid1 = delta.GetEntry( index );
            UInt32 references = 0, carried = 0;
            for ( UInt32 b = 0; b < mid1.GetBlockRefCount(); ++b )
            {
                if ( 0 != ( delta.GetBlockRef( mid1.GetFirstBlockRef() + b ).flags & CGupPackDeltaFormat::BlockRefNew ) )
                    ++carried;
                else
                    ++references;
            }
            ASSERT_TRUE( references >= 10 && references <= 13 );             // 200000 / 16384 whole blocks come before the insertion
            ASSERT_TRUE( carried > 15 );                                     // and all the others move
            ASSERT_TRUE( mid1.GetResultSize() == 500100 && mid1.GetBaseSize() == 500000 );

            // the result of the instruction is what the result pack holds: the content of every block, from the delta and from the base
            CORE::CDynamicBuffer content( true );
            ASSERT_TRUE( ResolveContent( delta, mid1, base, content ) );
            ASSERT_TRUE( content == v2[ 2 ].data );
            ASSERT_TRUE( delta.FindEntry( "c/new.bin", index ) );
            ASSERT_TRUE( ResolveContent( delta, delta.GetEntry( index ), base, content ) );
            ASSERT_TRUE( content == v2[ 4 ].data );

            // the index of the result that is carried verifies against the trust anchor, and is the one of the result pack
            CORE::CString reason;
            ASSERT_TRUE( delta.VerifyResultIndex( reason ) );

            // the statistics the generator reports are those that the reader finds in the file
            CGupPackDeltaStatistics fromFile;
            delta.GetStatistics( fromFile );
            ASSERT_TRUE( fromFile.GetFilesAdded() == generated.stats.GetFilesAdded() && fromFile.GetFilesDeleted() == generated.stats.GetFilesDeleted() );
            ASSERT_TRUE( fromFile.GetFilesChanged() == generated.stats.GetFilesChanged() && fromFile.GetFilesAttributesOnly() == generated.stats.GetFilesAttributesOnly() );
            ASSERT_TRUE( fromFile.GetDirectoriesAdded() == generated.stats.GetDirectoriesAdded() && fromFile.GetDirectoriesDeleted() == generated.stats.GetDirectoriesDeleted() );
            ASSERT_TRUE( fromFile.GetBlocksNew() == generated.stats.GetBlocksNew() && fromFile.GetBlocksReused() == generated.stats.GetBlocksReused() );
            ASSERT_TRUE( fromFile.GetBytesNewStored() == generated.stats.GetBytesNewStored() && fromFile.GetBytesReusedPlain() == generated.stats.GetBytesReusedPlain() );
            ASSERT_TRUE( fromFile.GetBytesChangedPlain() == generated.stats.GetBytesChangedPlain() );
            ASSERT_TRUE( generated.stats.GetFilesAdded() == 1 && generated.stats.GetFilesDeleted() == 2 && generated.stats.GetFilesChanged() == 2 );
            ASSERT_TRUE( generated.stats.GetFilesAttributesOnly() == 1 && generated.stats.GetFilesUnchanged() == 2 );
            ASSERT_TRUE( generated.stats.GetDirectoriesAdded() == 2 && generated.stats.GetDirectoriesDeleted() == 2 );
            ASSERT_TRUE( generated.stats.GetFilesComparedByBlocks() == 5 && generated.stats.GetFilesComparedByContent() == 0 );
            ASSERT_TRUE( generated.stats.GetDeltaFileSize() > 0 && generated.stats.GetDeltaFileSize() < 700000 );
            ASSERT_TRUE( generated.stats.GetBlocksReused() > 0 && generated.stats.GetBlocksNew() > 0 );
            ASSERT_TRUE( generated.stats.GetSavingsRatio() > 0.5 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "fixed block delta: " << generated.stats.Describe() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: With content defined chunking the same change gives far fewer blocks in the delta than with fixed blocks" )
        try
        {
            ASSERT_TRUE( BuildPackFiles( cdc1, PackSettings( keys, 1, 1, true, 14 ), v1, emptyV1 ) );
            ASSERT_TRUE( BuildPackFiles( cdc2, PackSettings( keys, 1, 2, true, 14 ), v2, emptyV2 ) );
            TGupPackReaderPtr base = OpenPack( cdc1, &policy1 );
            TGupPackReaderPtr result = OpenPack( cdc2, &policy1 );
            ASSERT_FALSE( base.IsNULL() || result.IsNULL() );
            CGupPackPackRootSource baseRoot( base, "cdc base" );
            CGupPackPackRootSource resultRoot( result, "cdc result" );
            const CORE::CString deltaPath = CORE::CombinePath( dir, "cdc.guppackdelta" );
            const SDeltaGenerated generated = Generate( baseRoot, resultRoot, DeltaSettings( keys, true, false ), deltaPath );
            ASSERT_TRUE( generated.ok );
            cdcStats = generated.stats;

            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            ASSERT_TRUE( delta.HasVariableBlocks() );
            ASSERT_TRUE( delta.GetCdcMinSize() == 4096 && delta.GetCdcMaxSize() == 65536 );
            UInt32 index = 0;
            ASSERT_TRUE( delta.FindEntry( "a/mid.bin", index ) );
            const CGupPackDeltaEntry& mid1 = delta.GetEntry( index );
            UInt32 carried = 0;
            for ( UInt32 b = 0; b < mid1.GetBlockRefCount(); ++b )
                if ( 0 != ( delta.GetBlockRef( mid1.GetFirstBlockRef() + b ).flags & CGupPackDeltaFormat::BlockRefNew ) )
                    ++carried;
            ASSERT_TRUE( carried >= 1 && carried <= 3 );
            ASSERT_TRUE( mid1.GetBlockRefCount() > 15 );

            // the whole delta carries far less than the one of fixed blocks: the fixed one moves all the blocks after the insertion
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "content defined delta: " << generated.stats.Describe() );
            ASSERT_TRUE( cdcStats.GetBlocksNew() > 0 );
            ASSERT_TRUE( cdcStats.GetBlocksNew() * 2 < fixedStats.GetBlocksNew() );
            ASSERT_TRUE( cdcStats.GetBytesNewStored() < fixedStats.GetBytesNewStored() );
            ASSERT_TRUE( cdcStats.GetDeltaFileSize() < fixedStats.GetDeltaFileSize() );
            ASSERT_TRUE( cdcStats.GetReuseRatio() > fixedStats.GetReuseRatio() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // directories as roots, and mixed roots
    // ------------------------------------------------------------------------------------------------

    const CORE::CString dirV1 = CORE::CombinePath( dir, "dirv1" );
    const CORE::CString dirV2 = CORE::CombinePath( dir, "dirv2" );

    GUCEF_TESTFW_TESTCASE( "Test: A delta between two directories has every kind of instruction and the content of the result can be put together from it" )
        try
        {
            ASSERT_TRUE( WriteDirectory( dirV1, v1, emptyV1 ) );
            ASSERT_TRUE( WriteDirectory( dirV2, v2, emptyV2 ) );
            CGupPackNativeRootSource baseRoot( dirV1 );
            CGupPackNativeRootSource resultRoot( dirV2 );
            const CORE::CString deltaPath = CORE::CombinePath( dir, "dirs.guppackdelta" );
            CGupPackDeltaSettings settings = DeltaSettings( keys, true, false );
            settings.GetBuilder().SetBlockSizeLog2( 14 );
            const SDeltaGenerated generated = Generate( baseRoot, resultRoot, settings, deltaPath );
            ASSERT_TRUE( generated.ok );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "directory delta: " << generated.stats.Describe() );

            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            ASSERT_TRUE( delta.GetBaseVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG && delta.GetResultVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
            ASSERT_FALSE( delta.HasResultIndex() );
            ASSERT_TRUE( delta.GetBaseVersion().GetGeneration() == 1 && delta.GetResultVersion().GetGeneration() == 2 );
            ASSERT_TRUE( HasEntry( delta, "c/new.bin", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "b/gone.dat", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "gonedir", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "oldempty", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( HasEntry( delta, "newempty", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "a/readme.txt", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( HasEntry( delta, "a/mid.bin", CGupPackDeltaFormat::OpChange ) );
            ASSERT_FALSE( HasEntry( delta, "stamp.txt", CGupPackDeltaFormat::OpAttributes ) );      // the modification time is not compared unless asked
            UInt32 index = 0;
            ASSERT_FALSE( delta.FindEntry( "a/big.bin", index ) );
            ASSERT_TRUE( generated.stats.GetFilesComparedByContent() == 5 && generated.stats.GetFilesComparedByBlocks() == 0 );

            // the blocks of a file in the middle that was changed: the content of the result is the content of its blocks
            ASSERT_TRUE( delta.FindEntry( "a/mid.bin", index ) );
            CORE::CDynamicBuffer content( true );
            const CGupPackDeltaEntry& mid1 = delta.GetEntry( index );
            // the base of a directory has no blocks to refer to: the blocks that match the base give it the index of nobody; carried blocks give the bytes
            UInt32 carried = 0, referenced = 0;
            for ( UInt32 b = 0; b < mid1.GetBlockRefCount(); ++b )
            {
                const SGupPackDeltaBlockRef& ref = delta.GetBlockRef( mid1.GetFirstBlockRef() + b );
                if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
                    ++carried;
                else
                {
                    ++referenced;
                    ASSERT_TRUE( ref.index == CGupPackDeltaFormat::NoBlock );
                }
            }
            ASSERT_TRUE( referenced >= 10 && referenced <= 13 );
            ASSERT_TRUE( carried > 15 );
            ASSERT_TRUE( mid1.GetResultSize() == 500100 );
            ASSERT_TRUE( ResolveContent( delta, delta.GetEntry( ( delta.FindEntry( "c/new.bin", index ), index ) ), TGupPackReaderPtr(), content ) );
            ASSERT_TRUE( content == v2[ 4 ].data );
            ASSERT_TRUE( delta.GetEntry( index ).GetHasContentDigest() );
            UInt8 digest[ 32 ];
            CORE::CSha256::Hash( v2[ 4 ].data.GetConstBufferPtr(), v2[ 4 ].data.GetDataSize(), digest );
            ASSERT_TRUE( 0 == memcmp( digest, delta.GetEntry( index ).GetContentDigest(), 32 ) );

            // with the comparison of modification times on, the time stamp of the file is an attribute change
            CGupPackDeltaSettings timed = DeltaSettings( keys, true, false );
            timed.GetBuilder().SetBlockSizeLog2( 14 );
            timed.SetCompareModificationTimes( true );
            CGupPackNativeRootSource baseRoot2( dirV1 );
            CGupPackNativeRootSource resultRoot2( dirV2 );
            // the files of the two directories were written now: their times differ by small amounts, the files in the delta tests are compared as the settings say
            const SDeltaGenerated timedGenerated = Generate( baseRoot2, resultRoot2, timed, CORE::CombinePath( dir, "dirs_timed.guppackdelta" ) );
            ASSERT_TRUE( timedGenerated.ok );

            // the same two directories with content defined chunking: the blocks follow the content, and the sizes that were not given are the defaults
            CGupPackDeltaSettings cdcSettings = DeltaSettings( keys, true, false );
            cdcSettings.GetBuilder().SetBlockSizeLog2( 14 );
            cdcSettings.GetBuilder().SetChunkingMode( GUPPACK_CHUNKING_CONTENT_DEFINED );
            CGupPackNativeRootSource baseRoot3( dirV1 );
            CGupPackNativeRootSource resultRoot3( dirV2 );
            const CORE::CString cdcDirPath = CORE::CombinePath( dir, "dirs_cdc.guppackdelta" );
            ASSERT_TRUE( Generate( baseRoot3, resultRoot3, cdcSettings, cdcDirPath ).ok );
            CGupPackDeltaReader cdcDelta;
            ASSERT_TRUE( cdcDelta.LoadFromFile( TGupPackFileAccessPtr(), cdcDirPath, &policy1 ) );
            ASSERT_TRUE( cdcDelta.HasVariableBlocks() );
            ASSERT_TRUE( cdcDelta.GetCdcMinSize() == 4096 && cdcDelta.GetCdcMaxSize() == 65536 );
            ASSERT_TRUE( cdcDelta.FindEntry( "a/mid.bin", index ) );
            UInt32 cdcCarried = 0;
            for ( UInt32 b = 0; b < cdcDelta.GetEntry( index ).GetBlockRefCount(); ++b )
                if ( 0 != ( cdcDelta.GetBlockRef( cdcDelta.GetEntry( index ).GetFirstBlockRef() + b ).flags & CGupPackDeltaFormat::BlockRefNew ) )
                    ++cdcCarried;
            ASSERT_TRUE( cdcCarried >= 1 && cdcCarried <= 3 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A directory against a pack uses the chunking and the compression of the pack, so what did not change gives its blocks again" )
        try
        {
            ASSERT_TRUE( zlibPluginLoaded );

            // the base is a pack of content defined blocks with compressed entries, the result is a directory of nearly the same content
            TDeltaFiles base1, result1;
            AddFile( base1, "docs/a.txt", MakeText( 200000, 51 ), GUPPACK_SCOPE_BLOCK );
            AddFile( base1, "docs/b.txt", MakeText( 100000, 52 ), GUPPACK_SCOPE_BLOCK );
            AddFile( base1, "bin/c.bin", MakeRandom( 400000, 53 ) );
            AddFile( result1, "docs/a.txt", Splice( MakeText( 200000, 51 ), 100000, MakeText( 150, 54 ), 0 ), GUPPACK_SCOPE_BLOCK );
            AddFile( result1, "docs/b.txt", MakeText( 100000, 52 ), GUPPACK_SCOPE_BLOCK );
            AddFile( result1, "bin/c.bin", Splice( MakeRandom( 400000, 53 ), 300000, MakeRandom( 70, 55 ), 0 ) );
            const CORE::CString basePath = CORE::CombinePath( dir, "mixed_base.guppack" );
            ASSERT_TRUE( BuildPackFiles( basePath, PackSettings( keys, 1, 1, true, 14 ), base1, TDeltaNames() ) );
            const CORE::CString resultDir = CORE::CombinePath( dir, "mixed_result" );
            ASSERT_TRUE( WriteDirectory( resultDir, result1, TDeltaNames() ) );

            TGupPackReaderPtr base = OpenPack( basePath, &policy1 );
            ASSERT_FALSE( base.IsNULL() );
            CGupPackPackRootSource baseRoot( base, "mixed base" );
            CGupPackNativeRootSource resultRoot( resultDir );
            const CORE::CString deltaPath = CORE::CombinePath( dir, "mixed.guppackdelta" );
            const SDeltaGenerated generated = Generate( baseRoot, resultRoot, DeltaSettings( keys, true, false ), deltaPath );
            ASSERT_TRUE( generated.ok );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "pack against directory delta: " << generated.stats.Describe() );

            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            ASSERT_TRUE( delta.GetBaseVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT );
            ASSERT_TRUE( delta.GetResultVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
            ASSERT_TRUE( delta.HasVariableBlocks() );
            ASSERT_TRUE( HasEntry( delta, "docs/a.txt", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( HasEntry( delta, "bin/c.bin", CGupPackDeltaFormat::OpChange ) );
            ASSERT_FALSE( HasEntry( delta, "docs/b.txt", CGupPackDeltaFormat::OpChange ) );

            // the unchanged blocks of the changed files are references to the base pack: with the same chunking and codec they have the same ids
            UInt32 index = 0;
            ASSERT_TRUE( delta.FindEntry( "bin/c.bin", index ) );
            UInt32 carried = 0, referenced = 0;
            for ( UInt32 b = 0; b < delta.GetEntry( index ).GetBlockRefCount(); ++b )
            {
                const SGupPackDeltaBlockRef& ref = delta.GetBlockRef( delta.GetEntry( index ).GetFirstBlockRef() + b );
                if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
                    ++carried;
                else
                {
                    ++referenced;
                    ASSERT_TRUE( ref.index < base->GetIndex().GetBlockCount() );
                    ASSERT_TRUE( 0 == memcmp( base->GetIndex().GetBlock( ref.index ).blockId, ref.blockId, 32 ) );
                }
            }
            ASSERT_TRUE( carried >= 1 && carried <= 3 );
            ASSERT_TRUE( referenced > 10 );
            ASSERT_TRUE( delta.FindEntry( "docs/a.txt", index ) );
            ASSERT_TRUE( delta.GetEntry( index ).GetCodecIdx() != CGupPackFormat::NoIndex16 );
            ASSERT_TRUE( delta.GetCodecName( delta.GetEntry( index ).GetCodecIdx() ) == "CompressionCodec/deflate" );

            // and the other way round: a pack against a directory
            const CORE::CString packResult = CORE::CombinePath( dir, "mixed_result.guppack" );
            ASSERT_TRUE( BuildPackFiles( packResult, PackSettings( keys, 1, 2, true, 14 ), result1, TDeltaNames() ) );
            TGupPackReaderPtr resultPack = OpenPack( packResult, &policy1 );
            ASSERT_FALSE( resultPack.IsNULL() );
            const CORE::CString baseDir = CORE::CombinePath( dir, "mixed_base_dir" );
            ASSERT_TRUE( WriteDirectory( baseDir, base1, TDeltaNames() ) );
            CGupPackNativeRootSource baseDirRoot( baseDir );
            CGupPackPackRootSource resultPackRoot( resultPack, "mixed result" );
            const SDeltaGenerated reverse = Generate( baseDirRoot, resultPackRoot, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "mixed2.guppackdelta" ) );
            ASSERT_TRUE( reverse.ok );
            CGupPackDeltaReader delta2;
            ASSERT_TRUE( delta2.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "mixed2.guppackdelta" ), &policy1 ) );
            ASSERT_TRUE( delta2.GetBaseVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG && delta2.GetResultVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT );
            ASSERT_TRUE( HasEntry( delta2, "docs/a.txt", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( delta2.HasResultIndex() );
            CORE::CString reason;
            ASSERT_TRUE( delta2.VerifyResultIndex( reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Empty roots, identical roots and a root against an empty one" )
        try
        {
            const CORE::CString emptyA = CORE::CombinePath( dir, "empty_a" );
            const CORE::CString emptyB = CORE::CombinePath( dir, "empty_b" );
            ASSERT_TRUE( WriteDirectory( emptyA, TDeltaFiles(), TDeltaNames() ) );
            ASSERT_TRUE( WriteDirectory( emptyB, TDeltaFiles(), TDeltaNames() ) );
            {
                CGupPackNativeRootSource a( emptyA );
                CGupPackNativeRootSource b( emptyB );
                const SDeltaGenerated generated = Generate( a, b, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "empty.guppackdelta" ) );
                ASSERT_TRUE( generated.ok );
                CGupPackDeltaReader delta;
                ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "empty.guppackdelta" ), &policy1 ) );
                ASSERT_TRUE( delta.GetEntryCount() == 0 && delta.GetNewBlockCount() == 0 && delta.GetBlockRefCount() == 0 );
                ASSERT_TRUE( generated.stats.GetBlocksNew() == 0 && generated.stats.GetBytesResultPlain() == 0 );
                ASSERT_TRUE( generated.stats.GetSavingsRatio() == 0.0 && generated.stats.GetReuseRatio() == 0.0 );
            }

            // an empty base: everything is added; an empty result: everything is deleted
            TDeltaFiles some;
            AddFile( some, "x/one.bin", MakeRandom( 30000, 61 ) );
            AddFile( some, "x/two.bin", MakeRandom( 5, 62 ) );
            AddFile( some, "zero.bin", CORE::CDynamicBuffer() );
            const CORE::CString filled = CORE::CombinePath( dir, "filled" );
            ASSERT_TRUE( WriteDirectory( filled, some, TDeltaNames() ) );
            {
                CGupPackNativeRootSource a( emptyA );
                CGupPackNativeRootSource b( filled );
                const SDeltaGenerated generated = Generate( a, b, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "addall.guppackdelta" ) );
                ASSERT_TRUE( generated.ok );
                CGupPackDeltaReader delta;
                ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "addall.guppackdelta" ), &policy1 ) );
                ASSERT_TRUE( Count( delta, CGupPackDeltaFormat::OpAdd, false ) == 3 && Count( delta, CGupPackDeltaFormat::OpAdd, true ) == 1 );
                ASSERT_TRUE( generated.stats.GetBlocksReused() == 0 && generated.stats.GetBlocksNew() == 2 );
                UInt32 index = 0;
                ASSERT_TRUE( delta.FindEntry( "zero.bin", index ) );
                ASSERT_TRUE( delta.GetEntry( index ).GetBlockRefCount() == 0 && delta.GetEntry( index ).GetResultSize() == 0 );
            }
            {
                CGupPackNativeRootSource a( filled );
                CGupPackNativeRootSource b( emptyB );
                const SDeltaGenerated generated = Generate( a, b, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "deleteall.guppackdelta" ) );
                ASSERT_TRUE( generated.ok );
                CGupPackDeltaReader delta;
                ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "deleteall.guppackdelta" ), &policy1 ) );
                ASSERT_TRUE( Count( delta, CGupPackDeltaFormat::OpDelete, false ) == 3 && Count( delta, CGupPackDeltaFormat::OpDelete, true ) == 1 );
                ASSERT_TRUE( delta.GetNewBlockCount() == 0 );
            }

            // the same content in two directories: a delta without instructions, from one generation to the next
            const CORE::CString copy = CORE::CombinePath( dir, "filled_copy" );
            ASSERT_TRUE( WriteDirectory( copy, some, TDeltaNames() ) );
            {
                CGupPackNativeRootSource a( filled );
                CGupPackNativeRootSource b( copy );
                const SDeltaGenerated generated = Generate( a, b, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "same.guppackdelta" ) );
                ASSERT_TRUE( generated.ok );
                CGupPackDeltaReader delta;
                ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "same.guppackdelta" ), &policy1 ) );
                ASSERT_TRUE( delta.GetEntryCount() == 0 );
                ASSERT_TRUE( generated.stats.GetFilesUnchanged() == 3 );
                ASSERT_TRUE( delta.GetBaseVersion().GetDigest()[ 0 ] == delta.GetResultVersion().GetDigest()[ 0 ] &&
                             0 == memcmp( delta.GetBaseVersion().GetDigest(), delta.GetResultVersion().GetDigest(), 32 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A set of files is a root, and the generator refuses roots that are not versions of one pack and files that become directories" )
        try
        {
            CGupPackNativeRootSource set;
            ASSERT_TRUE( set.AddFile( "renamed/one.bin", CORE::CombinePath( CORE::CombinePath( dir, "filled" ), "x/one.bin" ) ) );
            ASSERT_FALSE( set.AddFile( "bad:name", "x" ) );
            CGupPackNativeRootSource whole( CORE::CombinePath( dir, "filled" ) );
            const SDeltaGenerated generated = Generate( whole, set, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "set.guppackdelta" ) );
            ASSERT_TRUE( generated.ok );
            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "set.guppackdelta" ), &policy1 ) );
            ASSERT_TRUE( HasEntry( delta, "renamed/one.bin", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( delta, "x/one.bin", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( delta.GetNewBlockCount() == 1 );       // the content is the same, but the base is a directory: no blocks to refer to

            // a file that becomes a directory
            TDeltaFiles asFile, asDir;
            AddFile( asFile, "thing", MakeText( 100, 71 ) );
            AddFile( asDir, "thing/inner.txt", MakeText( 100, 72 ) );
            const CORE::CString dirFile = CORE::CombinePath( dir, "as_file" );
            const CORE::CString dirDir = CORE::CombinePath( dir, "as_dir" );
            ASSERT_TRUE( WriteDirectory( dirFile, asFile, TDeltaNames() ) );
            ASSERT_TRUE( WriteDirectory( dirDir, asDir, TDeltaNames() ) );
            CGupPackNativeRootSource a( dirFile );
            CGupPackNativeRootSource b( dirDir );
            const SDeltaGenerated conflict = Generate( a, b, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "conflict.guppackdelta" ) );
            ASSERT_FALSE( conflict.ok );
            ASSERT_FALSE( conflict.error.IsNULLOrEmpty() );

            // two packs of different ids, and a result that is not later than the base
            CGupPackBuilderSettings otherId = PackSettings( keys, 1, 2, false, 14 );
            UInt8 other[ 16 ];
            memcpy( other, keys.packId, 16 );
            other[ 0 ] ^= 0x55;
            otherId.SetPackId( other );
            TDeltaFiles tiny;
            AddFile( tiny, "t.txt", MakeText( 100, 73 ) );
            ASSERT_TRUE( BuildPackFiles( CORE::CombinePath( dir, "other_id.guppack" ), otherId, tiny, TDeltaNames() ) );
            TGupPackReaderPtr basePack = OpenPack( fixed1, &policy1 );
            TGupPackReaderPtr otherPack = OpenPack( CORE::CombinePath( dir, "other_id.guppack" ), &policy1 );
            ASSERT_FALSE( basePack.IsNULL() || otherPack.IsNULL() );
            CGupPackPackRootSource baseRoot( basePack, "base" );
            CGupPackPackRootSource otherRoot( otherPack, "other" );
            const SDeltaGenerated unrelated = Generate( baseRoot, otherRoot, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "unrelated.guppackdelta" ) );
            ASSERT_FALSE( unrelated.ok );
            CGupPackPackRootSource backwards( basePack, "base again" );
            TGupPackReaderPtr laterPack = OpenPack( fixed2, &policy1 );
            CGupPackPackRootSource laterRoot( laterPack, "later" );
            const SDeltaGenerated reverse = Generate( laterRoot, backwards, DeltaSettings( keys, true, false ), CORE::CombinePath( dir, "reverse.guppackdelta" ) );
            ASSERT_FALSE( reverse.ok );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the binding to the base
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A delta refuses a base that is another pack, another generation or other content, before anything is written" )
        try
        {
            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "fixed.guppackdelta" ), &policy1 ) );

            // the right base: the root digest of the pack that it was made from
            TGupPackReaderPtr base = OpenPack( fixed1, &policy1 );
            ASSERT_FALSE( base.IsNULL() );
            CGupPackPackRootSource baseRoot( base, "base" );
            IGupPackRootSource::TEntryVector entries;
            ASSERT_TRUE( baseRoot.Enumerate( entries ) );
            CGupPackContentDigester digester( baseRoot, false );
            CGupPackVersionId actual, fallback;
            CORE::CString error;
            ASSERT_TRUE( CGupPackRootVersion::Resolve( baseRoot, entries, digester, fallback, actual, error ) );
            ASSERT_TRUE( delta.CheckBase( actual ) == CGupPackDeltaReader::BASE_OK );
            CORE::CString reason;
            ASSERT_TRUE( delta.CheckBase( actual, reason ) );

            // the result of this delta is a different version: the same pack, the next generation
            ASSERT_TRUE( delta.CheckBase( delta.GetResultVersion() ) == CGupPackDeltaReader::BASE_WRONG_GENERATION );

            // another pack
            CGupPackVersionId unrelated = actual;
            UInt8 id[ 16 ];
            memcpy( id, actual.GetPackId(), 16 );
            id[ 3 ] ^= 1;
            unrelated.SetPackId( id );
            ASSERT_TRUE( delta.CheckBase( unrelated ) == CGupPackDeltaReader::BASE_UNRELATED_PACK );
            ASSERT_FALSE( delta.CheckBase( unrelated, reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            CGupPackVersionId otherTitle = actual;
            UInt8 title[ 16 ];
            memcpy( title, actual.GetTitleId(), 16 );
            title[ 0 ] ^= 1;
            otherTitle.SetTitleId( title );
            ASSERT_TRUE( delta.CheckBase( otherTitle ) == CGupPackDeltaReader::BASE_UNRELATED_PACK );

            // another generation
            CGupPackVersionId laterGeneration = actual;
            laterGeneration.SetGeneration( actual.GetGeneration() + 3 );
            ASSERT_TRUE( delta.CheckBase( laterGeneration ) == CGupPackDeltaReader::BASE_WRONG_GENERATION );

            // the same generation and other content
            CGupPackVersionId otherContent = actual;
            UInt8 digest[ 32 ];
            memcpy( digest, actual.GetDigest(), 32 );
            digest[ 7 ] ^= 0x80;
            otherContent.SetDigest( digest );
            ASSERT_TRUE( delta.CheckBase( otherContent ) == CGupPackDeltaReader::BASE_WRONG_DIGEST );

            // a version that is identified in another way is not the same version
            CGupPackVersionId otherKind = actual;
            otherKind.SetKind( GUPPACK_VERSION_CONTENT_CATALOG );
            ASSERT_TRUE( delta.CheckBase( otherKind ) == CGupPackDeltaReader::BASE_WRONG_DIGEST );
            ASSERT_TRUE( delta.CheckBase( CGupPackVersionId() ) == CGupPackDeltaReader::BASE_UNKNOWN );

            // the base of the delta between two directories is the catalog digest: a directory with a changed byte is another version
            CGupPackNativeRootSource dirRoot( dirV1 );
            IGupPackRootSource::TEntryVector dirEntries;
            ASSERT_TRUE( dirRoot.Enumerate( dirEntries ) );
            CGupPackContentDigester dirDigester( dirRoot, true );
            CGupPackVersionId dirFallback, dirId;
            dirFallback.SetPackId( keys.packId );
            dirFallback.SetTitleId( keys.titleId );
            dirFallback.SetGeneration( 1 );
            ASSERT_TRUE( CGupPackRootVersion::Resolve( dirRoot, dirEntries, dirDigester, dirFallback, dirId, error ) );
            CGupPackDeltaReader dirDelta;
            ASSERT_TRUE( dirDelta.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "dirs.guppackdelta" ), &policy1 ) );
            ASSERT_TRUE( dirDelta.CheckBase( dirId ) == CGupPackDeltaReader::BASE_OK );

            CORE::CDynamicBuffer changed( true );
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dirV1, "b/keep.dat" ), changed ) );
            static_cast< UInt8* >( changed.GetBufferPtr() )[ 100 ] ^= 1;
            const CORE::CString dirV1b = CORE::CombinePath( dir, "dirv1b" );
            TDeltaFiles v1b = v1;
            v1b[ 3 ].data = changed;
            ASSERT_TRUE( WriteDirectory( dirV1b, v1b, emptyV1 ) );
            CGupPackNativeRootSource changedRoot( dirV1b );
            IGupPackRootSource::TEntryVector changedEntries;
            ASSERT_TRUE( changedRoot.Enumerate( changedEntries ) );
            CGupPackContentDigester changedDigester( changedRoot, true );
            CGupPackVersionId changedId;
            ASSERT_TRUE( CGupPackRootVersion::Resolve( changedRoot, changedEntries, changedDigester, dirFallback, changedId, error ) );
            ASSERT_TRUE( dirDelta.CheckBase( changedId ) == CGupPackDeltaReader::BASE_WRONG_DIGEST );

            // the catalog digest does not depend on the way the content is stored: a pack that holds the same files has the same
            const CORE::CString unsignedPack = CORE::CombinePath( dir, "catalog_equal.guppack" );
            ASSERT_TRUE( BuildPackFiles( unsignedPack, PackSettings( keys, 0, 1, false, 14 ), v1, emptyV1 ) );
            TGupPackReaderPtr unsignedReader = OpenPack( unsignedPack, GUCEF_NULL );
            ASSERT_FALSE( unsignedReader.IsNULL() );
            CGupPackPackRootSource unsignedRoot( unsignedReader, "unsigned" );
            IGupPackRootSource::TEntryVector unsignedEntries;
            ASSERT_TRUE( unsignedRoot.Enumerate( unsignedEntries ) );
            CGupPackContentDigester unsignedDigester( unsignedRoot, true );
            CGupPackVersionId unsignedId;
            ASSERT_TRUE( CGupPackRootVersion::Resolve( unsignedRoot, unsignedEntries, unsignedDigester, dirFallback, unsignedId, error ) );
            ASSERT_TRUE( unsignedId.GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
            ASSERT_TRUE( 0 == memcmp( unsignedId.GetDigest(), dirId.GetDigest(), 32 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // protection: signature, trust, encryption
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A delta is accepted only when its signature verifies against a trust anchor of the policy" )
        try
        {
            const CORE::CString path = CORE::CombinePath( dir, "fixed.guppackdelta" );
            CGupPackDeltaReader reader;

            // no policy: a signed delta cannot be checked
            ASSERT_FALSE( reader.LoadFromFile( TGupPackFileAccessPtr(), path, GUCEF_NULL ) );
            ASSERT_TRUE( reader.GetStatus() == CGupPackDeltaReader::STATUS_REFUSED );

            // another key
            CGupPackTrustPolicy other;
            other.SetRequiredProfile( 1 );
            other.AddTrustAnchor( keys.otherPublicKey, 1 );
            CGupPackDeltaReader refused;
            ASSERT_FALSE( refused.LoadFromFile( TGupPackFileAccessPtr(), path, &other ) );
            ASSERT_TRUE( refused.GetStatus() == CGupPackDeltaReader::STATUS_REFUSED );

            // a key that is trusted for another channel
            CGupPackTrustPolicy channel;
            channel.SetRequiredProfile( 1 );
            channel.AddTrustAnchor( keys.publicKey, 2 );
            CGupPackDeltaReader wrongChannel;
            ASSERT_FALSE( wrongChannel.LoadFromFile( TGupPackFileAccessPtr(), path, &channel ) );

            // another title, another pack, a minimum generation that the delta does not reach
            CGupPackTrustPolicy title = Policy( keys, &provider, 1 );
            UInt8 otherTitle[ 16 ];
            memcpy( otherTitle, keys.titleId, 16 );
            otherTitle[ 1 ] ^= 1;
            title.RestrictToTitle( otherTitle );
            CGupPackDeltaReader wrongTitle;
            ASSERT_FALSE( wrongTitle.LoadFromFile( TGupPackFileAccessPtr(), path, &title ) );
            CGupPackTrustPolicy packs = Policy( keys, &provider, 1 );
            packs.AddAllowedPackId( otherTitle );
            CGupPackDeltaReader wrongPack;
            ASSERT_FALSE( wrongPack.LoadFromFile( TGupPackFileAccessPtr(), path, &packs ) );
            CGupPackTrustPolicy minimum = Policy( keys, &provider, 1 );
            minimum.SetMinimumGeneration( 3 );
            CGupPackDeltaReader tooOld;
            ASSERT_FALSE( tooOld.LoadFromFile( TGupPackFileAccessPtr(), path, &minimum ) );
            minimum.SetMinimumGeneration( 2 );
            CGupPackDeltaReader fresh;
            ASSERT_TRUE( fresh.LoadFromFile( TGupPackFileAccessPtr(), path, &minimum ) );

            // the development setting loads it without verifying
            CGupPackTrustPolicy dev;
            dev.SetAcceptUnverified( true );
            CGupPackDeltaReader unverified;
            ASSERT_TRUE( unverified.LoadFromFile( TGupPackFileAccessPtr(), path, &dev ) );
            ASSERT_FALSE( unverified.IsVerified() );
            CGupPackTrustPolicy devTitle = dev;
            devTitle.RestrictToTitle( otherTitle );
            CGupPackDeltaReader unverifiedTitle;
            ASSERT_FALSE( unverifiedTitle.LoadFromFile( TGupPackFileAccessPtr(), path, &devTitle ) );
            CGupPackTrustPolicy devProfile = dev;
            devProfile.SetRequiredProfile( 1 );
            CGupPackDeltaReader notGoodEnough;
            ASSERT_FALSE( notGoodEnough.LoadFromFile( TGupPackFileAccessPtr(), path, &devProfile ) );

            // a delta that is signed with another key than the one that the policy trusts: made with the other seed
            CGupPackDeltaSettings forged = DeltaSettings( keys, true, false );
            forged.GetBuilder().GetSecurity().SetSigningSeed( keys.otherSeed );
            TGupPackReaderPtr base = OpenPack( fixed1, &policy1 );
            TGupPackReaderPtr result = OpenPack( fixed2, &policy1 );
            CGupPackPackRootSource baseRoot( base, "base" );
            CGupPackPackRootSource resultRoot( result, "result" );
            ASSERT_TRUE( Generate( baseRoot, resultRoot, forged, CORE::CombinePath( dir, "forged.guppackdelta" ) ).ok );
            CGupPackDeltaReader forgedReader;
            ASSERT_FALSE( forgedReader.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "forged.guppackdelta" ), &policy1 ) );
            ASSERT_TRUE( forgedReader.GetStatus() == CGupPackDeltaReader::STATUS_REFUSED );

            // an unsigned delta is read by a policy that asks for nothing, and refused by one that asks for a signature
            CGupPackDeltaSettings unsignedSettings = DeltaSettings( keys, false, false );
            CGupPackPackRootSource baseRoot2( base, "base" );
            CGupPackPackRootSource resultRoot2( result, "result" );
            const SDeltaGenerated unsignedGenerated = Generate( baseRoot2, resultRoot2, unsignedSettings, CORE::CombinePath( dir, "unsigned.guppackdelta" ) );
            ASSERT_TRUE( unsignedGenerated.ok );
            CGupPackDeltaReader open;
            ASSERT_TRUE( open.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "unsigned.guppackdelta" ), GUCEF_NULL ) );
            ASSERT_FALSE( open.IsSigned() || open.IsVerified() );
            ASSERT_TRUE( open.GetEntryCount() == fresh.GetEntryCount() );
            CGupPackDeltaReader strict;
            ASSERT_FALSE( strict.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "unsigned.guppackdelta" ), &policy1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta of encrypted packs carries sealed blocks, and with protected sections it hides its names from anyone without the key" )
        try
        {
            ASSERT_TRUE( cryptoPluginLoaded );
            CGupPackTrustPolicy policy2 = Policy( keys, &provider, 2 );
            const CORE::CString enc1 = CORE::CombinePath( dir, "enc1.guppack" );
            const CORE::CString enc2 = CORE::CombinePath( dir, "enc2.guppack" );
            ASSERT_TRUE( BuildPackFiles( enc1, PackSettings( keys, 2, 1, true, 14 ), v1, emptyV1 ) );
            ASSERT_TRUE( BuildPackFiles( enc2, PackSettings( keys, 2, 2, true, 14 ), v2, emptyV2 ) );
            TGupPackReaderPtr base = OpenPack( enc1, &policy2 );
            TGupPackReaderPtr result = OpenPack( enc2, &policy2 );
            ASSERT_FALSE( base.IsNULL() || result.IsNULL() );

            CGupPackPackRootSource baseRoot( base, "encrypted base" );
            CGupPackPackRootSource resultRoot( result, "encrypted result" );
            const CORE::CString plainPath = CORE::CombinePath( dir, "enc.guppackdelta" );
            ASSERT_TRUE( Generate( baseRoot, resultRoot, DeltaSettings( keys, true, false ), plainPath ).ok );

            CGupPackDeltaReader delta;
            ASSERT_TRUE( delta.LoadFromFile( TGupPackFileAccessPtr(), plainPath, &policy2 ) );
            ASSERT_TRUE( delta.HasEncryptedBlocks() && !delta.IsProtected() );
            for ( UInt32 i = 0; i < delta.GetNewBlockCount(); ++i )
                ASSERT_TRUE( delta.GetNewBlock( i ).cipherIdx == 0 && delta.GetNewBlock( i ).keyIdx == 0 );
            UInt8 keyId[ 16 ], domain[ 16 ];
            UInt32 generation = 0;
            ASSERT_TRUE( delta.GetKeyInfo( keyId, domain, generation ) );
            ASSERT_TRUE( 0 == memcmp( keyId, keys.keyId, 16 ) && 0 == memcmp( domain, keys.domainId, 16 ) && generation == 1 );
            // the blocks that the delta carries are the ones of the result pack, byte for byte
            for ( UInt32 b = 0; b < delta.GetBlockRefCount(); ++b )
            {
                const SGupPackDeltaBlockRef& ref = delta.GetBlockRef( b );
                if ( 0 == ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
                    continue;
                CORE::CDynamicBuffer fromDelta( true ), fromPack( true );
                ASSERT_TRUE( delta.ReadNewBlock( ref.index, fromDelta ) );
                bool found = false;
                for ( UInt32 pb = 0; pb < result->GetIndex().GetBlockCount() && !found; ++pb )
                    if ( 0 == memcmp( result->GetIndex().GetBlock( pb ).blockId, ref.blockId, 32 ) )
                    {
                        ASSERT_TRUE( result->ReadStoredBlock( pb, fromPack ) );
                        ASSERT_TRUE( fromPack == fromDelta );
                        found = true;
                    }
                ASSERT_TRUE( found );
            }

            // with protected sections: the names and the instructions are sealed
            const CORE::CString protectedPath = CORE::CombinePath( dir, "enc_protected.guppackdelta" );
            ASSERT_TRUE( Generate( baseRoot, resultRoot, DeltaSettings( keys, true, true ), protectedPath ).ok );
            // the names of a pack with hidden names are sealed in the pack: the delta between two such packs hides them, in its own sections and in the index it carries
            CGupPackTrustPolicy policy3 = Policy( keys, &provider, 3 );
            const CORE::CString hid1 = CORE::CombinePath( dir, "hid1.guppack" );
            const CORE::CString hid2 = CORE::CombinePath( dir, "hid2.guppack" );
            ASSERT_TRUE( BuildPackFiles( hid1, PackSettings( keys, 3, 1, false, 14 ), v1, emptyV1 ) );
            ASSERT_TRUE( BuildPackFiles( hid2, PackSettings( keys, 3, 2, false, 14 ), v2, emptyV2 ) );
            TGupPackReaderPtr hiddenBase = OpenPack( hid1, &policy3 );
            TGupPackReaderPtr hiddenResult = OpenPack( hid2, &policy3 );
            ASSERT_FALSE( hiddenBase.IsNULL() || hiddenResult.IsNULL() );
            CGupPackPackRootSource hiddenBaseRoot( hiddenBase, "hidden base" );
            CGupPackPackRootSource hiddenResultRoot( hiddenResult, "hidden result" );
            const CORE::CString hiddenPlain = CORE::CombinePath( dir, "hidden_plain.guppackdelta" );
            const CORE::CString hiddenProtected = CORE::CombinePath( dir, "hidden_protected.guppackdelta" );
            ASSERT_TRUE( Generate( hiddenBaseRoot, hiddenResultRoot, DeltaSettings( keys, true, false ), hiddenPlain ).ok );
            CGupPackPackRootSource hiddenBaseRoot2( hiddenBase, "hidden base" );
            CGupPackPackRootSource hiddenResultRoot2( hiddenResult, "hidden result" );
            ASSERT_TRUE( Generate( hiddenBaseRoot2, hiddenResultRoot2, DeltaSettings( keys, true, true ), hiddenProtected ).ok );
            CORE::CDynamicBuffer plainBytes, protectedBytes;
            ASSERT_TRUE( ReadFileBytes( hiddenPlain, plainBytes ) && ReadFileBytes( hiddenProtected, protectedBytes ) );
            const CORE::CString name = "a/mid.bin";
            bool inPlain = false, inProtected = false;
            for ( UInt32 i = 0; i + 9 <= plainBytes.GetDataSize() && !inPlain; ++i )
                inPlain = 0 == memcmp( static_cast< const UInt8* >( plainBytes.GetConstBufferPtr() ) + i, name.C_String(), 9 );
            for ( UInt32 i = 0; i + 9 <= protectedBytes.GetDataSize() && !inProtected; ++i )
                inProtected = 0 == memcmp( static_cast< const UInt8* >( protectedBytes.GetConstBufferPtr() ) + i, name.C_String(), 9 );
            ASSERT_TRUE( inPlain );
            ASSERT_FALSE( inProtected );
            CGupPackDeltaReader hiddenReader;
            ASSERT_TRUE( hiddenReader.LoadFromFile( TGupPackFileAccessPtr(), hiddenProtected, &policy3 ) );
            ASSERT_TRUE( hiddenReader.IsProtected() && HasEntry( hiddenReader, "a/mid.bin", CGupPackDeltaFormat::OpChange ) );
            CGupPackDeltaReader hiddenClosed;
            CGupPackTrustPolicy hiddenNoKey = Policy( keys, &emptyProvider, 3 );
            ASSERT_FALSE( hiddenClosed.LoadFromFile( TGupPackFileAccessPtr(), hiddenProtected, &hiddenNoKey ) );
            CORE::CString hiddenReason;
            ASSERT_TRUE( hiddenReader.VerifyResultIndex( hiddenReason ) );

            CGupPackDeltaReader protectedDelta;
            ASSERT_TRUE( protectedDelta.LoadFromFile( TGupPackFileAccessPtr(), protectedPath, &policy2 ) );
            ASSERT_TRUE( protectedDelta.IsProtected() );
            ASSERT_TRUE( HasEntry( protectedDelta, "a/mid.bin", CGupPackDeltaFormat::OpChange ) );
            ASSERT_TRUE( protectedDelta.GetEntryCount() == delta.GetEntryCount() );

            // without the key, with another key and without a key provider the protected sections stay closed
            CGupPackTrustPolicy noKey = Policy( keys, &emptyProvider, 2 );
            CGupPackDeltaReader closed;
            ASSERT_FALSE( closed.LoadFromFile( TGupPackFileAccessPtr(), protectedPath, &noKey ) );
            ASSERT_TRUE( closed.GetStatus() == CGupPackDeltaReader::STATUS_REFUSED );
            CGupPackTrustPolicy wrongKey = Policy( keys, &wrongProvider, 2 );
            CGupPackDeltaReader wrong;
            ASSERT_FALSE( wrong.LoadFromFile( TGupPackFileAccessPtr(), protectedPath, &wrongKey ) );
            CGupPackTrustPolicy noProvider = Policy( keys, GUCEF_NULL, 2 );
            CGupPackDeltaReader none;
            ASSERT_FALSE( none.LoadFromFile( TGupPackFileAccessPtr(), protectedPath, &noProvider ) );

            // the policy decides which delta is good enough: profile 3 wants protected sections, and a delta without them is refused
            CGupPackTrustPolicy profile3 = Policy( keys, &provider, 3 );
            CGupPackDeltaReader strict;
            ASSERT_FALSE( strict.LoadFromFile( TGupPackFileAccessPtr(), plainPath, &profile3 ) );
            CGupPackDeltaReader accepted;
            ASSERT_TRUE( accepted.LoadFromFile( TGupPackFileAccessPtr(), protectedPath, &profile3 ) );

            // a delta between packs whose blocks are not encrypted does not satisfy a policy that wants encrypted blocks
            CGupPackDeltaReader openBlocks;
            ASSERT_TRUE( openBlocks.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "cdc.guppackdelta" ), &policy1 ) );
            CGupPackDeltaReader notEncrypted;
            ASSERT_FALSE( notEncrypted.LoadFromFile( TGupPackFileAccessPtr(), CORE::CombinePath( dir, "cdc.guppackdelta" ), &policy2 ) );
            CORE::CString reason;
            ASSERT_TRUE( protectedDelta.VerifyResultIndex( reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // damage
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A delta that was changed after it was written is refused, in the header, the sections, the signature and the blocks" )
        try
        {
            CORE::CDynamicBuffer original( true );
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "cdc.guppackdelta" ), original ) );
            const UInt32 size = original.GetDataSize();
            ASSERT_TRUE( size > 4096 );

            CGupPackDeltaReader intact;
            {
                CORE::IOAccessPtr access( GUCEF_NEW CORE::CMFileAccess( original.GetConstBufferPtr(), size ) );
                ASSERT_TRUE( intact.Load( access, &policy1 ) );
            }
            const UInt64 tableOffset = (UInt64) GetU32( original, 88 ) | ( (UInt64) GetU32( original, 92 ) << 32 );
            const UInt32 sectionCount = GetU32( original, 96 );
            ASSERT_TRUE( tableOffset + (UInt64) sectionCount * 48 <= size );

            // a byte of the header, of every section, of the section table and of the end of the file
            GUCEF::vector< UInt32 > places;
            places.push_back( 0 );
            places.push_back( 9 );
            places.push_back( 25 );
            places.push_back( 45 );
            places.push_back( 83 );
            places.push_back( 105 );
            for ( UInt32 s = 0; s < sectionCount; ++s )
            {
                const UInt32 e = (UInt32) tableOffset + s * 48;
                const UInt64 offset = (UInt64) GetU32( original, e + 16 ) | ( (UInt64) GetU32( original, e + 20 ) << 32 );
                const UInt64 stored = (UInt64) GetU32( original, e + 24 ) | ( (UInt64) GetU32( original, e + 28 ) << 32 );
                if ( stored > 0 )
                {
                    places.push_back( (UInt32) offset );
                    places.push_back( (UInt32) ( offset + stored / 2 ) );
                    places.push_back( (UInt32) ( offset + stored - 1 ) );
                }
                places.push_back( e + 5 );
                places.push_back( e + 17 );
                places.push_back( e + 25 );
            }
            places.push_back( size - 1 );

            UInt32 refused = 0, accepted = 0;
            for ( size_t p = 0; p < places.size(); ++p )
            {
                CORE::CDynamicBuffer damaged = original;
                static_cast< UInt8* >( damaged.GetBufferPtr() )[ places[ p ] ] ^= 0x20;
                CORE::IOAccessPtr access( GUCEF_NEW CORE::CMFileAccess( damaged.GetConstBufferPtr(), damaged.GetDataSize() ) );
                CGupPackDeltaReader reader;
                if ( !reader.Load( access, &policy1 ) )
                {
                    ++refused;
                    ASSERT_FALSE( reader.GetErrorMessage().IsNULLOrEmpty() );
                    continue;
                }

                // what is accepted has to be what was signed, and a block that does not match its id is not given out
                ++accepted;
                ASSERT_TRUE( reader.GetEntryCount() == intact.GetEntryCount() && reader.GetNewBlockCount() == intact.GetNewBlockCount() );
                UInt8 a[ 32 ], b[ 32 ];
                ASSERT_TRUE( reader.GetRootDigest( a ) && intact.GetRootDigest( b ) && 0 == memcmp( a, b, 32 ) );
                for ( UInt32 n = 0; n < reader.GetNewBlockCount(); ++n )
                {
                    CORE::CDynamicBuffer one( true ), two( true );
                    ASSERT_TRUE( intact.ReadNewBlock( n, one ) );
                    if ( reader.ReadNewBlock( n, two ) )
                        ASSERT_TRUE( one == two );
                }
            }
            ASSERT_TRUE( refused >= places.size() / 2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "damaged deltas: " << refused << " refused, " << accepted << " accepted unchanged of " << (UInt32) places.size() );

            // a block that is damaged is found when it is read
            const UInt64 dataOffset = (UInt64) GetU32( original, 104 );
            const UInt32 dataSize = GetU32( original, 112 );
            ASSERT_TRUE( dataSize > 100 );
            CORE::CDynamicBuffer damagedBlock = original;
            static_cast< UInt8* >( damagedBlock.GetBufferPtr() )[ dataOffset + 10 ] ^= 1;
            CORE::IOAccessPtr blockAccess( GUCEF_NEW CORE::CMFileAccess( damagedBlock.GetConstBufferPtr(), damagedBlock.GetDataSize() ) );
            CGupPackDeltaReader blockReader;
            ASSERT_TRUE( blockReader.Load( blockAccess, &policy1 ) );
            CORE::CDynamicBuffer stored( true );
            ASSERT_FALSE( blockReader.ReadNewBlock( 0, stored ) );

            // truncated at every kind of place
            for ( UInt32 cut = 1; cut < size; cut += size / 40 + 1 )
            {
                CORE::IOAccessPtr access( GUCEF_NEW CORE::CMFileAccess( original.GetConstBufferPtr(), cut ) );
                CGupPackDeltaReader reader;
                ASSERT_FALSE( reader.Load( access, &policy1 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: 400 rounds of damage to deltas never crash the reader and never let changed content through" )
        try
        {
            // a signed one, an unsigned one and a protected one
            const char* names[] = { "cdc.guppackdelta", "unsigned.guppackdelta", "enc_protected.guppackdelta" };
            CGupPackTrustPolicy policy2 = Policy( keys, &provider, 0 );
            policy2.AddTrustAnchor( keys.publicKey, 1 );
            UInt32 x = 4711;
            UInt32 refused = 0, loaded = 0;
            for ( int n = 0; n < 3; ++n )
            {
                CORE::CDynamicBuffer original( true );
                ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, names[ n ] ), original ) );
                CGupPackDeltaReader intact;
                {
                    CORE::IOAccessPtr access( GUCEF_NEW CORE::CMFileAccess( original.GetConstBufferPtr(), original.GetDataSize() ) );
                    ASSERT_TRUE( intact.Load( access, &policy2 ) );
                }
                for ( int round = 0; round < 134; ++round )
                {
                    CORE::CDynamicBuffer damaged = original;
                    x = x * 1664525u + 1013904223u;
                    const UInt32 flips = 1 + ( ( x >> 8 ) % 4 );
                    for ( UInt32 f = 0; f < flips; ++f )
                    {
                        x = x * 1664525u + 1013904223u;
                        // damage is likelier near the start of the file and the end, where the header and the tables are
                        UInt32 at = ( x >> 4 ) % damaged.GetDataSize();
                        if ( ( x & 3 ) == 0 )
                            at = at % 256;
                        else if ( ( x & 3 ) == 1 )
                            at = damaged.GetDataSize() - 1 - ( at % 2048 > damaged.GetDataSize() - 1 ? 0 : at % 2048 );
                        x = x * 1664525u + 1013904223u;
                        static_cast< UInt8* >( damaged.GetBufferPtr() )[ at ] ^= (UInt8) ( 1 + ( x >> 24 ) % 255 );
                    }
                    if ( ( x & 15 ) == 0 )
                        damaged.SetDataSize( damaged.GetDataSize() - 1 - ( ( x >> 8 ) % 1000 ) % ( damaged.GetDataSize() - 1 ) );

                    CORE::IOAccessPtr access( GUCEF_NEW CORE::CMFileAccess( damaged.GetConstBufferPtr(), damaged.GetDataSize() ) );
                    CGupPackDeltaReader reader;
                    if ( !reader.Load( access, &policy2 ) )
                    {
                        ++refused;
                        continue;
                    }
                    ++loaded;

                    // every instruction and block that is read is consistent with the tables, whatever the damage
                    for ( UInt32 i = 0; i < reader.GetEntryCount(); ++i )
                    {
                        const CGupPackDeltaEntry& entry = reader.GetEntry( i );
                        ASSERT_TRUE( (UInt64) entry.GetFirstBlockRef() + entry.GetBlockRefCount() <= reader.GetBlockRefCount() );
                        for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
                        {
                            const SGupPackDeltaBlockRef& ref = reader.GetBlockRef( entry.GetFirstBlockRef() + b );
                            if ( 0 != ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) )
                                ASSERT_TRUE( ref.index < reader.GetNewBlockCount() );
                        }
                    }
                    for ( UInt32 b = 0; b < reader.GetNewBlockCount(); ++b )
                    {
                        CORE::CDynamicBuffer stored( true );
                        if ( reader.ReadNewBlock( b, stored ) )
                        {
                            UInt8 digest[ 32 ];
                            CORE::CSha256::Hash( stored.GetConstBufferPtr(), stored.GetDataSize(), digest );
                            ASSERT_TRUE( 0 == memcmp( digest, reader.GetNewBlock( b ).blockId, 32 ) );
                        }
                    }
                    if ( reader.IsVerified() )
                        ASSERT_TRUE( reader.GetEntryCount() == intact.GetEntryCount() && reader.GetBlockRefCount() == intact.GetBlockRefCount() );
                }
            }
            ASSERT_TRUE( refused + loaded == 402 );
            ASSERT_TRUE( refused > 200 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "400 rounds of damage: " << refused << " refused, " << loaded << " loaded" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the reference delta pack: its bytes are pinned, so that the format cannot change unnoticed
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The reference delta pack has the bytes that were published, and reads back" )
        try
        {
            // two small open packs with a test key; the delta between them is signed with the same key
            TDeltaFiles ref1, ref2;
            AddFile( ref1, "docs/readme.txt", MakeText( 3000, 81 ), GUPPACK_SCOPE_NONE, 1700000000000ull );
            AddFile( ref1, "data/blob.bin", MakeRandom( 40000, 82 ) );
            AddFile( ref1, "old/gone.txt", MakeText( 500, 83 ) );
            AddFile( ref2, "docs/readme.txt", Splice( MakeText( 3000, 81 ), 3000, MakeText( 200, 84 ), 0 ), GUPPACK_SCOPE_NONE, 1700000000000ull );
            AddFile( ref2, "data/blob.bin", MakeRandom( 40000, 82 ) );
            AddFile( ref2, "new/added.txt", MakeText( 1500, 85 ) );
            const CORE::CString packA = CORE::CombinePath( dir, "vec_delta_base.guppack" );
            const CORE::CString packB = CORE::CombinePath( dir, "vec_delta_result.guppack" );
            CGupPackBuilderSettings a = PackSettings( keys, 1, 1, false, 14 );
            CGupPackBuilderSettings b = PackSettings( keys, 1, 2, false, 14 );
            a.SetCreatorTool( "guppack reference" );
            b.SetCreatorTool( "guppack reference" );
            ASSERT_TRUE( BuildPackFiles( packA, a, ref1, TDeltaNames() ) );
            ASSERT_TRUE( BuildPackFiles( packB, b, ref2, TDeltaNames() ) );
            TGupPackReaderPtr base = OpenPack( packA, &policy1 );
            TGupPackReaderPtr result = OpenPack( packB, &policy1 );
            ASSERT_FALSE( base.IsNULL() || result.IsNULL() );
            CGupPackPackRootSource baseRoot( base, "reference base" );
            CGupPackPackRootSource resultRoot( result, "reference result" );
            CGupPackDeltaSettings settings = DeltaSettings( keys, true, false );
            settings.SetCreatorTool( "guppack reference" );
            const CORE::CString deltaPath = CORE::CombinePath( dir, "vec_delta.guppackdelta" );
            ASSERT_TRUE( Generate( baseRoot, resultRoot, settings, deltaPath ).ok );

            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ReadFileBytes( deltaPath, bytes ) );
            UInt8 digest[ 32 ];
            CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
            static const char* hex = "0123456789abcdef";
            CORE::CString text;
            for ( int i = 0; i < 32; ++i )
            {
                text += CORE::CString( hex + ( digest[ i ] >> 4 ), 1 );
                text += CORE::CString( hex + ( digest[ i ] & 15 ), 1 );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Reference delta pack sha256 " + text + " size " + CORE::UInt32ToString( bytes.GetDataSize() ) );
            ASSERT_TRUE( text == "7667e4910618d09c336e60a57acad5f240178a57155df33ff2a0dc656c7f9c72" );

            CGupPackDeltaReader reader0;
            ASSERT_TRUE( reader0.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            const char* const publishDir = getenv( "GUCEF_GUPPACK_WRITE_VECTORS" );
            if ( GUCEF_NULL != publishDir )
            {
                CORE::CDynamicBuffer one( true ), two( true );
                ASSERT_TRUE( ReadFileBytes( packA, one ) && ReadFileBytes( packB, two ) );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "vec_delta_base.guppack" ), one ) );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "vec_delta_result.guppack" ), two ) );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "vec_delta.guppackdelta" ), bytes ) );

                // the description of the vector: keys, identity, content and instructions
                CORE::CString info = "guppack delta test vector: published test values, they protect nothing\n";
                info += "signing seed: " + HexText( keys.seed, 32 ) + "\n";
                info += "signing public key: " + HexText( keys.publicKey, 32 ) + "\n";
                info += "channel: 1, claimed profile 1\n";
                info += "pack id: " + HexText( keys.packId, 16 ) + "\n";
                info += "title id: " + HexText( keys.titleId, 16 ) + "\n";
                info += "base: vec_delta_base.guppack, generation 1, block size 16384, entries stored uncompressed\n";
                info += "result: vec_delta_result.guppack, generation 2\n";
                info += "delta: vec_delta.guppackdelta, " + CORE::UInt32ToString( bytes.GetDataSize() ) + " bytes, sha256 " + text + "\n";
                const TDeltaFiles* lists[ 2 ] = { &ref1, &ref2 };
                for ( int l = 0; l < 2; ++l )
                {
                    for ( size_t f = 0; f < lists[ l ]->size(); ++f )
                    {
                        UInt8 entryDigest[ 32 ];
                        CORE::CSha256::Hash( (*lists[ l ])[ f ].data.GetConstBufferPtr(), (*lists[ l ])[ f ].data.GetDataSize(), entryDigest );
                        info += CORE::CString( l == 0 ? "base entry: " : "result entry: " ) + (*lists[ l ])[ f ].path + " " + CORE::UInt32ToString( (*lists[ l ])[ f ].data.GetDataSize() ) + " bytes, sha256 " + HexText( entryDigest, 32 ) + "\n";
                    }
                }
                for ( UInt32 i = 0; i < reader0.GetEntryCount(); ++i )
                {
                    const CGupPackDeltaEntry& entry = reader0.GetEntry( i );
                    const char* op = entry.GetOperation() == CGupPackDeltaFormat::OpAdd ? "add" : ( entry.GetOperation() == CGupPackDeltaFormat::OpDelete ? "delete" : ( entry.GetOperation() == CGupPackDeltaFormat::OpChange ? "change" : "attributes" ) );
                    info += CORE::CString( "instruction: " ) + op + " " + ( entry.GetDirectory() ? "directory " : "file " ) + entry.GetName() + "\n";
                }
                CORE::CDynamicBuffer infoBytes;
                infoBytes.Append( info.C_String(), CGupPackFormat::ByteLength( info ) );
                ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( publishDir, "vec_delta_info.txt" ), infoBytes ) );
            }

            CGupPackDeltaReader reader;
            ASSERT_TRUE( reader.LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &policy1 ) );
            ASSERT_TRUE( HasEntry( reader, "docs/readme.txt", CGupPackDeltaFormat::OpChange ) && HasEntry( reader, "new/added.txt", CGupPackDeltaFormat::OpAdd ) );
            ASSERT_TRUE( HasEntry( reader, "old/gone.txt", CGupPackDeltaFormat::OpDelete ) && HasEntry( reader, "old", CGupPackDeltaFormat::OpDelete ) );
            ASSERT_TRUE( reader.GetEntryCount() == 5 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // determinism, workers, the sink
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The same two roots give the same delta bytes, with workers and without, and the delta of directories does not depend on the order of the files" )
        try
        {
            TGupPackReaderPtr base = OpenPack( cdc1, &policy1 );
            TGupPackReaderPtr result = OpenPack( cdc2, &policy1 );
            CGupPackPackRootSource baseRoot( base, "base" );
            CGupPackPackRootSource resultRoot( result, "result" );
            CGupPackDeltaSettings serial = DeltaSettings( keys, true, false );
            serial.SetUseWorkers( false );
            const CORE::CString serialPath = CORE::CombinePath( dir, "serial.guppackdelta" );
            ASSERT_TRUE( Generate( baseRoot, resultRoot, serial, serialPath ).ok );
            CORE::CDynamicBuffer first, second;
            ASSERT_TRUE( ReadFileBytes( serialPath, first ) && ReadFileBytes( CORE::CombinePath( dir, "cdc.guppackdelta" ), second ) );
            ASSERT_TRUE( first == second );

            // directories with workers and without
            CGupPackNativeRootSource a1( dirV1 ), b1( dirV2 ), a2( dirV1 ), b2( dirV2 );
            CGupPackDeltaSettings withWorkers = DeltaSettings( keys, true, false );
            withWorkers.GetBuilder().SetBlockSizeLog2( 14 );
            CGupPackDeltaSettings withoutWorkers = withWorkers;
            withoutWorkers.SetUseWorkers( false );
            withoutWorkers.GetBuilder().SetUseWorkers( false );
            ASSERT_TRUE( Generate( a1, b1, withWorkers, CORE::CombinePath( dir, "w1.guppackdelta" ) ).ok );
            ASSERT_TRUE( Generate( a2, b2, withoutWorkers, CORE::CombinePath( dir, "w2.guppackdelta" ) ).ok );
            CORE::CDynamicBuffer third, fourth;
            ASSERT_TRUE( ReadFileBytes( CORE::CombinePath( dir, "w1.guppackdelta" ), third ) && ReadFileBytes( CORE::CombinePath( dir, "w2.guppackdelta" ), fourth ) );
            ASSERT_TRUE( third == fourth );
            ASSERT_TRUE( third.GetDataSize() > 100000 );

            // a sink that does not hand out the first volume makes the generation fail cleanly
            CGupPackSingleFileSink sink( CORE::CombinePath( dir, "sink.guppackdelta" ) );
            ASSERT_TRUE( sink.CreateVolume( 0 ).IsNULL() == false );
            ASSERT_TRUE( sink.CreateVolume( 1 ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( dir, true );
    CGupPackWorkers::Deinstance();
}
