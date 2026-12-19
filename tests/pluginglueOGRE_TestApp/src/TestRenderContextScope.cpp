/*
 *  pluginglueOGRE_TestApp: Tests of the activation of the thread-current context owner of the Ogre 1.x line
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

#include "OgreRoot.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H
#include "pluginglueOGRE_COgreThreadCurrentContextOwner.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#include "TestRenderContextScope.h"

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

const char* const ScopeTestPluginGroup = "ogrecontextscopetests";

/*-------------------------------------------------------------------------*/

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

/** True when the recording owner was asked to release its context and the Ogre line is the active owner now */
static bool
IsOgreLineActiveAfterRecorder( CRecordingContextOwner& recorder )
{GUCEF_TRACE;

    CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
    PLUGINGLUE::OGRE::COgreGlobal* global = PLUGINGLUE::OGRE::COgreGlobal::Instance();
    return 1 == recorder.m_releases && &global->GetThreadCurrentContextOwner() == arbiter.GetActiveOwner();
}

/*-------------------------------------------------------------------------*/

static void
AddScopeTestPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", false );
}

} // anonymous namespace

/*-------------------------------------------------------------------------*/

static void
TestOwnerIsRegisteredWhileLoaded( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre render context: the owner of the Ogre 1.x line is registered with the arbiter while the support library is loaded and is gone after it unloads" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            const UInt32 ownersBefore = arbiter.GetOwnerCount();
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::GetThreadCurrentContextOwnerIfLoaded() );

            // the scope of a library that is not loaded does nothing and does not load it
            {
                PLUGINGLUE::OGRE::COgreRenderContextScope scope;
                ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );
            }
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::GetThreadCurrentContextOwnerIfLoaded() );

            ASSERT_TRUE( 1 == PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            PLUGINGLUE::OGRE::COgreGlobal* global = PLUGINGLUE::OGRE::COgreGlobal::Instance();
            ASSERT_TRUE( ownersBefore + 1 == arbiter.GetOwnerCount() );
            ASSERT_TRUE( &global->GetThreadCurrentContextOwner() == PLUGINGLUE::OGRE::COgreGlobal::GetThreadCurrentContextOwnerIfLoaded() );
            ASSERT_TRUE( "Ogre" == global->GetThreadCurrentContextOwner().GetThreadCurrentContextOwnerName() );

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

    GUCEF_TESTFW_TESTCASE( "Ogre render context: a scope makes the Ogre line the active owner, asks the owner that was active to release, and activates only once" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( &recorder == arbiter.GetActiveOwner() );

            {
                PLUGINGLUE::OGRE::COgreRenderContextScope scope;
                ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

                // the Ogre line is active already: nothing is asked of the recorder again
                PLUGINGLUE::OGRE::COgreRenderContextScope inner;
                ASSERT_TRUE( 1 == recorder.m_releases );
                ASSERT_TRUE( 0 == recorder.m_restores );
            }

            // activation is sticky: the end of the scope hands nothing back
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );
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

    GUCEF_TESTFW_TESTCASE( "Ogre render context: plugin start and stop, Root destruction and creation and the work queue install activate the Ogre line" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            PLUGINGLUE::OGRE::COgreGlobal* global = PLUGINGLUE::OGRE::COgreGlobal::Instance();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );

            // plugin start
            ActivateRecordingOwner( recorder );
            CORE::CDataNode config;
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", ScopeTestPluginGroup );
            group->SetAttribute( "LoadImmediately", true );
            AddScopeTestPluginEntry( *group, "OgrePlugin_GucefVFS" );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) );
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

            // plugin stop
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ScopeTestPluginGroup ) );
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

            // Root destruction
            PLUGINGLUE::OGRE::COgreRootSetup& setup = global->GetRootSetup();
            ActivateRecordingOwner( recorder );
            setup.DestroyRoot();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

            // Root creation, which installs the work queue
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( setup.CreateRoot() );
            ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

            // work queue install
            ActivateRecordingOwner( recorder );
            ASSERT_TRUE( setup.InstallWorkQueue() );
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

            // Root initialisation: made with the line active, also when no render system can be made
            ActivateRecordingOwner( recorder );
            setup.InitialiseRoot();
            ASSERT_TRUE( IsOgreLineActiveAfterRecorder( recorder ) );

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
TestUnloadActivatesOwnerAndUnregisters( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre render context: unloading the support library activates the Ogre line for the destruction of the Root and then takes its owner out of the arbiter" )
        try
        {
            CORE::CThreadCurrentContextArbiter& arbiter = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            CRecordingContextOwner recorder;
            ASSERT_TRUE( arbiter.RegisterOwner( &recorder ) );
            const UInt32 ownersWithOgre = arbiter.GetOwnerCount();
            ActivateRecordingOwner( recorder );

            PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( 1 == recorder.m_releases );
            ASSERT_TRUE( ownersWithOgre - 1 == arbiter.GetOwnerCount() );
            ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::GetThreadCurrentContextOwnerIfLoaded() );
            // the Ogre owner went with the library, nothing is active on this thread now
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

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.RenderContextScope" );

    TestOwnerIsRegisteredWhileLoaded();
    TestScopeActivatesOwner();
    TestEntriesActivateOwner();
    TestUnloadActivatesOwnerAndUnregisters();
}

/*-------------------------------------------------------------------------*/
