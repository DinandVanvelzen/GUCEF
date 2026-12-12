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

#ifndef GUCEF_CHATHUB_SPEAKERSETUP_H
#define GUCEF_CHATHUB_SPEAKERSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CHATHUB_CSPEAKERGATE_H
#include "gucefChatHub_CSpeakerGate.h"
#define GUCEF_CHATHUB_CSPEAKERGATE_H
#endif /* GUCEF_CHATHUB_CSPEAKERGATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the "speaker" section of the hub configuration and makes the speaker gate of it:
 *
 *    "speaker": { "backend": "voiceprint", "baseUrl": "http://voiceprint.voiceprint.svc.cluster.local:38799/v1",
 *                 "tokenFile": "...", "tokenFileMode": "mounted-secret", "timeoutSecs": 10,
 *                 "storeDir": "/data/voiceprints", "keyFile": "...", "keyFileMode": "mounted-secret",
 *                 "enrolSamples": 6, "acceptScore": 0.6, "continueScore": 0.45, "rejectScore": 0.3, "minSpeechMs": 6000,
 *                 "minTurnSpeechMs": 1200, "windowSecs": 120, "windowSpeechMs": 10000, "replayScore": 0.985 }
 *
 *  baseUrl and storeDir are needed; the scores are those of SPEECH::CSpeakerVerifierSettings. A configuration without
 *  the section is no problem: the gate stays empty and nobody is verified. Loads the plugins it needs from the directory
 *  of the module (speechpluginVOICEPRINT, codecspluginMONOCYPHER).
 *  @return false with the reason in problem when the section is there and cannot be used; the gate is then empty
 */
bool LoadSpeakerGate( const GUCEF::CORE::CDataNode& root, TSpeakerGatePtr& gate, GUCEF::CORE::CString& problem );

/** Whether the command line asks for administration: --admin */
bool IsSpeakerAdminRequest( int argc, char** argv );

/**
 *  gucefChatHub [--config PATH] --admin COMMAND [ARGS], a run of its own that exits when done, for who has access to the
 *  hub (kubectl exec): voice-enrol-open ACCOUNT [--minutes N], voice-enrol-close ACCOUNT, voice-enrol-wav ACCOUNT FILE.wav...,
 *  voice-forget ACCOUNT, voice-list, voice-status ACCOUNT, voice-score ACCOUNT FILE.wav...
 *  @return the exit code of the process
 */
int RunSpeakerAdmin( int argc, char** argv, const GUCEF::CORE::CString& configPath );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_SPEAKERSETUP_H ? */
