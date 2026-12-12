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

#include <string.h>
#include <ctype.h>

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSDIGESTHASHER_H
#include "gucefVFS_CVfsDigestHasher.h"
#define GUCEF_VFS_CVFSDIGESTHASHER_H
#endif /* GUCEF_VFS_CVFSDIGESTHASHER_H ? */

#include "vfspluginGIT_CGitRepository.h"
#include "vfspluginGIT_CGitCliRepository.h"
#ifdef GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2
#include "vfspluginGIT_CGitLibgit2Repository.h"
#endif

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGitRepository::CGitRepository( const CGitSettings& settings )
    : m_settings( settings )
    , m_gitDir()
    , m_authority()
{GUCEF_TRACE;

    m_settings.Normalize();

    // the part of a web URL that credentials are scoped to: scheme and host, so that they are not sent to another host
    const std::string url = m_settings.repository.C_String();
    const size_t scheme = url.find( "://" );
    if ( 0 == url.compare( 0, 7, "http://" ) || 0 == url.compare( 0, 8, "https://" ) )
    {
        size_t authorityEnd = url.find( '/', scheme + 3 );
        if ( std::string::npos == authorityEnd )
            authorityEnd = url.size();
        m_authority = url.substr( 0, authorityEnd ).c_str();
    }
}

/*-------------------------------------------------------------------------*/

CGitRepository::~CGitRepository()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGitRepositoryPtr
CGitRepository::Create( const CGitSettings& settings, CORE::CString& failure )
{GUCEF_TRACE;

    failure.Clear();
    if ( settings.backend == CGitSettings::BackendLibgit2 )
    {
        #ifdef GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2
        return CGitRepositoryPtr( GUCEF_NEW CGitLibgit2Repository( settings ) );
        #else
        failure = "the libgit2 backend is not part of this build of vfspluginGIT";
        return CGitRepositoryPtr();
        #endif
    }
    if ( settings.backend != CGitSettings::BackendGit )
    {
        failure = "the backend \"" + settings.backend + "\" is unknown, use \"git\" or \"libgit2\"";
        return CGitRepositoryPtr();
    }
    return CGitRepositoryPtr( GUCEF_NEW CGitCliRepository( settings ) );
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsLibgit2Available( void )
{GUCEF_TRACE;

    #ifdef GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2
    return true;
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

const CGitSettings&
CGitRepository::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsRemote( void ) const
{GUCEF_TRACE;

    return m_settings.IsRemote();
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsLazy( void ) const
{GUCEF_TRACE;

    return IsRemote() && m_settings.lazyBlobs && 0 == ::strcmp( GetBackendName(), "git" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGitRepository::GetGitDir( void ) const
{GUCEF_TRACE;

    return m_gitDir;
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsSafeRef( const CORE::CString& ref )
{GUCEF_TRACE;

    const char* text = ref.C_String();
    if ( '\0' == text[ 0 ] || '-' == text[ 0 ] )
        return false;
    for ( UInt32 i = 0; '\0' != text[ i ]; ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( c <= 0x20 || 0x7f == c || ':' == c || '?' == c || '*' == c || '[' == c || '\\' == c )
            return false;
    }
    const std::string s = text;
    return std::string::npos == s.find( ".." );
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsHexId( const CORE::CString& text )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    UInt32 count = 0;
    for ( ; '\0' != chars[ count ]; ++count )
    {
        if ( !::isxdigit( (unsigned char) chars[ count ] ) )
            return false;
    }
    return count >= 4 && count <= 64;
}

/*-------------------------------------------------------------------------*/

bool
CGitRepository::IsSafePathText( const CORE::CString& path )
{GUCEF_TRACE;

    const char* text = path.C_String();
    for ( UInt32 i = 0; '\0' != text[ i ]; ++i )
    {
        if ( (unsigned char) text[ i ] < 0x20 || 0x7f == (unsigned char) text[ i ] || '\\' == text[ i ] )
            return false;
    }
    // no segment that climbs out of the tree
    const std::string p = text;
    size_t begin = 0;
    while ( begin <= p.size() )
    {
        size_t end = p.find( '/', begin );
        if ( std::string::npos == end )
            end = p.size();
        const std::string segment = p.substr( begin, end - begin );
        if ( ".." == segment || "." == segment || ".git" == segment )
            return false;
        begin = end + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGitRepository::ResolveCredentials( CORE::CString& user, CORE::CString& secret ) const
{GUCEF_TRACE;

    user = m_settings.username;
    secret = m_settings.token;
    if ( user.IsNULLOrEmpty() && !m_settings.usernameEnv.IsNULLOrEmpty() )
        user = CORE::GetEnv( m_settings.usernameEnv );
    if ( secret.IsNULLOrEmpty() && !m_settings.tokenEnv.IsNULLOrEmpty() )
        secret = CORE::GetEnv( m_settings.tokenEnv );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitRepository::Scrub( const std::string& text ) const
{GUCEF_TRACE;

    std::string result = text;
    CORE::CString user;
    CORE::CString secret;
    ResolveCredentials( user, secret );
    if ( !secret.IsNULLOrEmpty() && secret.Length() >= 4 )
    {
        const std::string needle = secret.C_String();
        size_t at = 0;
        while ( std::string::npos != ( at = result.find( needle, at ) ) )
        {
            result.replace( at, needle.size(), "***" );
            at += 3;
        }
    }
    return result.c_str();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGitRepository::MakeCloneFolder( void ) const
{GUCEF_TRACE;

    const CORE::CString safe = m_settings.GetSafeRepository();
    const VFS::CVfsDigest digest = VFS::CVfsDigestHasher::Compute( VFS::CVfsDigest::ALGORITHM_SHA256, safe.C_String(), safe.Length() );
    std::string leaf = safe.C_String();
    while ( !leaf.empty() && ( '/' == leaf[ leaf.size() - 1 ] || '\\' == leaf[ leaf.size() - 1 ] ) )
        leaf.erase( leaf.size() - 1 );
    const size_t cut = leaf.find_last_of( "/\\:" );
    if ( std::string::npos != cut )
        leaf = leaf.substr( cut + 1 );
    if ( leaf.size() > 4 && 0 == leaf.compare( leaf.size() - 4, 4, ".git" ) )
        leaf.erase( leaf.size() - 4 );
    for ( size_t i = 0; i < leaf.size(); ++i )
    {
        if ( !::isalnum( (unsigned char) leaf[ i ] ) && '-' != leaf[ i ] && '_' != leaf[ i ] )
            leaf[ i ] = '_';
    }
    if ( leaf.size() > 40 )
        leaf.resize( 40 );

    CORE::CString base = m_settings.cacheFolder;
    if ( base.IsNULLOrEmpty() )
        base = CORE::CombinePath( CORE::TempDir(), "gucef-vfsgit" );
    return CORE::CombinePath( base, ( leaf + "-" + std::string( digest.value.C_String() ).substr( 0, 16 ) + ".git" ).c_str() );
}

/*-------------------------------------------------------------------------*/

EGitRefKind
CGitRepository::ClassifyRef( const CORE::CString& ref ) const
{GUCEF_TRACE;

    if ( ref.IsNULLOrEmpty() || !IsSafeRef( ref ) )
        return GITREFKIND_NONE;
    CORE::CString commit;
    CORE::CString failure;
    if ( ResolveCommit( "refs/heads/" + ref, commit, failure ) )
        return GITREFKIND_BRANCH;
    if ( ResolveCommit( "refs/tags/" + ref, commit, failure ) )
        return GITREFKIND_TAG;
    if ( ResolveCommit( ref, commit, failure ) )
        return GITREFKIND_COMMIT;
    return GITREFKIND_NONE;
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
