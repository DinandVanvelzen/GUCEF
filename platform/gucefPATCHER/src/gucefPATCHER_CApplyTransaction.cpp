/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#include "gucefPATCHER_CApplyTransaction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CApplyTransaction::JournalFileName = "journal.json";
const CORE::CString CApplyTransaction::ProgressFileName = "journal.progress.json";
const CORE::CString CApplyTransaction::StageDirName = "stage";
const CORE::CString CApplyTransaction::BackupDirName = "backup";
const CORE::CString CApplyTransaction::CurrentDirName = "current";
const CORE::CString CApplyTransaction::VersionsDirName = "versions";
const UInt32 CApplyTransaction::DefaultKeepVersions;

static UInt32 g_applyCounter = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static VFS::CVFS&
Vfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

/** A VFS directory path without the separators at its end */
static CORE::CString
TrimDir( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString trimmed = path;
    while ( trimmed.Length() > 0 && ( '/' == trimmed[ trimmed.Length()-1 ] || '\\' == trimmed[ trimmed.Length()-1 ] ) )
        trimmed = trimmed.CutChars( 1, false );
    return trimmed;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Join( const CORE::CString& root, const CORE::CString& relativePath )
{GUCEF_TRACE;

    return root + '/' + relativePath;
}

/*-------------------------------------------------------------------------*/

/** Whether the file is there, and its size when the VFS knows it */
static bool
GetFileSize( const CORE::CString& vfsPath, UInt64& size, bool& hasSize )
{GUCEF_TRACE;

    hasSize = false;
    size = 0;
    VFS::CVFS& vfs = Vfs();
    if ( !vfs.FileExists( vfsPath ) )
        return false;
    CORE::CResourceMetaData metaData;
    if ( vfs.GetFileMetaData( vfsPath, metaData ) && metaData.hasResourceSizeInBytes )
    {
        size = metaData.resourceSizeInBytes;
        hasSize = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The executable bit of a file, when the platform keeps one */
static bool
GetExecutable( const CORE::CString& vfsPath, bool& executable )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !Vfs().GetFileMetaData( vfsPath, metaData ) || !metaData.hasIsExecutable )
        return false;
    executable = metaData.isExecutable;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString CApplyTransaction::ExternalKeptPrefix = "external-";

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::MakeExternalKeptName( const CInstallState& installed )
{GUCEF_TRACE;

    // the time in milliseconds, zero padded, so that the names sort oldest first; the fingerprint says what it was
    CORE::CString digits = CORE::ToString( CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() );
    while ( digits.Length() < 13 )
        digits = "0" + digits;
    CORE::CString name = ExternalKeptPrefix + digits;
    if ( installed.externalFingerprint.Length() >= 8 )
        name += '-' + installed.externalFingerprint.SubstrFromRange( 0, 8 );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::IsExternalKeptName( const CORE::CString& name )
{GUCEF_TRACE;

    if ( !name.StartsWith( ExternalKeptPrefix ) )
        return false;
    const UInt32 start = ExternalKeptPrefix.Length();
    if ( name.Length() < start + 13 )
        return false;
    for ( UInt32 i=start; i<start+13; ++i )
    {
        const UInt32 digit = name[ i ];
        if ( digit < '0' || digit > '9' )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsProtectedConflict( CReleasePlanner::TIssueKind kind )
{GUCEF_TRACE;

    return CReleasePlanner::CONFLICT_PROTECTED_COMPONENT_DIFFERS == kind    ||
           CReleasePlanner::CONFLICT_PROTECTED_COMPONENT_UNVERIFIED == kind ||
           CReleasePlanner::CONFLICT_PATH_OWNED_BY_PROTECTED == kind        ||
           CReleasePlanner::CONFLICT_PATH_BLOCKED_BY_PROTECTED == kind;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CApplyTransaction::CApplyTransaction( void )
    : m_journal()
    , m_hasJournal( false )
    , m_installRoot()
    , m_codecName( CInstallStateStore::DefaultCodec )
    , m_stateStore()
    , m_lastError()
    , m_crashAfterSteps( 0 )
    , m_stepCount( 0 )
    , m_crashed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CApplyTransaction::~CApplyTransaction()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CApplyTransaction::SetCodec( const CORE::CString& codecName )
{GUCEF_TRACE;

    m_codecName = codecName;
    m_stateStore.SetCodec( codecName );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CApplyTransaction::GetCodec( void ) const
{GUCEF_TRACE;

    return m_codecName;
}

/*-------------------------------------------------------------------------*/

void
CApplyTransaction::Reset( const CORE::CString& installRoot )
{GUCEF_TRACE;

    m_journal.Clear();
    m_hasJournal = false;
    m_installRoot = TrimDir( installRoot );
    m_stateStore.SetInstallRoot( m_installRoot );
    m_stateStore.SetCodec( m_codecName );
    m_lastError.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Fail( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_crashed )
        return false;   // a simulated death says nothing more
    m_lastError = reason;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: " << reason << " (install \"" << m_installRoot << "\")" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Mutated( void )
{GUCEF_TRACE;

    ++m_stepCount;
    if ( 0 != m_crashAfterSteps && m_stepCount >= m_crashAfterSteps )
    {
        m_crashed = true;
        m_lastError = "test crash";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::WriteProgress( void )
{GUCEF_TRACE;

    ++m_journal.revision;
    if ( !m_journal.StoreProgress( Vfs(), GetProgressPath( m_installRoot ), m_codecName ) )
        return Fail( "Failed to store the progress of the journal" );
    return Mutated();
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::JoinInstallPath( const CORE::CString& relativePath, CORE::CString& vfsPath )
{GUCEF_TRACE;

    CReleaseValidationReport::TIssueCode issue = CReleaseDocumentRules::CheckRelativePath( relativePath );
    if ( CReleaseValidationReport::ISSUE_NONE != issue )
        return Fail( "The path \"" + relativePath + "\" is refused: " + CReleaseValidationReport::IssueCodeToString( issue ) );
    vfsPath = Join( m_installRoot, relativePath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::JoinEnginePath( const CORE::CString& relativePath, CORE::CString& vfsPath )
{GUCEF_TRACE;

    // a path of the engine is below .patch, and what follows .patch obeys the rules of every path
    const CORE::CString prefix = CReleaseDocumentRules::ReservedTopLevelSegment + '/';
    if ( !relativePath.StartsWith( prefix ) || relativePath.Length() <= prefix.Length() )
        return Fail( "The engine path \"" + relativePath + "\" is not below " + CReleaseDocumentRules::ReservedTopLevelSegment );
    const CORE::CString remainder = relativePath.CutChars( prefix.Length(), true );
    CReleaseValidationReport::TIssueCode issue = CReleaseDocumentRules::CheckRelativePath( remainder );
    if ( CReleaseValidationReport::ISSUE_NONE != issue )
        return Fail( "The engine path \"" + relativePath + "\" is refused: " + CReleaseValidationReport::IssueCodeToString( issue ) );
    vfsPath = Join( m_installRoot, relativePath );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CApplyTransaction::NoteDirectoriesOf( const CORE::CString& relativePath )
{GUCEF_TRACE;

    CORE::CString directory = CReleaseDocumentRules::GetParentPath( relativePath );
    while ( !directory.IsNULLOrEmpty() )
    {
        if ( m_journal.directoriesAtBegin.find( directory ) != m_journal.directoriesAtBegin.end() )
            return;     // so are the ones above it
        m_journal.directoriesAtBegin[ directory ] = Vfs().DirExists( Join( m_installRoot, directory ) );
        directory = CReleaseDocumentRules::GetParentPath( directory );
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::SetExecutable( const CORE::CString& vfsPath, bool executable )
{GUCEF_TRACE;

    // a platform without the bit (Windows) reports none: nothing to do there
    bool current = false;
    if ( !GetExecutable( vfsPath, current ) || current == executable )
        return true;
    CORE::CResourceMetaData metaData;
    metaData.hasIsExecutable = true;
    metaData.isExecutable = executable;
    if ( !Vfs().SetFileMetaData( vfsPath, metaData ) )
        return Fail( "Failed to set the executable bit of \"" + vfsPath + "\"" );
    return Mutated();
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::RemoveEmptyParents( const CORE::CString& relativePath )
{GUCEF_TRACE;

    // a directory left empty by a file that went away goes too, so that a file can take its place; DeleteDir()
    // without its contents removes only an empty directory
    VFS::CVFS& vfs = Vfs();
    CORE::CString directory = CReleaseDocumentRules::GetParentPath( relativePath );
    while ( !directory.IsNULLOrEmpty() )
    {
        const CORE::CString vfsDir = Join( m_installRoot, directory );
        if ( !vfs.DirExists( vfsDir ) || !vfs.DeleteDir( vfsDir, false ) )
            return true;
        if ( !Mutated() )
            return false;
        directory = CReleaseDocumentRules::GetParentPath( directory );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::RemoveCreatedParents( const CORE::CString& relativePath )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();
    CORE::CString directory = CReleaseDocumentRules::GetParentPath( relativePath );
    while ( !directory.IsNULLOrEmpty() )
    {
        CApplyJournal::TDirectoryStateMap::const_iterator i = m_journal.directoriesAtBegin.find( directory );
        if ( i == m_journal.directoriesAtBegin.end() || (*i).second )
            return true;    // a directory of before the apply, and so are the ones above it
        const CORE::CString vfsDir = Join( m_installRoot, directory );
        if ( !vfs.DirExists( vfsDir ) || !vfs.DeleteDir( vfsDir, false ) )
            return true;
        if ( !Mutated() )
            return false;
        directory = CReleaseDocumentRules::GetParentPath( directory );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::RemoveCreatedDirectory( const CORE::CString& relativePath )
{GUCEF_TRACE;

    // a directory the apply made where a file of before has to come back, left empty by a reversal
    CApplyJournal::TDirectoryStateMap::const_iterator i = m_journal.directoriesAtBegin.find( relativePath );
    if ( i == m_journal.directoriesAtBegin.end() || (*i).second )
        return true;
    VFS::CVFS& vfs = Vfs();
    const CORE::CString vfsDir = Join( m_installRoot, relativePath );
    if ( vfs.DirExists( vfsDir ) && vfs.DeleteDir( vfsDir, false ) )
        return Mutated();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::RestoreDirectories( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();

    // the directories the apply made and that are empty again go, the deepest first (byte order puts a directory
    // before everything below it) ...
    CApplyJournal::TDirectoryStateMap::const_reverse_iterator r = m_journal.directoriesAtBegin.rbegin();
    while ( r != m_journal.directoriesAtBegin.rend() )
    {
        if ( !(*r).second )
        {
            CORE::CString vfsDir;
            if ( !JoinInstallPath( (*r).first, vfsDir ) )
                return false;
            if ( vfs.DirExists( vfsDir ) && vfs.DeleteDir( vfsDir, false ) && !Mutated() )
                return false;
        }
        ++r;
    }

    // ... and the directories of before that the apply emptied and removed are made again
    CApplyJournal::TDirectoryStateMap::const_iterator i = m_journal.directoriesAtBegin.begin();
    while ( i != m_journal.directoriesAtBegin.end() )
    {
        if ( (*i).second )
        {
            CORE::CString vfsDir;
            if ( !JoinInstallPath( (*i).first, vfsDir ) )
                return false;
            if ( !vfs.DirExists( vfsDir ) )
            {
                if ( !vfs.CreateDir( vfsDir ) )
                    return Fail( "Failed to make the directory \"" + vfsDir + "\" again" );
                if ( !Mutated() )
                    return false;
            }
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::ClearReadOnly( const CORE::CString& vfsDirPath )
{GUCEF_TRACE;

    // where a read-only file cannot be deleted (Windows) the flag goes first; elsewhere it is no attribute of the file
    VFS::CVFS& vfs = Vfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, vfsDirPath, true, true, CORE::CString::Empty );
    for ( VFS::CVFS::TStringVector::const_iterator i = files.begin(); i != files.end(); ++i )
    {
        CORE::CResourceMetaData metaData;
        if ( vfs.GetFileMetaData( (*i), metaData ) && metaData.hasIsReadOnly && metaData.isReadOnly )
        {
            CORE::CResourceMetaData writeable;
            writeable.hasIsReadOnly = true;
            writeable.isReadOnly = false;
            vfs.SetFileMetaData( (*i), writeable );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::DeleteEngineDir( const CORE::CString& vfsDirPath )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();
    if ( !vfs.DirExists( vfsDirPath ) )
        return true;
    ClearReadOnly( vfsDirPath );
    if ( !vfs.DeleteDir( vfsDirPath, true ) )
        return Fail( "Failed to remove the directory \"" + vfsDirPath + "\"" );
    return Mutated();
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::RemoveJournalFiles( void )
{GUCEF_TRACE;

    // the journal goes first: a progress document without its journal is ignored, a journal without its progress is not
    VFS::CVFS& vfs = Vfs();
    const CORE::CString paths[] = { GetJournalPath( m_installRoot ), GetProgressPath( m_installRoot ) };
    for ( UInt32 i=0; i<sizeof( paths ) / sizeof( paths[ 0 ] ); ++i )
    {
        if ( vfs.FileExists( paths[ i ] ) )
        {
            if ( !vfs.DeleteFile( paths[ i ], true ) )
                return Fail( "Failed to remove \"" + paths[ i ] + "\"" );
            if ( !Mutated() )
                return false;
        }
        if ( CVfsDocumentFile::RemoveTempFiles( vfs, paths[ i ] ) > 0 && !Mutated() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::CleanupAfterCommit( void )
{GUCEF_TRACE;

    CORE::CString stageDir;
    if ( !JoinEnginePath( m_journal.stageDir, stageDir ) )
        return false;
    if ( !DeleteEngineDir( stageDir ) || !RemoveJournalFiles() )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Sequence " << m_journal.targetSequence << " of " << m_journal.product <<
        " is committed in \"" << m_installRoot << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::CleanupAfterRollback( void )
{GUCEF_TRACE;

    CORE::CString stageDir;
    if ( !JoinEnginePath( m_journal.stageDir, stageDir ) || !DeleteEngineDir( stageDir ) )
        return false;
    if ( !m_journal.backupDir.IsNULLOrEmpty() )
    {
        CORE::CString backupDir;
        if ( !JoinEnginePath( m_journal.backupDir, backupDir ) || !DeleteEngineDir( backupDir ) )
            return false;
    }
    if ( !RemoveJournalFiles() )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Sequence " << m_journal.targetSequence << " of " << m_journal.product <<
        " is rolled back in \"" << m_installRoot << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Begin( const CReleasePlanner::SPlan& plan  ,
                          const CReleaseManifest& target      ,
                          const CInstallState& installed      ,
                          const CORE::CString& installRoot    ,
                          const CORE::CString& stagingDir     ,
                          TApplyMode mode                     )
{GUCEF_TRACE;


    if ( m_crashed )
        return false;
    Reset( installRoot );
    VFS::CVFS& vfs = Vfs();

    // everything is checked before anything changes
    if ( m_installRoot.IsNULLOrEmpty() )
        return Fail( "No install root is given" );
    if ( !vfs.IsWriteable( m_installRoot ) )
        return Fail( "The install root is not in a writeable mount" );
    if ( vfs.FileExists( GetJournalPath( m_installRoot ) ) )
        return Fail( "A journal of an earlier apply exists: Recover() first" );
    if ( target.product.IsNULLOrEmpty() || 0 == target.sequence )
        return Fail( "The target has no product or sequence" );
    if ( plan.HasConflicts() )
    {
        UInt32 protectedConflicts = 0;
        for ( CReleasePlanner::TIssueVector::const_iterator i = plan.conflicts.begin(); i != plan.conflicts.end(); ++i )
        {
            if ( IsProtectedConflict( (*i).kind ) )
                ++protectedConflicts;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Conflict " << CReleasePlanner::IssueKindToString( (*i).kind ) <<
                " at \"" << (*i).path << "\"" );
        }
        const CReleasePlanner::SIssue& first = plan.conflicts.front();
        return Fail( CORE::CString( "The plan has " ) + CORE::ToString( (UInt32) plan.conflicts.size() ) + " conflicts (" +
                     CORE::ToString( protectedConflicts ) + " of protected components), the first is " +
                     CReleasePlanner::IssueKindToString( first.kind ) + " at \"" + first.path + "\"" );
    }

    // the stage is below .patch of the install, so every rename stays in the mount and on the volume
    CORE::CString stageVfsDir = TrimDir( stagingDir );
    if ( stageVfsDir.IsNULLOrEmpty() )
        stageVfsDir = GetDefaultStagingDir( m_installRoot, target.sequence );
    const CORE::CString patchPrefix = GetPatchDir( m_installRoot ) + '/';
    if ( !stageVfsDir.StartsWith( patchPrefix ) || stageVfsDir.Length() <= patchPrefix.Length() )
        return Fail( "The stage \"" + stageVfsDir + "\" is not below " + GetPatchDir( m_installRoot ) );
    const CORE::CString stageRelative = CReleaseDocumentRules::ReservedTopLevelSegment + '/' + stageVfsDir.CutChars( patchPrefix.Length(), true );
    CORE::CString checkedStageDir;
    if ( !JoinEnginePath( stageRelative, checkedStageDir ) )
        return false;
    if ( !vfs.DirExists( checkedStageDir ) )
        return Fail( "The stage \"" + checkedStageDir + "\" is not there" );

    m_journal.applyId = CORE::ToString( target.sequence ) + '-' +
                        CORE::ToString( CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() ) + '-' +
                        CORE::ToString( ++g_applyCounter );
    m_journal.product = target.product;
    m_journal.channel = target.channel;
    m_journal.targetSequence = target.sequence;
    m_journal.previousSequence = installed.sequence;
    m_journal.mode = mode;
    m_journal.createdUtc = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    m_journal.stageDir = stageRelative;
    if ( CApplyJournal::MODE_IN_PLACE == mode )
        m_journal.backupDir = CReleaseDocumentRules::ReservedTopLevelSegment + '/' + BackupDirName + '/' + CORE::ToString( target.sequence );

    // every path of the plan, before any is used
    CReleaseDocumentRules::TPathSet destinations;
    CReleaseDocumentRules::TPathSet sources;
    for ( CReleasePlanner::TOperationVector::const_iterator i = plan.operations.begin(); i != plan.operations.end(); ++i )
    {
        const CReleasePlanner::SOperation& operation = (*i);
        CORE::CString checked;
        if ( !JoinInstallPath( operation.path, checked ) )
            return false;
        if ( !destinations.insert( operation.path ).second )
            return Fail( "The plan has the path \"" + operation.path + "\" twice" );
        if ( CReleasePlanner::OPERATION_MOVE == operation.type )
        {
            if ( !JoinInstallPath( operation.sourcePath, checked ) )
                return false;
            if ( !sources.insert( operation.sourcePath ).second )
                return Fail( "The plan moves the file \"" + operation.sourcePath + "\" twice" );
        }
    }

    // the stage holds every file the plan needs, with its size; staged files are given their executable bit
    typedef GUCEF::vector< std::pair< CORE::CString, bool > > TStagedFileVector;
    TStagedFileVector stagedFiles;
    for ( CReleasePlanner::TOperationVector::const_iterator i = plan.operations.begin(); i != plan.operations.end(); ++i )
    {
        const CReleasePlanner::SOperation& operation = (*i);
        const bool staged = CApplyJournal::MODE_SIDE_BY_SIDE == mode
                                ? CReleasePlanner::OPERATION_DELETE != operation.type
                                : ( CReleasePlanner::OPERATION_FETCH == operation.type || CReleasePlanner::OPERATION_LOCAL_COPY == operation.type );
        if ( !staged )
            continue;
        CORE::CString stagedPath;
        if ( !JoinEnginePath( stageRelative + '/' + operation.path, stagedPath ) )
            return false;
        UInt64 size = 0;
        bool hasSize = false;
        if ( !GetFileSize( stagedPath, size, hasSize ) )
            return Fail( "The stage has no file \"" + operation.path + "\"" );
        if ( !hasSize || size != operation.entry.size )
            return Fail( "The staged file \"" + operation.path + "\" has " + CORE::ToString( size ) + " bytes instead of " +
                         CORE::ToString( operation.entry.size ) );
        stagedFiles.push_back( std::pair< CORE::CString, bool >( stagedPath, operation.entry.executable ) );
    }

    // the actions
    if ( CApplyJournal::MODE_IN_PLACE == mode )
    {
        for ( CReleasePlanner::TOperationVector::const_iterator i = plan.operations.begin(); i != plan.operations.end(); ++i )
        {
            const CReleasePlanner::SOperation& operation = (*i);
            CApplyJournal::SOperation action;
            action.planOperation = operation.type;
            action.path = operation.path;
            action.size = operation.entry.size;
            action.executable = operation.entry.executable;
            CORE::CString vfsPath;
            JoinInstallPath( operation.path, vfsPath );
            action.hadFile = vfs.FileExists( vfsPath );

            switch ( operation.type )
            {
                case CReleasePlanner::OPERATION_KEEP:
                {
                    continue;
                }
                case CReleasePlanner::OPERATION_MOVE:
                {
                    CORE::CString vfsSource;
                    JoinInstallPath( operation.sourcePath, vfsSource );
                    if ( !vfs.FileExists( vfsSource ) )
                        return Fail( "The file \"" + operation.sourcePath + "\" the plan moves is not there" );
                    if ( action.hadFile || vfs.DirExists( vfsPath ) )
                        return Fail( "The destination \"" + operation.path + "\" of a move is taken" );
                    action.action = CApplyJournal::ACTION_MOVE;
                    action.sourcePath = operation.sourcePath;
                    action.hasPreviousExecutable = GetExecutable( vfsSource, action.previousExecutable );
                    NoteDirectoriesOf( operation.sourcePath );
                    break;
                }
                case CReleasePlanner::OPERATION_DELETE:
                {
                    action.action = CApplyJournal::ACTION_DELETE;
                    action.backupPath = m_journal.backupDir + '/' + operation.path;
                    break;
                }
                case CReleasePlanner::OPERATION_FETCH:
                case CReleasePlanner::OPERATION_LOCAL_COPY:
                {
                    action.action = CApplyJournal::ACTION_PLACE;
                    action.stagePath = stageRelative + '/' + operation.path;
                    action.backupPath = m_journal.backupDir + '/' + operation.path;
                    break;
                }
                case CReleasePlanner::OPERATION_SET_ATTRIBUTES:
                {
                    if ( !action.hadFile )
                        return Fail( "The file \"" + operation.path + "\" whose attributes the plan sets is not there" );
                    action.action = CApplyJournal::ACTION_SET_ATTRIBUTES;
                    action.hasPreviousExecutable = GetExecutable( vfsPath, action.previousExecutable );
                    break;
                }
                default:
                {
                    return Fail( "The plan has an operation of an unknown type at \"" + operation.path + "\"" );
                }
            }
            NoteDirectoriesOf( operation.path );
            m_journal.operations.push_back( action );
        }
    }
    else
    {
        const CORE::CString currentDir = GetCurrentDir( m_installRoot );
        if ( vfs.FileExists( currentDir ) )
            return Fail( "The install has a file where the directory \"" + CurrentDirName + "\" belongs" );
        if ( vfs.DirExists( currentDir ) )
        {
            CApplyJournal::SOperation retire;
            retire.action = CApplyJournal::ACTION_RETIRE_CURRENT;
            retire.hadFile = true;
            if ( CExternalInstall::IsLink( currentDir ) )
            {
                // a link of others (a package) stays a link: it is removed, and what it leads to is not touched. Its
                // target text is in the journal, so that a rollback makes the same link again
                if ( !CExternalInstall::ReadLinkTarget( currentDir, retire.linkTarget ) )
                    return Fail( "The target of the link \"" + CurrentDirName + "\" cannot be read" );
                retire.path = CurrentDirName;
            }
            else
            {
                // an install the engine did not make has no sequence: it is kept under a name of its own, never over another
                const CORE::CString retired = 0 == installed.sequence ? VersionsDirName + '/' + MakeExternalKeptName( installed ) :
                                                                           VersionsDirName + '/' + CORE::ToString( installed.sequence );
                if ( vfs.DirExists( Join( m_installRoot, retired ) ) || vfs.FileExists( Join( m_installRoot, retired ) ) )
                    return Fail( "The release that is installed is kept already as \"" + retired + "\": prune it first" );
                retire.path = retired;
                NoteDirectoriesOf( retired );
            }
            m_journal.operations.push_back( retire );
        }
        CApplyJournal::SOperation activate;
        activate.action = CApplyJournal::ACTION_ACTIVATE_STAGE;
        activate.path = CurrentDirName;
        activate.stagePath = stageRelative;
        m_journal.operations.push_back( activate );
    }

    // nothing changed so far; from here on the engine works below .patch only, until the journal is there
    bool attributesChanged = false;
    for ( TStagedFileVector::const_iterator i = stagedFiles.begin(); i != stagedFiles.end(); ++i )
    {
        bool current = false;
        if ( GetExecutable( (*i).first, current ) && current != (*i).second )
        {
            CORE::CResourceMetaData metaData;
            metaData.hasIsExecutable = true;
            metaData.isExecutable = (*i).second;
            if ( !vfs.SetFileMetaData( (*i).first, metaData ) )
                return Fail( "Failed to set the executable bit of the staged file \"" + (*i).first + "\"" );
            attributesChanged = true;
        }
    }
    if ( attributesChanged && !Mutated() )
        return false;

    // what an earlier apply of this sequence left: its progress, its backups (no journal means it is over)
    if ( vfs.FileExists( GetProgressPath( m_installRoot ) ) )
    {
        if ( !vfs.DeleteFile( GetProgressPath( m_installRoot ), true ) )
            return Fail( "Failed to remove a progress document that has no journal" );
        if ( !Mutated() )
            return false;
    }
    if ( !m_journal.backupDir.IsNULLOrEmpty() )
    {
        CORE::CString backupDir;
        if ( !JoinEnginePath( m_journal.backupDir, backupDir ) || !DeleteEngineDir( backupDir ) )
            return false;
    }

    m_journal.phase = CApplyJournal::PHASE_STAGED;
    m_journal.revision = 1;
    m_journal.cursor = 0;
    m_journal.rollbackCursor = 0;
    if ( !m_journal.Store( vfs, GetJournalPath( m_installRoot ), m_codecName ) )
        return Fail( "Failed to store the journal" );
    m_hasJournal = true;
    if ( !Mutated() )
        return false;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Begun the apply of sequence " << m_journal.targetSequence << " of " <<
        m_journal.product << " over " << m_journal.previousSequence << " in \"" << m_installRoot << "\" " <<
        CApplyJournal::ModeToString( mode ) << " with " << (UInt32) m_journal.operations.size() << " actions" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::DoOperation( UInt32 index )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();
    const CApplyJournal::SOperation& action = m_journal.operations[ index ];
    switch ( action.action )
    {
        case CApplyJournal::ACTION_MOVE:
        {
            CORE::CString source;
            CORE::CString destination;
            if ( !JoinInstallPath( action.sourcePath, source ) || !JoinInstallPath( action.path, destination ) )
                return false;
            if ( !vfs.MoveFileAtomically( source, destination, false ) )
                return Fail( "Failed to move \"" + action.sourcePath + "\" to \"" + action.path + "\"" );
            if ( !Mutated() || !RemoveEmptyParents( action.sourcePath ) )
                return false;
            return SetExecutable( destination, action.executable );
        }
        case CApplyJournal::ACTION_DELETE:
        {
            CORE::CString path;
            CORE::CString backup;
            if ( !JoinInstallPath( action.path, path ) || !JoinEnginePath( action.backupPath, backup ) )
                return false;
            if ( !vfs.FileExists( path ) )
                return true;    // gone already
            if ( !vfs.MoveFileAtomically( path, backup, false ) )
                return Fail( "Failed to move \"" + action.path + "\" to the backup" );
            if ( !Mutated() )
                return false;
            return RemoveEmptyParents( action.path );
        }
        case CApplyJournal::ACTION_PLACE:
        {
            CORE::CString path;
            CORE::CString stage;
            CORE::CString backup;
            if ( !JoinInstallPath( action.path, path ) || !JoinEnginePath( action.stagePath, stage ) || !JoinEnginePath( action.backupPath, backup ) )
                return false;
            if ( vfs.FileExists( path ) )
            {
                if ( !vfs.MoveFileAtomically( path, backup, false ) )
                    return Fail( "Failed to move \"" + action.path + "\" to the backup" );
                if ( !Mutated() )
                    return false;
            }
            if ( !vfs.MoveFileAtomically( stage, path, false ) )
                return Fail( "Failed to move the staged file into \"" + action.path + "\"" );
            return Mutated();
        }
        case CApplyJournal::ACTION_SET_ATTRIBUTES:
        {
            CORE::CString path;
            if ( !JoinInstallPath( action.path, path ) )
                return false;
            return SetExecutable( path, action.executable );
        }
        case CApplyJournal::ACTION_RETIRE_CURRENT:
        {
            if ( !action.linkTarget.IsNULLOrEmpty() )
            {
                // a link of others: the link goes and only the link, what it points to stays where it is
                const CORE::CString currentDir = GetCurrentDir( m_installRoot );
                if ( !CExternalInstall::IsLink( currentDir ) )
                    return true;    // gone already
                if ( !vfs.DeleteLink( currentDir ) )
                    return Fail( "Failed to remove the link \"" + CurrentDirName + "\"" );
                return Mutated();
            }
            CORE::CString retired;
            if ( !JoinInstallPath( action.path, retired ) )
                return false;
            const CORE::CString versionsDir = Join( m_installRoot, VersionsDirName );
            if ( !vfs.DirExists( versionsDir ) )
            {
                if ( !vfs.CreateDir( versionsDir ) )
                    return Fail( "Failed to make the directory \"" + versionsDir + "\"" );
                if ( !Mutated() )
                    return false;
            }
            if ( !vfs.MoveDir( GetCurrentDir( m_installRoot ), retired ) )
                return Fail( "Failed to move \"" + CurrentDirName + "\" to \"" + action.path + "\"" );
            return Mutated();
        }
        case CApplyJournal::ACTION_ACTIVATE_STAGE:
        {
            CORE::CString stage;
            if ( !JoinEnginePath( action.stagePath, stage ) )
                return false;
            if ( !vfs.MoveDir( stage, GetCurrentDir( m_installRoot ) ) )
                return Fail( "Failed to move the stage to \"" + CurrentDirName + "\"" );
            return Mutated();
        }
        default:
        {
            return Fail( "The journal has an action of an unknown type" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::UndoOperation( UInt32 index )
{GUCEF_TRACE;

    // every reversal looks at what is there, so it is right whether the action was done, half done or not begun,
    // and doing it twice is doing it once
    VFS::CVFS& vfs = Vfs();
    const CApplyJournal::SOperation& action = m_journal.operations[ index ];
    switch ( action.action )
    {
        case CApplyJournal::ACTION_MOVE:
        {
            CORE::CString source;
            CORE::CString destination;
            if ( !JoinInstallPath( action.sourcePath, source ) || !JoinInstallPath( action.path, destination ) )
                return false;
            if ( vfs.FileExists( destination ) && !vfs.FileExists( source ) )
            {
                if ( !vfs.MoveFileAtomically( destination, source, false ) )
                    return Fail( "Failed to move \"" + action.path + "\" back to \"" + action.sourcePath + "\"" );
                if ( !Mutated() )
                    return false;
            }
            // also when a reversal before was cut short after the move: the directories it made go
            if ( !RemoveCreatedParents( action.path ) )
                return false;
            if ( action.hasPreviousExecutable && vfs.FileExists( source ) )
                return SetExecutable( source, action.previousExecutable );
            return true;
        }
        case CApplyJournal::ACTION_DELETE:
        {
            CORE::CString path;
            CORE::CString backup;
            if ( !JoinInstallPath( action.path, path ) || !JoinEnginePath( action.backupPath, backup ) )
                return false;
            if ( !vfs.FileExists( backup ) )
                return true;
            if ( !RemoveCreatedDirectory( action.path ) )
                return false;
            if ( vfs.FileExists( path ) )
                return Fail( "Cannot restore \"" + action.path + "\": a file took its place" );
            if ( !vfs.MoveFileAtomically( backup, path, false ) )
                return Fail( "Failed to restore \"" + action.path + "\" from the backup" );
            return Mutated();
        }
        case CApplyJournal::ACTION_PLACE:
        {
            CORE::CString path;
            CORE::CString stage;
            CORE::CString backup;
            if ( !JoinInstallPath( action.path, path ) || !JoinEnginePath( action.stagePath, stage ) || !JoinEnginePath( action.backupPath, backup ) )
                return false;
            if ( !vfs.FileExists( stage ) && vfs.FileExists( path ) )
            {
                // the new file is in place: it goes back to the stage
                if ( !vfs.MoveFileAtomically( path, stage, false ) )
                    return Fail( "Failed to move \"" + action.path + "\" back to the stage" );
                if ( !Mutated() )
                    return false;
            }
            // also when a reversal before was cut short after the move: the directories it made go
            if ( !RemoveCreatedParents( action.path ) )
                return false;
            if ( vfs.FileExists( backup ) )
            {
                if ( !RemoveCreatedDirectory( action.path ) )
                    return false;
                if ( vfs.FileExists( path ) )
                    return Fail( "Cannot restore \"" + action.path + "\": a file took its place" );
                if ( !vfs.MoveFileAtomically( backup, path, false ) )
                    return Fail( "Failed to restore \"" + action.path + "\" from the backup" );
                return Mutated();
            }
            return true;
        }
        case CApplyJournal::ACTION_SET_ATTRIBUTES:
        {
            CORE::CString path;
            if ( !JoinInstallPath( action.path, path ) )
                return false;
            if ( action.hasPreviousExecutable && vfs.FileExists( path ) )
                return SetExecutable( path, action.previousExecutable );
            return true;
        }
        case CApplyJournal::ACTION_RETIRE_CURRENT:
        {
            const CORE::CString currentDir = GetCurrentDir( m_installRoot );
            if ( !action.linkTarget.IsNULLOrEmpty() )
            {
                // the link of others is made again with the target text it had, unless it is there or something else is
                if ( CExternalInstall::IsLink( currentDir ) || vfs.DirExists( currentDir ) || vfs.FileExists( currentDir ) )
                    return true;
                if ( !CExternalInstall::MakeLink( currentDir, action.linkTarget, true ) )
                    return Fail( "Failed to make the link \"" + CurrentDirName + "\" to \"" + action.linkTarget + "\" again" );
                return Mutated();
            }
            CORE::CString retired;
            if ( !JoinInstallPath( action.path, retired ) )
                return false;
            if ( vfs.DirExists( retired ) && !vfs.DirExists( currentDir ) )
            {
                if ( !vfs.MoveDir( retired, currentDir ) )
                    return Fail( "Failed to move \"" + action.path + "\" back to \"" + CurrentDirName + "\"" );
                return Mutated();
            }
            return true;
        }
        case CApplyJournal::ACTION_ACTIVATE_STAGE:
        {
            CORE::CString stage;
            if ( !JoinEnginePath( action.stagePath, stage ) )
                return false;
            const CORE::CString currentDir = GetCurrentDir( m_installRoot );
            if ( !vfs.DirExists( stage ) && vfs.DirExists( currentDir ) )
            {
                if ( !vfs.MoveDir( currentDir, stage ) )
                    return Fail( "Failed to move \"" + CurrentDirName + "\" back to the stage" );
                return Mutated();
            }
            return true;
        }
        default:
        {
            return Fail( "The journal has an action of an unknown type" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Apply( void )
{GUCEF_TRACE;

    if ( m_crashed )
        return false;
    if ( !m_hasJournal )
        return Fail( "Apply() needs a journal: Begin() first" );
    if ( CApplyJournal::PHASE_STAGED != m_journal.phase )
        return Fail( CORE::CString( "Apply() needs a staged journal, the journal is " ) + CApplyJournal::PhaseToString( m_journal.phase ) );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Applying sequence " << m_journal.targetSequence << " of " <<
        m_journal.product << " in \"" << m_installRoot << "\"" );

    const UInt32 count = (UInt32) m_journal.operations.size();
    for ( UInt32 i=0; i<count; ++i )
    {
        // the journal names the action before it begins, so a crash in it is reversed from what is on disk
        m_journal.phase = CApplyJournal::PHASE_APPLYING;
        m_journal.cursor = i;
        if ( !WriteProgress() || !DoOperation( i ) )
        {
            if ( m_crashed )
                return false;
            const CORE::CString reason = m_lastError;
            Rollback();
            m_lastError = reason;
            return false;
        }
        m_journal.operations[ i ].done = true;
    }

    m_journal.phase = CApplyJournal::PHASE_APPLIED;
    m_journal.cursor = count;
    if ( !WriteProgress() )
    {
        if ( m_crashed )
            return false;
        const CORE::CString reason = m_lastError;
        Rollback();
        m_lastError = reason;
        return false;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Applied sequence " << m_journal.targetSequence << " of " <<
        m_journal.product << " in \"" << m_installRoot << "\", awaiting the health decision" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Commit( const CInstallState& newInstallState )
{GUCEF_TRACE;

    if ( m_crashed )
        return false;
    if ( !m_hasJournal )
        return Fail( "Commit() needs a journal" );
    if ( CApplyJournal::PHASE_COMMITTED == m_journal.phase )
        return CleanupAfterCommit();
    if ( CApplyJournal::PHASE_APPLIED != m_journal.phase )
        return Fail( CORE::CString( "Commit() needs an applied journal, the journal is " ) + CApplyJournal::PhaseToString( m_journal.phase ) );
    if ( newInstallState.product != m_journal.product || newInstallState.channel != m_journal.channel ||
         newInstallState.sequence != m_journal.targetSequence )
        return Fail( "The install state to commit is not of the product, channel and sequence of the journal" );

    CORE::CDynamicBuffer stateBytes;
    if ( !m_stateStore.ToBytes( newInstallState, stateBytes ) )
        return Fail( "The install state to commit cannot be stored" );

    // the digest goes into the journal first: a crash after the state is stored then reads as committed
    m_journal.commitStateSha256 = CVfsDocumentFile::Sha256Hex( stateBytes );
    if ( !WriteProgress() )
        return false;
    if ( !m_stateStore.SaveBytes( stateBytes ) )
        return Fail( "Failed to store the install state" );
    if ( !Mutated() )
        return false;

    m_journal.phase = CApplyJournal::PHASE_COMMITTED;
    if ( !WriteProgress() )
        return false;
    return CleanupAfterCommit();
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::Rollback( void )
{GUCEF_TRACE;

    if ( m_crashed )
        return false;
    if ( !m_hasJournal )
        return Fail( "Rollback() needs a journal" );

    switch ( m_journal.phase )
    {
        case CApplyJournal::PHASE_COMMITTED:
        {
            return Fail( "A committed apply is final: it is not rolled back" );
        }
        case CApplyJournal::PHASE_ROLLED_BACK:
        {
            return CleanupAfterRollback();
        }
        case CApplyJournal::PHASE_STAGED:
        case CApplyJournal::PHASE_APPLYING:
        case CApplyJournal::PHASE_APPLIED:
        {
            const UInt32 count = (UInt32) m_journal.operations.size();
            if ( CApplyJournal::PHASE_STAGED == m_journal.phase )
                m_journal.rollbackCursor = 0;
            else
            if ( CApplyJournal::PHASE_APPLIED == m_journal.phase )
                m_journal.rollbackCursor = count;
            else
                m_journal.rollbackCursor = m_journal.cursor + 1 < count ? m_journal.cursor + 1 : count;
            m_journal.phase = CApplyJournal::PHASE_ROLLING_BACK;
            if ( !WriteProgress() )
                return false;
            break;
        }
        case CApplyJournal::PHASE_ROLLING_BACK:
        default:
        {
            break;
        }
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Rolling back sequence " << m_journal.targetSequence << " of " <<
        m_journal.product << " in \"" << m_installRoot << "\" from action " << m_journal.rollbackCursor );

    while ( m_journal.rollbackCursor > 0 )
    {
        const UInt32 index = m_journal.rollbackCursor - 1;
        if ( !UndoOperation( index ) )
            return false;   // the journal stays as it is: a later Recover() goes on from here
        m_journal.operations[ index ].done = false;
        m_journal.rollbackCursor = index;
        if ( !WriteProgress() )
            return false;
    }
    if ( !RestoreDirectories() )
        return false;

    m_journal.phase = CApplyJournal::PHASE_ROLLED_BACK;
    if ( !WriteProgress() )
        return false;
    return CleanupAfterRollback();
}

/*-------------------------------------------------------------------------*/

CApplyTransaction::TRecoverResult
CApplyTransaction::Recover( const CORE::CString& installRoot )
{GUCEF_TRACE;

    if ( m_crashed )
        return RECOVER_FAILED;
    Reset( installRoot );
    if ( m_installRoot.IsNULLOrEmpty() )
    {
        Fail( "No install root is given" );
        return RECOVER_FAILED;
    }
    VFS::CVFS& vfs = Vfs();

    // a store that was cut short leaves its temporary file, never a part of the document
    const CORE::CString documents[] = { GetJournalPath( m_installRoot ), GetProgressPath( m_installRoot ) };
    for ( UInt32 i=0; i<sizeof( documents ) / sizeof( documents[ 0 ] ); ++i )
    {
        if ( CVfsDocumentFile::RemoveTempFiles( vfs, documents[ i ] ) > 0 && !Mutated() )
            return RECOVER_FAILED;
    }

    CVfsDocumentFile::TLoadResult loaded = m_journal.Load( vfs, GetJournalPath( m_installRoot ), GetProgressPath( m_installRoot ), m_codecName );
    if ( CVfsDocumentFile::LOAD_MISSING == loaded )
    {
        m_journal.Clear();
        if ( vfs.FileExists( GetProgressPath( m_installRoot ) ) )
        {
            if ( !vfs.DeleteFile( GetProgressPath( m_installRoot ), true ) || !Mutated() )
                return RECOVER_FAILED;
        }
        return RECOVER_NOTHING_TO_DO;
    }
    if ( CVfsDocumentFile::LOAD_OK != loaded )
    {
        m_journal.Clear();
        Fail( "The journal cannot be read: the install needs a repair" );
        return RECOVER_FAILED;
    }
    m_hasJournal = true;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: Found the journal of sequence " << m_journal.targetSequence << " of " <<
        m_journal.product << " in \"" << m_installRoot << "\", " << CApplyJournal::PhaseToString( m_journal.phase ) );

    switch ( m_journal.phase )
    {
        case CApplyJournal::PHASE_STAGED:
        {
            CORE::CString stageDir;
            if ( !JoinEnginePath( m_journal.stageDir, stageDir ) || !DeleteEngineDir( stageDir ) )
                return RECOVER_FAILED;
            if ( !m_journal.backupDir.IsNULLOrEmpty() )
            {
                CORE::CString backupDir;
                if ( !JoinEnginePath( m_journal.backupDir, backupDir ) || !DeleteEngineDir( backupDir ) )
                    return RECOVER_FAILED;
            }
            if ( !RemoveJournalFiles() )
                return RECOVER_FAILED;
            return RECOVER_DISCARDED_STAGE;
        }
        case CApplyJournal::PHASE_APPLYING:
        case CApplyJournal::PHASE_ROLLING_BACK:
        case CApplyJournal::PHASE_ROLLED_BACK:
        {
            return Rollback() ? RECOVER_ROLLED_BACK : RECOVER_FAILED;
        }
        case CApplyJournal::PHASE_APPLIED:
        {
            CORE::CString storedSha256;
            if ( !m_journal.commitStateSha256.IsNULLOrEmpty() && m_stateStore.GetStoredSha256( storedSha256 ) &&
                 storedSha256 == m_journal.commitStateSha256 )
            {
                // the commit had stored the state: it is final
                m_journal.phase = CApplyJournal::PHASE_COMMITTED;
                if ( !WriteProgress() || !CleanupAfterCommit() )
                    return RECOVER_FAILED;
                return RECOVER_FINISHED_COMMIT;
            }
            return RECOVER_NEEDS_DECISION;
        }
        case CApplyJournal::PHASE_COMMITTED:
        {
            return CleanupAfterCommit() ? RECOVER_FINISHED_COMMIT : RECOVER_FAILED;
        }
        default:
        {
            Fail( "The journal has an unknown phase" );
            return RECOVER_FAILED;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::PruneBackups( UInt32 keepCount )
{GUCEF_TRACE;

    if ( !m_hasJournal || m_installRoot.IsNULLOrEmpty() )
        return Fail( "PruneBackups() needs the install and mode of a journal: of a Begin() or of a Recover() that found one" );
    return PruneBackups( m_installRoot, m_journal.mode, keepCount );
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::PruneBackups( const CORE::CString& installRoot, TApplyMode mode, UInt32 keepCount )
{GUCEF_TRACE;

    if ( m_crashed )
        return false;
    const CORE::CString root = TrimDir( installRoot );
    VFS::CVFS& vfs = Vfs();
    const CORE::CString keptDir = CApplyJournal::MODE_IN_PLACE == mode ? Join( GetPatchDir( root ), BackupDirName ) : Join( root, VersionsDirName );
    if ( !vfs.DirExists( keptDir ) )
        return true;

    // what an apply that is not over yet needs stays: its backups, the release it retired
    GUCEF::set< UInt64 > keep;
    CApplyJournal journal;
    CVfsDocumentFile::TLoadResult loaded = journal.Load( vfs, GetJournalPath( root ), GetProgressPath( root ), m_codecName );
    if ( CVfsDocumentFile::LOAD_CORRUPT == loaded )
    {
        m_lastError = "The journal of the install cannot be read: nothing is pruned";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransaction: " << m_lastError << " (install \"" << root << "\")" );
        return false;
    }
    if ( CVfsDocumentFile::LOAD_OK == loaded )
    {
        keep.insert( journal.targetSequence );
        keep.insert( journal.previousSequence );
    }

    VFS::CVFS::TStringVector entries;
    vfs.GetDirList( entries, keptDir, false, false, CORE::CString::Empty );
    GUCEF::vector< UInt64 > sequences;
    GUCEF::vector< CORE::CString > externals;
    for ( VFS::CVFS::TStringVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
    {
        UInt64 sequence = 0;
        const CORE::CString entryName = TrimDir( (*i) );
        if ( CReleaseDocumentRules::ParseDecimalUInt64( entryName, sequence ) )
            sequences.push_back( sequence );
        else
        if ( CApplyJournal::MODE_SIDE_BY_SIDE == mode && IsExternalKeptName( entryName ) )
            externals.push_back( entryName );   // an install of others the engine retired: kept like a release
        // anything else there is not of the engine and stays
    }
    std::sort( sequences.begin(), sequences.end() );
    std::sort( externals.begin(), externals.end() );

    const CORE::CString savedRoot = m_installRoot;
    m_installRoot = root;
    bool success = true;
    UInt32 kept = 0;
    for ( GUCEF::vector< UInt64 >::const_reverse_iterator i = sequences.rbegin(); i != sequences.rend(); ++i )
    {
        if ( kept < keepCount || keep.find( (*i) ) != keep.end() )
        {
            ++kept;
            continue;
        }
        if ( !DeleteEngineDir( Join( keptDir, CORE::ToString( (*i) ) ) ) )
        {
            success = false;
            if ( m_crashed )
                break;
        }
    }
    // the newest keepCount of the retired installs of others stay, and the one an apply that is not over yet retired
    CORE::CString retiredByJournal;
    if ( CVfsDocumentFile::LOAD_OK == loaded )
    {
        for ( size_t a=0; a<journal.operations.size(); ++a )
        {
            if ( CApplyJournal::ACTION_RETIRE_CURRENT == journal.operations[ a ].action )
                retiredByJournal = journal.operations[ a ].path;
        }
    }
    kept = 0;
    for ( GUCEF::vector< CORE::CString >::const_reverse_iterator e = externals.rbegin(); e != externals.rend(); ++e )
    {
        if ( kept < keepCount || retiredByJournal == VersionsDirName + '/' + (*e) )
        {
            ++kept;
            continue;
        }
        if ( !DeleteEngineDir( Join( keptDir, (*e) ) ) )
        {
            success = false;
            if ( m_crashed )
                break;
        }
    }
    m_installRoot = savedRoot;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::HasJournal( void ) const
{GUCEF_TRACE;

    return m_hasJournal;
}

/*-------------------------------------------------------------------------*/

const CApplyJournal&
CApplyTransaction::GetJournal( void ) const
{GUCEF_TRACE;

    return m_journal;
}

/*-------------------------------------------------------------------------*/

CApplyTransaction::TPhase
CApplyTransaction::GetPhase( void ) const
{GUCEF_TRACE;

    return m_journal.phase;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CApplyTransaction::GetInstallRoot( void ) const
{GUCEF_TRACE;

    return m_installRoot;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CApplyTransaction::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

void
CApplyTransaction::SetTestCrashAfterSteps( UInt32 stepCount )
{GUCEF_TRACE;

    m_crashAfterSteps = stepCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CApplyTransaction::GetStepCount( void ) const
{GUCEF_TRACE;

    return m_stepCount;
}

/*-------------------------------------------------------------------------*/

bool
CApplyTransaction::HasCrashed( void ) const
{GUCEF_TRACE;

    return m_crashed;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetPatchDir( const CORE::CString& installRoot )
{GUCEF_TRACE;

    return Join( TrimDir( installRoot ), CReleaseDocumentRules::ReservedTopLevelSegment );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetJournalPath( const CORE::CString& installRoot )
{GUCEF_TRACE;

    return Join( GetPatchDir( installRoot ), JournalFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetProgressPath( const CORE::CString& installRoot )
{GUCEF_TRACE;

    return Join( GetPatchDir( installRoot ), ProgressFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetDefaultStagingDir( const CORE::CString& installRoot, UInt64 sequence )
{GUCEF_TRACE;

    return Join( Join( GetPatchDir( installRoot ), StageDirName ), CORE::ToString( sequence ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetBackupDir( const CORE::CString& installRoot, UInt64 sequence )
{GUCEF_TRACE;

    return Join( Join( GetPatchDir( installRoot ), BackupDirName ), CORE::ToString( sequence ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetCurrentDir( const CORE::CString& installRoot )
{GUCEF_TRACE;

    return Join( TrimDir( installRoot ), CurrentDirName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetVersionDir( const CORE::CString& installRoot, UInt64 sequence )
{GUCEF_TRACE;

    return Join( Join( TrimDir( installRoot ), VersionsDirName ), CORE::ToString( sequence ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CApplyTransaction::GetContentRoot( const CORE::CString& installRoot, TApplyMode mode )
{GUCEF_TRACE;

    return CApplyJournal::MODE_SIDE_BY_SIDE == mode ? GetCurrentDir( installRoot ) : TrimDir( installRoot );
}

/*-------------------------------------------------------------------------*/

const char*
CApplyTransaction::RecoverResultToString( TRecoverResult result )
{GUCEF_TRACE;

    switch ( result )
    {
        case RECOVER_NOTHING_TO_DO:     return "nothingToDo";
        case RECOVER_DISCARDED_STAGE:   return "discardedStage";
        case RECOVER_ROLLED_BACK:       return "rolledBack";
        case RECOVER_NEEDS_DECISION:    return "needsDecision";
        case RECOVER_FINISHED_COMMIT:   return "finishedCommit";
        case RECOVER_FAILED:            return "failed";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
