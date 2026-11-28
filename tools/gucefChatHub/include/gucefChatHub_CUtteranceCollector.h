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

#ifndef GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H
#define GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_AUDIO_CVOICEACTIVITYDETECTOR_H
#include "gucefAUDIO_CVoiceActivityDetector.h"
#define GUCEF_AUDIO_CVOICEACTIVITYDETECTOR_H
#endif /* GUCEF_AUDIO_CVOICEACTIVITYDETECTOR_H ? */

#ifndef GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H
#include "gucefAUDIO_CVoiceActivitySettings.h"
#define GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H
#endif /* GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Receives the utterances a CUtteranceCollector cuts out of a stream of speech */
class IUtteranceSink
{
    public:

    virtual ~IUtteranceSink() {}

    /**
     *  One utterance: a stretch of speech between pauses, as a mono 16 bit WAV file at the sample rate of the stream, which
     *  is what a speech to text service takes (Transcribe()).
     */
    virtual void OnUtterance( const GUCEF::CORE::CDynamicBuffer& wavFile, GUCEF::UInt32 durationInMs ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Cuts a continuous stream of speech into utterances for speech to text: the foundation for talking to a bot over a
 *  live voice stream, whatever the stream comes from (a call, an intercom, a microphone). The audio is fed as mono PCM
 *  blocks of any size, in order; the voice activity detector of gucefAUDIO decides where speech starts and stops.
 *
 *  An utterance starts at the first voice (with a little audio from before it, so the first sound is not cut off) and ends
 *  when the detector says the voice stopped (it holds on for its hangover, 200 ms by default, so short pauses between
 *  words do not split an utterance). One that gets longer than the maximum is cut there and a new one starts. One shorter
 *  than the minimum (a click, a cough) is dropped.
 *
 *  Not thread safe: feed it from one thread. The sink is called from that thread; hand the utterance to a worker for
 *  the call to the service.
 */
class CUtteranceCollector
{
    public:

    CUtteranceCollector( IUtteranceSink* sink );

    ~CUtteranceCollector();

    /**
     *  Prepares for a stream at sampleRate (8000 to 192000 Hz); forgets whatever was being collected.
     *  @param maxUtteranceInMs  longer speech is cut into utterances of this length
     *  @param minUtteranceInMs  an utterance with less voice than this (the pause around it does not count) is dropped
     *  @param preRollInMs       audio from before the start of the voice that goes into the utterance
     */
    bool Initialize( GUCEF::UInt32 sampleRate                                          ,
                     const GUCEF::AUDIO::CVoiceActivitySettings& settings              ,
                     GUCEF::UInt32 maxUtteranceInMs = 30000                            ,
                     GUCEF::UInt32 minUtteranceInMs = 300                              ,
                     GUCEF::UInt32 preRollInMs = 200                                   );

    /** The next block of the stream: samples from -1.0 to 1.0 */
    void Process( const GUCEF::Float32* mono, GUCEF::UInt32 frameCount );

    /** The next block of the stream as 16 bit samples */
    void Process( const GUCEF::Int16* mono, GUCEF::UInt32 frameCount );

    /** The stream ends: speech that is being collected is passed on as an utterance */
    void Flush( void );

    /** Whether voice is heard now */
    bool IsSpeaking( void ) const;

    GUCEF::UInt32 GetSampleRate( void ) const;

    /** The WAV file of mono 16 bit samples; public for the tests and for others who make files for the service */
    static void MakeWavFile( const std::vector< GUCEF::Int16 >& samples, GUCEF::UInt32 sampleRate, GUCEF::CORE::CDynamicBuffer& wavFile );

    private:

    CUtteranceCollector( const CUtteranceCollector& src );
    CUtteranceCollector& operator=( const CUtteranceCollector& src );

    void ProcessSlice( const GUCEF::Float32* mono, GUCEF::UInt32 frameCount );
    void EndUtterance( void );

    IUtteranceSink* m_sink;
    GUCEF::AUDIO::CVoiceActivityDetector m_detector;
    GUCEF::UInt32 m_sampleRate;
    GUCEF::UInt32 m_sliceFrames;                    /**< one analysis frame of the detector: 10 ms */
    GUCEF::UInt32 m_maxUtteranceFrames;
    GUCEF::UInt32 m_minVoicedFrames;
    GUCEF::UInt32 m_preRollFrames;
    std::vector< GUCEF::Float32 > m_slice;          /**< audio that waits for a full slice */
    std::vector< GUCEF::Int16 > m_preRoll;          /**< the latest audio while no voice is heard, at most m_preRollFrames */
    std::vector< GUCEF::Int16 > m_utterance;
    GUCEF::UInt32 m_voicedFrames;                   /**< the frames of the utterance in which voice was heard */
    bool m_speaking;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H ? */
