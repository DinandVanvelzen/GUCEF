/*
 *  gucefChatHub_TestApp: tests of the gucefChatHub chat hub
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

#ifndef GUCEF_CHATHUB_TESTAPP_TESTCHATHUB_H
#define GUCEF_CHATHUB_TESTAPP_TESTCHATHUB_H

/** The addressing and splitting of chat lines */
void PerformChatHubTextTests( void );

/** The Matrix backend: its helpers, what counts as for the bot, and a whole session against a fake Matrix server */
void PerformChatHubMatrixTests( void );

/** Speech to text, the utterance collector and the bot that listens to voice messages */
void PerformChatHubVoiceTests( void );

/** The audio socket: a call whose audio a client moves, with the conversation, tools and rules of a call of the bot */
void PerformChatHubAudioCallTests( void );

/** The image bot: prompts and follow-ups, rights, rooms, the queue and failures */
void PerformChatHubImageTests( void );

/** !wipe: the report, the commands, the memory of the bots, the saved sessions, the voiceprint and the Matrix server part */
void PerformChatHubWipeTests( void );

/** !volatile: nothing of an account on disk, the end of the mode on Matrix, idle expiry and shutdown */
void PerformChatHubVolatileTests( void );

/** Several backends at once: the configuration, account scopes, a bot on two backends, wipe and volatile per backend, and the shared model gateway */
void PerformChatHubMultiBackendTests( void );

#endif /* GUCEF_CHATHUB_TESTAPP_TESTCHATHUB_H ? */
