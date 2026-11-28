/*
 *  gucefCOMCORE_TestApp: GUCEF test application for the COMCORE module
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

#include <stdio.h>

#include <string.h>
#include <stdlib.h>

#if !defined( _WIN32 )
  #include <unistd.h>
  #include <dirent.h>
#endif

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"
#define GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#endif /* GUCEF_COMCORE_CTCPCLIENTSOCKET_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#include "CTCPServerSocket.h"
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H
#endif /* GUCEF_COMCORE_CTCPSERVERSOCKET_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestSocketInheritance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

/** Starts a child that stays alive for a while and does not touch the network */
static bool
LaunchSleepingChild( CORE::CProcess& child )
{
    CORE::CProcess::TStringVector args;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    args.push_back( "-n" );
    args.push_back( "30" );
    args.push_back( "127.0.0.1" );
    return child.Launch( "ping", args );
    #else
    args.push_back( "30" );
    return child.Launch( "sleep", args );
    #endif
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

/** Whether a process has the file open, as /proc says */
static bool
ChildHasFileOpen( UInt32 processId, const CORE::CString& path )
{
    char dirPath[ 64 ];
    snprintf( dirPath, sizeof( dirPath ), "/proc/%u/fd", (unsigned int) processId );
    DIR* dir = opendir( dirPath );
    if ( GUCEF_NULL == dir )
        return false;
    bool found = false;
    struct dirent* entry = GUCEF_NULL;
    while ( !found && GUCEF_NULL != ( entry = readdir( dir ) ) )
    {
        char linkPath[ 512 ];
        char target[ 1024 ];
        snprintf( linkPath, sizeof( linkPath ), "%s/%s", dirPath, entry->d_name );
        ssize_t length = readlink( linkPath, target, sizeof( target ) - 1 );
        if ( length > 0 )
        {
            target[ length ] = '\0';
            found = 0 == strcmp( target, path.C_String() );
        }
    }
    closedir( dir );
    return found;
}

/*-------------------------------------------------------------------------*/

/** The number of open descriptors of a process beyond the standard streams that are sockets, as /proc says */
static UInt32
CountChildSocketsBeyondStandardStreams( UInt32 processId )
{
    char dirPath[ 64 ];
    snprintf( dirPath, sizeof( dirPath ), "/proc/%u/fd", (unsigned int) processId );
    DIR* dir = opendir( dirPath );
    if ( GUCEF_NULL == dir )
        return 0xFFFFFFFF;
    UInt32 sockets = 0;
    struct dirent* entry = GUCEF_NULL;
    while ( GUCEF_NULL != ( entry = readdir( dir ) ) )
    {
        if ( entry->d_name[ 0 ] < '0' || entry->d_name[ 0 ] > '9' || atoi( entry->d_name ) <= 2 )
            continue;
        char linkPath[ 512 ];
        char target[ 1024 ];
        snprintf( linkPath, sizeof( linkPath ), "%s/%s", dirPath, entry->d_name );
        ssize_t length = readlink( linkPath, target, sizeof( target ) - 1 );
        if ( length > 0 )
        {
            target[ length ] = '\0';
            if ( 0 == strncmp( target, "socket:", 7 ) )
                ++sockets;
        }
    }
    closedir( dir );
    return sockets;
}

/*-------------------------------------------------------------------------*/

#endif

/*-------------------------------------------------------------------------*/

void
PerformSocketInheritanceTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING socket inheritance TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "SocketInheritance" );

    GUCEF_TESTFW_TESTCASE( "A listening port is bound again while a child that was started when it was open is alive" )
        try
        {
            COMCORE::CTCPServerSocket server( true, 4 );
            ASSERT_TRUE( server.SetBindAddress( "127.0.0.1" ) );
            ASSERT_TRUE( server.ListenOnPort( 0 ) );
            const UInt16 port = server.GetBoundPort();
            ASSERT_TRUE( 0 != port );

            CORE::CProcess child;
            ASSERT_TRUE( LaunchSleepingChild( child ) );
            ASSERT_TRUE( child.IsRunning() );

            server.Close();

            // the child holds nothing of the port: a new listener on it succeeds while the child lives
            COMCORE::CTCPServerSocket again( true, 4 );
            ASSERT_TRUE( again.SetBindAddress( "127.0.0.1" ) );
            ASSERT_TRUE( again.ListenOnPort( port ) );
            ASSERT_TRUE( port == again.GetBoundPort() );
            ASSERT_TRUE( child.IsRunning() );
            again.Close();

            child.Terminate( false );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A UDP socket is closed for good while a child that was started when it was open is alive" )
        try
        {
            COMCORE::CUDPSocket udp( true );
            ASSERT_TRUE( udp.Open( "127.0.0.1", 0 ) );
            ASSERT_TRUE( udp.IsActive() );

            CORE::CProcess child;
            ASSERT_TRUE( LaunchSleepingChild( child ) );

            udp.Close();
            ASSERT_FALSE( udp.IsActive() );
            ASSERT_TRUE( child.IsRunning() );
            child.Terminate( false );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    GUCEF_TESTFW_TESTCASE( "A child has no sockets of the parent: listening, connecting and accepted" )
        try
        {
            CORE::PulseGeneratorPtr pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
            COMCORE::CTCPServerSocket server( pulseGenerator, false, 4 );
            ASSERT_TRUE( server.SetBindAddress( "127.0.0.1" ) );
            ASSERT_TRUE( server.ListenOnPort( 0 ) );
            COMCORE::CTCPClientSocket client( pulseGenerator, false );
            ASSERT_TRUE( client.ConnectTo( "127.0.0.1", server.GetBoundPort(), false ) );

            // the connection is made and accepted: the parent has a listening, a connecting and an accepted socket
            for ( UInt32 i=0; i<500 && ( !client.IsActive() || 0 == server.GetActiveCount() ); ++i )
            {
                pulseGenerator->ForceDirectPulse();
                MT::ThreadDelay( 5 );
            }
            ASSERT_TRUE( client.IsActive() );
            ASSERT_TRUE( 1 == server.GetActiveCount() );

            CORE::CProcess child;
            ASSERT_TRUE( LaunchSleepingChild( child ) );
            ASSERT_TRUE( child.IsRunning() );

            // what the child has open beyond its three standard streams is no socket
            ASSERT_TRUE( 0 == CountChildSocketsBeyondStandardStreams( child.GetProcessId() ) );

            child.Terminate( false );
            client.Close();
            server.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A child does not have the files that CFileAccess opened" )
        try
        {
            CORE::CString path = CORE::CombinePath( CORE::TempDir(), "gucefCOMCORE_TestApp_inherit.tmp" );
            CORE::CFileAccess file( path, "wb" );
            ASSERT_TRUE( file.IsValid() );

            // the child is started while the file is open
            CORE::CProcess child;
            ASSERT_TRUE( LaunchSleepingChild( child ) );
            ASSERT_TRUE( child.IsRunning() );
            ASSERT_FALSE( ChildHasFileOpen( child.GetProcessId(), path ) );
            child.Terminate( false );
            file.Close();
            CORE::DeleteFile( path );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

/*-------------------------------------------------------------------------*/
