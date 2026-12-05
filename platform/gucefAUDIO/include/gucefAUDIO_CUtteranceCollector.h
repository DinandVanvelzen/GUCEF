/*
 *  gucefAUDIO: GUCEF module providing audio functionality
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

#ifndef GUCEF_AUDIO_CUTTERANCECOLLECTOR_H
#define GUCEF_AUDIO_CUTTERANCECOLLECTOR_H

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

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Receives the utterances a CUtteranceCollector cuts out of a stream of speech */
class GUCEF_AUDIO_PUBLIC_CPP IUtteranceSink
{
    public:

    virtual ~IUtteranceSink() {}

    /**
     *  One utterance: a stretch of speech between pauses, as a mono 16 bit WAV file at the sample rate of the stream, which
     *  is what a speech to text service takes.
     *  @param startFrame  the position in the stream, in frames since Initialize(), of the first frame of the utterance
     */
    virtual void OnUtterance( const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs, UInt64 startFrame ) = 0;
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
class GUCEF_AUDIO_PUBLIC_CPP CUtteranceCollector
{
    public:

    CUtteranceCollector( IUtteranceSink* sink );

    ~CUtteranceCollector();

    /**
     *  Prepares for a stream at sampleRate (8000 to 192000 Hz); forgets whatever was being collected.
     *  @param settings          how voice is told from silence; its hangover is the pause that ends an utterance, however
     *                           quiet that pause is
     *  @param maxUtteranceInMs  longer speech is cut into utterances of this length
     *  @param minUtteranceInMs  an utterance with less voice than this (the pause around it does not count) is dropped
     *  @param preRollInMs       audio from before the start of the voice that goes into the utterance
     */
    bool Initialize( UInt32 sampleRate                                          ,
                     const CVoiceActivitySettings& settings              ,
                     UInt32 maxUtteranceInMs = 30000                            ,
                     UInt32 minUtteranceInMs = 300                              ,
                     UInt32 preRollInMs = 200                                   );

    /** The next block of the stream: samples from -1.0 to 1.0 */
    void Process( const Float32* mono, UInt32 frameCount );

    /** The next block of the stream as 16 bit samples */
    void Process( const Int16* mono, UInt32 frameCount );

    /** The stream ends: speech that is being collected is passed on as an utterance */
    void Flush( void );

    /** Whether an utterance is being collected: voice is heard, or the pause after it has not yet ended it */
    bool IsSpeaking( void ) const;

    UInt32 GetSampleRate( void ) const;

    /** The frames of the utterance being collected in which voice was heard so far; 0 while no voice is heard */
    UInt32 GetVoicedFrames( void ) const;

    /** The frames of the stream handed to the detector since Initialize() (whole 10 ms slices) */
    UInt64 GetStreamPosition( void ) const;

    private:

    CUtteranceCollector( const CUtteranceCollector& src );
    CUtteranceCollector& operator=( const CUtteranceCollector& src );

    void ProcessSlice( const Float32* mono, UInt32 frameCount );
    void EndUtterance( void );
    bool MakeWavFile( CORE::CDynamicBuffer& wavFile ) const;

    IUtteranceSink* m_sink;
    CVoiceActivityDetector m_detector;
    UInt32 m_sampleRate;
    UInt32 m_sliceFrames;                    /**< one analysis frame of the detector: 10 ms */
    UInt32 m_maxUtteranceFrames;
    UInt32 m_minVoicedFrames;
    UInt32 m_preRollFrames;
    UInt32 m_pauseFrames;                    /**< the silence that ends an utterance */
    UInt32 m_silentFrames;                   /**< the silence since the latest voice of the utterance */
    std::vector< Float32 > m_slice;          /**< audio that waits for a full slice */
    std::vector< Int16 > m_preRoll;          /**< the latest audio while no voice is heard, at most m_preRollFrames */
    std::vector< Int16 > m_utterance;
    UInt32 m_voicedFrames;                   /**< the frames of the utterance in which voice was heard */
    bool m_speaking;
    UInt64 m_streamPosition;
    UInt64 m_utteranceStart;                       /**< stream position of the first frame of m_utterance */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_CUTTERANCECOLLECTOR_H ? */
