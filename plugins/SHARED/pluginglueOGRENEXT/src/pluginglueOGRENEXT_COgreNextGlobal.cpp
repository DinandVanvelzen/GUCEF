/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#include "OgreRoot.h"
#include "OgreAssert.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H
#include "pluginglueOGRENEXT_COgreNextThreadCurrentContextOwner.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#include "pluginglueOGRENEXT_COgreNextLogAdapter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#include "pluginglueOGRENEXT_COgreNextPluginManager.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H ? */

#include "pluginglueOGRENEXT_COgreNextGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGlobal* COgreNextGlobal::g_instance = GUCEF_NULL;
MT::CMutex COgreNextGlobal::g_dataLock;

namespace {

/** The handler of the OgreNext asserts that was in place before the library set its own */
Ogre::Assert::Handler g_previousAssertHandler = GUCEF_NULL;

MT::CTAtomic< UInt32 > g_failedAssertCount( 0 );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The handler of the OgreNext asserts: the failure goes to the GUCEF error log. OgreNext halts on a failed assert
 *  unless the handler says to continue; the handler continues, so a failed assert of a debug build does not end the
 *  process of an application that runs several graphics lines.
 */
static Ogre::Assert::FailBehavior
OgreNextAssertToGucefLog( const char* condition, const char* msg, const char* file, int line )
{GUCEF_TRACE;

    g_failedAssertCount.FetchAdd( 1 );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext assert failed: " << ( GUCEF_NULL != condition ? condition : "" )
        << ( ( GUCEF_NULL != msg && '\0' != msg[ 0 ] ) ? ": " : "" ) << ( GUCEF_NULL != msg ? msg : "" )
        << " (" << ( GUCEF_NULL != file ? file : "" ) << ":" << line << ")" );
    return Ogre::Assert::Continue;
}

/*-------------------------------------------------------------------------*/

COgreNextGlobal::COgreNextGlobal( void )
    : m_threadCurrentContextOwner( GUCEF_NULL )
    , m_logAdapter( GUCEF_NULL )
    , m_rootSetup( GUCEF_NULL )
    , m_pluginManager( GUCEF_NULL )
    , m_assertHandlerSet( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGlobal::~COgreNextGlobal()
{GUCEF_TRACE;

    // opposite of the order of making: the OgreNext plugins go before the Root they are installed in,
    // and the Root before the log it writes to. The OgreNext line is the active owner of the thread-current
    // context while they go, and its owner is unregistered after the Root is gone
    {
        COgreNextRenderContextScope contextScope;

        delete m_pluginManager;
        m_pluginManager = GUCEF_NULL;
        delete m_rootSetup;
        m_rootSetup = GUCEF_NULL;
        delete m_logAdapter;
        m_logAdapter = GUCEF_NULL;
    }

    if ( m_assertHandlerSet )
    {
        if ( Ogre::Assert::GetHandler() == &OgreNextAssertToGucefLog )
            Ogre::Assert::SetHandler( g_previousAssertHandler );
        g_previousAssertHandler = GUCEF_NULL;
        m_assertHandlerSet = false;
    }

    if ( GUCEF_NULL != m_threadCurrentContextOwner )
    {
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().UnregisterOwner( m_threadCurrentContextOwner );
        GUCEF_DELETE m_threadCurrentContextOwner;
        m_threadCurrentContextOwner = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGlobal::Initialize( void )
{GUCEF_TRACE;

    // registered before anything of the line can run, so every entry into the line can activate it
    m_threadCurrentContextOwner = GUCEF_NEW COgreNextThreadCurrentContextOwner();
    CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().RegisterOwner( m_threadCurrentContextOwner );

    g_previousAssertHandler = Ogre::Assert::GetHandler();
    Ogre::Assert::SetHandler( &OgreNextAssertToGucefLog );
    m_assertHandlerSet = true;

    m_logAdapter = GUCEF_NEW COgreNextLogAdapter();
    m_rootSetup = GUCEF_NEW COgreNextRootSetup();
    m_rootSetup->CreateRoot();
    m_pluginManager = GUCEF_NEW COgreNextPluginManager();
}

/*-------------------------------------------------------------------------*/

COgreNextGlobal*
COgreNextGlobal::Instance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    if ( GUCEF_NULL == g_instance )
    {
        g_instance = GUCEF_NEW COgreNextGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

MT::CMutex&
COgreNextGlobal::GetLineLock( void )
{GUCEF_TRACE;

    static MT::CMutex lineLock;
    return lineLock;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGlobal::GetFailedAssertCount( void )
{GUCEF_TRACE;

    return g_failedAssertCount.Load();
}

/*-------------------------------------------------------------------------*/

COgreNextThreadCurrentContextOwner&
COgreNextGlobal::GetThreadCurrentContextOwner( void )
{GUCEF_TRACE;

    return *m_threadCurrentContextOwner;
}

/*-------------------------------------------------------------------------*/

CORE::CIThreadCurrentContextOwner*
COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    if ( GUCEF_NULL == g_instance )
        return GUCEF_NULL;
    return g_instance->m_threadCurrentContextOwner;
}

/*-------------------------------------------------------------------------*/

COgreNextLogAdapter&
COgreNextGlobal::GetLogAdapter( void )
{GUCEF_TRACE;

    return *m_logAdapter;
}

/*-------------------------------------------------------------------------*/

COgreNextRootSetup&
COgreNextGlobal::GetRootSetup( void )
{GUCEF_TRACE;

    return *m_rootSetup;
}

/*-------------------------------------------------------------------------*/

COgreNextPluginManager&
COgreNextGlobal::GetPluginManager( void )
{GUCEF_TRACE;

    return *m_pluginManager;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
