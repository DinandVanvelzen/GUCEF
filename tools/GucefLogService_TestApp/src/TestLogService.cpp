/*
 *  GucefLogService_TestApp: tests of the log service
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

#include <string.h>
#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_LOGSERVICELIB_H
#include "GucefLogServiceLib.h"
#define GUCEF_LOGSERVICELIB_H
#endif /* GUCEF_LOGSERVICELIB_H ? */

#ifndef GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H
#include "GucefLogServiceLib_CLogSvcClient.h"
#define GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H
#endif /* GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H ? */

#ifndef GUCEF_LOGSERVICELIB_CLOGSVCSERVER_H
#include "GucefLogServiceLib_CLogSvcServer.h"
#define GUCEF_LOGSERVICELIB_CLOGSVCSERVER_H
#endif /* GUCEF_LOGSERVICELIB_CLOGSVCSERVER_H ? */

#ifndef GUCEF_LOGSERVICELIB_CLOGSVCSERVERFILELOGGER_H
#include "GucefLogServiceLib_CLogSvcServerFileLogger.h"
#define GUCEF_LOGSERVICELIB_CLOGSVCSERVERFILELOGGER_H
#endif /* GUCEF_LOGSERVICELIB_CLOGSVCSERVERFILELOGGER_H ? */

#ifndef GUCEF_LOGSERVICELIB_CCLIENTINITMESSAGE_H
#include "GucefLogServiceLib_CClientInitMessage.h"
#define GUCEF_LOGSERVICELIB_CCLIENTINITMESSAGE_H
#endif /* GUCEF_LOGSERVICELIB_CCLIENTINITMESSAGE_H ? */

#ifndef GUCEF_LOGSERVICELIB_PROTOCOL_H
#include "GucefLogServiceLib_protocol.h"
#define GUCEF_LOGSERVICELIB_PROTOCOL_H
#endif /* GUCEF_LOGSERVICELIB_PROTOCOL_H ? */

#include "TestLogService.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
/** For what the rest of the test cannot do without */
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

static const UInt32 MaxWaitMs = 10000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Keeps what the server hands to its loggers */
class CRecordingServerLogger : public LOGSERVICELIB::CILogSvcServerLogger
{
    public:

    class CEntry
    {
        public:

        CORE::CString appName;
        CORE::TLogMsgType type;
        Int32 level;
        CORE::CString text;
        UInt32 threadId;
        UInt64 timeInMs;
    };
    typedef GUCEF::vector< CEntry > TEntryVector;

    CRecordingServerLogger( void )
        : LOGSERVICELIB::CILogSvcServerLogger()
        , entries()
        , started( 0 )
        , ended( 0 )
        , flushed( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CRecordingServerLogger() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual void StartOfLoggingForClient( const TClientInfo& /* clientInfo */ ) GUCEF_VIRTUAL_OVERRIDE { ++started; }

    virtual void EndOfLoggingForClient( const TClientInfo& /* clientInfo */ ) GUCEF_VIRTUAL_OVERRIDE { ++ended; }

    virtual void Log( const TClientInfo& clientInfo      ,
                      const TLogMsgType logMsgType       ,
                      const CORE::Int32 logLevel         ,
                      const CORE::CString& logMessage    ,
                      const CORE::UInt32 threadId        ,
                      const CORE::CTimestamp& timestamp  ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CEntry entry;
        entry.appName = clientInfo.appName;
        entry.type = logMsgType;
        entry.level = logLevel;
        entry.text = logMessage;
        entry.threadId = threadId;
        entry.timeInMs = timestamp.ToMillisecondsSinceEpoch();
        entries.push_back( entry );
    }

    virtual void FlushLog( const TClientInfo& /* clientInfo */ ) GUCEF_VIRTUAL_OVERRIDE { ++flushed; }

    virtual void SetMinimalLogLevel( const CORE::Int32 /* minimalLogLevel */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual void SetWhetherAppNameIsLogged( bool /* logAppName */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetWhetherAppNameIsLogged( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void SetWhetherProcessNameIsLogged( bool /* logProcessName */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetWhetherProcessNameIsLogged( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void SetWhetherProcessIdIsLogged( bool /* logProcessId */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetWhetherProcessIdIsLogged( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }

    /** The number of entries with this text */
    UInt32 GetCount( const CORE::CString& text ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( TEntryVector::size_type i=0; i<entries.size(); ++i )
            if ( entries[ i ].text == text )
                ++count;
        return count;
    }

    TEntryVector entries;
    UInt32 started;
    UInt32 ended;
    UInt32 flushed;
};

/*-------------------------------------------------------------------------*/

/** One pulse of the sockets, which all run on the pulse generator of the application */
void
Pump( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
    MT::PrecisionDelay( 1 );
}

/*-------------------------------------------------------------------------*/

/** Pulses until the value is reached or the time is over */
bool
PumpUntil( const UInt32& value, UInt32 wanted )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    while ( value < wanted )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) MaxWaitMs )
            return false;
        Pump();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
PumpUntilEntries( const CRecordingServerLogger& log, UInt32 wanted )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    while ( log.entries.size() < wanted )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) MaxWaitMs )
            return false;
        Pump();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A client whose task runs in the thread pool, ended by the destructor */
class CRunningClient
{
    public:

    typedef CORE::CTSharedPtr< LOGSERVICELIB::CLogSvcClient, MT::CMutex > TClientPtr;

    CRunningClient( void )
        : client( GUCEF_NEW LOGSERVICELIB::CLogSvcClient() )
        , isStarted( false )
    {GUCEF_TRACE;

        isStarted = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->StartTaskWithConsumer( client, GUCEF_NULL ).HasAFuture();
    }

    ~CRunningClient()
    {GUCEF_TRACE;

        Stop();
        client->Close();
    }

    void Stop( void )
    {GUCEF_TRACE;

        if ( isStarted )
            CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->RequestTaskToStop( client->GetCurrentTaskId(), true );
        isStarted = false;
    }

    TClientPtr client;
    bool isStarted;

    private:

    CRunningClient( const CRunningClient& src );              /**< not implemented */
    CRunningClient& operator=( const CRunningClient& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

void
SendText( LOGSERVICELIB::CLogSvcClient& client, const CORE::CString& text )
{GUCEF_TRACE;

    client.Log( CORE::LOG_STANDARD, CORE::LOGLEVEL_IMPORTANT, text, MT::GetCurrentThreadID(), CORE::CTimestamp::NowUTCTime() );
}

/*-------------------------------------------------------------------------*/

/** The frame of a log message with this text, as a client sends it */
void
AppendLogFrame( CORE::CDynamicBuffer& stream, const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 textSize = text.ByteSize() - 1;
    const UInt32 length = GUCEF_LOGSERVICELIB_LOGMSG_HEADER_SIZE + textSize;
    const Int16 type = (Int16) CORE::LOG_STANDARD;
    const Int32 level = CORE::LOGLEVEL_IMPORTANT;
    const UInt32 threadId = 7;
    const UInt64 timeInMs = 1234567890123ULL;
    char header[ GUCEF_LOGSERVICELIB_FRAME_HEADER_SIZE + GUCEF_LOGSERVICELIB_LOGMSG_HEADER_SIZE ];
    header[ 0 ] = (char) LOGSERVICELIB::LOGSVCMSGTYPE_DELIMITER;
    memcpy( header+1, &length, 4 );
    header[ 5 ] = (char) LOGSERVICELIB::LOGSVCMSGTYPE_LOGMSG;
    memcpy( header+6, &type, 2 );
    memcpy( header+8, &level, 4 );
    memcpy( header+12, &threadId, 4 );
    memcpy( header+16, &timeInMs, 8 );
    stream.Append( header, sizeof( header ) );
    stream.Append( text.C_String(), textSize );
}

/*-------------------------------------------------------------------------*/

bool
ConnectRaw( COMCORE::CTCPClientSocket& socket, UInt16 port )
{GUCEF_TRACE;

    return socket.ConnectTo( "127.0.0.1", port, true );
}

/*-------------------------------------------------------------------------*/

/** Pulses until the server closed the connection */
bool
PumpUntilClosed( COMCORE::CTCPClientSocket& socket )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    while ( socket.IsActive() )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > (Float64) MaxWaitMs )
            return false;
        Pump();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The text of all files below the directory, and how many there are */
void
ReadAllBelow( const CORE::CString& dir, CORE::CString& allText, UInt32& fileCount )
{GUCEF_TRACE;

    CORE::CFileSystemIterator i;
    if ( !i.FindFirst( dir ) )
        return;
    do
    {
        const CORE::CString name = i.GetResourceName();
        if ( "." == name || ".." == name )
            continue;
        const CORE::CString path = CORE::CombinePath( dir, name );
        if ( i.IsADirectory() )
        {
            ReadAllBelow( path, allText, fileCount );
        }
        else
        {
            CORE::CString text;
            if ( CORE::LoadTextFileAsString( path, text ) )
                allText += text;
            ++fileCount;
        }
    }
    while ( i.FindNext() );
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin of the directory of this program with parameters, as a configuration file would */
bool
LoadPluginWithParams( const CORE::CString& moduleName, const CORE::CValueList& params )
{GUCEF_TRACE;

    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetModuleFilename( moduleName );
    metaData.SetParams( params );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( metaData, "test", true );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

static void
TestClientAndServer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "logservice.transport" );

    GUCEF_TESTFW_TESTCASE( "Messages from before the connection and after it arrive once, in order and unchanged" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43557 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );

            CRunningClient running;
            REQUIRE_TRUE( running.isStarted );
            running.client->SetApplicationName( "Test \xC3\xA9" );
            const CORE::CTimestamp now = CORE::CTimestamp::NowUTCTime();
            running.client->Log( CORE::LOG_WARNING, CORE::LOGLEVEL_IMPORTANT, CORE::CString( "first" ), 42, now );
            for ( UInt32 i=0; i<50; ++i )
                SendText( *running.client, "early " + CORE::ToString( i ) );
            REQUIRE_TRUE( running.client->ConnectTo( "127.0.0.1", port, true ) );
            REQUIRE_TRUE( PumpUntilEntries( log, 51 ) );
            ASSERT_TRUE( running.client->IsConnectionInitialized() );
            for ( UInt32 i=0; i<50; ++i )
                SendText( *running.client, "late " + CORE::ToString( i ) );
            SendText( *running.client, "caf\xC3\xA9 \xE2\x82\xAC" );
            SendText( *running.client, "" );
            SendText( *running.client, "end" );
            REQUIRE_TRUE( PumpUntilEntries( log, 104 ) );

            REQUIRE_TRUE( 104 == log.entries.size() && 1 == log.started );
            ASSERT_TRUE( "first" == log.entries[ 0 ].text && CORE::LOG_WARNING == log.entries[ 0 ].type );
            ASSERT_TRUE( CORE::LOGLEVEL_IMPORTANT == log.entries[ 0 ].level && 42 == log.entries[ 0 ].threadId );
            ASSERT_TRUE( now.ToMillisecondsSinceEpoch() == log.entries[ 0 ].timeInMs );
            ASSERT_TRUE( "Test \xC3\xA9" == log.entries[ 0 ].appName );
            for ( UInt32 i=0; i<50; ++i )
            {
                ASSERT_TRUE( "early " + CORE::ToString( i ) == log.entries[ 1 + i ].text );
                ASSERT_TRUE( "late " + CORE::ToString( i ) == log.entries[ 51 + i ].text );
            }
            ASSERT_TRUE( "caf\xC3\xA9 \xE2\x82\xAC" == log.entries[ 101 ].text );
            ASSERT_TRUE( log.entries[ 102 ].text.IsNULLOrEmpty() && "end" == log.entries[ 103 ].text );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A text longer than a message is cut at a whole character and the client stays connected" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43558 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );
            CRunningClient running;
            REQUIRE_TRUE( running.isStarted && running.client->ConnectTo( "127.0.0.1", port, true ) );

            CORE::CDynamicBuffer text;
            while ( text.GetDataSize() < 2 * GUCEF_LOGSERVICELIB_MAX_MSG_LENGTH )
                text.Append( "\xE2\x82\xAC", 3 );
            CORE::CString longText;
            longText.Set( text.AsConstTypePtr< char >( 0, text.GetDataSize() ), text.GetDataSize() );
            CORE::CString mediumText;
            mediumText.Set( text.AsConstTypePtr< char >( 0, 9000 ), 9000 );

            SendText( *running.client, mediumText );
            SendText( *running.client, longText );
            SendText( *running.client, "after it" );
            running.client->FlushLog();
            REQUIRE_TRUE( PumpUntil( log.flushed, 1 ) );

            const UInt32 room = GUCEF_LOGSERVICELIB_MAX_MSG_LENGTH - GUCEF_LOGSERVICELIB_LOGMSG_HEADER_SIZE;
            REQUIRE_TRUE( 3 == log.entries.size() && mediumText == log.entries[ 0 ].text );
            ASSERT_TRUE( room - room % 3 == log.entries[ 1 ].text.ByteSize() - 1 );
            ASSERT_TRUE( 0 == memcmp( longText.C_String(), log.entries[ 1 ].text.C_String(), room - room % 3 ) );
            ASSERT_TRUE( "after it" == log.entries[ 2 ].text );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A client that ends sends what it still has" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43559 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );
            {
                CRunningClient running;
                REQUIRE_TRUE( running.isStarted && running.client->ConnectTo( "127.0.0.1", port, true ) );
                SendText( *running.client, "start" );
                REQUIRE_TRUE( PumpUntilEntries( log, 1 ) );
                for ( UInt32 i=0; i<200; ++i )
                    SendText( *running.client, "last " + CORE::ToString( i ) );
                running.Stop();
                REQUIRE_TRUE( PumpUntilEntries( log, 201 ) );
            }
            REQUIRE_TRUE( PumpUntil( log.ended, 1 ) );
            REQUIRE_TRUE( 201 == log.entries.size() && "last 199" == log.entries[ 200 ].text );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestServerInput( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "logservice.input" );

    GUCEF_TESTFW_TESTCASE( "Messages are read in whatever pieces they arrive" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43560 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );
            COMCORE::CTCPClientSocket socket( false );
            REQUIRE_TRUE( ConnectRaw( socket, port ) );

            CORE::CDynamicBuffer stream;
            AppendLogFrame( stream, "one" );
            AppendLogFrame( stream, "two" );
            AppendLogFrame( stream, "three" );
            for ( UInt32 i=0; i<stream.GetDataSize(); ++i )
            {
                REQUIRE_TRUE( socket.Send( stream.AsConstTypePtr< char >( i, 1 ), 1 ) );
                Pump();
            }
            REQUIRE_TRUE( PumpUntilEntries( log, 3 ) );
            REQUIRE_TRUE( socket.Send( stream.GetConstBufferPtr(), stream.GetDataSize() ) );
            REQUIRE_TRUE( PumpUntilEntries( log, 6 ) );
            ASSERT_TRUE( 2 == log.GetCount( "one" ) && 2 == log.GetCount( "two" ) && 2 == log.GetCount( "three" ) );
            ASSERT_TRUE( 7 == log.entries[ 5 ].threadId && 1234567890123ULL == log.entries[ 5 ].timeInMs );
            ASSERT_TRUE( socket.IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A client that does not follow the protocol is disconnected and the others go on" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43561 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );
            COMCORE::CTCPClientSocket good( false );
            REQUIRE_TRUE( ConnectRaw( good, port ) );

            const char noDelimiter[] = "GET / HTTP/1.0";
            const UInt32 tooLong = GUCEF_LOGSERVICELIB_MAX_MSG_LENGTH + 1;
            char longFrame[ 6 ] = { (char) LOGSERVICELIB::LOGSVCMSGTYPE_DELIMITER, 0, 0, 0, 0, (char) LOGSERVICELIB::LOGSVCMSGTYPE_LOGMSG };
            memcpy( longFrame+1, &tooLong, 4 );
            const UInt32 tooShort = 3;
            char shortFrame[ 8 ] = { (char) LOGSERVICELIB::LOGSVCMSGTYPE_DELIMITER, 0, 0, 0, 0, (char) LOGSERVICELIB::LOGSVCMSGTYPE_LOGMSG, 0, 0 };
            memcpy( shortFrame+1, &tooShort, 4 );
            char emptyFrame[ 5 ] = { (char) LOGSERVICELIB::LOGSVCMSGTYPE_DELIMITER, 0, 0, 0, 0 };

            const char* data[ 4 ] = { noDelimiter, longFrame, shortFrame, emptyFrame };
            const UInt32 sizes[ 4 ] = { sizeof( noDelimiter ), sizeof( longFrame ), sizeof( shortFrame ), sizeof( emptyFrame ) };
            for ( UInt32 i=0; i<4; ++i )
            {
                COMCORE::CTCPClientSocket bad( false );
                REQUIRE_TRUE( ConnectRaw( bad, port ) );
                REQUIRE_TRUE( bad.Send( data[ i ], sizes[ i ] ) );
                REQUIRE_TRUE( PumpUntilClosed( bad ) );
            }
            ASSERT_TRUE( log.entries.empty() );

            CORE::CDynamicBuffer stream;
            AppendLogFrame( stream, "still here" );
            REQUIRE_TRUE( good.Send( stream.GetConstBufferPtr(), stream.GetDataSize() ) );
            REQUIRE_TRUE( PumpUntilEntries( log, 1 ) );
            ASSERT_TRUE( "still here" == log.entries[ 0 ].text );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFileLogger( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "logservice.files" );

    GUCEF_TESTFW_TESTCASE( "Each client gets a file, closed when the client leaves, and an existing file is kept" )
        try
        {
            TESTFW::CScopedTestDir scratch( "GucefLogService_TestApp_Files" );
            LOGSERVICELIB::CLogSvcServerFileLogger fileLogger( scratch.GetPath() );
            LOGSERVICELIB::CLogSvcServer::TClientInfo info;
            info.appName = "App";
            info.processName = "Proc";
            info.processId = "1";
            info.addressAndPort = "127.0.0.1:1000";
            info.initialized = true;
            info.connected = true;

            CORE::CTimestamp now = CORE::CTimestamp::NowUTCTime();
            fileLogger.StartOfLoggingForClient( info );
            fileLogger.Log( info, CORE::LOG_STANDARD, CORE::LOGLEVEL_IMPORTANT, "first session \xC3\xA9", 1, now );
            fileLogger.EndOfLoggingForClient( info );

            // the file was closed: what it holds can be read while the logger lives
            CORE::CString text;
            UInt32 files = 0;
            ReadAllBelow( scratch.GetPath(), text, files );
            ASSERT_TRUE( 1 == files && text.HasSubstr( "first session \xC3\xA9" ) >= 0 );

            for ( UInt32 i=2; i<4; ++i )
            {
                fileLogger.StartOfLoggingForClient( info );
                fileLogger.Log( info, CORE::LOG_STANDARD, CORE::LOGLEVEL_IMPORTANT, "session " + CORE::ToString( i ), 1, now );
                fileLogger.FlushLog( info );
                fileLogger.EndOfLoggingForClient( info );
            }
            text.Clear();
            files = 0;
            ReadAllBelow( scratch.GetPath(), text, files );
            ASSERT_TRUE( 3 == files && text.HasSubstr( "first session" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "session 2" ) >= 0 && text.HasSubstr( "session 3" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The names a client gives do not lead out of the output directory" )
        try
        {
            TESTFW::CScopedTestDir scratch( "GucefLogService_TestApp_Names" );
            const CORE::CString outputDir = CORE::CombinePath( scratch.GetPath(), "a/b" );
            ASSERT_TRUE( CORE::CreateDirs( outputDir ) );
            LOGSERVICELIB::CLogSvcServerFileLogger fileLogger( outputDir );
            LOGSERVICELIB::CLogSvcServer::TClientInfo info;
            info.appName = "x/../../../out";
            info.processName = "y\\..\\..\\..\\..\\out";
            info.addressAndPort = "127.0.0.1:1000";
            info.initialized = true;
            info.connected = true;
            fileLogger.Log( info, CORE::LOG_STANDARD, CORE::LOGLEVEL_IMPORTANT, "named", 1, CORE::CTimestamp::NowUTCTime() );
            fileLogger.CloseOutput();

            CORE::CString text;
            UInt32 files = 0;
            ReadAllBelow( outputDir, text, files );
            ASSERT_TRUE( 1 == files && text.HasSubstr( "named" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestClientPlugin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "logservice.plugin" );

    GUCEF_TESTFW_TESTCASE( "With the client plugin loaded the log of the application arrives at the service" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort( 43562 );
            CRecordingServerLogger log;
            LOGSERVICELIB::CLogSvcServer server;
            server.RegisterLogger( &log );
            REQUIRE_TRUE( server.ListenOnPort( port ) );

            CORE::CValueList params;
            params.Set( "logServiceAddress", "127.0.0.1" );
            params.Set( "logServicePort", CORE::ToString( port ) );
            params.Set( "logApplicationName", "PluginTest" );
            REQUIRE_TRUE( LoadPluginWithParams( "GucefLogServiceClientPlugin", params ) || LoadPluginWithParams( "GucefLogServiceClientPlugin_d", params ) );

            const CORE::CString text = "GucefLogService_TestApp: a message for the service";
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, text );
            const UInt64 start = MT::PrecisionTickCount();
            while ( 0 == log.GetCount( text ) && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < (Float64) MaxWaitMs )
                Pump();
            REQUIRE_TRUE( 1 == log.GetCount( text ) );
            ASSERT_TRUE( "PluginTest" == log.entries[ 0 ].appName );

            // unloading ends the connection, and logging goes on without it
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "test" ) );
            REQUIRE_TRUE( PumpUntil( log.ended, 1 ) );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefLogService_TestApp: a message after the plugin" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformLogServiceTests( void )
{GUCEF_TRACE;

    TestClientAndServer();
    TestServerInput();
    TestFileLogger();
    TestClientPlugin();
}

/*-------------------------------------------------------------------------*/
