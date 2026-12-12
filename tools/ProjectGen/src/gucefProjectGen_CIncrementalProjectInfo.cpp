/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefProjectGen_CIncrementalProjectInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The path with '/' as separator and without a trailing separator */
CORE::CString
NormalizePath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( result.Length() > 1 && result[ result.Length()-1 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
IsPathAtOrBelow( const CORE::CString& path, const CORE::CString& dir )
{GUCEF_TRACE;

    if ( path == dir )
        return true;
    return path.Length() > dir.Length() && 0 == path.HasSubstr( dir + "/", true );
}

/*-------------------------------------------------------------------------*/

/** What a module dir is of the file name: files that change what is found in the module dirs */
bool
IsModuleDefinitionFileName( const CORE::CString& lcName )
{GUCEF_TRACE;

    return lcName == "moduleinfo.xml" || lcName == "cmakelistssuffix.txt";
}

/*-------------------------------------------------------------------------*/

/** The most changes kept while a gathering runs; beyond it all module dirs are verified instead */
const size_t MaxRecordedNotes = 100000;

/*-------------------------------------------------------------------------*/

bool
IsProcessingInstructionFileName( const CORE::CString& lcName )
{GUCEF_TRACE;

    return 0 == lcName.HasSubstr( "projectgen", true ) || lcName == "cmakegenexcludelist.txt";
}

/*-------------------------------------------------------------------------*/

/** A copy of the module information that shares nothing with the original, so that processing the copy leaves the original as it was */
CModuleInfoEntryPtr
CloneEntry( const CModuleInfoEntryPtr& entry )
{GUCEF_TRACE;

    CModuleInfoEntryPtr clone = CModuleInfoEntry::CreateSharedObj();
    clone->SetAbsolutePathToModuleRootDir( entry->GetAbsolutePathToModuleRootDir() );
    clone->SetProjectRelativePathToModuleRootDir( entry->GetProjectRelativePathToModuleRootDir() );
    clone->SetIsBroken( entry->IsBroken() );
    clone->SetProvidedByPackage( entry->IsProvidedByPackage() );
    clone->SetOwningProject( entry->GetOwningProject() );
    clone->SetDefinitionFileLastModifiedDt( entry->GetDefinitionFileLastModifiedDt() );

    const TModuleInfoPtrMap& perPlatform = entry->GetModulesPerPlatform();
    TModuleInfoPtrMap::const_iterator i = perPlatform.begin();
    while ( i != perPlatform.end() )
    {
        if ( !(*i).second.IsNULL() )
            clone->SetModuleInfo( CModuleInfo::CreateSharedObjWithParam( *(*i).second ), (*i).first );
        ++i;
    }
    return clone;
}

/*-------------------------------------------------------------------------*/

/** Maps a path below one of the root dirs to the same place below the matching alternate root dir */
CORE::CString
RebasePath( const CORE::CString& path, const TStringVector& roots, const TStringVector& alternateRoots )
{GUCEF_TRACE;

    CORE::CString normalized = NormalizePath( path );
    for ( size_t i=0; i<roots.size() && i<alternateRoots.size(); ++i )
    {
        CORE::CString root = NormalizePath( roots[ i ] );
        if ( IsPathAtOrBelow( normalized, root ) )
            return NormalizePath( alternateRoots[ i ] ) + normalized.CutChars( root.Length(), true );
    }
    return path;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIncrementalRefreshReport::CIncrementalRefreshReport( void )
    : fullGather( false )
    , rediscovered( false )
    , projectInfoRebuilt( false )
    , addedModuleDirs()
    , removedModuleDirs()
    , regatheredModuleDirs()
    , modulesChecked( 0 )
    , revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIncrementalRefreshReport::Clear( void )
{GUCEF_TRACE;

    fullGather = false;
    rediscovered = false;
    projectInfoRebuilt = false;
    addedModuleDirs.clear();
    removedModuleDirs.clear();
    regatheredModuleDirs.clear();
    modulesChecked = 0;
    revision = 0;
}

/*-------------------------------------------------------------------------*/

CIncrementalProjectInfo::CIncrementalProjectInfo( void )
    : m_pendingLock()
    , m_stateLock()
    , m_snapshotLock()
    , m_refreshLock()
    , m_config()
    , m_params()
    , m_rootDirs()
    , m_resolvedRootDirs()
    , m_dirtyModuleDirs()
    , m_rediscover( false )
    , m_instructionsChanged( false )
    , m_everythingChanged( false )
    , m_verifyAll( false )
    , m_markRoots()
    , m_markExcludedDirs()
    , m_markModuleDirs()
    , m_recordNotes( false )
    , m_recordedNotes()
    , m_recordedNotesOverflowed( false )
    , m_publishPending( false )
    , m_gatherInfo()
    , m_modules()
    , m_packageFeedDirs()
    , m_totalGatherCount( 0 )
    , m_projectInfo()
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIncrementalProjectInfo::~CIncrementalProjectInfo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::SetConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    m_config = config;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::SetParams( const CORE::CValueList& params )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    m_params = params;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::SetRootDirs( const TStringVector& rootDirs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    m_rootDirs = rootDirs;
    m_resolvedRootDirs.clear();
    for ( size_t i=0; i<rootDirs.size(); ++i )
        m_resolvedRootDirs.push_back( NormalizePath( CORE::RelativePath( rootDirs[ i ], true ) ) );
    UpdateMarkData();
}

/*-------------------------------------------------------------------------*/

CProjectInfoPtr
CIncrementalProjectInfo::NewGatherProjectInfo( void ) const
{GUCEF_TRACE;

    CProjectInfoPtr info = CProjectInfo::CreateSharedObj();
    info->ApplyConfig( m_config );
    info->SetSetttings( m_params );
    info->SetRootDirs( m_resolvedRootDirs );
    return info;
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::OnModuleDirsRead( const CORE::CStringSet& moduleDirs )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::GatherAndStore( const CORE::CStringSet& dirs                ,
                                         const CORE::CString& threadPoolToUse        ,
                                         CIncrementalRefreshReport& report           ,
                                         TModuleStateMap& modules                    )
{GUCEF_TRACE;

    CDirCrawlingProjectInfoGatherer gatherer;

    // The fingerprint is made before reading: a change during the reading shows up as a difference next time
    GUCEF::map< CORE::CString, CORE::CString > fingerprints;
    CORE::CStringSet::const_iterator d = dirs.begin();
    while ( d != dirs.end() )
    {
        CORE::CString fingerprint;
        gatherer.ComputeModuleFingerprint( *m_gatherInfo.GetPointerAlways(), (*d), fingerprint );
        fingerprints[ (*d) ] = fingerprint;
        ++d;
    }

    CDirCrawlingProjectInfoGatherer::TModuleDirEntriesMap entriesPerDir;
    if ( !gatherer.GatherModuleDirs( m_gatherInfo, dirs, entriesPerDir, threadPoolToUse ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CIncrementalProjectInfo: Reading " + CORE::ToString( (UInt32) dirs.size() ) + " module dir(s) failed" );
        return false;
    }
    if ( !OnModuleDirsRead( dirs ) )
        return false;

    d = dirs.begin();
    while ( d != dirs.end() )
    {
        CModuleState& state = modules[ (*d) ];
        state.fingerprint = fingerprints[ (*d) ];
        state.entries = entriesPerDir[ (*d) ];
        ++state.gatherCount;
        ++m_totalGatherCount;
        report.regatheredModuleDirs.insert( (*d) );
        ++d;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::FullGather( const CORE::CString& threadPoolToUse ,
                                     CIncrementalRefreshReport& report    )
{GUCEF_TRACE;

    CDirCrawlingProjectInfoGatherer gatherer;

    // Everything is gathered next to what is stored, which stays as it is when the gathering fails
    CProjectInfoPtr previousGatherInfo = m_gatherInfo;
    const UInt64 previousTotalGatherCount = m_totalGatherCount;
    m_gatherInfo = NewGatherProjectInfo();
    CORE::CStringSet moduleDirs;
    CORE::CStringSet packageFeedDirs;
    TModuleStateMap modules;
    if ( !gatherer.LocateModuleDirs( m_gatherInfo, m_resolvedRootDirs, moduleDirs, packageFeedDirs, true ) ||
         !GatherAndStore( moduleDirs, threadPoolToUse, report, modules ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CIncrementalProjectInfo: Gathering everything failed, the stored module information stays as it was" );
        m_gatherInfo = previousGatherInfo;
        m_totalGatherCount = previousTotalGatherCount;
        report.regatheredModuleDirs.clear();
        return false;
    }

    CORE::CStringSet previousDirs;
    for ( TModuleStateMap::const_iterator i = m_modules.begin(); i != m_modules.end(); ++i )
        previousDirs.insert( (*i).first );

    m_modules.swap( modules );
    m_packageFeedDirs = packageFeedDirs;
    report.fullGather = true;
    report.rediscovered = true;
    for ( CORE::CStringSet::const_iterator d = moduleDirs.begin(); d != moduleDirs.end(); ++d )
        if ( previousDirs.find( (*d) ) == previousDirs.end() )
            report.addedModuleDirs.insert( (*d) );
    for ( CORE::CStringSet::const_iterator d = previousDirs.begin(); d != previousDirs.end(); ++d )
        if ( moduleDirs.find( (*d) ) == moduleDirs.end() )
            report.removedModuleDirs.insert( (*d) );
    return true;
}

/*-------------------------------------------------------------------------*/

CProjectInfoPtr
CIncrementalProjectInfo::BuildProjectInfo( const TStringVector* alternateRootDirs ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );

    CProjectInfoPtr info = CProjectInfo::CreateSharedObj();
    info->ApplyConfig( m_config );
    info->SetSetttings( m_params );
    info->SetRootDirs( NULL != alternateRootDirs ? *alternateRootDirs : m_resolvedRootDirs );
    if ( !m_gatherInfo.IsNULL() )
    {
        info->dirProcessingInstructions = m_gatherInfo->dirProcessingInstructions;
        info->globalDirExcludeList = m_gatherInfo->globalDirExcludeList;
    }

    {
        MT::CObjectScopeLock infoLock( info.GetPointerAlways() );
        for ( TModuleStateMap::const_iterator m = m_modules.begin(); m != m_modules.end(); ++m )
        {
            TStringToModuleInfoEntryPtrMap clones;
            for ( TStringToModuleInfoEntryPtrMap::const_iterator e = (*m).second.entries.begin(); e != (*m).second.entries.end(); ++e )
            {
                CModuleInfoEntryPtr clone = CloneEntry( (*e).second );
                if ( NULL != alternateRootDirs )
                    clone->SetAbsolutePathToModuleRootDir( RebasePath( clone->GetAbsolutePathToModuleRootDir(), m_resolvedRootDirs, *alternateRootDirs ) );
                clones[ (*e).first ] = clone;
            }
            MergeModuleInfoEntries( clones, info->modules );
        }
    }

    CDirCrawlingProjectInfoGatherer gatherer;
    if ( !gatherer.LoadDependencyProjects( info, m_params ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CIncrementalProjectInfo: Loading the dependency projects failed" );
    }
    gatherer.AddPackagedModules( info, m_packageFeedDirs, m_params );

    if ( !info->BulkPostProcessAllModuleInfo() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CIncrementalProjectInfo: Post processing of the module information reported errors" );
    }
    return info;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::PublishProjectInfo( CIncrementalRefreshReport& report )
{GUCEF_TRACE;

    CProjectInfoPtr info = BuildProjectInfo();

    MT::CScopeMutex lock( m_snapshotLock );
    m_projectInfo = info;
    ++m_revision;
    report.projectInfoRebuilt = true;
    report.revision = m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::Initialize( const CORE::CString& threadPoolToUse )
{GUCEF_TRACE;

    MT::CScopeMutex refreshLock( m_refreshLock );
    CIncrementalRefreshReport report;
    bool gathered = false;
    {
        MT::CScopeMutex stateLock( m_stateLock );

        // Everything is read: what was pending is covered by that, what is noted from now on is kept
        CPendingChanges taken;
        {
            MT::CScopeMutex pendingLock( m_pendingLock );
            TakePendingAndStartRecordingLocked( taken );
        }
        const UInt64 previousTotalGatherCount = m_totalGatherCount;
        m_totalGatherCount = 0;
        gathered = FullGather( threadPoolToUse, report );
        if ( !gathered )
            m_totalGatherCount = previousTotalGatherCount;
        UpdateMarkData();
        StopRecording( GUCEF_NULL, report.regatheredModuleDirs );
    }
    if ( !gathered )
        return false;

    m_publishPending = false;
    PublishProjectInfo( report );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::TakePendingAndStartRecordingLocked( CPendingChanges& taken )
{GUCEF_TRACE;

    taken.dirtyModuleDirs.swap( m_dirtyModuleDirs );
    m_dirtyModuleDirs.clear();
    taken.rediscover = m_rediscover;
    taken.instructionsChanged = m_instructionsChanged;
    taken.everythingChanged = m_everythingChanged;
    taken.verifyAll = m_verifyAll;
    m_rediscover = false;
    m_instructionsChanged = false;
    m_everythingChanged = false;
    m_verifyAll = false;

    m_recordNotes = true;
    m_recordedNotes.clear();
    m_recordedNotesOverflowed = false;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::StopRecording( const CPendingChanges* takenToRestore ,
                                        const CORE::CStringSet& readModuleDirs  )
{GUCEF_TRACE;

    MT::CScopeMutex pendingLock( m_pendingLock );

    m_recordNotes = false;
    TNoteVector notes;
    notes.swap( m_recordedNotes );

    // A change noted during the gathering may be in a module dir the gathering found, which the note could not be
    // given to then; noted again it is.
    // The fingerprint of a module dir is made before it is read and only describes which files are present. A file
    // that goes after the fingerprint and comes back after the reading leaves the fingerprint as it was, while what
    // was read lacks the file: a module dir that was read with a change noted meanwhile is therefore read again
    for ( TNoteVector::const_iterator n = notes.begin(); n != notes.end(); ++n )
    {
        const CORE::CString ownerDir = NotePathLocked( (*n).path, (*n).isDir );
        if ( !ownerDir.IsNULLOrEmpty() && readModuleDirs.find( ownerDir ) != readModuleDirs.end() )
        {
            TModuleStateMap::iterator m = m_modules.find( ownerDir );
            if ( m != m_modules.end() )
                (*m).second.fingerprint.Clear();
        }
    }
    if ( m_recordedNotesOverflowed )
        m_verifyAll = true;
    m_recordedNotesOverflowed = false;

    if ( GUCEF_NULL != takenToRestore )
    {
        m_dirtyModuleDirs.insert( takenToRestore->dirtyModuleDirs.begin(), takenToRestore->dirtyModuleDirs.end() );
        m_rediscover = m_rediscover || takenToRestore->rediscover;
        m_instructionsChanged = m_instructionsChanged || takenToRestore->instructionsChanged;
        m_everythingChanged = m_everythingChanged || takenToRestore->everythingChanged;
        m_verifyAll = m_verifyAll || takenToRestore->verifyAll;
    }
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::UpdateMarkData( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_pendingLock );
    m_markRoots = m_resolvedRootDirs;
    m_markExcludedDirs.clear();
    if ( !m_gatherInfo.IsNULL() )
        m_markExcludedDirs = m_gatherInfo->globalDirExcludeList;
    m_markModuleDirs.clear();
    for ( TModuleStateMap::const_iterator i = m_modules.begin(); i != m_modules.end(); ++i )
        m_markModuleDirs.insert( (*i).first );
}

/*-------------------------------------------------------------------------*/

UInt32
CIncrementalProjectInfo::GetModuleDirCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_pendingLock );
    return (UInt32) m_markModuleDirs.size();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIncrementalProjectInfo::FindModuleDirForPath( const CORE::CString& path ) const
{GUCEF_TRACE;

    CORE::CString normalized = NormalizePath( path );
    CORE::CString best;

    MT::CScopeMutex lock( m_pendingLock );
    for ( CORE::CStringSet::const_iterator i = m_markModuleDirs.begin(); i != m_markModuleDirs.end(); ++i )
    {
        const CORE::CString& dir = (*i);
        if ( dir.Length() > best.Length() && IsPathAtOrBelow( normalized, NormalizePath( dir ) ) )
            best = dir;
    }
    return best;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::MarkPathChanged( const CORE::CString& path, bool isDir )
{GUCEF_TRACE;

    CORE::CString normalized = NormalizePath( CORE::IsAbsolutePath( path ) ? path : CORE::RelativePath( path, true ) );

    MT::CScopeMutex pendingLock( m_pendingLock );

    bool belowRoot = false;
    for ( size_t i=0; i<m_markRoots.size(); ++i )
        if ( IsPathAtOrBelow( normalized, m_markRoots[ i ] ) )
            belowRoot = true;
    if ( !belowRoot )
        return;

    // Dirs that are ignored globally are never read from
    if ( !m_markExcludedDirs.empty() )
    {
        CORE::CString::StringVector parts = normalized.ParseElements( '/', false );
        for ( size_t p=0; p<parts.size(); ++p )
            for ( size_t x=0; x<m_markExcludedDirs.size(); ++x )
                if ( !m_markExcludedDirs[ x ].IsNULLOrEmpty() && parts[ p ] == m_markExcludedDirs[ x ] && ( isDir || p+1 < parts.size() ) )
                    return;
    }

    if ( m_recordNotes )
    {
        if ( m_recordedNotes.size() < MaxRecordedNotes )
            m_recordedNotes.push_back( CNote( normalized, isDir ) );
        else
            m_recordedNotesOverflowed = true;
    }
    NotePathLocked( normalized, isDir );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIncrementalProjectInfo::NotePathLocked( const CORE::CString& normalized, bool isDir )
{GUCEF_TRACE;

    const CORE::CString lcName = CORE::ExtractFilename( normalized ).Lowercase();
    CORE::CString ownerDir;
    for ( CORE::CStringSet::const_iterator i = m_markModuleDirs.begin(); i != m_markModuleDirs.end(); ++i )
        if ( (*i).Length() > ownerDir.Length() && IsPathAtOrBelow( normalized, NormalizePath( (*i) ) ) )
            ownerDir = (*i);

    if ( !isDir && IsProcessingInstructionFileName( lcName ) )
    {
        m_instructionsChanged = true;
        return ownerDir;
    }
    if ( !isDir && IsModuleDefinitionFileName( lcName ) )
    {
        m_rediscover = true;
        if ( !ownerDir.IsNULLOrEmpty() )
            m_dirtyModuleDirs.insert( ownerDir );
        return ownerDir;
    }
    if ( isDir )
    {
        // A dir that appears may hold modules, one that goes may have held them
        m_rediscover = true;
    }
    if ( !ownerDir.IsNULLOrEmpty() )
        m_dirtyModuleDirs.insert( ownerDir );
    return ownerDir;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::MarkVerifyAll( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_pendingLock );
    m_verifyAll = true;
}

/*-------------------------------------------------------------------------*/

void
CIncrementalProjectInfo::MarkEverythingChanged( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_pendingLock );
    m_everythingChanged = true;
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::HasPendingChanges( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_pendingLock );
    return m_rediscover || m_instructionsChanged || m_everythingChanged || m_verifyAll || !m_dirtyModuleDirs.empty();
}

/*-------------------------------------------------------------------------*/

bool
CIncrementalProjectInfo::Refresh( CIncrementalRefreshReport* report         ,
                                  const CORE::CString& threadPoolToUse      )
{GUCEF_TRACE;

    MT::CScopeMutex refreshLock( m_refreshLock );

    CIncrementalRefreshReport localReport;
    CIncrementalRefreshReport& result = NULL != report ? *report : localReport;
    result.Clear();

    {
        MT::CScopeMutex snapshotLock( m_snapshotLock );
        result.revision = m_revision;
    }

    // The changes taken here are given back when the refresh fails, the ones noted meanwhile are resolved again afterwards
    CPendingChanges taken;
    {
        MT::CScopeMutex pendingLock( m_pendingLock );
        if ( m_gatherInfo.IsNULL() )
            return false;   // Initialize() did not succeed (yet): what is pending stays so
        if ( m_dirtyModuleDirs.empty() && !m_rediscover && !m_instructionsChanged && !m_everythingChanged && !m_verifyAll && !m_publishPending )
            return true;
        TakePendingAndStartRecordingLocked( taken );
    }

    bool success = true;
    bool stateChanged = false;
    {
        MT::CScopeMutex stateLock( m_stateLock );

        if ( taken.instructionsChanged || taken.everythingChanged )
        {
            success = FullGather( threadPoolToUse, result );
            stateChanged = success;
        }
        else
        {
            CDirCrawlingProjectInfoGatherer gatherer;
            CORE::CStringSet toGather;

            if ( taken.rediscover || taken.verifyAll )
            {
                CORE::CStringSet moduleDirs;
                CORE::CStringSet packageFeedDirs;
                if ( gatherer.LocateModuleDirs( m_gatherInfo, m_resolvedRootDirs, moduleDirs, packageFeedDirs, false ) )
                {
                    result.rediscovered = true;
                    for ( CORE::CStringSet::const_iterator d = moduleDirs.begin(); d != moduleDirs.end(); ++d )
                    {
                        if ( m_modules.find( (*d) ) == m_modules.end() )
                        {
                            result.addedModuleDirs.insert( (*d) );
                            toGather.insert( (*d) );
                        }
                    }
                    TModuleStateMap::iterator m = m_modules.begin();
                    while ( m != m_modules.end() )
                    {
                        if ( moduleDirs.find( (*m).first ) == moduleDirs.end() )
                        {
                            result.removedModuleDirs.insert( (*m).first );
                            m_modules.erase( m++ );
                            stateChanged = true;
                        }
                        else
                            ++m;
                    }
                    if ( packageFeedDirs != m_packageFeedDirs )
                    {
                        m_packageFeedDirs = packageFeedDirs;
                        stateChanged = true;
                    }
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CIncrementalProjectInfo: Searching for the module dirs failed, the changes stay pending" );
                    success = false;
                }
            }

            if ( success )
            {
                // Of the module dirs that may have changed, only those of which the fingerprint differs are read again
                CORE::CStringSet toCheck = taken.dirtyModuleDirs;
                if ( taken.verifyAll )
                    for ( TModuleStateMap::const_iterator m = m_modules.begin(); m != m_modules.end(); ++m )
                        toCheck.insert( (*m).first );

                for ( CORE::CStringSet::const_iterator d = toCheck.begin(); d != toCheck.end(); ++d )
                {
                    TModuleStateMap::const_iterator m = m_modules.find( (*d) );
                    if ( m == m_modules.end() || toGather.find( (*d) ) != toGather.end() )
                        continue;

                    ++result.modulesChecked;
                    CORE::CString fingerprint;
                    if ( !gatherer.ComputeModuleFingerprint( *m_gatherInfo.GetPointerAlways(), (*d), fingerprint ) || fingerprint != (*m).second.fingerprint )
                        toGather.insert( (*d) );
                }

                if ( !toGather.empty() )
                {
                    success = GatherAndStore( toGather, threadPoolToUse, result, m_modules );
                    stateChanged = stateChanged || success;
                }
            }
        }
        UpdateMarkData();
        StopRecording( success ? GUCEF_NULL : &taken, result.regatheredModuleDirs );
    }

    // A change to the stored module information that was not made into project information yet, by a refresh that
    // failed half way, is published by the next refresh that succeeds
    if ( stateChanged )
        m_publishPending = true;
    if ( success && m_publishPending )
    {
        m_publishPending = false;
        PublishProjectInfo( result );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

CProjectInfoPtr
CIncrementalProjectInfo::GetProjectInfo( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_snapshotLock );
    return m_projectInfo;
}

/*-------------------------------------------------------------------------*/

UInt64
CIncrementalProjectInfo::GetRevision( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_snapshotLock );
    return m_revision;
}

/*-------------------------------------------------------------------------*/

TStringVector
CIncrementalProjectInfo::GetResolvedRootDirs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    return m_resolvedRootDirs;
}

/*-------------------------------------------------------------------------*/

CORE::CStringSet
CIncrementalProjectInfo::GetModuleDirs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    CORE::CStringSet dirs;
    for ( TModuleStateMap::const_iterator i = m_modules.begin(); i != m_modules.end(); ++i )
        dirs.insert( (*i).first );
    return dirs;
}

/*-------------------------------------------------------------------------*/

CORE::CStringSet
CIncrementalProjectInfo::GetPackageFeedDirs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    return m_packageFeedDirs;
}

/*-------------------------------------------------------------------------*/

UInt32
CIncrementalProjectInfo::GetGatherCount( const CORE::CString& moduleDir ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    TModuleStateMap::const_iterator i = m_modules.find( moduleDir );
    return i == m_modules.end() ? 0 : (*i).second.gatherCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CIncrementalProjectInfo::GetTotalGatherCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    return m_totalGatherCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
