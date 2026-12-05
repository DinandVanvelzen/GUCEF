/*
 *  AssetWorkbenchLib: the open of an asset of the store in the session, converted first when it needs to be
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICERESULT_H
#include "gucefASSETSTORE_CAssetServiceResult.h"
#define GUCEF_ASSETSTORE_CASSETSERVICERESULT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICERESULT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETJOBENTRY_H
#include "gucefASSETSTORE_CAssetJobEntry.h"
#define GUCEF_ASSETSTORE_CASSETJOBENTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETJOBENTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#include "gucefASSETSTORE_CRemoteAssetShares.h"
#define GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#endif /* GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESPANE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

#include "AssetWorkbenchLib_CWorkbenchStoreAssetOpen.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 JobPollMs = 250;
static const UInt32 RefreshWaitMs = 300;
static const UInt32 MaxRefreshes = 20;         /**< the catalogue follows a conversion job shortly after it ended */
static const UInt32 RemoteQuietMs = 750;       /**< no fetch for this long: the views have what they asked for */
static const UInt32 RemoteShowWaitMs = 10000;  /**< the page fetches what a view missed within this time and opens again */
static const UInt32 LocalShowWaitMs = 2000;

bool
HasFile( ASSETSTORE::TAssetStoreStatus status, const CORE::CString& path )
{
    return ASSETSTORE::ASSETSTORE_STATUS_OK == status && !path.IsNULLOrEmpty();
}

/** For a service in this process: a file the catalogue names and the disk does not have counts as not there */
void
LookAtLocalFiles( ASSETSTORE::CAssetFileSet& files )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( HasFile( files.mainStatus, files.mainVfsPath ) && !vfs.FileExists( files.mainVfsPath ) )
        files.mainStatus = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND;
    if ( HasFile( files.convertedStatus, files.convertedVfsPath ) && !vfs.FileExists( files.convertedVfsPath ) )
        files.convertedStatus = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::SRequest::SRequest( void )
    : assetId()
    , sourceStage( false )
    , cookedStage( false )
    , convertIfNeeded( true )
    , caller()
    , revision( -1 )
    , files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStoreAssetOpen::SRequest::Save( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "assetId", assetId );
    node.SetAttribute( "sourceStage", sourceStage );
    node.SetAttribute( "cookedStage", cookedStage );
    node.SetAttribute( "convertIfNeeded", convertIfNeeded );
    node.SetAttribute( "caller", caller );
    node.SetAttribute( "revision", revision );
    CORE::CDataNode* set = node.AddChild( "files", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    files.Serialize( *set, settings );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::SRequest::Load( const CORE::CDataNode& node )
{GUCEF_TRACE;

    assetId = node.GetAttributeValue( "assetId" ).AsString( CORE::CString::Empty, true );
    sourceStage = node.GetAttributeValue( "sourceStage" ).AsBool( false, true );
    cookedStage = node.GetAttributeValue( "cookedStage" ).AsBool( false, true );
    convertIfNeeded = node.GetAttributeValue( "convertIfNeeded" ).AsBool( true, true );
    caller = node.GetAttributeValue( "caller" ).AsString( CORE::CString::Empty, true );
    revision = node.GetAttributeValue( "revision" ).AsInt64( -1, true );
    files.Clear();
    const CORE::CDataNode* set = node.FindChild( "files" );
    CORE::CDataNodeSerializableSettings settings;
    return !assetId.IsNULLOrEmpty() && GUCEF_NULL != set && files.Deserialize( *set, settings );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::SRequest::NeedsConversion( void ) const
{GUCEF_TRACE;

    // a model, or a scene or prefab of another engine, with its original in the store and no converted file; a picture, a material
    // and the like are shown from their originals
    if ( sourceStage || !convertIfNeeded || files.packId.IsNULLOrEmpty() || !HasFile( files.mainStatus, files.mainVfsPath ) ||
         ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND != files.convertedStatus )
        return false;
    const EAssetKind kind = CAssetTypeResolver::GetKind( files.mainVfsPath );
    return ASSETKIND_MODEL == kind || ASSETKIND_PREFAB == kind ||
           ( ASSETKIND_SCENE == kind && "scene" != CAssetTypeResolver::GetExtension( files.mainVfsPath ).Lowercase() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::SRequest::CanOpen( void ) const
{GUCEF_TRACE;

    return HasFile( files.mainStatus, files.mainVfsPath ) || HasFile( files.convertedStatus, files.convertedVfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::SplitOriginalPath( const CORE::CString& vfsPath, CORE::CString& locationRoot, CORE::CString& packFolder, CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const CORE::CString marker = "/" + ASSETSTORE::CPackStorageLayout::OriginalArea + "/";
    const Int32 at = path.HasSubstr( marker, true );
    if ( at <= 0 )
        return false;
    CORE::CString area;
    if ( !ASSETSTORE::CPackStorageLayout::SplitAreaPath( path.CutChars( (UInt32) at + 1, true ), area, packFolder, assetPath ) || assetPath.IsNULLOrEmpty() )
        return false;
    locationRoot = path.SubstrToIndex( (UInt32) at, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::SCandidate::SCandidate( void )
    : path()
    , stage()
    , converted( false )
    , model( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::SRequest::GetCandidates( GUCEF::vector< SCandidate >& candidates ) const
{GUCEF_TRACE;

    candidates.clear();
    const bool hasMain = HasFile( files.mainStatus, files.mainVfsPath );
    const bool hasConverted = HasFile( files.convertedStatus, files.convertedVfsPath );
    const bool mainIsModel = hasMain && ASSETKIND_MODEL == CAssetTypeResolver::GetKind( files.mainVfsPath );

    if ( cookedStage )
    {
        // only a file of the cooked area is the cooked asset: without a cook the converted file is the intermediate
        const CORE::CString area = "/" + ASSETSTORE::CPackStorageLayout::CookedArea + "/";
        if ( !hasConverted || ( "/" + CAssetMounter::NormalizePath( files.convertedVfsPath ) ).HasSubstr( area, true ) < 0 )
            return false;
        SCandidate cooked;
        cooked.path = files.convertedVfsPath;
        cooked.stage = "cooked";
        cooked.converted = true;
        candidates.push_back( cooked );
        return true;
    }

    SCandidate source;
    source.path = files.mainVfsPath;
    source.stage = "source";
    source.model = mainIsModel;
    if ( sourceStage ? hasMain : !hasConverted && hasMain )
    {
        candidates.push_back( source );
        return true;
    }
    if ( !hasConverted )
        return false;

    SCandidate converted;
    converted.path = files.convertedVfsPath;
    converted.stage = "intermediate";
    converted.converted = true;
    // a model whose converted file is not a model (the cooked scene of the store): the glTF of the converter in the intermediate
    if ( mainIsModel && ASSETKIND_MODEL != CAssetTypeResolver::GetKind( files.convertedVfsPath ) )
    {
        CORE::CString root, packFolder, relative;
        if ( SplitOriginalPath( files.mainVfsPath, root, packFolder, relative ) )
        {
            const CORE::CString intermediate = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::IntermediateArea ), packFolder );
            converted.path = ASSETSTORE::CPackStorageLayout::Join( intermediate, CORE::StripFileExtention( relative ) + ".gltf" );
            converted.model = true;
            candidates.push_back( converted );
        }
        candidates.push_back( source );
        return true;
    }
    candidates.push_back( converted );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::CWorkbenchStoreAssetOpen( const SRequest& request, const ASSETSTORE::TAssetStoreServicePtr& service )
    : m_request( request )
    , m_service( service )
    , m_phase( PHASE_START )
    , m_state( STATE_RUNNING )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_askedMs( 0 )
    , m_refreshes( 0 )
    , m_ticket( 0 )
    , m_quietSinceMs( 0 )
    , m_settleSinceMs( 0 )
    , m_skinnedMeshOpened( false )
    , m_touchedViews( false )
    , m_candidates()
    , m_candidate( 0 )
    , m_preferenceHeld( GUCEF_NULL )
    , m_openedPath()
    , m_stage()
    , m_errorCode()
    , m_problem()
    , m_conversionJobId()
    , m_conversionState()
    , m_conversionMessage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::~CWorkbenchStoreAssetOpen()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CWorkbenchStoreAssetOpen::SRequest& CWorkbenchStoreAssetOpen::GetRequest( void ) const { return m_request; }
bool CWorkbenchStoreAssetOpen::HasTouchedViews( void ) const { return m_touchedViews; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetOpenedPath( void ) const { return m_openedPath; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetStage( void ) const { return m_stage; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetErrorCode( void ) const { return m_errorCode; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetProblem( void ) const { return m_problem; }
bool CWorkbenchStoreAssetOpen::HasConverted( void ) const { return !m_conversionState.IsNULLOrEmpty(); }
const CORE::CString& CWorkbenchStoreAssetOpen::GetConversionJobId( void ) const { return m_conversionJobId; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetConversionState( void ) const { return m_conversionState; }
const CORE::CString& CWorkbenchStoreAssetOpen::GetConversionMessage( void ) const { return m_conversionMessage; }

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchStoreAssetOpen::GetProgressNote( void ) const
{GUCEF_TRACE;

    switch ( m_phase )
    {
        case PHASE_CONVERT_STARTING:
        case PHASE_CONVERTING:
        case PHASE_REFRESHING: return "converting";
        case PHASE_FETCHING: return "fetching";
        case PHASE_ENDED: return CORE::CString::Empty;
        default: return "loading";
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchStoreAssetOpen::GetExpectedPath( CWorkbenchShell& shell ) const
{GUCEF_TRACE;

    if ( m_service.IsNULL() || m_request.NeedsConversion() )
        return CORE::CString::Empty;
    GUCEF::vector< SCandidate > candidates;
    if ( !m_request.GetCandidates( candidates ) )
        return CORE::CString::Empty;
    CORE::CString path = candidates[ 0 ].path;
    if ( !m_service->IsInProcess() )
    {
        CAssetSourcesPane* sources = shell.GetSources();
        if ( GUCEF_NULL == sources || GUCEF_NULL == sources->GetRemoteFiles() )
            return CORE::CString::Empty;
        path = sources->GetRemoteFiles()->ToClientPath( path );
    }
    return CAssetMounter::NormalizePath( path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStoreAssetOpen::HoldCookedPreference( CWorkbenchShell& shell, bool hold )
{GUCEF_TRACE;

    if ( hold && GUCEF_NULL == m_preferenceHeld && shell.IsCookedOutputPreferred() )
    {
        shell.SetCookedOutputPreferred( false );
        m_preferenceHeld = &shell;
    }
    else
    if ( !hold && GUCEF_NULL != m_preferenceHeld )
    {
        m_preferenceHeld->SetCookedOutputPreferred( true );
        m_preferenceHeld = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::EState
CWorkbenchStoreAssetOpen::FailCandidate( CWorkbenchShell& shell, const CORE::CString& code, const CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_candidate + 1 < m_candidates.size() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStoreAssetOpen: " << m_candidates[ m_candidate ].path << " cannot be shown (" << problem << "): the next file of the asset is opened" );
        ++m_candidate;
        m_ticket = 0;
        m_phase = PHASE_OPEN;
        return m_state;
    }
    HoldCookedPreference( shell, false );
    return Fail( code, problem );
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::EState
CWorkbenchStoreAssetOpen::Fail( const CORE::CString& code, const CORE::CString& problem )
{GUCEF_TRACE;

    m_errorCode = code;
    m_problem = problem;
    m_phase = PHASE_ENDED;
    m_state = STATE_FAILED;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStoreAssetOpen: The asset " << m_request.assetId << " was not opened: " << problem );
    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStoreAssetOpen::StartConversion( void )
{GUCEF_TRACE;

    ASSETSTORE::CAssetReprocessRequest spec;
    spec.operation = ASSETSTORE::CAssetPipelineOperations::AssetRegenerateIntermediate;
    spec.packId = m_request.files.packId;
    spec.storeAssetIds.push_back( m_request.assetId );
    spec.cook = true;
    spec.caller = m_request.caller;
    spec.machine = true;
    ASSETSTORE::CAssetPipelineRequest request;
    spec.ToRequest( request );
    request.machineCaller = true;
    m_conversionState = "running";
    m_future = m_service->StartPipelineJobAsync( "mcp-open-" + ASSETSTORE::CAssetToolContext::MakeHandle(), request );
    m_askedMs = CWorkbenchToolRuntime::NowMs();
    m_phase = PHASE_CONVERT_STARTING;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStoreAssetOpen: The asset " << m_request.assetId << " has no converted file: the service converts it first" );
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::EState
CWorkbenchStoreAssetOpen::Update( CWorkbenchShell& shell, CWorkbenchAutomation& automation )
{GUCEF_TRACE;

    if ( STATE_RUNNING != m_state )
        return m_state;
    if ( m_service.IsNULL() )
        return Fail( "backend-unavailable", "No asset store service is connected" );
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    switch ( m_phase )
    {
        case PHASE_START:
        {
            if ( m_request.NeedsConversion() )
            {
                StartConversion();
                return m_state;
            }
            m_phase = PHASE_OPEN;
            return Open( shell, automation );
        }
        case PHASE_CONVERT_STARTING:
        {
            if ( !m_future.HasNoFuture() && !m_future.IsReady() )
                return m_state;
            ASSETSTORE::CAssetServiceResult started;
            const bool answered = ASSETSTORE::CIAssetStoreService::TryGetFutureResult( m_future, started );
            if ( !answered || ASSETSTORE::ASSETSTORE_STATUS_OK != started.status || started.id.IsNULLOrEmpty() )
            {
                m_conversionState = "failed";
                m_conversionMessage = answered && !started.message.IsNULLOrEmpty() ? started.message : ASSETSTORE::CIAssetStoreService::GetMessageOfFuture( m_future );
                m_phase = PHASE_OPEN;
                return Open( shell, automation );
            }
            m_conversionJobId = started.id;
            m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
            m_askedMs = 0;
            m_phase = PHASE_CONVERTING;
            return m_state;
        }
        case PHASE_CONVERTING:
        {
            if ( 0 == m_askedMs || ( m_future.HasNoFuture() && now - m_askedMs >= JobPollMs ) )
            {
                m_future = m_service->GetJobAsync( m_conversionJobId );
                m_askedMs = now;
                return m_state;
            }
            if ( !m_future.HasNoFuture() && !m_future.IsReady() )
                return m_state;
            if ( now - m_askedMs < JobPollMs )
                return m_state;
            ASSETSTORE::CAssetJobEntry job;
            const bool answered = ASSETSTORE::CIAssetStoreService::TryGetFutureResult( m_future, job );
            const ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( m_future );
            m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
            m_askedMs = 0;
            // a service that cannot be reached for a moment is asked again; one that does not know the job has ended it
            if ( !answered && ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND != status )
            {
                m_askedMs = now;
                return m_state;
            }
            if ( answered && !ASSETSTORE::AssetJobStateIsFinal( job.state ) )
            {
                m_askedMs = now;
                return m_state;
            }
            m_conversionState = !answered || ASSETSTORE::ASSETJOB_STATE_DONE == job.state ? CORE::CString( "completed" ) : CORE::CString( "failed" );
            if ( answered )
                m_conversionMessage = job.message.IsNULLOrEmpty() ? job.resultText : job.message;
            m_phase = PHASE_REFRESHING;
            return m_state;
        }
        case PHASE_REFRESHING:
        {
            if ( 0 == m_askedMs || ( m_future.HasNoFuture() && now - m_askedMs >= RefreshWaitMs ) )
            {
                m_future = m_service->GetAssetFileSetAsync( m_request.assetId );
                m_askedMs = now;
                return m_state;
            }
            if ( !m_future.HasNoFuture() && !m_future.IsReady() )
                return m_state;
            ASSETSTORE::CAssetFileSet files;
            const bool answered = ASSETSTORE::CIAssetStoreService::TryGetFutureResult( m_future, files );
            m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
            if ( answered )
            {
                if ( m_service->IsInProcess() )
                    LookAtLocalFiles( files );
                m_request.files = files;
            }
            ++m_refreshes;
            const bool converted = answered && HasFile( files.convertedStatus, files.convertedVfsPath );
            if ( !converted && "completed" == m_conversionState && m_refreshes < MaxRefreshes )
            {
                m_askedMs = now;
                return m_state;
            }
            if ( !converted )
            {
                if ( "completed" == m_conversionState && m_conversionMessage.IsNULLOrEmpty() )
                    m_conversionMessage = "the conversion made no converted file of the asset";
                m_conversionState = "failed";
            }
            m_phase = PHASE_OPEN;
            return Open( shell, automation );
        }
        case PHASE_OPEN:
        {
            return Open( shell, automation );
        }
        case PHASE_FETCHING:
        {
            CAssetSourcesPane* sources = shell.GetSources();
            if ( GUCEF_NULL == sources )
                return Fail( "backend-unavailable", "The workbench has no sources any more" );
            CORE::CString path;
            CORE::CString problem;
            switch ( sources->GetRemoteOpenState( m_ticket, path, problem ) )
            {
                case CAssetSourcesPane::REMOTEOPENSTATE_RUNNING:
                    return m_state;
                case CAssetSourcesPane::REMOTEOPENSTATE_OPENED:
                {
                    m_touchedViews = true;
                    m_openedPath = CAssetMounter::NormalizePath( path );
                    m_settleSinceMs = now;
                    m_quietSinceMs = 0;
                    m_phase = PHASE_SETTLING;
                    return m_state;
                }
                case CAssetSourcesPane::REMOTEOPENSTATE_FAILED:
                    return FailCandidate( shell, "failed", problem.IsNULLOrEmpty() ? CORE::CString( "The files of the asset were not fetched" ) : problem );
                default:
                    HoldCookedPreference( shell, false );
                    return Fail( "change-conflict", "Another asset was opened or the store connection changed while the files were fetched; call again" );
            }
        }
        case PHASE_SETTLING:
        {
            return Settle( shell );
        }
        default:
        {
            return m_state;
        }
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::EState
CWorkbenchStoreAssetOpen::Open( CWorkbenchShell& shell, CWorkbenchAutomation& automation )
{GUCEF_TRACE;

    const ASSETSTORE::CAssetFileSet& files = m_request.files;
    if ( m_candidates.empty() && !m_request.GetCandidates( m_candidates ) )
    {
        const CORE::CString why = !m_conversionMessage.IsNULLOrEmpty() ? m_conversionMessage : ( m_request.cookedStage ? files.convertedMessage : files.mainMessage );
        return Fail( "not-found", ( m_request.cookedStage ? "The asset " + m_request.assetId + " has no cooked file" : "The files of the asset " + m_request.assetId + " are not there" ) +
                                  ( why.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + why ) );
    }
    const SCandidate candidate = m_candidates[ m_candidate ];
    m_stage = candidate.stage;
    // the converted file stands for its original, where there is one
    const bool standsFor = candidate.converted && HasFile( files.mainStatus, files.mainVfsPath );
    HoldCookedPreference( shell, candidate.model );

    if ( m_service->IsInProcess() )
    {
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( candidate.path ) )
            return FailCandidate( shell, "not-found", "There is no file " + candidate.path );
        // told before the views open the file: what reads the documents of the model reads those of its original
        shell.SetStoreOriginal( candidate.path, standsFor ? files.mainVfsPath : CORE::CString::Empty );
        m_touchedViews = true;
        CORE::CString message;
        if ( CWorkbenchAutomationResult::STATUS_OK != automation.OpenAsset( candidate.path, message ) )
            return FailCandidate( shell, "failed", message );
        m_openedPath = CAssetMounter::NormalizePath( candidate.path );
        m_settleSinceMs = CWorkbenchToolRuntime::NowMs();
        m_quietSinceMs = 0;
        m_phase = PHASE_SETTLING;
        return Settle( shell );
    }

    CAssetSourcesPane* sources = shell.GetSources();
    if ( GUCEF_NULL == sources || !( sources->GetServicePtr() == m_service ) || GUCEF_NULL == sources->GetRemoteFiles() )
    {
        HoldCookedPreference( shell, false );
        return Fail( "backend-unavailable", "The files of the remote asset store are not mounted (yet); try again" );
    }
    // what a conversion or a publication wrote since the folders were listed is seen
    sources->GetRemoteFiles()->ForgetMetadata();
    shell.SetStoreOriginal( sources->GetRemoteFiles()->ToClientPath( candidate.path ),
                            standsFor ? sources->GetRemoteFiles()->ToClientPath( files.mainVfsPath ) : CORE::CString::Empty );
    ASSETSTORE::CAssetFileSet wanted = files;
    if ( candidate.converted )
    {
        wanted.convertedVfsPath = candidate.path;
        wanted.convertedStatus = ASSETSTORE::ASSETSTORE_STATUS_OK;
        // the file may be one the catalogue does not list as the converted one: it is fetched with the set
        bool listed = false;
        for ( size_t f=0; f<wanted.files.size(); ++f )
            listed = listed || wanted.files[ f ].path == candidate.path;
        if ( !listed )
        {
            ASSETSTORE::CAssetFileRecord record;
            record.path = candidate.path;
            record.role = "converted";
            wanted.files.push_back( record );
        }
    }
    const CORE::CString normalised = CAssetMounter::NormalizePath( candidate.path );
    const Int32 slash = normalised.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? normalised : normalised.CutChars( (UInt32) slash + 1, true );
    if ( !sources->OpenRemoteFileSet( wanted, name, candidate.converted, m_ticket ) )
    {
        HoldCookedPreference( shell, false );
        return Fail( "backend-unavailable", "The remote asset store takes no open now; try again" );
    }
    m_phase = PHASE_FETCHING;
    return m_state;
}

/*-------------------------------------------------------------------------*/

CWorkbenchStoreAssetOpen::EState
CWorkbenchStoreAssetOpen::Settle( CWorkbenchShell& shell )
{GUCEF_TRACE;

    // the mesh of a cooked scene is a file of the folder the scene came from: there is nothing left to fetch
    const bool remote = !m_service->IsInProcess() && !m_skinnedMeshOpened;
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    if ( remote )
    {
        CAssetSourcesPane* sources = shell.GetSources();
        if ( GUCEF_NULL == sources )
            return Fail( "backend-unavailable", "The workbench has no sources any more" );
        CORE::CString path;
        CORE::CString problem;
        const CAssetSourcesPane::ERemoteOpenState state = sources->GetRemoteOpenState( m_ticket, path, problem );
        if ( CAssetSourcesPane::REMOTEOPENSTATE_FAILED == state )
            return FailCandidate( shell, "failed", problem );
        if ( CAssetSourcesPane::REMOTEOPENSTATE_UNKNOWN == state )
        {
            HoldCookedPreference( shell, false );
            return Fail( "change-conflict", "Another asset was opened or the store connection changed while the asset was loading; call again" );
        }
        // files a view missed are being fetched: the page opens the asset again when they are in
        if ( !sources->IsRemoteOpenSettled() )
        {
            m_quietSinceMs = 0;
            m_settleSinceMs = now;
            return m_state;
        }
    }
    if ( shell.IsOpening() )
    {
        m_quietSinceMs = 0;
        m_settleSinceMs = now;
        return m_state;
    }
    if ( 0 == m_quietSinceMs )
        m_quietSinceMs = now;
    CWorkbenchAssetContext& context = shell.GetAssetContext();
    const bool shown = CAssetMounter::NormalizePath( shell.GetShownPath() ) == m_openedPath &&
                       CWorkbenchAssetContext::LOADSTATE_FAILED != context.GetLoadState() && CWorkbenchAssetContext::LOADSTATE_LOADING != context.GetLoadState();
    if ( shown && now - m_quietSinceMs >= (UInt64) ( remote ? RemoteQuietMs : 0 ) )
    {
        if ( m_request.cookedStage && !m_skinnedMeshOpened && OpenSkinnedMeshOfScene( shell ) )
            return m_state;
        HoldCookedPreference( shell, false );
        m_phase = PHASE_ENDED;
        m_state = STATE_OPENED;
        return m_state;
    }
    if ( !shown && now - m_settleSinceMs >= (UInt64) ( remote ? RemoteShowWaitMs : LocalShowWaitMs ) )
    {
        const CORE::CString why = context.GetLoadProblem();
        return FailCandidate( shell, "failed", "The asset cannot be shown" + ( why.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + why ) );
    }
    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStoreAssetOpen::ListSceneResourcePaths( const CORE::CString& scenePath, const CORE::CString& resourceName, CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    paths.clear();
    CORE::CString folder = scenePath;
    Int32 slash = folder.HasChar( '/', false );
    while ( slash > 0 )
    {
        folder = folder.SubstrToIndex( (UInt32) slash, true );
        paths.push_back( folder + "/" + resourceName );
        slash = folder.HasChar( '/', false );
    }
    paths.push_back( resourceName );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStoreAssetOpen::OpenSkinnedMeshOfScene( CWorkbenchShell& shell )
{GUCEF_TRACE;

    CORE::CString meshName;
    if ( ASSETKIND_SCENE != shell.GetShownKind() || !shell.GetSceneView().GetSingleSkinnedMesh( meshName ) )
        return false;
    CORE::CString::StringVector candidates;
    ListSceneResourcePaths( m_openedPath, meshName, candidates );
    CORE::CString mesh;
    for ( size_t i=0; i<candidates.size() && mesh.IsNULLOrEmpty(); ++i )
        if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( candidates[ i ] ) )
            mesh = candidates[ i ];
    if ( mesh.IsNULLOrEmpty() || !shell.OpenAsset( mesh ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStoreAssetOpen: The skinned mesh " << meshName << " of the cooked scene cannot be opened by itself: the scene is shown" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStoreAssetOpen: The cooked scene is one skinned mesh: " << mesh << " is shown, with its animations" );
    m_skinnedMeshOpened = true;
    m_openedPath = CAssetMounter::NormalizePath( mesh );
    m_quietSinceMs = 0;
    m_settleSinceMs = CWorkbenchToolRuntime::NowMs();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStoreAssetOpen::Cancel( CWorkbenchShell& shell )
{GUCEF_TRACE;

    if ( STATE_RUNNING != m_state )
        return;
    if ( PHASE_CONVERTING == m_phase && !m_conversionJobId.IsNULLOrEmpty() && !m_service.IsNULL() )
        m_service->ControlJobAsync( "mcp-open-" + ASSETSTORE::CAssetToolContext::MakeHandle(), m_conversionJobId, ASSETSTORE::ASSETJOB_ACTION_CANCEL );
    CAssetSourcesPane* sources = shell.GetSources();
    if ( GUCEF_NULL != sources && 0 != m_ticket )
        sources->CancelRemoteOpen( m_ticket );
    HoldCookedPreference( shell, false );
    Fail( "cancelled", "The open was cancelled" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
