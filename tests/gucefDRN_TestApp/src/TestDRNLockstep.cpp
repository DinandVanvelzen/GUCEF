/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H
#include "gucefDRN_CDRNLockstepSequencer.h"
#define GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H
#include "gucefDRN_CDRNLockstepTurnQueue.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDRNLockstepGroup.h"
#include "TestDRNLockstep.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t) do { if ( !(t) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw CORE::CString( "required: " #t ); } } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef DRN::CDRNLockstepProtocol TProtocol;

/*-------------------------------------------------------------------------*/

/** The input of a member for one turn: count commands that all hold the text */
UInt32
MakeInput( CORE::CDynamicBuffer& buffer, UInt32 count, const CORE::CString& text )
{GUCEF_TRACE;

    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( count );
    for ( UInt32 i=0; i<count; ++i )
        writer.WriteSizedBytes( text.C_String(), text.Length() );
    return writer.GetOffset();
}

/*-------------------------------------------------------------------------*/

bool
GiveInput( DRN::CDRNLockstepSequencer& sequencer, UInt32 memberId, UInt32 turn, const CORE::CString& text = CORE::CString::Empty, UInt32 epoch = 1 )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CString whyNot;
    UInt32 size = MakeInput( buffer, text.IsNULLOrEmpty() ? 0 : 1, text );
    return sequencer.OnInput( memberId, epoch, turn, static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), size, whyNot );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CommandText( const DRN::CDRNLockstepTurn& turn, UInt32 index )
{GUCEF_TRACE;

    return CORE::CString( reinterpret_cast< const char* >( turn.GetCommandData( index ) ), turn.GetCommandSize( index ) );
}

/*-------------------------------------------------------------------------*/

/** A sequencer with members 1 to count that started */
void
StartSequencer( DRN::CDRNLockstepSequencer& sequencer, const DRN::CDRNLockstepSettings& settings, UInt32 count, UInt32 inputDelay )
{GUCEF_TRACE;

    sequencer.Reset( settings );
    for ( UInt32 i=0; i<count; ++i )
        sequencer.AddMember( "m" + CORE::ToString( i+1 ), CORE::CString::Empty, i+1 );
    sequencer.Start( inputDelay );
}

/*-------------------------------------------------------------------------*/

/** The run info of three members */
void
MakeRunInfo( DRN::CDRNLockstepRunInfo& info )
{GUCEF_TRACE;

    info.GetSettings().SetContentId( "content" );
    info.GetSettings().SetTicksPerTurn( 2 );
    info.GetSettings().SetInputDelayTurns( 3 );
    info.GetSettings().SetHashIntervalTurns( 5 );
    info.GetRunData() = "some seed";
    for ( UInt32 i=1; i<=3; ++i )
    {
        DRN::CDRNLockstepMemberInfo member;
        member.SetMemberId( i );
        member.SetName( "member " + CORE::ToString( i ) );
        member.SetPeerId( i );
        member.SetIsActive( true );
        member.SetEpoch( 1 );
        info.GetMembers().push_back( member );
    }
}

/*-------------------------------------------------------------------------*/

/** A turn with commands of members 1 to 3 */
void
FillTurn( DRN::CDRNLockstepTurn& turn, UInt32 number, UInt32& noise )
{GUCEF_TRACE;

    turn.Clear( number );
    for ( UInt32 memberId=1; memberId<=3; ++memberId )
    {
        CORE::CDynamicBuffer command;
        CTestDRNLockstepModel::MakeCommand( number + 1, ( noise >> 10 ) % 30, noise, command );
        turn.AddCommand( memberId, command.GetConstBufferPtr(), command.GetDataSize() );
    }
}

/*-------------------------------------------------------------------------*/

/** Plays turns by itself and keeps the log of it */
void
MakeLog( DRN::CDRNLockstepLog& log, UInt32 turns, UInt32 maxBytes, CTestDRNLockstepModel& model )
{GUCEF_TRACE;

    DRN::CDRNLockstepRunInfo info;
    MakeRunInfo( info );
    log.Begin( info, maxBytes );
    model.BeginLockstepRun( info );
    UInt32 noise = 99;
    DRN::CDRNLockstepTurn turn;
    for ( UInt32 i=0; i<turns; ++i )
    {
        FillTurn( turn, i, noise );
        for ( UInt32 tick=0; tick<info.GetSettings().GetTicksPerTurn(); ++tick )
            model.SimulateLockstepTick( turn, tick );
        log.AddTurn( turn );
        if ( 0 == ( i + 1 ) % info.GetSettings().GetHashIntervalTurns() )
            log.AddHash( model.GetLockstepStateHash() );
    }
}

/*-------------------------------------------------------------------------*/

/** Changes some bytes of the data, or its size, at random */
void
Damage( CORE::CDynamicBuffer& data, UInt32& noise )
{GUCEF_TRACE;

    UInt8* bytes = static_cast< UInt8* >( data.GetBufferPtr() );
    UInt32 size = data.GetDataSize();
    noise = noise * 1103515245u + 12345u;
    UInt32 changes = 1 + ( noise >> 16 ) % 4;
    for ( UInt32 i=0; i<changes && size > 0; ++i )
    {
        noise = noise * 1103515245u + 12345u;
        UInt32 where = ( noise >> 8 ) % size;
        noise = noise * 1103515245u + 12345u;
        bytes[ where ] = 0 == ( noise >> 30 ) ? 0xFF : (UInt8) ( noise >> 16 );
    }
    noise = noise * 1103515245u + 12345u;
    if ( size > 0 && 0 == ( noise >> 16 ) % 4 )
        data.SetDataSize( ( noise >> 18 ) % size );
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNLockstepTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN lockstep TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstep" );

    GUCEF_TESTFW_TESTCASE( "Test: The settings are checked, and survive a configuration and the wire" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            ASSERT_TRUE( settings.IsValid() );
            ASSERT_TRUE( !settings.IsEnabled() && settings.IsEveryMemberNeeded() && !settings.ContinuesAlone() );
            settings.SetIsEnabled( true );
            settings.SetIsEveryMemberNeeded( false );
            settings.SetContinuesAlone( true );
            settings.SetContentId( "a content id" );
            settings.SetTicksPerTurn( 4 );
            settings.SetInputDelayTurns( 7 );
            settings.SetMaxInputDelayTurns( 40 );
            settings.SetAdaptsInputDelay( false );
            settings.SetEndsOnDesync( false );
            settings.SetDropAfterMs( 1234 );
            settings.SetLeaderStallMs( 4321 );
            settings.SetMaxLogBytes( 123456 );
            CORE::CDataNode config( "Lockstep" );
            ASSERT_TRUE( settings.SaveConfig( config ) );
            DRN::CDRNLockstepSettings loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            ASSERT_TRUE( "a content id" == loaded.GetContentId() && 4 == loaded.GetTicksPerTurn() && 7 == loaded.GetInputDelayTurns() && 40 == loaded.GetMaxInputDelayTurns() &&
                         !loaded.AdaptsInputDelay() && !loaded.EndsOnDesync() && 1234 == loaded.GetDropAfterMs() && 4321 == loaded.GetLeaderStallMs() && 123456 == loaded.GetMaxLogBytes() );

            ASSERT_TRUE( loaded.IsEnabled() && !loaded.IsEveryMemberNeeded() && loaded.ContinuesAlone() );

            // and as a part of the settings of the session
            DRN::CDRNSessionSettings sessionSettings;
            sessionSettings.m_lockstep = settings;
            CORE::CDataNode sessionConfig( "Session" );
            ASSERT_TRUE( sessionSettings.SaveConfig( sessionConfig ) );
            DRN::CDRNSessionSettings loadedSession;
            ASSERT_TRUE( loadedSession.LoadConfig( sessionConfig ) );
            ASSERT_TRUE( loadedSession.m_lockstep.IsEnabled() && !loadedSession.m_lockstep.IsEveryMemberNeeded() && "a content id" == loadedSession.m_lockstep.GetContentId() );
            sessionSettings.m_lockstep.SetTicksPerTurn( 0 );
            CORE::CDataNode wrongConfig( "Session" );
            sessionSettings.SaveConfig( wrongConfig );
            ASSERT_TRUE( !loadedSession.LoadConfig( wrongConfig ) );

            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            settings.Write( writer );
            DRN::CDRNLockstepSettings read;
            DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
            ASSERT_TRUE( read.Read( reader ) && 0 == reader.GetRemaining() );
            ASSERT_TRUE( "a content id" == read.GetContentId() && 4 == read.GetTicksPerTurn() && 7 == read.GetInputDelayTurns() && !read.EndsOnDesync() );
            for ( UInt32 size=0; size<writer.GetOffset(); ++size )
            {
                DRN::CDRNWireReader cut( buffer.GetConstBufferPtr(), size );
                ASSERT_TRUE( !read.Read( cut ) );
            }

            CORE::CString whyNot;
            DRN::CDRNLockstepSettings wrong;
            wrong.SetMaxMembers( 33 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && !whyNot.IsNULLOrEmpty() );
            wrong = DRN::CDRNLockstepSettings();
            wrong.SetTicksPerTurn( 0 );
            ASSERT_TRUE( !wrong.IsValid() );
            wrong = DRN::CDRNLockstepSettings();
            wrong.SetInputDelayTurns( wrong.GetMaxInputDelayTurns() + 1 );
            ASSERT_TRUE( !wrong.IsValid() );
            wrong = DRN::CDRNLockstepSettings();
            wrong.SetMaxCommandBytes( wrong.GetMaxInputBytes() );
            ASSERT_TRUE( !wrong.IsValid() );
            // values that would overflow or never come: the largest that is taken, then one more
            wrong = DRN::CDRNLockstepSettings();
            wrong.SetHashIntervalTurns( TProtocol::MaxHashIntervalTurns );
            wrong.SetDropAfterMs( TProtocol::MaxDropAfterMs );
            wrong.SetRejoinIntervalMs( 3600000 );
            wrong.SetJoinTimeoutMs( 3600000 );
            wrong.SetLeaderStallMs( 3600000 );
            ASSERT_TRUE( wrong.IsValid() );
            wrong.SetHashIntervalTurns( TProtocol::MaxHashIntervalTurns + 1 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && 0 == whyNot.HasSubstr( "hashIntervalTurns", true ) );
            wrong.SetHashIntervalTurns( 0 );
            wrong.SetDropAfterMs( TProtocol::MaxDropAfterMs + 1 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && 0 == whyNot.HasSubstr( "dropAfterMs", true ) );
            wrong.SetDropAfterMs( 0 );
            wrong.SetRejoinIntervalMs( 3600001 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && 0 == whyNot.HasSubstr( "rejoinIntervalMs", true ) );
            wrong.SetRejoinIntervalMs( 0 );
            wrong.SetJoinTimeoutMs( 0 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && 0 == whyNot.HasSubstr( "joinTimeoutMs", true ) );
            wrong.SetJoinTimeoutMs( 1 );
            wrong.SetLeaderStallMs( 3600001 );
            ASSERT_TRUE( !wrong.IsValid( &whyNot ) && 0 == whyNot.HasSubstr( "leaderStallMs", true ) );
            wrong.SetLeaderStallMs( 0 );
            ASSERT_TRUE( wrong.IsValid() );
            wrong.SetHashIntervalTurns( GUCEF_UINT32MAX );
            DRN::CDRNWireWriter farWriter( buffer );
            wrong.Write( farWriter );
            DRN::CDRNWireReader farReader( buffer.GetConstBufferPtr(), farWriter.GetOffset() );
            ASSERT_TRUE( !read.Read( farReader ) );

            wrong = DRN::CDRNLockstepSettings();
            wrong.SetMaxCommandBytes( wrong.GetMaxInputBytes() );
            // what is not valid is not taken off the wire
            DRN::CDRNWireWriter wrongWriter( buffer );
            wrong.Write( wrongWriter );
            DRN::CDRNWireReader wrongReader( buffer.GetConstBufferPtr(), wrongWriter.GetOffset() );
            ASSERT_TRUE( !read.Read( wrongReader ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A turn survives the wire, a cut or oversized one is refused" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetMaxCommandsPerTurn( 2 );
            settings.SetMaxCommandBytes( 100 );
            settings.SetMaxInputBytes( 250 );
            settings.SetMaxMembers( 4 );
            DRN::CDRNLockstepTurn turn;
            turn.Clear( 77 );
            turn.AddCommand( 1, "one", 3 );
            turn.AddCommand( 1, "eleven", 6 );
            turn.AddCommand( 4, "four", 4 );
            DRN::CDRNLockstepRosterChange change;
            change.SetKind( DRN::CDRNLockstepRosterChange::KIND_DROPPED );
            change.SetMemberId( 2 );
            change.SetReason( DRN::DRN_LOCKSTEP_DROP_VOTED );
            turn.AddRosterChange( change );
            turn.SetNewInputDelay( 9 );

            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            turn.Write( writer );
            DRN::CDRNLockstepTurn read;
            DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
            REQUIRE_TRUE( read.Read( reader, settings ) );
            REQUIRE_TRUE( 77 == read.GetTurn() && 3 == read.GetCommandCount() && 1 == read.GetRosterChangeCount() && 9 == read.GetNewInputDelay() );
            ASSERT_TRUE( "one" == CommandText( read, 0 ) && "eleven" == CommandText( read, 1 ) && "four" == CommandText( read, 2 ) );
            ASSERT_TRUE( 1 == read.GetCommandMember( 1 ) && 4 == read.GetCommandMember( 2 ) && 13 == read.GetCommandBytes() );
            ASSERT_TRUE( 2 == read.GetRosterChange( 0 ).GetMemberId() && DRN::DRN_LOCKSTEP_DROP_VOTED == read.GetRosterChange( 0 ).GetReason() );
            for ( UInt32 size=0; size<writer.GetOffset(); ++size )
            {
                DRN::CDRNWireReader cut( buffer.GetConstBufferPtr(), size );
                ASSERT_TRUE( !read.Read( cut, settings ) );
            }

            // a command too large, too many of a member, a member beyond the roster
            CORE::CDynamicBuffer large( 200, true );
            large.SetDataSize( 101 );
            memset( large.GetBufferPtr(), 5, 101 );
            for ( UInt32 i=0; i<3; ++i )
            {
                turn.Clear( 1 );
                if ( 0 == i )
                    turn.AddCommand( 1, large.GetConstBufferPtr(), 101 );
                else
                if ( 1 == i )
                {
                    turn.AddCommand( 1, "a", 1 );
                    turn.AddCommand( 1, "b", 1 );
                    turn.AddCommand( 1, "c", 1 );
                }
                else
                    turn.AddCommand( 5, "a", 1 );
                DRN::CDRNWireWriter wrongWriter( buffer );
                turn.Write( wrongWriter );
                DRN::CDRNWireReader wrongReader( buffer.GetConstBufferPtr(), wrongWriter.GetOffset() );
                ASSERT_TRUE( !read.Read( wrongReader, settings ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The queue of turns keeps its order while it grows and wraps" )
        try
        {
            DRN::CDRNLockstepTurnQueue queue;
            UInt32 pushed = 0;
            UInt32 popped = 0;
            for ( UInt32 round=0; round<50; ++round )
            {
                for ( UInt32 i=0; i<round%7+1; ++i )
                    queue.Push( pushed++ ).AddCommand( 1, "xyz", 3 );
                while ( queue.GetCount() > round / 2 )
                {
                    ASSERT_TRUE( queue.Get( 0 ).GetTurn() == popped );
                    ++popped;
                    queue.Pop();
                }
                for ( UInt32 i=0; i<queue.GetCount(); ++i )
                    ASSERT_TRUE( queue.Get( i ).GetTurn() == popped + i && 1 == queue.Get( i ).GetCommandCount() );
                ASSERT_TRUE( queue.GetCommandBytes() == (UInt64) queue.GetCount() * 3 );
            }
            queue.Push( pushed );
            queue.PopBack();
            ASSERT_TRUE( queue.GetCount() == pushed - popped );
            queue.Clear();
            ASSERT_TRUE( queue.IsEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The members whose state differs are those outside the largest group" )
        try
        {
            DRN::CDRNLockstepDesyncInfo info;
            DRN::CDRNLockstepDesyncInfo::TMemberIdVector differing;
            info.SetTurn( 59 );
            info.Add( 1, 10 );
            info.Add( 2, 10 );
            ASSERT_TRUE( !info.HasDifference() );
            info.Add( 4, 11 );
            ASSERT_TRUE( info.HasDifference() );
            info.GetDifferingMembers( differing );
            ASSERT_TRUE( 1 == differing.size() && 4 == differing[ 0 ] );

            // the host is the odd one out
            info.Clear();
            info.Add( 1, 9 );
            info.Add( 2, 10 );
            info.Add( 3, 10 );
            info.GetDifferingMembers( differing );
            ASSERT_TRUE( 1 == differing.size() && 1 == differing[ 0 ] );

            // as many on both sides: the side of the host counts
            info.Clear();
            info.Add( 1, 9 );
            info.Add( 2, 10 );
            info.GetDifferingMembers( differing );
            ASSERT_TRUE( 1 == differing.size() && 2 == differing[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The host seals a turn when all input is there, in the order of the members whatever came first" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            DRN::CDRNLockstepSequencer sequencer;
            StartSequencer( sequencer, settings, 3, 2 );
            DRN::CDRNLockstepSequencer::TMemberIdVector waited;
            DRN::CDRNLockstepTurn turn;
            ASSERT_TRUE( GiveInput( sequencer, 3, 0, "c" ) && GiveInput( sequencer, 1, 0, "a" ) && GiveInput( sequencer, 1, 1 ) );
            ASSERT_TRUE( !sequencer.CanSeal() );
            sequencer.GetWaitedFor( waited );
            ASSERT_TRUE( 1 == waited.size() && 2 == waited[ 0 ] );
            ASSERT_TRUE( GiveInput( sequencer, 2, 0, "b" ) );
            REQUIRE_TRUE( sequencer.CanSeal() );
            sequencer.Seal( turn );
            REQUIRE_TRUE( 0 == turn.GetTurn() && 3 == turn.GetCommandCount() );
            ASSERT_TRUE( "a" == CommandText( turn, 0 ) && "b" == CommandText( turn, 1 ) && "c" == CommandText( turn, 2 ) );
            ASSERT_TRUE( !sequencer.CanSeal() && 1 == sequencer.GetNextTurn() );

            // without member 2 from the next turn on, its input that is late counts for nothing
            ASSERT_TRUE( GiveInput( sequencer, 3, 1 ) );
            ASSERT_TRUE( sequencer.DropMember( 2, DRN::DRN_LOCKSTEP_DROP_BY_HOST ) && !sequencer.DropMember( 2, DRN::DRN_LOCKSTEP_DROP_BY_HOST ) );
            ASSERT_TRUE( !sequencer.DropMember( 1, DRN::DRN_LOCKSTEP_DROP_BY_HOST ) );
            ASSERT_TRUE( GiveInput( sequencer, 2, 1, "late" ) );
            REQUIRE_TRUE( sequencer.CanSeal() );
            sequencer.Seal( turn );
            ASSERT_TRUE( 0 == turn.GetCommandCount() && 1 == turn.GetRosterChangeCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The host refuses input that is out of turn, too far ahead, malformed or beyond a limit" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetMaxInputDelayTurns( 5 );
            settings.SetMaxCommandsPerTurn( 3 );
            settings.SetMaxCommandBytes( 10 );
            settings.SetMaxInputBytes( 64 );
            DRN::CDRNLockstepSequencer sequencer;
            CORE::CDynamicBuffer buffer;
            CORE::CString whyNot;

            sequencer.Reset( settings );
            sequencer.AddMember( "a", CORE::CString::Empty, 1 );
            ASSERT_TRUE( !GiveInput( sequencer, 1, 0 ) );           // before the start
            StartSequencer( sequencer, settings, 2, 2 );
            ASSERT_TRUE( !GiveInput( sequencer, 3, 0 ) );           // nobody
            ASSERT_TRUE( !GiveInput( sequencer, 0, 0 ) );
            ASSERT_TRUE( !GiveInput( sequencer, GUCEF_UINT32MAX, 0 ) );
            ASSERT_TRUE( !GiveInput( sequencer, 2, 1 ) );           // leaves one out
            ASSERT_TRUE( !GiveInput( sequencer, 2, 0, "", 2 ) );    // an epoch it does not have
            ASSERT_TRUE( !GiveInput( sequencer, 2, 0, "12345678901" ) );
            UInt32 size = MakeInput( buffer, 4, "a" );
            const UInt8* data = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
            ASSERT_TRUE( !sequencer.OnInput( 2, 1, 0, data, size, whyNot ) );
            size = MakeInput( buffer, 2, "abc" );
            data = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
            ASSERT_TRUE( !sequencer.OnInput( 2, 1, 0, data, size - 1, whyNot ) );
            ASSERT_TRUE( !sequencer.OnInput( 2, 1, 0, data, 0, whyNot ) );
            // more commands claimed than there are bytes
            UInt8 claim[ 5 ] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x0F };
            ASSERT_TRUE( !sequencer.OnInput( 2, 1, 0, claim, 5, whyNot ) );
            ASSERT_TRUE( sequencer.OnInput( 2, 1, 0, data, size, whyNot ) );
            ASSERT_TRUE( !GiveInput( sequencer, 2, 0 ) );           // twice
            for ( UInt32 turn=1; turn<5; ++turn )
                ASSERT_TRUE( GiveInput( sequencer, 2, turn ) );
            ASSERT_TRUE( !GiveInput( sequencer, 2, 5 ) );           // beyond the largest input delay

            // hashes, votes and progress that cannot be
            ASSERT_TRUE( !sequencer.OnHash( 2, 1, 9, 1, whyNot ) );
            ASSERT_TRUE( !sequencer.OnHash( 2, 1, 8, 1, whyNot ) );
            ASSERT_TRUE( !sequencer.OnLoaded( 2, 1, 0, 1, whyNot ) );
            ASSERT_TRUE( !sequencer.OnVote( 2, 7, true, whyNot ) );
            UInt32 votes = 0;
            while ( votes < 1000 && sequencer.OnVote( 2, 1, true, whyNot ) )
                ++votes;
            ASSERT_TRUE( votes <= TProtocol::MaxVotesPerStall );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: More than half of the members that are there vote a missing one out" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            DRN::CDRNLockstepSequencer sequencer;
            DRN::CDRNLockstepSequencer::TMemberIdVector dropped;
            CORE::CString whyNot;
            StartSequencer( sequencer, settings, 5, 2 );
            for ( UInt32 i=1; i<=4; ++i )
                ASSERT_TRUE( GiveInput( sequencer, i, 0 ) );
            ASSERT_TRUE( sequencer.OnVote( 1, 5, true, whyNot ) && sequencer.OnVote( 2, 5, true, whyNot ) );
            ASSERT_TRUE( !sequencer.ApplyVotes( dropped ) );        // half is not more than half
            ASSERT_TRUE( sequencer.OnVote( 5, 5, true, whyNot ) );
            ASSERT_TRUE( !sequencer.ApplyVotes( dropped ) );        // its own vote counts for nothing
            ASSERT_TRUE( sequencer.OnVote( 2, 5, false, whyNot ) && sequencer.OnVote( 3, 5, true, whyNot ) );
            ASSERT_TRUE( !sequencer.ApplyVotes( dropped ) );        // one took it back
            ASSERT_TRUE( sequencer.OnVote( 4, 5, true, whyNot ) );
            ASSERT_TRUE( sequencer.ApplyVotes( dropped ) && 1 == dropped.size() && 5 == dropped[ 0 ] );
            ASSERT_TRUE( sequencer.CanSeal() );
            // nobody is voted out who is not waited for
            ASSERT_TRUE( sequencer.OnVote( 1, 2, true, whyNot ) && sequencer.OnVote( 3, 2, true, whyNot ) && sequencer.OnVote( 4, 2, true, whyNot ) );
            ASSERT_TRUE( !sequencer.ApplyVotes( dropped ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The first round of hashes with a difference is given once, whatever comes later" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetHashIntervalTurns( 5 );
            DRN::CDRNLockstepSequencer sequencer;
            StartSequencer( sequencer, settings, 3, 2 );
            DRN::CDRNLockstepTurn turn;
            DRN::CDRNLockstepDesyncInfo desync;
            CORE::CString whyNot;
            for ( UInt32 i=0; i<20; ++i )
            {
                for ( UInt32 m=1; m<=3; ++m )
                    ASSERT_TRUE( GiveInput( sequencer, m, i ) );
                sequencer.Seal( turn );
            }
            ASSERT_TRUE( sequencer.OnHash( 1, 1, 4, 100, whyNot ) && sequencer.OnHash( 1, 1, 9, 200, whyNot ) );
            ASSERT_TRUE( sequencer.OnHash( 3, 1, 4, 100, whyNot ) && sequencer.OnHash( 3, 1, 9, 201, whyNot ) );
            ASSERT_TRUE( !sequencer.TakeDesync( desync ) );
            ASSERT_TRUE( sequencer.OnHash( 2, 1, 4, 100, whyNot ) && !sequencer.TakeDesync( desync ) );
            ASSERT_TRUE( sequencer.OnHash( 2, 1, 9, 200, whyNot ) );
            REQUIRE_TRUE( sequencer.TakeDesync( desync ) );
            DRN::CDRNLockstepDesyncInfo::TMemberIdVector differing;
            desync.GetDifferingMembers( differing );
            ASSERT_TRUE( 9 == desync.GetTurn() && 3 == desync.GetMemberIds().size() && 1 == differing.size() && 3 == differing[ 0 ] );
            ASSERT_TRUE( !sequencer.OnHash( 2, 1, 9, 200, whyNot ) );       // twice
            ASSERT_TRUE( sequencer.OnHash( 1, 1, 14, 5, whyNot ) && sequencer.OnHash( 2, 1, 14, 6, whyNot ) && sequencer.OnHash( 3, 1, 14, 7, whyNot ) );
            ASSERT_TRUE( !sequencer.TakeDesync( desync ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The input delay grows after a wait and shrinks after calm windows, each change in a sealed turn" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetTicksPerTurn( 1 );
            settings.SetTickIntervalUs( 10000 );
            settings.SetMaxInputDelayTurns( 30 );
            settings.SetAdaptWindowMs( 100 );
            DRN::CDRNLockstepSequencer sequencer;
            StartSequencer( sequencer, settings, 1, 4 );
            DRN::CDRNLockstepTurn turn;
            UInt64 now = 1000000;
            UInt32 told = 0;
            for ( UInt32 i=0; i<20; ++i, now+=10000 )
            {
                ASSERT_TRUE( GiveInput( sequencer, 1, i ) );
                sequencer.Seal( turn );
                if ( 0 != turn.GetNewInputDelay() )
                    told = turn.GetNewInputDelay();
                sequencer.OnTurnExecuted( i, 0, 10 == i ? 15000 : 0, now );
            }
            ASSERT_TRUE( 6 == told && 6 == sequencer.GetInputDelay() );

            for ( UInt32 i=20; i<120; ++i, now+=10000 )
            {
                ASSERT_TRUE( GiveInput( sequencer, 1, i ) );
                sequencer.Seal( turn );
                sequencer.OnTurnExecuted( i, 5, 0, now );
            }
            ASSERT_TRUE( sequencer.GetInputDelay() < 6 );

            // it stays within its bounds
            for ( UInt32 i=120; i<2000; ++i, now+=10000 )
            {
                ASSERT_TRUE( GiveInput( sequencer, 1, i ) );
                sequencer.Seal( turn );
                sequencer.OnTurnExecuted( i, 0, 1000000, now );
            }
            ASSERT_TRUE( 30 == sequencer.GetInputDelay() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A log goes to a file and back and replays to the same hashes, a changed one does not" )
        try
        {
            CTestDRNLockstepModel model;
            model.captureAtTurn = 503;
            DRN::CDRNLockstepLog log;
            MakeLog( log, 503, 0, model );
            ASSERT_TRUE( 503 == log.GetTurnCount() && 100 == log.GetHashCount() && log.IsComplete() && model.captured );

            TESTFW::CScopedTestDir dir( "gucefDRN_TestApp_Lockstep" );
            CORE::CString path = CORE::CombinePath( dir.GetPath(), "run.lockstep" );
            REQUIRE_TRUE( log.SaveToFile( path ) );
            DRN::CDRNLockstepLog loaded;
            REQUIRE_TRUE( loaded.LoadFromFile( path ) );
            ASSERT_TRUE( 503 == loaded.GetTurnCount() && 100 == loaded.GetHashCount() && 3 == loaded.GetRunInfo().GetMembers().size() && "member 2" == loaded.GetRunInfo().GetMembers()[ 1 ].GetName() );
            ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( loaded, 503, model.capturedHash ) );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( log, loaded, 100 ) );

            DRN::CDRNLockstepTurn turn;
            bool hasHash = false;
            UInt64 hash = 0;
            for ( UInt32 i=0; i<503; ++i )
                ASSERT_TRUE( loaded.GetTurn( i, turn, hasHash, hash ) && turn.GetTurn() == i && 3 == turn.GetCommandCount() && hasHash == ( 0 == ( i+1 ) % 5 ) );
            ASSERT_TRUE( !loaded.GetTurn( 503, turn, hasHash, hash ) );

            // another simulation gets elsewhere, and the replay tells where
            CTestDRNLockstepModel other;
            other.corruptAtTurn = 222;
            bool differs = false;
            UInt32 differentTurn = 0;
            ASSERT_TRUE( loaded.Replay( other, differs, differentTurn ) && differs && 224 == differentTurn );

            // a damaged or cut file is refused
            CORE::CDynamicBuffer buffer;
            log.SaveToBuffer( buffer );
            for ( UInt32 i=0; i<buffer.GetDataSize(); i+=buffer.GetDataSize()/50 )
            {
                CORE::CDynamicBuffer damaged( buffer );
                static_cast< UInt8* >( damaged.GetBufferPtr() )[ i ] ^= 0x10;
                ASSERT_TRUE( !loaded.LoadFromBuffer( damaged.GetConstBufferPtr(), damaged.GetDataSize() ) );
                ASSERT_TRUE( !loaded.LoadFromBuffer( buffer.GetConstBufferPtr(), i ) );
            }
            ASSERT_TRUE( !loaded.LoadFromFile( CORE::CombinePath( dir.GetPath(), "missing" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A log keeps to its size, and can start with a state" )
        try
        {
            CTestDRNLockstepModel model;
            DRN::CDRNLockstepLog log;
            MakeLog( log, 1000, 20000, model );
            ASSERT_TRUE( !log.IsComplete() && log.GetTurnCount() > 50 && log.GetTurnCount() < 1000 );
            CORE::CDynamicBuffer buffer;
            log.SaveToBuffer( buffer );
            ASSERT_TRUE( buffer.GetDataSize() < 21000 );
            ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( log ) );

            // the state after 20 turns, and 20 turns from there
            DRN::CDRNLockstepRunInfo info;
            MakeRunInfo( info );
            CTestDRNLockstepModel first;
            first.BeginLockstepRun( info );
            UInt32 noise = 5;
            DRN::CDRNLockstepTurn turn;
            CORE::CDynamicBuffer state;
            log.Begin( info, 0 );
            for ( UInt32 i=0; i<40; ++i )
            {
                if ( 20 == i )
                {
                    ASSERT_TRUE( first.SaveLockstepState( state ) );
                    log.SetStartState( 20, state );
                }
                FillTurn( turn, i, noise );
                first.SimulateLockstepTick( turn, 0 );
                first.SimulateLockstepTick( turn, 1 );
                ASSERT_TRUE( log.AddTurn( turn ) && !log.AddTurn( turn ) );
                if ( i > 20 && 0 == ( i+1 ) % 5 )
                    ASSERT_TRUE( log.AddHash( first.GetLockstepStateHash() ) );
            }
            DRN::CDRNLockstepLog loaded;
            log.SaveToBuffer( buffer );
            REQUIRE_TRUE( loaded.LoadFromBuffer( buffer.GetConstBufferPtr(), buffer.GetDataSize() ) );
            ASSERT_TRUE( loaded.HasStartState() && 20 == loaded.GetFirstTurn() && 20 == loaded.GetTurnCount() && 4 == loaded.GetHashCount() );
            ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( loaded ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Randomly damaged data is taken within the limits or refused" )
        try
        {
            DRN::CDRNLockstepRunInfo info;
            MakeRunInfo( info );
            info.GetSettings().SetMaxCommandBytes( 64 );
            info.GetSettings().SetMaxCommandsPerTurn( 4 );
            UInt32 noise = 4711;
            CORE::CDynamicBuffer turnData;
            CORE::CDynamicBuffer infoData;
            CORE::CDynamicBuffer desyncData;
            DRN::CDRNLockstepTurn turn;
            FillTurn( turn, 300, noise );
            DRN::CDRNLockstepRosterChange change;
            change.SetKind( DRN::CDRNLockstepRosterChange::KIND_ADDED );
            change.SetMemberId( 2 );
            change.SetEpoch( 3 );
            change.SetActiveFromTurn( 310 );
            turn.AddRosterChange( change );
            DRN::CDRNWireWriter turnWriter( turnData );
            turn.Write( turnWriter );
            turnData.SetDataSize( turnWriter.GetOffset() );
            DRN::CDRNWireWriter infoWriter( infoData );
            info.Write( infoWriter );
            infoData.SetDataSize( infoWriter.GetOffset() );
            DRN::CDRNLockstepDesyncInfo desync;
            desync.SetTurn( 9 );
            desync.Add( 1, 1 );
            desync.Add( 2, 2 );
            DRN::CDRNWireWriter desyncWriter( desyncData );
            desync.Write( desyncWriter );
            desyncData.SetDataSize( desyncWriter.GetOffset() );

            DRN::CDRNLockstepSequencer sequencer;
            StartSequencer( sequencer, info.GetSettings(), 3, 3 );
            CORE::CDynamicBuffer input;
            UInt32 inputSize = MakeInput( input, 3, "some command" );
            input.SetDataSize( inputSize );

            UInt32 refused = 0;
            for ( UInt32 i=0; i<20000; ++i )
            {
                CORE::CDynamicBuffer data( turnData );
                Damage( data, noise );
                DRN::CDRNWireReader reader( data );
                if ( turn.Read( reader, info.GetSettings() ) )
                {
                    for ( UInt32 n=0; n<turn.GetCommandCount(); ++n )
                        ASSERT_TRUE( turn.GetCommandMember( n ) >= 1 && turn.GetCommandMember( n ) <= info.GetSettings().GetMaxMembers() && turn.GetCommandSize( n ) <= 64 );
                    ASSERT_TRUE( turn.GetCommandCount() <= 4 * info.GetSettings().GetMaxMembers() );
                }
                else
                    ++refused;

                data = infoData;
                Damage( data, noise );
                DRN::CDRNWireReader infoReader( data );
                DRN::CDRNLockstepRunInfo readInfo;
                if ( readInfo.Read( infoReader ) )
                    ASSERT_TRUE( readInfo.GetSettings().IsValid() && readInfo.GetMembers().size() <= readInfo.GetSettings().GetMaxMembers() );

                data = desyncData;
                Damage( data, noise );
                DRN::CDRNWireReader desyncReader( data );
                if ( desync.Read( desyncReader ) )
                    ASSERT_TRUE( desync.GetMemberIds().size() == desync.GetHashes().size() && desync.GetMemberIds().size() <= TProtocol::MaxMembers );

                data = input;
                Damage( data, noise );
                CORE::CString whyNot;
                for ( UInt32 m=1; m<=3; ++m )
                    sequencer.OnInput( m, 1, sequencer.FindMember( m )->GetNextInputTurn(), static_cast< const UInt8* >( data.GetConstBufferPtr() ), data.GetDataSize(), whyNot );
                while ( sequencer.CanSeal() )
                {
                    sequencer.Seal( turn );
                    ASSERT_TRUE( turn.GetCommandCount() <= 12 );
                }
            }
            ASSERT_TRUE( refused > 1000 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
