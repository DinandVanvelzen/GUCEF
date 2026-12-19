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

#ifndef GUCEF_OGRENEXT_TESTAPP_CLOGLISTENER_H
#define GUCEF_OGRENEXT_TESTAPP_CLOGLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreLog.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_ETYPES_H
#include "gucefMT_ETypes.h"
#define GUCEF_MT_ETYPES_H
#endif /* GUCEF_MT_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  Forwards what OgreNext logs to GUCEF logging. It is added to the default log of the LogManager, which is made
 *  without a log file.
 */
class CLogListener : public Ogre::LogListener
{
    public:

    CLogListener( void );

    virtual ~CLogListener() GUCEF_VIRTUAL_OVERRIDE;

    virtual void messageLogged( const Ogre::String& message ,
                                Ogre::LogMessageLevel level ,
                                bool maskDebug              ,
                                const Ogre::String& logName ,
                                bool& skipThisMessage       ) GUCEF_VIRTUAL_OVERRIDE;

    /** How many messages arrived */
    GUCEF::UInt32 GetMessageCount( void ) const;

    /** Starts counting the messages that hold the text, and sets that count to 0. An empty text stops the counting */
    void WatchFor( const GUCEF::CORE::CString& text );

    /** How many messages that hold the text of WatchFor() arrived since that call */
    GUCEF::UInt32 GetWatchedMessageCount( void ) const;

    private:

    CLogListener( const CLogListener& src );
    CLogListener& operator=( const CLogListener& src );

    private:

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::UInt32 m_messageCount;
    GUCEF::CORE::CString m_watchedText;
    GUCEF::UInt32 m_watchedMessageCount;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CLOGLISTENER_H ? */
