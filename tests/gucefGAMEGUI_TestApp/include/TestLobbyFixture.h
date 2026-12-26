/*
 *  gucefGAMEGUI_TestApp: Application for testing gucefGAMEGUI
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_GAMEGUI_TESTAPP_TESTLOBBYFIXTURE_H
#define GUCEF_GAMEGUI_TESTAPP_TESTLOBBYFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestLobbyService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A lobby with a boss (alice), two players (bob, carol) and a spectator (dave), each through a client of the
 *  in-memory lobby service, the settings of every type and the rules of the MULTIPLAY tests. A lobby "second" is
 *  20 ms, so countdowns and votes run quickly when the test pumps the pulse generator.
 */
class CLobbyFixture
{
    public:

    GUCEF::MULTIPLAY::CLobbyRules rules;
    GUCEF::MULTIPLAY::CLobbyCreateParams params;
    CTestLobbyService services[ 4 ];
    GUCEF::MULTIPLAY::CILobbyPtr alice;
    GUCEF::MULTIPLAY::CILobbyPtr bob;
    GUCEF::MULTIPLAY::CILobbyPtr carol;
    GUCEF::MULTIPLAY::CILobbyPtr dave;
    GUCEF::CORE::CString lobbyId;

    CLobbyFixture( void )
    {
        params.m_name = "Test lobby";
        params.m_gameId = "testgame";
        params.m_gameVersion = "1.0";
        params.m_maxPlayers = 4;
        params.m_allowSpectators = true;
        params.m_isPublic = false;
        params.m_topology = GUCEF::MULTIPLAY::GAMETOPOLOGY_CLIENT_SERVER;

        GUCEF::MULTIPLAY::CLobbySettingDef map;
        map.m_key = "map";
        map.m_label = "Map";
        map.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_ENUM;
        map.m_options.push_back( "dust" );
        map.m_options.push_back( "ice" );
        map.m_defaultValue = "dust";
        map.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_BOSS;
        params.m_schema.AddSetting( map );

        GUCEF::MULTIPLAY::CLobbySettingDef speed;
        speed.m_key = "speed";
        speed.m_label = "Game speed";
        speed.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_INT;
        speed.m_hasRange = true;
        speed.m_minValue = 1;
        speed.m_maxValue = 5;
        speed.m_defaultValue = "3";
        speed.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_VOTE;
        params.m_schema.AddSetting( speed );

        GUCEF::MULTIPLAY::CLobbySettingDef handicap;
        handicap.m_key = "handicap";
        handicap.m_label = "Handicap";
        handicap.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_INT;
        handicap.m_hasRange = true;
        handicap.m_minValue = 0;
        handicap.m_maxValue = 100;
        handicap.m_defaultValue = "0";
        handicap.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_OWNER;
        params.m_schema.AddSetting( handicap );

        GUCEF::MULTIPLAY::CLobbySettingDef fog;
        fog.m_key = "fog";
        fog.m_label = "Fog of war";
        fog.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_BOOL;
        fog.m_defaultValue = "false";
        fog.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_ANY;
        params.m_schema.AddSetting( fog );

        GUCEF::MULTIPLAY::CLobbySettingDef gravity;
        gravity.m_key = "gravity";
        gravity.m_label = "Gravity";
        gravity.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_FLOAT;
        gravity.m_hasRange = true;
        gravity.m_minValue = 0.5;
        gravity.m_maxValue = 2.0;
        gravity.m_step = 0.1;
        gravity.m_defaultValue = "1.0";
        gravity.m_group = "Physics";
        gravity.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_BOSS;
        params.m_schema.AddSetting( gravity );

        GUCEF::MULTIPLAY::CLobbySettingDef motd;
        motd.m_key = "motd";
        motd.m_label = "Message";
        motd.m_type = GUCEF::MULTIPLAY::CLobbySettingDef::TYPE_STRING;
        motd.m_defaultValue = "hello";
        motd.m_group = "Physics";
        motd.m_changePolicy = GUCEF::MULTIPLAY::CLobbySettingDef::CHANGEPOLICY_BOSS;
        params.m_schema.AddSetting( motd );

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
        alice = GUCEF::MULTIPLAY::CILobbyPtr();
        bob = GUCEF::MULTIPLAY::CILobbyPtr();
        carol = GUCEF::MULTIPLAY::CILobbyPtr();
        dave = GUCEF::MULTIPLAY::CILobbyPtr();
        CTestLobbyService::Reset();
    }

    bool Connect( GUCEF::UInt32 index, const char* id, const char* name )
    {
        GUCEF::MULTIPLAY::CPlayerIdentity identity;
        identity.userId = id;
        identity.displayName = name;
        CTestLobbyService& service = services[ index ];
        service.SetRules( rules );
        service.SetSecondInMs( 20 );
        GUCEF::CORE::CString::StringVector endpoints;
        endpoints.push_back( "udp://127.0.0.1:" + GUCEF::CORE::ToString( 5001 + index ) );
        service.SetLocalEndpoints( endpoints );
        GUCEF::CORE::CFutureResult future( GUCEF::CORE::TASKSTATUS_UNDEFINED );
        return service.Connect( identity, future ) && service.IsConnected();
    }

    GUCEF::MULTIPLAY::CILobbyPtr Join( GUCEF::UInt32 index, bool asSpectator )
    {
        GUCEF::CORE::CFutureResult future( GUCEF::CORE::TASKSTATUS_UNDEFINED );
        GUCEF::MULTIPLAY::CILobbyPtr lobby;
        if ( services[ index ].JoinLobby( lobbyId, GUCEF::CORE::CString::Empty, asSpectator, future ) )
            GUCEF::MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, lobby );
        return lobby;
    }

    /** Alice makes the lobby; the others join when asked to */
    bool Setup( bool withOthers = true )
    {
        if ( !Connect( 0, "alice-id", "Alice" ) || !Connect( 1, "bob-id", "Bob" ) ||
             !Connect( 2, "carol-id", "Carol" ) || !Connect( 3, "dave-id", "Dave" ) )
            return false;

        GUCEF::CORE::CFutureResult future( GUCEF::CORE::TASKSTATUS_UNDEFINED );
        if ( !services[ 0 ].CreateLobby( params, future ) || !GUCEF::MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, alice ) )
            return false;
        lobbyId = alice->GetState().m_lobbyId;
        if ( !withOthers )
            return true;

        bob = Join( 1, false );
        carol = Join( 2, false );
        dave = Join( 3, true );
        return !bob.IsNULL() && !carol.IsNULL() && !dave.IsNULL();
    }

    CTestLobbyHost* GetHost( void )
    {
        return CTestLobbyService::FindHost( lobbyId );
    }

    bool AllReady( void )
    {
        return alice->SetReady( true ) && bob->SetReady( true ) && carol->SetReady( true );
    }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GAMEGUI_TESTAPP_TESTLOBBYFIXTURE_H ? */
