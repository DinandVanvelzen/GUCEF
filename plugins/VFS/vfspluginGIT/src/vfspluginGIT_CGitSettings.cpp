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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include <string>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "vfspluginGIT_CGitSettings.h"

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

const char* CGitSettings::KeyRepository = "repository";
const char* CGitSettings::KeyRef = "ref";
const char* CGitSettings::KeySubdirectory = "subdirectory";
const char* CGitSettings::KeyUsername = "username";
const char* CGitSettings::KeyToken = "token";
const char* CGitSettings::KeyUsernameEnv = "usernameEnv";
const char* CGitSettings::KeyTokenEnv = "tokenEnv";
const char* CGitSettings::KeySshKeyFile = "sshKeyFile";
const char* CGitSettings::KeyGitExecutable = "gitExecutable";
const char* CGitSettings::KeyCacheFolder = "cacheFolder";
const char* CGitSettings::KeyLazyBlobs = "lazyBlobs";
const char* CGitSettings::KeyFetchOnMount = "fetchOnMount";
const char* CGitSettings::KeyCommandTimeoutMs = "commandTimeoutMs";
const char* CGitSettings::KeyListVersionsDirectory = "listVersionsDirectory";
const char* CGitSettings::KeyMaxVersions = "maxVersions";
const char* CGitSettings::KeyMetadataTtlMs = "metadataTtlMs";
const char* CGitSettings::KeyMaxCachedEntries = "maxCachedEntries";
const char* CGitSettings::KeyBlockCacheFolder = "blockCacheFolder";
const char* CGitSettings::KeyBlockCacheMaxBytes = "blockCacheMaxBytes";
const char* CGitSettings::KeyBlockCacheBlockBytes = "blockCacheBlockBytes";
const char* CGitSettings::KeyCacheIdentity = "cacheIdentity";
const char* CGitSettings::KeyReadAheadAfterBlocks = "readAheadAfterBlocks";
const char* CGitSettings::KeyReadAheadBlocks = "readAheadBlocks";
const char* CGitSettings::KeyMaxBlocksPerFetch = "maxBlocksPerFetch";
const char* CGitSettings::KeyMaxBackgroundFetches = "maxBackgroundFetches";
const char* CGitSettings::KeyMaxQueuedFetches = "maxQueuedFetches";
const char* CGitSettings::KeyFetchThreadPool = "fetchThreadPool";
const char* CGitSettings::KeyRefetchPinned = "refetchPinned";
const char* CGitSettings::KeyOfflineListings = "offlineListings";
const char* CGitSettings::KeyWriteable = "writeable";
const char* CGitSettings::KeyBranch = "branch";
const char* CGitSettings::KeyCommitMessageTemplate = "commitMessageTemplate";
const char* CGitSettings::KeyAuthorName = "authorName";
const char* CGitSettings::KeyAuthorEmail = "authorEmail";
const char* CGitSettings::KeyAuthorNameEnv = "authorNameEnv";
const char* CGitSettings::KeyAuthorEmailEnv = "authorEmailEnv";
const char* CGitSettings::KeyPushOnCommit = "pushOnCommit";
const char* CGitSettings::KeyPushRemote = "pushRemote";
const char* CGitSettings::KeyCommitMode = "commitMode";
const char* CGitSettings::KeyCommitBatchWindowMs = "commitBatchWindowMs";
const char* CGitSettings::KeyMaxCommitRetries = "maxCommitRetries";
const char* CGitSettings::KeyBackend = "backend";

const char* CGitSettings::DefaultUsernameEnv = "GUCEF_GIT_USERNAME";
const char* CGitSettings::DefaultTokenEnv = "GUCEF_GIT_TOKEN";
const char* CGitSettings::DefaultAuthorNameEnv = "GUCEF_GIT_AUTHOR_NAME";
const char* CGitSettings::DefaultAuthorEmailEnv = "GUCEF_GIT_AUTHOR_EMAIL";
const char* CGitSettings::DefaultAuthorName = "GUCEF VFS";
const char* CGitSettings::DefaultAuthorEmail = "gucef-vfs@localhost";
const char* CGitSettings::DefaultCommitMessageTemplate = "VFS: {action} {paths}";
const char* CGitSettings::CommitModePerWrite = "perWrite";
const char* CGitSettings::CommitModeOnFlush = "onFlush";
const char* CGitSettings::CommitModeOnUnmount = "onUnmount";
const char* CGitSettings::BackendGit = "git";
const char* CGitSettings::BackendLibgit2 = "libgit2";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
ReadString( const CORE::CValueList& values, const char* key, CORE::CString& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsString( target, true ).Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

void
ReadUInt32( const CORE::CValueList& values, const char* key, UInt32& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsUInt32( target, true );
}

/*-------------------------------------------------------------------------*/

void
ReadUInt64( const CORE::CValueList& values, const char* key, UInt64& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsUInt64( target, true );
}

/*-------------------------------------------------------------------------*/

void
ReadBool( const CORE::CValueList& values, const char* key, bool& target )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( values.TryGetValue( key, value ) )
        target = value.AsBool( target, true );
}

/*-------------------------------------------------------------------------*/

std::string
UriDecode( const std::string& text )
{GUCEF_TRACE;

    std::string result;
    for ( size_t i = 0; i < text.size(); ++i )
    {
        if ( '%' == text[ i ] && i + 2 < text.size() && ::isxdigit( (unsigned char) text[ i + 1 ] ) && ::isxdigit( (unsigned char) text[ i + 2 ] ) )
        {
            result += (char) ::strtol( text.substr( i + 1, 2 ).c_str(), GUCEF_NULL, 16 );
            i += 2;
        }
        else
            result += text[ i ];
    }
    return result;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitSettings::CGitSettings( void )
    : repository()
    , ref()
    , subdirectory()
    , username()
    , token()
    , usernameEnv( DefaultUsernameEnv )
    , tokenEnv( DefaultTokenEnv )
    , sshKeyFile()
    , gitExecutable( "git" )
    , cacheFolder()
    , lazyBlobs( true )
    , fetchOnMount( true )
    , commandTimeoutMs( 120000 )
    , listVersionsDirectory( false )
    , maxVersions( 100 )
    , metadataTtlMs( 600000 )
    , maxCachedEntries( 16384 )
    , blockCacheFolder()
    , blockCacheMaxBytes( 0 )
    , blockCacheBlockBytes( 0 )
    , cacheIdentity()
    , readAheadAfterBlocks( 2 )
    , readAheadBlocks( 8 )
    , maxBlocksPerFetch( 16 )
    , maxBackgroundFetches( 8 )
    , maxQueuedFetches( 256 )
    , fetchThreadPool( VFS::CVfsFetchScheduler::DefaultThreadPoolName )
    , refetchPinned( true )
    , offlineListings( true )
    , writeable( false )
    , branch()
    , commitMessageTemplate( DefaultCommitMessageTemplate )
    , authorName()
    , authorEmail()
    , authorNameEnv( DefaultAuthorNameEnv )
    , authorEmailEnv( DefaultAuthorEmailEnv )
    , pushOnCommit( false )
    , pushRemote( "origin" )
    , commitMode( CommitModePerWrite )
    , commitBatchWindowMs( 0 )
    , maxCommitRetries( 16 )
    , backend( BackendGit )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CGitSettings::LoadFromValueList( const CORE::CValueList& values )
{GUCEF_TRACE;

    ReadString( values, KeyRepository, repository );
    ReadString( values, KeyRef, ref );
    ReadString( values, KeySubdirectory, subdirectory );
    ReadString( values, KeyUsername, username );
    ReadString( values, KeyToken, token );
    ReadString( values, KeyUsernameEnv, usernameEnv );
    ReadString( values, KeyTokenEnv, tokenEnv );
    ReadString( values, KeySshKeyFile, sshKeyFile );
    ReadString( values, KeyGitExecutable, gitExecutable );
    ReadString( values, KeyCacheFolder, cacheFolder );
    ReadBool( values, KeyLazyBlobs, lazyBlobs );
    ReadBool( values, KeyFetchOnMount, fetchOnMount );
    ReadUInt32( values, KeyCommandTimeoutMs, commandTimeoutMs );
    ReadBool( values, KeyListVersionsDirectory, listVersionsDirectory );
    ReadUInt32( values, KeyMaxVersions, maxVersions );
    ReadUInt32( values, KeyMetadataTtlMs, metadataTtlMs );
    ReadUInt32( values, KeyMaxCachedEntries, maxCachedEntries );
    ReadString( values, KeyBlockCacheFolder, blockCacheFolder );
    ReadUInt64( values, KeyBlockCacheMaxBytes, blockCacheMaxBytes );
    ReadUInt32( values, KeyBlockCacheBlockBytes, blockCacheBlockBytes );
    ReadString( values, KeyCacheIdentity, cacheIdentity );
    ReadUInt32( values, KeyReadAheadAfterBlocks, readAheadAfterBlocks );
    ReadUInt32( values, KeyReadAheadBlocks, readAheadBlocks );
    ReadUInt32( values, KeyMaxBlocksPerFetch, maxBlocksPerFetch );
    ReadUInt32( values, KeyMaxBackgroundFetches, maxBackgroundFetches );
    ReadUInt32( values, KeyMaxQueuedFetches, maxQueuedFetches );
    ReadString( values, KeyFetchThreadPool, fetchThreadPool );
    ReadBool( values, KeyRefetchPinned, refetchPinned );
    ReadBool( values, KeyOfflineListings, offlineListings );
    ReadBool( values, KeyWriteable, writeable );
    ReadString( values, KeyBranch, branch );
    ReadString( values, KeyCommitMessageTemplate, commitMessageTemplate );
    ReadString( values, KeyAuthorName, authorName );
    ReadString( values, KeyAuthorEmail, authorEmail );
    ReadString( values, KeyAuthorNameEnv, authorNameEnv );
    ReadString( values, KeyAuthorEmailEnv, authorEmailEnv );
    ReadBool( values, KeyPushOnCommit, pushOnCommit );
    ReadString( values, KeyPushRemote, pushRemote );
    ReadString( values, KeyCommitMode, commitMode );
    ReadUInt32( values, KeyCommitBatchWindowMs, commitBatchWindowMs );
    ReadUInt32( values, KeyMaxCommitRetries, maxCommitRetries );
    ReadString( values, KeyBackend, backend );
    Normalize();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGitSettings::LoadFromArchiveSettings( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    return LoadFromValueList( settings.GetArchiveSpecificSettings() );
}

/*-------------------------------------------------------------------------*/

void
CGitSettings::SaveToValueList( CORE::CValueList& values ) const
{GUCEF_TRACE;

    values.Set( KeyRepository, GetSafeRepository() );
    values.Set( KeyRef, ref );
    values.Set( KeySubdirectory, subdirectory );
    values.Set( KeyUsernameEnv, usernameEnv );
    values.Set( KeyTokenEnv, tokenEnv );
    values.Set( KeySshKeyFile, sshKeyFile );
    values.Set( KeyGitExecutable, gitExecutable );
    values.Set( KeyCacheFolder, cacheFolder );
    values.Set( KeyLazyBlobs, lazyBlobs );
    values.Set( KeyFetchOnMount, fetchOnMount );
    values.Set( KeyCommandTimeoutMs, commandTimeoutMs );
    values.Set( KeyListVersionsDirectory, listVersionsDirectory );
    values.Set( KeyMaxVersions, maxVersions );
    values.Set( KeyMetadataTtlMs, metadataTtlMs );
    values.Set( KeyMaxCachedEntries, maxCachedEntries );
    values.Set( KeyBlockCacheFolder, blockCacheFolder );
    values.Set( KeyBlockCacheMaxBytes, blockCacheMaxBytes );
    values.Set( KeyBlockCacheBlockBytes, blockCacheBlockBytes );
    values.Set( KeyCacheIdentity, cacheIdentity );
    values.Set( KeyReadAheadAfterBlocks, readAheadAfterBlocks );
    values.Set( KeyReadAheadBlocks, readAheadBlocks );
    values.Set( KeyMaxBlocksPerFetch, maxBlocksPerFetch );
    values.Set( KeyMaxBackgroundFetches, maxBackgroundFetches );
    values.Set( KeyMaxQueuedFetches, maxQueuedFetches );
    values.Set( KeyFetchThreadPool, fetchThreadPool );
    values.Set( KeyRefetchPinned, refetchPinned );
    values.Set( KeyOfflineListings, offlineListings );
    values.Set( KeyWriteable, writeable );
    values.Set( KeyBranch, branch );
    values.Set( KeyCommitMessageTemplate, commitMessageTemplate );
    values.Set( KeyAuthorName, authorName );
    values.Set( KeyAuthorEmail, authorEmail );
    values.Set( KeyAuthorNameEnv, authorNameEnv );
    values.Set( KeyAuthorEmailEnv, authorEmailEnv );
    values.Set( KeyPushOnCommit, pushOnCommit );
    values.Set( KeyPushRemote, pushRemote );
    values.Set( KeyCommitMode, commitMode );
    values.Set( KeyCommitBatchWindowMs, commitBatchWindowMs );
    values.Set( KeyMaxCommitRetries, maxCommitRetries );
    values.Set( KeyBackend, backend );
}

/*-------------------------------------------------------------------------*/

void
CGitSettings::SaveToArchiveSettings( VFS::CArchiveSettings& settings ) const
{GUCEF_TRACE;

    SaveToValueList( settings.GetArchiveSpecificSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CGitSettings::IsRemote( void ) const
{GUCEF_TRACE;

    const std::string text = repository.C_String();
    if ( text.find( "://" ) != std::string::npos )
        return true;

    // the scp form: [user@]host:path, where the colon comes before any slash and is not the drive of a Windows path
    for ( size_t i = 0; i < text.size(); ++i )
    {
        if ( '/' == text[ i ] || '\\' == text[ i ] )
            return false;
        if ( ':' == text[ i ] )
            return i > 1;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitSettings::GetSafeRepository( void ) const
{GUCEF_TRACE;

    // the settings are normalized on load: the credentials of a web URL are not in 'repository' any more
    CGitSettings copy( *this );
    copy.Normalize();
    return copy.repository;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitSettings::GetAuthorName( void ) const
{GUCEF_TRACE;

    if ( !authorName.IsNULLOrEmpty() )
        return authorName;
    CORE::CString fromEnv = authorNameEnv.IsNULLOrEmpty() ? CORE::CString() : CORE::GetEnv( authorNameEnv );
    return fromEnv.IsNULLOrEmpty() ? CORE::CString( DefaultAuthorName ) : fromEnv;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitSettings::GetAuthorEmail( void ) const
{GUCEF_TRACE;

    if ( !authorEmail.IsNULLOrEmpty() )
        return authorEmail;
    CORE::CString fromEnv = authorEmailEnv.IsNULLOrEmpty() ? CORE::CString() : CORE::GetEnv( authorEmailEnv );
    return fromEnv.IsNULLOrEmpty() ? CORE::CString( DefaultAuthorEmail ) : fromEnv;
}

/*-------------------------------------------------------------------------*/

void
CGitSettings::Normalize( void )
{GUCEF_TRACE;

    repository = repository.Trim( true ).Trim( false );
    ref = ref.Trim( true ).Trim( false );
    if ( usernameEnv.IsNULLOrEmpty() )
        usernameEnv = DefaultUsernameEnv;
    if ( tokenEnv.IsNULLOrEmpty() )
        tokenEnv = DefaultTokenEnv;
    if ( gitExecutable.IsNULLOrEmpty() )
        gitExecutable = "git";
    branch = branch.Trim( true ).Trim( false );
    if ( authorNameEnv.IsNULLOrEmpty() )
        authorNameEnv = DefaultAuthorNameEnv;
    if ( authorEmailEnv.IsNULLOrEmpty() )
        authorEmailEnv = DefaultAuthorEmailEnv;
    if ( commitMessageTemplate.IsNULLOrEmpty() )
        commitMessageTemplate = DefaultCommitMessageTemplate;
    if ( pushRemote.IsNULLOrEmpty() )
        pushRemote = "origin";
    if ( commitMode != CommitModeOnFlush && commitMode != CommitModeOnUnmount )
        commitMode = CommitModePerWrite;
    if ( backend.IsNULLOrEmpty() )
        backend = BackendGit;
    if ( maxCommitRetries < 1 )
        maxCommitRetries = 1;

    // credentials in the URL of a web remote are taken out of it: the URL ends up in logs and in the configuration of the clone
    std::string url = repository.C_String();
    size_t schemeLength = 0;
    if ( 0 == url.compare( 0, 8, "https://" ) )
        schemeLength = 8;
    else
    if ( 0 == url.compare( 0, 7, "http://" ) )
        schemeLength = 7;
    if ( schemeLength > 0 )
    {
        size_t authorityEnd = url.find( '/', schemeLength );
        if ( std::string::npos == authorityEnd )
            authorityEnd = url.size();
        const size_t at = url.rfind( '@', authorityEnd - 1 );
        if ( std::string::npos != at && at >= schemeLength && at < authorityEnd )
        {
            const std::string info = url.substr( schemeLength, at - schemeLength );
            const size_t colon = info.find( ':' );
            const std::string infoUser = std::string::npos == colon ? info : info.substr( 0, colon );
            const std::string infoSecret = std::string::npos == colon ? std::string() : info.substr( colon + 1 );
            if ( username.IsNULLOrEmpty() )
                username = UriDecode( infoUser ).c_str();
            if ( token.IsNULLOrEmpty() && !infoSecret.empty() )
                token = UriDecode( infoSecret ).c_str();
            repository = ( url.substr( 0, schemeLength ) + url.substr( at + 1 ) ).c_str();
        }
    }

    std::string sub = subdirectory.C_String();
    for ( size_t i = 0; i < sub.size(); ++i )
    {
        if ( '\\' == sub[ i ] )
            sub[ i ] = '/';
    }
    while ( !sub.empty() && '/' == sub[ 0 ] )
        sub.erase( 0, 1 );
    while ( !sub.empty() && '/' == sub[ sub.size() - 1 ] )
        sub.erase( sub.size() - 1 );
    subdirectory = sub.c_str();

    if ( commandTimeoutMs < 1000 )
        commandTimeoutMs = 1000;
    if ( maxBackgroundFetches < 1 )
        maxBackgroundFetches = 1;
    if ( fetchThreadPool.IsNULLOrEmpty() )
        fetchThreadPool = VFS::CVfsFetchScheduler::DefaultThreadPoolName;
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
