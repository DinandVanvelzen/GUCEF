/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSREMOTEPATH_H
#include "gucefVFS_CVfsRemotePath.h"
#define GUCEF_VFS_CVFSREMOTEPATH_H
#endif /* GUCEF_VFS_CVFSREMOTEPATH_H ? */

#include <set>

#include "vfspluginGIT_CGitBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CGitBackend::VersionsDirectoryName = ".versions";

static const size_t MaxCachedNames = 16384;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitBackend::CGitBackend( const CGitRepositoryPtr& repository, const TGitShutdownFlagPtr& shutdown )
    : VFS::CIVfsRemoteBackend()
    , m_repository( repository )
    , m_shutdown( shutdown )
    , m_lock()
    , m_commitId()
    , m_pending()
    , m_pendingGeneration( 0 )
    , m_commitTimes()
    , m_versionNames()
    , m_executables()
    , m_statCalls( 0 )
    , m_listCalls( 0 )
    , m_openCalls( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitBackend::~CGitBackend()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CGitRepositoryPtr&
CGitBackend::GetRepository( void ) const
{GUCEF_TRACE;

    return m_repository;
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::SetCommit( const CORE::CString& commitId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_commitId = commitId;
    m_executables.clear();
    m_versionNames.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::GetCommit( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_commitId;
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::IsShutdown( void ) const
{GUCEF_TRACE;

    return !m_shutdown.IsNULL() && 0 != m_shutdown->Load();
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::IsLinkUp( void ) const
{GUCEF_TRACE;

    // a remote repository is read from its clone: only an archive that is gone is not reachable
    return !IsShutdown();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::GetPlaceDescription( void ) const
{GUCEF_TRACE;

    return "git repository " + m_repository->GetSettings().GetSafeRepository();
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::InvalidateMetadata( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_versionNames.clear();
    m_executables.clear();
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::InvalidateMetadata( const CORE::CString& path )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_versionNames.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::NameToRef( const CORE::CString& name )
{GUCEF_TRACE;

    std::string text = name.C_String();
    for ( size_t i = 0; i < text.size(); ++i )
    {
        if ( '~' == text[ i ] )
            text[ i ] = '/';
    }
    return text.c_str();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::RefToName( const CORE::CString& ref )
{GUCEF_TRACE;

    std::string text = ref.C_String();
    for ( size_t i = 0; i < text.size(); ++i )
    {
        if ( '/' == text[ i ] )
            text[ i ] = '~';
    }
    return text.c_str();
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::ResolveVersionName( const CORE::CString& name, CORE::CString& commitId ) const
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        std::map< std::string, std::string >::const_iterator i = m_versionNames.find( name.C_String() );
        if ( i != m_versionNames.end() )
        {
            commitId = i->second.c_str();
            return true;
        }
    }

    const CORE::CString ref = NameToRef( name );
    if ( !CGitRepository::IsSafeRef( ref ) )
        return false;

    // a branch or a tag first, then whatever the name is to git (a commit id)
    CORE::CString failure;
    bool found = m_repository->ResolveCommit( "refs/heads/" + ref, commitId, failure );
    if ( !found )
        found = m_repository->ResolveCommit( "refs/tags/" + ref, commitId, failure );
    if ( !found && CGitRepository::IsHexId( ref ) )
        found = m_repository->ResolveCommit( ref, commitId, failure );
    if ( found )
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_versionNames.size() < MaxCachedNames )
            m_versionNames[ name.C_String() ] = commitId.C_String();
    }
    return found;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::MakeGitPath( const CORE::CString& subPath ) const
{GUCEF_TRACE;

    const CORE::CString& subdirectory = m_repository->GetSettings().subdirectory;
    if ( subdirectory.IsNULLOrEmpty() )
        return subPath;
    if ( subPath.IsNULLOrEmpty() )
        return subdirectory;
    return subdirectory + "/" + subPath;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CGitBackend::MapPath( const CORE::CString& path, SMapped& mapped, bool& found ) const
{GUCEF_TRACE;

    found = true;
    const std::string text = path.C_String();
    const std::string reserved = VersionsDirectoryName.C_String();

    if ( text == reserved )
    {
        mapped.kind = KIND_VERSIONS_ROOT;
        return VFS::CVfsCallResult();
    }
    if ( 0 == text.compare( 0, reserved.size() + 1, reserved + "/" ) )
    {
        const std::string rest = text.substr( reserved.size() + 1 );
        const size_t slash = rest.find( '/' );
        const std::string name = std::string::npos == slash ? rest : rest.substr( 0, slash );
        const std::string subPath = std::string::npos == slash ? std::string() : rest.substr( slash + 1 );
        CORE::CString commitId;
        if ( !ResolveVersionName( name.c_str(), commitId ) )
        {
            found = false;
            return VFS::CVfsCallResult();
        }
        mapped.kind = subPath.empty() ? KIND_VERSION_ROOT : KIND_TREE;
        mapped.commitId = commitId;
        mapped.gitPath = MakeGitPath( subPath.c_str() );
        return VFS::CVfsCallResult();
    }

    mapped.kind = KIND_TREE;
    mapped.workingView = true;
    mapped.gitPath = MakeGitPath( path );
    {
        // the commit and the changes over it in one step: CompleteCommit() changes both at once
        MT::CScopeMutex lock( m_lock );
        mapped.commitId = m_commitId;
        mapped.generation = m_pendingGeneration;
        const std::string exact = mapped.gitPath.C_String();
        if ( !exact.empty() )
        {
            TGitPendingMap::const_iterator e = m_pending.find( exact );
            if ( e != m_pending.end() )
                mapped.pending.insert( *e );
        }
        const std::string prefix = exact.empty() ? std::string() : exact + "/";
        for ( TGitPendingMap::const_iterator i = m_pending.lower_bound( prefix ); i != m_pending.end() && 0 == i->first.compare( 0, prefix.size(), prefix ); ++i )
            mapped.pending.insert( *i );
    }
    if ( mapped.commitId.IsNULLOrEmpty() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the git archive has no commit" );
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

UInt64
CGitBackend::GetTimeOfCommit( const CORE::CString& commitId ) const
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        std::map< std::string, UInt64 >::const_iterator i = m_commitTimes.find( commitId.C_String() );
        if ( i != m_commitTimes.end() )
            return i->second;
    }
    const UInt64 time = m_repository->GetCommitTimeUtcMs( commitId );
    MT::CScopeMutex lock( m_lock );
    if ( m_commitTimes.size() < MaxCachedNames )
        m_commitTimes[ commitId.C_String() ] = time;
    return time;
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::NoteExecutable( const CORE::CString& commitId, const CORE::CString& gitPath, bool executable ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_executables.size() < MaxCachedNames )
        m_executables[ std::string( commitId.C_String() ) + ":" + gitPath.C_String() ] = executable;
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::FillEntry( const SGitTreeEntry& source, const CORE::CString& commitId, VFS::CVfsRemoteEntry& entry ) const
{GUCEF_TRACE;

    entry.name = source.name;
    entry.exists = true;
    entry.isDirectory = source.isDirectory;
    entry.size = source.isDirectory ? 0 : source.size;
    entry.revision = source.sha;
    entry.modifiedUtcMs = GetTimeOfCommit( commitId );
    entry.attributesKnown = true;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CGitBackend::Stat( const CORE::CString& path, VFS::CVfsRemoteEntry& entry )
{GUCEF_TRACE;

    ++m_statCalls;
    entry = VFS::CVfsRemoteEntry();
    entry.exists = false;
    if ( IsShutdown() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the git archive is unloaded" );

    SMapped mapped;
    bool found = true;
    VFS::CVfsCallResult result = MapPath( path, mapped, found );
    if ( !result.IsSuccess() )
        return result;
    if ( !found )
        return VFS::CVfsCallResult();

    if ( KIND_VERSIONS_ROOT == mapped.kind )
    {
        entry.exists = true;
        entry.isDirectory = true;
        entry.name = VersionsDirectoryName;
        entry.revision = "versions";
        return VFS::CVfsCallResult();
    }

    CORE::CString dirSuffix;
    if ( mapped.workingView )
    {
        bool handled = false;
        result = OverlayStat( mapped, entry, handled, dirSuffix );
        if ( !result.IsSuccess() || handled )
        {
            if ( handled && entry.exists )
                entry.name = VFS::CVfsRemotePath::LeafOf( path );
            return result;
        }
    }

    SGitTreeEntry source;
    bool exists = false;
    CORE::CString failure;
    if ( !m_repository->StatPath( mapped.commitId, mapped.gitPath, source, exists, failure ) )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, failure );
    if ( !exists )
        return VFS::CVfsCallResult();

    FillEntry( source, mapped.commitId, entry );
    if ( source.isDirectory )
        entry.revision += dirSuffix;
    entry.name = VFS::CVfsRemotePath::LeafOf( path );
    if ( KIND_TREE == mapped.kind && !source.isDirectory && KIND_TREE == mapped.kind )
        NoteExecutable( mapped.commitId, mapped.gitPath, source.isExecutable );
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CGitBackend::List( const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists )
{GUCEF_TRACE;

    ++m_listCalls;
    entries.clear();
    dirExists = false;
    if ( IsShutdown() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the git archive is unloaded" );

    SMapped mapped;
    bool found = true;
    VFS::CVfsCallResult result = MapPath( dirPath, mapped, found );
    if ( !result.IsSuccess() )
        return result;
    if ( !found )
        return VFS::CVfsCallResult();

    CORE::CString failure;
    if ( KIND_VERSIONS_ROOT == mapped.kind )
    {
        TGitRefVector refs;
        if ( !m_repository->ListRefs( refs, failure ) )
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, failure );
        dirExists = true;
        for ( size_t i = 0; i < refs.size(); ++i )
        {
            VFS::CVfsRemoteEntry entry;
            entry.name = RefToName( refs[ i ].name );
            entry.exists = true;
            entry.isDirectory = true;
            entry.revision = refs[ i ].commit;
            entry.modifiedUtcMs = GetTimeOfCommit( refs[ i ].commit );
            entries.push_back( entry );
        }
        return VFS::CVfsCallResult();
    }

    // the sizes of a partial clone are the sizes of blobs it does not have: a listing does not ask for them (the layer asks for the
    // attributes of the files it needs, which fetches those blobs)
    const bool withSizes = !m_repository->IsLazy();
    TGitTreeEntryVector source;
    if ( !m_repository->ListDirectory( mapped.commitId, mapped.gitPath, withSizes, source, dirExists, failure ) )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, failure );
    for ( size_t i = 0; i < source.size(); ++i )
    {
        VFS::CVfsRemoteEntry entry;
        FillEntry( source[ i ], mapped.commitId, entry );
        entry.attributesKnown = withSizes || source[ i ].isDirectory;
        entries.push_back( entry );
        if ( !source[ i ].isDirectory && KIND_TREE == mapped.kind )
            NoteExecutable( mapped.commitId, mapped.gitPath.IsNULLOrEmpty() ? source[ i ].name : mapped.gitPath + "/" + source[ i ].name, source[ i ].isExecutable );
    }
    if ( mapped.workingView )
        OverlayList( mapped, dirPath, entries, dirExists );
    if ( dirExists && dirPath.IsNULLOrEmpty() && m_repository->GetSettings().listVersionsDirectory )
    {
        VFS::CVfsRemoteEntry entry;
        entry.name = VersionsDirectoryName;
        entry.exists = true;
        entry.isDirectory = true;
        entry.revision = "versions";
        entries.push_back( entry );
    }
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::IsExecutable( const CORE::CString& path ) const
{GUCEF_TRACE;

    SMapped mapped;
    bool found = true;
    if ( !MapPath( path, mapped, found ).IsSuccess() || !found || KIND_TREE != mapped.kind )
        return false;
    if ( mapped.workingView )
    {
        SGitPendingChange pending;
        if ( FindPending( mapped.pending, mapped.gitPath, pending ) )
            return !pending.deleted && pending.executable;
    }
    {
        MT::CScopeMutex lock( m_lock );
        std::map< std::string, bool >::const_iterator i = m_executables.find( std::string( mapped.commitId.C_String() ) + ":" + mapped.gitPath.C_String() );
        if ( i != m_executables.end() )
            return i->second;
    }
    SGitTreeEntry source;
    bool exists = false;
    CORE::CString failure;
    if ( !m_repository->StatPath( mapped.commitId, mapped.gitPath, source, exists, failure ) || !exists || source.isDirectory )
        return false;
    NoteExecutable( mapped.commitId, mapped.gitPath, source.isExecutable );
    return source.isExecutable;
}

/*-------------------------------------------------------------------------*/

VFS::CIVfsBlockSourcePtr
CGitBackend::OpenBlockSource( const CORE::CString& path, const CORE::CString& revision, VFS::CVfsCallResult& result )
{GUCEF_TRACE;

    ++m_openCalls;
    result = VFS::CVfsCallResult();
    if ( IsShutdown() )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "the git archive is unloaded" );
        return VFS::CIVfsBlockSourcePtr();
    }

    SMapped mapped;
    bool found = true;
    result = MapPath( path, mapped, found );
    if ( !result.IsSuccess() )
        return VFS::CIVfsBlockSourcePtr();
    if ( found && mapped.workingView )
    {
        SGitPendingChange pending;
        if ( FindPending( mapped.pending, mapped.gitPath, pending ) )
        {
            if ( pending.deleted )
            {
                result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND, "no such file in the repository" );
                return VFS::CIVfsBlockSourcePtr();
            }
            if ( !revision.IsNULLOrEmpty() && revision != pending.blobId )
            {
                result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "the file was written again" );
                return VFS::CIVfsBlockSourcePtr();
            }
            return VFS::CIVfsBlockSourcePtr( GUCEF_NEW CGitBlockSource( m_repository, pending.blobId, pending.size, m_shutdown ) );
        }
    }
    SGitTreeEntry source;
    bool exists = false;
    CORE::CString failure;
    if ( found && KIND_TREE == mapped.kind )
    {
        if ( !m_repository->StatPath( mapped.commitId, mapped.gitPath, source, exists, failure ) )
        {
            result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, failure );
            return VFS::CIVfsBlockSourcePtr();
        }
    }
    if ( !exists )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_FOUND, "no such file in the repository" );
        return VFS::CIVfsBlockSourcePtr();
    }
    if ( source.isDirectory )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_A_FILE, "a directory has no content" );
        return VFS::CIVfsBlockSourcePtr();
    }
    if ( !revision.IsNULLOrEmpty() && revision != source.sha )
    {
        result = VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED, "the file has another content in the commit that is served now" );
        return VFS::CIVfsBlockSourcePtr();
    }
    return VFS::CIVfsBlockSourcePtr( GUCEF_NEW CGitBlockSource( m_repository, source.sha, source.size, m_shutdown ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitBackend::ToGitPath( const CORE::CString& path ) const
{GUCEF_TRACE;

    return MakeGitPath( path );
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::SetPending( const CORE::CString& path, const SGitPendingChange& change, bool& hadPrevious, SGitPendingChange& previous )
{GUCEF_TRACE;

    const std::string key = MakeGitPath( path ).C_String();
    MT::CScopeMutex lock( m_lock );
    TGitPendingMap::iterator i = m_pending.find( key );
    hadPrevious = i != m_pending.end();
    if ( hadPrevious )
        previous = i->second;
    m_pending[ key ] = change;
    ++m_pendingGeneration;
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::RestorePending( const CORE::CString& path, bool hadPrevious, const SGitPendingChange& previous )
{GUCEF_TRACE;

    const std::string key = MakeGitPath( path ).C_String();
    MT::CScopeMutex lock( m_lock );
    if ( hadPrevious )
        m_pending[ key ] = previous;
    else
        m_pending.erase( key );
    ++m_pendingGeneration;
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::SnapshotPending( TGitPendingMap& pending ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    pending = m_pending;
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::HasPending( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_pending.empty();
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::CompleteCommit( const CORE::CString& commitId, const TGitPendingMap& snapshot )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_commitId = commitId;
    m_executables.clear();
    m_versionNames.clear();
    for ( TGitPendingMap::const_iterator i = snapshot.begin(); i != snapshot.end(); ++i )
    {
        TGitPendingMap::iterator current = m_pending.find( i->first );
        if ( current != m_pending.end() && current->second.deleted == i->second.deleted && current->second.blobId == i->second.blobId )
            m_pending.erase( current );
    }
    ++m_pendingGeneration;
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::FindPending( const TGitPendingMap& pending, const CORE::CString& gitPath, SGitPendingChange& change )
{GUCEF_TRACE;

    TGitPendingMap::const_iterator i = pending.find( gitPath.C_String() );
    if ( i == pending.end() )
        return false;
    change = i->second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitBackend::DirHasLiveFiles( const SMapped& mapped, const CORE::CString& gitPath, UInt32 depth ) const
{GUCEF_TRACE;

    // 'gitPath' is at or below the path of 'mapped', whose changes it holds
    if ( depth > 64 )
        return true;
    TGitTreeEntryVector entries;
    bool dirExists = false;
    CORE::CString failure;
    if ( !m_repository->ListDirectory( mapped.commitId, gitPath, false, entries, dirExists, failure ) )
        return true;        // not known: the directory stays
    for ( size_t i = 0; i < entries.size(); ++i )
    {
        const CORE::CString child = gitPath.IsNULLOrEmpty() ? entries[ i ].name : gitPath + "/" + entries[ i ].name;
        if ( entries[ i ].isDirectory )
        {
            if ( DirHasLiveFiles( mapped, child, depth + 1 ) )
                return true;
        }
        else
        {
            SGitPendingChange pending;
            if ( !FindPending( mapped.pending, child, pending ) || !pending.deleted )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CGitBackend::OverlayStat( const SMapped& mapped, VFS::CVfsRemoteEntry& entry, bool& handled, CORE::CString& dirSuffix ) const
{GUCEF_TRACE;

    handled = false;
    SGitPendingChange exact;
    bool haveExact = false;
    bool liveBelow = false;
    bool deleteBelow = false;
    UInt64 newest = 0;
    const TGitPendingMap& pending = mapped.pending;
    if ( pending.empty() )
        return VFS::CVfsCallResult();
    const UInt64 generation = mapped.generation;
    {
        TGitPendingMap::const_iterator e = pending.find( mapped.gitPath.C_String() );
        if ( e != pending.end() )
        {
            haveExact = true;
            exact = e->second;
        }
        const std::string prefix = mapped.gitPath.IsNULLOrEmpty() ? std::string() : std::string( mapped.gitPath.C_String() ) + "/";
        for ( TGitPendingMap::const_iterator i = pending.lower_bound( prefix ); i != pending.end() && 0 == i->first.compare( 0, prefix.size(), prefix ); ++i )
        {
            if ( i->first.size() == prefix.size() )
                continue;
            if ( i->second.deleted )
                deleteBelow = true;
            else
            {
                liveBelow = true;
                if ( i->second.timeUtcMs > newest )
                    newest = i->second.timeUtcMs;
            }
        }
    }
    const CORE::CString revisionSuffix = ( "+" + CORE::ToString( generation ).STL_String() ).c_str();

    if ( haveExact && !liveBelow )
    {
        handled = true;
        if ( exact.deleted )
            return VFS::CVfsCallResult();
        entry.exists = true;
        entry.isDirectory = false;
        entry.size = exact.size;
        entry.revision = exact.blobId;
        entry.modifiedUtcMs = exact.timeUtcMs;
        entry.attributesKnown = true;
        return VFS::CVfsCallResult();
    }
    if ( liveBelow )
    {
        handled = true;
        entry.exists = true;
        entry.isDirectory = true;
        entry.revision = "pending-dir" + revisionSuffix;
        entry.modifiedUtcMs = newest;
        entry.attributesKnown = true;
        return VFS::CVfsCallResult();
    }
    if ( deleteBelow )
    {
        // the directory of the commit may have lost every file it had
        SGitTreeEntry source;
        bool exists = false;
        CORE::CString failure;
        if ( !m_repository->StatPath( mapped.commitId, mapped.gitPath, source, exists, failure ) )
            return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, failure );
        if ( exists && source.isDirectory )
        {
            if ( !mapped.gitPath.IsNULLOrEmpty() && !DirHasLiveFiles( mapped, mapped.gitPath, 0 ) )
                handled = true;
            else
                dirSuffix = revisionSuffix;
        }
    }
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

void
CGitBackend::OverlayList( const SMapped& mapped, const CORE::CString& dirPath, VFS::CVfsRemoteEntry::TVector& entries, bool& dirExists ) const
{GUCEF_TRACE;

    typedef std::vector< std::pair< std::string, SGitPendingChange > > TItems;
    TItems items;
    const TGitPendingMap& pending = mapped.pending;
    if ( pending.empty() )
        return;
    const UInt64 generation = mapped.generation;
    {
        const std::string prefix = mapped.gitPath.IsNULLOrEmpty() ? std::string() : std::string( mapped.gitPath.C_String() ) + "/";
        for ( TGitPendingMap::const_iterator i = pending.lower_bound( prefix ); i != pending.end() && 0 == i->first.compare( 0, prefix.size(), prefix ); ++i )
        {
            if ( i->first.size() > prefix.size() )
                items.push_back( std::make_pair( i->first.substr( prefix.size() ), i->second ) );
        }
    }
    if ( items.empty() )
        return;

    const CORE::CString revisionSuffix = ( "+" + CORE::ToString( generation ).STL_String() ).c_str();
    std::map< std::string, size_t > index;
    for ( size_t i = 0; i < entries.size(); ++i )
        index[ entries[ i ].name.C_String() ] = i;
    std::set< std::string > touchedDirs;
    std::set< std::string > deletedBelow;
    std::set< std::string > erased;
    bool anyLive = false;

    for ( size_t i = 0; i < items.size(); ++i )
    {
        const std::string& rel = items[ i ].first;
        const SGitPendingChange& change = items[ i ].second;
        const size_t slash = rel.find( '/' );
        const std::string segment = std::string::npos == slash ? rel : rel.substr( 0, slash );
        std::map< std::string, size_t >::iterator at = index.find( segment );
        if ( std::string::npos == slash )
        {
            if ( change.deleted )
            {
                if ( at != index.end() && !entries[ at->second ].isDirectory )
                    erased.insert( segment );
                continue;
            }
            anyLive = true;
            VFS::CVfsRemoteEntry entry;
            entry.name = segment.c_str();
            entry.exists = true;
            entry.isDirectory = false;
            entry.size = change.size;
            entry.revision = change.blobId;
            entry.modifiedUtcMs = change.timeUtcMs;
            entry.attributesKnown = true;
            erased.erase( segment );
            if ( at != index.end() )
                entries[ at->second ] = entry;
            else
            {
                index[ segment ] = entries.size();
                entries.push_back( entry );
            }
        }
        else
        if ( change.deleted )
            deletedBelow.insert( segment );
        else
        {
            anyLive = true;
            touchedDirs.insert( segment );
            if ( at == index.end() || !entries[ at->second ].isDirectory )
            {
                VFS::CVfsRemoteEntry entry;
                entry.name = segment.c_str();
                entry.exists = true;
                entry.isDirectory = true;
                entry.revision = "pending-dir";
                entry.attributesKnown = true;
                erased.erase( segment );
                if ( at != index.end() )
                    entries[ at->second ] = entry;
                else
                {
                    index[ segment ] = entries.size();
                    entries.push_back( entry );
                }
            }
        }
    }

    // a directory of the commit that lost all its files is gone; one that changed has another revision
    for ( std::set< std::string >::const_iterator d = deletedBelow.begin(); d != deletedBelow.end(); ++d )
    {
        if ( touchedDirs.count( *d ) > 0 )
            continue;
        std::map< std::string, size_t >::iterator at = index.find( *d );
        if ( at == index.end() || !entries[ at->second ].isDirectory )
            continue;
        const CORE::CString child = mapped.gitPath.IsNULLOrEmpty() ? CORE::CString( d->c_str() ) : mapped.gitPath + "/" + d->c_str();
        if ( !DirHasLiveFiles( mapped, child, 0 ) )
            erased.insert( *d );
        else
            entries[ at->second ].revision += revisionSuffix;
    }
    for ( std::set< std::string >::const_iterator d = touchedDirs.begin(); d != touchedDirs.end(); ++d )
    {
        std::map< std::string, size_t >::iterator at = index.find( *d );
        if ( at != index.end() && entries[ at->second ].isDirectory )
            entries[ at->second ].revision += revisionSuffix;
    }

    if ( !erased.empty() )
    {
        VFS::CVfsRemoteEntry::TVector kept;
        for ( size_t i = 0; i < entries.size(); ++i )
        {
            if ( 0 == erased.count( entries[ i ].name.C_String() ) )
                kept.push_back( entries[ i ] );
        }
        entries.swap( kept );
    }
    if ( anyLive )
        dirExists = true;
    else
    if ( dirExists && entries.empty() && !dirPath.IsNULLOrEmpty() )
        dirExists = false;
}

/*-------------------------------------------------------------------------*/

UInt64
CGitBackend::GetStatCallCount( void ) const
{GUCEF_TRACE;

    return m_statCalls.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CGitBackend::GetListCallCount( void ) const
{GUCEF_TRACE;

    return m_listCalls.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CGitBackend::GetSourceOpenCount( void ) const
{GUCEF_TRACE;

    return m_openCalls.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
