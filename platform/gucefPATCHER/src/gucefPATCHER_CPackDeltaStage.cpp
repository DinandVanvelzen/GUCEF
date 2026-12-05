/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CPackDeltaStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt64 AuxiliarySequenceBit = (UInt64) 1 << 63;

/*-------------------------------------------------------------------------*/

static bool
GetSizeOf( VFS::CVFS& vfs, const CORE::CString& vfsPath, UInt64& size )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !vfs.GetFileMetaData( vfsPath, metaData ) || !metaData.hasResourceSizeInBytes )
        return false;
    size = metaData.resourceSizeInBytes;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
MakeParentDirectories( VFS::CVFS& vfs, const CORE::CString& vfsFilePath )
{GUCEF_TRACE;

    const CORE::CString parent = CORE::StripFilename( vfsFilePath );
    if ( parent.IsNULLOrEmpty() || vfs.DirExists( parent ) )
        return true;
    return vfs.CreateDir( parent );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackDeltaStage::CPackResult::CPackResult( void )
    : component()
    , target()
    , kind()
    , action( CPackDeltaPlanner::ACTION_FETCH_BASE )
    , reason( CPackDeltaPlanner::REASON_NONE )
    , installedVersion()
    , targetVersion()
    , linksPlanned( 0 )
    , linksApplied( 0 )
    , chainBytes( 0 )
    , baseBytes( 0 )
    , applied( false )
    , fellBack( false )
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::CPackResult::CPackResult( const CPackResult& src )
    : component( src.component )
    , target( src.target )
    , kind( src.kind )
    , action( src.action )
    , reason( src.reason )
    , installedVersion( src.installedVersion )
    , targetVersion( src.targetVersion )
    , linksPlanned( src.linksPlanned )
    , linksApplied( src.linksApplied )
    , chainBytes( src.chainBytes )
    , baseBytes( src.baseBytes )
    , applied( src.applied )
    , fellBack( src.fellBack )
    , detail( src.detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::CPackResult::~CPackResult()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::CPackResult&
CPackDeltaStage::CPackResult::operator=( const CPackResult& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        component = src.component;
        target = src.target;
        kind = src.kind;
        action = src.action;
        reason = src.reason;
        installedVersion = src.installedVersion;
        targetVersion = src.targetVersion;
        linksPlanned = src.linksPlanned;
        linksApplied = src.linksApplied;
        chainBytes = src.chainBytes;
        baseBytes = src.baseBytes;
        applied = src.applied;
        fellBack = src.fellBack;
        detail = src.detail;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackDeltaStage::CPackResult::GetSavedBytes( void ) const
{GUCEF_TRACE;

    if ( !applied || chainBytes >= baseBytes )
        return 0;
    return baseBytes - chainBytes;
}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::CPackDeltaStage( void )
    : m_registry( GUCEF_NULL )
    , m_settings()
    , m_transferSettings()
    , m_sources()
    , m_listener( GUCEF_NULL )
    , m_readHook( GUCEF_NULL )
    , m_cancellationSource()
    , m_hasCancellationSource( false )
    , m_cancel( false )
    , m_activeTransfer( GUCEF_NULL )
    , m_excluded()
    , m_results()
    , m_lastError()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::~CPackDeltaStage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetRegistry( const CContentUpdateRegistry* registry )
{GUCEF_TRACE;

    m_registry = registry;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetSettings( const CPackDeltaSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetTransferSettings( const CTransferStage::SSettings& settings )
{GUCEF_TRACE;

    m_transferSettings = settings;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetSources( const CORE::CString::StringVector& sourcePrefixes )
{GUCEF_TRACE;

    m_sources = sourcePrefixes;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetListener( IUpdateStageListener* listener )
{GUCEF_TRACE;

    m_listener = listener;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetReadHook( ITransferReadHook* readHook )
{GUCEF_TRACE;

    m_readHook = readHook;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetCancellationSource( const CORE::CFutureResultSource& source )
{GUCEF_TRACE;

    m_cancellationSource = source;
    m_hasCancellationSource = true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringSet
CPackDeltaStage::GetExcludedBlobs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_excluded;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::SetExcludedBlobs( const CORE::CString::StringSet& blobs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_excluded = blobs;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::Exclude( const CORE::CString& blob )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_excluded.insert( blob );
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::ExcludeChain( const CPackDeltaPlanner::CDecision& decision )
{GUCEF_TRACE;

    for ( size_t i=0; i<decision.chain.size(); ++i )
        Exclude( decision.chain[ i ].file.blob );
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancel = true;
    if ( GUCEF_NULL != m_activeTransfer )
        m_activeTransfer->RequestCancellation();
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaStage::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancel;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaStage::PollCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_cancel && m_hasCancellationSource && m_cancellationSource.IsCancellationRequested() )
        m_cancel = true;
    return m_cancel;
}

/*-------------------------------------------------------------------------*/

CPackDeltaStage::TPackResultVector
CPackDeltaStage::GetResults( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_results;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackDeltaStage::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackDeltaStage::GetAuxiliarySequence( UInt64 sequence )
{GUCEF_TRACE;

    return sequence | AuxiliarySequenceBit;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::Cleanup( const CORE::CString& root, UInt64 sequence )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString auxDir = CApplyTransaction::GetDefaultStagingDir( CReleaseRepository::NormaliseVfsPath( root ), GetAuxiliarySequence( sequence ) );
    if ( vfs.DirExists( auxDir ) )
        vfs.DeleteDir( auxDir, true );
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::RemoveStaleWork( VFS::CVFS& vfs, const CORE::CString& root, UInt64 sequence )
{GUCEF_TRACE;

    // the work area of a cut apply of another release: nothing wants it any more
    const CORE::CString stages = CApplyTransaction::GetDefaultStagingDir( root, 0 );
    const CORE::CString stageRoot = CORE::StripFilename( stages );
    if ( stageRoot.IsNULLOrEmpty() || !vfs.DirExists( stageRoot ) )
        return;
    CORE::CString::StringVector listed;
    vfs.GetDirList( listed, stageRoot, false, false, CORE::CString::EmptyStringSet );
    const CORE::CString keep = CORE::ToString( GetAuxiliarySequence( sequence ) );
    for ( size_t i=0; i<listed.size(); ++i )
    {
        UInt64 number = 0;
        if ( !CReleaseDocumentRules::ParseDecimalUInt64( listed[ i ], number ) || 0 == ( number & AuxiliarySequenceBit ) || listed[ i ] == keep )
            continue;
        vfs.DeleteDir( CReleaseRepository::JoinVfsPath( stageRoot, listed[ i ] ), true );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaStage::RecoverPacks( const CReleaseManifest& installed, const CORE::CString& contentRoot )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_registry )
        return true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    bool ok = true;
    for ( size_t c=0; c<installed.components.size(); ++c )
    {
        const CReleaseComponent& component = installed.components[ c ];
        for ( size_t p=0; p<component.packs.size(); ++p )
        {
            TContentUpdateStrategyPtr strategy;
            if ( !m_registry->TryGet( component.packs[ p ].kind, strategy ) )
                continue;
            CContentUpdateOutcome outcome;
            const CORE::CString path = CReleaseRepository::JoinVfsPath( contentRoot, component.packs[ p ].target );
            if ( !strategy->Recover( vfs, path, outcome ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: The update of \"" << path << "\" that was cut cannot be recovered: " << outcome.detail );
                ok = false;
            }
            else
            if ( !outcome.detail.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: Recovery of \"" << path << "\": " << outcome.detail );
            }
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaStage::Run( const CReleaseManifest& manifest      ,
                      const CReleasePlanner::SPlan& plan    ,
                      const CORE::CString& root             ,
                      const CORE::CString& contentRoot      ,
                      UInt64 sequence                       )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_results.clear();
        m_lastError.Clear();
    }
    if ( !m_settings.enabled || GUCEF_NULL == m_registry )
        return true;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString normalRoot = CReleaseRepository::NormaliseVfsPath( root );
    RemoveStaleWork( vfs, normalRoot, sequence );
    for ( size_t c=0; c<manifest.components.size(); ++c )
    {
        const CReleaseComponent& component = manifest.components[ c ];
        for ( size_t p=0; p<component.packs.size(); ++p )
        {
            if ( PollCancellation() )
            {
                m_lastError = "the delta step was cancelled";
                return false;
            }
            const CReleasePack& pack = component.packs[ p ];

            // only a pack whose file the plan fetches: a pack that is there and right, or that the install does not own, is left alone
            bool fetched = false;
            for ( size_t o=0; o<plan.operations.size(); ++o )
            {
                if ( CReleasePlanner::OPERATION_FETCH == plan.operations[ o ].type && plan.operations[ o ].path == pack.target )
                {
                    fetched = true;
                    break;
                }
            }
            if ( !fetched )
                continue;
            const CReleaseFileEntry* base = GUCEF_NULL;
            for ( size_t f=0; f<component.files.size(); ++f )
            {
                if ( component.files[ f ].path == pack.target )
                {
                    base = &component.files[ f ];
                    break;
                }
            }
            if ( GUCEF_NULL == base )
                continue;

            CPackResult result;
            result.component = component.name;
            result.target = pack.target;
            result.kind = pack.kind;
            result.targetVersion = pack.version;
            result.baseBytes = base->storedSize;
            DeliverPack( vfs, component, pack, *base, normalRoot, contentRoot, sequence, result );
            {
                MT::CScopeMutex lock( m_lock );
                m_results.push_back( result );
            }
            if ( PollCancellation() )
            {
                m_lastError = "the delta step was cancelled";
                return false;
            }
            if ( pack.required && !result.applied && CPackDeltaPlanner::REASON_NO_STRATEGY == result.reason )
            {
                m_lastError = "the release requires the pack \"" + pack.target + "\" to be delivered by the kind \"" + pack.kind + "\", for which there is no strategy";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaStage::DeliverPack( VFS::CVFS& vfs                        ,
                              const CReleaseComponent& component    ,
                              const CReleasePack& pack              ,
                              const CReleaseFileEntry& base         ,
                              const CORE::CString& root             ,
                              const CORE::CString& contentRoot      ,
                              UInt64 sequence                       ,
                              CPackResult& result                   )
{GUCEF_TRACE;

    TContentUpdateStrategyPtr strategy;
    const bool haveStrategy = m_registry->TryGet( pack.kind, strategy ) && !strategy.IsNULL();

    CPackDeltaPlanner::CInput input;
    input.pack = &pack;
    input.baseStoredBytes = base.storedSize;
    input.strategyAvailable = haveStrategy;
    input.settings = m_settings;
    input.excludedBlobs = GetExcludedBlobs();

    const CORE::CString installedPath = CReleaseRepository::JoinVfsPath( contentRoot, pack.target );
    if ( haveStrategy && m_settings.enabled && vfs.FileExists( installedPath ) )
    {
        CContentUpdateOutcome identified;
        if ( strategy->Identify( vfs, installedPath, input.installedVersion, identified ) )
            result.installedVersion = input.installedVersion;
        else
        {
            input.installedVersion.Clear();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: The version of \"" << installedPath << "\" is not known: " << identified.detail );
        }
    }

    CPackDeltaPlanner::CDecision decision;
    CPackDeltaPlanner::Plan( input, decision );
    result.action = decision.action;
    result.reason = decision.reason;
    result.linksPlanned = (UInt32) decision.chain.size();
    result.chainBytes = decision.chainBytes;
    result.baseBytes = decision.baseBytes;
    if ( CPackDeltaPlanner::ACTION_APPLY_CHAIN != decision.action )
    {
        result.detail = CPackDeltaPlanner::ReasonToString( decision.reason );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: \"" << pack.target << "\" is fetched as a whole: " << result.detail );
        return;
    }

    if ( ApplyChain( vfs, *strategy, component, base, decision, installedPath, root, sequence, result ) )
    {
        result.applied = true;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: \"" << pack.target << "\" is made from " << result.linksApplied << " deltas of " << result.chainBytes <<
            " bytes instead of the base of " << result.baseBytes << " bytes" );
    }
    else
    {
        result.fellBack = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackDeltaStage: \"" << pack.target << "\" falls back to the base: " << result.detail );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaStage::ApplyChain( VFS::CVFS& vfs                             ,
                             IContentUpdateStrategy& strategy           ,
                             const CReleaseComponent& component         ,
                             const CReleaseFileEntry& base              ,
                             const CPackDeltaPlanner::CDecision& decision,
                             const CORE::CString& installedPath         ,
                             const CORE::CString& root                  ,
                             UInt64 sequence                            ,
                             CPackResult& result                        )
{GUCEF_TRACE;

    const CORE::CString stageDir = CApplyTransaction::GetDefaultStagingDir( root, sequence );
    const CORE::CString auxDir = CApplyTransaction::GetDefaultStagingDir( root, GetAuxiliarySequence( sequence ) );
    const CORE::CString workDir = CReleaseRepository::JoinVfsPath( auxDir, "work" );

    // room for the work files: two packs at most at one time, as the base needs one
    UInt64 freeBytes = 0;
    if ( vfs.GetFreeStorageSpace( root, freeBytes ) )
    {
        const UInt64 needed = base.size * ( decision.chain.size() > 1 ? 2 : 1 ) + m_transferSettings.freeSpaceMarginBytes;
        if ( m_transferSettings.checkFreeSpace && freeBytes < needed )
        {
            result.detail = "the volume has " + CORE::ToString( freeBytes ) + " bytes free and the chain needs " + CORE::ToString( needed );
            return false;
        }
    }

    // the delta files, verified against the signed manifest by the transfer stage, into the auxiliary stage
    CReleasePlanner::SPlan fetchPlan;
    for ( size_t i=0; i<decision.chain.size(); ++i )
    {
        CReleasePlanner::SOperation operation;
        operation.type = CReleasePlanner::OPERATION_FETCH;
        operation.path = decision.chain[ i ].file.path;
        operation.component = component.name;
        operation.entry = decision.chain[ i ].file;
        fetchPlan.operations.push_back( operation );
    }
    {
        CTransferStage transfer;
        transfer.SetSettings( m_transferSettings );
        transfer.SetSources( m_sources );
        transfer.SetListener( m_listener );
        transfer.SetReadHook( m_readHook );
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_hasCancellationSource )
                transfer.SetCancellationSource( m_cancellationSource );
            if ( m_cancel )
                transfer.RequestCancellation();
            m_activeTransfer = &transfer;
        }
        const bool fetched = transfer.Run( fetchPlan, root, GetAuxiliarySequence( sequence ), CApplyJournal::MODE_IN_PLACE );
        {
            MT::CScopeMutex lock( m_lock );
            m_activeTransfer = GUCEF_NULL;
        }
        if ( !fetched )
        {
            result.detail = "the deltas cannot be fetched: " + transfer.GetLastError();
            const CTransferStage::TFileFailureVector& failed = transfer.GetFailedFiles();
            for ( size_t f=0; f<failed.size(); ++f )
            {
                for ( size_t i=0; i<decision.chain.size(); ++i )
                {
                    if ( decision.chain[ i ].file.path == failed[ f ].path )
                        Exclude( decision.chain[ i ].file.blob );
                }
            }
            return false;
        }
    }

    // the links, one after the other, each from the output of the one before
    if ( !vfs.DirExists( workDir ) && !vfs.CreateDir( workDir ) )
    {
        result.detail = "the work directory \"" + workDir + "\" cannot be made";
        return false;
    }
    CORE::CString current = installedPath;
    CORE::CString previousOutput;
    for ( size_t i=0; i<decision.chain.size(); ++i )
    {
        if ( PollCancellation() )
        {
            result.detail = "cancelled";
            vfs.DeleteDir( workDir, true );
            return false;
        }
        const CReleasePackDelta& link = decision.chain[ i ];
        const CORE::CString output = CReleaseRepository::JoinVfsPath( workDir, "step" + CORE::ToString( (UInt32) i ) + ".pack" );
        vfs.DeleteFile( output, true );
        CContentUpdateOutcome outcome;
        if ( !strategy.ApplyDelta( vfs, current, CReleaseRepository::JoinVfsPath( auxDir, link.file.path ), output, outcome ) )
        {
            result.detail = "delta " + CORE::ToString( (UInt32) i + 1 ) + " of " + CORE::ToString( (UInt32) decision.chain.size() ) + " is not applied (" +
                            CContentUpdateOutcome::FailureToString( outcome.failure ) + "): " + outcome.detail;
            if ( CContentUpdateOutcome::FAILURE_BASE_MISMATCH == outcome.failure && 0 == i )
                ExcludeChain( decision );
            else
                Exclude( link.file.blob );
            vfs.DeleteDir( workDir, true );
            return false;
        }
        if ( !previousOutput.IsNULLOrEmpty() )
            vfs.DeleteFile( previousOutput, true );
        previousOutput = output;
        current = output;
        ++result.linksApplied;
    }

    // what the chain made is what the manifest says the file is: the size and the SHA-256 of the entry, or it is not used
    UInt64 madeSize = 0;
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CString error;
    if ( !GetSizeOf( vfs, current, madeSize ) || madeSize != base.size )
    {
        result.detail = "the pack that the chain made is " + CORE::ToString( madeSize ) + " bytes, the release says " + CORE::ToString( base.size );
        ExcludeChain( decision );
        vfs.DeleteDir( workDir, true );
        return false;
    }
    if ( !CReleaseBlobIO::HashFile( vfs, current, base.size, m_transferSettings.chunkSize, digest, GUCEF_NULL, GUCEF_NULL, error ) )
    {
        result.detail = "the pack that the chain made cannot be read back: " + error;
        vfs.DeleteDir( workDir, true );
        return false;
    }
    if ( CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize ) != base.sha256 )
    {
        result.detail = "the pack that the chain made does not have the SHA-256 of the release";
        ExcludeChain( decision );
        vfs.DeleteDir( workDir, true );
        return false;
    }

    // verified: into the stage of the release, where the transfer finds it as a file that is there already
    const CORE::CString staged = CReleaseRepository::JoinVfsPath( stageDir, base.path );
    if ( !MakeParentDirectories( vfs, staged ) || !vfs.MoveFileAtomically( current, staged, true ) )
    {
        result.detail = "the pack cannot be put in the stage \"" + stageDir + "\"";
        vfs.DeleteDir( workDir, true );
        return false;
    }
    vfs.DeleteDir( workDir, true );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
