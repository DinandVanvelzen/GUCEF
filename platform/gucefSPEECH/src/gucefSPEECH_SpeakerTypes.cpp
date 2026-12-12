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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefSPEECH_SpeakerTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpeakerEmbeddingRequest::CSpeakerEmbeddingRequest( void )
    : audio()
    , fileName()
    , mimeType()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpeakerEmbeddingResult::CSpeakerEmbeddingResult( void )
    : embedding()
    , modelId()
    , speechMs( 0 )
    , errorKind( SPEECHERROR_NONE )
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSpeakerEmbeddingResult::Clear( void )
{GUCEF_TRACE;

    embedding.clear();
    modelId = CString();
    speechMs = 0;
    errorKind = SPEECHERROR_NONE;
    error = CString();
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerEmbeddingResult::Fail( ESpeechError kind, const CString& reason )
{GUCEF_TRACE;

    embedding.clear();
    errorKind = kind;
    error = reason;
    return false;
}

/*-------------------------------------------------------------------------*/

CSpeakerEmbedderCapabilities::CSpeakerEmbedderCapabilities( void )
    : sampleRate( 0 )
    , minSpeechMs( 0 )
    , dimension( 0 )
    , modelId()
    , maxAudioBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
SpeakerReasonName( ESpeakerReason reason )
{GUCEF_TRACE;

    switch ( reason )
    {
        case SPEAKERREASON_NONE:            return "none";
        case SPEAKERREASON_TOO_SHORT:       return "too_short";
        case SPEAKERREASON_NOT_ENROLLED:    return "not_enrolled";
        case SPEAKERREASON_MODEL_MISMATCH:  return "model_mismatch";
        case SPEAKERREASON_ENGINE_ERROR:    return "engine_error";
        case SPEAKERREASON_REPLAY_SUSPECT:  return "replay_suspect";
        case SPEAKERREASON_BELOW_ACCEPT:    return "below_accept";
        case SPEAKERREASON_BELOW_CONTINUE:  return "below_continue";
        case SPEAKERREASON_OTHER_VOICE:     return "other_voice";
    }
    return "unknown";
}

/*-------------------------------------------------------------------------*/

CSpeakerCheck::CSpeakerCheck( void )
    : decision( SPEAKERDECISION_INCONCLUSIVE )
    , reason( SPEAKERREASON_NONE )
    , score( -2.0f )
    , speechMs( 0 )
    , atMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
