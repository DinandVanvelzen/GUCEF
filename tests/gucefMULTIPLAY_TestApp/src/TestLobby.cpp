/*
 *  gucefMULTIPLAY_TestApp: Application for testing gucefMULTIPLAY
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H
#include "gucefMULTIPLAY_CMultiplayGlobal.h"
#define GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H
#endif /* GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPump.h"
#include "TestLobbyService.h"
#include "TestLobbyRecorder.h"
#include "TestLobby.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/** Records the failure and abandons the test case, for what the rest of it needs */
#define REQUIRE_TRUE(t) do { if ( !(t) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw CORE::CString( "required: " #t ); } } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A lobby with a boss (alice), two players (bob, carol) and a spectator (dave) */
class CLobbyFixture
{
    public:

    MULTIPLAY::CLobbyRules rules;
    MULTIPLAY::CLobbyCreateParams params;
    CTestLobbyService services[ 4 ];
    MULTIPLAY::CILobbyPtr alice;
    MULTIPLAY::CILobbyPtr bob;
    MULTIPLAY::CILobbyPtr carol;
    MULTIPLAY::CILobbyPtr dave;
    CLobbyRecorder aliceEvents;
    CLobbyRecorder bobEvents;
    CLobbyRecorder carolEvents;
    CLobbyRecorder daveEvents;
    CORE::CString lobbyId;

    CLobbyFixture( void )
    {
        params.m_name = "Test lobby";
        params.m_gameId = "testgame";
        params.m_gameVersion = "1.0";
        params.m_maxPlayers = 4;
        params.m_allowSpectators = true;
        params.m_isPublic = false;
        params.m_topology = MULTIPLAY::GAMETOPOLOGY_CLIENT_SERVER;

        MULTIPLAY::CLobbySettingDef map;
        map.m_key = "map";
        map.m_type = MULTIPLAY::CLobbySettingDef::TYPE_ENUM;
        map.m_options.push_back( "dust" );
        map.m_options.push_back( "ice" );
        map.m_defaultValue = "dust";
        map.m_changePolicy = MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_BOSS;
        params.m_schema.AddSetting( map );

        MULTIPLAY::CLobbySettingDef speed;
        speed.m_key = "speed";
        speed.m_type = MULTIPLAY::CLobbySettingDef::TYPE_INT;
        speed.m_hasRange = true;
        speed.m_minValue = 1;
        speed.m_maxValue = 5;
        speed.m_defaultValue = "3";
        speed.m_changePolicy = MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_VOTE;
        params.m_schema.AddSetting( speed );

        MULTIPLAY::CLobbySettingDef handicap;
        handicap.m_key = "handicap";
        handicap.m_type = MULTIPLAY::CLobbySettingDef::TYPE_INT;
        handicap.m_hasRange = true;
        handicap.m_minValue = 0;
        handicap.m_maxValue = 100;
        handicap.m_defaultValue = "0";
        handicap.m_changePolicy = MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_OWNER;
        params.m_schema.AddSetting( handicap );

        params.m_schema.m_factions.push_back( "arm" );
        params.m_schema.m_factions.push_back( "core" );
        params.m_schema.m_colours.push_back( "red" );
        params.m_schema.m_colours.push_back( "blue" );
        params.m_schema.m_colours.push_back( "green" );
        params.m_schema.m_colours.push_back( "yellow" );
        params.m_schema.m_uniqueColours = true;

        rules.m_minPlayers = 2;
        rules.m_countdownInSecs = 3;
        rules.m_voteDurationInSecs = 30;
        rules.m_requireAllReady = true;
        rules.m_allowForceStart = true;
        rules.m_startByVote = true;
        rules.m_closeWhenHostLeaves = false;
    }

    ~CLobbyFixture()
    {
        CTestLobbyService::Reset();
    }

    bool Connect( UInt32 index, const char* id, const char* name )
    {
        MULTIPLAY::CPlayerIdentity identity;
        identity.userId = id;
        identity.displayName = name;
        CTestLobbyService& service = services[ index ];
        service.SetRules( rules );
        service.SetSecondInMs( 20 );
        CORE::CString::StringVector endpoints;
        endpoints.push_back( "udp://127.0.0.1:" + CORE::ToString( 5001 + index ) );
        service.SetLocalEndpoints( endpoints );
        CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
        return service.Connect( identity, future ) && service.IsConnected();
    }

    MULTIPLAY::CILobbyPtr Join( UInt32 index, bool asSpectator )
    {
        CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
        MULTIPLAY::CILobbyPtr lobby;
        if ( services[ index ].JoinLobby( lobbyId, CORE::CString::Empty, asSpectator, future ) )
            MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, lobby );
        return lobby;
    }

    bool Setup( void )
    {
        if ( !Connect( 0, "alice-id", "Alice" ) || !Connect( 1, "bob-id", "Bob" ) ||
             !Connect( 2, "carol-id", "Carol" ) || !Connect( 3, "dave-id", "Dave" ) )
            return false;

        CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
        if ( !services[ 0 ].CreateLobby( params, future ) || !MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, alice ) )
            return false;
        aliceEvents.Watch( alice );
        lobbyId = alice->GetState().m_lobbyId;

        bob = Join( 1, false );
        bobEvents.Watch( bob );
        carol = Join( 2, false );
        carolEvents.Watch( carol );
        dave = Join( 3, true );
        daveEvents.Watch( dave );
        return !bob.IsNULL() && !carol.IsNULL() && !dave.IsNULL();
    }

    bool AllReady( void )
    {
        return alice->SetReady( true ) && bob->SetReady( true ) && carol->SetReady( true );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static MULTIPLAY::CLobbyMember
MakeMember( const char* id, MULTIPLAY::TLobbyMemberRole role, Int32 slot, UInt32 joinOrder )
{
    MULTIPLAY::CLobbyMember member;
    member.m_id = id;
    member.m_name = id;
    member.m_role = role;
    member.m_slot = slot;
    member.m_joinOrder = joinOrder;
    return member;
}

/*-------------------------------------------------------------------------*/

void
PerformLobbyTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING lobby TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "Lobby" );

    TTestLobbyServiceFactory testServiceFactory;
    MULTIPLAY::CMultiplayGlobal::Instance()->GetLobbyServiceFactory().RegisterConcreteFactory( CTestLobbyService::ServiceName, &testServiceFactory );

    GUCEF_TESTFW_TESTCASE( "Test: Setting definitions check types, ranges, steps and options" )
        try
        {
            CORE::CString reason;
            MULTIPLAY::CLobbySettingDef def;
            def.m_key = "speed";
            def.m_type = MULTIPLAY::CLobbySettingDef::TYPE_INT;
            def.m_hasRange = true;
            def.m_minValue = 1;
            def.m_maxValue = 9;
            def.m_step = 2;
            ASSERT_TRUE( def.IsValidValue( "3", reason ) );
            ASSERT_FALSE( def.IsValidValue( "4", reason ) );        // not a step from the minimum
            ASSERT_FALSE( def.IsValidValue( "11", reason ) );       // out of range
            ASSERT_FALSE( def.IsValidValue( "fast", reason ) );
            ASSERT_FALSE( def.IsValidValue( "3.5", reason ) );

            def.m_type = MULTIPLAY::CLobbySettingDef::TYPE_FLOAT;
            def.m_step = 0;
            ASSERT_TRUE( def.IsValidValue( "3.5", reason ) );

            def.m_type = MULTIPLAY::CLobbySettingDef::TYPE_BOOL;
            ASSERT_TRUE( def.IsValidValue( "true", reason ) );
            ASSERT_FALSE( def.IsValidValue( "maybe", reason ) );

            def.m_type = MULTIPLAY::CLobbySettingDef::TYPE_ENUM;
            def.m_options.push_back( "dust" );
            ASSERT_TRUE( def.IsValidValue( "dust", reason ) );
            ASSERT_FALSE( def.IsValidValue( "lava", reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );

            // The schema survives its config
            CLobbyFixture fixture;
            CORE::CDataNode config;
            ASSERT_TRUE( fixture.params.SaveConfig( config ) );
            MULTIPLAY::CLobbyCreateParams loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            ASSERT_TRUE( 3 == loaded.m_schema.m_settings.size() );
            const MULTIPLAY::CLobbySettingDef* speed = loaded.m_schema.FindSetting( "speed" );
            ASSERT_TRUE( GUCEF_NULL != speed );
            if ( GUCEF_NULL != speed )
            {
                ASSERT_TRUE( speed->m_hasRange && 1 == speed->m_minValue && 5 == speed->m_maxValue );
                ASSERT_TRUE( MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_VOTE == speed->m_changePolicy );
            }
            ASSERT_TRUE( 2 == loaded.m_schema.m_factions.size() );
            ASSERT_TRUE( 4 == loaded.m_schema.m_colours.size() && loaded.m_schema.m_uniqueColours );
            ASSERT_TRUE( "testgame" == loaded.m_gameId && 4 == loaded.m_maxPlayers );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A duration setting is a whole number of minutes that is checked like a number, kept in the config and compared as a number" )
        try
        {
            CORE::CString reason;
            MULTIPLAY::CLobbySettingDef def;
            def.m_key = "turnMinutes";
            def.m_type = MULTIPLAY::CLobbySettingDef::TYPE_DURATION;
            def.m_hasRange = true;
            def.m_minValue = 0;
            def.m_maxValue = 86400;
            def.m_step = 1;
            def.m_defaultValue = "720";
            ASSERT_TRUE( def.IsValidValue( "0", reason ) && def.IsValidValue( "720", reason ) && def.IsValidValue( "7680", reason ) && def.IsValidValue( "86400", reason ) );
            ASSERT_FALSE( def.IsValidValue( "86401", reason ) );
            ASSERT_FALSE( def.IsValidValue( "-1", reason ) );
            ASSERT_FALSE( def.IsValidValue( "12h", reason ) );
            ASSERT_FALSE( def.IsValidValue( "1.5", reason ) );          // the resolution is one minute
            ASSERT_FALSE( def.IsValidValue( "", reason ) );
            ASSERT_TRUE( def.IsSameValue( "90", "90.0" ) && !def.IsSameValue( "90", "91" ) );
            ASSERT_TRUE( CORE::CString( "duration" ) == MULTIPLAY::CLobbySettingDef::TypeToString( MULTIPLAY::CLobbySettingDef::TYPE_DURATION ) );
            ASSERT_TRUE( MULTIPLAY::CLobbySettingDef::TYPE_DURATION == MULTIPLAY::CLobbySettingDef::StringToType( "Duration" ) );
            ASSERT_TRUE( MULTIPLAY::CLobbySettingDef::TYPE_STRING == MULTIPLAY::CLobbySettingDef::StringToType( "durations" ) );

            // the schema keeps the kind through its config
            MULTIPLAY::CLobbyCreateParams params;
            params.m_schema.AddSetting( def );
            CORE::CDataNode config;
            ASSERT_TRUE( params.SaveConfig( config ) );
            MULTIPLAY::CLobbyCreateParams loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            const MULTIPLAY::CLobbySettingDef* copy = loaded.m_schema.FindSetting( "turnMinutes" );
            ASSERT_TRUE( GUCEF_NULL != copy );
            if ( GUCEF_NULL != copy )
                ASSERT_TRUE( MULTIPLAY::CLobbySettingDef::TYPE_DURATION == copy->m_type && copy->m_hasRange && 86400 == copy->m_maxValue && "720" == copy->m_defaultValue );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A setting has a unit and can be gated by another setting; both survive the config and the JSON text, and the rules keep checking the value" )
        try
        {
            // nothing is set by default
            MULTIPLAY::CLobbySettingDef plain;
            ASSERT_TRUE( plain.m_unit.IsNULLOrEmpty() && plain.m_enabledByKey.IsNULLOrEmpty() && plain.m_enabledByValue.IsNULLOrEmpty() );
            ASSERT_FALSE( plain.HasEnabledBy() );

            CLobbyFixture fixture;
            MULTIPLAY::CLobbySettingDef timer;
            timer.m_key = "timer";
            timer.m_type = MULTIPLAY::CLobbySettingDef::TYPE_BOOL;
            timer.m_defaultValue = "true";
            timer.m_changePolicy = MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_VOTE;
            fixture.params.m_schema.AddSetting( timer );

            MULTIPLAY::CLobbySettingDef seconds;
            seconds.m_key = "seconds";
            seconds.m_type = MULTIPLAY::CLobbySettingDef::TYPE_INT;
            seconds.m_hasRange = true;
            seconds.m_minValue = 15;
            seconds.m_maxValue = 3600;
            seconds.m_step = 5;
            seconds.m_defaultValue = "180";
            seconds.m_changePolicy = MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_VOTE;
            seconds.m_unit = "s";
            seconds.m_enabledByKey = "timer";
            seconds.m_enabledByValue = "true";
            ASSERT_TRUE( seconds.HasEnabledBy() );
            fixture.params.m_schema.AddSetting( seconds );

            // the dependency is about the value of the other setting, in the form of its type
            ASSERT_TRUE( seconds.IsEnabledByValue( timer, "true" ) );
            ASSERT_TRUE( seconds.IsEnabledByValue( timer, "1" ) );
            ASSERT_FALSE( seconds.IsEnabledByValue( timer, "false" ) );
            ASSERT_FALSE( seconds.IsEnabledByValue( timer, "0" ) );
            ASSERT_TRUE( plain.IsEnabledByValue( timer, "false" ) );
            ASSERT_TRUE( timer.IsSameValue( "TRUE", "true" ) );
            MULTIPLAY::CLobbySettingDef number;
            number.m_type = MULTIPLAY::CLobbySettingDef::TYPE_INT;
            ASSERT_TRUE( number.IsSameValue( "4", "4.0" ) && !number.IsSameValue( "4", "5" ) );
            MULTIPLAY::CLobbySettingDef text;
            ASSERT_TRUE( text.IsSameValue( "ice", "ice" ) && !text.IsSameValue( "ice", "Ice" ) );

            // the schema keeps both through its config
            CORE::CDataNode config;
            ASSERT_TRUE( fixture.params.SaveConfig( config ) );
            MULTIPLAY::CLobbyCreateParams loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            const MULTIPLAY::CLobbySettingDef* secondsCopy = loaded.m_schema.FindSetting( "seconds" );
            ASSERT_TRUE( GUCEF_NULL != secondsCopy );
            if ( GUCEF_NULL != secondsCopy )
            {
                ASSERT_TRUE( "s" == secondsCopy->m_unit && "timer" == secondsCopy->m_enabledByKey && "true" == secondsCopy->m_enabledByValue );
                ASSERT_TRUE( secondsCopy->m_hasRange && 15 == secondsCopy->m_minValue && 3600 == secondsCopy->m_maxValue && 5 == secondsCopy->m_step );
            }
            const MULTIPLAY::CLobbySettingDef* timerCopy = loaded.m_schema.FindSetting( "timer" );
            ASSERT_TRUE( GUCEF_NULL != timerCopy && timerCopy->m_unit.IsNULLOrEmpty() && !timerCopy->HasEnabledBy() );

            // and through a JSON text of the config
            if ( JsonCodecAvailable() )
            {
                CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
                ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) );
                CORE::CDataNode root( "params", GUCEF_DATATYPE_OBJECT );
                ASSERT_TRUE( fixture.params.SaveConfig( root ) );
                CORE::CDynamicBuffer buffer;
                CORE::CDynamicBufferAccess access( buffer );
                ASSERT_TRUE( codec->StoreDataTree( &root, &access ) );
                access.Setpos( 0 );
                CORE::CDataNode fromJson;
                ASSERT_TRUE( codec->BuildDataTree( &fromJson, &access ) );
                const CORE::CDataNode* document = &fromJson;
                if ( GUCEF_NULL == fromJson.FindChild( "schema" ) && 1 == fromJson.GetNrOfChildNodes() )
                    document = *fromJson.ConstBegin();
                MULTIPLAY::CLobbyCreateParams viaJson;
                ASSERT_TRUE( viaJson.LoadConfig( *document ) );
                const MULTIPLAY::CLobbySettingDef* secondsJson = viaJson.m_schema.FindSetting( "seconds" );
                ASSERT_TRUE( GUCEF_NULL != secondsJson && "s" == secondsJson->m_unit && "timer" == secondsJson->m_enabledByKey && "true" == secondsJson->m_enabledByValue );
            }

            // the server keeps checking the value of a gated setting, whatever the setting it depends on is
            MULTIPLAY::CLobbyState state;
            MULTIPLAY::CLobbySlot slot;
            state.m_slots.push_back( slot );
            fixture.rules.ApplyJoin( state, "a", "A", false );
            bool needsVote = false;
            CORE::CString reason;
            const MULTIPLAY::CLobbySettingsSchema& schema = fixture.params.m_schema;
            ASSERT_TRUE( fixture.rules.CheckSetting( state, schema, "a", "timer", "false", needsVote, reason ) );
            ASSERT_TRUE( fixture.rules.CheckSetting( state, schema, "a", "seconds", "60", needsVote, reason ) );
            ASSERT_FALSE( fixture.rules.CheckSetting( state, schema, "a", "seconds", "7", needsVote, reason ) );
            ASSERT_FALSE( fixture.rules.CheckSetting( state, schema, "a", "seconds", "5000", needsVote, reason ) );
            ASSERT_TRUE( reason.Length() > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The rules decide on settings by policy, on slots, colours, votes and who is boss next" )
        try
        {
            CLobbyFixture fixture;
            MULTIPLAY::CLobbyRules& rules = fixture.rules;
            const MULTIPLAY::CLobbySettingsSchema& schema = fixture.params.m_schema;

            MULTIPLAY::CLobbyState state;
            for ( UInt32 i=0; i<4; ++i )
            {
                MULTIPLAY::CLobbySlot slot;
                slot.m_index = i;
                state.m_slots.push_back( slot );
            }
            rules.ApplyJoin( state, "a", "A", false );
            rules.ApplyJoin( state, "b", "B", false );
            rules.ApplyJoin( state, "c", "C", false );
            rules.ApplyJoin( state, "s", "S", true );
            ASSERT_TRUE( "a" == state.m_bossId );
            ASSERT_TRUE( 3 == state.GetPlayerCount() && 1 == state.GetSpectatorCount() );
            ASSERT_TRUE( 1 == state.FindMember( "b" )->m_slot );
            ASSERT_TRUE( -1 == state.FindMember( "s" )->m_slot );

            bool needsVote = false;
            CORE::CString reason;
            ASSERT_TRUE( rules.CheckSetting( state, schema, "a", "map", "ice", needsVote, reason ) && !needsVote );
            ASSERT_FALSE( rules.CheckSetting( state, schema, "b", "map", "ice", needsVote, reason ) );
            ASSERT_TRUE( rules.CheckSetting( state, schema, "b", "speed", "4", needsVote, reason ) && needsVote );
            ASSERT_TRUE( rules.CheckSetting( state, schema, "a", "speed", "4", needsVote, reason ) && !needsVote );
            ASSERT_FALSE( rules.CheckSetting( state, schema, "a", "speed", "9", needsVote, reason ) );
            ASSERT_TRUE( rules.CheckSetting( state, schema, "b", "b/handicap", "20", needsVote, reason ) && !needsVote );
            ASSERT_FALSE( rules.CheckSetting( state, schema, "b", "a/handicap", "20", needsVote, reason ) );
            ASSERT_FALSE( rules.CheckSetting( state, schema, "b", "handicap", "20", needsVote, reason ) );
            ASSERT_FALSE( rules.CheckSetting( state, schema, "a", "nosuch", "1", needsVote, reason ) );
            ASSERT_FALSE( rules.CheckProposal( state, schema, "s", "speed", "4", reason ) );   // spectators do not propose

            ASSERT_FALSE( rules.CheckSlotRequest( state, "b", 0, reason ) );                   // taken
            ASSERT_TRUE( rules.CheckSlotRequest( state, "b", 3, reason ) );
            ASSERT_FALSE( rules.CheckSlotRequest( state, "b", 7, reason ) );                   // no such slot
            ASSERT_TRUE( rules.CheckColour( state, schema, "a", "red", reason ) );
            state.FindSlotOfMember( "a" )->m_colour = "red";
            ASSERT_FALSE( rules.CheckColour( state, schema, "b", "red", reason ) );            // unique
            ASSERT_FALSE( rules.CheckColour( state, schema, "b", "pink", reason ) );           // not offered
            ASSERT_FALSE( rules.CheckColour( state, schema, "s", "blue", reason ) );           // no slot
            ASSERT_TRUE( rules.CheckFaction( state, schema, "b", "core", reason ) );
            ASSERT_FALSE( rules.CheckFaction( state, schema, "b", "zerg", reason ) );
            ASSERT_FALSE( rules.CheckSpectator( state, "a", true, reason ) );                  // the boss plays
            ASSERT_FALSE( rules.CheckSlotKind( state, "b", 3, MULTIPLAY::LOBBYSLOTKIND_AI, reason ) );
            ASSERT_TRUE( rules.CheckSlotKind( state, "a", 3, MULTIPLAY::LOBBYSLOTKIND_AI, reason ) );
            ASSERT_FALSE( rules.CheckSlotKind( state, "a", 1, MULTIPLAY::LOBBYSLOTKIND_CLOSED, reason ) );   // b is in it
            ASSERT_FALSE( rules.CheckReady( state, "s", reason ) );

            // Starting: all ready, enough players
            ASSERT_FALSE( rules.IsStartAllowed( state, reason ) );
            state.FindMember( "a" )->m_ready = true;
            state.FindMember( "b" )->m_ready = true;
            state.FindMember( "c" )->m_ready = true;
            ASSERT_TRUE( rules.IsStartAllowed( state, reason ) );
            ASSERT_TRUE( rules.CheckStart( state, "b", false, needsVote, reason ) && needsVote );
            ASSERT_FALSE( rules.CheckStart( state, "b", true, needsVote, reason ) );           // only the boss forces
            ASSERT_FALSE( rules.CheckStart( state, "s", false, needsVote, reason ) );

            // Votes: more than half of the players
            ASSERT_TRUE( 2 == rules.GetVotesNeeded( state ) );
            state.m_activeVote.m_id = "v1";
            state.m_activeVote.m_needed = 2;
            state.m_activeVote.m_yes = 1;
            ASSERT_TRUE( MULTIPLAY::CLobbyRules::VOTEOUTCOME_UNDECIDED == rules.EvaluateVote( state ) );
            state.m_activeVote.m_no = 2;
            ASSERT_TRUE( MULTIPLAY::CLobbyRules::VOTEOUTCOME_FAILED == rules.EvaluateVote( state ) );
            state.m_activeVote.m_no = 0;
            state.m_activeVote.m_yes = 2;
            ASSERT_TRUE( MULTIPLAY::CLobbyRules::VOTEOUTCOME_PASSED == rules.EvaluateVote( state ) );

            // Leaving: the vote of the proposer ends, the boss passes to the longest present player
            state.m_activeVote.m_yes = 1;
            state.m_activeVote.m_proposer = "a";
            MULTIPLAY::CLobbyRules::TLeaveOutcome outcome;
            rules.ApplyLeave( state, "a", false, outcome );
            ASSERT_TRUE( "b" == outcome.newBossId && "b" == state.m_bossId );
            ASSERT_TRUE( outcome.voteCancelled && !state.m_activeVote.IsActive() );
            ASSERT_FALSE( outcome.lobbyClosed );
            ASSERT_TRUE( state.FindSlot( 0 )->IsFree() );
            ASSERT_TRUE( MULTIPLAY::LOBBYMEMBERROLE_BOSS == state.FindMember( "b" )->m_role );

            // Only a spectator left: it becomes boss, then the lobby closes when empty
            rules.ApplyLeave( state, "b", false, outcome );
            rules.ApplyLeave( state, "c", false, outcome );
            ASSERT_TRUE( "s" == state.m_bossId );
            rules.ApplyLeave( state, "s", false, outcome );
            ASSERT_TRUE( outcome.lobbyClosed && MULTIPLAY::LOBBYPHASE_CLOSED == state.m_phase );

            // A LAN host that leaves closes the lobby when the rules say so
            MULTIPLAY::CLobbyState lanState;
            lanState.m_members.push_back( MakeMember( "h", MULTIPLAY::LOBBYMEMBERROLE_BOSS, -1, 0 ) );
            lanState.m_members.push_back( MakeMember( "p", MULTIPLAY::LOBBYMEMBERROLE_PLAYER, -1, 1 ) );
            lanState.m_bossId = "h";
            rules.m_closeWhenHostLeaves = true;
            rules.ApplyLeave( lanState, "h", true, outcome );
            ASSERT_TRUE( outcome.lobbyClosed );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The default presentation of a lobby follows the role of the local member and the phase" )
        try
        {
            CLobbyFixture fixture;
            ASSERT_TRUE( fixture.Setup() );

            // the boss of an open lobby starts it and manages it; a player votes to start; a spectator only watches and may leave
            MULTIPLAY::CLobbyPresentation boss = fixture.alice->GetPresentation();
            ASSERT_TRUE( boss.canStart && boss.canForceStart && !boss.canVoteStart && boss.canKick && boss.canBan && boss.canTransferBoss && boss.canManageSlots );
            ASSERT_TRUE( boss.canReady && boss.canSpectate && boss.canLeave && boss.canChooseFaction && boss.canChooseColour && boss.canChooseSlot );
            ASSERT_TRUE( boss.showLatency && boss.showFactionAndColour && boss.showVoteStart && !boss.showInvite && boss.settingsEditable && !boss.showBack );
            ASSERT_TRUE( "Ready" == boss.readyText && "Leave" == boss.leaveText && "Force start" == boss.forceStartText && "Kick" == boss.kickText && boss.note.IsNULLOrEmpty() );

            MULTIPLAY::CLobbyPresentation player = fixture.bob->GetPresentation();
            ASSERT_TRUE( !player.canStart && !player.canForceStart && player.canVoteStart && !player.canKick && !player.canManageSlots );
            ASSERT_TRUE( player.canReady && player.canSpectate && player.canLeave && player.canChooseFaction );

            MULTIPLAY::CLobbyPresentation spectator = fixture.dave->GetPresentation();
            ASSERT_TRUE( !spectator.canReady && !spectator.canVoteStart && !spectator.canStart && !spectator.canChooseFaction && spectator.canSpectate && spectator.canLeave );

            // a lobby that does not invite by name says no
            ASSERT_FALSE( fixture.alice->Invite( "Erin", "erin@example.org", CORE::CString::Empty ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The status text of a member survives a data tree" )
        try
        {
            MULTIPLAY::CLobbyState state;
            state.m_members.push_back( MakeMember( "a", MULTIPLAY::LOBBYMEMBERROLE_PLAYER, 0, 0 ) );
            state.m_members[ 0 ].m_statusText = "Watching: cannot play the first turn";
            state.m_members.push_back( MakeMember( "b", MULTIPLAY::LOBBYMEMBERROLE_PLAYER, 1, 1 ) );
            CORE::CDataNode tree;
            ASSERT_TRUE( state.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
            MULTIPLAY::CLobbyState copy;
            ASSERT_TRUE( copy.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == copy.m_members.size() && "Watching: cannot play the first turn" == copy.m_members[ 0 ].m_statusText && copy.m_members[ 1 ].m_statusText.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The lobby state survives a data tree" )
        try
        {
            MULTIPLAY::CLobbyState state;
            state.m_lobbyId = "lobby-x";
            state.m_name = "Name";
            state.m_phase = MULTIPLAY::LOBBYPHASE_COUNTDOWN;
            state.m_bossId = "a";
            state.m_members.push_back( MakeMember( "a", MULTIPLAY::LOBBYMEMBERROLE_BOSS, 0, 0 ) );
            state.m_members.push_back( MakeMember( "s", MULTIPLAY::LOBBYMEMBERROLE_SPECTATOR, -1, 1 ) );
            state.m_members[ 0 ].m_latencyMs = 42;
            MULTIPLAY::CLobbySlot slot;
            slot.m_index = 0;
            slot.m_team = 1;
            slot.m_faction = "arm";
            slot.m_colour = "red";
            slot.m_kind = MULTIPLAY::LOBBYSLOTKIND_HUMAN;
            slot.m_memberId = "a";
            state.m_slots.push_back( slot );
            state.SetSetting( "map", "ice" );
            state.m_activeVote.m_id = "vote-1";
            state.m_activeVote.m_what = "setting";
            state.m_activeVote.m_key = "speed";
            state.m_activeVote.m_value = "4";
            state.m_activeVote.m_yes = 1;
            state.m_activeVote.m_needed = 2;
            state.m_chatBackend = "irc";
            state.m_chatChannel = "lobby-x";

            CORE::CDataNode tree;
            ASSERT_TRUE( state.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
            MULTIPLAY::CLobbyState copy;
            ASSERT_TRUE( copy.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( "lobby-x" == copy.m_lobbyId && MULTIPLAY::LOBBYPHASE_COUNTDOWN == copy.m_phase && "a" == copy.m_bossId );
            ASSERT_TRUE( 2 == copy.m_members.size() && 1 == copy.m_slots.size() );
            if ( 2 == copy.m_members.size() && 1 == copy.m_slots.size() )
            {
                ASSERT_TRUE( 42 == copy.m_members[ 0 ].m_latencyMs && copy.m_members[ 1 ].IsSpectator() );
                ASSERT_TRUE( "red" == copy.m_slots[ 0 ].m_colour && "a" == copy.m_slots[ 0 ].m_memberId && 1 == copy.m_slots[ 0 ].m_team );
            }
            ASSERT_TRUE( "ice" == copy.GetSetting( "map" ) );
            ASSERT_TRUE( copy.m_activeVote.IsActive() && "speed" == copy.m_activeVote.m_key && 2 == copy.m_activeVote.m_needed );
            ASSERT_TRUE( "irc" == copy.m_chatBackend && "lobby-x" == copy.m_chatChannel );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A boss, two players and a spectator; the boss changes a setting, a player cannot" )
        try
        {
            CLobbyFixture fixture;
            REQUIRE_TRUE( fixture.Setup() );

            // The service made by name is the same kind
            MULTIPLAY::CILobbyServicePtr made = MULTIPLAY::CMultiplayGlobal::Instance()->GetLobbyServiceFactory().Create( CTestLobbyService::ServiceName );
            ASSERT_FALSE( made.IsNULL() );

            const MULTIPLAY::CLobbyState& state = fixture.alice->GetState();
            ASSERT_TRUE( fixture.alice->IsBoss() && !fixture.bob->IsBoss() );
            ASSERT_TRUE( 4 == state.m_members.size() && 3 == state.GetPlayerCount() && 1 == state.GetSpectatorCount() );
            ASSERT_TRUE( 0 == state.FindMember( "alice-id" )->m_slot && 1 == state.FindMember( "bob-id" )->m_slot );
            ASSERT_TRUE( -1 == state.FindMember( "dave-id" )->m_slot );
            ASSERT_TRUE( 3 == fixture.aliceEvents.joined );
            ASSERT_TRUE( "dust" == state.GetSetting( "map" ) && "3" == state.GetSetting( "speed" ) );

            ASSERT_TRUE( fixture.alice->SetSetting( "map", "ice" ) );
            ASSERT_TRUE( "ice" == fixture.bob->GetState().GetSetting( "map" ) );
            ASSERT_TRUE( fixture.bobEvents.changedPaths.find( "settings/map" ) != fixture.bobEvents.changedPaths.end() );

            fixture.bob->SetSetting( "map", "dust" );
            ASSERT_TRUE( 1 == fixture.bobEvents.refusals && "setting" == fixture.bobEvents.refusedWhat );
            ASSERT_TRUE( "ice" == state.GetSetting( "map" ) );
            ASSERT_TRUE( 0 == fixture.aliceEvents.refusals );     // only the one who asked hears it

            fixture.alice->SetSetting( "map", "lava" );
            ASSERT_TRUE( 1 == fixture.aliceEvents.refusals );

            // Per member settings
            fixture.bob->SetSetting( "bob-id/handicap", "10" );
            ASSERT_TRUE( "10" == state.GetSetting( "bob-id/handicap" ) );
            fixture.bob->SetSetting( "alice-id/handicap", "10" );
            ASSERT_TRUE( 2 == fixture.bobEvents.refusals );

            // A spectator does not get ready, and a full lobby takes no player
            fixture.dave->SetReady( true );
            ASSERT_TRUE( 1 == fixture.daveEvents.refusals );
            CTestLobbyService late;
            MULTIPLAY::CPlayerIdentity erin;
            erin.userId = "erin-id";
            erin.displayName = "Erin";
            CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
            ASSERT_TRUE( late.Connect( erin, future ) );
            fixture.dave->SetSpectator( false );                   // dave plays: 4 players
            ASSERT_TRUE( 4 == state.GetPlayerCount() );
            ASSERT_TRUE( late.JoinLobby( fixture.lobbyId, CORE::CString::Empty, false, future ) );
            MULTIPLAY::CILobbyPtr erinLobby;
            ASSERT_FALSE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, erinLobby ) );
            ASSERT_TRUE( late.JoinLobby( fixture.lobbyId, CORE::CString::Empty, true, future ) );
            ASSERT_TRUE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, erinLobby ) );

            // Browsing finds the lobby
            ASSERT_TRUE( late.Browse( MULTIPLAY::CGameListingFilter(), future ) );
            MULTIPLAY::CGameListingList list;
            ASSERT_TRUE( MULTIPLAY::CGameListingList::TryGetFromFuture( future, list ) );
            ASSERT_TRUE( 1 == list.listings.size() );
            if ( 1 == list.listings.size() )
            {
                ASSERT_TRUE( fixture.lobbyId == list.listings[ 0 ].m_listingId && 4 == list.listings[ 0 ].m_players );
                ASSERT_TRUE( 1 == list.listings[ 0 ].m_spectators && "Alice" == list.listings[ 0 ].m_hostName );
                ASSERT_TRUE( list.listings[ 0 ].IsFull() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A player's change becomes a vote that passes, another proposal fails" )
        try
        {
            CLobbyFixture fixture;
            REQUIRE_TRUE( fixture.Setup() );
            const MULTIPLAY::CLobbyState& state = fixture.alice->GetState();

            fixture.bob->SetSetting( "speed", "5" );
            ASSERT_TRUE( 1 == fixture.aliceEvents.votesStarted && 1 == fixture.daveEvents.votesStarted );
            ASSERT_TRUE( state.m_activeVote.IsActive() && 2 == state.m_activeVote.m_needed && 1 == state.m_activeVote.m_yes );
            ASSERT_TRUE( "3" == state.GetSetting( "speed" ) );
            CORE::CString voteId = fixture.carolEvents.lastVote.m_id;

            fixture.carol->ProposeSetting( "speed", "1" );         // one vote at a time
            ASSERT_TRUE( 1 == fixture.carolEvents.refusals );
            fixture.dave->Vote( voteId, true );                    // spectators do not vote
            ASSERT_TRUE( 1 == fixture.daveEvents.refusals );
            fixture.bob->Vote( voteId, true );                     // the proposer voted already
            ASSERT_TRUE( 1 == fixture.bobEvents.refusals );

            fixture.carol->Vote( voteId, true );
            ASSERT_TRUE( 1 == fixture.aliceEvents.votesEnded && fixture.aliceEvents.lastVotePassed );
            ASSERT_TRUE( "5" == state.GetSetting( "speed" ) && !state.m_activeVote.IsActive() );

            fixture.carol->ProposeSetting( "speed", "1" );
            voteId = fixture.aliceEvents.lastVote.m_id;
            fixture.alice->Vote( voteId, false );
            ASSERT_TRUE( 1 == fixture.aliceEvents.votesEnded );     // undecided still
            fixture.bob->Vote( voteId, false );
            ASSERT_TRUE( 2 == fixture.aliceEvents.votesEnded && !fixture.aliceEvents.lastVotePassed );
            ASSERT_TRUE( "5" == state.GetSetting( "speed" ) );

            // The boss sets a vote setting directly
            fixture.alice->SetSetting( "speed", "2" );
            ASSERT_TRUE( "2" == state.GetSetting( "speed" ) && 2 == fixture.aliceEvents.votesStarted );

            // A vote nobody finishes runs out
            fixture.bob->ProposeSetting( "speed", "4" );
            ASSERT_TRUE( state.m_activeVote.IsActive() );
            ASSERT_TRUE( PumpUntilAtLeast( fixture.bobEvents.votesEnded, 3, 5000 ) );
            ASSERT_FALSE( fixture.bobEvents.lastVotePassed );
            ASSERT_TRUE( "2" == state.GetSetting( "speed" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Slots, factions, colours and slot kinds" )
        try
        {
            CLobbyFixture fixture;
            REQUIRE_TRUE( fixture.Setup() );
            const MULTIPLAY::CLobbyState& state = fixture.alice->GetState();

            fixture.bob->RequestSlot( 0 );
            ASSERT_TRUE( 1 == fixture.bobEvents.refusals && "slot" == fixture.bobEvents.refusedWhat );
            fixture.bob->RequestSlot( 3 );
            ASSERT_TRUE( 3 == state.FindMember( "bob-id" )->m_slot && state.FindSlot( 1 )->IsFree() );
            ASSERT_TRUE( "bob-id" == state.FindSlot( 3 )->m_memberId && MULTIPLAY::LOBBYSLOTKIND_HUMAN == state.FindSlot( 3 )->m_kind );

            fixture.bob->SetFaction( "core" );
            ASSERT_TRUE( "core" == state.FindSlot( 3 )->m_faction );
            fixture.bob->SetFaction( "zerg" );
            ASSERT_TRUE( 2 == fixture.bobEvents.refusals && "core" == state.FindSlot( 3 )->m_faction );

            fixture.alice->SetColour( "red" );
            fixture.bob->SetColour( "red" );
            ASSERT_TRUE( 3 == fixture.bobEvents.refusals && "colour" == fixture.bobEvents.refusedWhat );
            fixture.bob->SetColour( "purple" );
            ASSERT_TRUE( 4 == fixture.bobEvents.refusals );
            fixture.bob->SetColour( "blue" );
            ASSERT_TRUE( "red" == state.FindSlot( 0 )->m_colour && "blue" == state.FindSlot( 3 )->m_colour );

            fixture.alice->SetSlotKind( 1, MULTIPLAY::LOBBYSLOTKIND_AI, "easy" );
            ASSERT_TRUE( MULTIPLAY::LOBBYSLOTKIND_AI == state.FindSlot( 1 )->m_kind && "easy" == state.FindSlot( 1 )->m_aiType );
            fixture.bob->SetSlotKind( 1, MULTIPLAY::LOBBYSLOTKIND_CLOSED, CORE::CString::Empty );
            ASSERT_TRUE( 5 == fixture.bobEvents.refusals && "slotKind" == fixture.bobEvents.refusedWhat );
            fixture.alice->SetSlotKind( 3, MULTIPLAY::LOBBYSLOTKIND_CLOSED, CORE::CString::Empty );
            ASSERT_TRUE( 1 == fixture.aliceEvents.refusals );
            ASSERT_FALSE( state.FindSlot( 1 )->IsFree() );

            fixture.alice->SetSpectator( true );
            ASSERT_TRUE( 2 == fixture.aliceEvents.refusals );
            fixture.carol->SetSpectator( true );
            ASSERT_TRUE( state.FindMember( "carol-id" )->IsSpectator() && state.FindSlot( 2 )->IsFree() );

            fixture.alice->TransferBoss( "dave-id" );               // not to a spectator
            ASSERT_TRUE( 3 == fixture.aliceEvents.refusals );
            fixture.alice->TransferBoss( "bob-id" );
            ASSERT_TRUE( fixture.bob->IsBoss() && !fixture.alice->IsBoss() );

            fixture.bob->Kick( "carol-id" );
            ASSERT_TRUE( 1 == fixture.carolEvents.closed && "You were kicked" == fixture.carolEvents.closeReason );
            ASSERT_TRUE( GUCEF_NULL == state.FindMember( "carol-id" ) );
            ASSERT_FALSE( static_cast< CTestLobby* >( fixture.carol.GetPointerAlways() )->IsMember() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Ready, the countdown and its cancellation, the start vote and the launch for every member" )
        try
        {
            CLobbyFixture fixture;
            REQUIRE_TRUE( fixture.Setup() );
            const MULTIPLAY::CLobbyState& state = fixture.alice->GetState();
            fixture.alice->SetSetting( "map", "ice" );

            fixture.alice->RequestStart();
            ASSERT_TRUE( 1 == fixture.aliceEvents.refusals && "start" == fixture.aliceEvents.refusedWhat );
            fixture.bob->ForceStart();
            ASSERT_TRUE( 1 == fixture.bobEvents.refusals && "forceStart" == fixture.bobEvents.refusedWhat );

            ASSERT_TRUE( fixture.AllReady() );
            fixture.alice->RequestStart();
            ASSERT_TRUE( MULTIPLAY::LOBBYPHASE_COUNTDOWN == state.m_phase && fixture.bobEvents.SawCountdown( 3 ) );

            // Unready during the countdown stops it
            fixture.bob->SetReady( false );
            ASSERT_TRUE( MULTIPLAY::LOBBYPHASE_OPEN == state.m_phase && fixture.carolEvents.SawCountdown( -1 ) );
            PumpFor( 150 );
            ASSERT_TRUE( 0 == fixture.aliceEvents.launches );

            // A player starts a vote to start
            fixture.bob->SetReady( true );
            fixture.bob->RequestStart();
            ASSERT_TRUE( 1 == fixture.aliceEvents.votesStarted && "start" == fixture.aliceEvents.lastVote.m_what );
            fixture.carol->Vote( fixture.carolEvents.lastVote.m_id, true );
            ASSERT_TRUE( fixture.aliceEvents.lastVotePassed && MULTIPLAY::LOBBYPHASE_COUNTDOWN == state.m_phase );

            ASSERT_TRUE( PumpUntilAtLeast( fixture.daveEvents.launches, 1, 5000 ) );
            ASSERT_TRUE( fixture.aliceEvents.SawCountdown( 2 ) && fixture.aliceEvents.SawCountdown( 1 ) && fixture.aliceEvents.SawCountdown( 0 ) );
            ASSERT_TRUE( 1 == fixture.aliceEvents.launches && 1 == fixture.bobEvents.launches && 1 == fixture.carolEvents.launches );
            ASSERT_TRUE( MULTIPLAY::LOBBYPHASE_IN_GAME == state.m_phase );

            // What every member gets
            const MULTIPLAY::CLaunchDescription& launch = fixture.bobEvents.launch;
            ASSERT_TRUE( "testgame" == launch.m_gameId && "1.0" == launch.m_gameVersion && fixture.lobbyId == launch.m_lobbyId );
            ASSERT_TRUE( MULTIPLAY::GAMETOPOLOGY_CLIENT_SERVER == launch.m_topology && "alice-id" == launch.m_serverMemberId );
            ASSERT_TRUE( 4 == launch.m_members.size() && 4 == launch.m_slots.size() );
            ASSERT_TRUE( "bob-id" == launch.m_localMemberId && "token:" + fixture.lobbyId + ":bob-id" == launch.m_token );
            ASSERT_FALSE( launch.m_spectator );
            ASSERT_TRUE( "ice" == launch.m_settings.GetValueAlways( "map" ).AsString() );
            const MULTIPLAY::CLaunchMember* carol = launch.FindMember( "carol-id" );
            ASSERT_TRUE( GUCEF_NULL != carol && 1 == carol->m_endpoints.size() && "udp://127.0.0.1:5003" == carol->m_endpoints[ 0 ] );
            CORE::CString::StringVector hostEndpoints;
            ASSERT_TRUE( launch.GetHostEndpoints( hostEndpoints ) );
            ASSERT_TRUE( 1 == hostEndpoints.size() && "udp://127.0.0.1:5001" == hostEndpoints[ 0 ] );
            ASSERT_FALSE( launch.IsLocalMemberHost() );
            ASSERT_TRUE( fixture.aliceEvents.launch.IsLocalMemberHost() );
            ASSERT_TRUE( fixture.daveEvents.launch.m_spectator && "dave-id" == fixture.daveEvents.launch.m_localMemberId );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A force start, then a spectator joins the game in progress; a player cannot" )
        try
        {
            CLobbyFixture fixture;
            fixture.params.m_topology = MULTIPLAY::GAMETOPOLOGY_PEER_TO_PEER;
            REQUIRE_TRUE( fixture.Setup() );

            fixture.alice->ForceStart();
            ASSERT_TRUE( 0 == fixture.aliceEvents.refusals );
            ASSERT_TRUE( PumpUntilAtLeast( fixture.aliceEvents.launches, 1, 5000 ) );
            ASSERT_TRUE( "alice-id" == fixture.aliceEvents.launch.m_sequencerMemberId && fixture.aliceEvents.launch.m_serverMemberId.IsNULLOrEmpty() );

            CTestLobbyService late;
            MULTIPLAY::CPlayerIdentity erin;
            erin.userId = "erin-id";
            erin.displayName = "Erin";
            CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
            ASSERT_TRUE( late.Connect( erin, future ) );

            // The listing shows a game in progress
            ASSERT_TRUE( late.Browse( MULTIPLAY::CGameListingFilter(), future ) );
            MULTIPLAY::CGameListingList list;
            ASSERT_TRUE( MULTIPLAY::CGameListingList::TryGetFromFuture( future, list ) && 1 == list.listings.size() );
            if ( 1 == list.listings.size() )
                ASSERT_TRUE( MULTIPLAY::CGameListingEntry::KIND_GAME_IN_PROGRESS == list.listings[ 0 ].m_kind );

            ASSERT_TRUE( late.JoinLobby( fixture.lobbyId, CORE::CString::Empty, false, future ) );
            MULTIPLAY::CILobbyPtr erinLobby;
            ASSERT_FALSE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, erinLobby ) );

            ASSERT_TRUE( late.JoinLobby( fixture.lobbyId, CORE::CString::Empty, true, future ) );
            ASSERT_TRUE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, erinLobby ) );
            ASSERT_TRUE( 4 == fixture.aliceEvents.joined );
            MULTIPLAY::CLaunchDescription erinLaunch = static_cast< CTestLobbyHost* >( CTestLobbyService::FindHost( fixture.lobbyId ) )->MakeLaunchDescription( "erin-id" );
            ASSERT_TRUE( erinLaunch.m_spectator && 5 == erinLaunch.m_members.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The boss leaves and the boss passes on; a vote ends with its proposer; a LAN host leaving closes the lobby" )
        try
        {
            {
                CLobbyFixture fixture;
                REQUIRE_TRUE( fixture.Setup() );
                const MULTIPLAY::CLobbyState& state = fixture.bob->GetState();

                fixture.carol->ProposeSetting( "speed", "4" );
                ASSERT_TRUE( state.m_activeVote.IsActive() );
                fixture.carol->Leave();
                ASSERT_TRUE( 1 == fixture.bobEvents.votesEnded && !fixture.bobEvents.lastVotePassed );
                ASSERT_FALSE( state.m_activeVote.IsActive() );

                ASSERT_TRUE( fixture.alice->Leave() );
                ASSERT_TRUE( fixture.bob->IsBoss() && "bob-id" == state.m_bossId );
                ASSERT_TRUE( 2 == fixture.bobEvents.left && 0 == fixture.bobEvents.closed );
                ASSERT_TRUE( fixture.bobEvents.changedPaths.find( "boss" ) != fixture.bobEvents.changedPaths.end() );
                ASSERT_FALSE( static_cast< CTestLobby* >( fixture.alice.GetPointerAlways() )->IsMember() );
                ASSERT_FALSE( fixture.alice->SetReady( true ) );
            }
            {
                CLobbyFixture fixture;
                fixture.rules.m_closeWhenHostLeaves = true;
                REQUIRE_TRUE( fixture.Setup() );
                fixture.alice->Leave();
                ASSERT_TRUE( 1 == fixture.bobEvents.closed && 1 == fixture.daveEvents.closed );
                ASSERT_TRUE( MULTIPLAY::LOBBYPHASE_CLOSED == fixture.bob->GetState().m_phase );
                ASSERT_FALSE( static_cast< CTestLobby* >( fixture.bob.GetPointerAlways() )->IsMember() );
            }
            {
                // Dropping the lobby object leaves the lobby
                CLobbyFixture fixture;
                REQUIRE_TRUE( fixture.Setup() );
                fixture.dave = MULTIPLAY::CILobbyPtr();
                ASSERT_TRUE( 3 == fixture.alice->GetState().m_members.size() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The launch description survives a JSON text" )
        GUCEF_TESTFW_SKIP_IF( !JsonCodecAvailable(), "The json codec plugin is not available" );
        try
        {
            MULTIPLAY::CLaunchDescription launch;
            launch.m_gameId = "testgame";
            launch.m_gameVersion = "1.0";
            launch.m_lobbyId = "lobby-9";
            launch.m_sessionName = "lobby-9-game";
            launch.m_topology = MULTIPLAY::GAMETOPOLOGY_PEER_TO_PEER;
            launch.m_sequencerMemberId = "a";
            MULTIPLAY::CLaunchMember member;
            member.m_id = "a";
            member.m_name = "Alice";
            member.m_role = MULTIPLAY::LOBBYMEMBERROLE_BOSS;
            member.m_slot = 0;
            member.m_endpoints.push_back( "tcp://10.0.0.1:4000" );
            member.m_endpoints.push_back( "ws://10.0.0.1:4001/game" );
            launch.m_members.push_back( member );
            member.m_id = "s";
            member.m_name = "Spec";
            member.m_role = MULTIPLAY::LOBBYMEMBERROLE_SPECTATOR;
            member.m_slot = -1;
            member.m_endpoints.clear();
            launch.m_members.push_back( member );
            launch.m_settings.Set( "map", "ice" );
            MULTIPLAY::CLobbySlot slot;
            slot.m_index = 0;
            slot.m_faction = "arm";
            slot.m_memberId = "a";
            slot.m_kind = MULTIPLAY::LOBBYSLOTKIND_HUMAN;
            launch.m_slots.push_back( slot );
            launch.m_localMemberId = "s";
            launch.m_token = "signed-token";
            launch.m_relay = "udp://relay.example:3478";
            launch.m_spectator = true;

            CORE::CString json;
            ASSERT_TRUE( launch.ToJsonString( json ) );
            ASSERT_TRUE( 0 <= json.HasSubstr( "signed-token" ) );

            MULTIPLAY::CLaunchDescription copy;
            ASSERT_TRUE( copy.FromJsonString( json ) );
            ASSERT_TRUE( "testgame" == copy.m_gameId && "lobby-9" == copy.m_lobbyId && "lobby-9-game" == copy.m_sessionName );
            ASSERT_TRUE( MULTIPLAY::GAMETOPOLOGY_PEER_TO_PEER == copy.m_topology && "a" == copy.m_sequencerMemberId );
            ASSERT_TRUE( 2 == copy.m_members.size() && 1 == copy.m_slots.size() );
            if ( 2 == copy.m_members.size() )
            {
                ASSERT_TRUE( 2 == copy.m_members[ 0 ].m_endpoints.size() && "ws://10.0.0.1:4001/game" == copy.m_members[ 0 ].m_endpoints[ 1 ] );
                ASSERT_TRUE( MULTIPLAY::LOBBYMEMBERROLE_SPECTATOR == copy.m_members[ 1 ].m_role && -1 == copy.m_members[ 1 ].m_slot );
                ASSERT_TRUE( copy.m_members[ 1 ].m_endpoints.empty() );
            }
            ASSERT_TRUE( "ice" == copy.m_settings.GetValueAlways( "map" ).AsString() );
            if ( 1 == copy.m_slots.size() )
                ASSERT_TRUE( "arm" == copy.m_slots[ 0 ].m_faction && "a" == copy.m_slots[ 0 ].m_memberId );
            ASSERT_TRUE( "s" == copy.m_localMemberId && "signed-token" == copy.m_token && "udp://relay.example:3478" == copy.m_relay );
            ASSERT_TRUE( copy.m_spectator );
            CORE::CString::StringVector hostEndpoints;
            ASSERT_TRUE( copy.GetHostEndpoints( hostEndpoints ) && 2 == hostEndpoints.size() );

            ASSERT_FALSE( copy.FromJsonString( "this is not json" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CTestLobbyService::Reset();
    MULTIPLAY::CMultiplayGlobal::Instance()->GetLobbyServiceFactory().UnregisterConcreteFactory( CTestLobbyService::ServiceName );
}

/*-------------------------------------------------------------------------*/
