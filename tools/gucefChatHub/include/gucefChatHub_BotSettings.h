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

#include "gucefChatHub_LlmVendorClient.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The speech engines of the hub, which the bots share */
struct SSpeechSettings
{
    GUCEF::SPEECH::CSpeechEngineSettings stt;           /**< without a baseUrl voice messages and calls are not understood */
    GUCEF::SPEECH::CSpeechEngineSettings tts;           /**< without a baseUrl no bot speaks */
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

/** One bot: who it is on the chat server, where it answers and which model answers */
struct SBotSettings
{
    GUCEF::CORE::CString nick;                          /**< its name on the chat server, also the account it logs in with */
    GUCEF::CORE::CString password;
    GUCEF::CORE::CString displayName;                   /**< what the model is, for people: "Claude (Anthropic, claude-opus-5-5)" */
    GUCEF::CORE::CString room;                          /**< its own room, where it answers every message; empty: none. IRC: "#claude". Matrix: "claude" (alias #claude:server) or a full alias */
    GUCEF::CORE::CString::StringVector channels;        /**< shared rooms, where it answers when addressed */
    GUCEF::CORE::CString systemPrompt;                  /**< empty: the default of CLlmBot::DefaultSystemPrompt() */
    SLlmSettings llm;
    GUCEF::UInt32 dailyTokensPerAccount;                /**< tokens a person may use per day (UTC), 0: no limit */
    GUCEF::UInt32 maxHistoryTurns;                      /**< messages a conversation remembers */
    GUCEF::UInt32 maxChannelReplyLines;                 /**< IRC: lines of an answer in a channel; the rest is cut off */
    GUCEF::UInt32 maxPrivateReplyLines;                 /**< IRC: lines of an answer in a private chat */
    bool hearVoice;                                     /**< voice messages are transcribed and answered, when the hub has a speech to text service */

    SBotVoiceSettings voice;                            /**< calls */

    SBotSettings( void );
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_BOTSETTINGS_H ? */
