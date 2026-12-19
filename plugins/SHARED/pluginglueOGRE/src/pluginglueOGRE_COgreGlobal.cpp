/*
 *  pluginglueOGRE: Support library of the Ogre 1.x plugin set: Ogre Root setup, log, plugin loading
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#include "OgreRoot.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H
#include "pluginglueOGRE_COgreThreadCurrentContextOwner.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRETHREADCURRENTCONTEXTOWNER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRELOGADAPTER_H
#include "pluginglueOGRE_COgreLogAdapter.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRELOGADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRELOGADAPTER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREPLUGINMANAGER_H
#include "pluginglueOGRE_COgrePluginManager.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREPLUGINMANAGER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREPLUGINMANAGER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREWORKQUEUETASKCONSUMER_H
#include "pluginglueOGRE_COgreWorkQueueTaskConsumer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREWORKQUEUETASKCONSUMER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREWORKQUEUETASKCONSUMER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H
#include "pluginglueOGRE_CGrassCellTaskConsumer.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#include "pluginglueOGRE_CLightProfileLibrary.h"
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H ? */

#include "pluginglueOGRE_COgreGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreGlobal* COgreGlobal::g_instance = GUCEF_NULL;
MT::CMutex COgreGlobal::g_dataLock;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreGlobal::COgreGlobal( void )
    : m_threadCurrentContextOwner( GUCEF_NULL )
    , m_logAdapter( GUCEF_NULL )
    , m_rootSetup( GUCEF_NULL )
    , m_pluginManager( GUCEF_NULL )
    , m_futureBridge()
    , m_collectionRegistry( GUCEF_NULL )
    , m_windSettings( GUCEF_NULL )
    , m_materialGraphLibrary( GUCEF_NULL )
    , m_lightProfileLibrary( GUCEF_NULL )
    , m_subsurfaceProfileLibrary( GUCEF_NULL )
    , m_workQueueTaskConsumerFactory( GUCEF_NULL )
    , m_grassCellTaskConsumerFactory( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreGlobal::~COgreGlobal()
{GUCEF_TRACE;

    // opposite of the order of making: the Ogre plugins go before the Root they are installed in,
    // and the Root before the log it writes to. The Ogre line is the active owner of the thread-current
    // context while they go, and its owner is unregistered after the Root is gone
    COgreRenderContextScope contextScope;

    m_futureBridge.Unlink();
    if ( GUCEF_NULL != m_collectionRegistry && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        Ogre::Root::getSingletonPtr()->removeFrameListener( m_collectionRegistry );
    GUCEF_DELETE m_lightProfileLibrary;
    m_lightProfileLibrary = GUCEF_NULL;
    GUCEF_DELETE m_subsurfaceProfileLibrary;
    m_subsurfaceProfileLibrary = GUCEF_NULL;
    GUCEF_DELETE m_materialGraphLibrary;
    m_materialGraphLibrary = GUCEF_NULL;
    GUCEF_DELETE m_windSettings;
    m_windSettings = GUCEF_NULL;
    GUCEF_DELETE m_collectionRegistry;
    m_collectionRegistry = GUCEF_NULL;
    delete m_pluginManager;
    m_pluginManager = GUCEF_NULL;
    delete m_rootSetup;
    m_rootSetup = GUCEF_NULL;
    delete m_logAdapter;
    m_logAdapter = GUCEF_NULL;

    if ( GUCEF_NULL != m_threadCurrentContextOwner )
    {
        CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().UnregisterOwner( m_threadCurrentContextOwner );
        GUCEF_DELETE m_threadCurrentContextOwner;
        m_threadCurrentContextOwner = GUCEF_NULL;
    }

    // the Root shut its work queue down: no task of this type is left
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( COgreWorkQueueTaskConsumer::TaskType );
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CGrassCellTaskConsumer::TaskType );

    GUCEF_DELETE m_workQueueTaskConsumerFactory;
    m_workQueueTaskConsumerFactory = GUCEF_NULL;
    GUCEF_DELETE m_grassCellTaskConsumerFactory;
    m_grassCellTaskConsumerFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreGlobal::Initialize( void )
{GUCEF_TRACE;

    // registered before anything of the line can run, so every entry into the line can activate it
    m_threadCurrentContextOwner = GUCEF_NEW COgreThreadCurrentContextOwner();
    CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().RegisterOwner( m_threadCurrentContextOwner );

    m_workQueueTaskConsumerFactory = GUCEF_NEW TOgreWorkQueueTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( COgreWorkQueueTaskConsumer::TaskType, m_workQueueTaskConsumerFactory );
    m_grassCellTaskConsumerFactory = GUCEF_NEW TGrassCellTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CGrassCellTaskConsumer::TaskType, m_grassCellTaskConsumerFactory );
    m_logAdapter = GUCEF_NEW COgreLogAdapter();
    m_rootSetup = GUCEF_NEW COgreRootSetup();
    m_rootSetup->CreateRoot();
    m_pluginManager = GUCEF_NEW COgrePluginManager();
    m_futureBridge = COgreFutureBridge::CreateSharedObj();
    m_collectionRegistry = GUCEF_NEW CMaterialParameterCollectionRegistry();
    m_windSettings = GUCEF_NEW CWindSettings( *m_collectionRegistry );
    m_materialGraphLibrary = GUCEF_NEW CMaterialGraphLibrary();
    m_lightProfileLibrary = GUCEF_NEW CLightProfileLibrary();
    m_subsurfaceProfileLibrary = GUCEF_NEW CSubsurfaceProfileLibrary();
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        Ogre::Root::getSingletonPtr()->addFrameListener( m_collectionRegistry );
}

/*-------------------------------------------------------------------------*/

COgreGlobal*
COgreGlobal::Instance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    if ( GUCEF_NULL == g_instance )
    {
        g_instance = GUCEF_NEW COgreGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
COgreGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreThreadCurrentContextOwner&
COgreGlobal::GetThreadCurrentContextOwner( void )
{GUCEF_TRACE;

    return *m_threadCurrentContextOwner;
}

/*-------------------------------------------------------------------------*/

CORE::CIThreadCurrentContextOwner*
COgreGlobal::GetThreadCurrentContextOwnerIfLoaded( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    if ( GUCEF_NULL == g_instance )
        return GUCEF_NULL;
    return g_instance->m_threadCurrentContextOwner;
}

/*-------------------------------------------------------------------------*/

COgreLogAdapter&
COgreGlobal::GetLogAdapter( void )
{GUCEF_TRACE;

    return *m_logAdapter;
}

/*-------------------------------------------------------------------------*/

COgreRootSetup&
COgreGlobal::GetRootSetup( void )
{GUCEF_TRACE;

    return *m_rootSetup;
}

/*-------------------------------------------------------------------------*/

COgrePluginManager&
COgreGlobal::GetPluginManager( void )
{GUCEF_TRACE;

    return *m_pluginManager;
}

/*-------------------------------------------------------------------------*/

COgreFutureBridge&
COgreGlobal::GetFutureBridge( void )
{GUCEF_TRACE;

    return *m_futureBridge;
}

/*-------------------------------------------------------------------------*/

CMaterialParameterCollectionRegistry&
COgreGlobal::GetMaterialParameterCollectionRegistry( void )
{GUCEF_TRACE;

    return *m_collectionRegistry;
}

/*-------------------------------------------------------------------------*/

CWindSettings&
COgreGlobal::GetWindSettings( void )
{GUCEF_TRACE;

    return *m_windSettings;
}

/*-------------------------------------------------------------------------*/

CMaterialGraphLibrary&
COgreGlobal::GetMaterialGraphLibrary( void )
{GUCEF_TRACE;

    return *m_materialGraphLibrary;
}

/*-------------------------------------------------------------------------*/

CLightProfileLibrary&
COgreGlobal::GetLightProfileLibrary( void )
{GUCEF_TRACE;

    return *m_lightProfileLibrary;
}

/*-------------------------------------------------------------------------*/

CSubsurfaceProfileLibrary&
COgreGlobal::GetSubsurfaceProfileLibrary( void )
{GUCEF_TRACE;

    return *m_subsurfaceProfileLibrary;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
