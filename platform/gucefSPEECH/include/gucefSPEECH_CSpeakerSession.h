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

#ifndef GUCEF_SPEECH_CSPEAKERSESSION_H
#define GUCEF_SPEECH_CSPEAKERSESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>

#ifndef GUCEF_SPEECH_CSPEAKERVERIFIER_H
#include "gucefSPEECH_CSpeakerVerifier.h"
#define GUCEF_SPEECH_CSPEAKERVERIFIER_H
#endif /* GUCEF_SPEECH_CSPEAKERVERIFIER_H ? */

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

/**
 *  The verification state of one call. It takes the embedding of every turn of the caller, in order, with the time of
 *  the turn in milliseconds of any clock that does not run backwards.
 *
 *  - The embeddings of the turns that resemble the voiceprint (cosine of at least continueScore) accumulate, weighted by
 *    their speech, over about windowSpeechMs of the latest speech. The session becomes VERIFIED when that accumulation has
 *    at least minSpeechMs of speech and scores at least acceptScore.
 *  - A verified session holds while each later turn with at least minTurnSpeechMs of speech scores at least
 *    continueScore. A turn with less speech neither holds nor drops it.
 *  - It drops at once, to UNVERIFIED, on a turn that scores below rejectScore (another voice: the phone was handed over;
 *    what was accumulated is thrown away), on a turn that scores below continueScore, and on a turn that is almost the
 *    same embedding as an earlier turn of the call (replayScore: the same recording played again; that only catches the
 *    laziest replay). It drops after windowSecs without a turn that held it.
 *  - It is UNKNOWN, which is not verified either, when it cannot compare: no voiceprint, an engine error, another model.
 *
 *  Fail closed: only VERIFIED opens anything. No liveness, no resistance to recordings or voice cloning is claimed.
 *  Not thread-safe: the owner of the call calls it.
 */
class GUCEF_SPEECH_EXPORT_CPP CSpeakerSession
{
    public:

    enum EState
    {
        STATE_UNKNOWN = 0 ,         /**< it cannot compare (no voiceprint, an engine error, another model) */
        STATE_UNVERIFIED  ,         /**< it compares and has not accepted the voice, or dropped it */
        STATE_VERIFIED
    };

    /** @param voiceprint  copied; NULL: the account has none and the session stays UNKNOWN */
    CSpeakerSession( const CSpeakerVerifierSettings& settings, const CVoiceprint* voiceprint );

    /** What this turn did to the session. The decision is PASS when the session is VERIFIED after a turn that scored, FAIL for another voice */
    CSpeakerCheck AddTurn( const CSpeakerEmbeddingResult& turn, UInt64 atMs );

    /** The state as it is at 'nowMs': a verified session whose window lapsed is not verified */
    EState GetState( UInt64 nowMs ) const;

    bool IsVerified( UInt64 nowMs ) const;

    /** When the session last held or became verified; 0 when it is not verified */
    UInt64 GetVerifiedAtMs( void ) const;

    /** Forgets what was accumulated and verified; keeps the voiceprint */
    void Reset( void );

    private:

    struct SEntry
    {
        TSpeakerEmbedding embedding;
        UInt32 speechMs;
        UInt64 atMs;
    };

    void Drop( EState state );
    void Expire( UInt64 nowMs );
    bool Accumulated( TSpeakerEmbedding& mean, UInt32& speechMs ) const;

    private:

    CSpeakerVerifierSettings m_settings;
    CVoiceprint m_voiceprint;
    bool m_hasVoiceprint;
    EState m_state;
    UInt64 m_verifiedAtMs;
    std::deque< SEntry > m_window;                  /**< the turns that resemble the voiceprint */
    std::deque< TSpeakerEmbedding > m_recent;       /**< the latest turns whatever their score, for the replay check */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSPEAKERSESSION_H ? */
