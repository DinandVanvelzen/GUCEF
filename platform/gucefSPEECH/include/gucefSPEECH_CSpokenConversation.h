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

#ifndef GUCEF_SPEECH_CSPOKENCONVERSATION_H
#define GUCEF_SPEECH_CSPOKENCONVERSATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H
#include "gucefAUDIO_CVoiceActivitySettings.h"
#define GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H
#endif /* GUCEF_AUDIO_CVOICEACTIVITYSETTINGS_H ? */

#ifndef GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#include "gucefSPEECH_CISpeechRecognizerBackend.h"
#define GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H ? */

#ifndef GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#include "gucefSPEECH_CISpeechSynthesizerBackend.h"
#define GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H ? */

#ifndef GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#include "gucefSPEECH_CISpeakerEmbedderBackend.h"
#define GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H ? */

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

/** One turn as the application's answerer gets it */
struct GUCEF_SPEECH_EXPORT_CPP CSpokenTurn
{
    UInt64 id;                              /**< counts the turns of the conversation from 1 */
    CORE::CString heardText;                /**< what the person said */
    CORE::CString language;                 /**< ISO 639-1; empty when unknown */
    CORE::CString carriedOver;              /**< what the person said in turns that were dropped before this one */

    CSpokenTurn( void );
};

/*-------------------------------------------------------------------------*/

/** Where an answer goes while it is written */
class GUCEF_SPEECH_EXPORT_CPP ISpokenAnswerSink
{
    public:

    virtual ~ISpokenAnswerSink();

    /** The next piece of the written answer. False: the turn is over, stop writing */
    virtual bool OnAnswerText( const CORE::CString& piece ) = 0;
};

/*-------------------------------------------------------------------------*/

/** What answers: a language model of the application, a game script, an agent */
class GUCEF_SPEECH_EXPORT_CPP ISpokenConversationResponder
{
    public:

    virtual ~ISpokenConversationResponder();

    /**
     *  Called on a worker thread. Blocks until the answer is written into the sink or the token is cancelled.
     *  False with the reason in error when there is no answer
     */
    virtual bool Respond( const CSpokenTurn& turn, ISpokenAnswerSink& sink, const TSpeechCancelTokenPtr& cancel, CORE::CString& error ) = 0;

    /**
     *  What the person heard of the answer of a turn; interrupted: it was cut where they spoke over it.
     *  Called on the owner thread, from Pulse()
     */
    virtual void OnAnswerHeard( UInt64 turnId, const CORE::CString& heardText, bool interrupted ) = 0;

    /**
     *  The turn ends without an audible answer because the person went on talking: its words are carried over into the
     *  next turn. Called on the owner thread
     */
    virtual void OnTurnDropped( UInt64 turnId ) = 0;
};

/*-------------------------------------------------------------------------*/

/** The timings of a turn, in milliseconds from the end of the person's utterance; 0 for a stage that was not reached */
struct GUCEF_SPEECH_EXPORT_CPP CSpokenTurnMetrics
{
    UInt64 turnId;
    UInt32 utteranceMs;                     /**< the length of the utterance */
    UInt32 transcriptMs;                    /**< the text was there */
    UInt32 firstTokenMs;                    /**< the first piece of the answer */
    UInt32 firstSentenceMs;                 /**< the first piece that could be spoken */
    UInt32 firstSpeechByteMs;               /**< the first synthesised audio */
    UInt32 doneMs;                          /**< the turn was over */
    bool interrupted;

    CSpokenTurnMetrics( void );
};

/*-------------------------------------------------------------------------*/

/** What the application shows of a conversation. Called on the owner thread, from Pulse() */
class GUCEF_SPEECH_EXPORT_CPP ISpokenConversationListener
{
    public:

    enum EState
    {
        STATE_LISTENING = 0 ,
        STATE_THINKING      ,               /**< a turn runs and nothing of its answer is audible yet */
        STATE_SPEAKING
    };

    enum EStage
    {
        STAGE_RECOGNITION = 0 ,
        STAGE_ANSWER          ,
        STAGE_SYNTHESIS
    };

    virtual ~ISpokenConversationListener();

    virtual void OnConversationState( EState state ) = 0;

    virtual void OnHeard( UInt64 turnId, const CORE::CString& text, const CORE::CString& language ) = 0;

    /** The whole answer is written (it may still be being spoken) */
    virtual void OnAnswerWritten( UInt64 turnId, const CORE::CString& fullText ) = 0;

    /** @param spokenNotice  a short notice is spoken about it */
    virtual void OnConversationError( UInt64 turnId, EStage stage, const CORE::CString& detail, bool spokenNotice ) = 0;

    virtual void OnTurnMetrics( const CSpokenTurnMetrics& metrics ) = 0;

    /**
     *  A voice chosen with CSpokenConversation::SetVoice() failed: the conversation speaks with the voice and the
     *  synthesizer it was made with again. The default does nothing
     */
    virtual void OnVoiceFallback( const CORE::CString& failedVoice, const CORE::CString& detail );

    /**
     *  The speaker embedding of the utterance of a turn, when CSpokenConversationSettings::speakerEmbedder is set; a
     *  failed embedding has errorKind set. Delivered for every turn that is heard, in Pulse(), before OnHeard() of the
     *  same turn. The conversation does nothing with it: what it means for who may do what is the application's. The
     *  default does nothing
     */
    virtual void OnSpeakerEmbedded( UInt64 turnId, const CSpeakerEmbeddingResult& embedding );
};

/*-------------------------------------------------------------------------*/

class GUCEF_SPEECH_EXPORT_CPP CSpokenConversationSettings
{
    public:

    enum EBargeInMode
    {
        BARGEIN_PAUSE = 0 ,                 /**< voice pauses the speech; real words stop it, an echo or noise lets it go on */
        BARGEIN_STOP      ,                 /**< voice stops the speech at once */
        BARGEIN_OFF                         /**< what is said while the answer is spoken waits for the next turn */
    };

    UInt32 inputRate;                       /**< 16000 */
    UInt32 outputRate;                      /**< 48000 */
    AUDIO::CVoiceActivitySettings vad;      /**< its hangover is replaced by endOfTurnSilenceInMs */
    UInt32 endOfTurnSilenceInMs;            /**< 700: the pause that ends what the person says */
    UInt32 minUtteranceInMs;                /**< 300 */
    UInt32 maxUtteranceInMs;                /**< 30000 */
    UInt32 preRollInMs;                     /**< 200 */
    EBargeInMode bargeInMode;               /**< BARGEIN_PAUSE */
    UInt32 bargeInInMs;                     /**< 300: voice heard this long while speaking is an interruption */
    bool echoGuard;                         /**< true: recognised text that repeats what was just spoken is an echo */
    UInt32 outputLatencyInMs;               /**< 120: from ReadOutput() to the ear, for what was heard */
    UInt32 maxAnswerChars;                  /**< 2000: what comes after is written but not spoken */
    UInt32 outputBufferInMs;                /**< 20000: synthesis waits for room in the output buffer */
    CORE::CString voice;                    /**< empty: the synthesizer's default */
    CORE::CString language;                 /**< the language of speech when the person's is unknown. With a region
                                                 ("en-GB") it is also how that language is spoken when it is heard */
    CORE::CString recognitionLanguage;      /**< empty: detected */
    CORE::CString::StringVector expectedLanguages;
    CORE::CString greeting;                 /**< spoken at Start(); empty: none */
    CORE::CString notHeardNotice;           /**< spoken when recognition fails; empty: nothing */
    CORE::CString noAnswerNotice;           /**< spoken when there is no answer; empty: nothing */
    CISpeakerEmbedderBackendPtr speakerEmbedder;    /**< NULL: no speaker embedding. Otherwise the WAV of every utterance is also embedded, on a task
                                                 of its own next to the recognition, and the turn waits for both (ISpokenConversationListener::OnSpeakerEmbedded()) */
    CORE::CString threadPoolName;           /**< where the tasks run; empty: a pool of gucefSPEECH, kept large enough for
                                                 the running conversations. A pool named here needs three free workers
                                                 per conversation: the tasks block while the engines work */

    CSpokenConversationSettings( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  A spoken conversation with one person: listens, cuts what is said into utterances, recognises it, lets the responder
 *  answer, speaks the answer sentence by sentence while it is written, and lets the person interrupt. It knows nothing
 *  of calls, chat systems or language models: audio goes in and comes out as mono float.
 *
 *  A turn: an utterance is recognised; no words, no turn. The responder writes the answer, CSentenceSplitter cuts it,
 *  and the pieces are synthesised in order while the answer is still being written. A person who goes on talking while
 *  nothing is audible yet drops the turn: its words are carried over into the next one. While the answer is spoken,
 *  voice of bargeInInMs pauses it (BARGEIN_PAUSE); when what was said turns out to be words that are no echo, the turn
 *  is cancelled, the responder gets what was heard (the pieces whose speech had started before the pause, allowing for
 *  outputLatencyInMs) and the words start the next turn; otherwise the speech goes on where it paused. A failed
 *  recognition or answer speaks the matching notice; a failed synthesis is reported and the rest is not spoken.
 *  Nothing is stored and nothing of what is said is logged.
 *
 *  Threads. The audio thread calls ProcessInput(), ReadOutput() and IsSpeaking(), which wait for no IO and no task. The
 *  recognition, the responder and the synthesis run as tasks of the CORE task manager; the responder and the synthesis
 *  of a turn run at the same time. The owner thread calls Start(), Pulse() and Stop(), and every callback of the
 *  listener and of the responder other than Respond() happens inside Pulse().
 */
class GUCEF_SPEECH_EXPORT_CPP CSpokenConversation
{
    public:

    /** @param synthesizer  NULL: nothing is spoken, answers are only written. responder and listener outlive Stop() */
    CSpokenConversation( const CSpokenConversationSettings& settings    ,
                         const CISpeechRecognizerBackendPtr& recognizer   ,
                         const CISpeechSynthesizerBackendPtr& synthesizer ,
                         ISpokenConversationResponder* responder          ,
                         ISpokenConversationListener* listener            );

    /** Stops */
    ~CSpokenConversation();

    /** Owner: prepares, and queues the greeting. False with the reason when it cannot run */
    bool Start( CORE::CString& error );

    /** Owner: cancels what runs and returns when no task uses the conversation, the responder or the listener anymore */
    void Stop( void );

    /** Audio thread: the person's audio in order, at inputRate */
    void ProcessInput( const Float32* mono, UInt32 frameCount );

    /** Audio thread: fills 'frameCount' frames at outputRate, silence where there is no speech. Returns the speech frames */
    UInt32 ReadOutput( Float32* mono, UInt32 frameCount );

    /** Audio thread: whether speech is playing or waiting to be played, and not paused */
    bool IsSpeaking( void ) const;

    /** Owner: delivers the callbacks and starts what waits. Call it every 20 to 200 ms */
    void Pulse( void );

    /** Any thread: ends the current answer */
    void Interrupt( void );

    /** Owner: speaks a text outside a turn, after what is waiting to be spoken */
    void Say( const CORE::CString& text );

    /**
     *  Any thread: the voice, and the synthesizer that has it (NULL: the one of the constructor), of the speech queued
     *  from now on. When it fails to speak, the conversation goes back to the voice and synthesizer it was made with
     *  and says the piece with those; the listener gets OnVoiceFallback()
     */
    void SetVoice( const CORE::CString& voice, const CISpeechSynthesizerBackendPtr& synthesizer );

    private:

    CSpokenConversation( const CSpokenConversation& src );               /**< not implemented */
    CSpokenConversation& operator=( const CSpokenConversation& src );    /**< not implemented */

    struct SImpl;
    SImpl* m_impl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSPOKENCONVERSATION_H ? */
