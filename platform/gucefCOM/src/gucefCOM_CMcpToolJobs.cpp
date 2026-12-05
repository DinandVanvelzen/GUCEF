/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#include <fstream>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CIDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "gucefCORE_CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefCOM_CMcpToolJobs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* JobKind = "tool";
static const UInt32 SaveIntervalInMs = 1000;
static const UInt64 ResultTtlInMs = 24 * 3600 * 1000;       /**< how long the outcome of a task can be asked for */
static const UInt32 TaskPollIntervalInMs = 5000;
static const UInt32 MaxResultBytes = 4 * 1024 * 1024;     /**< text and structured content of a result read back from its file */

static CMcpToolJobs* g_mcpToolJobs = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The data of the task of a job: the tool, its arguments and the file its result goes into */
class CMcpToolJobData : public CORE::CIDataNodeSerializableTaskData
{
    public:

    static const CORE::CString TaskType;

    CORE::CString tool;
    CORE::CString document;
    CORE::CDataNode arguments;

    CMcpToolJobData( void ) : CORE::CIDataNodeSerializableTaskData(), tool(), document(), arguments( GUCEF_DATATYPE_OBJECT ) {}
    CMcpToolJobData( const CMcpToolJobData& src ) : CORE::CIDataNodeSerializableTaskData( src ), tool( src.tool ), document( src.document ), arguments( src.arguments ) {}
    virtual ~CMcpToolJobData() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const CORE::CString& GetTaskTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetThreadPoolName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::CString::Empty; }
    virtual bool GetOnlyUseExistingThreadPool( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool GetTaskCanBeQueued( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 GetTaskId( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CMcpToolJobData( *this ); }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { static const CORE::CString name = CloneableTypeName(); return name; }
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CloneableTypeName(); }
    static const char* CloneableTypeName( void ) { return "GUCEF::COM::CMcpToolJobData"; }

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE
    {
        domRootNode.SetAttribute( "tool", tool );
        domRootNode.SetAttribute( "document", document );
        CORE::CDataNode copy( arguments );
        copy.SetName( "arguments" );
        domRootNode.AddChild( copy );
        return true;
    }

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {
        tool = domRootNode.GetAttributeValueOrChildValueByName( "tool" ).AsString( CORE::CString::Empty, true );
        document = domRootNode.GetAttributeValueOrChildValueByName( "document" ).AsString( CORE::CString::Empty, true );
        const CORE::CDataNode* node = domRootNode.FindChild( "arguments" );
        if ( tool.IsNULLOrEmpty() || document.IsNULLOrEmpty() || GUCEF_NULL == node )
            return false;
        arguments = *node;
        arguments.SetName( CORE::CString::Empty );
        return true;
    }
};

const CORE::CString CMcpToolJobData::TaskType = "GUCEF::COM::ToolJob";

/*-------------------------------------------------------------------------*/

/** The job as the host of its tool: cancellation comes from the task, progress goes to the run */
class CJobConsumer : public CORE::CTaskConsumer, public CIMcpRunHost
{
    public:

    CJobConsumer( void ) : CORE::CTaskConsumer(), CIMcpRunHost(), m_task() {}
    virtual ~CJobConsumer() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return CMcpToolJobData::TaskType; }

    /** The whole call is one cycle: the tool runs its agent to the end and watches for cancellation itself */
    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CMcpToolJobData* data = task.IsNULL() ? GUCEF_NULL : MT::CICloneable::CloneableAs< CMcpToolJobData >( task->GetTaskData() );
        if ( GUCEF_NULL == data || GUCEF_NULL == g_mcpToolJobs )
            return true;
        m_task = task;
        if ( g_mcpToolJobs->RunJob( data->tool, data->arguments, *this, data->document ) )
            ReportRunResultDocument( data->document );
        const bool cancelled = task->IsCancellationRequested();
        m_task = CORE::CTaskPtr();
        // false for a cancelled task: true would end its run as succeeded
        return !cancelled;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool IsCancellationRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return !m_task.IsNULL() && m_task->IsCancellationRequested();
    }

    virtual void ReportProgress( Float64 done, Float64 total, const CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        ReportRunProgress( done > 0 ? (UInt64) done : 0, total > 0 ? (UInt64) total : 0, message );
    }

    private:

    CORE::CTaskPtr m_task;
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CJobConsumer, MT::CMutex > TJobConsumerFactory;
typedef CORE::CTFactory< CORE::CIDataNodeSerializableTaskData, CMcpToolJobData, MT::CMutex > TJobDataFactory;

static TJobConsumerFactory g_jobConsumerFactory;
static TJobDataFactory g_jobDataFactory;

/*-------------------------------------------------------------------------*/

/**
 *  The result of a tool call from the file its job wrote: "ok" or "error" on the first line, then the text. A result
 *  with structured content has "ok structured <bytes>" or "error structured <bytes>" on the first line, followed by
 *  that many bytes of JSON before the text
 */
class CDocumentResultBuilder : public COM::CIMcpJobResultBuilder
{
    public:

    virtual void BuildJobResult( const COM::CMcpJobInfo& job, COM::CMcpToolResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        std::string text;
        if ( job.hasRun && !job.run.resultDocument.IsNULLOrEmpty() )
        {
            std::ifstream file( job.run.resultDocument.C_String(), std::ios::in | std::ios::binary );
            char buffer[ 4096 ];
            while ( file && text.size() < MaxResultBytes && ( file.read( buffer, sizeof( buffer ) ) || file.gcount() > 0 ) )
                text.append( buffer, (size_t) file.gcount() );
        }
        const size_t end = text.find( '\n' );
        if ( std::string::npos == end )
        {
            result.SetError( "The task gave no result" + ( job.hasRun && !job.run.outcomeMessage.IsNULLOrEmpty() ? ": " + job.run.outcomeMessage : CORE::CString::Empty ) );
            return;
        }
        const std::string header = text.substr( 0, end );
        const size_t space = header.find( ' ' );
        const std::string status = header.substr( 0, space );
        size_t textStart = end + 1;
        if ( std::string::npos != space )
        {
            const std::string marker = " structured ";
            const UInt64 jsonBytes = 0 == header.compare( space, marker.size(), marker ) ? CORE::StringToUInt64( header.substr( space + marker.size() ), 0 ) : 0;
            CORE::CDataNode structured;
            if ( 0 == jsonBytes || jsonBytes > text.size() - textStart ||
                 !CJsonRpcEndpoint::ParseJsonText( CORE::CString( text.substr( textStart, (size_t) jsonBytes ) ), structured ) )
            {
                result.SetError( "The result of the task cannot be read" );
                return;
            }
            result.SetStructuredContent( structured, false );
            textStart += (size_t) jsonBytes;
        }
        result.AddText( CORE::CString( text.substr( textStart ) ) );
        result.isError = "ok" != status;
    }
};

/*-------------------------------------------------------------------------*/

CMcpContextRunHost::CMcpContextRunHost( COM::CMcpRequestContext& context )
    : CIMcpRunHost()
    , m_context( context )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMcpContextRunHost::IsCancellationRequested( void ) const
{
    return m_context.IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

void
CMcpContextRunHost::ReportProgress( Float64 done, Float64 total, const CORE::CString& message )
{
    m_context.ReportProgress( done, total, message );
}

/*-------------------------------------------------------------------------*/

CMcpToolJobs::CMcpToolJobs( void )
    : CORE::CObservingNotifier()
    , m_scheduler()
    , m_bridge( GUCEF_NULL )
    , m_results()
    , m_timer( GUCEF_NULL )
    , m_directory()
    , m_hostName()
    , m_savedHandles()
    , m_tools()
    , m_lock()
    , m_documentCounter( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpToolJobs::~CMcpToolJobs()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolJobs::Start( COM::CMcpServer& server, const CORE::CString& directory, UInt32 parallel, const CORE::CString& hostName )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_mcpToolJobs || directory.IsNULLOrEmpty() )
        return false;
    m_hostName = hostName;
    m_directory = directory;
    CORE::CreateDirs( m_directory );
    if ( !CORE::DirExists( m_directory ) )
        return false;
    CORE::SetOwnerOnlyAccess( m_directory );

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    g_mcpToolJobs = this;
    taskManager.RegisterTaskConsumerFactory( CMcpToolJobData::TaskType, &g_jobConsumerFactory );
    taskManager.RegisterTaskDataFactory( CMcpToolJobData::TaskType, &g_jobDataFactory );

    CORE::CJobSchedulerSettings settings;
    settings.SetHostName( m_hostName );
    settings.SetDispatcherPoolName( m_hostName + ".jobs.dispatch" );
    settings.SetRunPoolName( m_hostName + ".jobs.run" );
    settings.SetMainThreadPoolName( m_hostName + ".jobs.main" );
    settings.SetDefaultLaneMaxConcurrent( parallel );
    settings.SetStopTimeoutMs( 15000 );
    CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( settings.GetRunPoolName(), true );
    if ( !pool.IsNULL() )
    {
        pool->SetDesiredMinNrOfWorkerThreads( parallel );
        pool->SetDesiredMaxTotalNrOfThreads( (Int32) parallel );
    }
    m_scheduler = taskManager.GetOrCreateJobScheduler( settings, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
    CORE::CString error;
    if ( !m_scheduler.IsNULL() )
        m_scheduler->RegisterSubmittableTaskType( CMcpToolJobData::TaskType );
    if ( m_scheduler.IsNULL() || !m_scheduler->Start( error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, m_hostName + ": Jobs cannot run, so no tasks are offered: " + error );
        Stop();
        return false;
    }

    m_bridge = GUCEF_NEW COM::CMcpJobBridge( m_scheduler );
    COM::CMcpJobBridgeSettings bridgeSettings = m_bridge->GetSettings();
    bridgeSettings.resultTtlMs = ResultTtlInMs;
    bridgeSettings.taskPollIntervalMs = TaskPollIntervalInMs;
    bridgeSettings.maxActivePerPrincipal = parallel;
    m_bridge->SetSettings( bridgeSettings );
    const CORE::CString handles = CORE::CombinePath( m_directory, "handles.json" );
    if ( CORE::FileExists( handles ) && !m_bridge->LoadStateFromFile( handles, error ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, m_hostName + ": The tasks of earlier runs are not known: " + error );
    RemoveOldResults();

    m_results = COM::CIMcpJobResultBuilderPtr( GUCEF_NEW CDocumentResultBuilder() );
    server.SetTaskBridge( m_bridge, m_results );

    m_timer = GUCEF_NEW CORE::CTimer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), SaveIntervalInMs );
    typedef CORE::CTEventHandlerFunctor< CMcpToolJobs > TEventCallback;
    TEventCallback callback( this, &CMcpToolJobs::OnTimer );
    SubscribeTo( m_timer, CORE::CTimer::TimerUpdateEvent, callback );
    m_timer->SetEnabled( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::Stop( void )
{GUCEF_TRACE;

    if ( g_mcpToolJobs != this )
        return;
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_timer;
    m_timer = GUCEF_NULL;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    if ( !m_scheduler.IsNULL() )
    {
        m_scheduler->Stop();
        SaveHandles();
        taskManager.UnregisterJobScheduler( m_scheduler->GetName() );
        m_scheduler.Unlink();
    }
    GUCEF_DELETE m_bridge;
    m_bridge = GUCEF_NULL;
    taskManager.UnregisterTaskConsumerFactory( CMcpToolJobData::TaskType );
    taskManager.UnregisterTaskDataFactory( CMcpToolJobData::TaskType );
    g_mcpToolJobs = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::RegisterTool( const CORE::CString& name, CIMcpJobTool* tool )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_tools[ name ] = tool;
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::UnregisterTool( const CORE::CString& name )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_tools.erase( name );
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolJobs::Takes( const COM::CMcpRequestContext& context ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_bridge && context.IsTaskResultAllowed();
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CMcpToolJobs::Defer( COM::CMcpRequestContext& context ,
                  const CORE::CString& toolName    ,
                  const CORE::CDataNode& arguments ,
                  COM::CMcpToolResult& result      )
{GUCEF_TRACE;

    UInt32 number = 0;
    {
        MT::CScopeMutex lock( m_lock );
        number = ++m_documentCounter;
    }
    CMcpToolJobData data;
    data.tool = toolName;
    data.document = CORE::CombinePath( m_directory, "result-" + CORE::UInt64ToString( MT::PrecisionTickCount() ) + "-" + CORE::UInt32ToString( number ) + ".txt" );
    data.arguments = arguments;
    data.arguments.SetName( CORE::CString::Empty );
    CORE::CDataNode payload( GUCEF_DATATYPE_OBJECT );
    data.Serialize( payload, CORE::CDataNodeSerializableSettings() );

    CORE::CJobDefinition definition;
    definition.SetTaskTypeName( CMcpToolJobData::TaskType );
    definition.SetPayload( payload );

    COM::CMcpJobInfo job;
    CORE::CString error;
    if ( COM::CMcpJobBridge::JOBSTART_STARTED != m_bridge->StartJob( context.GetPrincipal(), JobKind, definition, CORE::CString::Empty, CORE::CString::Empty, job, error ) )
    {
        result.SetError( "The task could not be started: " + error );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    SaveHandles();
    return m_bridge->Wait( context, job.jobId, 0, result, m_results );
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolJobs::RunJob( const CORE::CString& toolName    ,
                   const CORE::CDataNode& arguments ,
                   CIMcpRunHost& host                  ,
                   const CORE::CString& document    )
{GUCEF_TRACE;

    CIMcpJobTool* tool = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        TToolMap::iterator i = m_tools.find( toolName );
        if ( i != m_tools.end() )
            tool = (*i).second;
    }
    COM::CMcpToolResult result;
    if ( GUCEF_NULL == tool )
        result.SetError( "There is no tool " + toolName );
    else
        tool->Run( arguments, host, result );

    std::ofstream file( document.C_String(), std::ios::out | std::ios::binary );
    if ( !file )
        return false;
    CORE::CString structured;
    if ( result.hasStructuredContent && !CJsonRpcEndpoint::ToJsonText( result.structuredContent, structured ) )
        result.SetError( "The structured result of " + toolName + " cannot be written" );
    file << ( result.isError ? "error" : "ok" );
    if ( result.hasStructuredContent && !structured.IsNULLOrEmpty() )
        file << " structured " << ( structured.ByteSize() - 1 ) << "\n" << structured.C_String();
    else
        file << "\n";
    for ( size_t i=0; i<result.content.size(); ++i )
        file << result.content[ i ].text.C_String();
    file.close();
    return !file.fail();
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::OnTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a job that ended is only known to have ended once the bridge looks at it, and only then can it be saved so
    if ( GUCEF_NULL != m_bridge && m_bridge->GetJobCount() > 0 )
    {
        m_bridge->Expire();
        SaveHandles();
    }
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::SaveHandles( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_bridge )
        return;
    MT::CScopeMutex lock( m_lock );
    CORE::CDataNode state;
    CORE::CString handles;
    if ( m_bridge->SaveState( state ) && COM::CJsonRpcEndpoint::ToJsonText( state, handles ) && handles == m_savedHandles )
        return;
    CORE::CString error;
    if ( m_bridge->SaveStateToFile( CORE::CombinePath( m_directory, "handles.json" ), error ) )
        m_savedHandles = handles;
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, m_hostName + ": The tasks cannot be saved: " + error );
}

/*-------------------------------------------------------------------------*/

void
CMcpToolJobs::RemoveOldResults( void )
{GUCEF_TRACE;

    struct CORE::SDI_Data* entry = CORE::DI_First_Dir_Entry( m_directory.C_String() );
    if ( GUCEF_NULL == entry )
        return;
    std::vector< CORE::CString > old;
    do
    {
        const CORE::CString name = CORE::DI_Name( entry );
        if ( 0 == CORE::DI_Is_It_A_File( entry ) || !name.StartsWith( "result-" ) )
            continue;
        const CORE::CString path = CORE::CombinePath( m_directory, name );
        if ( CORE::GetFileModificationTime( path ).GetTimeDifferenceInMillisecondsToNow() > (Int64) ResultTtlInMs )
            old.push_back( path );
    }
    while ( 0 != CORE::DI_Next_Dir_Entry( entry ) );
    CORE::DI_Cleanup( entry );
    for ( size_t i=0; i<old.size(); ++i )
        CORE::DeleteFile( old[ i ] );
}

/*-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */
