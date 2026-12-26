/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <queue>

#ifndef GUCEFCOMCORE_MACROS_H
#include "gucefCOMCORE_macros.h"       /* build defines */
#define GUCEFCOMCORE_MACROS_H
#endif /* GUCEFCOMCORE_MACROS_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#include "CSocket.h"                    /* socket base class */
#include "CTCPServerConnection.h"       /* utils class for 1 client connection */

#ifndef GUCEF_COMCORE_CTLSSERVERSETTINGS_H
#include "gucefCOMCORE_CTlsServerSettings.h"
#define GUCEF_COMCORE_CTLSSERVERSETTINGS_H
#endif /* GUCEF_COMCORE_CTLSSERVERSETTINGS_H ? */

#ifndef GUCEF_COMCORE_ITLSPROVIDER_H
#include "gucefCOMCORE_ITlsProvider.h"
#define GUCEF_COMCORE_ITLSPROVIDER_H
#endif /* GUCEF_COMCORE_ITLSPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Forward declarations of types used
 */
struct STCPServerSockData;
class CTCPServerIdleTimerTestAccess;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Server socket class for TCP
 *
 *  Threads: the thread that pulses the pulse generator of the socket accepts the clients, updates the connections and
 *  raises the events; it uses the lists of connections and the listening descriptor without the lock of the socket.
 *  So ListenOnPort(), Listen(), Close(), SetPort(), SetBindAddress() and SetMaxConnections() are called on that thread
 *  (also from within an event of the socket), or while nothing pulses it: before its pulses start, after they stopped,
 *  or under a lock that its pulses take (a DRN node pulses its pulse generator under the node lock). Close() is not
 *  called from within an event of one of its connections: a connection raises its events under its own lock, and the
 *  lock of the socket comes before the lock of a connection. A connection may be closed on any thread, and
 *  SendToAllClients(), SendToConnection() and CloseClientConnection() may be called on any thread.
 *
 *  Close() closes and tells the connections that are open, the active ones and those accepted since the last pulse;
 *  a connection whose close was told already, or is being told by another thread, is not told again. A connection
 *  object goes to a later client only once its close was told (DisconnectedEvent, then ClientDisconnectedEvent), also
 *  after a Close() and a new listen. Close() does not delete the connection objects: it returns them to the inactive
 *  ones, for reuse by later clients, and the destructor of the server socket deletes them.
 *
 *  TLS (SetTlsSettings()): every connection is protected by TLS and the users of the socket see plaintext only, the
 *  events and Send() of the connections are the same as without. ClientConnectedEvent comes when the client
 *  connected, before the handshake: what is sent before the handshake completed is sent once it did. A client that
 *  fails the handshake, or does not complete it in the handshake timeout of the settings, is disconnected without
 *  any data having been delivered (DisconnectedEvent, ClientDisconnectedEvent).
 */
class GUCEF_COMCORE_EXPORT_CPP CTCPServerSocket : public CSocket
{
    public:

    struct SConnectionInfo
    {
        CHostAddress hostAddress;
        CTCPServerConnection* connection;
        UInt32 connectionIndex;
    };
    typedef struct SConnectionInfo TConnectionInfo;

    struct SDisconnectInfo
    {
        TConnectionInfo connectionInfo;
        bool closedByClient;
    };
    typedef struct SDisconnectInfo TDisconnectInfo;
    
    public:
    
    static const CORE::CEvent ClientConnectedEvent;
    static const CORE::CEvent ClientDisconnectedEvent;
    static const CORE::CEvent ClientErrorEvent;        
    static const CORE::CEvent ServerSocketOpenedEvent;
    static const CORE::CEvent ServerSocketClosedEvent;
    static const CORE::CEvent ServerSocketErrorEvent;
    static const CORE::CEvent ServerSocketClientErrorEvent;
    static const CORE::CEvent ServerSocketMaxConnectionsChangedEvent;

    /** The most connections taken in one pulse: all that wait, up to this bound */
    static const UInt32 MaxAcceptsPerCycle = 64;
        
    typedef CORE::TCloneableInt32   TServerSocketErrorEventData;
    typedef CORE::TCloneableInt32   TServerSocketClientErrorEventData;    
    typedef CORE::CTCloneableObj< TConnectionInfo > TClientConnectedEventData;
    typedef CORE::CTCloneableObj< TDisconnectInfo > TClientDisconnectedEventData;
    typedef CORE::TLinkedCloneableBuffer TClientDataRecievedEventData;
    typedef CORE::TCloneableInt32   TServerSocketMaxConnectionsChangedEventData;

    static void RegisterEvents( void );
    
    public:
    
    
    CTCPServerSocket( const CORE::PulseGeneratorPtr& pulseGenerator ,
                      bool blocking                                 ,
                      UInt32 maxConnections = 100UL                 );    
    
    CTCPServerSocket( bool blocking                 ,
                      UInt32 maxConnections = 100UL );

    /*
     *  Obtain pointer to connection data by means of connection index
     */
    CTCPServerConnection* GetConnection( UInt32 index );
    
    /*
     *  Obtain pointer to connection data by means of the socket Id
     */
    CTCPServerConnection* GetConnectionBySocketId( UInt32 socketId );

    UInt32 GetActiveCount( void ) const;

    /*
     *      Methods that activate or de-activate the socket
     */
    bool ListenOnPort( UInt16 port );   /* listen on default NIC with port given */

    bool Listen( void );   /* listen on default NIC with the currently configured port */
    
    void Close( void ); /* stop listening for clients, close server socket */

    bool CloseClientConnection( UInt32 connectionIndex );
    
    /**
     *  Listens on the given local address. For an IPv6 address the socket takes clients through IPv6 only, so that
     *  another socket can have the same port for IPv4.
     */
    bool ListenOnAddress( const CIPAddress& localAddress );

    bool SetPort( UInt16 port );
    
    UInt16 GetPort( void ) const;

    /**
     *  The port the server is listening on, 0 when it is not. Differs from GetPort() for a server that was
     *  told to listen on port 0, where the system picks a free port
     */
    UInt16 GetBoundPort( void ) const;

    /**
     *  The address to listen on as text, for example "127.0.0.1" or "::1" to accept loopback clients only.
     *  Empty (the default) and "0.0.0.0" listen on every NIC for IPv4, "::" on every NIC for IPv6.
     *  Takes effect at the next Listen(), a socket that is active listens again on the new address.
     *  Text that is not a dotted IPv4 address or an IPv6 address is refused (false) and makes Listen() fail, so that a mistyped
     *  address never ends up listening wider than was asked for.
     */
    bool SetBindAddress( const CORE::CString& bindAddress );

    /**
     *  Same for an address of either family, its port is not used. An address that is not valid stands for every
     *  local IPv4 address.
     */
    bool SetBindAddress( const CIPAddress& bindAddress );

    CORE::CString GetBindAddress( void ) const;

    /** The local address and port that is listened on. Not valid while the socket does not listen */
    CIPAddress GetBoundAddress( void ) const;
    
    bool IsActive( void ) const;
    
    /**
     *      Returns whether the socket is blocking or non-blocking
     */
    bool IsBlocking( void ) const;
    
    void SetMaxConnections( UInt32 maxConnections, bool dropConnections );
    
    UInt32 GetMaxConnections( void ) const;

    virtual UInt32 GetBytesReceived( bool resetCounter ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetBytesTransmitted( bool resetCounter ) GUCEF_VIRTUAL_OVERRIDE;
    
    void GetListenAddress( CHostAddress& listenAddress ) const;          

    void SetAutoReOpenOnError( bool autoReOpen );

    bool GetAutoReOpenOnError( void ) const;

    /**
     *  sets the max number of updates to perform on the socket for a given update cycle
     *  This setting applies to running a socket in non-blocking event driven mode.
     *  If you have a very busy socket you don't want the socket to get 'stuck' reading from the socket for example
     *  due to the fact that data is coming in so fast that by the time you finished reading from the socket more 
     *  data is waiting on the socket. In such cases you should use this setting to avoid this scenario.
     *
     *  @param maxUpdates number of updates to perform per update cycle
     */
    void SetMaxUpdatesPerCycle( UInt32 maxUpdates );

    UInt32 GetMaxUpdatesPerCycle( void ) const;

    /**
     *      Send data to ALL client connections
     */
    virtual bool SendToAllClients( const void* dataSource , 
                                   const UInt32 dataSize  );

    /**
     *  Send data to the specific client connection if possible
     */
    bool SendToConnection( UInt32 connectionIndex                             ,
                           const void* dataSource                             , 
                           const UInt32 dataSize                              ,
                           const CIPv4Address* remoteClientIPCheck = GUCEF_NULL );

    /**
     *  Same, for a client that is known by an address of either family
     */
    bool SendToConnection( UInt32 connectionIndex                ,
                           const void* dataSource                ,
                           const UInt32 dataSize                 ,
                           const CIPAddress& remoteClientIPCheck );

    void SetDisconnectClientConnectionIfIdle( bool disconnectIfIdle );

    bool GetDisconnectClientConnectionIfIdle( void ) const;

    void SetClientConnectionMaxIdleDurationInMs( UInt32 maxIdleTimeInMs );

    UInt32 GeClientConnectiontMaxIdleDurationInMs( void ) const;    

    /**
     *  Whether the pulse generator is asked for an immediate pulse as soon as the listening socket or one of its
     *  connections becomes ready (a connection waiting to be accepted, data, writable while data is queued), see
     *  CSocketReadinessWaiter. Without it the sockets are serviced at their periodic pulses only. Takes effect at the
     *  next listen. Default false. Only for a pulse generator driven by a task delegator (a dedicated task's).
     */
    void SetUseReadinessWake( bool useReadinessWake );

    bool GetUseReadinessWake( void ) const;

    /**
     *  Protects the connections of clients with TLS, with the certificate and key of the settings. Takes effect at
     *  the next listen, called like SetBindAddress(). Settings without a certificate (CTlsServerSettings::IsEnabled()
     *  false) turn TLS off.
     *  @return false when TLS is asked for and cannot be used: no TLS provider with a server side is available, or the
     *          certificate or key cannot be used. Listening then fails too, rather than serving without TLS
     */
    bool SetTlsSettings( const CTlsServerSettings& settings );
    const CTlsServerSettings& GetTlsSettings( void ) const;

    /** Whether the connections are protected by TLS: the settings ask for it and the certificate and key can be used */
    bool IsTlsEnabled( void ) const;
    
    virtual ~CTCPServerSocket(); 
    
    protected:
    
    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE;      
    
    private:
    friend class CTCPServerConnection;
    friend class CTCPServerIdleTimerTestAccess;

    void OnClientConnectionClosed( CTCPServerConnection* connection ,
                                   const UInt32 connectionid        ,
                                   bool closedbyclient              ,
                                   bool updateActiveLists           );

    private:
    
    typedef CORE::CTEventHandlerFunctor< CTCPServerSocket > TEventCallback;
    
    void OnPulse( CORE::CNotifier* notifier           ,
                  const CORE::CEvent& eventid         ,
                  CORE::CICloneable* eventdata = GUCEF_NULL );
    
    /**
     *	default constructor cannot be used, we need to know 
     *      whether this socket is blocking.
     */
    CTCPServerSocket( void );     
    
    void AcceptClients( void );

    /** Accepts one waiting connection. @return true when one was accepted */
    bool AcceptClient( void );     

    /** A bind address that was set, restarts the listening when that is going on */
    bool ApplyBindAddress( const CORE::CString& bindAddress ,
                           const CIPAddress& address        ,
                           bool isValid                     );

    /** Closes the descriptor of a listen that failed before the socket was active */
    void CloseFailedDescriptor( void );

    /** The listening socket is of no use anymore: closed, connections stay, listening again with auto reopen */
    void OnListenSocketLost( void );

    /** Finds the TLS provider and checks that the certificate and key of the settings can be used */
    bool PrepareTls( void );
    
    private :
    
    typedef GUCEF::vector< CTCPServerConnection*, gucef_allocator< CTCPServerConnection* > > TConnectionVector;
    typedef GUCEF::set< CTCPServerConnection*, std::less< CTCPServerConnection* >, gucef_allocator< CTCPServerConnection* > > TConnectionSet;
    typedef std::queue< CTCPServerConnection* > TConnectionQueue;
    
    struct STCPServerSockData* _data;
    bool _active; 
    bool _blocking;                        
    TConnectionVector _connections;            /**< array of all pre-allocated connection objects */
    TConnectionSet m_activeConnections;        /**< set of all currently active connections */
    TConnectionQueue m_almostInactiveConnections;
    TConnectionQueue m_almostActiveConnections;
    TConnectionSet m_inactiveConnections;      /**< set of all currently inactive connection objects ready for reuse */
    UInt16 m_port;
    UInt16 m_boundPort;                        /**< the port that was bound, differs from m_port for port 0 */
    CORE::CString m_bindAddress;               /**< address to listen on in text form, empty for every NIC */
    CIPAddress m_bindIPAddress;                /**< the same address without a port */
    bool m_bindAddressValid;
    MT::CMutex _datalock;
    UInt32 _timeout;         
    CORE::PulseGeneratorPtr m_pulseGenerator;
    UInt32 m_maxUpdatesPerCycle;               /**< setting aimed at preventing a busy socket from hogging all the processing */
    bool m_autoReopenOnError;                  /**< flag for feature to auto re-open the listen socket after a socket error occurred */
    bool m_lastListenFailed;
    bool m_isListenSocketLost;                 /**< found while accepting, acted on at the end of the pulse */
    UInt64 m_lastListenAttempt;                /**< precision timer ticks, of the last one of the pulses */
    bool m_disconnectClientsIfIdle;
    UInt32 m_maxClientConnectionIdleTime;
    bool m_releaseIdleTimers;                       /**< a close left connections which the next pulse takes off the pulse generator */
    bool m_useReadinessWake;
    CSocketReadinessWaiterPtr m_readinessWaiter;
    CSocketReadinessWaiter::TRegistrationId m_readinessId;  /**< of the listening socket */
    CTlsServerSettings m_tlsSettings;
    TITlsProviderPtr m_tlsProvider;            /**< set when the settings ask for TLS and it can be used */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* CTCPSERVERSOCKET_H */

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 12-03-2005 :
        - Continuation of conversion to direct winsock instead of sdl_net
- 13-01-2004 :
        - Fixed a potential deadlock between the server socket and a connection
          object which could happen on rare occasions.
        - Now uses the CDynamicArray class instead of managing it's own heap.  
- 05-01-2004 :
        - Modified server code so that each client connection can now have
          it's own threading method as designed. This means that several
          handler member functions where moved to the CTCPServerConnection
          class.
        - The server socket will now close if an error occurred.
        - Added member functions to control the threading of client connections
              - ClientCon_Threading_Method()   get+set
              - ClientCon_Default_Threading()  get+set
- 12-11-2003 :
        - Modified the class so that you no longer set a max number of client
          connections but instead the heap gets automatically resized. There is
          a define in the .cpp which define the resize amount. This change will
          make the sockets easier to use.
        - CTCPServerConnection objects are now created when there is a connection
          and not on init of the server socket.
- 30-10-2003 :
        - Changed constructor to use the new self registering system with the com
          manager.
- 23-09-2003 :
        - renamed Set_Max_Connections() to Max_Connections()
- 11-08-2003 :
        - Added mutex locks to Active_Connections().
- 05-08-2003 :
        - Added this section.
        - Changed SDL_Event_Handler into Handle_SDL_Event because of the new
          threading implementation and moved it to protected.
        - Added const keyword here and there.

-----------------------------------------------------------------------------*/


