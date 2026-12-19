/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CLogListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLogListener::CLogListener( void )
    : Ogre::LogListener()
    , m_lock()
    , m_messageCount( 0 )
    , m_watchedText()
    , m_watchedMessageCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLogListener::~CLogListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLogListener::messageLogged( const Ogre::String& message ,
                             Ogre::LogMessageLevel level ,
                             bool maskDebug              ,
                             const Ogre::String& logName ,
                             bool& skipThisMessage       )
{GUCEF_TRACE;

    {
        GUCEF::MT::CScopeMutex lock( m_lock );
        ++m_messageCount;
        if ( !m_watchedText.IsNULLOrEmpty() && GUCEF::CORE::CString( message.c_str() ).HasSubstr( m_watchedText ) > -1 )
            ++m_watchedMessageCount;
    }

    if ( Ogre::LML_CRITICAL == level )
    {
        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "OgreNext: " << message.c_str() );
    }
    else
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "OgreNext: " << message.c_str() );
    }
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CLogListener::GetMessageCount( void ) const
{GUCEF_TRACE;

    GUCEF::MT::CScopeMutex lock( m_lock );
    return m_messageCount;
}

/*-------------------------------------------------------------------------*/

void
CLogListener::WatchFor( const GUCEF::CORE::CString& text )
{GUCEF_TRACE;

    GUCEF::MT::CScopeMutex lock( m_lock );
    m_watchedText = text;
    m_watchedMessageCount = 0;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CLogListener::GetWatchedMessageCount( void ) const
{GUCEF_TRACE;

    GUCEF::MT::CScopeMutex lock( m_lock );
    return m_watchedMessageCount;
}

}

/*-------------------------------------------------------------------------*/
