/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
 *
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestFakeRussound.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

CFakeRussound::CThread::CThread( CFakeRussound& owner )
    : MT::CActiveObject()
    , m_owner( owner )
{
}

const MT::CILockable*
CFakeRussound::CThread::AsLockable( void ) const
{
    return GUCEF_NULL;
}

bool
CFakeRussound::CThread::OnThreadStart( void* taskdata )
{
    return true;
}

bool
CFakeRussound::CThread::OnThreadCycle( void* taskdata )
{
    m_owner.Pulse();
    return false;
}

/*-------------------------------------------------------------------------*/

CFakeRussound::CFakeRussound( void )
    : CORE::CObserver()
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_socket( m_pulseGenerator, false )
    , m_thread( *this )
    , m_running( false )
    , m_lock()
    , m_connections()
    , m_zonesAnswering( 6 )
    , m_silent( false )
    , m_applyCommands( true )
    , m_reportChanges( true )
    , m_port( 0 )
    , m_listening( false )
    , m_action( ACTION_NONE )
    , m_outgoing()
    , m_reports()
    , m_accepted( 0 )
    , m_events( 0 )
    , m_requests( 0 )
    , m_bad( 0 )
{
    TEventCallback connectedCallback( this, &CFakeRussound::OnClientConnected );
    TEventCallback disconnectedCallback( this, &CFakeRussound::OnClientDisconnected );
    SubscribeTo( &m_socket, COMCORE::CTCPServerSocket::ClientConnectedEvent, connectedCallback );
    SubscribeTo( &m_socket, COMCORE::CTCPServerSocket::ClientDisconnectedEvent, disconnectedCallback );
}

/*-------------------------------------------------------------------------*/

CFakeRussound::~CFakeRussound()
{
    UnsubscribeAllFromObserver();
    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFakeRussound::Start( void )
{
    if ( m_running )
        return true;
    if ( !m_socket.SetBindAddress( "127.0.0.1" ) || !m_socket.ListenOnPort( 0 ) )
        return false;
    m_port = m_socket.GetBoundPort();
    m_listening = true;
    m_running = true;
    m_thread.Activate( GUCEF_NULL, 1, 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::Stop( void )
{
    if ( !m_running )
        return;
    m_running = false;
    m_thread.Deactivate( false, true );
    m_socket.Close();
    MT::CScopeMutex lock( m_lock );
    m_listening = false;
}

/*-------------------------------------------------------------------------*/

UInt16
CFakeRussound::GetPort( void ) const
{
    return m_port;
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::CloseListener( void )
{
    MT::CScopeMutex lock( m_lock );
    m_action = ACTION_CLOSE_LISTENER;
}

void
CFakeRussound::OpenListener( void )
{
    MT::CScopeMutex lock( m_lock );
    m_action = ACTION_OPEN_LISTENER;
}

void
CFakeRussound::DropConnections( void )
{
    MT::CScopeMutex lock( m_lock );
    m_action = ACTION_DROP;
}

bool
CFakeRussound::IsListening( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_listening && ACTION_NONE == m_action;
}

UInt32 CFakeRussound::GetAcceptedConnections( void ) const { MT::CScopeMutex lock( m_lock ); return m_accepted; }
UInt32 CFakeRussound::GetOpenConnections( void ) const { MT::CScopeMutex lock( m_lock ); return (UInt32) m_connections.size(); }
void CFakeRussound::SetZonesAnswering( UInt32 zones ) { MT::CScopeMutex lock( m_lock ); m_zonesAnswering = zones > 8 ? 8 : zones; }
void CFakeRussound::SetSilent( bool silent ) { MT::CScopeMutex lock( m_lock ); m_silent = silent; }
void CFakeRussound::SetApplyCommands( bool apply ) { MT::CScopeMutex lock( m_lock ); m_applyCommands = apply; }
void CFakeRussound::SetReportChanges( bool report ) { MT::CScopeMutex lock( m_lock ); m_reportChanges = report; }
bool CFakeRussound::GetPower( unsigned controller, unsigned zone ) const { MT::CScopeMutex lock( m_lock ); return m_zones[ controller ][ zone ].power; }
unsigned CFakeRussound::GetSource( unsigned controller, unsigned zone ) const { MT::CScopeMutex lock( m_lock ); return m_zones[ controller ][ zone ].source; }
unsigned CFakeRussound::GetVolume( unsigned controller, unsigned zone ) const { MT::CScopeMutex lock( m_lock ); return m_zones[ controller ][ zone ].volume; }
UInt32 CFakeRussound::GetEventCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_events; }
UInt32 CFakeRussound::GetRequestCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_requests; }
UInt32 CFakeRussound::GetBadMessageCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_bad; }

/*-------------------------------------------------------------------------*/

void
CFakeRussound::SetZone( unsigned controller, unsigned zone, bool power, unsigned source, unsigned volume )
{
    MT::CScopeMutex lock( m_lock );
    SZone& z = m_zones[ controller ][ zone ];
    z.power = power;
    z.source = source;
    z.volume = volume;
}

void
CFakeRussound::KeypadChange( unsigned controller, unsigned zone, bool power, unsigned source, unsigned volume )
{
    MT::CScopeMutex lock( m_lock );
    SZone& z = m_zones[ controller ][ zone ];
    z.power = power;
    z.source = source;
    z.volume = volume;
    m_reports.push_back( std::make_pair( controller, zone ) );
}

void
CFakeRussound::KeypadSetTone( unsigned controller, unsigned zone, unsigned bass, unsigned treble, unsigned balance )
{
    MT::CScopeMutex lock( m_lock );
    SZone& z = m_zones[ controller ][ zone ];
    z.bass = bass;
    z.treble = treble;
    z.balance = balance;
    m_reports.push_back( std::make_pair( controller, zone ) );
}

void
CFakeRussound::SendRaw( const TBytes& bytes )
{
    MT::CScopeMutex lock( m_lock );
    m_outgoing.push_back( bytes );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFakeRussound::GetClassTypeName( void ) const
{
    static const CORE::CString classTypeName = "CFakeRussound";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

unsigned char
CFakeRussound::Checksum( const TBytes& bytes )
{
    unsigned sum = (unsigned) bytes.size();
    for ( size_t i=0; i<bytes.size(); ++i )
        sum += bytes[ i ];
    return (unsigned char) ( sum & 0x7F );
}

/*-------------------------------------------------------------------------*/

CFakeRussound::TBytes
CFakeRussound::Frame( const TBytes& header, const TBytes& body )
{
    TBytes wire;
    wire.push_back( 0xF0 );
    wire.insert( wire.end(), header.begin(), header.end() );
    for ( size_t i=0; i<body.size(); ++i )
    {
        if ( body[ i ] > 0x7F )
        {
            wire.push_back( 0xF1 );
            wire.push_back( (unsigned char) ( 0xFF - body[ i ] ) );
        }
        else
            wire.push_back( body[ i ] );
    }
    wire.push_back( Checksum( wire ) );
    wire.push_back( 0xF7 );
    return wire;
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::Pulse( void )
{
    m_pulseGenerator->ForceDirectPulse();

    EAction action = ACTION_NONE;
    std::vector< TBytes > outgoing;
    std::vector< std::pair< unsigned, unsigned > > reports;
    {
        MT::CScopeMutex lock( m_lock );
        action = m_action;
        outgoing.swap( m_outgoing );
        reports.swap( m_reports );
    }

    if ( ACTION_DROP == action || ACTION_CLOSE_LISTENER == action )
    {
        std::vector< UInt32 > indexes;
        for ( std::map< void*, SConnection >::iterator i = m_connections.begin(); i != m_connections.end(); ++i )
            indexes.push_back( (*i).second.index );
        for ( size_t i=0; i<indexes.size(); ++i )
            m_socket.CloseClientConnection( indexes[ i ] );
        if ( ACTION_CLOSE_LISTENER == action )
            m_socket.Close();
    }
    else
    if ( ACTION_OPEN_LISTENER == action )
    {
        m_socket.ListenOnPort( m_port );
    }
    if ( ACTION_NONE != action )
    {
        MT::CScopeMutex lock( m_lock );
        if ( ACTION_CLOSE_LISTENER == action )
            m_listening = false;
        if ( ACTION_OPEN_LISTENER == action )
            m_listening = m_socket.IsActive();
        m_action = ACTION_NONE;
    }

    for ( size_t i=0; i<reports.size(); ++i )
        ReplyZoneInfo( GUCEF_NULL, reports[ i ].first, reports[ i ].second );
    for ( size_t i=0; i<outgoing.size(); ++i )
        Send( GUCEF_NULL, outgoing[ i ] );
    MT::ThreadDelay( 1 );
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::Send( SConnection* state, const TBytes& bytes )
{
    if ( bytes.empty() )
        return;
    if ( GUCEF_NULL != state )
    {
        state->connection->Send( &bytes[ 0 ], (UInt32) bytes.size() );
        return;
    }
    for ( std::map< void*, SConnection >::iterator i = m_connections.begin(); i != m_connections.end(); ++i )
        (*i).second.connection->Send( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::ReplyZoneInfo( SConnection* state, unsigned controller, unsigned zone )
{
    SZone copy;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_silent )
            return;
        copy = m_zones[ controller ][ zone ];
    }
    // set data message: target path empty, source path 02 00 <zone> 07, packet 0 of 1, 11 bytes of data
    TBytes header;
    header.push_back( 0x00 ); header.push_back( 0x00 ); header.push_back( 0x70 );
    header.push_back( (unsigned char) controller ); header.push_back( 0x00 ); header.push_back( 0x7F );
    header.push_back( 0x00 );
    TBytes body;
    body.push_back( 0 );
    body.push_back( 4 ); body.push_back( 2 ); body.push_back( 0 ); body.push_back( (unsigned char) zone ); body.push_back( 7 );
    body.push_back( 0 ); body.push_back( 0 );
    body.push_back( 1 ); body.push_back( 0 );
    body.push_back( 11 ); body.push_back( 0 );
    body.push_back( copy.power ? 1 : 0 );
    body.push_back( (unsigned char) copy.source );
    body.push_back( (unsigned char) copy.volume );
    body.push_back( (unsigned char) copy.bass );
    body.push_back( (unsigned char) copy.treble );
    body.push_back( copy.loudness ? 1 : 0 );
    body.push_back( (unsigned char) copy.balance );
    body.push_back( 1 ); body.push_back( 0 ); body.push_back( 0 ); body.push_back( 0 );
    Send( state, Frame( header, body ) );
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::OnClientConnected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{
    COMCORE::CTCPServerSocket::TClientConnectedEventData* data = static_cast< COMCORE::CTCPServerSocket::TClientConnectedEventData* >( eventData );
    COMCORE::CTCPServerConnection* connection = data->GetData().connection;
    TEventCallback dataCallback( this, &CFakeRussound::OnDataReceived );
    SubscribeTo( connection, COMCORE::CTCPConnection::DataRecievedEvent, dataCallback );
    MT::CScopeMutex lock( m_lock );
    SConnection& state = m_connections[ connection ];
    state = SConnection();
    state.connection = connection;
    state.index = data->GetData().connectionIndex;
    ++m_accepted;
}

void
CFakeRussound::OnClientDisconnected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{
    COMCORE::CTCPServerSocket::TClientDisconnectedEventData* data = static_cast< COMCORE::CTCPServerSocket::TClientDisconnectedEventData* >( eventData );
    MT::CScopeMutex lock( m_lock );
    m_connections.erase( data->GetData().connectionInfo.connection );
}

void
CFakeRussound::OnDataReceived( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{
    std::map< void*, SConnection >::iterator i = m_connections.find( notifier );
    if ( i == m_connections.end() )
        return;
    COMCORE::CTCPConnection::TDataRecievedEventData* data = static_cast< COMCORE::CTCPConnection::TDataRecievedEventData* >( eventData );
    const unsigned char* bytes = data->GetData().AsConstTypePtr< unsigned char >();
    (*i).second.received.insert( (*i).second.received.end(), bytes, bytes + data->GetData().GetDataSize() );
    Extract( (*i).second );
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::Extract( SConnection& state )
{
    TBytes& in = state.received;
    for ( ;; )
    {
        size_t start = 0;
        while ( start < in.size() && 0xF0 != in[ start ] )
            ++start;
        in.erase( in.begin(), in.begin() + start );
        if ( in.empty() )
            return;
        size_t end = 1;
        while ( end < in.size() && 0xF7 != in[ end ] && 0xF0 != in[ end ] )
            ++end;
        if ( end >= in.size() )
            return;                                         // not complete yet
        if ( 0xF0 == in[ end ] )
        {
            MT::CScopeMutex lock( m_lock );
            ++m_bad;
            in.erase( in.begin(), in.begin() + end );       // cut short by the next message
            continue;
        }
        TBytes raw( in.begin(), in.begin() + end );          // F0 ... checksum
        in.erase( in.begin(), in.begin() + end + 1 );
        TBytes withoutSum( raw.begin(), raw.end() - 1 );
        bool good = raw.size() >= 10 && Checksum( withoutSum ) == raw.back();
        TBytes message;
        for ( size_t i=1; good && i+1<raw.size(); ++i )
        {
            if ( 0xF1 == raw[ i ] )
            {
                if ( i + 2 >= raw.size() )
                    good = false;
                else
                    message.push_back( (unsigned char) ( 0xFF - raw[ ++i ] ) );
            }
            else
                message.push_back( raw[ i ] );
        }
        if ( !good )
        {
            MT::CScopeMutex lock( m_lock );
            ++m_bad;
            continue;
        }
        HandleMessage( state, message );
    }
}

/*-------------------------------------------------------------------------*/

void
CFakeRussound::HandleMessage( SConnection& state, const TBytes& message )
{
    // message: target controller, zone, keypad, source controller, zone, keypad, type, body
    if ( message.size() < 8 )
        return;
    unsigned controller = message[ 0 ];
    unsigned sourceZone = message[ 4 ];
    unsigned type = message[ 6 ];
    const unsigned char* body = &message[ 7 ];
    size_t size = message.size() - 7;
    if ( controller >= 6 )
        return;

    if ( 1 == type )
    {
        // request data: path length 4: 02 00 zone 07
        if ( size >= 5 && 4 == body[ 0 ] && 2 == body[ 1 ] && 0 == body[ 2 ] && 7 == body[ 4 ] )
        {
            unsigned zone = body[ 3 ];
            bool answer = false;
            {
                MT::CScopeMutex lock( m_lock );
                if ( m_silent )
                    return;
                ++m_requests;
                answer = zone < m_zonesAnswering;
            }
            if ( answer )
                ReplyZoneInfo( &state, controller, zone );
        }
        return;
    }
    if ( 5 == type && size >= 11 && 2 == body[ 0 ] && 0 == body[ 3 ] )
    {
        // event: path 2, path.., source path 0, event id (16), timestamp (16), data (16), priority
        unsigned eventId = body[ 4 ] | ( body[ 5 ] << 8 );
        unsigned timestamp = body[ 6 ] | ( body[ 7 ] << 8 );
        unsigned eventData = body[ 8 ] | ( body[ 9 ] << 8 );
        unsigned zone = 0;
        bool apply = false;
        bool report = false;
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_silent )
                return;
            ++m_events;
            apply = m_applyCommands;
            report = m_reportChanges;
            zone = 0xC1 == eventId ? sourceZone : eventData;
            if ( zone >= 8 || zone >= m_zonesAnswering )
                return;
            if ( apply )
            {
                SZone& z = m_zones[ controller ][ zone ];
                if ( 0xDC == eventId )
                    z.power = 0 != timestamp;
                else
                if ( 0xDE == eventId && timestamp <= 50 )
                    z.volume = timestamp;
                else
                if ( 0xC1 == eventId )
                    z.source = eventData;
                else
                    return;
                if ( report )
                    m_reports.push_back( std::make_pair( controller, zone ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/
