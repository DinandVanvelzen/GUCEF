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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestOgreNextShutdown.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformShutdownTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Shutdown" );

    GUCEF_TESTFW_TESTCASE( "T7: Root, render system and LogManager are deleted, every thread that was started has stopped" )
        try
        {
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetRoot() );
            const GUCEF::UInt32 started = env.GetThreadListener().GetStartedCount();
            GUCEF_TESTFW_ASSERT_TRUE( started >= 1 );

            env.DestroyRoot();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            env.DestroyRenderSystem();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == env.GetRenderSystem() );
            env.DestroyLogManager();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == Ogre::LogManager::getSingletonPtr() );

            // the threads are joined when the managers that made them are deleted
            GUCEF_TESTFW_ASSERT_TRUE( started == env.GetThreadListener().GetStartedCount() );
            GUCEF_TESTFW_ASSERT_TRUE( env.GetThreadListener().GetStartedCount() == env.GetThreadListener().GetStoppingCount() );
            env.ClearThreadListener();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T7: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
