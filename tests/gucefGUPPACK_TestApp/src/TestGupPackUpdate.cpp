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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#include "gucefGUPPACK_CGupPackDeltaApplier.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#include "gucefGUPPACK_CGupPackDeltaWriter.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGupPackUpdateFixture.h"
#include "TestGupPackUpdate.h"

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

/** ends the update at one step of its journal, as a crash would; counts the steps that it passes */
class CCrashObserver : public IGupPackUpdateObserver
{
    public:

    CCrashObserver( UInt32 stopAt ) : m_stopAt( stopAt ), m_steps( 0 ) {}

    virtual bool OnJournalStep( UInt32 step, const CORE::CString& description ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_steps = step;
        return step != m_stopAt;
    }

    UInt32 GetSteps( void ) const { return m_steps; }

    private:

    UInt32 m_stopAt;
    UInt32 m_steps;
};

/*-------------------------------------------------------------------------*/

/** cancels at the first progress of a stage */
class CCancelObserver : public IGupPackUpdateObserver
{
    public:

    CCancelObserver( EGupPackUpdateStage stage ) : m_stage( stage ), m_cancelled( false ) {}

    virtual bool OnProgress( EGupPackUpdateStage stage, UInt64 done, UInt64 total ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( stage == m_stage )
        {
            m_cancelled = true;
            return false;
        }
        return true;
    }

    bool WasAsked( void ) const { return m_cancelled; }

    private:

    EGupPackUpdateStage m_stage;
    bool m_cancelled;
};

/*-------------------------------------------------------------------------*/

/** a file access that reads and writes but cannot move files: the updater has to refuse cleanly */
class CNoRenameFileAccess : public IGupPackFileAccess
{
    public:

    CNoRenameFileAccess( void ) : m_native( CGupPackNativeFileAccess::Make() ) {}

    virtual CORE::IOAccessPtr OpenForRead( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->OpenForRead( path ); }
    virtual CORE::IOAccessPtr Create( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->Create( path ); }
    virtual bool FileExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->FileExists( path ); }
    virtual bool Delete( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->Delete( path ); }
    virtual bool DirectoryExists( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->DirectoryExists( path ); }
    virtual bool MakeDirectory( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE { return m_native->MakeDirectory( path ); }
    virtual bool DeleteDirectory( const CORE::CString& path, bool recursive ) GUCEF_VIRTUAL_OVERRIDE { return m_native->DeleteDirectory( path, recursive ); }
    virtual bool WriteAtomically( const CORE::CString& path, const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE { return m_native->WriteAtomically( path, data, size ); }
    // Rename() is the default of the interface: it fails

    private:

    TGupPackFileAccessPtr m_native;
};

/*-------------------------------------------------------------------------*/

static CGupPackUpdateSettings
MakeSettings( const SVersions& v, IGupPackUpdateObserver* observer = GUCEF_NULL )
{
    CGupPackUpdateSettings settings;
    settings.SetPolicy( v.policy );
    settings.SetObserver( observer );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** which version of the fixture a pack is: 1 to 4, or 0 when it is none of them or does not load */
static UInt32
WhichVersionIsPack( const SVersions& v, const CORE::CString& path )
{
    const CORE::CString text = SnapshotOfPack( path, &v.policy );
    for ( UInt32 i = 0; i < 4; ++i )
        if ( text == SnapshotOfDirectory( v.dirs[ i ] ) )
            return i + 1;
    return 0;
}

/*-------------------------------------------------------------------------*/

static UInt32
WhichVersionIsDirectory( const SVersions& v, const CORE::CString& path )
{
    const CORE::CString text = SnapshotOfDirectory( path );
    for ( UInt32 i = 0; i < 4; ++i )
        if ( text == SnapshotOfDirectory( v.dirs[ i ] ) )
            return i + 1;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** the update that is cut at every step of its journal; what the next start finds is the old version or the new, whole */
static bool
CrashAtEveryStepOfPack( const SVersions& v, const CORE::CString& work, bool deep, UInt32& steps, UInt32& rolledBack, UInt32& rolledForward )
{
    const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
    TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
    if ( delta.IsNULL() )
        return false;
    rolledBack = 0;
    rolledForward = 0;
    steps = 0;
    for ( UInt32 k = 1; k < 400; ++k )
    {
        RemovePackFiles( pack );
        CopyPackFiles( v.packs[ 0 ], pack );
        CCrashObserver crash( k );
        CGupPackUpdateSettings cut = MakeSettings( v, &crash );
        CGupPackUpdateOutcome outcome;
        if ( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", cut, outcome ) )
        {
            // the update ended before it reached the step: all steps were tried
            steps = k - 1;
            return outcome.GetSuccess() && WhichVersionIsPack( v, pack ) == 2 && NoWorkFiles( pack );
        }
        if ( outcome.GetFailure() != GUPPACK_UPDATE_STOPPED )
            return false;

        // a crash in the recovery as well, at each of its first steps
        UInt32 nested = deep ? 10 : 1;
        for ( UInt32 j = 1; j <= nested; ++j )
        {
            if ( j > 1 )
            {
                RemovePackFiles( pack );
                CopyPackFiles( v.packs[ 0 ], pack );
                CCrashObserver again( k );
                CGupPackUpdateSettings cutAgain = MakeSettings( v, &again );
                CGupPackUpdateOutcome ignored;
                CGupPackDeltaApplier::ApplyToPack( delta, pack, "", cutAgain, ignored );
                CCrashObserver inRecovery( j - 1 );
                CGupPackUpdateSettings recoveryCut = MakeSettings( v, &inRecovery );
                CGupPackUpdateOutcome recoveryOutcome;
                CGupPackDeltaApplier::Recover( pack, recoveryCut, recoveryOutcome );
            }
            CGupPackUpdateSettings plain = MakeSettings( v );
            CGupPackUpdateOutcome recovered;
            if ( !CGupPackDeltaApplier::Recover( pack, plain, recovered ) || !recovered.GetSuccess() )
                return false;
            const UInt32 version = WhichVersionIsPack( v, pack );
            if ( version != 1 && version != 2 )
                return false;
            if ( j == 1 )
            {
                if ( version == 1 )
                    ++rolledBack;
                else
                    ++rolledForward;
            }
            if ( !NoWorkFiles( pack ) )
                return false;
            // a second recovery finds nothing to do
            CGupPackUpdateOutcome nothing;
            if ( !CGupPackDeltaApplier::Recover( pack, plain, nothing ) || nothing.GetRecovery() != GUPPACK_RECOVERY_NOTHING )
                return false;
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
PerformGupPackUpdateTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING guppack update TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "GupPackUpdate" );

    const bool zlibPluginLoaded = LoadPlugin( "codecspluginZLIB" );
    const bool cryptoPluginLoaded = LoadPlugin( "codecspluginMONOCYPHER" );

    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefGUPPACK_Update" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );

    SVersions v;
    SVersions split;
    bool built = false, builtSplit = false;
    if ( cryptoPluginLoaded && v.keys.ready )
    {
        built = BuildVersions( v, CORE::CombinePath( dir, "fixture" ) );
        builtSplit = BuildVersions( split, CORE::CombinePath( dir, "split" ), 120000 );
    }

    GUCEF_TESTFW_TESTCASE( "Test: The fixture has four versions of different content, signed packs of them and deltas that carry the signed index of their result" )
        try
        {
            ASSERT_TRUE( built && builtSplit );
            for ( UInt32 i = 0; i < 3; ++i )
            {
                ASSERT_TRUE( SnapshotOfDirectory( v.dirs[ i ] ) != SnapshotOfDirectory( v.dirs[ i + 1 ] ) );
                ASSERT_TRUE( SnapshotOfPack( v.packs[ i ], &v.policy ) == SnapshotOfDirectory( v.dirs[ i ] ) );
                TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ i ], v.policy );
                ASSERT_FALSE( delta.IsNULL() );
                ASSERT_TRUE( delta->HasResultIndex() && delta->IsVerified() );
                ASSERT_TRUE( delta->GetResultVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT );
                TGupPackDeltaReaderPtr dirDelta = LoadDelta( v.dirDeltas[ i ], v.policy );
                ASSERT_FALSE( dirDelta.IsNULL() );
                ASSERT_TRUE( dirDelta->GetResultVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
            }
            // the packs of the split fixture are in volumes
            TGupPackReaderPtr splitPack = OpenPack( split.packs[ 0 ], &split.policy );
            ASSERT_FALSE( splitPack.IsNULL() );
            ASSERT_TRUE( splitPack->GetIndex().IsSplit() && splitPack->GetIndex().GetVolumeCount() >= 3 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the application of a delta to a pack
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A delta is applied to a pack in place: the result is the signed pack of the next version, verified against the carried index" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "apply1" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            ASSERT_FALSE( delta.IsNULL() );

            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() && outcome.GetFailure() == GUPPACK_UPDATE_OK );
            ASSERT_TRUE( outcome.GetInstalledVersion().IsSameVersion( delta->GetResultVersion() ) );
            ASSERT_TRUE( outcome.GetBlocksFromDelta() > 0 && outcome.GetBlocksCopied() > 0 );
            ASSERT_TRUE( outcome.GetJournalSteps() >= 6 );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 2 );
            ASSERT_TRUE( NoWorkFiles( pack ) );

            // it is the version that the publisher signed: the root digest of the new pack is that of the delta's result
            TGupPackReaderPtr installed = OpenPack( pack, &v.policy );
            ASSERT_FALSE( installed.IsNULL() );
            UInt8 digest[ 32 ];
            ASSERT_TRUE( installed->GetIndex().GetRootDigest( digest ) );
            ASSERT_TRUE( 0 == memcmp( digest, delta->GetResultVersion().GetDigest(), 32 ) );
            installed.Unlink();

            // the next delta applies to the result: the chain of updates
            TGupPackDeltaReaderPtr second = LoadDelta( v.packDeltas[ 1 ], v.policy );
            TGupPackDeltaReaderPtr third = LoadDelta( v.packDeltas[ 2 ], v.policy );
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( second, pack, "", MakeSettings( v ), outcome ) && outcome.GetSuccess() );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 3 );
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( third, pack, "", MakeSettings( v ), outcome ) && outcome.GetSuccess() );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 4 );

            // the old delta does not apply to it any more
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_GENERATION );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 4 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack in the split layout is updated into a split pack, with its volumes" )
        try
        {
            ASSERT_TRUE( builtSplit );
            const CORE::CString work = CORE::CombinePath( dir, "applysplit" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( split.packs[ 0 ], pack );
            TGupPackDeltaReaderPtr delta = LoadDelta( split.packDeltas[ 0 ], split.policy );
            ASSERT_FALSE( delta.IsNULL() );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( split ), outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() );
            TGupPackReaderPtr installed = OpenPack( pack, &split.policy );
            ASSERT_FALSE( installed.IsNULL() );
            ASSERT_TRUE( installed->GetIndex().IsSplit() );
            CGupPackPackRootSource installedSource( installed, "split" );
            ASSERT_TRUE( SnapshotOfRoot( installedSource ) == SnapshotOfDirectory( split.dirs[ 1 ] ) );
            ASSERT_TRUE( NoWorkFiles( pack ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta can be applied to a new place, which leaves the installed pack alone" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "applyout" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            const CORE::CString output = CORE::CombinePath( work, "next/game2.guppack" );
            RemovePackFiles( pack );
            RemovePackFiles( output );
            CopyPackFiles( v.packs[ 0 ], pack );
            const CORE::CString before = FileBytesDigest( pack );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack, output, MakeSettings( v ), outcome ) && outcome.GetSuccess() );
            ASSERT_TRUE( FileBytesDigest( pack ) == before );
            ASSERT_TRUE( WhichVersionIsPack( v, output ) == 2 );
            ASSERT_TRUE( NoWorkFiles( pack ) && NoWorkFiles( output ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack that is not the base of the delta is refused for its pack, its generation and its content, before anything is written" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "refuse" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            ASSERT_FALSE( delta.IsNULL() );

            // another pack: the same content, another pack id
            SKeys other;
            CGupPackBuilderSettings otherSettings = PackSettings( other, 1, 14 );
            otherSettings.SetPackId( other.otherPackId );
            RemovePackFiles( pack );
            ASSERT_TRUE( BuildPackFiles( pack, otherSettings, v.files[ 0 ], v.empty[ 0 ] ) );
            CORE::CString before = FileBytesDigest( pack );
            CGupPackUpdateOutcome outcome;
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_UNRELATED );
            ASSERT_FALSE( outcome.GetReason().IsNULLOrEmpty() );
            ASSERT_TRUE( FileBytesDigest( pack ) == before && NoWorkFiles( pack ) );

            // the same pack in another generation: the version above the one that the delta applies to
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 1 ], pack );
            before = FileBytesDigest( pack );
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_GENERATION );
            ASSERT_TRUE( FileBytesDigest( pack ) == before && NoWorkFiles( pack ) );

            // the same generation with other content
            RemovePackFiles( pack );
            ASSERT_TRUE( BuildPackFiles( pack, PackSettings( v.keys, 1, 14 ), v.files[ 1 ], v.empty[ 1 ] ) );
            before = FileBytesDigest( pack );
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_DIGEST );
            ASSERT_TRUE( FileBytesDigest( pack ) == before && NoWorkFiles( pack ) );

            // a pack that does not exist, and a delta that was never loaded
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, CORE::CombinePath( work, "none.guppack" ), "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_IO_ERROR );
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( TGupPackDeltaReaderPtr(), pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_DELTA_REFUSED );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta that was changed is refused: in its signed parts when it is loaded, in a block it carries when the pack is made, with the installed pack untouched" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "tamper" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            const CORE::CString before = FileBytesDigest( pack );

            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ReadFileBytes( v.packDeltas[ 0 ], bytes ) );
            ASSERT_TRUE( bytes.GetDataSize() > 1000 );

            // a byte of the header and of the tail (the signed sections) is refused when the delta is loaded
            const CORE::CString damagedPath = CORE::CombinePath( work, "damaged.guppackdelta" );
            for ( UInt32 at = 0; at < 3; ++at )
            {
                CORE::CDynamicBuffer damaged = bytes;
                const UInt32 position = at == 0 ? 50 : ( at == 1 ? damaged.GetDataSize() - 200 : damaged.GetDataSize() - 60 );
                static_cast< UInt8* >( damaged.GetBufferPtr() )[ position ] ^= 0x40;
                ASSERT_TRUE( WriteFileBytes( damagedPath, damaged ) );
                ASSERT_TRUE( LoadDelta( damagedPath, v.policy ).IsNULL() );
            }

            // a byte of the data region is in no signed section: the delta loads and the block is refused when it is read, which is when the pack is made
            {
                CORE::CDynamicBuffer damaged = bytes;
                static_cast< UInt8* >( damaged.GetBufferPtr() )[ 128 + 300 ] ^= 0x01;
                ASSERT_TRUE( WriteFileBytes( damagedPath, damaged ) );
                TGupPackDeltaReaderPtr delta = LoadDelta( damagedPath, v.policy );
                ASSERT_FALSE( delta.IsNULL() );
                CGupPackUpdateOutcome outcome;
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
                ASSERT_FALSE( outcome.GetSuccess() );
                ASSERT_TRUE( FileBytesDigest( pack ) == before && NoWorkFiles( pack ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack with sealed blocks is updated without its content key, because sealed blocks are moved and never opened" )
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

            const CORE::CString work = CORE::CombinePath( dir, "sealed" );
            CORE::DeleteDir( work, true );
            CORE::CreateDirs( work );
            const CORE::CString pack1 = CORE::CombinePath( work, "game.guppack" );
            const CORE::CString pack2 = CORE::CombinePath( work, "next.guppack" );
            for ( UInt32 i = 0; i < 2; ++i )
            {
                CGupPackBuilderSettings settings = PackSettings( v.keys, i + 1, 14 );
                settings.GetSecurity().SetClaimedProfile( 2 );
                settings.GetSecurity().SetEncryptBlocks( true );
                settings.GetSecurity().SetKeyId( keyId );
                settings.GetSecurity().SetContentDomainId( domainId );
                settings.GetSecurity().SetContentKey( contentKey );
                ASSERT_TRUE( BuildPackFiles( i == 0 ? pack1 : pack2, settings, v.files[ i ], v.empty[ i ] ) );
            }
            const CORE::CString deltaPath = CORE::CombinePath( work, "sealed.guppackdelta" );
            {
                TGupPackReaderPtr base = OpenPack( pack1, &withKey ), result = OpenPack( pack2, &withKey );
                ASSERT_FALSE( base.IsNULL() || result.IsNULL() );
                ASSERT_TRUE( base->GetIndex().HasEncryptedBlocks() );
                CGupPackPackRootSource baseRoot( base, "base" ), resultRoot( result, "result" );
                CGupPackDeltaSettings deltaSettings = DeltaSettings( v.keys, 1 );
                deltaSettings.GetBuilder().GetSecurity().SetKeyId( keyId );
                deltaSettings.GetBuilder().GetSecurity().SetContentDomainId( domainId );
                deltaSettings.GetBuilder().GetSecurity().SetContentKey( contentKey );
                ASSERT_TRUE( MakeDelta( baseRoot, resultRoot, deltaSettings, deltaPath ) );
            }

            // the updater holds the trust anchor and no content key
            TGupPackDeltaReaderPtr delta = LoadDelta( deltaPath, v.policy );
            ASSERT_FALSE( delta.IsNULL() );
            ASSERT_TRUE( delta->HasEncryptedBlocks() );
            CGupPackUpdateOutcome outcome;
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack1, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetSuccess() );

            // with the key the result reads as the second version
            TGupPackReaderPtr installed = OpenPack( pack1, &withKey );
            ASSERT_FALSE( installed.IsNULL() );
            CGupPackPackRootSource root( installed, "installed" );
            ASSERT_TRUE( SnapshotOfRoot( root ) == SnapshotOfDirectory( v.dirs[ 1 ] ) );
            UInt8 digestInstalled[ 32 ], digestExpected[ 32 ];
            TGupPackReaderPtr expected = OpenPack( pack2, &withKey );
            ASSERT_TRUE( installed->GetIndex().GetRootDigest( digestInstalled ) && expected->GetIndex().GetRootDigest( digestExpected ) );
            ASSERT_TRUE( 0 == memcmp( digestInstalled, digestExpected, 32 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the journal and the recovery
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_LONG_TESTCASE( "Test: An update of a pack that is cut at every step of its journal is, after the recovery, the old version or the new one, never a mixture" )
        try
        {
            ASSERT_TRUE( built );
            UInt32 steps = 0, back = 0, forward = 0;
            ASSERT_TRUE( CrashAtEveryStepOfPack( v, CORE::CombinePath( dir, "crash1" ), true, steps, back, forward ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "pack update: " << steps << " steps, " << back << " rolled back, " << forward << " rolled forward" );
            ASSERT_TRUE( steps >= 8 );
            ASSERT_TRUE( back > 0 && forward > 0 );
            ASSERT_TRUE( back + forward == steps );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The same for a pack in volumes, whose switch moves several files" )
        try
        {
            ASSERT_TRUE( builtSplit );
            UInt32 steps = 0, back = 0, forward = 0;
            ASSERT_TRUE( CrashAtEveryStepOfPack( split, CORE::CombinePath( dir, "crash2" ), false, steps, back, forward ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "split pack update: " << steps << " steps, " << back << " rolled back, " << forward << " rolled forward" );
            ASSERT_TRUE( steps >= 14 );
            ASSERT_TRUE( back > 0 && forward > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An update of a directory tree that is cut at every step ends in the old tree or the new one, empty directories included" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "crash3" );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.dirDeltas[ 0 ], v.policy );
            ASSERT_FALSE( delta.IsNULL() );
            UInt32 back = 0, forward = 0, steps = 0;
            for ( UInt32 k = 1; k < 400; ++k )
            {
                ASSERT_TRUE( CopyTree( v.dirs[ 0 ], work ) );
                CORE::DeleteDir( CGupPackUpdateJournal::MakeStagePath( work ), true );
                CCrashObserver crash( k );
                CGupPackUpdateSettings cut = MakeSettings( v, &crash );
                CGupPackUpdateOutcome outcome;
                CGupPackNativeRootSource base( work );
                if ( CGupPackDeltaApplier::ApplyToTree( delta, base, work, "", cut, outcome ) )
                {
                    steps = k - 1;
                    ASSERT_TRUE( outcome.GetSuccess() && WhichVersionIsDirectory( v, work ) == 2 && NoWorkFiles( work ) );
                    break;
                }
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_STOPPED );
                CGupPackUpdateOutcome recovered;
                ASSERT_TRUE( CGupPackDeltaApplier::Recover( work, MakeSettings( v ), recovered ) && recovered.GetSuccess() );
                const UInt32 version = WhichVersionIsDirectory( v, work );
                ASSERT_TRUE( version == 1 || version == 2 );
                if ( version == 1 )
                    ++back;
                else
                    ++forward;
                ASSERT_TRUE( NoWorkFiles( work ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "tree update: " << steps << " steps, " << back << " rolled back, " << forward << " rolled forward" );
            ASSERT_TRUE( steps >= 10 );
            ASSERT_TRUE( back > 0 && forward > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The journal of an update that cannot be read is refused, and so is a new update on top of it, and nothing is changed" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "badjournal" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            const CORE::CString before = FileBytesDigest( pack );
            CORE::CDynamicBuffer junk = MakeRandom( 300, 77 );
            ASSERT_TRUE( WriteFileBytes( CGupPackUpdateJournal::MakeJournalPath( pack ), junk ) );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            CGupPackUpdateOutcome outcome;
            ASSERT_FALSE( CGupPackDeltaApplier::Recover( pack, MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_RECOVERY_FAILED );
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_RECOVERY_FAILED );
            ASSERT_TRUE( FileBytesDigest( pack ) == before );
            CORE::DeleteFile( CGupPackUpdateJournal::MakeJournalPath( pack ) );
            ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v ), outcome ) && outcome.GetSuccess() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A file access that cannot move files makes the update fail cleanly, the installed pack as it was" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "norename" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            const CORE::CString before = FileBytesDigest( pack );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            CGupPackUpdateSettings settings = MakeSettings( v );
            settings.SetFileAccess( TGupPackFileAccessPtr( GUCEF_NEW CNoRenameFileAccess() ) );
            CGupPackUpdateOutcome outcome;
            ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", settings, outcome ) );
            ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_IO_ERROR );
            ASSERT_TRUE( FileBytesDigest( pack ) == before );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 1 );
            ASSERT_TRUE( NoWorkFiles( pack ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // cancellation and the asynchronous form
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A cancellation before the switch leaves the installed pack as it was, in every stage; the switch itself is not cancelled" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "cancel" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );
            const EGupPackUpdateStage stages[] = { GUPPACK_UPDATE_CHECKING_BASE, GUPPACK_UPDATE_CHECKING_DELTA, GUPPACK_UPDATE_STAGING, GUPPACK_UPDATE_VERIFYING };
            for ( UInt32 s = 0; s < 4; ++s )
            {
                RemovePackFiles( pack );
                CopyPackFiles( v.packs[ 0 ], pack );
                const CORE::CString before = FileBytesDigest( pack );
                CCancelObserver cancel( stages[ s ] );
                CGupPackUpdateOutcome outcome;
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v, &cancel ), outcome ) );
                ASSERT_TRUE( cancel.WasAsked() );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_CANCELLED );
                ASSERT_TRUE( FileBytesDigest( pack ) == before );
                ASSERT_TRUE( NoWorkFiles( pack ) );
            }

            // asked in the switch and after it: the update is done
            const EGupPackUpdateStage late[] = { GUPPACK_UPDATE_SWITCHING, GUPPACK_UPDATE_FINISHING };
            for ( UInt32 s = 0; s < 2; ++s )
            {
                RemovePackFiles( pack );
                CopyPackFiles( v.packs[ 0 ], pack );
                CCancelObserver cancel( late[ s ] );
                CGupPackUpdateOutcome outcome;
                ASSERT_TRUE( CGupPackDeltaApplier::ApplyToPack( delta, pack, "", MakeSettings( v, &cancel ), outcome ) );
                ASSERT_TRUE( outcome.GetSuccess() && WhichVersionIsPack( v, pack ) == 2 && NoWorkFiles( pack ) );
            }

            // the same for a tree
            const CORE::CString tree = CORE::CombinePath( work, "tree" );
            TGupPackDeltaReaderPtr treeDelta = LoadDelta( v.dirDeltas[ 0 ], v.policy );
            for ( UInt32 s = 0; s < 4; ++s )
            {
                ASSERT_TRUE( CopyTree( v.dirs[ 0 ], tree ) );
                CCancelObserver cancel( stages[ s ] );
                CGupPackUpdateOutcome outcome;
                CGupPackNativeRootSource base( tree );
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( treeDelta, base, tree, "", MakeSettings( v, &cancel ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_CANCELLED );
                ASSERT_TRUE( WhichVersionIsDirectory( v, tree ) == 1 && NoWorkFiles( tree ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The update runs as a task of the task manager and ends its future, and a cancellation that is asked of the future is honoured" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "async" );
            const CORE::CString pack = CORE::CombinePath( work, "game.guppack" );
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            TGupPackDeltaReaderPtr delta = LoadDelta( v.packDeltas[ 0 ], v.policy );

            TGupPackUpdateOutcomePtr outcome;
            CORE::CFutureResult future = CGupPackDeltaApplier::ApplyToPackAsync( delta, pack, "", MakeSettings( v ), outcome );
            ASSERT_TRUE( future.HasAFuture() );
            future.Await( 120000 );
            ASSERT_TRUE( future.IsReady() );
            ASSERT_FALSE( outcome.IsNULL() );
            ASSERT_TRUE( outcome->GetSuccess() );
            ASSERT_TRUE( WhichVersionIsPack( v, pack ) == 2 );

            // cancelled: the observer of the caller holds the update at its first progress until the cancellation is asked
            class CGate : public IGupPackUpdateObserver
            {
                public:
                CGate( void ) : m_open( false ), m_waiting( false ) {}
                virtual bool OnProgress( EGupPackUpdateStage stage, UInt64 done, UInt64 total ) GUCEF_VIRTUAL_OVERRIDE
                {
                    if ( stage == GUPPACK_UPDATE_STAGING && !m_open )
                    {
                        m_waiting = true;
                        for ( UInt32 i = 0; i < 20000 && !m_open; ++i )
                            MT::ThreadDelay( 1 );
                    }
                    return true;
                }
                volatile bool m_open;
                volatile bool m_waiting;
            };
            RemovePackFiles( pack );
            CopyPackFiles( v.packs[ 0 ], pack );
            const CORE::CString before = FileBytesDigest( pack );
            CGate gate;
            TGupPackUpdateOutcomePtr cancelled;
            CORE::CFutureResult second = CGupPackDeltaApplier::ApplyToPackAsync( delta, pack, "", MakeSettings( v, &gate ), cancelled );
            for ( UInt32 i = 0; i < 20000 && !gate.m_waiting; ++i )
                MT::ThreadDelay( 1 );
            ASSERT_TRUE( gate.m_waiting );
            ASSERT_TRUE( second.RequestCancellation() );
            gate.m_open = true;
            second.Await( 120000 );
            ASSERT_TRUE( second.IsReady() );
            ASSERT_TRUE( cancelled->GetFailure() == GUPPACK_UPDATE_CANCELLED );
            ASSERT_TRUE( FileBytesDigest( pack ) == before && NoWorkFiles( pack ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // trees
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "Test: A delta of directories is applied to a directory in place, to a new directory, and to a pack that becomes a directory; the content catalog digest of the result decides" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "trees" );
            const CORE::CString tree = CORE::CombinePath( work, "game" );
            CGupPackUpdateOutcome outcome;

            // in place, the chain of three deltas
            ASSERT_TRUE( CopyTree( v.dirs[ 0 ], tree ) );
            for ( UInt32 i = 0; i < 3; ++i )
            {
                TGupPackDeltaReaderPtr delta = LoadDelta( v.dirDeltas[ i ], v.policy );
                ASSERT_FALSE( delta.IsNULL() );
                CGupPackNativeRootSource base( tree );
                ASSERT_TRUE( CGupPackDeltaApplier::ApplyToTree( delta, base, tree, "", MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetSuccess() && outcome.GetInstalledVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG );
                ASSERT_TRUE( WhichVersionIsDirectory( v, tree ) == i + 2 );
                ASSERT_TRUE( NoWorkFiles( tree ) );
            }

            // to a new directory: the base is not touched
            ASSERT_TRUE( CopyTree( v.dirs[ 0 ], tree ) );
            const CORE::CString out = CORE::CombinePath( work, "next" );
            CORE::DeleteDir( out, true );
            {
                TGupPackDeltaReaderPtr delta = LoadDelta( v.dirDeltas[ 0 ], v.policy );
                CGupPackNativeRootSource base( tree );
                ASSERT_TRUE( CGupPackDeltaApplier::ApplyToTree( delta, base, tree, out, MakeSettings( v ), outcome ) && outcome.GetSuccess() );
                ASSERT_TRUE( WhichVersionIsDirectory( v, tree ) == 1 && WhichVersionIsDirectory( v, out ) == 2 );
                // the directory exists now: a second one is not made over it
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( delta, base, tree, out, MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_UNSUPPORTED );
            }

            // a pack is the base, a directory the result
            const CORE::CString fromPack = CORE::CombinePath( work, "frompack" );
            CORE::DeleteDir( fromPack, true );
            {
                TGupPackReaderPtr pack = OpenPack( v.packs[ 0 ], &v.policy );
                ASSERT_FALSE( pack.IsNULL() );
                CGupPackPackRootSource base( pack, "base pack" );
                TGupPackDeltaReaderPtr delta = LoadDelta( v.dirDeltas[ 0 ], v.policy );
                ASSERT_TRUE( CGupPackDeltaApplier::ApplyToTree( delta, base, "", fromPack, MakeSettings( v ), outcome ) && outcome.GetSuccess() );
                ASSERT_TRUE( WhichVersionIsDirectory( v, fromPack ) == 2 );
                // a pack is not changed in place into a directory
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( delta, base, "", "", MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_UNSUPPORTED );
                // the delta of packs has a signed pack as its result, which is no tree
                TGupPackDeltaReaderPtr packDelta = LoadDelta( v.packDeltas[ 0 ], v.policy );
                CORE::DeleteDir( fromPack, true );
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( packDelta, base, "", fromPack, MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_UNSUPPORTED );
                ASSERT_FALSE( CORE::DirExists( fromPack ) );
            }

            // a delta for another version: refused, and the tree is as it was
            ASSERT_TRUE( CopyTree( v.dirs[ 0 ], tree ) );
            {
                TGupPackDeltaReaderPtr later = LoadDelta( v.dirDeltas[ 1 ], v.policy );
                CGupPackNativeRootSource base( tree );
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( later, base, tree, "", MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_GENERATION || outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_DIGEST );
                ASSERT_TRUE( WhichVersionIsDirectory( v, tree ) == 1 && NoWorkFiles( tree ) );
            }

            // a tree whose content changed since the delta was made is refused for its content
            ASSERT_TRUE( WriteFileBytes( CORE::CombinePath( tree, "data/keep.bin" ), MakeRandom( 70000, 999 ) ) );
            {
                TGupPackDeltaReaderPtr delta = LoadDelta( v.dirDeltas[ 0 ], v.policy );
                CGupPackNativeRootSource base( tree );
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( delta, base, tree, "", MakeSettings( v ), outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_BASE_WRONG_DIGEST );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A delta that was made by hand to turn a file into a directory, to leave the tree or to delete what is not there is refused and changes nothing" )
        try
        {
            ASSERT_TRUE( built );
            const CORE::CString work = CORE::CombinePath( dir, "damaged" );
            const CORE::CString tree = CORE::CombinePath( work, "game" );
            TFiles files;
            AddFile( files, "docs", MakeText( 100, 1 ) );
            AddFile( files, "keep.txt", MakeText( 200, 2 ) );
            TNames none;
            ASSERT_TRUE( WriteDirectory( tree, files, none ) );
            const CORE::CString before = SnapshotOfDirectory( tree );

            CGupPackNativeRootSource baseRoot( tree );
            IGupPackRootSource::TEntryVector entries;
            ASSERT_TRUE( baseRoot.Enumerate( entries ) );
            CGupPackContentDigester digester( baseRoot, false );
            CGupPackVersionId fallback, baseVersion;
            fallback.SetPackId( v.keys.packId );
            fallback.SetTitleId( v.keys.titleId );
            fallback.SetGeneration( 1 );
            CORE::CString error;
            ASSERT_TRUE( CGupPackRootVersion::Resolve( baseRoot, entries, digester, fallback, baseVersion, error ) );
            CGupPackVersionId resultVersion = baseVersion;
            resultVersion.SetGeneration( 2 );
            UInt8 fake[ 32 ];
            memset( fake, 7, sizeof( fake ) );
            resultVersion.SetDigest( fake );

            // each instruction on its own in an unsigned delta that applies to the tree
            const char* names[] = { "docs/new.txt", "../evil.txt", "docs", "keep.txt", "gone.txt" };
            const CGupPackDeltaFormat::EOperation operations[] = { CGupPackDeltaFormat::OpAdd, CGupPackDeltaFormat::OpAdd, CGupPackDeltaFormat::OpDelete, CGupPackDeltaFormat::OpDelete, CGupPackDeltaFormat::OpDelete };
            const bool directories[] = { false, false, true, false, false };
            const UInt64 baseSizes[] = { 0, 0, 0, 7, 0 };
            for ( UInt32 i = 0; i < 5; ++i )
            {
                const CORE::CString deltaPath = CORE::CombinePath( work, "hand" + CORE::UInt32ToString( i ) + ".guppackdelta" );
                {
                    CORE::CFileAccess output( deltaPath, "wb" );
                    CGupPackSecuritySettings security;
                    security.SetSign( false );
                    CGupPackDeltaWriter writer( output, security );
                    writer.SetVersions( baseVersion, resultVersion );
                    writer.SetChunking( false, 14, 0, 0, 0 );
                    ASSERT_TRUE( writer.Begin() );
                    CGupPackDeltaEntry entry;
                    entry.SetName( names[ i ] );
                    entry.SetOperation( operations[ i ] );
                    entry.SetDirectory( directories[ i ] );
                    entry.SetBaseSize( baseSizes[ i ] );
                    if ( !directories[ i ] && operations[ i ] == CGupPackDeltaFormat::OpAdd )
                        entry.SetResultSize( 0 );
                    entry.SetFirstBlockRef( writer.GetBlockRefCount() );
                    if ( !writer.AddEntry( entry ) )
                    {
                        // the writer does not take a name that leaves the tree either
                        ASSERT_TRUE( i == 1 );
                        continue;
                    }
                    ASSERT_TRUE( writer.Finish() );
                }
                CGupPackTrustPolicy open;
                TGupPackDeltaReaderPtr delta( GUCEF_NEW CGupPackDeltaReader() );
                if ( !delta->LoadFromFile( TGupPackFileAccessPtr(), deltaPath, &open ) )
                {
                    // a delta whose names the reader does not accept is refused before the updater sees it
                    ASSERT_TRUE( i == 1 );
                    continue;
                }
                CGupPackUpdateSettings settings;
                CGupPackUpdateOutcome outcome;
                CGupPackNativeRootSource base( tree );
                ASSERT_FALSE( CGupPackDeltaApplier::ApplyToTree( delta, base, tree, "", settings, outcome ) );
                ASSERT_TRUE( outcome.GetFailure() == GUPPACK_UPDATE_DELTA_REFUSED );
                ASSERT_TRUE( SnapshotOfDirectory( tree ) == before && NoWorkFiles( tree ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteDir( dir, true );
    CGupPackGlobal::Deinstance();
}
