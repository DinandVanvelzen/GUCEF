/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include <exception>

#include "OgreRoot.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H
#include "pluginglueOGRENEXT_COgreNextThreadCurrentContextOwner.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextRenderContextScope.h"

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

const char* const ScopeTestPluginGroup = "ogrenextcontextscopetests";

/** An owner of another graphics line: counts how often it is asked to release and to restore its context */
class CRecordingContextOwner : public CORE::CIThreadCurrentContextOwner
{
    public:

    CRecordingContextOwner( void ) : CORE::CIThreadCurrentContextOwner(), m_releases( 0 ), m_restores( 0 ), m_name( "Recording" ) {}

    virtual void ReleaseThreadCurrentContext( void ) { ++m_releases; }

    virtual void RestoreThreadCurrentContext( void ) { ++m_restores; }

    virtual const CORE::CString& GetThreadCurrentContextOwnerName( void ) const { return m_name; }

    UInt32 m_releases;
    UInt32 m_restores;

    private:

    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

/** Makes the recording owner the active owner of the calling thread, with its counters at zero */
static void
ActivateRecordingOwner( CRecordingContextOwner& recorder )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().Activate( &recorder );
    recorder.m_releases = 0;
    recorder.m_restores = 0;
}

/*-------------------------------------------------------------------------*/

/** True when the recording owner was asked to release its context and the OgreNext line is the active owner now */
static bool
IsOgreNextLineActiveAfterRecorder( CRecordingContextOwner& recorder )
{GUCEF_TRACE;

    CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
    PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
    return 1 == recorder.m_releases && &global->GetThreadCurrentContextOwner() == arbiter.GetActiveOwner();
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/

/** What the probe task of the line lock reports: 0 not started, 1 started and waiting for the lock, 2 held the lock */
MT::CTAtomic< UInt32 > g_probeState( 0 );

/** A task of a pool thread that takes the line lock, as the threads that work on the managers of the Root do */
class CLineLockProbeTask : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CLineLockProbeTask( void ) : CORE::CTaskConsumer() {}
    virtual ~CLineLockProbeTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        g_probeState.Store( 1 );
        {
            PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lock;
            g_probeState.Store( 2 );
        }
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }
};

const CORE::CString CLineLockProbeTask::TaskType = "GUCEF::PLUGINGLUE::OGRENEXT::TestLineLockProbeTask";

typedef CORE::CTFactory< CORE::CTaskConsumer, CLineLockProbeTask, MT::CMutex > TLineLockProbeTaskFactory;

} // anonymous namespace

/*-------------------------------------------------------------------------*/

static void
TestOwnerIsRegisteredWhileLoaded( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext render context: the owner of the OgreNext line is registered with the arbiter while the support library is loaded and is gone after it unloads" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            const UInt32 ownersBefore = arbiter.GetOwnerCount();
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded() );

            // the scope of a library that is not loaded activates nothing and does not load it
            {
                PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
                ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );
            }
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded() );

            ASSERT_TRUE( 1 == PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
            ASSERT_TRUE( ownersBefore + 1 == arbiter.GetOwnerCount() );
            ASSERT_TRUE( &global->GetThreadCurrentContextOwner() == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded() );
            ASSERT_TRUE( "OgreNext" == global->GetThreadCurrentContextOwner().GetThreadCurrentContextOwnerName() );

            // no render system yet: the pair does nothing
            global->GetThreadCurrentContextOwner().ReleaseThreadCurrentContext();
            global->GetThreadCurrentContextOwner().RestoreThreadCurrentContext();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestScopeActivatesOwner( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext render context: a scope makes the OgreNext line the active owner, asks the owner that was active to release, and activates only once" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( &recorder == arbiter.GetActiveOwner() );

            {
                PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
                ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

                // the OgreNext line is active already: nothing is asked of the recorder again
                PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope inner;
                ASSERT_TRUE( 1 == recorder.m_releases );
                ASSERT_TRUE( 0 == recorder.m_restores );
            }

            // activation is sticky: the end of the scope hands nothing back
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );
            ASSERT_TRUE( 0 == recorder.m_restores );

            arbiter.UnregisterOwner( &recorder );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEntriesActivateOwner( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext render context: plugin start and stop, Root destruction and creation and the Root initialisation activate the OgreNext line" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );

            // plugin start
            ActivateRecordingOwner( recorder );
            CORE::CDataNode config;
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", ScopeTestPluginGroup );
            group->SetAttribute( "LoadImmediately", true );
            AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) );
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

            // plugin stop
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ScopeTestPluginGroup ) );
            CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( ScopeTestPluginGroup );
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

            // Root destruction
            PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = global->GetRootSetup();
            ActivateRecordingOwner( recorder );
            setup.DestroyRoot();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

            // Root creation
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( setup.CreateRoot() );
            ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

            // Root initialisation: made with the line active, also when no render system can be made
            ActivateRecordingOwner( recorder );
            setup.InitialiseRoot();
            ASSERT_TRUE( IsOgreNextLineActiveAfterRecorder( recorder ) );

            arbiter.UnregisterOwner( &recorder );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLineLockIsRecursive( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext line lock: one thread enters it again and again, through scopes of the lock and of the render context" )
        try
        {
            MT::CMutex& lock = PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetLineLock();
            ASSERT_TRUE( &lock == &PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetLineLock() );
            {
                PLUGINGLUE::OGRENEXT::COgreNextLineLockScope first;
                PLUGINGLUE::OGRENEXT::COgreNextLineLockScope second;
                {
                    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
                    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope third;
                    ASSERT_TRUE( MT::LOCKSTATUS_OPERATION_SUCCESS == lock.Lock() );
                    ASSERT_TRUE( MT::LOCKSTATUS_OPERATION_SUCCESS == lock.Unlock() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLineLockDelaysAnotherThread( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext line lock: a thread that holds the lock delays the task of a pool thread that asks for it, which gets it as soon as the lock is released" )
        try
        {
            CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
            TLineLockProbeTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CLineLockProbeTask::TaskType, &factory );
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "ogrenextlinelocktest" );
            ASSERT_FALSE( pool.IsNULL() );

            g_probeState.Store( 0 );
            CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
            {
                PLUGINGLUE::OGRENEXT::COgreNextLineLockScope held;
                future = pool->QueueTask( CLineLockProbeTask::TaskType );
                ASSERT_TRUE( future.HasAFuture() );

                // the task starts and waits for the lock
                UInt32 guard = 0;
                while ( 1 != g_probeState.Load() && guard++ < 2000 )
                    MT::ThreadDelay( 5 );
                ASSERT_TRUE( 1 == g_probeState.Load() );

                // and keeps waiting for as long as the lock is held
                MT::ThreadDelay( 200 );
                ASSERT_TRUE( 1 == g_probeState.Load() );
                ASSERT_FALSE( future.IsReady() );
            }

            ASSERT_TRUE( future.HasAFuture() );
            future.Await( 10000 );
            ASSERT_TRUE( 2 == g_probeState.Load() );
            taskManager.UnregisterTaskConsumerFactory( CLineLockProbeTask::TaskType );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUnloadActivatesOwnerAndUnregisters( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext render context: unloading the support library activates the OgreNext line for the destruction of the Root and then takes its owner out of the arbiter" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );
            const UInt32 ownersWithOgreNext = arbiter.GetOwnerCount();
            ActivateRecordingOwner( recorder );

            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( 1 == recorder.m_releases );
            ASSERT_TRUE( ownersWithOgreNext - 1 == arbiter.GetOwnerCount() );
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded() );
            // the OgreNext owner went with the library, nothing is active on this thread now
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );

            arbiter.UnregisterOwner( &recorder );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformRenderContextScopeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.RenderContextScope" );

    TestOwnerIsRegisteredWhileLoaded();
    TestScopeActivatesOwner();
    TestEntriesActivateOwner();
    TestLineLockIsRecursive();
    TestLineLockDelaysAnotherThread();
    TestUnloadActivatesOwnerAndUnregisters();
}

/*-------------------------------------------------------------------------*/
