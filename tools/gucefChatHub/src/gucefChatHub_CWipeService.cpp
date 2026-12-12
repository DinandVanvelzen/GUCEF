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

#include <string.h>
#include <random>
#include <string>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_CMatrixWiper.h"
#include "gucefChatHub_CWipeService.h"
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

static const char* PrivateKeyPrefix = "private:";
static const char* VoiceprintCommand = "!wipe voiceprint";
static const char* ConfirmCommand = "!wipe voiceprint confirm";
/** how long the destructor waits for wipes that still run */
static const UInt32 DestructorWaitInMs = 30000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static std::string
LowerAscii( const std::string& text )
{
    std::string result( text );
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Counted( UInt32 count, const char* one, const char* more )
{
    return CORE::UInt32ToString( count ) + " " + ( 1 == count ? one : more );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Capitalized( const CORE::CString& text )
{
    std::string result = text.STL_String();
    if ( !result.empty() && result[ 0 ] >= 'a' && result[ 0 ] <= 'z' )
        result[ 0 ] = (char) ( result[ 0 ] - 'a' + 'A' );
    return CORE::CString( result );
}

/*-------------------------------------------------------------------------*/

/** " 12 images could not be deleted: server refused." per failure, each with a space in front */
static CORE::CString
FailuresText( const SWipeReport& report )
{
    CORE::CString text;
    for ( size_t i=0; i<report.failures.size(); ++i )
    {
        const SWipeFailure& failure = report.failures[ i ];
        CORE::CString line = failure.count > 0 ? CORE::UInt32ToString( failure.count ) + " " + ( 1 == failure.count ? failure.noun : failure.nounPlural )
                                               : "The " + failure.nounPlural;
        line += " " + failure.problem;
        if ( !failure.reason.IsNULLOrEmpty() )
            line += ": " + failure.reason;
        text += " " + Capitalized( line ) + ".";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

SWipeReport::SWipeReport( void )
    : chatEntries( 0 )
    , ownMessageRooms( 0 )
    , images( 0 )
    , rooms( 0 )
    , savedConversations( 0 )
    , tasks( 0 )
    , voiceprintRemoved( false )
    , voiceprintEnrolled( false )
    , removingThisChat( false )
    , failures()
    , notes()
{
}

/*-------------------------------------------------------------------------*/

bool
SWipeReport::IsEmpty( void ) const
{
    return 0 == chatEntries && 0 == ownMessageRooms && 0 == images && 0 == rooms && 0 == savedConversations && 0 == tasks && !voiceprintRemoved;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FormatWipeReport( const SWipeReport& report )
{GUCEF_TRACE;

    CORE::CString::StringVector parts;
    if ( report.chatEntries > 0 )
        parts.push_back( Counted( report.chatEntries, "chat entry", "chat entries" ) );
    if ( report.ownMessageRooms > 0 )
        parts.push_back( "your messages in " + Counted( report.ownMessageRooms, "room", "rooms" ) );
    if ( report.images > 0 )
        parts.push_back( Counted( report.images, "image", "images" ) );
    if ( report.rooms > 0 )
        parts.push_back( Counted( report.rooms, "room", "rooms" ) );
    if ( report.savedConversations > 0 )
        parts.push_back( Counted( report.savedConversations, "saved conversation", "saved conversations" ) );
    if ( report.tasks > 0 )
        parts.push_back( Counted( report.tasks, "task", "tasks" ) );
    if ( report.voiceprintRemoved )
        parts.push_back( "your voiceprint" );

    CORE::CString text;
    if ( parts.empty() )
    {
        text = report.removingThisChat ? "Nothing else to wipe." : ( report.failures.empty() ? "Nothing to wipe." : "Nothing was wiped." );
    }
    else
    {
        text = "Wiped: ";
        for ( size_t i=0; i<parts.size(); ++i )
            text += ( i > 0 ? ", " : "" ) + parts[ i ];
        text += ".";
    }
    if ( report.voiceprintEnrolled && !report.voiceprintRemoved )
        text += " Not removed: your voiceprint (send !wipe voiceprint to remove it).";
    text += FailuresText( report );
    for ( size_t i=0; i<report.notes.size(); ++i )
        text += " " + report.notes[ i ];
    if ( report.removingThisChat )
        text += " This private chat will be removed now.";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWipeService::CWipeService( const SWipeSettings& settings                    ,
                            const AGENTIC::CIAgentSessionStorePtr& sessions  ,
                            const TSpeakerGatePtr& speaker                   ,
                            CMatrixWiper* matrix                             ,
                            const CORE::CString& threadPoolName              )
    : m_settings( settings )
    , m_volatile()
    , m_volatileSessions( GUCEF_NULL )
    , m_serverParts()
    , m_volatileContexts()
    , m_volatileCheckedAtSecs( 0 )
    , m_sessions( sessions )
    , m_speaker( speaker )
    , m_threadPoolName( threadPoolName )
    , m_participants()
    , m_pendingVoiceprints()
    , m_lock()
    , m_running()
    , m_jobs()
    , m_volatileJobs()
    , m_nextJobId( 1 )
    , m_jobsRunning( 0 )
{GUCEF_TRACE;

    if ( GUCEF_NULL != matrix )
        AddServerPart( CORE::CString::Empty, matrix, matrix->GetIndex() );
}

/*-------------------------------------------------------------------------*/

CWipeService::~CWipeService()
{GUCEF_TRACE;

    // the owner destroys the service only once Stop() said no wipe runs: a wipe that runs uses it
    if ( !Stop( DestructorWaitInMs ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The wipe service is destroyed while a wipe still runs" );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::AddParticipant( IWipeParticipant* participant, const CORE::CString& nick, IChatBackend* backend, const CORE::CString& scope )
{GUCEF_TRACE;

    SParticipant entry;
    entry.participant = participant;
    entry.nick = nick;
    entry.backend = backend;
    entry.scope = scope;
    m_participants.push_back( entry );
}

/*-------------------------------------------------------------------------*/

CWipeService::SServerPart&
CWipeService::ServerPartForScope( const CORE::CString& scope )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_serverParts.size(); ++i )
        if ( m_serverParts[ i ].scope == scope )
            return m_serverParts[ i ];
    SServerPart part;
    part.scope = scope;
    part.matrix = GUCEF_NULL;
    part.index = GUCEF_NULL;
    m_serverParts.push_back( part );
    return m_serverParts.back();
}

/*-------------------------------------------------------------------------*/

void
CWipeService::AddServerPart( const CORE::CString& scope, CMatrixWiper* matrix, CMatrixEventIndex* index )
{GUCEF_TRACE;

    SServerPart& part = ServerPartForScope( scope );
    if ( GUCEF_NULL != matrix )
        part.matrix = matrix;
    if ( GUCEF_NULL != index )
        part.index = index;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::ScopeOf( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    CORE::CString best;
    CORE::CString raw;
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        const CORE::CString& scope = m_participants[ i ].scope;
        if ( !scope.IsNULLOrEmpty() && scope.Length() > best.Length() && UnscopedAccountId( scope, accountId, raw ) )
            best = scope;
    }
    for ( size_t i=0; i<m_serverParts.size(); ++i )
    {
        const CORE::CString& scope = m_serverParts[ i ].scope;
        if ( !scope.IsNULLOrEmpty() && scope.Length() > best.Length() && UnscopedAccountId( scope, accountId, raw ) )
            best = scope;
    }
    return best;
}

/*-------------------------------------------------------------------------*/

const CWipeService::SServerPart*
CWipeService::ServerPartOf( const CORE::CString& accountId, CORE::CString& rawAccountId ) const
{GUCEF_TRACE;

    const CORE::CString scope = ScopeOf( accountId );
    for ( size_t i=0; i<m_serverParts.size(); ++i )
    {
        if ( m_serverParts[ i ].scope == scope && UnscopedAccountId( scope, accountId, rawAccountId ) )
            return &m_serverParts[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::HasServerWipe( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    CORE::CString raw;
    const SServerPart* part = ServerPartOf( accountId, raw );
    return GUCEF_NULL != part && GUCEF_NULL != part->matrix && part->matrix->IsEnabled();
}

/*-------------------------------------------------------------------------*/

void
CWipeService::BotsOfScope( const CORE::CString& scope, std::vector< std::pair< CORE::CString, IChatBackend* > >& bots, CORE::CString::StringVector& botNicks ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        if ( m_participants[ i ].scope != scope )
            continue;
        bots.push_back( std::make_pair( m_participants[ i ].nick, m_participants[ i ].backend ) );
        botNicks.push_back( m_participants[ i ].nick );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::SessionKeyOf( const CORE::CString& botNick, const CORE::CString& conversationKey )
{
    return botNick + "\n" + conversationKey;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::RoomTurnPrefix( const CORE::CString& scope, const CORE::CString& senderName, const CORE::CString& accountId, bool accountVerified )
{GUCEF_TRACE;

    if ( senderName.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    if ( !accountVerified || accountId.IsNULLOrEmpty() )
        return senderName + " [unverified]: ";
    CORE::CString own = accountId;
    UnscopedAccountId( scope, accountId, own );
    if ( LowerAscii( own.STL_String() ) == LowerAscii( senderName.STL_String() ) )
        return senderName + ": ";
    return senderName + " [" + accountId + "]: ";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::ScopeOfConversation( const CORE::CString& conversationKey ) const
{GUCEF_TRACE;

    CORE::CString best;
    CORE::CString raw;
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        const CORE::CString& scope = m_participants[ i ].scope;
        if ( !scope.IsNULLOrEmpty() && scope.Length() > best.Length() && UnscopedConversationKey( scope, conversationKey, raw ) )
            best = scope;
    }
    for ( size_t i=0; i<m_serverParts.size(); ++i )
    {
        const CORE::CString& scope = m_serverParts[ i ].scope;
        if ( !scope.IsNULLOrEmpty() && scope.Length() > best.Length() && UnscopedConversationKey( scope, conversationKey, raw ) )
            best = scope;
    }
    return best;
}

/*-------------------------------------------------------------------------*/

SWipeSubject
CWipeService::SubjectOf( const CORE::CString& accountId, const CORE::CString& senderName ) const
{GUCEF_TRACE;

    SWipeSubject subject;
    subject.accountId = accountId;
    subject.senderName = senderName;
    subject.privateKey = CORE::CString( PrivateKeyPrefix ) + accountId;
    subject.scope = ScopeOf( accountId );
    subject.roomTurnPrefix = RoomTurnPrefix( subject.scope, senderName, accountId, true );
    return subject;
}

/*-------------------------------------------------------------------------*/

UInt64
CWipeService::NowUnixSecs( void )
{
    return (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::NewCode( void )
{GUCEF_TRACE;

    std::random_device source;
    std::uniform_int_distribution< unsigned int > digits( 0, 999999 );
    std::string code = CORE::UInt32ToString( (UInt32) digits( source ) ).STL_String();
    while ( code.size() < 6 )
        code = "0" + code;
    return CORE::CString( code );
}

/*-------------------------------------------------------------------------*/

/** The text of a message lower case, with one space between the words; empty for a recording */
static std::string
NormalizedText( const SChatMessage& message )
{
    if ( message.hasAudio )
        return std::string();
    std::string text = LowerAscii( TrimWhitespace( message.text.STL_String() ) );
    std::string command;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        const bool space = ' ' == c || '\t' == c;
        if ( space && ( command.empty() || ' ' == command[ command.size() - 1 ] ) )
            continue;
        command += space ? ' ' : c;
    }
    return command;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::CommandOf( const SChatMessage& message )
{GUCEF_TRACE;

    const std::string command = NormalizedText( message );
    if ( "!wipe" == command || "!forgetme" == command )
        return CORE::CString( command );
    if ( 0 == command.compare( 0, 6, "!wipe " ) )
        return CORE::CString( command );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::VolatileCommandOf( const SChatMessage& message )
{GUCEF_TRACE;

    const std::string command = NormalizedText( message );
    if ( "!volatile" == command || 0 == command.compare( 0, 10, "!volatile " ) )
        return CORE::CString( command );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::Reply( IChatBackend& backend, const SChatMessage& to, const CORE::CString& text )
{GUCEF_TRACE;

    if ( backend.IsReady() )
        backend.SendReply( to.replyTarget, to.scope, CHATSCOPE_PRIVATE == to.scope ? CORE::CString::Empty : to.senderName, text, to.accountId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::BotNickOf( const IChatBackend& backend ) const
{
    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( m_participants[ i ].backend == &backend )
            return m_participants[ i ].nick;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::IsRefusedAccount( const CORE::CString& accountId, CORE::CString& reason ) const
{GUCEF_TRACE;

    // the bots and the administration have the same names on every backend: compared without the scope
    CORE::CString unscoped = accountId;
    UnscopedAccountId( ScopeOf( accountId ), accountId, unscoped );
    const std::string account = LowerAscii( unscoped.STL_String() );
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        const std::string nick = LowerAscii( m_participants[ i ].nick.STL_String() );
        if ( account == nick || 0 == account.compare( 0, nick.size() + 2, "@" + nick + ":" ) )
        {
            reason = "The accounts of the bots are not wiped.";
            return true;
        }
    }
    // the administration account of the hub, and that of the server part of every backend
    CORE::CString::StringVector admins;
    admins.push_back( m_settings.adminAccount );
    for ( size_t i=0; i<m_serverParts.size(); ++i )
        if ( GUCEF_NULL != m_serverParts[ i ].matrix )
            admins.push_back( m_serverParts[ i ].matrix->GetSettings().adminAccount );
    for ( size_t i=0; i<admins.size(); ++i )
    {
        const std::string admin = LowerAscii( admins[ i ].STL_String() );
        if ( !admin.empty() && ( account == admin || 0 == account.compare( 0, admin.size() + 2, "@" + admin + ":" ) ) )
        {
            reason = "The administration account is not wiped.";
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::IsRunning( const CORE::CString& accountId ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_running.end() != m_running.find( CORE::CString( LowerAscii( accountId.STL_String() ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::HasRunningWipes( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_jobsRunning > 0;
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::Stop( UInt32 waitInMs )
{GUCEF_TRACE;

    if ( !HasRunningWipes() )
        return true;
    for ( size_t i=0; i<m_serverParts.size(); ++i )
        if ( GUCEF_NULL != m_serverParts[ i ].matrix )
            m_serverParts[ i ].matrix->RequestStop();
    UInt32 waitedInMs = 0;
    while ( waitedInMs < waitInMs )
    {
        if ( !HasRunningWipes() )
            return true;
        MT::ThreadDelay( 50 );
        waitedInMs += 50;
    }
    return !HasRunningWipes();
}

/*-------------------------------------------------------------------------*/

void
CWipeService::Finish( const CORE::CString& accountId )
{
    MT::CScopeMutex lock( m_lock );
    m_running.erase( CORE::CString( LowerAscii( accountId.STL_String() ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::HasVoiceprint( const CORE::CString& accountId )
{GUCEF_TRACE;

    if ( m_speaker.IsNULL() )
        return false;
    SPEECH::CVoiceprint voiceprint;
    return m_speaker->GetStore().Load( SpeakerKeyOf( accountId ), voiceprint );
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::HandleMessage( const SChatMessage& message, IChatBackend& backend )
{GUCEF_TRACE;

    if ( !m_volatile.IsNULL() && m_volatile->IsEnabled() && HandleVolatileMessage( message, backend ) )
        return true;
    if ( !m_settings.enabled )
        return false;
    const CORE::CString command = CommandOf( message );
    const CORE::CString account( LowerAscii( message.accountId.STL_String() ) );
    if ( command.IsNULLOrEmpty() )
    {
        // anything else the person says cancels a request to remove the voiceprint
        if ( !account.IsNULLOrEmpty() && m_pendingVoiceprints.erase( account ) > 0 )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The request of " + account + " to remove a voiceprint is cancelled by another message" );
        // what the account says while its wipe runs would be kept again, from files the wipe has not reached yet
        if ( !account.IsNULLOrEmpty() && message.accountVerified && IsRunning( message.accountId ) )
        {
            if ( CHATSCOPE_PRIVATE == message.scope || message.addressed )
                Reply( backend, message, "I am wiping your data: wait for my report, then ask again." );
            return true;
        }
        return false;
    }

    if ( CHATSCOPE_PRIVATE != message.scope )
    {
        Reply( backend, message, "Ask me for that in a private chat: only there I wipe your data." );
        return true;
    }
    if ( !message.accountVerified || account.IsNULLOrEmpty() )
    {
        Reply( backend, message, "The chat server does not vouch for your account, so I cannot wipe its data." );
        return true;
    }
    CORE::CString reason;
    if ( IsRefusedAccount( message.accountId, reason ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: A wipe of the account " + account + " is refused: " + reason );
        Reply( backend, message, reason );
        return true;
    }
    if ( 0 == command.STL_String().compare( 0, strlen( VoiceprintCommand ), VoiceprintCommand ) )
    {
        HandleVoiceprint( message, backend, command );
        return true;
    }
    m_pendingVoiceprints.erase( account );
    if ( command != "!wipe" && command != "!forgetme" )
    {
        Reply( backend, message, "\"!wipe\" wipes all your data here at once; \"!wipe voiceprint\" removes your voiceprint." );
        return true;
    }
    HandleWipe( message, backend, BotNickOf( backend ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::HandleVoiceprint( const SChatMessage& message, IChatBackend& backend, const CORE::CString& command )
{GUCEF_TRACE;

    const CORE::CString account( LowerAscii( message.accountId.STL_String() ) );
    if ( m_speaker.IsNULL() )
    {
        m_pendingVoiceprints.erase( account );
        Reply( backend, message, "There are no voiceprints here: speaker verification is not set up." );
        return;
    }
    if ( command == VoiceprintCommand )
    {
        if ( !HasVoiceprint( message.accountId ) )
        {
            m_pendingVoiceprints.erase( account );
            Reply( backend, message, "You have no voiceprint enrolled." );
            return;
        }
        SPendingVoiceprint pending;
        pending.code = NewCode();
        pending.expiresAtUnixSecs = NowUnixSecs() + m_settings.confirmSeconds;
        m_pendingVoiceprints[ account ] = pending;
        Reply( backend, message, "This removes your voiceprint: tools that need your voice will not work for you until you enrol again. To remove it, send "
               "!wipe voiceprint confirm " + pending.code + " within " + CORE::UInt32ToString( m_settings.confirmSeconds ) + " seconds; anything else cancels." );
        return;
    }
    const std::string text = command.STL_String();
    if ( 0 != text.compare( 0, strlen( ConfirmCommand ), ConfirmCommand ) )
    {
        m_pendingVoiceprints.erase( account );
        Reply( backend, message, "Send \"!wipe voiceprint\" to remove your voiceprint." );
        return;
    }
    const CORE::CString code( TrimWhitespace( text.substr( strlen( ConfirmCommand ) ) ) );
    std::map< CORE::CString, SPendingVoiceprint >::iterator i = m_pendingVoiceprints.find( account );
    if ( i == m_pendingVoiceprints.end() )
    {
        Reply( backend, message, "There is no request to remove your voiceprint: send !wipe voiceprint first." );
        return;
    }
    const SPendingVoiceprint pending = (*i).second;
    m_pendingVoiceprints.erase( i );
    if ( NowUnixSecs() > pending.expiresAtUnixSecs )
    {
        Reply( backend, message, "That code has expired, nothing is removed: send !wipe voiceprint again." );
        return;
    }
    if ( code.IsNULLOrEmpty() || code != pending.code )
    {
        Reply( backend, message, "That is not the code, nothing is removed: send !wipe voiceprint to start again." );
        return;
    }
    SWipeReport report;
    const CORE::CString speakerId = SpeakerKeyOf( message.accountId );
    if ( m_speaker->GetStore().Remove( speakerId ) )
    {
        report.voiceprintRemoved = true;
        m_speaker->GetWindows().Close( speakerId );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The voiceprint of " + account + " is removed at their request" );
    }
    else
    {
        report.voiceprintEnrolled = HasVoiceprint( message.accountId );
        report.failures.push_back( SWipeFailure( 0, "voiceprint", "voiceprint", "could not be removed", "the store refused" ) );
    }
    Reply( backend, message, FormatWipeReport( report ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CWipeService::RemoveTurnsOf( AGENTIC::TChatMessageVector& history, const CORE::CString& prefix )
{GUCEF_TRACE;

    const std::string start = prefix.STL_String();
    if ( start.empty() )
        return 0;
    UInt32 removed = 0;
    AGENTIC::TChatMessageVector kept;
    size_t i = 0;
    while ( i < history.size() )
    {
        const AGENTIC::CChatMessage& turn = history[ i ];
        bool ofPerson = false;
        if ( AGENTIC::CChatMessage::RoleUser == turn.role )
        {
            const std::string content = turn.content.STL_String();
            size_t lineStart = 0;
            while ( lineStart <= content.size() && !ofPerson )
            {
                ofPerson = 0 == content.compare( lineStart, start.size(), start );
                const size_t lineEnd = content.find( '\n', lineStart );
                if ( std::string::npos == lineEnd )
                    break;
                lineStart = lineEnd + 1;
            }
        }
        if ( !ofPerson )
        {
            kept.push_back( turn );
            ++i;
            continue;
        }
        // the turn, and the answers to it
        ++removed;
        ++i;
        while ( i < history.size() && AGENTIC::CChatMessage::RoleUser != history[ i ].role )
        {
            ++removed;
            ++i;
        }
    }
    if ( 0 == removed )
        return 0;

    AGENTIC::TChatMessageVector joined;
    for ( size_t k=0; k<kept.size(); ++k )
    {
        if ( !joined.empty() && AGENTIC::CChatMessage::RoleUser == kept[ k ].role && AGENTIC::CChatMessage::RoleUser == joined.back().role )
            joined.back().content += "\n" + kept[ k ].content;
        else
            joined.push_back( kept[ k ] );
    }
    while ( !joined.empty() && AGENTIC::CChatMessage::RoleUser != joined.front().role )
        joined.erase( joined.begin() );
    history.swap( joined );
    return removed;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::ForgetInMemory( const SWipeSubject& subject, SWipeReport& report, std::map< CORE::CString, UInt32 >& removedTurns )
{GUCEF_TRACE;

    // the bots of the backend of the account: those of another backend never had it
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        if ( GUCEF_NULL != m_participants[ i ].participant && m_participants[ i ].scope == subject.scope )
            m_participants[ i ].participant->ForgetAccount( subject, removedTurns, report );
    }
    if ( GUCEF_NULL != m_volatileSessions )
        m_volatileSessions->DropAccount( subject.accountId );
    CORE::CString rawAccount;
    const SServerPart* part = ServerPartOf( subject.accountId, rawAccount );
    if ( GUCEF_NULL != part && GUCEF_NULL != part->index )
        part->index->RemoveOwn( rawAccount );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::ForgetInStore( const SWipeSubject& subject, SWipeReport& report, std::map< CORE::CString, UInt32 >& removedTurns )
{GUCEF_TRACE;

    // per conversation of the session store the larger of what the memory and the file held: one is a copy of the other
    if ( m_sessions.IsNULL() )
        return;
    CORE::CString::StringVector keys;
    if ( !m_sessions->ListKeys( keys ) )
        report.failures.push_back( SWipeFailure( 0, "saved conversation", "saved conversations", "could not all be checked", "the store could not be read" ) );
    UInt32 notDeleted = 0;
    for ( size_t k=0; k<keys.size(); ++k )
    {
        const std::string key = keys[ k ].STL_String();
        const size_t newline = key.find( '\n' );
        if ( std::string::npos == newline )
            continue;
        const CORE::CString conversationKey( key.substr( newline + 1 ) );
        // only the conversations of the backend of the account
        if ( ScopeOfConversation( conversationKey ) != subject.scope )
            continue;
        AGENTIC::TChatMessageVector messages;
        if ( conversationKey == subject.privateKey )
        {
            m_sessions->Load( keys[ k ], messages );
            if ( m_sessions->Save( keys[ k ], AGENTIC::TChatMessageVector() ) )
            {
                ++report.savedConversations;
                UInt32& turns = removedTurns[ keys[ k ] ];
                if ( messages.size() > turns )
                    turns = (UInt32) messages.size();
            }
            else
            {
                ++notDeleted;
            }
            continue;
        }
        if ( 0 == conversationKey.STL_String().compare( 0, strlen( PrivateKeyPrefix ), PrivateKeyPrefix ) )
            continue;
        // a room: only the turns of the person go
        if ( !m_sessions->Load( keys[ k ], messages ) )
            continue;
        const UInt32 removed = RemoveTurnsOf( messages, subject.roomTurnPrefix );
        if ( 0 == removed )
            continue;
        if ( m_sessions->Save( keys[ k ], messages ) )
        {
            UInt32& turns = removedTurns[ keys[ k ] ];
            if ( removed > turns )
                turns = removed;
        }
        else
        {
            ++notDeleted;
        }
    }
    if ( notDeleted > 0 )
        report.failures.push_back( SWipeFailure( notDeleted, "saved conversation", "saved conversations", "could not be changed", "the store refused" ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
TurnsIn( const std::map< CORE::CString, UInt32 >& removedTurns )
{
    UInt32 total = 0;
    for ( std::map< CORE::CString, UInt32 >::const_iterator t = removedTurns.begin(); t != removedTurns.end(); ++t )
        total += (*t).second;
    return total;
}

/*-------------------------------------------------------------------------*/

/** The note of a wipe without a server part: what stays where */
static void
AddOutsideNote( const IChatBackend& backend, SWipeReport& report )
{
    if ( backend.SupportsServerWipe() )
        report.notes.push_back( "Removing your messages and pictures from the chat server is not enabled here: they stay on the server." );
    else
    if ( backend.GetSystemName() == "IRC" )
        report.notes.push_back( "The IRC server's own logs are outside the hub." );
    else
        report.notes.push_back( "What the chat server itself keeps is outside the hub." );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::HandleWipe( const SChatMessage& message, IChatBackend& backend, const CORE::CString& botNick )
{GUCEF_TRACE;

    const CORE::CString account( LowerAscii( message.accountId.STL_String() ) );
    UInt32 waitSecs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        // one at a time: a repeat while it runs is ignored
        if ( m_running.end() != m_running.find( account ) )
            return;
        std::map< CORE::CString, UInt64 >::const_iterator w = m_wipedAtSecs.find( account );
        const UInt64 now = NowUnixSecs();
        if ( w != m_wipedAtSecs.end() && now < (*w).second + m_settings.cooldownSeconds )
            waitSecs = (UInt32) ( (*w).second + m_settings.cooldownSeconds - now );
        else
            m_running.insert( account );
    }
    if ( waitSecs > 0 )
    {
        Reply( backend, message, "Your data was wiped a moment ago. Send !wipe again in " + Counted( waitSecs, "second", "seconds" ) + " if you want another wipe." );
        return;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: " + account + " asked " + botNick + " to wipe their data" );

    const SWipeSubject subject = SubjectOf( message.accountId, message.senderName );
    SWipeReport report;
    std::map< CORE::CString, UInt32 > removedTurns;
    ForgetInMemory( subject, report, removedTurns );
    report.voiceprintEnrolled = HasVoiceprint( message.accountId );
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        if ( GUCEF_NULL != m_participants[ i ].backend && m_participants[ i ].scope == subject.scope )
            report.chatEntries += m_participants[ i ].backend->WipeAccountData( message.accountId );
    }

    // the files of the session store and the chat server take a while: a thread of the pool does them
    const bool serverPart = HasServerWipe( message.accountId ) && backend.SupportsServerWipe();
    if ( serverPart || !m_sessions.IsNULL() )
    {
        UInt32 jobId = 0;
        {
            MT::CScopeMutex lock( m_lock );
            jobId = m_nextJobId++;
            SServerJob& job = m_jobs[ jobId ];
            job.subject = subject;
            job.botNick = botNick;
            job.backend = &backend;
            job.replyTarget = message.replyTarget;
            job.startedAtUnixSecs = NowUnixSecs();
            job.serverPart = serverPart;
            job.removedTurns = removedTurns;
            job.report = report;
            ++m_jobsRunning;
        }
        if ( serverPart )
            Reply( backend, message, "Wiping your data. When it is done I say here what was removed." );
        CORE::CASync async( m_threadPoolName );
        async.QueueMemberCallback( this, &CWipeService::RunServerWipe, jobId );
        async.Submit();
        return;
    }

    report.chatEntries += TurnsIn( removedTurns );
    AddOutsideNote( backend, report );
    Reply( backend, message, FormatWipeReport( report ) );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The data of " + account + " is wiped from the memory of the hub" );
    Finish( message.accountId );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::DeliverHubReport( SServerJob& job )
{GUCEF_TRACE;

    // what a bot read from a file of the store while the files were rewritten goes as well
    SWipeReport again;
    std::map< CORE::CString, UInt32 > ignored;
    ForgetInMemory( job.subject, again, ignored );

    AddOutsideNote( *job.backend, job.report );
    if ( job.backend->IsReady() )
        job.backend->SendReply( job.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, FormatWipeReport( job.report ), job.subject.accountId );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The data of " + LowerAscii( job.subject.accountId.STL_String() ) + " is wiped from the hub" );
    MT::CScopeMutex lock( m_lock );
    const CORE::CString account( LowerAscii( job.subject.accountId.STL_String() ) );
    m_running.erase( account );
    m_wipedAtSecs[ account ] = NowUnixSecs();
}

/*-------------------------------------------------------------------------*/

void
CWipeService::Pulse( void )
{GUCEF_TRACE;

    std::vector< SServerJob > reports;
    CORE::CString::StringVector notices;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_hubReports.empty() && m_volatileEndedNotices.empty() )
            return;
        reports.swap( m_hubReports );
        notices.swap( m_volatileEndedNotices );
    }
    for ( size_t i=0; i<notices.size(); ++i )
        NotifyVolatileEnded( notices[ i ] );
    for ( size_t i=0; i<reports.size(); ++i )
        DeliverHubReport( reports[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::RunServerWipe( UInt32 jobId )
{GUCEF_TRACE;

    SServerJob job;
    {
        MT::CScopeMutex lock( m_lock );
        std::map< UInt32, SServerJob >::iterator j = m_jobs.find( jobId );
        if ( j == m_jobs.end() )
        {
            --m_jobsRunning;
            return false;
        }
        job = (*j).second;
        m_jobs.erase( j );
    }
    SWipeReport& report = job.report;

    ForgetInStore( job.subject, report, job.removedTurns );
    report.chatEntries += TurnsIn( job.removedTurns );
    if ( !job.serverPart )
    {
        // the report goes out from the thread that pulses, as the backend may want
        MT::CScopeMutex lock( m_lock );
        m_hubReports.push_back( job );
        --m_jobsRunning;
        return true;
    }

    // the server part of the backend of the account, with the account id that backend knows
    CORE::CString account;
    const SServerPart* part = ServerPartOf( job.subject.accountId, account );
    CMatrixWiper* matrix = GUCEF_NULL != part ? part->matrix : GUCEF_NULL;
    std::vector< std::pair< CORE::CString, IChatBackend* > > bots;
    CORE::CString::StringVector botNicks;
    BotsOfScope( ScopeOf( job.subject.accountId ), bots, botNicks );

    bool removedThisChat = false;
    CORE::CString purgeError;
    std::set< CORE::CString > purged;
    CORE::CString userId;
    CORE::CString reason;
    if ( GUCEF_NULL == matrix )
        reason = "the server part is not set up";
    if ( GUCEF_NULL == matrix || !matrix->CheckAccount( account, botNicks, userId, reason ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Wipe of " + job.subject.accountId + ": the server part is not done: " + reason );
        report.failures.push_back( SWipeFailure( 0, "message and picture on the server", "messages and pictures on the server", "could not be removed", reason ) );
        CORE::CString error;
        job.backend->SendTextNow( job.replyTarget, FormatWipeReport( report ), error );
    }
    else
    {
        std::vector< std::pair< CORE::CString, CORE::CString > > chats;
        CORE::CString error;
        if ( !matrix->FindPrivateChats( userId, bots, chats, error ) )
            report.failures.push_back( SWipeFailure( 0, "private chat with the bots", "private chats with the bots", "could not be found", error ) );
        std::set< CORE::CString > chatRooms;
        bool thisChatFound = false;
        for ( size_t c=0; c<chats.size(); ++c )
        {
            chatRooms.insert( chats[ c ].first );
            if ( chats[ c ].first == job.replyTarget )
                thisChatFound = true;
        }

        matrix->RemoveBotMessages( account, job.startedAtUnixSecs, bots, chatRooms, report );
        matrix->DeleteOwnMedia( userId, report );
        matrix->RedactOwnMessages( userId, report );

        // the other private chats first, this one after the report
        UInt32 notPurged = 0;
        for ( size_t c=0; c<chats.size(); ++c )
        {
            if ( chats[ c ].first == job.replyTarget )
                continue;
            CORE::CString purgeFailure;
            if ( matrix->PurgeRoom( chats[ c ].first, purgeFailure ) )
            {
                ++report.rooms;
                purged.insert( chats[ c ].first );
            }
            else
            {
                ++notPurged;
                purgeError = purgeFailure;
            }
        }
        if ( notPurged > 0 )
            report.failures.push_back( SWipeFailure( notPurged, "private chat with a bot", "private chats with the bots", "could not be removed", purgeError ) );

        report.removingThisChat = thisChatFound;
        if ( !job.backend->SendTextNow( job.replyTarget, FormatWipeReport( report ), error ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The report of a wipe could not be sent: " + error );
        if ( thisChatFound )
        {
            if ( matrix->PurgeRoom( job.replyTarget, purgeError ) )
            {
                removedThisChat = true;
                purged.insert( job.replyTarget );
            }
            else
            {
                job.backend->SendTextNow( job.replyTarget, "This private chat could not be removed: " + purgeError + ". Send !wipe again to try once more.", error );
            }
        }
        if ( GUCEF_NULL != matrix->GetIndex() )
        {
            matrix->GetIndex()->RemoveRooms( account, purged );
            matrix->GetIndex()->Flush();
        }
    }

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The wipe of " + job.subject.accountId + " is done: " + CORE::UInt32ToString( report.chatEntries ) +
                      " chat entries, " + CORE::UInt32ToString( report.images ) + " files, " + CORE::UInt32ToString( report.rooms + ( removedThisChat ? 1 : 0 ) ) +
                      " rooms, " + CORE::UInt32ToString( (UInt32) report.failures.size() ) + " failures" );
    MT::CScopeMutex lock( m_lock );
    const CORE::CString key( LowerAscii( job.subject.accountId.STL_String() ) );
    m_running.erase( key );
    m_wipedAtSecs[ key ] = NowUnixSecs();
    --m_jobsRunning;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      VOLATILE MODE                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWipeService::SetVolatile( const TVolatileAccountsPtr& accounts, CVolatileSessionStore* sessions, CMatrixEventIndex* index )
{GUCEF_TRACE;

    m_volatile = accounts;
    m_volatileSessions = sessions;
    if ( GUCEF_NULL != index )
        AddServerPart( CORE::CString::Empty, GUCEF_NULL, index );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWipeService::VolatileOnText( const IChatBackend& backend, bool serverRemoval, UInt32 idleMinutes )
{GUCEF_TRACE;

    CORE::CString text = "Volatile mode is on for your account. While it is on the hub keeps nothing of you on disk: your conversations with me, "
                         "the background tasks and the list of messages to remove live in the memory of this process only.";
    if ( backend.SupportsServerWipe() )
    {
        if ( serverRemoval )
            text += " When you send !volatile off, " + ( idleMinutes > 0 ? "after " + CORE::UInt32ToString( idleMinutes ) + " minutes without a message from you, " : CORE::CString::Empty ) +
                    "or when the hub shuts down, I redact on the Matrix server your messages in the rooms and chats the bots are in and my answers and pictures for you, "
                    "delete those pictures, and report what was removed. Rooms without a bot of the hub are not seen, so what you say there stays.";
        else
            text += " Removal from the Matrix server is not set up here: your messages and my answers stay on the server.";
        text += "\nWarning: the hub redacts the chat afterwards through the server, but it cannot properly wipe data on disk: the Synapse database, its write-ahead logs, "
                "backups and the media store may keep remnants of redacted content, and copies on federated servers and in your own client history are not covered.";
    }
    else
    {
        text += " What the chat server keeps (" + backend.GetSystemName() + " and its logs) is outside the hub: nothing is removed there, the hub cannot do that.";
    }
    text += "\nVolatile mode itself is in memory only: if the hub restarts it ends, and what you said before the restart is not redacted for you by itself (send !wipe for that). "
            "What was kept before you turned it on stays until you send !wipe. I will not enrol a voiceprint for you while it is on. This does not encrypt memory: the memory of the hub is as safe as the machine it runs on.";
    return text;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::NoteVolatileActivity( const SChatMessage& message, IChatBackend& backend )
{GUCEF_TRACE;

    m_volatile->Touch( message.accountId );
    CORE::CString rawAccount;
    const SServerPart* part = ServerPartOf( message.accountId, rawAccount );
    if ( GUCEF_NULL != part && GUCEF_NULL != part->index && !message.eventId.IsNULLOrEmpty() )
        part->index->RecordOwn( rawAccount, message.replyTarget, message.eventId );
    if ( CHATSCOPE_PRIVATE == message.scope )
    {
        SVolatileContext& context = m_volatileContexts[ CVolatileAccounts::KeyOf( message.accountId ) ];
        context.backend = &backend;
        context.botNick = BotNickOf( backend );
        context.replyTarget = message.replyTarget;
        context.senderName = message.senderName;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::HandleVolatileMessage( const SChatMessage& message, IChatBackend& backend )
{GUCEF_TRACE;

    const CORE::CString command = VolatileCommandOf( message );
    if ( message.accountId.IsNULLOrEmpty() || !message.accountVerified )
    {
        if ( command.IsNULLOrEmpty() )
            return false;
        Reply( backend, message, "The chat server does not vouch for your account, so I cannot change its volatile mode." );
        return true;
    }
    if ( command.IsNULLOrEmpty() )
    {
        if ( !m_volatile->IsVolatile( message.accountId ) )
            return false;
        if ( m_volatile->IsEnding( message.accountId ) )
        {
            // every bot gets the messages of its rooms: only the one that is asked says so
            if ( CHATSCOPE_PRIVATE == message.scope || message.addressed )
                Reply( backend, message, "Your volatile mode is ending: I am removing what it kept. Wait for my report, then ask again." );
            return true;
        }
        NoteVolatileActivity( message, backend );
        return false;
    }
    HandleVolatileCommand( message, backend, command );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::HandleVolatileCommand( const SChatMessage& message, IChatBackend& backend, const CORE::CString& command )
{GUCEF_TRACE;

    if ( CHATSCOPE_PRIVATE != message.scope )
    {
        Reply( backend, message, "Ask me for that in a private chat: volatile mode is set there." );
        return;
    }
    CORE::CString reason;
    if ( IsRefusedAccount( message.accountId, reason ) )
    {
        Reply( backend, message, "Volatile mode is not for this account." );
        return;
    }
    const bool serverRemoval = HasServerWipe( message.accountId ) && backend.SupportsServerWipe();
    const UInt32 idleMinutes = m_volatile->GetIdleSeconds() / 60;
    const bool isOn = m_volatile->IsVolatile( message.accountId );

    if ( m_volatile->IsPinned( message.accountId ) )
    {
        Reply( backend, message, "This account is volatile by the configuration of its chat system: nothing of it is kept on disk, and that cannot be changed here." );
        return;
    }
    if ( isOn && m_volatile->IsEnding( message.accountId ) )
    {
        Reply( backend, message, "Your volatile mode is ending: I am removing what it kept. Wait for my report." );
        return;
    }
    if ( "!volatile" == command || "!volatile status" == command )
    {
        if ( !isOn )
        {
            Reply( backend, message, "Volatile mode is off for your account. !volatile on keeps nothing of you on disk until you send !volatile off." );
            return;
        }
        NoteVolatileActivity( message, backend );
        Reply( backend, message, "Volatile mode is on for your account" + ( idleMinutes > 0 ? ": it ends by itself after " + CORE::UInt32ToString( idleMinutes ) + " minutes without a message from you" : CORE::CString::Empty ) +
               ". !volatile off ends it now and removes what it kept." );
        return;
    }
    if ( "!volatile on" == command )
    {
        if ( isOn )
        {
            NoteVolatileActivity( message, backend );
            Reply( backend, message, "Volatile mode is already on for your account." );
            return;
        }
        if ( !m_volatile->Activate( message.accountId ) )
            return;
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: " + CVolatileAccounts::KeyOf( message.accountId ) + " turned volatile mode on" );
        NoteVolatileActivity( message, backend );
        const CORE::CString scope = ScopeOf( message.accountId );
        for ( size_t i=0; i<m_participants.size(); ++i )
        {
            if ( GUCEF_NULL != m_participants[ i ].participant && m_participants[ i ].scope == scope )
                m_participants[ i ].participant->OnVolatileChanged( message.accountId, true );
            if ( GUCEF_NULL != m_participants[ i ].backend && m_participants[ i ].scope == scope )
                m_participants[ i ].backend->OnAccountVolatileChanged( message.accountId, true );
        }
        Reply( backend, message, VolatileOnText( backend, serverRemoval, idleMinutes ) );
        return;
    }
    if ( "!volatile off" == command )
    {
        if ( !isOn )
        {
            Reply( backend, message, "Volatile mode is not on for your account." );
            return;
        }
        NoteVolatileActivity( message, backend );
        if ( !m_volatile->BeginEnding( message.accountId ) )
            return;
        Reply( backend, message, serverRemoval ? "Ending volatile mode: removing what it kept. When it is done I say here what was removed." : "Ending volatile mode." );
        EndVolatile( message.accountId, VOLATILEEND_REQUESTED, false );
        return;
    }
    Reply( backend, message, "\"!volatile on\" keeps nothing of you on disk, \"!volatile off\" ends it and removes what it kept, \"!volatile\" tells how it is." );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::EndVolatile( const CORE::CString& accountId, EVolatileEnd reason, bool onThisThread )
{GUCEF_TRACE;

    const CORE::CString key = CVolatileAccounts::KeyOf( accountId );
    SVolatileJob job;
    job.accountId = accountId;
    job.reason = reason;
    job.idleSeconds = m_volatile->GetIdleSeconds();
    std::map< CORE::CString, SVolatileContext >::const_iterator c = m_volatileContexts.find( key );
    if ( c != m_volatileContexts.end() )
        job.context = (*c).second;
    {
        MT::CScopeMutex lock( m_lock );
        // no new wipe starts while it ends; a wipe that runs already keeps its own guard, which this does not release
        job.ownsGuard = m_running.insert( key ).second;
    }

    // the memory of the bots first, while the account still counts as volatile: nothing of it reaches the disk meanwhile
    SWipeSubject subject = SubjectOf( accountId, job.context.senderName );
    subject.volatileEnd = true;
    std::map< CORE::CString, UInt32 > removedTurns;
    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( GUCEF_NULL != m_participants[ i ].participant && m_participants[ i ].scope == subject.scope )
            m_participants[ i ].participant->ForgetAccount( subject, removedTurns, job.report );
    if ( GUCEF_NULL != m_volatileSessions )
        m_volatileSessions->DropAccount( accountId );
    for ( std::map< CORE::CString, UInt32 >::const_iterator t = removedTurns.begin(); t != removedTurns.end(); ++t )
        job.memoryEntries += (*t).second;
    m_volatileContexts.erase( key );

    const bool serverPart = HasServerWipe( accountId ) && GUCEF_NULL != job.context.backend && job.context.backend->SupportsServerWipe();
    if ( !serverPart )
    {
        FinishVolatile( job );
        return;
    }
    UInt32 jobId = 0;
    job.onPoolThread = !onThisThread;
    {
        MT::CScopeMutex lock( m_lock );
        jobId = m_nextJobId++;
        m_volatileJobs[ jobId ] = job;
        ++m_jobsRunning;
    }
    if ( onThisThread )
    {
        RunVolatileEnd( jobId );
        return;
    }
    CORE::CASync async( m_threadPoolName );
    async.QueueMemberCallback( this, &CWipeService::RunVolatileEnd, jobId );
    async.Submit();
}

/*-------------------------------------------------------------------------*/

void
CWipeService::FinishVolatile( SVolatileJob& job )
{GUCEF_TRACE;

    // what the index still holds of the account is not reachable: the Matrix part either did it or could not
    CORE::CString rawAccount;
    const SServerPart* part = ServerPartOf( job.accountId, rawAccount );
    if ( GUCEF_NULL != part && GUCEF_NULL != part->index )
    {
        part->index->Remove( part->index->VolatileEntriesOf( rawAccount, false ) );
        part->index->RemoveOwn( rawAccount );
    }
    m_volatile->End( job.accountId );
    // the bots and backends hear it on the thread that pulses
    if ( job.onPoolThread )
    {
        MT::CScopeMutex lock( m_lock );
        m_volatileEndedNotices.push_back( job.accountId );
    }
    else
    {
        NotifyVolatileEnded( job.accountId );
    }

    CORE::CString text = "Volatile mode is off";
    if ( VOLATILEEND_IDLE == job.reason )
        text += " after " + ( 0 == job.idleSeconds % 60 ? Counted( job.idleSeconds / 60, "minute", "minutes" ) : Counted( job.idleSeconds, "second", "seconds" ) ) +
                " without a message from you";
    else
    if ( VOLATILEEND_SHUTDOWN == job.reason )
        text += ": the hub is shutting down";
    text += ".";
    CORE::CString::StringVector parts;
    if ( job.report.chatEntries > 0 )
        parts.push_back( Counted( job.report.chatEntries, "message", "messages" ) + " redacted on the chat server" );
    if ( job.report.images > 0 )
        parts.push_back( Counted( job.report.images, "picture", "pictures" ) + " deleted" );
    if ( job.memoryEntries > 0 )
        parts.push_back( Counted( job.memoryEntries, "chat entry", "chat entries" ) + " forgotten from memory" );
    if ( job.report.tasks > 0 )
        parts.push_back( Counted( job.report.tasks, "task", "tasks" ) + " removed" );
    if ( parts.empty() )
    {
        text += job.report.failures.empty() ? " There was nothing to remove." : " Nothing was removed.";
    }
    else
    {
        text += " Removed: ";
        for ( size_t i=0; i<parts.size(); ++i )
            text += ( i > 0 ? ", " : "" ) + parts[ i ];
        text += ".";
    }
    text += FailuresText( job.report );
    if ( job.context.backend != GUCEF_NULL && !job.context.backend->SupportsServerWipe() )
        text += " What the chat server itself keeps is outside the hub.";

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Volatile mode of " + CVolatileAccounts::KeyOf( job.accountId ) + " ended: " + CORE::UInt32ToString( job.report.chatEntries ) +
                      " messages redacted, " + CORE::UInt32ToString( job.report.images ) + " pictures, " + CORE::UInt32ToString( (UInt32) job.report.failures.size() ) + " failures" );
    if ( GUCEF_NULL != job.context.backend && !job.context.replyTarget.IsNULLOrEmpty() && job.context.backend->IsReady() )
    {
        CORE::CString error;
        if ( job.context.backend->SupportsServerWipe() )
        {
            if ( !job.context.backend->SendTextNow( job.context.replyTarget, text, error ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The report of the end of a volatile mode could not be sent: " + error );
        }
        else
        {
            job.context.backend->SendReply( job.context.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, text, job.accountId );
        }
    }
    if ( job.ownsGuard )
        Finish( job.accountId );
}

/*-------------------------------------------------------------------------*/

void
CWipeService::NotifyVolatileEnded( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString scope = ScopeOf( accountId );
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        if ( m_participants[ i ].scope != scope )
            continue;
        if ( GUCEF_NULL != m_participants[ i ].participant )
            m_participants[ i ].participant->OnVolatileChanged( accountId, false );
        if ( GUCEF_NULL != m_participants[ i ].backend )
            m_participants[ i ].backend->OnAccountVolatileChanged( accountId, false );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWipeService::RunVolatileEnd( UInt32 jobId )
{GUCEF_TRACE;

    SVolatileJob job;
    {
        MT::CScopeMutex lock( m_lock );
        std::map< UInt32, SVolatileJob >::iterator j = m_volatileJobs.find( jobId );
        if ( j == m_volatileJobs.end() )
        {
            --m_jobsRunning;
            return false;
        }
        job = (*j).second;
        m_volatileJobs.erase( j );
    }

    std::vector< std::pair< CORE::CString, IChatBackend* > > bots;
    CORE::CString::StringVector botNicks;
    BotsOfScope( ScopeOf( job.accountId ), bots, botNicks );
    CORE::CString account;
    const SServerPart* part = ServerPartOf( job.accountId, account );
    CMatrixWiper* matrix = GUCEF_NULL != part ? part->matrix : GUCEF_NULL;

    // what the bots posted for the account in volatile mode, and what it said itself
    CORE::CString userId;
    CORE::CString reason = "the server part is not set up";
    if ( GUCEF_NULL != matrix )
        matrix->RemoveBotMessages( account, (UInt64) -1, bots, std::set< CORE::CString >(), job.report, true );
    if ( GUCEF_NULL != matrix && matrix->CheckAccount( account, botNicks, userId, reason ) )
    {
        matrix->RedactVolatileOwnMessages( account, userId, job.report );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: End of volatile mode of " + job.accountId + ": the messages of the account are not redacted: " + reason );
        job.report.failures.push_back( SWipeFailure( 0, "message of yours", "messages of yours", "could not be removed", reason ) );
    }
    FinishVolatile( job );
    MT::CScopeMutex lock( m_lock );
    --m_jobsRunning;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWipeService::PulseVolatile( void )
{GUCEF_TRACE;

    Pulse();
    if ( m_volatile.IsNULL() || !m_volatile->IsEnabled() )
        return;
    const UInt64 now = NowUnixSecs();
    if ( now == m_volatileCheckedAtSecs )
        return;
    m_volatileCheckedAtSecs = now;
    const CORE::CString::StringVector idle = m_volatile->TakeIdle();
    for ( size_t i=0; i<idle.size(); ++i )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Volatile mode of " + CVolatileAccounts::KeyOf( idle[ i ] ) + " ends: idle" );
        EndVolatile( idle[ i ], VOLATILEEND_IDLE, false );
    }
}

/*-------------------------------------------------------------------------*/

void
CWipeService::EndVolatileOnShutdown( UInt32 waitInMs )
{GUCEF_TRACE;

    if ( m_volatile.IsNULL() || !m_volatile->IsEnabled() )
        return;
    const UInt64 deadlineAtSecs = NowUnixSecs() + waitInMs / 1000;
    const CORE::CString::StringVector accounts = m_volatile->List();
    for ( size_t i=0; i<accounts.size(); ++i )
    {
        if ( NowUnixSecs() > deadlineAtSecs )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The hub stops while " + CORE::UInt32ToString( (UInt32) ( accounts.size() - i ) ) +
                               " accounts are still in volatile mode: what they said stays on the chat server" );
            return;
        }
        // an account that is ending is handled by the job that does it
        if ( m_volatile->BeginEnding( accounts[ i ] ) )
            EndVolatile( accounts[ i ], VOLATILEEND_SHUTDOWN, true );
    }
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
