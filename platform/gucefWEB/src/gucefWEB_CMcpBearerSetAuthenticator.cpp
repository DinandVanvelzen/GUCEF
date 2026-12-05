/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefWEB_CMcpBearerSetAuthenticator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A token file whose modification time is this recent when it is read is read again at the next check */
static const UInt64 TokenFileTimeResolutionInMs = 2000;

static const UInt32 MaxProfileNameBytes = 128;
static const UInt32 DefaultRefreshIntervalInMs = 1000;

const CORE::CString CMcpBearerSetAuthenticator::DirectoryTokenFileName = "caller-token";
const CORE::CString CMcpBearerSetAuthenticator::DirectoryLabelPrefix = "profile/";
const CORE::CString CMcpBearerSetAuthenticator::DirectoryScopePrefix = "agent-profile:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowInMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpBearerSetAuthenticator::STokenSource::STokenSource( void )
    : label()
    , tokenFile()
    , scopes()
    , fromDirectory( false )
    , state( TOKENSTATE_UNREAD )
    , statKnown( false )
    , modifiedInMs( 0 )
    , sizeInBytes( 0 )
    , readInsideTimeResolution( false )
    , hasToken( false )
{GUCEF_TRACE;

    ::memset( digest, 0, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

CMcpBearerSetAuthenticator::CMcpBearerSetAuthenticator( void )
    : CIMcpHttpAuthenticator()
    , m_tokenSetDir()
    , m_sources()
    , m_digestComparisons( 0 )
    , m_refreshIntervalInMs( DefaultRefreshIntervalInMs )
    , m_clock( GUCEF_NULL )
    , m_hasFileCheck( false )
    , m_lastFileCheckInMs( 0 )
    , m_hasDirectoryScan( false )
    , m_lastDirectoryScanInMs( 0 )
    , m_fileChecks( 0 )
    , m_directoryScans( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpBearerSetAuthenticator::~CMcpBearerSetAuthenticator()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        ::memset( m_sources[ i ].digest, 0, sizeof( m_sources[ i ].digest ) );
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::AddEntry( const CORE::CString& label                ,
                                      const CORE::CString& tokenFile            ,
                                      const CORE::CString::StringVector& scopes )
{GUCEF_TRACE;

    STokenSource source;
    source.label = label;
    source.tokenFile = tokenFile;
    source.scopes = scopes;
    m_sources.push_back( source );
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::ClearEntries( void )
{GUCEF_TRACE;

    m_sources.clear();
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::SetTokenSetDir( const CORE::CString& tokenSetDir )
{GUCEF_TRACE;

    m_tokenSetDir = tokenSetDir;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpBearerSetAuthenticator::GetTokenSetDir( void ) const
{GUCEF_TRACE;

    return m_tokenSetDir;
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpBearerSetAuthenticator::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sources.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpBearerSetAuthenticator::GetActiveEntryCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_sources.size(); ++i )
        if ( m_sources[ i ].hasToken )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt64
CMcpBearerSetAuthenticator::GetDigestComparisonCount( void ) const
{GUCEF_TRACE;

    return m_digestComparisons;
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::SetRefreshIntervalInMs( UInt32 intervalInMs )
{GUCEF_TRACE;

    m_refreshIntervalInMs = intervalInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CMcpBearerSetAuthenticator::GetRefreshIntervalInMs( void ) const
{GUCEF_TRACE;

    return m_refreshIntervalInMs;
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::SetClock( const CORE::CIMonotonicClock* clock )
{GUCEF_TRACE;

    m_clock = clock;
}

/*-------------------------------------------------------------------------*/

UInt64
CMcpBearerSetAuthenticator::GetFileCheckCount( void ) const
{GUCEF_TRACE;

    return m_fileChecks;
}

/*-------------------------------------------------------------------------*/

UInt64
CMcpBearerSetAuthenticator::GetDirectoryScanCount( void ) const
{GUCEF_TRACE;

    return m_directoryScans;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::IsDue( bool hasLast, UInt64 lastInMs, UInt64 nowInMs ) const
{GUCEF_TRACE;

    return !hasLast || 0 == m_refreshIntervalInMs || nowInMs < lastInMs || nowInMs - lastInMs >= m_refreshIntervalInMs;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpBearerSetAuthenticator::GetAuthenticatorName( void ) const
{GUCEF_TRACE;

    return BearerSetAuthenticatorName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpBearerSetAuthenticator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::WEB::CMcpBearerSetAuthenticator";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::IsValidProfileName( const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 size = ( name.ByteSize() > 0 ? name.ByteSize() - 1 : 0 );
    if ( 0 == size || size > MaxProfileNameBytes )
        return false;
    const char* text = name.C_String();
    if ( '.' == text[ 0 ] )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = text[ i ];
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '.' == c || '_' == c )
            continue;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::RefreshSource( STokenSource& source )
{GUCEF_TRACE;

    UInt64 sizeInBytes = 0;
    UInt64 modifiedInMs = 0;
    if ( !source.tokenFile.IsNULLOrEmpty() )
    {
        sizeInBytes = CORE::FileSize( source.tokenFile );
        if ( sizeInBytes > 0 )
            modifiedInMs = CORE::GetFileModificationTime( source.tokenFile ).ToUnixEpochBasedTicksInMillisecs();
    }

    if ( source.statKnown && !source.readInsideTimeResolution && sizeInBytes == source.sizeInBytes && modifiedInMs == source.modifiedInMs )
        return;

    // the state is taken before the file is read, so a change during the reading shows at the next check
    source.statKnown = true;
    source.sizeInBytes = sizeInBytes;
    source.modifiedInMs = modifiedInMs;
    source.readInsideTimeResolution = ( sizeInBytes > 0 ) && ( NowInMs() < modifiedInMs + TokenFileTimeResolutionInMs );
    source.hasToken = false;
    ::memset( source.digest, 0, sizeof( source.digest ) );

    ETokenState state = TOKENSTATE_EMPTY;
    CORE::CString fileProblem;
    if ( 0 == sizeInBytes )
    {
        state = ( !source.tokenFile.IsNULLOrEmpty() && CORE::FileExists( source.tokenFile ) ) ? TOKENSTATE_EMPTY : TOKENSTATE_MISSING;
    }
    else
    {
        CORE::CDynamicBuffer content;
        bool missing = false;
        if ( CORE::ReadOwnerOnlyFile( source.tokenFile, content, fileProblem, &missing ) )
        {
            CORE::CString token = GetTokenOfFileContent( content );
            if ( token.IsNULLOrEmpty() )
                state = TOKENSTATE_EMPTY;
            else
            {
                const UInt32 tokenSize = ( token.ByteSize() > 0 ? token.ByteSize() - 1 : 0 );
                if ( !IsBearerToken68( token.C_String(), tokenSize ) )
                    state = TOKENSTATE_INVALID;
                else
                {
                    CORE::CSha256::Hash( token.C_String(), tokenSize, source.digest );
                    source.hasToken = true;
                    state = TOKENSTATE_LOADED;
                }
            }
        }
        else
            state = missing ? TOKENSTATE_MISSING : TOKENSTATE_REFUSED;
        content.Clear( false );
    }

    if ( state != source.state )
    {
        source.state = state;
        switch ( state )
        {
            case TOKENSTATE_LOADED:
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token of \"" << source.label << "\" is read from \"" << source.tokenFile << "\"" );
                break;
            case TOKENSTATE_MISSING:
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token file \"" << source.tokenFile << "\" of \"" << source.label << "\" does not exist: nobody authenticates as it" );
                break;
            case TOKENSTATE_EMPTY:
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token file \"" << source.tokenFile << "\" of \"" << source.label << "\" is empty: nobody authenticates as it" );
                break;
            case TOKENSTATE_INVALID:
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token file \"" << source.tokenFile << "\" of \"" << source.label << "\" holds characters a bearer token cannot have: nobody authenticates as it" );
                break;
            default:
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token file \"" << source.tokenFile << "\" of \"" << source.label << "\" is refused: " << fileProblem << ": nobody authenticates as it" );
                break;
        }
    }

    if ( source.hasToken )
    {
        for ( size_t i=0; i<m_sources.size(); ++i )
        {
            const STokenSource& other = m_sources[ i ];
            if ( &other != &source && other.hasToken && CORE::CSha256::ConstantTimeEquals( other.digest, source.digest, sizeof( source.digest ) ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The entries \"" << other.label << "\" and \"" << source.label << "\" have the same token: the first one is taken for it" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMcpBearerSetAuthenticator::RefreshAll( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        RefreshSource( m_sources[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::RescanDirectory( void )
{GUCEF_TRACE;

    if ( m_tokenSetDir.IsNULLOrEmpty() )
        return false;

    // the profiles that have a token file now
    CORE::CString::StringVector names;
    if ( CORE::DirExists( m_tokenSetDir ) )
    {
        CORE::CFileSystemIterator iterator;
        if ( iterator.FindFirst( m_tokenSetDir ) )
        {
            do
            {
                if ( iterator.IsADirectory() || iterator.IsSymlink() )
                {
                    const CORE::CString name = iterator.GetResourceName();
                    if ( IsValidProfileName( name ) )
                        names.push_back( name );
                }
            }
            while ( iterator.FindNext() );
            iterator.FindClose();
        }
    }

    CORE::CString::StringVector labels;
    CORE::CString::StringVector files;
    CORE::CString::StringVector profileNames;
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString file = CORE::CombinePath( CORE::CombinePath( m_tokenSetDir, names[ i ] ), DirectoryTokenFileName );
        if ( CORE::FileExists( file ) )
        {
            labels.push_back( DirectoryLabelPrefix + names[ i ] );
            files.push_back( file );
            profileNames.push_back( names[ i ] );
        }
    }

    bool changed = false;

    // the profiles that are gone
    for ( size_t i=m_sources.size(); i>0; --i )
    {
        const STokenSource& source = m_sources[ i-1 ];
        if ( !source.fromDirectory )
            continue;
        bool found = false;
        for ( size_t n=0; n<labels.size() && !found; ++n )
            found = ( labels[ n ] == source.label );
        if ( !found )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The profile \"" << source.label << "\" is gone from \"" << m_tokenSetDir << "\"" );
            m_sources.erase( m_sources.begin() + ( i-1 ) );
            changed = true;
        }
    }

    // the new ones; the label of an entry of the list is not taken over
    for ( size_t n=0; n<labels.size(); ++n )
    {
        bool known = false;
        for ( size_t i=0; i<m_sources.size() && !known; ++i )
            known = ( m_sources[ i ].label == labels[ n ] );
        if ( known )
            continue;

        STokenSource source;
        source.label = labels[ n ];
        source.tokenFile = files[ n ];
        source.scopes.push_back( DirectoryScopePrefix + profileNames[ n ] );
        source.fromDirectory = true;
        m_sources.push_back( source );
        RefreshSource( m_sources.back() );
        changed = true;
    }
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    // the entries that came from the directory are found again below
    for ( size_t i=m_sources.size(); i>0; --i )
        if ( m_sources[ i-1 ].fromDirectory )
            m_sources.erase( m_sources.begin() + ( i-1 ) );

    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        const STokenSource& source = m_sources[ i ];
        if ( source.label.IsNULLOrEmpty() )
        {
            problem = "an entry of the bearer token set has no label";
            return false;
        }
        if ( source.tokenFile.IsNULLOrEmpty() )
        {
            problem = "the entry \"" + source.label + "\" of the bearer token set has no token file";
            return false;
        }
        if ( !m_tokenSetDir.IsNULLOrEmpty() && source.label.StartsWith( DirectoryLabelPrefix ) )
        {
            problem = "the label \"" + source.label + "\" starts with \"" + DirectoryLabelPrefix + "\", which the labels of the token set directory have";
            return false;
        }
        for ( size_t n=0; n<i; ++n )
        {
            if ( m_sources[ n ].label == source.label )
            {
                problem = "the label \"" + source.label + "\" is used by two entries of the bearer token set";
                return false;
            }
        }
    }
    if ( m_sources.empty() && m_tokenSetDir.IsNULLOrEmpty() )
    {
        problem = "a bearer token set needs entries or a token set directory";
        return false;
    }
    if ( !m_tokenSetDir.IsNULLOrEmpty() && !CORE::DirExists( m_tokenSetDir ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: The token set directory \"" << m_tokenSetDir << "\" does not exist yet" );

    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        m_sources[ i ].statKnown = false;
        m_sources[ i ].state = TOKENSTATE_UNREAD;
    }
    RefreshAll();
    RescanDirectory();
    // the first request checks again: what changed since now is not held back by an interval
    m_hasFileCheck = false;
    m_hasDirectoryScan = false;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "McpBearerSetAuthenticator: " << GetActiveEntryCount() << " of " << GetEntryCount() << " entries hold a token" );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMcpBearerSetAuthenticator::FindMatch( const UInt8* givenDigest )
{GUCEF_TRACE;

    // every entry is compared, whether an earlier one matched or not, and an entry without a token as well
    Int32 matched = -1;
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        const STokenSource& source = m_sources[ i ];
        ++m_digestComparisons;
        const bool equal = CORE::CSha256::ConstantTimeEquals( givenDigest, source.digest, sizeof( source.digest ) );
        if ( equal && source.hasToken && matched < 0 )
            matched = (Int32) i;
    }
    return matched;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::Authenticate( const CHttpRequestData& request ,
                                          COM::CMcpPrincipal& principal   ,
                                          CHttpResponseData& challenge    )
{GUCEF_TRACE;

    CORE::CString given;
    if ( !GetBearerToken( request, given, challenge ) )
        return false;

    // the file work is bounded per interval, whatever the number of requests and whatever they present
    const CORE::CIMonotonicClock& clock = GUCEF_NULL != m_clock ? *m_clock : static_cast< const CORE::CIMonotonicClock& >( CORE::CSystemMonotonicClock::Instance() );
    const UInt64 nowInMs = clock.GetMonotonicTimeInMs();
    if ( IsDue( m_hasFileCheck, m_lastFileCheckInMs, nowInMs ) )
    {
        m_hasFileCheck = true;
        m_lastFileCheckInMs = nowInMs;
        ++m_fileChecks;
        RefreshAll();
    }

    UInt8 givenDigest[ 32 ];
    CORE::CSha256::Hash( given.C_String(), ( given.ByteSize() > 0 ? given.ByteSize() - 1 : 0 ), givenDigest );
    Int32 matched = FindMatch( givenDigest );
    if ( matched < 0 && !m_tokenSetDir.IsNULLOrEmpty() && IsDue( m_hasDirectoryScan, m_lastDirectoryScanInMs, nowInMs ) )
    {
        m_hasDirectoryScan = true;
        m_lastDirectoryScanInMs = nowInMs;
        ++m_directoryScans;
        if ( RescanDirectory() )
            matched = FindMatch( givenDigest );
    }
    ::memset( givenDigest, 0, sizeof( givenDigest ) );

    if ( matched < 0 )
    {
        challenge.statusCode = 401;
        challenge.otherHeaders[ "WWW-Authenticate" ] = "Bearer error=\"invalid_token\"";
        return false;
    }

    const STokenSource& source = m_sources[ matched ];
    principal.subject = "bearer:" + source.label;
    principal.isAuthenticated = true;
    principal.scopes = source.scopes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    cfg.SetAttribute( "authenticator", CORE::CVariant( BearerSetAuthenticatorName ) );
    cfg.SetAttribute( "tokenSetDir", CORE::CVariant( m_tokenSetDir ) );
    cfg.DelChild( "tokens" );
    CORE::CDataNode* tokens = GUCEF_NULL;
    for ( size_t i=0; i<m_sources.size(); ++i )
    {
        const STokenSource& source = m_sources[ i ];
        if ( source.fromDirectory )
            continue;
        if ( GUCEF_NULL == tokens )
            tokens = cfg.AddChild( "tokens", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = tokens->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "label", CORE::CVariant( source.label ) );
        entry->SetAttribute( "tokenFile", CORE::CVariant( source.tokenFile ) );
        CORE::CString scopes;
        for ( size_t n=0; n<source.scopes.size(); ++n )
        {
            if ( n > 0 )
                scopes += ',';
            scopes += source.scopes[ n ];
        }
        entry->SetAttribute( "scopes", CORE::CVariant( scopes ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpBearerSetAuthenticator::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_tokenSetDir = cfg.GetAttributeValueOrChildValueByName( "tokenSetDir" ).AsString( m_tokenSetDir, true );

    // an entry that is not complete is kept as it is, so that Prepare() refuses it with the reason
    const CORE::CDataNode* tokens = cfg.FindChild( "tokens" );
    if ( GUCEF_NULL != tokens )
    {
        m_sources.clear();
        for ( CORE::CDataNode::const_iterator i = tokens->ConstBegin(); i != tokens->ConstEnd(); ++i )
        {
            const CORE::CDataNode& entry = *(*i);
            CORE::CString::StringVector scopes;
            entry.GetStringListByName( "scopes", scopes );
            AddEntry( entry.GetAttributeValueOrChildValueByName( "label" ).AsString( CORE::CString::Empty, true )     ,
                      entry.GetAttributeValueOrChildValueByName( "tokenFile" ).AsString( CORE::CString::Empty, true )  ,
                      scopes                                                                                           );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
