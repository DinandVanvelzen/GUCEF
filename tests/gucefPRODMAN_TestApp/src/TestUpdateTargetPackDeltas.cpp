/*
 *  gucefPRODMAN_TestApp: Test application for the gucefPRODMAN module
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGET_H
#include "gucefPRODMAN_CUpdateTarget.h"
#define GUCEF_PRODMAN_CUPDATETARGET_H
#endif /* GUCEF_PRODMAN_CUPDATETARGET_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestUpdateTargetPackDeltas.h"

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
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

namespace {

static const char* const Product = "pack-product";
static const CORE::CString PackPath = "data/world.pack";

/*-------------------------------------------------------------------------*/

/** The content of version 'version' of the pack: a long text that stays and a tail that names the version */
CORE::CString
PackText( UInt32 version )
{
    CORE::CString text;
    for ( UInt32 i = 0; i < 4000; ++i )
        text += "a line of the world that never changes in this test, number " + CORE::ToString( i ) + "\n";
    return text + "tail of version " + CORE::ToString( version ) + "\n";
}

/*-------------------------------------------------------------------------*/

UInt32
ByteCount( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** A strategy for packs that are text: the version is the SHA-256 of the text, a delta names both versions and carries the tail of the result */
class CTextPackStrategy : public PATCHER::IContentUpdateStrategy
{
    public:

    CTextPackStrategy( void ) : m_kind( PATCHER::CReleasePack::KindGupPack ), applies( 0 ) {}

    virtual const CORE::CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_kind; }

    virtual bool Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, PATCHER::CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CDynamicBuffer bytes;
        if ( PATCHER::CVfsDocumentFile::LOAD_OK != PATCHER::CVfsDocumentFile::LoadBytes( vfs, vfsPath, bytes ) )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_IO, "unreadable" );
        CORE::CString text;
        text.Set( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
        version = Sha256OfText( text );
        outcome.Clear();
        outcome.success = true;
        return true;
    }

    virtual bool ApplyDelta( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, const CORE::CString& deltaVfsPath, const CORE::CString& outputVfsPath, PATCHER::CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++applies;
        CORE::CDynamicBuffer installed, delta;
        if ( PATCHER::CVfsDocumentFile::LOAD_OK != PATCHER::CVfsDocumentFile::LoadBytes( vfs, installedVfsPath, installed ) ||
             PATCHER::CVfsDocumentFile::LOAD_OK != PATCHER::CVfsDocumentFile::LoadBytes( vfs, deltaVfsPath, delta ) )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_IO, "unreadable" );
        // the delta: the version it applies to, the version it makes, then the tail of the result after the first part of the installed text
        CORE::CString deltaText;
        deltaText.Set( static_cast< const char* >( delta.GetConstBufferPtr() ), delta.GetDataSize() );
        const CORE::CString from = deltaText.SubstrToIndex( 64, true );
        const CORE::CString to = deltaText.CutChars( 65, true ).SubstrToIndex( 64, true );
        const CORE::CString tail = deltaText.CutChars( 130, true );
        CORE::CString installedText;
        installedText.Set( static_cast< const char* >( installed.GetConstBufferPtr() ), installed.GetDataSize() );
        if ( Sha256OfText( installedText ) != from )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_BASE_MISMATCH, "not the base" );
        const Int32 tailStart = installedText.HasSubstr( "tail of version", true );
        if ( tailStart < 0 )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_BASE_MISMATCH, "no tail" );
        const CORE::CString result = installedText.SubstrToIndex( (UInt32) tailStart, true ) + tail;
        if ( Sha256OfText( result ) != to )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_RESULT_REFUSED, "not the result" );
        CORE::CDynamicBuffer made;
        made.Append( result.C_String(), ByteCount( result ) );
        if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, outputVfsPath, made ) )
            return outcome.Fail( PATCHER::CContentUpdateOutcome::FAILURE_IO, "unwritable" );
        outcome.Clear();
        outcome.success = true;
        return true;
    }

    CORE::CString m_kind;
    UInt32 applies;
};

/*-------------------------------------------------------------------------*/

/** The delta that leads from version 'from' of the text pack to version 'to' */
CReleaseSourceDir::SPackDeltaSpec
MakeDelta( UInt32 from, UInt32 to )
{
    const CORE::CString tail = "tail of version " + CORE::ToString( to ) + "\n";
    return CReleaseSourceDir::SPackDeltaSpec( Sha256OfText( PackText( from ) ), Sha256OfText( PackText( to ) ), Sha256OfText( PackText( from ) ) + "\n" + Sha256OfText( PackText( to ) ) + "\n" + tail );
}

/*-------------------------------------------------------------------------*/

bool
PublishVersion( CReleaseSourceDir& source, UInt32 version, const CReleaseSourceDir::TPackDeltaSpecVector& deltas )
{
    TReleaseFileVector files;
    files.push_back( SReleaseFile( PackPath, PackText( version ) ) );
    files.push_back( SReleaseFile( "readme.txt", "readme of version " + CORE::ToString( version ) ) );
    return source.PublishWithPack( Product, "stable", version, files, PackPath, Sha256OfText( PackText( version ) ), deltas );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUpdateTargetPackDeltaTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateTarget: The policy for the pack deltas goes through the settings and the configuration, and what cannot be decided by is refused" )
    try
    {
        CUpdateTargetSettings settings;
        settings.id = "packs";
        settings.product = Product;
        settings.installRoot = "installs/packs";
        settings.sources.push_back( "repo/hub" );
        CORE::CString reason;
        ASSERT_TRUE( settings.IsValid( reason ) );
        ASSERT_FALSE( settings.engine.packDelta.enabled );

        settings.engine.packDelta.enabled = true;
        settings.engine.packDelta.maxChainLength = 5;
        settings.engine.packDelta.maxChainPercentOfBase = 60;
        settings.engine.packDelta.minimumBaseBytes = 4096;
        settings.engine.packDelta.maintainAfterUpdate = true;
        ASSERT_TRUE( settings.IsValid( reason ) );

        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::ToBytes( settings, JsonCodec, bytes ) );
        CUpdateTargetSettings read;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::FromBytes( bytes, JsonCodec, read ) );
        ASSERT_TRUE( read.engine.packDelta == settings.engine.packDelta );
        CORE::CDataNode config;
        ASSERT_TRUE( settings.SaveConfig( config ) );
        CUpdateTargetSettings configured;
        ASSERT_TRUE( configured.LoadConfig( config ) && configured.engine.packDelta == settings.engine.packDelta );
        ASSERT_TRUE( configured.GetUpdaterSettings().packDelta.maxChainLength == 5 && configured.GetUpdaterSettings().packDelta.maintainAfterUpdate );

        settings.engine.packDelta.maxChainLength = 0;
        ASSERT_FALSE( settings.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "pack deltas" ) >= 0 );
        settings.engine.packDelta.maxChainLength = 3;
        settings.engine.packDelta.maxChainPercentOfBase = 0;
        ASSERT_FALSE( settings.IsValid( reason ) );

        // the settings of the service keep the section of the strategies as it is
        CORE::CDataNode section( "GUPPatchingService" );
        CORE::CDataNode* contentUpdate = section.AddChild( "contentUpdate", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( NULL != contentUpdate );
        contentUpdate->SetAttribute( "channel", "3" );
        CUpdateServiceSettings service;
        CORE::CString error;
        ASSERT_TRUE( service.Load( section, error ) && service.hasContentUpdate );
        ASSERT_TRUE( service.contentUpdate.GetAttributeValueOrChildValueByName( "channel" ).AsUInt32( 0, true ) == 3 );
        CORE::CDataNode saved( "out" );
        ASSERT_TRUE( service.SaveConfig( saved ) );
        ASSERT_TRUE( NULL != saved.FindChild( "contentUpdate" ) );
        CUpdateServiceSettings again;
        ASSERT_TRUE( again.LoadConfig( saved ) && again.hasContentUpdate );
        CUpdateServiceSettings without;
        CORE::CDataNode empty( "none" );
        ASSERT_TRUE( without.Load( empty, error ) && !without.hasContentUpdate );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: A target with the strategies makes its pack from the chain and reports it, one without them fetches the base" )
    try
    {
        CORE::PulseGeneratorPtr pulse( CORE::CPulseGenerator::CreateSharedObj() );
        CInstallDir install( "PackDeltas" );
        CReleaseSourceDir source( "PackDeltas" );
        CFakeServiceControl services;
        CScriptedProbeFactory probes;
        CUpdateTargetSettings settings = MakeTarget( "packs", Product, install, source, CUpdateTargetSettings::TARGETKIND_NONE );
        settings.engine.packDelta.enabled = true;
        settings.engine.packDelta.minimumBaseBytes = 0;
        ASSERT_TRUE( install.IsMounted() && source.Dir().IsMounted() );

        PATCHER::CContentUpdateRegistry registry;
        CTextPackStrategy* strategy = GUCEF_NEW CTextPackStrategy();
        ASSERT_TRUE( registry.Register( PATCHER::TContentUpdateStrategyPtr( strategy ) ) );

        CUpdateTarget target( settings, &services, &probes, pulse );
        target.SetContentUpdateRegistry( &registry );
        ASSERT_TRUE( target.GetStatus().packDeltas.enabled );
        CReleaseSourceDir::TPackDeltaSpecVector none;
        ASSERT_TRUE( PublishVersion( source, 1, none ) );
        ASSERT_TRUE( target.UpdateAsync() );
        {
            CTargetStateIs ready( target, CUpdateTarget::TARGETSTATE_READY );
            ASSERT_TRUE( PumpTargetUntil( pulse, target, ready ) );
        }
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence );
        // nothing was there to make a delta of: the pack came whole
        ASSERT_TRUE( 0 == target.GetStatus().packDeltas.packsApplied && 1 == target.GetStatus().packDeltas.packsFellBack );

        CReleaseSourceDir::TPackDeltaSpecVector chain;
        chain.push_back( MakeDelta( 1, 2 ) );
        ASSERT_TRUE( PublishVersion( source, 2, chain ) );
        chain.push_back( MakeDelta( 2, 3 ) );
        ASSERT_TRUE( PublishVersion( source, 3, chain ) );
        ASSERT_TRUE( target.UpdateAsync() );
        {
            CTargetStateIs ready( target, CUpdateTarget::TARGETSTATE_READY );
            ASSERT_TRUE( PumpTargetUntil( pulse, target, ready ) );
        }
        ASSERT_TRUE( 3 == target.GetStatus().installedSequence );
        const CUpdateTarget::SPackDeltaSummary summary = target.GetStatus().packDeltas;
        ASSERT_TRUE( 1 == summary.packsApplied && 1 == summary.packsFellBack && summary.bytesSaved > 100000 );
        ASSERT_TRUE( 2 == strategy->applies );
        CORE::CString installed;
        ASSERT_TRUE( install.ReadFile( CInstallDir::ContentDir() + "/" + PackPath, installed ) && installed == PackText( 3 ) );

        // a target without the strategies: the same release, the base
        CInstallDir plainInstall( "PackDeltasPlain" );
        CUpdateTargetSettings plainSettings = MakeTarget( "plain", Product, plainInstall, source, CUpdateTargetSettings::TARGETKIND_NONE );
        plainSettings.engine.packDelta.enabled = true;
        plainSettings.engine.packDelta.minimumBaseBytes = 0;
        CUpdateTarget plain( plainSettings, &services, &probes, pulse );
        ASSERT_TRUE( plain.UpdateAsync() );
        {
            CTargetStateIs ready( plain, CUpdateTarget::TARGETSTATE_READY );
            ASSERT_TRUE( PumpTargetUntil( pulse, plain, ready ) );
        }
        ASSERT_TRUE( 3 == plain.GetStatus().installedSequence );
        ASSERT_TRUE( 0 == plain.GetStatus().packDeltas.packsApplied && 0 == plain.GetStatus().packDeltas.packsFellBack );
        CORE::CString plainText;
        ASSERT_TRUE( plainInstall.ReadFile( CInstallDir::ContentDir() + "/" + PackPath, plainText ) && plainText == PackText( 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
