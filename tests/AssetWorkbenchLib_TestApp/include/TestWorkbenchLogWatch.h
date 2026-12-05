/*
 *  AssetWorkbenchLib_TestApp: tests of the AssetWorkbenchLib module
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLOGWATCH_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLOGWATCH_H

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

namespace GUCEF {
namespace ASSETWORKBENCH {

/**
 *  Keeps the errors and the warnings that are logged while it is attached to the log manager, from any thread, so that the part of a test that
 *  is a happy path can say that nothing went wrong in it. What a step that fails on purpose logs is taken away with Expect() once that step is over.
 */
class CLogProblemWatch : public CORE::CILogger
{
    public:

    CLogProblemWatch( void )
        : CORE::CILogger()
        , m_problems()
        , m_lock()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
    }

    virtual ~CLogProblemWatch() GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    /** Forgets what was logged until now */
    void Clear( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        m_problems.clear();
    }

    /** Takes the problems whose text has the words away, because the step that was just done is the one that was to log them; returns how many there were */
    UInt32 Expect( const CORE::CString& words )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        UInt32 taken = 0;
        CORE::CString::StringVector kept;
        for ( size_t i=0; i<m_problems.size(); ++i )
        {
            if ( m_problems[ i ].HasSubstr( words, true ) >= 0 )
                ++taken;
            else
                kept.push_back( m_problems[ i ] );
        }
        m_problems = kept;
        return taken;
    }

    /** How many errors and warnings were logged since Clear() and not taken away */
    UInt32 GetProblemCount( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        return (UInt32) m_problems.size();
    }

    /** Says what was logged, to the log as standard messages; true when nothing was */
    bool ReportProblems( const char* where )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        CORE::CString::StringVector problems;
        {
            MT::CScopeMutex lock( m_lock );
            problems = m_problems;
        }
        for ( size_t i=0; i<problems.size(); ++i )
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "LogProblemWatch (" << where << "): " << problems[ i ] );
        return problems.empty();
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CORE::LOG_ERROR != logMsgType && CORE::LOG_WARNING != logMsgType )
            return;
        MT::CScopeMutex lock( m_lock );
        m_problems.push_back( ( CORE::LOG_ERROR == logMsgType ? CORE::CString( "ERROR " ) : CORE::CString( "WARNING " ) ) + logMessage );
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    CLogProblemWatch( const CLogProblemWatch& src );
    CLogProblemWatch& operator=( const CLogProblemWatch& src );

    CORE::CString::StringVector m_problems;
    MT::CMutex m_lock;
};

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTWORKBENCHLOGWATCH_H ? */
