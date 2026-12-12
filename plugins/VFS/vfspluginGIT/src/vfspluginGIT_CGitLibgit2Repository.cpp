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

#include "vfspluginGIT_CGitLibgit2Repository.h"

#ifdef GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <stdlib.h>
#include <map>

#include <git2.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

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

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Holds one libgit2 object and frees it */
template< typename T, void (*Free)( T* ) >
class CGuard
{
    public:
    CGuard( void ) : m_object( GUCEF_NULL ) {}
    ~CGuard() { if ( GUCEF_NULL != m_object ) Free( m_object ); }
    T** operator&( void ) { return &m_object; }
    T* Get( void ) const { return m_object; }
    private:
    CGuard( const CGuard& );
    CGuard& operator=( const CGuard& );
    T* m_object;
};

typedef CGuard< git_object, git_object_free > TObject;
typedef CGuard< git_commit, git_commit_free > TCommit;
typedef CGuard< git_tree, git_tree_free > TTree;
typedef CGuard< git_tree_entry, git_tree_entry_free > TTreeEntry;
typedef CGuard< git_reference, git_reference_free > TReference;
typedef CGuard< git_index, git_index_free > TIndex;
typedef CGuard< git_signature, git_signature_free > TSignature;
typedef CGuard< git_odb, git_odb_free > TOdb;
typedef CGuard< git_remote, git_remote_free > TRemote;
typedef CGuard< git_revwalk, git_revwalk_free > TRevWalk;
typedef CGuard< git_odb_object, git_odb_object_free > TOdbObject;

std::string
OidToString( const git_oid* oid )
{GUCEF_TRACE;

    char text[ GIT_OID_HEXSZ + 1 ];
    git_oid_tostr( text, sizeof( text ), oid );
    return text;
}

/** Finds the object that the text names (full or abbreviated id, or a revision) and peels it to a commit */
bool
LookupCommit( git_repository* repo, const char* spec, TCommit& commit )
{GUCEF_TRACE;

    TObject object;
    if ( 0 != git_revparse_single( &object, repo, spec ) )
        return false;
    TObject peeled;
    if ( 0 != git_object_peel( &peeled, object.Get(), GIT_OBJECT_COMMIT ) )
        return false;
    // the commit object that owns the peeled object: look it up by id so that the guard of the commit frees it
    return 0 == git_commit_lookup( &commit, repo, git_object_id( peeled.Get() ) );
}

/** The state that the callbacks of a network operation share */
struct SNetworkState
{
    const CGitLibgit2Repository* repository;
    UInt32 credentialCalls;
    bool rejected;
    std::string rejectionText;
    SNetworkState( void ) : repository( GUCEF_NULL ), credentialCalls( 0 ), rejected( false ) {}
};

int
CredentialCallback( git_credential** out, const char* url, const char* userFromUrl, unsigned int allowedTypes, void* payload )
{GUCEF_TRACE;

    SNetworkState* state = static_cast< SNetworkState* >( payload );
    if ( GUCEF_NULL == state || ++state->credentialCalls > 3 )
        return GIT_EUSER;
    CORE::CString user;
    CORE::CString secret;
    if ( ( allowedTypes & GIT_CREDENTIAL_USERPASS_PLAINTEXT ) && state->repository->GetCredentialsFor( url, user, secret ) )
        return git_credential_userpass_plaintext_new( out, user.IsNULLOrEmpty() ? "git" : user.C_String(), secret.C_String() );
    if ( ( allowedTypes & GIT_CREDENTIAL_SSH_KEY ) && !state->repository->GetSshKeyFile().IsNULLOrEmpty() )
        return git_credential_ssh_key_new( out, GUCEF_NULL != userFromUrl ? userFromUrl : "git", GUCEF_NULL, state->repository->GetSshKeyFile().C_String(), GUCEF_NULL );
    if ( ( allowedTypes & GIT_CREDENTIAL_SSH_KEY ) )
        return git_credential_ssh_key_from_agent( out, GUCEF_NULL != userFromUrl ? userFromUrl : "git" );
    return GIT_PASSTHROUGH;
}

int
PushUpdateCallback( const char* refname, const char* status, void* payload )
{GUCEF_TRACE;

    SNetworkState* state = static_cast< SNetworkState* >( payload );
    if ( GUCEF_NULL != status && GUCEF_NULL != state )
    {
        state->rejected = true;
        state->rejectionText = status;
    }
    return 0;
}

class CLibgit2BlobReader : public CGitBlobReader
{
    public:

    CLibgit2BlobReader( git_odb_stream* stream, git_odb_object* object )
        : m_stream( stream ), m_object( object ), m_position( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CLibgit2BlobReader() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_stream )
            git_odb_stream_free( m_stream );
        if ( GUCEF_NULL != m_object )
            git_odb_object_free( m_object );
    }

    virtual UInt32 Read( void* buffer, UInt32 length, const TGitShutdownFlagPtr& shutdown, EStatus& status ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        status = STATUS_OK;
        if ( !shutdown.IsNULL() && 0 != shutdown->Load() )
        {
            status = STATUS_CANCELLED;
            return 0;
        }
        if ( GUCEF_NULL != m_stream )
        {
            UInt32 total = 0;
            while ( total < length )
            {
                const int got = git_odb_stream_read( m_stream, static_cast< char* >( buffer ) + total, length - total );
                if ( got <= 0 )
                    break;
                total += (UInt32) got;
            }
            return total;
        }
        const size_t size = git_odb_object_size( m_object );
        if ( m_position >= size )
            return 0;
        const size_t count = size - m_position < length ? size - m_position : length;
        ::memcpy( buffer, static_cast< const char* >( git_odb_object_data( m_object ) ) + m_position, count );
        m_position += count;
        return (UInt32) count;
    }

    virtual CORE::CString GetErrorText( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return "the object ended early";
    }

    private:

    git_odb_stream* m_stream;
    git_odb_object* m_object;
    size_t m_position;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitLibgit2Repository::CGitLibgit2Repository( const CGitSettings& settings )
    : CGitRepository( settings )
    , m_repo( GUCEF_NULL )
    , m_lock()
{GUCEF_TRACE;

    git_libgit2_init();
}

/*-------------------------------------------------------------------------*/

CGitLibgit2Repository::~CGitLibgit2Repository()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_repo )
        git_repository_free( m_repo );
    git_libgit2_shutdown();
}

/*-------------------------------------------------------------------------*/

const char*
CGitLibgit2Repository::GetBackendName( void ) const
{GUCEF_TRACE;

    return "libgit2";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitLibgit2Repository::LastError( const char* what ) const
{GUCEF_TRACE;

    const git_error* error = git_error_last();
    std::string text = what;
    if ( GUCEF_NULL != error && GUCEF_NULL != error->message )
        text += std::string( ": " ) + error->message;
    return Scrub( text );
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::GetCredentialsFor( const char* url, CORE::CString& user, CORE::CString& secret ) const
{GUCEF_TRACE;

    user.Clear();
    secret.Clear();
    // the credentials go to the host of the repository and to no other
    if ( m_authority.IsNULLOrEmpty() || GUCEF_NULL == url || 0 != ::strncmp( url, m_authority.C_String(), m_authority.Length() ) )
        return false;
    ResolveCredentials( user, secret );
    return !secret.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

namespace {

// libgit2 only answers a 401 of a POST after it has sent the body once, which ends in "early EOF" on
// servers that demand authentication: the header is sent from the first request on instead.
std::string
BuildPreemptiveAuthHeader( const CGitLibgit2Repository& repository, const CORE::CString& url )
{GUCEF_TRACE;

    if ( 0 != ::strncmp( url.C_String(), "http", 4 ) )
        return std::string();
    CORE::CString user;
    CORE::CString secret;
    if ( !repository.GetCredentialsFor( url.C_String(), user, secret ) )
        return std::string();
    const std::string pair = std::string( user.IsNULLOrEmpty() ? "git" : user.C_String() ) + ":" + secret.C_String();
    const CORE::CString encoded = CORE::Base64Encode( pair.c_str(), (UInt32) pair.size() );
    return std::string( "Authorization: Basic " ) + encoded.C_String();
}

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGitLibgit2Repository::GetSshKeyFile( void ) const
{GUCEF_TRACE;

    return m_settings.sshKeyFile;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::Open( CORE::CString& failure )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    failure.Clear();
    if ( m_settings.repository.IsNULLOrEmpty() )
    {
        failure = "no repository given";
        return false;
    }
    if ( '-' == m_settings.repository.C_String()[ 0 ] )
    {
        failure = "the repository cannot start with '-'";
        return false;
    }
    if ( !m_settings.ref.IsNULLOrEmpty() && !IsSafeRef( m_settings.ref ) )
    {
        failure = "the ref is not usable";
        return false;
    }
    if ( !m_settings.subdirectory.IsNULLOrEmpty() && !IsSafePathText( m_settings.subdirectory ) )
    {
        failure = "the subdirectory is not usable";
        return false;
    }
    if ( GUCEF_NULL != m_repo )
    {
        git_repository_free( m_repo );
        m_repo = GUCEF_NULL;
    }

    if ( !IsRemote() )
    {
        if ( 0 != git_repository_open_ext( &m_repo, m_settings.repository.C_String(), 0, GUCEF_NULL ) )
        {
            failure = LastError( ( "\"" + m_settings.repository + "\" is not a usable git repository" ).C_String() );
            return false;
        }
        std::string path = git_repository_path( m_repo );
        while ( path.size() > 1 && ( '/' == path[ path.size() - 1 ] || '\\' == path[ path.size() - 1 ] ) )
            path.erase( path.size() - 1 );
        m_gitDir = path.c_str();
        return true;
    }

    m_gitDir = MakeCloneFolder();
    int result = 0;
    if ( CORE::DirExists( CORE::CombinePath( m_gitDir, "objects" ) ) )
        result = git_repository_open_ext( &m_repo, m_gitDir.C_String(), GIT_REPOSITORY_OPEN_NO_SEARCH, GUCEF_NULL );
    else
    {
        CORE::CreateDirs( m_gitDir );
        result = git_repository_init( &m_repo, m_gitDir.C_String(), 1 );
    }
    if ( 0 != result )
    {
        failure = LastError( "the clone of the remote cannot be created" );
        return false;
    }

    if ( m_settings.fetchOnMount )
    {
        lock.EarlyUnlock();
        CORE::CString fetchFailure;
        if ( !Fetch( fetchFailure ) )
        {
            git_reference_iterator* it = GUCEF_NULL;
            bool hasRefs = false;
            if ( 0 == git_reference_iterator_new( &it, m_repo ) )
            {
                git_reference* ref = GUCEF_NULL;
                hasRefs = 0 == git_reference_next( &ref, it );
                if ( hasRefs )
                    git_reference_free( ref );
                git_reference_iterator_free( it );
            }
            if ( !hasRefs )
            {
                failure = fetchFailure;
                return false;
            }
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "GitRepository: Cannot fetch \"" << m_settings.GetSafeRepository() << "\", the earlier clone is used: " << fetchFailure );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::Fetch( CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    if ( !IsRemote() )
        return true;
    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( GUCEF_NULL == m_repo )
    {
        failure = "the repository is not open";
        return false;
    }

    TRemote remote;
    if ( 0 != git_remote_create_anonymous( &remote, m_repo, m_settings.repository.C_String() ) )
    {
        failure = LastError( "the remote cannot be set up" );
        return false;
    }
    SNetworkState state;
    state.repository = this;
    git_fetch_options options = GIT_FETCH_OPTIONS_INIT;
    options.callbacks.credentials = CredentialCallback;
    options.callbacks.payload = &state;
    const std::string authHeader = BuildPreemptiveAuthHeader( *this, m_settings.repository );
    char* headerList[] = { const_cast< char* >( authHeader.c_str() ) };
    if ( !authHeader.empty() )
    {
        options.custom_headers.strings = headerList;
        options.custom_headers.count = 1;
    }
    options.download_tags = GIT_REMOTE_DOWNLOAD_TAGS_NONE;

    // the remote heads are kept next to the local ones; the local branches follow them (SyncFromRemoteRefs)
    const char* specs[] = { "+refs/heads/*:refs/vfsgit/remote/*", "+refs/tags/*:refs/tags/*", "+HEAD:refs/vfsgit/HEAD" };
    git_strarray refspecs;
    refspecs.strings = const_cast< char** >( specs );
    refspecs.count = 3;
    if ( 0 != git_remote_fetch( remote.Get(), &refspecs, &options, "gucef vfs fetch" ) )
    {
        failure = LastError( ( "fetching \"" + m_settings.GetSafeRepository() + "\" failed" ).C_String() );
        return false;
    }
    return SyncFromRemoteRefs( failure );
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::SyncFromRemoteRefs( CORE::CString& failure ) const
{GUCEF_TRACE;

    git_reference_iterator* it = GUCEF_NULL;
    if ( 0 != git_reference_iterator_glob_new( &it, m_repo, "refs/vfsgit/remote/*" ) )
        return true;
    const std::string prefix = "refs/vfsgit/remote/";
    git_reference* ref = GUCEF_NULL;
    while ( 0 == git_reference_next( &ref, it ) )
    {
        const std::string name = git_reference_name( ref );
        const git_oid* target = git_reference_target( ref );
        if ( GUCEF_NULL != target && 0 == name.compare( 0, prefix.size(), prefix ) )
        {
            const std::string branch = name.substr( prefix.size() );
            const std::string local = "refs/heads/" + branch;
            git_reference* current = GUCEF_NULL;
            bool update = true;
            if ( 0 == git_reference_lookup( &current, m_repo, local.c_str() ) )
            {
                const git_oid* currentId = git_reference_target( current );
                // a branch that is written keeps its own commits: it only moves ahead to a remote that has them
                if ( m_settings.writeable && branch == m_settings.branch.C_String() && GUCEF_NULL != currentId )
                {
                    git_oid base;
                    update = 0 != git_oid_cmp( currentId, target ) && 0 == git_merge_base( &base, m_repo, currentId, target ) && 0 == git_oid_cmp( &base, currentId );
                }
                git_reference_free( current );
            }
            if ( update )
            {
                git_reference* created = GUCEF_NULL;
                if ( 0 == git_reference_create( &created, m_repo, local.c_str(), target, 1, "gucef vfs fetch" ) )
                    git_reference_free( created );
            }
        }
        git_reference_free( ref );
    }
    git_reference_iterator_free( it );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::ResolveCommit( const CORE::CString& ref, CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    commitId.Clear();
    failure.Clear();
    CORE::CString name = ref;
    if ( name.IsNULLOrEmpty() )
        name = "HEAD";
    if ( !IsSafeRef( name ) )
    {
        failure = "the ref is not usable";
        return false;
    }
    if ( IsRemote() && name == "HEAD" )
        name = "refs/vfsgit/HEAD";
    TCommit commit;
    if ( !LookupCommit( m_repo, name.C_String(), commit ) )
    {
        failure = CORE::CString( "there is no branch, tag or commit \"" ) + ref + "\"";
        return false;
    }
    commitId = OidToString( git_commit_id( commit.Get() ) ).c_str();
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

void
FillEntry( git_repository* repo, git_odb* odb, const git_tree_entry* source, bool withSize, SGitTreeEntry& entry )
{GUCEF_TRACE;

    entry.name = git_tree_entry_name( source );
    entry.sha = OidToString( git_tree_entry_id( source ) ).c_str();
    const git_object_t type = git_tree_entry_type( source );
    const git_filemode_t mode = git_tree_entry_filemode( source );
    entry.isDirectory = GIT_OBJECT_TREE == type;
    entry.isSubmodule = GIT_OBJECT_COMMIT == type;
    entry.isSymlink = GIT_FILEMODE_LINK == mode;
    entry.isExecutable = GIT_FILEMODE_BLOB_EXECUTABLE == mode;
    entry.size = 0;
    if ( withSize && GIT_OBJECT_BLOB == type )
    {
        size_t length = 0;
        git_object_t objectType = GIT_OBJECT_ANY;
        if ( 0 == git_odb_read_header( &length, &objectType, odb, git_tree_entry_id( source ) ) )
            entry.size = (UInt64) length;
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::StatPath( const CORE::CString& commitId, const CORE::CString& path, SGitTreeEntry& entry, bool& exists, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    exists = false;
    failure.Clear();
    if ( !IsHexId( commitId ) || !IsSafePathText( path ) )
    {
        failure = "invalid commit or path";
        return false;
    }
    TCommit commit;
    TTree tree;
    if ( !LookupCommit( m_repo, commitId.C_String(), commit ) || 0 != git_commit_tree( &tree, commit.Get() ) )
    {
        failure = LastError( "the commit cannot be read" );
        return false;
    }
    if ( path.IsNULLOrEmpty() )
    {
        entry = SGitTreeEntry();
        entry.isDirectory = true;
        entry.sha = OidToString( git_tree_id( tree.Get() ) ).c_str();
        exists = true;
        return true;
    }
    TTreeEntry found;
    if ( 0 != git_tree_entry_bypath( &found, tree.Get(), path.C_String() ) )
        return true;
    if ( GIT_OBJECT_COMMIT == git_tree_entry_type( found.Get() ) )
        return true;
    TOdb odb;
    git_repository_odb( &odb, m_repo );
    entry = SGitTreeEntry();
    FillEntry( m_repo, odb.Get(), found.Get(), true, entry );
    exists = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::ListDirectory( const CORE::CString& commitId, const CORE::CString& path, bool withSizes, TGitTreeEntryVector& entries, bool& dirExists, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    entries.clear();
    dirExists = false;
    failure.Clear();
    if ( !IsHexId( commitId ) || !IsSafePathText( path ) )
    {
        failure = "invalid commit or path";
        return false;
    }
    TCommit commit;
    TTree root;
    if ( !LookupCommit( m_repo, commitId.C_String(), commit ) || 0 != git_commit_tree( &root, commit.Get() ) )
    {
        failure = LastError( "the commit cannot be read" );
        return false;
    }
    TTree directory;
    if ( path.IsNULLOrEmpty() )
    {
        if ( 0 != git_tree_lookup( &directory, m_repo, git_tree_id( root.Get() ) ) )
        {
            failure = LastError( "the directory cannot be listed" );
            return false;
        }
    }
    else
    {
        TTreeEntry found;
        if ( 0 != git_tree_entry_bypath( &found, root.Get(), path.C_String() ) || GIT_OBJECT_TREE != git_tree_entry_type( found.Get() ) )
            return true;
        if ( 0 != git_tree_lookup( &directory, m_repo, git_tree_entry_id( found.Get() ) ) )
        {
            failure = LastError( "the directory cannot be listed" );
            return false;
        }
    }
    dirExists = true;
    TOdb odb;
    git_repository_odb( &odb, m_repo );
    const size_t count = git_tree_entrycount( directory.Get() );
    for ( size_t i = 0; i < count; ++i )
    {
        SGitTreeEntry entry;
        FillEntry( m_repo, odb.Get(), git_tree_entry_byindex( directory.Get(), i ), withSizes, entry );
        if ( !entry.isSubmodule )
            entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::ListRefs( TGitRefVector& refs, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    refs.clear();
    failure.Clear();
    for ( int pass = 0; pass < 2; ++pass )
    {
        const bool tags = 1 == pass;
        git_reference_iterator* it = GUCEF_NULL;
        if ( 0 != git_reference_iterator_glob_new( &it, m_repo, tags ? "refs/tags/*" : "refs/heads/*" ) )
        {
            failure = LastError( "the refs cannot be listed" );
            return false;
        }
        git_reference* ref = GUCEF_NULL;
        while ( 0 == git_reference_next( &ref, it ) )
        {
            TObject peeled;
            if ( 0 == git_reference_peel( &peeled, ref, GIT_OBJECT_COMMIT ) )
            {
                SGitRef entry;
                entry.isTag = tags;
                entry.name = std::string( git_reference_name( ref ) ).substr( tags ? 10 : 11 ).c_str();
                entry.commit = OidToString( git_object_id( peeled.Get() ) ).c_str();
                refs.push_back( entry );
            }
            git_reference_free( ref );
        }
        git_reference_iterator_free( it );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::ListCommits( const CORE::CString& commitId, UInt32 maxCount, TGitCommitVector& commits, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    commits.clear();
    failure.Clear();
    if ( !IsHexId( commitId ) )
    {
        failure = "invalid commit";
        return false;
    }
    TCommit start;
    TRevWalk walk;
    if ( !LookupCommit( m_repo, commitId.C_String(), start ) || 0 != git_revwalk_new( &walk, m_repo ) )
    {
        failure = LastError( "the history cannot be read" );
        return false;
    }
    git_revwalk_sorting( walk.Get(), GIT_SORT_TIME );
    git_revwalk_push( walk.Get(), git_commit_id( start.Get() ) );
    git_oid id;
    while ( commits.size() < maxCount && 0 == git_revwalk_next( &id, walk.Get() ) )
    {
        TCommit commit;
        if ( 0 != git_commit_lookup( &commit, m_repo, &id ) )
            continue;
        SGitCommit entry;
        entry.id = OidToString( &id ).c_str();
        const char* summary = git_commit_summary( commit.Get() );
        entry.subject = GUCEF_NULL == summary ? "" : summary;
        entry.timeUtcMs = (UInt64) git_commit_time( commit.Get() ) * 1000;
        commits.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CGitLibgit2Repository::GetCommitTimeUtcMs( const CORE::CString& commitId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( !IsHexId( commitId ) )
        return 0;
    TCommit commit;
    if ( !LookupCommit( m_repo, commitId.C_String(), commit ) )
        return 0;
    return (UInt64) git_commit_time( commit.Get() ) * 1000;
}

/*-------------------------------------------------------------------------*/

CGitBlobReader*
CGitLibgit2Repository::OpenBlobReader( const CORE::CString& blobId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    if ( !IsHexId( blobId ) )
        return GUCEF_NULL;
    git_oid oid;
    if ( 0 != git_oid_fromstr( &oid, blobId.C_String() ) )
        return GUCEF_NULL;
    TOdb odb;
    if ( 0 != git_repository_odb( &odb, m_repo ) )
        return GUCEF_NULL;
    git_odb_stream* stream = GUCEF_NULL;
    size_t length = 0;
    git_object_t type = GIT_OBJECT_ANY;
    if ( 0 == git_odb_open_rstream( &stream, &length, &type, odb.Get(), &oid ) )
        return GUCEF_NEW CLibgit2BlobReader( stream, GUCEF_NULL );
    // objects of a pack cannot be streamed: the object is read as a whole
    git_odb_object* object = GUCEF_NULL;
    if ( 0 != git_odb_read( &object, odb.Get(), &oid ) )
        return GUCEF_NULL;
    return GUCEF_NEW CLibgit2BlobReader( GUCEF_NULL, object );
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::WriteBlob( const CORE::CString& filePath, CORE::CString& blobId, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    blobId.Clear();
    failure.Clear();
    CORE::CFileAccess file( filePath, "rb" );
    if ( !file.Opened() )
    {
        failure = "the file to store cannot be opened";
        return false;
    }
    const UInt64 size = CORE::FileSize( filePath );
    TOdb odb;
    git_odb_stream* stream = GUCEF_NULL;
    if ( 0 != git_repository_odb( &odb, m_repo ) || 0 != git_odb_open_wstream( &stream, odb.Get(), (git_object_size_t) size, GIT_OBJECT_BLOB ) )
    {
        failure = LastError( "the content cannot be stored in the repository" );
        return false;
    }
    std::vector< char > buffer( 65536 );
    UInt64 left = size;
    bool good = true;
    while ( left > 0 && good )
    {
        const UInt32 want = (UInt32) ( left < buffer.size() ? left : buffer.size() );
        const UInt32 got = file.Read( &buffer[ 0 ], 1, want );
        if ( 0 == got || 0 != git_odb_stream_write( stream, &buffer[ 0 ], got ) )
            good = false;
        else
            left -= got;
    }
    git_oid oid;
    if ( !good || 0 != git_odb_stream_finalize_write( &oid, stream ) )
    {
        failure = LastError( "the content cannot be stored in the repository" );
        git_odb_stream_free( stream );
        return false;
    }
    git_odb_stream_free( stream );
    blobId = OidToString( &oid ).c_str();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::CreateCommit( const CORE::CString& parentCommit, const TGitChangeVector& changes, const SGitSignature& author, const CORE::CString& message, CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    commitId.Clear();
    failure.Clear();

    TCommit parent;
    TIndex index;
    if ( 0 != git_index_new( &index ) )
    {
        failure = LastError( "the tree of the commit cannot be prepared" );
        return false;
    }
    if ( !parentCommit.IsNULLOrEmpty() )
    {
        TTree parentTree;
        if ( !IsHexId( parentCommit ) || !LookupCommit( m_repo, parentCommit.C_String(), parent ) || 0 != git_commit_tree( &parentTree, parent.Get() ) || 0 != git_index_read_tree( index.Get(), parentTree.Get() ) )
        {
            failure = LastError( "the tree of the parent commit cannot be read" );
            return false;
        }
    }
    for ( size_t i = 0; i < changes.size(); ++i )
    {
        const SGitChange& change = changes[ i ];
        const std::string path = change.path.C_String();
        if ( path.empty() || '/' == path[ 0 ] || '/' == path[ path.size() - 1 ] || std::string::npos != path.find( "//" ) || !IsSafePathText( change.path ) )
        {
            failure = "the path \"" + change.path + "\" is not usable in a commit";
            return false;
        }
        if ( change.deleted )
        {
            git_index_remove( index.Get(), path.c_str(), 0 );       // a path that is not there is not an error
            continue;
        }
        git_index_entry entry;
        ::memset( &entry, 0, sizeof( entry ) );
        entry.path = path.c_str();
        entry.mode = change.executable ? GIT_FILEMODE_BLOB_EXECUTABLE : GIT_FILEMODE_BLOB;
        if ( !IsHexId( change.blobId ) || 0 != git_oid_fromstr( &entry.id, change.blobId.C_String() ) )
        {
            failure = "the content of \"" + change.path + "\" has no object id";
            return false;
        }
        // a file in the place of a directory (or a directory in the place of a file) replaces it
        git_index_remove_directory( index.Get(), path.c_str(), 0 );
        if ( 0 != git_index_add( index.Get(), &entry ) )
        {
            failure = LastError( ( "\"" + change.path + "\" cannot be added to the tree" ).C_String() );
            return false;
        }
    }

    git_oid treeId;
    TTree tree;
    TSignature signature;
    if ( 0 != git_index_write_tree_to( &treeId, index.Get(), m_repo ) || 0 != git_tree_lookup( &tree, m_repo, &treeId ) ||
         0 != git_signature_now( &signature, author.name.C_String(), author.email.C_String() ) )
    {
        failure = LastError( "the tree of the commit cannot be written" );
        return false;
    }
    const git_commit* parents[ 1 ] = { parent.Get() };
    git_oid commitOid;
    if ( 0 != git_commit_create( &commitOid, m_repo, GUCEF_NULL, signature.Get(), signature.Get(), GUCEF_NULL,
                                 message.IsNULLOrEmpty() ? "VFS write" : message.C_String(), tree.Get(), GUCEF_NULL == parent.Get() ? 0 : 1, parents ) )
    {
        failure = LastError( "the commit cannot be made" );
        return false;
    }
    commitId = OidToString( &commitOid ).c_str();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::GetBranchTip( const CORE::CString& branch, CORE::CString& commitId, bool& exists, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    commitId.Clear();
    exists = false;
    failure.Clear();
    if ( !IsSafeRef( branch ) )
    {
        failure = "the branch name is not usable";
        return false;
    }
    TReference ref;
    const int result = git_reference_lookup( &ref, m_repo, ( std::string( "refs/heads/" ) + branch.C_String() ).c_str() );
    if ( GIT_ENOTFOUND == result )
        return true;
    TObject peeled;
    if ( 0 != result || 0 != git_reference_peel( &peeled, ref.Get(), GIT_OBJECT_COMMIT ) )
    {
        failure = LastError( "the branch cannot be looked up" );
        return false;
    }
    commitId = OidToString( git_object_id( peeled.Get() ) ).c_str();
    exists = true;
    return true;
}

/*-------------------------------------------------------------------------*/

EGitRefResult
CGitLibgit2Repository::UpdateBranch( const CORE::CString& branch, const CORE::CString& newCommit, const CORE::CString& expectedOld, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    failure.Clear();
    if ( !IsSafeRef( branch ) || ( !newCommit.IsNULLOrEmpty() && !IsHexId( newCommit ) ) || ( !expectedOld.IsNULLOrEmpty() && !IsHexId( expectedOld ) ) )
    {
        failure = "the branch or commit is not usable";
        return GITREF_FAILED;
    }
    const std::string name = std::string( "refs/heads/" ) + branch.C_String();
    git_oid oldId, newId;
    if ( !expectedOld.IsNULLOrEmpty() && 0 != git_oid_fromstr( &oldId, expectedOld.C_String() ) )
    {
        failure = "the expected commit is not usable";
        return GITREF_FAILED;
    }

    if ( newCommit.IsNULLOrEmpty() )
    {
        // a deletion: the branch is checked to be at the expected commit first
        TReference ref;
        if ( 0 != git_reference_lookup( &ref, m_repo, name.c_str() ) )
            return GITREF_OK;
        const git_oid* current = git_reference_target( ref.Get() );
        if ( !expectedOld.IsNULLOrEmpty() && ( GUCEF_NULL == current || 0 != git_oid_cmp( current, &oldId ) ) )
        {
            failure = "the branch \"" + branch + "\" moved";
            return GITREF_MOVED;
        }
        if ( 0 != git_reference_delete( ref.Get() ) )
        {
            failure = LastError( "the branch cannot be deleted" );
            return GITREF_FAILED;
        }
        return GITREF_OK;
    }

    if ( 0 != git_oid_fromstr( &newId, newCommit.C_String() ) )
    {
        failure = "the commit is not usable";
        return GITREF_FAILED;
    }
    TReference created;
    const int result = expectedOld.IsNULLOrEmpty()
        ? git_reference_create( &created, m_repo, name.c_str(), &newId, 0, "gucef vfs commit" )
        : git_reference_create_matching( &created, m_repo, name.c_str(), &newId, 1, &oldId, "gucef vfs commit" );
    if ( 0 == result )
        return GITREF_OK;
    if ( GIT_EEXISTS == result || GIT_EMODIFIED == result || GIT_ENOTFOUND == result || GIT_ELOCKED == result )
    {
        failure = LastError( ( "the branch \"" + branch + "\" moved" ).C_String() );
        return GITREF_MOVED;
    }
    failure = LastError( "the branch cannot be moved" );
    return GITREF_FAILED;
}

/*-------------------------------------------------------------------------*/

EGitPushResult
CGitLibgit2Repository::PushBranch( const CORE::CString& branch, const CORE::CString& commitId, CORE::CString& failure ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    failure.Clear();
    if ( !IsSafeRef( branch ) )
    {
        failure = "the branch is not usable";
        return GITPUSH_FAILED;
    }
    TRemote remote;
    int result = 0;
    if ( IsRemote() )
        result = git_remote_create_anonymous( &remote, m_repo, m_settings.repository.C_String() );
    else
        result = git_remote_lookup( &remote, m_repo, m_settings.pushRemote.C_String() );
    if ( 0 != result )
    {
        failure = LastError( "the remote to push to cannot be set up" );
        return GITPUSH_FAILED;
    }
    SNetworkState state;
    state.repository = this;
    git_push_options options = GIT_PUSH_OPTIONS_INIT;
    options.callbacks.credentials = CredentialCallback;
    options.callbacks.push_update_reference = PushUpdateCallback;
    options.callbacks.payload = &state;
    const std::string authHeader = BuildPreemptiveAuthHeader( *this, m_settings.repository );
    char* headerList[] = { const_cast< char* >( authHeader.c_str() ) };
    if ( IsRemote() && !authHeader.empty() )
    {
        options.custom_headers.strings = headerList;
        options.custom_headers.count = 1;
    }

    // no '+': a push that is not a fast forward is refused by the remote
    const std::string spec = "refs/heads/" + std::string( branch.C_String() ) + ":refs/heads/" + branch.C_String();
    const char* specs[] = { spec.c_str() };
    git_strarray refspecs;
    refspecs.strings = const_cast< char** >( specs );
    refspecs.count = 1;
    result = git_remote_push( remote.Get(), &refspecs, &options );
    if ( 0 == result && !state.rejected )
        return GITPUSH_OK;
    if ( state.rejected )
    {
        failure = Scrub( "the remote did not accept the push: " + state.rejectionText );
        return GITPUSH_REJECTED;
    }
    failure = LastError( "the push failed" );
    const std::string text = failure.C_String();
    if ( std::string::npos != text.find( "fast-forward" ) || std::string::npos != text.find( "non-fast" ) || std::string::npos != text.find( "not present locally" ) || std::string::npos != text.find( "rejected" ) )
        return GITPUSH_REJECTED;
    return GITPUSH_FAILED;
}

/*-------------------------------------------------------------------------*/

bool
CGitLibgit2Repository::IsBranchCheckedOut( const CORE::CString& branch, CORE::CString& where ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    where.Clear();
    if ( GUCEF_NULL == m_repo || git_repository_is_bare( m_repo ) )
        return false;
    const std::string wanted = std::string( "refs/heads/" ) + branch.C_String();
    TReference head;
    if ( 0 == git_repository_head( &head, m_repo ) && wanted == git_reference_name( head.Get() ) )
    {
        const char* workdir = git_repository_workdir( m_repo );
        where = GUCEF_NULL == workdir ? "" : workdir;
        return true;
    }
    git_strarray worktrees;
    ::memset( &worktrees, 0, sizeof( worktrees ) );
    if ( 0 == git_worktree_list( &worktrees, m_repo ) )
    {
        bool found = false;
        for ( size_t i = 0; i < worktrees.count && !found; ++i )
        {
            git_worktree* worktree = GUCEF_NULL;
            if ( 0 != git_worktree_lookup( &worktree, m_repo, worktrees.strings[ i ] ) )
                continue;
            git_repository* other = GUCEF_NULL;
            if ( 0 == git_repository_open_from_worktree( &other, worktree ) )
            {
                git_reference* otherHead = GUCEF_NULL;
                if ( 0 == git_repository_head( &otherHead, other ) )
                {
                    if ( wanted == git_reference_name( otherHead ) )
                    {
                        found = true;
                        where = git_worktree_path( worktree );
                    }
                    git_reference_free( otherHead );
                }
                git_repository_free( other );
            }
            git_worktree_free( worktree );
        }
        git_strarray_dispose( &worktrees );
        return found;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

#endif /* GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2 ? */

/*-------------------------------------------------------------------------*/
