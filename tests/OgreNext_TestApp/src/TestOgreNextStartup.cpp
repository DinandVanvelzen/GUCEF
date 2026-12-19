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

#include <typeinfo>
#include <string.h>

#include "OgreArchiveManager.h"
#include "OgreWindow.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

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

#include "TestOgreNextStartup.h"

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

/** The names of the entries of the working directory, to see whether OgreNext made a file there */
static void
GetWorkDirEntries( GUCEF::CORE::CString::StringSet& entries )
{GUCEF_TRACE;

    GUCEF::CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( GUCEF::CORE::RelativePath( "$CURWORKDIR$" ) ) )
    {
        do
        {
            entries.insert( iterator.GetResourceName() );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
}

/*-------------------------------------------------------------------------*/

/** Waits for the streaming thread of OgreNext to report that it started */
static bool
WaitForStartedThread( CEnvironment& env )
{GUCEF_TRACE;

    for ( int i=0; i<500; ++i )
    {
        if ( env.GetThreadListener().GetStartedCount() > 0 )
            return true;
        GUCEF::MT::ThreadDelay( 10 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformStartupTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Startup" );

    GUCEF::CORE::CString::StringSet entriesBefore;
    GetWorkDirEntries( entriesBefore );

    GUCEF_TESTFW_TESTCASE( "T1: start-up without files: LogManager, Root with the ABI cookie, NULL render system, initialise" )
        try
        {
            env.SetThreadListener();
            env.CreateLogManager();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetLogManager() );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetLogManager()->getDefaultLog() );

            env.CreateRoot();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetRoot() );
            GUCEF_TESTFW_ASSERT_TRUE( env.GetRoot() == Ogre::Root::getSingletonPtr() );

            // OgreNext reads no files by itself: no archive factory of the file system or of zip files
            Ogre::ArchiveManager& archiveManager = Ogre::ArchiveManager::getSingleton();
            GUCEF_TESTFW_ASSERT_FALSE( archiveManager.hasArchiveFactory( "FileSystem" ) );
            GUCEF_TESTFW_ASSERT_FALSE( archiveManager.hasArchiveFactory( "Zip" ) );
            GUCEF_TESTFW_ASSERT_FALSE( archiveManager.hasArchiveFactory( "EmbeddedZip" ) );

            env.CreateRenderSystem();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetRenderSystem() );
            Ogre::RenderSystem* renderSystem = env.GetRoot()->getRenderSystemByName( "NULL Rendering Subsystem" );
            GUCEF_TESTFW_ASSERT_TRUE( renderSystem == env.GetRenderSystem() );
            env.GetRoot()->setRenderSystem( renderSystem );
            GUCEF_TESTFW_ASSERT_TRUE( renderSystem == env.GetRoot()->getRenderSystem() );

            // the NULL render system makes a window object and no real window: no window system is needed
            Ogre::Window* window = env.GetRoot()->initialise( true );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != window );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetRenderSystem()->getVaoManager() );

            env.CreateGpuProgramManager();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != Ogre::GpuProgramManager::getSingletonPtr() );

            env.AddArchiveFactory();
            GUCEF_TESTFW_ASSERT_TRUE( archiveManager.hasArchiveFactory( env.GetArchiveType() ) );

            // OgreNext logged through the listener of the test
            GUCEF_TESTFW_ASSERT_TRUE( env.GetLogListener().GetMessageCount() > 0 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T1: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T1: no file was made in the working directory" )
        try
        {
            GUCEF::CORE::CString::StringSet entriesAfter;
            GetWorkDirEntries( entriesAfter );
            GUCEF_TESTFW_ASSERT_TRUE( entriesBefore == entriesAfter );
            if ( entriesBefore != entriesAfter )
            {
                for ( GUCEF::CORE::CString::StringSet::const_iterator i = entriesAfter.begin(); i != entriesAfter.end(); ++i )
                {
                    if ( entriesBefore.end() == entriesBefore.find( *i ) )
                    {
                        GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T1: new entry in the working directory: " << (*i) );
                    }
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T2: the ABI cookie of this build is accepted and one that differs is not" )
        try
        {
            // the Root of T1 was made with the cookie, and it is still there
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != env.GetRoot() );
            const Ogre::AbiCookie cookie = Ogre::generateAbiCookie();
            GUCEF_TESTFW_ASSERT_TRUE( Ogre::testAbiCookie( cookie, false ) );

            // OgreNext logs the mismatch as an error, which is what this checks for
            Ogre::AbiCookie other = cookie;
            other.val[ 0 ] ^= 0x5Aull;
            GUCEF_TESTFW_ASSERT_FALSE( Ogre::testAbiCookie( other, false ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T2: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T3: the streaming thread of the TextureGpuManager was reported to the thread listener" )
        try
        {
            GUCEF_TESTFW_ASSERT_TRUE( WaitForStartedThread( env ) );
            GUCEF_TESTFW_ASSERT_TRUE( env.GetThreadListener().GetStartedCount() >= 1 );
            // the thread has not stopped as long as the Root exists
            GUCEF_TESTFW_ASSERT_TRUE( 0 == env.GetThreadListener().GetStoppingCount() );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T9: the C++ namespace of the engine is OgreNext" )
        try
        {
            // GCC and Clang mangle N8OgreNext4RootE, MSVC names it class OgreNext::Root
            const char* name = typeid( Ogre::Root ).name();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != name && GUCEF_NULL != strstr( name, "OgreNext" ) );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == strstr( name, "Ogre::" ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
