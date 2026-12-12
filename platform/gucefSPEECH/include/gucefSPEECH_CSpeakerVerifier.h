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

#ifndef GUCEF_SPEECH_CSPEAKERVERIFIER_H
#define GUCEF_SPEECH_CSPEAKERVERIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_SPEECH_CVOICEPRINT_H
#include "gucefSPEECH_CVoiceprint.h"
#define GUCEF_SPEECH_CVOICEPRINT_H
#endif /* GUCEF_SPEECH_CVOICEPRINT_H ? */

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
 *  The operating point of a verification. The scores are cosine similarities of embeddings, whose scale depends on the
 *  model and the channel: the defaults are starting points for WeSpeaker ResNet34 that were not calibrated on real
 *  voices of a household, so they have to be calibrated before they are trusted (infra/k3s/voiceprint/README.md).
 *  In a data tree: the attributes carry the names of the fields.
 */
class GUCEF_SPEECH_EXPORT_CPP CSpeakerVerifierSettings
{
    public:

    Float32 acceptScore;                /**< 0.60: the accumulated speech must score at least this to become verified */
    Float32 continueScore;              /**< 0.45: a verified session stays verified while turns score at least this */
    Float32 rejectScore;                /**< 0.30: a turn that scores below this is another voice: the session drops at once */
    UInt32 minSpeechMs;                 /**< 6000: speech needed to accept (one turn, or several together) */
    UInt32 minTurnSpeechMs;             /**< 1200: a turn with less speech says nothing: it neither holds nor drops a session */
    UInt32 windowSecs;                  /**< 120: a verified session drops after this long without a turn that held it */
    UInt32 windowSpeechMs;              /**< 10000: how much of the latest speech the accumulated embedding is made of */
    Float32 replayScore;                /**< 0.985: a turn this close to an earlier turn of the session is the same recording again */
    UInt32 enrolMinSamples;             /**< 4 */
    UInt32 enrolMinSampleSpeechMs;      /**< 3000 */
    Float32 enrolConsistencyScore;      /**< 0.50: the lowest cosine of an enrolment sample with the mean of the others */

    CSpeakerVerifierSettings( void );

    /** Reads the attributes that are there; the others keep their value */
    bool LoadConfig( const CORE::CDataNode& config );

    /** False with the reason when the scores or sizes do not make sense: reject < continue <= accept <= 1 and so on */
    bool Validate( CString& error ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  The verification logic, independent of the engine that makes the embeddings: enrolment, scoring and the decision for
 *  one embedding. Fail closed: a pass needs a voiceprint of the same model, speech of at least minSpeechMs and a score of
 *  at least acceptScore; a missing voiceprint, an engine error, too little speech, another model or a score in between
 *  is INCONCLUSIVE, which opens nothing. Claims no liveness, no resistance to recordings and none to voice cloning.
 *  The state of a call is CSpeakerSession.
 */
class GUCEF_SPEECH_EXPORT_CPP CSpeakerVerifier
{
    public:

    explicit CSpeakerVerifier( const CSpeakerVerifierSettings& settings );

    const CSpeakerVerifierSettings& GetSettings( void ) const;

    /**
     *  Makes a voiceprint of enrolment samples (one embedding each). False with the reason, which never holds a score
     *  or speech, when there are too few samples, a sample has an error or too little speech, the models or sizes
     *  differ, or the samples are inconsistent (likely two speakers).
     */
    bool Enrol( const CString& speakerId                            ,
                const std::vector< CSpeakerEmbeddingResult >& samples ,
                UInt64 createdAtUnixSecs                            ,
                CVoiceprint& voiceprint                             ,
                CString& reason                                     ) const;

    /** The cosine of an embedding with the voiceprint; -2 when they cannot be compared (empty or another size) */
    static Float32 Score( const CVoiceprint& voiceprint, const TSpeakerEmbedding& embedding );

    /** The cosine of two vectors; -2 when they cannot be compared (empty or another size or no length) */
    static Float32 Cosine( const TSpeakerEmbedding& a, const TSpeakerEmbedding& b );

    /** Scales to unit length. False (and unchanged) for a vector with no length or with values that are not finite */
    static bool Normalise( TSpeakerEmbedding& v );

    /**
     *  The check of one embedding on its own, as for a voice message: PASS only for speechMs of at least minSpeechMs and
     *  a score of at least acceptScore; FAIL for a score below rejectScore on at least minTurnSpeechMs of speech.
     *  @param voiceprint  NULL: the account has none (INCONCLUSIVE not_enrolled)
     */
    CSpeakerCheck Verify( const CVoiceprint* voiceprint, const CSpeakerEmbeddingResult& embedding, UInt64 atMs ) const;

    /**
     *  Whether the embedding can be compared with the voiceprint at all. False with the reason in check, which is then
     *  INCONCLUSIVE: no voiceprint, an engine error or an empty embedding, another model or size
     */
    static bool CanCompare( const CVoiceprint* voiceprint, const CSpeakerEmbeddingResult& embedding, CSpeakerCheck& check );

    private:

    CSpeakerVerifierSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSPEAKERVERIFIER_H ? */
