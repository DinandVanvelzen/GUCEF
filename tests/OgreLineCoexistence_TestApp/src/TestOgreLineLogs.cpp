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

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineLogRecorder.h"
#include "TestOgreLineLogs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

namespace {

/** The first message that every Root writes to its log when it is made */
const char* const RootStartMessage = "*-*-* OGRE Initialising";

/** The names of the files that the logs and the configuration of the engines make by default */
const char* const DefaultEngineFileNames[] = { "Ogre.log", "OgreNext.log", "OgreGucef", "ogre.cfg", "plugins.cfg", "plugins_d.cfg" };

}

/*-------------------------------------------------------------------------*/

void
PerformLogTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.Logs" );

    GUCEF_TESTFW_TESTCASE( "T2 Logs: the messages of both lines arrive in the GUCEF log with the prefix Ogre: and the prefix OgreNext:, and no log file is written" )
        try
        {
            COgreLineLogRecorder recorder;

            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( 1 == recorder.Count( CORE::CString( "Ogre: " ) + RootStartMessage ) );
            ASSERT_TRUE( 0 == recorder.Count( CORE::CString( "OgreNext: " ) + RootStartMessage ) );

            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRENEXT ) );
            ASSERT_TRUE( 1 == recorder.Count( CORE::CString( "Ogre: " ) + RootStartMessage ) );
            ASSERT_TRUE( 1 == recorder.Count( CORE::CString( "OgreNext: " ) + RootStartMessage ) );

            // a message of a line carries the prefix of that line once
            const CORE::CString::StringVector ogre1xMessages = recorder.Find( CORE::CString( "Ogre: " ) + RootStartMessage );
            const CORE::CString::StringVector ogreNextMessages = recorder.Find( CORE::CString( "OgreNext: " ) + RootStartMessage );
            ASSERT_TRUE( 1 == ogre1xMessages.size() && ogre1xMessages[ 0 ].HasSubstr( "OgreNext: " ) < 0 );
            ASSERT_TRUE( 1 == ogreNextMessages.size() );

            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRENEXT ) );

            for ( size_t i=0; i<sizeof( DefaultEngineFileNames ) / sizeof( DefaultEngineFileNames[ 0 ] ); ++i )
                ASSERT_FALSE( CORE::FileExists( DefaultEngineFileNames[ i ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
