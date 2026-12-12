/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#include <string>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_HttpJson.h"
#include "gucefChatHub_CMatrixBackend.h"
#include "gucefChatHub_CMatrixWiper.h"
#include "gucefChatHub_CScopedChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CMatrixEventIndex::MaxPerAccount = 2000;
const UInt32 CMatrixEventIndex::MaxOwnPerAccount = 5000;
const UInt32 CMatrixEventIndex::MaxEntries = 20000;
const UInt32 CMatrixEventIndex::SaveIntervalSecs = 10;

static const UInt32 MaxRateLimitRetries = 8;
static const UInt32 MaxRateLimitWaitInMs = 10000;
/** rounds of DELETE .../media: each deletes up to MediaBatch; a family account never comes near */
static const UInt32 MaxMediaRounds = 200;
static const UInt32 MediaBatch = 100;
/** per room: the newest events of the user that are redacted */
static const UInt32 MaxRedactionsPerRoom = 100000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowUnixSecs( void )
{
    return (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    return value.IsInitialized() ? value.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static bool
IsCleanId( const CORE::CString& id )
{
    const std::string text = id.STL_String();
    return std::string::npos == text.find_first_of( "\t\r\n" );
}

/*-------------------------------------------------------------------------*/

static std::string
LowerAscii( const std::string& text )
{
    std::string result( text );
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CMatrixEventIndex                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

CMatrixEventIndex::CMatrixEventIndex( const CORE::CString& path )
    : m_lock()
    , m_path( path )
    , m_entries()
    , m_volatileEntries()
    , m_volatile()
    , m_accountScope()
    , m_dirty( false )
    , m_savedAtUnixSecs( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMatrixEventIndex::~CMatrixEventIndex()
{GUCEF_TRACE;

    Flush();
}

/*-------------------------------------------------------------------------*/

bool
CMatrixEventIndex::Load( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
    if ( m_path.IsNULLOrEmpty() || !CORE::FileExists( m_path ) )
        return true;
    CORE::CString text;
    if ( !CORE::LoadTextFileAsString( m_path, text ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Cannot read the index of posted messages " + m_path );
        return false;
    }
    const std::string all = text.STL_String();
    size_t start = 0;
    while ( start < all.size() )
    {
        size_t end = all.find( '\n', start );
        if ( std::string::npos == end )
            end = all.size();
        const std::string line = all.substr( start, end - start );
        start = end + 1;
        std::vector< std::string > fields;
        size_t from = 0;
        while ( true )
        {
            const size_t tab = line.find( '\t', from );
            fields.push_back( line.substr( from, std::string::npos == tab ? std::string::npos : tab - from ) );
            if ( std::string::npos == tab )
                break;
            from = tab + 1;
        }
        if ( fields.size() != 6 || fields[ 0 ].empty() || fields[ 2 ].empty() || fields[ 3 ].empty() )
            continue;
        SMatrixPostedEvent entry;
        entry.account = CORE::CString( fields[ 0 ] );
        entry.bot = CORE::CString( fields[ 1 ] );
        entry.roomId = CORE::CString( fields[ 2 ] );
        entry.eventId = CORE::CString( fields[ 3 ] );
        entry.mediaUri = CORE::CString( fields[ 4 ] );
        entry.atUnixSecs = CORE::StringToUInt64( CORE::CString( fields[ 5 ] ), 0 );
        m_entries.push_back( entry );
    }
    m_dirty = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixEventIndex::TrimLocked( const CORE::CString& account )
{
    UInt32 ofAccount = 0;
    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( m_entries[ i ].account == account )
            ++ofAccount;
    for ( TMatrixPostedEventVector::iterator i = m_entries.begin(); i != m_entries.end() && ofAccount > MaxPerAccount; )
    {
        if ( (*i).account == account )
        {
            i = m_entries.erase( i );
            --ofAccount;
        }
        else
        {
            ++i;
        }
    }
    if ( m_entries.size() > MaxEntries )
        m_entries.erase( m_entries.begin(), m_entries.begin() + ( m_entries.size() - MaxEntries ) );
}

/*-------------------------------------------------------------------------*/

void
CMatrixEventIndex::Record( const SMatrixPostedEvent& entry )
{GUCEF_TRACE;

    if ( entry.account.IsNULLOrEmpty() || entry.roomId.IsNULLOrEmpty() || entry.eventId.IsNULLOrEmpty() ||
         !IsCleanId( entry.account ) || !IsCleanId( entry.bot ) || !IsCleanId( entry.roomId ) || !IsCleanId( entry.eventId ) || !IsCleanId( entry.mediaUri ) )
        return;
    const bool inMemoryOnly = IsVolatileAccount( entry.account );
    MT::CScopeMutex lock( m_lock );
    SMatrixPostedEvent added( entry );
    if ( 0 == added.atUnixSecs )
        added.atUnixSecs = NowUnixSecs();
    if ( inMemoryOnly )
    {
        added.ownMessage = false;
        m_volatileEntries.push_back( added );
        // the messages of the account itself have a limit of their own
        UInt32 ofAccount = 0;
        for ( size_t i=0; i<m_volatileEntries.size(); ++i )
            if ( m_volatileEntries[ i ].account == added.account && !m_volatileEntries[ i ].ownMessage )
                ++ofAccount;
        for ( TMatrixPostedEventVector::iterator i = m_volatileEntries.begin(); i != m_volatileEntries.end() && ofAccount > MaxPerAccount; )
        {
            if ( (*i).account == added.account && !(*i).ownMessage )
            {
                i = m_volatileEntries.erase( i );
                --ofAccount;
            }
            else
            {
                ++i;
            }
        }
        return;
    }
    m_entries.push_back( added );
    TrimLocked( added.account );
    m_dirty = true;
    if ( NowUnixSecs() >= m_savedAtUnixSecs + SaveIntervalSecs )
        SaveLocked();
}

/*-------------------------------------------------------------------------*/

TMatrixPostedEventVector
CMatrixEventIndex::EntriesOf( const CORE::CString& account ) const
{GUCEF_TRACE;

    TMatrixPostedEventVector result;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( m_entries[ i ].account == account )
            result.push_back( m_entries[ i ] );
    for ( size_t i=0; i<m_volatileEntries.size(); ++i )
        if ( m_volatileEntries[ i ].account == account && !m_volatileEntries[ i ].ownMessage )
            result.push_back( m_volatileEntries[ i ] );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CMatrixEventIndex::SetVolatileAccounts( const TVolatileAccountsPtr& accounts )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_volatile = accounts;
}

/*-------------------------------------------------------------------------*/

void
CMatrixEventIndex::SetAccountScope( const CORE::CString& scope )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_accountScope = scope;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixEventIndex::IsVolatileAccount( const CORE::CString& account ) const
{GUCEF_TRACE;

    TVolatileAccountsPtr accounts;
    CORE::CString scope;
    {
        MT::CScopeMutex lock( m_lock );
        accounts = m_volatile;
        scope = m_accountScope;
    }
    return !accounts.IsNULL() && accounts->IsVolatile( ScopedAccountId( scope, account ) );
}

/*-------------------------------------------------------------------------*/

void
CMatrixEventIndex::RecordOwn( const CORE::CString& account, const CORE::CString& roomId, const CORE::CString& eventId )
{GUCEF_TRACE;

    if ( account.IsNULLOrEmpty() || roomId.IsNULLOrEmpty() || eventId.IsNULLOrEmpty() ||
         !IsCleanId( account ) || !IsCleanId( roomId ) || !IsCleanId( eventId ) || !IsVolatileAccount( account ) )
        return;
    MT::CScopeMutex lock( m_lock );
    UInt32 own = 0;
    for ( size_t i=0; i<m_volatileEntries.size(); ++i )
    {
        const SMatrixPostedEvent& known = m_volatileEntries[ i ];
        if ( !known.ownMessage || known.account != account )
            continue;
        if ( known.roomId == roomId && known.eventId == eventId )
            return;
        ++own;
    }
    if ( own >= MaxOwnPerAccount )
    {
        for ( TMatrixPostedEventVector::iterator i = m_volatileEntries.begin(); i != m_volatileEntries.end(); ++i )
        {
            if ( (*i).ownMessage && (*i).account == account )
            {
                m_volatileEntries.erase( i );
                break;
            }
        }
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: An account in volatile mode said more than " + CORE::UInt32ToString( MaxOwnPerAccount ) +
                           " things: its oldest message will not be redacted" );
    }
    SMatrixPostedEvent entry;
    entry.account = account;
    entry.roomId = roomId;
    entry.eventId = eventId;
    entry.atUnixSecs = NowUnixSecs();
    entry.ownMessage = true;
    m_volatileEntries.push_back( entry );
}

/*-------------------------------------------------------------------------*/

TMatrixPostedEventVector
CMatrixEventIndex::VolatileEntriesOf( const CORE::CString& account, bool ownMessages ) const
{GUCEF_TRACE;

    TMatrixPostedEventVector result;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_volatileEntries.size(); ++i )
        if ( m_volatileEntries[ i ].account == account && m_volatileEntries[ i ].ownMessage == ownMessages )
            result.push_back( m_volatileEntries[ i ] );
    return result;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatrixEventIndex::RemoveOwn( const CORE::CString& account )
{GUCEF_TRACE;

    UInt32 removed = 0;
    MT::CScopeMutex lock( m_lock );
    for ( TMatrixPostedEventVector::iterator i = m_volatileEntries.begin(); i != m_volatileEntries.end(); )
    {
        if ( (*i).ownMessage && (*i).account == account )
        {
            i = m_volatileEntries.erase( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatrixEventIndex::Remove( const TMatrixPostedEventVector& entries )
{GUCEF_TRACE;

    std::set< std::pair< CORE::CString, CORE::CString > > gone;
    for ( size_t i=0; i<entries.size(); ++i )
        gone.insert( std::make_pair( entries[ i ].roomId, entries[ i ].eventId ) );
    UInt32 removed = 0;
    MT::CScopeMutex lock( m_lock );
    for ( TMatrixPostedEventVector::iterator i = m_entries.begin(); i != m_entries.end(); )
    {
        if ( gone.end() != gone.find( std::make_pair( (*i).roomId, (*i).eventId ) ) )
        {
            i = m_entries.erase( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    if ( removed > 0 )
        m_dirty = true;
    for ( TMatrixPostedEventVector::iterator i = m_volatileEntries.begin(); i != m_volatileEntries.end(); )
    {
        if ( !(*i).ownMessage && gone.end() != gone.find( std::make_pair( (*i).roomId, (*i).eventId ) ) )
        {
            i = m_volatileEntries.erase( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatrixEventIndex::RemoveRooms( const CORE::CString& account, const std::set< CORE::CString >& roomIds )
{GUCEF_TRACE;

    UInt32 removed = 0;
    MT::CScopeMutex lock( m_lock );
    for ( TMatrixPostedEventVector::iterator i = m_entries.begin(); i != m_entries.end(); )
    {
        if ( (*i).account == account && roomIds.end() != roomIds.find( (*i).roomId ) )
        {
            i = m_entries.erase( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    if ( removed > 0 )
        m_dirty = true;
    for ( TMatrixPostedEventVector::iterator i = m_volatileEntries.begin(); i != m_volatileEntries.end(); )
    {
        if ( (*i).account == account && roomIds.end() != roomIds.find( (*i).roomId ) )
        {
            i = m_volatileEntries.erase( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatrixEventIndex::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

bool
CMatrixEventIndex::Flush( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_dirty )
        return true;
    return SaveLocked();
}

/*-------------------------------------------------------------------------*/

bool
CMatrixEventIndex::SaveLocked( void )
{
    m_savedAtUnixSecs = NowUnixSecs();
    if ( m_path.IsNULLOrEmpty() )
    {
        m_dirty = false;
        return true;
    }
    std::string text;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        const SMatrixPostedEvent& e = m_entries[ i ];
        text += e.account.STL_String() + "\t" + e.bot.STL_String() + "\t" + e.roomId.STL_String() + "\t" + e.eventId.STL_String() + "\t" +
                e.mediaUri.STL_String() + "\t" + CORE::UInt64ToString( e.atUnixSecs ).STL_String() + "\n";
    }
    // the directory first: the file is never readable by others, also not while it is new
    const CORE::CString directory = CORE::StripFilename( m_path );
    if ( !directory.IsNULLOrEmpty() && ( !CORE::CreateDirs( directory ) || !CORE::SetOwnerOnlyAccess( directory ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Cannot restrict the directory of the index of posted messages " + directory );
        return false;
    }
    if ( !CORE::WriteFileAtomically( m_path, text.data(), (UInt32) text.size() ) || !CORE::SetOwnerOnlyAccess( m_path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Cannot write the index of posted messages " + m_path );
        return false;
    }
    m_dirty = false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CMatrixWiper                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

SMatrixWipeSettings::SMatrixWipeSettings( void )
    : homeserverUrl()
    , serverName()
    , adminAccount()
    , adminPassword()
    , requestTimeoutInMs( 20000 )
    , statusTimeoutInMs( 600000 )
    , statusPollInMs( 2000 )
{
}

/*-------------------------------------------------------------------------*/

CMatrixWiper::CMatrixWiper( const SMatrixWipeSettings& settings, CMatrixEventIndex* index )
    : m_settings( settings )
    , m_index( index )
    , m_lock()
    , m_adminToken()
    , m_stop( false )
{GUCEF_TRACE;

    std::string url = m_settings.homeserverUrl.STL_String();
    while ( !url.empty() && '/' == url[ url.size() - 1 ] )
        url.erase( url.size() - 1 );
    m_settings.homeserverUrl = url;
}

/*-------------------------------------------------------------------------*/

CMatrixWiper::~CMatrixWiper()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::IsEnabled( void ) const
{
    return !m_settings.homeserverUrl.IsNULLOrEmpty() && !m_settings.serverName.IsNULLOrEmpty() &&
           !m_settings.adminAccount.IsNULLOrEmpty() && !m_settings.adminPassword.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CMatrixEventIndex*
CMatrixWiper::GetIndex( void ) const
{
    return m_index;
}

/*-------------------------------------------------------------------------*/

const SMatrixWipeSettings&
CMatrixWiper::GetSettings( void ) const
{
    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::RequestStop( void )
{
    MT::CScopeMutex lock( m_lock );
    m_stop = true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::Sleep( UInt32 delayInMs )
{
    UInt32 waitedInMs = 0;
    while ( waitedInMs < delayInMs )
    {
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_stop )
                return false;
        }
        MT::ThreadDelay( 50 );
        waitedInMs += 50;
    }
    MT::CScopeMutex lock( m_lock );
    return !m_stop;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixWiper::AdminToken( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_adminToken;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::IsLocalPart( const CORE::CString& accountId )
{
    const std::string id = accountId.STL_String();
    if ( id.empty() || id.size() > 255 )
        return false;
    for ( size_t i=0; i<id.size(); ++i )
    {
        const char c = id[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '=' == c || '-' == c || '/' == c || '+' == c;
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixWiper::LocalMediaIdOf( const CORE::CString& mxcUri, const CORE::CString& serverName )
{
    const std::string uri = mxcUri.STL_String();
    const std::string prefix = "mxc://";
    if ( 0 != uri.compare( 0, prefix.size(), prefix ) )
        return CORE::CString::Empty;
    const std::string rest = uri.substr( prefix.size() );
    const size_t slash = rest.find( '/' );
    if ( std::string::npos == slash || LowerAscii( rest.substr( 0, slash ) ) != LowerAscii( serverName.STL_String() ) )
        return CORE::CString::Empty;
    const std::string media = rest.substr( slash + 1 );
    if ( media.empty() || std::string::npos != media.find( '/' ) )
        return CORE::CString::Empty;
    return CORE::CString( media );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::EnsureAdminToken( CORE::CString& error )
{GUCEF_TRACE;

    if ( !AdminToken().IsNULLOrEmpty() )
        return true;
    if ( !IsEnabled() )
    {
        error = "the server part is not configured";
        return false;
    }
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    body.SetAttribute( "type", CORE::CString( "m.login.password" ) );
    CORE::CDataNode* identifier = body.AddChild( "identifier", GUCEF_DATATYPE_OBJECT );
    identifier->SetAttribute( "type", CORE::CString( "m.id.user" ) );
    identifier->SetAttribute( "user", m_settings.adminAccount );
    body.SetAttribute( "password", m_settings.adminPassword );
    body.SetAttribute( "device_id", CORE::CString( "chathub-wipe" ) );
    body.SetAttribute( "initial_device_display_name", CORE::CString( "gucefChatHub wipe" ) );

    CORE::CDataNode response;
    CORE::CString loginError;
    if ( !AGENTIC::JsonExchange( "POST", m_settings.homeserverUrl + "/_matrix/client/v3/login", CORE::CString::StringMap(), &body,
                                 m_settings.requestTimeoutInMs, response, loginError ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The wipe admin account cannot log in to Matrix: " + loginError );
        error = "the hub cannot log in to the server administration";
        return false;
    }
    const CORE::CString token = TextOf( response, "access_token" );
    if ( token.IsNULLOrEmpty() )
    {
        error = "the hub cannot log in to the server administration";
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    m_adminToken = token;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::AdminExchange( const CORE::CString& method   ,
                             const CORE::CString& path     ,
                             const CORE::CString& jsonBody ,
                             CORE::CDataNode& response     ,
                             CORE::CString& error          ,
                             Int32* status                 )
{GUCEF_TRACE;

    if ( !EnsureAdminToken( error ) )
        return false;
    CORE::CDynamicBuffer body;
    if ( !jsonBody.IsNULLOrEmpty() )
        body.Append( jsonBody.C_String(), jsonBody.ByteSize() - 1 );
    bool loggedInAgain = false;
    UInt32 rateLimited = 0;
    while ( true )
    {
        CORE::CString::StringMap headers;
        headers[ "Authorization" ] = "Bearer " + AdminToken();
        AGENTIC::SHttpReply reply;
        // never to another address: the token stays with the server
        if ( !AGENTIC::HttpExchange( method, m_settings.homeserverUrl + path, headers, jsonBody.IsNULLOrEmpty() ? GUCEF_NULL : &body,
                                     "application/json", m_settings.requestTimeoutInMs, reply, false ) )
        {
            error = "the server did not answer";
            return false;
        }
        if ( GUCEF_NULL != status )
            *status = reply.statusCode;
        CORE::CDataNode root;
        const bool parsed = reply.body.GetDataSize() > 0 &&
                            COM::CJsonRpcEndpoint::ParseJsonText( AGENTIC::BufferAsText( reply.body, reply.body.GetDataSize() ), root );
        if ( 401 == reply.statusCode && !loggedInAgain )
        {
            loggedInAgain = true;
            {
                MT::CScopeMutex lock( m_lock );
                m_adminToken = CORE::CString::Empty;
            }
            if ( !EnsureAdminToken( error ) )
                return false;
            continue;
        }
        if ( 429 == reply.statusCode && rateLimited < MaxRateLimitRetries )
        {
            ++rateLimited;
            UInt32 waitInMs = parsed ? root.GetAttributeValue( "retry_after_ms" ).AsUInt32( 1000 ) : 1000;
            if ( waitInMs > MaxRateLimitWaitInMs )
                waitInMs = MaxRateLimitWaitInMs;
            if ( !Sleep( waitInMs < 100 ? 100 : waitInMs ) )
            {
                error = "the hub is stopping";
                return false;
            }
            continue;
        }
        if ( reply.statusCode < 200 || reply.statusCode > 299 )
        {
            const CORE::CString code = parsed ? TextOf( root, "errcode" ) : CORE::CString::Empty;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Wipe: the server refused " + method + " of an admin request: HTTP " +
                               CORE::Int32ToString( reply.statusCode ) + ( code.IsNULLOrEmpty() ? CORE::CString::Empty : " " + code ) );
            error = 403 == reply.statusCode ? CORE::CString( "the server refused" ) :
                    ( 404 == reply.statusCode ? CORE::CString( "the server does not have it" ) : "the server refused (" + CORE::Int32ToString( reply.statusCode ) + ")" );
            return false;
        }
        response = root;
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::WaitForStatus( const CORE::CString& statusPath, CORE::CDataNode& final, CORE::CString& error )
{GUCEF_TRACE;

    UInt32 waitedInMs = 0;
    while ( true )
    {
        CORE::CDataNode status;
        if ( !AdminExchange( "GET", statusPath, CORE::CString::Empty, status, error ) )
            return false;
        const CORE::CString state = TextOf( status, "status" );
        if ( "complete" == state )
        {
            final = status;
            return true;
        }
        if ( "failed" == state )
        {
            final = status;
            error = "the server could not finish it";
            return false;
        }
        if ( waitedInMs >= m_settings.statusTimeoutInMs )
        {
            error = "the server did not finish it in time";
            return false;
        }
        if ( !Sleep( m_settings.statusPollInMs ) )
        {
            error = "the hub is stopping";
            return false;
        }
        waitedInMs += m_settings.statusPollInMs;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::CheckAccount( const CORE::CString& accountId           ,
                            const CORE::CString::StringVector& botNicks ,
                            CORE::CString& userId                    ,
                            CORE::CString& reason                    )
{GUCEF_TRACE;

    userId = CORE::CString::Empty;
    if ( !IsLocalPart( accountId ) )
    {
        reason = "your account is not one of this server";
        return false;
    }
    const std::string account = accountId.STL_String();
    for ( size_t i=0; i<botNicks.size(); ++i )
    {
        if ( LowerAscii( botNicks[ i ].STL_String() ) == account )
        {
            reason = "the accounts of the bots are not wiped";
            return false;
        }
    }
    if ( LowerAscii( m_settings.adminAccount.STL_String() ) == account )
    {
        reason = "the administration account is not wiped";
        return false;
    }
    const CORE::CString id = "@" + accountId + ":" + m_settings.serverName;
    CORE::CDataNode user;
    CORE::CString error;
    Int32 status = 0;
    if ( !AdminExchange( "GET", "/_synapse/admin/v2/users/" + CMatrixBackend::UrlEncode( id ), CORE::CString::Empty, user, error, &status ) )
    {
        reason = 404 == status ? CORE::CString( "the server does not know your account" ) : error;
        return false;
    }
    if ( user.GetAttributeValue( "admin" ).AsBool( false ) )
    {
        reason = "the accounts of server administrators are not wiped this way";
        return false;
    }
    userId = id;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::FindPrivateChats( const CORE::CString& userId                                               ,
                                const std::vector< std::pair< CORE::CString, IChatBackend* > >& bots      ,
                                std::vector< std::pair< CORE::CString, CORE::CString > >& chats           ,
                                CORE::CString& error                                                      )
{GUCEF_TRACE;

    chats.clear();
    CORE::CDataNode joined;
    if ( !AdminExchange( "GET", "/_synapse/admin/v1/users/" + CMatrixBackend::UrlEncode( userId ) + "/joined_rooms", CORE::CString::Empty, joined, error ) )
        return false;
    const CORE::CDataNode* list = joined.FindChild( "joined_rooms" );
    const CORE::CDataNode* item = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    std::vector< CORE::CString > rooms;
    while ( GUCEF_NULL != item )
    {
        const CORE::CString roomId = item->GetValue().AsString();
        if ( !roomId.IsNULLOrEmpty() )
            rooms.push_back( roomId );
        item = item->GetNext();
    }

    const std::string user = LowerAscii( userId.STL_String() );
    for ( size_t r=0; r<rooms.size(); ++r )
    {
        CORE::CDataNode members;
        CORE::CString memberError;
        if ( !AdminExchange( "GET", "/_synapse/admin/v1/rooms/" + CMatrixBackend::UrlEncode( rooms[ r ] ) + "/members", CORE::CString::Empty, members, memberError ) )
            continue;
        std::vector< std::string > ids;
        const CORE::CDataNode* memberList = members.FindChild( "members" );
        const CORE::CDataNode* member = GUCEF_NULL != memberList ? memberList->GetFirstChild() : GUCEF_NULL;
        while ( GUCEF_NULL != member )
        {
            ids.push_back( LowerAscii( member->GetValue().AsString().STL_String() ) );
            member = member->GetNext();
        }
        if ( 2 != ids.size() || ( ids[ 0 ] != user && ids[ 1 ] != user ) )
            continue;
        const std::string other = ids[ 0 ] == user ? ids[ 1 ] : ids[ 0 ];
        for ( size_t b=0; b<bots.size(); ++b )
        {
            const std::string botId = "@" + LowerAscii( bots[ b ].first.STL_String() ) + ":" + LowerAscii( m_settings.serverName.STL_String() );
            // a configured room of the bot with only the person in it is not a private chat
            if ( other == botId && GUCEF_NULL != bots[ b ].second && bots[ b ].second->IsPrivateChat( rooms[ r ] ) )
            {
                chats.push_back( std::make_pair( rooms[ r ], bots[ b ].first ) );
                break;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::RemoveBotMessages( const CORE::CString& accountId                                            ,
                                 UInt64 beforeUnixSecs                                                     ,
                                 const std::vector< std::pair< CORE::CString, IChatBackend* > >& bots      ,
                                 const std::set< CORE::CString >& skipRooms                                ,
                                 SWipeReport& report                                                       ,
                                 bool volatileOnly                                                         )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_index )
        return;
    const TMatrixPostedEventVector entries = volatileOnly ? m_index->VolatileEntriesOf( accountId, false ) : m_index->EntriesOf( accountId );
    TMatrixPostedEventVector done;
    UInt32 notRedacted = 0;
    UInt32 notDeleted = 0;
    CORE::CString redactReason;
    CORE::CString deleteReason;
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const SMatrixPostedEvent& entry = entries[ i ];
        if ( entry.atUnixSecs > beforeUnixSecs )
            continue;
        bool entryDone = true;

        // the picture: deleted from the media store, also when the room itself is purged
        if ( !entry.mediaUri.IsNULLOrEmpty() )
        {
            const CORE::CString mediaId = LocalMediaIdOf( entry.mediaUri, m_settings.serverName );
            if ( !mediaId.IsNULLOrEmpty() )
            {
                CORE::CDataNode response;
                CORE::CString error;
                Int32 status = 0;
                if ( AdminExchange( "DELETE", "/_synapse/admin/v1/media/" + CMatrixBackend::UrlEncode( m_settings.serverName ) + "/" +
                                    CMatrixBackend::UrlEncode( mediaId ), CORE::CString::Empty, response, error, &status ) )
                {
                    report.images += response.GetAttributeValue( "total" ).AsUInt32( 1 );
                }
                else
                if ( 404 != status )
                {
                    ++notDeleted;
                    deleteReason = error;
                    entryDone = false;
                }
            }
        }

        // the message: redacted by the bot that posted it, unless its room is purged
        if ( skipRooms.end() == skipRooms.find( entry.roomId ) )
        {
            IChatBackend* backend = GUCEF_NULL;
            for ( size_t b=0; b<bots.size(); ++b )
                if ( bots[ b ].first == entry.bot )
                    backend = bots[ b ].second;
            CORE::CString error;
            if ( GUCEF_NULL != backend && backend->RedactOwnEvent( entry.roomId, entry.eventId, error ) )
            {
                ++report.chatEntries;
            }
            else
            {
                ++notRedacted;
                redactReason = GUCEF_NULL == backend ? CORE::CString( "the bot that posted them is not there" ) : error;
                entryDone = false;
            }
        }
        if ( entryDone )
            done.push_back( entry );
    }
    m_index->Remove( done );
    m_index->Flush();
    if ( notRedacted > 0 )
        report.failures.push_back( SWipeFailure( notRedacted, "answer of a bot", "answers of the bots", "could not be removed", redactReason ) );
    if ( notDeleted > 0 )
        report.failures.push_back( SWipeFailure( notDeleted, "picture", "pictures", "could not be deleted", deleteReason ) );
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::DeleteOwnMedia( const CORE::CString& userId, SWipeReport& report )
{GUCEF_TRACE;

    const CORE::CString path = "/_synapse/admin/v1/users/" + CMatrixBackend::UrlEncode( userId ) + "/media?limit=" + CORE::UInt32ToString( MediaBatch );
    for ( UInt32 round=0; round<MaxMediaRounds; ++round )
    {
        CORE::CDataNode response;
        CORE::CString error;
        if ( !AdminExchange( "DELETE", path, CORE::CString::Empty, response, error ) )
        {
            report.failures.push_back( SWipeFailure( 0, "file you sent", "files you sent", "could not all be deleted", error ) );
            return;
        }
        const UInt32 deleted = response.GetAttributeValue( "total" ).AsUInt32( 0 );
        report.images += deleted;
        if ( 0 == deleted )
            return;
    }
    report.failures.push_back( SWipeFailure( 0, "file you sent", "files you sent", "could not all be deleted", "there are too many: send !wipe again" ) );
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::RedactOwnMessages( const CORE::CString& userId, SWipeReport& report )
{GUCEF_TRACE;

    CORE::CDataNode joined;
    CORE::CString error;
    if ( !AdminExchange( "GET", "/_synapse/admin/v1/users/" + CMatrixBackend::UrlEncode( userId ) + "/joined_rooms", CORE::CString::Empty, joined, error ) )
    {
        report.failures.push_back( SWipeFailure( 0, "message of yours", "messages of yours", "could not be removed", error ) );
        return;
    }
    const UInt32 rooms = joined.GetAttributeValue( "total" ).AsUInt32( 0 );
    if ( 0 == rooms )
        return;

    // every room the user is in; redactions of a local user are made as that user
    CORE::CDataNode started;
    if ( !AdminExchange( "POST", "/_synapse/admin/v1/user/" + CMatrixBackend::UrlEncode( userId ) + "/redact",
                         "{\"rooms\":[],\"limit\":" + CORE::UInt32ToString( MaxRedactionsPerRoom ) + "}", started, error ) )
    {
        report.failures.push_back( SWipeFailure( 0, "message of yours", "messages of yours", "could not be removed", error ) );
        return;
    }
    const CORE::CString redactId = TextOf( started, "redact_id" );
    if ( redactId.IsNULLOrEmpty() )
    {
        report.failures.push_back( SWipeFailure( 0, "message of yours", "messages of yours", "could not be removed", "the server did not take the request" ) );
        return;
    }
    CORE::CDataNode final;
    if ( !WaitForStatus( "/_synapse/admin/v1/user/redact_status/" + CMatrixBackend::UrlEncode( redactId ), final, error ) )
    {
        report.failures.push_back( SWipeFailure( 0, "message of yours", "messages of yours", "could not all be removed", error ) );
        return;
    }
    report.ownMessageRooms += rooms;
    const CORE::CDataNode* failed = final.FindChild( "failed_redactions" );
    // a map of event id to reason: the parser keeps text members as attributes, other members as children
    const UInt32 failedCount = GUCEF_NULL != failed ? failed->GetAttCount() + failed->GetNrOfChildNodes() : 0;
    if ( failedCount > 0 )
        report.failures.push_back( SWipeFailure( failedCount, "message of yours", "messages of yours", "could not be removed", "server refused" ) );
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::RedactVolatileOwnMessages( const CORE::CString& accountId, const CORE::CString& userId, SWipeReport& report )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_index )
        return;
    const TMatrixPostedEventVector entries = m_index->VolatileEntriesOf( accountId, true );
    if ( entries.empty() )
        return;

    // a token of the user, for an hour at most and logged out when done: redactions by event id are made as the user
    CORE::CDataNode login;
    CORE::CString error;
    CORE::CString userToken;
    if ( AdminExchange( "POST", "/_synapse/admin/v1/users/" + CMatrixBackend::UrlEncode( userId ) + "/login",
                        "{\"valid_until_ms\":" + CORE::UInt64ToString( ( NowUnixSecs() + 3600 ) * 1000 ) + "}", login, error ) )
        userToken = TextOf( login, "access_token" );
    if ( userToken.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: End of volatile mode: the server gives no token of the user (" +
                           ( error.IsNULLOrEmpty() ? CORE::CString( "none in the answer" ) : error ) + "): the bulk redaction of the admin API is used" );
        RedactOwnInBulk( entries, userId, report );
        m_index->RemoveOwn( accountId );
        return;
    }

    UInt32 notRedacted = 0;
    CORE::CString reason;
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const SMatrixPostedEvent& entry = entries[ i ];
        const CORE::CString path = "/_matrix/client/v3/rooms/" + CMatrixBackend::UrlEncode( entry.roomId ) + "/redact/" + CMatrixBackend::UrlEncode( entry.eventId ) +
                                   "/chathubvolatile" + CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + "x" + CORE::UInt32ToString( (UInt32) i );
        CORE::CString redactError;
        Int32 status = 0;
        if ( UserExchange( userToken, "PUT", path, "{}", redactError, &status ) )
        {
            ++report.chatEntries;
        }
        else
        if ( 404 != status )
        {
            // 404: the event is not there, so there is nothing to remove
            ++notRedacted;
            reason = redactError;
        }
    }
    CORE::CString logoutError;
    if ( !UserExchange( userToken, "POST", "/_matrix/client/v3/logout", "{}", logoutError ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: End of volatile mode: the token of the user could not be logged out (" + logoutError + "): it expires within an hour" );
    userToken.Clear();
    if ( notRedacted > 0 )
        report.failures.push_back( SWipeFailure( notRedacted, "message of yours", "messages of yours", "could not be removed", reason ) );
    m_index->RemoveOwn( accountId );
}

/*-------------------------------------------------------------------------*/

void
CMatrixWiper::RedactOwnInBulk( const TMatrixPostedEventVector& entries, const CORE::CString& userId, SWipeReport& report )
{GUCEF_TRACE;

    std::map< CORE::CString, UInt32 > perRoom;
    for ( size_t i=0; i<entries.size(); ++i )
        ++perRoom[ entries[ i ].roomId ];
    UInt32 notRedacted = 0;
    CORE::CString reason;
    for ( std::map< CORE::CString, UInt32 >::const_iterator r = perRoom.begin(); r != perRoom.end(); ++r )
    {
        // the messages of the account in volatile mode are its latest ones in the room
        CORE::CDataNode started;
        CORE::CString error;
        if ( !AdminExchange( "POST", "/_synapse/admin/v1/user/" + CMatrixBackend::UrlEncode( userId ) + "/redact",
                             "{\"rooms\":[" + CMatrixBackend::JsonString( (*r).first ) + "],\"limit\":" + CORE::UInt32ToString( (*r).second ) + "}", started, error ) )
        {
            notRedacted += (*r).second;
            reason = error;
            continue;
        }
        const CORE::CString redactId = TextOf( started, "redact_id" );
        CORE::CDataNode final;
        if ( redactId.IsNULLOrEmpty() || !WaitForStatus( "/_synapse/admin/v1/user/redact_status/" + CMatrixBackend::UrlEncode( redactId ), final, error ) )
        {
            notRedacted += (*r).second;
            reason = redactId.IsNULLOrEmpty() ? CORE::CString( "the server did not take the request" ) : error;
            continue;
        }
        const CORE::CDataNode* failed = final.FindChild( "failed_redactions" );
        UInt32 failedCount = GUCEF_NULL != failed ? failed->GetAttCount() + failed->GetNrOfChildNodes() : 0;
        if ( failedCount > (*r).second )
            failedCount = (*r).second;
        report.chatEntries += (*r).second - failedCount;
        if ( failedCount > 0 )
        {
            notRedacted += failedCount;
            reason = "server refused";
        }
    }
    if ( notRedacted > 0 )
        report.failures.push_back( SWipeFailure( notRedacted, "message of yours", "messages of yours", "could not be removed", reason ) );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::UserExchange( const CORE::CString& token    ,
                            const CORE::CString& method   ,
                            const CORE::CString& path     ,
                            const CORE::CString& jsonBody ,
                            CORE::CString& error          ,
                            Int32* status                 )
{GUCEF_TRACE;

    CORE::CDynamicBuffer body;
    if ( !jsonBody.IsNULLOrEmpty() )
        body.Append( jsonBody.C_String(), jsonBody.ByteSize() - 1 );
    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + token;
    for ( UInt32 rateLimited=0; ; ++rateLimited )
    {
        AGENTIC::SHttpReply reply;
        // never to another address: the token stays with the server
        if ( !AGENTIC::HttpExchange( method, m_settings.homeserverUrl + path, headers, jsonBody.IsNULLOrEmpty() ? GUCEF_NULL : &body,
                                     "application/json", m_settings.requestTimeoutInMs, reply, false ) )
        {
            error = "the server did not answer";
            return false;
        }
        if ( GUCEF_NULL != status )
            *status = reply.statusCode;
        if ( 429 == reply.statusCode && rateLimited < MaxRateLimitRetries )
        {
            CORE::CDataNode root;
            const bool parsed = reply.body.GetDataSize() > 0 &&
                                COM::CJsonRpcEndpoint::ParseJsonText( AGENTIC::BufferAsText( reply.body, reply.body.GetDataSize() ), root );
            UInt32 waitInMs = parsed ? root.GetAttributeValue( "retry_after_ms" ).AsUInt32( 1000 ) : 1000;
            if ( waitInMs > MaxRateLimitWaitInMs )
                waitInMs = MaxRateLimitWaitInMs;
            if ( !Sleep( waitInMs < 100 ? 100 : waitInMs ) )
            {
                error = "the hub is stopping";
                return false;
            }
            continue;
        }
        if ( reply.statusCode < 200 || reply.statusCode > 299 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Wipe: the server refused " + method + " of a request as the user: HTTP " + CORE::Int32ToString( reply.statusCode ) );
            error = 403 == reply.statusCode ? CORE::CString( "the server refused" ) : "the server refused (" + CORE::Int32ToString( reply.statusCode ) + ")";
            return false;
        }
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMatrixWiper::PurgeRoom( const CORE::CString& roomId, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDataNode started;
    if ( !AdminExchange( "DELETE", "/_synapse/admin/v2/rooms/" + CMatrixBackend::UrlEncode( roomId ), "{\"block\":false,\"purge\":true}", started, error ) )
        return false;
    const CORE::CString deleteId = TextOf( started, "delete_id" );
    if ( deleteId.IsNULLOrEmpty() )
    {
        error = "the server did not take the request";
        return false;
    }
    CORE::CDataNode final;
    return WaitForStatus( "/_synapse/admin/v2/rooms/delete_status/" + CMatrixBackend::UrlEncode( deleteId ), final, error );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
