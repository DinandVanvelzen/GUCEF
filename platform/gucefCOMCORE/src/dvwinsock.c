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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( defined( __linux__ ) || defined( __ANDROID__ ) ) && !defined( _GNU_SOURCE )
  #define _GNU_SOURCE                  /* accept4() and SOCK_CLOEXEC */
#endif

#include <assert.h>
#include <errno.h>
#include <string.h>

#ifndef GUCEF_COMCORE_MACROS_H
#include "gucefCOMCORE_macros.h"       /* library build defines & macros */
#define GUCEF_COMCORE_MACROS_H
#endif /* GUCEF_COMCORE_MACROS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

#include <winsock2.h>                  /* windows networking API */

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#endif

#include "dvwinsock.h"                 /* wrapper for global winsock API */

/*
 *  Writing to a stream socket whose peer is gone raises SIGPIPE where there is such a signal, which ends the
 *  process unless the application handles it. The sends here report it as the EPIPE error instead: per call with
 *  MSG_NOSIGNAL, or per socket with SO_NOSIGPIPE on the platforms that have that option instead.
 */
#ifdef MSG_NOSIGNAL
  #define DVSOCKET_SEND_FLAGS     MSG_NOSIGNAL
#else
  #define DVSOCKET_SEND_FLAGS     0
#endif

/*-------------------------------------------------------------------------*/

/**
 *  A socket is never inherited by a child process: a process started by the application would otherwise keep a
 *  listening port or a connection open after the application closed it. On POSIX the descriptor is marked
 *  close-on-exec, on Windows the handle is marked not inheritable.
 */
static void
dvsocket_set_not_inheritable( SOCKET sock )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    SetHandleInformation( (HANDLE) sock, HANDLE_FLAG_INHERIT, 0 );
    #elif defined( FD_CLOEXEC )
    int flags = fcntl( sock, F_GETFD, 0 );
    if ( flags >= 0 && 0 == ( flags & FD_CLOEXEC ) )
        fcntl( sock, F_SETFD, flags | FD_CLOEXEC );
    #else
    (void) sock;
    #endif
}

/*-------------------------------------------------------------------------*/

static void
dvsocket_disable_sigpipe( SOCKET sock )
{
    #ifdef SO_NOSIGPIPE
    int noSigPipe = 1;
    setsockopt( sock, SOL_SOCKET, SO_NOSIGPIPE, (const char*) &noSigPipe, sizeof( noSigPipe ) );
    #else
    (void) sock;
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace COMCORE {
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32 _wsinit = 0;

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

static WSADATA wsadata;

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

#define LastSocketError WSAGetLastError()
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

#define LastSocketError errno
#define closesocket close

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/*-------------------------------------------------------------------------*/

UInt32
IsWinsockInitialized( void )
{
    return _wsinit;
}

/*-------------------------------------------------------------------------*/

/**
 *      Initializes winsock if winsock has not yet been initialized
 *
 *      @param desiredversion the winsock version you require
 *      @return returns wheter the initialization succeeded
 */
void
InitWinsock( UInt16 desiredversion )
{
    if ( _wsinit == 0 )
    {
        if ( 0 == WSAStartup( desiredversion ,
                              &wsadata       ) )
        {
            _wsinit = 1;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
ShutdownWinsock( void )
{
    if ( _wsinit == 1 )
    {
        WSACleanup();
        _wsinit = 0;
    }
}

/*-------------------------------------------------------------------------*/

const void*
GetWinsockData( void )
{
    if ( _wsinit > 0 )
    {
        return &wsadata;
    }
    return NULL;
}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLATFORM_MSWIN ? */

/*-------------------------------------------------------------------------*/

int
dvsocket_bind( SOCKET s                    ,
               const struct sockaddr* type ,
               int namelen                 ,
               int* error                  )
{
    int retval;
    if ( ( retval = bind( s       ,
                          type    ,
                          namelen ) ) == -1 )
    {
            *error = LastSocketError;
            return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

SOCKET
dvsocket_socket( int af       ,
                 int type     ,
                 int protocol ,
                 int* error   )
{
    SOCKET sock;
    #ifdef SOCK_CLOEXEC
    /* created close-on-exec in one step, so that no other thread can start a process in between */
    sock = socket( af, type | SOCK_CLOEXEC, protocol );
    if ( sock == SOCKET_ERROR && EINVAL == errno )
        sock = socket( af, type, protocol );
    if ( sock == SOCKET_ERROR )
    #else
    if ( ( sock = socket( af       ,
                          type     ,
                          protocol ) ) == SOCKET_ERROR )
    #endif
    {
        *error = LastSocketError;
        return sock;
    }
    dvsocket_set_not_inheritable( sock );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( ( AF_INET == af || AF_INET6 == af ) && SOCK_DGRAM == type && IPPROTO_UDP == protocol )
    {
        /**
         *  In MS Windows we can get an error as the result of a UDP send if the receiving side does not have the destination port reachable
         *  This results in a ICMP(port unreachable) message after the transmission of the UDP datagram. 
         *  This error will be stored, and next call to recvfrom() will return this error. 
         *  This is not normal UDP behaviour since its supposed to be fire and forget connectionless. We will turn this behaviour off by default on Windows
         */
        BOOL bNewBehavior = FALSE;
        DWORD dwBytesReturned = 0;
        WSAIoctl( sock, SIO_UDP_CONNRESET, &bNewBehavior, sizeof bNewBehavior, NULL, 0, &dwBytesReturned, NULL, NULL );
    }
    #endif

    dvsocket_disable_sigpipe( sock );
    
    *error = 0;
    return sock;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_select( int nfds                      ,
                 fd_set* readfds               ,
                 fd_set* writefds              ,
                 fd_set* exceptfds             ,
                 const struct timeval* timeout ,
                 int* error                    )
{
    /* timeval differs via constness between winsock and linux bsd sockets */
    int retval;
    if ( ( retval = select( nfds                      ,
                            readfds                   ,
                            writefds                  ,
                            exceptfds                 ,
                            (struct timeval*) timeout ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_listen( SOCKET s    ,
                 int backlog ,
                 int* error  )
{
    int retval;
    if ( ( retval = listen( s       ,
                            backlog ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

SOCKET
dvsocket_accept( SOCKET s              ,
                 struct sockaddr* addr ,
                 int* addrlen          ,
                 int* error            )
{
    SOCKET sock;
    #if ( defined( __linux__ ) || ( defined( __ANDROID__ ) && defined( __ANDROID_API__ ) && __ANDROID_API__ >= 21 ) ) && defined( SOCK_CLOEXEC )
    sock = accept4( s, addr, (socklen_t*) addrlen, SOCK_CLOEXEC );
    if ( sock == SOCKET_ERROR && ( ENOSYS == errno || EINVAL == errno ) )
        sock = accept( s, addr, (socklen_t*) addrlen );
    if ( sock == SOCKET_ERROR )
    #else
    if ( ( sock = accept( s       ,
                          addr    ,
                          addrlen ) ) == SOCKET_ERROR )
    #endif
    {
        *error = LastSocketError;
        return sock;
    }
    dvsocket_set_not_inheritable( sock );
    dvsocket_disable_sigpipe( sock );
    *error = 0;
    return sock;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_send( SOCKET s        ,
               const void* buf ,
               int len         ,
               int flags       ,
               int* error      )
{
    int retval = 0;
    if ( len > 0 && GUCEF_NULL != buf )
    {
        if ( ( retval = send( s                           ,
                              buf                         ,
                              len                         ,
                              flags | DVSOCKET_SEND_FLAGS ) ) == SOCKET_ERROR )
        {
            *error = LastSocketError;
            return retval;
        }
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_sendto( SOCKET s                  ,
                 const void* buf           ,
                 int len                   ,
                 int flags                 ,
                 const struct sockaddr* to ,
                 int tolen                 ,
                 int* error                )
{
    int retval = 0;
    if ( len > 0 && GUCEF_NULL != buf )
    {
        if ( ( retval = sendto( s                           ,
                                buf                         ,
                                len                         ,
                                flags | DVSOCKET_SEND_FLAGS ,
                                to                          ,
                                tolen                       ) ) == SOCKET_ERROR )
        {
            *error = LastSocketError;
            return retval;
        }
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_recv( SOCKET s   ,
               void* buf  ,
               int len    ,
               int flags  ,
               int* error )
{
    int retval;
    if ( ( retval = recv( s       ,
                          buf     ,
                          len     ,
                          flags   ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_recvfrom( SOCKET s                  ,
                   void* buf                 ,
                   int len                   ,
                   int flags                 ,
                   struct sockaddr* fromaddr ,
                   socklen_t* fromlen        ,
                   int* error                )
{
    int retval;
    if ( ( retval = recvfrom( s        ,
                              buf      ,
                              len      ,
                              flags    ,
                              fromaddr ,
                              fromlen  ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

void
dvsocket_inet_ntoa( struct in_addr in ,
                    char* ip          )
{
    char* retip;
    retip = inet_ntoa( in );
    strcpy( ip, retip );
}

/*-------------------------------------------------------------------------*/

LPHOSTENT
dvsocket_gethostbyname( const char* name ,
                        int* error       )
{
    LPHOSTENT retval = NULL;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    /*
     *  gethostbyname() answers in memory which all threads share here: threads that look up names at the same time
     *  get each other's addresses. The answer is in memory of the calling thread instead, as it is with winsock
     */
    static __thread struct hostent entry;
    static __thread char buffer[ 16384 ];
    int lookupError = 0;
    int status = gethostbyname_r( name, &entry, buffer, sizeof( buffer ), &retval, &lookupError );
    if ( status != 0 || retval == NULL )
    {
        *error = status != 0 ? status : lookupError;
        return NULL;
    }

    #else

    retval = gethostbyname( name );

    #endif

    if ( retval == NULL )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

LPHOSTENT
dvsocket_gethostbyaddr( const char* addr ,
                        int len          ,
                        int type         ,
                        int* error       )
{
    LPHOSTENT retval;
    retval = gethostbyaddr( addr ,
                            len  ,
                            type );
    if ( retval == NULL )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_connect( SOCKET s                    ,
                  const struct sockaddr* addr ,
                  int namelen                 ,
                  int* error                  )
{
    int retval;
    if ( ( retval = connect( s        ,
                             addr     ,
                             namelen  ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_closesocket( SOCKET s   ,
                      int* error )
{
    int retval;
    if ( ( retval = closesocket( s ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_setsockopt( SOCKET s           ,
                     int level          ,
                     int optname        ,
                     const char* optval ,
                     int optlen         ,
                     int* error         )
{
    int retval;
    if ( ( retval = setsockopt( s, level, optname, optval, optlen ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int 
dvsocket_getsockopt( SOCKET s     , 
                     int level    , 
                     int optname  ,               
                     char* optval ,
                     int* optlen  ,
                     int* error   )
{
    int retval;
    if ( ( retval = getsockopt( s, level, optname, optval, optlen ) ) == SOCKET_ERROR )
    {
        *error = LastSocketError;
        return retval;
    }
    *error = 0;
    return retval;
}

/*-------------------------------------------------------------------------*/

int
dvsocket_setsockopt_and_validate( SOCKET s           ,
                                  int level          ,
                                  int optname        ,
                                  const char* optval ,
                                  int optlen         ,
                                  char* actualOptval ,
                                  int* actualOptlen  ,
                                  int* error         )
{
    *error = 0;
    int retval = SOCKET_ERROR;
    if ( ( retval = setsockopt( s, level, optname, optval, optlen ) ) != SOCKET_ERROR )
    {
        if ( NULL != actualOptval && NULL != actualOptlen )
        {
            if ( ( retval = getsockopt( s, level, optname, actualOptval, actualOptlen ) ) != SOCKET_ERROR )
            {
                #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
                if ( ( SO_RCVBUF == optname || SO_SNDBUF == optname ) && *actualOptlen >= 4 )
                {
                    /* on Linux these values are 'doubled' for 'bookkeeping' reasons 
                     * hence a direct comparison of the set vs get would always fail
                     * We compensate for this oddity here 
                     * See https://linux.die.net/man/7/socket 
                     */
                    Int32* actualOptvalInt = (Int32*) actualOptval;
                    (*actualOptvalInt) = (*actualOptvalInt) / 2;
                }
                #endif

                if ( *actualOptlen != optlen )
                    return SOCKET_ERROR;
                if ( 0 != memcmp( actualOptval, optval, optlen ) )
                    return SOCKET_ERROR;
            }
            else
            {
                int dummy = LastSocketError;
            }
        }
    }
    else
    {
        *error = LastSocketError;
    }
    return retval;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace COMCORE */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

/*--------------------------------------------------------------------------*/
