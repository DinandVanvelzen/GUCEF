/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

#include "TestPatcherUtils.h"
#include "TestInstallState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleaseValidationReport TReport;

/*-------------------------------------------------------------------------*/

static CInstallState
BaseState( void )
{
    CInstallState state;
    state.product = "product.one";
    state.channel = "stable";
    state.sequence = 7;
    state.version = "1.0.7";
    state.manifestSha256 = Sha256Hex( "manifest 7" );
    CInstallState::SFileRecord executable = MakeRecord( "bin/game", Sha256Hex( "game" ), "core", true, 4, 1764000000001ULL );
    executable.attributes[ "hidden" ] = "false";
    state.SetFile( executable );
    state.SetFile( MakeRecord( "data/a.pak", Sha256Hex( "a" ), "core", false, 1, 1764000000002ULL ) );
    state.SetFile( MakeRecord( "never/verified.txt", "", "core", false, 10, 0 ) );
    state.RecordAcceptedSequence( "product.one", "stable", 7 );
    state.RecordAcceptedSequence( "product.one", "beta", 12 );
    return state;
}

/*-------------------------------------------------------------------------*/

void
PerformInstallStateTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "InstallState" );

    const char* codecs[] = { BinaryCodec, JsonCodec };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CString caseName = CORE::CString( "round trip through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {
            CInstallState state = BaseState();
            ASSERT_TRUE( state.IsValid() );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( state, codecs[ c ], bytes ) );
            CInstallState back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( back == state );
            ASSERT_TRUE( 3 == back.GetFiles().size() );
            ASSERT_TRUE( GUCEF_NULL != back.FindFile( "bin/game" ) && back.FindFile( "bin/game" )->executable );
            ASSERT_TRUE( 12 == back.GetHighestAcceptedSequence( "product.one", "beta" ) );

            // nothing installed
            CInstallState empty;
            ASSERT_FALSE( empty.HasInstalledRelease() );
            ASSERT_TRUE( empty.IsValid() );
            ASSERT_TRUE( ToBytes( empty, codecs[ c ], bytes ) );
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( back == empty );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;
    }

    GUCEF_TESTFW_TESTCASE( "file records" )
    try
    {
        CInstallState state = BaseState();
        ASSERT_TRUE( state.HasInstalledRelease() );
        ASSERT_TRUE( GUCEF_NULL == state.FindFile( "BIN/game" ) );
        CInstallState::SFileRecord record = *state.FindFile( "data/a.pak" );
        record.size = 99;
        state.SetFile( record );
        ASSERT_TRUE( 3 == state.GetFiles().size() && 99 == state.FindFile( "data/a.pak" )->size );
        ASSERT_TRUE( state.RemoveFile( "data/a.pak" ) );
        ASSERT_FALSE( state.RemoveFile( "data/a.pak" ) );
        ASSERT_TRUE( 2 == state.GetFiles().size() );
        state.ClearFiles();
        ASSERT_TRUE( state.GetFiles().empty() );

        CORE::CICloneable* clone = BaseState().Clone();
        CInstallState* cloned = dynamic_cast< CInstallState* >( clone );
        ASSERT_TRUE( GUCEF_NULL != cloned && *cloned == BaseState() );
        GUCEF_DELETE clone;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "validation" )
    try
    {
        CInstallState state = BaseState();
        TReport report;
        state.format = "other";
        state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_UNKNOWN_FORMAT ) );

        state = BaseState(); state.manifestSha256 = "x";
        report.Clear(); state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_BAD_DIGEST ) );
        state = BaseState(); state.product = "a b";
        report.Clear(); state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_BAD_IDENTIFIER ) );

        state = BaseState();
        state.SetFile( MakeRecord( "../escape", Sha256Hex( "x" ), "core" ) );
        report.Clear(); state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_PATH_DOT_SEGMENT ) );
        state = BaseState();
        state.SetFile( MakeRecord( "data/b", "ABC", "core" ) );
        report.Clear(); state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_BAD_DIGEST ) );
        state = BaseState();
        state.SetFile( MakeRecord( "data/b", Sha256Hex( "b" ), "bad component" ) );
        report.Clear(); state.Validate( report );
        ASSERT_TRUE( report.HasError( TReport::ISSUE_BAD_IDENTIFIER ) );

        // nothing installed needs no identity
        CInstallState empty;
        empty.RecordAcceptedSequence( "product.one", "stable", 3 );
        ASSERT_TRUE( empty.IsValid() );
        empty.RecordAcceptedSequence( "bad product", "stable", 3 );
        ASSERT_FALSE( empty.IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "anti-rollback at the boundaries" )
    try
    {
        CInstallState state = BaseState();     // stable 7 installed and accepted, beta 12 accepted
        ASSERT_TRUE( CInstallState::SEQUENCE_ROLLBACK == state.AcceptsSequence( 6 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ALREADY_INSTALLED == state.AcceptsSequence( 7 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_NEWER == state.AcceptsSequence( 8 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ROLLBACK == state.AcceptsSequence( 0 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_NEWER == state.AcceptsSequence( GUCEF_UINT64MAX ) );

        ASSERT_TRUE( CInstallState::SEQUENCE_ROLLBACK == state.AcceptsSequence( "product.one", "beta", 11 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ALREADY_INSTALLED == state.AcceptsSequence( "product.one", "beta", 12 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_NEWER == state.AcceptsSequence( "product.one", "beta", 13 ) );

        // a product and channel never seen accept anything from 1
        ASSERT_TRUE( CInstallState::SEQUENCE_NEWER == state.AcceptsSequence( "product.two", "stable", 1 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ALREADY_INSTALLED == state.AcceptsSequence( "product.two", "stable", 0 ) );

        // the highest only rises
        ASSERT_FALSE( state.RecordAcceptedSequence( "product.one", "beta", 11 ) );
        ASSERT_TRUE( 12 == state.GetHighestAcceptedSequence( "product.one", "beta" ) );
        ASSERT_TRUE( state.RecordAcceptedSequence( "product.one", "beta", 12 ) );
        ASSERT_TRUE( state.RecordAcceptedSequence( "product.one", "beta", 20 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ROLLBACK == state.AcceptsSequence( "product.one", "beta", 19 ) );

        // the installed release counts as accepted even without a record of it
        CInstallState installedOnly;
        installedOnly.product = "product.one";
        installedOnly.channel = "stable";
        installedOnly.sequence = 30;
        ASSERT_TRUE( 30 == installedOnly.GetHighestAcceptedSequence( "product.one", "stable" ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_ROLLBACK == installedOnly.AcceptsSequence( 29 ) );
        ASSERT_FALSE( installedOnly.RecordAcceptedSequence( "product.one", "stable", 29 ) );
        ASSERT_TRUE( CInstallState::SEQUENCE_NEWER == installedOnly.AcceptsSequence( 31 ) );

        ASSERT_TRUE( CORE::CString( "rollback" ) == CInstallState::SequenceVerdictToString( CInstallState::SEQUENCE_ROLLBACK ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "malformed documents are refused" )
    try
    {
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( BaseState().Serialize( root, settings ) );
        CInstallState state;
        ASSERT_TRUE( state.Deserialize( root, settings ) );

        CORE::CDataNode broken( root );
        broken.SetAttribute( "format", "gucef-patcher-manifest-v1" );
        ASSERT_FALSE( state.Deserialize( broken, settings ) );
        broken = root;
        broken.SetAttribute( "sequence", "7x" );
        ASSERT_FALSE( state.Deserialize( broken, settings ) );

        // two records of one path
        broken = root;
        CORE::CDataNode* files = broken.FindChild( "files" );
        ASSERT_TRUE( GUCEF_NULL != files && files->GetNrOfDirectChildNodes() > 0 );
        if ( GUCEF_NULL != files && files->GetNrOfDirectChildNodes() > 0 )
        {
            CORE::CDataNode duplicate( *(*files->Begin()) );
            files->AddChild( duplicate );
            ASSERT_FALSE( state.Deserialize( broken, settings ) );

            broken = root;
            files = broken.FindChild( "files" );
            (*files->Begin())->SetAttribute( "size", "big" );
            ASSERT_FALSE( state.Deserialize( broken, settings ) );
        }
        ASSERT_TRUE( state == BaseState() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
