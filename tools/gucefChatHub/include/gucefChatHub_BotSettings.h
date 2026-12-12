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

#ifndef GUCEF_CHATHUB_BOTSETTINGS_H
#define GUCEF_CHATHUB_BOTSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SPEECH_SPEECHTYPES_H
#include "gucefSPEECH_SpeechTypes.h"
#define GUCEF_SPEECH_SPEECHTYPES_H
#endif /* GUCEF_SPEECH_SPEECHTYPES_H ? */

#include "gucefAGENTIC_CIChatModel.h"
#include "gucefAGENTIC_CModelGateway.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#include "gucefAGENTIC_CIAgentSessionStore.h"
#include "gucefAGENTIC_CIAgentToolProvider.h"
#include "gucefAGENTIC_CDelegatedTasks.h"
#include "gucefChatHub_CVolatileAccounts.h"
#include "gucefChatHub_CSpeakerGate.h"

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A speech synthesis engine of the hub */
struct STtsEngineSettings
{
    GUCEF::CORE::CString name;                          /**< what bots and people call it */
    GUCEF::SPEECH::CSpeechEngineSettings engine;
};
typedef std::vector< STtsEngineSettings > TTtsEngineSettingsVector;

/*-------------------------------------------------------------------------*/

/** The speech engines of the hub, which the bots share */
struct SSpeechSettings
{
    GUCEF::SPEECH::CSpeechEngineSettings stt;           /**< without a baseUrl voice messages and calls are not understood */
    TTtsEngineSettingsVector ttsEngines;                /**< empty: no bot speaks. The first one is the default */
    GUCEF::CORE::CString language;                      /**< ISO 639-1 of what people say; empty: the engine detects it */
    bool echoTranscript;                                /**< a bot says what it heard before it answers */

    SSpeechSettings( void );
};

/*-------------------------------------------------------------------------*/

/** How a bot talks in a call */
struct SBotVoiceSettings
{
    bool speak;                                         /**< false: it hears calls and answers in text */
    GUCEF::CORE::CString voice;                         /**< a voice of the speech engine; empty: its default */
    GUCEF::CORE::CString engine;                        /**< the speech engine that has it; empty: the first one */
    bool switchable;                                    /**< people can have it speak with another voice, by asking or with !voice */
    GUCEF::CORE::CString language;                      /**< the language it speaks when that of the person is unknown; empty: english */
    GUCEF::CORE::CString english;                       /**< how English is spoken: "en-GB" or "en-US" */
    GUCEF::CORE::CString::StringVector languages;       /**< the languages people speak with it; empty: any */
    GUCEF::CORE::CString greeting;                      /**< said when a call connects; {name} is the name of the bot; empty: none */
    GUCEF::CORE::CString bargeIn;                       /**< what speaking over the bot does: "pause", "stop" or "off" */
    GUCEF::UInt32 bargeInInMs;
    GUCEF::UInt32 endOfTurnInMs;                        /**< the pause that ends what a person says */
    bool callTranscript;                                /**< what is said in a call is also written in the chat */
    GUCEF::UInt32 maxCallMinutes;                       /**< 0: no limit */
    GUCEF::CORE::CString callSystemPrompt;              /**< empty: that of the bot with the rules for speech; {name} and {date} are filled in */

    SBotVoiceSettings( void );
};

/*-------------------------------------------------------------------------*/

/** Tools a bot can use, and for whom */
struct SBotToolSource
{
    GUCEF::CORE::CString name;
    GUCEF::AGENTIC::CIAgentToolProviderPtr provider;
    GUCEF::CORE::CString::StringVector users;           /**< the accounts that may use them, as SChatMessage::accountId; "*": everybody. Empty: nobody */
    bool inRooms;                                       /**< also in rooms, where others read the answers; false: only in private chats and calls */
    GUCEF::CORE::CString specialist;                    /**< "web" or "assets": the bot does not get the tools themselves but one tool, an agent that looks things up with them; empty: the tools */
    bool background;                                    /**< its tools take long: in a private chat or call they run in the background, the conversation goes on and the person is
                                                             told when they are done. Not for a source whose results are content from outside */
    bool localModelOnly;                                /**< its tools are offered only to a bot whose model runs on this machine or network (CLlmBot::IsLocalModel()), never to a cloud
                                                             vendor: a request that is not answered by such a model gets none of them */
    bool privateResults;                                /**< what its tools return stays out of the chat and the saved conversation: see CLlmBot, "Private results". Such a source
                                                             never runs in the background, is never offered in a room, and the pictures its tools make are not shown */
    bool needsVoice;                                    /**< offered only for a spoken turn (call or voice message) whose own speaker check passed (SBotSettings::speaker).
                                                             Typed text never qualifies. Without a speaker gate only CLlmBot::NoteVoiceVerified() within speakerWindowSecs does */

    SBotToolSource( void ) : name(), provider(), users(), inRooms( false ), specialist(), background( false ), localModelOnly( false ), privateResults( false ), needsVoice( false ) {}
};
typedef std::vector< SBotToolSource > TBotToolSourceVector;

/*-------------------------------------------------------------------------*/

/** What kind of bot an entry of the configuration is ("kind") */
enum EBotKind
{
    BOTKIND_LLM = 0,        /**< "llm" (default): a language model answers, CLlmBot */
    BOTKIND_IMAGE           /**< "image": no language model; what people write is the prompt of a picture tool, CImageBot */
};

/*-------------------------------------------------------------------------*/

/** One bot: who it is on the chat server, where it answers and which model answers */
struct SBotSettings
{
    EBotKind kind;
    GUCEF::CORE::CString nick;                          /**< its name on the chat server, also the account it logs in with */
    GUCEF::CORE::CString password;
    GUCEF::CORE::CString displayName;                   /**< what the model is, for people: "Claude (Anthropic, claude-opus-5-5)" */
    GUCEF::CORE::CString room;                          /**< its own room, where it answers every message; empty: none. IRC: "#claude". Matrix: "claude" (alias #claude:server) or a full alias */
    GUCEF::CORE::CString::StringVector channels;        /**< shared rooms, where it answers when addressed */
    GUCEF::CORE::CString systemPrompt;                  /**< empty: the default of CLlmBot::DefaultSystemPrompt() */
    GUCEF::AGENTIC::CChatModelSettings llm;
    GUCEF::UInt32 dailyTokensPerAccount;                /**< tokens a person may use per day (UTC), 0: no limit */
    GUCEF::UInt32 maxHistoryTurns;                      /**< messages a conversation remembers */
    GUCEF::UInt32 maxChannelReplyLines;                 /**< IRC: lines of an answer in a channel; the rest is cut off */
    GUCEF::UInt32 maxPrivateReplyLines;                 /**< IRC: lines of an answer in a private chat */
    bool hearVoice;                                     /**< voice messages are transcribed and answered, when the hub has a speech to text service */

    SBotVoiceSettings voice;                            /**< calls */
    TBotToolSourceVector toolSources;                   /**< what it can look things up with */
    GUCEF::AGENTIC::CDelegatedTasksPtr tasks;           /**< longer jobs it can start in the background for people; empty: none */
    GUCEF::CORE::CString::StringVector taskUsers;       /**< the accounts that may start them, in private chats and calls only. Empty: nobody */
    GUCEF::AGENTIC::CIAgentSessionStorePtr sessions;    /**< where conversations are kept across restarts; empty: in memory only */
    TVolatileAccountsPtr volatileAccounts;              /**< accounts in volatile mode: their turns are not saved in the conversations of rooms; empty: none */
    GUCEF::UInt32 speakerWindowSecs;                    /**< without a speaker gate: how long a CLlmBot::NoteVoiceVerified() counts for the sources that need voice */
    TSpeakerGatePtr speaker;                            /**< the speaker verification of spoken turns; empty: none, and a source that needs voice is offered only after a NoteVoiceVerified() from elsewhere */
    GUCEF::UInt32 maxWaiting;                           /**< image bot: requests that wait per room while a picture is made; more are refused */
    GUCEF::UInt32 maxPromptLength;                      /**< image bot: the longest prompt in characters, that of the picture tool */
    GUCEF::AGENTIC::CModelGatewayPtr gateway;           /**< where the model calls of the bot wait for their turn; empty: they go straight to the model */
    GUCEF::CORE::CString::StringVector backends;        /**< the names of the backends of the hub the bot logs in to; empty: all */
    GUCEF::CORE::CString accountScope;                  /**< the account scope of the backend this bot instance is on (CScopedChatBackend); empty: none */

    SBotSettings( void );
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_BOTSETTINGS_H ? */
