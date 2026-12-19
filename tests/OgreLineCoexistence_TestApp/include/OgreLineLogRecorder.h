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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINELOGRECORDER_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINELOGRECORDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Keeps the text of every message that is logged while it exists */
class COgreLineLogRecorder : public GUCEF::CORE::CILogger
{
    public:

    COgreLineLogRecorder( void );

    virtual ~COgreLineLogRecorder() GUCEF_VIRTUAL_OVERRIDE;

    /** The recorded messages that contain all the given texts, once the logs on their way are delivered */
    GUCEF::CORE::CString::StringVector Find( const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& otherText = GUCEF::CORE::CString::Empty );

    /** The number of recorded messages that contain all the given texts */
    GUCEF::UInt32 Count( const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& otherText = GUCEF::CORE::CString::Empty );

    virtual void Log( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CString& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Log( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CVariantStream& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void LogWithoutFormatting( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CString& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void LogWithoutFormatting( const GUCEF::CORE::TLogMsgType logMsgType, const GUCEF::Int32 logLevel, const GUCEF::CORE::CVariantStream& logMessage, const GUCEF::TSystemThreadId threadId, const GUCEF::CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMinimalLogLevel( const GUCEF::Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreLineLogRecorder( const COgreLineLogRecorder& src );                /**< not implemented */
    COgreLineLogRecorder& operator=( const COgreLineLogRecorder& src );     /**< not implemented */

    private:

    GUCEF::CORE::CString::StringVector m_messages;
    GUCEF::MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINELOGRECORDER_H ? */
