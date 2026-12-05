/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include <assert.h>
#include <string.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_CILOGGER_H
#include "CILogger.h"
#define GUCEF_CORE_CILOGGER_H
#endif /* GUCEF_CORE_CILOGGER_H ? */

#ifndef GUCEF_CORE_CMULTILOGGER_H
#include "gucefCORE_CMultiLogger.h"
#define GUCEF_CORE_CMULTILOGGER_H
#endif /* GUCEF_CORE_CMULTILOGGER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CJSONLOGGINGFORMATTER_H
#include "gucefCORE_CJsonLoggingFormatter.h"
#define GUCEF_CORE_CJSONLOGGINGFORMATTER_H
#endif /* GUCEF_CORE_CJSONLOGGINGFORMATTER_H ? */

#ifndef GUCEF_CORE_CBASICBRACKETLOGGINGFORMATTER_H
#include "gucefCORE_CBasicBracketLoggingFormatter.h"
#define GUCEF_CORE_CBASICBRACKETLOGGINGFORMATTER_H
#endif /* GUCEF_CORE_CBASICBRACKETLOGGINGFORMATTER_H ? */

#ifndef GUCEF_CORE_CCHARSEPLOGGINGFORMATTER_H
#include "gucefCORE_CCharSepLoggingFormatter.h"
#define GUCEF_CORE_CCHARSEPLOGGINGFORMATTER_H
#endif /* GUCEF_CORE_CCHARSEPLOGGINGFORMATTER_H ? */

#ifndef GUCEF_CORE_CLOGGINGTASK_H
#include "gucefCORE_CLoggingTask.h"
#define GUCEF_CORE_CLOGGINGTASK_H
#endif /* GUCEF_CORE_CLOGGINGTASK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CVARIANTSTREAM_H
#include "gucefCORE_CVariantStream.h"
#define GUCEF_CORE_CVARIANTSTREAM_H
#endif /* GUCEF_CORE_CVARIANTSTREAM_H ? */

#ifndef GUCEF_CORE_CTHREADLOGBUFFERS_H
#include "gucefCORE_CThreadLogBuffers.h"
#define GUCEF_CORE_CTHREADLOGBUFFERS_H
#endif /* GUCEF_CORE_CTHREADLOGBUFFERS_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_CLOGSTREAMSCOPE_H
#include "gucefCORE_CLogStreamScope.h"
#define GUCEF_CORE_CLOGSTREAMSCOPE_H
#endif /* GUCEF_CORE_CLOGSTREAMSCOPE_H ? */

#ifndef GUCEF_CORE_CUSERACTIONLOGGER_H
#include "gucefCORE_CUserActionLogger.h"
#define GUCEF_CORE_CUSERACTIONLOGGER_H
#endif /* GUCEF_CORE_CUSERACTIONLOGGER_H ? */

#include "CLogManager.h"

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

  #ifndef GUCEF_CORE_CANDROIDSYSTEMLOGGER_H
  #include "gucefCORE_CAndroidSystemLogger.h"
  #define GUCEF_CORE_CANDROIDSYSTEMLOGGER_H
  #endif /* GUCEF_CORE_CANDROIDSYSTEMLOGGER_H ? */

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CTFactory< CILoggingFormatter, CJsonLoggingFormatter, MT::CMutex > JsonLoggingFormatterFactory;
typedef CTFactory< CILoggingFormatter, CBasicBracketLoggingFormatter, MT::CMutex > BasicBracketLoggingFormatterFactory;
typedef CTFactory< CILoggingFormatter, CCharSepLoggingFormatter, MT::CMutex > CharSepLoggingFormatterFactory;

/*-------------------------------------------------------------------------*/

/**
 *  The logging task of the log manager: at its end the log manager takes over what is still queued for it and the
 *  delivery, before the task does that by itself without the lock of the log manager
 */
class CLogManagerLoggingTask : public CLoggingTask
{
    public:

    CLogManagerLoggingTask( CLogManager& logManager, CILogger& loggerBackend )
        : CLoggingTask( loggerBackend )
        , m_logManager( logManager )
    {}

    virtual ~CLogManagerLoggingTask()
    {}

    protected:

    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_logManager.OnLoggingTaskEnded( *this );
        CLoggingTask::OnTaskEnded( task, wasForced );
    }

    private:

    CLogManager& m_logManager;
};

/*-------------------------------------------------------------------------*/

/** A change of the loggers handed to the logging thread, see CLogManager::ChangeLoggers() */
class CLogManagerLoggerChange : public CLoggingTask::CIWork
{
    public:

    CLogManagerLoggerChange( CLogManager& logManager, CLogManager::TLoggerChange change, CILogger* logger )
        : CLoggingTask::CIWork()
        , m_logManager( logManager )
        , m_change( change )
        , m_logger( logger )
    {}

    virtual void OnLoggingTaskWork( bool betweenMessages ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_logManager.ApplyLoggerChange( m_change, m_logger, !betweenMessages );
    }

    private:

    CLogManager& m_logManager;
    CLogManager::TLoggerChange m_change;
    CILogger* m_logger;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
static CAndroidSystemLogger androidSystemLogger;
#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ? */

static JsonLoggingFormatterFactory g_jsonLoggingFormatterFactory;
static BasicBracketLoggingFormatterFactory g_basicBracketLoggingFormatterFactory;
static CharSepLoggingFormatterFactory g_charSepLoggingFormatterFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CLogManager::CLogManager( void )
    : CORE::CObserver()
    , m_loggers( GUCEF_NEW CMultiLogger() )
    , m_nativeConsoleLogger( GUCEF_NULL )
    , m_nativeConsoleLoggerInOwnWindow( false )
    , m_nativeConsoleLoggerFormatAsConsoleUI( false )
    , m_userActionLogger( GUCEF_NULL )
    , m_loggingTask()
    , m_useLogThread( false )
    , m_bootstrapLog()
    , m_maxBootstrapLogEntries( DefaultMaxBootstrapLogEntries )
    , m_droppedBootstrapLogEntries( 0 )
    , m_busyLogging( false )
    , m_loggerWalkDepth( 0 )
    , m_redirectToLogQueue( false )
    , m_logFormatterFactory( false, false )
    , m_defaultLogFormatter()
    , m_threadBuffers()
    , m_pulseGenerator()
    , m_threadBuffersLock()
    , m_dataLock()
{GUCEF_TRACE;

    m_defaultLogFormatter = CCharSepLoggingFormatter::TypeName;
    m_logFormatterFactory.RegisterConcreteFactory( CBasicBracketLoggingFormatter::TypeName, &g_basicBracketLoggingFormatterFactory );
    m_logFormatterFactory.RegisterConcreteFactory( CJsonLoggingFormatter::TypeName, &g_jsonLoggingFormatterFactory );
    m_logFormatterFactory.RegisterConcreteFactory( CCharSepLoggingFormatter::TypeName, &g_charSepLoggingFormatterFactory );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    AddLogger( &androidSystemLogger);
    #endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ? */
}

/*-------------------------------------------------------------------------*/

CLogManager::~CLogManager()
{GUCEF_TRACE;

    // normally gone already, see CLoggingGlobal
    GUCEF_DELETE m_userActionLogger;
    m_userActionLogger = GUCEF_NULL;

    ClearLoggers();
    ClearLoggingFormatters();

    GUCEF_DELETE m_nativeConsoleLogger;
    m_nativeConsoleLogger = GUCEF_NULL;

    m_loggingTask.Unlink();

    GUCEF_DELETE m_loggers;
    m_loggers = GUCEF_NULL;

    // Clean up per-thread buffers
    TThreadBufferMap::iterator i = m_threadBuffers.begin();
    while ( i != m_threadBuffers.end() )
    {
        GUCEF_DELETE (*i).second;
        ++i;
    }
    m_threadBuffers.clear();
}

/*-------------------------------------------------------------------------*/

CThreadLogBuffers*
CLogManager::GetOrCreateThreadBuffers( TThreadId threadId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_threadBuffersLock );
    
    TThreadBufferMap::iterator i = m_threadBuffers.find( threadId );
    if ( i != m_threadBuffers.end() )
        return (*i).second;
    
    CThreadLogBuffers* buffers = GUCEF_NEW CThreadLogBuffers();
    PulseGeneratorPtr pulseGen = m_pulseGenerator;
    bool callerIsPulseGeneratorThread = pulseGen.IsNULL() ? false : (threadId == pulseGen->GetPulseDriverThreadId());
    buffers->SetThreadId( threadId, callerIsPulseGeneratorThread );
    m_threadBuffers[ threadId ] = buffers;
    return buffers;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetMaxBootstrapLogEntries( UInt32 maxEntries )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    m_maxBootstrapLogEntries = maxEntries;
}

/*-------------------------------------------------------------------------*/

UInt32
CLogManager::GetMaxBootstrapLogEntries( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return m_maxBootstrapLogEntries;
}

/*-------------------------------------------------------------------------*/

UInt32
CLogManager::GetBootstrapLogEntryCount( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return (UInt32) m_bootstrapLog.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CLogManager::GetDroppedBootstrapLogEntryCount( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return m_droppedBootstrapLogEntries;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::RedirectToBootstrapLogQueue( bool redirect )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    m_redirectToLogQueue = redirect;
    if ( redirect )
    {
        Log( LOG_SYSTEM, LOGLEVEL_NORMAL, "LogManager: Redirecting all log statements to the bootstrap log queue" );
    }
    else
    {
        Log( LOG_SYSTEM, LOGLEVEL_NORMAL, "LogManager: Turning off redirect of all log statements to the bootstrap log queue" );
        FlushBootstrapLogEntriesToLogs();
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::FlushBootstrapLogEntriesToLogs( void )
{GUCEF_TRACE;

    Log( LOG_SYSTEM, LOGLEVEL_NORMAL, "LogManager: Flushing all bootstrap log entries to the currently registered loggers" );

    FlushThreadStreamBuffers();

    MT::CObjectScopeLock lock( this );

    if ( m_loggers->GetLoggerCount() > 0 )
    {
        TBootstrapLogVector::iterator i = m_bootstrapLog.begin();
        while ( i != m_bootstrapLog.end() )
        {
            TBootstrapLogEntry& entry = (*i);
            Log( entry.logMsgType ,
                 entry.logLevel   ,
                 entry.logMessage ,
                 entry.threadId   ,
                 entry.timestamp  );

            ++i;
        }
        if ( m_droppedBootstrapLogEntries > 0 )
        {
            Log( LOG_SYSTEM, LOGLEVEL_NORMAL, "LogManager: " + UInt64ToString( m_droppedBootstrapLogEntries ) + " log entries were dropped while no logger took them and the bootstrap log was full" );
            m_droppedBootstrapLogEntries = 0;
        }
        FlushLogs();
        TBootstrapLogVector().swap( m_bootstrapLog );      // the memory goes too

        Log( LOG_SYSTEM, LOGLEVEL_NORMAL, "LogManager: Finished flushing all bootstrap log entries to the currently registered loggers" );
    }
    else
    {
        Log( LOG_ERROR, LOGLEVEL_NORMAL, "LogManager: Unable to flush bootstrap log entries since no loggers are currently registered" );
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::AddLogger( CILogger* loggerImp )
{GUCEF_TRACE;

    // Lock order: nothing is logged under the lock of the log manager. A log statement takes the lock of the thread
    // buffer map, and a thread that flushes the thread buffers takes the lock of the log manager to hand their entries
    // to the loggers: that would close a cycle with a thread that flushes
    if ( GUCEF_NULL != loggerImp )
    {
        ChangeLoggers( LOGGERS_ADD, loggerImp );
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "LogManager: Added logger" );
    }
    else
    {
        // Not an error: for example there is no console logger when there is no console to log to
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "LogManager: Null given for logger, nothing to add" );
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::RemoveLogger( CILogger* loggerImp )
{GUCEF_TRACE;

    // the lock order of AddLogger()
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "LogManager: Removing logger" );

    if ( GUCEF_NULL != loggerImp )
        ChangeLoggers( LOGGERS_REMOVE, loggerImp );
}

/*-------------------------------------------------------------------------*/

void
CLogManager::ChangeLoggers( TLoggerChange change, CILogger* logger )
{GUCEF_TRACE;

    CLoggingTaskBasePtr loggingTask;
    {
        MT::CObjectScopeLock lock( this );
        if ( m_loggingTask.IsNULL() )
        {
            // the loggers are called under this lock
            ApplyLoggerChange( change, logger, false );
            return;
        }
        loggingTask = m_loggingTask;
    }

    // The logging thread calls the loggers without this lock, and the delivery of a message takes no lock for them:
    // that thread makes the change itself, between two batches, and this one waits for it. Without this lock: the
    // logging thread takes it to make the change. On the logging thread itself (a logger that changes the loggers),
    // and once the task delivers no more, the change is made here at once
    CLogManagerLoggerChange work( *this, change, logger );
    loggingTask->RunOnTaskThread( work );
}

/*-------------------------------------------------------------------------*/

void
CLogManager::ApplyLoggerChange( TLoggerChange change, CILogger* logger, bool mayBeWhileLogging )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    // Either flag is only ever set by a thread that holds this lock: set, it is this thread, within a call to the
    // loggers that leads here (a logger that changes the loggers). That call goes on with the loggers as changed
    const bool whileLogging = mayBeWhileLogging || m_busyLogging || 0 != m_loggerWalkDepth;
    switch ( change )
    {
        case LOGGERS_ADD :
        {
            m_loggers->AddLogger( logger, whileLogging );
            break;
        }
        case LOGGERS_REMOVE :
        {
            m_loggers->RemoveLogger( logger, whileLogging );
            break;
        }
        case LOGGERS_CLEAR :
        {
            m_loggers->ClearLoggers( whileLogging );
            break;
        }
        default :
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::OnLoggingTaskEnded( CLoggingTask& loggingTask )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    // What is queued for the task is delivered first, here: messages are handed to the task under this lock, so
    // nothing logged meanwhile goes ahead of them. A message a logger makes meanwhile is dropped, as during any delivery
    const bool wasBusyLogging = m_busyLogging;
    m_busyLogging = true;
    loggingTask.CloseAndDeliverQueued();
    m_busyLogging = wasBusyLogging;

    if ( !m_loggingTask.IsNULL() && &loggingTask == m_loggingTask.GetPointerAlways() )
    {
        m_useLogThread = false;
        m_loggingTask.Unlink();
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetNativeConsoleLoggerEnabled( bool enabled )
{GUCEF_TRACE;

    if ( enabled == ( GUCEF_NULL != m_nativeConsoleLogger ) )
        return;

    if ( enabled )
    {
        m_nativeConsoleLogger = GUCEF_NEW CPlatformNativeConsoleLogger( m_nativeConsoleLoggerInOwnWindow );
        if ( GUCEF_NULL != m_nativeConsoleLogger->GetLogger() )
        {
            m_nativeConsoleLogger->GetLogger()->SetFormatAsConsoleUI( m_nativeConsoleLoggerFormatAsConsoleUI );
            AddLogger( m_nativeConsoleLogger->GetLogger() );
        }
    }
    else
    {
        if ( GUCEF_NULL != m_nativeConsoleLogger->GetLogger() )
            RemoveLogger( m_nativeConsoleLogger->GetLogger() );
        GUCEF_DELETE m_nativeConsoleLogger;
        m_nativeConsoleLogger = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsNativeConsoleLoggerEnabled( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_nativeConsoleLogger;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetNativeConsoleLoggerInOwnWindow( bool ownWindow )
{GUCEF_TRACE;

    if ( ownWindow == m_nativeConsoleLoggerInOwnWindow )
        return;
    m_nativeConsoleLoggerInOwnWindow = ownWindow;

    // an enabled logger is made again in the console asked for
    if ( IsNativeConsoleLoggerEnabled() )
    {
        SetNativeConsoleLoggerEnabled( false );
        SetNativeConsoleLoggerEnabled( true );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsNativeConsoleLoggerInOwnWindow( void ) const
{GUCEF_TRACE;

    return m_nativeConsoleLoggerInOwnWindow;
}

/*-------------------------------------------------------------------------*/

CIConsoleLogger*
CLogManager::GetNativeConsoleLogger( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_nativeConsoleLogger ? m_nativeConsoleLogger->GetLogger() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetNativeConsoleLoggerFormatAsConsoleUI( bool formatAsConsoleUI )
{GUCEF_TRACE;

    m_nativeConsoleLoggerFormatAsConsoleUI = formatAsConsoleUI;
    CIConsoleLogger* logger = GetNativeConsoleLogger();
    if ( GUCEF_NULL != logger )
        logger->SetFormatAsConsoleUI( formatAsConsoleUI );
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsNativeConsoleLoggerFormatAsConsoleUI( void ) const
{GUCEF_TRACE;

    return m_nativeConsoleLoggerFormatAsConsoleUI;
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::SetUserActionLogEnabled( bool enabled, const CString& filePath )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_userActionLogger )
    {
        if ( enabled && m_userActionLogger->GetFilePath() == RelativePath( filePath ) )
            return true;

        // what was logged so far goes to the file before the logger goes
        FlushLogs();
        RemoveLogger( m_userActionLogger );
        GUCEF_DELETE m_userActionLogger;
        m_userActionLogger = GUCEF_NULL;
    }
    if ( !enabled )
        return true;

    CUserActionLogger* logger = GUCEF_NEW CUserActionLogger( filePath );
    if ( !logger->IsOpen() )
    {
        GUCEF_DELETE logger;
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "LogManager: The user action log cannot be written to " << filePath );
        return false;
    }
    m_userActionLogger = logger;
    AddLogger( m_userActionLogger );

    // a log of what the user does has nothing to log when the user messages are not made
    SetUserLogEnabled( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetUserLogEnabled( bool enabled )
{GUCEF_TRACE;

    CLogStreamScope::SetUserLogEnabled( enabled );
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsUserLogEnabled( void ) const
{GUCEF_TRACE;

    return CLogStreamScope::IsUserLogEnabled();
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsUserActionLogEnabled( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_userActionLogger;
}

/*-------------------------------------------------------------------------*/

CString
CLogManager::GetUserActionLogFile( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_userActionLogger ? m_userActionLogger->GetFilePath() : CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::ClearLoggers( void )
{GUCEF_TRACE;

    // the lock order of AddLogger()
    ChangeLoggers( LOGGERS_CLEAR, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::AddLoggingFormatterFactory( const CString& name                    ,
                                         TLoggingFormatterFactory* formatterFac ,
                                         bool overrideDefault                   )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;

    MT::CObjectScopeLock lock( this );
    m_logFormatterFactory.RegisterConcreteFactory( name, formatterFac );

    if ( m_defaultLogFormatter.IsNULLOrEmpty() || overrideDefault )
        m_defaultLogFormatter = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::RemoveLoggingFormatterFactory( const CString& name )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    if ( m_logFormatterFactory.IsConstructible( name ) )
    {
        m_logFormatterFactory.UnregisterConcreteFactory( name );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::ClearLoggingFormatters( void )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    m_logFormatterFactory.UnregisterAllConcreteFactories();
}

/*-------------------------------------------------------------------------*/

TLoggingFormatterPtr
CLogManager::CreateLoggingFormatter( const CString& name )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return m_logFormatterFactory.Create( name );
}

/*-------------------------------------------------------------------------*/

TLoggingFormatterPtr
CLogManager::CreateDefaultLoggingFormatter( void )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return m_logFormatterFactory.Create( m_defaultLogFormatter );
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::SetDefaultLoggingFormatter( const CString& name )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;

    MT::CObjectScopeLock lock( this );
    if ( m_logFormatterFactory.IsConstructible( name ) )
    {
        m_defaultLogFormatter = name;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::IsLoggingEnabled( const TLogMsgType logMsgType ,
                               const Int32 logLevel         ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    bool retValue = m_loggers->IsLoggingEnabled( logMsgType, logLevel );
    return retValue;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetMinLogLevel( const Int32 logLevel )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    ++m_loggerWalkDepth;
    m_loggers->SetMinimalLogLevel( logLevel );
    --m_loggerWalkDepth;
}

/*-------------------------------------------------------------------------*/

Int32
CLogManager::GetMinLogLevel( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    return m_loggers->GetMinimalLogLevel();
}

/*-------------------------------------------------------------------------*/

/** Whether the last entry of the buffer is still being written: it does not end with the marker that closes one */
static bool
HasOpenLogEntry( const CVariantStream& stream )
{GUCEF_TRACE;

    const UInt32 dataSize = stream.GetDataSize();
    if ( 0 == dataSize )
        return false;

    CVariantStream marker;
    marker.WriteSegmentEnd();
    const UInt32 markerSize = marker.GetDataSize();
    return dataSize < markerSize ||
           0 != memcmp( stream.GetBuffer().GetConstBufferPtr( dataSize - markerSize ), marker.GetBuffer().GetConstBufferPtr(), markerSize );
}

/*-------------------------------------------------------------------------*/

/** Writes what every log entry starts with */
static void
WriteLogEntryHeader( CVariantStream& stream, const TLogMsgType logMsgType, const Int32 logLevel )
{GUCEF_TRACE;

    stream << static_cast< UInt8 >( logMsgType );
    stream << logLevel;
    // the operating system's id of the thread, for display; the buffers themselves go by MT::GetCurrentThreadID()
    stream << MT::GetCurrentThreadSystemID();
    stream << CTimestamp::NowUTCTime();
}

/*-------------------------------------------------------------------------*/

CLogStreamPtr
CLogManager::Log( const TLogMsgType logMsgType ,
                  const Int32 logLevel         )
{GUCEF_TRACE;

    // the user log is off: the caller gets a stream that goes nowhere, see CLogStreamScope
    if ( LOG_USER == logMsgType && !CLogStreamScope::IsUserLogEnabled() )
        return CLogStreamPtr();

    // Get or create per-thread buffers
    CThreadLogBuffers* buffers = GetOrCreateThreadBuffers( MT::GetCurrentThreadID() );
    
    if ( GUCEF_NULL != buffers )
    {
        CLogStreamPtr frontBuffer = buffers->GetFrontBuffer();
        if ( !frontBuffer.IsNULL() )
        {
            // This thread is in the middle of an entry, as when a function that logs is called to make an argument of a
            // log statement: written into the same buffer the two would be garbled. The new entry gets a stream of its
            // own, which goes to the loggers as soon as it is complete. A reference beyond the one of the buffers and
            // the one here is that of an entry being written (or delivered, whose last entry is complete)
            if ( frontBuffer.GetReferenceCount() > 2 && HasOpenLogEntry( frontBuffer->GetStream() ) )
            {
                CLogStreamTypedPtr ownStream = CLogStream::CreateSharedObj();
                ownStream->SetIsPulseGeneratorThread( true );
                WriteLogEntryHeader( ownStream->GetStream(), logMsgType, logLevel );
                return ownStream;
            }

            CVariantStream& stream = frontBuffer->GetStream();
            
            // Write log entry metadata at the start of this segment
            WriteLogEntryHeader( stream, logMsgType, logLevel );
            
            // Return stream for user to continue writing
            // Caller should use CLogStreamScope for automatic VOID marking
            return frontBuffer;
        }
    }
    return CLogStreamPtr();
}

/*-------------------------------------------------------------------------*/

void
CLogManager::Log( const TLogMsgType logMsgType ,
                  const Int32 logLevel         ,
                  const CString& logMessage    )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage, MT::GetCurrentThreadSystemID(), CTimestamp::NowUTCTime() );
}

/*-------------------------------------------------------------------------*/

void
CLogManager::Log( const TLogMsgType logMsgType ,
                  const Int32 logLevel         ,
                  const CString& logMessage    ,
                  const TSystemThreadId threadId        ,
                  const CTimestamp& timestamp  )
{GUCEF_TRACE;

    if ( LOG_USER == logMsgType && !CLogStreamScope::IsUserLogEnabled() )
        return;

    MT::CObjectScopeLock lock( this );

    // The loglevel must be such so that the message given falls under the global logging
    // cut off.
    // Additionally if a thread generates log message via logging logic then this
    // would result in a endless loop. To this end the "m_busyLogging" flag is used
    // if this flag is true then log messages will be dropped since the thread is within
    // the logger->Log() call and thus the message is generated due to the logging
    // activity itself.
    if ( !m_busyLogging )
    {
        if ( m_loggers->GetLoggerCount() > 0  && !m_redirectToLogQueue )
        {
            m_busyLogging = true;
            if ( m_useLogThread )
            {
                m_loggingTask->Log( logMsgType ,
                                    logLevel   ,
                                    logMessage ,
                                    threadId   ,
                                    timestamp  );
            }
            else
            {
                m_loggers->Log( logMsgType ,
                                logLevel   ,
                                logMessage ,
                                threadId   ,
                                timestamp  );
            }
            m_busyLogging = false;
        }
        else
        {
            // We do not have any loggers yet so we will add the log entry to
            // the bootstrap log
            TBootstrapLogEntry entry;
            entry.logLevel = logLevel;
            entry.logMsgType = logMsgType;
            entry.logMessage = logMessage;
            entry.threadId = threadId;
            entry.timestamp = timestamp;
            if ( m_bootstrapLog.size() < m_maxBootstrapLogEntries )
                m_bootstrapLog.push_back( entry );
            else
                ++m_droppedBootstrapLogEntries;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::Log( const TLogMsgType logMsgType     ,
                  const Int32 logLevel             ,
                  const CVariantStream& logMessage )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage, MT::GetCurrentThreadSystemID(), CTimestamp::NowUTCTime() );
}

/*-------------------------------------------------------------------------*/

void
CLogManager::Log( const TLogMsgType logMsgType     ,
                  const Int32 logLevel             ,
                  const CVariantStream& logMessage ,
                  const TSystemThreadId threadId   ,
                  const CTimestamp& timestamp      )
{GUCEF_TRACE;

    if ( LOG_USER == logMsgType && !CLogStreamScope::IsUserLogEnabled() )
        return;

    MT::CObjectScopeLock lock( this );

    if ( !m_busyLogging )
    {
        if ( m_loggers->GetLoggerCount() > 0  && !m_redirectToLogQueue )
        {
            m_busyLogging = true;
            if ( m_useLogThread )
            {
                m_loggingTask->Log( logMsgType ,
                                    logLevel   ,
                                    logMessage ,
                                    threadId   ,
                                    timestamp  );
            }
            else
            {
                m_loggers->Log( logMsgType ,
                                logLevel   ,
                                logMessage ,
                                threadId   ,
                                timestamp  );
            }
            m_busyLogging = false;
        }
        else
        {
            // For bootstrap log, convert CVariantStream to string
            TBootstrapLogEntry entry;
            entry.logLevel = logLevel;
            entry.logMsgType = logMsgType;
            entry.logMessage = logMessage.ToString();
            entry.threadId = threadId;
            entry.timestamp = timestamp;
            if ( m_bootstrapLog.size() < m_maxBootstrapLogEntries )
                m_bootstrapLog.push_back( entry );
            else
                ++m_droppedBootstrapLogEntries;
        }
    }
}

/*-------------------------------------------------------------------------*/

const CString&
CLogManager::GetLogMsgTypeString( const TLogMsgType logMsgType )
{GUCEF_TRACE;

    switch ( logMsgType )
    {
        case LOG_ERROR :
        {
            static CString typeStr = "ERROR";
            return typeStr;
        }
        case LOG_WARNING :
        {
            static CString typeStr = "WARNING";
            return typeStr;
        }
        case LOG_STANDARD :
        {
            static CString typeStr = "STANDARD";
            return typeStr;
        }
        case LOG_USER :
        {
            static CString typeStr = "USER";
            return typeStr;
        }
        case LOG_SYSTEM :
        {
            static CString typeStr = "SYSTEM";
            return typeStr;
        }
        case LOG_DEV :
        {
            static CString typeStr = "DEV";
            return typeStr;
        }
        case LOG_DEBUG :
        {
            static CString typeStr = "DEBUG";
            return typeStr;
        }
        case LOG_SERVICE :
        {
            static CString typeStr = "SERVICE";
            return typeStr;
        }
        case LOG_PROTECTED :
        {
            static CString typeStr = "PROTECTED";
            return typeStr;
        }
        case LOG_CALLSTACK :
        {
            static CString typeStr = "CALLSTACK";
            return typeStr;
        }
        case LOG_EXCEPTION :
        {
            static CString typeStr = "EXCEPTION";
            return typeStr;
        }
        case LOG_CONSOLE :
        {
            static CString typeStr = "CONSOLE";
            return typeStr;
        }
        default :
        {
            static CString typeStr = "";
            return typeStr;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLogManager::FlushLogs( void )
{GUCEF_TRACE;

    FlushThreadStreamBuffers();

    MT::CObjectScopeLock lock( this );
    if ( m_useLogThread )
    {
        m_loggingTask->FlushLog();
    }
    else
    {
        ++m_loggerWalkDepth;
        m_loggers->FlushLog();
        --m_loggerWalkDepth;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CLogManager::FlushThreadStreamBuffer( CLogStreamPtr buffer )
{GUCEF_TRACE;

    if ( buffer.IsNULL() )
        return 0;

    // Successfully swapped - now drain the back buffer, nothing to do (nor to allocate) when nothing was logged
    CVariantStream& stream = buffer->GetStream();
    if ( 0 == stream.GetDataSize() )
        return 0;
    
    // Process all segments in the buffer
    stream.ResetReadPosition();
    CVariantStream segmentStream;
    
    UInt32 flushedCount = 0;
    while ( stream.ReadNextSegment( segmentStream ) )
    {
        // Read the metadata we wrote at segment start
        UInt8 logMsgTypeVal = 0;
        Int32 logLevel = 0;
        TSystemThreadId threadId = 0;    /* written as MT::GetCurrentThreadSystemID() gives it */
        CTimestamp timestamp;
        
        segmentStream >> logMsgTypeVal;
        segmentStream >> logLevel;
        segmentStream >> threadId;
        segmentStream >> timestamp;
        
        TLogMsgType logMsgType = static_cast< TLogMsgType >( logMsgTypeVal );
        
        // The remainder of the segment is the log message content
        // Send the entire segment stream to the loggers
        Log( logMsgType, logLevel, segmentStream, threadId, timestamp );
        ++flushedCount;
    }
    stream.Clear();
    return flushedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CLogManager::FlushThreadStreamBuffers( void )
{GUCEF_TRACE;

    // Lock order: the lock of the log manager, then the lock of the thread buffer map, then the locks of the thread
    // buffers (CThreadLogBuffers). The lock of the log manager is taken first because the entries of the buffers are
    // handed to the loggers under it: taken only once the map lock is held, it would close a cycle with a thread that
    // logs under the lock of the log manager (that log takes the map lock). The map lock is held while the buffers
    // are drained: it keeps another flush from swapping a buffer this one still drains, and it holds up the threads
    // that log meanwhile, so that a flush does not chase a thread that logs faster than the loggers take it
    MT::CObjectScopeLock lock( this );
    MT::CScopeMutex mapLock( m_threadBuffersLock );

    UInt32 flushedCount = 0;
    
    TThreadBufferMap::iterator i = m_threadBuffers.begin();
    while ( i != m_threadBuffers.end() )
    {
        CThreadLogBuffers* threadBuffers = (*i).second;
        if ( GUCEF_NULL != threadBuffers )
        {
            // Try to swap and get the back buffer for draining
            // This will only succeed if the front buffer is not in use
            CLogStreamPtr backBuffer = threadBuffers->TrySwapAndGetBackBuffer();
            if ( !backBuffer.IsNULL() )
            {
                FlushThreadStreamBuffer( backBuffer );
                ++flushedCount;
            }
            // else: front buffer in use, skip this thread buffer for now
        }
        ++i;
    }
    
    return flushedCount;
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::SetPulseGenerator( PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    if ( pulseGenerator.IsNULL() )
        return false;

    // The pulse generator is kept under the lock of the thread buffer map, under which GetOrCreateThreadBuffers()
    // reads it. The subscription is made without the lock of the log manager: a pulse flushes the thread buffers
    // under the notification lock of the pulse generator, and the flush takes the lock of the log manager
    {
        MT::CScopeMutex mapLock( m_threadBuffersLock );
        m_pulseGenerator = pulseGenerator;
    }

    CLogManager::TEventCallback callback( this, &CLogManager::OnPulseCycle );
    SubscribeTo( pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent ,
                 callback                          );

    TThreadId threadIdOfDriver = pulseGenerator->GetPulseDriverThreadId();

    MT::CScopeMutex mapLock( m_threadBuffersLock );

    TThreadBufferMap::iterator i = m_threadBuffers.begin();
    while ( i != m_threadBuffers.end() )
    {
        TThreadId entryForThreadId = (*i).first;
        CThreadLogBuffers* threadBuffers = (*i).second;
        if ( GUCEF_NULL != threadBuffers )
        {
            threadBuffers->SetThreadId( entryForThreadId, entryForThreadId == threadIdOfDriver );
        }
        ++i;    
    }

    return true;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::SetUseLoggingThread( bool useLogThread )
{GUCEF_TRACE;

    // The task is started and stopped without the lock of the log manager: the thread pool takes locks of its own and
    // logs under them, see AddLogger()
    MT::CObjectScopeLock lock( this );
    if ( useLogThread == m_useLogThread )
        return;

    if ( useLogThread )
    {
        // The task takes the messages from now on; it delivers them once its thread runs. A logger change made before
        // that waits for it too
        CLoggingTaskPtr loggingTask( GUCEF_NEW CLogManagerLoggingTask( *this, *m_loggers ) );
        m_loggingTask = loggingTask;
        m_useLogThread = true;
        lock.EarlyUnlock();

        if ( !CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->StartTaskWithConsumer( loggingTask, GUCEF_NULL ).HasAFuture() )
        {
            // never ran: what was handed to it is delivered here and the log manager delivers again
            OnLoggingTaskEnded( *loggingTask );
        }
    }
    else
    {
        // The task delivers what was handed to it and ends. At its end the log manager takes over the delivery
        // (OnLoggingTaskEnded()), until then the task delivers. The logging thread itself cannot wait for its end
        CLoggingTaskBasePtr loggingTask = m_loggingTask;
        lock.EarlyUnlock();

        if ( loggingTask->IsTaskThread() )
        {
            CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->RequestTaskToStop( loggingTask->GetCurrentTaskId(), false );
            return;
        }
        CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->RequestTaskToStop( loggingTask->GetCurrentTaskId(), true );

        // The thread of the task ended, or it never got to run the task (then OnTaskEnded() never comes): the log
        // manager takes over now unless the task still runs (a stop that is slower than the wait for it), whose end
        // does that. Taken over before it ran, the task never starts any more
        if ( !loggingTask->IsRunning() )
            OnLoggingTaskEnded( *loggingTask );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLogManager::GetUseLoggingThread( void ) const
{GUCEF_TRACE;

    return m_useLogThread;
}

/*-------------------------------------------------------------------------*/

void
CLogManager::OnPulseCycle( CORE::CNotifier* notifier    ,
                           const CORE::CEvent& eventId  ,
                           CORE::CICloneable* eventData )
{GUCEF_TRACE;
                      
    FlushThreadStreamBuffers();    
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CLogManager::AsLockable( void ) const
{GUCEF_TRACE;

    return this;
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CLogManager::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;

    return m_dataLock.Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CLogManager::Unlock( void ) const
{GUCEF_TRACE;

    return m_dataLock.Unlock();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
