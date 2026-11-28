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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "gucefGUPPACK_CGupPackWorkers.h"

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

static UInt32 g_workerCountOverride = 0xFFFFFFFFu;

/** never freed: the library can be unloaded while the statics of the process are being destroyed */
static MT::CMutex&
InstanceLock( void )
{
    static MT::CMutex* lock = GUCEF_NEW MT::CMutex();
    return *lock;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackWorkers::GetDefaultWorkerCount( void )
{GUCEF_TRACE;

    CORE::TLogicalCpuDescriptionVector cpus;
    CORE::GetLogicalCpuDescriptions( cpus );
    UInt32 count = (UInt32) ( cpus.size() / 2 );
    if ( count > 8 )
        count = 8;
    return count;
}

/*-------------------------------------------------------------------------*/

void
CGupPackWorkers::SetWorkerCount( UInt32 count )
{GUCEF_TRACE;

    MT::CScopeMutex lock( InstanceLock() );
    g_workerCountOverride = count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackWorkers::GetConfiguredWorkerCount( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( InstanceLock() );
    return g_workerCountOverride != 0xFFFFFFFFu ? g_workerCountOverride : GetDefaultWorkerCount();
}

/*-------------------------------------------------------------------------*/

CGupPackWorkers&
CGupPackWorkers::Instance( void )
{GUCEF_TRACE;

    return CGupPackGlobal::Instance().GetWorkers();
}

/*-------------------------------------------------------------------------*/

void
CGupPackWorkers::Deinstance( void )
{GUCEF_TRACE;

    CGupPackGlobal::Instance().StopWorkers();
}

/*-------------------------------------------------------------------------*/

CGupPackWorkers::CGupPackWorkers( UInt32 workerCount )
    : CORE::CTJobWorkerPool< SGupPackPrefetchJob >::IJobHandler()
    , m_pool( this, 1024 )
{GUCEF_TRACE;

    if ( workerCount > 0 )
        m_pool.Start( workerCount, "gucefGUPPACK" );
}

/*-------------------------------------------------------------------------*/

CGupPackWorkers::~CGupPackWorkers()
{GUCEF_TRACE;

    m_pool.Stop();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackWorkers::Submit( const TGupPackReaderPtr& reader, UInt32 block )
{GUCEF_TRACE;

    return m_pool.Submit( SGupPackPrefetchJob( reader, block ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackWorkers::SubmitBuild( const TGupPackBuildTaskRef& task )
{GUCEF_TRACE;

    return m_pool.Submit( SGupPackPrefetchJob( task ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackWorkers::SubmitItem( IGupPackWorkItem* item, CGupPackWorkGroup* group )
{GUCEF_TRACE;

    return m_pool.Submit( SGupPackPrefetchJob( item, group ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackWorkers::GetWorkerCount( void ) const
{GUCEF_TRACE;

    return m_pool.GetWorkerCount();
}

/*-------------------------------------------------------------------------*/

void
CGupPackWorkers::HandleJob( SGupPackPrefetchJob& job )
{GUCEF_TRACE;

    if ( !job.reader.IsNULL() )
        job.reader->RunPrefetch( job.block );
    job.reader.Unlink();

    if ( GUCEF_NULL != job.item )
    {
        job.item->Execute();
        if ( GUCEF_NULL != job.group )
            job.group->ItemDone();
        job.item = GUCEF_NULL;
        job.group = GUCEF_NULL;
    }

    // a task that the builder has taken itself is left alone
    if ( !job.task.IsNULL() )
    {
        if ( job.task->TryClaim() )
        {
            job.task->Execute();
            job.task->SignalDone();
        }
        job.task.Unlink();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
