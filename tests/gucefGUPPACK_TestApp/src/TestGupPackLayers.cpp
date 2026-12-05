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

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#include "gucefGUPPACK_CGupPackLayerChain.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H
#include "gucefGUPPACK_CGupPackCompactor.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#include "gucefGUPPACK_CGupPackDeltaApplier.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#include "gucefGUPPACK_CGupPackDeltaWriter.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#include "gucefGUPPACK_CGupPackPackVersion.h"
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPackUpdateFixture.h"
#include "TestGupPackLayers.h"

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
using namespace GUPPACKFIXTURE;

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

/** the content of the merged tree in the form of SnapshotOfRoot(): every file is read through the layers */
static CORE::CString
SnapshotOfChain( const CGupPackLayerChain& chain )
{
    GUCEF::map< CORE::CString, CORE::CString > lines;
    for ( UInt32 i = 0; i < chain.GetEntryCount(); ++i )
    {
        const CGupPackLayerEntry& entry = chain.GetEntry( i );
        if ( entry.GetDirectory() )
        {
            lines[ entry.GetPath() ] = "directory";
            continue;
        }
        CORE::CString refusal;
        CORE::IOAccessPtr file = chain.OpenFile( i, &refusal );
        if ( file.IsNULL() )
            return "CANNOT OPEN " + entry.GetPath() + ": " + refusal;
        CORE::CDynamicBuffer bytes;
        bytes.Append( *file );
        if ( bytes.GetDataSize() != entry.GetSize() )
            return "SIZE DIFFERS " + entry.GetPath();
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
        lines[ entry.GetPath() ] = CORE::UInt64ToString( bytes.GetDataSize() ) + " " + HexText( digest, 32 );
    }
    CORE::CString text;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator l = lines.begin(); l != lines.end(); ++l )
        text += (*l).first + " " + (*l).second + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

/** a chain of a pack and the deltas of the layers, in order; false with the reason when the chain does not hold */
static bool
MakeChain( CGupPackLayerChain& chain, const CORE::CString& pack, const GUCEF::vector< CORE::CString >& deltas, const CGupPackTrustPolicy& policy, CORE::CString& error )
{
    TGupPackReaderPtr base = OpenPack( pack, &policy );
    if ( base.IsNULL() || !chain.SetBase( base, false ) )
    {
        error = "the base: " + chain.GetErrorMessage();
        return false;
    }
    for ( size_t i = 0; i < deltas.size(); ++i )
    {
        TGupPackDeltaReaderPtr delta = LoadDelta( deltas[ i ], policy );
        if ( delta.IsNULL() )
        {
            error = "a delta cannot be loaded: " + deltas[ i ];
            return false;
        }
        if ( !chain.AddLayer( delta ) )
        {
            error = chain.GetErrorMessage();
            return false;
        }
    }
    if ( !chain.Build() )
    {
        error = chain.GetErrorMessage();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static GUCEF::vector< CORE::CString >
Paths( const CORE::CString& a = CORE::CString::Empty, const CORE::CString& b = CORE::CString::Empty, const CORE::CString& c = CORE::CString::Empty )
{
    GUCEF::vector< CORE::CString > paths;
    if ( !a.IsNULLOrEmpty() ) paths.push_back( a );
    if ( !b.IsNULLOrEmpty() ) paths.push_back( b );
    if ( !c.IsNULLOrEmpty() ) paths.push_back( c );
    return paths;
}

/*-------------------------------------------------------------------------*/

/** a work directory with the base pack and the delta packs of the layers in it, for the tests that change them */
struct SInstalled
{
    CORE::CString directory;
    CORE::CString pack;
    GUCEF::vector< CORE::CString > layers;
};

static SInstalled
Install( const SVersions& v, const CORE::CString& directory, bool fromDirectories, UInt32 layerCount )
{
    SInstalled installed;
    installed.directory = directory;
    installed.pack = CORE::CombinePath( directory, "game.guppack" );
    CORE::DeleteDir( directory, true );
    CORE::CreateDirs( directory );
    CopyPackFiles( v.packs[ 0 ], installed.pack );
    for ( UInt32 i = 0; i < layerCount; ++i )
    {
        const CORE::CString path = CORE::CombinePath( directory, "layer" + CORE::UInt32ToString( i + 1 ) + ".guppackdelta" );
        CORE::CDynamicBuffer bytes;
        ReadFileBytes( fromDirectories ? v.dirDeltas[ i ] : v.packDeltas[ i ], bytes );
        WriteFileBytes( path, bytes );
        installed.layers.push_back( path );
    }
    return installed;
}

/*-------------------------------------------------------------------------*/

/** ends the update at one step of its journal */
class CCrashObserver : public IGupPackUpdateObserver
{
    public:

    CCrashObserver( UInt32 stopAt ) : m_stopAt( stopAt ) {}

    virtual bool OnJournalStep( UInt32 step, const CORE::CString& description ) GUCEF_VIRTUAL_OVERRIDE
    {
        return step != m_stopAt;
    }

    private:

    UInt32 m_stopAt;
};

/*-------------------------------------------------------------------------*/

/** a hand made delta with one instruction for a path, unsigned, for the version that a pack is */
static bool
WriteHandMadeDelta( const CORE::CString& path, const CGupPackVersionId& base, CGupPackDeltaFormat::EOperation operation, const CORE::CString& name, bool directory, UInt64 baseSize )
{
    CGupPackVersionId result = base;
    result.SetGeneration( base.GetGeneration() + 1 );
    UInt8 fake[ 32 ];
    memset( fake, 9, sizeof( fake ) );
    result.SetKind( GUPPACK_VERSION_CONTENT_CATALOG );
    result.SetDigest( fake );
    CORE::CFileAccess output( path, "wb" );
    CGupPackSecuritySettings security;
    security.SetSign( false );
    CGupPackDeltaWriter writer( output, security );
    writer.SetVersions( base, result );
    writer.SetChunking( false, 14, 0, 0, 0 );
    if ( !writer.Begin() )
        return false;
    CGupPackDeltaEntry entry;
    entry.SetName( name );
    entry.SetOperation( operation );
    entry.SetDirectory( directory );
    entry.SetBaseSize( baseSize );
    entry.SetFirstBlockRef( writer.GetBlockRefCount() );
    return writer.AddEntry( entry ) && writer.Finish();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackLayerTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack layer and compaction TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackLayers" );

    const bool zlibPluginLoaded = LoadPlugin( "codecspluginZLIB" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );

    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefGUPPACK_Layers" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );

    SVersions v;
    bool built = false;
    if ( cryptoPluginLoaded && v.keys.ready )
        built = BuildVersions( v, CORE::CombinePath( dir, "fixture" ) );

    // ------------------------------------------------------------------------------------------------
    // the merged tree
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A pack with three delta packs over it is one tree: the files of the last version, whiteouts for what was deleted, and the directories of the layers" )
        try
        {
            ASSERT_TRUE( built );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, v.packs[ 0 ], Paths( v.packDeltas[ 0 ], v.packDeltas[ 1 ], v.packDeltas[ 2 ] ), v.policy, error ) );
            ASSERT_TRUE( chain.GetLayerCount() == 3 && chain.IsBuilt() );
            ASSERT_TRUE( SnapshotOfChain( chain ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );

            // the identity of the tree is that of the version of the top layer
            ASSERT_TRUE( chain.GetTopVersion().IsSameVersion( chain.GetLayer( 2 )->GetResultVersion() ) );
            ASSERT_TRUE( chain.GetBaseVersion().GetGeneration() == 1 && chain.GetTopVersion().GetGeneration() == 4 );

            // whiteouts: what a layer deleted is not in the tree, whatever layer below holds it
            UInt32 index = 0;
            ASSERT_FALSE( chain.FindEntry( "data/keep.bin", index ) );          // deleted by the layer 3
            ASSERT_FALSE( chain.FindEntry( "new/added.bin", index ) );          // added by the layer 1, deleted by the layer 3
            ASSERT_FALSE( chain.FindEntry( "emptyA", index ) );                 // an empty directory that the layer 2 deleted
            ASSERT_FALSE( chain.GetTree().DirectoryExists( "new" ) );

            // a path that was deleted by one layer and added again by a later one is the later content
            ASSERT_TRUE( chain.FindEntry( "old/gone.txt", index ) );
            ASSERT_TRUE( chain.GetEntry( index ).GetLayer() == 2 );
            ASSERT_TRUE( chain.GetTree().DirectoryExists( "old" ) );

            // directories that hold nothing are entries of their own, directories that hold files follow from their paths
            ASSERT_TRUE( chain.FindEntry( "emptyB", index ) && chain.GetEntry( index ).GetDirectory() );
            ASSERT_TRUE( chain.GetTree().DirectoryExists( "sub/deep" ) && chain.GetTree().DirectoryExists( "docs" ) );
            ASSERT_FALSE( chain.FindEntry( "sub", index ) );

            // where the content comes from: the layer that has the last version of the file
            ASSERT_TRUE( chain.FindEntry( "data/big.bin", index ) && chain.GetEntry( index ).GetLayer() == 1 );
            ASSERT_TRUE( chain.FindEntry( "docs/readme.txt", index ) && chain.GetEntry( index ).GetLayer() == 2 );
            ASSERT_TRUE( chain.FindEntry( "tail.txt", index ) && chain.GetEntry( index ).GetLayer() == 3 );
            ASSERT_TRUE( chain.FindEntry( "sub/deep/x.txt", index ) && chain.GetEntry( index ).GetLayer() == 3 );
            ASSERT_TRUE( chain.GetEntry( index ).GetSize() == 2500 );
            ASSERT_TRUE( chain.FindEntry( "docs/readme.txt", index ) && chain.GetEntry( index ).GetHasModificationTime() && chain.GetEntry( index ).GetModificationTimeMs() == 1000 );

            // the children of a directory as the tree lists them
            const CGupPackDirectoryTree::TChildVector* top = chain.GetTree().GetChildren( "" );
            ASSERT_TRUE( top != GUCEF_NULL && top->size() >= 5 );
            const CGupPackDirectoryTree::TChildVector* docs = chain.GetTree().GetChildren( "docs" );
            ASSERT_TRUE( docs != GUCEF_NULL && docs->size() == 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Layers that were made from directories bind to the content of the pack below them, and give the same tree" )
        try
        {
            ASSERT_TRUE( built );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, v.packs[ 0 ], Paths( v.dirDeltas[ 0 ], v.dirDeltas[ 1 ], v.dirDeltas[ 2 ] ), v.policy, error ) );
            ASSERT_TRUE( SnapshotOfChain( chain ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
            ASSERT_TRUE( chain.GetTopVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
            // the first layer was bound to the base by its content, not by its signed root
            ASSERT_TRUE( chain.GetBaseVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );

            // and with two layers only the tree is the version of the second
            CGupPackLayerChain two;
            ASSERT_TRUE( MakeChain( two, v.packs[ 0 ], Paths( v.dirDeltas[ 0 ], v.dirDeltas[ 1 ] ), v.policy, error ) );
            ASSERT_TRUE( SnapshotOfChain( two ) == SnapshotOfDirectory( v.dirs[ 2 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Every layer is checked against the version below it: a layer out of order, twice, missing, of another pack or for another content is refused" )
        try
        {
            ASSERT_TRUE( built );
            CORE::CString error;

            // a layer that applies to the second version, on the first
            {
                CGupPackLayerChain chain;
                ASSERT_FALSE( MakeChain( chain, v.packs[ 0 ], Paths( v.packDeltas[ 1 ] ), v.policy, error ) );
                ASSERT_FALSE( error.IsNULLOrEmpty() );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "layer 2 on the base: " << error );
            }
            // a layer is not laid twice, and the order of the chain is the order of the versions
            {
                CGupPackLayerChain chain;
                ASSERT_FALSE( MakeChain( chain, v.packs[ 0 ], Paths( v.packDeltas[ 0 ], v.packDeltas[ 0 ] ), v.policy, error ) );
                CGupPackLayerChain swapped;
                ASSERT_FALSE( MakeChain( swapped, v.packs[ 0 ], Paths( v.packDeltas[ 1 ], v.packDeltas[ 0 ] ), v.policy, error ) );
                CGupPackLayerChain gap;
                ASSERT_FALSE( MakeChain( gap, v.packs[ 0 ], Paths( v.packDeltas[ 0 ], v.packDeltas[ 2 ] ), v.policy, error ) );
                ASSERT_FALSE( error.IsNULLOrEmpty() );
            }
            // the delta of the second to the third version on a base of the second version works, and the first one on it does not
            {
                CGupPackLayerChain chain;
                ASSERT_TRUE( MakeChain( chain, v.packs[ 1 ], Paths( v.packDeltas[ 1 ], v.packDeltas[ 2 ] ), v.policy, error ) );
                ASSERT_TRUE( SnapshotOfChain( chain ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
                CGupPackLayerChain wrong;
                ASSERT_FALSE( MakeChain( wrong, v.packs[ 1 ], Paths( v.packDeltas[ 0 ] ), v.policy, error ) );
            }
            // a layer of another pack
            {
                SKeys other;
                const CORE::CString otherPack = CORE::CombinePath( dir, "otherpack.guppack" );
                CGupPackBuilderSettings settings = PackSettings( other, 1, 14 );
                settings.SetPackId( other.otherPackId );
                ASSERT_TRUE( BuildPackFiles( otherPack, settings, v.files[ 0 ], v.empty[ 0 ] ) );
                CGupPackLayerChain chain;
                ASSERT_FALSE( MakeChain( chain, otherPack, Paths( v.packDeltas[ 0 ] ), v.policy, error ) );
                ASSERT_FALSE( error.IsNULLOrEmpty() );
            }
            // a chain has a base before it has layers
            {
                CGupPackLayerChain chain;
                TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
                ASSERT_FALSE( chain.AddLayer( delta ) );
                ASSERT_FALSE( chain.Build() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A layer that adds what the version below has, or deletes or changes what it does not have, is not merged" )
        try
        {
            ASSERT_TRUE( built );
            TGupPackReaderPtr base = OpenPack( v.packs[ 0 ], &v.policy );
            ASSERT_FALSE( base.IsNULL() );
            CGupPackVersionId baseVersion;
            CORE::CString error;
            ASSERT_TRUE( CGupPackPackVersion::Resolve( base, "base", false, baseVersion, error ) );

            const CGupPackDeltaFormat::EOperation operations[] = { CGupPackDeltaFormat::OpAdd, CGupPackDeltaFormat::OpDelete, CGupPackDeltaFormat::OpChange, CGupPackDeltaFormat::OpAttributes, CGupPackDeltaFormat::OpDelete, CGupPackDeltaFormat::OpAdd };
            const char* names[] = { "docs/readme.txt", "none/there.txt", "none/there.txt", "none/there.txt", "docs", "docs/readme.txt/inner" };
            const bool directories[] = { false, false, false, false, true, false };
            CGupPackTrustPolicy open;
            for ( UInt32 i = 0; i < 6; ++i )
            {
                const CORE::CString path = CORE::CombinePath( dir, "hand" + CORE::UInt32ToString( i ) + ".guppackdelta" );
                ASSERT_TRUE( WriteHandMadeDelta( path, baseVersion, operations[ i ], names[ i ], directories[ i ], 0 ) );
                TGupPackDeltaReaderPtr delta( GUCEF_NEW CGupPackDeltaReader() );
                ASSERT_TRUE( delta->LoadFromFile( TGupPackFileAccessPtr(), path, &open ) );
                CGupPackLayerChain chain;
                ASSERT_TRUE( chain.SetBase( base, false ) );
                ASSERT_TRUE( chain.AddLayer( delta ) );
                ASSERT_FALSE( chain.Build() );
                ASSERT_FALSE( chain.IsBuilt() );
                ASSERT_FALSE( chain.GetErrorMessage().IsNULLOrEmpty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A read that crosses the blocks of different layers gives the bytes of the last version, at any position and with any seek" )
        try
        {
            ASSERT_TRUE( built );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, v.packs[ 0 ], Paths( v.packDeltas[ 0 ], v.packDeltas[ 1 ], v.packDeltas[ 2 ] ), v.policy, error ) );
            UInt32 index = 0;
            ASSERT_TRUE( chain.FindEntry( "data/big.bin", index ) );
            CORE::IOAccessPtr file = chain.OpenFile( index );
            ASSERT_FALSE( file.IsNULL() );
            const CORE::CDynamicBuffer& expected = v.files[ 3 ][ 1 ].data;
            ASSERT_TRUE( v.files[ 3 ][ 1 ].path == "data/big.bin" );
            ASSERT_TRUE( file->GetSize() == expected.GetDataSize() );
            const UInt32 positions[] = { 0, 1, 16383, 16384, 100000, 262144 - 7, 299990, 310000, expected.GetDataSize() - 5 };
            for ( UInt32 p = 0; p < 9; ++p )
            {
                ASSERT_TRUE( 0 == file->Setpos( positions[ p ] ) );
                UInt8 buffer[ 40 ];
                const UInt32 want = expected.GetDataSize() - positions[ p ] < 40 ? expected.GetDataSize() - positions[ p ] : 40;
                ASSERT_TRUE( want == file->Read( buffer, 1, 40 ) );
                ASSERT_TRUE( 0 == memcmp( buffer, static_cast< const UInt8* >( expected.GetConstBufferPtr() ) + positions[ p ], want ) );
            }

            // a file of the base that no layer touched is read from the base pack
            ASSERT_TRUE( chain.FindEntry( "docs/readme.txt", index ) );
            CORE::IOAccessPtr readme = chain.OpenFile( index );
            CORE::CDynamicBuffer all;
            all.Append( *readme );
            ASSERT_TRUE( all == v.files[ 3 ][ 0 ].data );

            // the entries that are not files have no content
            CORE::CString refusal;
            ASSERT_TRUE( chain.FindEntry( "emptyB", index ) );
            ASSERT_TRUE( chain.OpenFile( index, &refusal ).IsNULL() && !refusal.IsNULLOrEmpty() );
            ASSERT_TRUE( chain.OpenFile( 100000, &refusal ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the policy of the compaction
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: The policy compacts when a threshold that is switched on is exceeded, says which, and never compacts a chain that has no layers" )
        try
        {
            CGupPackLayerMetrics metrics;
            metrics.SetLayerCount( 4 );
            metrics.SetBaseBytes( 1000 );
            metrics.SetDeltaBytes( 200 );
            metrics.SetReplacedBytes( 100 );
            metrics.SetChangedFileCount( 10 );
            metrics.SetChangedBlockCount( 100 );
            metrics.SetBlocksOutsideBase( 40 );
            metrics.SetLayersTouchedTotal( 20 );
            ASSERT_TRUE( metrics.GetInstalledBytes() == 1200 );
            ASSERT_TRUE( metrics.GetDeltaPercentOfBase() == 20 && metrics.GetReplacedPercentOfBase() == 10 );
            ASSERT_TRUE( metrics.GetOutsideBasePercent() == 40 && metrics.GetReadAmplificationHundredths() == 200 );

            CGupPackCompactionDecision decision;
            CGupPackCompactionPolicy policy;                // the defaults: 8 layers, 50% delta, 30% replaced
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );
            ASSERT_TRUE( decision.GetThresholdsExceeded() == 0 && !decision.GetReason().IsNULLOrEmpty() );

            policy.SetMaxLayerCount( 3 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() && decision.GetThresholdsExceeded() == 1 );
            ASSERT_TRUE( decision.GetMetrics().GetLayerCount() == 4 );
            policy.SetMaxLayerCount( 4 );                   // the number itself is not more than it
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );
            policy.SetMaxLayerCount( 0 );                   // switched off
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            policy.SetMaxDeltaPercentOfBase( 19 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            policy.SetMaxDeltaPercentOfBase( 20 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            policy.SetMaxReplacedPercentOfBase( 5 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            policy.SetMaxReplacedPercentOfBase( 30 );

            policy.SetMaxOutsideBasePercent( 39 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            policy.SetMaxOutsideBasePercent( 40 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            policy.SetMaxReadAmplificationHundredths( 150 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            policy.SetMaxReadAmplificationHundredths( 200 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            // a measured mount time, which only counts when the caller measured one
            policy.SetMaxMountMilliseconds( 500 );
            policy.Evaluate( metrics, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );
            policy.Evaluate( metrics, 501, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            policy.Evaluate( metrics, 500, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            // several thresholds are exceeded together
            policy.SetMaxLayerCount( 2 );
            policy.SetMaxDeltaPercentOfBase( 10 );
            policy.Evaluate( metrics, 900, decision );
            ASSERT_TRUE( decision.GetShouldCompact() && decision.GetThresholdsExceeded() == 3 );

            // nothing to compact
            CGupPackLayerMetrics none;
            policy.Evaluate( none, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );
            ASSERT_TRUE( CGupPackLayerMetrics().GetDeltaPercentOfBase() == 0 && CGupPackLayerMetrics().GetReadAmplificationHundredths() == 100 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The figures of a real chain are the layers, the sizes of the files, the blocks that lie outside the base and the layers that a read touches" )
        try
        {
            ASSERT_TRUE( built );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, v.packs[ 0 ], Paths( v.packDeltas[ 0 ], v.packDeltas[ 1 ], v.packDeltas[ 2 ] ), v.policy, error ) );
            CGupPackLayerMetrics metrics;
            chain.GetMetrics( metrics );
            ASSERT_TRUE( metrics.GetLayerCount() == 3 );
            CORE::CDynamicBuffer sizeProbe;
            UInt64 deltaTotal = 0;
            for ( UInt32 i = 0; i < 3; ++i )
            {
                ReadFileBytes( v.packDeltas[ i ], sizeProbe );
                deltaTotal += sizeProbe.GetDataSize();
            }
            ASSERT_TRUE( metrics.GetDeltaBytes() == deltaTotal );
            ReadFileBytes( v.packs[ 0 ], sizeProbe );
            ASSERT_TRUE( metrics.GetBaseBytes() == sizeProbe.GetDataSize() );
            ASSERT_TRUE( metrics.GetReplacedBytes() > 0 );
            ASSERT_TRUE( metrics.GetChangedFileCount() >= 4 && metrics.GetChangedFileCount() <= metrics.GetFileCount() );
            ASSERT_TRUE( metrics.GetChangedBlockCount() > 0 && metrics.GetBlocksOutsideBase() > 0 && metrics.GetBlocksOutsideBase() <= metrics.GetChangedBlockCount() );
            ASSERT_TRUE( metrics.GetReadAmplificationHundredths() >= 100 && metrics.GetReadAmplificationHundredths() <= 400 );

            CGupPackCompactionDecision decision;
            CGupPackCompactionPolicy policy;
            policy.SetMaxLayerCount( 2 );
            CGupPackCompactor::Evaluate( chain, policy, 0, decision );
            ASSERT_TRUE( decision.GetShouldCompact() );
            CGupPackCompactionPolicy relaxed;
            relaxed.SetMaxLayerCount( 0 );
            relaxed.SetMaxDeltaPercentOfBase( 0 );
            relaxed.SetMaxReplacedPercentOfBase( 0 );
            CGupPackCompactor::Evaluate( chain, relaxed, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );

            // a chain with no layers is not compacted
            CGupPackLayerChain bare;
            ASSERT_TRUE( MakeChain( bare, v.packs[ 0 ], GUCEF::vector< CORE::CString >(), v.policy, error ) );
            CGupPackCompactor::Evaluate( bare, policy, 0, decision );
            ASSERT_FALSE( decision.GetShouldCompact() );
            ASSERT_TRUE( SnapshotOfChain( bare ) == SnapshotOfDirectory( v.dirs[ 0 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the compaction
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: Reassembling the layers gives the signed pack of the top version, with the signature of its publisher, and the delta of the next version applies to it" )
        try
        {
            ASSERT_TRUE( built );
            SInstalled installed = Install( v, CORE::CombinePath( dir, "compact1" ), false, 3 );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, installed.pack, installed.layers, v.policy, error ) );
            const CGupPackVersionId top = chain.GetTopVersion();

            CGupPackCompactionSettings settings;
            CGupPackUpdateSettings update;
            update.SetPolicy( v.policy );
            settings.SetUpdate( update );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackCompactor::Compact( chain, installed.pack, "", installed.layers, settings, outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() && outcome.GetFailure() == GUPPACK_UPDATE_OK );
            ASSERT_TRUE( outcome.GetInstalledVersion().IsSameVersion( top ) );

            // the delta packs are gone, the pack is the top version, bit for bit its signed root
            for ( size_t i = 0; i < installed.layers.size(); ++i )
                ASSERT_FALSE( CORE::FileExists( installed.layers[ i ] ) );
            ASSERT_TRUE( NoWorkFiles( installed.pack ) );
            TGupPackReaderPtr compacted = OpenPack( installed.pack, &v.policy );
            ASSERT_FALSE( compacted.IsNULL() );
            UInt8 digest[ 32 ], published[ 32 ];
            ASSERT_TRUE( compacted->GetIndex().GetRootDigest( digest ) );
            TGupPackReaderPtr top4 = OpenPack( v.packs[ 3 ], &v.policy );
            ASSERT_TRUE( top4->GetIndex().GetRootDigest( published ) );
            ASSERT_TRUE( 0 == memcmp( digest, published, 32 ) );
            ASSERT_TRUE( SnapshotOfPack( installed.pack, &v.policy ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
            compacted.Unlink();
            top4.Unlink();

            // a version above it, made by the publisher from its own version 4, applies to the compacted pack
            TFiles next = v.files[ 3 ];
            AddFile( next, "newer/file.bin", MakeRandom( 40000, 55 ) );
            TNames nextEmpty = v.empty[ 3 ];
            const CORE::CString nextPack = CORE::CombinePath( dir, "compact1_v5.guppack" );
            const CORE::CString nextDir = CORE::CombinePath( dir, "compact1_v5" );
            const CORE::CString nextDelta = CORE::CombinePath( dir, "compact1_p45.guppackdelta" );
            ASSERT_TRUE( BuildPackFiles( nextPack, PackSettings( v.keys, 5, 14 ), next, nextEmpty ) );
            ASSERT_TRUE( WriteDirectory( nextDir, next, nextEmpty ) );
            {
                TGupPackReaderPtr base = OpenPack( v.packs[ 3 ], &v.policy ), result = OpenPack( nextPack, &v.policy );
                CGupPackPackRootSource baseRoot( base, "v4" ), resultRoot( result, "v5" );
                ASSERT_TRUE( MakeDelta( baseRoot, resultRoot, DeltaSettings( v.keys, 4 ), nextDelta ) );
            }
            TGupPackDeltaReaderPtr delta = LoadDelta( nextDelta, v.policy );
            CGupPackUpdateSettings applySettings;
            applySettings.SetPolicy( v.policy );
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, installed.pack, "", applySettings, outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() );
            ASSERT_TRUE( SnapshotOfPack( installed.pack, &v.policy ) == SnapshotOfDirectory( nextDir ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The pack that a compaction makes in a new place leaves the base and the layers where they are" )
        try
        {
            ASSERT_TRUE( built );
            SInstalled installed = Install( v, CORE::CombinePath( dir, "compact2" ), false, 3 );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, installed.pack, installed.layers, v.policy, error ) );
            const CORE::CString before = FileBytesDigest( installed.pack );
            const CORE::CString output = CORE::CombinePath( installed.directory, "out/compacted.guppack" );
            CGupPackCompactionSettings settings;
            CGupPackUpdateSettings update;
            update.SetPolicy( v.policy );
            settings.SetUpdate( update );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackCompactor::Compact( chain, installed.pack, output, installed.layers, settings, outcome ) && outcome.GetSuccess() );
            ASSERT_TRUE( FileBytesDigest( installed.pack ) == before );
            for ( size_t i = 0; i < installed.layers.size(); ++i )
                ASSERT_TRUE( CORE::FileExists( installed.layers[ i ] ) );
            ASSERT_TRUE( SnapshotOfPack( output, &v.policy ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Layers that were made from directories are rebuilt through the builder, signed with the key of the caller, with the content and the content identity of the top version" )
        try
        {
            ASSERT_TRUE( built );
            SInstalled installed = Install( v, CORE::CombinePath( dir, "compact3" ), true, 3 );
            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, installed.pack, installed.layers, v.policy, error ) );
            const CGupPackVersionId top = chain.GetTopVersion();
            ASSERT_TRUE( top.GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );

            // the top layer has no signed index to reassemble: the automatic mode rebuilds, and a rebuild is refused as a reassembly
            {
                CGupPackCompactionSettings forced;
                CGupPackUpdateSettings update;
                update.SetPolicy( v.policy );
                forced.SetUpdate( update );
                forced.SetMode( GUPPACK_COMPACT_REASSEMBLE );
                CGupPackUpdateOutcome refused;
                ASSERT_FALSE( CGupPackCompactor::Compact( chain, installed.pack, "", installed.layers, forced, refused ) );
                ASSERT_TRUE( refused.GetFailure() == GUPPACK_UPDATE_DELTA_REFUSED );
                ASSERT_TRUE( CORE::FileExists( installed.layers[ 0 ] ) );
            }

            CGupPackCompactionSettings settings;
            CGupPackUpdateSettings update;
            update.SetPolicy( v.policy );
            settings.SetUpdate( update );
            CGupPackBuilderSettings builder;
            builder.GetSecurity().SetSign( true );
            builder.GetSecurity().SetSigningSeed( v.keys.seed );
            builder.GetSecurity().SetChannel( 1 );
            builder.GetSecurity().SetClaimedProfile( 1 );
            settings.SetBuilder( builder );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackCompactor::Compact( chain, installed.pack, "", installed.layers, settings, outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() );
            for ( size_t i = 0; i < installed.layers.size(); ++i )
                ASSERT_FALSE( CORE::FileExists( installed.layers[ i ] ) );
            ASSERT_TRUE( NoWorkFiles( installed.pack ) );

            // the content is the top version, the pack is signed and verifies, the generation is that of the top layer
            ASSERT_TRUE( SnapshotOfPack( installed.pack, &v.policy ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
            TGupPackReaderPtr compacted = OpenPack( installed.pack, &v.policy );
            ASSERT_FALSE( compacted.IsNULL() && !compacted->GetIndex().IsVerified() );
            ASSERT_TRUE( compacted->GetIndex().GetHeader().generation == 4 );
            ASSERT_TRUE( 0 == memcmp( compacted->GetIndex().GetHeader().packId, v.keys.packId, 16 ) );

            // its signed root is a new one, its content identity is that of the top version, and so a delta that names the version by its content applies to it
            CGupPackVersionId signedIdentity, contentIdentity;
            ASSERT_TRUE( CGupPackPackVersion::Resolve( compacted, "compacted", false, signedIdentity, error ) );
            ASSERT_TRUE( CGupPackPackVersion::ResolveCatalog( compacted, "compacted", false, contentIdentity, error ) );
            ASSERT_TRUE( signedIdentity.GetKind() == GUPPACK_VERSION_SIGNED_ROOT );
            ASSERT_TRUE( contentIdentity.IsSameVersion( top ) );
            TGupPackDeltaReaderPtr lastDirDelta = LoadDelta( v.dirDeltas[ 2 ], v.policy );
            ASSERT_TRUE( 0 == memcmp( lastDirDelta->GetResultVersion().GetDigest(), contentIdentity.GetDigest(), 32 ) );

            // a layer that was made for the content of the version below the top one is refused for the rebuilt pack, which is the version of the top
            CGupPackVersionId matched;
            CORE::CString reason;
            TGupPackDeltaReaderPtr earlier = LoadDelta( v.dirDeltas[ 1 ], v.policy );
            ASSERT_TRUE( CGupPackPackVersion::Match( *earlier.GetPointerAlways(), compacted, "compacted", false, matched, reason ) != CGupPackDeltaReader::BASE_OK );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A rebuild keeps the chunking, the block size and the compression of the base pack unless they are overridden" )
        try
        {
            ASSERT_TRUE( built && zlibPluginLoaded );
            const CORE::CString work = CORE::CombinePath( dir, "compact4" );
            CORE::DeleteDir( work, true );
            CORE::CreateDirs( work );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );

            // a base of content defined blocks of 16 KiB on average, compressed by block
            CGupPackBuilderSettings baseSettings = PackSettings( v.keys, 1, 14 );
            baseSettings.SetChunkingMode( GUPPACK_CHUNKING_CONTENT_DEFINED );
            {
                CORE::CFileAccess output( pack, "wb" );
                CGupPackBuilder builder( output, baseSettings );
                for ( size_t i = 0; i < v.files[ 0 ].size(); ++i )
                {
                    CGupPackEntrySettings entry;
                    entry.SetScope( GUPPACK_SCOPE_BLOCK );
                    entry.SetModificationTimeMs( v.files[ 0 ][ i ].modified );
                    ASSERT_TRUE( builder.AddEntry( v.files[ 0 ][ i ].path, v.files[ 0 ][ i ].data.GetConstBufferPtr(), v.files[ 0 ][ i ].data.GetDataSize(), entry ) );
                }
                for ( size_t i = 0; i < v.empty[ 0 ].size(); ++i )
                    ASSERT_TRUE( builder.AddDirectory( v.empty[ 0 ][ i ] ) );
                ASSERT_TRUE( builder.Finish() );
            }
            // the delta to the directory of the second version inherits what the pack has
            const CORE::CString deltaPath = CORE::CombinePath( work, "layer1.guppackdelta" );
            {
                TGupPackReaderPtr base = OpenPack( pack, &v.policy );
                ASSERT_FALSE( base.IsNULL() );
                CGupPackPackRootSource baseRoot( base, "base" );
                CGupPackNativeRootSource resultRoot( v.dirs[ 1 ] );
                CGupPackDeltaSettings deltaSettings = DeltaSettings( v.keys, 1 );
                deltaSettings.GetBuilder().SetBlockSizeLog2( 14 );
                ASSERT_TRUE( MakeDelta( baseRoot, resultRoot, deltaSettings, deltaPath ) );
            }

            for ( UInt32 variant = 0; variant < 2; ++variant )
            {
                const CORE::CString target = CORE::CombinePath( work, "rebuilt" + CORE::UInt32ToString( variant ) + ".guppack" );
                CGupPackLayerChain chain;
                CORE::CString error;
                ASSERT_TRUE( MakeChain( chain, pack, Paths( deltaPath ), v.policy, error ) );
                const UInt32 baseNominal = chain.GetBase()->GetIndex().GetNominalBlockSize();
                CGupPackCompactionSettings settings;
                CGupPackUpdateSettings update;
                update.SetPolicy( v.policy );
                settings.SetUpdate( update );
                CGupPackBuilderSettings builder;
                builder.GetSecurity().SetSign( true );
                builder.GetSecurity().SetSigningSeed( v.keys.seed );
                builder.GetSecurity().SetChannel( 1 );
                if ( variant == 1 )
                {
                    // overridden: fixed blocks of the default size and no compression
                    builder.SetChunkingMode( GUPPACK_CHUNKING_FIXED );
                    builder.SetBlockSizeLog2( 16 );
                    CGupPackEntrySettings plain;
                    plain.SetScope( GUPPACK_SCOPE_NONE );
                    settings.SetOverrideChunking( true );
                    settings.SetOverrideCompression( true );
                    settings.SetEntryDefaults( plain );
                }
                settings.SetBuilder( builder );
                CGupPackUpdateOutcome outcome;
                ASSERT_TRUE( CGupPackCompactor::Compact( chain, pack, target, GUCEF::vector< CORE::CString >(), settings, outcome ) );
                ASSERT_TRUE( outcome.GetSuccess() );
                ASSERT_TRUE( SnapshotOfPack( target, &v.policy ) == SnapshotOfDirectory( v.dirs[ 1 ] ) );
                TGupPackReaderPtr rebuilt = OpenPack( target, &v.policy );
                ASSERT_FALSE( rebuilt.IsNULL() );
                UInt32 compressed = 0;
                for ( UInt32 e = 0; e < rebuilt->GetIndex().GetEntryCount(); ++e )
                    if ( 0 != ( rebuilt->GetIndex().GetEntry( e ).flags & CGupPackFormat::EntryFlagCompressed ) )
                        ++compressed;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "rebuild variant " << variant << ": cdc " << (UInt32) rebuilt->GetIndex().HasVariableBlocks() << ", nominal " << rebuilt->GetIndex().GetNominalBlockSize() << ", base nominal " << baseNominal );
                if ( variant == 0 )
                {
                    ASSERT_TRUE( rebuilt->GetIndex().HasVariableBlocks() );
                    ASSERT_TRUE( rebuilt->GetIndex().GetNominalBlockSize() == 16384 );
                    ASSERT_TRUE( compressed > 0 );
                }
                else
                {
                    ASSERT_FALSE( rebuilt->GetIndex().HasVariableBlocks() );
                    ASSERT_TRUE( rebuilt->GetIndex().GetNominalBlockSize() == 65536 );
                    ASSERT_TRUE( compressed == 0 );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A rebuild of a pack with sealed blocks keeps it protected, with the content key of the policy, and the result needs that key to be read" )
        try
        {
            ASSERT_TRUE( built );
            UInt8 contentKey[ 32 ], keyId[ 16 ], domainId[ 16 ];
            for ( int i = 0; i < 32; ++i )
                contentKey[ i ] = (UInt8) ( 180 - i );
            for ( int i = 0; i < 16; ++i )
            {
                keyId[ i ] = (UInt8) ( 3 + i );
                domainId[ i ] = (UInt8) ( 60 + i );
            }
            CGupPackStaticKeyProvider provider;
            provider.AddKey( keyId, domainId, 1, contentKey );
            CGupPackTrustPolicy withKey = v.policy;
            withKey.SetKeyProvider( &provider );

            const CORE::CString work = CORE::CombinePath( dir, "compact7" );
            CORE::DeleteDir( work, true );
            CORE::CreateDirs( work );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            const CORE::CString layer = CORE::CombinePath( work, "layer1.guppackdelta" );
            CGupPackBuilderSettings baseSettings = PackSettings( v.keys, 1, 14 );
            baseSettings.GetSecurity().SetClaimedProfile( 2 );
            baseSettings.GetSecurity().SetEncryptBlocks( true );
            baseSettings.GetSecurity().SetKeyId( keyId );
            baseSettings.GetSecurity().SetContentDomainId( domainId );
            baseSettings.GetSecurity().SetContentKey( contentKey );
            ASSERT_TRUE( BuildPackFiles( pack, baseSettings, v.files[ 0 ], v.empty[ 0 ] ) );
            {
                TGupPackReaderPtr base = OpenPack( pack, &withKey );
                ASSERT_FALSE( base.IsNULL() );
                CGupPackPackRootSource baseRoot( base, "sealed base" );
                CGupPackNativeRootSource resultRoot( v.dirs[ 1 ] );
                CGupPackDeltaSettings deltaSettings = DeltaSettings( v.keys, 1 );
                deltaSettings.GetBuilder().GetSecurity().SetKeyId( keyId );
                deltaSettings.GetBuilder().GetSecurity().SetContentDomainId( domainId );
                deltaSettings.GetBuilder().GetSecurity().SetContentKey( contentKey );
                ASSERT_TRUE( MakeDelta( baseRoot, resultRoot, deltaSettings, layer ) );
            }

            CGupPackLayerChain chain;
            CORE::CString error;
            ASSERT_TRUE( MakeChain( chain, pack, Paths( layer ), withKey, error ) );
            ASSERT_TRUE( SnapshotOfChain( chain ) == SnapshotOfDirectory( v.dirs[ 1 ] ) );

            CGupPackCompactionSettings settings;
            CGupPackUpdateSettings update;
            update.SetPolicy( withKey );
            settings.SetUpdate( update );
            CGupPackBuilderSettings builder;
            builder.GetSecurity().SetSign( true );
            builder.GetSecurity().SetSigningSeed( v.keys.seed );
            builder.GetSecurity().SetChannel( 1 );
            settings.SetBuilder( builder );
            CGupPackUpdateOutcome outcome;
            const CORE::CString target = CORE::CombinePath( work, "sealed_out.guppack" );
            ASSERT_TRUE( CGupPackCompactor::Compact( chain, pack, target, Paths( layer ), settings, outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() );
            TGupPackReaderPtr rebuilt = OpenPack( target, &withKey );
            ASSERT_FALSE( rebuilt.IsNULL() );
            ASSERT_TRUE( rebuilt->GetIndex().HasEncryptedBlocks() );
            ASSERT_TRUE( SnapshotOfPack( target, &withKey ) == SnapshotOfDirectory( v.dirs[ 1 ] ) );
            rebuilt.Unlink();

            // without the key the pack is not read
            ASSERT_TRUE( OpenPack( target, &v.policy ).IsNULL() );

            // and without the key of the policy the rebuild is refused before anything is made
            CGupPackLayerChain again;
            ASSERT_TRUE( MakeChain( again, pack, Paths( layer ), withKey, error ) );
            CGupPackCompactionSettings keyless = settings;
            CGupPackUpdateSettings noKey;
            noKey.SetPolicy( v.policy );
            keyless.SetUpdate( noKey );
            CGupPackUpdateOutcome refused;
            ASSERT_FALSE( CGupPackCompactor::Compact( again, pack, CORE::CombinePath( work, "refused.guppack" ), Paths( layer ), keyless, refused ) );
            ASSERT_TRUE( refused.GetFailure() == GUPPACK_UPDATE_NEEDS_KEY );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( work, "refused.guppack" ) ) );
            ASSERT_TRUE( NoWorkFiles( CORE::CombinePath( work, "refused.guppack" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A compaction that is cut at every step ends with the pack and its layers as they were, or with one pack and no layers" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "compact5" );
            UInt32 back = 0, forward = 0, steps = 0;
            for ( UInt32 k = 1; k < 400; ++k )
            {
                SInstalled installed = Install( v, work, false, 3 );
                CGupPackLayerChain chain;
                CORE::CString error;
                ASSERT_TRUE( MakeChain( chain, installed.pack, installed.layers, v.policy, error ) );
                CCrashObserver crash( k );
                CGupPackCompactionSettings settings;
                CGupPackUpdateSettings update;
                update.SetPolicy( v.policy );
                update.SetObserver( &crash );
                settings.SetUpdate( update );
                CGupPackUpdateOutcome outcome;
                if ( CGupPackCompactor::Compact( chain, installed.pack, "", installed.layers, settings, outcome ) )
                {
                    steps = k - 1;
                    break;
                }
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_STOPPED );
                CGupPackUpdateSettings plain;
                plain.SetPolicy( v.policy );
                CGupPackUpdateOutcome recovered;
                ASSERT_TRUE( CGupPackDeltaApplier::Recover( installed.pack, plain, recovered ) && recovered.GetSuccess() );
                ASSERT_TRUE( NoWorkFiles( installed.pack ) );

                // the old state: the first version and all three layers; the new: the fourth version and no layer
                UInt32 layersLeft = 0;
                for ( size_t i = 0; i < installed.layers.size(); ++i )
                    if ( CORE::FileExists( installed.layers[ i ] ) )
                        ++layersLeft;
                const CORE::CString text = SnapshotOfPack( installed.pack, &v.policy );
                if ( text == SnapshotOfDirectory( v.dirs[ 0 ] ) )
                {
                    ASSERT_TRUE( layersLeft == 3 );
                    ++back;
                }
                else
                {
                    ASSERT_TRUE( text == SnapshotOfDirectory( v.dirs[ 3 ] ) );
                    ASSERT_TRUE( layersLeft == 0 );
                    ++forward;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "compaction: " << steps << " steps, " << back << " rolled back, " << forward << " rolled forward" );
            ASSERT_TRUE( steps >= 8 );
            ASSERT_TRUE( back > 0 && forward > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A compaction is refused without layers and for layers that are not next to the base, and runs as a task of the task manager" )
        try
        {
            ASSERT_TRUE( built );
            CORE::CString error;
            CGupPackCompactionSettings settings;
            CGupPackUpdateSettings update;
            update.SetPolicy( v.policy );
            settings.SetUpdate( update );
            CGupPackUpdateOutcome outcome;

            SInstalled installed = Install( v, CORE::CombinePath( dir, "compact6" ), false, 3 );
            {
                CGupPackLayerChain bare;
                ASSERT_TRUE( MakeChain( bare, installed.pack, GUCEF::vector< CORE::CString >(), v.policy, error ) );
                ASSERT_FALSE( CGupPackCompactor::Compact( bare, installed.pack, "", GUCEF::vector< CORE::CString >(), settings, outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_UNSUPPORTED );
            }
            {
                CGupPackLayerChain chain;
                ASSERT_TRUE( MakeChain( chain, installed.pack, installed.layers, v.policy, error ) );
                GUCEF::vector< CORE::CString > elsewhere = installed.layers;
                elsewhere[ 0 ] = CORE::CombinePath( dir, "elsewhere/layer1.guppackdelta" );
                ASSERT_FALSE( CGupPackCompactor::Compact( chain, installed.pack, "", elsewhere, settings, outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_UNSUPPORTED );
                ASSERT_TRUE( SnapshotOfPack( installed.pack, &v.policy ) == SnapshotOfDirectory( v.dirs[ 0 ] ) );
            }

            // as a task
            TGupPackLayerChainPtr chain( GUCEF_NEW CGupPackLayerChain() );
            ASSERT_TRUE( MakeChain( *chain.GetPointerAlways(), installed.pack, installed.layers, v.policy, error ) );
            TGupPackUpdateOutcomePtr asyncOutcome;
            CORE::CFutureResult future = CGupPackCompactor::CompactAsync( chain, installed.pack, "", installed.layers, settings, asyncOutcome );
            ASSERT_TRUE( future.HasAFuture() );
            future.Await( 120000 );
            ASSERT_TRUE( future.IsReady() );
            ASSERT_FALSE( asyncOutcome.IsNULL() );
            ASSERT_TRUE( asyncOutcome->GetSuccess() );
            ASSERT_TRUE( SnapshotOfPack( installed.pack, &v.policy ) == SnapshotOfDirectory( v.dirs[ 3 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( dir, true );
    CGupPackGlobal::Deinstance();
}
