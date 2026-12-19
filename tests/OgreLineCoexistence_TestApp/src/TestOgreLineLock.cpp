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
#include "OgreNextEntryScope.h"
#include "OgreNextSupportEntries.h"
#include "TestOgreLineLock.h"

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

/** How long the task holds the lock when the test does not release it, in milliseconds */
const UInt32 WorkDurationInMs = 300;

/** The longest the task holds the lock when the test releases it, in milliseconds */
const UInt32 HeldTimeoutInMs = 10000;

/** The state of the task that holds the lock: 0 not started, 1 holds the lock, 2 released it */
MT::CTAtomic< UInt32 > g_holderState( 0 );

/** Set by the test to let a task that waits for it release the lock */
MT::CTAtomic< UInt32 > g_releaseHolder( 0 );

/** The parts of the test application that the task uses, set by the test before it starts the task */
COgreLineProbe* g_ogreNext = GUCEF_NULL;
COgreNextSupportEntries* g_scopes = GUCEF_NULL;
bool g_holdUntilReleased = false;

/** The recording listener: the order in which the task and the frame did what */
MT::CMutex g_eventLock;
GUCEF::vector< CORE::CString > g_events;

/*-------------------------------------------------------------------------*/

void
RecordEvent( const CORE::CString& event )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_eventLock );
    g_events.push_back( event );
}

/*-------------------------------------------------------------------------*/

/** The index of the event in the record, -1 when it is not there */
Int32
IndexOfEvent( const CORE::CString& event )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_eventLock );
    for ( size_t i=0; i<g_events.size(); ++i )
        if ( g_events[ i ] == event )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
ClearEvents( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_eventLock );
    g_events.clear();
}

/*-------------------------------------------------------------------------*/

/** A task of a pool thread that takes the line lock and works on the mesh manager of OgreNext, as the threads that cook and prepare assets do */
class CLineLockWorkTask : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CLineLockWorkTask( void ) : CORE::CTaskConsumer() {}
    virtual ~CLineLockWorkTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        {
            COgreNextEntryScope lock( *g_scopes, COgreNextEntryScope::KIND_LINELOCKSCOPE );
            RecordEvent( "work-begin" );
            g_holderState.Store( 1 );

            UInt32 held = 0;
            while ( held < ( g_holdUntilReleased ? HeldTimeoutInMs : WorkDurationInMs ) && !( g_holdUntilReleased && 0 != g_releaseHolder.Load() ) )
            {
                g_ogreNext->RemoveAllMeshResources();
                MT::ThreadDelay( 5 );
                held += 5;
            }
            RecordEvent( "work-end" );
        }
        g_holderState.Store( 2 );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }
};

const CORE::CString CLineLockWorkTask::TaskType = "GUCEF::OgreLineCoexistence::TestLineLockWorkTask";

typedef CORE::CTFactory< CORE::CTaskConsumer, CLineLockWorkTask, MT::CMutex > TLineLockWorkTaskFactory;

/*-------------------------------------------------------------------------*/

/** Waits until the task holds the lock, false when it does not */
bool
WaitForHolder( void )
{GUCEF_TRACE;

    for ( UInt32 waited=0; waited<10000; waited+=2 )
    {
        if ( 1 == g_holderState.Load() )
            return true;
        MT::ThreadDelay( 2 );
    }
    return false;
}

}

/*-------------------------------------------------------------------------*/

void
PerformLineLockTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.LineLock" );

    GUCEF_TESTFW_TESTCASE( "T15 Line lock: a frame waits for the thread that works on the managers of the OgreNext Root, the two never overlap, a frame nested in a render context scope does not deadlock, and Ogre 1.x is not held up by the lock" )
        try
        {
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRENEXT ) );

            COgreLineProbe ogre1x( OGRELINE_OGRE1X );
            COgreLineProbe ogreNext( OGRELINE_OGRENEXT );
            COgreNextSupportEntries scopes;
            ASSERT_TRUE( ogre1x.Attach() );
            ASSERT_TRUE( ogreNext.Attach() );
            ASSERT_TRUE( scopes.Attach() );
            ASSERT_TRUE( GUCEF_NULL != ogreNext.GetMeshManager() );
            ASSERT_TRUE( GUCEF_NULL != ogre1x.GetMeshManager() );

            g_ogreNext = &ogreNext;
            g_scopes = &scopes;

            CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
            TLineLockWorkTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CLineLockWorkTask::TaskType, &factory );
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "ogrelinecoexistencelock" );
            ASSERT_FALSE( pool.IsNULL() );

            // the frame comes while the thread works: it starts after the thread released the lock
            {
                ClearEvents();
                g_holderState.Store( 0 );
                g_holdUntilReleased = false;
                CORE::CFutureResult future = pool->QueueTask( CLineLockWorkTask::TaskType );
                ASSERT_TRUE( future.HasAFuture() );
                ASSERT_TRUE( WaitForHolder() );

                RecordEvent( "frame-requested" );
                {
                    COgreNextEntryScope frame( scopes, COgreNextEntryScope::KIND_RENDERCONTEXTSCOPE );
                    RecordEvent( "frame-begin" );

                    // a frame that enters the line again, as the window context does for its callbacks, does not wait for itself
                    {
                        COgreNextEntryScope nestedEntry( scopes, COgreNextEntryScope::KIND_RENDERCONTEXTSCOPE );
                        COgreNextEntryScope nestedLock( scopes, COgreNextEntryScope::KIND_LINELOCKSCOPE );
                        RecordEvent( "frame-nested" );
                    }
                    RecordEvent( "frame-end" );
                }
                future.Await( 10000 );

                const Int32 workBegin = IndexOfEvent( "work-begin" );
                const Int32 requested = IndexOfEvent( "frame-requested" );
                const Int32 workEnd = IndexOfEvent( "work-end" );
                const Int32 frameBegin = IndexOfEvent( "frame-begin" );
                const Int32 frameNested = IndexOfEvent( "frame-nested" );
                const Int32 frameEnd = IndexOfEvent( "frame-end" );
                ASSERT_TRUE( workBegin >= 0 && requested > workBegin );
                ASSERT_TRUE( workEnd > requested );
                ASSERT_TRUE( frameBegin > workEnd );
                ASSERT_TRUE( frameNested > frameBegin && frameEnd > frameNested );
            }

            // the lock is held for as long as the test wants: Ogre 1.x works on its mesh manager meanwhile
            {
                ClearEvents();
                g_holderState.Store( 0 );
                g_releaseHolder.Store( 0 );
                g_holdUntilReleased = true;
                CORE::CFutureResult future = pool->QueueTask( CLineLockWorkTask::TaskType );
                ASSERT_TRUE( future.HasAFuture() );
                ASSERT_TRUE( WaitForHolder() );

                bool ogre1xWorked = true;
                for ( UInt32 i=0; i<20; ++i )
                    ogre1xWorked = ogre1x.RemoveAllMeshResources() && ogre1xWorked;
                const UInt32 stateAfterOgre1xWork = g_holderState.Load();
                ASSERT_TRUE( ogre1xWorked );
                ASSERT_TRUE( 1 == stateAfterOgre1xWork );

                g_releaseHolder.Store( 1 );
                future.Await( 10000 );
                ASSERT_TRUE( 2 == g_holderState.Load() );
            }

            taskManager.UnregisterTaskConsumerFactory( CLineLockWorkTask::TaskType );
            g_ogreNext = GUCEF_NULL;
            g_scopes = GUCEF_NULL;
            scopes.Detach();
            ogreNext.Detach();
            ogre1x.Detach();
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRENEXT ) );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRE1X ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
