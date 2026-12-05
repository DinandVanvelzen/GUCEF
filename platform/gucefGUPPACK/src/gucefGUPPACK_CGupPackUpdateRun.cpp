/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H
#include "gucefGUPPACK_CGupPackPackAssembler.h"
#define GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#include "gucefGUPPACK_CGupPackUpdateRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackUpdateRun::CGupPackUpdateRun( const CGupPackUpdateSettings& settings, CGupPackUpdateOutcome& outcome )
    : m_settings( settings )
    , m_outcome( outcome )
    , m_fileAccess( settings.GetFileAccess().IsNULL() ? CGupPackNativeFileAccess::Make() : settings.GetFileAccess() )
    , m_observer( settings.GetObserver() )
{GUCEF_TRACE;

    m_outcome = CGupPackUpdateOutcome();
}

/*-------------------------------------------------------------------------*/

CGupPackUpdateRun::~CGupPackUpdateRun()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CGupPackUpdateSettings&
CGupPackUpdateRun::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CGupPackUpdateOutcome&
CGupPackUpdateRun::GetOutcome( void )
{GUCEF_TRACE;

    return m_outcome;
}

/*-------------------------------------------------------------------------*/

TGupPackFileAccessPtr
CGupPackUpdateRun::GetFileAccess( void ) const
{GUCEF_TRACE;

    return m_fileAccess;
}

/*-------------------------------------------------------------------------*/

IGupPackUpdateObserver*
CGupPackUpdateRun::GetObserver( void ) const
{GUCEF_TRACE;

    return m_observer;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::Fail( EGupPackUpdateFailure failure, const CORE::CString& message )
{GUCEF_TRACE;

    m_outcome.SetSuccess( false );
    m_outcome.SetFailure( failure );
    m_outcome.SetReason( message );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackUpdate: " << message );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::Progress( EGupPackUpdateStage stage, UInt64 done, UInt64 total )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_observer && !m_observer->OnProgress( stage, done, total ) )
        return Fail( GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::Succeed( const CGupPackVersionId& installed )
{GUCEF_TRACE;

    m_outcome.SetSuccess( true );
    m_outcome.SetFailure( GUPPACK_UPDATE_OK );
    m_outcome.SetInstalledVersion( installed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::ReportBaseCheck( CGupPackDeltaReader::EBaseCheck check, const CORE::CString& reason )
{GUCEF_TRACE;

    switch ( check )
    {
        case CGupPackDeltaReader::BASE_OK:                  return true;
        case CGupPackDeltaReader::BASE_UNKNOWN:             return Fail( GUPPACK_UPDATE_BASE_UNKNOWN, "The delta pack does not apply to the installed version: " + reason );
        case CGupPackDeltaReader::BASE_UNRELATED_PACK:      return Fail( GUPPACK_UPDATE_BASE_UNRELATED, "The delta pack does not apply to the installed version: " + reason );
        case CGupPackDeltaReader::BASE_WRONG_GENERATION:    return Fail( GUPPACK_UPDATE_BASE_WRONG_GENERATION, "The delta pack does not apply to the installed version: " + reason );
        default:                                            return Fail( GUPPACK_UPDATE_BASE_WRONG_DIGEST, "The delta pack does not apply to the installed version: " + reason );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::CheckDelta( const TGupPackDeltaReaderPtr& delta )
{GUCEF_TRACE;

    if ( delta.IsNULL() || delta->GetStatus() != CGupPackDeltaReader::STATUS_OK )
        return Fail( GUPPACK_UPDATE_DELTA_REFUSED, "There is no delta pack that was loaded and accepted" );
    if ( delta->IsSigned() && !delta->IsVerified() && !m_settings.GetPolicy().GetAcceptUnverified() )
        return Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack is signed and its signature was not verified" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::JournalFailed( const CGupPackUpdateJournal& journal, const CORE::CString& what, const CORE::CString& reason )
{GUCEF_TRACE;

    m_outcome.SetJournalSteps( journal.GetStepCount() );
    if ( journal.WasStopped() )
        return Fail( GUPPACK_UPDATE_STOPPED, "The update was ended at a step of its journal, as a crash would: " + what );
    return Fail( GUPPACK_UPDATE_IO_ERROR, what + ": " + reason );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::RecoverPath( const CORE::CString& path )
{GUCEF_TRACE;

    CGupPackUpdateJournal journal( m_fileAccess, m_observer );
    if ( !journal.Exists( path ) )
        return true;
    if ( !Progress( GUPPACK_UPDATE_RECOVERING, 0, 0 ) )
        return false;
    CORE::CString error;
    if ( !journal.Load( path, error ) )
        return Fail( GUPPACK_UPDATE_RECOVERY_FAILED, "The journal of an earlier update cannot be used: " + error );

    bool done = false;
    EGupPackUpdateRecovery kind = GUPPACK_RECOVERY_ROLLED_BACK;
    CGupPackVersionId installed = journal.GetBaseVersion();
    switch ( journal.GetState() )
    {
        case CGupPackUpdateJournal::STATE_BEGUN:
            done = journal.Discard( error );
            break;
        case CGupPackUpdateJournal::STATE_PREPARED:
            if ( journal.CanRollForward() )
            {
                kind = GUPPACK_RECOVERY_ROLLED_FORWARD;
                installed = journal.GetResultVersion();
                done = journal.RollForward( error );
            }
            else
                done = journal.RollBack( error );
            break;
        default:
            kind = GUPPACK_RECOVERY_FINISHED;
            installed = journal.GetResultVersion();
            done = journal.Finish( error );
            break;
    }
    m_outcome.SetJournalSteps( journal.GetStepCount() );
    if ( !done )
    {
        if ( journal.WasStopped() )
            return Fail( GUPPACK_UPDATE_STOPPED, "The recovery was ended at a step of its journal" );
        return Fail( GUPPACK_UPDATE_RECOVERY_FAILED, "The journal of an earlier update cannot be completed or taken back: " + error );
    }
    m_outcome.SetRecovery( kind );
    m_outcome.SetInstalledVersion( installed );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackUpdate: Recovered the update of " << path << ": " << ( kind == GUPPACK_RECOVERY_ROLLED_FORWARD ? "completed" : ( kind == GUPPACK_RECOVERY_FINISHED ? "finished" : "taken back" ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::Abandon( CGupPackUpdateJournal& journal, EGupPackUpdateFailure failure, const CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString ignored;
    if ( failure != GUPPACK_UPDATE_STOPPED && !journal.WasStopped() )
        journal.Discard( ignored );
    m_outcome.SetJournalSteps( journal.GetStepCount() );
    if ( journal.WasStopped() && failure != GUPPACK_UPDATE_STOPPED )
        return Fail( GUPPACK_UPDATE_STOPPED, "The update was ended at a step of its journal, as a crash would" );
    return Fail( failure, message );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::Switch( CGupPackUpdateJournal& journal, const CGupPackVersionId& result )
{GUCEF_TRACE;

    CORE::CString error;
    if ( !journal.Prepare( error ) )
    {
        if ( !journal.WasStopped() )
        {
            CORE::CString ignored;
            journal.Discard( ignored );
        }
        return JournalFailed( journal, "the journal could not be prepared", error );
    }
    // the switch is not cancelled: a half switched version must never stay
    Progress( GUPPACK_UPDATE_SWITCHING, 0, 0 );
    if ( !journal.RollForward( error ) )
    {
        if ( journal.WasStopped() )
            return JournalFailed( journal, "the switch was cut", error );
        // a switch that fails halfway is taken back as far as it can be
        CORE::CString ignored;
        journal.RollBack( ignored );
        return JournalFailed( journal, "the new version could not be moved into place", error );
    }
    m_outcome.SetJournalSteps( journal.GetStepCount() );
    Progress( GUPPACK_UPDATE_FINISHING, 1, 1 );
    return Succeed( result );
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackUpdateRun::LoadPack( TGupPackFileAccessPtr fileAccess, const CORE::CString& indexFilePath, const CGupPackTrustPolicy& policy, CORE::CString& error )
{GUCEF_TRACE;

    CORE::IOAccessPtr access = fileAccess->OpenForRead( indexFilePath );
    if ( access.IsNULL() )
    {
        error = "The pack cannot be opened: " + indexFilePath;
        return TGupPackReaderPtr();
    }
    TGupPackReaderPtr reader( GUCEF_NEW CGupPackReader() );
    CGupPackFileVolumeOpener* opener = GUCEF_NEW CGupPackFileVolumeOpener( indexFilePath, fileAccess );

    // an update moves sealed blocks and never opens them: it needs no content key to read the pack it works on
    CGupPackTrustPolicy keyless = policy;
    keyless.SetAllowKeylessAccess( true );
    if ( !reader->Load( access, SGupPackLimits(), &keyless, TGupPackVolumeOpenerPtr( opener ) ) )
    {
        error = "The pack is not accepted: " + indexFilePath + ": " + reader->GetErrorMessage();
        return TGupPackReaderPtr();
    }
    return reader;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::InstallPack( const CGupPackResultIndex& index                      ,
                                IGupPackBlockSource& blocks                           ,
                                const CORE::CString& finalPath                        ,
                                const CGupPackVersionId& base                         ,
                                const CGupPackVersionId& result                       ,
                                const GUCEF::vector< CORE::CString >& removePaths     ,
                                TGupPackReaderPtr* releaseBeforeSwitch                )
{GUCEF_TRACE;

    CORE::CString error;
    if ( !CGupPackPackAssembler::CheckBlocks( index, blocks, error ) )
        return Fail( GUPPACK_UPDATE_BLOCK_MISSING, error );

    // from here on files are written: the journal first, and the new pack beside the installed one
    CGupPackUpdateJournal journal( m_fileAccess, m_observer );
    if ( !journal.Begin( CGupPackUpdateJournal::TARGET_PACK, finalPath, base, result, error ) )
        return JournalFailed( journal, "the journal of the update cannot be written", error );

    const CORE::CString stageIndex = Join( journal.GetStagePath(), LeafOf( finalPath ) );
    CGupPackPackAssembler assembler( m_fileAccess );
    if ( !assembler.Assemble( index, blocks, stageIndex, m_observer, &journal ) )
    {
        if ( assembler.WasStopped() )
            return Abandon( journal, GUPPACK_UPDATE_STOPPED, assembler.GetErrorMessage() );
        if ( assembler.WasCancelled() )
            return Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
        return Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "The new pack cannot be made: " + assembler.GetErrorMessage() );
    }
    m_outcome.SetBytesWritten( assembler.GetBytesWritten() );
    m_outcome.SetFilesWritten( assembler.GetStagedFileCount() );
    m_outcome.SetBlocksCopied( assembler.GetBlockCount() );
    if ( !Progress( GUPPACK_UPDATE_VERIFYING, 0, 1 ) )
        return Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );

    // the new pack is verified under the policy, against the signature, and has to be the version that it stands for
    {
        CGupPackTrustPolicy verifyPolicy = m_settings.GetPolicy();
        verifyPolicy.SetStateStore( GUCEF_NULL );
        CORE::CString verifyError;
        TGupPackReaderPtr staged = LoadPack( m_fileAccess, stageIndex, verifyPolicy, verifyError );
        UInt8 digest[ 32 ];
        if ( staged.IsNULL() )
            return Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new pack does not verify: " + verifyError );
        if ( !staged->GetIndex().GetRootDigest( digest ) || !CORE::CSha256::ConstantTimeEquals( digest, result.GetDigest(), 32 ) ||
             0 != memcmp( staged->GetIndex().GetHeader().packId, result.GetPackId(), 16 ) || staged->GetIndex().GetHeader().generation != result.GetGeneration() )
            return Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new pack is not the version that the signed index describes" );
    }

    GUCEF::vector< CORE::CString > stagedFiles;
    GUCEF::vector< UInt64 > stagedSizes;
    for ( UInt32 f = 0; f < assembler.GetStagedFileCount(); ++f )
    {
        stagedFiles.push_back( assembler.GetStagedFilePath( f ) );
        stagedSizes.push_back( assembler.GetStagedFileSize( f ) );
    }
    return InstallStagedPack( journal, finalPath, stagedFiles, stagedSizes, result, removePaths, &blocks, releaseBeforeSwitch );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::InstallStagedPack( CGupPackUpdateJournal& journal                   ,
                                      const CORE::CString& finalPath                   ,
                                      const GUCEF::vector< CORE::CString >& stagedFiles ,
                                      const GUCEF::vector< UInt64 >& stagedSizes       ,
                                      const CGupPackVersionId& result                  ,
                                      const GUCEF::vector< CORE::CString >& removePaths ,
                                      IGupPackBlockSource* releaseSource               ,
                                      TGupPackReaderPtr* releaseReader                 )
{GUCEF_TRACE;

    // the files that are moved: the volumes first and the index file last, then what the old pack had and the new one does not
    const CORE::CString finalDirectory = DirectoryOf( finalPath );
    CGupPackFileVolumeOpener finalVolumes( finalPath, m_fileAccess );
    const UInt32 newVolumes = (UInt32) stagedFiles.size() - 1;
    GUCEF::vector< CGupPackUpdateItem > items;
    for ( UInt32 f = 1; f <= (UInt32) stagedFiles.size(); ++f )
    {
        const UInt32 at = f % (UInt32) stagedFiles.size();         // the index file (0) comes last
        CGupPackUpdateItem item;
        const CORE::CString leaf = LeafOf( stagedFiles[ at ] );
        item.SetFinalPath( finalDirectory.IsNULLOrEmpty() ? leaf : Join( finalDirectory, leaf ) );
        item.SetStagePath( stagedFiles[ at ] );
        item.SetBackupPath( Join( journal.GetBackupPath(), leaf ) );
        item.SetSize( stagedSizes[ at ] );
        item.SetKind( m_fileAccess->FileExists( item.GetFinalPath() ) ? GUPPACK_ITEM_REPLACE : GUPPACK_ITEM_ADD );
        items.push_back( item );
    }
    for ( UInt32 v = 0; v < 65536 && m_fileAccess->FileExists( finalVolumes.GetVolumePath( v ) ); ++v )
    {
        if ( v < newVolumes )
            continue;
        CGupPackUpdateItem item;
        item.SetKind( GUPPACK_ITEM_REMOVE );
        item.SetFinalPath( finalVolumes.GetVolumePath( v ) );
        item.SetBackupPath( Join( journal.GetBackupPath(), LeafOf( finalVolumes.GetVolumePath( v ) ) ) );
        items.push_back( item );
    }
    for ( size_t r = 0; r < removePaths.size(); ++r )
    {
        if ( !m_fileAccess->FileExists( removePaths[ r ] ) )
            continue;
        CGupPackUpdateItem item;
        item.SetKind( GUPPACK_ITEM_REMOVE );
        item.SetFinalPath( removePaths[ r ] );
        item.SetBackupPath( Join( journal.GetBackupPath(), LeafOf( removePaths[ r ] ) ) );
        items.push_back( item );
    }
    if ( items.size() == 1 && items[ 0 ].GetKind() == GUPPACK_ITEM_REPLACE )
    {
        // the only file of the update: one rename over the old file, which is atomic
        items[ 0 ].SetKind( GUPPACK_ITEM_REPLACE_ATOMIC );
        items[ 0 ].SetBackupPath( CORE::CString() );
    }
    for ( size_t i = 0; i < items.size(); ++i )
        journal.AddItem( items[ i ] );

    // the files that were read are let go before they are moved
    if ( GUCEF_NULL != releaseSource )
        releaseSource->ReleaseFiles();
    if ( GUCEF_NULL != releaseReader )
        releaseReader->Unlink();
    return Switch( journal, result );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateRun::StripTrailingSeparators( const CORE::CString& path )
{GUCEF_TRACE;

    UInt32 length = CGupPackFormat::ByteLength( path );
    while ( length > 1 && ( path.C_String()[ length - 1 ] == '/' || path.C_String()[ length - 1 ] == '\\' ) )
        --length;
    return CORE::CString( path.C_String(), length );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateRun::Join( const CORE::CString& directory, const CORE::CString& relative )
{GUCEF_TRACE;

    return StripTrailingSeparators( directory ) + "/" + relative;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateRun::ParentOf( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( path );
    for ( UInt32 i = length; i > 0; --i )
        if ( path.C_String()[ i - 1 ] == '/' )
            return CORE::CString( path.C_String(), i - 1 );
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateRun::LeafOf( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( path );
    for ( UInt32 i = length; i > 0; --i )
        if ( path.C_String()[ i - 1 ] == '/' || path.C_String()[ i - 1 ] == '\\' )
            return CORE::CString( path.C_String() + i, length - i );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackUpdateRun::DirectoryOf( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( path );
    for ( UInt32 i = length; i > 0; --i )
        if ( path.C_String()[ i - 1 ] == '/' || path.C_String()[ i - 1 ] == '\\' )
            return i > 1 ? CORE::CString( path.C_String(), i - 1 ) : CORE::CString( path.C_String(), 1 );
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackUpdateRun::IsSafeRelativePath( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 length = CGupPackFormat::ByteLength( path );
    if ( length == 0 || length > 1024 )
        return false;
    const char* p = path.C_String();
    UInt32 segmentStart = 0;
    for ( UInt32 i = 0; i <= length; ++i )
    {
        if ( i < length && ( p[ i ] == '\\' || p[ i ] == ':' ) )
            return false;
        if ( i == length || p[ i ] == '/' )
        {
            const UInt32 segment = i - segmentStart;
            if ( segment == 0 || ( segment == 1 && p[ segmentStart ] == '.' ) || ( segment == 2 && p[ segmentStart ] == '.' && p[ segmentStart + 1 ] == '.' ) )
                return false;
            segmentStart = i + 1;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
