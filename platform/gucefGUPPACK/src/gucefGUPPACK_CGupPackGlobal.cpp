/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#include "gucefGUPPACK_CGupPackWorkers.h"
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#include "gucefGUPPACK_CGupPackJobTaskConsumer.h"
#define GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#endif /* GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H ? */

#include "gucefGUPPACK_CGupPackGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static CGupPackGlobal* g_global = GUCEF_NULL;

/** never freed: the library can be unloaded while the statics of the process are being destroyed */
static MT::CMutex&
GlobalLock( void )
{
    static MT::CMutex* lock = GUCEF_NEW MT::CMutex();
    return *lock;
}

/*-------------------------------------------------------------------------*/

CGupPackGlobal&
CGupPackGlobal::Instance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GlobalLock() );
    if ( GUCEF_NULL == g_global )
    {
        // the module that this one depends on first
        CORE::CCoreGlobal::Instance();
        g_global = GUCEF_NEW CGupPackGlobal();
    }
    return *g_global;
}

/*-------------------------------------------------------------------------*/

void
CGupPackGlobal::Deinstance( void )
{GUCEF_TRACE;

    CGupPackGlobal* global = GUCEF_NULL;
    {
        MT::CScopeMutex lock( GlobalLock() );
        global = g_global;
        g_global = GUCEF_NULL;
    }
    GUCEF_DELETE global;
}

/*-------------------------------------------------------------------------*/

CGupPackGlobal::CGupPackGlobal( void )
    : m_lock()
    , m_workers( GUCEF_NULL )
    , m_policyRegistry( GUCEF_NEW CGupPackPolicyRegistry() )
    , m_keyProviderRegistry( GUCEF_NEW CGupPackKeyProviderRegistry() )
{GUCEF_TRACE;

    // the asynchronous updates run as tasks of the task manager
    CGupPackJobTaskConsumer::RegisterFactory();
}

/*-------------------------------------------------------------------------*/

CGupPackGlobal::~CGupPackGlobal()
{GUCEF_TRACE;

    // the threads end before anything that they use
    CGupPackJobTaskConsumer::UnregisterFactory();
    StopWorkers();
    GUCEF_DELETE m_keyProviderRegistry;
    m_keyProviderRegistry = GUCEF_NULL;
    GUCEF_DELETE m_policyRegistry;
    m_policyRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CGupPackWorkers&
CGupPackGlobal::GetWorkers( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL == m_workers )
        m_workers = GUCEF_NEW CGupPackWorkers( CGupPackWorkers::GetConfiguredWorkerCount() );
    return *m_workers;
}

/*-------------------------------------------------------------------------*/

void
CGupPackGlobal::StopWorkers( void )
{GUCEF_TRACE;

    CGupPackWorkers* workers = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        workers = m_workers;
        m_workers = GUCEF_NULL;
    }
    GUCEF_DELETE workers;
}

/*-------------------------------------------------------------------------*/

CGupPackPolicyRegistry&
CGupPackGlobal::GetPolicyRegistry( void )
{GUCEF_TRACE;

    return *m_policyRegistry;
}

/*-------------------------------------------------------------------------*/

CGupPackKeyProviderRegistry&
CGupPackGlobal::GetKeyProviderRegistry( void )
{GUCEF_TRACE;

    return *m_keyProviderRegistry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
