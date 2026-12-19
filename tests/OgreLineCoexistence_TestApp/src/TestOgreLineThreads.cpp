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

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineProbe.h"
#include "OgreNextSupportEntries.h"
#include "TestOgreLineThreads.h"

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

/** The thread pool of the work queue that the glue of Ogre 1.x puts on the task manager */
const char* const OgreWorkPoolName = "OgreWork";

const UInt32 SceneManagerWorkerCount = 2;

}

/*-------------------------------------------------------------------------*/

void
PerformThreadTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.Threads" );

    GUCEF_TESTFW_TESTCASE( "T3 Threads: the two workers of an OgreNext scene manager are threads of the task manager next to the Ogre 1.x line, and none is left when the scene manager and the Root are gone" )
        try
        {
            ASSERT_TRUE( 0 == CountOgreNextThreads() );
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRENEXT ) );

            // the Ogre 1.x work queue starts with the first window of its Root: with none, it has no pool and no thread of OgreNext exists
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool( OgreWorkPoolName ).IsNULL() );
            ASSERT_TRUE( 0 == CountOgreNextThreads() );

            // a scene manager needs a render system: the NULL render system draws nothing and needs no display
            COgreNextSupportEntries support;
            ASSERT_TRUE( support.Attach() );
            ASSERT_TRUE( LoadOgreNextNullPlugins() );
            ASSERT_TRUE( support.InitialiseRoot() );

            COgreLineProbe ogreNext( OGRELINE_OGRENEXT );
            ASSERT_TRUE( ogreNext.Attach() );

            // a scene manager draws on the internal resource group and the HLMS, which exist with the first window
            ASSERT_TRUE( GUCEF_NULL != ogreNext.CreateRenderWindow( 64, 64 ) );
            ASSERT_TRUE( support.RegisterHlms() );

            // the texture streaming thread of the Root exists since the first window and is registered too
            ASSERT_TRUE( WaitForOgreNextThreads( 1 ) );
            const UInt32 streamingThreads = CountOgreNextThreads();

            void* sceneManager = ogreNext.CreateSceneManager( SceneManagerWorkerCount );
            ASSERT_TRUE( GUCEF_NULL != sceneManager );
            ASSERT_TRUE( WaitForOgreNextThreads( streamingThreads + SceneManagerWorkerCount ) );

            if ( GUCEF_NULL != sceneManager )
                ogreNext.DestroySceneManager( sceneManager );
            ASSERT_TRUE( WaitForOgreNextThreads( streamingThreads ) );

            // a scene manager that is still there when the Root goes does not leave its threads behind
            sceneManager = ogreNext.CreateSceneManager( SceneManagerWorkerCount );
            ASSERT_TRUE( GUCEF_NULL != sceneManager );
            ASSERT_TRUE( WaitForOgreNextThreads( streamingThreads + SceneManagerWorkerCount ) );
            ogreNext.Detach();
            support.Detach();
            ASSERT_TRUE( UnloadOgreNextNullPlugins() );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRENEXT ) );
            ASSERT_TRUE( WaitForOgreNextThreads( 0 ) );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRE1X ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
