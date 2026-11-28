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

    SBotSettings( void );
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_BOTSETTINGS_H ? */
