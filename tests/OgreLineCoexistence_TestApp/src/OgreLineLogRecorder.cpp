/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#include "OgreLineLogRecorder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreLineLogRecorder::COgreLineLogRecorder( void )
    : CORE::CILogger()
    , m_messages()
    , m_lock()
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
}

/*-------------------------------------------------------------------------*/

COgreLineLogRecorder::~COgreLineLogRecorder()
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
COgreLineLogRecorder::Find( const CORE::CString& text, const CORE::CString& otherText )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
    MT::CScopeMutex lock( m_lock );

    CORE::CString::StringVector found;
    for ( UInt32 i=0; i<(UInt32) m_messages.size(); ++i )
    {
        if ( m_messages[ i ].HasSubstr( text, true ) >= 0 && ( otherText.IsNULLOrEmpty() || m_messages[ i ].HasSubstr( otherText, true ) >= 0 ) )
            found.push_back( m_messages[ i ] );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreLineLogRecorder::Count( const CORE::CString& text, const CORE::CString& otherText )
{GUCEF_TRACE;

    return (UInt32) Find( text, otherText ).size();
}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_messages.push_back( logMessage );
}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage, threadId, timestamp );
}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::FlushLog( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreLineLogRecorder::SetMinimalLogLevel( const Int32 logLevel )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
COgreLineLogRecorder::GetMinimalLogLevel( void ) const
{GUCEF_TRACE;

    return CORE::LOGLEVEL_EVERYTHING;
}

/*-------------------------------------------------------------------------*/
