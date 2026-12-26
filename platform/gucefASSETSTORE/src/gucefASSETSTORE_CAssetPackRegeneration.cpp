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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#include "gucefASSETSTORE_CAssetIngestPipeline.h"
#define GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#include "gucefASSETSTORE_CAssetTargetOverlay.h"
#define GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#include "gucefASSETSTORE_CAssetPackRegeneration.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Join( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    return CPackStorageLayout::Join( a, b );
}

/**
 *  Copies the authored inputs of an intermediate folder (CPackStorageLayout::IsAuthoredInput(): the kinds of the adjustment kind table that are authored inputs) into
 *  another one, keeping their paths: a new intermediate made from the originals keeps what people wrote into the old one
 */
bool
CarryAuthoredInputs( const CORE::CString& fromFolder, const CORE::CString& toFolder, UInt32& carried )
{
    carried = 0;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector files;
    CAssetIngestPipeline::ListFiles( fromFolder, files );
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !CPackStorageLayout::IsAuthoredInput( files[ f ] ) )
            continue;
        const CORE::CString target = Join( toFolder, files[ f ] );
        const Int32 slash = target.HasChar( '/', false );
        if ( slash > 0 )
        {
            const CORE::CString parent = target.SubstrToIndex( (UInt32) slash, true );
            if ( !vfs.DirExists( parent ) )
                vfs.CreateDir( parent );
        }
        if ( !vfs.CopyFile( Join( fromFolder, files[ f ] ), target, true ) )
            return false;
        ++carried;
    }
    return true;
}

CORE::CString
SafeName( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString safe;
    const char* bytes = text.C_String();
    for ( UInt32 i=0; i+1<text.ByteSize(); ++i )
    {
        const char c = bytes[ i ];
        safe += ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c ) ? c : '_';
    }
    return safe;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetPackRegeneration::CAssetPackRegeneration( CPrimaryAssetStore& store, const CORE::CFutureResultSource* cancel, CIAssetConversionObserver* observer )
    : CAssetPackConversion( store, cancel )
    , m_mode( MODE_INTERMEDIATE )
    , m_globs()
    , m_cook( true )
    , m_targets()
    , m_acceptErrors( false )
    , m_made()
    , m_generations( GUCEF_NULL )
    , m_revisions( GUCEF_NULL )
    , m_revisionOverrides()
    , m_revisionSet()
    , m_hasRevisionSet( false )
    , m_revisionSetApplied( false )
    , m_overlayOnly( false )
    , m_needsReview()
    , m_reviewed()
    , m_stagedCooked()
    , m_stagingRoot()
    , m_areas()
    , m_currentReport()
    , m_stagedReport()
    , m_pack()
    , m_before()
    , m_after()
    , m_ran( false )
    , m_replaced( false )
    , m_committed( false )
    , m_report( "regeneration", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    m_observer = observer;
    m_notifyEvents = false;
    m_removeOriginals = false;
    m_historyOrigin = "regeneration";
}

/*-------------------------------------------------------------------------*/

CAssetPackRegeneration::~CAssetPackRegeneration()
{GUCEF_TRACE;

    GUCEF_DELETE m_generations;
    m_generations = GUCEF_NULL;
    GUCEF_DELETE m_revisions;
    m_revisions = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::SetRevisionOverrides( const CAssetRevisionSet::TRevisionMap& overrides )
{GUCEF_TRACE;

    m_revisionOverrides = overrides;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::SetRevisionSet( const CAssetRevisionSet& set )
{GUCEF_TRACE;

    m_revisionSet = set;
    m_hasRevisionSet = true;
    m_revisionSetApplied = false;
    m_revisionOverrides = set.revisions;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::SetOverlayOnly( bool overlayOnly )
{GUCEF_TRACE;

    m_overlayOnly = overlayOnly;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::RunHook( CIAssetConverterHook& hook, const CAssetConversionRequest& request, TAssetRecordVector& converted,
                                 CAssetConversionOutcome& hookOutcome )
{GUCEF_TRACE;

    if ( !m_overlayOnly )
        return CAssetPackConversion::RunHook( hook, request, converted, hookOutcome );
    // nothing is cooked: the conversion stays as it is recorded
    hookOutcome.record = m_pack.m_conversion;
    hookOutcome.message = "the target entries of the revisions are applied onto the cooked files, nothing is cooked";
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackRegeneration::IsRevisionSetApplied( void ) const
{GUCEF_TRACE;

    return m_revisionSetApplied;
}

/*-------------------------------------------------------------------------*/

const CAssetRevisionSet&
CAssetPackRegeneration::GetRevisionSet( void ) const
{GUCEF_TRACE;

    return m_revisionSet;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::SetJob( const CORE::CString& jobId, const CORE::CString& origin, const CORE::CString& audit )
{GUCEF_TRACE;

    m_jobId = jobId;
    if ( !origin.IsNULLOrEmpty() )
        m_historyOrigin = origin;
    m_historyPolicy = audit;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CAssetPackRegeneration::GetReport( void ) const
{GUCEF_TRACE;

    return m_report;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::Reset( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_generations;
    m_generations = GUCEF_NULL;
    GUCEF_DELETE m_revisions;
    m_revisions = GUCEF_NULL;
    m_needsReview.clear();
    m_reviewed.clear();
    m_revisionSetApplied = false;
    m_stagedCooked.Clear();
    m_stagedTargets.clear();
    m_stagingRoot.Clear();
    m_areas.clear();
    m_currentReport.Clear();
    m_stagedReport.Clear();
    m_before.Clear();
    m_after.Clear();
    m_ran = false;
    m_replaced = false;
    m_committed = false;
    m_report.Clear();
    m_report.SetName( "regeneration" );
    m_report.SetNodeType( GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

UInt64
CAssetPackRegeneration::GetFolderBytes( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfsFolder.IsNULLOrEmpty() || !vfs.DirExists( vfsFolder ) )
        return 0;
    CORE::CString::StringVector files;
    CAssetIngestPipeline::ListFiles( vfsFolder, files );
    UInt64 bytes = 0;
    for ( size_t f=0; f<files.size(); ++f )
        bytes += vfs.GetFileSize( Join( vfsFolder, files[ f ] ) );
    return bytes;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::Check( CPrimaryAssetStore& store, const CORE::CString& packId, EMode mode, CORE::CString& problem,
                               UInt64& intermediateBytes, UInt64& cookedBytes, bool& hasPrevious )
{GUCEF_TRACE;

    intermediateBytes = 0;
    cookedBytes = 0;
    hasPrevious = false;
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != store.GetPack( packId, pack ) )
    {
        problem = "there is no pack " + packId + " in the catalogue";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString root = store.GetLocationRoot( pack.m_locationId );
    CAssetPackGenerations generations( layout, root );
    hasPrevious = generations.HasPrevious();
    if ( !layout.IsAreaLayout() )
    {
        problem = "the pack is stored in the earlier layout (originals and converted files in one folder): its outputs have no generations; convert it again instead";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }
    if ( GUCEF_NULL == store.GetConverterHook() )
    {
        problem = "no converter is attached to the primary store";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }
    if ( !store.IsLocationOnline( pack.m_locationId ) )
    {
        problem = "the storage location " + pack.m_locationId + " that holds the pack is not reachable";
        return ASSETSTORE_STATUS_UNAVAILABLE;
    }
    intermediateBytes = GetFolderBytes( generations.GetCurrentFolder( CPackStorageLayout::IntermediateArea ) );
    CORE::CString::StringVector targetIds;
    layout.GetCookedTargetIds( targetIds );
    for ( size_t t=0; t<targetIds.size(); ++t )
        cookedBytes += GetFolderBytes( generations.GetCurrentFolder( layout.GetCookedPrefix( CORE::CString::Empty, targetIds[ t ] ) ) );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( layout.GetOriginalFolder( root ) ) )
    {
        problem = "the originals of the pack are not in the store (a pack referenced in place, or one whose originals were removed)";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }
    if ( MODE_TARGET == mode && !vfs.DirExists( generations.GetCurrentFolder( CPackStorageLayout::IntermediateArea ) ) )
    {
        problem = "the pack has no intermediate resources to cook: regenerate the intermediate first";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::Regenerate( const CORE::CString& packId, EMode mode, const CORE::CString::StringVector& assetGlobs, bool cook,
                                    const CORE::CString::StringVector& cookTargets, bool acceptErrors, const CORE::CDataNode& made,
                                    CAssetConversionOutcome& outcome )
{GUCEF_TRACE;

    Reset();
    m_mode = mode;
    m_globs = assetGlobs;
    m_cook = MODE_TARGET == mode || cook;
    m_targets = cookTargets;
    m_acceptErrors = acceptErrors;
    m_made = made;
    m_report.SetAttribute( "mode", MODE_TARGET == mode ? ( m_overlayOnly ? "overlay" : "target" ) : "intermediate" );
    if ( m_overlayOnly && ( MODE_TARGET != mode || assetGlobs.empty() ) )
    {
        outcome = CAssetConversionOutcome();
        outcome.packId = packId;
        outcome.status = ASSETSTORE_STATUS_INVALID_ARGUMENT;
        outcome.message = "a run that only applies the target entries of revisions is a run of the target for named assets";
        return outcome.status;
    }
    TAssetStoreStatus status = Convert( packId, outcome );
    FinishReport();
    DiscardStaging();
    if ( ASSETSTORE_STATUS_OK == status && !m_replaced )
        status = ASSETSTORE_STATUS_FAILED;
    return status;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::GetTargetsOfRun( const CPackStorageLayout& layout, CORE::CString::StringVector& targetIds ) const
{GUCEF_TRACE;

    CORE::CString::StringVector enabled;
    layout.GetCookedTargetIds( enabled );
    targetIds.clear();
    for ( size_t t=0; t<enabled.size(); ++t )
    {
        bool named = m_targets.empty();
        const CORE::CString area = layout.GetCookedPrefix( CORE::CString::Empty, enabled[ t ] );
        for ( size_t n=0; !named && n<m_targets.size(); ++n )
            named = m_targets[ n ].Lowercase() == enabled[ t ].Lowercase() || m_targets[ n ].Lowercase() == area.Lowercase();
        if ( named )
            targetIds.push_back( enabled[ t ] );
    }
    if ( targetIds.empty() && !enabled.empty() )
        targetIds.push_back( enabled[ 0 ] );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::OnPrepare( const CAssetPackRecord& pack, const TAssetRecordVector& assets, const CORE::CString& locationRoot,
                                   CAssetConversionRequest& request, CORE::CString& message )
{GUCEF_TRACE;

    m_pack = pack;
    const CPackStorageLayout layout( pack.m_rootPath );
    if ( !layout.IsAreaLayout() )
    {
        message = "the pack is stored in the earlier layout (originals and converted files in one folder): its outputs have no generations; convert it again instead";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }
    GUCEF_DELETE m_generations;
    m_generations = GUCEF_NEW CAssetPackGenerations( layout, locationRoot );
    CORE::CString note;
    if ( m_generations->Recover( note ) )
        m_report.SetAttribute( "recovered", note );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString intermediate = m_generations->GetCurrentFolder( CPackStorageLayout::IntermediateArea );
    CORE::CString::StringVector skippedTargets;
    CORE::CString::StringVector cookedTargetIds;
    layout.GetCookedTargetIds( cookedTargetIds, &skippedTargets );
    if ( !skippedTargets.empty() )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << pack.m_packId << " is of the earlier storage layout: it has no cooked area for " << CORE::ToString( (UInt32) skippedTargets.size() ) << " other enabled target(s)" );
    CORE::CString::StringVector targetIds;
    GetTargetsOfRun( layout, targetIds );
    if ( targetIds.empty() )
    {
        message = "no target of the store has a cooked area for the pack";
        return ASSETSTORE_STATUS_UNSUPPORTED;
    }
    const CORE::CString cooked = m_generations->GetCurrentFolder( layout.GetCookedPrefix( CORE::CString::Empty, targetIds[ 0 ] ) );
    if ( MODE_TARGET == m_mode && !vfs.DirExists( intermediate ) )
    {
        message = "the pack has no intermediate resources to cook: regenerate the intermediate first";
        return ASSETSTORE_STATUS_NOT_FOUND;
    }

    // the staging folder of this run, in the location of the pack so the swap is a rename
    const CORE::CString job = SafeName( m_jobId.IsNULLOrEmpty() ? CORE::ToString( (UInt64) (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() ) : m_jobId );
    m_stagingRoot = Join( Join( locationRoot, CPackStorageLayout::StagingArea ), "regen-" + SafeName( pack.m_packId ) + "-" + job );
    if ( vfs.DirExists( m_stagingRoot ) )
        vfs.DeleteDir( m_stagingRoot, true );
    if ( !vfs.CreateDir( m_stagingRoot ) )
    {
        message = "the staging folder " + m_stagingRoot + " cannot be made";
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    const CORE::CString stagedIntermediate = Join( m_stagingRoot, CPackStorageLayout::IntermediateArea );
    m_stagedTargets.clear();
    for ( size_t t=0; t<targetIds.size(); ++t )
    {
        const CORE::CString area = layout.GetCookedPrefix( CORE::CString::Empty, targetIds[ t ] );
        m_stagedTargets.push_back( CAssetConversionTargetEntry( targetIds[ t ], Join( m_stagingRoot, area ), area, layout.GetPackFolder() ) );
    }
    const CORE::CString stagedCooked = m_stagedTargets[ 0 ].cookedVfsFolder;
    m_areas.clear();
    if ( MODE_INTERMEDIATE == m_mode )
        m_areas.push_back( CPackStorageLayout::IntermediateArea );
    if ( m_cook )
        for ( size_t t=0; t<m_stagedTargets.size(); ++t )
            m_areas.push_back( m_stagedTargets[ t ].cookedPathPrefix );

    // a run of a part of the pack starts from a copy of the outputs, the other assets keep theirs
    if ( !m_globs.empty() )
    {
        if ( MODE_INTERMEDIATE == m_mode && vfs.DirExists( intermediate ) && !CAssetIngestPipeline::CopyTree( intermediate, stagedIntermediate ) )
        {
            message = "the intermediate resources of the pack cannot be copied to " + stagedIntermediate;
            return ASSETSTORE_STATUS_IO_ERROR;
        }
        for ( size_t t=0; m_cook && t<m_stagedTargets.size(); ++t )
        {
            const CORE::CString current = m_generations->GetCurrentFolder( m_stagedTargets[ t ].cookedPathPrefix );
            if ( vfs.DirExists( current ) && !CAssetIngestPipeline::CopyTree( current, m_stagedTargets[ t ].cookedVfsFolder ) )
            {
                message = "the cooked resources of the pack cannot be copied to " + m_stagedTargets[ t ].cookedVfsFolder;
                return ASSETSTORE_STATUS_IO_ERROR;
            }
        }
        if ( m_cook && !m_overlayOnly )
        {
            // the cooked folder of an asset in scope ("<asset path without extension>") is cooked anew: a file its earlier cook
            // wrote that this one does not (a skeleton of a rig that is gone) does not stay
            for ( size_t g=0; g<m_globs.size(); ++g )
            {
                const CORE::CString path = m_globs[ g ].ReplaceChar( '\\', '/' );
                if ( path.HasChar( '*' ) >= 0 || path.HasChar( '?' ) >= 0 )
                    continue;
                const CORE::CString place = CAssetRevisionWriter::GetTargetPlace( path );
                for ( size_t t=0; t<m_stagedTargets.size(); ++t )
                {
                    const CORE::CString assetFolder = Join( m_stagedTargets[ t ].cookedVfsFolder, place );
                    if ( !path.IsNULLOrEmpty() && vfs.DirExists( assetFolder ) )
                        vfs.DeleteDir( assetFolder, true );
                }
            }
        }
    }

    // a new intermediate of the whole pack starts empty: the authored inputs of the current one go into it first
    if ( MODE_INTERMEDIATE == m_mode && m_globs.empty() && vfs.DirExists( intermediate ) )
    {
        UInt32 carried = 0;
        if ( !CarryAuthoredInputs( intermediate, stagedIntermediate, carried ) )
        {
            message = "the authored inputs of the intermediate cannot be copied to " + stagedIntermediate;
            return ASSETSTORE_STATUS_IO_ERROR;
        }
        m_report.SetAttribute( "authoredInputsCarried", carried );
    }

    // the current revisions of the assets: their intermediate entries go into a new intermediate after the carried inputs
    m_stagedCooked = stagedCooked;
    GUCEF_DELETE m_revisions;
    m_revisions = GUCEF_NEW CAssetRevisionMaterializer( layout, locationRoot, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(),
                                                        CAssetStoreGlobal::Instance()->GetTargetTable() );
    {
        CORE::CString problem;
        const TAssetStoreStatus loaded = m_revisions->Load( m_revisionOverrides, problem );
        if ( ASSETSTORE_STATUS_OK != loaded )
        {
            message = "the revisions of the pack cannot be read: " + problem;
            return loaded;
        }
        if ( MODE_INTERMEDIATE == m_mode && m_revisions->HasRevisions() )
        {
            if ( !vfs.DirExists( stagedIntermediate ) )
                vfs.CreateDir( stagedIntermediate );
            UInt32 placed = 0;
            UInt32 removed = 0;
            const TAssetStoreStatus materialized = m_revisions->MaterializeIntermediate( stagedIntermediate, m_globs, placed, removed, problem );
            if ( ASSETSTORE_STATUS_OK != materialized )
            {
                message = "the files of the current revisions cannot be put in the intermediate: " + problem;
                return materialized;
            }
            m_report.SetAttribute( "revisionFilesPlaced", placed );
            m_report.SetAttribute( "revisionFilesRemoved", removed );
        }
    }

    request.reconvert = MODE_INTERMEDIATE == m_mode;
    request.assetGlobs = m_globs;
    request.cookTargets = m_targets;
    if ( m_targets.empty() && m_stagedTargets.size() > 1 )
    {
        for ( size_t t=0; t<m_stagedTargets.size(); ++t )
            request.cookTargets.push_back( m_stagedTargets[ t ].targetId );
    }
    request.keepPartialResult = m_acceptErrors;
    request.cookedVfsFolder = stagedCooked;
    request.cookedPathPrefix = m_stagedTargets[ 0 ].cookedPathPrefix;
    request.cookedResourcePath = m_stagedTargets[ 0 ].cookedResourcePath;
    request.targetEntries = m_stagedTargets;
    if ( MODE_TARGET == m_mode )
    {
        // the intermediate of the pack is read, the cooked files and the report of the cook go to the staging folder
        request.convertedVfsFolder = intermediate;
        request.cookOnly = true;
        m_currentReport = Join( cooked, "cook-report.json" );
        m_stagedReport = Join( stagedCooked, "cook-report.json" );
        request.reportVfsPath = m_stagedReport;
        for ( size_t t=0; t<m_stagedTargets.size(); ++t )
            if ( !vfs.DirExists( m_stagedTargets[ t ].cookedVfsFolder ) )
                vfs.CreateDir( m_stagedTargets[ t ].cookedVfsFolder );
    }
    else
    {
        request.convertedVfsFolder = stagedIntermediate;
        request.noCook = !m_cook;
        m_currentReport = Join( intermediate, "report.json" );
        m_stagedReport = Join( stagedIntermediate, "report.json" );
    }
    if ( MODE_TARGET == m_mode && !vfs.FileExists( m_currentReport ) )
        m_before.Load( Join( intermediate, "report.json" ) );
    else
        m_before.Load( m_currentReport );
    m_report.SetAttribute( "staging", m_stagingRoot );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::OnConverted( const CAssetConversionRequest& request, TAssetStoreStatus& hookStatus, CAssetConversionOutcome& hookOutcome,
                                     const TAssetRecordVector& assets, TAssetRecordVector& converted, CORE::CString& message )
{GUCEF_TRACE;

    const bool completed = ASSETSTORE_STATUS_OK == hookStatus || ASSETSTORE_STATUS_FAILED == hookStatus;
    m_ran = completed;
    if ( !completed )
        return ASSETSTORE_STATUS_OK;

    // the report of a run of a part of the pack goes into that of the pack
    if ( !m_globs.empty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( m_stagedReport ) )
        CAssetConversionReportSummary::MergeReportFiles( m_currentReport, m_stagedReport, m_stagedReport );
    m_after.Load( m_stagedReport );

    if ( ASSETSTORE_STATUS_FAILED == hookStatus && m_acceptErrors )
    {
        // the caller takes the outputs of a run with errors: the assets that failed have none
        hookOutcome.problems.push_back( "the outputs were put in place although the run had errors (acceptErrors): " + hookOutcome.message );
        hookStatus = ASSETSTORE_STATUS_OK;
    }
    if ( m_after.found && ( !m_globs.empty() || MODE_INTERMEDIATE == m_mode ) && !m_after.assets.empty() )
    {
        // the counts of the conversion record describe the whole pack
        hookOutcome.record.convertedCount = m_after.GetCount( "converted" );
        hookOutcome.record.approximatedCount = m_after.GetCount( "approximated" );
        hookOutcome.record.cachedCount = m_after.GetCount( "cached" );
        hookOutcome.record.skippedCount = m_after.GetCount( "skipped" );
        hookOutcome.record.failedCount = m_after.GetCount( "failed" ) + m_after.GetCount( "refused" );
    }
    if ( MODE_TARGET == m_mode && m_pack.m_conversion.IsSet() )
    {
        // a cook keeps what the conversion of the intermediate counted
        hookOutcome.record.convertedCount = m_pack.m_conversion.convertedCount;
        hookOutcome.record.approximatedCount = m_pack.m_conversion.approximatedCount;
        hookOutcome.record.cachedCount = m_pack.m_conversion.cachedCount;
        hookOutcome.record.skippedCount = m_pack.m_conversion.skippedCount;
        hookOutcome.record.failedCount = m_pack.m_conversion.failedCount;
        hookOutcome.record.reportPath = m_pack.m_conversion.reportPath;
    }

    // the target entries of the current revisions go onto the cooked files of the run
    if ( m_cook && ASSETSTORE_STATUS_OK == hookStatus && GUCEF_NULL != m_revisions && m_revisions->HasRevisions() )
    {
        for ( size_t t=0; t<m_stagedTargets.size(); ++t )
        {
            // the version of the cooker of the target; the last cooker that is recorded when none is named after the target
            Int64 cookerVersion = -1;
            bool named = false;
            for ( CORE::CString::StringSet::const_iterator c=hookOutcome.record.converters.begin(); c!=hookOutcome.record.converters.end(); ++c )
            {
                CORE::CString name;
                UInt32 version = 0;
                if ( !CAssetConversionRecord::ParseConverterEntry( (*c), name, version ) || 0 != name.HasSubstr( "cooker:", true ) )
                    continue;
                const bool ofTarget = name == "cooker:" + m_stagedTargets[ t ].targetId;
                if ( ofTarget || !named )
                    cookerVersion = (Int64) version;
                named = named || ofTarget;
            }
            CORE::CDataNode overlay;
            CORE::CString problem;
            CORE::CString::StringSet needsReview;
            CORE::CString::StringSet reviewed;
            const TAssetStoreStatus applied = CAssetTargetOverlay( *m_revisions ).Apply( m_stagedTargets[ t ].targetId, m_stagedTargets[ t ].cookedVfsFolder, m_globs, cookerVersion,
                                                                                        overlay, needsReview, reviewed, problem );
            if ( ASSETSTORE_STATUS_OK != applied )
            {
                message = "the target entries of the current revisions cannot be applied to the target " + m_stagedTargets[ t ].targetId + ": " + problem;
                return applied;
            }
            // an asset that one target withheld needs review whatever the other targets did
            m_needsReview.insert( needsReview.begin(), needsReview.end() );
            m_reviewed.insert( reviewed.begin(), reviewed.end() );
            m_report.AddChild( overlay );
        }
        for ( CORE::CString::StringSet::const_iterator n=m_needsReview.begin(); n!=m_needsReview.end(); ++n )
            m_reviewed.erase( (*n) );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::OnCommit( const CAssetConversionRequest& request, TAssetStoreStatus hookStatus, const CAssetPackRecord& before,
                                  const TAssetRecordVector& beforeAssets, CORE::CString& message )
{GUCEF_TRACE;

    if ( ASSETSTORE_STATUS_OK != hookStatus || GUCEF_NULL == m_generations )
    {
        // nothing is put in place: the outputs of the pack stay as they were
        DiscardStaging();
        return ASSETSTORE_STATUS_OK;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t t=1; t<m_stagedTargets.size(); ++t )
    {
        // a target whose cooked files were not staged keeps the files it has
        if ( !vfs.DirExists( m_stagedTargets[ t ].cookedVfsFolder ) )
        {
            const CORE::CString::StringVector::iterator area = std::find( m_areas.begin(), m_areas.end(), m_stagedTargets[ t ].cookedPathPrefix );
            if ( area != m_areas.end() )
                m_areas.erase( area );
        }
    }
    CORE::CDataNode generation;
    CAssetPackGenerations::MakeGeneration( before, beforeAssets, &m_made, generation );
    AddRevisionsOfGeneration( generation );
    CORE::CString problem;
    if ( !m_generations->Replace( m_stagingRoot, m_areas, generation, problem ) )
    {
        message = "the regenerated outputs could not be put in place: " + problem;
        DiscardStaging();
        return ASSETSTORE_STATUS_IO_ERROR;
    }
    m_replaced = true;
    if ( m_hasRevisionSet )
    {
        // the outputs of the set are in place: a crash from here on applies the set
        CAssetRevisionWriter writer( CPackStorageLayout( m_pack.m_rootPath ), GetStore().GetLocationRoot( m_pack.m_locationId ),
                                     CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
        if ( ASSETSTORE_STATUS_OK != writer.MarkJournal( m_revisionSet, CAssetRevisionStore::JournalSwapped, problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << m_pack.m_packId << ": the journal marker of the set " << m_revisionSet.setId << " cannot be written: " << problem );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::OnCommitted( bool persisted )
{GUCEF_TRACE;

    if ( !m_replaced || GUCEF_NULL == m_generations )
        return;
    if ( persisted )
    {
        m_generations->Commit();
        m_committed = true;
        FinishRevisionSet();
        RecordReviewState();
        return;
    }
    // the catalogue did not take it: the files go back
    CORE::CString problem;
    if ( m_hasRevisionSet )
    {
        CAssetRevisionWriter writer( CPackStorageLayout( m_pack.m_rootPath ), GetStore().GetLocationRoot( m_pack.m_locationId ),
                                     CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
        writer.MarkJournal( m_revisionSet, CAssetRevisionStore::JournalStored, problem );
    }
    m_generations->Undo( problem );
    m_replaced = false;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::FinishRevisionSet( void )
{GUCEF_TRACE;

    if ( !m_hasRevisionSet )
        return;
    CPrimaryAssetStore& store = GetStore();
    CAssetRevisionWriter writer( CPackStorageLayout( m_pack.m_rootPath ), store.GetLocationRoot( m_pack.m_locationId ),
                                 CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
    m_revisionSet.state = CAssetRevisionSet::StateApplied;
    m_revisionSet.problem.Clear();
    m_revisionSet.finishedUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    m_revisionSet.needsReviewAssets.clear();
    for ( CAssetRevisionSet::TRevisionMap::const_iterator r=m_revisionSet.revisions.begin(); r!=m_revisionSet.revisions.end(); ++r )
        if ( m_needsReview.end() != m_needsReview.find( (*r).first ) )
            m_revisionSet.needsReviewAssets.insert( (*r).first );
    const CORE::CString origin = CAssetRevisionSet::KindMakeCurrent == m_revisionSet.kind ? CAssetRevisionRecords::OriginMakeCurrent : CAssetRevisionRecords::OriginPublish;
    CORE::CString problem;
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    {
        MT::CScopeMutex indexLock( store.GetIndexLock() );
        status = writer.FinishSet( store.GetCatalogue(), m_revisionSet, origin, problem );
    }
    m_revisionSetApplied = ASSETSTORE_STATUS_OK == status;
    m_report.SetAttribute( "revisionSet", m_revisionSet.setId );
    m_report.SetAttribute( "revisionSetApplied", m_revisionSetApplied );
    if ( !m_revisionSetApplied )
    {
        // the marker stays at "swapped": the recovery of the pack applies the set
        m_report.SetAttribute( "revisionSetProblem", problem );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << m_pack.m_packId << ": the set " << m_revisionSet.setId << " is in place but not recorded: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::AddRevisionsOfGeneration( CORE::CDataNode& generation ) const
{GUCEF_TRACE;

    // the current revision of every asset with revisions, as the outputs that are replaced hold them; an asset that is not
    // named is at revision 0
    CAssetRevisionMaterializer current( CPackStorageLayout( m_pack.m_rootPath ), GetStore().GetLocationRoot( m_pack.m_locationId ),
                                        CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
    CORE::CString problem;
    if ( ASSETSTORE_STATUS_OK != current.Load( CAssetRevisionSet::TRevisionMap(), problem ) )
        return;
    CORE::CString::StringMap assets;
    current.GetAssets( assets );
    CORE::CDataNode* node = generation.AddChild( "revisions", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector needsReview;
    for ( CORE::CString::StringMap::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        const CAssetRevision* revision = current.FindCurrent( (*a).first );
        node->SetAttribute( (*a).first, GUCEF_NULL == revision ? (Int64) 0 : revision->revision );
        if ( GUCEF_NULL != revision && CAssetRevision::StateNeedsReview == revision->state )
            needsReview.push_back( (*a).first );
    }
    generation.SetValuesOfChildByName( "revisionsNeedingReview", needsReview );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::RestoreRevisionsOfGeneration( const CORE::CDataNode& restored, const CORE::CDataNode& made )
{GUCEF_TRACE;

    const CORE::CDataNode* node = restored.FindChild( "revisions" );
    if ( GUCEF_NULL == node )
        return;
    CPrimaryAssetStore& store = GetStore();
    const CPackStorageLayout layout( m_pack.m_rootPath );
    const CORE::CString root = store.GetLocationRoot( m_pack.m_locationId );
    CAssetRevisionMaterializer current( layout, root, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
    CORE::CString problem;
    if ( ASSETSTORE_STATUS_OK != current.Load( CAssetRevisionSet::TRevisionMap(), problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << m_pack.m_packId << ": the revisions of the rollback cannot be recorded: " << problem );
        return;
    }
    CORE::CString::StringMap assets;
    current.GetAssets( assets );
    CORE::CString::StringVector reviewList;
    restored.GetValuesOfChildByName( "revisionsNeedingReview", reviewList );

    // the outputs that are current again hold these revisions: a set of the rollback makes them current
    CAssetRevisionSet set;
    set.packId = m_pack.m_packId;
    set.kind = CAssetRevisionSet::KindRollback;
    set.createdUtcMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    set.setId = CAssetRevisionSet::MakeSetId( m_pack.m_packId, set.createdUtcMs );
    set.authorCaller = made.GetAttributeValueOrChildValueByName( "caller" ).AsString( CORE::CString::Empty, true );
    set.authorKind = made.GetAttributeValueOrChildValueByName( "machine" ).AsBool( false, true ) ? CAssetRevisionSet::AuthorAgent : CAssetRevisionSet::AuthorOwner;
    set.jobId = m_jobId;
    set.notes = "the previous generation of the outputs of the pack is current again";
    for ( CORE::CString::StringMap::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        const CAssetRevision* now = current.FindCurrent( (*a).first );
        const Int64 nowRevision = GUCEF_NULL == now ? 0 : now->revision;
        const Int64 restoredRevision = node->GetAttributeValueOrChildValueByName( (*a).first ).AsInt64( 0, true );
        const bool review = reviewList.end() != std::find( reviewList.begin(), reviewList.end(), (*a).first );
        const bool nowReview = GUCEF_NULL != now && CAssetRevision::StateNeedsReview == now->state;
        if ( restoredRevision == nowRevision && review == nowReview )
            continue;
        set.baseRevisions[ (*a).first ] = nowRevision;
        set.revisions[ (*a).first ] = restoredRevision;
        set.assetPaths[ (*a).first ] = (*a).second;
        if ( review )
            set.needsReviewAssets.insert( (*a).first );
    }
    if ( set.revisions.empty() )
        return;
    set.state = CAssetRevisionSet::StateApplied;
    set.finishedUtcMs = set.createdUtcMs;
    CAssetRevisionWriter writer( layout, root, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    {
        MT::CScopeMutex indexLock( store.GetIndexLock() );
        status = writer.FinishSet( store.GetCatalogue(), set, CAssetRevisionRecords::OriginRollback, problem );
    }
    m_report.SetAttribute( "revisionSet", set.setId );
    m_report.SetAttribute( "revisionsRestored", (UInt32) set.revisions.size() );
    if ( ASSETSTORE_STATUS_OK != status )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << m_pack.m_packId << ": the revisions of the rollback cannot be recorded: " << problem );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::RecordReviewState( void )
{GUCEF_TRACE;

    if ( m_hasRevisionSet )
    {
        // the assets of the set have their review state in the set
        for ( CAssetRevisionSet::TRevisionMap::const_iterator r=m_revisionSet.revisions.begin(); r!=m_revisionSet.revisions.end(); ++r )
        {
            m_needsReview.erase( (*r).first );
            m_reviewed.erase( (*r).first );
        }
    }
    if ( GUCEF_NULL == m_revisions || ( m_needsReview.empty() && m_reviewed.empty() ) )
        return;
    CPrimaryAssetStore& store = GetStore();
    CAssetRevisionWriter writer( CPackStorageLayout( m_pack.m_rootPath ), store.GetLocationRoot( m_pack.m_locationId ),
                                 m_revisions->GetKinds(), m_revisions->GetTargets() );
    bool changed = false;
    CORE::CString problem;
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    {
        MT::CScopeMutex indexLock( store.GetIndexLock() );
        status = writer.RecordReviewState( store.GetCatalogue(), m_pack.m_packId, m_needsReview, m_reviewed, m_jobId, changed, problem );
    }
    m_report.SetAttribute( "revisionsNeedingReview", (UInt32) m_needsReview.size() );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_report.SetAttribute( "revisionReviewProblem", problem );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPackRegeneration: Pack " << m_pack.m_packId << ": the review state of the revisions cannot be recorded: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::DiscardStaging( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !m_stagingRoot.IsNULLOrEmpty() && vfs.DirExists( m_stagingRoot ) )
        vfs.DeleteDir( m_stagingRoot, true );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackRegeneration::FinishReport( void )
{GUCEF_TRACE;

    m_before.SerializeCounts( *m_report.AddChild( "before", GUCEF_DATATYPE_OBJECT ) );
    m_after.SerializeCounts( *m_report.AddChild( "after", GUCEF_DATATYPE_OBJECT ) );
    UInt32 improved = 0;
    UInt32 regressed = 0;
    if ( m_after.found )
        CAssetConversionReportSummary::Compare( m_before, m_after, MaxListedChanges, *m_report.AddChild( "changes", GUCEF_DATATYPE_OBJECT ), improved, regressed );
    if ( m_after.found && !m_after.unmatched.empty() )
        m_report.SetValuesOfChildByName( "unmatched", m_after.unmatched );
    m_report.SetAttribute( "ran", m_ran );
    m_report.SetAttribute( "replaced", m_replaced && m_committed );
    m_report.SetValuesOfChildByName( "areas", m_areas );
    m_report.SetAttribute( "reportPath", m_replaced && m_committed ? m_currentReport : m_before.reportPath );
    m_report.SetAttribute( "previousGeneration", GUCEF_NULL != m_generations && m_generations->HasPrevious() ? m_generations->GetPreviousFolder() : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetPackRegeneration::Rollback( const CORE::CString& packId, const CORE::CDataNode& made, CAssetConversionOutcome& outcome )
{GUCEF_TRACE;

    Reset();
    m_report.SetAttribute( "mode", "rollback" );
    outcome = CAssetConversionOutcome();
    outcome.packId = packId;
    outcome.jobId = m_jobId.IsNULLOrEmpty() ? MakeJobId() : m_jobId;
    const Int64 startedAtMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    CPrimaryAssetStore& store = GetStore();
    CAssetPackRecord pack;
    TAssetRecordVector assets;
    if ( ASSETSTORE_STATUS_OK != store.GetPack( packId, pack ) )
    {
        outcome.status = ASSETSTORE_STATUS_NOT_FOUND;
        outcome.message = "there is no pack " + packId + " in the catalogue";
        return outcome.status;
    }
    if ( ASSETSTORE_STATUS_OK != store.GetAssets( packId, assets ) )
    {
        outcome.status = ASSETSTORE_STATUS_DATABASE_ERROR;
        outcome.message = "the assets of the pack cannot be read";
        return outcome.status;
    }
    if ( !store.IsLocationOnline( pack.m_locationId ) )
    {
        outcome.status = ASSETSTORE_STATUS_UNAVAILABLE;
        outcome.message = "the storage location " + pack.m_locationId + " that holds the pack is not reachable";
        return outcome.status;
    }
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString root = store.GetLocationRoot( pack.m_locationId );
    GUCEF_DELETE m_generations;
    m_generations = GUCEF_NEW CAssetPackGenerations( layout, root );
    CORE::CString note;
    if ( m_generations->Recover( note ) )
        m_report.SetAttribute( "recovered", note );
    if ( !m_generations->HasPrevious() )
    {
        outcome.status = ASSETSTORE_STATUS_NOT_FOUND;
        outcome.message = "there is no previous generation of the outputs of pack " + packId + " to roll back to";
        FinishReport();
        return outcome.status;
    }
    m_currentReport = Join( m_generations->GetCurrentFolder( CPackStorageLayout::IntermediateArea ), "report.json" );
    m_before.Load( m_currentReport );

    m_pack = pack;
    CORE::CDataNode current;
    CAssetPackGenerations::MakeGeneration( pack, assets, &made, current );
    AddRevisionsOfGeneration( current );
    CORE::CDataNode restored;
    CORE::CString problem;
    if ( !m_generations->Rollback( current, restored, m_areas, problem ) )
    {
        outcome.status = ASSETSTORE_STATUS_IO_ERROR;
        outcome.message = problem;
        FinishReport();
        return outcome.status;
    }
    m_replaced = true;
    m_ran = true;
    CAssetPackRecord rolledBack( pack );
    TAssetRecordVector rolledBackAssets( assets );
    CAssetPackGenerations::ApplyGeneration( restored, rolledBack, rolledBackAssets );
    outcome.status = ASSETSTORE_STATUS_OK;
    outcome.state = rolledBack.m_state;
    outcome.record = rolledBack.m_conversion;
    outcome.message = "the outputs of the previous generation (" + CORE::CString( restored.FindChild( "made" ) != GUCEF_NULL ?
        restored.FindChild( "made" )->GetAttributeValueOrChildValueByName( "operation" ).AsString( CORE::CString( "unknown" ), true ) : CORE::CString( "unknown" ) ) + ") are current again";
    CORE::CString message;
    const TAssetStoreStatus written = RestoreState( rolledBack, rolledBackAssets, outcome, startedAtMs, message );
    OnCommitted( ASSETSTORE_STATUS_OK == written );
    if ( ASSETSTORE_STATUS_OK == written )
        RestoreRevisionsOfGeneration( restored, made );
    if ( ASSETSTORE_STATUS_OK != written )
    {
        outcome.status = written;
        outcome.message = message;
    }
    m_after.Load( m_currentReport );
    FinishReport();
    return outcome.status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
