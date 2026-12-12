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

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#include "CTCPServerSocket.h"
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H
#endif /* GUCEF_COMCORE_CTCPSERVERSOCKET_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#include "CTCPServerConnection.h"
#define GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#endif /* GUCEF_COMCORE_CTCPSERVERCONNECTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Russound controller on 127.0.0.1 that speaks RNET over TCP as a serial-to-TCP bridge passes it on: it answers
 *  the request for the info of a zone, takes the power, volume and source events and tells a change made "at a
 *  keypad" unasked. It frames, escapes and checksums with code of its own, written from the RNET document, so it
 *  does not share its mistakes with the code under test. It has up to 6 controllers of 8 zones; the zones that
 *  "exist" are the first N of each (default 6), the rest do not answer.
 *
 *  A zone starts off, on source 1, volume 20 (of 50), bass, treble and balance flat.
 */
class CFakeRussound : public GUCEF::CORE::CObserver
{
    public:

    typedef std::vector< unsigned char > TBytes;

    CFakeRussound( void );

    virtual ~CFakeRussound();

    /** Listens on 127.0.0.1 and a free port, and runs a thread; false when it cannot */
    bool Start( void );

    void Stop( void );

    GUCEF::UInt16 GetPort( void ) const;

    /** Stops listening and closes the connections */
    void CloseListener( void );

    /** Listens again on the port it had */
    void OpenListener( void );

    /** Closes the connections, keeps listening */
    void DropConnections( void );

    bool IsListening( void ) const;

    GUCEF::UInt32 GetAcceptedConnections( void ) const;

    GUCEF::UInt32 GetOpenConnections( void ) const;

    /** The number of zones per controller that exist and answer */
    void SetZonesAnswering( GUCEF::UInt32 zones );

    /** Ignores every request and event: a bridge with a dead controller behind it */
    void SetSilent( bool silent );

    /** false: events are received and counted but change nothing */
    void SetApplyCommands( bool apply );

    /** true (default): a change made by an event is also reported unasked, as a keypad change is */
    void SetReportChanges( bool report );

    /** Sets a zone without telling anyone */
    void SetZone( unsigned controller, unsigned zone, bool power, unsigned source, unsigned volume );

    /** Sets a zone and reports it unasked, as a change at a keypad */
    void KeypadChange( unsigned controller, unsigned zone, bool power, unsigned source, unsigned volume );

    void KeypadSetTone( unsigned controller, unsigned zone, unsigned bass, unsigned treble, unsigned balance );

    /** Sends these bytes unasked on every connection */
    void SendRaw( const TBytes& bytes );

    bool GetPower( unsigned controller, unsigned zone ) const;
    unsigned GetSource( unsigned controller, unsigned zone ) const;
    unsigned GetVolume( unsigned controller, unsigned zone ) const;

    GUCEF::UInt32 GetEventCount( void ) const;
    GUCEF::UInt32 GetRequestCount( void ) const;

    /** Messages that did not pass its own checks: checksum, framing, escapes */
    GUCEF::UInt32 GetBadMessageCount( void ) const;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::CORE::CTEventHandlerFunctor< CFakeRussound > TEventCallback;

    CFakeRussound( const CFakeRussound& src );                  /**< not implemented */
    CFakeRussound& operator=( const CFakeRussound& src );       /**< not implemented */

    void OnClientConnected( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );
    void OnClientDisconnected( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );
    void OnDataReceived( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );

    class CThread : public GUCEF::MT::CActiveObject
    {
        public:
        explicit CThread( CFakeRussound& owner );
        virtual const GUCEF::MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;
        protected:
        virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
        private:
        CFakeRussound& m_owner;
    };
    friend class CThread;

    struct SConnection
    {
        GUCEF::COMCORE::CTCPServerConnection* connection;
        GUCEF::UInt32 index;
        TBytes received;
        SConnection( void ) : connection( GUCEF_NULL ), index( 0 ), received() {}
    };

    struct SZone
    {
        bool power;
        unsigned source;
        unsigned volume;
        unsigned bass;
        unsigned treble;
        unsigned balance;
        bool loudness;
        SZone( void ) : power( false ), source( 0 ), volume( 20 ), bass( 10 ), treble( 10 ), balance( 10 ), loudness( false ) {}
    };

    enum EAction { ACTION_NONE = 0, ACTION_DROP, ACTION_CLOSE_LISTENER, ACTION_OPEN_LISTENER };

    void Pulse( void );
    void Extract( SConnection& state );
    void HandleMessage( SConnection& state, const TBytes& message );
    void ReplyZoneInfo( SConnection* state, unsigned controller, unsigned zone );
    void Send( SConnection* state, const TBytes& bytes );

    static unsigned char Checksum( const TBytes& bytes );
    static TBytes Frame( const TBytes& header, const TBytes& body );

    private:

    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::COMCORE::CTCPServerSocket m_socket;
    CThread m_thread;
    bool m_running;
    mutable GUCEF::MT::CMutex m_lock;
    std::map< void*, SConnection > m_connections;
    SZone m_zones[ 6 ][ 8 ];
    GUCEF::UInt32 m_zonesAnswering;
    bool m_silent;
    bool m_applyCommands;
    bool m_reportChanges;
    GUCEF::UInt16 m_port;
    bool m_listening;
    EAction m_action;
    std::vector< TBytes > m_outgoing;
    std::vector< std::pair< unsigned, unsigned > > m_reports;
    GUCEF::UInt32 m_accepted;
    GUCEF::UInt32 m_events;
    GUCEF::UInt32 m_requests;
    GUCEF::UInt32 m_bad;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H ? */
