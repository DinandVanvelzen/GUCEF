/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucef_timeout_exception.h"

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterRunModes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

bool
LoadManifest( const CORE::CString& manifestPath, CAssetPackManifest& manifest )
{
    return manifest.Load( manifestPath );
}

bool
Run( const CORE::CString& manifestPath, CAssetPipeline& pipeline, CConversionReport& report, const CAssetPipelineOptions& options = CAssetPipelineOptions() )
{
    CAssetPackManifest manifest;
    if ( !LoadManifest( manifestPath, manifest ) )
        return false;
    return pipeline.RunPack( manifest, options, report );
}

bool
Plan( const CORE::CString& manifestPath, CAssetPackPlan& plan, const CAssetPipelineOptions& options = CAssetPipelineOptions() )
{
    CAssetPackManifest manifest;
    if ( !LoadManifest( manifestPath, manifest ) )
        return false;
    CAssetPipeline pipeline;
    return pipeline.PlanPack( manifest, options, plan );
}

const CImportActivityEntry*
FindActivity( const CAssetPipeline& pipeline, const CORE::CString& assetPath )
{
    const CImportActivityLog::TEntryVector& entries = pipeline.GetLastRun().entries;
    for ( size_t i=0; i<entries.size(); ++i )
        if ( entries[ i ].assetPath == assetPath )
            return &entries[ i ];
    return GUCEF_NULL;
}

/** Whether the run did for every asset of the plan what the plan said, with the same reason */
bool
RunMatchesPlan( const CAssetPackPlan& plan, const CAssetPipeline& pipeline )
{
    if ( plan.entries.size() != pipeline.GetLastRun().entries.size() )
        return false;
    for ( size_t i=0; i<plan.entries.size(); ++i )
    {
        const CImportActivityEntry* activity = FindActivity( pipeline, plan.entries[ i ].assetPath );
        if ( GUCEF_NULL == activity )
            return false;
        if ( activity->action != plan.entries[ i ].GetExpectedActivityAction() || activity->reason != plan.entries[ i ].reason )
            return false;
    }
    return true;
}

bool
VfsFileExists( const CORE::CString& vfsPath )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath );
}

/** Every file below the folder of the work folder, as paths on the disk */
CORE::CString::StringVector
ListDiskFiles( const CORE::CString& relativeFolder )
{
    CORE::CString::StringVector files;
    VFS::CVFS::TStringVector found;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( found, "work/" + relativeFolder, true, true, CORE::CString::Empty, 100000 );
    for ( size_t i=0; i<found.size(); ++i )
        files.push_back( found[ i ] );
    return files;
}

bool
LoadCacheEntry( const CORE::CString& pack, const CORE::CString& assetPath, CAssetCacheEntry& entry )
{
    const CORE::CString path = CAssetCacheEntry::GetEntryPath( "work/" + pack + "/intermediate", assetPath );
    return VfsFileExists( path ) && entry.Load( path );
}

/** The number of cooked files of the target in the list; with an empty target the number of cooked files that name none */
UInt32
CountCookedFiles( const GUCEF::vector< CConversionReportFile >& files, const CORE::CString& target )
{
    UInt32 count = 0;
    for ( size_t f=0; f<files.size(); ++f )
        if ( files[ f ].IsCooked() && files[ f ].target == target )
            ++count;
    return count;
}

/** Whether the cooked files of the target are the same in both lists: paths and references */
bool
SameFilesOfTarget( const GUCEF::vector< CConversionReportFile >& a, const GUCEF::vector< CConversionReportFile >& b, const CORE::CString& target )
{
    for ( size_t i=0; i<a.size(); ++i )
    {
        if ( !a[ i ].IsCooked() || a[ i ].target != target )
            continue;
        bool found = false;
        for ( size_t j=0; j<b.size() && !found; ++j )
            found = b[ j ].target == target && b[ j ].path == a[ i ].path && b[ j ].profile == a[ i ].profile && b[ j ].references == a[ i ].references;
        if ( !found )
            return false;
    }
    return true;
}

/** The standard pack with four more assets: props/extra1.stub .. extra4.stub */
CORE::CString
WriteLargerPack( const CORE::CString& name )
{
    const CORE::CString manifest = WriteStandardPack( name, CORE::CString::Empty );
    for ( UInt32 i=1; i<=4; ++i )
        WriteWorkFile( name + "/src/props/extra" + CORE::ToString( i ) + ".stub", MakeStubSource( "Extra" + CORE::ToString( i ), "crate.png" ) );
    return manifest;
}

/** Writes a lock file of the intermediate of the pack as another process would */
bool
WriteForeignLock( const CORE::CString& pack, UInt32 processId, const CORE::CString& host )
{
    return WriteWorkFile( pack + "/intermediate/" + CIntermediateLock::LockFileName,
                          "pid=" + CORE::ToString( processId ) + "\nhost=" + host + "\nstarted=2026-01-01T00:00:00.000Z\ntoken=foreign-token\n" );
}

/**
 *  The larger pack, every import of it taking 'delayMs'; 'crateMembers' are more members of the source of
 *  props/crate.stub ("timeoutOnce", "throw")
 */
CORE::CString
WriteSlowPack( const CORE::CString& name, UInt32 delayMs, const CORE::CString& crateMembers )
{
    const CORE::CString manifest = WriteLargerPack( name );
    const char* assets[] = { "rock", "crate", "extra1", "extra2", "extra3", "extra4" };
    for ( UInt32 i=0; i<6; ++i )
    {
        CORE::CString members = "\"delayMs\": " + CORE::ToString( delayMs ) + ", ";
        if ( 1 == i && !crateMembers.IsNULLOrEmpty() )
            members += crateMembers + ", ";
        const CORE::CString source = "{ " + members + MakeStubSource( assets[ i ], "crate.png" ).CutChars( 2, true );
        WriteWorkFile( name + "/src/props/" + assets[ i ] + ".stub", source );
    }
    return manifest;
}

/** An observer whose report of the first finished asset ends in an exception, as a progress report that fails */
class CThrowingObserver : public CIAssetPipelineObserver
{
    public:

    CThrowingObserver( void ) : CIAssetPipelineObserver() {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual void OnAssetFinished( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        throw std::runtime_error( "the observer of the test throws" );
    }
};

/**
 *  After a run that ended in an exception: no import of it is at work and none starts later. 'importsAtEnd' receives
 *  the import count right after the run
 */
bool
NothingOfTheRunWorksOn( UInt32& importsAtEnd )
{
    CStubImporter& importer = GetStubImporter();
    const UInt32 active = importer.GetActiveImports();
    importsAtEnd = importer.GetImportCount();
    MT::PrecisionDelay( 300 );
    return 0 == active && importsAtEnd == importer.GetImportCount() && 0 == importer.GetActiveImports();
}

/** An observer of the tests: stops after some assets, records the phases, the indexed count and the reports */
class CRunModeObserver : public CIAssetPipelineObserver
{
    public:

    UInt32 finished;
    Int32 stopAfter;
    UInt32 indexed;
    GUCEF::vector< TPipelinePhase > phases;
    UInt32 reports;

    explicit CRunModeObserver( Int32 stopWhenDone = -1 ) : CIAssetPipelineObserver(), finished( 0 ), stopAfter( stopWhenDone ), indexed( 0 ), phases(), reports( 0 ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return stopAfter >= 0 && finished >= (UInt32) stopAfter;
    }

    virtual void OnAssetFinished( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++finished;
    }

    virtual void OnPackIndexed( UInt32 assetCount ) GUCEF_VIRTUAL_OVERRIDE
    {
        indexed = assetCount;
    }

    virtual void OnPhase( TPipelinePhase phase ) GUCEF_VIRTUAL_OVERRIDE
    {
        phases.push_back( phase );
    }

    virtual void OnAssetReport( const CConversionReportEntry& entry, UInt32 done, UInt32 total ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !entry.assetPath.IsNULLOrEmpty() )
            ++reports;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterRunModeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RunModes" );

    GUCEF_TESTFW_TESTCASE( "Plan: a dry run writes nothing and says per asset what the run then does, with the same reasons, the importer and the effective settings" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "plan", CORE::CString::Empty );
        const CORE::CString::StringVector before = ListDiskFiles( "plan" );
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan ) );
        ASSERT_TRUE( before == ListDiskFiles( "plan" ) );
        ASSERT_TRUE( plan.IsRunnable() && plan.conversionAllowed && "rec" == plan.licenceRecordId && plan.lockHolder.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == plan.cookTargets.size() && "stubcook" == plan.cookTargets[ 0 ] );
        ASSERT_TRUE( 2 == plan.entries.size() && 2 == plan.GetCount( PLANACTION_IMPORT ) );
        const CAssetPlanEntry* rock = plan.FindEntry( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != rock && "stub" == rock->importer && ACTIVITYREASON_NEW == rock->reason );
        ASSERT_TRUE( GUCEF_NULL != rock && "default" == rock->settings.GetAttributeValueOrChildValueByName( "stubDefault" ).AsString() && !rock->layers.empty() );

        // the run does what the plan said
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( RunMatchesPlan( plan, pipeline ) );

        // unchanged: both cached; then a changed source: only that asset, with the reason
        ASSERT_TRUE( Plan( manifest, plan ) );
        ASSERT_TRUE( 2 == plan.GetCount( PLANACTION_CACHED ) );
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( RunMatchesPlan( plan, pipeline ) );
        WriteWorkFile( "plan/src/props/rock.stub", "{ \"nodes\": [ { \"name\": \"Rock\", \"mesh\": true, \"size\": 3, \"material\": 0 } ], "
                       "\"materials\": [ { \"name\": \"RockMaterial\", \"baseColor\": \"rock.png\" } ], \"dependencies\": [ \"rock.notes.txt\" ] }" );
        WriteWorkFile( "plan/overrides/props/crate.stub.import.json", "{ \"stubScale\": 4 }" );
        const CORE::CString::StringVector beforeChangedPlan = ListDiskFiles( "plan" );
        ASSERT_TRUE( Plan( manifest, plan ) );
        ASSERT_TRUE( beforeChangedPlan == ListDiskFiles( "plan" ) );
        rock = plan.FindEntry( "props/rock.stub" );
        const CAssetPlanEntry* crate = plan.FindEntry( "props/crate.stub" );
        ASSERT_TRUE( GUCEF_NULL != rock && PLANACTION_IMPORT == rock->action && ACTIVITYREASON_SOURCE_CHANGED == rock->reason );
        ASSERT_TRUE( GUCEF_NULL != crate && PLANACTION_IMPORT == crate->action && ACTIVITYREASON_SETTINGS_CHANGED == crate->reason );
        ASSERT_TRUE( GUCEF_NULL != crate && 4 == crate->settings.GetAttributeValueOrChildValueByName( "stubScale" ).AsInt32() );
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( RunMatchesPlan( plan, pipeline ) );

        // a forced plan, and the plan as JSON
        CAssetPipelineOptions forced;
        forced.reimport = true;
        ASSERT_TRUE( Plan( manifest, plan, forced ) );
        ASSERT_TRUE( 2 == plan.GetCount( PLANACTION_IMPORT ) && ACTIVITYREASON_FORCED == plan.entries[ 0 ].reason );
        ASSERT_TRUE( plan.SaveJson( "work/plan/plans/forced.json" ) );
        CAssetPackPlan loaded;
        ASSERT_TRUE( loaded.LoadJson( "work/plan/plans/forced.json" ) );
        ASSERT_TRUE( 2 == loaded.GetCount( PLANACTION_IMPORT ) && "plan" == loaded.packId && GUCEF_NULL != loaded.FindEntry( "props/crate.stub" ) );
        ASSERT_TRUE( plan.ToSummaryText().HasSubstr( "props/rock.stub" ) >= 0 );

        // a refused pack: every asset refused, with the reason of the record
        const CORE::CString refused = WriteStandardPack( "planrefused", CORE::CString::Empty, false );
        ASSERT_TRUE( Plan( refused, plan ) );
        ASSERT_TRUE( !plan.conversionAllowed && !plan.IsRunnable() && 2 == plan.GetCount( PLANACTION_REFUSED ) && !plan.licenceReason.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stored entry check: a cache entry is compared with its source, the plugins that are registered and its dependencies without the manifest: unchanged, settings, plugin version, dependency and source changed, and a source that is gone is not judged" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "stored", CORE::CString::Empty );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        CAssetCacheEntry stored;
        ASSERT_TRUE( stored.Load( CAssetCacheEntry::GetEntryPath( "work/stored/intermediate", "props/rock.stub" ) ) );
        ASSERT_TRUE( !stored.m_dependencies.empty() && !stored.m_plugins.empty() );
        const CORE::CString source = "work/stored/src/props/rock.stub";
        CORE::CString detail;
        bool verified = false;
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( stored, source, CORE::CString::Empty, detail, verified ) && verified );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( stored, source, stored.m_settingsHash, detail, verified ) && verified );
        ASSERT_TRUE( ACTIVITYREASON_SETTINGS_CHANGED == CAssetPipeline::CheckStoredEntry( stored, source, "another", detail, verified ) );

        // a source that is gone is not judged; the rest of the key is
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( stored, "work/stored/src/props/gone.stub", CORE::CString::Empty, detail, verified ) && !verified );

        // a plugin of the stack with another version than the registered one; a plugin that is not registered is left alone
        CAssetCacheEntry older = stored;
        older.m_plugins[ "converter:AssetConverterLib" ] += 9;
        ASSERT_TRUE( ACTIVITYREASON_VERSION_CHANGED == CAssetPipeline::CheckStoredEntry( older, source, CORE::CString::Empty, detail, verified ) && detail.HasSubstr( "AssetConverterLib" ) >= 0 );
        CAssetCacheEntry unknown = stored;
        unknown.m_plugins[ "importer:notregistered" ] = 3;
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( unknown, source, CORE::CString::Empty, detail, verified ) );

        // a file the import read besides the source, then the source
        WriteWorkFile( "stored/src/props/rock.notes.txt", "notes that changed" );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( stored, source, CORE::CString::Empty, detail, verified ) );
        WriteWorkFile( "stored/src/props/rock.stub", "{ \"nodes\": [ { \"name\": \"Rock\", \"mesh\": true, \"size\": 5, \"material\": 0 } ] }" );
        ASSERT_TRUE( ACTIVITYREASON_SOURCE_CHANGED == CAssetPipeline::CheckStoredEntry( stored, source, CORE::CString::Empty, detail, verified ) && verified );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Resume: a cancelled run keeps the cache entries of what it finished (cook pending) and lists the rest as skipped; the next run converts only the rest and cooks all" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteLargerPack( "resume" );
        CStubCooker& cooker = GetStubCooker();
        cooker.cookedAssets.clear();
        CRunModeObserver stopping( 1 );
        CAssetPipelineOptions options;
        options.observer = &stopping;
        options.threads = 1;
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_FALSE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( report.IsCancelled() && cooker.cookedAssets.empty() );

        const char* assets[] = { "props/rock.stub", "props/crate.stub", "props/extra1.stub", "props/extra2.stub", "props/extra3.stub", "props/extra4.stub" };
        UInt32 withEntry = 0;
        bool allPending = true;
        for ( UInt32 i=0; i<6; ++i )
        {
            CAssetCacheEntry entry;
            if ( LoadCacheEntry( "resume", assets[ i ], entry ) )
            {
                ++withEntry;
                allPending = allPending && entry.m_cookPending;
            }
        }
        ASSERT_TRUE( withEntry >= 1 && withEntry < 6 && withEntry == stopping.finished && allPending );
        ASSERT_TRUE( 6 - withEntry == report.GetAssetCount( ASSETSTATUS_SKIPPED ) );
        UInt32 skippedActivities = 0;
        for ( size_t i=0; i<pipeline.GetLastRun().entries.size(); ++i )
        {
            const CImportActivityEntry& activity = pipeline.GetLastRun().entries[ i ];
            if ( ACTIVITYACTION_SKIPPED == activity.action && ACTIVITYREASON_CANCELLED == activity.reason && !activity.assetPath.IsNULLOrEmpty() )
                ++skippedActivities;
        }
        ASSERT_TRUE( 6 - withEntry == skippedActivities );
        CConversionReport written;
        ASSERT_TRUE( written.LoadJson( "work/resume/intermediate/report.json" ) && written.IsCancelled() );

        // the plan of the resume: cook what finished, import the rest
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan ) );
        ASSERT_TRUE( withEntry == plan.GetCount( PLANACTION_COOK ) && 6 - withEntry == plan.GetCount( PLANACTION_IMPORT ) );

        // the resume: only the rest is imported, everything is cooked
        const UInt32 importsBefore = GetStubImporter().importCount;
        CConversionReport resumed;
        CAssetPipeline resumePipeline;
        ASSERT_TRUE( Run( manifest, resumePipeline, resumed ) );
        ASSERT_TRUE( importsBefore + ( 6 - withEntry ) == GetStubImporter().importCount );
        ASSERT_TRUE( 6 == cooker.cookedAssets.size() && !resumed.IsCancelled() );
        ASSERT_TRUE( RunMatchesPlan( plan, resumePipeline ) );
        bool nonePending = true;
        for ( UInt32 i=0; i<6; ++i )
        {
            CAssetCacheEntry entry;
            nonePending = nonePending && LoadCacheEntry( "resume", assets[ i ], entry ) && !entry.m_cookPending;
        }
        ASSERT_TRUE( nonePending && VfsFileExists( "work/resume/out/resume/extra4.mesh" ) );

        // and then everything comes from the cache
        cooker.cookedAssets.clear();
        const UInt32 importsAfter = GetStubImporter().importCount;
        CConversionReport third;
        ASSERT_TRUE( Run( manifest, resumePipeline, third ) );
        ASSERT_TRUE( 6 == third.GetAssetCount( ASSETSTATUS_CACHED ) && importsAfter == GetStubImporter().importCount && cooker.cookedAssets.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cancel: a run asked to stop before its first asset queues nothing, also with threads that would take a task the moment it is queued" )
    try
    {
        const CORE::CString manifest = WriteLargerPack( "stopbeforestart" );
        CStubCooker& cooker = GetStubCooker();
        cooker.cookedAssets.clear();
        CRunModeObserver stopping( 0 );
        CAssetPipelineOptions options;
        options.observer = &stopping;
        options.threads = 4;
        options.threadPoolName = "AssetConverterStopBeforeStartTest";
        const UInt32 importsBefore = GetStubImporter().importCount;
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_FALSE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( report.IsCancelled() && 6 == report.GetAssetCount( ASSETSTATUS_SKIPPED ) && 0 == stopping.finished && cooker.cookedAssets.empty() );
        ASSERT_TRUE( importsBefore == GetStubImporter().importCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Teardown: an exception that leaves a run while tasks of its assets are queued and at work ends the run once they are done: the queued ones are cancelled, nothing of the run works after it; the lock is let go of, the next run converts" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteSlowPack( "teardown", 40, CORE::CString::Empty );
        CThrowingObserver throwing;
        CAssetPipelineOptions options;
        options.observer = &throwing;
        options.threads = 2;
        options.threadPoolName = "AssetConverterTeardownTest";
        const UInt32 importsBefore = GetStubImporter().GetImportCount();
        bool thrown = false;
        try
        {
            CAssetPipeline pipeline;
            CConversionReport report;
            Run( manifest, pipeline, report, options );
        }
        catch ( const std::runtime_error& )
        {
            thrown = true;
        }
        UInt32 importsAtEnd = 0;
        ASSERT_TRUE( thrown && NothingOfTheRunWorksOn( importsAtEnd ) );
        ASSERT_TRUE( importsAtEnd - importsBefore < 6 );
        ASSERT_FALSE( VfsFileExists( "work/teardown/intermediate/" + CIntermediateLock::LockFileName ) );

        CAssetPipeline again;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, again, report ) );
        ASSERT_TRUE( 6 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) + report.GetAssetCount( ASSETSTATUS_CACHED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Worker exception: an asset whose task ends in an exception that is no timeout fails, the run goes on with the others and ends; nothing of it works after it" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteSlowPack( "workerthrow", 40, "\"throw\": true" );
        CAssetPipelineOptions options;
        options.threads = 2;
        options.threadPoolName = "AssetConverterWorkerThrowTest";
        bool thrown = false;
        bool ran = true;
        CConversionReport report;
        try
        {
            CAssetPipeline pipeline;
            ran = Run( manifest, pipeline, report, options );
        }
        catch ( ... )
        {
            thrown = true;
        }
        UInt32 importsAtEnd = 0;
        ASSERT_TRUE( !thrown && !ran && NothingOfTheRunWorksOn( importsAtEnd ) );
        const CConversionReportEntry* crate = report.FindEntry( "props/crate.stub" );
        ASSERT_TRUE( GUCEF_NULL != crate && ASSETSTATUS_FAILED == crate->GetStatus() && 5 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_FALSE( VfsFileExists( "work/workerthrow/intermediate/" + CIntermediateLock::LockFileName ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Worker lock timeout: a timeout_exception in the task of an asset reaches the caller of the run, once nothing of the run works any more; the run again converts" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteSlowPack( "workertimeout", 40, "\"timeoutOnce\": true" );
        CAssetPipelineOptions options;
        options.threads = 2;
        options.threadPoolName = "AssetConverterWorkerTimeoutTest";
        bool timedOut = false;
        bool other = false;
        bool returned = false;
        try
        {
            CAssetPipeline pipeline;
            CConversionReport report;
            Run( manifest, pipeline, report, options );
            returned = true;
        }
        catch ( const timeout_exception& )
        {
            timedOut = true;
        }
        catch ( ... )
        {
            other = true;
        }
        UInt32 importsAtEnd = 0;
        ASSERT_TRUE( timedOut && !other && !returned );
        ASSERT_TRUE( NothingOfTheRunWorksOn( importsAtEnd ) );
        ASSERT_FALSE( VfsFileExists( "work/workertimeout/intermediate/" + CIntermediateLock::LockFileName ) );

        CAssetPipeline again;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, again, report, options ) );
        ASSERT_TRUE( 6 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) + report.GetAssetCount( ASSETSTATUS_CACHED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Lock: a run while the intermediate is locked writes nothing and says who holds it; a stale lock is taken over; a lock of another host is not" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "locked", CORE::CString::Empty );
        const UInt32 importsBefore = GetStubImporter().importCount;
        CAssetPipeline pipeline;
        CConversionReport report;
        {
            CIntermediateLock lock( "work/locked/intermediate" );
            ASSERT_TRUE( lock.IsHeld() );
            ASSERT_TRUE( CORE::FileExists( WorkDiskPath( "locked/intermediate/.lock" ) ) );
            CIntermediateLock second( "work/locked/intermediate" );
            ASSERT_FALSE( second.IsHeld() );
            ASSERT_TRUE( second.GetHolder().HasSubstr( "process " + CORE::ToString( MT::GetProcessID() ) ) >= 0 );
            CORE::CString holder;
            ASSERT_TRUE( CIntermediateLock::GetCurrentHolder( "work/locked/intermediate", holder ) && !holder.IsNULLOrEmpty() );

            ASSERT_FALSE( Run( manifest, pipeline, report ) );
            ASSERT_TRUE( report.IsLocked() && report.HasFailures() && report.GetLockHolder().HasSubstr( "process" ) >= 0 );
            ASSERT_TRUE( importsBefore == GetStubImporter().importCount && !VfsFileExists( "work/locked/intermediate/report.json" ) );
            CAssetPackPlan plan;
            ASSERT_TRUE( Plan( manifest, plan ) );
            ASSERT_TRUE( !plan.lockHolder.IsNULLOrEmpty() );

            // validate-only writes nothing and needs no lock
            CAssetPipelineOptions validate;
            validate.mode = PIPELINEMODE_VALIDATE_ONLY;
            ASSERT_TRUE( Run( manifest, pipeline, report, validate ) );
        }
        ASSERT_FALSE( CORE::FileExists( WorkDiskPath( "locked/intermediate/.lock" ) ) );
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_FALSE( CORE::FileExists( WorkDiskPath( "locked/intermediate/.lock" ) ) );

        // a lock of a process that is gone on this host: taken over
        UInt32 gone = 0x3FFFFF00;
        bool alive = true;
        while ( gone < 0x3FFFFFFF && CORE::CheckOnProcessAliveStatus( (CORE::TProcessId) gone, alive ) && alive )
            ++gone;
        ASSERT_TRUE( WriteForeignLock( "locked", gone, CORE::GetHostname() ) );
        CAssetPipelineOptions forced;
        forced.reimport = true;
        ASSERT_TRUE( Run( manifest, pipeline, report, forced ) );
        ASSERT_TRUE( !report.IsLocked() && 2 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_FALSE( CORE::FileExists( WorkDiskPath( "locked/intermediate/.lock" ) ) );

        // a lock of another host cannot be judged: busy
        ASSERT_TRUE( WriteForeignLock( "locked", 1, "another-host-of-the-tests" ) );
        ASSERT_FALSE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( report.IsLocked() && report.GetLockHolder().HasSubstr( "another-host-of-the-tests" ) >= 0 );
        ASSERT_TRUE( CORE::FileExists( WorkDiskPath( "locked/intermediate/.lock" ) ) );
        CORE::DeleteFile( WorkDiskPath( "locked/intermediate/.lock" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Filter: asset globs restrict a run to their assets; the others keep their cache entries and their place in the references and sizes" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "filtered", CORE::CString::Empty );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        CAssetCacheEntry crateBefore;
        ASSERT_TRUE( LoadCacheEntry( "filtered", "props/crate.stub", crateBefore ) );

        WriteWorkFile( "filtered/src/props/rock.stub", "{ \"nodes\": [ { \"name\": \"Rock\", \"mesh\": true, \"size\": 4, \"material\": 0 } ], "
                       "\"materials\": [ { \"name\": \"RockMaterial\", \"baseColor\": \"rock.png\" } ] }" );
        WriteWorkFile( "filtered/src/props/crate.stub", MakeStubSource( "CrateChanged", "crate.png" ) );
        CAssetPipelineOptions options;
        options.assetGlobs.push_back( "props/rock*" );
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan, options ) );
        ASSERT_TRUE( 1 == plan.entries.size() && 1 == plan.filteredOut && GUCEF_NULL != plan.FindEntry( "props/rock.stub" ) );

        GetStubCooker().cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( GUCEF_NULL != report.FindEntry( "props/rock.stub" ) && GUCEF_NULL == report.FindEntry( "props/crate.stub" ) );
        ASSERT_TRUE( 1 == report.GetAssetFilter().size() && 1 == GetStubCooker().cookedAssets.size() );
        ASSERT_TRUE( RunMatchesPlan( plan, pipeline ) );
        CAssetCacheEntry crateAfter;
        ASSERT_TRUE( LoadCacheEntry( "filtered", "props/crate.stub", crateAfter ) && crateAfter.m_key == crateBefore.m_key );
        const CORE::CString references = ReadVfsText( "work/filtered/out/references.json" );
        ASSERT_TRUE( references.HasSubstr( "crate" ) >= 0 && references.HasSubstr( "rock" ) >= 0 );
        CConversionReport written;
        ASSERT_TRUE( written.LoadJson( "work/filtered/intermediate/report.json" ) && 1 == written.GetAssetFilter().size() );

        // an exact path is a filter too; the crate then sees its change
        options.assetGlobs.clear();
        options.assetGlobs.push_back( "props/crate.stub" );
        ASSERT_TRUE( Run( manifest, pipeline, report, options ) );
        const CImportActivityEntry* crate = FindActivity( pipeline, "props/crate.stub" );
        ASSERT_TRUE( GUCEF_NULL != crate && ACTIVITYACTION_IMPORTED == crate->action && ACTIVITYREASON_SOURCE_CHANGED == crate->reason );
        ASSERT_TRUE( GUCEF_NULL == FindActivity( pipeline, "props/rock.stub" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Validate-only: the assets are imported and validated, nothing is written but the report that is asked for" )
    try
    {
        const CORE::CString manifest = WriteStandardPack( "validate", "\"validators\": [ { \"name\": \"TextureSize\", \"settings\": { \"maxSize\": 2 } }, \"MissingTextures\" ]" );
        const CORE::CString::StringVector before = ListDiskFiles( "validate" );
        const UInt32 importsBefore = GetStubImporter().importCount;
        GetStubCooker().cookedAssets.clear();
        CAssetPipelineOptions options;
        options.mode = PIPELINEMODE_VALIDATE_ONLY;
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_FALSE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( PIPELINEMODE_VALIDATE_ONLY == report.GetMode() && 2 == report.GetAssetCount( ASSETSTATUS_FAILED ) );
        const CConversionReportEntry* rock = report.FindEntry( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != rock && rock->files.empty() && rock->GetItemCount( REPORTITEM_ERROR ) >= 1 );
        ASSERT_TRUE( importsBefore + 2 == GetStubImporter().importCount && GetStubCooker().cookedAssets.empty() );
        ASSERT_TRUE( before == ListDiskFiles( "validate" ) );
        ASSERT_FALSE( CORE::DirExists( WorkDiskPath( "validate/intermediate" ) ) );

        // the plan of validate-only
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan, options ) );
        ASSERT_TRUE( 2 == plan.GetCount( PLANACTION_VALIDATE ) );

        // with a report path: that report only
        options.reportPath = "work/validate/reports/validation.json";
        ASSERT_FALSE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( VfsFileExists( "work/validate/reports/validation.json" ) && VfsFileExists( "work/validate/reports/validation.txt" ) );
        ASSERT_FALSE( CORE::DirExists( WorkDiskPath( "validate/intermediate" ) ) );
        CConversionReport written;
        ASSERT_TRUE( written.LoadJson( "work/validate/reports/validation.json" ) && PIPELINEMODE_VALIDATE_ONLY == written.GetMode() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook-only: refused without an intermediate; after a conversion it cooks the intermediate again without importing" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "cookonly", CORE::CString::Empty );
        CStubCooker& cooker = GetStubCooker();
        cooker.cookedAssets.clear();
        CAssetPipelineOptions options;
        options.mode = PIPELINEMODE_COOK_ONLY;
        CAssetPipeline pipeline;
        CConversionReport report;
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan, options ) );
        ASSERT_TRUE( 2 == plan.GetCount( PLANACTION_NO_INTERMEDIATE ) );
        ASSERT_FALSE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( cooker.cookedAssets.empty() && report.HasFailures() && 2 == report.GetAssetCount( ASSETSTATUS_SKIPPED ) );

        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( 2 == cooker.cookedAssets.size() );
        CORE::DeleteDir( WorkDiskPath( "cookonly/out" ), true );
        ASSERT_FALSE( VfsFileExists( "work/cookonly/out/cookonly/rock.mesh" ) );

        cooker.cookedAssets.clear();
        const UInt32 importsBefore = GetStubImporter().importCount;
        ASSERT_TRUE( Plan( manifest, plan, options ) );
        ASSERT_TRUE( 2 == plan.GetCount( PLANACTION_COOK ) );
        ASSERT_TRUE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( importsBefore == GetStubImporter().importCount && 2 == cooker.cookedAssets.size() );
        ASSERT_TRUE( PIPELINEMODE_COOK_ONLY == report.GetMode() && 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );
        ASSERT_TRUE( VfsFileExists( "work/cookonly/out/cookonly/rock.mesh" ) && VfsFileExists( "work/cookonly/out/references.json" ) );

        // the cache entries know the cooked files again: a full run keeps everything
        cooker.cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) && importsBefore == GetStubImporter().importCount && cooker.cookedAssets.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook targets: the files of the cache entry say which target they were cooked for; a run of one target leaves the files of the other target alone, also when it only cooks or only cooks some of the assets" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "targets", CORE::CString::Empty );
        CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        CStubCooker* second = GUCEF_NEW CStubCooker( "stubcook2" );
        ASSERT_TRUE( plugins.RegisterCooker( TAssetCookerPtr( second ) ) );
        CAssetPipelineOptions both;
        both.cookTargets.push_back( "stubcook" );
        both.cookTargets.push_back( "stubcook2" );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report, both ) );
        const CConversionReportEntry* reported = report.FindEntry( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != reported );
        const GUCEF::vector< CConversionReportFile > reportedFiles = GUCEF_NULL == reported ? GUCEF::vector< CConversionReportFile >() : reported->files;
        ASSERT_TRUE( 4 == CountCookedFiles( reportedFiles, "stubcook" ) && 4 == CountCookedFiles( reportedFiles, "stubcook2" ) );

        CAssetCacheEntry before;
        ASSERT_TRUE( LoadCacheEntry( "targets", "props/rock.stub", before ) );
        ASSERT_TRUE( 4 == CountCookedFiles( before.m_files, "stubcook" ) && 4 == CountCookedFiles( before.m_files, "stubcook2" ) );
        ASSERT_TRUE( 0 == CountCookedFiles( before.m_files, CORE::CString::Empty ) );
        ASSERT_TRUE( VfsFileExists( "work/targets/out/stubcook/targets/rock.mesh" ) && VfsFileExists( "work/targets/out/stubcook2/targets/rock.mesh" ) );

        // the target survives the report file
        CConversionReport written;
        ASSERT_TRUE( written.LoadJson( "work/targets/intermediate/report.json" ) );
        const CConversionReportEntry* writtenEntry = written.FindEntry( "props/rock.stub" );
        const GUCEF::vector< CConversionReportFile > writtenFiles = GUCEF_NULL == writtenEntry ? GUCEF::vector< CConversionReportFile >() : writtenEntry->files;
        ASSERT_TRUE( 4 == CountCookedFiles( writtenFiles, "stubcook2" ) );

        // a cook-only run of one target keeps the files of the other one, with the paths they have
        CAssetPipelineOptions only;
        only.mode = PIPELINEMODE_COOK_ONLY;
        only.cookTargets.push_back( "stubcook" );
        GetStubCooker().cookedAssets.clear();
        second->cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report, only ) );
        ASSERT_TRUE( 2 == GetStubCooker().cookedAssets.size() && second->cookedAssets.empty() );
        CAssetCacheEntry after;
        ASSERT_TRUE( LoadCacheEntry( "targets", "props/rock.stub", after ) );
        ASSERT_TRUE( 4 == CountCookedFiles( after.m_files, "stubcook" ) && 4 == CountCookedFiles( after.m_files, "stubcook2" ) );
        ASSERT_TRUE( SameFilesOfTarget( before.m_files, after.m_files, "stubcook2" ) );
        // one target of two is written into another layout: the files of the earlier layout stay
        ASSERT_TRUE( VfsFileExists( "work/targets/out/targets/rock.mesh" ) && VfsFileExists( "work/targets/out/stubcook/targets/rock.mesh" ) );

        // a cook-only run of one target that is filtered to one asset: the other asset keeps both targets, and the
        // references of the target hold only the files of that target
        CAssetPipelineOptions filtered;
        filtered.mode = PIPELINEMODE_COOK_ONLY;
        filtered.cookTargets.push_back( "stubcook" );
        filtered.assetGlobs.push_back( "props/rock*" );
        ASSERT_TRUE( Run( manifest, pipeline, report, filtered ) );
        CAssetCacheEntry crateAfter;
        ASSERT_TRUE( LoadCacheEntry( "targets", "props/crate.stub", crateAfter ) );
        ASSERT_TRUE( 4 == CountCookedFiles( crateAfter.m_files, "stubcook" ) && 4 == CountCookedFiles( crateAfter.m_files, "stubcook2" ) );
        const CORE::CString references = ReadVfsText( "work/targets/out/references.json" );
        ASSERT_TRUE( references.HasSubstr( "crate" ) >= 0 && references.HasSubstr( "rock" ) >= 0 && references.HasSubstr( "stubcook2" ) < 0 );
        ASSERT_TRUE( plugins.UnregisterCooker( "stubcook2" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
        CAssetConverterGlobal::Instance()->GetPluginRegistry().UnregisterCooker( "stubcook2" );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stale outputs: cooked files of an earlier cook with other names are removed; files the pack still names, files of assets the run left out and files nothing recorded stay" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "stale", CORE::CString::Empty );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/rock.mesh" ) && VfsFileExists( "work/stale/out/stale/textures/rock.tex" ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/crate.mesh" ) && VfsFileExists( "work/stale/out/stale/textures/shared.tex" ) );
        ASSERT_TRUE( WriteWorkFile( "stale/out/stale/byhand.mesh", "not of the converter" ) );

        CAssetPipelineOptions filtered;
        filtered.mode = PIPELINEMODE_COOK_ONLY;
        filtered.assetGlobs.push_back( "props/rock*" );
        GetStubCooker().nameSuffix = "_v2";
        ASSERT_TRUE( Run( manifest, pipeline, report, filtered ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/rock_v2.mesh" ) && VfsFileExists( "work/stale/out/stale/textures/rock_v2.tex" ) );
        ASSERT_FALSE( VfsFileExists( "work/stale/out/stale/rock.mesh" ) );
        ASSERT_FALSE( VfsFileExists( "work/stale/out/stale/textures/rock.tex" ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/rock.material" ) && VfsFileExists( "work/stale/out/stale/textures/shared.tex" ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/crate.mesh" ) && VfsFileExists( "work/stale/out/stale/textures/crate.tex" ) );
        ASSERT_TRUE( VfsFileExists( "work/stale/out/stale/byhand.mesh" ) );

        CAssetCacheEntry entry;
        ASSERT_TRUE( LoadCacheEntry( "stale", "props/rock.stub", entry ) );
        ASSERT_TRUE( entry.m_superseded.empty() && 4 == CountCookedFiles( entry.m_files, "stubcook" ) );
        GetStubCooker().nameSuffix.Clear();
    }
    catch ( ... )
    {
        ERRORHERE;
        GetStubCooker().nameSuffix.Clear();
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Per-target outputs: each target is written into the folder of its entry with its own resource path, references.json and sizes.json; a target without an entry keeps <output>/<target>" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifestPath = WriteStandardPack( "touts", "\"outputResourcePath\": \"site/shared\", \"targetOutputs\": [ "
                                                                       "{ \"target\": \"stubcook\", \"output\": \"outA\", \"outputResourcePath\": \"site/A\" }, "
                                                                       "{ \"target\": \"stubcook2\", \"output\": \"outB\", \"outputResourcePath\": \"site/B\" } ]" );
        CAssetPackManifest loaded;
        ASSERT_TRUE( loaded.Load( manifestPath ) );
        ASSERT_TRUE( 2 == loaded.m_targetOutputs.size() && GUCEF_NULL != loaded.FindTargetOutput( "stubcook2" ) && GUCEF_NULL == loaded.FindTargetOutput( "other" ) );
        ASSERT_TRUE( "site/B" == loaded.GetTargetOutputResourcePath( "stubcook2" ) && "site/shared" == loaded.GetTargetOutputResourcePath( "other" ) );
        CORE::CDataNode serialized( "manifest", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( loaded.Serialize( serialized ) );
        CAssetPackManifest again;
        ASSERT_TRUE( again.Deserialize( serialized ) );
        ASSERT_TRUE( 2 == again.m_targetOutputs.size() && "outA" == again.m_targetOutputs[ 0 ].output && "site/A" == again.m_targetOutputs[ 0 ].outputResourcePath );

        CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        CStubCooker* second = GUCEF_NEW CStubCooker( "stubcook2" );
        ASSERT_TRUE( plugins.RegisterCooker( TAssetCookerPtr( second ) ) );
        CAssetPipelineOptions both;
        both.cookTargets.push_back( "stubcook" );
        both.cookTargets.push_back( "stubcook2" );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifestPath, pipeline, report, both ) );
        ASSERT_TRUE( VfsFileExists( "work/touts/outA/touts/rock.mesh" ) && VfsFileExists( "work/touts/outB/touts/rock.mesh" ) );
        ASSERT_TRUE( VfsFileExists( "work/touts/outA/references.json" ) && VfsFileExists( "work/touts/outB/references.json" ) );
        ASSERT_TRUE( VfsFileExists( "work/touts/outA/sizes.json" ) && VfsFileExists( "work/touts/outB/sizes.json" ) );
        ASSERT_FALSE( VfsFileExists( "work/touts/out/stubcook/touts/rock.mesh" ) || VfsFileExists( "work/touts/outA/stubcook/touts/rock.mesh" ) );
        ASSERT_TRUE( "site/A" == GetStubCooker().lastResourcePath && "site/B" == second->lastResourcePath );
        ASSERT_TRUE( GetStubCooker().lastOutDir.HasSubstr( "outA" ) >= 0 && second->lastOutDir.HasSubstr( "outB" ) >= 0 );

        CAssetCacheEntry entry;
        ASSERT_TRUE( LoadCacheEntry( "touts", "props/rock.stub", entry ) );
        ASSERT_TRUE( 4 == CountCookedFiles( entry.m_files, "stubcook" ) && 4 == CountCookedFiles( entry.m_files, "stubcook2" ) );
        for ( size_t f=0; f<entry.m_files.size(); ++f )
            if ( entry.m_files[ f ].IsCooked() )
                ASSERT_TRUE( VfsFileExists( entry.m_files[ f ].path ) && entry.m_files[ f ].path.HasSubstr( entry.m_files[ f ].target == "stubcook" ? "/outA/" : "/outB/" ) >= 0 );
        const CORE::CString referencesA = ReadVfsText( "work/touts/outA/references.json" );
        const CORE::CString referencesB = ReadVfsText( "work/touts/outB/references.json" );
        ASSERT_TRUE( referencesA.HasSubstr( "rock" ) >= 0 && referencesB.HasSubstr( "rock" ) >= 0 );

        // an unchanged run cooks nothing and leaves the files where they are
        GetStubCooker().cookedAssets.clear();
        second->cookedAssets.clear();
        ASSERT_TRUE( Run( manifestPath, pipeline, report, both ) );
        ASSERT_TRUE( GetStubCooker().cookedAssets.empty() && second->cookedAssets.empty() && 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );
        CAssetCacheEntry cached;
        ASSERT_TRUE( LoadCacheEntry( "touts", "props/rock.stub", cached ) );
        ASSERT_TRUE( SameFilesOfTarget( entry.m_files, cached.m_files, "stubcook" ) && SameFilesOfTarget( entry.m_files, cached.m_files, "stubcook2" ) );

        // a target that has no entry keeps <output>/<target>, next to the targets that have one
        const CORE::CString partial = WriteStandardPack( "toutpartial", "\"targetOutputs\": [ { \"target\": \"stubcook\", \"output\": \"outA\", \"outputResourcePath\": \"site/A\" } ]" );
        ASSERT_TRUE( Run( partial, pipeline, report, both ) );
        ASSERT_TRUE( VfsFileExists( "work/toutpartial/outA/toutpartial/rock.mesh" ) && VfsFileExists( "work/toutpartial/out/stubcook2/toutpartial/rock.mesh" ) );
        ASSERT_TRUE( "site/A" == GetStubCooker().lastResourcePath && "stubcook2" == second->lastResourcePath );
        ASSERT_TRUE( plugins.UnregisterCooker( "stubcook2" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
        CAssetConverterGlobal::Instance()->GetPluginRegistry().UnregisterCooker( "stubcook2" );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook decision per target: a run with another target list does not import again, a raised cooker version cooks that target only, a cook-only run cooks every asset of its targets" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "decision", CORE::CString::Empty );
        CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        CStubCooker* second = GUCEF_NEW CStubCooker( "stubcook2" );
        ASSERT_TRUE( plugins.RegisterCooker( TAssetCookerPtr( second ) ) );
        CAssetPipelineOptions first;
        first.cookTargets.push_back( "stubcook" );
        CAssetPipelineOptions both;
        both.cookTargets.push_back( "stubcook" );
        both.cookTargets.push_back( "stubcook2" );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report, first ) );
        const CORE::UInt32 imports = GetStubImporter().importCount;
        CAssetCacheEntry entry;
        ASSERT_TRUE( LoadCacheEntry( "decision", "props/rock.stub", entry ) );
        ASSERT_TRUE( 1 == entry.m_cookedBy.size() && 1 == entry.m_cookedBy[ "stubcook" ] );
        const CORE::CString key = entry.m_key;

        // another target list: the intermediate stands, the new target is cooked and the first one is not
        GetStubCooker().cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report, both ) );
        ASSERT_TRUE( imports == GetStubImporter().importCount && GetStubCooker().cookedAssets.empty() && 2 == second->cookedAssets.size() );
        ASSERT_TRUE( LoadCacheEntry( "decision", "props/rock.stub", entry ) );
        ASSERT_TRUE( key == entry.m_key && 2 == entry.m_cookedBy.size() && 1 == entry.m_cookedBy[ "stubcook2" ] );
        ASSERT_TRUE( 4 == CountCookedFiles( entry.m_files, "stubcook" ) && 4 == CountCookedFiles( entry.m_files, "stubcook2" ) );
        for ( size_t f=0; f<entry.m_files.size(); ++f )
            ASSERT_TRUE( VfsFileExists( entry.m_files[ f ].path ) );
        const CImportActivityLog::TEntryVector& cooked = pipeline.GetLastRun().entries;
        ASSERT_TRUE( 2 == cooked.size() && ACTIVITYREASON_VERSION_CHANGED == cooked[ 0 ].reason && "cooker:stubcook2 added" == cooked[ 0 ].detail );

        // nothing changed: nothing is cooked
        second->cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report, both ) );
        ASSERT_TRUE( imports == GetStubImporter().importCount && GetStubCooker().cookedAssets.empty() && second->cookedAssets.empty() );
        ASSERT_TRUE( 2 == report.GetAssetCount( ASSETSTATUS_CACHED ) );

        // a raised version of one cooker cooks that target only; the files of the other target stay as they are
        CAssetCacheEntry before;
        ASSERT_TRUE( LoadCacheEntry( "decision", "props/rock.stub", before ) );
        second->version = 7;
        ASSERT_TRUE( Run( manifest, pipeline, report, both ) );
        ASSERT_TRUE( imports == GetStubImporter().importCount && GetStubCooker().cookedAssets.empty() && 2 == second->cookedAssets.size() );
        CAssetCacheEntry after;
        ASSERT_TRUE( LoadCacheEntry( "decision", "props/rock.stub", after ) );
        ASSERT_TRUE( key == after.m_key && 1 == after.m_cookedBy[ "stubcook" ] && 7 == after.m_cookedBy[ "stubcook2" ] );
        ASSERT_TRUE( 4 == CountCookedFiles( after.m_files, "stubcook" ) && 4 == CountCookedFiles( after.m_files, "stubcook2" ) );
        ASSERT_TRUE( SameFilesOfTarget( before.m_files, after.m_files, "stubcook" ) );

        // a run of the first target only leaves the version of the second one in the entry
        second->cookedAssets.clear();
        ASSERT_TRUE( Run( manifest, pipeline, report, first ) );
        ASSERT_TRUE( GetStubCooker().cookedAssets.empty() && second->cookedAssets.empty() );
        ASSERT_TRUE( LoadCacheEntry( "decision", "props/rock.stub", after ) );
        ASSERT_TRUE( 7 == after.m_cookedBy[ "stubcook2" ] && 4 == CountCookedFiles( after.m_files, "stubcook2" ) );

        // a cook-only run cooks every asset of its targets, whatever the entries say
        CAssetPipelineOptions cookOnly = both;
        cookOnly.mode = PIPELINEMODE_COOK_ONLY;
        ASSERT_TRUE( Run( manifest, pipeline, report, cookOnly ) );
        ASSERT_TRUE( 2 == GetStubCooker().cookedAssets.size() && 2 == second->cookedAssets.size() && imports == GetStubImporter().importCount );
        ASSERT_TRUE( plugins.UnregisterCooker( "stubcook2" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
        CAssetConverterGlobal::Instance()->GetPluginRegistry().UnregisterCooker( "stubcook2" );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Licence restrictions: the record keeps its restriction flags with the names of the store; they do not change the conversion; the plan shows them" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CLicenceRecord record;
        record.m_id = "restricted";
        record.m_restrictions.insert( CLicenceRecord::NoMachineLearning );
        record.m_restrictions.insert( CLicenceRecord::AttributionRequired );
        CORE::CDataNode node( "licence", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( record.Serialize( node ) );
        CLicenceRecord loaded;
        ASSERT_TRUE( loaded.Deserialize( node ) );
        ASSERT_TRUE( loaded.HasRestriction( "noMachineLearning" ) && loaded.HasRestriction( "attributionRequired" ) && !loaded.HasRestriction( "noCommercialUse" ) );
        CORE::CString reason;
        ASSERT_TRUE( loaded.AllowsConversion( reason ) );

        // a record without flags is written without a "restrictions" member
        CLicenceRecord plain;
        plain.m_id = "plain";
        CORE::CDataNode plainNode( "licence", GUCEF_DATATYPE_OBJECT );
        plain.Serialize( plainNode );
        ASSERT_TRUE( GUCEF_NULL == plainNode.FindChild( "restrictions" ) );

        // through the JSON of a record file, in a pack
        const CORE::CString manifest = WriteStandardPack( "restrictions", CORE::CString::Empty );
        WriteWorkFile( "restrictions/licences/rec.licence.json", "{ \"id\": \"rec\", \"store\": \"Test store\", \"licence\": \"Test licence\", "
                       "\"restrictions\": [ \"noMachineLearning\", \"editorialOnly\" ] }" );
        CAssetPackPlan plan;
        ASSERT_TRUE( Plan( manifest, plan ) );
        ASSERT_TRUE( plan.conversionAllowed && 2 == plan.restrictions.size() && plan.restrictions.end() != plan.restrictions.find( "noMachineLearning" ) );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Observer: the number of assets once indexed, the phases in order and the report entry of every asset" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "phases", CORE::CString::Empty );
        CRunModeObserver observer;
        CAssetPipelineOptions options;
        options.observer = &observer;
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( Run( manifest, pipeline, report, options ) );
        ASSERT_TRUE( 2 == observer.indexed && 2 == observer.finished && 2 == observer.reports );
        ASSERT_TRUE( 5 == observer.phases.size() );
        if ( 5 == observer.phases.size() )
        {
            ASSERT_TRUE( PIPELINEPHASE_LICENCE == observer.phases[ 0 ] && PIPELINEPHASE_INDEX == observer.phases[ 1 ] && PIPELINEPHASE_CONVERT == observer.phases[ 2 ] );
            ASSERT_TRUE( PIPELINEPHASE_COOK == observer.phases[ 3 ] && PIPELINEPHASE_REPORT == observer.phases[ 4 ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
