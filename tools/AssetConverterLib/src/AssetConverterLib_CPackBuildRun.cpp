/*
 *  AssetConverterLib: runs the plan of a build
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

#include <algorithm>

#include <algorithm>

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H
#include "AssetConverterLib_CIPackBuildOutput.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#include "AssetConverterLib_CPackBuildCache.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#include "AssetConverterLib_CPackBuildConfigurationResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H
#include "AssetConverterLib_CPackBuildFolderOutput.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H
#include "AssetConverterLib_CPackBuildGupPackOutput.h"
#define ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#include "AssetConverterLib_CPackBuildOutputRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#include "AssetConverterLib_CPackBuildPathMap.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#include "AssetConverterLib_CPackBuildFolderContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#include "AssetConverterLib_CPackBuildPlanner.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANNER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#include "AssetConverterLib_CPackBuildReference.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#include "AssetConverterLib_CPackBuildRunRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#include "AssetConverterLib_CPackBuildStagedContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#include "AssetConverterLib_CPackBuildStepRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H
#include "AssetConverterLib_CPackBuildStepTaskConsumer.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPTASKCONSUMER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H
#include "AssetConverterLib_CPackBuildStepTaskData.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H
#include "AssetConverterLib_CPackIndexImageProbe.h"
#define ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXIMAGEPROBE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#include "AssetConverterLib_CPackBuildRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DefaultPoolName = "PackBuild";
const char* const RecordEnding = ".build.json";
const UInt32 VideoThreads = 4;                                      // what the video encoder uses by itself
const UInt64 ImageMemoryBudget = (UInt64) 2 * 1024 * 1024 * 1024;   // for the pictures that are encoded at a time
const UInt64 BytesPerImageTexel = 24;                               // the picture, a copy in floating point and the result

typedef GUCEF::map< CORE::CString, size_t > TIndexMap;
typedef GUCEF::map< CORE::CString, const CPackProjectItem* > TItemMap;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
AddError( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId, const CORE::CString& variant )
{GUCEF_TRACE;

    problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text, itemId ) );
    problems.back().SetVariant( variant );
}

/*-------------------------------------------------------------------------*/

/** The observer of the host for steps on several threads: one call at a time, and a request to stop stays */
class CSharedObserver : public CIPackBuildObserver
{
    public:

    explicit CSharedObserver( CIPackBuildObserver* observer )
        : CIPackBuildObserver()
        , m_lock()
        , m_observer( observer )
        , m_isCancelled( false )
        , m_output()
        , m_done( 0 )
        , m_total( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CSharedObserver() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( &m_lock );
        if ( !m_isCancelled && GUCEF_NULL != m_observer )
            m_isCancelled = m_observer->IsCancelRequested();
        return m_isCancelled;
    }

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( &m_lock );
        if ( GUCEF_NULL != m_observer )
            m_observer->OnStepStateChanged( stepId, state, text );
    }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( &m_lock );
        if ( GUCEF_NULL != m_observer )
        {
            if ( m_output.IsNULLOrEmpty() )
                m_observer->OnProgress( stepsDone, stepsTotal, activity );
            else
                m_observer->OnProgress( m_done, m_total, m_output + ": " + activity );
        }
    }

    /** While an output is written its files are no steps of the build: the numbers of the build stay as they are */
    void SetOutput( const CORE::CString& name, UInt32 done, UInt32 total )
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( &m_lock );
        m_output = name;
        m_done = done;
        m_total = total;
    }

    void Cancel( void )
    {GUCEF_TRACE;

        MT::CObjectScopeLock lock( &m_lock );
        m_isCancelled = true;
    }

    private:

    CSharedObserver( const CSharedObserver& src );              /**< not implemented */
    CSharedObserver& operator=( const CSharedObserver& src );   /**< not implemented */

    MT::CMutex m_lock;
    CIPackBuildObserver* m_observer;
    bool m_isCancelled;
    CORE::CString m_output;
    UInt32 m_done;
    UInt32 m_total;
};

/*-------------------------------------------------------------------------*/

/** A step that is at work */
class CRunningStep
{
    public:

    CRunningStep( size_t step, const CORE::CString& temporaryFolder, UInt32 threads, UInt64 memory, bool runsAlone )
        : m_step( step )
        , m_temporaryFolder( temporaryFolder )
        , m_threads( threads )
        , m_memory( memory )
        , m_runsAlone( runsAlone )
        , m_startTicks( MT::PrecisionTickCount() )
        , m_pathMap()
        , m_future( CORE::TASKSTATUS_UNDEFINED )
        , m_data()
    {GUCEF_TRACE;

    }

    size_t GetStep( void ) const
    {GUCEF_TRACE;

        return m_step;
    }

    const CORE::CString& GetTemporaryFolder( void ) const
    {GUCEF_TRACE;

        return m_temporaryFolder;
    }

    UInt32 GetThreads( void ) const
    {GUCEF_TRACE;

        return m_threads;
    }

    UInt64 GetMemory( void ) const
    {GUCEF_TRACE;

        return m_memory;
    }

    bool RunsAlone( void ) const
    {GUCEF_TRACE;

        return m_runsAlone;
    }

    UInt64 GetDurationInMs( void ) const
    {GUCEF_TRACE;

        const Float64 duration = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_startTicks );
        return duration > 0.0 ? (UInt64) duration : 0;
    }

    CPackBuildPathMap& GetPathMap( void )
    {GUCEF_TRACE;

        return m_pathMap;
    }

    CPackBuildStepTaskData& GetData( void )
    {GUCEF_TRACE;

        return m_data;
    }

    /** As a task of the pool; at once when it cannot be queued */
    void Start( CORE::ThreadPoolPtr& pool )
    {GUCEF_TRACE;

        if ( !pool.IsNULL() )
            m_future = pool->QueueTask( CPackBuildStepTaskConsumer::TaskType, &m_data );
        if ( !m_future.HasNoFuture() )
            return;
        try
        {
            m_data.GetResult().SetIsSuccess( m_data.GetExecutor()->Execute( m_data.GetContext(), m_data.GetResult() ) );
        }
        catch ( ... )
        {
            m_data.SetResult( CPackBuildStepResult() );
            m_data.GetResult().GetProblems().push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, "The step ended with an exception" ) );
        }
    }

    bool IsReady( void ) const
    {GUCEF_TRACE;

        return m_future.HasNoFuture() || m_future.IsReady();
    }

    void GetResult( CPackBuildStepResult& result )
    {GUCEF_TRACE;

        if ( m_future.HasNoFuture() )
        {
            result = m_data.GetResult();
            return;
        }
        result = CPackBuildStepResult();
        const CORE::CTaskPtr task = m_future.GetResult();
        CPackBuildStepTaskData* data = task.IsNULL() ? GUCEF_NULL : static_cast< CPackBuildStepTaskData* >( task->GetTaskData() );
        if ( GUCEF_NULL != data )
            result = data->GetResult();
        if ( !result.IsSuccess() && result.GetProblems().empty() )
            result.GetProblems().push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, "The step ended without a result" ) );
    }

    private:

    CRunningStep( const CRunningStep& src );              /**< not implemented */
    CRunningStep& operator=( const CRunningStep& src );   /**< not implemented */

    size_t m_step;
    CORE::CString m_temporaryFolder;
    UInt32 m_threads;
    UInt64 m_memory;
    bool m_runsAlone;
    UInt64 m_startTicks;
    CPackBuildPathMap m_pathMap;
    CORE::CFutureResult m_future;
    CPackBuildStepTaskData m_data;
};
typedef GUCEF::vector< CRunningStep* > TRunningStepVector;

/*-------------------------------------------------------------------------*/

/** One run of a plan */
class CBuildRunner
{
    public:

    CBuildRunner( const CPackBuildRunRequest& request, TPackBuildRecordVector& records, TPackProjectProblemVector& problems )
        : m_request( &request )
        , m_records( &records )
        , m_problems( &problems )
        , m_observer( request.GetObserver() )
        , m_plan( *request.GetPlan() )
        , m_pool()
        , m_maxThreads( 1 )
        , m_items()
        , m_profiles()
        , m_sources()
        , m_stepAt()
        , m_results()
        , m_isVerified( m_plan.GetSteps().size(), false )
        , m_failures()
        , m_running()
        , m_keysInUse()
        , m_done( 0 )
        , m_total( 0 )
    {GUCEF_TRACE;

    }

    /** However the run ends, the steps at work end first: they use what this object holds */
    ~CBuildRunner();

    bool Run( void );

    private:

    typedef GUCEF::map< CORE::CString, CPlatformProfile > TProfileMap;
    typedef GUCEF::map< CORE::CString, CPackBuildSource > TSourceMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TTextMap;

    CBuildRunner( const CBuildRunner& src );              /**< not implemented */
    CBuildRunner& operator=( const CBuildRunner& src );   /**< not implemented */

    bool Prepare( void );

    void PreparePool( void );

    /** Whether the files of the result of the step are there */
    bool IsMade( const CORE::CString& stepId ) const;

    void SetState( size_t step, EPackBuildStepState state, const CORE::CString& text );

    void FailStep( size_t step, const TPackProjectProblemVector& problems, const CORE::CString& text );

    void MakeContext( const CPackBuildStep& step, CPackBuildStepContext& context );

    const CPackBuildSource& GetSource( const CPackProjectItem& item );

    /** What is there already, without a look into the files */
    void FindResults( void );

    /** Reads the files of a result; one that is damaged is forgotten */
    bool Verify( size_t step );

    /** The steps that have to run, in their order */
    void CollectNeeded( GUCEF::vector< size_t >& needed );

    void RunSteps( void );

    /** False when it has to wait for others */
    bool StartStep( size_t step );

    void FinishStep( CRunningStep& running );

    static UInt64 EstimateMemory( const CPackBuildStep& step, const CPackBuildStepContext& context );

    bool StageOutput( const CPackBuildPlanOutput& output, CPackBuildStagedContent& content, CPackBuildRecord& record, TPackProjectProblemVector& problems );

    /** Adds what the steps before the given one reported about their results, every step of 'reported' once */
    void AddProblemsOfInputs( const CPackBuildStep& step, const CPackBuildPlanOutput& output, const CORE::CString& itemId, CORE::CString::StringSet& reported, TPackProjectProblemVector& problems );

    /** Every reference of the index files of the output leads to a file of a pack of the variant */
    bool CheckReferences( const CPackBuildPlanOutput& output, const CPackBuildStagedContent& content, TPackProjectProblemVector& problems );

    /** The outputs to make: none when only steps were asked for */
    UInt32 CountOutputs( void ) const;

    void MakeOutputs( void );

    /** The output with its record; false when it was not made */
    bool MakeOutput( size_t outputIndex );

    /** Adds the item to the record */
    CORE::CDataNode& DescribeItem( const CPackBuildPlanOutput& output, const CORE::CString& itemId, CPackBuildRecord& record );

    const CPackBuildRunRequest* m_request;
    TPackBuildRecordVector* m_records;
    TPackProjectProblemVector* m_problems;
    CSharedObserver m_observer;
    CPackBuildPlan m_plan;
    CORE::ThreadPoolPtr m_pool;
    UInt32 m_maxThreads;
    TItemMap m_items;
    TProfileMap m_profiles;
    TSourceMap m_sources;
    TIndexMap m_stepAt;
    TPackBuildStepOutputMap m_results;
    GUCEF::vector< bool > m_isVerified;
    TTextMap m_failures;
    TRunningStepVector m_running;
    CORE::CString::StringSet m_keysInUse;
    UInt32 m_done;
    UInt32 m_total;
};

/*-------------------------------------------------------------------------*/

CBuildRunner::~CBuildRunner()
{GUCEF_TRACE;

    if ( !m_running.empty() )
        m_observer.Cancel();
    for ( size_t r=0; r<m_running.size(); ++r )
    {
        for ( ;; )
        {
            try
            {
                if ( m_running[ r ]->IsReady() )
                    break;
                if ( m_pool.IsNULL() || 0 == m_pool->CarryOutQueuedTasksIfAny( 1 ) )
                    MT::PrecisionDelay( 1 );
            }
            catch ( ... )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRun: An exception while the steps of a build that ends are awaited; the wait goes on" );
            }
        }
        if ( !m_running[ r ]->GetTemporaryFolder().IsNULLOrEmpty() )
            m_request->GetCache()->AbandonEntry( m_running[ r ]->GetTemporaryFolder() );
        GUCEF_DELETE m_running[ r ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::IsMade( const CORE::CString& stepId ) const
{GUCEF_TRACE;

    const TPackBuildStepOutputMap::const_iterator result = m_results.find( stepId );
    return result != m_results.end() && !(*result).second.GetVfsFolder().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::SetState( size_t step, EPackBuildStepState state, const CORE::CString& text )
{GUCEF_TRACE;

    m_plan.GetSteps()[ step ].SetState( state );
    m_plan.GetSteps()[ step ].SetReason( text );
    m_observer.OnStepStateChanged( m_plan.GetSteps()[ step ].GetId(), state, text );
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::FailStep( size_t step, const TPackProjectProblemVector& problems, const CORE::CString& text )
{GUCEF_TRACE;

    const CPackBuildStep& failed = m_plan.GetSteps()[ step ];
    CORE::CString reason = text;
    for ( size_t p=0; p<problems.size(); ++p )
    {
        if ( PACKPROBLEMSEVERITY_ERROR == problems[ p ].GetSeverity() && reason.IsNULLOrEmpty() )
            reason = problems[ p ].GetText();
        if ( m_observer.IsCancelRequested() )
            continue;
        m_problems->push_back( problems[ p ] );
        if ( m_problems->back().GetItemId().IsNULLOrEmpty() )
            m_problems->back().SetItemId( failed.GetItemId() );

        // whether the output can do without it is told when it is written
        const TItemMap::const_iterator item = m_items.find( failed.GetItemId() );
        if ( item != m_items.end() && !(*item).second->IsRequired() && PACKPROBLEMSEVERITY_ERROR == m_problems->back().GetSeverity() )
            m_problems->back().SetSeverity( PACKPROBLEMSEVERITY_WARNING );
    }
    m_failures[ failed.GetId() ] = reason;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRun: The step " << failed.GetId() << " did not finish: " << reason );
    SetState( step, PACKBUILDSTEPSTATE_FAILED, reason );
}

/*-------------------------------------------------------------------------*/

const CPackBuildSource&
CBuildRunner::GetSource( const CPackProjectItem& item )
{GUCEF_TRACE;

    const TSourceMap::const_iterator found = m_sources.find( item.GetId() );
    if ( found != m_sources.end() )
        return (*found).second;
    CPackBuildSource& source = m_sources[ item.GetId() ];
    m_request->GetResolver()->Resolve( item.GetLink(), source );
    source.SetLink( item.GetLink() );
    return source;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::MakeContext( const CPackBuildStep& step, CPackBuildStepContext& context )
{GUCEF_TRACE;

    const TItemMap::const_iterator item = m_items.find( step.GetItemId() );
    CPackBuildPlanner::MakeContext( *m_request->GetProject(), item != m_items.end() ? (*item).second : GUCEF_NULL, m_request->GetResolver(), step, m_results, context );
    context.SetProfile( &m_profiles[ context.GetVariant() ] );
    context.SetObserver( &m_observer );
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::PreparePool( void )
{GUCEF_TRACE;

    m_pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_request->GetOptions().GetThreadPoolName().IsNULLOrEmpty() ? CORE::CString( DefaultPoolName ) : m_request->GetOptions().GetThreadPoolName() );
    if ( m_pool.IsNULL() )
        return;
    if ( m_request->GetOptions().GetMaxThreads() > 0 )
    {
        m_pool->SetDesiredMaxTotalNrOfThreads( (Int32) m_request->GetOptions().GetMaxThreads() );
        m_pool->SetDesiredMinNrOfWorkerThreads( m_request->GetOptions().GetMaxThreads() );
        m_maxThreads = m_request->GetOptions().GetMaxThreads();
    }
    else
    {
        m_pool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
        m_maxThreads = m_pool->GetDesiredMinNrOfWorkerThreads();
    }
    if ( 0 == m_maxThreads )
        m_maxThreads = 1;
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::Prepare( void )
{GUCEF_TRACE;

    const CPackProject& project = *m_request->GetProject();
    for ( size_t i=0; i<project.GetItems().size(); ++i )
        m_items[ project.GetItems()[ i ].GetId() ] = &project.GetItems()[ i ];
    for ( size_t s=0; s<m_plan.GetSteps().size(); ++s )
        m_stepAt[ m_plan.GetSteps()[ s ].GetId() ] = s;

    bool isReady = true;
    for ( size_t s=0; s<m_request->GetOptions().GetSteps().size(); ++s )
    {
        if ( m_stepAt.end() != m_stepAt.find( m_request->GetOptions().GetSteps()[ s ] ) )
            continue;
        AddError( *m_problems, CPackProjectProblem::CodeUnknownId, "The plan has no step \"" + m_request->GetOptions().GetSteps()[ s ] + "\"", CORE::CString::Empty, CORE::CString::Empty );
        isReady = false;
    }
    if ( m_plan.GetOutputs().empty() )
    {
        AddError( *m_problems, CPackProjectProblem::CodeOutput, "The plan has no output", CORE::CString::Empty, CORE::CString::Empty );
        isReady = false;
    }
    for ( size_t o=0; o<m_plan.GetOutputs().size(); ++o )
    {
        CPackBuildPlanOutput& output = m_plan.GetOutputs()[ o ];
        CORE::CString target;
        CORE::CString variant;
        CPackProjectVariantSelector::SplitVariantName( output.GetVariant(), target, variant );
        const CPackProjectVariant* values = project.FindVariant( target, variant );
        CORE::CString digest;
        if ( GUCEF_NULL == values || !CPlatformProfileResolver( *m_request->GetProfiles() ).ResolveVariant( *values, m_profiles[ output.GetVariant() ], digest, *m_problems ) || digest != output.GetProfileDigest() )
        {
            AddError( *m_problems, CPackProjectProblem::CodeProfile, "The profile of the variant is not the one of the plan", CORE::CString::Empty, output.GetVariant() );
            isReady = false;
        }

        if ( !m_request->GetOptions().GetSteps().empty() )
            continue;   // nothing is written for the output

        // the base of an overlay is named by its record beside the output
        if ( !output.GetConfiguration().GetOverlayBase().IsNULLOrEmpty() && CVfsPaths::FolderOf( output.GetConfiguration().GetOverlayBase() ).IsNULLOrEmpty() )
            output.GetConfiguration().SetOverlayBase( CVfsPaths::Join( m_request->GetOptions().GetOutputVfsFolder(), output.GetConfiguration().GetOverlayBase() ) );

        CIPackBuildOutput* writer = CPackBuildRun::CreateOutput( output.GetConfiguration().GetOutputKind() );
        if ( GUCEF_NULL == writer )
        {
            AddError( *m_problems, CPackProjectProblem::CodeOutput, "There is no output \"" + output.GetConfiguration().GetOutputKind() + "\"", CORE::CString::Empty, output.GetVariant() );
            isReady = false;
            continue;
        }
        CPackBuildOutputRequest request;
        request.SetConfiguration( &output.GetConfiguration() );
        request.SetKeySource( m_request->GetKeySource() );
        request.SetObserver( &m_observer );
        request.SetOutputVfsPath( CVfsPaths::Join( m_request->GetOptions().GetOutputVfsFolder(), output.GetFileName() ) );
        TPackProjectProblemVector problems;
        if ( !writer->CheckKeys( request, problems ) )
            isReady = false;
        GUCEF_DELETE writer;
        for ( size_t p=0; p<problems.size(); ++p )
        {
            m_problems->push_back( problems[ p ] );
            m_problems->back().SetVariant( output.GetVariant() );
        }
    }
    return isReady;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::FindResults( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_plan.GetSteps().size(); ++s )
    {
        CPackBuildStep& step = m_plan.GetSteps()[ s ];
        CPackBuildCacheEntry found;
        if ( CPackBuildStep::OperationSource == step.GetOperation() || CPackBuildStep::OperationFetch == step.GetOperation() )
        {
            // the digest of the link is known without the file
            const CORE::CString path = step.GetInputFiles().empty() ? CORE::CString::Empty : step.GetInputFiles().front();
            found.GetResult().SetMainFile( CVfsPaths::NameOf( path.IsNULLOrEmpty() ? CPackProject::ReadText( step.GetSettings(), "path" ) : path ) );
            found.GetResult().GetFiles().push_back( found.GetResult().GetMainFile() );
            found.GetResult().SetContentClass( "data" );
            found.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
            const CORE::CString digest = CPackBuildStep::OperationFetch == step.GetOperation() ? CPackProject::ReadText( step.GetSettings(), "sha256" ) : step.GetKey();
            CPackProject::WriteText( found.GetResult().GetDetails(), "digest", digest );
            if ( !path.IsNULLOrEmpty() && CPackProject::ReadFlag( step.GetSettings(), "folder", false ) )
            {
                CPackBuildFolderContent content;
                CORE::CString::StringVector without;
                CORE::CString reason;
                CPackProject::ReadTextList( step.GetSettings(), "without", without );
                found.GetResult().GetDetails().SetAttribute( "folder", true );
                found.SetVfsFolder( path );
                if ( content.Read( path, without, reason ) )
                {
                    found.GetResult().SetIsSuccess( true );
                    found.GetResult().SetMainFile( content.GetFiles().front() );
                    found.GetResult().GetFiles() = content.GetFiles();
                    found.SetFiles( content.GetDigests() );
                    found.SetSizeInBytes( content.GetSizeInBytes() );
                    m_isVerified[ s ] = content.GetDigest() == step.GetKey();
                }
            }
            else
            if ( !path.IsNULLOrEmpty() )
            {
                found.GetResult().SetIsSuccess( true );
                found.SetVfsFolder( CVfsPaths::FolderOf( path ) );
                found.GetFiles().SetNodeType( GUCEF_DATATYPE_OBJECT );
                found.GetFiles().SetAttribute( found.GetResult().GetMainFile(), digest );
            }
            m_results[ step.GetId() ] = found;
            continue;
        }

        CPackBuildStepContext context;
        MakeContext( step, context );
        CORE::CString knownDigest;
        const bool hasKey = CPackBuildPlanner::MakeKey( context, m_results, m_request->GetCache(), step, knownDigest );
        CORE::CString reason;
        if ( GUCEF_NULL != context.GetItem() && CPackBuildPlanner::FindInStore( GetSource( *context.GetItem() ), step, found, reason ) )
        {
            CPackBuildPlanner::AddDependencies( found.GetResult(), step );
            found.SetKey( step.GetKey() );
            m_isVerified[ s ] = true;
            m_results[ step.GetId() ] = found;
        }
        else
        if ( hasKey && m_request->GetCache()->Peek( step.GetKey(), found ) )
            m_results[ step.GetId() ] = found;
        else
        if ( !knownDigest.IsNULLOrEmpty() )
        {
            found = CPackBuildCacheEntry();
            found.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
            found.GetResult().GetDetails().SetAttribute( "digest", knownDigest );
            m_results[ step.GetId() ] = found;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::Verify( size_t step )
{GUCEF_TRACE;

    if ( m_isVerified[ step ] )
        return true;
    const CPackBuildStep& made = m_plan.GetSteps()[ step ];
    CPackBuildCacheEntry& result = m_results[ made.GetId() ];
    if ( CPackBuildStep::OperationSource == made.GetOperation() )
    {
        const CORE::CString path = CVfsPaths::Join( result.GetVfsFolder(), result.GetResult().GetMainFile() );
        const bool isFolder = CPackProject::ReadFlag( made.GetSettings(), "folder", false );
        CPackBuildFolderContent content;
        CORE::CString digest;
        if ( isFolder )
        {
            CORE::CString::StringVector without;
            CORE::CString reason;
            CPackProject::ReadTextList( made.GetSettings(), "without", without );
            if ( content.Read( result.GetVfsFolder(), without, reason ) )
                digest = content.GetDigest();
        }
        else
            digest = CContentHash::HashFile( path );
        if ( digest != made.GetKey() )
        {
            TPackProjectProblemVector problems( 1, CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeItemChanged, "The original \"" + CPackProject::ReadText( made.GetSettings(), "path" ) + "\" changed after the plan was made", made.GetItemId() ) );
            result.GetVfsFolder().Clear();
            FailStep( step, problems, CORE::CString::Empty );
            return false;
        }
        result.SetSizeInBytes( isFolder ? content.GetSizeInBytes() : (UInt64) VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) );
        m_isVerified[ step ] = true;
        return true;
    }
    CPackBuildCacheEntry whole;
    if ( m_request->GetCache()->Find( result.GetKey(), whole ) )
    {
        result = whole;
        m_isVerified[ step ] = true;
        return true;
    }

    // it is made again; what comes after can still be there by its digest
    const CORE::CString digest = CPackBuildPlanner::GetDigest( result );
    result = CPackBuildCacheEntry();
    result.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.GetResult().GetDetails().SetAttribute( "digest", digest );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::CollectNeeded( GUCEF::vector< size_t >& needed )
{GUCEF_TRACE;

    GUCEF::vector< size_t > queue;
    GUCEF::vector< bool > isKnown( m_plan.GetSteps().size(), false );
    GUCEF::vector< bool > isNeeded( m_plan.GetSteps().size(), false );
    for ( size_t s=0; s<m_request->GetOptions().GetSteps().size(); ++s )
        queue.push_back( m_stepAt[ m_request->GetOptions().GetSteps()[ s ] ] );
    for ( size_t o=0; o<m_plan.GetOutputs().size() && m_request->GetOptions().GetSteps().empty(); ++o )
        for ( size_t e=0; e<m_plan.GetOutputs()[ o ].GetEntries().size(); ++e )
            if ( m_stepAt.end() != m_stepAt.find( m_plan.GetOutputs()[ o ].GetEntries()[ e ].GetStepId() ) )
                queue.push_back( m_stepAt[ m_plan.GetOutputs()[ o ].GetEntries()[ e ].GetStepId() ] );
    for ( size_t q=0; q<queue.size(); ++q )
    {
        const size_t s = queue[ q ];
        if ( isKnown[ s ] )
            continue;
        isKnown[ s ] = true;
        const CPackBuildStep& step = m_plan.GetSteps()[ s ];
        if ( ( IsMade( step.GetId() ) && Verify( s ) ) || CPackBuildStep::OperationSource == step.GetOperation() )
            continue;   // a source has nothing to run: what is not here is fetched by the step after it
        isNeeded[ s ] = true;
        for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
            queue.push_back( m_stepAt[ step.GetInputSteps()[ i ] ] );
    }
    needed.clear();
    for ( size_t s=0; s<isNeeded.size(); ++s )
        if ( isNeeded[ s ] )
            needed.push_back( s );
}

/*-------------------------------------------------------------------------*/

UInt64
CBuildRunner::EstimateMemory( const CPackBuildStep& step, const CPackBuildStepContext& context )
{GUCEF_TRACE;

    if ( ( CPackBuildStep::OperationImage != step.GetOperation() && CPackBuildStep::OperationTexture != step.GetOperation() ) || context.GetInputPaths().empty() )
        return 0;
    UInt32 width = 0;
    UInt32 height = 0;
    UInt32 channels = 0;
    UInt32 depth = 0;
    if ( CPackIndexImageProbe::Probe( context.GetInputPaths().front(), CVfsPaths::ExtensionOf( context.GetInputPaths().front() ), width, height, channels, depth ) )
        return (UInt64) width * height * BytesPerImageTexel;
    return (UInt64) VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( context.GetInputPaths().front() ) * BytesPerImageTexel;
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::StartStep( size_t stepIndex )
{GUCEF_TRACE;

    CPackBuildStep& step = m_plan.GetSteps()[ stepIndex ];
    const TIPackBuildStepExecutorPtr executor = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( step.GetOperation() );
    if ( executor.IsNULL() )
    {
        FailStep( stepIndex, TPackProjectProblemVector( 1, CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCodecMissing, "Nothing is registered for the step \"" + step.GetOperation() + "\"" ) ), CORE::CString::Empty );
        return true;
    }

    // what is at work decides whether there is room
    UInt32 usedThreads = 0;
    UInt64 usedMemory = 0;
    for ( size_t r=0; r<m_running.size(); ++r )
    {
        if ( m_running[ r ]->RunsAlone() && executor->RunsAlone() )
            return false;
        usedThreads += m_running[ r ]->GetThreads();
        usedMemory += m_running[ r ]->GetMemory();
    }
    UInt32 threads = CPackBuildStep::OperationVideo == step.GetOperation() ? VideoThreads : 1;
    threads = threads > m_maxThreads ? m_maxThreads : threads;
    if ( usedThreads + threads > m_maxThreads )
        return false;
    CPackBuildStepContext context;
    MakeContext( step, context );
    const UInt64 memory = EstimateMemory( step, context );
    if ( usedMemory > 0 && usedMemory + memory > ImageMemoryBudget )
        return false;

    CORE::CString reason;
    if ( executor->IsBlocked( context, reason ) )
    {
        FailStep( stepIndex, TPackProjectProblemVector( 1, CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, executor->RunsAlone() ? CPackProjectProblem::CodeCookerMissing : CPackProjectProblem::CodeCodecMissing, reason ) ), CORE::CString::Empty );
        return true;
    }
    CORE::CString temporaryFolder;
    if ( CPackBuildStep::OperationFetch != step.GetOperation() )
    {
        // all inputs are made: the key is final, and another step can have made the same in the meantime
        CORE::CString knownDigest;
        CPackBuildCacheEntry found;
        const bool hasKey = CPackBuildPlanner::MakeKey( context, m_results, m_request->GetCache(), step, knownDigest );
        if ( hasKey && m_request->GetCache()->Find( step.GetKey(), found ) )
        {
            m_results[ step.GetId() ] = found;
            m_isVerified[ stepIndex ] = true;
            SetState( stepIndex, PACKBUILDSTEPSTATE_EXISTS, CORE::CString::Empty );
            return true;
        }
        if ( !hasKey || !m_request->GetCache()->BeginEntry( step.GetKey(), temporaryFolder ) )
        {
            FailStep( stepIndex, TPackProjectProblemVector( 1, CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, hasKey ? "There is no place in the cache for the result" : "An input of the step cannot be read" ) ), CORE::CString::Empty );
            return true;
        }
    }

    CRunningStep* running = GUCEF_NEW CRunningStep( stepIndex, temporaryFolder, threads, memory, executor->RunsAlone() );
    m_running.push_back( running );
    context.SetOutputVfsFolder( temporaryFolder );
    context.SetMaxThreads( threads );
    if ( CPackBuildStep::OperationRewrite == step.GetOperation() )
    {
        CPackBuildPlanner::MakePathMap( step, m_results, running->GetPathMap() );
        context.SetPathMap( &running->GetPathMap() );
    }
    running->GetData().SetContext( context );
    running->GetData().SetExecutor( executor );
    SetState( stepIndex, PACKBUILDSTEPSTATE_RUNNING, step.GetReason() );
    m_observer.OnProgress( m_done, m_total, step.GetId() );
    running->Start( m_pool );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::FinishStep( CRunningStep& running )
{GUCEF_TRACE;

    const size_t stepIndex = running.GetStep();
    CPackBuildStep& step = m_plan.GetSteps()[ stepIndex ];
    CPackBuildStepResult result;
    running.GetResult( result );
    step.SetDurationInMs( running.GetDurationInMs() );
    CPackBuildCache& cache = *m_request->GetCache();
    CPackBuildCacheEntry made;
    const CORE::CString readyFolder = CPackProject::ReadText( result.GetDetails(), "vfsFolder" );
    bool isStored = false;
    if ( result.IsSuccess() )
    {
        CPackBuildPlanner::AddDependencies( result, step );
        if ( readyFolder.IsNULLOrEmpty() )
            isStored = !running.GetTemporaryFolder().IsNULLOrEmpty() && cache.CommitEntry( step.GetKey(), running.GetTemporaryFolder(), step.GetKeyParts(), result, made );
        else
        {
            made.SetKey( step.GetKey() );
            made.SetVfsFolder( readyFolder );
            made.SetResult( result );
            isStored = CPackBuildPlanner::DescribeFiles( made );
        }
        if ( !isStored )
            result.GetProblems().push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, "The result of the step \"" + step.GetId() + "\" cannot be stored; the disk may be full" ) );
    }
    if ( !running.GetTemporaryFolder().IsNULLOrEmpty() && ( !isStored || !readyFolder.IsNULLOrEmpty() ) )
        cache.AbandonEntry( running.GetTemporaryFolder() );
    if ( !isStored )
    {
        FailStep( stepIndex, result.GetProblems(), CORE::CString::Empty );
        return;
    }
    m_results[ step.GetId() ] = made;
    m_isVerified[ stepIndex ] = true;
    if ( CPackBuildStep::OperationFetch != step.GetOperation() )
    {
        CPackBuildPlanner::RememberConversion( step, made, cache );
        cache.StoreKeyParts( CPackBuildPlanner::MakeStepName( *m_request->GetProject(), step ), step.GetKeyParts() );
    }
    step.SetResultVfsFolder( made.GetVfsFolder() );
    step.SetResultFiles( made.GetResult().GetFiles() );
    SetState( stepIndex, PACKBUILDSTEPSTATE_DONE, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::RunSteps( void )
{GUCEF_TRACE;

    GUCEF::vector< size_t > waiting;
    CollectNeeded( waiting );
    m_total = (UInt32) waiting.size() + CountOutputs();
    bool hasChanged = true;
    while ( ( !waiting.empty() && !m_observer.IsCancelRequested() ) || !m_running.empty() )
    {
        if ( hasChanged && !m_observer.IsCancelRequested() )
        {
            hasChanged = false;
            GUCEF::vector< size_t > left;
            for ( size_t w=0; w<waiting.size(); ++w )
            {
                const size_t stepIndex = waiting[ w ];
                const CPackBuildStep& step = m_plan.GetSteps()[ stepIndex ];
                bool canStart = true;
                CORE::CString failed;
                for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
                {
                    if ( m_failures.end() != m_failures.find( step.GetInputSteps()[ i ] ) )
                        failed = step.GetInputSteps()[ i ];
                    canStart = canStart && ( IsMade( step.GetInputSteps()[ i ] ) || CPackBuildStep::OperationFetch == step.GetOperation() );
                }
                if ( !failed.IsNULLOrEmpty() )
                {
                    FailStep( stepIndex, TPackProjectProblemVector(), "not run: \"" + failed + "\" failed" );
                    ++m_done;
                    hasChanged = true;
                }
                else
                if ( !canStart || !StartStep( stepIndex ) )
                    left.push_back( stepIndex );
                else
                if ( m_running.empty() || m_running.back()->GetStep() != stepIndex )
                {
                    ++m_done;           // it was there, or it cannot run
                    hasChanged = true;
                }
            }
            waiting.swap( left );
            if ( hasChanged )
                continue;
            if ( m_running.empty() && !waiting.empty() )
            {
                // a source that is not here and that nothing fetches
                for ( size_t w=0; w<waiting.size(); ++w )
                    FailStep( waiting[ w ], TPackProjectProblemVector( 1, CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeItemUnavailable, "An input of the step is not there" ) ), CORE::CString::Empty );
                break;
            }
        }

        TRunningStepVector atWork;
        TRunningStepVector finished;
        for ( size_t r=0; r<m_running.size(); ++r )
            ( m_running[ r ]->IsReady() ? finished : atWork ).push_back( m_running[ r ] );
        if ( finished.empty() )
        {
            // without a free thread in the pool the work is done here
            if ( m_pool.IsNULL() || 0 != m_pool->GetActiveNrOfWorkerThreads() || 0 == m_pool->CarryOutQueuedTasksIfAny( 1 ) )
                MT::PrecisionDelay( 1 );
            continue;
        }
        for ( size_t f=0; f<finished.size(); ++f )
        {
            FinishStep( *finished[ f ] );
            ++m_done;
            m_observer.OnProgress( m_done, m_total, m_plan.GetSteps()[ finished[ f ]->GetStep() ].GetId() );
        }
        m_running.swap( atWork );
        for ( size_t f=0; f<finished.size(); ++f )
            GUCEF_DELETE finished[ f ];
        hasChanged = true;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode&
CBuildRunner::DescribeItem( const CPackBuildPlanOutput& output, const CORE::CString& itemId, CPackBuildRecord& record )
{GUCEF_TRACE;

    const CPackProjectItem& item = *m_items[ itemId ];
    CORE::CDataNode* node = record.GetItems().AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "id", item.GetId() );
    CPackProject::WriteText( *node, "type", item.GetType() );
    if ( item.GetLink().IsLinked() )
    {
        CORE::CDataNode* original = node->AddChild( "original", GUCEF_DATATYPE_OBJECT );
        CPackProject::WriteText( *original, "mount", item.GetLink().GetMount() );
        CPackProject::WriteText( *original, "sourcePack", item.GetLink().GetSourcePack() );
        CPackProject::WriteText( *original, "path", item.GetLink().GetAssetPath() );
        CPackProject::WriteText( *original, "sha256", item.GetLink().GetSha256() );
        const CORE::CString licence = GetSource( item ).GetLicence();
        CPackProject::WriteText( *original, "licence", licence.IsNULLOrEmpty() ? item.GetLink().GetLicence() : licence );
    }

    // the steps along the way to each file, the first one first
    CORE::CString::StringVector steps;
    for ( size_t e=0; e<output.GetEntries().size(); ++e )
    {
        if ( output.GetEntries()[ e ].GetItemId() != itemId || !output.GetEntries()[ e ].GetFile().IsNULLOrEmpty() )
            continue;
        CORE::CString::StringVector queue( 1, output.GetEntries()[ e ].GetStepId() );
        for ( size_t q=0; q<queue.size(); ++q )
        {
            const TIndexMap::const_iterator at = m_stepAt.find( queue[ q ] );
            if ( at == m_stepAt.end() )
                continue;
            const CPackBuildStep& step = m_plan.GetSteps()[ (*at).second ];
            if ( steps.end() == std::find( steps.begin(), steps.end(), step.GetId() ) && step.GetOperation() != CPackBuildStep::OperationFetch )
                steps.insert( steps.begin(), step.GetId() );
            if ( !step.GetInputSteps().empty() )
                queue.push_back( step.GetInputSteps().front() );
        }
    }
    if ( steps.empty() )
        return *node;
    CORE::CDataNode* list = node->AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<steps.size(); ++s )
    {
        const CPackBuildStep& step = m_plan.GetSteps()[ m_stepAt[ steps[ s ] ] ];
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "id", step.GetId() );
        entry->SetAttribute( "op", step.GetOperation() );
        CPackProject::WriteText( *entry, "key", step.GetKey() );
        const CORE::CDataNode* plugins = step.GetKeyParts().FindChild( "plugins" );
        if ( GUCEF_NULL != plugins )
            for ( CORE::CDataNode::TAttributeMap::const_iterator p = plugins->AttributeBegin(); p != plugins->AttributeEnd(); ++p )
                record.GetToolVersions().SetAttribute( (*p).first, (*p).second );
        if ( PACKBUILDSTEPSTATE_DONE == step.GetState() )
        {
            CORE::CDataNode* times = record.GetTiming().FindOrAddChild( "steps", GUCEF_DATATYPE_OBJECT );
            times->SetAttribute( step.GetId(), step.GetDurationInMs() );
        }
    }
    return *node;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::AddProblemsOfInputs( const CPackBuildStep& step, const CPackBuildPlanOutput& output, const CORE::CString& itemId, CORE::CString::StringSet& reported, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > queue;
    for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
        queue.push_back( step.GetInputSteps()[ i ] );
    for ( size_t q=0; q<queue.size(); ++q )
    {
        const CORE::CString stepId = queue[ q ];
        const TIndexMap::const_iterator at = m_stepAt.find( stepId );
        if ( m_stepAt.end() == at || !reported.insert( stepId ).second )
            continue;
        const CPackBuildStep& input = m_plan.GetSteps()[ (*at).second ];
        for ( size_t i=0; i<input.GetInputSteps().size(); ++i )
            queue.push_back( input.GetInputSteps()[ i ] );
        const TPackBuildStepOutputMap::const_iterator result = m_results.find( stepId );
        if ( m_results.end() == result )
            continue;
        const TPackProjectProblemVector& found = (*result).second.GetResult().GetProblems();
        for ( size_t p=0; p<found.size(); ++p )
        {
            problems.push_back( found[ p ] );
            problems.back().SetItemId( input.GetItemId().IsNULLOrEmpty() ? itemId : input.GetItemId() );
            problems.back().SetVariant( output.GetVariant() );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::StageOutput( const CPackBuildPlanOutput& output, CPackBuildStagedContent& content, CPackBuildRecord& record, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    typedef GUCEF::map< CORE::CString, Float64 > TRateMap;
    typedef GUCEF::map< CORE::CString, UInt64 > TSizeMap;
    TRateMap weightedRates;
    TSizeMap ratedSizes;
    TSizeMap sizes;
    TSizeMap counts;
    CORE::CString::StringSet staged;
    CORE::CString::StringSet leftOut;
    CORE::CString::StringSet reported;
    bool isComplete = true;
    GUCEF::map< CORE::CString, TPackBuildStagedFileVector > filesOfItem;
    for ( size_t e=0; e<output.GetEntries().size(); ++e )
        reported.insert( output.GetEntries()[ e ].GetStepId() );   // these are reported with their entry
    for ( size_t e=0; e<output.GetEntries().size(); ++e )
    {
        const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
        if ( !entry.GetFile().IsNULLOrEmpty() )
            continue;   // what comes with a file follows from its result
        const CPackProjectItem& item = *m_items[ entry.GetItemId() ];
        if ( !IsMade( entry.GetStepId() ) )
        {
            const CORE::CString why = m_failures.end() != m_failures.find( entry.GetStepId() ) ? m_failures[ entry.GetStepId() ] : CORE::CString( "it was not made" );
            bool isNamed = false;
            for ( size_t s=0; s<m_plan.GetSteps().size() && !isNamed; ++s )
            {
                const CORE::CDataNode* map = m_plan.GetSteps()[ s ].GetSettings().FindChild( "map" );
                if ( CPackBuildStep::OperationRewrite != m_plan.GetSteps()[ s ].GetOperation() || GUCEF_NULL == map || m_plan.GetSteps()[ s ].GetItemId() == item.GetId() )
                    continue;
                const CORE::CDataNode* named = map->FindChild( CPackBuildReferenceIndex::MakeItemSourcePath( item ) );
                isNamed = GUCEF_NULL != named && CPackProject::ReadText( *named, "path" ) == entry.GetPackPath();
            }
            if ( item.IsRequired() || isNamed )
            {
                AddError( problems, isNamed && !item.IsRequired() ? CPackProjectProblem::CodeReference : CPackProjectProblem::CodeStepFailed,
                          "\"" + entry.GetPackPath() + "\" is missing: " + why + ( item.IsRequired() ? "" : "; an index file names it" ), item.GetId(), output.GetVariant() );
                isComplete = false;
            }
            else
            {
                problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeStepFailed, "\"" + entry.GetPackPath() + "\" is left out: " + why, item.GetId() ) );
                problems.back().SetVariant( output.GetVariant() );
                leftOut.insert( item.GetId() );
            }
            continue;
        }
        const CPackBuildStep& step = m_plan.GetSteps()[ m_stepAt[ entry.GetStepId() ] ];
        const CPackBuildCacheEntry& result = m_results[ entry.GetStepId() ];
        if ( !result.GetKey().IsNULLOrEmpty() )
            m_keysInUse.insert( result.GetKey() );
        for ( size_t p=0; p<result.GetResult().GetProblems().size(); ++p )
        {
            problems.push_back( result.GetResult().GetProblems()[ p ] );
            problems.back().SetItemId( item.GetId() );
            problems.back().SetVariant( output.GetVariant() );
        }
        AddProblemsOfInputs( step, output, item.GetId(), reported, problems );

        TPackBuildPlanEntryVector places;
        CPackBuildPlanner::MakeCompanionEntries( step, result, entry, places );
        places.insert( places.begin(), entry );
        for ( size_t p=0; p<places.size(); ++p )
        {
            const CORE::CString file = places[ p ].GetFile().IsNULLOrEmpty() ? result.GetResult().GetMainFile() : places[ p ].GetFile();
            CPackBuildStagedFile add;
            add.SetPackPath( places[ p ].GetPackPath() );
            add.SetVfsPath( CVfsPaths::Join( result.GetVfsFolder(), file ) );
            add.SetSize( (UInt64) VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( add.GetVfsPath() ) );
            add.SetSha256( CPackProject::ReadText( result.GetFiles(), file ) );
            add.SetContentClass( 0 == p ? result.GetResult().GetContentClass() : CORE::CString( "data" ) );
            const CORE::CString kind = CAssetKindRegistry::GetKindId( CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds().GetKindOfPath( add.GetPackPath() ) );
            if ( p > 0 && ( "texture" == kind || "image" == kind ) )
                add.SetContentClass( "colour" );
            add.SetItemType( 0 == p ? item.GetType() : kind );
            add.SetItemId( item.GetId() );
            const bool isThere = GUCEF_NULL != content.Find( add.GetPackPath() );
            CORE::CString reason;
            if ( !content.Add( add, reason ) )
            {
                AddError( problems, CPackProjectProblem::CodePathConflict, reason, item.GetId(), output.GetVariant() );
                isComplete = false;
                continue;
            }
            filesOfItem[ item.GetId() ].push_back( add );
            staged.insert( item.GetId() );
            if ( isThere )
                continue;
            sizes[ add.GetContentClass() ] += add.GetSize();
            ++counts[ add.GetContentClass() ];
            if ( 0 == p && result.GetResult().GetReachedRate() > 0.0 )
            {
                weightedRates[ add.GetContentClass() ] += result.GetResult().GetReachedRate() * (Float64) add.GetSize();
                ratedSizes[ add.GetContentClass() ] += add.GetSize();
            }
        }
    }

    // the record tells of every item of the output, also of those that are not in it
    CORE::CString target;
    CORE::CString variant;
    CPackProjectVariantSelector::SplitVariantName( output.GetVariant(), target, variant );
    record.SetItems( CORE::CDataNode( "items", GUCEF_DATATYPE_ARRAY ) );
    for ( TItemMap::const_iterator i = m_items.begin(); i != m_items.end(); ++i )
    {
        const CPackProjectItem& item = *(*i).second;
        if ( GUCEF_NULL == item.FindPlacement( output.GetPackId(), target, variant ) || GUCEF_NULL == m_plan.GetItemStates().GetAttribute( item.GetId() ) )
            continue;
        CORE::CDataNode& node = DescribeItem( output, item.GetId(), record );
        if ( staged.end() == staged.find( item.GetId() ) || leftOut.end() != leftOut.find( item.GetId() ) )
            node.SetAttribute( "leftOut", true );
        const TPackBuildStagedFileVector& files = filesOfItem[ item.GetId() ];
        if ( files.empty() )
            continue;
        CORE::CDataNode* list = node.AddChild( "files", GUCEF_DATATYPE_ARRAY );
        for ( size_t f=0; f<files.size(); ++f )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "path", files[ f ].GetPackPath() );
            entry->SetAttribute( "size", files[ f ].GetSize() );
            entry->SetAttribute( "sha256", files[ f ].GetSha256() );
            entry->SetAttribute( "contentClass", files[ f ].GetContentClass() );
        }
    }
    record.SetContentClasses( CORE::CDataNode( "contentClasses", GUCEF_DATATYPE_OBJECT ) );
    for ( TSizeMap::const_iterator c = sizes.begin(); c != sizes.end(); ++c )
    {
        CORE::CDataNode* entry = record.GetContentClasses().AddChild( (*c).first, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "files", counts[ (*c).first ] );
        entry->SetAttribute( "size", (*c).second );
        if ( ratedSizes[ (*c).first ] > 0 )
            entry->SetAttribute( "reachedRate", CORE::CVariant( (Float64) ( weightedRates[ (*c).first ] / (Float64) ratedSizes[ (*c).first ] ) ) );
    }
    return isComplete;
}

/*-------------------------------------------------------------------------*/

/** The index as it stands in the pack: its roots are folders of the pack */
CPackProjectIndex
MakePackedIndex( const CPackProjectIndex& index )
{GUCEF_TRACE;

    CPackProjectIndex packed( index );
    for ( size_t r=0; r<packed.GetRoots().size(); ++r )
        if ( packed.GetRoots()[ r ].GetSource() != "relative" )
            packed.GetRoots()[ r ].SetSource( CPackBuildReferenceIndex::PackSource + packed.GetRoots()[ r ].GetPack() );
    return packed;
}

/*-------------------------------------------------------------------------*/

/** The references of an index file of a pack that lead to no file */
bool
CheckPackedIndex( const CPackProjectIndex& index, const CORE::CDynamicBuffer& bytes, const CORE::CString& packPath, const CORE::CString::StringSet& paths, const CORE::CString& variant, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    TPackBuildReferenceVector references;
    TPackBuildReferenceUseVector uses;
    bool isWhole = CPackBuildReferenceIndex::Find( MakePackedIndex( index ), bytes, CPackBuildReferenceIndex::PackSource + packPath, references, uses, problems );
    for ( size_t u=0; u<uses.size(); ++u )
    {
        CORE::CString path;
        if ( uses[ u ].IsIgnored() || uses[ u ].GetSourcePath().IsNULLOrEmpty() )
            continue;
        path = CVfsPaths::Normalize( uses[ u ].GetSourcePath().CutChars( CPackBuildReferenceIndex::PackSource.Length(), true ) );
        if ( paths.end() != paths.find( path ) )
            continue;
        AddError( problems, CPackProjectProblem::CodeReference, "The reference \"" + uses[ u ].GetValue() + "\" of the finished index leads to no file of the packs", index.GetItemId(), variant );
        problems.back().SetPlace( uses[ u ].GetPlace() );
        problems.back().SetPath( path );
        isWhole = false;
    }
    return isWhole;
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::CheckReferences( const CPackBuildPlanOutput& output, const CPackBuildStagedContent& content, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    bool isWhole = true;
    CORE::CString::StringSet own;
    for ( size_t f=0; f<content.GetFiles().size(); ++f )
        own.insert( content.GetFiles()[ f ].GetPackPath() );
    for ( size_t x=0; x<m_request->GetProject()->GetIndexes().size(); ++x )
    {
        const CPackProjectIndex& index = m_request->GetProject()->GetIndexes()[ x ];

        // the files of this pack, and those that the project puts in other packs of the variant
        CORE::CString::StringSet paths( own );
        for ( size_t s=0; s<m_plan.GetSteps().size(); ++s )
        {
            const CPackBuildStep& step = m_plan.GetSteps()[ s ];
            const CORE::CDataNode* map = step.GetItemId() == index.GetItemId() ? step.GetSettings().FindChild( "map" ) : GUCEF_NULL;
            if ( GUCEF_NULL == map || step.GetVariants().end() == std::find( step.GetVariants().begin(), step.GetVariants().end(), output.GetVariant() ) )
                continue;
            for ( CORE::CDataNode::const_iterator m = map->ConstBegin(); m != map->ConstEnd(); ++m )
                if ( CPackProject::ReadText( *(*m), "pack" ) != output.GetPackId() )
                    paths.insert( CPackProject::ReadText( *(*m), "path" ) );
        }
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            const CPackBuildStagedFile* file = entry.GetItemId() == index.GetItemId() && entry.GetFile().IsNULLOrEmpty() ? content.Find( entry.GetPackPath() ) : GUCEF_NULL;
            if ( GUCEF_NULL == file )
                continue;
            CORE::CDynamicBuffer bytes;
            if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, file->GetVfsPath(), "rb" ) )
            {
                AddError( problems, CPackProjectProblem::CodeUnreadable, "The finished index cannot be read", index.GetItemId(), output.GetVariant() );
                isWhole = false;
                continue;
            }
            isWhole = CheckPackedIndex( index, bytes, entry.GetPackPath(), paths, output.GetVariant(), problems ) && isWhole;
        }
    }
    return isWhole;
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::MakeOutput( size_t outputIndex )
{GUCEF_TRACE;

    const UInt64 startTicks = MT::PrecisionTickCount();
    const CPackBuildPlanOutput& output = m_plan.GetOutputs()[ outputIndex ];
    const CPackBuildConfiguration& configuration = output.GetConfiguration();
    const CORE::CString outputPath = CVfsPaths::Join( m_request->GetOptions().GetOutputVfsFolder(), output.GetFileName() );
    CPackBuildRecord record;
    record.SetProjectName( m_request->GetProject()->GetName() );
    record.SetProjectDigest( CContentHash::HashText( CPackProjectStorage::ToText( *m_request->GetProject() ) ) );
    record.SetPackId( output.GetPackId() );
    record.SetVariant( output.GetVariant() );
    record.SetProfileId( output.GetProfileId() );
    record.SetProfileFacts( m_profiles[ output.GetVariant() ].GetFacts() );
    record.SetToolVersions( CORE::CDataNode( "tools", GUCEF_DATATYPE_OBJECT ) );
    record.GetToolVersions().SetAttribute( "converter", CAssetConverterGlobal::GetConverterVersion() );
    record.GetToolVersions().SetAttribute( "planner", m_plan.GetPlannerVersion() );
    record.SetIsDevelopment( PACKPROTECTION_OPEN != configuration.GetSecurity().GetProtection() && configuration.GetSecurity().IsDevelopment() );
    record.SetTiming( CORE::CDataNode( "timing", GUCEF_DATATYPE_OBJECT ) );
    record.GetOutput().SetKind( configuration.GetOutputKind() );
    for ( size_t p=0; p<m_plan.GetProblems().size(); ++p )
    {
        // a problem of an item belongs to the packs it is in
        const CPackProjectProblem& problem = m_plan.GetProblems()[ p ];
        CORE::CString target;
        CORE::CString variant;
        CPackProjectVariantSelector::SplitVariantName( output.GetVariant(), target, variant );
        const TItemMap::const_iterator item = m_items.find( problem.GetItemId() );
        if ( ( problem.GetVariant().IsNULLOrEmpty() || problem.GetVariant() == output.GetVariant() ) && ( item == m_items.end() || GUCEF_NULL != (*item).second->FindPlacement( output.GetPackId(), target, variant ) ) )
            record.GetProblems().push_back( problem );
    }

    TPackProjectProblemVector problems;
    CPackBuildStagedContent content;
    bool isMade = StageOutput( output, content, record, problems );
    isMade = isMade && CheckReferences( output, content, problems );
    CIPackBuildOutput* writer = isMade ? CPackBuildRun::CreateOutput( configuration.GetOutputKind() ) : GUCEF_NULL;
    if ( GUCEF_NULL != writer )
    {
        CPackBuildOutputRequest request;
        request.SetContent( &content );
        request.SetConfiguration( &configuration );
        request.SetKeySource( m_request->GetKeySource() );
        request.SetObserver( &m_observer );
        request.SetOutputVfsPath( outputPath );
        request.SetMaxThreads( m_request->GetOptions().GetMaxThreads() );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( m_request->GetOptions().GetOutputVfsFolder() );
        isMade = writer->Write( request, record.GetOutput() );
        GUCEF_DELETE writer;
        problems.insert( problems.end(), record.GetOutput().GetProblems().begin(), record.GetOutput().GetProblems().end() );
        record.GetOutput().GetProblems().clear();
    }
    else
        isMade = false;
    if ( !isMade && 0 == CPackProjectProblem::CountErrors( problems ) )
        AddError( problems, CPackProjectProblem::CodeOutput, "The output was not made", CORE::CString::Empty, output.GetVariant() );
    for ( size_t p=0; p<problems.size(); ++p )
        if ( problems[ p ].GetVariant().IsNULLOrEmpty() )
            problems[ p ].SetVariant( output.GetVariant() );
    record.GetProblems().insert( record.GetProblems().end(), problems.begin(), problems.end() );
    m_problems->insert( m_problems->end(), problems.begin(), problems.end() );
    record.GetOutput().SetIsSuccess( isMade );
    record.GetTiming().SetAttribute( "outputInMs", (UInt64) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) );

    if ( isMade && m_request->GetOptions().WritesRecord() )
    {
        // what is written names no place of this machine
        CPackBuildRecord stored( record );
        for ( size_t f=0; f<stored.GetOutput().GetFiles().size(); ++f )
            stored.GetOutput().GetFiles()[ f ] = CVfsPaths::NameOf( CVfsPaths::Normalize( stored.GetOutput().GetFiles()[ f ] ) );
        stored.GetOutput().SetMountDescriptionVfsPath( CVfsPaths::NameOf( CVfsPaths::Normalize( stored.GetOutput().GetMountDescriptionVfsPath() ) ) );
        if ( !stored.Store( CPackBuildRun::MakeRecordPath( outputPath ) ) )
        {
            AddError( *m_problems, CPackProjectProblem::CodeOutput, "The build record cannot be written", CORE::CString::Empty, output.GetVariant() );
            isMade = false;
        }
    }
    m_records->push_back( record );
    return isMade;
}

/*-------------------------------------------------------------------------*/

UInt32
CBuildRunner::CountOutputs( void ) const
{GUCEF_TRACE;

    return m_request->GetOptions().GetSteps().empty() ? (UInt32) m_plan.GetOutputs().size() : 0;
}

/*-------------------------------------------------------------------------*/

void
CBuildRunner::MakeOutputs( void )
{GUCEF_TRACE;

    // a base before what lies over it
    GUCEF::vector< size_t > waiting;
    for ( size_t o=0; o<m_plan.GetOutputs().size(); ++o )
        waiting.push_back( o );
    while ( !waiting.empty() )
    {
        GUCEF::vector< size_t > left;
        for ( size_t w=0; w<waiting.size(); ++w )
        {
            if ( m_observer.IsCancelRequested() )
                return;
            const CPackBuildPlanOutput& output = m_plan.GetOutputs()[ waiting[ w ] ];
            bool isBaseWaiting = false;
            for ( size_t b=0; b<waiting.size(); ++b )
            {
                const CORE::CString record = CPackBuildRun::MakeRecordPath( CVfsPaths::Join( m_request->GetOptions().GetOutputVfsFolder(), m_plan.GetOutputs()[ waiting[ b ] ].GetFileName() ) );
                const bool isLeft = b > w || left.end() != std::find( left.begin(), left.end(), waiting[ b ] );
                isBaseWaiting = isBaseWaiting || ( b != w && isLeft && record == output.GetConfiguration().GetOverlayBase() );
            }
            if ( isBaseWaiting )
                left.push_back( waiting[ w ] );
            else
            {
                m_observer.SetOutput( output.GetFileName(), m_done, m_total );
                MakeOutput( waiting[ w ] );
                m_observer.SetOutput( CORE::CString::Empty, m_done, m_total );
                m_observer.OnProgress( ++m_done, m_total, output.GetFileName() );
            }
        }
        if ( left.size() == waiting.size() )
        {
            for ( size_t w=0; w<left.size(); ++w )
                AddError( *m_problems, CPackProjectProblem::CodeOutput, "The overlay bases of the outputs form a circle", CORE::CString::Empty, m_plan.GetOutputs()[ left[ w ] ].GetVariant() );
            return;
        }
        waiting.swap( left );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBuildRunner::Run( void )
{GUCEF_TRACE;

    const bool canRun = m_plan.CanRun();
    m_problems->insert( m_problems->end(), m_plan.GetProblems().begin(), m_plan.GetProblems().end() );
    if ( !Prepare() || !canRun )
        return false;
    PreparePool();
    FindResults();
    RunSteps();
    if ( !m_observer.IsCancelRequested() && 0 != CountOutputs() )
        MakeOutputs();
    if ( m_observer.IsCancelRequested() )
        AddError( *m_problems, CPackProjectProblem::CodeStepFailed, "The build was cancelled", CORE::CString::Empty, CORE::CString::Empty );

    for ( TPackBuildStepOutputMap::const_iterator r = m_results.begin(); r != m_results.end(); ++r )
        if ( !(*r).second.GetKey().IsNULLOrEmpty() && !(*r).second.GetVfsFolder().IsNULLOrEmpty() )
            m_keysInUse.insert( (*r).second.GetKey() );
    CORE::CString::StringVector keys;
    for ( CORE::CString::StringSet::const_iterator k = m_keysInUse.begin(); k != m_keysInUse.end(); ++k )
    {
        m_request->GetCache()->MarkUsed( *k );
        keys.push_back( *k );
    }
    m_request->GetCache()->Trim( keys );

    UInt32 made = 0;
    for ( size_t r=0; r<m_records->size(); ++r )
        made += (*m_records)[ r ].GetOutput().IsSuccess() ? 1 : 0;
    bool haveSteps = true;
    for ( size_t s=0; s<m_request->GetOptions().GetSteps().size(); ++s )
        haveSteps = haveSteps && ( IsMade( m_request->GetOptions().GetSteps()[ s ] ) || CPackBuildStep::OperationSource == m_plan.GetSteps()[ m_stepAt[ m_request->GetOptions().GetSteps()[ s ] ] ].GetOperation() );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRun: Made " << made << " of " << CountOutputs() << " outputs of \"" << m_request->GetProject()->GetName() << "\" with " << m_total - CountOutputs() << " steps" );
    return made == CountOutputs() && haveSteps && !m_observer.IsCancelRequested();
}

}

/*-------------------------------------------------------------------------*/

CPackBuildRun::CPackBuildRun( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildRun::~CPackBuildRun()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRun::Run( const CPackBuildRunRequest& request, TPackBuildRecordVector& records, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    records.clear();
    if ( GUCEF_NULL == request.GetProject() || GUCEF_NULL == request.GetPlan() || GUCEF_NULL == request.GetProfiles() || GUCEF_NULL == request.GetResolver() || GUCEF_NULL == request.GetCache() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "A build needs a project, its plan, profiles, a resolver of sources and a cache", CORE::CString::Empty, CORE::CString::Empty );
        return false;
    }
    if ( request.GetCache()->GetFolder().IsNULLOrEmpty() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "The build cache cannot be written to", CORE::CString::Empty, CORE::CString::Empty );
        return false;
    }
    CBuildRunner runner( request, records, problems );
    return runner.Run();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRun::Verify( const CPackBuildRunRequest& request, const CORE::CString& recordVfsPath, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    CPackBuildRecord record;
    if ( GUCEF_NULL == request.GetProject() || GUCEF_NULL == request.GetProfiles() || !record.Load( recordVfsPath ) || record.GetOutput().GetFiles().empty() )
    {
        AddError( problems, CPackProjectProblem::CodeUnreadable, "The build record cannot be read or has no output", CORE::CString::Empty, CORE::CString::Empty );
        return false;
    }
    CORE::CString target;
    CORE::CString variantId;
    CPackProjectVariantSelector::SplitVariantName( record.GetVariant(), target, variantId );
    const CPackProjectPack* pack = request.GetProject()->FindPack( record.GetPackId() );
    const CPackProjectVariant* variant = request.GetProject()->FindVariant( target, variantId );
    if ( GUCEF_NULL == pack || GUCEF_NULL == variant )
    {
        AddError( problems, CPackProjectProblem::CodeUnknownId, "The project has no pack \"" + record.GetPackId() + "\" for \"" + record.GetVariant() + "\"", CORE::CString::Empty, record.GetVariant() );
        return false;
    }
    CPlatformProfile profile;
    CORE::CString digest;
    CPackBuildConfiguration configuration;
    if ( !CPlatformProfileResolver( *request.GetProfiles() ).ResolveVariant( *variant, profile, digest, problems ) ||
         !CPackBuildConfigurationResolver::Resolve( *request.GetProject(), *pack, target, variantId, profile, configuration, problems ) )
        return false;
    const CORE::CString folder = CVfsPaths::FolderOf( recordVfsPath );
    if ( !configuration.GetOverlayBase().IsNULLOrEmpty() && CVfsPaths::FolderOf( configuration.GetOverlayBase() ).IsNULLOrEmpty() )
        configuration.SetOverlayBase( CVfsPaths::Join( folder, configuration.GetOverlayBase() ) );

    // what the record says is in it
    CPackBuildStagedContent content;
    CORE::CString::StringSet paths;
    TPackBuildFileBytesMap readBack;
    bool isWhole = true;
    for ( CORE::CDataNode::const_iterator i = record.GetItems().ConstBegin(); i != record.GetItems().ConstEnd(); ++i )
    {
        const CORE::CString itemId = CPackProject::ReadText( *(*i), "id" );
        const CORE::CDataNode* files = (*i)->FindChild( "files" );
        if ( GUCEF_NULL == files )
            continue;
        for ( CORE::CDataNode::const_iterator f = files->ConstBegin(); f != files->ConstEnd(); ++f )
        {
            CPackBuildStagedFile file;
            file.SetPackPath( CPackProject::ReadText( *(*f), "path" ) );
            file.SetSize( CPackProject::ReadNumber( *(*f), "size", 0 ) );
            file.SetSha256( CPackProject::ReadText( *(*f), "sha256" ) );
            file.SetContentClass( CPackProject::ReadText( *(*f), "contentClass" ) );
            file.SetItemType( CPackProject::ReadText( *(*i), "type" ) );
            file.SetItemId( itemId );
            CORE::CString reason;
            if ( !content.Add( file, reason ) )
            {
                AddError( problems, CPackProjectProblem::CodePathConflict, reason, itemId, record.GetVariant() );
                isWhole = false;
            }
            paths.insert( file.GetPackPath() );
            for ( size_t x=0; x<request.GetProject()->GetIndexes().size(); ++x )
                if ( request.GetProject()->GetIndexes()[ x ].GetItemId() == itemId )
                    readBack[ file.GetPackPath() ];
        }
    }
    CIPackBuildOutput* output = CPackBuildRun::CreateOutput( record.GetOutput().GetKind() );
    if ( GUCEF_NULL == output )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "There is no output \"" + record.GetOutput().GetKind() + "\"", CORE::CString::Empty, record.GetVariant() );
        return false;
    }
    CPackBuildOutputRequest check;
    check.SetContent( &content );
    check.SetConfiguration( &configuration );
    check.SetKeySource( request.GetKeySource() );
    check.SetObserver( request.GetObserver() );
    check.SetOutputVfsPath( CVfsPaths::Join( folder, record.GetOutput().GetFiles().front() ) );
    check.SetMaxThreads( request.GetOptions().GetMaxThreads() );
    check.SetReadBack( &readBack );
    CPackBuildOutputResult found;
    const size_t before = problems.size();
    isWhole = output->Verify( check, found ) && isWhole;
    GUCEF_DELETE output;
    problems.insert( problems.end(), found.GetProblems().begin(), found.GetProblems().end() );
    if ( isWhole && !record.GetOutput().GetRootDigest().IsNULLOrEmpty() && found.GetRootDigest().Lowercase() != record.GetOutput().GetRootDigest().Lowercase() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "The output has another root digest than its record", CORE::CString::Empty, record.GetVariant() );
        isWhole = false;
    }

    // references lead to the other packs of the variant too: their records are beside this one
    if ( !readBack.empty() )
    {
        VFS::CVFS::TStringVector others;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( others, folder, false, false, CORE::CString( "*" ) + RecordEnding );
        for ( size_t o=0; o<others.size(); ++o )
        {
            CPackBuildRecord other;
            if ( !other.Load( CVfsPaths::Join( folder, CVfsPaths::NameOf( CVfsPaths::Normalize( others[ o ] ) ) ) ) || other.GetVariant() != record.GetVariant() || other.GetProjectName() != record.GetProjectName() )
                continue;
            for ( CORE::CDataNode::const_iterator i = other.GetItems().ConstBegin(); i != other.GetItems().ConstEnd(); ++i )
            {
                const CORE::CDataNode* files = (*i)->FindChild( "files" );
                for ( CORE::CDataNode::const_iterator f = GUCEF_NULL != files ? files->ConstBegin() : (*i)->ConstEnd(); GUCEF_NULL != files && f != files->ConstEnd(); ++f )
                    paths.insert( CPackProject::ReadText( *(*f), "path" ) );
            }
        }
    }
    for ( size_t x=0; isWhole && x<request.GetProject()->GetIndexes().size(); ++x )
    {
        const CPackProjectIndex& index = request.GetProject()->GetIndexes()[ x ];
        const CPackProjectItem* item = request.GetProject()->FindItem( index.GetItemId() );
        const CPackProjectPlacement* placement = GUCEF_NULL != item ? item->FindPlacement( record.GetPackId(), target, variantId ) : GUCEF_NULL;
        const TPackBuildFileBytesMap::const_iterator bytes = GUCEF_NULL != placement ? readBack.find( placement->GetPath() ) : readBack.end();
        if ( bytes != readBack.end() )
            isWhole = CheckPackedIndex( index, (*bytes).second, placement->GetPath(), paths, record.GetVariant(), problems ) && isWhole;
    }
    for ( size_t p=before; p<problems.size(); ++p )
        if ( problems[ p ].GetVariant().IsNULLOrEmpty() )
            problems[ p ].SetVariant( record.GetVariant() );
    return isWhole;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildRun::MakeRecordPath( const CORE::CString& outputVfsPath )
{GUCEF_TRACE;

    return outputVfsPath + RecordEnding;
}

/*-------------------------------------------------------------------------*/

CIPackBuildOutput*
CPackBuildRun::CreateOutput( const CORE::CString& kind )
{GUCEF_TRACE;

    if ( kind == "guppack" )
        return GUCEF_NEW CPackBuildGupPackOutput();
    if ( kind == "folder" )
        return GUCEF_NEW CPackBuildFolderOutput();
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
