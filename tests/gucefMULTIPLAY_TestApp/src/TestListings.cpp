/*
 *  gucefMULTIPLAY_TestApp: Application for testing gucefMULTIPLAY
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#include "CTCPServerSocket.h"
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H
#endif /* GUCEF_COMCORE_CTCPSERVERSOCKET_H ? */

#ifndef GUCEF_COM_CUDPECHORESPONDER_H
#include "gucefCOM_CUdpEchoResponder.h"
#define GUCEF_COM_CUDPECHORESPONDER_H
#endif /* GUCEF_COM_CUDPECHORESPONDER_H ? */

#ifndef GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H
#include "gucefMULTIPLAY_CMultiplayGlobal.h"
#define GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H
#endif /* GUCEF_MULTIPLAY_CMULTIPLAYGLOBAL_H ? */

#ifndef GUCEF_MULTIPLAY_CLANLISTINGPROVIDER_H
#include "gucefMULTIPLAY_CLanListingProvider.h"
#define GUCEF_MULTIPLAY_CLANLISTINGPROVIDER_H
#endif /* GUCEF_MULTIPLAY_CLANLISTINGPROVIDER_H ? */

#ifndef GUCEF_MULTIPLAY_CHTTPLISTLISTINGPROVIDER_H
#include "gucefMULTIPLAY_CHttpListListingProvider.h"
#define GUCEF_MULTIPLAY_CHTTPLISTLISTINGPROVIDER_H
#endif /* GUCEF_MULTIPLAY_CHTTPLISTLISTINGPROVIDER_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYSERVICELISTINGPROVIDER_H
#include "gucefMULTIPLAY_CLobbyServiceListingProvider.h"
#define GUCEF_MULTIPLAY_CLOBBYSERVICELISTINGPROVIDER_H
#endif /* GUCEF_MULTIPLAY_CLOBBYSERVICELISTINGPROVIDER_H ? */

#ifndef GUCEF_MULTIPLAY_CGAMEADVERTISER_H
#include "gucefMULTIPLAY_CGameAdvertiser.h"
#define GUCEF_MULTIPLAY_CGAMEADVERTISER_H
#endif /* GUCEF_MULTIPLAY_CGAMEADVERTISER_H ? */

#ifndef GUCEF_MULTIPLAY_CGAMEBROWSER_H
#include "gucefMULTIPLAY_CGameBrowser.h"
#define GUCEF_MULTIPLAY_CGAMEBROWSER_H
#endif /* GUCEF_MULTIPLAY_CGAMEBROWSER_H ? */

#ifndef GUCEF_COMCORE_CDISCOVERYCLIENTBASE_H
#include "gucefCOMCORE_CDiscoveryClientBase.h"
#define GUCEF_COMCORE_CDISCOVERYCLIENTBASE_H
#endif /* GUCEF_COMCORE_CDISCOVERYCLIENTBASE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_SOCKETS_H
#include "gucef_test_sockets.h"
#define GUCEF_TEST_SOCKETS_H
#endif /* GUCEF_TEST_SOCKETS_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestPump.h"
#include "TestLobbyService.h"
#include "TestListings.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The ports of one loopback test, chosen by the system when the test case starts: a fixed number can be in use
 *  by another process of the host at any time. A port is 0 when the system had none to give, the test then fails.
 */
struct SLoopbackPorts
{
    UInt16 lanA;
    UInt16 lanB;
    UInt16 echo;
    UInt16 silent;
    UInt16 tcpOnly;

    SLoopbackPorts( void )
        : lanA( GUCEF::TESTFW::FindFreeUdpPort() )
        , lanB( GUCEF::TESTFW::FindFreeUdpPort() )
        , echo( GUCEF::TESTFW::FindFreeUdpPort() )
        , silent( GUCEF::TESTFW::FindFreeTcpPort() )
        , tcpOnly( GUCEF::TESTFW::FindFreeTcpPort() )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A lobby service whose browses are taken and then fail, as those do that are under way when the connection is lost */
class CFailingLobbyService : public CTestLobbyService
{
    public:

    virtual bool Browse( const MULTIPLAY::CGameListingFilter& filter, CORE::CFutureResult& future ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CFutureResultSource result;
        future = result.GetFuture();
        result.Fail( CORE::TASKSTATUS_STARTUP_FAILED, "Disconnected" );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts what a listing provider reports */
class CListingRecorder : public CORE::CObserver
{
    public:

    UInt32 added;
    UInt32 updated;
    UInt32 removed;
    UInt32 errors;
    MULTIPLAY::CGameListingEntry last;

    CListingRecorder( void ) : CORE::CObserver(), added( 0 ), updated( 0 ), removed( 0 ), errors( 0 ), last() {}

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CListingRecorder";
        return classTypeName;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( MULTIPLAY::CIGameListingProvider::ListingAddedEvent == eventId ) { ++added; last = *static_cast< MULTIPLAY::CGameListingEntry* >( eventData ); }
        else
        if ( MULTIPLAY::CIGameListingProvider::ListingUpdatedEvent == eventId ) { ++updated; last = *static_cast< MULTIPLAY::CGameListingEntry* >( eventData ); }
        else
        if ( MULTIPLAY::CIGameListingProvider::ListingRemovedEvent == eventId ) { ++removed; last = *static_cast< MULTIPLAY::CGameListingEntry* >( eventData ); }
        else
        if ( MULTIPLAY::CIGameListingProvider::ProviderErrorEvent == eventId ) ++errors;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the changes of a browser list */
class CBrowserRecorder : public CORE::CObserver
{
    public:

    UInt32 added;
    UInt32 updated;
    UInt32 removed;

    CBrowserRecorder( void ) : CORE::CObserver(), added( 0 ), updated( 0 ), removed( 0 ) {}

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CBrowserRecorder";
        return classTypeName;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( MULTIPLAY::CGameBrowser::BrowserListChangedEvent != eventId )
            return;
        const MULTIPLAY::CBrowserListChange* change = static_cast< const MULTIPLAY::CBrowserListChange* >( eventData );
        if ( MULTIPLAY::CBrowserListChange::CHANGE_ADDED == change->m_change ) ++added;
        else
        if ( MULTIPLAY::CBrowserListChange::CHANGE_UPDATED == change->m_change ) ++updated;
        else ++removed;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the updates of a ping service */
class CPingRecorder : public CORE::CObserver
{
    public:

    UInt32 known;
    UInt32 unknown;
    MULTIPLAY::CPingUpdate last;

    CPingRecorder( void ) : CORE::CObserver(), known( 0 ), unknown( 0 ), last() {}

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CPingRecorder";
        return classTypeName;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( MULTIPLAY::CPingService::PingUpdatedEvent != eventId )
            return;
        last = *static_cast< const MULTIPLAY::CPingUpdate* >( eventData );
        if ( last.rttMs >= 0 )
            ++known;
        else
            ++unknown;
    }
};

/*-------------------------------------------------------------------------*/

/** A provider whose listings the test sets */
class CStaticListingProvider : public MULTIPLAY::CIGameListingProvider
{
    public:

    static const CORE::CString ProviderName;

    CStaticListingProvider( void ) : MULTIPLAY::CIGameListingProvider(), m_active( false ) {}

    virtual bool Start( const MULTIPLAY::CGameListingFilter& filter ) GUCEF_VIRTUAL_OVERRIDE { SetFilter( filter ); m_active = true; return true; }
    virtual void Stop( void ) GUCEF_VIRTUAL_OVERRIDE { m_active = false; }
    virtual bool Refresh( void ) GUCEF_VIRTUAL_OVERRIDE { return m_active; }
    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_active; }
    virtual const CORE::CString& GetProviderName( void ) const GUCEF_VIRTUAL_OVERRIDE { return ProviderName; }
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CStaticListingProvider";
        return classTypeName;
    }

    void Put( const MULTIPLAY::CGameListingEntry& listing ) { UpsertListing( listing ); }
    void Drop( const CORE::CString& listingId ) { RemoveListing( listingId ); }

    private:

    bool m_active;
};

const CORE::CString CStaticListingProvider::ProviderName = "static-test";
typedef CORE::CTFactory< MULTIPLAY::CIGameListingProvider, CStaticListingProvider, MT::CMutex > TStaticListingProviderFactory;

/*-------------------------------------------------------------------------*/

/** A discovery client that hears what the test tells it */
class CToldDiscoveryClient : public COMCORE::CDiscoveryClientBase
{
    public:

    explicit CToldDiscoveryClient( const char* name ) : COMCORE::CDiscoveryClientBase( name, CORE::PulseGeneratorPtr() ) {}
    virtual ~CToldDiscoveryClient() { StopAll(); }

    void Hear( const COMCORE::CIDiscoveryEntry& entry ) { ProcessHeardEntry( entry ); }
    void HearGoodbye( const CORE::CString& serviceType, const CORE::CString& instanceId ) { ProcessGoodbye( serviceType, instanceId ); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CToldDiscoveryClient";
        return classTypeName;
    }

    protected:

    virtual bool OnBrowseStarted( const CORE::CString& serviceType ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnAdvertised( const COMCORE::CIDiscoveryEntryPtr& entry ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnWithdrawn( const COMCORE::CIDiscoveryEntryPtr& entry ) GUCEF_VIRTUAL_OVERRIDE { return true; }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the process has open and has asked the pulse generator for: sockets, and the timers and sockets that want pulses */
struct SProcessHold
{
    int sockets;
    UInt32 pulseRequestors;

    SProcessHold( void )
        : sockets( GUCEF::TESTFW::CountOpenSockets() )
        , pulseRequestors( CORE::CCoreGlobal::Instance()->GetPulseGenerator()->GetNrOfPeriodicPulseRequestors() )
    {}

    bool operator==( const SProcessHold& other ) const { return sockets == other.sockets && pulseRequestors == other.pulseRequestors; }
    bool operator!=( const SProcessHold& other ) const { return !( *this == other ); }
};

/*-------------------------------------------------------------------------*/

static MULTIPLAY::CGameListingEntry
MakeListing( const char* id, const char* name, const char* endpoint )
{
    MULTIPLAY::CGameListingEntry listing;
    listing.m_listingId = id;
    listing.m_name = name;
    listing.m_gameId = "testgame";
    listing.m_gameVersion = "1.0";
    listing.m_mapName = "dust";
    listing.m_modeName = "ffa";
    listing.m_players = 1;
    listing.m_maxPlayers = 4;
    listing.m_hostName = "Host";
    if ( GUCEF_NULL != endpoint )
        listing.m_endpoints.push_back( endpoint );
    return listing;
}

/*-------------------------------------------------------------------------*/

/** The config of a broadcast discovery client that talks to the other port on loopback only */
static void
AddLoopbackClientConfig( CORE::CDataNode& config, UInt16 port, UInt16 otherPort, const char* name )
{
    CORE::CDataNode* client = config.AddChild( "DiscoveryClient", GUCEF_DATATYPE_OBJECT );
    client->SetAttribute( "type", CORE::CString( "broadcast" ) );
    client->SetAttribute( "name", CORE::CString( name ) );
    client->SetAttribute( "port", CORE::ToString( port ) );
    client->SetAttribute( "extraTargets", "127.0.0.1:" + CORE::ToString( otherPort ) );
    client->SetAttribute( "useLimitedBroadcast", CORE::CString( "false" ) );
    client->SetAttribute( "useDirectedBroadcasts", CORE::CString( "false" ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
MakeFileUri( const CORE::CString& path )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return "file:///" + path.ReplaceChar( '\\', '/' );
    #else
    return "file://" + path;
    #endif
}

/*-------------------------------------------------------------------------*/

void
PerformListingTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING listing TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "Listings" );

    MULTIPLAY::CMultiplayGlobal* global = MULTIPLAY::CMultiplayGlobal::Instance();
    TStaticListingProviderFactory staticFactory;
    global->GetListingProviderFactory().RegisterConcreteFactory( CStaticListingProvider::ProviderName, &staticFactory );
    TTestLobbyServiceFactory testServiceFactory;
    global->GetLobbyServiceFactory().RegisterConcreteFactory( CTestLobbyService::ServiceName, &testServiceFactory );

    GUCEF_TESTFW_TESTCASE( "Test: A listing survives a data tree and the attributes of a LAN entry" )
        try
        {
            MULTIPLAY::CGameListingEntry listing = MakeListing( "id-1", "Game One", "udp://127.0.0.1:7777" );
            listing.m_kind = MULTIPLAY::CGameListingEntry::KIND_GAME_IN_PROGRESS;
            listing.m_passworded = true;
            listing.m_spectators = 2;
            listing.m_endpoints.push_back( "ws://127.0.0.1:7778/play" );
            listing.m_extra.Set( "mod", "big" );
            listing.m_pingMs = 33;

            CORE::CDataNode tree;
            ASSERT_TRUE( listing.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
            MULTIPLAY::CGameListingEntry copy;
            ASSERT_TRUE( copy.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( copy.HasSameContent( listing ) && 33 == copy.m_pingMs );

            // The LAN attributes, and the extras next to them
            COMCORE::CDiscoveryEntry entry;
            MULTIPLAY::CLanListingProvider::ListingToEntry( listing, MULTIPLAY::CLanListingProvider::DefaultServiceType, entry );
            ASSERT_TRUE( "game" == entry.GetAttributes().GetValueAlways( "kind" ).AsString() );
            ASSERT_TRUE( "1" == entry.GetAttributes().GetValueAlways( "pw" ).AsString() );
            ASSERT_TRUE( "id-1" == entry.GetAttributes().GetValueAlways( "id" ).AsString() );
            MULTIPLAY::CGameListingEntry fromLan;
            ASSERT_TRUE( MULTIPLAY::CLanListingProvider::EntryToListing( entry, fromLan ) );
            ASSERT_TRUE( "id-1" == fromLan.m_listingId && "Game One" == fromLan.m_name && fromLan.m_passworded );
            ASSERT_TRUE( MULTIPLAY::CGameListingEntry::KIND_GAME_IN_PROGRESS == fromLan.m_kind );
            ASSERT_TRUE( 1 == fromLan.m_players && 4 == fromLan.m_maxPlayers && 2 == fromLan.m_spectators );
            ASSERT_TRUE( "dust" == fromLan.m_mapName && "ffa" == fromLan.m_modeName && "Host" == fromLan.m_hostName );
            ASSERT_TRUE( 2 == fromLan.m_endpoints.size() && "big" == fromLan.m_extra.GetValueAlways( "mod" ).AsString() );
            ASSERT_TRUE( 1 == fromLan.m_extra.GetKeyCount() );

            // Endpoints
            CORE::CString scheme, host, path;
            UInt16 port = 0;
            ASSERT_TRUE( MULTIPLAY::CGameListingEntry::ParseEndpoint( "ws://10.0.0.5:8080/lobby", scheme, host, port, path ) );
            ASSERT_TRUE( "ws" == scheme && "10.0.0.5" == host && 8080 == port && "/lobby" == path );
            ASSERT_FALSE( MULTIPLAY::CGameListingEntry::ParseEndpoint( "nonsense", scheme, host, port, path ) );
            ASSERT_TRUE( "tcp://h:1" == MULTIPLAY::CGameListingEntry::MakeEndpoint( "tcp", "h", 1 ) );
            ASSERT_TRUE( listing.SharesEndpointWith( fromLan ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Result data of a future is checked by type, wrong data is refused" )
        try
        {
            // the right data is taken
            MULTIPLAY::CGameListingList sent;
            sent.listings.push_back( MakeListing( "id-1", "Friday Night Game", "udp://127.0.0.1:7777" ) );
            CORE::CFutureResultSource listSource;
            listSource.Complete( sent.Clone(), true );
            MULTIPLAY::CGameListingList received;
            ASSERT_TRUE( MULTIPLAY::CGameListingList::TryGetFromFuture( listSource.GetFuture(), received ) && 1 == received.listings.size() );

            MULTIPLAY::CILobbyPtr noLobby;
            MULTIPLAY::CLobbyResultData lobbyData( noLobby );
            ASSERT_TRUE( 0 == strcmp( "GUCEF::MULTIPLAY::CLobbyResultData", lobbyData.GetCloneableTypeName() ) );

            // data of another type is refused, never reinterpreted
            CORE::CFutureResultSource wrongForList;
            wrongForList.Complete( lobbyData.Clone(), true );
            MULTIPLAY::CGameListingList untouched;
            ASSERT_FALSE( MULTIPLAY::CGameListingList::TryGetFromFuture( wrongForList.GetFuture(), untouched ) );
            ASSERT_TRUE( untouched.listings.empty() );

            CORE::CFutureResultSource wrongForLobby;
            wrongForLobby.Complete( sent.Clone(), true );
            MULTIPLAY::CILobbyPtr lobby;
            ASSERT_FALSE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( wrongForLobby.GetFuture(), lobby ) );
            ASSERT_TRUE( lobby.IsNULL() );

            // data that does not tell its type at all is refused too
            CORE::CFutureResultSource silent;
            silent.Complete( GUCEF_NEW CORE::TCloneableString( "text" ), true );
            ASSERT_FALSE( MULTIPLAY::CGameListingList::TryGetFromFuture( silent.GetFuture(), untouched ) );
            ASSERT_FALSE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( silent.GetFuture(), lobby ) );

            // no data and a future that did not finish well
            CORE::CFutureResultSource empty;
            empty.Complete( GUCEF_NULL, true );
            ASSERT_FALSE( MULTIPLAY::CGameListingList::TryGetFromFuture( empty.GetFuture(), untouched ) );
            CORE::CFutureResultSource failed;
            failed.Fail( CORE::TASKSTATUS_STARTUP_FAILED, "denied" );
            ASSERT_FALSE( MULTIPLAY::CGameListingList::TryGetFromFuture( failed.GetFuture(), untouched ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The filter on text, kind, game, free places, password and ping" )
        try
        {
            MULTIPLAY::CGameListingEntry listing = MakeListing( "id-1", "Friday Night Game", "udp://127.0.0.1:7777" );
            MULTIPLAY::CGameListingFilter filter;
            ASSERT_TRUE( filter.Matches( listing ) );
            filter.text = "friday";
            ASSERT_TRUE( filter.Matches( listing ) );
            filter.text = "DUST";                                   // the map counts too
            ASSERT_TRUE( filter.Matches( listing ) );
            filter.text = "monday";
            ASSERT_FALSE( filter.Matches( listing ) );
            filter.text.Clear();

            filter.kind = MULTIPLAY::CGameListingFilter::KINDFILTER_GAME_IN_PROGRESS;
            ASSERT_FALSE( filter.Matches( listing ) );
            filter.kind = MULTIPLAY::CGameListingFilter::KINDFILTER_LOBBY;
            ASSERT_TRUE( filter.Matches( listing ) );

            filter.gameId = "testgame";
            filter.gameVersion = "2.0";
            ASSERT_FALSE( filter.Matches( listing ) );
            filter.gameVersion = "1.0";
            ASSERT_TRUE( filter.Matches( listing ) );

            filter.notFull = true;
            listing.m_players = 4;
            ASSERT_FALSE( filter.Matches( listing ) );
            listing.m_players = 3;
            filter.noPassword = true;
            listing.m_passworded = true;
            ASSERT_FALSE( filter.Matches( listing ) );
            listing.m_passworded = false;

            filter.maxPingMs = 100;
            ASSERT_TRUE( filter.Matches( listing ) );                // unknown passes
            listing.m_pingMs = 150;
            ASSERT_FALSE( filter.Matches( listing ) );
            listing.m_pingMs = 50;
            ASSERT_TRUE( filter.Matches( listing ) );

            CORE::CDataNode config;
            ASSERT_TRUE( filter.SaveConfig( config ) );
            MULTIPLAY::CGameListingFilter loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            ASSERT_TRUE( loaded.notFull && loaded.noPassword && 100 == loaded.maxPingMs && "testgame" == loaded.gameId );
            ASSERT_TRUE( MULTIPLAY::CGameListingFilter::KINDFILTER_LOBBY == loaded.kind );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The filter on the group of a listing, as a list of games by mail shows only the games where it is the player's turn" )
        try
        {
            MULTIPLAY::CGameListingEntry mine = MakeListing( "id-1", "Mine", "udp://127.0.0.1:7777" );
            mine.m_extra.Set( MULTIPLAY::CGameListingEntry::ExtraGroup, "turn" );
            MULTIPLAY::CGameListingEntry theirs = MakeListing( "id-2", "Theirs", "udp://127.0.0.1:7778" );
            theirs.m_extra.Set( MULTIPLAY::CGameListingEntry::ExtraGroup, "waiting" );
            MULTIPLAY::CGameListingEntry none = MakeListing( "id-3", "None", "udp://127.0.0.1:7779" );
            MULTIPLAY::CGameListingFilter filter;
            ASSERT_TRUE( filter.Matches( mine ) && filter.Matches( theirs ) && filter.Matches( none ) );
            filter.group = "turn";
            ASSERT_TRUE( filter.Matches( mine ) && !filter.Matches( theirs ) && !filter.Matches( none ) );
            filter.group = "waiting";
            ASSERT_TRUE( !filter.Matches( mine ) && filter.Matches( theirs ) );
            // together with the text
            filter.group = "turn";
            filter.text = "theirs";
            ASSERT_FALSE( filter.Matches( mine ) );
            filter.text = "mine";
            ASSERT_TRUE( filter.Matches( mine ) );

            CORE::CDataNode config;
            ASSERT_TRUE( filter.SaveConfig( config ) );
            MULTIPLAY::CGameListingFilter loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) && "turn" == loaded.group );
            MULTIPLAY::CGameListingFilter copy( loaded );
            MULTIPLAY::CGameListingFilter assigned;
            assigned = copy;
            ASSERT_TRUE( "turn" == copy.group && "turn" == assigned.group );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A game advertised on the LAN is listed by the lan provider on loopback, updated and withdrawn" )
        const SLoopbackPorts ports;
        try
        {
            CORE::CDataNode advertiserConfig;
            AddLoopbackClientConfig( advertiserConfig, ports.lanA, ports.lanB, "advertiser" );
            advertiserConfig.SetAttribute( "ttlInSecs", CORE::CString( "30" ) );
            MULTIPLAY::CGameAdvertiser advertiser;
            ASSERT_TRUE( advertiser.LoadConfig( advertiserConfig ) );

            CORE::CDataNode providerConfig;
            AddLoopbackClientConfig( providerConfig, ports.lanB, ports.lanA, "browser" );
            MULTIPLAY::CIGameListingProviderPtr provider = MULTIPLAY::CMultiplayGlobal::Instance()->GetListingProviderFactory().Create( "lan" );
            REQUIRE_TRUE( !provider.IsNULL() );
            ASSERT_TRUE( provider->LoadConfig( providerConfig ) );
            CListingRecorder recorder;
            recorder.SubscribeTo( provider.GetPointerAlways() );

            MULTIPLAY::CGameListingEntry listing = MakeListing( "", "LAN Game", "udp://127.0.0.1:7777" );
            listing.m_extra.Set( "mod", "big" );
            ASSERT_TRUE( advertiser.Advertise( listing ) );
            ASSERT_TRUE( advertiser.IsAdvertising() && !advertiser.GetListing().m_listingId.IsNULLOrEmpty() );
            ASSERT_TRUE( 1 == advertiser.GetDiscoveryClients().size() );
            PumpFor( 50 );

            ASSERT_TRUE( provider->Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.added, 1, 5000 ) );
            MULTIPLAY::CGameListingEntry found;
            ASSERT_TRUE( provider->GetListing( advertiser.GetListing().m_listingId, found ) );
            ASSERT_TRUE( "LAN Game" == found.m_name && "testgame" == found.m_gameId && "lan" == found.m_backendName );
            ASSERT_TRUE( 1 == found.m_endpoints.size() && "udp://127.0.0.1:7777" == found.m_endpoints[ 0 ] );
            ASSERT_TRUE( "big" == found.m_extra.GetValueAlways( "mod" ).AsString() );

            ASSERT_TRUE( advertiser.UpdatePlayers( 3, 1 ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.updated, 1, 5000 ) );
            ASSERT_TRUE( provider->GetListing( advertiser.GetListing().m_listingId, found ) );
            ASSERT_TRUE( 3 == found.m_players && 1 == found.m_spectators );

            ASSERT_TRUE( advertiser.Withdraw() );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.removed, 1, 5000 ) );
            ASSERT_TRUE( 0 == provider->GetListingCount() );
            provider->Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The http-list provider lists a server list file and drops what it no longer has" )
        GUCEF_TESTFW_SKIP_IF( !XmlCodecIsAvailable(), "The xml codec plugin is not available" );
        try
        {
            CORE::CString workDir = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "multiplaytemp" );
            CORE::CreateDirs( workDir );
            CORE::CString listPath = CORE::CombinePath( workDir, "listings.xml" );
            REQUIRE_TRUE( CORE::WriteStringAsTextFile( listPath,
                "<ServerList>"
                    "<ServerEntry Name=\"Alpha\" Address=\"10.1.2.4\" Port=\"4000\" game=\"testgame\" map=\"desert\" pl=\"2\" max=\"8\"/>"
                    "<ServerEntry Name=\"Beta\" Address=\"10.1.2.3\" Port=\"4001\"/>"
                "</ServerList>" ) );

            CORE::CDataNode config;
            config.SetAttribute( "url", MakeFileUri( listPath ) );
            config.SetAttribute( "codec", CORE::CString( "xml" ) );
            config.SetAttribute( "endpointScheme", CORE::CString( "tcp" ) );
            MULTIPLAY::CIGameListingProviderPtr provider = MULTIPLAY::CMultiplayGlobal::Instance()->GetListingProviderFactory().Create( "http-list" );
            REQUIRE_TRUE( !provider.IsNULL() );
            ASSERT_TRUE( provider->LoadConfig( config ) );
            CListingRecorder recorder;
            recorder.SubscribeTo( provider.GetPointerAlways() );

            ASSERT_TRUE( provider->Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.added, 2, 10000 ) );
            MULTIPLAY::CGameListingEntry alpha;
            ASSERT_TRUE( provider->GetListing( "http:10.1.2.4:4000", alpha ) );
            ASSERT_TRUE( "Alpha" == alpha.m_name && "testgame" == alpha.m_gameId && "desert" == alpha.m_mapName );
            ASSERT_TRUE( 2 == alpha.m_players && 8 == alpha.m_maxPlayers && "http-list" == alpha.m_backendName );
            ASSERT_TRUE( 1 == alpha.m_endpoints.size() && "tcp://10.1.2.4:4000" == alpha.m_endpoints[ 0 ] );
            ASSERT_TRUE( "desert" == alpha.m_extra.GetValueAlways( "map" ).AsString() );

            REQUIRE_TRUE( CORE::WriteStringAsTextFile( listPath,
                "<ServerList><ServerEntry Name=\"Beta\" Address=\"10.1.2.3\" Port=\"4001\"/></ServerList>" ) );
            ASSERT_TRUE( provider->Refresh() );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.removed, 1, 10000 ) );
            ASSERT_TRUE( 1 == provider->GetListingCount() );
            ASSERT_FALSE( provider->GetListing( "http:10.1.2.4:4000", alpha ) );

            // A list that is not there is an error, not a crash
            MULTIPLAY::CHttpListListingProvider missing;
            CListingRecorder missingRecorder;
            missingRecorder.SubscribeTo( &missing );
            missing.SetUrl( MakeFileUri( CORE::CombinePath( workDir, "missing.xml" ) ) );
            ASSERT_TRUE( missing.Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( PumpUntilAtLeast( missingRecorder.errors, 1, 10000 ) );
            provider->Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The lobby-service provider lists the lobbies of a service and what an advertiser publishes there" )
        try
        {
            MULTIPLAY::CMultiplayGlobal* multiplay = MULTIPLAY::CMultiplayGlobal::Instance();
            MULTIPLAY::CILobbyServicePtr service = multiplay->GetLobbyServiceFactory().Create( CTestLobbyService::ServiceName );
            REQUIRE_TRUE( !service.IsNULL() );
            MULTIPLAY::CPlayerIdentity identity;
            identity.userId = "host-id";
            identity.displayName = "Host";
            CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
            ASSERT_TRUE( service->Connect( identity, future ) );

            MULTIPLAY::CLobbyCreateParams params;
            params.m_name = "Service lobby";
            params.m_gameId = "testgame";
            params.m_maxPlayers = 4;
            ASSERT_TRUE( service->CreateLobby( params, future ) );
            MULTIPLAY::CILobbyPtr lobby;
            ASSERT_TRUE( MULTIPLAY::CILobbyService::TryGetLobbyFromFuture( future, lobby ) );

            MULTIPLAY::CGameAdvertiser advertiser;
            ASSERT_TRUE( advertiser.AddLobbyService( service ) );
            ASSERT_TRUE( advertiser.Advertise( MakeListing( "elsewhere-1", "Hosted elsewhere", "tcp://10.9.9.9:4000" ) ) );
            ASSERT_TRUE( advertiser.GetDiscoveryClients().empty() );     // the service replaces the LAN defaults

            MULTIPLAY::CIGameListingProviderPtr provider = multiplay->GetListingProviderFactory().Create( "lobby-service" );
            REQUIRE_TRUE( !provider.IsNULL() );
            static_cast< MULTIPLAY::CLobbyServiceListingProvider* >( provider.GetPointerAlways() )->SetLobbyService( service );
            static_cast< MULTIPLAY::CLobbyServiceListingProvider* >( provider.GetPointerAlways() )->SetRefreshIntervalInSecs( 0 );
            CListingRecorder recorder;
            recorder.SubscribeTo( provider.GetPointerAlways() );
            ASSERT_TRUE( provider->Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.added, 2, 5000 ) );
            MULTIPLAY::CGameListingEntry found;
            ASSERT_TRUE( provider->GetListing( lobby->GetState().m_lobbyId, found ) && "Service lobby" == found.m_name );
            ASSERT_TRUE( provider->GetListing( "elsewhere-1", found ) && "tcp://10.9.9.9:4000" == found.m_endpoints[ 0 ] );

            ASSERT_TRUE( advertiser.Withdraw() );
            ASSERT_TRUE( provider->Refresh() );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.removed, 1, 5000 ) );
            ASSERT_TRUE( 1 == provider->GetListingCount() );

            // Made by name from config
            MULTIPLAY::CLobbyServiceListingProvider byName;
            CORE::CDataNode config;
            config.SetAttribute( "service", CTestLobbyService::ServiceName );
            ASSERT_TRUE( byName.LoadConfig( config ) );
            CListingRecorder byNameRecorder;
            byNameRecorder.SubscribeTo( &byName );
            ASSERT_TRUE( byName.Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_FALSE( byName.GetLobbyService().IsNULL() );
            ASSERT_TRUE( 1 == byNameRecorder.errors );                 // that service is not connected
            byName.Stop();

            provider->Stop();
            lobby = MULTIPLAY::CILobbyPtr();
            CTestLobbyService::Reset();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The lobby-service provider browses again after a browse that failed" )
        try
        {
            GUCEF::CORE::CTFactory< MULTIPLAY::CILobbyService, CFailingLobbyService, MT::CMutex > failingFactory;
            MULTIPLAY::CMultiplayGlobal* multiplay = MULTIPLAY::CMultiplayGlobal::Instance();
            multiplay->GetLobbyServiceFactory().RegisterConcreteFactory( "failing", &failingFactory );
            MULTIPLAY::CILobbyServicePtr service = multiplay->GetLobbyServiceFactory().Create( "failing" );
            REQUIRE_TRUE( !service.IsNULL() );
            MULTIPLAY::CLobbyServiceListingProvider provider;
            provider.SetLobbyService( service );
            provider.SetRefreshIntervalInSecs( 1 );
            CListingRecorder recorder;
            recorder.SubscribeTo( &provider );
            ASSERT_TRUE( provider.Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.errors, 2, 5000 ) );
            provider.Stop();
            provider.SetLobbyService( MULTIPLAY::CILobbyServicePtr() );
            service = MULTIPLAY::CILobbyServicePtr();
            multiplay->GetLobbyServiceFactory().UnregisterConcreteFactory( "failing" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The ping service measures with the first method that answers and falls back to the next" )
        const SLoopbackPorts ports;
        try
        {
            COM::CUdpEchoResponder responder;
            REQUIRE_TRUE( responder.Start( ports.echo ) );

            MULTIPLAY::CPingService pings;
            CORE::CString::StringVector methods;
            methods.push_back( "no-such-method" );
            methods.push_back( "udp-echo" );
            pings.SetMethods( methods );
            pings.SetIntervalInMs( 50 );
            pings.SetTimeoutInMs( 200 );
            pings.SetMaxFailuresPerMethod( 2 );
            CPingRecorder recorder;
            recorder.SubscribeTo( &pings );

            CORE::CString target = "udp://127.0.0.1:" + CORE::ToString( ports.echo );
            ASSERT_TRUE( pings.AddTarget( target ) );
            ASSERT_TRUE( pings.HasTarget( target ) );
            ASSERT_TRUE( "udp-echo" == pings.GetMethod( target ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.known, 3, 5000 ) );
            ASSERT_TRUE( "udp-echo" == recorder.last.method && target == recorder.last.target );
            ASSERT_TRUE( pings.GetRttMs( target ) >= 0 && pings.GetRttMs( target ) < 1000 );

            // The answers stop: the target becomes unknown, shown as nothing
            responder.Stop();
            ASSERT_TRUE( PumpUntilAtLeast( recorder.unknown, 1, 5000 ) );
            ASSERT_TRUE( -1 == pings.GetRttMs( target ) && pings.GetMethod( target ).IsNULLOrEmpty() );
            ASSERT_TRUE( pings.RemoveTarget( target ) && !pings.HasTarget( target ) );

            // A TCP listener with no UDP echo: udp-echo gives up, tcp-connect measures
            COMCORE::CTCPServerSocket tcpServer( false );
            REQUIRE_TRUE( tcpServer.ListenOnPort( ports.tcpOnly ) );
            methods.clear();
            methods.push_back( "udp-echo" );
            methods.push_back( "tcp-connect" );
            pings.SetMethods( methods );
            CORE::CString tcpTarget = "127.0.0.1:" + CORE::ToString( ports.tcpOnly );
            UInt32 knownBefore = recorder.known;
            ASSERT_TRUE( pings.AddTarget( tcpTarget ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.known, knownBefore + 1, 10000 ) );
            ASSERT_TRUE( "tcp-connect" == pings.GetMethod( tcpTarget ) && "tcp-connect" == recorder.last.method );
            pings.RemoveAllTargets();
            tcpServer.Close();

            // Nothing answers at all: it stays unknown and nothing is reported
            methods.clear();
            methods.push_back( "udp-echo" );
            pings.SetMethods( methods );
            CORE::CString silent = "127.0.0.1:" + CORE::ToString( ports.silent );
            knownBefore = recorder.known;
            ASSERT_TRUE( pings.AddTarget( silent ) );
            PumpFor( 800 );
            ASSERT_TRUE( knownBefore == recorder.known && -1 == pings.GetRttMs( silent ) );
            ASSERT_FALSE( pings.AddTarget( "not a host" ) );

            // The config
            CORE::CDataNode config;
            config.SetAttribute( "methods", CORE::CString( "tcp-connect, icmp" ) );
            config.SetAttribute( "smoothing", CORE::CString( "0.5" ) );
            ASSERT_TRUE( pings.LoadConfig( config ) );
            ASSERT_TRUE( 2 == pings.GetMethods().size() && "icmp" == pings.GetMethods()[ 1 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The browser merges by id and by endpoint, filters, and pings the listings" )
        const SLoopbackPorts ports;
        try
        {
            COM::CUdpEchoResponder responder;
            REQUIRE_TRUE( responder.Start( ports.echo ) );

            MULTIPLAY::CGameBrowser browser;
            CORE::CDataNode browserConfig;
            CORE::CDataNode* pingConfig = browserConfig.AddChild( "PingService", GUCEF_DATATYPE_OBJECT );
            pingConfig->SetAttribute( "methods", CORE::CString( "udp-echo" ) );
            pingConfig->SetAttribute( "intervalInMs", CORE::CString( "50" ) );
            pingConfig->SetAttribute( "timeoutInMs", CORE::CString( "300" ) );
            CORE::CDataNode* first = browserConfig.AddChild( "ListingProvider", GUCEF_DATATYPE_OBJECT );
            first->SetAttribute( "type", CStaticListingProvider::ProviderName );
            CORE::CDataNode* second = browserConfig.AddChild( "ListingProvider", GUCEF_DATATYPE_OBJECT );
            second->SetAttribute( "type", CStaticListingProvider::ProviderName );
            ASSERT_TRUE( browser.LoadConfig( browserConfig ) );
            REQUIRE_TRUE( 2 == browser.GetProviders().size() );
            MULTIPLAY::CGameBrowser::TProviderVector providers = browser.GetProviders();
            CStaticListingProvider* lan = static_cast< CStaticListingProvider* >( providers[ 0 ].GetPointerAlways() );
            CStaticListingProvider* internet = static_cast< CStaticListingProvider* >( providers[ 1 ].GetPointerAlways() );

            CBrowserRecorder recorder;
            recorder.SubscribeTo( &browser );
            ASSERT_TRUE( browser.Start() );

            CORE::CString echoEndpoint = "udp://127.0.0.1:" + CORE::ToString( ports.echo );
            lan->Put( MakeListing( "x", "Echo game", echoEndpoint.C_String() ) );
            lan->Put( MakeListing( "y", "Second game", "udp://127.0.0.1:1" ) );
            internet->Put( MakeListing( "x-on-the-internet", "Echo game seen twice", echoEndpoint.C_String() ) );   // the same endpoint
            internet->Put( MakeListing( "y", "Second game again", GUCEF_NULL ) );                                    // the same id
            MULTIPLAY::CGameListingEntry locked = MakeListing( "z", "Locked game", "udp://127.0.0.1:2" );
            locked.m_passworded = true;
            internet->Put( locked );

            ASSERT_TRUE( 3 == browser.GetListingCount() );
            MULTIPLAY::CGameListingEntry merged;
            ASSERT_TRUE( browser.GetListing( "x", merged ) && "Echo game" == merged.m_name );   // the first provider gives the content
            ASSERT_FALSE( browser.GetListing( "x-on-the-internet", merged ) );
            ASSERT_TRUE( browser.GetListing( "y", merged ) && "Second game" == merged.m_name );

            // The ping of the echo game arrives
            ASSERT_TRUE( PumpUntilAtLeast( recorder.updated, 1, 5000 ) );
            ASSERT_TRUE( browser.GetListing( "x", merged ) && merged.m_pingMs >= 0 );

            // Filters
            MULTIPLAY::CGameListingFilter filter;
            filter.noPassword = true;
            browser.SetFilter( filter );
            ASSERT_TRUE( 2 == browser.GetListingCount() && 1 <= recorder.removed );
            filter.text = "echo";
            browser.SetFilter( filter );
            ASSERT_TRUE( 1 == browser.GetListingCount() );
            browser.SetFilter( MULTIPLAY::CGameListingFilter() );
            ASSERT_TRUE( 3 == browser.GetListingCount() );

            // A listing gone from the first provider is still listed by the second
            UInt32 removedBefore = recorder.removed;
            lan->Drop( "x" );
            ASSERT_TRUE( browser.GetListing( "x-on-the-internet", merged ) && 3 == browser.GetListingCount() );
            internet->Drop( "x-on-the-internet" );
            ASSERT_TRUE( 2 == browser.GetListingCount() && recorder.removed > removedBefore );

            browser.Stop();
            ASSERT_TRUE( 0 == browser.GetListingCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Lobbies of one lobby service share its endpoint and are not merged, a game listed twice with one endpoint is" )
        try
        {
            CORE::CTSharedPtr< CStaticListingProvider, MT::CMutex > lan( GUCEF_NEW CStaticListingProvider() );
            MULTIPLAY::CIGameListingProviderPtr lanPtr( lan );
            CORE::CTSharedPtr< CStaticListingProvider, MT::CMutex > directory( GUCEF_NEW CStaticListingProvider() );
            MULTIPLAY::CIGameListingProviderPtr directoryPtr( directory );
            MULTIPLAY::CGameBrowser browser;
            browser.SetPingEnabled( false );
            ASSERT_TRUE( browser.AddProvider( lanPtr ) && browser.AddProvider( directoryPtr ) );
            ASSERT_TRUE( browser.Start() );

            MULTIPLAY::CGameListingEntry first = MakeListing( "first", "First lobby", "tcp://127.0.0.1:1" );
            first.m_extra.Set( "lobbyService", "gucef" );
            MULTIPLAY::CGameListingEntry second = MakeListing( "second", "Second lobby", "tcp://127.0.0.1:1" );
            second.m_extra.Set( "lobbyService", "gucef" );
            lan->Put( first );
            directory->Put( first );                                                                    // seen by both: one listing
            directory->Put( second );
            ASSERT_TRUE( 2 == browser.GetListingCount() );
            MULTIPLAY::CGameListingEntry listing;
            ASSERT_TRUE( browser.GetListing( "first", listing ) && "First lobby" == listing.m_name );
            ASSERT_TRUE( browser.GetListing( "second", listing ) && "Second lobby" == listing.m_name );

            lan->Put( MakeListing( "game", "A game", "udp://127.0.0.1:2" ) );
            directory->Put( MakeListing( "game-elsewhere", "The same game", "udp://127.0.0.1:2" ) );
            ASSERT_TRUE( 3 == browser.GetListingCount() && browser.GetListing( "game", listing ) );

            // Each provider can know a way that the other does not
            MULTIPLAY::CGameListingEntry elsewhere = first;
            elsewhere.m_endpoints.push_back( "tcp://127.0.0.2:1" );
            directory->Put( elsewhere );
            ASSERT_TRUE( browser.GetListing( "first", listing ) && 2 == listing.m_endpoints.size() );
            ASSERT_TRUE( 2 == listing.m_endpoints.size() && "tcp://127.0.0.1:1" == listing.m_endpoints[ 0 ] && "tcp://127.0.0.2:1" == listing.m_endpoints[ 1 ] );
            browser.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The endpoints of a LAN listing: the service type names the protocol when the entry has none, and nothing is made up" )
        const SLoopbackPorts ports;
        try
        {
            COMCORE::CDiscoveryEntry entry;
            entry.SetApplicationInstanceId( "id-1" );
            entry.SetInstanceName( "No endpoints" );
            entry.SetHost( COMCORE::CHostAddress( "127.0.0.1", 7777 ) );
            MULTIPLAY::CGameListingEntry listing;
            entry.SetServiceType( "_test._tcp" );
            ASSERT_TRUE( MULTIPLAY::CLanListingProvider::EntryToListing( entry, listing ) );
            ASSERT_TRUE( 1 == listing.m_endpoints.size() && "tcp://127.0.0.1:7777" == listing.m_endpoints[ 0 ] );
            entry.SetServiceType( "_test._udp" );
            ASSERT_TRUE( MULTIPLAY::CLanListingProvider::EntryToListing( entry, listing ) );
            ASSERT_TRUE( 1 == listing.m_endpoints.size() && "udp://127.0.0.1:7777" == listing.m_endpoints[ 0 ] );

            // A beacon without endpoints comes from the discovery port of its sender, where no game listens
            CORE::CDataNode advertiserConfig;
            AddLoopbackClientConfig( advertiserConfig, ports.lanA, ports.lanB, "advertiser" );
            MULTIPLAY::CGameAdvertiser advertiser;
            ASSERT_TRUE( advertiser.LoadConfig( advertiserConfig ) );
            CORE::CDataNode providerConfig;
            AddLoopbackClientConfig( providerConfig, ports.lanB, ports.lanA, "browser" );
            MULTIPLAY::CLanListingProvider provider;
            ASSERT_TRUE( provider.LoadConfig( providerConfig ) );
            CListingRecorder recorder;
            recorder.SubscribeTo( &provider );
            ASSERT_TRUE( provider.Start( MULTIPLAY::CGameListingFilter() ) );
            ASSERT_TRUE( advertiser.Advertise( MakeListing( "", "Without endpoints", GUCEF_NULL ) ) );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.added, 1, 5000 ) );
            ASSERT_TRUE( "Without endpoints" == recorder.last.m_name && recorder.last.m_endpoints.empty() );
            provider.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A LAN listing found by several discovery clients has the endpoints of all of them, whichever is heard last" )
        try
        {
            CORE::CTSharedPtr< CToldDiscoveryClient, MT::CMutex > exact( GUCEF_NEW CToldDiscoveryClient( "exact" ) );
            COMCORE::CIDiscoveryClientPtr exactPtr( exact );
            CORE::CTSharedPtr< CToldDiscoveryClient, MT::CMutex > guessing( GUCEF_NEW CToldDiscoveryClient( "guessing" ) );
            COMCORE::CIDiscoveryClientPtr guessingPtr( guessing );
            MULTIPLAY::CLanListingProvider provider;
            ASSERT_TRUE( provider.AddDiscoveryClient( exactPtr ) && provider.AddDiscoveryClient( guessingPtr ) );
            CListingRecorder recorder;
            recorder.SubscribeTo( &provider );
            ASSERT_TRUE( provider.Start( MULTIPLAY::CGameListingFilter() ) );

            const CORE::CString& serviceType = MULTIPLAY::CLanListingProvider::DefaultServiceType;
            COMCORE::CDiscoveryEntry told;
            MULTIPLAY::CLanListingProvider::ListingToEntry( MakeListing( "id-1", "A lobby", "tcp://10.0.0.1:7777?key=ab" ), serviceType, told );
            COMCORE::CDiscoveryEntry guessed;
            MULTIPLAY::CLanListingProvider::ListingToEntry( MakeListing( "id-1", "A lobby", "udp://10.0.0.1:7777" ), serviceType, guessed );
            guessed.GetEndpoints().push_back( "tcp://10.0.0.1:7777" );                                  // the one of the other client, without the key

            // The clients come in the order in which they were added, the endpoint that names the key wins
            exact->Hear( told );
            guessing->Hear( guessed );
            MULTIPLAY::CGameListingEntry listing;
            ASSERT_TRUE( 1 == provider.GetListingCount() && provider.GetListing( "id-1", listing ) );
            ASSERT_TRUE( 2 == listing.m_endpoints.size() );
            ASSERT_TRUE( listing.m_endpoints.size() > 0 && "tcp://10.0.0.1:7777?key=ab" == listing.m_endpoints[ 0 ] );
            ASSERT_TRUE( listing.m_endpoints.size() > 1 && "udp://10.0.0.1:7777" == listing.m_endpoints[ 1 ] );

            // What one client loses is what the other did not hear
            guessing->HearGoodbye( serviceType, "id-1" );
            ASSERT_TRUE( provider.GetListing( "id-1", listing ) && 0 == recorder.removed );
            ASSERT_TRUE( 1 == listing.m_endpoints.size() && "tcp://10.0.0.1:7777?key=ab" == listing.m_endpoints[ 0 ] );
            guessing->Hear( guessed );
            exact->HearGoodbye( serviceType, "id-1" );
            ASSERT_TRUE( provider.GetListing( "id-1", listing ) && 0 == recorder.removed );
            ASSERT_TRUE( 2 == listing.m_endpoints.size() && "udp://10.0.0.1:7777" == listing.m_endpoints[ 0 ] );
            guessing->HearGoodbye( serviceType, "id-1" );
            ASSERT_TRUE( 0 == provider.GetListingCount() && 1 == recorder.removed );
            provider.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A browser with the lan provider holds sockets and timers only while it is started, and nothing is listed or reported after it stopped" )
        GUCEF_TESTFW_SKIP_IF( GUCEF::TESTFW::CountOpenSockets() < 0, "The open sockets of this process cannot be counted on this platform" );
        const SLoopbackPorts ports;
        try
        {
            // a game on the LAN that keeps announcing itself: this is the world the browser looks at
            CORE::CDataNode advertiserConfig;
            AddLoopbackClientConfig( advertiserConfig, ports.lanA, ports.lanB, "advertiser" );
            advertiserConfig.SetAttribute( "ttlInSecs", CORE::CString( "3" ) );
            MULTIPLAY::CGameAdvertiser advertiser;
            ASSERT_TRUE( advertiser.LoadConfig( advertiserConfig ) );
            ASSERT_TRUE( advertiser.Advertise( MakeListing( "", "LAN Game", "udp://127.0.0.1:7777" ) ) );
            PumpFor( 20 );

            MULTIPLAY::CGameBrowser browser;
            CORE::CDataNode browserConfig;
            CORE::CDataNode* pingConfig = browserConfig.AddChild( "PingService", GUCEF_DATATYPE_OBJECT );
            pingConfig->SetAttribute( "methods", CORE::CString( "tcp-connect" ) );
            pingConfig->SetAttribute( "intervalInMs", CORE::CString( "50" ) );
            pingConfig->SetAttribute( "timeoutInMs", CORE::CString( "100" ) );
            CORE::CDataNode* lan = browserConfig.AddChild( "ListingProvider", GUCEF_DATATYPE_OBJECT );
            lan->SetAttribute( "type", CORE::CString( "lan" ) );
            AddLoopbackClientConfig( *lan, ports.lanB, ports.lanA, "browser" );
            ASSERT_TRUE( browser.LoadConfig( browserConfig ) );
            ASSERT_TRUE( 1 == browser.GetProviders().size() );
            CBrowserRecorder recorder;
            recorder.SubscribeTo( &browser );

            const SProcessHold stopped;
            for ( UInt32 round=0; round<20; ++round )
            {
                // started: the game is found and pinged, which takes sockets and timers
                const UInt32 addedBefore = recorder.added;
                ASSERT_TRUE( browser.Start() );
                ASSERT_TRUE( PumpUntilAtLeast( recorder.added, addedBefore + 1, 5000 ) );
                ASSERT_TRUE( 1 == browser.GetListingCount() );
                ASSERT_TRUE( SProcessHold() != stopped );
                PumpFor( 60 );

                // stopped: everything it took is given back at once, and what is on the LAN is no longer news
                browser.Stop();
                ASSERT_TRUE( SProcessHold().sockets == stopped.sockets );
                PumpFor( 120 );
                ASSERT_TRUE( SProcessHold() == stopped );
                ASSERT_TRUE( 0 == browser.GetListingCount() );
            }

            // the game changes and announces itself again: a browser that is stopped does not hear it
            const UInt32 addedBefore = recorder.added, updatedBefore = recorder.updated, removedBefore = recorder.removed;
            ASSERT_TRUE( advertiser.UpdatePlayers( 3, 1 ) );
            PumpFor( 1300 );
            ASSERT_TRUE( addedBefore == recorder.added && updatedBefore == recorder.updated && removedBefore == recorder.removed );
            ASSERT_TRUE( SProcessHold() == stopped );

            // and it starts again as if it never did
            ASSERT_TRUE( browser.Start() );
            ASSERT_TRUE( PumpUntilAtLeast( recorder.added, addedBefore + 1, 5000 ) );
            browser.Stop();

            // the advertiser that withdraws holds nothing either
            ASSERT_TRUE( advertiser.Withdraw() );
            PumpFor( 60 );
            ASSERT_TRUE( SProcessHold().sockets == stopped.sockets - 1 && SProcessHold().pulseRequestors < stopped.pulseRequestors );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The ping service gives back its probes, sockets and timer when its targets are removed" )
        GUCEF_TESTFW_SKIP_IF( GUCEF::TESTFW::CountOpenSockets() < 0, "The open sockets of this process cannot be counted on this platform" );
        const SLoopbackPorts ports;
        try
        {
            COM::CUdpEchoResponder responder;
            REQUIRE_TRUE( responder.Start( ports.echo ) );
            COMCORE::CTCPServerSocket tcpServer( false );
            REQUIRE_TRUE( tcpServer.ListenOnPort( ports.tcpOnly ) );

            MULTIPLAY::CPingService pings;
            pings.SetIntervalInMs( 30 );
            pings.SetTimeoutInMs( 100 );
            pings.SetMaxFailuresPerMethod( 1 );
            CORE::CString::StringVector methods;
            methods.push_back( "udp-echo" );
            methods.push_back( "tcp-connect" );
            pings.SetMethods( methods );
            CPingRecorder recorder;
            recorder.SubscribeTo( &pings );

            const SProcessHold none;
            for ( UInt32 round=0; round<20; ++round )
            {
                const UInt32 knownBefore = recorder.known;
                ASSERT_TRUE( pings.AddTarget( "udp://127.0.0.1:" + CORE::ToString( ports.echo ) ) );
                ASSERT_TRUE( pings.AddTarget( "127.0.0.1:" + CORE::ToString( ports.tcpOnly ) ) );
                ASSERT_TRUE( pings.AddTarget( "127.0.0.1:" + CORE::ToString( ports.silent ) ) );
                ASSERT_TRUE( PumpUntilAtLeast( recorder.known, knownBefore + 2, 5000 ) );
                ASSERT_TRUE( SProcessHold() != none );

                pings.RemoveAllTargets();
                ASSERT_TRUE( SProcessHold().sockets == none.sockets );
                PumpFor( 120 );
                ASSERT_TRUE( SProcessHold() == none );
            }

            // nothing is reported once the targets are gone
            const UInt32 knownBefore = recorder.known, unknownBefore = recorder.unknown;
            PumpFor( 200 );
            ASSERT_TRUE( knownBefore == recorder.known && unknownBefore == recorder.unknown );
            tcpServer.Close();
            responder.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CTestLobbyService::Reset();
    global->GetLobbyServiceFactory().UnregisterConcreteFactory( CTestLobbyService::ServiceName );
    global->GetListingProviderFactory().UnregisterConcreteFactory( CStaticListingProvider::ProviderName );
}

/*-------------------------------------------------------------------------*/
