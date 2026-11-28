/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#include "gucefPATCHER_CReleasePublisher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePublisher::CReleasePublisher( void )
    : m_vfs( &VFS::CVfsGlobal::Instance()->GetVfs() )
    , m_contentRegistry( GUCEF_NULL )
    , m_job()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisher::CReleasePublisher( VFS::CVFS& vfs )
    : m_vfs( &vfs )
    , m_contentRegistry( GUCEF_NULL )
    , m_job()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisher::~CReleasePublisher()
{GUCEF_TRACE;

    // a job that runs holds itself through its task and ends on its own
    MT::CScopeMutex lock( m_lock );
    m_job.Unlink();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublisher::SetContentUpdateRegistry( const CContentUpdateRegistry* registry )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_contentRegistry = registry;
}

/*-------------------------------------------------------------------------*/

CReleasePublishJobPtr
CReleasePublisher::StartJob( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_job.IsNULL() && !m_job->IsFinished() )
        return CReleasePublishJobPtr();
    CReleasePublishJobPtr job = CReleasePublishJob::CreateSharedObj();
    job->Setup( *m_vfs, settings, privateKeySeed );
    job->SetContentUpdateRegistry( m_contentRegistry );
    m_job = job;
    return job;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::Publish( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed, CReleasePublishResult& result )
{GUCEF_TRACE;

    result.Clear();
    CReleasePublishJobPtr job = StartJob( settings, privateKeySeed );
    if ( job.IsNULL() )
    {
        result.errors.push_back( "a publish of this publisher runs already" );
        return false;
    }
    job->Run();
    result = job->GetResult();
    return result.success;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CReleasePublisher::PublishAsync( const CReleasePublisherSettings& settings, const UInt8* privateKeySeed )
{GUCEF_TRACE;

    CReleasePublishJobPtr job = StartJob( settings, privateKeySeed );
    if ( job.IsNULL() )
        return CORE::CFutureResult( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );

    CORE::CFutureResultSource source;
    job->SetFutureSource( source );

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( settings.jobThreadPoolName, true );
    if ( !pool.IsNULL() && 0 == pool->GetDesiredMinNrOfWorkerThreads() )
        pool->SetDesiredMinNrOfWorkerThreads( 1 );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( job, &CReleasePublishJob::RunAsync );
    }
    if ( queued.HasNoFuture() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ReleasePublisher: the publish cannot be queued on the thread pool \"" << settings.jobThreadPoolName << "\"" );
        source.Fail( CORE::TASKSTATUS_QUEUEING_FAILED, "the publish cannot be queued" );
        MT::CScopeMutex lock( m_lock );
        m_job.Unlink();
    }
    return source.GetFuture();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::IsBusy( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_job.IsNULL() && !m_job->IsFinished();
}

/*-------------------------------------------------------------------------*/

void
CReleasePublisher::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_job.IsNULL() )
        m_job->GetProgress().RequestCancellation();
}

/*-------------------------------------------------------------------------*/

CReleasePublishProgress::SCounters
CReleasePublisher::GetProgress( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_job.IsNULL() )
        return CReleasePublishProgress::SCounters();
    return m_job->GetProgress().GetCounters();
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::GetResult( CReleasePublishResult& result ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_job.IsNULL() || !m_job->IsFinished() )
        return false;
    result = m_job->GetResult();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::VerifyRepository( VFS::CVFS& vfs                             ,
                                     const CORE::CString& repositoryVfsPath     ,
                                     const CTrustedKeySet& trustedKeys          ,
                                     bool deep                                  ,
                                     CRepositoryVerifier::SReport& report       ,
                                     const CORE::CString& documentCodec         )
{GUCEF_TRACE;

    CRepositoryVerifier::SSettings settings;
    settings.deep = deep;
    settings.documentCodec = documentCodec;
    return CRepositoryVerifier::Verify( vfs, repositoryVfsPath, trustedKeys, settings, report );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::PruneRepository( VFS::CVFS& vfs                              ,
                                    const CORE::CString& repositoryVfsPath      ,
                                    const CRepositoryPruner::SSettings& settings ,
                                    CRepositoryPruner::SReport& report          )
{GUCEF_TRACE;

    return CRepositoryPruner::Prune( vfs, repositoryVfsPath, settings, report );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisher::GenerateKeyPair( CORE::CString& privateSeedHex, CORE::CString& publicKeyHex )
{GUCEF_TRACE;

    return CReleaseSigningKey::GenerateKeyPair( privateSeedHex, publicKeyHex );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
