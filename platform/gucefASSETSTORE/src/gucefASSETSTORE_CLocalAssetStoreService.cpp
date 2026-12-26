/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIGSETTINGS_H
#include "gucefASSETSTORE_CAssetStoreServiceConfigSettings.h"
#define GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIGSETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIGSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTHUMBNAILFILES_H
#include "gucefASSETSTORE_CAssetThumbnailFiles.h"
#define GUCEF_ASSETSTORE_CASSETTHUMBNAILFILES_H
#endif /* GUCEF_ASSETSTORE_CASSETTHUMBNAILFILES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H
#include "gucefASSETSTORE_CAssetStoreRegistry.h"
#define GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREDOWNLOADJOBEVENTDATA_H
#include "gucefASSETSTORE_CAssetStoreDownloadJobEventData.h"
#define GUCEF_ASSETSTORE_CASSETSTOREDOWNLOADJOBEVENTDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREDOWNLOADJOBEVENTDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTEVENTDATA_H
#include "gucefASSETSTORE_CAssetIngestEventData.h"
#define GUCEF_ASSETSTORE_CASSETINGESTEVENTDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTEVENTDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#include "gucefASSETSTORE_CAssetIngestPipeline.h"
#define GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#include "gucefASSETSTORE_CAssetIngestJob.h"
#define GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONVERSIONEVENTDATA_H
#include "gucefASSETSTORE_CAssetConversionEventData.h"
#define GUCEF_ASSETSTORE_CASSETCONVERSIONEVENTDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETCONVERSIONEVENTDATA_H ? */

#ifndef GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#include "gucefAUTH_CWebSessionSignIn.h"
#define GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#endif /* GUCEF_AUTH_CWEBSESSIONSIGNIN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONTASKCONSUMER_H
#include "gucefASSETSTORE_CLocalAssetStoreServiceOperationTaskConsumer.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONTASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONTASKCONSUMER_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONDATA_H
#include "gucefASSETSTORE_CLocalAssetStoreServiceOperationData.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONDATA_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICEOPERATIONDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLIBRARYSYNCJOB_H
#include "gucefASSETSTORE_CAssetLibrarySyncJob.h"
#define GUCEF_ASSETSTORE_CASSETLIBRARYSYNCJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETLIBRARYSYNCJOB_H ? */

#ifndef GUCEF_CORE_CCRONSCHEDULE_H
#include "gucefCORE_CCronSchedule.h"
#define GUCEF_CORE_CCRONSCHEDULE_H
#endif /* GUCEF_CORE_CCRONSCHEDULE_H ? */

#ifndef GUCEF_CORE_CSCHEDULE_H
#include "gucefCORE_CSchedule.h"
#define GUCEF_CORE_CSCHEDULE_H
#endif /* GUCEF_CORE_CSCHEDULE_H ? */

#ifndef GUCEF_CORE_CJOBTRIGGER_H
#include "gucefCORE_CJobTrigger.h"
#define GUCEF_CORE_CJOBTRIGGER_H
#endif /* GUCEF_CORE_CJOBTRIGGER_H ? */

#ifndef GUCEF_CORE_CJOBDEFINITION_H
#include "gucefCORE_CJobDefinition.h"
#define GUCEF_CORE_CJOBDEFINITION_H
#endif /* GUCEF_CORE_CJOBDEFINITION_H ? */

#ifndef GUCEF_CORE_CJOBSCHEDULERSETTINGS_H
#include "gucefCORE_CJobSchedulerSettings.h"
#define GUCEF_CORE_CJOBSCHEDULERSETTINGS_H
#endif /* GUCEF_CORE_CJOBSCHEDULERSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#include "gucefASSETSTORE_CAssetSubArchiveLease.h"
#define GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#endif /* GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#include "gucefASSETSTORE_CAssetClipRecords.h"
#define GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKREPROCESSJOB_H
#include "gucefASSETSTORE_CAssetPackReprocessJob.h"
#define GUCEF_ASSETSTORE_CASSETPACKREPROCESSJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKREPROCESSJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLOCKRETRY_H
#include "gucefASSETSTORE_CAssetLockRetry.h"
#define GUCEF_ASSETSTORE_CASSETLOCKRETRY_H
#endif /* GUCEF_ASSETSTORE_CASSETLOCKRETRY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#include "gucefASSETSTORE_CAssetRevisionPlan.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONJOB_H
#include "gucefASSETSTORE_CAssetRevisionJob.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#include "gucefASSETSTORE_CAssetRevisionStore.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#include "gucefASSETSTORE_CIAssetMetadataNormalizer.h"
#define GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#endif /* GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETKEYWORDNORMALIZER_H
#include "gucefASSETSTORE_CAssetKeywordNormalizer.h"
#define GUCEF_ASSETSTORE_CASSETKEYWORDNORMALIZER_H
#endif /* GUCEF_ASSETSTORE_CASSETKEYWORDNORMALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#include "gucefASSETSTORE_CAssetCatalogueCuration.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKDATA_H
#include "gucefASSETSTORE_CAssetLibrarySyncScheduleTaskData.h"
#define GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKCONSUMER_H
#include "gucefASSETSTORE_CAssetLibrarySyncScheduleTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETLIBRARYSYNCSCHEDULETASKCONSUMER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#include "gucefASSETSTORE_CAssetStorageScan.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H
#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskData.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H
#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H
#include "gucefASSETSTORE_CAssetServiceNotice.h"
#define GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICENOTICE_H ? */

#ifndef GUCEF_AUTH_CKEYRINGSESSION_H
#include "gucefAUTH_CKeyringSession.h"
#define GUCEF_AUTH_CKEYRINGSESSION_H
#endif /* GUCEF_AUTH_CKEYRINGSESSION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESIGNINCONTEXT_H
#include "gucefASSETSTORE_CAssetStoreSignInContext.h"
#define GUCEF_ASSETSTORE_CASSETSTORESIGNINCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESIGNINCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CLocalAssetStoreService::IngestJobPrefix = "ingest:";
const CORE::CString CLocalAssetStoreService::ConversionJobPrefix = "convert:";
const CORE::CString CLocalAssetStoreService::PipelineJobPrefix = "pipeline:";
const CORE::CString CLocalAssetStoreService::ScanScheduleJobId = "scan-storage";
const CORE::CString CLocalAssetStoreService::ScanAtStartJobId = "scan-storage-at-start";

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Brings a call of another thread to the thread of the pulse generator of the service: Wake() mails an event there, where
 *  the service takes the calls that wait. The sign in flows of gucefAUTH run on that thread.
 */
class CSignInWakeup : public CORE::CTSGNotifier
{
    public:

    static const CORE::CEvent WakeEvent;

    explicit CSignInWakeup( CORE::PulseGeneratorPtr pulseGenerator )
        : CORE::CTSGNotifier( pulseGenerator )
    {GUCEF_TRACE;

        WakeEvent.Initialize();
    }

    virtual ~CSignInWakeup() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        SignalUpcomingDestruction();
    }

    void Wake( void )
    {GUCEF_TRACE;

        NotifyObserversFromThread( WakeEvent );
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CSignInWakeup";
        return classTypeName;
    }
};

const CORE::CEvent CSignInWakeup::WakeEvent = "GUCEF::ASSETSTORE::CSignInWakeup::WakeEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The open services by the key of their schedule, for the runs of the job scheduler */
typedef GUCEF::map< CORE::CString, CLocalAssetStoreService* > TScheduleRegistry;

TScheduleRegistry&
ScheduleRegistry( void )
{
    static TScheduleRegistry registry;
    return registry;
}

MT::CMutex&
ScheduleRegistryLock( void )
{
    static MT::CMutex lock;
    return lock;
}

UInt32 g_scheduleKeyCounter = 0;

const UInt32 IngestStepCount = 8;
const UInt32 MaxSuggestions = 64;
const UInt32 MaxStatPaths = 256;

/** The name of the mount of the state folder of the service in the VFS */
const char* const StateMountNameText = "AssetStoreServiceState";

CORE::CString
StateMountName( void )
{
    return StateMountNameText;
}

/** The name of the mount of the thumbnails folder of the service in the VFS */
const char* const ThumbnailsMountNameText = "AssetStoreServiceThumbnails";

CORE::CString
ThumbnailsMountName( void )
{
    return ThumbnailsMountNameText;
}

CORE::CString
JoinVfsPath( const CORE::CString& left, const CORE::CString& right )
{
    if ( left.IsNULLOrEmpty() )
        return right;
    if ( right.IsNULLOrEmpty() )
        return left;
    const bool leftSlash = '/' == left[ left.Length() - 1 ];
    const bool rightSlash = '/' == right[ 0 ];
    if ( leftSlash && rightSlash )
        return left + right.CutChars( 1, true );
    if ( leftSlash || rightSlash )
        return left + right;
    return left + "/" + right;
}

TAssetJobState
StateOfDownload( TAssetDownloadJobState state )
{
    switch ( state )
    {
        case ASSETDOWNLOAD_STATE_QUEUED:    return ASSETJOB_STATE_QUEUED;
        case ASSETDOWNLOAD_STATE_PLANNING:  return ASSETJOB_STATE_QUEUED;
        case ASSETDOWNLOAD_STATE_RUNNING:   return ASSETJOB_STATE_RUNNING;
        case ASSETDOWNLOAD_STATE_PAUSED:    return ASSETJOB_STATE_PAUSED;
        case ASSETDOWNLOAD_STATE_VERIFYING: return ASSETJOB_STATE_FINISHING;
        case ASSETDOWNLOAD_STATE_DONE:      return ASSETJOB_STATE_DONE;
        case ASSETDOWNLOAD_STATE_FAILED:    return ASSETJOB_STATE_FAILED;
        default:                            return ASSETJOB_STATE_CANCELLED;
    }
}

/** Takes what the converter reports of a job of the pipeline to the service, and tells it of a cancellation */
class CPipelineJobObserver : public CIAssetConversionObserver
{
    public:

    typedef void ( CLocalAssetStoreService::*TProgressMethod )( const CORE::CString&, UInt32, UInt32, const CORE::CString& );

    CPipelineJobObserver( const CORE::CFutureResultSource& source, CLocalAssetStoreService* service, TProgressMethod progress, const CORE::CString& key )
        : CIAssetConversionObserver()
        , m_source( source )
        , m_service( service )
        , m_progress( progress )
        , m_key( key )
    {
    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_source.IsCancellationRequested();
    }

    virtual void OnConversionProgress( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        ( m_service->*m_progress )( m_key, done, total, assetPath );
    }

    private:

    CORE::CFutureResultSource m_source;
    CLocalAssetStoreService* m_service;
    TProgressMethod m_progress;
    CORE::CString m_key;
};

/** What ends the pause before a pipeline job runs again: the cancel of the job, and Close() of the service */
class CPipelineRetryCancel : public CIAssetConversionObserver
{
    public:

    CPipelineRetryCancel( const CORE::CFutureResultSource& source, MT::CMutex& serviceLock, const bool& closing )
        : CIAssetConversionObserver()
        , m_source( source )
        , m_serviceLock( serviceLock )
        , m_closing( closing )
    {
    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( m_source.IsCancellationRequested() )
            return true;
        try
        {
            MT::CScopeMutex lock( m_serviceLock, 100 );
            return m_closing;
        }
        catch ( const timeout_exception& )
        {
            return false;       // the lock of the service is the busy one
        }
    }

    virtual void OnConversionProgress( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
    }

    private:

    CORE::CFutureResultSource m_source;
    MT::CMutex& m_serviceLock;
    const bool& m_closing;
};

/**
 *  Whether a pipeline job that a busy lock ended may run again from its start; 'reason' says why not. A reprocessing job
 *  retries its writes by itself (CAssetPackReprocessJob)
 */
bool
IsPipelineJobRerunSafe( const CAssetPipelineRequest& request, CORE::CString& reason )
{
    const CORE::CString& operation = request.operation;
    if ( CAssetPipelineOperations::ScanStorage == operation || CAssetPipelineOperations::IndexPack == operation || CAssetPipelineOperations::HarvestClips == operation ||
         CAssetPipelineOperations::Reclassify == operation || CAssetPipelineOperations::ConvertPack == operation || CAssetPipelineOperations::CookPack == operation ||
         CAssetPipelineOperations::ValidatePack == operation || CAssetPackProjectOperations::IsJob( operation ) )
        return true;        // a build of a pack project replaces its output at the end only, and keeps the steps it did in its cache
    if ( CAssetPipelineOperations::ConvertFile == operation )
    {
        if ( !request.arguments.GetAttributeValueOrChildValueByName( "jobKey" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
            return true;
        reason = "without the argument jobKey every run of convert_file makes another scratch pack";
        return false;
    }
    if ( CAssetPipelineOperations::IsReprocess( operation ) )
        reason = "a reprocessing is not repeated as a whole, a step it committed would be applied twice (the kept previous generation lost, a rollback undone, an original downloaded again)";
    else
        reason = "it is not known that the operation " + operation + " may run again";
    return false;
}

/** Brings what a storage scan of a job tells and asks to the service */
class CStorageScanJobObserver : public CIAssetStorageScanObserver
{
    public:

    CStorageScanJobObserver( CLocalAssetStoreService& service, const CORE::CString& key )
        : CIAssetStorageScanObserver()
        , m_service( service )
        , m_key( key )
    {
    }

    virtual void OnScanProgress( UInt32 done, UInt32 total, const CORE::CString& packFolder ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_service.NoteScanProgress( m_key, done, total, packFolder );
    }

    virtual EPackHold TryHoldPack( const CORE::CString& packId ) GUCEF_VIRTUAL_OVERRIDE
    {
        return m_service.TryHoldPackForScan( packId );
    }

    virtual void ReleasePack( const CORE::CString& packId ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_service.ReleasePackFromScan( packId );
    }

    virtual void OnPackChanged( const CORE::CString& packId, bool added ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_service.NoteScannedPack( packId, added );
    }

    private:

    CLocalAssetStoreService& m_service;
    CORE::CString m_key;
};

/** The scope of a pipeline job in words: the pack and, when the run is limited, how many assets filters it has */
CORE::CString
DescribePipelineScope( const CAssetPipelineRequest& request )
{GUCEF_TRACE;

    if ( CAssetPackProjectOperations::IsKnown( request.operation ) )
        return request.arguments.GetAttributeValueOrChildValueByName( "project" ).AsString( CORE::CString::Empty, true );
    CORE::CString scope = request.packId.IsNULLOrEmpty() ? request.sourcePath : request.packId;
    if ( request.assets.size() == 1 )
        scope += ": " + request.assets[ 0 ];
    else
    if ( request.assets.size() > 1 )
        scope += ": " + CORE::ToString( (UInt32) request.assets.size() ) + " asset filters";
    return scope;
}

/** What the job does within the kind pipeline: the redo flags of the request make an index run of a conversion run */
CORE::CString
DescribePipelineSubKind( const CAssetPipelineRequest& request )
{GUCEF_TRACE;

    const bool indexOnly = request.arguments.GetAttributeValueOrChildValueByName( "indexOnly" ).AsBool( false, true );
    if ( indexOnly )
    {
        if ( request.arguments.GetAttributeValueOrChildValueByName( "reanalyse" ).AsBool( false, true ) ||
             request.arguments.GetAttributeValueOrChildValueByName( "analyse" ).AsBool( false, true ) )
            return "analyse";
        if ( request.arguments.GetAttributeValueOrChildValueByName( "rethumbnail" ).AsBool( false, true ) )
            return "thumbnail";
        return "index";
    }
    if ( CAssetPipelineOperations::IsReprocess( request.operation ) )
        return request.operation;
    if ( CAssetPipelineOperations::ScanStorage == request.operation )
        return "scan";
    if ( CAssetPipelineOperations::CookPack == request.operation )
        return "cook";
    if ( CAssetPipelineOperations::ValidatePack == request.operation )
        return "validate";
    if ( CAssetPackProjectOperations::Build == request.operation )
        return "pack-build";
    if ( CAssetPackProjectOperations::Verify == request.operation )
        return "pack-verify";
    if ( CAssetPackProjectOperations::Publish == request.operation || CAssetPackProjectOperations::Receive == request.operation )
        return "pack-publish";
    return "convert";
}

/** The outcome of a run in words, from the counts of its result */
CORE::CString
DescribePipelineResult( const CAssetServiceDocument& result, TAssetStoreStatus status )
{GUCEF_TRACE;

    const CORE::CString summary = result.document.GetAttributeValueOrChildValueByName( "summary" ).AsString();
    if ( !summary.IsNULLOrEmpty() )
        return summary;
    const CORE::CDataNode* counts = result.document.FindChild( "counts" );
    CORE::CString text;
    const CORE::CDataNode* outputs = result.document.FindChild( "outputs" );
    if ( GUCEF_NULL == counts && GUCEF_NULL != outputs && ASSETSTORE_STATUS_OK == status )
        return CORE::ToString( outputs->GetNrOfChildNodes() ) + " pack(s)";
    if ( GUCEF_NULL != counts )
    {
        static const char* const names[] = { "converted", "cached", "approximated", "failed", "refused", "skipped" };
        for ( UInt32 i=0; i<6; ++i )
        {
            const UInt32 count = counts->GetAttributeValueOrChildValueByName( names[ i ] ).AsUInt32( 0, true );
            if ( count > 0 )
                text += ( text.IsNULLOrEmpty() ? "" : ", " ) + CORE::ToString( count ) + " " + names[ i ];
        }
    }
    if ( text.IsNULLOrEmpty() )
        text = ASSETSTORE_STATUS_OK == status ? CORE::CString( "done" ) : result.message;
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLocalAssetStoreService::SIngest::SIngest( void )
    : ingestId()
    , packId()
    , name()
    , step()
    , message()
    , downloadJobId()
    , stepIndex( 0 )
    , state( ASSETJOB_STATE_RUNNING )
    , status( ASSETSTORE_STATUS_OK )
    , createdAtMs( 0 )
    , updatedAtMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SConversion::SConversion( void )
    : key()
    , jobId()
    , packId()
    , name()
    , message()
    , done( 0 )
    , total( 0 )
    , state( ASSETJOB_STATE_QUEUED )
    , status( ASSETSTORE_STATUS_OK )
    , future( CORE::TASKSTATUS_QUEUEING_FAILED )
    , createdAtMs( 0 )
    , updatedAtMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SPipelineJob::SPipelineJob( void )
    : key()
    , request()
    , name()
    , message()
    , done( 0 )
    , total( 0 )
    , state( ASSETJOB_STATE_QUEUED )
    , status( ASSETSTORE_STATUS_OK )
    , resultText()
    , failedCount( 0 )
    , result()
    , source( CORE::TASKSTATUS_QUEUED )
    , createdAtMs( 0 )
    , updatedAtMs( 0 )
    , dispatched( true )
    , slot( 0 )
    , threads( 0 )
    , memoryMB( 0 )
    , locationId()
    , packId()
    , waitText()
    , interrupted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SSignInCommand::SSignInCommand( void )
    : kind( KIND_BEGIN )
    , storeId()
    , promptId()
    , answer()
    , status( ASSETSTORE_STATUS_OK )
    , message()
    , id()
    , done( 0 )
    , abandoned( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SSignInRun::SSignInRun( void )
    : provider()
    , storeId()
    , promptIds()
    , expiresMs( 0 )
    , wrongAnswers( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SStoreSignInInfo::SStoreSignInInfo( void )
    : state( ASSETSTORE_SIGNINSTATE_SIGNED_OUT )
    , message()
    , problem()
    , wasSignedIn( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::CLocalAssetStoreService( const CAssetStoreServiceConfig& config )
    : CIAssetStoreService( config.pulseGenerator )
    , m_config( config )
    , m_storePtr()
    , m_store( GUCEF_NULL )
    , m_manager( GUCEF_NULL )
    , m_imageCache( GUCEF_NULL )
    , m_open( false )
    , m_catalogueOpen( false )
    , m_statusMessage()
    , m_ingests()
    , m_conversions()
    , m_pipelineJobs()
    , m_syncJobs()
    , m_syncProfiles()
    , m_syncCheckpoints()
    , m_syncLedgers()
    , m_scheduleKey()
    , m_syncScheduler()
    , m_syncSchedules()
    , m_scanScheduler()
    , m_scanSchedule()
    , m_scanHeldPacks()
    , m_scanScheduleLock()
    , m_syncNoticesRaised()
    , m_pendingConversions( CORE::TASKSTATUS_QUEUEING_FAILED )
    , m_rates()
    , m_addJobs()
    , m_stateKept( false )
    , m_thumbnailsMounted( false )
    , m_runtimePolicies()
    , m_ingestResumes()
    , m_conversionCounter( 0 )
    , m_pipelineCounter( 0 )
    , m_reprocessGuard()
    , m_reprocessCheckpoints()
    , m_closing( false )
    , m_endedSessions()
    , m_watchedProviders()
    , m_journal()
    , m_journalHead( 0 )
    , m_revision( 0 )
    , m_commands()
    , m_commandOrder()
    , m_ownerThread( MT::GetCurrentThreadID() )
    , m_pendingCalls( 0 )
    , m_signInRuns()
    , m_signInInfos()
    , m_prompts()
    , m_signInQueue()
    , m_configuredProviders()
    , m_promptCounter( 0 )
    , m_signInWakeup( GUCEF_NULL )
    , m_signInTimer( GUCEF_NULL )
    , m_lock()
    , m_restrictionLock()
    , m_pathRestrictions()
    , m_revisionKept( 0 )
    , m_listingFolders()
    , m_listingRevision( 0 )
    , m_listingKept( false )
    , m_projectListing()
    , m_packFilesLock()
    , m_packFilesBuildLock()
    , m_packFiles()
    , m_packFilesCount( 0 )
    , m_settingsRegistry()
    , m_siteSettingValues()
    , m_settingOverrides()
    , m_settingsRevision( 0 )
    , m_settingsCommands()
    , m_settingsCommandOrder()
    , m_settingsLock()
{GUCEF_TRACE;

    m_reprocessGuard.Configure( config.reprocess );
    CAssetStoreGlobal::Instance();
    m_config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;

    // the run-time settings: what can be changed, and the values of the site settings that a reset goes back to
    CORE::CString problem;
    if ( !CAssetStoreServiceConfigSettings::RegisterDescriptors( m_settingsRegistry, problem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: the settings cannot be registered: " << problem );
    CAssetStoreServiceConfigSettings::ReadValues( m_settingsRegistry, m_config, m_siteSettingValues );
}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::~CLocalAssetStoreService()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
    Close();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalAssetStoreService::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CLocalAssetStoreService";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetType( void ) const
{GUCEF_TRACE;

    return CAssetStoreServiceConfig::LocalImplementationId;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsInProcess( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetStoreServiceConfig& CLocalAssetStoreService::GetConfig( void ) const { return m_config; }
CPrimaryAssetStore* CLocalAssetStoreService::GetPrimaryStore( void ) const { return m_store; }
CAssetStoreDownloadManager* CLocalAssetStoreService::GetDownloadManager( void ) const { return m_manager; }
CAssetStoreImageCache* CLocalAssetStoreService::GetImageCache( void ) const { return m_imageCache; }

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::SetConverterHook( CIAssetConverterHook* converterHook )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_config.converterHook = converterHook;
    if ( GUCEF_NULL != m_store )
        m_store->SetConverterHook( converterHook );
}

/*-------------------------------------------------------------------------*/

CIAssetConverterHook*
CLocalAssetStoreService::GetConverterHook( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_config.converterHook;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::SetRenderHook( CIAssetRenderHook* renderHook )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_config.renderHook = renderHook;
}

/*-------------------------------------------------------------------------*/

CIAssetRenderHook*
CLocalAssetStoreService::GetRenderHook( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_config.renderHook;
}

/*-------------------------------------------------------------------------*/

UInt64
CLocalAssetStoreService::GetCatalogueRevision( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalAssetStoreService::GetPendingCallCount( void ) const
{GUCEF_TRACE;

    return m_pendingCalls.Load();
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Open( void )
{GUCEF_TRACE;

    if ( m_open )
        return m_catalogueOpen ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_UNAVAILABLE;

    m_closing = false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The reprocessing of packs may use " << m_reprocessGuard.GetBudget().DescribeText() );
    ApplyRevisionConfiguration();

    // the state of an earlier run: the policies set through the service apply to the store that is made below
    m_stateKept = MountStateDirectory();
    m_thumbnailsMounted = MountThumbnailsDirectory();
    if ( m_stateKept )
        LoadServiceState();
    // the overrides of the run-time settings apply over the site settings before the parts are made with them
    LoadSettingOverrides();
    CheckZipArchiveType();

    CPrimaryAssetStore* store = GUCEF_NEW CPrimaryAssetStore();
    m_storePtr = TPrimaryAssetStorePtr( store );
    m_store = store;
    m_store->SetSettings( m_config.primaryStore );
    m_store->SetCredentialStore( m_config.credentialStore );
    m_store->SetConverterHook( m_config.converterHook );
    ApplyStorageScanSettings();
    const TAssetStoreStatus status = m_store->Open();
    m_catalogueOpen = ASSETSTORE_STATUS_OK == status;
    if ( !m_catalogueOpen )
    {
        m_statusMessage = "The primary store is not available: " + m_store->GetLastErrorMessage();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: " << m_statusMessage );
    }
    else
        m_statusMessage.Clear();

    m_manager = GUCEF_NEW CAssetStoreDownloadManager();
    m_manager->SetSettings( m_config.downloads );
    if ( m_catalogueOpen )
        m_store->AttachDownloadManager( m_manager );

    TEventCallback jobCallback( this, &CLocalAssetStoreService::OnDownloadJobEvent );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobAddedEvent, jobCallback );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobStateChangedEvent, jobCallback );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobFailedEvent, jobCallback );
    TEventCallback finishedCallback( this, &CLocalAssetStoreService::OnDownloadJobFinished );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobFinishedEvent, finishedCallback );
    TEventCallback progressCallback( this, &CLocalAssetStoreService::OnDownloadJobProgress );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobProgressEvent, progressCallback );
    TEventCallback removedCallback( this, &CLocalAssetStoreService::OnDownloadJobRemoved );
    SubscribeTo( m_manager, CAssetStoreDownloadManager::JobRemovedEvent, removedCallback );

    if ( m_catalogueOpen )
    {
        TEventCallback ingestProgress( this, &CLocalAssetStoreService::OnIngestProgress );
        SubscribeTo( m_store, CPrimaryAssetStore::IngestProgressEvent, ingestProgress );
        TEventCallback ingestFinished( this, &CLocalAssetStoreService::OnIngestFinished );
        SubscribeTo( m_store, CPrimaryAssetStore::IngestFinishedEvent, ingestFinished );
        TEventCallback ingestFailed( this, &CLocalAssetStoreService::OnIngestFailed );
        SubscribeTo( m_store, CPrimaryAssetStore::IngestFailedEvent, ingestFailed );
        TEventCallback conversionProgress( this, &CLocalAssetStoreService::OnConversionProgress );
        SubscribeTo( m_store, CPrimaryAssetStore::ConversionProgressEvent, conversionProgress );
        TEventCallback conversionFinished( this, &CLocalAssetStoreService::OnConversionFinished );
        SubscribeTo( m_store, CPrimaryAssetStore::ConversionFinishedEvent, conversionFinished );
        TEventCallback conversionFailed( this, &CLocalAssetStoreService::OnConversionFailed );
        SubscribeTo( m_store, CPrimaryAssetStore::ConversionFailedEvent, conversionFailed );
        TEventCallback locationCallback( this, &CLocalAssetStoreService::OnLocationStateChanged );
        SubscribeTo( m_store, CPrimaryAssetStore::LocationStateChangedEvent, locationCallback );
        TEventCallback packIndexCallback( this, &CLocalAssetStoreService::OnPackIndexUpdated );
        SubscribeTo( m_store, CPrimaryAssetStore::PackIndexUpdatedEvent, packIndexCallback );
    }

    CAssetStoreRegistry& registry = CAssetStoreGlobal::Instance()->GetRegistry();
    TEventCallback addedCallback( this, &CLocalAssetStoreService::OnProviderAdded );
    SubscribeTo( &registry, CAssetStoreRegistry::ProviderAddedEvent, addedCallback );
    TEventCallback removedProviderCallback( this, &CLocalAssetStoreService::OnProviderRemoved );
    SubscribeTo( &registry, CAssetStoreRegistry::ProviderRemovedEvent, removedProviderCallback );

    m_imageCache = GUCEF_NEW CAssetStoreImageCache( GetPulseGenerator() );
    if ( !m_config.imageCacheFolder.IsNULLOrEmpty() )
        m_imageCache->SetCacheFolder( m_config.imageCacheFolder );
    TEventCallback imageCallback( this, &CLocalAssetStoreService::OnImageReady );
    SubscribeTo( m_imageCache, CAssetStoreImageCache::ImageReadyEvent, imageCallback );

    if ( m_config.loadDownloadQueue )
        m_manager->LoadQueue();
    if ( m_config.startDownloads )
        m_manager->Start();

    // the work that a restart left half done: downloads that finished with no ingest, staged ingests
    if ( m_catalogueOpen )
        ResumePendingWork();

    // the sign in: calls of other threads are brought to the thread of the pulse generator, where the timer follows the sign ins that run
    m_signInWakeup = GUCEF_NEW CSignInWakeup( GetPulseGenerator() );
    TEventCallback wakeCallback( this, &CLocalAssetStoreService::OnSignInWake );
    SubscribeTo( m_signInWakeup, CSignInWakeup::WakeEvent, wakeCallback );
    m_signInTimer = GUCEF_NEW CORE::CTimer( GetPulseGenerator(), 100 );
    TEventCallback timerCallback( this, &CLocalAssetStoreService::OnSignInTimer );
    SubscribeTo( m_signInTimer, CORE::CTimer::TimerUpdateEvent, timerCallback );

    m_open = true;
    WatchProviders();
    {
        // the runs of the schedules find the service by its key while it is open
        MT::CScopeMutex registryLock( ScheduleRegistryLock() );
        m_scheduleKey = "svc" + CORE::ToString( ++g_scheduleKeyCounter );
        ScheduleRegistry()[ m_scheduleKey ] = this;
    }
    UpdateSyncSchedules();
    UpdateScanSchedule( true );
    return m_catalogueOpen ? ASSETSTORE_STATUS_OK : status;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::Close( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    {
        // no run of a schedule reaches the service from here on (one that is in StartScheduledSync() is waited for)
        MT::CScopeMutex registryLock( ScheduleRegistryLock() );
        ScheduleRegistry().erase( m_scheduleKey );
        m_scheduleKey.Clear();
    }
    StopSyncSchedules();
    StopScanSchedule();
    {
        // no reprocessing job starts any more; the ones that run stop and stay in the state file, the next start runs them again
        // from the beginning (their outputs are swapped in at the end only, so a stopped job left nothing half done)
        MT::CScopeMutex lock( m_lock );
        m_closing = true;
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            SPipelineJob& job = m_pipelineJobs[ i ];
            if ( CAssetPipelineOperations::ScanStorage == job.request.operation && !AssetJobStateIsFinal( job.state ) )
                job.source.GetFuture().RequestCancellation();     // the next scan goes over what this one did not
            if ( CAssetPackProjectOperations::IsJob( job.request.operation ) && !AssetJobStateIsFinal( job.state ) )
                job.source.GetFuture().RequestCancellation();     // it may wait for a reprocessing that does not start any more
            if ( CAssetPipelineOperations::IsReprocess( job.request.operation ) && job.dispatched && !AssetJobStateIsFinal( job.state ) )
            {
                job.interrupted = true;
                job.source.GetFuture().RequestCancellation();
            }
        }
    }
    // the calls that run use the parts below
    while ( m_pendingCalls.Load() > 0 )
        MT::ThreadDelay( 2 );
    UnsubscribeAllFromObserver();
    {
        // the library syncs end with the service; their downloads stay in the queue of the manager
        GUCEF::map< CORE::CString, CAssetLibrarySyncJob* > syncJobs;
        {
            MT::CScopeMutex lock( m_lock );
            syncJobs = m_syncJobs;
            m_syncJobs.clear();
        }
        for ( GUCEF::map< CORE::CString, CAssetLibrarySyncJob* >::iterator j = syncJobs.begin(); j != syncJobs.end(); ++j )
            GUCEF_DELETE (*j).second;
    }
    {
        // the sign ins that run end with the service, a call that waits for the thread of the pulse generator is answered
        TSignInCommandVector waiting;
        TSignInRunMap runs;
        {
            MT::CScopeMutex lock( m_lock );
            waiting = m_signInQueue;
            m_signInQueue.clear();
            runs = m_signInRuns;
            m_signInRuns.clear();
            m_prompts.clear();
            m_configuredProviders.clear();
        }
        for ( size_t i=0; i<waiting.size(); ++i )
        {
            waiting[ i ]->status = ASSETSTORE_STATUS_UNAVAILABLE;
            waiting[ i ]->message = "The asset store service closed";
            waiting[ i ]->done.Store( 1 );
        }
        for ( TSignInRunMap::iterator r = runs.begin(); r != runs.end(); ++r )
        {
            CIAssetStoreInteractiveSignIn* signIn = (*r).second.provider->GetInteractiveSignIn();
            if ( GUCEF_NULL != signIn )
                signIn->Cancel();
        }
    }
    GUCEF_DELETE m_signInTimer;
    m_signInTimer = GUCEF_NULL;
    GUCEF_DELETE m_signInWakeup;
    m_signInWakeup = GUCEF_NULL;
    {
        // the conversions that run end with the store
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_conversions.size(); ++i )
            if ( m_conversions[ i ].future.HasAFuture() && !m_conversions[ i ].future.IsReady() )
                m_conversions[ i ].future.RequestCancellation();
        m_open = false;
    }
    GUCEF_DELETE m_imageCache;
    m_imageCache = GUCEF_NULL;
    if ( GUCEF_NULL != m_store )
        m_store->AttachDownloadManager( GUCEF_NULL );
    if ( GUCEF_NULL != m_manager )
        m_manager->Stop();
    GUCEF_DELETE m_manager;
    m_manager = GUCEF_NULL;
    if ( GUCEF_NULL != m_store )
        m_store->Close();
    m_storePtr.Unlink();
    m_store = GUCEF_NULL;
    m_catalogueOpen = false;
    UnmountStateDirectory();
    UnmountThumbnailsDirectory();

    MT::CScopeMutex lock( m_lock );
    m_watchedProviders.clear();
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsCatalogueAvailable( void ) const
{GUCEF_TRACE;

    return m_open && m_catalogueOpen && GUCEF_NULL != m_store && m_store->IsOpen();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetStatusMessage( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_open )
        return "The asset store service is not open";
    return m_statusMessage;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::NeedCatalogue( CORE::CString& message ) const
{GUCEF_TRACE;

    if ( IsCatalogueAvailable() )
        return ASSETSTORE_STATUS_OK;
    message = m_statusMessage.IsNULLOrEmpty() ? CORE::CString( "The primary store is not open" ) : m_statusMessage;
    return ASSETSTORE_STATUS_UNAVAILABLE;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Refuse( TAssetStoreStatus status, const CORE::CString& message, CAssetServiceResult& result ) const
{GUCEF_TRACE;

    result.status = status;
    result.message = message;
    return status;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsOnNotificationThread( void ) const
{GUCEF_TRACE;

    const TThreadId current = MT::GetCurrentThreadID();
    CORE::PulseGeneratorPtr pulseGenerator = GetPulseGenerator();
    const TThreadId driver = pulseGenerator.IsNULL() ? 0 : pulseGenerator->GetPulseDriverThreadId();
    if ( 0 != driver )
        return driver == current;
    // nothing drives the pulses (an application or a test that pulses by hand): the thread that made the service owns it
    return m_ownerThread == current;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::Raise( const CORE::CEvent& eventId, const CORE::CICloneable& eventData )
{GUCEF_TRACE;

    // a call on the thread of the events tells its observers at once, as the parts of the store do; other threads mail
    // (the mail takes a copy of its own)
    CORE::CICloneable* copy = eventData.Clone();
    if ( IsOnNotificationThread() )
        NotifyObservers( eventId, copy );
    else
        NotifyObserversFromThread( eventId, copy );
    GUCEF_DELETE copy;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::RecordChange( TAssetCatalogueChangeKind kind, const CORE::CString& id )
{GUCEF_TRACE;

    CAssetCatalogueChange change;
    {
        MT::CScopeMutex lock( m_lock );
        change.revision = ++m_revision;
        m_revisionKept.Store( m_revision );
        change.kind = kind;
        if ( !id.IsNULLOrEmpty() )
            change.ids.push_back( id );
        change.timeUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        if ( m_journal.size() < JournalCapacity )
            m_journal.push_back( change );
        else
        {
            m_journal[ m_journalHead ] = change;
            m_journalHead = ( m_journalHead + 1 ) % JournalCapacity;
        }
    }
    Raise( CatalogueChangedEvent, change );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::ReplayCommand( const CORE::CString& commandId, const CORE::CString& operation, CAssetServiceResult& result )
{GUCEF_TRACE;

    if ( commandId.IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    TCommandMap::const_iterator i = m_commands.find( commandId );
    if ( i == m_commands.end() )
        return false;
    if ( (*i).second.operation != operation )
    {
        result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = "The command id " + commandId + " was used for " + (*i).second.operation + " already";
        return true;
    }
    result = (*i).second.outcome;
    result.replayed = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::RememberCommand( const CORE::CString& commandId, const CORE::CString& operation, const CAssetServiceResult& result )
{GUCEF_TRACE;

    if ( commandId.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    if ( m_commands.find( commandId ) == m_commands.end() )
    {
        m_commandOrder.push_back( commandId );
        if ( m_commandOrder.size() > CommandCapacity )
        {
            m_commands.erase( m_commandOrder.front() );
            m_commandOrder.erase( m_commandOrder.begin() );
        }
    }
    SCommand& command = m_commands[ commandId ];
    command.operation = operation;
    command.outcome = result;
    command.outcome.replayed = false;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CLocalAssetStoreService::ExecuteAsync( const CAssetServiceCall& call )
{GUCEF_TRACE;

    // the operations of the store that have asynchronous forms of their own: a cancellation of the future reaches them
    if ( IsCatalogueAvailable() && call.commandId.IsNULLOrEmpty() )
    {
        if ( CAssetServiceOperations::Ingest == call.operation )
        {
            CAssetIngestRequest request;
            call.GetRecord( "request", request );
            return m_store->IngestAsync( request );
        }
        if ( CAssetServiceOperations::ResumeIngest == call.operation )
            return m_store->ResumeIngestAsync( call.GetText( "ingestId" ) );
        if ( CAssetServiceOperations::VerifyLocation == call.operation )
            return m_store->VerifyLocationAsync( call.GetText( "locationId" ) );
    }
    return QueueCall( call, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CLocalAssetStoreService::QueueCall( const CAssetServiceCall& call, const CORE::CString& pipelineJobKey )
{GUCEF_TRACE;

    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_config.threadPoolName );
    if ( threadPool.IsNULL() )
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    CLocalAssetStoreServiceOperationData* data = GUCEF_NEW CLocalAssetStoreServiceOperationData();
    data->service = this;
    data->call = call;
    data->pipelineJobKey = pipelineJobKey;
    CORE::CFutureResultSource source;
    if ( !pipelineJobKey.IsNULLOrEmpty() )
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == pipelineJobKey )
                source = m_pipelineJobs[ i ].source;
    }
    data->source = source;
    ++m_pendingCalls;
    CORE::CFutureResult queued = threadPool->QueueTask( CLocalAssetStoreServiceOperationTaskConsumer::TaskType, data, GUCEF_NULL, true );
    if ( queued.HasNoFuture() )
    {
        --m_pendingCalls;
        GUCEF_DELETE data;
        source.Fail( CORE::TASKSTATUS_QUEUEING_FAILED, "The call could not be queued on the thread pool" );
    }
    return source.GetFuture();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::CallEnded( void )
{GUCEF_TRACE;

    --m_pendingCalls;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CLocalAssetStoreService::AnswerPromptAsync( const CORE::CString& commandId, const CORE::CString& promptId, const AUTH::CSecretString& answer )
{GUCEF_TRACE;

    CAssetServiceResult* result = GUCEF_NEW CAssetServiceResult();
    const TAssetStoreStatus status = AnswerPrompt( commandId, promptId, answer, *result );
    return MakeEndedFuture( status, result, result->message );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CLocalAssetStoreService::UnlockKeyringAsync( const CORE::CString& commandId, const AUTH::CSecretString& code )
{GUCEF_TRACE;

    CAssetServiceResult* result = GUCEF_NEW CAssetServiceResult();
    const TAssetStoreStatus status = UnlockKeyring( commandId, code, *result );
    return MakeEndedFuture( status, result, result->message );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CLocalAssetStoreService::WriteUploadBlockAsync( const CORE::CString& uploadId, const CORE::CString& relativePath, UInt64 offset, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    CAssetServiceResult* result = GUCEF_NEW CAssetServiceResult();
    const TAssetStoreStatus status = WriteUploadBlock( uploadId, relativePath, offset, data, *result );
    return MakeEndedFuture( status, result, result->message );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::GetLocationInfos( TAssetLocationInfoVector& locations ) const
{GUCEF_TRACE;

    locations.clear();
    const CPrimaryAssetStoreSettings settings = GUCEF_NULL != m_store ? m_store->GetSettings() : m_config.primaryStore;
    for ( size_t i=0; i<settings.locations.size(); ++i )
    {
        CAssetLocationInfo info;
        info.location = settings.locations[ i ];
        info.online = IsCatalogueAvailable() && m_store->IsLocationOnline( settings.locations[ i ].locationId );
        info.isDefault = settings.locations[ i ].locationId == settings.defaultLocationId;
        locations.push_back( info );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetServiceInfo( CAssetServiceInfo& result )
{GUCEF_TRACE;

    result.Clear();
    result.implementationId = GetType();
    result.version = "1.2.0";
    result.inProcess = true;
    result.roles.insert( "viewer" );
    result.roles.insert( "curator" );
    result.roles.insert( "renderer" );
    result.roles.insert( "admin" );
    result.maxPageEntries = MaxPageEntries;
    result.catalogueRevision = GetCatalogueRevision();
    result.keyringState = GetKeyringState();
    if ( GUCEF_NULL != m_config.signIn.keyringSession )
        result.capabilities.insert( "keyring" );
    if ( GUCEF_NULL != m_config.signIn.authManager )
        result.capabilities.insert( "signIn" );
    result.capabilities.insert( "settings" );
    GetLocationInfos( result.locations );
    CAssetStoreInfoPage stores;
    ListStores( stores );
    result.stores = stores.entries;
    const CPrimaryAssetStoreSettings settings = GUCEF_NULL != m_store ? m_store->GetSettings() : m_config.primaryStore;
    result.sources = settings.sources;
    CIAssetConverterHook* hook = GetConverterHook();
    if ( GUCEF_NULL != hook )
    {
        result.converterName = hook->GetName();
        result.converterProfile = hook->GetProfileName();
        result.capabilities.insert( "conversion" );
        if ( hook->SupportsPipelineOperation( CAssetPipelineOperations::PackList ) || hook->SupportsPipelineOperation( CAssetPipelineOperations::ConvertPack ) )
            result.capabilities.insert( "pipeline" );
    }
    result.hasRenderer = GUCEF_NULL != GetRenderHook();
    if ( result.hasRenderer )
        result.capabilities.insert( "render" );
    if ( IsCatalogueAvailable() )
    {
        result.capabilities.insert( "catalogue" );
        result.capabilities.insert( "search" );
        result.capabilities.insert( "search.files" );
        result.capabilities.insert( "suggest" );
        result.capabilities.insert( "savedSearches" );
        result.capabilities.insert( "vocabulary" );
        result.capabilities.insert( "curation.mappings" );
        result.capabilities.insert( "curation.synonyms" );
        result.capabilities.insert( "curation.rules" );
        result.capabilities.insert( "curation.metadata" );
        result.capabilities.insert( "curation.classification" );
        result.capabilities.insert( "curation.reclassify" );
        result.capabilities.insert( "curation.tags" );
        result.capabilities.insert( "removePack" );
        result.capabilities.insert( "locations" );
        result.capabilities.insert( "ingest" );
        if ( m_store->GetCatalogue().GetSchemaVersion() >= 4 )
            result.capabilities.insert( "packIndex" );
        if ( m_store->GetSyncStore().IsAvailable() )
            result.capabilities.insert( "librarySync" );
    }
    result.capabilities.insert( "files.read" );
    result.capabilities.insert( "jobs" );
    result.capabilities.insert( "stores" );
    result.capabilities.insert( "listingImages" );
    if ( IsCatalogueAvailable() && m_store->GetCatalogue().GetSchemaVersion() >= CAssetRevisionRecords::SchemaVersion )
        result.capabilities.insert( "revisions" );
    CAssetServiceOperations::GetKnown( result.operations );
    result.hasOperations = true;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetCatalogueChanges( UInt64 sinceRevision, UInt32 maxEntries, CAssetCatalogueChangePage& result )
{GUCEF_TRACE;

    result.Clear();
    const UInt32 count = ClampPageEntries( maxEntries );
    MT::CScopeMutex lock( m_lock );
    result.revision = m_revision;
    const UInt32 size = (UInt32) m_journal.size();
    const UInt64 oldest = size > 0 ? m_journal[ m_journalHead % size ].revision : m_revision + 1;
    if ( sinceRevision + 1 < oldest && sinceRevision < m_revision )
    {
        // the journal no longer holds the changes after the revision
        CAssetCatalogueChange resync;
        resync.revision = m_revision;
        resync.kind = ASSETCHANGE_RESYNC;
        resync.timeUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        result.entries.push_back( resync );
        return ASSETSTORE_STATUS_OK;
    }
    for ( UInt32 i=0; i<size; ++i )
    {
        const CAssetCatalogueChange& change = m_journal[ ( m_journalHead + i ) % size ];
        if ( change.revision <= sinceRevision )
            continue;
        if ( (UInt32) result.entries.size() >= count )
        {
            result.nextPageToken = CORE::UInt64ToString( result.entries.back().revision );
            break;
        }
        result.entries.push_back( change );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Search( const CAssetSearchQuery& query, CAssetSearchResultPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    const UInt64 revision = GetCatalogueRevision();
    const TAssetStoreStatus status = m_store->Search( query, result );
    result.m_revision = revision;
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Suggest( const CORE::CString& prefix, UInt32 maxCount, CAssetServiceStringList& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    result.revision = GetCatalogueRevision();
    return m_store->Suggest( prefix, maxCount > MaxSuggestions ? MaxSuggestions : maxCount, result.values );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetVocabulary( CAssetVocabularyInfo& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    CAssetVocabulary& vocabulary = m_store->GetVocabulary();
    result.revision = GetCatalogueRevision();
    vocabulary.GetTerms( "kind", result.kinds );
    vocabulary.GetTerms( "category", result.categories );
    vocabulary.GetTerms( "theme", result.themes );
    vocabulary.GetTerms( "style", result.styles );
    vocabulary.GetTerms( "licenceClass", result.licenceClasses );
    result.restrictionFlags.push_back( CAssetLicence::NoMachineLearning );
    result.restrictionFlags.push_back( CAssetLicence::AttributionRequired );
    result.restrictionFlags.push_back( CAssetLicence::NoCommercialUse );
    result.restrictionFlags.push_back( CAssetLicence::NoRedistribution );
    result.restrictionFlags.push_back( CAssetLicence::EditorialOnly );
    CORE::CString::StringVector providerIds;
    CAssetStoreGlobal::Instance()->GetRegistry().GetProviderIds( providerIds );
    providerIds.push_back( CPrimaryAssetStoreSettings::DiskSourceId );
    for ( size_t i=0; i<providerIds.size(); ++i )
        result.mappingCountsBySource[ providerIds[ i ] ] = vocabulary.GetMappingCount( providerIds[ i ] );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetPack( const CORE::CString& packId, CAssetPackRecord& result )
{GUCEF_TRACE;

    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( packId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    return m_store->GetPack( packId, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::FindPackOfPath( const CORE::CString& vfsPath, CAssetPackRecord& result )
{GUCEF_TRACE;

    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( vfsPath.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    CORE::CString assetPath;
    return m_store->FindPackOfVfsPath( vfsPath.ReplaceChar( '\\', '/' ), result, assetPath );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetAssets( const CORE::CString& packId, const CORE::CString& pageToken, UInt32 maxEntries, CAssetRecordPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( packId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    result.revision = GetCatalogueRevision();
    TAssetRecordVector assets;
    const TAssetStoreStatus status = m_store->GetAssets( packId, assets );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    FillPage( assets, pageToken, maxEntries, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::AddTagKeywords( const CORE::CString& assetId, CAssetRecord& asset ) const
{GUCEF_TRACE;

    // the tags of the asset as keywords of the field "tag", with the tag as it was given
    CORE::CString::StringSet tags;
    if ( ASSETSTORE_STATUS_OK != CAssetCatalogueCuration( *m_store ).GetAssetTags( assetId, tags ) )
        return;
    for ( CORE::CString::StringSet::const_iterator t=tags.begin(); t!=tags.end(); ++t )
    {
        CAssetKeyword keyword;
        keyword.keyword = CAssetKeywordNormalizer::Fold( (*t) );
        keyword.original = (*t);
        keyword.field = CAssetCatalogueCuration::TagField;
        keyword.weight = CIAssetMetadataNormalizer::TagWeight;
        asset.m_keywords.push_back( keyword );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetAsset( const CORE::CString& assetId, CAssetRecord& result )
{GUCEF_TRACE;

    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( assetId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    CORE::CDataTableQuery query;
    query.WhereEquals( "asset_id", CORE::CVariant( assetId ) );
    CAssetCatalogue::TRowVector rows;
    TAssetStoreStatus status = m_store->GetCatalogue().Select( "assets", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( rows.empty() )
    {
        // an animation clip, or nothing
        status = CAssetClipRecords::GetRecord( m_store->GetCatalogue(), assetId, result );
        if ( ASSETSTORE_STATUS_OK == status )
            AddTagKeywords( assetId, result );
        return status;
    }
    TAssetRecordVector assets;
    status = m_store->GetAssets( CAssetCatalogue::GetText( rows[ 0 ], "pack_id" ), assets );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    for ( size_t i=0; i<assets.size(); ++i )
    {
        if ( assets[ i ].m_assetId == assetId )
        {
            result = assets[ i ];
            AddTagKeywords( assetId, result );
            return ASSETSTORE_STATUS_OK;
        }
    }
    return ASSETSTORE_STATUS_NOT_FOUND;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetRelations( const CORE::CString& assetId, const CORE::CString& pageToken, UInt32 maxEntries, CAssetRelationPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( assetId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    result.revision = GetCatalogueRevision();
    GUCEF::vector< CAssetRelationRecord > relations;
    const char* const columns[] = { "from_asset", "to_asset" };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CDataTableQuery query;
        query.WhereEquals( columns[ c ], CORE::CVariant( assetId ) );
        CAssetCatalogue::TRowVector rows;
        const TAssetStoreStatus status = m_store->GetCatalogue().Select( "relations", query, rows );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        for ( size_t r=0; r<rows.size(); ++r )
        {
            CAssetRelationRecord relation;
            relation.fromAssetId = CAssetCatalogue::GetText( rows[ r ], "from_asset" );
            relation.kind = CAssetCatalogue::GetText( rows[ r ], "kind" );
            relation.toAssetId = CAssetCatalogue::GetText( rows[ r ], "to_asset" );
            // a relation of the asset with itself is listed once
            if ( 1 == c && relation.fromAssetId == assetId )
                continue;
            relations.push_back( relation );
        }
    }
    FillPage( relations, pageToken, maxEntries, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetIngestHistory( const CORE::CString& packId, const CORE::CString& pageToken, UInt32 maxEntries, CAssetIngestHistoryPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    result.revision = GetCatalogueRevision();
    GUCEF::vector< CAssetIngestHistoryEntry > entries;
    const TAssetStoreStatus status = m_store->GetIngestHistory( entries, packId );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    FillPage( entries, pageToken, maxEntries, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetSavedSearches( const CORE::CString& pageToken, UInt32 maxEntries, CAssetSavedSearchPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    result.revision = GetCatalogueRevision();
    TAssetSavedSearchVector searches;
    const TAssetStoreStatus status = m_store->GetSavedSearches( searches );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    FillPage( searches, pageToken, maxEntries, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SaveSearch( const CORE::CString& commandId, const CAssetSavedSearch& search, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SaveSearch, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( search.m_searchId.IsNULLOrEmpty() || search.m_name.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A saved search needs an id and a name", result );
    if ( !search.m_query.Validate( message ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, message, result );
    status = m_store->SaveSearch( search );
    result.status = status;
    result.id = search.m_searchId;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_SAVED_SEARCHES, search.m_searchId );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::SaveSearch, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::DeleteSavedSearch( const CORE::CString& commandId, const CORE::CString& searchId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::DeleteSavedSearch, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    status = m_store->DeleteSavedSearch( searchId );
    result.status = status;
    result.id = searchId;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_SAVED_SEARCHES, searchId );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::DeleteSavedSearch, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunSavedSearch( const CORE::CString& searchId, UInt32 pageIndex, CAssetSearchResultPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    const UInt64 revision = GetCatalogueRevision();
    const TAssetStoreStatus status = m_store->RunSavedSearch( searchId, pageIndex, result );
    result.m_revision = revision;
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetAssetFileSet( const CORE::CString& assetId, CAssetFileSet& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetRecord asset;
    TAssetStoreStatus status = GetAsset( assetId, asset );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    CAssetPackRecord pack;
    status = m_store->GetPack( asset.m_packId, pack );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    result.assetId = asset.m_assetId;
    result.packId = asset.m_packId;
    result.mainStatus = m_store->GetAssetVfsPath( assetId, result.mainVfsPath, result.mainMessage );
    result.convertedStatus = m_store->GetAssetConvertedVfsPath( assetId, result.convertedVfsPath, result.convertedMessage );
    const CPackStorageLayout packLayout( pack.m_rootPath );
    const CORE::CString packLocationRoot = m_store->GetLocationRoot( pack.m_locationId );

    // its own files, then the main files of the assets it uses
    for ( size_t f=0; f<asset.m_files.size(); ++f )
    {
        CAssetFileRecord file = asset.m_files[ f ];
        file.path = packLayout.Resolve( packLocationRoot, file.path );
        result.totalBytes += file.sizeBytes > 0 ? (UInt64) file.sizeBytes : 0;
        result.files.push_back( file );
    }
    if ( ASSETSTORE_STATUS_OK == result.convertedStatus )
    {
        CAssetFileRecord converted;
        converted.path = result.convertedVfsPath;
        converted.role = "converted";
        result.files.push_back( converted );
    }
    // the companion files: the main files of the assets it uses, transitively over the relations of the catalogue
    TAssetFileRecordVector companions;
    if ( ASSETSTORE_STATUS_OK == m_store->GetCompanionFiles( assetId, companions, result.relationCount, result.companionsTruncated ) )
    {
        CORE::CString::StringSet listed;
        for ( size_t f=0; f<result.files.size(); ++f )
            listed.insert( result.files[ f ].path );
        for ( size_t f=0; f<companions.size(); ++f )
        {
            if ( !listed.insert( companions[ f ].path ).second )
                continue;
            result.totalBytes += companions[ f ].sizeBytes > 0 ? (UInt64) companions[ f ].sizeBytes : 0;
            result.files.push_back( companions[ f ] );
        }
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetLicence( const CORE::CString& licenceOrPackId, CAssetLicence& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    if ( licenceOrPackId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    CAssetPackRecord pack;
    const TAssetStoreStatus packStatus = m_store->GetPack( licenceOrPackId, pack );
    if ( ASSETSTORE_STATUS_OK == packStatus )
    {
        result = pack.m_licence;
        return ASSETSTORE_STATUS_OK;
    }
    if ( ASSETSTORE_STATUS_NOT_FOUND != packStatus )
        return packStatus;
    CORE::CDataTableQuery query;
    query.WhereEquals( "licence_id", CORE::CVariant( licenceOrPackId ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_store->GetCatalogue().Select( "licences", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( rows.empty() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result.m_licenceId = CAssetCatalogue::GetText( rows[ 0 ], "licence_id" );
    result.m_licenceClass = CAssetCatalogue::GetText( rows[ 0 ], "licence_class" );
    result.m_name = CAssetCatalogue::GetText( rows[ 0 ], "name" );
    result.m_url = CAssetCatalogue::GetText( rows[ 0 ], "url" );
    result.m_text = CAssetCatalogue::GetText( rows[ 0 ], "text" );
    result.m_restrictions = CAssetCatalogue::SplitSet( CAssetCatalogue::GetText( rows[ 0 ], "restrictions" ) );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

namespace {

/** Whether the pack is there for the consumer: a pack with noMachineLearning is not there for a machine learning consumer */
TAssetStoreStatus
CheckPackVisible( CPrimaryAssetStore& store, const CORE::CString& packId, bool forLearning )
{
    if ( packId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    CAssetPackRecord pack;
    const TAssetStoreStatus status = store.GetPack( packId, pack );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( forLearning && !pack.m_licence.AllowsMachineLearning() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    return ASSETSTORE_STATUS_OK;
}

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetPackIndex( const CORE::CString& packId, bool forLearning, CAssetPackIndexInfo& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    TAssetStoreStatus status = CheckPackVisible( *m_store, packId, forLearning );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    return m_store->GetPackIndexInfo( packId, true, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetResourceGroups( const CORE::CString& packId, bool forLearning, CAssetPackGroupPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    TAssetStoreStatus status = CheckPackVisible( *m_store, packId, forLearning );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    CAssetPackIndexInfo info;
    status = m_store->GetPackIndexInfo( packId, false, info );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    result.revision = GetCatalogueRevision();
    result.entries = info.groups;
    result.total = info.groups.size();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetResources( const CORE::CString& packId, const CORE::CString& groupId, const CORE::CString& subGroup, const CORE::CString& pageToken,
                                       UInt32 maxEntries, bool forLearning, CAssetPackResourcePage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    TAssetStoreStatus status = CheckPackVisible( *m_store, packId, forLearning );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    CAssetPackIndexInfo info;
    status = m_store->GetPackIndexInfo( packId, false, info );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    result.revision = GetCatalogueRevision();
    TAssetPackResourceVector resources;
    status = m_store->GetPackIndexResources( packId, groupId, subGroup, resources );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    FillPage( resources, pageToken, maxEntries, result );
    if ( forLearning )
    {
        // the index served to a learning consumer carries no thumbnails
        for ( size_t r=0; r<result.entries.size(); ++r )
            result.entries[ r ].hasThumbnail = false;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnPackIndexUpdated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* packId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != packId && !packId->GetData().IsNULLOrEmpty() )
        RecordChange( ASSETCHANGE_PACK_INDEX_UPDATED, packId->GetData() );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunIndexPackJob( const CAssetPipelineRequest& request, CIAssetConversionObserver* observer, const CORE::CFutureResultSource& source, CAssetPackIndexReport& interrupted, CAssetServiceDocument& document )
{GUCEF_TRACE;

    document.Clear();
    document.document.SetName( "result" );
    document.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
    {
        document.status = available;
        document.message = message;
        return available;
    }
    typedef const CORE::CDataNode& TArgs;
    TArgs args = request.arguments;
    CAssetPackIndexOptions options;
    options.observer = observer;
    options.force = request.force || args.GetAttributeValueOrChildValueByName( "force" ).AsBool( false, true );
    options.reindex = args.GetAttributeValueOrChildValueByName( "reindex" ).AsBool( false, true );
    options.reanalyse = args.GetAttributeValueOrChildValueByName( "reanalyse" ).AsBool( false, true );
    options.derive = args.GetAttributeValueOrChildValueByName( "derive" ).AsBool( false, true );
    options.analyse = args.GetAttributeValueOrChildValueByName( "analyse" ).AsBool( false, true ) || options.reanalyse || "analysis" == args.GetAttributeValueOrChildValueByName( "level" ).AsString();
    {
        // the redo set: "index" regroups, "analyse" reads the files again
        CORE::CString::StringVector redo;
        args.GetValuesOfChildByName( "redo", redo );
        for ( size_t r=0; r<redo.size(); ++r )
        {
            if ( "index" == redo[ r ] )
                options.reindex = true;
            if ( "analyse" == redo[ r ] )
            {
                options.reanalyse = true;
                options.analyse = true;
            }
        }
    }
    const bool fromStorage = args.GetAttributeValueOrChildValueByName( "fromStorage" ).AsBool( false, true );
    const bool missing = args.GetAttributeValueOrChildValueByName( "missing" ).AsBool( false, true );
    const UInt32 lockWaitMs = m_store->GetStorageScanSettings().lockWaitMs;
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    if ( fromStorage || missing )
    {
        CAssetPackIndexReport report;
        try
        {
            if ( fromStorage )
                status = m_store->RunReindexFromStorage( true, options, report, &source, lockWaitMs, true );
            else
                status = m_store->RunIndexPacksWithoutIndex( options, report, &source, lockWaitMs, true );
        }
        catch ( const timeout_exception& )
        {
            // what this run added stays in the catalogue and the next one does not add it again: carried to the end of the job,
            // which counts it and tells of it. An index that this run made again is on the storage, the next run loads it
            interrupted.assetsAdded += report.assetsAdded;
            for ( size_t p=0; p<report.packsWithAddedAssets.size(); ++p )
                if ( interrupted.packsWithAddedAssets.end() == std::find( interrupted.packsWithAddedAssets.begin(), interrupted.packsWithAddedAssets.end(), report.packsWithAddedAssets[ p ] ) )
                    interrupted.packsWithAddedAssets.push_back( report.packsWithAddedAssets[ p ] );
            throw;
        }
        if ( !interrupted.packsWithAddedAssets.empty() )
        {
            report.assetsAdded += interrupted.assetsAdded;
            for ( size_t p=0; p<interrupted.packsWithAddedAssets.size(); ++p )
                if ( report.packsWithAddedAssets.end() == std::find( report.packsWithAddedAssets.begin(), report.packsWithAddedAssets.end(), interrupted.packsWithAddedAssets[ p ] ) )
                    report.packsWithAddedAssets.push_back( interrupted.packsWithAddedAssets[ p ] );
            if ( ASSETSTORE_STATUS_OK == status )
                report.message = report.ToSummaryText();
        }
        document.document.SetAttribute( "summary", report.ToSummaryText() );
        document.document.SetAttribute( "packsSeen", report.packsSeen );
        document.document.SetAttribute( "packsLoaded", report.packsLoaded );
        document.document.SetAttribute( "packsUnchanged", report.packsUnchanged );
        document.document.SetAttribute( "packsBuilt", report.packsBuilt );
        document.document.SetAttribute( "packsDerived", report.packsDerived );
        document.document.SetAttribute( "packsSkipped", report.packsSkipped );
        document.document.SetAttribute( "documentsWithoutPack", report.documentsWithoutPack );
        document.document.SetAttribute( "assetsAdded", report.assetsAdded );
        for ( size_t p=0; p<report.packsWithAddedAssets.size(); ++p )
            NoteScannedPack( report.packsWithAddedAssets[ p ], false );
        CORE::CDataNode* counts = document.document.AddChild( "counts", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL != counts )
            counts->SetAttribute( "failed", report.packsFailed );
        document.document.SetValuesOfChildByName( "problems", report.problems );
        document.message = report.message;
        document.status = status;
        return status;
    }
    if ( request.packId.IsNULLOrEmpty() )
    {
        document.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        document.message = "The job index-pack needs a pack, or the argument fromStorage or missing";
        return document.status;
    }
    // a reindex of a pack also takes in the members of its archive files that the catalogue does not have
    UInt32 assetsAdded = 0;
    if ( options.reindex )
    {
        CORE::CString memberProblem;
        if ( ASSETSTORE_STATUS_OK != m_store->RunAddMissingArchiveMembers( request.packId, assetsAdded, memberProblem, &source, lockWaitMs ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The archive files of pack " << request.packId << " were not looked into: " << memberProblem );
        interrupted.assetsAdded += assetsAdded;     // counted over the runs of the job
        assetsAdded = interrupted.assetsAdded;
        if ( assetsAdded > 0 )
            NoteScannedPack( request.packId, false );
    }
    CAssetPackIndexOutcome outcome;
    status = m_store->RunIndexPack( request.packId, options, outcome, &source, lockWaitMs, true );
    document.document.SetAttribute( "assetsAdded", assetsAdded );
    document.document.SetAttribute( "packId", request.packId );
    document.document.SetAttribute( "reused", outcome.reused );
    document.document.SetAttribute( "built", outcome.built );
    document.document.SetAttribute( "loaded", outcome.loaded );
    document.document.SetAttribute( "derived", outcome.derived );
    document.document.SetAttribute( "resources", outcome.resourceCount );
    document.document.SetAttribute( "indexKey", outcome.indexKey );
    if ( !outcome.scriptNameConflicts.empty() )
        document.document.SetValuesOfChildByName( "scriptNameConflicts", outcome.scriptNameConflicts );
    document.document.SetAttribute( "summary", ASSETSTORE_STATUS_OK == status ? CORE::CString( outcome.reused ? "the pack index stood, " : "the pack index was made, " ) + CORE::ToString( outcome.resourceCount ) + " resource(s)" : outcome.message );
    document.message = outcome.message;
    document.status = status;
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetCategoryMapping( const CORE::CString& commandId, const CORE::CString& sourceId, const CORE::CString& storeCategory,
                                             const CORE::CString& categoryId, const CORE::CString& theme, const CORE::CString& kind, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetCategoryMapping, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( sourceId.IsNULLOrEmpty() || storeCategory.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A mapping needs a source and a store category", result );
    status = m_store->GetVocabulary().AddCategoryMapping( m_store->GetCatalogue(), sourceId, storeCategory, categoryId, theme, kind );
    result.status = status;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_VOCABULARY, CORE::CString::Empty );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetCatalogue().GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::SetCategoryMapping, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetSynonym( const CORE::CString& commandId, const CORE::CString& word, const CORE::CString& replacement, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetSynonym, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( word.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A synonym needs a word", result );
    status = m_store->GetVocabulary().AddSynonym( m_store->GetCatalogue(), word, replacement );
    result.status = status;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_VOCABULARY, CORE::CString::Empty );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetCatalogue().GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::SetSynonym, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetCategoryRule( const CORE::CString& commandId, const CAssetCategoryRule& rule, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetCategoryRule, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( rule.ruleId.IsNULLOrEmpty() || rule.pattern.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A rule needs an id and a pattern", result );
    status = m_store->GetVocabulary().AddCategoryRule( m_store->GetCatalogue(), rule.ruleId, rule.matchOn, rule.pattern, rule.categoryId,
                                                        rule.kind, rule.themes, rule.artStyles, rule.priority );
    result.status = status;
    result.id = rule.ruleId;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_VOCABULARY, CORE::CString::Empty );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetCatalogue().GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::SetCategoryRule, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RemovePack( const CORE::CString& commandId, const CORE::CString& packId, bool deleteFiles, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::RemovePack, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( packId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "No pack is given", result );
    status = m_store->RemovePack( packId, deleteFiles );
    result.status = status;
    result.id = packId;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_PACK_REMOVED, packId );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = m_store->GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::RemovePack, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetLocations( CAssetLocationPage& result )
{GUCEF_TRACE;

    result.Clear();
    TAssetLocationInfoVector locations;
    GetLocationInfos( locations );
    result.entries = locations;
    result.total = locations.size();
    result.revision = GetCatalogueRevision();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RefreshLocationStates( CAssetLocationPage& result )
{GUCEF_TRACE;

    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    m_store->RefreshLocationStates();
    return GetLocations( result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RelocateLocation( const CORE::CString& commandId, const CORE::CString& locationId, const CORE::CString& newVfsRoot,
                                           const CORE::CString& newFileSystemPath, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::RelocateLocation, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    status = m_store->RelocateLocation( locationId, newVfsRoot, newFileSystemPath );
    result.status = status;
    result.id = locationId;
    if ( ASSETSTORE_STATUS_OK != status )
        result.message = m_store->GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::RelocateLocation, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::VerifyLocation( const CORE::CString& commandId, const CORE::CString& locationId, CAssetVerificationReport& result )
{GUCEF_TRACE;

    // a verification may run again: the command id is not used to answer a repeat
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    return m_store->VerifyLocation( locationId, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Ingest( const CORE::CString& commandId, const CAssetIngestRequest& request, CAssetIngestResult& result )
{GUCEF_TRACE;

    CAssetServiceResult replay;
    if ( ReplayCommand( commandId, CAssetServiceOperations::Ingest, replay ) )
    {
        result.status = replay.status;
        result.message = replay.message;
        result.ingestId = replay.id;
        result.packId = replay.relatedId;
        return result.status;
    }
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
    {
        result.status = available;
        result.message = message;
        return available;
    }
    const TAssetStoreStatus status = m_store->Ingest( request, result );
    CAssetServiceResult outcome;
    outcome.status = status;
    outcome.message = result.message;
    outcome.id = result.ingestId;
    outcome.relatedId = result.packId;
    RememberCommand( commandId, CAssetServiceOperations::Ingest, outcome );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ResumeIngest( const CORE::CString& commandId, const CORE::CString& ingestId, CAssetIngestResult& result )
{GUCEF_TRACE;

    CAssetServiceResult replay;
    if ( ReplayCommand( commandId, CAssetServiceOperations::ResumeIngest, replay ) )
    {
        result.status = replay.status;
        result.message = replay.message;
        result.ingestId = replay.id;
        result.packId = replay.relatedId;
        return result.status;
    }
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
    {
        result.status = available;
        result.message = message;
        return available;
    }
    const TAssetStoreStatus status = m_store->ResumeIngest( ingestId, result );
    CAssetServiceResult outcome;
    outcome.status = status;
    outcome.message = result.message;
    outcome.id = result.ingestId;
    outcome.relatedId = result.packId;
    RememberCommand( commandId, CAssetServiceOperations::ResumeIngest, outcome );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetPendingIngests( CAssetServiceStringList& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
        return available;
    m_store->GetPendingIngests( result.values );
    result.revision = GetCatalogueRevision();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ListImportRoots( CAssetServiceStringList& result )
{GUCEF_TRACE;

    // in this process every folder of the VFS can be ingested by its path: there are no roots that are exported for it
    result.Clear();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetSourcePolicy( const CORE::CString& commandId, const CAssetSourcePolicy& policy, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetSourcePolicy, result ) )
        return result.status;
    if ( policy.sourceId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A policy needs a source", result );
    {
        MT::CScopeMutex lock( m_lock );
        m_config.primaryStore.SetPolicy( policy );
        bool replaced = false;
        for ( size_t p=0; p<m_runtimePolicies.size(); ++p )
        {
            if ( m_runtimePolicies[ p ].sourceId == policy.sourceId.Lowercase() )
            {
                m_runtimePolicies[ p ] = policy;
                replaced = true;
            }
        }
        if ( !replaced )
            m_runtimePolicies.push_back( policy );
    }
    if ( GUCEF_NULL != m_store )
    {
        CPrimaryAssetStoreSettings settings = m_store->GetSettings();
        settings.SetPolicy( policy );
        m_store->SetSettings( settings );
    }
    SaveServiceState();
    result.status = ASSETSTORE_STATUS_OK;
    result.id = policy.sourceId;
    RememberCommand( commandId, CAssetServiceOperations::SetSourcePolicy, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetPackName( const CORE::CString& packId ) const
{GUCEF_TRACE;

    CAssetPackRecord pack;
    if ( IsCatalogueAvailable() && !packId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == m_store->GetPack( packId, pack ) && !pack.m_title.IsNULLOrEmpty() )
        return pack.m_title;
    return "Pack " + packId.SubstrToIndex( packId.Length() > 8 ? 8 : packId.Length(), true );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::MakeDownloadEntry( const CAssetStoreDownloadJob& job, CAssetJobEntry& entry ) const
{GUCEF_TRACE;

    entry.Clear();
    entry.jobId = job.jobId;
    entry.kind = "download";
    entry.name = job.itemTitle.IsNULLOrEmpty() ? job.itemId : job.itemTitle;
    entry.detail = job.providerId + ( job.formatId.IsNULLOrEmpty() ? CORE::CString::Empty : " " + job.formatId ) + ( job.forIngest ? ", for the primary store" : CORE::CString::Empty );
    entry.totalBytes = job.GetTotalBytes();
    entry.doneBytes = job.GetBytesDone();
    entry.state = StateOfDownload( job.state );
    if ( ASSETDOWNLOAD_STATE_PLANNING == job.state )
        entry.stateText = "Planning";
    entry.message = job.message;
    entry.status = job.status;
    entry.folder = job.destination;
    entry.providerId = job.providerId;
    entry.itemId = job.itemId;
    entry.forIngest = job.forIngest;
    for ( size_t f=0; f<job.files.size(); ++f )
        entry.files.push_back( job.GetFilePath( job.files[ f ] ) );
    entry.createdAtMs = job.createdAtMs;
    entry.updatedAtMs = job.updatedAtMs;
    TRateMap::const_iterator rate = m_rates.find( job.jobId );
    if ( rate != m_rates.end() && ASSETJOB_STATE_RUNNING == entry.state )
    {
        entry.bytesPerSecond = (*rate).second.bytesPerSecond;
        entry.secondsLeft = (*rate).second.secondsLeft;
    }
    for ( size_t i=0; i<m_addJobs.size(); ++i )
        if ( m_addJobs[ i ].jobId == job.jobId )
            entry.ingestRequested = m_addJobs[ i ].ingestRequested || m_addJobs[ i ].ingestQueued;
    // the ingest that took the files of the download over, with the pack it made
    for ( size_t i=0; i<m_ingests.size() && job.forIngest; ++i )
    {
        if ( m_ingests[ i ].downloadJobId != job.jobId )
            continue;
        entry.followJobId = IngestJobPrefix + m_ingests[ i ].ingestId;
        entry.packId = m_ingests[ i ].packId;
    }
    const bool ended = entry.IsEnded();
    entry.SetActionAvailable( ASSETJOB_ACTION_PAUSE, ASSETJOB_STATE_QUEUED == entry.state || ASSETJOB_STATE_RUNNING == entry.state );
    entry.SetActionAvailable( ASSETJOB_ACTION_RESUME, ASSETJOB_STATE_PAUSED == entry.state );
    entry.SetActionAvailable( ASSETJOB_ACTION_CANCEL, !ended );
    entry.SetActionAvailable( ASSETJOB_ACTION_RETRY, ASSETJOB_STATE_FAILED == entry.state || ASSETJOB_STATE_CANCELLED == entry.state );
    entry.SetActionAvailable( ASSETJOB_ACTION_REMOVE, ended );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::MakeIngestEntry( const SIngest& ingest, CAssetJobEntry& entry ) const
{GUCEF_TRACE;

    entry.Clear();
    entry.jobId = IngestJobPrefix + ingest.ingestId;
    entry.kind = "ingest";
    entry.name = ingest.name;
    entry.detail = "into the primary store";
    entry.state = ingest.state;
    entry.fraction = ASSETJOB_STATE_DONE == ingest.state ? 1.0f : (Float32) ingest.stepIndex / (Float32) IngestStepCount;
    if ( ASSETJOB_STATE_RUNNING == ingest.state && !ingest.step.IsNULLOrEmpty() )
        entry.stateText = ingest.step;
    entry.message = ingest.message;
    entry.packId = ingest.packId;
    if ( ASSETJOB_STATE_DONE == ingest.state && ASSETSTORE_STATUS_DUPLICATE == ingest.status )
    {
        // not ingested: the files are the pack the entry names
        entry.status = ingest.status;
        entry.stateText = "skipped";
        entry.resultText = ingest.message;
    }
    entry.createdAtMs = ingest.createdAtMs;
    entry.updatedAtMs = ingest.updatedAtMs;
    entry.SetActionAvailable( ASSETJOB_ACTION_RETRY, ASSETJOB_STATE_FAILED == ingest.state && IsCatalogueAvailable() );
    entry.SetActionAvailable( ASSETJOB_ACTION_REMOVE, entry.IsEnded() );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::MakeConversionEntry( const SConversion& conversion, CAssetJobEntry& entry ) const
{GUCEF_TRACE;

    entry.Clear();
    entry.jobId = ConversionJobPrefix + conversion.key;
    entry.kind = "conversion";
    entry.name = conversion.name;
    entry.detail = "converted files of the pack";
    entry.state = conversion.state;
    entry.status = conversion.status;
    entry.fraction = ASSETJOB_STATE_DONE == conversion.state ? 1.0f : ( conversion.total > 0 ? (Float32) conversion.done / (Float32) conversion.total : 0.0f );
    entry.itemsDone = conversion.done;
    entry.itemsTotal = conversion.total;
    entry.message = conversion.message;
    entry.packId = conversion.packId;
    entry.createdAtMs = conversion.createdAtMs;
    entry.updatedAtMs = conversion.updatedAtMs;
    const bool running = ASSETJOB_STATE_RUNNING == conversion.state || ASSETJOB_STATE_QUEUED == conversion.state;
    entry.SetActionAvailable( ASSETJOB_ACTION_CANCEL, running );
    entry.SetActionAvailable( ASSETJOB_ACTION_RETRY, ( ASSETJOB_STATE_FAILED == conversion.state || ASSETJOB_STATE_CANCELLED == conversion.state ) && IsCatalogueAvailable() );
    entry.SetActionAvailable( ASSETJOB_ACTION_REMOVE, entry.IsEnded() );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::MakePipelineEntry( const SPipelineJob& job, CAssetJobEntry& entry ) const
{GUCEF_TRACE;

    entry.Clear();
    entry.jobId = PipelineJobPrefix + job.key;
    entry.kind = CAssetPipelineOperations::IndexPack == job.request.operation ? CORE::CString( "index-pack" ) :
                 ( CAssetPipelineOperations::RevisionApply == job.request.operation ? CORE::CString( "revision" ) :
                 ( CAssetPipelineOperations::IsReprocess( job.request.operation ) ? CORE::CString( "reprocess" ) : CORE::CString( "pipeline" ) ) );
    entry.name = job.name;
    entry.detail = job.request.operation;
    entry.packId = job.request.packId;
    entry.scope = DescribePipelineScope( job.request );
    entry.subKind = DescribePipelineSubKind( job.request );
    entry.state = job.state;
    entry.status = job.status;
    entry.fraction = ASSETJOB_STATE_DONE == job.state ? 1.0f : ( job.total > 0 ? (Float32) job.done / (Float32) job.total : 0.0f );
    entry.itemsDone = job.done;
    entry.itemsTotal = job.total;
    entry.message = job.message;
    entry.resultText = job.resultText;
    entry.folder = job.result.document.GetAttributeValueOrChildValueByName( "intermediateFolder" ).AsString();
    entry.createdAtMs = job.createdAtMs;
    entry.updatedAtMs = job.updatedAtMs;
    const CAssetLibrarySyncJob* syncJob = CAssetPipelineOperations::SyncLibrary == job.request.operation ? FindSyncJobLocked( job.key ) : GUCEF_NULL;
    if ( GUCEF_NULL != syncJob )
    {
        // the progress of a library sync: its state, the downloads of its plan and their bytes
        syncJob->FillEntry( entry );
        entry.resultText = job.resultText;
    }
    entry.SetActionAvailable( ASSETJOB_ACTION_CANCEL, !entry.IsEnded() );
    entry.SetActionAvailable( ASSETJOB_ACTION_REMOVE, entry.IsEnded() );
    // an ended run is taken up again: what the cache holds is kept, so a cancelled or failed run goes on where it stopped, and a failed one can do its failed assets alone
    entry.SetActionAvailable( ASSETJOB_ACTION_RESUME, ASSETJOB_STATE_CANCELLED == job.state || ASSETJOB_STATE_FAILED == job.state );
    entry.SetActionAvailable( ASSETJOB_ACTION_RETRY, entry.IsEnded() && job.failedCount > 0 );
    if ( ASSETJOB_STATE_DONE == job.state && job.failedCount > 0 )
        entry.stateText = "partly failed";
    if ( ASSETJOB_STATE_DONE == job.state && ASSETSTORE_STATUS_NOT_SIGNED_IN == job.status )
        entry.stateText = "sign-in-needed";
    if ( CAssetPipelineOperations::IsReprocess( job.request.operation ) )
    {
        entry.SetActionAvailable( ASSETJOB_ACTION_RETRY, entry.IsEnded() && ASSETJOB_STATE_DONE != job.state );
        // the scheduling of the reprocessing: why it waits, or its share of the threads while it runs
        if ( !job.dispatched && !AssetJobStateIsFinal( job.state ) )
            entry.stateText = job.waitText.IsNULLOrEmpty() ? CORE::CString( "waiting for slot" ) : job.waitText;
        else
        if ( !AssetJobStateIsFinal( job.state ) && job.slot > 0 )
            entry.stateText = "running (" + CORE::ToString( job.threads ) + " thread(s)" + ( job.memoryMB > 0 ? ", " + CORE::ToString( job.memoryMB ) + " MB" : CORE::CString::Empty ) + ")";
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::GetAllJobs( TAssetJobEntryVector& jobs ) const
{GUCEF_TRACE;

    jobs.clear();
    TAssetStoreDownloadJobVector downloads;
    if ( GUCEF_NULL != m_manager )
        m_manager->GetJobs( downloads );
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<downloads.size(); ++i )
    {
        CAssetJobEntry entry;
        MakeDownloadEntry( downloads[ i ], entry );
        jobs.push_back( entry );
    }
    for ( size_t i=0; i<m_ingests.size(); ++i )
    {
        CAssetJobEntry entry;
        MakeIngestEntry( m_ingests[ i ], entry );
        jobs.push_back( entry );
    }
    for ( size_t i=0; i<m_conversions.size(); ++i )
    {
        CAssetJobEntry entry;
        MakeConversionEntry( m_conversions[ i ], entry );
        jobs.push_back( entry );
    }
    for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
    {
        CAssetJobEntry entry;
        MakePipelineEntry( m_pipelineJobs[ i ], entry );
        jobs.push_back( entry );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::FindJob( const CORE::CString& jobId, CAssetJobEntry& entry ) const
{GUCEF_TRACE;

    if ( jobId.IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( 0 == jobId.HasSubstr( IngestJobPrefix ) )
    {
        const CORE::CString ingestId = jobId.CutChars( IngestJobPrefix.Length(), true );
        for ( size_t i=0; i<m_ingests.size(); ++i )
            if ( m_ingests[ i ].ingestId == ingestId )
            {
                MakeIngestEntry( m_ingests[ i ], entry );
                return true;
            }
        return false;
    }
    if ( 0 == jobId.HasSubstr( ConversionJobPrefix ) )
    {
        const CORE::CString key = jobId.CutChars( ConversionJobPrefix.Length(), true );
        for ( size_t i=0; i<m_conversions.size(); ++i )
            if ( m_conversions[ i ].key == key )
            {
                MakeConversionEntry( m_conversions[ i ], entry );
                return true;
            }
        return false;
    }
    if ( 0 == jobId.HasSubstr( PipelineJobPrefix ) )
    {
        const CORE::CString key = jobId.CutChars( PipelineJobPrefix.Length(), true );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == key )
            {
                MakePipelineEntry( m_pipelineJobs[ i ], entry );
                return true;
            }
        return false;
    }
    CAssetStoreDownloadJob job;
    if ( GUCEF_NULL == m_manager || !m_manager->GetJob( jobId, job ) )
        return false;
    MakeDownloadEntry( job, entry );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NotifyJobChanged( const CORE::CString& jobId )
{GUCEF_TRACE;

    CAssetJobEntry entry;
    if ( FindJob( jobId, entry ) )
        Raise( JobChangedEvent, entry );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NotifyJobRemoved( const CAssetJobEntry& entry )
{GUCEF_TRACE;

    Raise( JobRemovedEvent, entry );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ListJobs( const CORE::CString& pageToken, UInt32 maxEntries, CAssetJobPage& result )
{GUCEF_TRACE;

    result.Clear();
    TAssetJobEntryVector jobs;
    GetAllJobs( jobs );
    FillPage( jobs, pageToken, maxEntries, result );
    result.revision = GetCatalogueRevision();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetJob( const CORE::CString& jobId, CAssetJobEntry& result )
{GUCEF_TRACE;

    result.Clear();
    return FindJob( jobId, result ) ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_NOT_FOUND;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ControlJob( const CORE::CString& commandId, const CORE::CString& jobId, TAssetJobAction action, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::ControlJob, result ) )
        return result.status;
    result.id = jobId;
    result.status = ASSETSTORE_STATUS_NOT_FOUND;

    if ( 0 == jobId.HasSubstr( ConversionJobPrefix ) )
    {
        const CORE::CString key = jobId.CutChars( ConversionJobPrefix.Length(), true );
        CAssetJobEntry removed;
        bool wasRemoved = false;
        bool changed = false;
        CORE::CString retryPackId;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_conversions.size(); ++i )
            {
                if ( m_conversions[ i ].key != key )
                    continue;
                SConversion& conversion = m_conversions[ i ];
                const bool running = ASSETJOB_STATE_RUNNING == conversion.state || ASSETJOB_STATE_QUEUED == conversion.state;
                result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
                if ( ASSETJOB_ACTION_CANCEL == action && running )
                {
                    // the task stops at the next asset; its events say how it ended
                    conversion.message = "Cancelling";
                    const bool asked = conversion.future.HasAFuture() && conversion.future.RequestCancellation();
                    result.status = asked ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED;
                    changed = true;
                }
                else
                if ( ASSETJOB_ACTION_REMOVE == action && !running )
                {
                    MakeConversionEntry( conversion, removed );
                    m_conversions.erase( m_conversions.begin() + i );
                    wasRemoved = true;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                else
                if ( ASSETJOB_ACTION_RETRY == action && !running && IsCatalogueAvailable() )
                {
                    retryPackId = conversion.packId;
                    MakeConversionEntry( conversion, removed );
                    m_conversions.erase( m_conversions.begin() + i );
                    wasRemoved = true;
                }
                break;
            }
        }
        if ( changed )
            NotifyJobChanged( jobId );
        if ( wasRemoved )
            NotifyJobRemoved( removed );
        if ( !retryPackId.IsNULLOrEmpty() )
        {
            CORE::CString newJobId;
            result.status = StartConversionJob( retryPackId, newJobId );
            result.relatedId = newJobId;
        }
    }
    else
    if ( 0 == jobId.HasSubstr( IngestJobPrefix ) )
    {
        const CORE::CString ingestId = jobId.CutChars( IngestJobPrefix.Length(), true );
        CAssetJobEntry removed;
        bool wasRemoved = false;
        bool resume = false;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_ingests.size(); ++i )
            {
                if ( m_ingests[ i ].ingestId != ingestId )
                    continue;
                result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
                if ( ASSETJOB_ACTION_REMOVE == action && ASSETJOB_STATE_RUNNING != m_ingests[ i ].state )
                {
                    MakeIngestEntry( m_ingests[ i ], removed );
                    m_ingests.erase( m_ingests.begin() + i );
                    wasRemoved = true;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                else
                if ( ASSETJOB_ACTION_RETRY == action && IsCatalogueAvailable() && ASSETJOB_STATE_FAILED == m_ingests[ i ].state )
                {
                    m_ingests[ i ].state = ASSETJOB_STATE_RUNNING;
                    m_ingests[ i ].message.Clear();
                    resume = true;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                break;
            }
        }
        if ( resume )
        {
            m_store->ResumeIngestAsync( ingestId );
            NotifyJobChanged( jobId );
        }
        if ( wasRemoved )
            NotifyJobRemoved( removed );
    }
    else
    if ( 0 == jobId.HasSubstr( PipelineJobPrefix ) )
    {
        const CORE::CString key = jobId.CutChars( PipelineJobPrefix.Length(), true );
        CAssetJobEntry removed;
        bool wasRemoved = false;
        bool changed = false;
        bool restart = false;
        bool restartFailedOnly = false;
        bool waitingCancelled = false;
        CAssetLibrarySyncJob* cancelSync = GUCEF_NULL;
        CAssetLibrarySyncJob* removedSync = GUCEF_NULL;
        CAssetLibrarySyncJob* pauseSync = GUCEF_NULL;
        CAssetLibrarySyncJob* resumeSync = GUCEF_NULL;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            {
                if ( m_pipelineJobs[ i ].key != key )
                    continue;
                SPipelineJob& job = m_pipelineJobs[ i ];
                CAssetLibrarySyncJob* syncJob = FindSyncJobLocked( key );
                result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
                // the state of a library sync is the job's own: the entry of the list follows it through events
                const TAssetJobState liveState = GUCEF_NULL != syncJob ? syncJob->GetState() : job.state;
                if ( ASSETJOB_ACTION_PAUSE == action && GUCEF_NULL != syncJob && !AssetJobStateIsFinal( liveState ) && ASSETJOB_STATE_PAUSED != liveState )
                {
                    // a library sync stops queueing; what it queued goes on
                    pauseSync = syncJob;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                else
                if ( ASSETJOB_ACTION_RESUME == action && GUCEF_NULL != syncJob && ASSETJOB_STATE_PAUSED == liveState )
                {
                    resumeSync = syncJob;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                else
                if ( ASSETJOB_ACTION_CANCEL == action && !AssetJobStateIsFinal( job.state ) && GUCEF_NULL != syncJob )
                {
                    // a library sync stops on its own thread
                    job.message = "Cancelling";
                    cancelSync = syncJob;
                    result.status = ASSETSTORE_STATUS_OK;
                    changed = true;
                }
                else
                if ( ASSETJOB_ACTION_CANCEL == action && !AssetJobStateIsFinal( job.state ) && !job.dispatched )
                {
                    // a reprocessing job that waits for its turn ends at once
                    job.dispatched = true;
                    job.state = ASSETJOB_STATE_CANCELLED;
                    job.status = ASSETSTORE_STATUS_CANCELLED;
                    job.message = "Cancelled before it started";
                    job.waitText.Clear();
                    waitingCancelled = true;
                    job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
                    result.status = ASSETSTORE_STATUS_OK;
                    changed = true;
                }
                else
                if ( ASSETJOB_ACTION_CANCEL == action && !AssetJobStateIsFinal( job.state ) )
                {
                    job.message = "Cancelling";
                    result.status = job.source.GetFuture().RequestCancellation() ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED;
                    changed = true;
                }
                else
                if ( ( ASSETJOB_ACTION_RESUME == action && ( ASSETJOB_STATE_CANCELLED == job.state || ASSETJOB_STATE_FAILED == job.state ) ) ||
                     ( ASSETJOB_ACTION_RETRY == action && AssetJobStateIsFinal( job.state ) && job.failedCount > 0 ) )
                {
                    restart = true;
                    restartFailedOnly = ASSETJOB_ACTION_RETRY == action;
                }
                else
                if ( ASSETJOB_ACTION_REMOVE == action && AssetJobStateIsFinal( job.state ) )
                {
                    MakePipelineEntry( job, removed );
                    m_pipelineJobs.erase( m_pipelineJobs.begin() + i );
                    if ( GUCEF_NULL != syncJob )
                    {
                        removedSync = syncJob;
                        m_syncJobs.erase( key );
                    }
                    wasRemoved = true;
                    result.status = ASSETSTORE_STATUS_OK;
                }
                break;
            }
        }
        if ( GUCEF_NULL != cancelSync )
            cancelSync->RequestCancel();
        if ( GUCEF_NULL != pauseSync )
            pauseSync->RequestPause();
        if ( GUCEF_NULL != resumeSync )
            resumeSync->RequestResume();
        if ( GUCEF_NULL != removedSync )
            GUCEF_DELETE removedSync;
        if ( changed )
            NotifyJobChanged( jobId );
        if ( wasRemoved )
            NotifyJobRemoved( removed );
        if ( waitingCancelled )
        {
            // the queue of the reprocessing lost a job: it is kept so, and the ones behind it may start now
            SaveServiceState();
            DispatchReprocessJobs();
        }
        if ( restart )
        {
            CORE::CString newId;
            CORE::CString problem;
            result.status = RestartPipelineJob( key, restartFailedOnly, newId, problem );
            result.id = newId;
            result.message = problem;
        }
    }
    else
    if ( GUCEF_NULL != m_manager )
    {
        switch ( action )
        {
            case ASSETJOB_ACTION_PAUSE:  result.status = m_manager->Pause( jobId ); break;
            case ASSETJOB_ACTION_RESUME: result.status = m_manager->Resume( jobId ); break;
            case ASSETJOB_ACTION_CANCEL: result.status = m_manager->Cancel( jobId ); break;
            case ASSETJOB_ACTION_RETRY:  result.status = m_manager->Retry( jobId ); break;
            case ASSETJOB_ACTION_REMOVE: result.status = m_manager->Remove( jobId ); break;
            default:                     result.status = ASSETSTORE_STATUS_UNSUPPORTED; break;
        }
    }
    if ( ASSETSTORE_STATUS_OK != result.status && result.message.IsNULLOrEmpty() )
        result.message = "The job " + jobId + " cannot be asked to " + AssetJobActionToString( action ) + " now";
    RememberCommand( commandId, CAssetServiceOperations::ControlJob, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetJobResult( const CORE::CString& jobId, const CORE::CString& section, const CORE::CString& pageToken, UInt32 maxEntries, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetJobEntry entry;
    if ( !FindJob( jobId, entry ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    result.jobId = jobId;
    CORE::CDataNodeSerializableSettings settings;
    result.document.SetName( "result" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( 0 == jobId.HasSubstr( PipelineJobPrefix ) )
    {
        // the result the converter gave, as it gave it; that of a library sync from the sync
        MT::CScopeMutex lock( m_lock );
        const CORE::CString key = jobId.CutChars( PipelineJobPrefix.Length(), true );
        const CAssetLibrarySyncJob* syncJob = FindSyncJobLocked( key );
        if ( GUCEF_NULL != syncJob )
        {
            const TAssetStoreStatus status = syncJob->GetResult( section, pageToken, maxEntries, result );
            result.jobId = jobId;
            return status;
        }
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == key )
            {
                result = m_pipelineJobs[ i ].result;
                result.jobId = jobId;
            }
        return ASSETSTORE_STATUS_OK;
    }
    entry.Serialize( *result.document.AddChild( "job", GUCEF_DATATYPE_OBJECT ), settings );
    if ( ( 0 == jobId.HasSubstr( IngestJobPrefix ) || !entry.followJobId.IsNULLOrEmpty() ) && !entry.packId.IsNULLOrEmpty() && IsCatalogueAvailable() )
    {
        // the pack the ingest made, with its counts and what its conversion did, as the members of the result
        CAssetPackRecord pack;
        if ( ASSETSTORE_STATUS_OK == m_store->GetPack( entry.packId, pack ) )
        {
            CORE::CDataNode* summary = &result.document;
            summary->SetAttribute( "storePackId", pack.m_packId );
            summary->SetAttribute( "state", CORE::CString( AssetPackStateToString( pack.m_state ) ) );
            summary->SetAttribute( "assetCount", pack.m_assetCount );
            summary->SetAttribute( "fileCount", pack.m_fileCount );
            summary->SetAttribute( "sizeBytes", pack.m_sizeBytes );
            summary->SetAttribute( "licenceClass", pack.m_licence.m_licenceClass );
            if ( pack.m_conversion.IsSet() )
            {
                summary->SetAttribute( "conversion", pack.m_conversion.outcome );
                summary->SetAttribute( "converted", pack.m_conversion.convertedCount );
                summary->SetAttribute( "approximated", pack.m_conversion.approximatedCount );
                summary->SetAttribute( "failed", pack.m_conversion.failedCount );
            }
        }
    }
    if ( 0 == jobId.HasSubstr( ConversionJobPrefix ) )
    {
        CORE::CFutureResult future( CORE::TASKSTATUS_UNDEFINED );
        {
            MT::CScopeMutex lock( m_lock );
            const CORE::CString key = jobId.CutChars( ConversionJobPrefix.Length(), true );
            for ( size_t i=0; i<m_conversions.size(); ++i )
                if ( m_conversions[ i ].key == key )
                    future = m_conversions[ i ].future;
        }
        CAssetConversionOutcome outcome;
        if ( TryGetFutureResult( future, outcome ) )
        {
            CORE::CDataNode* summary = result.document.AddChild( "summary", GUCEF_DATATYPE_OBJECT );
            summary->SetAttribute( "status", CORE::CString( AssetStoreStatusToString( outcome.status ) ) );
            summary->SetAttribute( "state", CORE::CString( AssetPackStateToString( outcome.state ) ) );
            summary->SetAttribute( "message", outcome.message );
            summary->SetAttribute( "packId", outcome.packId );
            summary->SetValuesOfChildByName( "problems", outcome.problems );
        }
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnDownloadJobEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetStoreDownloadJobEventData* data = CORE::CICloneable::CloneableAs< CAssetStoreDownloadJobEventData >( eventData );
    if ( GUCEF_NULL != data )
    {
        if ( CAssetStoreDownloadManager::JobFailedEvent == eventId )
            NoteStoreStatus( data->job.providerId, data->job.status );
        NotifyJobChanged( data->job.jobId );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnDownloadJobProgress( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetStoreDownloadJobEventData* data = CORE::CICloneable::CloneableAs< CAssetStoreDownloadJobEventData >( eventData );
    if ( GUCEF_NULL == data )
        return;
    {
        MT::CScopeMutex lock( m_lock );
        SRate rate;
        rate.bytesPerSecond = data->bytesPerSecond;
        rate.secondsLeft = data->secondsLeft;
        m_rates[ data->job.jobId ] = rate;
    }
    NotifyJobChanged( data->job.jobId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnDownloadJobRemoved( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetStoreDownloadJobEventData* data = CORE::CICloneable::CloneableAs< CAssetStoreDownloadJobEventData >( eventData );
    if ( GUCEF_NULL == data )
        return;
    CAssetJobEntry entry;
    {
        MT::CScopeMutex lock( m_lock );
        MakeDownloadEntry( data->job, entry );
        m_rates.erase( data->job.jobId );
        for ( size_t i=0; i<m_addJobs.size(); ++i )
        {
            if ( m_addJobs[ i ].jobId == data->job.jobId )
            {
                m_addJobs.erase( m_addJobs.begin() + i );
                break;
            }
        }
    }
    SaveServiceState();
    NotifyJobRemoved( entry );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnDownloadJobFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetStoreDownloadJobEventData* data = CORE::CICloneable::CloneableAs< CAssetStoreDownloadJobEventData >( eventData );
    if ( GUCEF_NULL == data )
        return;
    IngestFinishedDownload( data->job );
    NotifyJobChanged( data->job.jobId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::IngestFinishedDownload( const CAssetStoreDownloadJob& job, bool atStart )
{GUCEF_TRACE;

    // the store decides, not IsCatalogueAvailable(): the finished downloads of the queue file are ingested while the service opens
    const bool storeOpen = m_catalogueOpen && GUCEF_NULL != m_store && m_store->IsOpen();
    SAddJob add;
    bool found = false;
    bool automatic = false;
    {
        MT::CScopeMutex lock( m_lock );
        automatic = ASSETINGEST_MODE_AUTOMATIC == m_config.primaryStore.GetPolicy( job.providerId ).mode;
        for ( size_t i=0; i<m_addJobs.size(); ++i )
        {
            if ( m_addJobs[ i ].jobId == job.jobId && !m_addJobs[ i ].ingestRequested && !m_addJobs[ i ].ingestQueued )
            {
                add = m_addJobs[ i ];
                found = true;
                // a source with the automatic policy is ingested by the store itself, on the event of the finished download. The
                // queue of the ingests is in memory only: what is kept for a restart is said by the ingest once it runs
                if ( storeOpen )
                    m_addJobs[ i ].ingestQueued = true;
                break;
            }
        }
    }
    // an automatic source has the event of the store; at a start there is no event for a download that finished before
    if ( !found || !storeOpen || ( automatic && !atStart ) )
        return;
    CAssetIngestRequest request = CPrimaryAssetStore::MakeIngestRequest( job );
    if ( !add.keep.IsNULLOrEmpty() )
        request.keep = add.keep;
    request.locationId = add.locationId;
    m_store->IngestAsync( request );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The download " << job.jobId << " is done, its ingest started" );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteDownloadIngested( const CORE::CString& downloadJobId )
{GUCEF_TRACE;

    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_addJobs.size() && !changed; ++i )
        {
            if ( m_addJobs[ i ].jobId == downloadJobId && !m_addJobs[ i ].ingestRequested )
            {
                m_addJobs[ i ].ingestRequested = true;
                changed = true;
            }
        }
    }
    if ( changed )
        SaveServiceState();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::GetStagedIngestDownloads( CORE::CString::StringSet& downloadJobIds ) const
{GUCEF_TRACE;

    downloadJobIds.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector pending;
    m_store->GetPendingIngests( pending );
    for ( size_t p=0; p<pending.size(); ++p )
    {
        const CORE::CString manifestPath = CAssetIngestPipeline::FindManifest( *m_store, pending[ p ] );
        CORE::CDataNode root;
        CAssetIngestJob job;
        CORE::CDataNodeSerializableSettings settings;
        if ( !manifestPath.IsNULLOrEmpty() && vfs.LoadFile( root, manifestPath, "json" ) && job.Deserialize( root, settings ) && !job.request.downloadJobId.IsNULLOrEmpty() )
            downloadJobIds.insert( job.request.downloadJobId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::MountStateDirectory( void )
{GUCEF_TRACE;

    if ( m_config.stateDirectory.IsNULLOrEmpty() )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CORE::RelativePath( CORE::ResolveVars( m_config.stateDirectory ) );
    if ( !CORE::DirExists( folder ) )
        CORE::CreateDirs( folder );
    if ( !CORE::DirExists( folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The state folder " << folder << " cannot be made, nothing is kept over a restart" );
        return false;
    }
    if ( !vfs.IsMountedArchive( StateMountName() ) && !vfs.AddRoot( folder, StateMountName(), true, false, CAssetStoreServiceConfig::StateVfsRoot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The state folder " << folder << " cannot be mounted, nothing is kept over a restart" );
        return false;
    }
    if ( m_config.downloads.queueFilePath.IsNULLOrEmpty() )
        m_config.downloads.queueFilePath = JoinVfsPath( CAssetStoreServiceConfig::StateVfsRoot, CAssetStoreServiceConfig::QueueFileName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::UnmountStateDirectory( void )
{GUCEF_TRACE;

    if ( !m_stateKept )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( StateMountName() );
    m_stateKept = false;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::MountThumbnailsDirectory( void )
{GUCEF_TRACE;

    if ( m_config.thumbnailsDirectory.IsNULLOrEmpty() )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CORE::RelativePath( CORE::ResolveVars( m_config.thumbnailsDirectory ) );
    if ( !CORE::DirExists( folder ) )
        CORE::CreateDirs( folder );
    if ( !CORE::DirExists( folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The thumbnails folder " << folder << " cannot be made, the thumbnails are kept in the storage location" );
        return false;
    }
    if ( !vfs.IsMountedArchive( ThumbnailsMountName() ) && !vfs.AddRoot( folder, ThumbnailsMountName(), true, false, CAssetStoreServiceConfig::ThumbnailsVfsRoot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The thumbnails folder " << folder << " cannot be mounted, the thumbnails are kept in the storage location" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The thumbnails are kept in " << folder );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::UnmountThumbnailsDirectory( void )
{GUCEF_TRACE;

    if ( !m_thumbnailsMounted )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ThumbnailsMountName() );
    m_thumbnailsMounted = false;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::LoadServiceState( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = JoinVfsPath( CAssetStoreServiceConfig::StateVfsRoot, CAssetStoreServiceConfig::ServiceStateFileName );
    if ( !vfs.FileExists( path ) )
        return;
    CORE::CDataNode root;
    if ( !vfs.LoadFile( root, path, "json" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The state file " << path << " cannot be read" );
        return;
    }
    CORE::CDataNodeSerializableSettings serializerSettings;
    UInt32 policies = 0;
    UInt32 adds = 0;
    MT::CScopeMutex lock( m_lock );
    const CORE::CDataNode* policyNode = root.FindChild( "policies" );
    if ( GUCEF_NULL != policyNode )
    {
        for ( CORE::CDataNode::const_iterator i = policyNode->ConstBegin(); i != policyNode->ConstEnd(); ++i )
        {
            CAssetSourcePolicy policy;
            if ( !policy.Deserialize( *(*i), serializerSettings ) )
                continue;
            m_config.primaryStore.SetPolicy( policy );
            bool replaced = false;
            for ( size_t p=0; p<m_runtimePolicies.size(); ++p )
            {
                if ( m_runtimePolicies[ p ].sourceId == policy.sourceId )
                {
                    m_runtimePolicies[ p ] = policy;
                    replaced = true;
                }
            }
            if ( !replaced )
                m_runtimePolicies.push_back( policy );
            ++policies;
        }
    }
    const CORE::CDataNode* addNode = root.FindChild( "addJobs" );
    if ( GUCEF_NULL != addNode )
    {
        for ( CORE::CDataNode::const_iterator i = addNode->ConstBegin(); i != addNode->ConstEnd(); ++i )
        {
            SAddJob add;
            add.jobId = (*i)->GetAttributeValueOrChildValueByName( "jobId" ).AsString();
            add.keep = (*i)->GetAttributeValueOrChildValueByName( "keep" ).AsString();
            add.locationId = (*i)->GetAttributeValueOrChildValueByName( "locationId" ).AsString();
            add.ingestRequested = (*i)->GetAttributeValueOrChildValueByName( "ingestRequested" ).AsBool( false, true );
            if ( add.jobId.IsNULLOrEmpty() )
                continue;
            bool known = false;
            for ( size_t a=0; a<m_addJobs.size(); ++a )
                known = known || m_addJobs[ a ].jobId == add.jobId;
            if ( !known )
            {
                m_addJobs.push_back( add );
                ++adds;
            }
        }
    }
    const CORE::CDataNode* profilesNode = root.FindChild( "syncProfiles" );
    if ( GUCEF_NULL != profilesNode )
    {
        for ( CORE::CDataNode::const_iterator i = profilesNode->ConstBegin(); i != profilesNode->ConstEnd(); ++i )
        {
            const CORE::CString storeId = (*i)->GetAttributeValueOrChildValueByName( "storeId" ).AsString().Lowercase();
            const CORE::CDataNode* profileNode = (*i)->FindChild( "profile" );
            CAssetLibrarySyncProfile profile;
            if ( storeId.IsNULLOrEmpty() || GUCEF_NULL == profileNode || !profile.Deserialize( *profileNode, serializerSettings ) )
                continue;
            m_syncProfiles[ storeId ] = profile;
        }
    }
    const CORE::CDataNode* syncJobsNode = root.FindChild( "syncJobs" );
    if ( GUCEF_NULL != syncJobsNode )
    {
        for ( CORE::CDataNode::const_iterator i = syncJobsNode->ConstBegin(); i != syncJobsNode->ConstEnd(); ++i )
        {
            const CORE::CString jobId = (*i)->GetAttributeValueOrChildValueByName( "jobId" ).AsString();
            if ( 0 == jobId.HasSubstr( PipelineJobPrefix ) && GUCEF_NULL != (*i)->FindChild( "spec" ) )
                m_syncCheckpoints[ jobId.CutChars( PipelineJobPrefix.Length(), true ) ] = *(*i);
        }
    }
    const CORE::CDataNode* ledgersNode = root.FindChild( "syncLedgers" );
    if ( GUCEF_NULL != ledgersNode )
    {
        for ( CORE::CDataNode::const_iterator i = ledgersNode->ConstBegin(); i != ledgersNode->ConstEnd(); ++i )
        {
            const CORE::CString storeId = (*i)->GetAttributeValueOrChildValueByName( "storeId" ).AsString();
            const CORE::CDataNode* entries = (*i)->FindChild( "entries" );
            if ( storeId.IsNULLOrEmpty() || GUCEF_NULL == entries )
                continue;
            CAssetLibrarySyncAdmission::TLedgerVector& ledger = m_syncLedgers[ storeId ];
            ledger.clear();
            for ( CORE::CDataNode::const_iterator e = entries->ConstBegin(); e != entries->ConstEnd(); ++e )
            {
                CAssetLibrarySyncAdmission::SLedgerEntry entry;
                entry.queuedMs = (*e)->GetAttributeValueOrChildValueByName( "queuedMs" ).AsInt64( 0, true );
                entry.bytes = (*e)->GetAttributeValueOrChildValueByName( "bytes" ).AsUInt64( 0, true );
                ledger.push_back( entry );
            }
        }
    }
    const CORE::CDataNode* reprocessNode = root.FindChild( "reprocessJobs" );
    if ( GUCEF_NULL != reprocessNode )
    {
        m_reprocessCheckpoints.clear();
        for ( CORE::CDataNode::const_iterator i = reprocessNode->ConstBegin(); i != reprocessNode->ConstEnd(); ++i )
        {
            const CORE::CString jobId = (*i)->GetAttributeValueOrChildValueByName( "jobId" ).AsString();
            if ( 0 == jobId.HasSubstr( PipelineJobPrefix ) && GUCEF_NULL != (*i)->FindChild( "request" ) )
                m_reprocessCheckpoints.push_back( *(*i) );
        }
    }
    const CORE::CDataNode* resumeNode = root.FindChild( "ingestResumes" );
    if ( GUCEF_NULL != resumeNode )
    {
        for ( CORE::CDataNode::const_iterator i = resumeNode->ConstBegin(); i != resumeNode->ConstEnd(); ++i )
        {
            const CORE::CString ingestId = (*i)->GetAttributeValueOrChildValueByName( "ingestId" ).AsString();
            if ( !ingestId.IsNULLOrEmpty() )
                m_ingestResumes[ ingestId ] = (*i)->GetAttributeValueOrChildValueByName( "attempts" ).AsUInt32( 0, true );
        }
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Took " << policies << " source policie(s) and " << adds << " download(s) to ingest back from the state file " << path );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::SaveServiceState( void )
{GUCEF_TRACE;

    if ( !m_stateKept )
        return;
    CORE::CDataNode root( "serviceState", GUCEF_DATATYPE_OBJECT );
    root.SetAttribute( "version", (UInt32) 1 );
    CORE::CDataNodeSerializableSettings serializerSettings;
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CDataNode* policies = root.AddChild( "policies", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<m_runtimePolicies.size(); ++p )
            m_runtimePolicies[ p ].Serialize( *policies->AddChild( "policy", GUCEF_DATATYPE_OBJECT ), serializerSettings );
        CORE::CDataNode* adds = root.AddChild( "addJobs", GUCEF_DATATYPE_ARRAY );
        for ( size_t a=0; a<m_addJobs.size(); ++a )
        {
            CORE::CDataNode* add = adds->AddChild( "addJob", GUCEF_DATATYPE_OBJECT );
            add->SetAttribute( "jobId", m_addJobs[ a ].jobId );
            add->SetAttribute( "keep", m_addJobs[ a ].keep );
            add->SetAttribute( "locationId", m_addJobs[ a ].locationId );
            add->SetAttribute( "ingestRequested", m_addJobs[ a ].ingestRequested );
        }
        CORE::CDataNode* profiles = root.AddChild( "syncProfiles", GUCEF_DATATYPE_ARRAY );
        for ( GUCEF::map< CORE::CString, CAssetLibrarySyncProfile >::const_iterator p = m_syncProfiles.begin(); p != m_syncProfiles.end(); ++p )
        {
            CORE::CDataNode* entry = profiles->AddChild( "syncProfile", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "storeId", (*p).first );
            (*p).second.Serialize( *entry->AddChild( "profile", GUCEF_DATATYPE_OBJECT ), serializerSettings );
        }
        CORE::CDataNode* syncJobs = root.AddChild( "syncJobs", GUCEF_DATATYPE_ARRAY );
        for ( GUCEF::map< CORE::CString, CORE::CDataNode >::const_iterator c = m_syncCheckpoints.begin(); c != m_syncCheckpoints.end(); ++c )
            syncJobs->AddChild( (*c).second );
        CORE::CDataNode* ledgers = root.AddChild( "syncLedgers", GUCEF_DATATYPE_ARRAY );
        for ( GUCEF::map< CORE::CString, CAssetLibrarySyncAdmission::TLedgerVector >::const_iterator l = m_syncLedgers.begin(); l != m_syncLedgers.end(); ++l )
        {
            if ( (*l).second.empty() )
                continue;
            CORE::CDataNode* ledger = ledgers->AddChild( "syncLedger", GUCEF_DATATYPE_OBJECT );
            ledger->SetAttribute( "storeId", (*l).first );
            CORE::CDataNode* entries = ledger->AddChild( "entries", GUCEF_DATATYPE_ARRAY );
            for ( size_t e=0; e<(*l).second.size(); ++e )
            {
                CORE::CDataNode* entry = entries->AddChild( "entry", GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "queuedMs", (*l).second[ e ].queuedMs );
                entry->SetAttribute( "bytes", (*l).second[ e ].bytes );
            }
        }
        CORE::CDataNode* resumes = root.AddChild( "ingestResumes", GUCEF_DATATYPE_ARRAY );
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator r = m_ingestResumes.begin(); r != m_ingestResumes.end(); ++r )
        {
            CORE::CDataNode* resume = resumes->AddChild( "ingestResume", GUCEF_DATATYPE_OBJECT );
            resume->SetAttribute( "ingestId", (*r).first );
            resume->SetAttribute( "attempts", (*r).second );
        }
        // the queue of the reprocessing: the jobs that wait or run (and those the close of the service stopped), with the
        // ones of the state file that are not restored yet
        CORE::CDataNode* reprocessJobs = root.AddChild( "reprocessJobs", GUCEF_DATATYPE_ARRAY );
        for ( size_t r=0; r<m_reprocessCheckpoints.size(); ++r )
            reprocessJobs->AddChild( m_reprocessCheckpoints[ r ] );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            const SPipelineJob& job = m_pipelineJobs[ i ];
            if ( !CAssetPipelineOperations::IsReprocess( job.request.operation ) || ( AssetJobStateIsFinal( job.state ) && !job.interrupted ) )
                continue;
            CORE::CDataNode* entry = reprocessJobs->AddChild( "reprocessJob", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "jobId", PipelineJobPrefix + job.key );
            entry->SetAttribute( "name", job.name );
            entry->SetAttribute( "createdAtMs", job.createdAtMs );
            entry->SetAttribute( "memoryMB", job.memoryMB );
            entry->SetAttribute( "locationId", job.locationId );
            entry->SetAttribute( "packId", job.packId );
            entry->SetAttribute( "wasRunning", job.dispatched );
            job.request.Serialize( *entry->AddChild( "request", GUCEF_DATATYPE_OBJECT ), serializerSettings );
        }
    }
    MT::CScopeMutex saveLock( m_stateLock );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = JoinVfsPath( CAssetStoreServiceConfig::StateVfsRoot, CAssetStoreServiceConfig::ServiceStateFileName );
    if ( !vfs.StoreAsFile( path, root, "json", true ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The state file " << path << " could not be saved" );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ResumePendingWork( void )
{GUCEF_TRACE;

    // the library syncs that did not end go on first: they follow the downloads and ingests that are taken up below
    RestoreSyncJobs();
    // the reprocessing jobs that waited or ran: they wait for their turn again
    RestoreReprocessJobs();
    // the staging folders of downloads that failed, were cancelled or were left behind (after the syncs, so theirs are known)
    SweepDownloadStaging();

    // the downloads of the queue file that finished and have no ingest that ran (the process ended before), and the add records
    // of downloads that are gone from the queue
    TAddJobVector adds;
    {
        MT::CScopeMutex lock( m_lock );
        adds = m_addJobs;
    }
    CORE::CString::StringSet staged;
    GetStagedIngestDownloads( staged );
    CORE::CString::StringSet gone;
    UInt32 ingests = 0;
    for ( size_t a=0; a<adds.size(); ++a )
    {
        CAssetStoreDownloadJob job;
        if ( !m_manager->GetJob( adds[ a ].jobId, job ) )
        {
            gone.insert( adds[ a ].jobId );
            continue;
        }
        if ( !adds[ a ].ingestRequested && ASSETDOWNLOAD_STATE_DONE == job.state )
        {
            if ( staged.end() != staged.find( job.jobId ) )
            {
                NoteDownloadIngested( job.jobId );      // it ran and stayed staged: resumed below, never ingested a second time
                continue;
            }
            IngestFinishedDownload( job, true );
            ++ingests;
        }
    }
    if ( !gone.empty() )
    {
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=m_addJobs.size(); i>0; --i )
                if ( gone.end() != gone.find( m_addJobs[ i-1 ].jobId ) )
                    m_addJobs.erase( m_addJobs.begin() + ( i - 1 ) );
        }
        SaveServiceState();
    }
    if ( ingests > 0 )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: " << ingests << " finished download(s) had no ingest run before the start, the ingest is started now" );

    // the ingests that stayed staged: resumed from the step that did not complete, a limited number of starts each
    if ( !m_config.resumeIngestsOnStart )
        return;
    CORE::CString::StringVector pending;
    m_store->GetPendingIngests( pending );
    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( GUCEF::map< CORE::CString, UInt32 >::iterator r = m_ingestResumes.begin(); r != m_ingestResumes.end(); )
        {
            bool stillPending = false;
            for ( size_t p=0; p<pending.size() && !stillPending; ++p )
                stillPending = pending[ p ] == (*r).first;
            if ( stillPending )
                ++r;
            else
            {
                m_ingestResumes.erase( r++ );
                changed = true;
            }
        }
    }
    CORE::CString::StringVector resumable;
    for ( size_t p=0; p<pending.size(); ++p )
    {
        UInt32 attempts = 0;
        {
            MT::CScopeMutex lock( m_lock );
            attempts = m_ingestResumes[ pending[ p ] ];
            if ( attempts < m_config.ingestResumeAttempts )
                m_ingestResumes[ pending[ p ] ] = attempts + 1;
        }
        changed = true;
        if ( attempts >= m_config.ingestResumeAttempts )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The staged ingest " << pending[ p ] << " was resumed by " << attempts << " start(s) already and is left as it is: resume it through the service" );
        }
        else
        {
            resumable.push_back( pending[ p ] );
        }
    }
    // the count is saved before the ingests run: an ingest that ends the process counts as an attempt
    if ( changed )
        SaveServiceState();
    for ( size_t r=0; r<resumable.size(); ++r )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Resumes the staged ingest " << resumable[ r ] );
        m_store->ResumeIngestAsync( resumable[ r ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteIngest( CORE::CICloneable* eventData, TAssetJobState state )
{GUCEF_TRACE;

    const CAssetIngestEventData* data = static_cast< const CAssetIngestEventData* >( eventData );
    if ( GUCEF_NULL == data || data->ingestId.IsNULLOrEmpty() )
        return;
    // the name of the pack when the store knows it by now, until then the start of the id of the ingest
    CORE::CString packTitle;
    CAssetPackRecord pack;
    if ( !data->packId.IsNULLOrEmpty() && IsCatalogueAvailable() && ASSETSTORE_STATUS_OK == m_store->GetPack( data->packId, pack ) && !pack.m_title.IsNULLOrEmpty() )
        packTitle = pack.m_title;
    {
        MT::CScopeMutex lock( m_lock );
        SIngest* ingest = GUCEF_NULL;
        for ( size_t i=0; i<m_ingests.size(); ++i )
            if ( m_ingests[ i ].ingestId == data->ingestId )
                ingest = &m_ingests[ i ];
        if ( GUCEF_NULL == ingest )
        {
            SIngest created;
            created.ingestId = data->ingestId;
            created.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            m_ingests.push_back( created );
            ingest = &m_ingests.back();
        }
        ingest->state = state;
        ingest->status = AssetStoreStatusFromString( data->status );
        ingest->step = data->step;
        ingest->message = data->message;
        ingest->updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        if ( !data->packId.IsNULLOrEmpty() )
            ingest->packId = data->packId;
        if ( !data->downloadJobId.IsNULLOrEmpty() )
            ingest->downloadJobId = data->downloadJobId;
        const TAssetIngestStep step = AssetIngestStepFromString( data->step );
        ingest->stepIndex = (UInt32) step > 0 ? (UInt32) step - 1 : 0;
        if ( !packTitle.IsNULLOrEmpty() )
            ingest->name = packTitle;
        if ( ingest->name.IsNULLOrEmpty() )
            ingest->name = "Ingest " + data->ingestId.SubstrToIndex( data->ingestId.Length() > 8 ? 8 : data->ingestId.Length(), true );
    }
    if ( !data->downloadJobId.IsNULLOrEmpty() )
        NoteDownloadIngested( data->downloadJobId );
    NotifyJobChanged( IngestJobPrefix + data->ingestId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnIngestProgress( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteIngest( eventData, ASSETJOB_STATE_RUNNING );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnIngestFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteIngest( eventData, ASSETJOB_STATE_DONE );
    const CAssetIngestEventData* data = static_cast< const CAssetIngestEventData* >( eventData );
    // a duplicate adds nothing to the catalogue
    if ( GUCEF_NULL != data && !data->packId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == AssetStoreStatusFromString( data->status ) )
    {
        RecordChange( ASSETCHANGE_PACK_ADDED, data->packId );

        // the index of the pack came with the ingest: said after the pack was added
        CAssetPackIndexInfo indexInfo;
        if ( ASSETSTORE_STATUS_OK == m_store->GetPackIndexInfo( data->packId, false, indexInfo ) )
            RecordChange( ASSETCHANGE_PACK_INDEX_UPDATED, data->packId );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnIngestFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteIngest( eventData, ASSETJOB_STATE_FAILED );
}

/*-------------------------------------------------------------------------*/

CLocalAssetStoreService::SConversion*
CLocalAssetStoreService::FindConversionOfEventLocked( const CORE::CString& jobId, const CORE::CString& packId )
{GUCEF_TRACE;

    // the job of the event, else the conversion that was started for the pack and has not seen an event yet
    for ( size_t i=0; i<m_conversions.size(); ++i )
        if ( !jobId.IsNULLOrEmpty() && m_conversions[ i ].jobId == jobId )
            return &m_conversions[ i ];
    for ( size_t i=m_conversions.size(); i>0; --i )
    {
        SConversion& conversion = m_conversions[ i - 1 ];
        if ( conversion.jobId.IsNULLOrEmpty() && conversion.packId == packId && !AssetJobStateIsFinal( conversion.state ) )
        {
            conversion.jobId = jobId;
            return &conversion;
        }
    }
    SConversion created;
    created.key = "cv" + CORE::ToString( ++m_conversionCounter );
    created.jobId = jobId;
    created.packId = packId;
    created.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    m_conversions.push_back( created );
    return &m_conversions.back();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteConversion( CORE::CICloneable* eventData, TAssetJobState state )
{GUCEF_TRACE;

    const CAssetConversionEventData* data = static_cast< const CAssetConversionEventData* >( eventData );
    if ( GUCEF_NULL == data || data->jobId.IsNULLOrEmpty() )
        return;
    if ( data->forIngest )
    {
        // the conversion step of an ingest: what the ingest says of itself
        bool changed = false;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_ingests.size(); ++i )
            {
                if ( m_ingests[ i ].ingestId == data->jobId && ASSETJOB_STATE_RUNNING == m_ingests[ i ].state )
                {
                    m_ingests[ i ].step = "convert";
                    m_ingests[ i ].message = data->message;
                    changed = true;
                }
            }
        }
        if ( changed )
            NotifyJobChanged( IngestJobPrefix + data->jobId );
        return;
    }
    const CORE::CString packName = GetPackName( data->packId );
    CORE::CString key;
    {
        MT::CScopeMutex lock( m_lock );
        SConversion* conversion = FindConversionOfEventLocked( data->jobId, data->packId );
        if ( conversion->name.IsNULLOrEmpty() )
            conversion->name = packName;
        conversion->state = state;
        if ( data->total > 0 )
        {
            conversion->done = data->done;
            conversion->total = data->total;
        }
        const TAssetStoreStatus status = AssetStoreStatusFromString( data->status );
        conversion->status = status;
        if ( ASSETJOB_STATE_FAILED == state && ASSETSTORE_STATUS_CANCELLED == status )
            conversion->state = ASSETJOB_STATE_CANCELLED;
        conversion->message = data->message;
        if ( ASSETJOB_STATE_DONE == state && ASSETSTORE_STATUS_REFUSED == status )
            conversion->message = "Refused: " + data->message;
        conversion->updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        key = conversion->key;
    }
    NotifyJobChanged( ConversionJobPrefix + key );
    if ( ASSETJOB_STATE_DONE == state )
        RecordChange( ASSETCHANGE_PACK_UPDATED, data->packId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnConversionProgress( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteConversion( eventData, ASSETJOB_STATE_RUNNING );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnConversionFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteConversion( eventData, ASSETJOB_STATE_DONE );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnConversionFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NoteConversion( eventData, ASSETJOB_STATE_FAILED );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartConversionJob( const CORE::CString& packId, CORE::CString& jobId, bool machineCaller )
{GUCEF_TRACE;

    SConversion conversion;
    conversion.packId = packId;
    conversion.name = GetPackName( packId );
    conversion.state = ASSETJOB_STATE_QUEUED;
    conversion.message = "Waiting for its turn";
    conversion.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    conversion.updatedAtMs = conversion.createdAtMs;
    {
        MT::CScopeMutex lock( m_lock );
        conversion.key = "cv" + CORE::ToString( ++m_conversionCounter );
        // registered before the task runs, so its first event finds it
        m_conversions.push_back( conversion );
    }
    CORE::CFutureResult future = m_store->ConvertPackAsync( packId, machineCaller );
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_conversions.size(); ++i )
        {
            if ( m_conversions[ i ].key != conversion.key )
                continue;
            if ( future.HasNoFuture() )
                m_conversions.erase( m_conversions.begin() + i );
            else
                m_conversions[ i ].future = future;
            break;
        }
    }
    if ( future.HasNoFuture() )
        return ASSETSTORE_STATUS_FAILED;
    jobId = ConversionJobPrefix + conversion.key;
    NotifyJobChanged( jobId );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RequestConversion( const CORE::CString& commandId, const CAssetConversionJobRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::RequestConversion, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( GUCEF_NULL == GetConverterHook() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The store has no converter", result );
    if ( !request.assetIds.empty() || !request.cookProfile.IsNULLOrEmpty() || !request.keep.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The conversion of a part of a pack, with another profile or another keep policy is not available in this version", result );
    if ( request.allPending )
    {
        CORE::CFutureResult future = m_store->ConvertPendingPacksAsync( request.machineCaller );
        if ( future.HasNoFuture() )
            return Refuse( ASSETSTORE_STATUS_FAILED, "The conversion could not be started", result );
        MT::CScopeMutex lock( m_lock );
        m_pendingConversions = future;
        result.status = ASSETSTORE_STATUS_OK;
    }
    else
    {
        if ( request.packId.IsNULLOrEmpty() )
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "No pack is given", result );
        result.status = StartConversionJob( request.packId, result.id, request.machineCaller );
        if ( ASSETSTORE_STATUS_OK != result.status )
            result.message = "The conversion could not be started";
        result.relatedId = request.packId;
    }
    RememberCommand( commandId, CAssetServiceOperations::RequestConversion, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunPipelineQuery( const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    if ( CAssetPipelineOperations::IsRender( request.operation ) )
        return RenderSheet( request, result );
    if ( CAssetPipelineOperations::ReprocessPlan == request.operation )
    {
        CORE::CString unavailable;
        const TAssetStoreStatus available = NeedCatalogue( unavailable );
        if ( ASSETSTORE_STATUS_OK != available )
        {
            result.status = available;
            result.message = unavailable;
            return result.status;
        }
        CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
        CAssetPackReprocessJob plan( *this, CORE::CString::Empty, spec, GUCEF_NULL );
        return plan.Plan( result );
    }
    if ( CAssetPipelineOperations::HarvestTemplates == request.operation )
        return AnswerHarvestTemplates( request, result );
    if ( CAssetPipelineOperations::IsJob( request.operation ) )
    {
        result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = "The operation " + request.operation + " is a job: it is started with StartPipelineJob()";
        return result.status;
    }
    if ( CAssetPipelineOperations::IsAppliedWrite( request.operation, request.apply, request.arguments ) )
    {
        result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = "A write is applied with ApplyPipelineChange()";
        return result.status;
    }
    CIAssetConverterHook* hook = GetConverterHook();
    if ( GUCEF_NULL == hook )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "The store has no converter";
        return result.status;
    }
    CAssetPipelineRequest stamped = StampLicenceBypass( request );
    if ( CAssetPipelineOperations::HarvestDecide == request.operation && !StampHarvestPaths( stamped, result.message ) )
    {
        result.status = ASSETSTORE_STATUS_UNAVAILABLE;
        return result.status;
    }
    return hook->RunPipelineOperation( stamped, GUCEF_NULL, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ApplyPipelineChange( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetServiceResult replay;
    if ( ReplayCommand( commandId, CAssetServiceOperations::ApplyPipelineChange, replay ) )
    {
        result.status = replay.status;
        result.message = replay.message;
        return result.status;
    }
    if ( !CAssetPipelineOperations::IsAppliedWrite( request.operation, true, request.arguments ) )
    {
        result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = "The operation " + request.operation + " writes nothing";
        return result.status;
    }
    CIAssetConverterHook* hook = GetConverterHook();
    if ( GUCEF_NULL == hook )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "The store has no converter";
        return result.status;
    }
    CAssetPipelineRequest apply = StampLicenceBypass( request );
    apply.apply = true;
    if ( CAssetPipelineOperations::HarvestDecide == request.operation && !StampHarvestPaths( apply, result.message ) )
    {
        result.status = ASSETSTORE_STATUS_UNAVAILABLE;
        return result.status;
    }
    const TAssetStoreStatus status = hook->RunPipelineOperation( apply, GUCEF_NULL, result );
    CAssetServiceResult outcome;
    outcome.status = status;
    outcome.message = result.message;
    RememberCommand( commandId, CAssetServiceOperations::ApplyPipelineChange, outcome );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartPipelineJob( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( CAssetPipelineOperations::RevisionApply == request.operation )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The job " + request.operation + " is started by PublishRevision() and SetCurrentRevision()", result );
    return QueuePipelineJob( commandId, request, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::QueuePipelineJob( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::StartPipelineJob, result ) )
        return result.status;
    if ( !CAssetPipelineOperations::IsJob( request.operation ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The operation " + request.operation + " is not a job", result );
    if ( CAssetPipelineOperations::SyncLibrary == request.operation )
        return StartSyncJob( commandId, request, result );
    if ( CAssetPipelineOperations::ScanStorage == request.operation )
        return StartStorageScanJob( commandId, request, result );
    if ( CAssetPipelineOperations::ConvertFile == request.operation && request.sourcePath.HasChar( ':' ) < 0 )
    {
        // a path of the VFS of the store (not a rooted path of the tools): the file is an asset of a pack, a member of an archive file
        // of the pack included, and its conversion is the reprocessing of that one asset
        CAssetPipelineRequest reprocessRequest;
        const TAssetStoreStatus resolved = MakeFileConversionRequest( request, reprocessRequest, result );
        reprocessRequest.machineCaller = request.machineCaller;
        if ( ASSETSTORE_STATUS_OK != resolved )
        {
            RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
            return resolved;
        }
        return StartPipelineJob( commandId, reprocessRequest, result );
    }
    CIAssetConverterHook* hook = GetConverterHook();
    const bool serviceJob = CAssetPipelineOperations::IsServiceJob( request.operation );
    const bool reprocess = CAssetPipelineOperations::IsReprocess( request.operation );
    CORE::CString reprocessName;
    UInt64 reprocessMemoryMB = 0;
    CORE::CString reprocessLocationId;
    CORE::CString reprocessPackId;
    if ( reprocess )
    {
        const TAssetStoreStatus admitted = AdmitReprocessJob( request, reprocessName, reprocessMemoryMB, reprocessLocationId, reprocessPackId, result );
        if ( ASSETSTORE_STATUS_OK != admitted )
        {
            RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
            return admitted;
        }
    }
    else
    if ( serviceJob )
    {
        // the index of the packs is a job of the service itself: it needs the catalogue, the converter only builds what is missing
        CORE::CString unavailable;
        const TAssetStoreStatus available = NeedCatalogue( unavailable );
        if ( ASSETSTORE_STATUS_OK != available )
            return Refuse( available, unavailable, result );
        // the harvest reads the skeletons and clips of the intermediate with the converter
        if ( CAssetPipelineOperations::HarvestClips == request.operation && ( GUCEF_NULL == hook || !hook->SupportsPipelineOperation( request.operation ) ) )
            return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The converter of the store does not harvest clips", result );
    }
    else
    {
        if ( GUCEF_NULL == hook )
            return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The store has no converter", result );
        if ( !hook->SupportsPipelineOperation( request.operation ) )
            return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The converter " + hook->GetName() + " does not carry out the operation \"" + request.operation + "\"", result );
    }

    SPipelineJob job;
    job.request = request;
    job.name = request.packId.IsNULLOrEmpty() ? ( serviceJob ? CORE::CString( "pack indexes" ) : request.sourcePath ) : request.packId;
    if ( CAssetPipelineOperations::HarvestClips == request.operation )
        job.name = "clip harvest";
    if ( CAssetPipelineOperations::Reclassify == request.operation )
        job.name = "reclassification";
    if ( CAssetPackProjectOperations::IsKnown( request.operation ) )
        job.name = request.arguments.GetAttributeValueOrChildValueByName( "project" ).AsString( CORE::CString::Empty, true );
    if ( reprocess && CAssetPipelineOperations::RevisionApply == request.operation )
        job.name = reprocessName;
    else
    if ( reprocess )
    {
        // the caller as the request says it (the host and the tools set it), and the steps it resolves to
        CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
        spec.machine = spec.machine || request.machineCaller;
        spec.ToRequest( job.request );
        job.request.machineCaller = request.machineCaller;
        job.name = reprocessName;
    }
    job.message = "Waiting for its turn";
    job.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    job.updatedAtMs = job.createdAtMs;
    // a reprocessing job waits in the list until DispatchReprocessJobs() admits it (a slot, its memory, its location): it holds
    // no thread of the pool while it waits
    job.dispatched = !reprocess;
    if ( reprocess )
    {
        job.memoryMB = reprocessMemoryMB;
        job.locationId = reprocessLocationId;
        job.packId = reprocessPackId;
        job.waitText = CAssetReprocessGuard::WaitText( CAssetReprocessGuard::START_WAIT_SLOT );
    }
    {
        MT::CScopeMutex lock( m_lock );
        job.key = "pj" + CORE::ToString( ++m_pipelineCounter );
        m_pipelineJobs.push_back( job );
    }
    result.id = PipelineJobPrefix + job.key;
    if ( reprocess )
    {
        // the queue of the reprocessing is kept over a restart; the job starts now when the guard admits it
        SaveServiceState();
        DispatchReprocessJobs();
        bool started = false;
        bool failed = false;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            {
                if ( m_pipelineJobs[ i ].key != job.key )
                    continue;
                started = m_pipelineJobs[ i ].dispatched;
                failed = ASSETJOB_STATE_FAILED == m_pipelineJobs[ i ].state;
                result.message = m_pipelineJobs[ i ].message;
            }
        }
        result.status = failed ? ASSETSTORE_STATUS_FAILED : ASSETSTORE_STATUS_OK;
        if ( started )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Started the reprocessing job " << result.id << ": " << job.name << " (" << CAssetReprocessRequest::FromRequest( job.request ).DescribeForAudit() << ")" );
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The reprocessing job " << result.id << " (" << job.name << ") waits: " << result.message );
        }
        NotifyJobChanged( result.id );
        RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
        return result.status;
    }
    if ( CAssetPackProjectOperations::IsJob( request.operation ) )
        EnsurePipelineWorkers();
    CAssetServiceCall call( CAssetServiceOperations::StartPipelineJob, commandId );
    CORE::CFutureResult future = QueueCall( call, job.key );
    if ( future.HasNoFuture() )
    {
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
                if ( m_pipelineJobs[ i ].key == job.key )
                {
                    m_pipelineJobs[ i ].state = ASSETJOB_STATE_FAILED;
                    m_pipelineJobs[ i ].status = ASSETSTORE_STATUS_FAILED;
                    m_pipelineJobs[ i ].message = "The job could not be queued";
                }
        }
        result.status = ASSETSTORE_STATUS_FAILED;
        result.message = "The job could not be queued";
    }
    else
        result.status = ASSETSTORE_STATUS_OK;
    NotifyJobChanged( result.id );
    RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::MakeFileConversionRequest( const CAssetPipelineRequest& request, CAssetPipelineRequest& reprocessRequest, CAssetServiceResult& result )
{GUCEF_TRACE;

    CORE::CString problem;
    const TAssetStoreStatus available = NeedCatalogue( problem );
    if ( ASSETSTORE_STATUS_OK != available )
        return Refuse( available, problem, result );
    if ( GUCEF_NULL == GetConverterHook() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The store has no converter", result );
    CAssetPackRecord pack;
    CORE::CString assetPath;
    if ( ASSETSTORE_STATUS_OK != m_store->FindPackOfVfsPath( request.sourcePath.ReplaceChar( '\\', '/' ), pack, assetPath ) || assetPath.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The file " + request.sourcePath + " is not inside a pack of the store: only a file of a pack, or a file inside an archive file of a pack, can be converted", result );
    CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
    spec.operation = CAssetPipelineOperations::AssetRegenerateIntermediate;
    spec.packId = pack.m_packId;
    spec.assets.clear();
    spec.assets.push_back( assetPath );
    spec.cook = true;
    reprocessRequest = request;
    spec.ToRequest( reprocessRequest );
    reprocessRequest.operation = spec.operation;
    reprocessRequest.packId = pack.m_packId;
    reprocessRequest.sourcePath = request.sourcePath;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalAssetStoreService::CountUnfinishedReprocessJobs( void ) const
{GUCEF_TRACE;

    UInt32 queued = 0;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
    {
        const SPipelineJob& other = m_pipelineJobs[ i ];
        if ( CAssetPipelineOperations::IsReprocess( other.request.operation ) && !AssetJobStateIsFinal( other.state ) )
            ++queued;
    }
    return queued;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::AdmitReprocessJob( const CAssetPipelineRequest& request, CORE::CString& name, UInt64& memoryMB, CORE::CString& locationId, CORE::CString& packId, CAssetServiceResult& result )
{GUCEF_TRACE;

    CORE::CString problem;
    const TAssetStoreStatus available = NeedCatalogue( problem );
    if ( ASSETSTORE_STATUS_OK != available )
        return Refuse( available, problem, result );
    CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
    if ( !spec.IsValid( problem ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, problem, result );
    if ( spec.packId.IsNULLOrEmpty() && !spec.storeAssetIds.empty() )
    {
        CAssetRecord asset;
        if ( ASSETSTORE_STATUS_OK == GetAsset( spec.storeAssetIds[ 0 ], asset ) )
            spec.packId = asset.m_packId;
    }
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != m_store->GetPack( spec.packId, pack ) )
        return Refuse( ASSETSTORE_STATUS_NOT_FOUND, "There is no pack " + spec.packId + " in the catalogue", result );
    const bool needsConverter = spec.HasStep( CAssetReprocessRequest::StepIntermediate ) || spec.HasStep( CAssetReprocessRequest::StepTarget );
    if ( needsConverter && GUCEF_NULL == GetConverterHook() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The store has no converter", result );

    // the jobs of one pack run one at a time: another job of the pack that waits or runs does not refuse this one, it waits for the
    // pack in the list of the jobs (DispatchReprocessJobs())
    const UInt32 queued = CountUnfinishedReprocessJobs();
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    if ( !m_reprocessGuard.Admit( spec.packId, spec.machine, !spec.machine, queued, (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), status, problem,
                                  CAssetPipelineOperations::RevisionApply == request.operation ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The reprocessing of pack " << spec.packId << " by " << spec.caller << " is refused: " << problem );
        return Refuse( status, problem, result );
    }
    name = spec.operation + " " + spec.packId + ( pack.m_title.IsNULLOrEmpty() ? CORE::CString::Empty : " \"" + pack.m_title + "\"" );
    result.relatedId = spec.packId;

    // what the job is estimated to need while it runs: memory when a step converts (the largest asset of the pack tells how
    // much an importer may hold), and the storage location its staging writes to
    const bool converts = needsConverter || ( spec.HasStep( CAssetReprocessRequest::StepRedownload ) && spec.thenConvert );
    UInt64 largest = 0;
    if ( converts )
    {
        TAssetRecordVector assets;
        if ( ASSETSTORE_STATUS_OK == m_store->GetAssets( spec.packId, assets ) )
            for ( size_t a=0; a<assets.size(); ++a )
                if ( assets[ a ].m_sizeBytes > 0 && (UInt64) assets[ a ].m_sizeBytes > largest )
                    largest = (UInt64) assets[ a ].m_sizeBytes;
        if ( 0 == largest && pack.m_sizeBytes > 0 )
            largest = (UInt64) pack.m_sizeBytes;
    }
    memoryMB = CAssetReprocessBudget::EstimateJobMemoryMB( m_reprocessGuard.GetSettings(), converts, largest );
    locationId = pack.m_locationId;
    packId = spec.packId;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunReprocessJob( const CORE::CString& key, const CAssetPipelineRequest& request, UInt32 slot, UInt32 threads,
                                          CIAssetConversionObserver* observer, CAssetServiceDocument& document )
{GUCEF_TRACE;

    if ( CAssetPipelineOperations::RevisionApply == request.operation )
    {
        CAssetRevisionJob revisionJob( *this, PipelineJobPrefix + key, request, observer );
        if ( slot > 0 )
            revisionJob.SetThreadShare( threads, GetReprocessThreadPoolName( slot ) );
        return revisionJob.Run( document );
    }
    CAssetPackReprocessJob job( *this, PipelineJobPrefix + key, CAssetReprocessRequest::FromRequest( request ), observer );
    // the converter run of the job uses its share of the threads on a pool of its slot: no other run queues tasks there
    if ( slot > 0 )
        job.SetThreadShare( threads, GetReprocessThreadPoolName( slot ) );
    return job.Run( document );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetReprocessThreadPoolName( UInt32 slot ) const
{GUCEF_TRACE;

    return m_config.threadPoolName + ".reprocess" + CORE::ToString( slot );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsPackHeldLocked( size_t index ) const
{GUCEF_TRACE;

    const SPipelineJob& job = m_pipelineJobs[ index ];
    if ( job.packId.IsNULLOrEmpty() )
        return false;
    if ( m_scanHeldPacks.end() != m_scanHeldPacks.find( job.packId ) )
        return true;
    for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
    {
        const SPipelineJob& other = m_pipelineJobs[ i ];
        if ( i == index || other.packId != job.packId || AssetJobStateIsFinal( other.state ) || !CAssetPipelineOperations::IsReprocess( other.request.operation ) )
            continue;
        if ( other.dispatched || i < index )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::DispatchReprocessJobs( void )
{GUCEF_TRACE;

    CORE::CString::StringVector started;
    CORE::CString::StringVector changed;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_closing )
            return;
        bool heldUp = false;
        CORE::CString heldUpText;
        CORE::CString heldUpReason;
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            SPipelineJob& job = m_pipelineJobs[ i ];
            if ( job.dispatched || AssetJobStateIsFinal( job.state ) || !CAssetPipelineOperations::IsReprocess( job.request.operation ) )
                continue;
            const CORE::CString before = job.waitText + "|" + job.message;
            if ( job.source.IsCancellationRequested() )
            {
                job.dispatched = true;
                job.state = ASSETJOB_STATE_CANCELLED;
                job.status = ASSETSTORE_STATUS_CANCELLED;
                job.message = "Cancelled before it started";
                job.waitText.Clear();
                job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
                changed.push_back( job.key );
                continue;
            }
            if ( IsPackHeldLocked( i ) )
            {
                // a job of the same pack runs or is ahead of this one: the jobs of a pack run one at a time in the order they were
                // started. It waits for the pack only, it holds nobody else up, and the jobs of other packs start beside it
                job.waitText = CAssetReprocessGuard::WaitText( CAssetReprocessGuard::START_WAIT_PACK );
                job.message = "Another job of the pack " + job.packId + " runs or is ahead of it: it starts when that one has ended";
            }
            else
            if ( heldUp )
            {
                // an earlier job waits for a slot or for memory: this one waits behind it
                job.waitText = heldUpText;
                job.message = heldUpReason;
            }
            else
            {
                UInt32 slot = 0;
                UInt32 threads = 0;
                CORE::CString reason;
                const CAssetReprocessGuard::EStartOutcome outcome = m_reprocessGuard.TryStart( job.memoryMB, job.locationId, slot, threads, reason );
                if ( CAssetReprocessGuard::START_OK == outcome )
                {
                    job.dispatched = true;
                    job.slot = slot;
                    job.threads = threads;
                    job.waitText.Clear();
                    job.message = "Starting with " + CORE::ToString( threads ) + " converter thread(s)" +
                                  ( job.memoryMB > 0 ? ", estimated at " + CORE::ToString( job.memoryMB ) + " MB" : CORE::CString::Empty );
                    job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
                    started.push_back( job.key );
                    continue;
                }
                job.waitText = CAssetReprocessGuard::WaitText( outcome );
                job.message = reason;
                if ( CAssetReprocessGuard::START_WAIT_LOCATION != outcome )
                {
                    heldUp = true;
                    heldUpText = job.waitText;
                    heldUpReason = reason + " (an earlier job waits)";
                }
            }
            if ( before != job.waitText + "|" + job.message )
            {
                job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
                changed.push_back( job.key );
            }
        }
    }
    if ( !started.empty() )
    {
        EnsurePipelineWorkers();
    }
    for ( size_t s=0; s<started.size(); ++s )
    {
        CAssetServiceCall call( CAssetServiceOperations::StartPipelineJob );
        if ( QueueCall( call, started[ s ] ).HasNoFuture() )
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
                if ( m_pipelineJobs[ i ].key == started[ s ] )
                {
                    m_reprocessGuard.Finish( m_pipelineJobs[ i ].slot );
                    m_pipelineJobs[ i ].slot = 0;
                    m_pipelineJobs[ i ].state = ASSETJOB_STATE_FAILED;
                    m_pipelineJobs[ i ].status = ASSETSTORE_STATUS_FAILED;
                    m_pipelineJobs[ i ].message = "The job could not be queued";
                }
        }
        NotifyJobChanged( PipelineJobPrefix + started[ s ] );
    }
    for ( size_t c=0; c<changed.size(); ++c )
        NotifyJobChanged( PipelineJobPrefix + changed[ c ] );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::EnsurePipelineWorkers( void )
{GUCEF_TRACE;

    // each reprocessing that runs needs a thread of the pool of the service, beside the one the other calls use. So does each job
    // of a pack project: it waits on its thread for the reprocessing of the sources it needs, which would not start without one
    UInt32 workers = m_reprocessGuard.GetRunning() + 1;
    {
        MT::CScopeMutex lock( m_lock );
        bool hasProjectJob = false;
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            if ( !CAssetPackProjectOperations::IsJob( m_pipelineJobs[ i ].request.operation ) || AssetJobStateIsFinal( m_pipelineJobs[ i ].state ) )
                continue;
            hasProjectJob = true;
            ++workers;
        }
        if ( hasProjectJob && 0 == m_reprocessGuard.GetRunning() )
            ++workers;
    }
    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_config.threadPoolName );
    if ( !threadPool.IsNULL() && threadPool->GetDesiredMinNrOfWorkerThreads() < workers )
        threadPool->SetDesiredMinNrOfWorkerThreads( workers );
}

/*-------------------------------------------------------------------------*/

CAssetLibrarySyncJob*
CLocalAssetStoreService::FindSyncJobLocked( const CORE::CString& key ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, CAssetLibrarySyncJob* >::const_iterator i = m_syncJobs.find( key );
    return i == m_syncJobs.end() ? GUCEF_NULL : (*i).second;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartSyncJob( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    CORE::CString unavailable;
    const TAssetStoreStatus available = NeedCatalogue( unavailable );
    if ( ASSETSTORE_STATUS_OK != available )
        return Refuse( available, unavailable, result );
    CAssetLibrarySyncSpec spec = CAssetLibrarySyncSpec::FromRequest( request );
    if ( spec.useStoreProfile )
    {
        // the profile the service keeps for the store; the job carries it from here on, so a restart runs with the same one
        spec.profile = GetStoredSyncProfile( spec.storeId );
        spec.useStoreProfile = false;
    }
    CORE::CString problem;
    if ( !spec.IsValid( problem ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, problem, result );
    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( spec.storeId, provider ) )
        return Refuse( ASSETSTORE_STATUS_NOT_FOUND, "There is no store " + spec.storeId, result );

    SPipelineJob job;
    job.request = request;
    job.request.storeId = spec.storeId;
    job.name = ( spec.IsPlanOnly() ? "Library plan of " : "Library sync of " ) + provider->GetDisplayName();
    job.state = ASSETJOB_STATE_RUNNING;
    job.message.Clear();
    job.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    job.updatedAtMs = job.createdAtMs;
    CAssetLibrarySyncJob* syncJob = GUCEF_NULL;
    CORE::CString runningKey;
    {
        MT::CScopeMutex lock( m_lock );
        // one sync of a store at a time: the key of the one that runs is the answer
        for ( size_t i=0; i<m_pipelineJobs.size() && runningKey.IsNULLOrEmpty(); ++i )
        {
            const SPipelineJob& other = m_pipelineJobs[ i ];
            if ( CAssetPipelineOperations::SyncLibrary == other.request.operation && spec.storeId == other.request.storeId && !AssetJobStateIsFinal( other.state ) )
                runningKey = other.key;
        }
        if ( runningKey.IsNULLOrEmpty() )
        {
            job.key = "pj" + CORE::ToString( ++m_pipelineCounter );
            syncJob = GUCEF_NEW CAssetLibrarySyncJob( *this, PipelineJobPrefix + job.key, spec );
            m_syncJobs[ job.key ] = syncJob;
            m_pipelineJobs.push_back( job );
        }
    }
    if ( !runningKey.IsNULLOrEmpty() )
    {
        result.id = PipelineJobPrefix + runningKey;
        result.relatedId = result.id;
        result.status = ASSETSTORE_STATUS_ALREADY_EXISTS;
        result.message = "A sync of the store " + spec.storeId + " runs already: " + result.id;
        RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
        return result.status;
    }
    TEventCallback changedCallback( this, &CLocalAssetStoreService::OnSyncJobChanged );
    SubscribeTo( syncJob, CAssetLibrarySyncJob::SyncJobChangedEvent, changedCallback );

    // a run uses the stored plan of the store when it is young enough and made with the same plan members; it says which it does
    CORE::CString planNote;
    if ( spec.IsPlanOnly() )
    {
        planNote = "planning: the library is listed; the details of the items whose library entry did not change come from the cache";
    }
    else
    {
        CORE::CDataNode storedPlan;
        Int64 ageMs = 0;
        CORE::CString reason;
        if ( !LoadStoredSyncPlan( spec.storeId, storedPlan ) )
            reason = m_stateKept ? "no plan of the store is kept" : "the service keeps no state";
        else
        if ( CAssetLibrarySyncPlanner::IsStoredPlanUsable( storedPlan, spec, (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), ageMs, reason ) )
        {
            planNote = "using the plan of " + CAssetLibrarySyncPlanner::DescribeAge( ageMs ) + " ago (" + storedPlan.GetAttributeValueOrChildValueByName( "listed" ).AsString() + " items)";
            syncJob->UseStoredPlan( storedPlan );
        }
        if ( planNote.IsNULLOrEmpty() )
            planNote = "planning first (" + reason + ")";
    }
    syncJob->SetPlanNote( planNote );
    result.id = PipelineJobPrefix + job.key;
    result.status = syncJob->Start( problem );
    if ( ASSETSTORE_STATUS_OK != result.status )
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == job.key )
            {
                m_pipelineJobs[ i ].state = ASSETJOB_STATE_FAILED;
                m_pipelineJobs[ i ].status = result.status;
                m_pipelineJobs[ i ].message = problem;
            }
        result.message = problem;
    }
    else
    {
        result.message = planNote;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Started the " << ( spec.IsPlanOnly() ? "plan" : "sync" ) << " of the library of store " << spec.storeId << " as job " << result.id << ": " << planNote );
    NotifyJobChanged( result.id );
    RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

CAssetLibrarySyncProfile
CLocalAssetStoreService::GetStoredSyncProfile( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    GUCEF::map< CORE::CString, CAssetLibrarySyncProfile >::const_iterator i = m_syncProfiles.find( storeId.Lowercase() );
    return i == m_syncProfiles.end() ? CAssetLibrarySyncProfile() : (*i).second;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetSyncMarks( const CORE::CString& storeId, const CORE::CString& pageToken, UInt32 maxEntries, CAssetSyncMarkPage& result )
{GUCEF_TRACE;

    result.Clear();
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( storeId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    if ( !m_store->GetSyncStore().IsAvailable() )
        return ASSETSTORE_STATUS_UNSUPPORTED;
    TAssetSyncMarkVector marks;
    status = m_store->GetSyncStore().GetMarks( storeId.Lowercase(), marks );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    FillPage( marks, pageToken, maxEntries, result );
    result.revision = GetCatalogueRevision();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetSyncMarks( const CORE::CString& commandId, const CORE::CString& storeId, const CAssetSyncMarkPage& marks, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetSyncMarks, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( !m_store->GetSyncStore().IsAvailable() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "The catalogue has no tables of the library sync (schema version 5)", result );
    const CORE::CString defaultStoreId = storeId.Lowercase();
    // everything is checked before anything is written: a call either applies all of its marks or none
    for ( size_t i=0; i<marks.entries.size(); ++i )
    {
        const CAssetSyncMark& entry = marks.entries[ i ];
        if ( entry.itemId.IsNULLOrEmpty() || ( entry.sourceId.IsNULLOrEmpty() && defaultStoreId.IsNULLOrEmpty() ) )
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A mark names no store or no item", result );
        if ( !entry.mark.IsNULLOrEmpty() && CAssetSyncMark::Ignore != entry.mark && CAssetSyncMark::Pin != entry.mark )
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The mark \"" + entry.mark + "\" is not known: ignore, pin, or none to remove one", result );
    }
    UInt32 set = 0;
    UInt32 removed = 0;
    const Int64 now = (Int64) (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    status = ASSETSTORE_STATUS_OK;
    for ( size_t i=0; i<marks.entries.size() && ASSETSTORE_STATUS_OK == status; ++i )
    {
        CAssetSyncMark mark = marks.entries[ i ];
        mark.sourceId = mark.sourceId.IsNULLOrEmpty() ? defaultStoreId : mark.sourceId.Lowercase();
        if ( mark.mark.IsNULLOrEmpty() )
        {
            status = m_store->GetSyncStore().RemoveMark( mark.sourceId, mark.itemId );
            if ( ASSETSTORE_STATUS_NOT_FOUND == status )
                status = ASSETSTORE_STATUS_OK;
            else
            if ( ASSETSTORE_STATUS_OK == status )
                ++removed;
        }
        else
        {
            if ( 0 == mark.markedMs )
                mark.markedMs = now;
            status = m_store->GetSyncStore().SetMark( mark );
            if ( ASSETSTORE_STATUS_OK == status )
                ++set;
        }
    }
    result.status = status;
    result.id = defaultStoreId;
    result.message = ASSETSTORE_STATUS_OK == status ? CORE::ToString( set ) + " mark(s) set, " + CORE::ToString( removed ) + " removed"
                                                    : "The marks could not all be written: " + m_store->GetLastErrorMessage();
    result.revision = GetCatalogueRevision();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Sync marks of store " << defaultStoreId << ": " << result.message );
    RememberCommand( commandId, CAssetServiceOperations::SetSyncMarks, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetSyncProfile( const CORE::CString& storeId, CAssetLibrarySyncProfile& result )
{GUCEF_TRACE;

    result = CAssetLibrarySyncProfile();
    if ( storeId.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    result = GetStoredSyncProfile( storeId );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetSyncProfile( const CORE::CString& commandId, const CORE::CString& storeId, const CAssetLibrarySyncProfile& profile, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetSyncProfile, result ) )
        return result.status;
    if ( storeId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The profile names no store", result );
    CORE::CString problem;
    if ( !profile.IsValid( problem ) )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, problem, result );
    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( storeId, provider ) )
        return Refuse( ASSETSTORE_STATUS_NOT_FOUND, "There is no store " + storeId, result );
    const CORE::CString key = storeId.Lowercase();
    {
        MT::CScopeMutex lock( m_lock );
        m_syncProfiles[ key ] = profile;
    }
    SaveServiceState();
    UpdateSyncSchedules();
    result.status = ASSETSTORE_STATUS_OK;
    result.id = key;
    result.message = "The sync profile of store " + key + " is set";
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: " << result.message << ( profile.m_enabled ? " (enabled)" : " (not enabled)" ) );
    RememberCommand( commandId, CAssetServiceOperations::SetSyncProfile, result );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteSyncCheckpoint( const CORE::CString& jobId, const CORE::CString& storeId, const CORE::CDataNode& checkpoint, const CAssetLibrarySyncAdmission::TLedgerVector& ledger )
{GUCEF_TRACE;

    if ( !m_stateKept )
        return;
    {
        MT::CScopeMutex lock( m_lock );
        m_syncCheckpoints[ jobId.CutChars( PipelineJobPrefix.Length(), true ) ] = checkpoint;
        m_syncLedgers[ storeId ] = ledger;
    }
    SaveServiceState();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteSyncEnded( const CORE::CString& jobId, const CORE::CString& storeId, const CAssetLibrarySyncAdmission::TLedgerVector& ledger )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_syncCheckpoints.erase( jobId.CutChars( PipelineJobPrefix.Length(), true ) );
        m_syncLedgers[ storeId ] = ledger;
    }
    // what the downloads of the store left behind in the staging areas
    SweepDownloadStaging();
    if ( !m_stateKept )
        return;
    const CORE::CString worklist = GetSyncWorklistPath( jobId );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !worklist.IsNULLOrEmpty() && vfs.FileExists( worklist ) )
        vfs.DeleteFile( worklist, true );
    SaveServiceState();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteSyncLedger( const CORE::CString& storeId, const CAssetLibrarySyncAdmission::TLedgerVector& ledger )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_syncLedgers[ storeId ] = ledger;
    }
    if ( m_stateKept )
        SaveServiceState();
}

/*-------------------------------------------------------------------------*/

CAssetReprocessGuard&
CLocalAssetStoreService::GetReprocessGuard( void )
{GUCEF_TRACE;

    return m_reprocessGuard;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ApplyReprocessSettings( const CAssetReprocessSettings& settings )
{GUCEF_TRACE;

    m_reprocessGuard.Configure( settings );
    {
        MT::CScopeMutex lock( m_lock );
        m_config.reprocess = settings;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The settings of the reprocessing changed: " << m_reprocessGuard.GetBudget().DescribeText() );
    // a higher limit starts the jobs that wait at once; a lower one starts none until the running jobs are below it
    DispatchReprocessJobs();
}

/*-------------------------------------------------------------------------*/

CAssetReprocessSettings
CLocalAssetStoreService::GetReprocessSettings( void ) const
{GUCEF_TRACE;

    return m_reprocessGuard.GetSettings();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::GetReprocessSettings( CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    settings.Clear();
    settings.SetName( "reprocess" );
    settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings serializerSettings;
    m_reprocessGuard.GetSettings().Serialize( settings, serializerSettings );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetReprocessSettings( const CORE::CDataNode& changes, CORE::CString::StringMap& errors )
{GUCEF_TRACE;

    CAssetReprocessSettings settings = m_reprocessGuard.GetSettings();
    if ( !settings.ApplyChanges( changes, errors ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: A change of the settings of the reprocessing is refused: " << (UInt32) errors.size() << " key(s) are not valid" );
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    ApplyReprocessSettings( settings );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

const CAssetSettingsRegistry&
CLocalAssetStoreService::GetSettingsRegistry( void ) const
{GUCEF_TRACE;

    return m_settingsRegistry;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::GetSettingValue( const CORE::CString& key, CORE::CString& value ) const
{GUCEF_TRACE;

    CAssetStoreServiceConfig config;
    {
        MT::CScopeMutex lock( m_lock );
        config = m_config;
    }
    CORE::CString::StringMap values;
    CAssetStoreServiceConfigSettings::ReadValues( m_settingsRegistry, config, values );
    CORE::CString::StringMap::const_iterator i = values.find( key );
    if ( i == values.end() )
        return false;
    value = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetSettingsRefusal( const CAssetSettingsRequest& request ) const
{GUCEF_TRACE;

    // the site administrator (the admin command line, a caller in this process without a host) may always change them
    if ( !request.remoteClient )
        return CORE::CString::Empty;
    if ( !request.mayChange )
        return "the settings of the service are changed by the devices with the owner role";
    bool allowed = true;
    {
        MT::CScopeMutex lock( m_lock );
        allowed = m_config.allowSettingsChanges;
    }
    if ( !allowed )
        return "settings changes by clients are switched off on this server";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::DescribeSettings( const CAssetSettingsRequest& request, CAssetSettingsDescription& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetStoreServiceConfig config;
    {
        MT::CScopeMutex lock( m_lock );
        config = m_config;
    }
    CORE::CString::StringMap effective;
    CAssetStoreServiceConfigSettings::ReadValues( m_settingsRegistry, config, effective );
    const CORE::CString::StringMap overrides = m_settingOverrides.GetOverrides();
    result.changesAllowed = config.allowSettingsChanges;
    result.callerMayChange = !request.remoteClient || request.mayChange;
    result.changeRefusal = GetSettingsRefusal( request );
    result.canChange = result.changeRefusal.IsNULLOrEmpty();
    result.persistent = m_settingOverrides.IsPersistent();
    {
        MT::CScopeMutex settingsLock( m_settingsLock );
        result.revision = m_settingsRevision;
    }
    const CAssetSettingsRegistry::TDescriptorVector& descriptors = m_settingsRegistry.GetDescriptors();
    for ( size_t d=0; d<descriptors.size(); ++d )
    {
        const CAssetSettingDescriptor& descriptor = descriptors[ d ];
        // the values that are owner-only-read are not described to a caller that may not read them
        if ( !descriptor.IsPublic() && !request.fullRead )
            continue;
        CAssetSettingState state;
        state.descriptor = descriptor;
        state.value = effective[ descriptor.key ];
        CORE::CString::StringMap::const_iterator site = m_siteSettingValues.find( descriptor.key );
        state.siteValue = site != m_siteSettingValues.end() ? (*site).second : descriptor.defaultValue;
        CORE::CString::StringMap::const_iterator overridden = overrides.find( descriptor.key );
        const CORE::CString target = overridden != overrides.end() ? (*overridden).second : state.siteValue;
        if ( overridden != overrides.end() )
            state.source = CAssetSettingState::SourceOverridden;
        else
            state.source = state.siteValue == descriptor.defaultValue ? CAssetSettingState::SourceDefault : CAssetSettingState::SourceSite;
        if ( target != state.value )
        {
            state.hasPendingValue = true;
            state.pendingValue = target;
        }
        result.entries.push_back( state );
    }
    result.status = ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetSettings( const CORE::CString& commandId, const CAssetSettingsRequest& request, CAssetSettingsChangeResult& result )
{GUCEF_TRACE;

    return ChangeSettings( false, commandId, request, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ResetSettings( const CORE::CString& commandId, const CAssetSettingsRequest& request, CAssetSettingsChangeResult& result )
{GUCEF_TRACE;

    return ChangeSettings( true, commandId, request, result );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::AuditSettingsRefusal( const CAssetSettingsRequest& request, const CORE::CString& operation, const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex settingsLock( m_settingsLock );
    CORE::CString::StringVector keys = request.keys;
    for ( CORE::CString::StringMap::const_iterator v = request.values.begin(); v != request.values.end(); ++v )
        keys.push_back( (*v).first );
    if ( keys.empty() )
        keys.push_back( CORE::CString::Empty );
    for ( size_t k=0; k<keys.size(); ++k )
    {
        // the value asked for, of a public setting only
        const CAssetSettingDescriptor* descriptor = m_settingsRegistry.Find( keys[ k ] );
        CORE::CString::StringMap::const_iterator asked = request.values.find( keys[ k ] );
        const CORE::CString value = GUCEF_NULL != descriptor && descriptor->IsPublic() && asked != request.values.end() ? (*asked).second : CORE::CString::Empty;
        WriteSettingsAudit( "settings-refused", request, keys[ k ], CORE::CString::Empty, value, operation + ": " + reason );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::WriteSettingsAudit( const CORE::CString& event, const CAssetSettingsRequest& request, const CORE::CString& key,
                                             const CORE::CString& oldValue, const CORE::CString& newValue, const CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString caller = request.caller.IsNULLOrEmpty() ? CORE::CString( "local" ) : request.caller;
    CORE::CDataNode entry( "entry", GUCEF_DATATYPE_OBJECT );
    entry.SetAttribute( "timeMs", (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() );
    entry.SetAttribute( "event", event );
    entry.SetAttribute( "caller", caller );
    entry.SetAttribute( "callerName", request.callerName );
    entry.SetAttribute( "origin", request.remoteClient ? "remote client" : "site administrator" );
    entry.SetAttribute( "key", key );
    entry.SetAttribute( "oldValue", oldValue );
    entry.SetAttribute( "newValue", newValue );
    entry.SetAttribute( "reason", reason );
    m_settingOverrides.AddAuditEntry( entry );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: settings audit: " << event << " of \"" << key << "\" by " << caller << " (" << request.callerName << ")"
               << ( oldValue.IsNULLOrEmpty() && newValue.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"" + oldValue + "\" to \"" + newValue + "\"" )
               << ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason ) );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ChangeSettings( bool reset, const CORE::CString& commandId, const CAssetSettingsRequest& request, CAssetSettingsChangeResult& result )
{GUCEF_TRACE;

    static const UInt32 SettingsCommandCapacity = 256;
    const CORE::CString operation = reset ? CAssetServiceOperations::ResetSettings : CAssetServiceOperations::SetSettings;
    result.Clear();
    result.operation = reset ? "reset" : "set";
    result.caller = request.caller;
    result.callerName = request.callerName;

    // one change at a time: checked, saved, applied, audited and announced as a whole
    MT::CScopeMutex settingsLock( m_settingsLock );
    if ( !commandId.IsNULLOrEmpty() )
    {
        GUCEF::map< CORE::CString, CAssetSettingsChangeResult >::const_iterator known = m_settingsCommands.find( operation + "\n" + commandId );
        if ( known != m_settingsCommands.end() )
        {
            result = (*known).second;
            result.replayed = true;
            return result.status;
        }
        if ( m_settingsCommands.end() != m_settingsCommands.find( ( reset ? CAssetServiceOperations::SetSettings : CAssetServiceOperations::ResetSettings ) + "\n" + commandId ) )
        {
            result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            result.message = "The command id " + commandId + " was used for another operation already";
            return result.status;
        }
    }

    const CORE::CString refusal = GetSettingsRefusal( request );
    if ( !refusal.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: a change of the settings by " << request.caller << " is refused: " << refusal );
        result.status = ASSETSTORE_STATUS_REFUSED;
        result.message = refusal;
        AuditSettingsRefusal( request, operation, refusal );
    }
    else
    {
        // every key and value is checked before anything changes
        CORE::CString::StringMap normalized;
        if ( reset )
        {
            for ( size_t k=0; k<request.keys.size(); ++k )
            {
                if ( GUCEF_NULL == m_settingsRegistry.Find( request.keys[ k ] ) )
                    result.errors[ request.keys[ k ] ] = "not a setting of this service";
                else
                {
                    CORE::CString::StringMap::const_iterator site = m_siteSettingValues.find( request.keys[ k ] );
                    normalized[ request.keys[ k ] ] = site != m_siteSettingValues.end() ? (*site).second : m_settingsRegistry.Find( request.keys[ k ] )->defaultValue;
                }
            }
        }
        else
        {
            for ( CORE::CString::StringMap::const_iterator v = request.values.begin(); v != request.values.end(); ++v )
            {
                CORE::CString value;
                CORE::CString problem;
                if ( !m_settingsRegistry.Normalize( (*v).first, (*v).second, value, problem ) )
                    result.errors[ (*v).first ] = problem;
                else
                if ( !CheckSettingMeaning( (*v).first, value, problem ) )
                    result.errors[ (*v).first ] = problem;
                else
                    normalized[ (*v).first ] = value;
            }
        }
        if ( normalized.empty() && result.errors.empty() )
        {
            result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            result.message = reset ? "No setting was named" : "No setting was given";
        }
        else
        if ( !result.errors.empty() )
        {
            result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            result.message = "Nothing was changed: " + CORE::ToString( (UInt32) result.errors.size() ) + " setting(s) are not valid";
            for ( CORE::CString::StringMap::const_iterator e = result.errors.begin(); e != result.errors.end(); ++e )
                result.message += "; " + (*e).first + ": " + (*e).second;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: a change of the settings by " << request.caller << " is not valid: " << result.message );
        }
        else
        {
            // what changes: the value a key has before is its override, else its site value; a live one also has to be in effect
            const CORE::CString::StringMap overrides = m_settingOverrides.GetOverrides();
            CAssetStoreServiceConfig config;
            {
                MT::CScopeMutex lock( m_lock );
                config = m_config;
            }
            CORE::CString::StringMap effective;
            CAssetStoreServiceConfigSettings::ReadValues( m_settingsRegistry, config, effective );
            CORE::CString::StringMap newOverrides = overrides;
            CORE::CString::StringMap live;
            UInt32 changed = 0;
            for ( CORE::CString::StringMap::const_iterator n = normalized.begin(); n != normalized.end(); ++n )
            {
                const CAssetSettingDescriptor& descriptor = *m_settingsRegistry.Find( (*n).first );
                CORE::CString::StringMap::const_iterator overridden = overrides.find( (*n).first );
                CORE::CString::StringMap::const_iterator site = m_siteSettingValues.find( (*n).first );
                const CORE::CString siteValue = site != m_siteSettingValues.end() ? (*site).second : descriptor.defaultValue;
                const CORE::CString before = overridden != overrides.end() ? (*overridden).second : siteValue;
                CAssetSettingChange change;
                change.key = (*n).first;
                change.oldValue = descriptor.AppliesLive() ? effective[ (*n).first ] : before;
                change.newValue = (*n).second;
                const CORE::CString target = reset ? siteValue : (*n).second;
                const bool inEffect = !descriptor.AppliesLive() || effective[ (*n).first ] == target;
                const bool unchanged = inEffect && ( reset ? overridden == overrides.end() : before == (*n).second );
                if ( unchanged )
                {
                    change.newValue = before;
                    change.applied = CAssetSettingChange::AppliedUnchanged;
                }
                else
                {
                    if ( reset )
                        newOverrides.erase( (*n).first );
                    else
                        newOverrides[ (*n).first ] = (*n).second;
                    change.applied = descriptor.AppliesLive() ? CAssetSettingChange::AppliedLive : CAssetSettingChange::AppliedRestart;
                    if ( descriptor.AppliesLive() )
                        live[ (*n).first ] = change.newValue;
                    ++changed;
                }
                result.changes.push_back( change );
            }
            if ( 0 == changed )
            {
                result.status = ASSETSTORE_STATUS_OK;
                result.noChange = true;
                result.message = reset ? "Nothing changed: the settings have no override" : "Nothing changed: the settings have these values already";
            }
            else
            {
                CORE::CString problem;
                if ( !m_settingOverrides.SetOverrides( newOverrides, problem ) )
                {
                    // nothing is applied when the change cannot be kept
                    CORE::CString ignored;
                    m_settingOverrides.SetOverrides( overrides, ignored );
                    result.changes.clear();
                    result.status = ASSETSTORE_STATUS_IO_ERROR;
                    result.message = "Nothing was changed: " + problem;
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: a change of the settings could not be kept: " << problem );
                }
                else
                {
                    ApplySettingValues( live );
                    result.revision = ++m_settingsRevision;
                    result.status = ASSETSTORE_STATUS_OK;
                    result.message = reset ? "Back to the site value:" : "Changed:";
                    for ( size_t c=0; c<result.changes.size(); ++c )
                    {
                        const CAssetSettingChange& change = result.changes[ c ];
                        if ( CAssetSettingChange::AppliedUnchanged == change.applied )
                            continue;
                        const bool shown = m_settingsRegistry.Find( change.key )->IsPublic();
                        WriteSettingsAudit( reset ? "settings-reset" : "settings-set", request, change.key, shown ? change.oldValue : CORE::CString::Empty,
                                            shown ? change.newValue : CORE::CString::Empty, CORE::CString::Empty );
                        result.message += " " + change.key + ( shown ? " = " + change.newValue : CORE::CString::Empty ) +
                                          ( CAssetSettingChange::AppliedLive == change.applied ? " (applies at once)" : " (applies after a restart)" ) + ";";
                    }

                    // the clients see the change, without the values that are owner-only-read
                    CAssetSettingsChangeResult announced( result );
                    for ( size_t c=0; c<announced.changes.size(); ++c )
                        if ( !m_settingsRegistry.Find( announced.changes[ c ].key )->IsPublic() )
                            announced.changes[ c ].HideValues();
                    announced.message.Clear();
                    Raise( SettingsChangedEvent, announced );
                }
            }
        }
    }

    // a caller that may not read them does not get the values of the settings that are owner-only-read
    if ( !request.fullRead )
    {
        for ( size_t c=0; c<result.changes.size(); ++c )
        {
            const CAssetSettingDescriptor* descriptor = m_settingsRegistry.Find( result.changes[ c ].key );
            if ( GUCEF_NULL != descriptor && !descriptor->IsPublic() )
                result.changes[ c ].HideValues();
        }
    }
    // the outcomes that changed something or nothing are kept for a repeat; a refusal is not, a repeat may succeed
    if ( !commandId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == result.status )
    {
        const CORE::CString commandKey = operation + "\n" + commandId;
        if ( m_settingsCommands.find( commandKey ) == m_settingsCommands.end() )
        {
            m_settingsCommandOrder.push_back( commandKey );
            if ( m_settingsCommandOrder.size() > SettingsCommandCapacity )
            {
                m_settingsCommands.erase( m_settingsCommandOrder.front() );
                m_settingsCommandOrder.erase( m_settingsCommandOrder.begin() );
            }
        }
        m_settingsCommands[ commandKey ] = result;
    }
    return result.status;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ApplySettingValues( const CORE::CString::StringMap& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return;
    bool reprocess = false;
    bool downloads = false;
    CAssetReprocessSettings reprocessSettings;
    CAssetStoreDownloadSettings downloadSettings;
    {
        MT::CScopeMutex lock( m_lock );
        for ( CORE::CString::StringMap::const_iterator v = values.begin(); v != values.end(); ++v )
        {
            if ( !CAssetStoreServiceConfigSettings::WriteValue( m_config, (*v).first, (*v).second ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: the setting " << (*v).first << " cannot be written into the configuration" );
            reprocess = reprocess || 0 == (*v).first.HasSubstr( CAssetStoreServiceConfigSettings::ReprocessPrefix );
            downloads = downloads || 0 == (*v).first.HasSubstr( CAssetStoreServiceConfigSettings::DownloadsPrefix );
        }
        reprocessSettings = m_config.reprocess;
        downloadSettings = m_config.downloads;
    }
    // the parts apply them at once: the reprocessing looks at the waiting jobs again, the download manager schedules again;
    // the members of the service itself are read where they are used (the next staging sweep, the next step of a sign in)
    if ( reprocess )
        ApplyReprocessSettings( reprocessSettings );
    if ( downloads && GUCEF_NULL != m_manager )
        m_manager->SetSettings( downloadSettings );
    for ( CORE::CString::StringMap::const_iterator v = values.begin(); v != values.end(); ++v )
    {
        if ( 0 == (*v).first.HasSubstr( CAssetStoreServiceConfigSettings::ScanPrefix ) || 0 == (*v).first.HasSubstr( CAssetStoreServiceConfigSettings::LicencePrefix ) )
        {
            ApplyStorageScanSettings();
            UpdateScanSchedule( false );
            break;
        }
    }
    for ( CORE::CString::StringMap::const_iterator v = values.begin(); v != values.end(); ++v )
    {
        if ( (*v).first == "subArchivesEnabled" || (*v).first == "onDemandSubArchives" || (*v).first == "maxOpenSubArchives" ||
             (*v).first == "maxOpenSubArchivesPerOwner" || (*v).first == "subArchiveIdleSeconds" )
        {
            ApplySubArchiveSettings();
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::OpenMembersForJob( const CAssetPipelineRequest& request, CAssetSubArchiveLease& lease, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    // a VFS that opens what a path passes through needs nothing up front: the job reads its members one after the other and an
    // archive file is open while it is read, however many the job names. A lease on each for the whole job would take the places
    // of open archives for as long as it runs
    if ( VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().IsOnDemandEnabled() )
        return true;
    const CAssetReprocessRequest spec = CAssetReprocessRequest::FromRequest( request );
    if ( spec.assets.empty() || GUCEF_NULL == m_store )
        return true;
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != m_store->GetPack( spec.packId, pack ) )
        return true;
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString originalFolder = layout.GetOriginalFolder( m_store->GetLocationRoot( pack.m_locationId ) );
    CORE::CString::StringVector paths;
    for ( size_t a=0; a<spec.assets.size(); ++a )
    {
        const CORE::CString original = CPackStorageLayout::OriginalArea + "/";
        paths.push_back( 0 == spec.assets[ a ].HasSubstr( original, true ) ? spec.assets[ a ].CutChars( original.Length(), true ) : spec.assets[ a ] );
    }
    return lease.OpenFor( originalFolder, paths, problem );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::CheckZipArchiveType( void ) const
{GUCEF_TRACE;

    // which archive type answers for a zip and for an iso: the factory registered last for zip, the type declared first for iso
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CString zipType;
        CORE::CString isoType;
        vfs.TryGetArchiveTypeForFile( "x.zip", zipType );
        vfs.TryGetArchiveTypeForFile( "x.iso", isoType );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The archive type for .zip is \"" << zipType << "\", for .iso \"" << isoType << "\"" );
        if ( !isoType.IsNULLOrEmpty() && "iso9660" != isoType )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: An .iso is read by the archive type \"" << isoType << "\" and not by \"iso9660\": load the plugin vfspluginISO9660 before the plugin of libarchive" );
        }
    }
    VFS::CVFS::TArchivePtr zip = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchive( "zip" );
    if ( zip.IsNULL() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: There is no archive type \"zip\" in the VFS: packs that are zip files cannot be opened" );
    }
    else
    if ( !zip->CanLoadFromResource() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The archive type \"zip\" cannot load from a stream: a zip inside a pack cannot be opened. "
                           "Load the plugin vfspluginZIP after vfspluginLIBARCHIVE (of two plugins for one archive type the one loaded last is used; the zip plugin reads members by random access through the central directory, libarchive by scanning)" );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ApplySubArchiveSettings( void )
{GUCEF_TRACE;

    bool enabled = true;
    bool onDemand = true;
    UInt32 maxOpen = 0;
    UInt32 maxPerOwner = 0;
    UInt32 idleSeconds = 0;
    {
        MT::CScopeMutex lock( m_lock );
        enabled = m_config.subArchivesEnabled;
        onDemand = m_config.onDemandSubArchives;
        maxOpen = m_config.maxOpenSubArchives;
        maxPerOwner = m_config.maxOpenSubArchivesPerOwner;
        idleSeconds = m_config.subArchiveIdleSeconds;
    }
    VFS::CVfsSubArchiveHost& host = VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost();
    host.SetEnabled( enabled );
    host.SetOnDemandEnabled( onDemand );
    host.SetMaxOpenSubArchives( maxOpen );
    host.SetMaxOpenSubArchivesPerOwner( maxPerOwner );
    host.SetSubArchiveIdleSeconds( idleSeconds );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Packs can " << ( enabled ? "" : "not " ) << "be opened as folders, " << ( enabled && onDemand ? "also" : "not" ) << " on demand; at most " << maxOpen
               << " open, " << maxPerOwner << " per owner, closed when idle for " << idleSeconds << " s" );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::LoadSettingOverrides( void )
{GUCEF_TRACE;

    MT::CScopeMutex settingsLock( m_settingsLock );
    m_settingOverrides.SetFolder( m_stateKept ? CAssetStoreServiceConfig::StateVfsRoot : CORE::CString::Empty );
    CORE::CString problem;
    if ( !m_settingOverrides.Load( problem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: the overrides of the settings cannot be read, the site values apply: " << problem );

    // the site values first (a service that opens again starts from them), then the overrides that are still valid
    CORE::CString::StringMap values = m_siteSettingValues;
    const CORE::CString::StringMap overrides = m_settingOverrides.GetOverrides();
    CORE::CString::StringMap kept;
    CORE::CString applied;
    for ( CORE::CString::StringMap::const_iterator o = overrides.begin(); o != overrides.end(); ++o )
    {
        CORE::CString value;
        if ( !m_settingsRegistry.Normalize( (*o).first, (*o).second, value, problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: the override of the setting \"" << (*o).first << "\" is left out: " << problem );
            continue;
        }
        values[ (*o).first ] = value;
        kept[ (*o).first ] = value;
        applied += ( applied.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + (*o).first +
                   ( m_settingsRegistry.Find( (*o).first )->IsPublic() ? " = " + value : CORE::CString::Empty );
    }
    if ( kept.size() != overrides.size() )
        m_settingOverrides.SetOverrides( kept, problem );
    {
        MT::CScopeMutex lock( m_lock );
        for ( CORE::CString::StringMap::const_iterator v = values.begin(); v != values.end(); ++v )
            CAssetStoreServiceConfigSettings::WriteValue( m_config, (*v).first, (*v).second );
        m_reprocessGuard.Configure( m_config.reprocess );
    }
    ApplySubArchiveSettings();
    if ( !kept.empty() )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: " << (UInt32) kept.size() << " setting override(s) apply over the site settings: " << applied );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::DescribeReprocessing( CORE::CDataNode& status ) const
{GUCEF_TRACE;

    m_reprocessGuard.Describe( status );
    UInt32 waiting = 0;
    UInt32 waitingForMemory = 0;
    UInt32 waitingForLocation = 0;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            const SPipelineJob& job = m_pipelineJobs[ i ];
            if ( !CAssetPipelineOperations::IsReprocess( job.request.operation ) || job.dispatched || AssetJobStateIsFinal( job.state ) )
                continue;
            ++waiting;
            if ( job.waitText == CAssetReprocessGuard::WaitText( CAssetReprocessGuard::START_WAIT_MEMORY ) )
                ++waitingForMemory;
            if ( job.waitText == CAssetReprocessGuard::WaitText( CAssetReprocessGuard::START_WAIT_LOCATION ) )
                ++waitingForLocation;
        }
    }
    status.SetAttribute( "waitingJobs", waiting );
    status.SetAttribute( "waitingForMemory", waitingForMemory );
    status.SetAttribute( "waitingForLocation", waitingForLocation );
}

/*-------------------------------------------------------------------------*/

CAssetLibrarySyncAdmission::TLedgerVector
CLocalAssetStoreService::GetSyncLedger( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    GUCEF::map< CORE::CString, CAssetLibrarySyncAdmission::TLedgerVector >::const_iterator i = m_syncLedgers.find( storeId );
    return i == m_syncLedgers.end() ? CAssetLibrarySyncAdmission::TLedgerVector() : (*i).second;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetSyncWorklistPath( const CORE::CString& jobId ) const
{GUCEF_TRACE;

    if ( !m_stateKept || 0 != jobId.HasSubstr( PipelineJobPrefix ) )
        return CORE::CString::Empty;
    return JoinVfsPath( CAssetStoreServiceConfig::StateVfsRoot, "syncjob_" + jobId.CutChars( PipelineJobPrefix.Length(), true ) + ".json" );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::DiscardDownload( const CORE::CString& downloadJobId )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager || GUCEF_NULL == m_store )
        return false;
    CAssetStoreDownloadJob job;
    if ( !m_manager->GetJob( downloadJobId, job ) || !job.forIngest ||
         ( ASSETDOWNLOAD_STATE_FAILED != job.state && ASSETDOWNLOAD_STATE_CANCELLED != job.state ) )
        return false;
    if ( ASSETSTORE_STATUS_OK != m_manager->Remove( downloadJobId ) )
        return false;
    const bool removed = m_store->RemoveDownloadStagingFolder( job.destination );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The " << AssetDownloadJobStateToString( job.state ) << " download " << downloadJobId << " of item " << job.itemId
               << " left the queue" << ( removed ? ", its staging folder was removed" : "" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalAssetStoreService::SweepDownloadStaging( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager || GUCEF_NULL == m_store || !m_store->IsOpen() )
        return 0;
    const Int64 now = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    UInt32 keepHours = 0;
    {
        MT::CScopeMutex lock( m_lock );
        keepHours = m_config.downloadStagingKeepHours;
    }
    const Int64 keepMs = (Int64) keepHours * 60 * 60 * 1000;
    const Int64 orphanMs = 60 * 60 * 1000;
    UInt32 removed = 0;

    // the downloads of the queue: cancelled ones go, failed ones after the time they are kept for a retry; a download of a sync that
    // runs is the sync's
    TAssetStoreDownloadJobVector jobs;
    m_manager->GetJobs( jobs );
    CORE::CString::StringSet named;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        const CAssetStoreDownloadJob& job = jobs[ j ];
        CORE::CString leaf = job.destination.ReplaceChar( '\\', '/' );
        while ( leaf.EndsWith( "/" ) )
            leaf = leaf.CutChars( 1, false );
        const Int32 slash = leaf.HasChar( '/', false );
        if ( slash >= 0 )
            leaf = leaf.CutChars( (UInt32) slash + 1, true );
        bool ofRunningSync = false;
        if ( !job.syncJobId.IsNULLOrEmpty() && 0 == job.syncJobId.HasSubstr( PipelineJobPrefix ) )
        {
            MT::CScopeMutex lock( m_lock );
            const CAssetLibrarySyncJob* sync = FindSyncJobLocked( job.syncJobId.CutChars( PipelineJobPrefix.Length(), true ) );
            ofRunningSync = GUCEF_NULL != sync && !sync->IsEnded();
        }
        const bool expired = ASSETDOWNLOAD_STATE_CANCELLED == job.state ||
                             ( ASSETDOWNLOAD_STATE_FAILED == job.state && now - ( job.updatedAtMs > 0 ? job.updatedAtMs : job.createdAtMs ) >= keepMs );
        if ( job.forIngest && expired && !ofRunningSync && DiscardDownload( job.jobId ) )
        {
            ++removed;
            continue;
        }
        if ( !leaf.IsNULLOrEmpty() )
            named.insert( leaf );
    }

    // the staging folders of downloads no download names any more
    CORE::CString::StringVector folders;
    m_store->GetDownloadStagingFolders( folders );
    for ( size_t f=0; f<folders.size(); ++f )
    {
        CORE::CString leaf = folders[ f ];
        const Int32 slash = leaf.HasChar( '/', false );
        if ( slash >= 0 )
            leaf = leaf.CutChars( (UInt32) slash + 1, true );
        Int64 createdMs = 0;
        if ( named.end() != named.find( leaf ) || !CPrimaryAssetStore::IsDownloadStagingName( leaf, createdMs ) || now - createdMs < orphanMs )
            continue;
        if ( m_store->RemoveDownloadStagingFolder( folders[ f ] ) )
            ++removed;
    }
    if ( removed > 0 )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The staging sweep removed " << removed << " staging folder(s) of downloads that failed, were cancelled or were left behind" );
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetSyncPlanPath( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    if ( !m_stateKept || storeId.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    // a file name of the store id: [a-z0-9._-], other characters become '-'
    CORE::CString name;
    const CORE::CString lower = storeId.Lowercase();
    for ( UInt32 i=0; i+1<lower.ByteSize(); ++i )
    {
        const char c = lower.C_String()[ i ];
        name += ( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c ) ? c : '-';
    }
    return JoinVfsPath( CAssetStoreServiceConfig::StateVfsRoot, "syncplan_" + name + ".json" );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::StoreSyncPlan( const CORE::CString& storeId, const CORE::CDataNode& storedPlan )
{GUCEF_TRACE;

    const CORE::CString path = GetSyncPlanPath( storeId );
    if ( path.IsNULLOrEmpty() )
        return false;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, storedPlan, "json", true ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The plan of store " << storeId << " could not be kept in " << path << ": a sync start plans again" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: Kept the plan of store " << storeId << " (" << storedPlan.GetAttributeValueOrChildValueByName( "listed" ).AsString() << " items) in " << path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::LoadStoredSyncPlan( const CORE::CString& storeId, CORE::CDataNode& storedPlan ) const
{GUCEF_TRACE;

    storedPlan.Clear();
    const CORE::CString path = GetSyncPlanPath( storeId );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( path.IsNULLOrEmpty() || !vfs.FileExists( path ) )
        return false;
    if ( !vfs.LoadFile( storedPlan, path, "json" ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The kept plan of store " << storeId << " in " << path << " cannot be read: a sync start plans again" );
        storedPlan.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalAssetStoreService::GetScheduleKey( void ) const
{GUCEF_TRACE;

    return m_scheduleKey;
}

/*-------------------------------------------------------------------------*/

CORE::JobSchedulerPtr
CLocalAssetStoreService::GetSyncScheduler( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_syncScheduler;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::MakeScheduleJobId( const CORE::CString& storeId )
{GUCEF_TRACE;

    // a job id is [a-z][a-z0-9._-]*: other characters of a store id become '-'
    CORE::CString id = "sync-library.";
    const CORE::CString lower = storeId.Lowercase();
    for ( UInt32 i=0; i+1<lower.ByteSize(); ++i )
    {
        const char c = lower.C_String()[ i ];
        id += ( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c ) ? c : '-';
    }
    return id.SubstrToIndex( CORE::CJobDefinition::MaxJobIdLength, true );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartScheduledSync( const CORE::CString& serviceKey, const CORE::CString& storeId, CORE::CString& jobId, CORE::CString& message )
{GUCEF_TRACE;

    // the start counts as a call of the service: Close() takes the service out of the registry and then waits for
    // the calls, so the service stays whole until the start is done (the registry lock is not held during the start)
    CLocalAssetStoreService* service = GUCEF_NULL;
    {
        MT::CScopeMutex registryLock( ScheduleRegistryLock() );
        TScheduleRegistry::iterator i = ScheduleRegistry().find( serviceKey );
        if ( i != ScheduleRegistry().end() )
        {
            service = (*i).second;
            ++service->m_pendingCalls;
        }
    }
    if ( GUCEF_NULL == service )
    {
        message = "the service of the schedule is not open";
        return ASSETSTORE_STATUS_UNAVAILABLE;
    }
    CAssetLibrarySyncSpec spec;
    spec.storeId = storeId;
    spec.mode = CAssetLibrarySyncSpec::ModeRun;
    spec.useStoreProfile = true;
    spec.scheduled = true;
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    CAssetServiceResult started;
    TAssetStoreStatus status = ASSETSTORE_STATUS_FAILED;
    try
    {
        status = service->StartPipelineJob( CORE::CString::Empty, request, started );
        message = started.message;
    }
    catch ( const std::exception& e )
    {
        message = CORE::CString( "an exception ended the start: " ) + e.what();
    }
    jobId = started.id;
    service->CallEnded();
    return status;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::UpdateSyncSchedules( void )
{GUCEF_TRACE;

    // the schedules the profiles ask for: enabled stores with a cron expression
    GUCEF::map< CORE::CString, CORE::CString > wanted;
    CORE::CString key;
    {
        MT::CScopeMutex lock( m_lock );
        key = m_scheduleKey;
        for ( GUCEF::map< CORE::CString, CAssetLibrarySyncProfile >::const_iterator p = m_syncProfiles.begin(); p != m_syncProfiles.end(); ++p )
            if ( (*p).second.m_enabled && !(*p).second.m_schedule.IsNULLOrEmpty() )
                wanted[ (*p).first ] = (*p).second.m_schedule;
    }
    if ( key.IsNULLOrEmpty() )
        return;
    CORE::JobSchedulerPtr scheduler = GetSyncScheduler();
    if ( scheduler.IsNULL() && wanted.empty() )
        return;
    if ( scheduler.IsNULL() )
    {
        CORE::CJobSchedulerSettings settings;
        settings.SetHostName( "assetstore-sync-" + key );
        scheduler = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateJobScheduler( settings, GetPulseGenerator() );
        CORE::CString error;
        if ( scheduler.IsNULL() || !scheduler->Start( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The scheduler of the library sync cannot start: " << error );
            return;
        }
        MT::CScopeMutex lock( m_lock );
        m_syncScheduler = scheduler;
    }
    GUCEF::map< CORE::CString, CORE::CString > current;
    {
        MT::CScopeMutex lock( m_lock );
        current = m_syncSchedules;
    }
    // jobs that are not wanted any more or whose schedule changed go; the wanted ones that are missing come
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator c = current.begin(); c != current.end(); ++c )
    {
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator w = wanted.find( (*c).first );
        if ( w != wanted.end() && (*w).second == (*c).second )
            continue;
        scheduler->RemoveJob( MakeScheduleJobId( (*c).first ) );
        MT::CScopeMutex lock( m_lock );
        m_syncSchedules.erase( (*c).first );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The schedule of the library sync of store " << (*c).first << " is removed" );
    }
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator w = wanted.begin(); w != wanted.end(); ++w )
    {
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_syncSchedules.end() != m_syncSchedules.find( (*w).first ) )
                continue;
        }
        CORE::CCronSchedule cron;
        if ( !cron.FromCronString( (*w).second ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The schedule \"" << (*w).second << "\" of store " << (*w).first << " is not a cron expression; the store has no schedule" );
            continue;
        }
        CAssetLibrarySyncScheduleTaskData data;
        data.serviceKey = key;
        data.storeId = (*w).first;
        CORE::CDataNode payload;
        data.ToPayload( payload );
        CORE::CJobDefinition job;
        job.SetId( MakeScheduleJobId( (*w).first ) );
        job.SetTitle( "Library sync of " + (*w).first );
        job.SetTaskTypeName( CAssetLibrarySyncScheduleTaskConsumer::TaskType );
        job.SetPayload( payload );
        job.SetTrigger( CORE::CJobTrigger::Schedule( CORE::CSchedule( cron ) ) );
        job.SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_ONCE );
        CORE::CString error;
        if ( !scheduler->AddJob( job, error ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The schedule of store " << (*w).first << " cannot be added: " << error );
            continue;
        }
        MT::CScopeMutex lock( m_lock );
        m_syncSchedules[ (*w).first ] = (*w).second;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The library sync of store " << (*w).first << " is scheduled at \"" << (*w).second << "\" (UTC) as job " << job.GetId() );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::StopSyncSchedules( void )
{GUCEF_TRACE;

    CORE::JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_syncScheduler;
        m_syncScheduler.Unlink();
        m_syncSchedules.clear();
    }
    if ( scheduler.IsNULL() )
        return;
    const CORE::CString hostName = scheduler->GetName();
    scheduler.Unlink();
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterJobScheduler( hostName );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteSyncNotice( const CORE::CString& jobId, const CORE::CString& storeId, TAssetJobState state, TAssetStoreStatus status, const CORE::CString& text )
{GUCEF_TRACE;

    CAssetServiceNotice notice;
    if ( ASSETJOB_STATE_DONE == state )
    {
        notice.level = "info";
        notice.code = "SYNC_DONE";
    }
    else
    if ( ASSETJOB_STATE_FAILED == state )
    {
        notice.level = "error";
        notice.code = "SYNC_FAILED";
    }
    else
    if ( ASSETJOB_STATE_CANCELLED == state )
    {
        notice.level = "warning";
        notice.code = "SYNC_CANCELLED";
    }
    else
    if ( ASSETSTORE_STATUS_OWNER_ACTION_NEEDED == status )
    {
        notice.level = "warning";
        notice.code = "SYNC_SIGN_IN_NEEDED";
    }
    else
    {
        // the wait for a sign in is over: a later wait of the same job is told again
        MT::CScopeMutex lock( m_lock );
        m_syncNoticesRaised.erase( jobId + "|SYNC_SIGN_IN_NEEDED" );
        return;
    }
    {
        // once per job and code; the set is bounded for a service that runs for months (a job that is still known
        // after a reset can raise its notice once more, which is harmless)
        MT::CScopeMutex lock( m_lock );
        if ( m_syncNoticesRaised.size() >= 4096 )
            m_syncNoticesRaised.clear();
        if ( !m_syncNoticesRaised.insert( jobId + "|" + notice.code ).second )
            return;
    }
    notice.text = "Library sync of " + storeId + " (" + jobId + "): " + text;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: " << notice.code << ": " << notice.text );
    Raise( NoticeEvent, notice );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::RestoreReprocessJobs( void )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CDataNode > checkpoints;
    {
        MT::CScopeMutex lock( m_lock );
        checkpoints = m_reprocessCheckpoints;
        m_reprocessCheckpoints.clear();
    }
    if ( checkpoints.empty() )
        return;
    CORE::CDataNodeSerializableSettings serializerSettings;
    CORE::CString::StringVector restored;
    for ( size_t c=0; c<checkpoints.size(); ++c )
    {
        const CORE::CDataNode& checkpoint = checkpoints[ c ];
        const CORE::CString jobId = checkpoint.GetAttributeValueOrChildValueByName( "jobId" ).AsString();
        SPipelineJob job;
        job.key = jobId.CutChars( PipelineJobPrefix.Length(), true );
        const CORE::CDataNode* requestNode = checkpoint.FindChild( "request" );
        if ( job.key.IsNULLOrEmpty() || GUCEF_NULL == requestNode || !job.request.Deserialize( *requestNode, serializerSettings ) ||
             !CAssetPipelineOperations::IsReprocess( job.request.operation ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The reprocessing job " << jobId << " of the state file cannot be read, it is left out" );
            continue;
        }
        const bool wasRunning = checkpoint.GetAttributeValueOrChildValueByName( "wasRunning" ).AsBool( false, true );
        job.name = checkpoint.GetAttributeValueOrChildValueByName( "name" ).AsString();
        job.createdAtMs = checkpoint.GetAttributeValueOrChildValueByName( "createdAtMs" ).AsInt64( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), true );
        job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        job.memoryMB = checkpoint.GetAttributeValueOrChildValueByName( "memoryMB" ).AsUInt64( 0, true );
        job.locationId = checkpoint.GetAttributeValueOrChildValueByName( "locationId" ).AsString();
        job.packId = checkpoint.GetAttributeValueOrChildValueByName( "packId" ).AsString();
        if ( job.packId.IsNULLOrEmpty() )
            job.packId = CAssetReprocessRequest::FromRequest( job.request ).packId;
        job.dispatched = false;
        job.waitText = CAssetReprocessGuard::WaitText( CAssetReprocessGuard::START_WAIT_SLOT );
        job.message = wasRunning ? "The restart of the service stopped it: it runs again from the beginning" : "Waiting for its turn after a restart of the service";
        {
            // the jobs of one pack wait for each other, so a second one of the same pack is restored like any other
            MT::CScopeMutex lock( m_lock );
            bool known = false;
            for ( size_t i=0; i<m_pipelineJobs.size() && !known; ++i )
                known = m_pipelineJobs[ i ].key == job.key;
            if ( known )
                continue;
            // later jobs get keys after the restored ones
            const UInt32 number = CORE::StringToUInt32( job.key.CutChars( 2, true ), 0 );
            if ( number > m_pipelineCounter )
                m_pipelineCounter = number;
            m_pipelineJobs.push_back( job );
        }
        restored.push_back( jobId );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The reprocessing job " << jobId << " (" << job.name << ") is queued again after the restart" <<
                   ( wasRunning ? ", it runs from the beginning" : CORE::CString::Empty ) );
    }
    SaveServiceState();
    for ( size_t r=0; r<restored.size(); ++r )
        NotifyJobChanged( restored[ r ] );
    DispatchReprocessJobs();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::RestoreSyncJobs( void )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, CORE::CDataNode > checkpoints;
    {
        MT::CScopeMutex lock( m_lock );
        checkpoints = m_syncCheckpoints;
    }
    for ( GUCEF::map< CORE::CString, CORE::CDataNode >::const_iterator c = checkpoints.begin(); c != checkpoints.end(); ++c )
    {
        const CORE::CString& key = (*c).first;
        const CORE::CDataNode& checkpoint = (*c).second;
        const CORE::CString jobId = PipelineJobPrefix + key;
        CAssetLibrarySyncSpec spec;
        CORE::CDataNodeSerializableSettings settings;
        spec.Deserialize( *checkpoint.FindChild( "spec" ), settings );
        TAssetStoreProviderPtr provider;
        const bool knownStore = GetStoreProvider( spec.storeId, provider );

        SPipelineJob job;
        job.key = key;
        spec.ToRequest( job.request );
        job.name = ( spec.IsPlanOnly() ? "Library plan of " : "Library sync of " ) + ( knownStore ? provider->GetDisplayName() : spec.storeId );
        job.state = ASSETJOB_STATE_RUNNING;
        job.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        job.updatedAtMs = job.createdAtMs;
        CAssetLibrarySyncJob* syncJob = GUCEF_NEW CAssetLibrarySyncJob( *this, jobId, spec );
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_syncJobs.end() != m_syncJobs.find( key ) )
            {
                GUCEF_DELETE syncJob;
                continue;
            }
            // later jobs get keys after the restored ones
            const UInt32 number = CORE::StringToUInt32( key.CutChars( 2, true ), 0 );
            if ( number > m_pipelineCounter )
                m_pipelineCounter = number;
            m_syncJobs[ key ] = syncJob;
            m_pipelineJobs.push_back( job );
        }
        TEventCallback changedCallback( this, &CLocalAssetStoreService::OnSyncJobChanged );
        SubscribeTo( syncJob, CAssetLibrarySyncJob::SyncJobChangedEvent, changedCallback );
        CORE::CString problem;
        const TAssetStoreStatus status = syncJob->Restore( checkpoint, problem );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The library sync " << jobId << " of store " << spec.storeId << " cannot go on after the restart: " << problem );
            UnsubscribeFrom( syncJob );
            {
                // the entry of the job list says why; the job object goes
                MT::CScopeMutex lock( m_lock );
                m_syncCheckpoints.erase( key );
                m_syncJobs.erase( key );
                for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
                    if ( m_pipelineJobs[ i ].key == key )
                    {
                        m_pipelineJobs[ i ].state = ASSETJOB_STATE_FAILED;
                        m_pipelineJobs[ i ].status = status;
                        m_pipelineJobs[ i ].message = problem;
                    }
            }
            GUCEF_DELETE syncJob;
            SaveServiceState();
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The library sync " << jobId << " of store " << spec.storeId << " goes on after the restart" );
        }
        NotifyJobChanged( jobId );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnSyncJobChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* jobId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == jobId )
        return;
    const CORE::CString key = jobId->GetDataCopy().CutChars( PipelineJobPrefix.Length(), true );
    bool haveNotice = false;
    TAssetJobState noticeState = ASSETJOB_STATE_QUEUED;
    TAssetStoreStatus noticeStatus = ASSETSTORE_STATUS_OK;
    CORE::CString noticeStore;
    CORE::CString noticeText;
    {
        // the entry of the job list follows the sync
        MT::CScopeMutex lock( m_lock );
        const CAssetLibrarySyncJob* syncJob = FindSyncJobLocked( key );
        if ( GUCEF_NULL == syncJob )
            return;
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            if ( m_pipelineJobs[ i ].key != key )
                continue;
            SPipelineJob& job = m_pipelineJobs[ i ];
            job.state = syncJob->GetState();
            job.status = syncJob->GetStatus();
            job.message = syncJob->GetMessage();
            job.failedCount = syncJob->GetFailedCount();
            job.resultText = AssetJobStateIsFinal( job.state ) ? syncJob->GetResultText() : CORE::CString::Empty;
            job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            noticeState = job.state;
            noticeStatus = job.status;
            noticeStore = job.request.storeId;
            noticeText = AssetJobStateIsFinal( job.state ) ? job.resultText + ( job.message.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + job.message + ")" ) : job.message;
            haveNotice = true;
        }
    }
    if ( haveNotice )
        NoteSyncNotice( jobId->GetDataCopy(), noticeStore, noticeState, noticeStatus, noticeText );
    NotifyJobChanged( jobId->GetDataCopy() );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::RunPipelineJob( const CORE::CString& key )
{GUCEF_TRACE;

    CAssetPipelineRequest request;
    CORE::CFutureResultSource source( CORE::TASKSTATUS_QUEUED );
    bool found = false;
    UInt32 slot = 0;
    UInt32 threads = 0;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == key )
            {
                request = m_pipelineJobs[ i ].request;
                source = m_pipelineJobs[ i ].source;
                slot = m_pipelineJobs[ i ].slot;
                threads = m_pipelineJobs[ i ].threads;
                m_pipelineJobs[ i ].state = ASSETJOB_STATE_RUNNING;
                m_pipelineJobs[ i ].message.Clear();
                found = true;
            }
    }
    if ( !found )
        return;
    NotifyJobChanged( PipelineJobPrefix + key );
    CAssetServiceDocument document;
    TAssetStoreStatus status = ASSETSTORE_STATUS_UNSUPPORTED;
    CIAssetConverterHook* hook = GetConverterHook();
    CPipelineJobObserver observer( source, this, &CLocalAssetStoreService::NotePipelineProgress, key );
    const bool reprocess = CAssetPipelineOperations::IsReprocess( request.operation );

    // the archive files that the assets of the job are in are opened by the VFS as the job reads them. Where that is switched off
    // they are open for the job while it runs (a lease of its own, so that it works when no client has them open), and released
    // when it ends, however it ends
    CAssetSubArchiveLease lease( "job:" + PipelineJobPrefix + key );
    CORE::CString leaseProblem;
    if ( reprocess && !OpenMembersForJob( request, lease, leaseProblem ) )
    {
        status = ASSETSTORE_STATUS_UNAVAILABLE;
        document.message = leaseProblem;
    }
    else
    {
        // a lock that stays busy for longer than a job waits for it ends a run with a timeout_exception: a delay, no failure.
        // A job that may run again (IsPipelineJobRerunSafe()) does, after a pause; the cancel of the job and Close() end the pause
        const bool hookJob = !reprocess && !CAssetPipelineOperations::IsServiceJob( request.operation ) && CAssetPipelineOperations::ScanStorage != request.operation;
        CAssetStorageScanSettings retrySettings = GUCEF_NULL != m_store ? m_store->GetStorageScanSettings() : m_config.scan;
        if ( hookJob )
            retrySettings.lockWaitMs = 0;           // the waits of the converter are its own
        const bool scanJob = CAssetPipelineOperations::ScanStorage == request.operation;
        CPipelineRetryCancel retryCancel( source, m_lock, m_closing );
        CAssetLockRetry retry( retrySettings, "CLocalAssetStoreService: " + ( scanJob ? CORE::CString( "storage scan" ) : request.operation ) + " job " + key,
                               scanJob ? CORE::CString( "scan" ) : CORE::CString( "job" ), &retryCancel );
        CAssetPackIndexReport interrupted;          // what the runs of an index job that a busy lock ended added
        for ( ;; )
        {
            try
            {
                document.Clear();
                if ( reprocess )
                    status = RunReprocessJob( key, request, slot, threads, &observer, document );
                else
                if ( scanJob )
                    status = RunStorageScanJob( key, source, document );
                else
                if ( CAssetPipelineOperations::IndexPack == request.operation )
                    status = RunIndexPackJob( request, &observer, source, interrupted, document );
                else
                if ( CAssetPipelineOperations::HarvestClips == request.operation )
                    status = RunHarvestJob( request, &observer, document );
                else
                if ( CAssetPipelineOperations::Reclassify == request.operation )
                    status = RunReclassifyJob( request, &observer, document );
                else
                if ( GUCEF_NULL != hook )
                    status = hook->RunPipelineOperation( StampLicenceBypass( request ), &observer, document );
                retry.NoteCompleted();
            }
            catch ( const timeout_exception& )
            {
                document.Clear();
                CORE::CString unsafe;
                if ( !IsPipelineJobRerunSafe( request, unsafe ) )
                {
                    status = ASSETSTORE_STATUS_FAILED;
                    document.message = "A lock stayed busy for longer than its wait; the job is not run again by itself: " + unsafe;
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: " << request.operation << " job " << key << ": " << document.message );
                    break;
                }
                status = retry.NoteTimeout();
                if ( ASSETSTORE_STATUS_OK == status )
                {
                    try
                    {
                        {
                            MT::CScopeMutex lock( m_lock );
                            for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
                                if ( m_pipelineJobs[ i ].key == key )
                                    m_pipelineJobs[ i ].message = retry.GetMessage();
                        }
                        NotifyJobChanged( PipelineJobPrefix + key );
                    }
                    catch ( const timeout_exception& )
                    {
                        // the lock of the jobs is the busy one: the job says so when it ends, the log says so now
                    }
                    status = retry.Pause();
                    if ( ASSETSTORE_STATUS_OK == status )
                        continue;
                }
                document.message = retry.GetMessage();
            }
            catch ( ... )
            {
                status = ASSETSTORE_STATUS_FAILED;
                document.message = "An exception ended the job";
            }
            break;
        }
    }
    lease.Close();
    {
        MT::CScopeMutex lock( m_lock );
        // under the lock the jobs are read with: a job that reads as ended holds no slot any more
        if ( reprocess )
            m_reprocessGuard.Finish( slot );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
        {
            if ( m_pipelineJobs[ i ].key != key )
                continue;
            SPipelineJob& job = m_pipelineJobs[ i ];
            job.status = status;
            job.result = document;
            job.result.status = status;
            job.message = document.message;
            {
                const CORE::CDataNode* counts = job.result.document.FindChild( "counts" );
                job.failedCount = GUCEF_NULL != counts ? counts->GetAttributeValueOrChildValueByName( "failed" ).AsUInt32( 0, true ) : 0;
            }
            job.state = ASSETSTORE_STATUS_OK == status ? ASSETJOB_STATE_DONE : ( ASSETSTORE_STATUS_CANCELLED == status ? ASSETJOB_STATE_CANCELLED : ASSETJOB_STATE_FAILED );
            // a store that needs a sign in is a state of the store, not a failure of the job: it ended, the result says so
            if ( reprocess && ASSETSTORE_STATUS_NOT_SIGNED_IN == status )
                job.state = ASSETJOB_STATE_DONE;
            job.resultText = DescribePipelineResult( job.result, status );
            job.updatedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            if ( reprocess )
            {
                // only a job that the close of the service stopped stays for the next start
                job.interrupted = job.interrupted && ASSETJOB_STATE_CANCELLED == job.state;
                job.slot = 0;
            }
        }
    }
    CAssetServiceCall call( CAssetServiceOperations::StartPipelineJob );
    CompleteCall( source, call, status, document.Clone(), document.message );
    NotifyJobChanged( PipelineJobPrefix + key );
    if ( reprocess )
    {
        SaveServiceState();
        DispatchReprocessJobs();
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RestartPipelineJob( const CORE::CString& key, bool failedOnly, CORE::CString& newJobId, CORE::CString& problem )
{GUCEF_TRACE;

    CAssetPipelineRequest request;
    bool found = false;
    CORE::CString::StringVector failedAssets;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size() && !found; ++i )
        {
            if ( m_pipelineJobs[ i ].key != key )
                continue;
            found = true;
            request = m_pipelineJobs[ i ].request;
            if ( failedOnly )
            {
                // the assets the run reported as failed, once each
                const CORE::CDataNode* resultAssets = m_pipelineJobs[ i ].result.document.FindChild( "assets" );
                if ( GUCEF_NULL != resultAssets )
                {
                    CORE::CDataNode::const_iterator a = resultAssets->ConstBegin();
                    for ( ; a != resultAssets->ConstEnd(); ++a )
                    {
                        const CORE::CString path = (*a)->GetAttributeValueOrChildValueByName( "assetPath" ).AsString();
                        if ( "failed" == (*a)->GetAttributeValueOrChildValueByName( "state" ).AsString() && !path.IsNULLOrEmpty() )
                            failedAssets.push_back( path );
                    }
                }
                const CORE::CDataNode* failures = m_pipelineJobs[ i ].result.document.FindChild( "failures" );
                if ( GUCEF_NULL != failures )
                {
                    CORE::CDataNode::const_iterator f = failures->ConstBegin();
                    for ( ; f != failures->ConstEnd(); ++f )
                    {
                        const CORE::CString path = (*f)->GetAttributeValueOrChildValueByName( "assetPath" ).AsString();
                        if ( path.IsNULLOrEmpty() || "pack" == path )
                            continue;
                        bool known = false;
                        for ( size_t k=0; k<failedAssets.size() && !known; ++k )
                            known = failedAssets[ k ] == path;
                        if ( !known )
                            failedAssets.push_back( path );
                    }
                }
            }
        }
    }
    if ( !found )
    {
        problem = "There is no job " + PipelineJobPrefix + key;
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    if ( CAssetPipelineOperations::SyncLibrary == request.operation )
    {
        // a library sync plans again; a retry of the failed items resets their counters
        request.arguments.SetName( "arguments" );
        request.arguments.SetAttribute( "retryFailed", failedOnly );
    }
    else
    if ( failedOnly && !failedAssets.empty() )
    {
        request.assets = failedAssets;
        request.arguments.SetAttribute( "retryFailed", true );
    }
    CAssetServiceResult started;
    const TAssetStoreStatus status = StartPipelineJob( CORE::CString::Empty, request, started );
    newJobId = started.id;
    problem = started.message;
    return status;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteScanProgress( const CORE::CString& key, UInt32 done, UInt32 total, const CORE::CString& packFolder )
{GUCEF_TRACE;

    NotePipelineProgress( key, done, total, packFolder );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::CheckSettingMeaning( const CORE::CString& key, const CORE::CString& value, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( key == CAssetStoreServiceConfigSettings::ScanPrefix + "schedule" && !value.IsNULLOrEmpty() )
    {
        CORE::CCronSchedule cron;
        if ( !cron.FromCronString( value ) )
        {
            problem = "not a cron expression";
            return false;
        }
    }
    if ( key == CAssetStoreServiceConfigSettings::ScanPrefix + "vendorLicences" )
    {
        CAssetStorageScanSettings::TVendorLicenceMap entries;
        if ( !CAssetStorageScanSettings::ParseVendorLicences( value, entries, problem ) )
            return false;
        for ( CAssetStorageScanSettings::TVendorLicenceMap::const_iterator e=entries.begin(); GUCEF_NULL != m_store && m_catalogueOpen && e!=entries.end(); ++e )
        {
            if ( !m_store->GetVocabulary().IsLicenceClass( (*e).second.m_licenceClass ) )
            {
                problem = "there is no licence class \"" + (*e).second.m_licenceClass + "\"";
                return false;
            }
        }
    }
    if ( key == CAssetStoreServiceConfigSettings::LicencePrefix + "manualDefaultClass" && GUCEF_NULL != m_store && m_catalogueOpen && !m_store->GetVocabulary().IsLicenceClass( value ) )
    {
        problem = "there is no licence class \"" + value + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::StampHarvestPaths( CAssetPipelineRequest& request, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_store )
    {
        problem = "The primary store is not there";
        return false;
    }
    const CPrimaryAssetStoreSettings settings = m_store->GetSettings();
    CORE::CString locationId = settings.defaultLocationId;
    if ( locationId.IsNULLOrEmpty() && !settings.locations.empty() )
        locationId = settings.locations[ 0 ].locationId;
    const CORE::CString root = m_store->GetLocationRoot( locationId );
    if ( root.IsNULLOrEmpty() )
    {
        problem = "The store has no default storage location for the clip harvest";
        return false;
    }
    request.arguments.SetAttribute( "templatesPath", CPackStorageLayout::GetRigTemplatesPath( root ) );
    request.arguments.SetAttribute( "decisionsPath", CPackStorageLayout::GetRigTemplateDecisionsPath( root ) );
    request.arguments.SetAttribute( "clipsFolder", CPackStorageLayout::GetLibraryClipsFolder( root ) );
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunHarvestJob( const CAssetPipelineRequest& request, CIAssetConversionObserver* observer, CAssetServiceDocument& document )
{GUCEF_TRACE;

    document.Clear();
    CORE::CString message;
    const TAssetStoreStatus available = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != available )
    {
        document.status = available;
        document.message = message;
        return available;
    }
    CIAssetConverterHook* hook = GetConverterHook();
    if ( GUCEF_NULL == hook || !hook->SupportsPipelineOperation( request.operation ) )
    {
        document.status = ASSETSTORE_STATUS_UNSUPPORTED;
        document.message = "The converter of the store does not harvest clips";
        return document.status;
    }
    CAssetPipelineRequest harvest = StampLicenceBypass( request );
    if ( !StampHarvestPaths( harvest, message ) )
    {
        document.status = ASSETSTORE_STATUS_UNAVAILABLE;
        document.message = message;
        return document.status;
    }

    // every pack with a loaded pack index: its index document, its generation (the hash of the document) and the licence of the store
    CORE::CDataTableQuery query;
    CAssetCatalogue::TRowVector rows;
    TAssetStoreStatus status = m_store->GetCatalogue().Select( "packs", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        document.status = status;
        document.message = "The packs cannot be read from the catalogue";
        return status;
    }
    CORE::CDataNode* packs = harvest.arguments.AddChild( "packs", GUCEF_DATATYPE_ARRAY );
    UInt32 withoutIndex = 0;
    for ( size_t r=0; r<rows.size(); ++r )
    {
        if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
        {
            document.status = ASSETSTORE_STATUS_CANCELLED;
            document.message = "The clip harvest was cancelled";
            return document.status;
        }
        const CORE::CString packId = CAssetCatalogue::GetText( rows[ r ], "pack_id" );
        CAssetPackIndexInfo info;
        CAssetPackRecord pack;
        if ( ASSETSTORE_STATUS_OK != m_store->GetPackIndexInfo( packId, false, info ) || CAssetPackIndexInfo::StateLoaded != info.state ||
             info.documentPath.IsNULLOrEmpty() || ASSETSTORE_STATUS_OK != m_store->GetPack( packId, pack ) )
        {
            ++withoutIndex;
            continue;
        }
        CORE::CDataNode* entry = packs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "packId", packId );
        entry->SetAttribute( "title", pack.m_title );
        entry->SetAttribute( "indexPath", info.documentPath );
        entry->SetAttribute( "generation", info.documentHash );
        entry->SetAttribute( "licenceId", pack.m_licence.m_licenceId );
        entry->SetAttribute( "licenceName", pack.m_licence.m_name );
        entry->SetAttribute( "licenceClass", pack.m_licence.m_licenceClass );
        CORE::CString::StringVector restrictions( pack.m_licence.m_restrictions.begin(), pack.m_licence.m_restrictions.end() );
        entry->SetValuesOfChildByName( "restrictions", restrictions );
    }
    status = hook->RunPipelineOperation( harvest, observer, document );
    document.document.SetAttribute( "packsWithoutIndex", withoutIndex );
    return status;
}

/*-------------------------------------------------------------------------*/

namespace {

bool
IsSourceForLearning( const CORE::CDataNode& source )
{
    return !source.GetAttributeValueOrChildValueByName( "noMachineLearning" ).AsBool( false, true );
}

/** Drops what a learning consumer may not see from a template: the sources, members and candidates of packs with noMachineLearning; false when nothing is left */
bool
FilterTemplateForLearning( CORE::CDataNode& entry, const CORE::CString::StringSet& restrictedPacks )
{
    const CORE::CDataNode* members = entry.FindChild( "members" );
    if ( GUCEF_NULL != members )
    {
        CORE::CDataNode kept( "members", GUCEF_DATATYPE_ARRAY );
        for ( CORE::CDataNode::const_iterator m = members->ConstBegin(); m != members->ConstEnd(); ++m )
            if ( restrictedPacks.end() == restrictedPacks.find( (*m)->GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true ) ) )
                kept.AddChild( *(*m) );
        if ( 0 == kept.GetNrOfDirectChildNodes() )
            return false;
        entry.DelChild( "members" );
        entry.AddChild( kept );
        const CORE::CDataNode* representative = entry.FindChild( "representative" );
        if ( GUCEF_NULL != representative &&
             restrictedPacks.end() != restrictedPacks.find( representative->GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true ) ) )
        {
            entry.DelChild( "representative" );
            CORE::CDataNode* replacement = entry.AddChild( *(*kept.ConstBegin()) );
            replacement->SetName( "representative" );
        }
    }
    const CORE::CDataNode* candidates = entry.FindChild( "candidates" );
    if ( GUCEF_NULL != candidates )
    {
        CORE::CDataNode keptCandidates( "candidates", GUCEF_DATATYPE_ARRAY );
        for ( CORE::CDataNode::const_iterator c = candidates->ConstBegin(); c != candidates->ConstEnd(); ++c )
        {
            const CORE::CDataNode* sources = (*c)->FindChild( "sources" );
            if ( GUCEF_NULL == sources )
                continue;
            CORE::CDataNode keptSources( "sources", GUCEF_DATATYPE_ARRAY );
            for ( CORE::CDataNode::const_iterator s = sources->ConstBegin(); s != sources->ConstEnd(); ++s )
                if ( IsSourceForLearning( *(*s) ) )
                    keptSources.AddChild( *(*s) );
            if ( 0 == keptSources.GetNrOfDirectChildNodes() )
                continue;
            CORE::CDataNode* candidate = keptCandidates.AddChild( *(*c) );
            candidate->DelChild( "sources" );
            candidate->AddChild( keptSources );
        }
        entry.DelChild( "candidates" );
        entry.AddChild( keptCandidates );
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::AnswerHarvestTemplates( const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetPipelineRequest stamped( request );
    if ( !StampHarvestPaths( stamped, result.message ) )
    {
        result.status = ASSETSTORE_STATUS_UNAVAILABLE;
        return result.status;
    }
    const CORE::CDataNode& args = stamped.arguments;
    const CORE::CString templatesPath = args.GetAttributeValueOrChildValueByName( "templatesPath" ).AsString( CORE::CString::Empty, true );
    const CORE::CString decisionsPath = args.GetAttributeValueOrChildValueByName( "decisionsPath" ).AsString( CORE::CString::Empty, true );
    const CORE::CString templateId = args.GetAttributeValueOrChildValueByName( "templateId" ).AsString( CORE::CString::Empty, true );
    const bool summary = args.GetAttributeValueOrChildValueByName( "summary" ).AsBool( false, true );
    const bool forLearning = args.GetAttributeValueOrChildValueByName( "forLearning" ).AsBool( false, true );

    result.document.SetName( "result" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.document.SetAttribute( "templatesPath", templatesPath );
    result.document.SetAttribute( "clipsFolder", args.GetAttributeValueOrChildValueByName( "clipsFolder" ).AsString( CORE::CString::Empty, true ) );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDataNode templates;
    if ( !vfs.FileExists( templatesPath ) )
    {
        // no harvest yet: an empty answer that says so
        result.document.SetAttribute( "harvested", false );
        result.document.AddChild( "templates", GUCEF_DATATYPE_ARRAY );
        result.message = "There is no clip harvest yet: start the job harvest-clips";
        result.status = ASSETSTORE_STATUS_OK;
        return result.status;
    }
    if ( !vfs.LoadFile( templates, templatesPath, "json" ) )
    {
        result.status = ASSETSTORE_STATUS_IO_ERROR;
        result.message = "The rig templates " + templatesPath + " cannot be read";
        return result.status;
    }
    CORE::CDataNode decisions;
    const CORE::CDataNode* decided = GUCEF_NULL;
    if ( vfs.FileExists( decisionsPath ) && vfs.LoadFile( decisions, decisionsPath, "json" ) )
        decided = decisions.FindChild( "candidates" );

    result.document.SetAttribute( "harvested", true );
    result.document.SetAttribute( "producedUtc", templates.GetAttributeValueOrChildValueByName( "producedUtc" ).AsString( CORE::CString::Empty, true ) );
    const CORE::CDataNode* counts = templates.FindChild( "counts" );
    if ( GUCEF_NULL != counts )
        result.document.AddChild( *counts );
    CORE::CString::StringVector problems;
    templates.GetValuesOfChildByName( "problems", problems );
    result.document.SetValuesOfChildByName( "problems", problems );

    // the packs a learning consumer may not see
    CORE::CString::StringSet restrictedPacks;
    if ( forLearning )
    {
        const CORE::CDataNode* packs = templates.FindChild( "packs" );
        if ( GUCEF_NULL != packs )
            for ( CORE::CDataNode::const_iterator p = packs->ConstBegin(); p != packs->ConstEnd(); ++p )
            {
                const CORE::CDataNode* licence = (*p)->FindChild( "licence" );
                CORE::CString::StringVector restrictions;
                if ( GUCEF_NULL != licence )
                    licence->GetValuesOfChildByName( "restrictions", restrictions );
                if ( restrictions.end() != std::find( restrictions.begin(), restrictions.end(), CAssetLicence::NoMachineLearning ) )
                    restrictedPacks.insert( (*p)->GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true ) );
            }
    }

    CORE::CDataNode* answer = result.document.AddChild( "templates", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* source = templates.FindChild( "templates" );
    UInt32 found = 0;
    if ( GUCEF_NULL != source )
    {
        for ( CORE::CDataNode::const_iterator t = source->ConstBegin(); t != source->ConstEnd(); ++t )
        {
            const CORE::CString id = (*t)->GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
            if ( !templateId.IsNULLOrEmpty() && id != templateId )
                continue;
            CORE::CDataNode entry( *(*t) );
            entry.SetName( CORE::CString::Empty );
            if ( forLearning && !FilterTemplateForLearning( entry, restrictedPacks ) )
                continue;
            ++found;
            UInt32 accepted = 0;
            UInt32 rejected = 0;
            UInt32 total = 0;
            CORE::CDataNode* candidates = entry.FindChild( "candidates" );
            if ( GUCEF_NULL != candidates )
            {
                for ( CORE::CDataNode::iterator c = candidates->Begin(); c != candidates->End(); ++c )
                {
                    CORE::CDataNode& candidate = *(*c);
                    ++total;
                    const CORE::CString candidateId = candidate.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
                    const CORE::CDataNode* decision = GUCEF_NULL != decided ? decided->FindChild( candidateId ) : GUCEF_NULL;
                    CORE::CString state = "pending";
                    CORE::CString::StringVector tags;
                    if ( GUCEF_NULL != decision )
                    {
                        state = decision->GetAttributeValueOrChildValueByName( "state" ).AsString( state, true );
                        decision->GetValuesOfChildByName( "tags", tags );
                        candidate.SetAttribute( "clip", decision->GetAttributeValueOrChildValueByName( "clip" ).AsString( CORE::CString::Empty, true ) );
                        candidate.SetAttribute( "decidedUtc", decision->GetAttributeValueOrChildValueByName( "decidedUtc" ).AsString( CORE::CString::Empty, true ) );
                    }
                    if ( tags.empty() )
                    {
                        const CORE::CString proposed = candidate.GetAttributeValueOrChildValueByName( "proposedTag" ).AsString( CORE::CString::Empty, true );
                        if ( !proposed.IsNULLOrEmpty() )
                            tags.push_back( proposed );
                    }
                    candidate.SetAttribute( "state", state );
                    candidate.SetValuesOfChildByName( "tags", tags );
                    if ( "accepted" == state )
                        ++accepted;
                    else
                    if ( "rejected" == state )
                        ++rejected;
                }
                if ( summary )
                    entry.DelChild( "candidates" );
            }
            entry.SetAttribute( "candidateCount", total );
            entry.SetAttribute( "accepted", accepted );
            entry.SetAttribute( "rejected", rejected );
            answer->AddChild( entry );
        }
    }
    if ( !templateId.IsNULLOrEmpty() && 0 == found )
    {
        result.status = ASSETSTORE_STATUS_NOT_FOUND;
        result.message = "The harvest has no template " + templateId;
        return result.status;
    }
    result.document.SetAttribute( "forLearning", forLearning );
    result.status = ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------*/

CAssetPipelineRequest
CLocalAssetStoreService::StampLicenceBypass( const CAssetPipelineRequest& request ) const
{GUCEF_TRACE;

    CAssetPipelineRequest stamped( request );
    MT::CScopeMutex lock( m_lock );
    stamped.bypassLicence = m_config.licence.bypassStoreRestrictions && !request.machineCaller;
    stamped.service = const_cast< CLocalAssetStoreService* >( this );
    return stamped;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ApplyStorageScanSettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_store )
        return;
    CAssetLicenceSettings licence;
    CAssetStorageScanSettings scan;
    {
        MT::CScopeMutex lock( m_lock );
        licence = m_config.licence;
        scan = m_config.scan;
    }
    CAssetStorageScanSettings::TVendorLicenceMap entries;
    CORE::CString problem;
    if ( !CAssetStorageScanSettings::ParseVendorLicences( scan.vendorLicences, entries, problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: " << problem );
    m_store->SetLicenceSettings( licence );
    m_store->SetStorageScanSettings( scan );
}

/*-------------------------------------------------------------------------*/

CORE::JobSchedulerPtr
CLocalAssetStoreService::GetScanScheduler( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_scanScheduler;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::UpdateScanSchedule( bool atStart )
{GUCEF_TRACE;

    MT::CScopeMutex changeLock( m_scanScheduleLock );
    CORE::CString key;
    CORE::CString wanted;
    CORE::CString current;
    bool once = false;
    {
        MT::CScopeMutex lock( m_lock );
        key = m_scheduleKey;
        wanted = m_config.scan.schedule;
        once = atStart && m_config.scan.atStart;
        current = m_scanSchedule;
    }
    if ( key.IsNULLOrEmpty() || !m_catalogueOpen )
        return;
    CORE::CCronSchedule cron;
    if ( !wanted.IsNULLOrEmpty() && !cron.FromCronString( wanted ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The schedule \"" << wanted << "\" of the storage scan is not a cron expression: the storage is not scanned by schedule" );
        wanted.Clear();
    }
    if ( wanted == current && !once )
        return;
    CORE::JobSchedulerPtr scheduler = GetScanScheduler();
    if ( scheduler.IsNULL() )
    {
        CORE::CJobSchedulerSettings settings;
        settings.SetHostName( "assetstore-scan-" + key );
        scheduler = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateJobScheduler( settings, GetPulseGenerator() );
        CORE::CString error;
        if ( scheduler.IsNULL() || !scheduler->Start( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The scheduler of the storage scan cannot start: " << error );
            return;
        }
        MT::CScopeMutex lock( m_lock );
        m_scanScheduler = scheduler;
    }
    CAssetStorageScanScheduleTaskData data;
    data.serviceKey = key;
    CORE::CDataNode payload;
    data.ToPayload( payload );
    if ( wanted != current )
    {
        if ( !current.IsNULLOrEmpty() )
            scheduler->RemoveJob( ScanScheduleJobId );
        bool added = false;
        if ( !wanted.IsNULLOrEmpty() )
        {
            CORE::CJobDefinition job;
            job.SetId( ScanScheduleJobId );
            job.SetTitle( "Storage scan" );
            job.SetTaskTypeName( CAssetStorageScanScheduleTaskConsumer::TaskType );
            job.SetPayload( payload );
            job.SetTrigger( CORE::CJobTrigger::Schedule( CORE::CSchedule( cron ) ) );
            CORE::CString error;
            added = scheduler->AddJob( job, error );
            if ( !added )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The schedule of the storage scan cannot be added: " << error );
            }
        }
        {
            MT::CScopeMutex lock( m_lock );
            m_scanSchedule = added ? wanted : CORE::CString::Empty;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The storage scan " << ( added ? "is scheduled at \"" + wanted + "\" (UTC)" : CORE::CString( "has no schedule" ) ) );
    }
    if ( once )
    {
        CORE::CJobDefinition job;
        job.SetId( ScanAtStartJobId );
        job.SetTitle( "Storage scan at the start" );
        job.SetTaskTypeName( CAssetStorageScanScheduleTaskConsumer::TaskType );
        job.SetPayload( payload );
        job.SetTrigger( CORE::CJobTrigger::OnceAt( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() + ScanAtStartDelayMs ) );
        job.SetMissedRunPolicy( CORE::JOBMISSEDRUNPOLICY_RUN_ONCE );
        CORE::CString error;
        if ( !scheduler->AddJob( job, error ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The storage scan at the start cannot be added: " << error );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::StopScanSchedule( void )
{GUCEF_TRACE;

    MT::CScopeMutex changeLock( m_scanScheduleLock );
    CORE::JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_scanScheduler;
        m_scanScheduler.Unlink();
        m_scanSchedule.Clear();
    }
    if ( scheduler.IsNULL() )
        return;
    const CORE::CString hostName = scheduler->GetName();
    scheduler.Unlink();
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterJobScheduler( hostName );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartScheduledScan( const CORE::CString& serviceKey, CORE::CString& jobId, CORE::CString& message )
{GUCEF_TRACE;

    // as StartScheduledSync(): the start counts as a call of the service
    CLocalAssetStoreService* service = GUCEF_NULL;
    {
        MT::CScopeMutex registryLock( ScheduleRegistryLock() );
        TScheduleRegistry::iterator i = ScheduleRegistry().find( serviceKey );
        if ( i != ScheduleRegistry().end() )
        {
            service = (*i).second;
            ++service->m_pendingCalls;
        }
    }
    if ( GUCEF_NULL == service )
    {
        message = "the service of the schedule is not open";
        return ASSETSTORE_STATUS_UNAVAILABLE;
    }
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::ScanStorage;
    CAssetServiceResult started;
    TAssetStoreStatus status = ASSETSTORE_STATUS_FAILED;
    try
    {
        status = service->StartPipelineJob( CORE::CString::Empty, request, started );
        message = started.message;
    }
    catch ( const std::exception& e )
    {
        message = CORE::CString( "an exception ended the start: " ) + e.what();
    }
    jobId = started.id;
    service->CallEnded();
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::StartStorageScanJob( const CORE::CString& commandId, const CAssetPipelineRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    CORE::CString unavailable;
    const TAssetStoreStatus available = NeedCatalogue( unavailable );
    if ( ASSETSTORE_STATUS_OK != available )
        return Refuse( available, unavailable, result );
    if ( request.machineCaller )
        return Refuse( ASSETSTORE_STATUS_REFUSED, "A storage scan is started by the owner", result );

    SPipelineJob job;
    job.request = request;
    job.name = "Storage scan";
    job.message = "Waiting for its turn";
    job.createdAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    job.updatedAtMs = job.createdAtMs;
    job.dispatched = true;
    CORE::CString runningKey;
    {
        MT::CScopeMutex lock( m_lock );
        // one scan at a time: the key of the one that runs is the answer
        for ( size_t i=0; i<m_pipelineJobs.size() && runningKey.IsNULLOrEmpty(); ++i )
            if ( CAssetPipelineOperations::ScanStorage == m_pipelineJobs[ i ].request.operation && !AssetJobStateIsFinal( m_pipelineJobs[ i ].state ) )
                runningKey = m_pipelineJobs[ i ].key;
        if ( runningKey.IsNULLOrEmpty() )
        {
            job.key = "pj" + CORE::ToString( ++m_pipelineCounter );
            m_pipelineJobs.push_back( job );
        }
    }
    if ( !runningKey.IsNULLOrEmpty() )
    {
        result.id = PipelineJobPrefix + runningKey;
        result.relatedId = result.id;
        result.status = ASSETSTORE_STATUS_ALREADY_EXISTS;
        result.message = "A storage scan runs already: " + result.id;
        RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
        return result.status;
    }
    result.id = PipelineJobPrefix + job.key;
    // the scan holds a thread of the pool for as long as it runs: the other calls and the jobs it waits for keep theirs
    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_config.threadPoolName );
    const UInt32 workers = m_reprocessGuard.GetRunning() + 2;
    if ( !threadPool.IsNULL() && threadPool->GetDesiredMinNrOfWorkerThreads() < workers )
        threadPool->SetDesiredMinNrOfWorkerThreads( workers );
    CAssetServiceCall call( CAssetServiceOperations::StartPipelineJob, commandId );
    if ( QueueCall( call, job.key ).HasNoFuture() )
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == job.key )
            {
                m_pipelineJobs[ i ].state = ASSETJOB_STATE_FAILED;
                m_pipelineJobs[ i ].status = ASSETSTORE_STATUS_FAILED;
                m_pipelineJobs[ i ].message = "The job could not be queued";
            }
        result.status = ASSETSTORE_STATUS_FAILED;
        result.message = "The job could not be queued";
    }
    else
        result.status = ASSETSTORE_STATUS_OK;
    NotifyJobChanged( result.id );
    RememberCommand( commandId, CAssetServiceOperations::StartPipelineJob, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunStorageScanJob( const CORE::CString& key, const CORE::CFutureResultSource& source, CAssetServiceDocument& document )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_store )
    {
        document.message = "The primary store is not open";
        return ASSETSTORE_STATUS_UNAVAILABLE;
    }
    // one run of the scan: a busy lock ends it with a timeout_exception, RunPipelineJob() runs it again. Every run goes over
    // the storage from the start; what a run left half done is made again by the next one, as after a cancellation
    CStorageScanJobObserver observer( *this, key );
    CAssetStorageScan scan( *m_store, &observer, &source );
    CAssetStorageScanReport report;
    const TAssetStoreStatus status = scan.Run( report );
    document.document.SetName( "result" );
    document.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    report.Serialize( document.document, settings );
    document.document.SetAttribute( "summary", report.message );
    document.message = report.message;
    return status;
}

/*-------------------------------------------------------------------------*/

CIAssetStorageScanObserver::EPackHold
CLocalAssetStoreService::TryHoldPackForScan( const CORE::CString& packId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CIAssetStorageScanObserver::EPackHold hold = CIAssetStorageScanObserver::PACK_HELD;
    for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
    {
        const SPipelineJob& job = m_pipelineJobs[ i ];
        // a reprocessing job that was not dispatched waits behind the scan; every other job of the pack goes first
        if ( ( job.packId != packId && job.request.packId != packId ) || AssetJobStateIsFinal( job.state ) || !job.dispatched )
            continue;
        if ( ASSETJOB_STATE_RUNNING == job.state )
            return CIAssetStorageScanObserver::PACK_BUSY_RUNNING;
        hold = CIAssetStorageScanObserver::PACK_BUSY_QUEUED;
    }
    for ( size_t i=0; i<m_conversions.size(); ++i )
    {
        if ( m_conversions[ i ].packId != packId )
            continue;
        if ( ASSETJOB_STATE_RUNNING == m_conversions[ i ].state )
            return CIAssetStorageScanObserver::PACK_BUSY_RUNNING;
        if ( ASSETJOB_STATE_QUEUED == m_conversions[ i ].state )
            hold = CIAssetStorageScanObserver::PACK_BUSY_QUEUED;
    }
    if ( CIAssetStorageScanObserver::PACK_HELD == hold )
        m_scanHeldPacks.insert( packId );
    return hold;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ReleasePackFromScan( const CORE::CString& packId )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_scanHeldPacks.erase( packId );
    }
    // a reprocessing job of the pack that waited for the scan may start
    DispatchReprocessJobs();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteScannedPack( const CORE::CString& packId, bool added )
{GUCEF_TRACE;

    RecordChange( added ? ASSETCHANGE_PACK_ADDED : ASSETCHANGE_PACK_UPDATED, packId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NotePipelineProgress( const CORE::CString& key, UInt32 done, UInt32 total, const CORE::CString& assetPath )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_pipelineJobs.size(); ++i )
            if ( m_pipelineJobs[ i ].key == key )
            {
                m_pipelineJobs[ i ].done = done;
                m_pipelineJobs[ i ].total = total;
                m_pipelineJobs[ i ].message = assetPath;
            }
    }
    NotifyJobChanged( PipelineJobPrefix + key );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RenderSheet( const CAssetPipelineRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CIAssetRenderHook* hook = GetRenderHook();
    if ( GUCEF_NULL == hook )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "No renderer is given to the service";
        return result.status;
    }
    return hook->Render( request, result );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::MakeStoreInfo( const TAssetStoreProviderPtr& provider, CAssetStoreInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    info.storeId = provider->GetProviderId();
    info.displayName = provider->GetDisplayName();
    info.iconName = provider->GetIconName();
    info.homePageUrl = provider->GetHomePageUrl();
    info.signInKind = provider->GetSignInKind();
    info.signedIn = provider->IsSignedIn();

    MT::CScopeMutex lock( m_lock );
    // what the store told of the end of its session holds until it is signed in again
    info.sessionEnded = m_endedSessions.find( info.storeId ) != m_endedSessions.end();

    const TSignInRunMap::const_iterator run = m_signInRuns.find( info.storeId );
    const TStoreSignInInfoMap::const_iterator known = m_signInInfos.find( info.storeId );
    if ( run != m_signInRuns.end() )
    {
        info.signInState = ASSETSTORE_SIGNINSTATE_IN_PROGRESS;
        info.message = "Waiting for the person to finish the sign in";
    }
    else
    if ( info.sessionEnded || ( !info.signedIn && known != m_signInInfos.end() && ASSETSTORE_SIGNINSTATE_EXPIRED == (*known).second.state ) )
    {
        // the store refused the session: it is not one that works, whatever the provider still holds
        info.signedIn = false;
        info.signInState = ASSETSTORE_SIGNINSTATE_EXPIRED;
        info.message = "The session ended: sign in again";
    }
    else
    if ( info.signedIn )
        info.signInState = ASSETSTORE_SIGNINSTATE_SIGNED_IN;
    else
    if ( known != m_signInInfos.end() && ASSETSTORE_SIGNINSTATE_FAILED == (*known).second.state )
    {
        info.signInState = ASSETSTORE_SIGNINSTATE_FAILED;
        info.message = (*known).second.message;
    }
    else
    {
        info.signInState = ASSETSTORE_SIGNINSTATE_SIGNED_OUT;
        if ( known != m_signInInfos.end() )
            info.message = (*known).second.problem.IsNULLOrEmpty() ? (*known).second.message : (*known).second.problem;
        if ( info.message.IsNULLOrEmpty() && ASSETSTORE_SIGNIN_WEB_SESSION == info.signInKind )
            info.message = "Signed out: this service has no browser (no browser sidecar): sign in to the store in your own browser and hand its session over to the service (ImportWebSession)";
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::WatchProviders( void )
{GUCEF_TRACE;

    CAssetStoreRegistry& registry = CAssetStoreGlobal::Instance()->GetRegistry();
    CORE::CString::StringVector ids;
    registry.GetProviderIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        TAssetStoreProviderPtr provider;
        if ( !registry.TryGetProvider( ids[ i ], provider ) || provider.IsNULL() )
            continue;
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_watchedProviders.find( ids[ i ] ) != m_watchedProviders.end() )
                continue;
            m_watchedProviders.insert( ids[ i ] );
        }
        // the sign in state follows the session of the provider
        TEventCallback callback( this, &CLocalAssetStoreService::OnSessionStateChanged );
        SubscribeTo( provider.GetPointerAlways(), CIAssetStoreProvider::SessionStateChangedEvent, callback );
        // a store that signs in on its web site tells when the session ended, as apart from a sign out
        AUTH::CWebSessionSignIn* webSignIn = ASSETSTORE_SIGNIN_WEB_SESSION == provider->GetSignInKind() ? provider->GetWebSessionSignIn() : GUCEF_NULL;
        if ( GUCEF_NULL != webSignIn )
        {
            TEventCallback endedCallback( this, &CLocalAssetStoreService::OnWebSessionEnded );
            SubscribeTo( webSignIn, AUTH::CWebSessionSignIn::SessionEndedEvent, endedCallback );
        }
    }
    ConfigureProviders();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ConfigureProviders( void )
{GUCEF_TRACE;

    // what the stores need to sign in on the server, once per provider
    CAssetStoreRegistry& registry = CAssetStoreGlobal::Instance()->GetRegistry();
    CORE::CString::StringVector ids;
    registry.GetProviderIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        TAssetStoreProviderPtr provider;
        if ( !registry.TryGetProvider( ids[ i ], provider ) || provider.IsNULL() )
            continue;
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_configuredProviders.find( ids[ i ] ) != m_configuredProviders.end() )
                continue;
            m_configuredProviders.insert( ids[ i ] );
        }
        CORE::CString problem;
        const bool configured = provider->ConfigureSignIn( m_config.signIn, problem );
        {
            MT::CScopeMutex lock( m_lock );
            m_signInInfos[ ids[ i ] ].wasSignedIn = provider->IsSignedIn();
        }
        if ( !configured || !problem.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the store " << ids[ i ] << " cannot sign in on this service: " << problem );
            MT::CScopeMutex lock( m_lock );
            m_signInInfos[ ids[ i ] ].problem = problem.IsNULLOrEmpty() ? CORE::CString( "The store cannot sign in on this service" ) : problem;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NotifyStoreState( const CORE::CString& storeId )
{GUCEF_TRACE;

    TAssetStoreProviderPtr provider;
    if ( !CAssetStoreGlobal::Instance()->GetRegistry().TryGetProvider( storeId, provider ) || provider.IsNULL() )
        return;
    CAssetStoreInfo info;
    MakeStoreInfo( provider, info );
    Raise( StoreStateChangedEvent, info );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnSessionStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == storeId )
        return;
    TAssetStoreProviderPtr provider;
    if ( CAssetStoreGlobal::Instance()->GetRegistry().TryGetProvider( storeId->GetData(), provider ) && !provider.IsNULL() )
    {
        const bool signedIn = provider->IsSignedIn();
        MT::CScopeMutex lock( m_lock );
        SStoreSignInInfo& info = m_signInInfos[ storeId->GetData() ];
        if ( signedIn )
        {
            // a sign in ends what is known of the end of the session
            m_endedSessions.erase( storeId->GetData() );
            info.state = ASSETSTORE_SIGNINSTATE_SIGNED_IN;
            info.message.Clear();
        }
        else
        if ( info.wasSignedIn && m_signInRuns.find( storeId->GetData() ) == m_signInRuns.end() && ASSETSTORE_SIGNINSTATE_SIGNED_OUT != info.state )
        {
            // a session that was there and is gone without a sign out: it ended
            info.state = ASSETSTORE_SIGNINSTATE_EXPIRED;
        }
        info.wasSignedIn = signedIn;
    }
    NotifyStoreState( storeId->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnWebSessionEnded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == storeId )
        return;
    {
        MT::CScopeMutex lock( m_lock );
        m_endedSessions.insert( storeId->GetData() );
    }
    NotifyStoreState( storeId->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnProviderAdded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    WatchProviders();
    NotifyObservers( StoresChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnProviderRemoved( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* storeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != storeId )
    {
        MT::CScopeMutex lock( m_lock );
        m_watchedProviders.erase( storeId->GetData() );
    }
    NotifyObservers( StoresChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnLocationStateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* locationId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == locationId )
        return;
    TAssetLocationInfoVector locations;
    GetLocationInfos( locations );
    for ( size_t i=0; i<locations.size(); ++i )
        if ( locations[ i ].location.locationId == locationId->GetData() )
            Raise( LocationStateChangedEvent, locations[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnImageReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CAssetStoreImageCache::TImageReadyEventData* ready = static_cast< const CAssetStoreImageCache::TImageReadyEventData* >( eventData );
    if ( GUCEF_NULL == ready )
        return;
    const CAssetStoreImageCache::SImageReadyData& data = ready->GetData();
    CAssetThumbnail image;
    image.url = data.url;
    image.size = data.maxSize;
    image.kind = "listing";
    image.pixels = data.pixels;
    image.status = data.status;
    image.message = data.message;
    Raise( ListingImageReadyEvent, image );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ListStores( CAssetStoreInfoPage& result )
{GUCEF_TRACE;

    result.Clear();
    WatchProviders();
    CAssetStoreRegistry& registry = CAssetStoreGlobal::Instance()->GetRegistry();
    CORE::CString::StringVector ids;
    registry.GetProviderIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        // the primary store is the catalogue of the service, not one of its online stores
        if ( CPrimaryAssetStore::ProviderId == ids[ i ] )
            continue;
        TAssetStoreProviderPtr provider;
        if ( !registry.TryGetProvider( ids[ i ], provider ) || provider.IsNULL() )
            continue;
        CAssetStoreInfo info;
        MakeStoreInfo( provider, info );
        result.entries.push_back( info );
    }
    result.total = result.entries.size();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::GetStoreProvider( const CORE::CString& storeId, TAssetStoreProviderPtr& provider )
{GUCEF_TRACE;

    return CAssetStoreGlobal::Instance()->GetRegistry().TryGetProvider( storeId, provider ) && !provider.IsNULL();
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::QueryLibrary( const CORE::CString& storeId, const CAssetStoreQuery& query, CAssetStoreLibraryPage& result )
{GUCEF_TRACE;

    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( storeId, provider ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    const TAssetStoreStatus status = provider->QueryLibrary( query, result );
    NoteStoreStatus( storeId, status );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetStoreItem( const CORE::CString& storeId, const CORE::CString& itemId, CAssetStoreItem& result )
{GUCEF_TRACE;

    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( storeId, provider ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    const TAssetStoreStatus status = provider->GetItem( itemId, result );
    NoteStoreStatus( storeId, status );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::EnqueueDownload( const CORE::CString& commandId, const CAssetDownloadRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::EnqueueDownload, result ) )
        return result.status;
    if ( GUCEF_NULL == m_manager )
        return Refuse( ASSETSTORE_STATUS_UNAVAILABLE, "The asset store service is not open", result );
    if ( request.formatId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "No format is given", result );
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    if ( request.forIngest )
    {
        CORE::CString message;
        status = NeedCatalogue( message );
        if ( ASSETSTORE_STATUS_OK != status )
            return Refuse( status, message, result );
        status = m_store->EnqueueDownload( *m_manager, request, result.id );
        if ( ASSETSTORE_STATUS_OK == status )
        {
            SAddJob add;
            add.jobId = result.id;
            add.keep = request.keep;
            add.locationId = request.locationId;
            add.ingestRequested = false;
            {
                MT::CScopeMutex lock( m_lock );
                m_addJobs.push_back( add );
            }
            SaveServiceState();
        }
    }
    else
    {
        status = m_manager->Enqueue( request.providerId, request.itemId, request.formatId, request.fileIds, request.destination, false, result.id, request.itemTitle );
    }
    result.status = status;
    if ( ASSETSTORE_STATUS_OK != status )
        result.message = "The download of " + ( request.itemTitle.IsNULLOrEmpty() ? request.itemId : request.itemTitle ) + " cannot be queued";
    RememberCommand( commandId, CAssetServiceOperations::EnqueueDownload, result );
    return status;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::TryGetListingImage( const CORE::CString& url, UInt32 size, CAssetThumbnail& image )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_imageCache || url.IsNULLOrEmpty() )
        return false;
    IMAGE::TPixelMapPtr pixels;
    if ( !m_imageCache->TryGetImage( url, size, pixels ) )
        return false;
    image.Clear();
    image.url = url;
    image.size = size;
    image.kind = "listing";
    image.pixels = pixels;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::RequestListingImage( const CORE::CString& url, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_imageCache || url.IsNULLOrEmpty() )
        return false;
    m_imageCache->RequestImage( url, size );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::CancelListingImage( const CORE::CString& url, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_imageCache )
        m_imageCache->CancelRequest( url, size );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SignOut( const CORE::CString& commandId, const CORE::CString& storeId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SignOut, result ) )
        return result.status;
    // the provider ends its session on the thread of the pulse generator, where its sign in flows run
    RunSignInCommand( SSignInCommand::KIND_SIGN_OUT, storeId, CORE::CString::Empty, AUTH::CSecretString(), result );
    RememberCommand( commandId, CAssetServiceOperations::SignOut, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetSignInPrompts( CAssetSignInPromptPage& result )
{GUCEF_TRACE;

    result.Clear();
    MT::CScopeMutex lock( m_lock );
    result.entries = m_prompts;
    result.total = result.entries.size();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetKeyringState( void ) const
{GUCEF_TRACE;

    const AUTH::CKeyringSession* session = m_config.signIn.keyringSession;
    if ( GUCEF_NULL == session )
        return "none";
    if ( !session->IsSetUp() )
        return "notSetUp";
    return session->IsLocked() ? "locked" : "unlocked";
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunSignInCommand( SSignInCommand::EKind kind, const CORE::CString& storeId, const CORE::CString& promptId,
                                           const AUTH::CSecretString& answer, CAssetServiceResult& result )
{GUCEF_TRACE;

    TSignInCommandPtr command( GUCEF_NEW SSignInCommand() );
    command->kind = kind;
    command->storeId = storeId;
    command->promptId = promptId;
    command->answer = answer;

    if ( !m_open )
    {
        command->status = ASSETSTORE_STATUS_UNAVAILABLE;
        command->message = "The asset store service is not open";
    }
    else
    if ( IsOnNotificationThread() )
    {
        // the thread where the sign in flows run: at once
        ExecuteSignInCommand( *command );
    }
    else
    {
        {
            MT::CScopeMutex lock( m_lock );
            m_signInQueue.push_back( command );
        }
        CSignInWakeup* wakeup = m_signInWakeup;
        if ( GUCEF_NULL != wakeup )
            wakeup->Wake();

        // the pulse generator runs on its own thread: this one waits for it, it never pumps it
        const UInt32 maxWaitMs = 30000;
        UInt32 waitedMs = 0;
        while ( 0 == command->done.Load() && waitedMs < maxWaitMs )
        {
            MT::ThreadDelay( 2 );
            waitedMs += 2;
        }
        if ( 0 == command->done.Load() )
        {
            command->abandoned.Store( 1 );
            command->status = ASSETSTORE_STATUS_TIMED_OUT;
            command->message = "The service did not take up the sign in in time";
        }
    }

    result.status = command->status;
    result.message = command->message;
    result.id = command->id;
    command->answer.Clear();
    return result.status;
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnSignInWake( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ProcessSignInCommands();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::OnSignInTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PollSignInRuns();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ProcessSignInCommands( void )
{GUCEF_TRACE;

    TSignInCommandVector commands;
    {
        MT::CScopeMutex lock( m_lock );
        commands = m_signInQueue;
        m_signInQueue.clear();
    }
    for ( size_t i=0; i<commands.size(); ++i )
    {
        if ( 0 == commands[ i ]->abandoned.Load() )
            ExecuteSignInCommand( *commands[ i ] );
        commands[ i ]->answer.Clear();
        commands[ i ]->done.Store( 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ExecuteSignInCommand( SSignInCommand& command )
{GUCEF_TRACE;

    switch ( command.kind )
    {
        case SSignInCommand::KIND_BEGIN:        BeginSignInOnThread( command ); break;
        case SSignInCommand::KIND_ANSWER:       AnswerPromptOnThread( command ); break;
        case SSignInCommand::KIND_CANCEL:       CancelSignInOnThread( command ); break;
        case SSignInCommand::KIND_SIGN_OUT:     SignOutOnThread( command ); break;
        default:
        {
            command.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            command.message = "The sign in operation is not known";
        }
    }
    UpdateSignInTimer();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::UpdateSignInTimer( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_signInTimer )
        return;
    bool running = false;
    {
        MT::CScopeMutex lock( m_lock );
        running = !m_signInRuns.empty();
    }
    if ( running != m_signInTimer->GetEnabled() )
        m_signInTimer->SetEnabled( running );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::BeginSignInOnThread( SSignInCommand& command )
{GUCEF_TRACE;

    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( command.storeId, provider ) )
    {
        command.status = ASSETSTORE_STATUS_NOT_FOUND;
        command.message = "The store " + command.storeId + " is not known";
        return;
    }
    command.id = command.storeId;
    const TAssetStoreSignInKind kind = provider->GetSignInKind();
    if ( ASSETSTORE_SIGNIN_NONE == kind )
    {
        command.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        command.message = "The store " + provider->GetDisplayName() + " needs no sign in";
        return;
    }
    if ( ASSETSTORE_SIGNIN_WEB_SESSION == kind )
    {
        command.status = ASSETSTORE_STATUS_BROWSER_UNAVAILABLE;
        command.message = "Signing in to " + provider->GetDisplayName() + " needs the browser sidecar, which is not available on this service";
        return;
    }
    CIAssetStoreInteractiveSignIn* signIn = provider->GetInteractiveSignIn();
    if ( GUCEF_NULL == signIn )
    {
        command.status = ASSETSTORE_STATUS_UNSUPPORTED;
        command.message = "The store " + provider->GetDisplayName() + " cannot be signed in through the service";
        return;
    }
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_signInRuns.find( command.storeId ) != m_signInRuns.end() )
        {
            // the person finishes the one that runs
            command.status = ASSETSTORE_STATUS_OK;
            command.message = "A sign in to " + provider->GetDisplayName() + " runs already";
            return;
        }
    }

    TAssetSignInPromptVector prompts;
    CORE::CString reason;
    if ( !signIn->Begin( prompts, reason ) )
    {
        command.status = ASSETSTORE_STATUS_UNAVAILABLE;
        command.message = reason.IsNULLOrEmpty() ? CORE::CString( "The sign in could not start" ) : reason;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the sign in to the store " << command.storeId << " could not start: " << command.message );
        {
            MT::CScopeMutex lock( m_lock );
            SStoreSignInInfo& info = m_signInInfos[ command.storeId ];
            info.state = ASSETSTORE_SIGNINSTATE_FAILED;
            info.message = command.message;
        }
        NotifyStoreState( command.storeId );
        return;
    }

    const Int64 now = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    UInt32 promptSeconds = 0;
    {
        MT::CScopeMutex lock( m_lock );
        promptSeconds = m_config.signInPromptSeconds;
    }
    const Int64 expires = now + (Int64) promptSeconds * 1000;
    SSignInRun run;
    run.provider = provider;
    run.storeId = command.storeId;
    run.expiresMs = expires;
    TAssetSignInPromptVector raised;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<prompts.size(); ++i )
        {
            CAssetSignInPrompt prompt = prompts[ i ];
            prompt.storeId = command.storeId;
            prompt.promptId = command.storeId + "-" + CORE::ToString( ++m_promptCounter );
            if ( 0 == prompt.expiresUtcMs || prompt.expiresUtcMs > expires )
                prompt.expiresUtcMs = expires;
            run.promptIds.push_back( prompt.promptId );
            m_prompts.push_back( prompt );
            raised.push_back( prompt );
        }
        m_signInRuns[ command.storeId ] = run;
        SStoreSignInInfo& info = m_signInInfos[ command.storeId ];
        info.state = ASSETSTORE_SIGNINSTATE_IN_PROGRESS;
        info.message.Clear();
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the sign in to the store " << command.storeId << " began, " << raised.size() << " steps wait for the person" );
    for ( size_t i=0; i<raised.size(); ++i )
        Raise( SignInPromptEvent, raised[ i ] );
    NotifyStoreState( command.storeId );
    command.status = ASSETSTORE_STATUS_OK;
    command.message = "The sign in began: the steps of the person come as prompts";
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::AnswerPromptOnThread( SSignInCommand& command )
{GUCEF_TRACE;

    CAssetSignInPrompt prompt;
    bool found = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_prompts.size() && !found; ++i )
            if ( m_prompts[ i ].promptId == command.promptId )
            {
                prompt = m_prompts[ i ];
                found = true;
            }
    }
    if ( !found )
    {
        command.status = ASSETSTORE_STATUS_NOT_FOUND;
        command.message = "The step " + command.promptId + " is not known or it ended";
        return;
    }
    command.id = prompt.storeId;
    if ( prompt.expiresUtcMs > 0 && (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() >= prompt.expiresUtcMs )
    {
        EndSignInRun( prompt.storeId, ASSETSTORE_SIGNINSTATE_FAILED, "The step of the sign in was not finished in time: start the sign in again" );
        command.status = ASSETSTORE_STATUS_TIMED_OUT;
        command.message = "The step of the sign in expired: start the sign in again";
        return;
    }
    if ( !prompt.sensitiveAnswer )
    {
        command.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        command.message = "This step takes no answer";
        return;
    }

    TAssetStoreProviderPtr provider;
    CIAssetStoreInteractiveSignIn* signIn = GUCEF_NULL;
    if ( GetStoreProvider( prompt.storeId, provider ) )
        signIn = provider->GetInteractiveSignIn();
    if ( GUCEF_NULL == signIn )
    {
        command.status = ASSETSTORE_STATUS_NOT_FOUND;
        command.message = "The store of the step is gone";
        return;
    }

    CORE::CString reason;
    if ( !signIn->Answer( prompt.kind, command.answer, reason ) )
    {
        // the step stays open for another try, up to a few
        UInt32 wrong = 0;
        {
            MT::CScopeMutex lock( m_lock );
            TSignInRunMap::iterator run = m_signInRuns.find( prompt.storeId );
            if ( run != m_signInRuns.end() )
                wrong = ++(*run).second.wrongAnswers;
        }
        command.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        command.message = reason.IsNULLOrEmpty() ? CORE::CString( "The answer was not taken" ) : reason;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: an answer to the sign in to the store " << prompt.storeId << " was not taken" );
        if ( wrong >= 5 )
        {
            signIn->Cancel();
            EndSignInRun( prompt.storeId, ASSETSTORE_SIGNINSTATE_FAILED, "Too many wrong answers: start the sign in again" );
            command.message = "Too many wrong answers: the sign in ended, start it again";
        }
        return;
    }
    // the answer is taken: its step is done, the sign in goes on at the store (the timer follows it)
    ClosePrompt( prompt.promptId );
    command.status = ASSETSTORE_STATUS_OK;
    command.message = "The answer was taken: signing in";
    PollSignInRuns();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::CancelSignInOnThread( SSignInCommand& command )
{GUCEF_TRACE;

    command.id = command.storeId;
    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( command.storeId, provider ) )
    {
        command.status = ASSETSTORE_STATUS_NOT_FOUND;
        command.message = "The store " + command.storeId + " is not known";
        return;
    }
    bool running = false;
    {
        MT::CScopeMutex lock( m_lock );
        running = m_signInRuns.find( command.storeId ) != m_signInRuns.end();
    }
    command.status = ASSETSTORE_STATUS_OK;
    if ( !running )
    {
        command.message = "No sign in runs";
        return;
    }
    CIAssetStoreInteractiveSignIn* signIn = provider->GetInteractiveSignIn();
    if ( GUCEF_NULL != signIn )
        signIn->Cancel();
    EndSignInRun( command.storeId, ASSETSTORE_SIGNINSTATE_SIGNED_OUT, "The sign in was cancelled" );
    command.message = "The sign in was cancelled";
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::SignOutOnThread( SSignInCommand& command )
{GUCEF_TRACE;

    command.id = command.storeId;
    TAssetStoreProviderPtr provider;
    if ( !GetStoreProvider( command.storeId, provider ) )
    {
        command.status = ASSETSTORE_STATUS_NOT_FOUND;
        command.message = "The store " + command.storeId + " is not known";
        return;
    }
    CIAssetStoreInteractiveSignIn* signIn = provider->GetInteractiveSignIn();
    bool running = false;
    {
        MT::CScopeMutex lock( m_lock );
        running = m_signInRuns.find( command.storeId ) != m_signInRuns.end();
    }
    if ( running )
    {
        if ( GUCEF_NULL != signIn )
            signIn->Cancel();
        EndSignInRun( command.storeId, ASSETSTORE_SIGNINSTATE_SIGNED_OUT, CORE::CString::Empty );
    }
    const bool done = provider->SignOut();
    command.status = done ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED;
    {
        MT::CScopeMutex lock( m_lock );
        SStoreSignInInfo& info = m_signInInfos[ command.storeId ];
        info.state = ASSETSTORE_SIGNINSTATE_SIGNED_OUT;
        info.message.Clear();
        info.wasSignedIn = provider->IsSignedIn();
        m_endedSessions.erase( command.storeId );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: signed out of the store " << command.storeId );
    NotifyStoreState( command.storeId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::PollSignInRuns( void )
{GUCEF_TRACE;

    CORE::CString::StringVector storeIds;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TSignInRunMap::const_iterator r = m_signInRuns.begin(); r != m_signInRuns.end(); ++r )
            storeIds.push_back( (*r).first );
    }
    const Int64 now = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    for ( size_t i=0; i<storeIds.size(); ++i )
    {
        TAssetStoreProviderPtr provider;
        Int64 expires = 0;
        {
            MT::CScopeMutex lock( m_lock );
            TSignInRunMap::const_iterator run = m_signInRuns.find( storeIds[ i ] );
            if ( run == m_signInRuns.end() )
                continue;
            provider = (*run).second.provider;
            expires = (Int64) (*run).second.expiresMs;
        }
        CIAssetStoreInteractiveSignIn* signIn = provider->GetInteractiveSignIn();
        if ( GUCEF_NULL == signIn )
        {
            EndSignInRun( storeIds[ i ], ASSETSTORE_SIGNINSTATE_FAILED, "The sign in of the store is gone" );
            continue;
        }
        CORE::CString message;
        const TAssetStoreSignInState state = signIn->Update( message );
        if ( ASSETSTORE_SIGNINSTATE_SIGNED_IN == state )
            EndSignInRun( storeIds[ i ], ASSETSTORE_SIGNINSTATE_SIGNED_IN, message );
        else
        if ( ASSETSTORE_SIGNINSTATE_FAILED == state )
            EndSignInRun( storeIds[ i ], ASSETSTORE_SIGNINSTATE_FAILED, message.IsNULLOrEmpty() ? CORE::CString( "The sign in did not succeed" ) : message );
        else
        if ( ASSETSTORE_SIGNINSTATE_IN_PROGRESS != state )
            EndSignInRun( storeIds[ i ], ASSETSTORE_SIGNINSTATE_SIGNED_OUT, message );
        else
        if ( now >= expires )
        {
            // a person who does not come back: the step expires and the sign in ends, a new one gives new steps
            signIn->Cancel();
            EndSignInRun( storeIds[ i ], ASSETSTORE_SIGNINSTATE_FAILED, "The sign in was not finished in time: start it again" );
        }
    }
    UpdateSignInTimer();
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::EndSignInRun( const CORE::CString& storeId, TAssetStoreSignInState state, const CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString::StringVector promptIds;
    TAssetStoreProviderPtr provider;
    {
        MT::CScopeMutex lock( m_lock );
        TSignInRunMap::iterator run = m_signInRuns.find( storeId );
        if ( run == m_signInRuns.end() )
            return;
        promptIds = (*run).second.promptIds;
        provider = (*run).second.provider;
        m_signInRuns.erase( run );
        SStoreSignInInfo& info = m_signInInfos[ storeId ];
        info.state = state;
        info.message = message;
        if ( ASSETSTORE_SIGNINSTATE_SIGNED_IN == state )
        {
            info.wasSignedIn = true;
            m_endedSessions.erase( storeId );
        }
    }
    for ( size_t i=0; i<promptIds.size(); ++i )
        ClosePrompt( promptIds[ i ] );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the sign in to the store " << storeId << " ended: " << AssetStoreSignInStateToString( state ) );
    NotifyStoreState( storeId );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ClosePrompt( const CORE::CString& promptId )
{GUCEF_TRACE;

    CAssetSignInPrompt prompt;
    bool found = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TAssetSignInPromptVector::iterator i = m_prompts.begin(); i != m_prompts.end(); ++i )
            if ( (*i).promptId == promptId )
            {
                prompt = (*i);
                m_prompts.erase( i );
                found = true;
                break;
            }
    }
    if ( found )
        Raise( SignInPromptClosedEvent, prompt );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::NoteStoreStatus( const CORE::CString& storeId, TAssetStoreStatus status )
{GUCEF_TRACE;

    // the store refused the session of the person: it ended, and says so until a sign in makes a new one
    if ( ASSETSTORE_STATUS_SESSION_EXPIRED != status )
        return;
    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        SStoreSignInInfo& info = m_signInInfos[ storeId ];
        changed = ASSETSTORE_SIGNINSTATE_EXPIRED != info.state;
        info.state = ASSETSTORE_SIGNINSTATE_EXPIRED;
        info.message = "The session ended: sign in again";
        m_endedSessions.insert( storeId );
    }
    if ( changed )
        NotifyStoreState( storeId );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetOfflinePin( const CORE::CString& commandId, const CORE::CString& packId, bool pinned, CAssetServiceResult& result )
{GUCEF_TRACE;

    // the files of a store in this process are always at hand
    result.Clear();
    result.id = packId;
    result.message = "The files of the store of this process are always available";
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetResourceStatus( CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    result.document.SetName( "resources" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    TAssetJobEntryVector jobs;
    GetAllJobs( jobs );
    UInt32 running = 0;
    for ( size_t i=0; i<jobs.size(); ++i )
        if ( !jobs[ i ].IsEnded() )
            ++running;
    result.document.SetAttribute( "pendingCalls", m_pendingCalls.Load() );
    result.document.SetAttribute( "jobs", (UInt32) jobs.size() );
    result.document.SetAttribute( "jobsNotEnded", running );
    result.document.SetAttribute( "catalogueRevision", GetCatalogueRevision() );
    {
        MT::CScopeMutex lock( m_lock );
        result.document.SetAttribute( "journalEntries", (UInt32) m_journal.size() );
        result.document.SetAttribute( "commandsKept", (UInt32) m_commands.size() );
    }
    if ( GUCEF_NULL != m_imageCache )
    {
        result.document.SetAttribute( "listingImagesInMemory", m_imageCache->GetMemoryEntryCount() );
        result.document.SetAttribute( "listingImageBytes", m_imageCache->GetMemoryBytes() );
    }
    result.document.SetAttribute( "catalogueAvailable", IsCatalogueAvailable() );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::UpdatePackMetadata( const CORE::CString& commandId, const CAssetPackRecord& pack, UInt64 expectedRevision, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::UpdatePackMetadata, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( pack.m_packId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "No pack is given", result );
    const UInt64 revision = GetCatalogueRevision();
    if ( 0 != expectedRevision && expectedRevision != revision )
    {
        // the caller read the pack at another revision: what it changes could undo a change it did not see
        result.revision = revision;
        Refuse( ASSETSTORE_STATUS_REFUSED, "conflict: the catalogue is at revision " + CORE::ToString( revision ) + ", not " +
                CORE::ToString( expectedRevision ) + ": read the pack again", result );
        RememberCommand( commandId, CAssetServiceOperations::UpdatePackMetadata, result );
        return result.status;
    }
    CAssetCatalogueCuration curation( *m_store );
    status = curation.UpdatePackMetadata( pack, message );
    result.status = status;
    result.id = pack.m_packId;
    result.message = message;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_PACK_UPDATED, pack.m_packId );
        result.revision = GetCatalogueRevision();
    }
    RememberCommand( commandId, CAssetServiceOperations::UpdatePackMetadata, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetClassification( const CORE::CString& commandId, const CORE::CString& objectId, const CAssetClassification& classification, const CORE::CString& source, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetClassification, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    CAssetCatalogueCuration curation( *m_store );
    CORE::CString packId;
    status = curation.SetClassification( objectId, classification, source, packId, message );
    result.status = status;
    result.id = objectId;
    result.relatedId = packId;
    result.message = message;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_PACK_UPDATED, packId );
        result.revision = GetCatalogueRevision();
    }
    RememberCommand( commandId, CAssetServiceOperations::SetClassification, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RemoveCategoryMapping( const CORE::CString& commandId, const CORE::CString& sourceId, const CORE::CString& storeCategory, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::RemoveCategoryMapping, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( sourceId.IsNULLOrEmpty() || storeCategory.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "A mapping is named by its source and its store category", result );
    status = m_store->GetVocabulary().RemoveCategoryMapping( m_store->GetCatalogue(), sourceId, storeCategory );
    result.status = status;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_VOCABULARY, CORE::CString::Empty );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = ASSETSTORE_STATUS_NOT_FOUND == status ? "There is no mapping of " + storeCategory + " of " + sourceId : m_store->GetCatalogue().GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::RemoveCategoryMapping, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RemoveCategoryRule( const CORE::CString& commandId, const CORE::CString& ruleId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::RemoveCategoryRule, result ) )
        return result.status;
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    if ( ruleId.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "No rule is given", result );
    status = m_store->GetVocabulary().RemoveCategoryRule( m_store->GetCatalogue(), ruleId );
    result.status = status;
    result.id = ruleId;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        RecordChange( ASSETCHANGE_VOCABULARY, CORE::CString::Empty );
        result.revision = GetCatalogueRevision();
    }
    else
        result.message = ASSETSTORE_STATUS_NOT_FOUND == status ? "There is no rule " + ruleId : m_store->GetCatalogue().GetLastErrorMessage();
    RememberCommand( commandId, CAssetServiceOperations::RemoveCategoryRule, result );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::Reclassify( const CORE::CString& commandId, const CORE::CString::StringVector& packIds, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::Reclassify, result ) )
        return result.status;
    CORE::CString message;
    const TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    // a job of the service: the packs are read and written one by one, the call does not wait for them
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::Reclassify;
    request.arguments.SetName( "arguments" );
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !packIds.empty() )
        request.arguments.SetValuesOfChildByName( "packIds", packIds );
    QueuePipelineJob( CORE::CString::Empty, request, result );
    RememberCommand( commandId, CAssetServiceOperations::Reclassify, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunReclassifyJob( const CAssetPipelineRequest& request, CIAssetConversionObserver* observer, CAssetServiceDocument& document )
{GUCEF_TRACE;

    document.Clear();
    CORE::CString message;
    TAssetStoreStatus status = NeedCatalogue( message );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        document.status = status;
        document.message = message;
        return status;
    }
    CORE::CString::StringVector packIds;
    request.arguments.GetValuesOfChildByName( "packIds", packIds );
    if ( packIds.empty() )
    {
        CORE::CDataTableQuery query;
        CAssetCatalogue::TRowVector rows;
        status = m_store->GetCatalogue().Select( "packs", query, rows );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            document.status = status;
            document.message = "The packs cannot be read from the catalogue";
            return status;
        }
        for ( size_t r=0; r<rows.size(); ++r )
            packIds.push_back( CAssetCatalogue::GetText( rows[ r ], "pack_id" ) );
    }
    CAssetCatalogueCuration curation( *m_store );
    UInt32 packsChanged = 0;
    UInt32 assetsChanged = 0;
    UInt32 packsKept = 0;
    UInt32 failed = 0;
    CORE::CString::StringVector problems;
    for ( size_t p=0; p<packIds.size(); ++p )
    {
        if ( GUCEF_NULL != observer && observer->IsCancelRequested() )
        {
            document.status = ASSETSTORE_STATUS_CANCELLED;
            document.message = "The reclassification was cancelled after " + CORE::ToString( (UInt32) p ) + " of " + CORE::ToString( (UInt32) packIds.size() ) + " packs";
            return document.status;
        }
        bool changed = false;
        bool kept = false;
        UInt32 assets = 0;
        if ( ASSETSTORE_STATUS_OK != curation.ReclassifyPack( packIds[ p ], changed, assets, kept, message ) )
        {
            ++failed;
            if ( problems.size() < 20 )
                problems.push_back( message );
            continue;
        }
        if ( changed || assets > 0 )
        {
            ++packsChanged;
            RecordChange( ASSETCHANGE_PACK_UPDATED, packIds[ p ] );
        }
        assetsChanged += assets;
        if ( kept )
            ++packsKept;
        if ( GUCEF_NULL != observer )
            observer->OnConversionProgress( (UInt32) p + 1, (UInt32) packIds.size(), packIds[ p ] );
    }
    document.document.SetName( "result" );
    document.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.document.SetAttribute( "packs", (UInt32) packIds.size() );
    document.document.SetAttribute( "packsChanged", packsChanged );
    document.document.SetAttribute( "assetsChanged", assetsChanged );
    document.document.SetAttribute( "packsKept", packsKept );
    document.document.SetAttribute( "failed", failed );
    if ( !problems.empty() )
        document.document.SetValuesOfChildByName( "problems", problems );
    document.message = CORE::ToString( packsChanged ) + " of " + CORE::ToString( (UInt32) packIds.size() ) + " packs and " + CORE::ToString( assetsChanged ) +
                       " assets classified again; " + CORE::ToString( packsKept ) + " packs keep their classification" +
                       ( failed > 0 ? "; " + CORE::ToString( failed ) + " failed" : CORE::CString::Empty );
    document.document.SetAttribute( "summary", document.message );
    document.status = 0 == failed || failed < (UInt32) packIds.size() ? ASSETSTORE_STATUS_OK : ASSETSTORE_STATUS_FAILED;
    return document.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetAssetTags( const CORE::CString& commandId, const CORE::CString& assetId, const CORE::CString::StringSet& add,
                                       const CORE::CString::StringSet& remove, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CAssetServiceResult replay;
    if ( ReplayCommand( commandId, CAssetServiceOperations::SetAssetTags, replay ) )
    {
        // a repeat answers the tags as they are now
        result.status = replay.status;
        result.message = replay.message;
        CAssetCatalogueCuration curation( *m_store );
        CORE::CString::StringSet tags;
        curation.GetAssetTags( assetId, tags );
        result.document.SetName( "tags" );
        result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
        result.document.SetAttribute( "assetId", assetId );
        result.document.SetValuesOfChildByName( "tags", CORE::CString::StringVector( tags.begin(), tags.end() ) );
        result.document.SetAttribute( "replayed", true );
        return result.status;
    }
    TAssetStoreStatus status = NeedCatalogue( result.message );
    if ( ASSETSTORE_STATUS_OK != status )
        return result.status = status;
    CAssetCatalogueCuration curation( *m_store );
    CORE::CString::StringSet tags;
    CORE::CString packId;
    status = curation.SetAssetTags( assetId, add, remove, tags, packId, result.message );
    result.status = status;
    result.document.SetName( "tags" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.document.SetAttribute( "assetId", assetId );
    if ( ASSETSTORE_STATUS_OK == status )
    {
        result.document.SetAttribute( "packId", packId );
        result.document.SetValuesOfChildByName( "tags", CORE::CString::StringVector( tags.begin(), tags.end() ) );
        RecordChange( ASSETCHANGE_PACK_UPDATED, packId );
        result.document.SetAttribute( "revision", GetCatalogueRevision() );
    }
    CAssetServiceResult outcome;
    outcome.status = status;
    outcome.message = result.message;
    outcome.id = assetId;
    RememberCommand( commandId, CAssetServiceOperations::SetAssetTags, outcome );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::PutThumbnail( const CORE::CString& commandId, const CAssetThumbnail& thumbnail, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::PutThumbnail, result ) )
        return result.status;
    const CORE::CString folder = GetThumbnailFolder();
    if ( folder.IsNULLOrEmpty() )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "This store keeps no thumbnails of the catalogue: the pictures are rendered from the files", result );
    CORE::CString digest;
    CORE::CString message;
    if ( !GetThumbnailDigest( thumbnail.assetId, digest, message ) )
        return Refuse( ASSETSTORE_STATUS_NOT_FOUND, message, result );
    if ( !thumbnail.key.digest.IsNULLOrEmpty() && thumbnail.key.digest.Lowercase() != digest )
        return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The picture is of other content than the file of the asset in the catalogue", result );
    CAssetThumbnailKey key( thumbnail.key );
    key.digest = digest;
    if ( 0 == key.size )
        key.size = thumbnail.size;
    CORE::CString vfsPath;
    const TAssetStoreStatus status = CAssetThumbnailFiles::Put( folder, key, thumbnail.encoded, vfsPath, message );
    if ( ASSETSTORE_STATUS_OK != status )
        return Refuse( status, message, result );
    result.id = thumbnail.assetId;
    result.message = "The thumbnail is stored";
    RememberCommand( commandId, CAssetServiceOperations::PutThumbnail, result );
    CAssetThumbnail updated;
    updated.assetId = thumbnail.assetId;
    updated.key = key;
    updated.size = key.size;
    updated.kind = thumbnail.kind;
    updated.vfsPath = vfsPath;
    Raise( ThumbnailUpdatedEvent, updated );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::BeginUpload( const CORE::CString& commandId, const CORE::CString& name, UInt64 totalBytes, UInt32 fileCount, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "An upload is a function of a remote service: in this process the files are ingested from where they are", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::WriteUploadBlock( const CORE::CString& uploadId, const CORE::CString& relativePath, UInt64 offset, const CORE::CDynamicBuffer& data, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "An upload is a function of a remote service: in this process the files are ingested from where they are", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::CommitUpload( const CORE::CString& commandId, const CORE::CString& uploadId, const CAssetIngestRequest& ingest, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "An upload is a function of a remote service: in this process the files are ingested from where they are", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::AbortUpload( const CORE::CString& commandId, const CORE::CString& uploadId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "An upload is a function of a remote service: in this process the files are ingested from where they are", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::BeginSignIn( const CORE::CString& commandId, const CORE::CString& storeId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::BeginSignIn, result ) )
        return result.status;
    RunSignInCommand( SSignInCommand::KIND_BEGIN, storeId, CORE::CString::Empty, AUTH::CSecretString(), result );
    RememberCommand( commandId, CAssetServiceOperations::BeginSignIn, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::CancelSignIn( const CORE::CString& commandId, const CORE::CString& storeId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::CancelSignIn, result ) )
        return result.status;
    RunSignInCommand( SSignInCommand::KIND_CANCEL, storeId, CORE::CString::Empty, AUTH::CSecretString(), result );
    RememberCommand( commandId, CAssetServiceOperations::CancelSignIn, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ImportWebSession( const CORE::CString& commandId, const CORE::CString& storeId, const AUTH::CSecretString& sessionSecret, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::ImportWebSession, result ) )
        return result.status;
    result.id = storeId.Lowercase();
    TAssetStoreProviderPtr provider;
    if ( !m_open )
    {
        result.status = ASSETSTORE_STATUS_UNAVAILABLE;
        result.message = "The asset store service is not open";
    }
    else
    if ( storeId.IsNULLOrEmpty() || !GetStoreProvider( storeId, provider ) || provider.IsNULL() )
    {
        result.status = ASSETSTORE_STATUS_NOT_FOUND;
        result.message = "The store " + storeId + " is not known";
    }
    else
    if ( ASSETSTORE_SIGNIN_WEB_SESSION != provider->GetSignInKind() )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "The store " + storeId + " does not sign in with the session of a web browser";
    }
    else
    {
        bool running = false;
        {
            MT::CScopeMutex lock( m_lock );
            running = m_signInRuns.find( provider->GetProviderId() ) != m_signInRuns.end();
        }
        AUTH::CWebSession session;
        if ( running )
        {
            result.status = ASSETSTORE_STATUS_ALREADY_EXISTS;
            result.message = "A sign in of the store " + storeId + " runs on the service: cancel it first";
        }
        else
        if ( !session.FromSecret( sessionSecret ) )
        {
            result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            result.message = "What was handed over is not a web session (" + AUTH::CWebSession::FormatName + ")";
        }
        else
        if ( !session.storeId.IsNULLOrEmpty() && session.storeId.Lowercase() != provider->GetProviderId().Lowercase() )
        {
            result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
            result.message = "The web session is one of the store " + session.storeId + ", not of " + provider->GetProviderId();
        }
        else
        {
            // the provider keeps what is the store's, sealed; nothing of a value is in the message
            CORE::CString message;
            result.status = provider->ImportWebSession( session, message );
            result.message = message;
        }
        session.Clear();
    }

    if ( ASSETSTORE_STATUS_OK == result.status )
    {
        const CORE::CString id = provider->GetProviderId();
        {
            // a session that is there ends what was known of the end of the last one
            MT::CScopeMutex lock( m_lock );
            SStoreSignInInfo& info = m_signInInfos[ id ];
            info.state = ASSETSTORE_SIGNINSTATE_SIGNED_IN;
            info.message.Clear();
            info.wasSignedIn = true;
            m_endedSessions.erase( id );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: took over a web session of the store " << id << ": " << result.message );
        NotifyStoreState( id );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: a web session of the store " << storeId << " was not taken: " << AssetStoreStatusToString( result.status ) << ": " << result.message );
    }
    RememberCommand( commandId, CAssetServiceOperations::ImportWebSession, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::AnswerPrompt( const CORE::CString& commandId, const CORE::CString& promptId, const AUTH::CSecretString& answer, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::AnswerPrompt, result ) )
        return result.status;
    RunSignInCommand( SSignInCommand::KIND_ANSWER, CORE::CString::Empty, promptId, answer, result );
    RememberCommand( commandId, CAssetServiceOperations::AnswerPrompt, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RequestExport( const CORE::CString& commandId, const CORE::CString::StringVector& assetIds, const CORE::CString& profile, const CORE::CString& format, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "An export is not available in the store of this process in this version", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RequestLocalCopy( const CORE::CString& commandId, const CAssetLocalCopyRequest& request, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "A local copy is a function of a remote service: the files of the store of this process are local already", result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::LockKeyring( const CORE::CString& commandId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    AUTH::CKeyringSession* session = m_config.signIn.keyringSession;
    if ( GUCEF_NULL == session )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "This service has no keyring of saved store passwords", result );
    session->LockNow();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the keyring of the saved store passwords is locked" );
    result.message = "The keyring is locked";
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::UnlockKeyring( const CORE::CString& commandId, const AUTH::CSecretString& code, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    AUTH::CKeyringSession* session = m_config.signIn.keyringSession;
    if ( GUCEF_NULL == session )
        return Refuse( ASSETSTORE_STATUS_UNSUPPORTED, "This service has no keyring of saved store passwords", result );
    // the derivation of the key takes a while and runs on this thread: a thread of the RPC pool for a remote caller; the code is never kept
    const AUTH::TKeyringResult outcome = session->UnlockWithCode( code );
    switch ( outcome )
    {
        case AUTH::KEYRING_OK:
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: the keyring of the saved store passwords is unlocked" );
            result.message = "The keyring is unlocked";
            return ASSETSTORE_STATUS_OK;
        }
        case AUTH::KEYRING_WRONG_CODE:
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: a wrong keyring code was given" );
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The keyring code is wrong", result );
        }
        case AUTH::KEYRING_THROTTLED:
            return Refuse( ASSETSTORE_STATUS_RATE_LIMITED, "Too many wrong keyring codes: try again in " + CORE::ToString( ( session->GetRetryWaitInMs() + 999 ) / 1000 ) + " seconds", result );
        case AUTH::KEYRING_NOT_SET_UP:
            return Refuse( ASSETSTORE_STATUS_UNAVAILABLE, "The keyring has no code yet: set it up on the server first", result );
        case AUTH::KEYRING_BUSY:
            return Refuse( ASSETSTORE_STATUS_UNAVAILABLE, "The keyring is busy: try again", result );
        case AUTH::KEYRING_INVALID_CODE:
            return Refuse( ASSETSTORE_STATUS_INVALID_ARGUMENT, "The keyring code is empty or too long", result );
        case AUTH::KEYRING_TAMPERED:
            return Refuse( ASSETSTORE_STATUS_FAILED, "The file of the keyring fails its check", result );
        default:
            return Refuse( ASSETSTORE_STATUS_FAILED, "The keyring cannot be unlocked here", result );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::ReindexFromStorage( const CORE::CString& commandId, CAssetServiceResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( ReplayCommand( commandId, CAssetServiceOperations::ReindexFromStorage, result ) )
        return result.status;
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::IndexPack;
    request.force = true;
    request.arguments.SetName( "arguments" );
    request.arguments.SetAttribute( "fromStorage", true );
    StartPipelineJob( CORE::CString::Empty, request, result );
    RememberCommand( commandId, CAssetServiceOperations::ReindexFromStorage, result );
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::CountRuleMatches( const CAssetCategoryRule& rule, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    result.status = ASSETSTORE_STATUS_UNSUPPORTED;
    result.message = "The preview of a category rule is not available in the store of this process in this version";
    return result.status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetAuditRecords( const CORE::CString& pageToken, UInt32 maxEntries, CAssetServiceDocument& result )
{GUCEF_TRACE;

    // the audit of the run-time settings, oldest first
    result.Clear();
    const UInt32 offset = ParsePageToken( pageToken );
    const UInt32 count = ClampPageEntries( maxEntries );
    GUCEF::vector< CORE::CDataNode > entries;
    m_settingOverrides.GetAuditEntries( offset, count, entries );
    const UInt32 total = m_settingOverrides.GetAuditCount();
    result.document.Clear();
    result.document.SetName( "auditRecords" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.document.SetAttribute( "total", total );
    CORE::CDataNode* list = result.document.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    for ( size_t e=0; e<entries.size(); ++e )
        list->AddChild( entries[ e ] );
    if ( offset + (UInt32) entries.size() < total )
        result.nextPageToken = MakePageToken( offset + (UInt32) entries.size() );
    result.status = ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::GetThumbnailFolder( void ) const
{GUCEF_TRACE;

    if ( m_thumbnailsMounted )
        return CAssetStoreServiceConfig::ThumbnailsVfsRoot;
    if ( GUCEF_NULL == m_store )
        return CORE::CString::Empty;
    const CORE::CString root = m_store->GetLocationRoot( m_config.primaryStore.defaultLocationId.IsNULLOrEmpty() && !m_config.primaryStore.locations.empty() ?
                                                         m_config.primaryStore.locations[ 0 ].locationId : m_config.primaryStore.defaultLocationId );
    return CAssetThumbnailFiles::MakeFolder( root );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::GetThumbnailDigest( const CORE::CString& id, CORE::CString& digest, CORE::CString& message ) const
{GUCEF_TRACE;

    static const CORE::CString packPrefix = "pack:";
    if ( 0 == id.HasSubstr( packPrefix ) && id.Length() > packPrefix.Length() )
    {
        digest = CAssetThumbnailFiles::MakePackDigest( id.CutChars( packPrefix.Length(), true ) );
        return true;
    }
    CAssetRecord asset;
    if ( ASSETSTORE_STATUS_OK != const_cast< CLocalAssetStoreService* >( this )->GetAsset( id, asset ) )
    {
        message = "There is no asset " + id;
        return false;
    }
    for ( size_t f=0; f<asset.m_files.size(); ++f )
    {
        if ( "main" == asset.m_files[ f ].role && !asset.m_files[ f ].digest.IsNULLOrEmpty() )
        {
            digest = asset.m_files[ f ].digest.Lowercase();
            return true;
        }
    }
    for ( size_t f=0; f<asset.m_files.size(); ++f )
    {
        if ( !asset.m_files[ f ].digest.IsNULLOrEmpty() )
        {
            digest = asset.m_files[ f ].digest.Lowercase();
            return true;
        }
    }
    message = "The asset " + id + " has no file with a digest";
    return false;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetThumbnails( const CORE::CString::StringVector& assetIds, UInt32 size, CAssetThumbnailPage& result )
{GUCEF_TRACE;

    // the stored pictures of the catalogue: found by the digest of the content; one entry per id, in the order of the ids
    result.Clear();
    const CORE::CString folder = GetThumbnailFolder();
    if ( folder.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_UNSUPPORTED;
    if ( assetIds.size() > MaxStatPaths )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    for ( size_t i=0; i<assetIds.size(); ++i )
    {
        CAssetThumbnail entry;
        entry.assetId = assetIds[ i ];
        entry.kind = 0 == assetIds[ i ].HasSubstr( "pack:" ) ? "auto" : "thumbnail";
        entry.size = size;
        CORE::CString digest;
        CORE::CString message;
        if ( !GetThumbnailDigest( assetIds[ i ], digest, message ) )
        {
            entry.status = ASSETSTORE_STATUS_NOT_FOUND;
            entry.message = message;
        }
        else
        if ( CAssetThumbnailFiles::Find( folder, digest, size, entry.key, entry.vfsPath ) )
        {
            entry.size = entry.key.size;
            entry.status = ASSETSTORE_STATUS_OK;
        }
        else
        {
            entry.key.digest = digest;
            entry.status = ASSETSTORE_STATUS_NOT_FOUND;
            entry.message = "No thumbnail is stored for this asset yet";
        }
        result.entries.push_back( entry );
    }
    result.total = result.entries.size();
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalAssetStoreService::MakeRestrictionKey( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    const CORE::CString packFolder = m_store->GetPackFolderOfVfsPath( vfsPath );
    if ( !packFolder.IsNULLOrEmpty() )
        return packFolder;

    // not in a pack folder of the area layout: what lies in one directory is in one pack (the legacy layout) or in none
    const Int32 lastSlash = vfsPath.HasChar( '/', false );
    return CORE::CString( "dir:" ) + ( lastSlash > 0 ? vfsPath.SubstrFromRange( 0, (UInt32) lastSlash ) : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::GetRestrictionsOfPath( const CORE::CString& vfsPath, CORE::CString::StringSet& flags ) const
{GUCEF_TRACE;

    bool inPack = false;
    if ( ASSETSTORE_STATUS_OK == CheckRestrictionsOfPath( vfsPath, flags, inPack ) )
        return inPack;
    // no answer: a caller that cannot be told so keeps the content
    flags.insert( CAssetLicence::NoRedistribution );
    flags.insert( CAssetLicence::NoMachineLearning );
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::CheckRestrictionsOfPath( const CORE::CString& vfsPath, CORE::CString::StringSet& flags, bool& inPack ) const
{GUCEF_TRACE;

    flags.clear();
    inPack = false;
    if ( GUCEF_NULL == m_store )
        return ASSETSTORE_STATUS_OK;
    // a published project has its licence in a file of its own, which changes without the catalogue
    if ( m_store->IsProjectPath( vfsPath ) )
        return m_store->CheckRestrictionsOfVfsPath( vfsPath.ReplaceChar( '\\', '/' ), flags, inPack );
    // the answer per pack folder (per directory outside the pack folders) is kept while the catalogue does not change
    const UInt64 revision = m_revisionKept.Load();
    const CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    const CORE::CString cacheKey = MakeRestrictionKey( path );
    {
        MT::CScopeMutex lock( m_restrictionLock );
        TPathRestrictionMap::const_iterator i = m_pathRestrictions.find( cacheKey );
        if ( i != m_pathRestrictions.end() && i->second.revision == revision )
        {
            flags = i->second.flags;
            inPack = i->second.inPack;
            return ASSETSTORE_STATUS_OK;
        }
    }
    SPathRestriction entry;
    entry.revision = revision;
    const TAssetStoreStatus status = m_store->CheckRestrictionsOfVfsPath( path, entry.flags, entry.inPack );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;      // nothing is kept: the next call asks again
    MT::CScopeMutex lock( m_restrictionLock );
    if ( m_pathRestrictions.size() > 4096 )
        m_pathRestrictions.clear();
    m_pathRestrictions[ cacheKey ] = entry;
    flags = entry.flags;
    inPack = entry.inPack;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::KeepListingRestrictions( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_store )
        return ASSETSTORE_STATUS_UNAVAILABLE;
    if ( HasListingRestrictionsKept() )
        return ASSETSTORE_STATUS_OK;
    // read before the folders: a change while they are read makes them old at once
    const UInt64 revision = m_revisionKept.Load();
    CPrimaryAssetStore::TFolderRestrictionMap folders;
    const TAssetStoreStatus status = m_store->GetRestrictedPackFolders( folders );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    MT::CScopeMutex lock( m_restrictionLock );
    m_listingFolders.swap( folders );
    m_listingRevision = revision;
    m_listingKept = true;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::HasListingRestrictionsKept( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_restrictionLock );
    return m_listingKept && m_listingRevision == m_revisionKept.Load();
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::TryGetListingRestrictionsKept( const CORE::CString& vfsPath, CORE::CString::StringSet& flags ) const
{GUCEF_TRACE;

    flags.clear();
    if ( GUCEF_NULL == m_store )
        return false;
    if ( m_store->IsProjectPath( vfsPath ) )
    {
        // the licence record of the project is read once a second for what lies in one directory
        const CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
        const CORE::CString key = MakeRestrictionKey( path ) + "|" + path.SubstrToChar( '/', false );
        const UInt64 now = MT::PrecisionTickCount();
        const UInt64 maxAge = MT::PrecisionTimerResolution();
        {
            MT::CScopeMutex lock( m_restrictionLock );
            TPathRestrictionMap::const_iterator i = m_projectListing.find( key );
            if ( i != m_projectListing.end() && now - i->second.revision < maxAge )
            {
                flags = i->second.flags;
                return true;
            }
        }
        SPathRestriction entry;
        entry.revision = now;
        if ( ASSETSTORE_STATUS_OK != m_store->CheckRestrictionsOfVfsPath( path, entry.flags, entry.inPack ) )
            return false;
        MT::CScopeMutex lock( m_restrictionLock );
        if ( m_projectListing.size() > 1024 )
            m_projectListing.clear();
        m_projectListing[ key ] = entry;
        flags = entry.flags;
        return true;
    }
    MT::CScopeMutex lock( m_restrictionLock );
    const bool current = m_listingKept && m_listingRevision == m_revisionKept.Load();
    return m_store->GetRestrictionsOfListedPath( vfsPath, current ? &m_listingFolders : GUCEF_NULL, flags );
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::TryGetRestrictionsOfPathKept( const CORE::CString& vfsPath, CORE::CString::StringSet& flags, bool& inPack ) const
{GUCEF_TRACE;

    flags.clear();
    inPack = false;
    if ( GUCEF_NULL == m_store )
        return false;
    // the licence of a published project is one small file, which is read each time: no query of the catalogue either
    if ( m_store->IsProjectPath( vfsPath ) )
    {
        return ASSETSTORE_STATUS_OK == m_store->CheckRestrictionsOfVfsPath( vfsPath.ReplaceChar( '\\', '/' ), flags, inPack );
    }

    // no query of the catalogue here: the key is made from the settings of the locations and the path alone
    const CORE::CString cacheKey = MakeRestrictionKey( vfsPath.ReplaceChar( '\\', '/' ) );
    const UInt64 revision = m_revisionKept.Load();
    MT::CScopeMutex lock( m_restrictionLock );
    TPathRestrictionMap::const_iterator i = m_pathRestrictions.find( cacheKey );
    if ( i == m_pathRestrictions.end() || i->second.revision != revision )
        return false;
    flags = i->second.flags;
    inPack = i->second.inPack;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::GetCatalogueDigestOfPath( const CORE::CString& vfsPath, UInt64& sizeBytes, CORE::CString& sha256Hex ) const
{GUCEF_TRACE;

    sizeBytes = 0;
    sha256Hex.Clear();
    if ( GUCEF_NULL == m_store )
        return false;
    const CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    const CORE::CString packFolder = m_store->GetPackFolderOfVfsPath( path );
    if ( packFolder.IsNULLOrEmpty() )
        return false;
    const UInt64 revision = m_revisionKept.Load();
    for ( int attempt=0; attempt<2; ++attempt )
    {
        {
            MT::CScopeMutex lock( m_packFilesLock );
            TPackFilesMap::const_iterator pack = m_packFiles.find( packFolder );
            if ( pack != m_packFiles.end() && pack->second.revision == revision )
            {
                GUCEF::map< CORE::CString, CAssetFileRecord >::const_iterator file = pack->second.files.find( path );
                if ( file == pack->second.files.end() || file->second.sizeBytes < 0 || file->second.digest.Length() != 64 )
                    return false;
                sizeBytes = (UInt64) file->second.sizeBytes;
                sha256Hex = file->second.digest.Lowercase();
                return true;
            }
        }
        if ( 0 != attempt )
            break;

        // not kept (or of an older catalogue): the files of the pack are asked of the catalogue, once, whoever of the threads comes first
        MT::CScopeMutex build( m_packFilesBuildLock );
        {
            MT::CScopeMutex lock( m_packFilesLock );
            TPackFilesMap::const_iterator pack = m_packFiles.find( packFolder );
            if ( pack != m_packFiles.end() && pack->second.revision == revision )
                continue;
        }
        GUCEF::vector< CAssetFileRecord > files;
        SPackFiles made;
        made.revision = revision;
        if ( m_store->GetFilesOfPackFolder( packFolder, files ) )
        {
            for ( size_t f=0; f<files.size(); ++f )
                made.files[ files[ f ].path ] = files[ f ];
        }
        MT::CScopeMutex lock( m_packFilesLock );
        if ( m_packFiles.size() >= 64 || m_packFilesCount + (UInt32) made.files.size() > 500000 )
        {
            m_packFiles.clear();
            m_packFilesCount = 0;
        }
        m_packFilesCount += (UInt32) made.files.size();
        m_packFiles[ packFolder ] = made;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetMissingThumbnails( const CORE::CString& rendererId, const CORE::CString& rendererVersion, UInt32 size, UInt32 maxEntries, CAssetThumbnailPage& result )
{GUCEF_TRACE;

    // the thumbnail store of the catalogue is not available in this version
    result.Clear();
    return ASSETSTORE_STATUS_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::QueryUpload( const CORE::CString& uploadId, CAssetFileStatPage& result )
{GUCEF_TRACE;

    // uploads are a function of a remote service
    result.Clear();
    return ASSETSTORE_STATUS_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

const UInt64 CLocalAssetStoreService::DefaultRevisionStoreWarningBytes = 1024ULL * 1024ULL * 1024ULL;

/*-------------------------------------------------------------------------*/

bool
CLocalAssetStoreService::IsClosing( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_closing;
}

/*-------------------------------------------------------------------------*/

UInt64
CLocalAssetStoreService::GetRevisionStoreWarningBytes( void ) const
{GUCEF_TRACE;

    return m_config.revisions.GetAttributeValueOrChildValueByName( "storeWarningBytes" ).AsUInt64( DefaultRevisionStoreWarningBytes, true );
}

/*-------------------------------------------------------------------------*/

void
CLocalAssetStoreService::ApplyRevisionConfiguration( void )
{GUCEF_TRACE;

    if ( 0 == m_config.revisions.GetNrOfChildNodes() )
        return;
    CORE::CString problem;
    if ( !CAssetStoreGlobal::Instance()->ApplyRevisionConfiguration( m_config.revisions, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CLocalAssetStoreService: The configuration of the asset revisions (\"revisions\") is refused, the built-in kinds and targets stay: " << problem );
        return;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: The configuration of the asset revisions is applied: " << CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().GetKinds().size()
               << " adjustment kinds, " << CAssetStoreGlobal::Instance()->GetTargetTable().GetTargets().size() << " targets" );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::RunRevisionRequest( const CORE::CString& commandId, const CAssetRevisionRequest& request, bool makeCurrent, CAssetServiceDocument& result )
{GUCEF_TRACE;

    const CORE::CString operation = makeCurrent ? CAssetServiceOperations::SetCurrentRevision : CAssetServiceOperations::PublishRevision;
    result.Clear();
    const bool apply = request.IsApply();
    if ( apply )
    {
        CAssetServiceResult replay;
        if ( ReplayCommand( commandId, operation, replay ) )
        {
            result.status = replay.status;
            result.message = replay.message;
            result.jobId = replay.relatedId;
            result.document.SetName( "plan" );
            result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
            result.document.SetAttribute( "setId", replay.id );
            result.document.SetAttribute( "jobId", replay.relatedId );
            result.document.SetAttribute( "replayed", true );
            return result.status;
        }
    }
    CORE::CString problem;
    TAssetStoreStatus status = NeedCatalogue( problem );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        result.status = status;
        result.message = problem;
        return status;
    }
    if ( m_store->GetCatalogue().GetSchemaVersion() < CAssetRevisionRecords::SchemaVersion )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "The catalogue has no tables of asset revisions (schema version " + CORE::ToString( CAssetRevisionRecords::SchemaVersion ) + ")";
        return result.status;
    }
    if ( !apply && CAssetRevisionRequest::ModePreview != request.m_mode )
    {
        result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = "The mode " + request.m_mode + " is not known (preview, apply)";
        return result.status;
    }
    if ( apply && GUCEF_NULL == GetConverterHook() )
    {
        result.status = ASSETSTORE_STATUS_UNSUPPORTED;
        result.message = "The store has no converter to put revisions in place";
        return result.status;
    }

    CAssetPackRecord pack;
    m_store->GetPack( request.m_packId, pack );
    CAssetRevisionPlan plan( *m_store, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
    status = plan.Build( request, makeCurrent, pack.m_licence, result.document );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        result.status = status;
        result.message = plan.GetProblemCode() + ": " + plan.GetProblem();
        return status;
    }
    if ( !apply )
    {
        result.status = ASSETSTORE_STATUS_OK;
        result.message = "The " + ( makeCurrent ? CORE::CString( "make-current" ) : CORE::CString( "publication" ) ) + " of " + CORE::ToString( (UInt32) plan.GetRevisions().size() ) +
                         " asset(s) of pack " + request.m_packId + " needs the job " + plan.GetJobMode() + " and " + CORE::ToString( (UInt32) plan.GetMissingObjects().size() ) + " file(s) of content";
        // what would refuse the apply now is told here, so that nobody is asked to allow what then fails
        CORE::CString refusal;
        if ( GUCEF_NULL == GetConverterHook() )
            refusal = "The store has no converter to put revisions in place";
        else
            m_reprocessGuard.WouldAdmit( request.m_packId, request.m_machine, !request.m_machine, CountUnfinishedReprocessJobs(), (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs(), refusal, true );
        if ( !refusal.IsNULLOrEmpty() )
        {
            result.document.SetAttribute( "applyRefused", refusal );
            result.message += "; an apply would be refused now: " + refusal;
        }
        return result.status;
    }
    if ( request.m_previewDigest != plan.GetDigest() )
    {
        result.document.SetAttribute( "problemCode", CAssetRevisionPlan::ProblemPreviewStale );
        result.status = ASSETSTORE_STATUS_FAILED;
        result.message = CAssetRevisionPlan::ProblemPreviewStale + ": the plan changed since its preview: preview again";
        result.document.SetAttribute( "problem", result.message );
        return result.status;
    }

    // the content the store does not hold, from the folder of the caller (an upload the host committed, or a folder in process)
    const CAssetRevisionPlan::TObjectMap& missing = plan.GetMissingObjects();
    if ( !missing.empty() )
    {
        CAssetRevisionStore store( CPackStorageLayout( plan.GetRootPath() ), plan.GetLocationRoot() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        for ( CAssetRevisionPlan::TObjectMap::const_iterator m=missing.begin(); m!=missing.end(); ++m )
        {
            const CORE::CString source = request.m_sourceVfsFolder.IsNULLOrEmpty() ? CORE::CString::Empty : CPackStorageLayout::Join( request.m_sourceVfsFolder, (*m).first );
            if ( source.IsNULLOrEmpty() || !vfs.FileExists( source ) )
            {
                result.status = ASSETSTORE_STATUS_NOT_FOUND;
                result.message = CAssetRevisionWriter::ProblemMissingObject + ": the content " + (*m).first + " is not in the upload";
                result.document.SetAttribute( "problemCode", CAssetRevisionWriter::ProblemMissingObject );
                result.document.SetAttribute( "problem", result.message );
                return result.status;
            }
            status = store.PutObject( source, (*m).first, (*m).second, false, problem );
            if ( ASSETSTORE_STATUS_OK != status )
            {
                result.status = status;
                result.message = CAssetRevisionWriter::ProblemInvalidDigest + ": " + problem;
                result.document.SetAttribute( "problemCode", CAssetRevisionWriter::ProblemInvalidDigest );
                result.document.SetAttribute( "problem", result.message );
                return result.status;
            }
        }
    }

    // the set waits for the slot of its pack on the queue of the reprocessing
    CAssetRevisionSet set = plan.GetSet();
    set.createdUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    set.setId = CAssetRevisionSet::MakeSetId( set.packId, set.createdUtcMs );
    set.state = CAssetRevisionSet::StatePending;
    set.authorKind = request.m_machine ? CAssetRevisionSet::AuthorAgent : CAssetRevisionSet::AuthorOwner;
    set.authorDevice = request.m_authorDevice;
    set.authorClient = request.m_authorClient;
    set.authorCaller = request.m_caller.IsNULLOrEmpty() ? CORE::CString( "local" ) : request.m_caller;
    set.commandId = commandId;
    CAssetPipelineRequest jobRequest;
    CAssetRevisionJob::MakeRequest( set, plan.GetRevisions(), plan.GetJobMode(), set.authorCaller, request.m_machine, jobRequest );
    CAssetServiceResult started;
    status = QueuePipelineJob( CORE::CString::Empty, jobRequest, started );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        result.status = status;
        result.message = started.message;
        result.document.SetAttribute( "problem", started.message );
        return status;
    }
    result.status = ASSETSTORE_STATUS_OK;
    result.jobId = started.id;
    result.document.SetAttribute( "setId", set.setId );
    result.document.SetAttribute( "jobId", started.id );
    result.message = "The change set " + set.setId + " of pack " + set.packId + " is the job " + started.id;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CLocalAssetStoreService: " << result.message << " (" << set.kind << ", author " << set.authorKind << ", caller " << set.authorCaller << ")" );
    CAssetServiceResult outcome;
    outcome.status = ASSETSTORE_STATUS_OK;
    outcome.id = set.setId;
    outcome.relatedId = started.id;
    outcome.message = result.message;
    RememberCommand( commandId, operation, outcome );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::PublishRevision( const CORE::CString& commandId, const CAssetRevisionRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    return RunRevisionRequest( commandId, request, false, result );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::SetCurrentRevision( const CORE::CString& commandId, const CAssetRevisionRequest& request, CAssetServiceDocument& result )
{GUCEF_TRACE;

    return RunRevisionRequest( commandId, request, true, result );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The rows of a table of the revisions with the value in the column */
TAssetStoreStatus
SelectRevisionRows( CPrimaryAssetStore& store, const CORE::CString& table, const CORE::CString& column, const CORE::CString& value, CAssetCatalogue::TRowVector& rows )
{
    CORE::CDataTableQuery query;
    query.WhereEquals( column, CORE::CVariant( value ) );
    return store.GetCatalogue().Select( table, query, rows );
}

struct SByRevisionDescending
{
    bool operator()( const CAssetCatalogue::TRow& a, const CAssetCatalogue::TRow& b ) const
    {
        return CAssetCatalogue::GetInt( a, "revision" ) > CAssetCatalogue::GetInt( b, "revision" );
    }
};

}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetAssetRevisions( const CORE::CString& assetId, UInt32 pageIndex, UInt32 pageSize, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    TAssetStoreStatus status = NeedCatalogue( result.message );
    if ( ASSETSTORE_STATUS_OK != status )
        return result.status = status;
    if ( m_store->GetCatalogue().GetSchemaVersion() < CAssetRevisionRecords::SchemaVersion )
    {
        result.message = "The catalogue has no tables of asset revisions";
        return result.status = ASSETSTORE_STATUS_UNSUPPORTED;
    }
    if ( assetId.IsNULLOrEmpty() )
    {
        result.message = "No asset is given";
        return result.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    const UInt32 size = 0 == pageSize ? 50 : ( pageSize > 200 ? 200 : pageSize );
    CAssetCatalogue::TRowVector revisions;
    CAssetCatalogue::TRowVector states;
    CAssetCatalogue::TRowVector files;
    CAssetCatalogue::TRowVector sets;
    {
        // the rows of a pack are written again as a whole under the index lock: read under it, they are of one state
        MT::CScopeMutex indexLock( m_store->GetIndexLock() );
        if ( ASSETSTORE_STATUS_OK != ( status = SelectRevisionRows( *m_store, CAssetRevisionRecords::RevisionsTable, "asset_id", assetId, revisions ) ) ||
             ASSETSTORE_STATUS_OK != ( status = SelectRevisionRows( *m_store, CAssetRevisionRecords::AssetStateTable, "asset_id", assetId, states ) ) ||
             ASSETSTORE_STATUS_OK != ( status = SelectRevisionRows( *m_store, CAssetRevisionRecords::FilesTable, "asset_id", assetId, files ) ) )
        {
            result.message = "The revisions of the asset cannot be read";
            return result.status = status;
        }
        CORE::CString::StringSet setIds;
        for ( size_t r=0; r<revisions.size(); ++r )
            setIds.insert( CAssetCatalogue::GetText( revisions[ r ], "set_id" ) );
        if ( !setIds.empty() )
            m_store->GetCatalogue().SelectIn( CAssetRevisionRecords::SetsTable, "set_id", setIds, sets );
    }
    std::sort( revisions.begin(), revisions.end(), SByRevisionDescending() );

    CORE::CDataNode& document = result.document;
    document.SetName( "revisions" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "assetId", assetId );
    const CAssetCatalogue::TRow* state = states.empty() ? GUCEF_NULL : &states[ 0 ];
    document.SetAttribute( "currentRevision", GUCEF_NULL == state ? (Int64) 0 : CAssetCatalogue::GetInt( *state, "current_revision" ) );
    document.SetAttribute( "latestRevision", GUCEF_NULL == state ? (Int64) 0 : CAssetCatalogue::GetInt( *state, "latest_revision" ) );
    document.SetAttribute( "needsReview", GUCEF_NULL != state && CAssetCatalogue::GetBool( *state, "needs_review" ) );
    document.SetAttribute( "adjusted", GUCEF_NULL != state && CAssetCatalogue::GetBool( *state, "adjusted" ) );
    document.SetAttribute( "total", (UInt32) revisions.size() );
    {
        // every revision is kept: the room the revision store of the pack takes
        const CORE::CString packId = GUCEF_NULL != state ? CAssetCatalogue::GetText( *state, "pack_id" ) :
                                     ( revisions.empty() ? CORE::CString::Empty : CAssetCatalogue::GetText( revisions[ 0 ], "pack_id" ) );
        CAssetPackRecord pack;
        if ( !packId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == m_store->GetPack( packId, pack ) && m_store->IsLocationOnline( pack.m_locationId ) )
        {
            UInt64 bytes = 0;
            UInt32 objects = 0;
            if ( ASSETSTORE_STATUS_OK == CAssetRevisionStore( CPackStorageLayout( pack.m_rootPath ), m_store->GetLocationRoot( pack.m_locationId ) ).MeasureObjects( bytes, objects ) )
            {
                const UInt64 warningBytes = GetRevisionStoreWarningBytes();
                document.SetAttribute( "packId", pack.m_packId );
                document.SetAttribute( "packStoredBytes", bytes );
                document.SetAttribute( "packStoredObjects", objects );
                document.SetAttribute( "packStoreWarningBytes", warningBytes );
                document.SetAttribute( "packStoreAboveWarning", warningBytes > 0 && bytes > warningBytes );
            }
        }
    }
    document.SetAttribute( "pageIndex", pageIndex );
    document.SetAttribute( "pageSize", size );
    CORE::CDataNode* list = document.AddChild( "revisions", GUCEF_DATATYPE_ARRAY );
    const size_t first = (size_t) pageIndex * size;
    for ( size_t r=first; r<revisions.size() && r<first+size; ++r )
    {
        const CAssetCatalogue::TRow& row = revisions[ r ];
        const Int64 number = CAssetCatalogue::GetInt( row, "revision" );
        CORE::CDataNode* item = list->AddChild( "revision", GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "revision", number );
        item->SetAttribute( "state", CAssetCatalogue::GetText( row, "state" ) );
        item->SetAttribute( "setId", CAssetCatalogue::GetText( row, "set_id" ) );
        item->SetAttribute( "parentRevision", CAssetCatalogue::GetInt( row, "parent_revision" ) );
        item->SetAttribute( "revertsTo", CAssetCatalogue::GetInt( row, "reverts_to", -1 ) );
        item->SetAttribute( "createdMs", CAssetCatalogue::GetInt( row, "created_ms" ) );
        item->SetAttribute( "entryCount", CAssetCatalogue::GetInt( row, "entry_count" ) );
        item->SetAttribute( "totalBytes", CAssetCatalogue::GetInt( row, "total_bytes" ) );
        for ( size_t s=0; s<sets.size(); ++s )
        {
            if ( CAssetCatalogue::GetText( sets[ s ], "set_id" ) != CAssetCatalogue::GetText( row, "set_id" ) )
                continue;
            item->SetAttribute( "kind", CAssetCatalogue::GetText( sets[ s ], "kind" ) );
            item->SetAttribute( "notes", CAssetCatalogue::GetText( sets[ s ], "notes" ) );
            item->SetAttribute( "authorKind", CAssetCatalogue::GetText( sets[ s ], "author_kind" ) );
            item->SetAttribute( "authorDevice", CAssetCatalogue::GetText( sets[ s ], "author_device" ) );
            item->SetAttribute( "authorClient", CAssetCatalogue::GetText( sets[ s ], "author_client" ) );
            item->SetAttribute( "setState", CAssetCatalogue::GetText( sets[ s ], "state" ) );
        }
        UInt32 applied = 0;
        UInt32 needsReview = 0;
        CORE::CString::StringVector entries;
        for ( size_t f=0; f<files.size(); ++f )
        {
            if ( CAssetCatalogue::GetInt( files[ f ], "revision" ) != number )
                continue;
            entries.push_back( CAssetCatalogue::GetText( files[ f ], "entry" ) );
            const CORE::CString overlay = CAssetCatalogue::GetText( files[ f ], "overlay_state" );
            if ( CAssetRevisionEntry::OverlayApplied == overlay )
                ++applied;
            else
            if ( CAssetRevisionEntry::OverlayNeedsReview == overlay )
                ++needsReview;
        }
        item->SetValuesOfChildByName( "entries", entries );
        item->SetAttribute( "overlayApplied", applied );
        item->SetAttribute( "overlayNeedsReview", needsReview );
    }
    return result.status = ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetRevisionSet( const CORE::CString& setId, CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    TAssetStoreStatus status = NeedCatalogue( result.message );
    if ( ASSETSTORE_STATUS_OK != status )
        return result.status = status;
    if ( m_store->GetCatalogue().GetSchemaVersion() < CAssetRevisionRecords::SchemaVersion )
    {
        result.message = "The catalogue has no tables of asset revisions";
        return result.status = ASSETSTORE_STATUS_UNSUPPORTED;
    }
    CAssetCatalogue::TRowVector sets;
    CAssetCatalogue::TRowVector revisions;
    {
        // the rows of a pack are written again as a whole under the index lock: read under it, they are of one state
        MT::CScopeMutex indexLock( m_store->GetIndexLock() );
        if ( ASSETSTORE_STATUS_OK != ( status = SelectRevisionRows( *m_store, CAssetRevisionRecords::SetsTable, "set_id", setId, sets ) ) ||
             ASSETSTORE_STATUS_OK != ( status = SelectRevisionRows( *m_store, CAssetRevisionRecords::RevisionsTable, "set_id", setId, revisions ) ) )
        {
            result.message = "The change set cannot be read";
            return result.status = status;
        }
    }
    if ( sets.empty() )
    {
        result.message = "There is no change set " + setId;
        return result.status = ASSETSTORE_STATUS_NOT_FOUND;
    }
    CAssetRevisionSet set;
    CAssetRevisionRecords::SetFromRow( sets[ 0 ], set );
    CORE::CDataNode& document = result.document;
    document.SetName( "revisionSet" );
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    set.Serialize( *document.AddChild( "set", GUCEF_DATATYPE_OBJECT ), settings );
    CORE::CDataNode* list = document.AddChild( "revisions", GUCEF_DATATYPE_ARRAY );
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        CORE::CDataNode* item = list->AddChild( "revision", GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "assetId", CAssetCatalogue::GetText( revisions[ r ], "asset_id" ) );
        item->SetAttribute( "revision", CAssetCatalogue::GetInt( revisions[ r ], "revision" ) );
        item->SetAttribute( "state", CAssetCatalogue::GetText( revisions[ r ], "state" ) );
        item->SetAttribute( "entryCount", CAssetCatalogue::GetInt( revisions[ r ], "entry_count" ) );
        item->SetAttribute( "totalBytes", CAssetCatalogue::GetInt( revisions[ r ], "total_bytes" ) );
    }
    CAssetJobEntry job;
    if ( !set.jobId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == GetJob( set.jobId, job ) )
    {
        CORE::CDataNode* jobNode = document.AddChild( "job", GUCEF_DATATYPE_OBJECT );
        jobNode->SetAttribute( "jobId", job.jobId );
        jobNode->SetAttribute( "state", job.stateText.IsNULLOrEmpty() ? CORE::CString( AssetJobStateToString( job.state ) ) : job.stateText );
        jobNode->SetAttribute( "message", job.message );
        result.jobId = job.jobId;
    }
    return result.status = ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CLocalAssetStoreService::GetRevisionFile( const CORE::CString& assetId, Int64 revision, const CORE::CString& entry, UInt64 offset, UInt32 length, CAssetServiceDocument& result )
{GUCEF_TRACE;

    const UInt32 MaxLength = RevisionFileMaxLength;
    result.Clear();
    CAssetRecord asset;
    TAssetStoreStatus status = GetAsset( assetId, asset );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        result.message = "There is no asset " + assetId;
        return result.status = status;
    }
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != m_store->GetPack( asset.m_packId, pack ) || !m_store->IsLocationOnline( pack.m_locationId ) )
    {
        result.message = "The pack of the asset is not reachable";
        return result.status = ASSETSTORE_STATUS_UNAVAILABLE;
    }
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString prefix = layout.GetOriginalPrefix() + "/";
    CORE::CString assetPath = CAssetStoreSafeNames::NormalizeSeparators( asset.m_originalPath );
    if ( 0 == assetPath.HasSubstr( prefix, true ) )
        assetPath = assetPath.CutChars( prefix.Length(), true );
    CAssetRevisionStore store( layout, m_store->GetLocationRoot( pack.m_locationId ) );
    CAssetRevision document;
    if ( ASSETSTORE_STATUS_OK != store.ReadRevision( assetPath, revision, document ) )
    {
        result.message = "The asset " + assetId + " has no revision " + CORE::ToString( revision );
        return result.status = ASSETSTORE_STATUS_NOT_FOUND;
    }
    const CAssetRevisionEntry* file = document.FindEntry( entry );
    if ( GUCEF_NULL == file || file->removes )
    {
        result.message = "The revision " + CORE::ToString( revision ) + " of " + assetId + " has no file " + entry;
        return result.status = ASSETSTORE_STATUS_NOT_FOUND;
    }
    const UInt32 wanted = 0 == length || length > MaxLength ? MaxLength : length;
    CORE::CDynamicBuffer data;
    if ( offset < file->sizeBytes )
    {
        VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( store.GetObjectPath( file->sha256 ), "rb", false );
        CORE::IOAccessPtr access = resource.IsNULL() ? CORE::IOAccessPtr() : resource->GetAccess();
        if ( access.IsNULL() || 0 != access->Setpos( offset ) )
        {
            result.message = "The content of the file cannot be read";
            return result.status = ASSETSTORE_STATUS_IO_ERROR;
        }
        const UInt64 left = file->sizeBytes - offset;
        const UInt32 count = left < (UInt64) wanted ? (UInt32) left : wanted;
        data.SetBufferSize( count );
        const UInt32 read = access->Read( data.GetBufferPtr(), 1, count );
        data.SetDataSize( read );
    }
    CORE::CDataNode& node = result.document;
    node.SetName( "revisionFile" );
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "assetId", assetId );
    node.SetAttribute( "packId", pack.m_packId );
    node.SetAttribute( "revision", revision );
    node.SetAttribute( "entry", entry );
    node.SetAttribute( "kind", file->kind );
    node.SetAttribute( "sha256", file->sha256 );
    node.SetAttribute( "sizeBytes", file->sizeBytes );
    node.SetAttribute( "baseDigest", file->baseDigest );
    node.SetAttribute( "cookerId", file->cookerId );
    node.SetAttribute( "cookerVersion", file->cookerVersion );
    node.SetAttribute( "offset", offset );
    node.SetAttribute( "length", data.GetDataSize() );
    node.SetAttribute( "data", CORE::Base64Encode( data.GetConstBufferPtr(), data.GetDataSize() ) );
    return result.status = ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
