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

#ifndef GUCEF_CHATHUB_SPEECHTOTEXT_H
#define GUCEF_CHATHUB_SPEECHTOTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

/**
 *  A speech to text service with the OpenAI transcription API (POST {baseUrl}/audio/transcriptions, multipart):
 *  OpenAI itself, or Speaches / faster-whisper-server and whisper.cpp in the cluster (infra/k3s/stt).
 */
struct SSttSettings
{
    GUCEF::CORE::CString baseUrl;       /**< up to and including the API version, without the last slash; empty: no speech to text */
    GUCEF::CORE::CString model;         /**< "Systran/faster-whisper-small", "whisper-1", ...; empty: not sent */
    GUCEF::CORE::CString apiKey;        /**< empty: no authentication */
    GUCEF::CORE::CString language;      /**< ISO 639-1 ("nl", "en"); empty: the service detects it */
    GUCEF::UInt32 timeoutInMs;
    GUCEF::UInt32 maxAudioBytes;        /**< recordings larger than this are refused */
    bool echoTranscript;                /**< the bot says what it heard before it answers */

    SSttSettings( void );

    bool IsEnabled( void ) const;
};

/*-------------------------------------------------------------------------*/

struct SSttResult
{
    GUCEF::CORE::CString text;          /**< what was said, trimmed; empty for silence */
    GUCEF::CORE::CString language;      /**< the language the service detected, when it says */
    GUCEF::CORE::CString error;         /**< why there is no text */

    SSttResult( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The body of a multipart/form-data request with the text fields and one file field.
 *  @param boundary  the boundary the Content-Type header names
 */
void BuildMultipartBody( const GUCEF::CORE::CString::StringMap& fields ,
                         const GUCEF::CORE::CString& fileField         ,
                         const GUCEF::CORE::CString& fileName          ,
                         const GUCEF::CORE::CString& fileMimeType      ,
                         const GUCEF::CORE::CDynamicBuffer& fileBytes  ,
                         const GUCEF::CORE::CString& boundary          ,
                         GUCEF::CORE::CDynamicBuffer& body             );

/**
 *  Sends a recording to the service and waits for the text. Blocks for as long as the service takes: call it from a
 *  worker thread. The service reads the format from the bytes: Ogg/Opus voice messages, MP3, M4A, WAV and FLAC work.
 *  @param fileName  with an extension that tells the format
 *  @return false with the reason in result.error when there is no text
 */
bool Transcribe( const SSttSettings& settings                  ,
                 const GUCEF::CORE::CDynamicBuffer& audio      ,
                 const GUCEF::CORE::CString& fileName          ,
                 const GUCEF::CORE::CString& mimeType          ,
                 SSttResult& result                            );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_SPEECHTOTEXT_H ? */
