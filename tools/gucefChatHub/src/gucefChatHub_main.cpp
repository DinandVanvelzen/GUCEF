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

#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <fstream>
#include <string>

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECREGISTRY_H
#include "gucefAUDIO_CVoiceCodecRegistry.h"
#define GUCEF_AUDIO_CVOICECODECREGISTRY_H
#endif /* GUCEF_AUDIO_CVOICECODECREGISTRY_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "gucefAGENTIC_CFileAgentSessionStore.h"
#include "gucefAGENTIC_CDelegatedTasks.h"
#include "gucefAGENTIC_CMcpToolProvider.h"
#include "gucefChatHub_CIrcBackend.h"
#include "gucefChatHub_CAudioCallServer.h"
#include "gucefChatHub_CMatrixBackend.h"
#include "gucefChatHub_LlmBot.h"
#include "gucefChatHub_SpeakerSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFChatHub;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* DefaultConfigPath = "/etc/gucef-chat-hub/hub.json";
static const char* ThreadPoolName = "gucefChatHub";
static const UInt32 StopWaitInMs = 5000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
LoadPluginFromModuleDir( const CORE::CString& pluginName )
{
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefChatHub", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefChatHub", true );
}

/*-------------------------------------------------------------------------*/

static bool
EnsureJsonCodec( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;
    LoadPluginFromModuleDir( "dstorepluginJSONPARSER" );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

/** The Opus voice codec, which decodes what people say in a call */
static bool
EnsureOpusCodec( void )
{
    AUDIO::CVoiceCodecRegistry::TRegisteredFactoryPtr factory;
    if ( AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().TryFindFactory( "opus", factory ) )
        return true;
    LoadPluginFromModuleDir( "audiovoicecodecOPUS" );
    return AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().TryFindFactory( "opus", factory );
}

/*-------------------------------------------------------------------------*/

/** The speech backends the configuration names come from plugins: "openai" and "zonos" from speechpluginOPENAI and -ZONOS */
static void
EnsureSpeechPlugin( const CORE::CString& backendName, bool synthesizer )
{
    SPEECH::CSpeechGlobal& speech = *SPEECH::CSpeechGlobal::Instance();
    const bool known = synthesizer ? speech.GetSynthesizerBackendFactory().IsConstructible( backendName )
                                   : speech.GetRecognizerBackendFactory().IsConstructible( backendName );
    if ( !known )
        LoadPluginFromModuleDir( "zonos" == backendName ? "speechpluginZONOS" : "speechpluginOPENAI" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Attribute( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue = CORE::CString::Empty )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    return value.IsInitialized() ? value.AsString( defaultValue ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

/** The value of the environment variable named by the attribute; empty when the attribute or the variable is not set */
static CORE::CString
SecretFromEnv( const CORE::CDataNode& node, const char* name )
{
    const CORE::CString variable = Attribute( node, name );
    return variable.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::GetEnv( variable );
}

/*-------------------------------------------------------------------------*/

static void
SplitList( const CORE::CString& text, CORE::CString::StringVector& items )
{
    items.clear();
    std::string current;
    const std::string all = text.STL_String() + ",";
    for ( size_t i=0; i<all.size(); ++i )
    {
        const char c = all[ i ];
        if ( ',' == c || ' ' == c )
        {
            if ( !current.empty() )
                items.push_back( CORE::CString( current ) );
            current.clear();
        }
        else
        {
            current += c;
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
LoadTtsEngine( const CORE::CDataNode& node, TTtsEngineSettingsVector& engines )
{
    STtsEngineSettings entry;
    entry.engine.backend = "openai";
    entry.engine.LoadConfig( node );
    entry.name = Attribute( node, "name", "default" );
    if ( !entry.engine.baseUrl.IsNULLOrEmpty() )
        engines.push_back( entry );
}

/*-------------------------------------------------------------------------*/

static void
LoadVoiceSettings( const CORE::CDataNode& node, SBotVoiceSettings& voice )
{
    voice.speak = node.GetAttributeValue( "speak" ).AsBool( true );
    voice.voice = Attribute( node, "voice", voice.voice );
    voice.engine = Attribute( node, "engine", voice.engine );
    voice.switchable = node.GetAttributeValue( "switchable" ).AsBool( voice.switchable );
    voice.language = Attribute( node, "language", voice.language );
    voice.english = Attribute( node, "english", voice.english );
    SplitList( Attribute( node, "languages" ), voice.languages );
    voice.greeting = Attribute( node, "greeting", voice.greeting );
    voice.bargeIn = Attribute( node, "bargeIn", voice.bargeIn );
    voice.bargeInInMs = node.GetAttributeValue( "bargeInMs" ).AsUInt32( voice.bargeInInMs );
    voice.endOfTurnInMs = node.GetAttributeValue( "endOfTurnMs" ).AsUInt32( voice.endOfTurnInMs );
    voice.callTranscript = node.GetAttributeValue( "callTranscript" ).AsBool( voice.callTranscript );
    voice.maxCallMinutes = node.GetAttributeValue( "maxCallMinutes" ).AsUInt32( voice.maxCallMinutes );
    voice.callSystemPrompt = Attribute( node, "callSystemPrompt", voice.callSystemPrompt );
}

/*-------------------------------------------------------------------------*/

/**
 *  The MCP servers whose tools bots can use. Only their tools that change nothing are offered, unless the source says
 *  allowChanges
 */
static void
LoadToolSources( const CORE::CDataNode& root, TBotToolSourceVector& sources )
{
    const CORE::CDataNode* list = root.FindChild( "toolSources" );
    const CORE::CDataNode* node = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != node )
    {
        SBotToolSource source;
        source.name = Attribute( *node, "name" );
        COM::CMcpClientSettings settings;
        settings.url = Attribute( *node, "url" );
        // the address of a server that is not meant to stand in the configuration, which is not secret: the first line of a file
        const CORE::CString urlFile = Attribute( *node, "urlFile" );
        if ( settings.url.IsNULLOrEmpty() && !urlFile.IsNULLOrEmpty() )
        {
            std::ifstream in( urlFile.C_String() );
            std::string line;
            if ( in.is_open() && std::getline( in, line ) )
            {
                while ( !line.empty() && ( '\r' == line[ line.size() - 1 ] || ' ' == line[ line.size() - 1 ] ) )
                    line.erase( line.size() - 1 );
                settings.url = line;
            }
        }
        settings.caBundlePath = Attribute( *node, "caFile" );
        settings.tokenFile = Attribute( *node, "tokenFile" );
        settings.tokenFileMode = Attribute( *node, "tokenFileMode", settings.tokenFileMode );
        settings.requestTimeoutMs = node->GetAttributeValue( "timeoutSecs" ).AsUInt32( settings.requestTimeoutMs / 1000 ) * 1000;
        settings.allowPlainHttp = node->GetAttributeValue( "allowPlainHttp" ).AsBool( false );
        // a result with a picture is larger than the default allows
        settings.maxResponseBytes = node->GetAttributeValue( "maxResponseMiB" ).AsUInt32( settings.maxResponseBytes / 1048576 ) * 1048576;
        settings.clientName = "gucefChatHub";
        source.specialist = Attribute( *node, "specialist" );
        const bool untrusted = node->GetAttributeValue( "untrusted" ).AsBool( false );
        const bool allowChanges = node->GetAttributeValue( "allowChanges" ).AsBool( false );
        SplitList( Attribute( *node, "users" ), source.users );
        source.inRooms = node->GetAttributeValue( "rooms" ).AsBool( false );
        source.background = node->GetAttributeValue( "background" ).AsBool( false );
        source.localModelOnly = node->GetAttributeValue( "localModelOnly" ).AsBool( false );
        source.privateResults = node->GetAttributeValue( "privateResults" ).AsBool( false );
        source.needsVoice = node->GetAttributeValue( "needsVoice" ).AsBool( false );
        CORE::CString::StringVector only;
        SplitList( Attribute( *node, "tools" ), only );
        node = node->GetNext();

        CORE::CString problem;
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        if ( source.name.IsNULLOrEmpty() || !settings.IsUsable( problem ) || !client->SetSettings( settings ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" is left out: " +
                               ( problem.IsNULLOrEmpty() ? CORE::CString( "it needs a name and a usable url" ) : problem ) );
            continue;
        }
        // what a web specialist reads is written by strangers, and so are the titles and descriptions of the packs of an asset
        // store (by their sellers): such a source is never given tools that change things
        const bool fromOutside = untrusted || "web" == source.specialist || "assets" == source.specialist;
        if ( allowChanges && fromOutside )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" is left out: "
                               "a source with content from outside cannot have allowChanges" );
            continue;
        }
        // the answer that used such a source is posted where it was asked: in a room others read it
        if ( source.privateResults && source.inRooms )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" is left out: "
                               "a source with privateResults cannot have rooms" );
            continue;
        }
        AGENTIC::CMcpToolProvider* provider = GUCEF_NEW AGENTIC::CMcpToolProvider( client, allowChanges );
        provider->SetOnlyTools( CORE::CString::StringSet( only.begin(), only.end() ) );
        // what a web or asset specialist reads is content from outside, whatever the configuration says
        provider->SetResultsAreUntrusted( fromOutside );
        // the pictures of the asset store are renders of the owner's own assets: they are shown, its text stays content from outside
        provider->SetPicturesAreShown( "assets" == source.specialist );
        source.provider = AGENTIC::CIAgentToolProviderPtr( provider );
        if ( source.users.empty() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" has no users: nobody can use it" );
        if ( source.needsVoice )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" needs a verified voice: it is offered "
                               "only when the \"speaker\" section of the configuration is usable and the caller is enrolled" );
        if ( source.privateResults && source.background )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The tool source \"" + source.name + "\" has privateResults: it does not run in the background" );
            source.background = false;
        }
        sources.push_back( source );
    }
}

/*-------------------------------------------------------------------------*/

/** The background tasks of the hub: the kinds people may start, from "tasks" of the configuration */
struct STaskConfig
{
    std::vector< AGENTIC::CDelegatedTaskKind > kinds;
    CORE::CString::StringVector users;
    UInt32 maxPerPerson;
    CORE::CString stateDir;

    STaskConfig( void ) : kinds(), users(), maxPerPerson( 1 ), stateDir() {}
};

/*-------------------------------------------------------------------------*/

/**
 *  "tasks": the server of run_agent_task (gucefMcpLocalLlm) and per kind of task its profile with the caller token of
 *  that profile. A kind that cannot be reached is left out with a warning
 */
static void
LoadTasks( const CORE::CDataNode& root, STaskConfig& tasks )
{
    const CORE::CDataNode* node = root.FindChild( "tasks" );
    if ( GUCEF_NULL == node )
        return;
    SplitList( Attribute( *node, "users" ), tasks.users );
    tasks.maxPerPerson = node->GetAttributeValue( "maxPerPerson" ).AsUInt32( 1 );
    tasks.stateDir = Attribute( *node, "stateDir" );
    const CORE::CDataNode* kinds = node->FindChild( "kinds" );
    const CORE::CDataNode* kindNode = GUCEF_NULL != kinds ? kinds->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != kindNode )
    {
        AGENTIC::CDelegatedTaskKind kind;
        kind.name = Attribute( *kindNode, "name" );
        kind.use = Attribute( *kindNode, "use" );
        kind.profile = Attribute( *kindNode, "profile" );
        COM::CMcpClientSettings settings;
        settings.url = Attribute( *kindNode, "url", Attribute( *node, "url" ) );
        settings.caBundlePath = Attribute( *kindNode, "caFile", Attribute( *node, "caFile" ) );
        settings.tokenFile = Attribute( *kindNode, "tokenFile" );
        settings.tokenFileMode = Attribute( *kindNode, "tokenFileMode", Attribute( *node, "tokenFileMode", settings.tokenFileMode ) );
        settings.requestTimeoutMs = node->GetAttributeValue( "timeoutSecs" ).AsUInt32( 30 ) * 1000;
        settings.allowPlainHttp = node->GetAttributeValue( "allowPlainHttp" ).AsBool( false );
        settings.clientName = "gucefChatHub";
        kindNode = kindNode->GetNext();

        CORE::CString problem;
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        if ( kind.name.IsNULLOrEmpty() || kind.profile.IsNULLOrEmpty() || !settings.IsUsable( problem ) || !client->SetSettings( settings ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The task kind \"" + kind.name + "\" is left out: " +
                               ( problem.IsNULLOrEmpty() ? CORE::CString( "it needs a name, a profile and a usable url" ) : problem ) );
            continue;
        }
        if ( kind.use.IsNULLOrEmpty() )
            kind.use = "tasks of the profile " + kind.profile;
        kind.client = client;
        tasks.kinds.push_back( kind );
    }
    if ( !tasks.kinds.empty() && tasks.users.empty() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Background tasks are configured without users: nobody can start them" );
}

/*-------------------------------------------------------------------------*/

struct SHubConfig
{
    CORE::CString backend;              /**< "irc" or "matrix" */
    COM::CIrcClientSettings server;     /**< irc */
    CORE::CString operName;             /**< irc */
    CORE::CString operPassword;         /**< irc */
    SMatrixSettings matrix;             /**< matrix */
    SSpeechSettings speech;
    bool callsEnabled;                  /**< matrix: people can call the bots */
    UInt16 callsPort;                   /**< the UDP port of the media of every call */
    CORE::CString callsAddress;         /**< the IPv4 address people reach it at: the node, the router or a VPN address */
    SAudioCallSettings audioCalls;      /**< matrix: the socket a bridge moves the audio of calls over */
    bool audioCallsEnabled;
    UInt32 threads;
    std::vector< SBotSettings > bots;

    SHubConfig( void ) : backend( "irc" ), server(), operName(), operPassword(), matrix(), speech(), callsEnabled( false ), callsPort( 0 ), callsAddress(), audioCalls(), audioCallsEnabled( false ), threads( 8 ), bots() {}
};

/*-------------------------------------------------------------------------*/

/**
 *  Reads the configuration, a JSON file:
 *  {
 *    "backend": "irc",                                  or "matrix"
 *    "server": "ergo.irc.svc.cluster.local", "port": 6697,                       irc
 *    "tlsServerName": "name in the certificate of the server", "caFile": "certificate(s) to trust, PEM",
 *    "operName": "bot", "operPasswordEnv": "NAME_OF_ENV_VAR",
 *    "matrix": { "homeserverUrl": "http://synapse.matrix.svc.cluster.local:8008", "serverName": "chat.example.org",
 *                "syncTimeoutSecs": 10 },                                          matrix
 *    "stt": { "backend": "openai", "baseUrl": "http://speaches.stt.svc.cluster.local:8000/v1",
 *             "model": "Systran/faster-whisper-small", "apiKeyEnv": "NAME_OF_ENV_VAR", "language": "",
 *             "timeoutSecs": 120, "echoTranscript": true },
 *    "ttsEngines": [ { "name": "cluster", "backend": "zonos", "baseUrl": "http://tts.tts.svc.cluster.local:8000/v1", "timeoutSecs": 60 } ],
 *    "calls": { "enabled": true, "udpPort": 30510, "announcedAddress": "192.168.1.20" },             matrix
 *    "audioCalls": { "enabled": true, "port": 30511, "tokenFile": "file with the bearer token", "tokenFileMode": "mounted-secret",
 *                    "accountsVerified": true },                                     matrix: the audio socket, see CAudioCallServer
 *    "toolSources": [ { "name": "ci", "url": "https://192.168.1.20:30791/mcp", "caFile": "PEM", "tokenFile": "file with the bearer token",
 *                       "tokenFileMode": "mounted-secret", "users": "dinand", "rooms": false, "tools": "", "timeoutSecs": 30 },
 *                     { "name": "web", "url": "http://websearch.websearch.svc.cluster.local:38794/mcp", "allowPlainHttp": true,
 *                       "tokenFile": "...", "tokenFileMode": "mounted-secret", "users": "dinand", "specialist": "web",
 *                       "timeoutSecs": 45 },
 *                     { "name": "devices", "url": "http://devicecontrol.devicecontrol.svc.cluster.local:38795/mcp",
 *                       "allowPlainHttp": true, "tokenFile": "...", "tokenFileMode": "mounted-secret", "users": "alice",
 *                       "allowChanges": true, "timeoutSecs": 45 },
 *                     { "name": "images", "url": "http://imagegen.imagegen.svc.cluster.local:38796/mcp",
 *                       "allowPlainHttp": true, "tokenFile": "...", "tokenFileMode": "mounted-secret", "users": "alice",
 *                       "timeoutSecs": 300, "maxResponseMiB": 24, "background": true } ],
 *                       "urlFile": a file (a mounted Secret) whose first line is the url, for a server whose address stays out of this file;
 *                       "localModelOnly": true: offered only to a bot whose model is local (CLlmBot::IsLocalModel());
 *                       "privateResults": true: an answer that used the source is not kept in the conversation, not written as
 *                       call transcript, and its pictures are not shown (see CLlmBot);
 *                       "needsVoice": true: offered only after a recent speaker verification in a call or voice message, never
 *                       for typed text; there is no verifier yet, so such a source is never offered;
 *                       "background": the tools take long: in a private chat or call they run in the background, and the
 *                       person is told when they are done;
 *                       "specialist": "web": the bot gets one tool, an agent that looks things up with the tools of the
 *                       source; "specialist": "assets": the same for the asset store (tools/AssetToolsMcp), whose text is
 *                       content from outside and whose pictures are shown; "untrusted": true: the results hold text from outside, after which no other tools run;
 *                       "allowChanges": true: also the tools that change something (device_command), not for a source
 *                       with content from outside; "maxResponseMiB": the largest response of the server (default 1),
 *                       for results that carry pictures, which are shown in the chat
 *    "tasks": { "url": "https://<node>:8791/mcp", "caFile": "PEM", "tokenFileMode": "mounted-secret", "users": "alice",
 *               "maxPerPerson": 1, "timeoutSecs": 30, "stateDir": "/var/lib/gucef-chat-hub/tasks",
 *               "kinds": [ { "name": "code", "use": "look into or change the code of the GUCEF repository",
 *                            "profile": "chat-code", "tokenFile": "the caller token of the profile" } ] },
 *                       background tasks: run_agent_task of gucefMcpLocalLlm, one kind per profile, for the accounts of
 *                       "users" in private chats and calls of the bots with "tasks": true. The reports come back into
 *                       the private chat; "stateDir" keeps the running tasks across restarts
 *    "sessionsDir": "/var/lib/gucef-chat-hub/sessions",   where conversations are kept across restarts; empty: nowhere
 *    "threads": 8,
 *    "bots": [ { "nick": "qwen", "passwordEnv": "NAME_OF_ENV_VAR", "displayName": "...", "room": "#qwen",
 *                "channels": "#family", "vendor": "llamacpp", "baseUrl": "http://...:8080/v1", "model": "",
 *                "apiKeyEnv": "NAME_OF_ENV_VAR", "effort": "", "maxTokens": 2048, "thinking": false,
 *                "dailyTokens": 0, "maxHistoryTurns": 20, "hearVoice": true, "systemPrompt": "", "tools": "ci", "tasks": false,
 *                "voice": { "speak": true, "voice": "Rupert", "language": "", "english": "en-GB", "languages": "en,nl",
 *                           "greeting": "Hello, this is {name}.", "bargeIn": "pause", "bargeInMs": 300,
 *                           "endOfTurnMs": 700, "callTranscript": true, "maxCallMinutes": 30, "callSystemPrompt": "" } } ]
 *  }
 *  On Matrix a room is the local part of an alias ("qwen" is #qwen:serverName) or a full alias.
 *  Secrets are not in the file: the attributes ending in Env name the environment variables that hold them.
 *  A bot whose vendor needs a key that is not set is left out.
 */
static bool
LoadHubConfig( const CORE::CString& path, SHubConfig& config, CORE::CString& problem )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
    {
        problem = "the JSON codec is not available";
        return false;
    }
    if ( !CORE::FileExists( path ) )
    {
        problem = "the configuration file " + path + " does not exist";
        return false;
    }
    CORE::CDataNode root;
    if ( !codec->BuildDataTree( &root, path ) )
    {
        problem = "the configuration file " + path + " is not valid JSON";
        return false;
    }

    // an unusable speaker section leaves the gate empty: nobody is verified
    TSpeakerGatePtr speakerGate;
    if ( !LoadSpeakerGate( root, speakerGate, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Speaker verification is off: " + problem );
        speakerGate = TSpeakerGatePtr();
        problem = CORE::CString::Empty;
    }

    config.backend = Attribute( root, "backend", "irc" );
    if ( "irc" != config.backend && "matrix" != config.backend )
    {
        problem = "the backend is \"" + config.backend + "\", it has to be irc or matrix";
        return false;
    }
    config.server.server = Attribute( root, "server" );
    config.server.port = (UInt16) root.GetAttributeValue( "port" ).AsUInt32( 6697 );
    config.server.useTls = root.GetAttributeValue( "tls" ).AsBool( true );
    const CORE::CString caFile = Attribute( root, "caFile" );
    if ( !caFile.IsNULLOrEmpty() )
        config.server.tls.SetCaBundlePath( caFile );
    const CORE::CString tlsServerName = Attribute( root, "tlsServerName" );
    if ( !tlsServerName.IsNULLOrEmpty() )
        config.server.tls.SetServerName( tlsServerName );
    config.operName = Attribute( root, "operName" );
    config.operPassword = SecretFromEnv( root, "operPasswordEnv" );
    config.threads = root.GetAttributeValue( "threads" ).AsUInt32( 8 );
    if ( "irc" == config.backend && config.server.server.IsNULLOrEmpty() )
    {
        problem = "the configuration has no server";
        return false;
    }
    const CORE::CDataNode* matrix = root.FindChild( "matrix" );
    if ( GUCEF_NULL != matrix )
    {
        config.matrix.homeserverUrl = Attribute( *matrix, "homeserverUrl" );
        config.matrix.serverName = Attribute( *matrix, "serverName" );
        config.matrix.syncTimeoutInMs = matrix->GetAttributeValue( "syncTimeoutSecs" ).AsUInt32( config.matrix.syncTimeoutInMs / 1000 ) * 1000;
    }
    if ( "matrix" == config.backend && ( config.matrix.homeserverUrl.IsNULLOrEmpty() || config.matrix.serverName.IsNULLOrEmpty() ) )
    {
        problem = "the configuration has no matrix.homeserverUrl and matrix.serverName";
        return false;
    }
    const CORE::CDataNode* calls = root.FindChild( "calls" );
    if ( GUCEF_NULL != calls )
    {
        config.callsEnabled = calls->GetAttributeValue( "enabled" ).AsBool( false );
        config.callsPort = (UInt16) calls->GetAttributeValue( "udpPort" ).AsUInt32( 0 );
        config.callsAddress = Attribute( *calls, "announcedAddress" );
    }
    const CORE::CDataNode* audioCalls = root.FindChild( "audioCalls" );
    if ( GUCEF_NULL != audioCalls )
    {
        config.audioCallsEnabled = audioCalls->GetAttributeValue( "enabled" ).AsBool( false );
        config.audioCalls.port = (UInt16) audioCalls->GetAttributeValue( "port" ).AsUInt32( 0 );
        config.audioCalls.tokenFile = Attribute( *audioCalls, "tokenFile" );
        config.audioCalls.tokenFileMode = Attribute( *audioCalls, "tokenFileMode", config.audioCalls.tokenFileMode );
        config.audioCalls.accountsVerified = audioCalls->GetAttributeValue( "accountsVerified" ).AsBool( config.audioCalls.accountsVerified );
        config.audioCalls.serverName = config.matrix.serverName;
    }

    const CORE::CDataNode* stt = root.FindChild( "stt" );
    if ( GUCEF_NULL != stt )
    {
        config.speech.stt.backend = "openai";
        config.speech.stt.LoadConfig( *stt );
        config.speech.language = Attribute( *stt, "language" );
        config.speech.echoTranscript = stt->GetAttributeValue( "echoTranscript" ).AsBool( true );
    }
    // "ttsEngines": a list of named engines; "tts": just one
    const CORE::CDataNode* engines = root.FindChild( "ttsEngines" );
    const CORE::CDataNode* engineNode = GUCEF_NULL != engines ? engines->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != engineNode )
    {
        LoadTtsEngine( *engineNode, config.speech.ttsEngines );
        engineNode = engineNode->GetNext();
    }
    const CORE::CDataNode* tts = root.FindChild( "tts" );
    if ( GUCEF_NULL != tts && config.speech.ttsEngines.empty() )
        LoadTtsEngine( *tts, config.speech.ttsEngines );

    TBotToolSourceVector toolSources;
    WEB::CWebGlobal::Instance();                // the transport the tool sources are reached with
    LoadToolSources( root, toolSources );

    STaskConfig taskConfig;
    LoadTasks( root, taskConfig );

    AGENTIC::CIAgentSessionStorePtr sessions;
    const CORE::CString sessionsDir = Attribute( root, "sessionsDir" );
    if ( !sessionsDir.IsNULLOrEmpty() )
        sessions = AGENTIC::CIAgentSessionStorePtr( GUCEF_NEW AGENTIC::CFileAgentSessionStore( sessionsDir ) );

    const CORE::CDataNode* bots = root.FindChild( "bots" );
    const CORE::CDataNode* botNode = GUCEF_NULL != bots ? bots->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != botNode )
    {
        SBotSettings bot;
        bot.sessions = sessions;
        bot.speaker = speakerGate;
        bot.nick = Attribute( *botNode, "nick" );
        const CORE::CString passwordEnv = Attribute( *botNode, "passwordEnv" );
        bot.password = passwordEnv.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::GetEnv( passwordEnv );
        bot.displayName = Attribute( *botNode, "displayName", bot.nick );
        bot.room = Attribute( *botNode, "room" );
        SplitList( Attribute( *botNode, "channels" ), bot.channels );
        bot.systemPrompt = Attribute( *botNode, "systemPrompt" );
        bot.llm.vendor = Attribute( *botNode, "vendor" );
        bot.llm.baseUrl = Attribute( *botNode, "baseUrl" );
        bot.llm.model = Attribute( *botNode, "model" );
        bot.llm.apiKey = SecretFromEnv( *botNode, "apiKeyEnv" );
        bot.llm.effort = Attribute( *botNode, "effort" );
        bot.llm.maxTokens = botNode->GetAttributeValue( "maxTokens" ).AsUInt32( bot.llm.maxTokens );
        bot.llm.thinking = botNode->GetAttributeValue( "thinking" ).AsBool( false );
        bot.llm.timeoutInMs = botNode->GetAttributeValue( "timeoutSecs" ).AsUInt32( bot.llm.timeoutInMs / 1000 ) * 1000;
        bot.dailyTokensPerAccount = botNode->GetAttributeValue( "dailyTokens" ).AsUInt32( 0 );
        bot.maxHistoryTurns = botNode->GetAttributeValue( "maxHistoryTurns" ).AsUInt32( bot.maxHistoryTurns );
        bot.maxChannelReplyLines = botNode->GetAttributeValue( "maxChannelReplyLines" ).AsUInt32( bot.maxChannelReplyLines );
        bot.maxPrivateReplyLines = botNode->GetAttributeValue( "maxPrivateReplyLines" ).AsUInt32( bot.maxPrivateReplyLines );
        bot.hearVoice = botNode->GetAttributeValue( "hearVoice" ).AsBool( true );
        const CORE::CDataNode* voice = botNode->FindChild( "voice" );
        if ( GUCEF_NULL != voice )
            LoadVoiceSettings( *voice, bot.voice );
        CORE::CString::StringVector toolNames;
        SplitList( Attribute( *botNode, "tools" ), toolNames );
        for ( size_t t=0; t<toolNames.size(); ++t )
        {
            bool found = false;
            for ( size_t s=0; s<toolSources.size() && !found; ++s )
            {
                found = toolSources[ s ].name == toolNames[ t ];
                if ( found && !CLlmBot::AddToolSource( bot, toolSources[ s ] ) )
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " goes without the tools \"" + toolNames[ t ] + "\": there is no specialist \"" + toolSources[ s ].specialist + "\"" );
            }
            if ( !found )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " goes without the tools \"" + toolNames[ t ] + "\": there is no usable tool source with that name" );
        }
        // background tasks: each bot follows and reports its own
        if ( botNode->GetAttributeValue( "tasks" ).AsBool( false ) && !bot.nick.IsNULLOrEmpty() )
        {
            if ( taskConfig.kinds.empty() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " goes without background tasks: no usable kind of task is configured" );
            }
            else
            {
                bot.tasks = AGENTIC::CDelegatedTasksPtr( GUCEF_NEW AGENTIC::CDelegatedTasks() );
                for ( size_t k=0; k<taskConfig.kinds.size(); ++k )
                    bot.tasks->AddKind( taskConfig.kinds[ k ] );
                bot.tasks->SetMaxPerOwner( taskConfig.maxPerPerson );
                if ( !taskConfig.stateDir.IsNULLOrEmpty() )
                {
                    CORE::CreateDirs( taskConfig.stateDir );
                    bot.tasks->SetStateFile( CORE::CombinePath( taskConfig.stateDir, bot.nick + ".tasks.json" ) );
                }
                bot.taskUsers = taskConfig.users;
            }
        }
        botNode = botNode->GetNext();

        if ( bot.nick.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: A bot without a nick is left out" );
            continue;
        }
        if ( !AGENTIC::IsKnownChatVendor( bot.llm.vendor ) || bot.llm.baseUrl.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " is left out: vendor \"" + bot.llm.vendor +
                               "\" is not one of anthropic, openai, openai-compatible, llamacpp, or it has no baseUrl" );
            continue;
        }
        if ( bot.password.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " is left out: the environment variable " +
                               passwordEnv + " with its password is not set" );
            continue;
        }
        if ( bot.llm.apiKey.IsNULLOrEmpty() && "llamacpp" != bot.llm.vendor )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bot.nick + " is left out: no API key for " + bot.llm.vendor );
            continue;
        }
        config.bots.push_back( bot );
    }
    if ( config.bots.empty() )
    {
        problem = "the configuration has no usable bots";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
PrintUsage( void )
{
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: LLM bots for a chat server (IRC or Matrix). Options: --config PATH (default " +
                      CORE::CString( DefaultConfigPath ) + ", or the environment variable CHAT_HUB_CONFIG). "
                      "Speaker administration, a run of its own: --admin voice-enrol-open|voice-enrol-close|voice-enrol-wav|voice-forget|voice-list|voice-status|voice-score" );
}

/*-------------------------------------------------------------------------*/

/** The signal that asked the hub to stop; 0: none */
static volatile sig_atomic_t g_stopSignal = 0;

/** SIGTERM and SIGINT, the way Kubernetes stops the container: only noted, the hub acts on it from its pulses */
static void
StopSignalHandler( int signal )
{
    g_stopSignal = signal;
}

/*-------------------------------------------------------------------------*/

/** The bots and the media of their calls */
class CHub : public CORE::CObserver
{
    public:

    explicit CHub( CCallMedia& callMedia )
        : CORE::CObserver()
        , bots()
        , audioServer( GUCEF_NULL )
        , m_callMedia( callMedia )
        , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), 100 )
    {
        SubscribeTo( &m_timer );
        m_timer.SetEnabled( true );
    }

    virtual ~CHub() GUCEF_VIRTUAL_OVERRIDE
    {
        UnsubscribeAllFromObserver();
        Stop();
    }

    /**
     *  Ends the calls and the bots. This has to happen while the application runs: its end stops the threads the bots
     *  wait for and unloads the plugins their speech engines come from
     */
    void Stop( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != audioServer )
            audioServer->Close();
        for ( size_t i=0; i<bots.size(); ++i )
        {
            // a bot whose requests still run on the thread pool is used by them: it is left to the end of the process
            if ( bots[ i ]->Stop( StopWaitInMs ) )
                GUCEF_DELETE bots[ i ];
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + bots[ i ]->GetSettings().nick + " is not freed: requests of it still run" );
        }
        bots.clear();
        m_callMedia.Close();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEFChatHub::CHub";
        return classTypeName;
    }

    std::vector< CLlmBot* > bots;
    CAudioCallServer* audioServer;              /**< not owned: closed before the bots stop */

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( notifier != &m_timer || CORE::CTimer::TimerUpdateEvent != eventId || 0 == g_stopSignal )
            return;
        m_timer.SetEnabled( false );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Stopping" );
        Stop();
        CORE::CGUCEFApplication::RequestStopFromSignal( g_stopSignal );
    }

    private:

    CHub( const CHub& src );
    CHub& operator=( const CHub& src );

    CCallMedia& m_callMedia;
    CORE::CTimer m_timer;
};

/*-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    GUCEF_OSMAIN_SIGNAL_HANDLER( StopSignalHandler );

    CORE::CString configPath = CORE::GetEnv( "CHAT_HUB_CONFIG" );
    bool help = false;
    bool optionsValid = true;
    const bool adminRequest = IsSpeakerAdminRequest( argc, argv );
    for ( int i=1; i<argc && !adminRequest; ++i )
    {
        if ( 0 == strcmp( argv[ i ], "--config" ) && i + 1 < argc )
            configPath = argv[ ++i ];
        else
        if ( 0 == strcmp( argv[ i ], "--help" ) || 0 == strcmp( argv[ i ], "-h" ) )
            help = true;
        else
            optionsValid = false;
    }
    // an administration run reads --config itself
    for ( int i=1; adminRequest && i+1<argc; ++i )
    {
        if ( 0 == strcmp( argv[ i ], "--config" ) )
            configPath = argv[ i + 1 ];
    }
    if ( configPath.IsNULLOrEmpty() )
        configPath = DefaultConfigPath;

    // a service: log lines on stderr, which is what kubectl logs shows, unless GUCEF_CONSOLE_LOGGER says otherwise
    if ( CORE::GetEnv( "GUCEF_CONSOLE_LOGGER" ).IsNULLOrEmpty() )
        CORE::SetEnv( "GUCEF_CONSOLE_LOGGER", "stderr" );
    CORE::CPlatformNativeConsoleLogger console;
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

    int exitCode = 0;
    SHubConfig config;
    CORE::CString problem;
    if ( adminRequest )
    {
        exitCode = RunSpeakerAdmin( argc, argv, configPath );
    }
    else
    if ( !optionsValid || help )
    {
        PrintUsage();
        exitCode = help ? 0 : 2;
    }
    else
    if ( !EnsureJsonCodec() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The JSON codec plugin dstorepluginJSONPARSER is not available" );
        exitCode = 3;
    }
    else
    if ( !LoadHubConfig( configPath, config, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: " + problem );
        exitCode = 2;
    }
    else
    {
        COM::CComGlobal::Instance();            // the IRC client and its transports
        WEB::CWebGlobal::Instance();            // the HTTP client for the models, the speech to text service and Matrix

        // a request to a model takes up a thread for as long as the model takes; a Matrix bot also holds two threads for as
        // long as it runs: the one that waits for what happens in its rooms and the one that sends what it says
        const UInt32 backendThreads = "matrix" == config.backend ? (UInt32) config.bots.size() * 2 : 0;
        const UInt32 poolThreads = config.threads + backendThreads;
        CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
        if ( !threadPool.IsNULL() )
        {
            threadPool->SetDesiredMinNrOfWorkerThreads( poolThreads );
            threadPool->SetDesiredMaxTotalNrOfThreads( (Int32) poolThreads );
        }

        CORE::CString::StringVector botNicks;
        for ( size_t i=0; i<config.bots.size(); ++i )
            botNicks.push_back( config.bots[ i ].nick );

        // speech: voice messages and calls are heard through a recognizer, bots with a voice speak through a synthesizer
        if ( !config.speech.stt.baseUrl.IsNULLOrEmpty() )
            EnsureSpeechPlugin( config.speech.stt.backend, false );
        for ( size_t i=0; i<config.speech.ttsEngines.size(); ++i )
            EnsureSpeechPlugin( config.speech.ttsEngines[ i ].engine.backend, true );

        // calls: one UDP port for the media of all of them
        COMCORE::COpenSslTlsProvider tlsProvider;
        CCallMedia callMedia( tlsProvider );
        if ( config.callsEnabled && "matrix" == config.backend )
        {
            CORE::CString callError;
            if ( 0 == config.callsPort || config.callsAddress.IsNULLOrEmpty() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Calls need calls.udpPort and calls.announcedAddress: calls are off" );
            }
            else
            if ( !EnsureOpusCodec() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The Opus voice codec plugin audiovoicecodecOPUS is not available: calls are off" );
            }
            else
            if ( callMedia.Open( config.callsPort, config.callsAddress, callError ) )
            {
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Calls are taken on UDP port " + CORE::UInt32ToString( config.callsPort ) +
                                  ", announced as " + config.callsAddress );
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Calls are off: " + callError );
            }
        }

        CHub hub( callMedia );
        for ( size_t i=0; i<config.bots.size(); ++i )
        {
            CORE::CString::StringVector otherBots;
            for ( size_t n=0; n<botNicks.size(); ++n )
            {
                if ( n != i )
                    otherBots.push_back( botNicks[ n ] );
            }
            IChatBackend* backend = GUCEF_NULL;
            if ( "matrix" == config.backend )
                backend = GUCEF_NEW CMatrixBackend( config.bots[ i ], config.matrix, otherBots, ThreadPoolName );
            else
                backend = GUCEF_NEW CIrcBackend( config.bots[ i ], config.server, config.operName, config.operPassword, otherBots );
            CLlmBot* bot = GUCEF_NEW CLlmBot( config.bots[ i ], backend, config.speech, ThreadPoolName );
            bot->SetCallMedia( &callMedia );
            hub.bots.push_back( bot );
            bot->Start();
        }

        // the audio of calls over a socket: the conversation stays here, the client only moves audio
        CAudioCallServer* audioServer = GUCEF_NULL;
        if ( config.audioCallsEnabled )
        {
            CORE::CString audioError;
            if ( "matrix" != config.backend )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The audio call socket is for the Matrix backend: it is off" );
            }
            else
            {
                audioServer = GUCEF_NEW CAudioCallServer( config.audioCalls );
                for ( size_t i=0; i<hub.bots.size(); ++i )
                    audioServer->AddBot( hub.bots[ i ] );
                if ( audioServer->Open( audioError ) )
                {
                    hub.audioServer = audioServer;
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Audio calls are taken on TCP port " + CORE::UInt32ToString( config.audioCalls.port ) );
                }
                else
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The audio call socket is off: " + audioError );
                    GUCEF_DELETE audioServer;
                    audioServer = GUCEF_NULL;
                }
            }
        }

        exitCode = CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, true );
        hub.Stop();
        hub.audioServer = GUCEF_NULL;
        GUCEF_DELETE audioServer;
    }

    CORE::CLogStreamScope::FlushLogs();
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
