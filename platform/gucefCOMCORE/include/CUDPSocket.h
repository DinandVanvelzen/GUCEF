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

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#define GUCEF_COMCORE_CUDPSOCKET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"       /* gucefMT mutex class */
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"            /* gucefCORE platform string implementation */
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_COMCORE_CSOCKET_H
#include "CSocket.h"      /* base class for all TCP and UDP related socket classes */
#define GUCEF_COMCORE_CSOCKET_H
#endif /* GUCEF_COMCORE_CSOCKET_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#ifndef GUCEF_COMCORE_CSOCKETREADINESSWAITER_H
#include "gucefCOMCORE_CSocketReadinessWaiter.h"
#define GUCEF_COMCORE_CSOCKETREADINESSWAITER_H
#endif /* GUCEF_COMCORE_CSOCKETREADINESSWAITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

union USocketAddress;      /* see socketutils.h */
class CUdpDatagram;        /* see gucefCOMCORE_CUdpDatagram.h */
class CUdpIPv4Datagram;    /* see gucefCOMCORE_CUdpIPv4Datagram.h */

/*-------------------------------------------------------------------------*/

/**
 *      UDP Socket class that wraps the O/S UDP socket functionality.
 *      This class can act as a blocking or non-blocking UDP socket.
 *      In both cases a UDPPacketRecievedEvent will be sent when a packet
 *      is received.
 *
 *      Opened with a port or a CIPv4Address the socket handles IPv4. Opened with a CIPAddress it handles the family of
 *      that address: a socket handles one of the two. The members for IPv4 multicast
 *      need a socket for IPv4.
 *
 *      Threads: Open() and Close() may be called on another thread than the one whose pulses drive the socket. Their
 *      events are raised on the calling thread and are not locked against the events the pulses raise. A Close() wins
 *      against the pulses opening the socket again after an error. Nothing else is
 *      promised to work from two threads at once. In particular the object is not to be destroyed while another thread
 *      is inside it: end the pulses first, or destroy it on the thread that pulses it.
 */
class GUCEF_COMCORE_EXPORT_CPP CUDPSocket : public CSocket
{
    public:

    static const CORE::CEvent UDPSocketErrorEvent;
    static const CORE::CEvent UDPSocketClosingEvent;
    static const CORE::CEvent UDPSocketClosedEvent;
    static const CORE::CEvent UDPSocketOpenedEvent;
    static const CORE::CEvent UDPPacketsRecievedEvent;

    static void RegisterEvents( void );

    struct SPacketEntry
    {
        CIPv4Address sourceAddress;                      /**< the source address of the data, CIPv4Address::None with the port when it came through IPv6 */
        CORE::TConstLinkedCloneableBuffer dataBuffer;  /**< the received packet data */
        CIPAddress sourceIPAddress;                    /**< the source address of the data, whichever family it is of */
    };
    typedef struct SPacketEntry TPacketEntry;
    typedef GUCEF::vector< TPacketEntry > TPacketEntryVector;

    struct SUdpPacketsRecievedEventData
    {
        TPacketEntryVector packets;               /**< Collection of all packets read from the socket in the latest batch, up to 'packetsReceived' */
        UInt32 packetsReceived;                   /**< The number of packets that have been received and can be obtained from 'packets' */
    };
    typedef struct SUdpPacketsRecievedEventData TUdpPacketsRecievedEventData;

    typedef CORE::CTCloneableObj< TUdpPacketsRecievedEventData > UDPPacketsRecievedEventData;
    typedef CORE::TCloneableInt32  TSocketErrorEventData;

    /** Why SendPackets() stopped */
    enum ESendStatus
    {
        SendStatusOk               = 0,     /**< every datagram was accepted */
        SendStatusBufferFull       = 1,     /**< the system takes no more for now, the rest can be sent later. Not an error */
        SendStatusDatagramTooLarge = 2,     /**< the first datagram which was not accepted is larger than the path allows */
        SendStatusFailed           = 3      /**< the first datagram which was not accepted cannot be sent, UDPSocketErrorEvent was sent */
    };
    typedef enum ESendStatus TSendStatus;

    public:

    /**
     *      Creates a UDP socket object initialized to be either blocking
     *      or non-blocking. Choosing either type is a design decision.
     *
     *      @param blocking whether to construct the socket as a blocking socket
     */
    CUDPSocket( const CORE::PulseGeneratorPtr& pulseGenerator ,
                bool blocking                                 );

    /**
     *      Creates a UDP socket object initialized to be either blocking
     *      or non-blocking. Choosing either type is a design decision.
     *
     *      @param blocking whether to construct the socket as a blocking socket
     */
    CUDPSocket( bool blocking );

    /**
     *      Cleans up the allocated data and closes the socket
     */
    virtual ~CUDPSocket();

    /**
     *      Returns wheter the socket is currently active
     *
     *      @return activity status of the socket
     */
    bool IsActive( void ) const;

    /**
     *      Attempts to open the UDP socket for use.
     *      The port used is left up to the operating system.
     *      This will typically be used for clients in a client-server
     *      architecture.
     */
    bool Open( void );

    /**
     *      Attempts to open the UDP socket for use on the given port.
     *      This will typically be used for a server in a client-server
     *      architecture or for an peer-to-peer architecture.
     *      Any local address can be used.
     *
     *      @param port port used for sending and/or receiving data
     */
    bool Open( UInt16 port );

    /**
     *      Attempts to open the UDP socket for use on the given local
     *      address and port. Basically the same as Open( UInt16 port )
     *      but here you binding to a specific local address mandatory.
     *
     *      @param localaddr local address to be used for this socket: a name, or an address of either family
     *      @param port port used for sending and/or receiving data
     */
    bool Open( const CORE::CString& localaddr ,
               UInt16 port                    );

    /**
     *      Attempts to open the UDP socket for use on the given local
     *      address and port. Basically the same as Open( UInt16 port )
     *      but here you binding to a specific local address mandatory.
     *
     *      @param localaddr local address and port to be used for this socket
     */
    bool Open( const CIPv4Address& localaddr );

    /**
     *      Same for a local address of either family. For an IPv6 address the socket handles IPv6 only, so that
     *      another socket can have the same port for IPv4.
     *
     *      @param localaddr local address and port to be used for this socket
     */
    bool Open( const CIPAddress& localaddr );

    /**
     *      The local address and port the socket was opened with, the port being the one the system picked if it was
     *      asked to. A socket for both families has the address ::
     */
    CIPAddress GetLocalAddress( void ) const;

    /**
     *  Attempts to set the default interface to be used for multicast   
     *
     *  @param multicastInterface The local interface to use by default
     */
    bool SetDefaultMulticastInterface( const CIPv4Address& multicastInterface );

    /**
     *  Attempts to join the given multicast group using exclusive mode
     *  This will accept multicast data from any source.
     *  To prevent receiving data from specific sources use Block/Unblock   
     *
     *  @param multicastGroup The multicast group to join
     *  @param alwaysJoinOnAllNetworkInterfaces whether to auto join on all available network interfaces
     *  @param treatHostInterfaceOfAnyAsJoinOnAll whether to join on all available network interfaces if the host bind interface is set to ANY
     */
    bool Join( const CIPv4Address& multicastGroup                ,
               bool alwaysJoinOnAllNetworkInterfaces = false   ,
               bool treatHostInterfaceOfAnyAsJoinOnAll = false );

    /**
     *  Attempts to join the given multicast group using exclusive mode
     *  This will accept multicast data from any source.
     *  To prevent receiving data from specific sources use Block/Unblock   
     *
     *  @param multicastGroup The multicast group to join
     *  @param networkInterfaceToJoinOn which network interface to use for the join request
     */
    bool JoinOnInterface( const CIPv4Address& multicastGroup           ,
                          const CIPv4Address& networkInterfaceToJoinOn );

    /**
     *  Attempts to join the given multicast group using inclusive mode
     *  This will accept multicast data from the source specified.
     *  To add additional allowed source addresses simply invoke this repeatedly per allowed source    
     *
     *  @param multicastGroup The multicast group to join
     *  @param srcAddr The allowed source address of multicast data
     */
    bool Join( const CIPv4Address& multicastGroup ,
               const CIPv4Address& srcAddr        );

    /**
     *  Attempts to join the leave multicast group using exclusive mode
     *  This will stop accepting multicast data from any source. 
     *
     *  @param multicastGroup The multicast group to join
     */
    bool Leave( const CIPv4Address& multicastGroup );

    /**
     *  Attempts to leave the given multicast group using inclusive mode
     *  This will stop accepting multicast data from the source specified.
     *  To leave for additional allowed source addresses simply invoke this repeatedly per allowed source    
     *
     *  @param multicastGroup The multicast group to leave
     *  @param srcAddr The allowed source address of multicast data
     */
    bool Leave( const CIPv4Address& multicastGroup ,
                const CIPv4Address& srcAddr        );

    /**
     *  Attempts to block data from the given multicast group for a specific source using exclusive mode
     *  This will stop accepting multicast data from the source specified.
     *  To block additional allowed source addresses simply invoke this repeatedly per allowed source    
     *
     *  @param multicastGroup The multicast group to leave
     *  @param srcAddr The allowed source address of multicast data
     */
    bool Block( const CIPv4Address& multicastGroup ,
                const CIPv4Address& srcAddr        );

    /**
     *   Attempts to unblock data from the given multicast group for a specific source using exclusive mode
     *  This will (re)start accepting multicast data from the source specified.
     *  To unblock additional blocked source addresses simply invoke this repeatedly per blocked source    
     *
     *  @param multicastGroup The multicast group to leave
     *  @param srcAddr The allowed source address of multicast data
     */
    bool Unblock( const CIPv4Address& multicastGroup ,
                  const CIPv4Address& srcAddr        );

    /**
     *  Attempts to join the given IPv6 multicast group, for data from any source.
     *  The scope of the address selects the network interface, the system picks one if it is 0.
     *  A group with an IPv4 address is joined as with the variant for CIPv4Address.
     *
     *  @param multicastGroup The multicast group to join
     */
    bool Join( const CIPAddress& multicastGroup );

    /**
     *  Attempts to leave a multicast group which was joined with Join( const CIPAddress& )
     *
     *  @param multicastGroup The multicast group to leave, with the scope it was joined with
     */
    bool Leave( const CIPAddress& multicastGroup );

    UInt16 GetPort( void ) const;

    /**
     *      Closes the socket connection.
     */
    void Close( bool shutdownOnly = false );

    /**
     *      Attempts to send a UDP packet to the given destination.
     *      Note that the data you send must fit within the payload
     *      space of a UDP packet.
     *      Note that this method is inefficient for regular
     *      transmissions to the same destination, use the other version
     *      for such a purpose.
     *
     *      @param dnsname DNS name of IP string of the remote host.
     *      @param port remote port that the data is to be sent to.
     *      @param data pointer to the data you wish to send
     *      @param datasize size in bytes of the data block pointed to by data
     *      @return the actual number of bytes that where sent. -1 indicates an error.
     */
    Int32 SendPacketTo( const CORE::CString& dnsname ,
                        UInt16 port                  ,
                        const void* data             ,
                        UInt16 datasize              );

    /**
     *      Attempts to send a UDP packet to the given destination.
     *      Note that the data you send must fit within the payload
     *      space of a UDP packet.
     *
     *      @param dest Information about the packet destination.
     *      @param data pointer to the data you wish to send
     *      @param datasize size in bytes of the data block pointed to by data
     *      @return the actual number of bytes that where sent. -1 indicates an error.
     */
    Int32 SendPacketTo( const CIPv4Address& dest ,
                        const void* data       ,
                        UInt16 datasize        );

    /**
     *      Attempts to send a UDP packet to the given destination.
     *      Note that the data you send must fit within the payload
     *      space of a UDP packet.
     *
     *      @param dest Information about the packet destination.
     *      @param data pointer to the data you wish to send
     *      @param datasize size in bytes of the data block pointed to by data
     *      @return the actual number of bytes that where sent. -1 indicates an error.
     */
    Int32 SendPacketTo( const CIPv4Address& dest ,
                        const void* data       ,
                        UInt16 datasize        ) const;

    /**
     *      Same for a destination of either family. A socket that is not open is opened as it was before, with the same
     *      port; one that never was open is opened for the family of the destination, on a port the system picks.
     */
    Int32 SendPacketTo( const CIPAddress& dest ,
                        const void* data       ,
                        UInt16 datasize        );

    /**
     *      Same for a destination of either family. A socket for IPv4 cannot reach an IPv6 destination and the other
     *      way around: that is an error like every other failure to send.
     */
    Int32 SendPacketTo( const CIPAddress& dest ,
                        const void* data       ,
                        UInt16 datasize        ) const;

    /**
     *      Sends many datagrams, each with its own destination and size, with as few calls into the system as the
     *      platform allows. Where the system can cut up one large buffer (Linux, UDP segmentation offload) that is used
     *      for consecutive datagrams of one size to one destination, the last of which may be shorter. The datagrams
     *      arrive as they would if sent one by one. The data is not copied into buffers of this class and no memory is
     *      allocated.
     *
     *      Datagrams are accepted in the order of the array, up to the first one that cannot be: the rest of the array
     *      is left alone. A blocking socket waits for room instead of stopping.
     *      A socket that is not open is opened as SendPacketTo() does it, for the first destination.
     *
     *      @param datagrams array of datagramCount datagrams
     *      @param status why the call returned, SendStatusOk when all datagrams were accepted
     *      @return the number of datagrams accepted, counted from the start of the array
     */
    UInt32 SendPackets( const CUdpDatagram* datagrams ,
                        UInt32 datagramCount          ,
                        TSendStatus& status           );

    UInt32 SendPackets( const CUdpDatagram* datagrams ,
                        UInt32 datagramCount          ,
                        TSendStatus& status           ) const;

    /** SendPackets() for datagrams of IPv4 */
    UInt32 SendIPv4Packets( const CUdpIPv4Datagram* datagrams ,
                            UInt32 datagramCount              ,
                            TSendStatus& status               );

    UInt32 SendIPv4Packets( const CUdpIPv4Datagram* datagrams ,
                            UInt32 datagramCount              ,
                            TSendStatus& status               ) const;

    /**
     *      Whether the error code of a UDPSocketErrorEvent says that a datagram was larger than the path allows
     */
    static bool IsDatagramTooLargeError( Int32 socketErrorCode );

    /**
     *      Whether SendPackets() may use segmentation offload where the system has it, which it does by default
     */
    void SetUseSegmentationOffload( bool useSegmentationOffload );

    bool GetUseSegmentationOffload( void ) const;

    /**
     *      Whether this system has UDP segmentation offload for sending
     */
    static bool IsSegmentationOffloadSupported( void );

    /**
     *      Whether calls of the system which move many datagrams at once are used where the system has them (Linux),
     *      which they are by default. Without them every datagram takes a call of its own, as on other systems.
     */
    void SetUseBatchedSystemCalls( bool useBatchedSystemCalls );

    bool GetUseBatchedSystemCalls( void ) const;

    /**
     *      The number of datagrams which were sent with segmentation offload
     */
    UInt32 GetNrOfDatagramsSentSegmented( bool resetCounter );

    /**
     *      Whether datagrams are never fragmented, for IPv4 and IPv6 alike. Off by default. With it on a datagram that
     *      does not fit the outgoing network interface is refused, see IsDatagramTooLargeError(); one that does not fit
     *      a link further on is lost. What routers report about the path is not held against later datagrams, so that
     *      the application can search for the size itself.
     *
     *      Kept for when the socket is opened again.
     *
     *      @return false if this system cannot do what was asked on the open socket
     */
    bool SetDontFragment( bool dontFragment );

    bool GetDontFragment( void ) const;

    /**
     *      For blocking sockets this call will not return until data is
     *      received. For non-blocking sockets this call returns immediately
     *      if there is no data and returns an error value.
     *
     *      Received data is written into destbuf up to bufsize bytes.
     *      If the destination buffer is not large enough to hold the entire
     *      packet data then the remaining data will be lost !!!
     *
     *      If there are more packets queued after a successful read then
     *      a new UDPPacketRecievedEvent will be sent. This cycle repeats until
     *      there are no more packets in the queue.
     *
     *      @param src structure that will hold the information about the source of the data
     *      @param destbuf buffer the received data will be written to.
     *      @param bufsize size of the destination buffer in bytes.
     *      @return the number of bytes written to the given buffer, returns -1 on error.
     */
    Int32 Recieve( CIPv4Address& src ,
                   void* destbuf   ,
                   UInt16 bufsize  );

    /**
     *      Same with the source of the data as an address of either family
     */
    Int32 Recieve( CIPAddress& src ,
                   void* destbuf   ,
                   UInt16 bufsize  );

    /**
     *      Same as the other version of Recieve() except here
     *      you do not have to pass in a structure for source info.
     *      Only use this version if you don't care where the packet
     *      came from and you will use eventing to handle the payload
     *
     *      @param destbuf buffer the received data will be written to.
     *      @param bufsize size of the destination buffer in bytes.
     *      @return the number of bytes written to the given buffer, returns -1 on error.
     */
    Int32 Recieve( void* destbuf      ,
                   UInt16 bufsize     );


    /**
     *      Same as the other version of Recieve() except here
     *      you soley rely on the eventing mechanism
     *
     *      @return the number of bytes written to the given buffer, returns -1 on error.
     */
    Int32 Recieve( void );

    /**
     *      returns whether this socket is a blocking socket
     *
     *      @return whether this socket is a blocking socket
     */
    bool IsBlocking( void ) const;

    /**
     *  returns the size of the buffer used for a single received data packet
     *
     *  @return the size of the buffer for received data
     */
    UInt32 GetRecievedDataBufferSize( void ) const;

    /**
     *  sets the size of the buffer used for a single received data packet
     *  Typically you will want to set this to the exact size of your UDP packages
     *  That way you don't have to perform any additional mergers/parsing operations
     *
     *  @param newBufferSize size of the buffer for received data
     */
    bool SetRecievedDataBufferSize( const UInt32 newBufferSize );

    /**
     *  Sets the number of receive buffers utilized when reciving packages
     *  This allows for potentially more efficient batch operations
     *  If this is set to say 100 then the number of packages once can expect to receive from
     *  a UDPPacketsRecievedEvent is between 1 and 100.
     *  This reduces eventing overhead allowing for batch processing. Also on some operating systems
     *  different mechanisms could be leveraged to achieve higher throughput.
     *
     *  The historical equivelant setting is a value of 1.
     *
     *  Note that this setting together with SetRecievedDataBufferSize() determines the actual amount of memory required.
     *  If you have 100 receive buffers and a buffer size of 9216 that means the total receive buffer size will be
     *      100 * 9216 = 921600 bytes.
     *
     *  @param nrOfReceiveBuffers number of receive buffers to allocate memory for
     */
    bool SetNrOfReceiveBuffers( const UInt32 nrOfReceiveBuffers );

    /**
     *  Same as SetNrOfReceiveBuffers() which takes only nrOfReceiveBuffers except it also allows
     *  you to change the buffer size per receive buffer at the same time.
     */
    bool SetNrOfReceiveBuffers( const UInt32 nrOfReceiveBuffers, const UInt32 newBufferSize );

    UInt32 GetNrOfReceiveBuffers( void ) const;

    UInt32 GetNrOfDataReceivedEvents( bool resetCounter );

    UInt32 GetNrOfDataSentEvents( bool resetCounter );

    virtual UInt32 GetBytesReceived( bool resetCounter );

    virtual UInt32 GetBytesTransmitted( bool resetCounter );

    bool IsIncomingDataQueued( void );

    void SetAutoReOpenOnError( bool autoReOpen );

    bool GetAutoReOpenOnError( void ) const;

    /**
     *  Whether the socket's pulse generator is asked for an immediate pulse as soon as a datagram arrives, see
     *  CSocketReadinessWaiter. Without it the socket is serviced at its periodic pulses only. Takes effect at the
     *  next open. Default false. Only for a pulse generator driven by a task delegator (a dedicated task's).
     */
    void SetUseReadinessWake( bool useReadinessWake );

    bool GetUseReadinessWake( void ) const;

    void SetAllowMulticastLoopback( bool allowLoopback );

    bool GetAllowMulticastLoopback( void ) const;

    void SetMulticastTTL( Int32 ttl );

    Int32 GetMulticastTTL( void ) const;

    void SetAllowBroadcast( bool allowBroadcast );

    bool GetAllowBroadcast( void ) const;

    /**
     *  Asks the system for a receive buffer of the given size for this socket. Kept for when the socket is opened again.
     *  The system may give less (on Linux at most net.core.rmem_max without the right to exceed it), which is logged
     *  when it is much less. GetOsLevelSocketReceiveBufferSize() tells what was given.
     *
     *  @return false if the socket is open and got less than asked for
     */
    bool SetOsLevelSocketReceiveBufferSize( UInt32 osLevelSocketReceiveBufferSize );

    /**
     *  The size of the receive buffer of the open socket in the same terms as it is asked for (Linux reserves twice as
     *  much for its own bookkeeping). The size that will be asked for while the socket is not open.
     */
    UInt32 GetOsLevelSocketReceiveBufferSize( void ) const;

    /** As SetOsLevelSocketReceiveBufferSize() for the send buffer. 0, the default, leaves the size of the system */
    bool SetOsLevelSocketSendBufferSize( UInt32 osLevelSocketSendBufferSize );

    /** As GetOsLevelSocketReceiveBufferSize() for the send buffer */
    UInt32 GetOsLevelSocketSendBufferSize( void ) const;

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

    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr newPulseGenerator );

    /**
     *  Has this socket look after another one, for one wait on the system for both where there would be one each:
     *  the companion takes no pulses of its own anymore and is serviced with those of this socket, on their thread.
     *  A socket has one companion at most, NULL ends it. Both are of the same pulse generator.
     *
     *  @return false, with nothing changed, for a companion which would make a chain or a circle: a socket which is
     *      the companion of another takes none, and one which has a companion is none
     */
    bool SetPulseCompanion( CUDPSocket* companion );

    private:

    /** A test makes the steps of a reopen around a Close() in an order threads only meet by chance */
    friend class CUDPSocketReopenTestAccess;
    typedef CORE::CTEventHandlerFunctor< CUDPSocket > TEventCallback;

    void OnPulse( CORE::CNotifier* notifier           ,
                  const CORE::CEvent& eventid         ,
                  CORE::CICloneable* eventdata = GUCEF_NULL );

    bool Update( bool performRead );  /**< checks the socket for queued incoming data */

    /**
     *  Close() without what tells an intended close from one after an error
     *
     *  @return false if an observer destroyed this object, which must not be used anymore then
     */
    bool CloseSocket( bool shutdownOnly );

    /** The socket is closed because of an error: with auto reopen it is opened again after a pause */
    void MarkForReopen( void );

    /** As MarkForReopen(), unless Close() was called since the count of calls was taken */
    void MarkForReopenUnlessClosed( UInt32 closeRequests );

    /** Close() on another thread ends a pending reopen while the thread of the pulses looks for one */
    bool IsReopenPending( void );
    bool IsReopenPending( UInt32& closeRequests );
    void SetReopenPending( bool isReopenPending );

    /**
     *  Creates, configures and binds the descriptor. All options of the descriptor are set here
     *
     *  With reopenRequests nothing is opened if Close() was called since that count of its calls was taken
     */
    bool OpenSocket( const CIPAddress& localAddress, const UInt32* reopenRequests = GUCEF_NULL );

    /** Opens the socket again as it was opened before, unless Close() was called since closeRequests was taken */
    bool Reopen( UInt32 closeRequests );

    /** Every datagram is handed to the system here */
    Int32 SendDatagram( const union USocketAddress& remote ,
                        UInt32 remoteSize                  ,
                        const void* data                   ,
                        UInt16 dataSize                    ) const;

    /** Opens a closed socket as it was opened before, for the family of the destination if it never was */
    bool OpenForSending( CIPAddress::EFamily destinationFamily );

    /** The two ways of SendPackets(), for datagrams of either class */
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    template < class TDatagram >
    UInt32 SendPacketsBatched( const TDatagram* datagrams ,
                               UInt32 datagramCount       ,
                               TSendStatus& status        ) const;
    #endif

    template < class TDatagram >
    UInt32 SendPacketsOneByOne( const TDatagram* datagrams ,
                                UInt32 datagramCount       ,
                                TSendStatus& status        ) const;

    /** The destination in the form this socket needs, the address for every address standing for this machine */
    UInt32 ToDestinationAddress( const CIPAddress& destination ,
                                 union USocketAddress& remote  ) const;

    UInt32 ToDestinationAddress( const CIPv4Address& destination ,
                                 union USocketAddress& remote    ) const;

    /** A datagram to a destination this socket cannot reach */
    void ReportUnreachableFamily( const CIPAddress& destination ) const;
    void ReportUnreachableFamily( const CIPv4Address& destination ) const;

    /** Applies m_dontFragment to the open socket */
    bool ApplyDontFragment( void );

    /** Applies a buffer size to the open socket */
    bool ApplyOsLevelBufferSize( bool isReceiveBuffer, UInt32 size ) const;

    UInt32 ObtainOsLevelBufferSize( bool isReceiveBuffer, UInt32 sizeWhenUnknown ) const;

    /** Joins or leaves an IPv6 multicast group */
    bool ChangeIPv6Membership( const CIPAddress& multicastGroup, bool join );

    bool PerformRead( void );

    /** closeRequests: the count of Close() calls before the read, what MarkForReopenUnlessClosed() compares with */
    bool PerformRead( UInt32 readIndex, UInt32& packetsRead, UInt32 closeRequests );

    /** Reads or wait has found the descriptor to be of no use: closes it, to be opened again, and tells it */
    void OnDescriptorLost( UInt32 closeRequests, int errorCode );

    /**
     *  What a pulse does with this socket
     *  @return false if an observer destroyed this object
     */
    bool ServicePulse( void );

    void RegisterEventHandlers( void );

    /** Registers the open socket for readiness wakes when asked for */
    void RegisterForReadinessWake( void );

    /** Asks for the next readiness wake when the socket is done being serviced */
    void ArmReadinessWake( void );

    /** Before the descriptor is closed */
    void UnregisterFromReadinessWake( void );

    /**
     *  Links the logical receive buffers and their packet entries to slices of the underlying receive buffer
     *  The underlying receive buffer must already hold at least nrOfReceiveBuffers * bufferSize bytes
     */
    void LinkReceiveBuffers( UInt32 nrOfReceiveBuffers, UInt32 bufferSize );

    private:

    struct SUDPSockData;            /**< forward declaration of platform data storage structure */
    typedef struct CUDPSocket::SUDPSockData TUDPSockData;
    typedef GUCEF::vector< CORE::CDynamicBuffer > TDynamicBufferVector;

    bool m_autoReopenOnError;       /**< flag for feature to auto re-open the socket when after a socket error occurred */
    bool _blocking;                 /**< is this socket blocking ? */
    bool _checkfordata;             /**< check for data and dispatch event next update cycle ? */
    struct SUDPSockData* _data;     /**< container for platform specific data */
    CHostAddress m_hostAddress;     /**< retains the destination address and provides easy host-network conversion */
    CIPAddress m_localAddress;      /**< the address the socket was opened with, of either family */
    CDestructionWatch::CWatchedObject m_destructionWatches;
    MT::CMutex _datalock;           /**< mutex for thread-safety when manipulating the socket */
    CORE::CDynamicBuffer m_underlyingReceiveBuffer; /**< the actual buffer owning the memory used for receive buffers */
    TDynamicBufferVector m_receiveBuffers;         /**< multiple receive buffers mapped into the underlying receive buffer */
    UDPPacketsRecievedEventData m_udpPacketsReceivedEventData;
    UInt32 m_maxRecievedDataBufferSize;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    UInt32 m_maxUpdatesPerCycle;    /**< setting aimed at preventing a busy socket from hogging all the processing */
    bool m_allowMulticastLoopback;
    int m_multicastTTL;
    bool m_allowBroadcast;
    UInt32 m_osLevelSocketReceiveBufferSize;
    UInt32 m_osLevelSocketSendBufferSize;          /**< 0 to leave the size of the system */
    bool m_dontFragment;
    bool m_isDontFragmentFailed;                   /**< the open socket refused m_dontFragment */
    bool m_isReopenPending;                        /**< closed by an error, or not opened because of one */
    UInt32 m_closeRequests;                        /**< how often Close() was called, a reopen compares it */
    UInt32 m_closesInProgress;                     /**< calls of Close() which have not returned */
    MT::CMutex m_openLock;                         /**< held while a descriptor is created and bound */
    UInt64 m_lastReopenAttempt;                    /**< precision timer ticks */
    bool m_useSegmentationOffload;
    bool m_useBatchedSystemCalls;
    mutable bool m_segmentationRefused;            /**< the network interface cannot send segmented data */
    mutable UInt32 m_nrOfDatagramsSentSegmented;
    mutable UInt32 m_bytesReceived;
    mutable UInt32 m_bytesTransmitted;
    mutable UInt32 m_nrOfDataReceivedEvents;
    mutable UInt32 m_nrOfDataSentEvents;
    bool m_useReadinessWake;
    CSocketReadinessWaiterPtr m_readinessWaiter;
    CSocketReadinessWaiter::TRegistrationId m_readinessId;
    CUDPSocket* m_pulseLeader;                     /**< the socket whose pulses service this one */
    CUDPSocket* m_companion;                       /**< the socket serviced with the pulses of this one */
    bool m_isCompanionWaited;                      /**< the wait of this pulse was for the companion too */
    bool m_isCompanionReady;                       /**< and found something on it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */
