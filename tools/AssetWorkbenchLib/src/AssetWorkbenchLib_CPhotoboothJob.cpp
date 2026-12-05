/*
 *  AssetWorkbenchLib: taking a photo without blocking the interface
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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */
#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CACTIVITYSCOPE_H
#include "gucefGUI_CActivityScope.h"
#define GUCEF_GUI_CACTIVITYSCOPE_H
#endif /* GUCEF_GUI_CACTIVITYSCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H
#include "AssetWorkbenchLib_CPhotoboothTaskConsumer.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H ? */

#include "AssetWorkbenchLib_CPhotoboothJob.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CPhotoboothJob::PhotoTakenEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothJob::PhotoTakenEvent";
const CORE::CString CPhotoboothJob::ThreadPoolName = "AssetWorkbenchPhotobooth";
const UInt32 CPhotoboothJob::DefaultMaxTilesInFlight;
const UInt32 CPhotoboothJob::DefaultStitchBudgetMiB;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The task consumer factory is registered while any photobooth job exists */
UInt32 g_factoryUsers = 0;
TPhotoboothTaskConsumerFactory* g_factory = GUCEF_NULL;

void
AcquireFactory( void )
{GUCEF_TRACE;

    if ( 0 == g_factoryUsers++ )
    {
        g_factory = GUCEF_NEW TPhotoboothTaskConsumerFactory();
        CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( CPhotoboothTaskConsumer::TaskType, g_factory );
    }
}

void
ReleaseFactory( void )
{GUCEF_TRACE;

    if ( 0 == --g_factoryUsers )
    {
        CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( CPhotoboothTaskConsumer::TaskType );
        GUCEF_DELETE g_factory;
        g_factory = GUCEF_NULL;
    }
}

const CPhotoboothTaskData*
GetOutcome( const CORE::CFutureResult& future )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return GUCEF_NULL;
    CORE::CTaskPtr task = future.GetResult();
    return task.IsNULL() ? GUCEF_NULL : static_cast< const CPhotoboothTaskData* >( task->GetTaskData() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhotoboothJob::RegisterEvents( void )
{GUCEF_TRACE;

    PhotoTakenEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CPhotoboothJob::CPhotoboothJob( CWorkbenchStage& stage, GUIDRIVEROGRE::COgreWindowContext* window, GUI::CActivityService* activity )
    : CORE::CObservingNotifier()
    , m_capture( stage, window )
    , m_activity( activity )
    , m_registry( GUCEF_NULL )
    , m_maxTilesInFlight( DefaultMaxTilesInFlight )
    , m_stitchBudgetMiB( DefaultStitchBudgetMiB )
    , m_phase( PHASE_IDLE )
    , m_shot()
    , m_control()
    , m_writeLock()
    , m_tiles()
    , m_finish( CORE::TASKSTATUS_UNDEFINED )
    , m_ended()
    , m_nextTile( 0 )
    , m_activityId( 0 )
    , m_jobNumber( 0 )
    , m_progress( 0.0f )
    , m_lastResult()
    , m_lastCancelled( false )
    , m_thumbnailSize( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    AcquireFactory();
    if ( GUCEF_NULL != m_activity )
    {
        TEventCallback cancelCallback( this, &CPhotoboothJob::OnCancelRequested );
        SubscribeTo( m_activity, GUI::CActivityService::CancelRequestedEvent, cancelCallback );
    }
}

/*-------------------------------------------------------------------------*/

CPhotoboothJob::~CPhotoboothJob()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( IsBusy() )
    {
        // a photo whose files are being written completes, any other is given up
        if ( m_control->RequestCancel() )
            Abandon();
        else
        {
            m_ended.push_back( m_finish );
            Abandon();
        }
        if ( GUCEF_NULL != m_activity && 0 != m_activityId )
            m_activity->End( m_activityId );
        if ( GUCEF_NULL != m_registry && 0 != m_jobNumber )
            m_registry->End( m_jobNumber, ASSETSTORE::ASSETJOB_STATE_CANCELLED, "The workbench ends" );
    }
    // the tasks use the write lock of this job: they are waited for
    for ( size_t i=0; i<m_ended.size(); ++i )
    {
        try
        {
            if ( m_ended[ i ].HasAFuture() )
                m_ended[ i ].Await( 600000 );      // a very large photo that is being written completes
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothJob: A task of a photo did not stop in time" );
        }
    }
    m_ended.clear();
    ReleaseFactory();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::SetJobRegistry( CWorkbenchJobRegistry* registry )
{GUCEF_TRACE;

    m_registry = registry;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::SetMaxTilesInFlight( UInt32 maxTilesInFlight )
{GUCEF_TRACE;

    m_maxTilesInFlight = maxTilesInFlight < 1 ? 1 : ( maxTilesInFlight > 16 ? 16 : maxTilesInFlight );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::SetStitchBudgetMiB( UInt32 stitchBudgetMiB )
{GUCEF_TRACE;

    m_stitchBudgetMiB = stitchBudgetMiB;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::CheckRequest( const CPhotoboothSettings& settings, UInt32 stitchBudgetMiB, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CORE::CString reason;
    if ( !settings.IsValid( reason ) )
    {
        problem = "The settings of the photo are not valid: " + reason;
        return false;
    }
    const bool mips = settings.mipsEnabled && ( settings.mipPngPerLevel || settings.mipGupImg || settings.mipDds || settings.mipKtx2 );
    if ( !settings.png && !settings.separateMask && !mips )
    {
        problem = "The settings ask for no picture file: switch on the PNG, the mask or a mip format";
        return false;
    }
    // the picture (4 bytes a pixel) and the coverage of the model (1 byte) are held whole
    const UInt64 bytes = (UInt64) settings.width * settings.height * 5;
    if ( 0 != stitchBudgetMiB && bytes > (UInt64) stitchBudgetMiB * 1024 * 1024 )
    {
        problem = "A photo of " + CORE::UInt32ToString( settings.width ) + " x " + CORE::UInt32ToString( settings.height ) + " pixels takes more than the " +
                  CORE::UInt32ToString( stitchBudgetMiB ) + " MiB the configuration allows (photobooth stitchBudgetMiB)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothJob::EstimateDurationMs( const CPhotoboothSettings& settings, UInt32 tiles )
{GUCEF_TRACE;

    // a tile takes a tenth of a second or so, a megapixel about as much to encode, mips and containers add to that
    const UInt64 pixels = (UInt64) settings.width * settings.height;
    UInt64 estimate = (UInt64) tiles * 100 + pixels * 150 / ( 1024 * 1024 );
    if ( settings.mipsEnabled )
        estimate += pixels * 300 / ( 1024 * 1024 );
    return estimate > 3600000 ? 3600000 : (UInt32) estimate;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::CheckOutputFolder( const CPhotoboothSettings& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    // a folder that cannot be written is told before anything is rendered; the files are written through a writer of their own
    CPhotoOutputWriter writer;
    return writer.Open( settings.outputFolder, problem );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::Begin( const CPhotoboothSettings& settings, const CORE::CString& modelPath )
{GUCEF_TRACE;

    if ( IsBusy() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothJob: A photo is being taken already" );
        return false;
    }
    m_lastResult.Clear();
    m_lastCancelled = false;
    m_progress = 0.0f;
    CORE::CString problem;
    if ( !CheckRequest( settings, m_stitchBudgetMiB, problem ) || !CheckOutputFolder( settings, problem ) )
    {
        m_lastResult.problem = problem;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothJob: " << problem );
        return false;
    }
    m_shot = TPhotoboothShotPtr( GUCEF_NEW CPhotoboothShot() );
    m_shot->settings = settings;
    m_shot->modelPath = modelPath;
    m_shot->thumbnailSize = m_thumbnailSize;
    if ( !m_capture.Begin( *m_shot ) )
    {
        m_lastResult = m_shot->result;
        m_lastResult.picture.Unlink();
        m_lastResult.coverage.Unlink();
        m_shot.Unlink();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothJob: " << m_lastResult.problem );
        return false;
    }
    m_control = TPhotoboothControlPtr( GUCEF_NEW CPhotoboothControl() );
    m_phase = PHASE_RENDERING;
    m_nextTile = 0;
    m_tiles.clear();
    m_finish = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    const CORE::CString label = "Taking picture";
    const UInt32 expected = EstimateDurationMs( settings, m_shot->plan.GetTileCount() );
    if ( GUCEF_NULL != m_activity )
        m_activityId = m_activity->Begin( label, expected, true, true );
    if ( GUCEF_NULL != m_registry )
    {
        m_jobNumber = m_registry->Begin( "photo", CORE::CString::Empty, label, modelPath, true, expected );
        m_registry->LinkActivity( m_jobNumber, m_activityId );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::Queue( const CPhotoboothTaskData& data, CORE::CFutureResult& future )
{GUCEF_TRACE;

    try
    {
        CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
        CORE::ThreadPoolPtr threadPool = taskManager.GetOrCreateThreadPool( ThreadPoolName );
        if ( threadPool.IsNULL() )
            return false;
        threadPool->SetDesiredMaxTotalNrOfThreads( (Int32) m_maxTilesInFlight );
        CPhotoboothTaskData taskData( data );
        future = threadPool->QueueTask( CPhotoboothTaskConsumer::TaskType, &taskData );
        return future.HasAFuture();
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothJob: A task of the photo cannot be queued: " << e.what() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::CollectTiles( void )
{GUCEF_TRACE;

    for ( size_t i=m_tiles.size(); i>0; --i )
    {
        if ( !m_tiles[ i-1 ].IsReady() )
            continue;
        const CPhotoboothTaskData* data = GetOutcome( m_tiles[ i-1 ] );
        if ( GUCEF_NULL == data || !data->succeeded )
        {
            const CORE::CString problem = GUCEF_NULL != data && !data->problem.IsNULLOrEmpty() ? data->problem : CORE::CString( "A render tile was not processed" );
            m_tiles.erase( m_tiles.begin() + ( i-1 ) );
            Fail( problem );
            return;
        }
        m_shot->result.glowPixels += data->glowPixels;
        m_shot->result.processMs += data->processMs;
        m_tiles.erase( m_tiles.begin() + ( i-1 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::RenderNextTile( void )
{GUCEF_TRACE;

    CPhotoboothTaskData data;
    data.kind = CPhotoboothTaskData::KIND_TILE;
    data.shot = m_shot;
    data.control = m_control;
    data.tileIndex = m_nextTile;
    const bool drawn = m_capture.RenderTile( *data.shot, m_nextTile, data.overBlack, data.overWhite );
    // the frames of a tile also drive the activity service: a cancel of the user may have ended the photo meanwhile
    if ( !IsBusy() || data.control.GetPointerAlways() != m_control.GetPointerAlways() || data.control->IsCancelled() )
        return;
    if ( !drawn )
    {
        Fail( data.shot->result.problem );
        return;
    }
    CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
    if ( !Queue( data, future ) )
    {
        Fail( "The processing of the photo cannot be started" );
        return;
    }
    m_tiles.push_back( future );
    if ( ++m_nextTile >= m_shot->plan.GetTileCount() )
    {
        // the last tile has been read: the scene lives again
        m_capture.EndRendering();
        m_phase = PHASE_PROCESSING;
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::Update( void )
{GUCEF_TRACE;

    for ( size_t i=m_ended.size(); i>0; --i )
        if ( m_ended[ i-1 ].HasNoFuture() || m_ended[ i-1 ].IsReady() )
            m_ended.erase( m_ended.begin() + ( i-1 ) );
    if ( !IsBusy() )
        return;

    if ( PHASE_FINISHING == m_phase )
    {
        if ( !m_finish.IsReady() )
        {
            UpdateProgress();
            return;
        }
        const CPhotoboothTaskData* data = GetOutcome( m_finish );
        if ( GUCEF_NULL == data )
        {
            Fail( "The photo was not finished" );
            return;
        }
        if ( !data->succeeded )
        {
            Fail( m_shot->result.problem.IsNULLOrEmpty() ? CORE::CString( "The photo was not finished" ) : m_shot->result.problem );
            return;
        }
        m_lastResult = m_shot->result;
        m_progress = 1.0f;
        if ( GUCEF_NULL != m_activity && 0 != m_activityId )
            m_activity->SetProgress( m_activityId, m_progress );
        Conclude( ASSETSTORE::ASSETJOB_STATE_DONE );
        return;
    }

    CollectTiles();
    if ( !IsBusy() )
        return;
    if ( PHASE_RENDERING == m_phase && (UInt32) m_tiles.size() < m_maxTilesInFlight )
    {
        RenderNextTile();
        // drawing the frames of a tile may have ended the photo (a cancel that arrived meanwhile)
        if ( !IsBusy() )
            return;
    }
    else
    if ( PHASE_PROCESSING == m_phase && m_tiles.empty() )
    {
        CPhotoboothTaskData data;
        data.kind = CPhotoboothTaskData::KIND_FINISH;
        data.shot = m_shot;
        data.control = m_control;
        data.writeLock = &m_writeLock;
        if ( !Queue( data, m_finish ) )
        {
            Fail( "The end of the photo cannot be started" );
            return;
        }
        m_phase = PHASE_FINISHING;
    }
    UpdateProgress();
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothJob::GetExpectedFileCount( void ) const
{GUCEF_TRACE;

    const CPhotoboothSettings& settings = m_shot->settings;
    UInt32 count = ( settings.png ? 1 : 0 ) + ( settings.separateMask ? 1 : 0 ) + ( settings.sidecar ? 1 : 0 );
    if ( settings.mipsEnabled )
    {
        count += ( settings.mipGupImg ? 1 : 0 ) + ( settings.mipDds ? 1 : 0 ) + ( settings.mipKtx2 ? 1 : 0 );
        if ( settings.mipPngPerLevel )
        {
            // a file per level below level 0, and the index
            UInt32 side = settings.width > settings.height ? settings.width : settings.height;
            for ( ; side > 1; side /= 2 )
                ++count;
            count += settings.png ? 1 : 2;
        }
    }
    return count < 1 ? 1 : count;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::UpdateProgress( void )
{GUCEF_TRACE;

    const UInt32 tiles = m_shot->plan.GetTileCount();
    if ( 0 == tiles )
        return;
    Float32 progress = 0.4f * (Float32) m_nextTile / (Float32) tiles + 0.3f * (Float32) m_control->GetTilesProcessed() / (Float32) tiles;
    if ( PHASE_FINISHING == m_phase )
    {
        Float32 written = (Float32) m_control->GetFilesWritten() / (Float32) GetExpectedFileCount();
        if ( written > 1.0f )
            written = 1.0f;
        progress = 0.7f + 0.29f * written;
    }
    if ( progress > m_progress )
    {
        m_progress = progress;
        if ( GUCEF_NULL != m_activity && 0 != m_activityId )
            m_activity->SetProgress( m_activityId, m_progress );
        if ( GUCEF_NULL != m_registry && 0 != m_jobNumber )
            m_registry->SetProgress( m_jobNumber, (UInt32) ( m_progress * 100.0f ), 100 );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::Abandon( void )
{GUCEF_TRACE;

    m_capture.EndRendering();
    for ( size_t i=0; i<m_tiles.size(); ++i )
    {
        m_tiles[ i ].RequestCancellation();
        m_ended.push_back( m_tiles[ i ] );
    }
    m_tiles.clear();
    if ( PHASE_FINISHING == m_phase && m_finish.HasAFuture() && !m_finish.IsReady() )
        m_ended.push_back( m_finish );
    m_finish = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::Fail( const CORE::CString& problem )
{GUCEF_TRACE;

    // the tasks that still run find the photo cancelled and write nothing
    m_control->RequestCancel();
    const CORE::CString reason = problem;
    Abandon();
    m_lastResult.Clear();
    m_lastResult.problem = reason;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothJob: " << reason );
    Conclude( ASSETSTORE::ASSETJOB_STATE_FAILED );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::Cancel( void )
{GUCEF_TRACE;

    if ( !IsBusy() || !m_control->RequestCancel() )
        return false;
    Abandon();
    m_lastResult.Clear();
    m_lastResult.problem = "Cancelled: no file was written";
    m_lastCancelled = true;
    Conclude( ASSETSTORE::ASSETJOB_STATE_CANCELLED );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::Conclude( ASSETSTORE::TAssetJobState state )
{GUCEF_TRACE;

    m_capture.EndRendering();
    m_phase = PHASE_IDLE;
    m_lastResult.picture.Unlink();
    m_lastResult.coverage.Unlink();
    m_shot.Unlink();
    if ( GUCEF_NULL != m_registry && 0 != m_jobNumber )
        m_registry->End( m_jobNumber, state, ASSETSTORE::ASSETJOB_STATE_DONE == state ? CORE::CString( "Wrote " + m_lastResult.mainFile ) : m_lastResult.problem );
    m_jobNumber = 0;
    const UInt32 activityId = m_activityId;
    m_activityId = 0;
    if ( GUCEF_NULL != m_activity && 0 != activityId )
        m_activity->End( activityId );
    NotifyObservers( PhotoTakenEvent );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::IsBusy( void ) const
{GUCEF_TRACE;

    return PHASE_IDLE != m_phase;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::SetThumbnailSize( UInt32 longestSide )
{GUCEF_TRACE;

    m_thumbnailSize = longestSide;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothJob::GetThumbnailSize( void ) const
{GUCEF_TRACE;

    return m_thumbnailSize;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::IsRendering( void ) const
{GUCEF_TRACE;

    return PHASE_RENDERING == m_phase;
}

/*-------------------------------------------------------------------------*/

CPhotoboothJob::EPhase
CPhotoboothJob::GetPhase( void ) const
{GUCEF_TRACE;

    return m_phase;
}

/*-------------------------------------------------------------------------*/

Float32
CPhotoboothJob::GetProgress( void ) const
{GUCEF_TRACE;

    return m_progress;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothJob::GetCurrentActivity( void ) const
{GUCEF_TRACE;

    return m_activityId;
}

/*-------------------------------------------------------------------------*/

const CPhotoboothResult&
CPhotoboothJob::GetLastResult( void ) const
{GUCEF_TRACE;

    return m_lastResult;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::WasLastCancelled( void ) const
{GUCEF_TRACE;

    return m_lastCancelled;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothJob::Run( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( IsBusy() )
    {
        result.problem = "A photo is being taken already";
        return false;
    }
    CORE::CString problem;
    if ( !CheckRequest( settings, m_stitchBudgetMiB, problem ) || !CheckOutputFolder( settings, problem ) )
    {
        result.problem = problem;
        return false;
    }
    GUI::CActivityScope scope( m_activity, "Taking picture", 0, false, false );
    if ( !m_capture.Run( settings, result ) )
        return false;
    CPhotoOutputWriter writer;
    if ( !writer.Open( settings.outputFolder, problem ) )
    {
        result.success = false;
        result.problem = problem;
        return false;
    }
    return writer.Write( settings, modelPath, result );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::OnCancelRequested( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableUInt32* id = static_cast< const CORE::TCloneableUInt32* >( eventData );
    if ( GUCEF_NULL != id && 0 != m_activityId && id->GetData() == m_activityId )
        Cancel();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothJob::OnNotify( CORE::CNotifier* notifier    ,
                          const CORE::CEvent& eventId  ,
                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != notifier && notifier == m_activity )
    {
        m_activity = GUCEF_NULL;
        m_activityId = 0;
        return;
    }
    CORE::CObservingNotifier::OnNotify( notifier, eventId, eventData );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
