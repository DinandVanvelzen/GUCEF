/*
 *  AssetStoreConverterHook_TestApp: Tests of one cook at a time in a process, from the hook and direct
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#ifndef TESTPIPELINECOOKER_H
#include "TestPipelineCooker.h"
#define TESTPIPELINECOOKER_H
#endif /* TESTPIPELINECOOKER_H ? */

#include "TestCookPhaseLock.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

namespace {

const char* const Base = "cookphaselock";

/*-------------------------------------------------------------------------*/

/** A cooker that notes whether two cooks ran at a time */
class COverlapCooker : public CPipelineTestCooker
{
    public:

    COverlapCooker( void );

    virtual ~COverlapCooker() GUCEF_VIRTUAL_OVERRIDE;

    virtual CString GetTargetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Cook( const CString& intermediateDir, const CString& outDir, const ASSETCONVERTER::CCookSettings& settings, ASSETCONVERTER::CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetCookCount( void ) const;

    UInt32 GetMostAtATime( void ) const;

    private:

    mutable MT::CMutex m_lock;
    UInt32 m_running;
    UInt32 m_most;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------*/

COverlapCooker::COverlapCooker( void )
    : CPipelineTestCooker()
    , m_lock()
    , m_running( 0 )
    , m_most( 0 )
    , m_count( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COverlapCooker::~COverlapCooker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
COverlapCooker::GetTargetName( void ) const
{GUCEF_TRACE;

    return "testoverlap";
}

/*-------------------------------------------------------------------------*/

bool
COverlapCooker::Cook( const CString& intermediateDir, const CString& outDir, const ASSETCONVERTER::CCookSettings& settings, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        ++m_count;
        ++m_running;
        m_most = m_running > m_most ? m_running : m_most;
    }
    MT::ThreadDelay( 60 );
    const bool cooked = CPipelineTestCooker::Cook( intermediateDir, outDir, settings, report );
    MT::CScopeMutex lock( m_lock );
    --m_running;
    return cooked;
}

/*-------------------------------------------------------------------------*/

UInt32
COverlapCooker::GetCookCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_count;
}

/*-------------------------------------------------------------------------*/

UInt32
COverlapCooker::GetMostAtATime( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_most;
}

/*-------------------------------------------------------------------------*/

/** Converts and cooks a source pack a number of times, through the hook of the store or directly */
class CCookTask : public CTaskConsumer
{
    public:

    static const CString TaskType;

    CCookTask( bool throughHook, const CString& name );

    virtual ~CCookTask() GUCEF_VIRTUAL_OVERRIDE;

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    bool HasEnded( void ) const;

    bool HasSucceeded( void ) const;

    private:

    bool Convert( UInt32 round ) const;

    bool m_throughHook;
    CString m_name;
    mutable MT::CMutex m_lock;
    bool m_ended;
    bool m_succeeded;
};

typedef CTSharedPtr< CCookTask, MT::CMutex > TCookTaskPtr;

const CString CCookTask::TaskType = "CookPhaseLockCook";
const UInt32 Rounds = 4;

/*-------------------------------------------------------------------------*/

CCookTask::CCookTask( bool throughHook, const CString& name )
    : CTaskConsumer()
    , m_throughHook( throughHook )
    , m_name( name )
    , m_lock()
    , m_ended( false )
    , m_succeeded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCookTask::~CCookTask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CCookTask::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CString&
CCookTask::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CCookTask::Convert( UInt32 round ) const
{GUCEF_TRACE;

    const CString folder = CString( Base ) + "/" + m_name + "/run" + ToString( round );
    if ( m_throughHook )
    {
        CPipelineConverterHook hook;
        CConverterHookSettings settings = hook.GetSettings();
        settings.cookTargets.push_back( "testoverlap" );
        hook.SetSettings( settings );
        CAssetConversionRequest request;
        request.pack.m_packId = "pkOverlap";
        request.pack.m_sourceId = "disk";
        request.pack.m_title = "Overlap pack";
        request.pack.m_licence.m_licenceClass = "attribution";
        request.pack.m_licence.m_name = "CC BY 4.0";
        request.sourceVfsPath = CString( Base ) + "/src";
        request.convertedVfsFolder = folder + "/intermediate";
        request.convertedPathPrefix = "intermediate";
        request.cookedVfsFolder = folder + "/cooked";
        request.cookedPathPrefix = "cooked";
        request.cookedResourcePath = "pkOverlap";
        request.targetEntries.push_back( CAssetConversionTargetEntry( "testoverlap", request.cookedVfsFolder, request.cookedPathPrefix, request.cookedResourcePath ) );
        CAssetRecord asset;
        asset.m_assetId = "asOverlap";
        asset.m_packId = "pkOverlap";
        asset.m_name = "SM_Tri_01";
        asset.m_kind = "static-model";
        asset.m_sourceFormat = "gltf";
        asset.m_originalPath = "Models/SM_Tri_01.gltf";
        TAssetRecordVector assets;
        assets.push_back( asset );
        CAssetConversionOutcome outcome;
        return ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, outcome ) && 1 == outcome.record.convertedCount;
    }
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.m_id = "direct";
    manifest.m_title = "Direct pack";
    manifest.m_store = "disk";
    manifest.m_source = "/" + CString( Base ) + "/src";
    manifest.m_intermediate = "/" + folder + "/intermediate";
    manifest.m_output = "/" + folder + "/cooked";
    manifest.m_cookTargets.push_back( "testoverlap" );
    manifest.m_cookProfiles.push_back( ASSETCONVERTER::CCookProfile( "desktop" ) );
    ASSETCONVERTER::CAssetPipelineOptions options;
    options.bypassLicence = true;
    ASSETCONVERTER::CConversionReport report;
    ASSETCONVERTER::CAssetPipeline pipeline;
    return pipeline.RunPack( manifest, options, report );
}

/*-------------------------------------------------------------------------*/

bool
CCookTask::OnTaskCycle( CTaskPtr )
{GUCEF_TRACE;

    bool succeeded = true;
    try
    {
        for ( UInt32 r=0; r<Rounds; ++r )
            succeeded = Convert( r ) && succeeded;
    }
    catch ( ... )
    {
        succeeded = false;
    }
    MT::CScopeMutex lock( m_lock );
    m_succeeded = succeeded;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCookTask::OnTaskEnded( CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_ended = true;
    }
    CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

bool
CCookTask::HasEnded( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_ended;
}

/*-------------------------------------------------------------------------*/

bool
CCookTask::HasSucceeded( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_ended && m_succeeded;
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookPhaseLockTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreConverterHook.CookPhaseLock" );

    MountFreshDirectory( "cookphaselock", Base );

    GUCEF_TESTFW_TESTCASE( "The lock is taken for the cook phase only, and a run that holds it can take it again" )
        try
        {
            ASSETCONVERTER::CCookPhaseLock outer;
            outer.OnPhase( ASSETCONVERTER::PIPELINEPHASE_CONVERT );
            ASSERT_FALSE( outer.IsHeld() );
            outer.OnPhase( ASSETCONVERTER::PIPELINEPHASE_COOK );
            ASSERT_TRUE( outer.IsHeld() );
            {
                ASSETCONVERTER::CCookPhaseLock inner;
                inner.OnPhase( ASSETCONVERTER::PIPELINEPHASE_COOK );
                ASSERT_TRUE( inner.IsHeld() );
            }
            ASSERT_TRUE( outer.IsHeld() );
            outer.OnPhase( ASSETCONVERTER::PIPELINEPHASE_REPORT );
            ASSERT_FALSE( outer.IsHeld() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Conversions of the store hook and direct pipeline runs at the same time never cook at the same time" )
        try
        {
            ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/src", "Overlap pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
            COverlapCooker* cooker = GUCEF_NEW COverlapCooker();
            ASSETCONVERTER::TAssetCookerPtr registered( cooker );
            ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
            ASSERT_TRUE( plugins.RegisterCooker( registered ) );
            ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "CookPhaseLockTest" );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            GUCEF::vector< TCookTaskPtr > tasks;
            tasks.push_back( TCookTaskPtr( GUCEF_NEW CCookTask( true, "hookA" ) ) );
            tasks.push_back( TCookTaskPtr( GUCEF_NEW CCookTask( false, "directA" ) ) );
            tasks.push_back( TCookTaskPtr( GUCEF_NEW CCookTask( false, "directB" ) ) );
            bool started = true;
            for ( size_t t=0; t<tasks.size(); ++t )
                started = !pool->StartTaskWithConsumer( tasks[ t ] ).HasNoFuture() && started;
            bool ended = false;
            for ( UInt32 waited=0; waited<120000 && !ended; waited+=10 )
            {
                PumpFor( 10 );
                ended = true;
                for ( size_t t=0; t<tasks.size(); ++t )
                    ended = tasks[ t ]->HasEnded() && ended;
            }
            plugins.UnregisterCooker( "testoverlap" );
            ASSERT_TRUE( started && ended );
            for ( size_t t=0; t<tasks.size(); ++t )
                ASSERT_TRUE( tasks[ t ]->HasSucceeded() );
            ASSERT_TRUE( 3 * Rounds == cooker->GetCookCount() );
            ASSERT_TRUE( 1 == cooker->GetMostAtATime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    UnmountDirectory( "cookphaselock" );
}

/*-------------------------------------------------------------------------*/
