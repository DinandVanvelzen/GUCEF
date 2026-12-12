/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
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

#ifndef GUCEF_SPEECH_SPEAKERTYPES_H
#define GUCEF_SPEECH_SPEAKERTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_SPEECH_SPEECHTYPES_H
#include "gucefSPEECH_SpeechTypes.h"
#define GUCEF_SPEECH_SPEECHTYPES_H
#endif /* GUCEF_SPEECH_SPEECHTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef std::vector< Float32 > TSpeakerEmbedding;

/** What a speaker embedder is given: a recording of one stretch of speech */
class GUCEF_SPEECH_EXPORT_CPP CSpeakerEmbeddingRequest
{
    public:

    CORE::CDynamicBuffer audio;         /**< an encoded audio file in memory, normally the WAV of an utterance */
    CString fileName;                   /**< with the extension that tells the format */
    CString mimeType;

    CSpeakerEmbeddingRequest( void );
};

/** What an embedder makes of it. Holds no audio */
class GUCEF_SPEECH_EXPORT_CPP CSpeakerEmbeddingResult
{
    public:

    TSpeakerEmbedding embedding;        /**< L2 normalised; empty on failure */
    CString modelId;                    /**< the model that made it: embeddings of different models are not comparable */
    UInt32 speechMs;                    /**< the speech in the recording as the engine measured it (its own voice activity detection) */
    ESpeechError errorKind;
    CString error;                      /**< for logs and people; never holds audio */

    CSpeakerEmbeddingResult( void );

    void Clear( void );

    /** Sets errorKind and error and returns false */
    bool Fail( ESpeechError kind, const CString& reason );
};

/** What a speaker embedder backend accepts and makes */
struct GUCEF_SPEECH_EXPORT_CPP CSpeakerEmbedderCapabilities
{
    UInt32 sampleRate;                  /**< the rate the engine works at; 0: not known */
    UInt32 minSpeechMs;                 /**< speech below this gives an embedding that means little; 0: not known */
    UInt32 dimension;                   /**< 0: not known */
    CString modelId;                    /**< empty: not known */
    UInt32 maxAudioBytes;               /**< 0: no limit known */

    CSpeakerEmbedderCapabilities( void );
};

/*-------------------------------------------------------------------------*/

/** What a speaker check came to */
enum ESpeakerDecision
{
    SPEAKERDECISION_INCONCLUSIVE = 0 ,  /**< no evidence either way: never opens anything */
    SPEAKERDECISION_PASS             ,  /**< the voice is the enrolled one, on enough speech */
    SPEAKERDECISION_FAIL                /**< the voice is another one */
};

/** Why a check is not a pass or a fail */
enum ESpeakerReason
{
    SPEAKERREASON_NONE = 0 ,
    SPEAKERREASON_TOO_SHORT       ,     /**< too little speech to say anything, or to accept */
    SPEAKERREASON_NOT_ENROLLED    ,     /**< the account has no voiceprint */
    SPEAKERREASON_MODEL_MISMATCH  ,     /**< the voiceprint was made by another model or has another size */
    SPEAKERREASON_ENGINE_ERROR    ,     /**< the embedder failed: nothing is known of the voice */
    SPEAKERREASON_REPLAY_SUSPECT  ,     /**< almost the same embedding as an earlier turn: the same recording again */
    SPEAKERREASON_BELOW_ACCEPT    ,     /**< the voice resembles the enrolled one, not enough to accept */
    SPEAKERREASON_BELOW_CONTINUE  ,     /**< a verified session heard a turn that resembles the voice too little to go on */
    SPEAKERREASON_OTHER_VOICE           /**< the voice is another one */
};

/** The name of a reason, for logs */
GUCEF_SPEECH_EXPORT_CPP const char* SpeakerReasonName( ESpeakerReason reason );

/** The outcome of checking one embedding, or of one turn in a session */
struct GUCEF_SPEECH_EXPORT_CPP CSpeakerCheck
{
    ESpeakerDecision decision;
    ESpeakerReason reason;
    Float32 score;                      /**< cosine with the voiceprint: of the turn, or of the accumulated window in a session; -2 when none was made */
    UInt32 speechMs;                    /**< the speech the score is based on */
    UInt64 atMs;                        /**< the time of the check as the caller gave it */

    CSpeakerCheck( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_SPEAKERTYPES_H ? */
