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

#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFRAMERING_H
#include "gucefAUDIO_CAudioFrameRing.h"
#define GUCEF_AUDIO_CAUDIOFRAMERING_H
#endif /* GUCEF_AUDIO_CAUDIOFRAMERING_H ? */

#ifndef GUCEF_AUDIO_CPCMSTREAMCONVERTER_H
#include "gucefAUDIO_CPcmStreamConverter.h"
#define GUCEF_AUDIO_CPCMSTREAMCONVERTER_H
#endif /* GUCEF_AUDIO_CPCMSTREAMCONVERTER_H ? */

#ifndef GUCEF_AUDIO_CUTTERANCECOLLECTOR_H
#include "gucefAUDIO_CUtteranceCollector.h"
#define GUCEF_AUDIO_CUTTERANCECOLLECTOR_H
#endif /* GUCEF_AUDIO_CUTTERANCECOLLECTOR_H ? */

#ifndef GUCEF_SPEECH_CSENTENCESPLITTER_H
#include "gucefSPEECH_CSentenceSplitter.h"
#define GUCEF_SPEECH_CSENTENCESPLITTER_H
#endif /* GUCEF_SPEECH_CSENTENCESPLITTER_H ? */

#ifndef GUCEF_SPEECH_CSPEAKABLETEXT_H
#include "gucefSPEECH_CSpeakableText.h"
#define GUCEF_SPEECH_CSPEAKABLETEXT_H
#endif /* GUCEF_SPEECH_CSPEAKABLETEXT_H ? */

#ifndef GUCEF_SPEECH_CSPEECHLANGUAGE_H
#include "gucefSPEECH_CSpeechLanguage.h"
#define GUCEF_SPEECH_CSPEECHLANGUAGE_H
#endif /* GUCEF_SPEECH_CSPEECHLANGUAGE_H ? */

#include "gucefSPEECH_CSpokenConversation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 RingWaitInMs = 10;
static const UInt32 RecentPiecesKept = 8;
static const Float32 EchoShare = 0.6f;
static const UInt32 ThreadsPerConversation = 4;         /**< recognition, speaker embedding, response and synthesis block at the same time */
static const char* const OwnThreadPoolName = "gucefSPEECH.Conversation";

/** The conversations that run in the pool of gucefSPEECH */
static MT::CTAtomic< UInt32 > g_pooledConversations( 0 );

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

/** The words of a text, lower case, without punctuation; letters outside ASCII are kept as they are */
static void
FoldedWords( const CORE::CString& text, std::vector< std::string >& words )
{
    const std::string all = text.STL_String();
    std::string word;
    for ( size_t i=0; i<=all.size(); ++i )
    {
        const unsigned char c = i < all.size() ? (unsigned char) all[ i ] : (unsigned char) ' ';
        if ( c >= 0x80 || ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'z' ) )
            word += (char) c;
        else
        if ( c >= 'A' && c <= 'Z' )
            word += (char) ( c - 'A' + 'a' );
        else
        if ( '\'' != c && !word.empty() )
        {
            words.push_back( word );
            word.clear();
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Keeps the pool of gucefSPEECH at the size its running conversations need */
static void
SizeOwnThreadPool( UInt32 conversations )
{
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( OwnThreadPoolName, true );
    if ( !pool.IsNULL() )
        pool->SetDesiredMinNrOfWorkerThreads( conversations * ThreadsPerConversation );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinText( const CORE::CString& first, const CORE::CString& second )
{
    if ( first.IsNULLOrEmpty() )
        return second;
    if ( second.IsNULLOrEmpty() )
        return first;
    return first + " " + second;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A piece of text on its way to speech */
struct SSpeechItem
{
    UInt64 answerId;                /**< 0: speech outside a turn */
    CORE::CString text;
    CORE::CString language;
    CORE::CString voice;
    CISpeechSynthesizerBackendPtr synthesizer;
    bool chosenVoice;               /**< a voice of SetVoice(), which has the one of the constructor to fall back on */

    SSpeechItem( void ) : answerId( 0 ), text(), language(), voice(), synthesizer(), chosenVoice( false ) {}
};

/** A piece whose speech is in the output buffer, or has left it */
struct SSpokenPiece
{
    UInt64 answerId;
    CORE::CString text;
    UInt64 startPosition;           /**< of its first frame in the output stream */

    SSpokenPiece( void ) : answerId( 0 ), text(), startPosition( 0 ) {}
};

/** What the person said, from the audio thread to the owner */
struct SUtterance
{
    CORE::CDynamicBuffer wav;
    UInt32 durationInMs;
    UInt64 endedAtMs;
    bool whileSpeaking;             /**< speech was sent out while it was said */

    SUtterance( void ) : wav(), durationInMs( 0 ), endedAtMs( 0 ), whileSpeaking( false ) {}
};

/** The recognition of one utterance */
struct SHearing
{
    SUtterance utterance;
    TSpeechCancelTokenPtr cancel;
    CORE::CString previousLanguage;
    CSpeechRecognitionResult result;
    bool ok;
    bool done;
    UInt64 doneAtMs;
    bool embedPending;              /**< the speaker embedding of the utterance is asked for and not there yet */
    CSpeakerEmbeddingResult embedding;

    SHearing( void ) : utterance(), cancel(), previousLanguage(), result(), ok( false ), done( false ), doneAtMs( 0 ), embedPending( false ), embedding() {}
};

/** One turn that is being answered */
struct SAnswer
{
    CSpokenTurn turn;
    TSpeechCancelTokenPtr cancel;
    CSentenceSplitter splitter;
    CORE::CString written;          /**< the answer so far */
    CORE::CString error;            /**< why the responder gave none */
    UInt32 spokenChars;             /**< handed to the speech queue */
    bool responded;                 /**< the responder returned */
    bool respondOk;
    bool reported;                  /**< the owner has passed on the end of the writing */
    bool synthesisFailed;
    bool synthesisReported;
    CORE::CString synthesisError;
    UInt64 startedAtMs;             /**< the end of the utterance */
    CSpokenTurnMetrics metrics;

    SAnswer( void ) : turn(), cancel(), splitter(), written(), error(), spokenChars( 0 ), responded( false ), respondOk( false ),
                      reported( false ), synthesisFailed( false ), synthesisReported( false ), synthesisError(), startedAtMs( 0 ), metrics() {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  m_lock guards everything the tasks, the owner and the audio thread share, except the output ring (one writer: the
 *  synthesis task, under m_lock; one reader: the audio thread) and the atomics. It is only held for short moments: no IO,
 *  no callback of the application and no waiting happens under it.
 */
struct CSpokenConversation::SImpl : public AUDIO::IUtteranceSink
{
    typedef std::map< UInt64, SAnswer* > TAnswerMap;

    CSpokenConversationSettings settings;
    CISpeechRecognizerBackendPtr recognizer;
    CISpeechSynthesizerBackendPtr synthesizer;
    ISpokenConversationResponder* responder;
    ISpokenConversationListener* listener;
    CORE::CString currentVoice;                 /**< of the speech queued next */
    CISpeechSynthesizerBackendPtr currentSynthesizer;
    bool voiceChosen;                           /**< they are of SetVoice() */
    CORE::CString failedVoice;                  /**< a fallback that the listener has not heard of yet */
    CORE::CString failedVoiceDetail;
    bool fallbackPending;

    mutable MT::CMutex lock;
    std::deque< SUtterance > utterances;
    SHearing* hearing;
    SAnswer* answer;                            /**< the turn being answered; owned through answers */
    TAnswerMap answers;                         /**< the current one and cancelled ones whose responder has not returned */
    std::deque< SSpeechItem > speech;
    std::deque< SSpokenPiece > pieces;          /**< the latest ones, oldest first */
    TSpeechCancelTokenPtr speechCancel;
    UInt64 speechGeneration;
    UInt64 synthesizingAnswer;
    bool synthesizing;                          /**< the synthesis task runs */
    bool synthesisBusy;                         /**< and has a piece in hand */
    UInt64 nextTurnId;
    CORE::CString carriedOver;
    CORE::CString lastLanguage;
    UInt32 tasks;
    CORE::CString poolName;                     /**< where the tasks run */
    bool ownsPoolShare;
    bool running;
    bool interruptRequested;
    ISpokenConversationListener::EState state;

    AUDIO::CAudioFrameRing ring;
    MT::CTAtomic< UInt64 > flushUpTo;           /**< the reader skips what was written before this */
    MT::CTAtomic< bool > active;                /**< audio is taken in and given out */
    MT::CTAtomic< bool > paused;
    MT::CTAtomic< UInt64 > pausedAt;            /**< the read position when the pause began */
    MT::CTAtomic< bool > bargeStop;             /**< BARGEIN_STOP: the owner ends the answer */
    MT::CTAtomic< UInt32 > openUtterances;      /**< delivered and not yet dealt with */

    // the audio thread's own
    AUDIO::CUtteranceCollector collector;
    UInt32 bargeInFrames;                       /**< at the input rate */
    bool heardWhileSpeaking;

    SImpl( const CSpokenConversationSettings& s, const CISpeechRecognizerBackendPtr& r, const CISpeechSynthesizerBackendPtr& y,
           ISpokenConversationResponder* p, ISpokenConversationListener* l )
        : AUDIO::IUtteranceSink()
        , settings( s ), recognizer( r ), synthesizer( y ), responder( p ), listener( l )
        , currentVoice( s.voice ), currentSynthesizer( y ), voiceChosen( false ), failedVoice(), failedVoiceDetail(), fallbackPending( false )
        , lock(), utterances(), hearing( GUCEF_NULL ), answer( GUCEF_NULL ), answers(), speech(), pieces(), speechCancel()
        , speechGeneration( 1 ), synthesizingAnswer( 0 ), synthesizing( false ), synthesisBusy( false ), nextTurnId( 1 )
        , carriedOver(), lastLanguage(), tasks( 0 ), poolName(), ownsPoolShare( false ), running( false ), interruptRequested( false )
        , state( ISpokenConversationListener::STATE_LISTENING )
        , ring(), flushUpTo( 0 ), active( false ), paused( false ), pausedAt( 0 ), bargeStop( false ), openUtterances( 0 )
        , collector( this ), bargeInFrames( 0 ), heardWhileSpeaking( false )
    {
    }

    virtual ~SImpl()
    {
        GUCEF_DELETE hearing;
        TAnswerMap::iterator i = answers.begin();
        while ( i != answers.end() )
        {
            GUCEF_DELETE (*i).second;
            ++i;
        }
    }

    //---- audio thread

    virtual void OnUtterance( const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs, UInt64 startFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        SUtterance utterance;
        utterance.wav = wavFile;
        utterance.durationInMs = durationInMs;
        utterance.endedAtMs = NowInMs();
        utterance.whileSpeaking = heardWhileSpeaking;
        openUtterances.FetchAdd( 1 );
        MT::CScopeMutex scope( lock );
        utterances.push_back( utterance );
    }

    //---- all below: called with the lock held unless said otherwise

    UInt64 ReadPositionHeard( void ) const
    {
        const UInt64 position = paused.Load() ? pausedAt.Load() : ring.GetReadPosition();
        const UInt64 latency = ( (UInt64) settings.outputLatencyInMs * settings.outputRate ) / 1000;
        return position > latency ? position - latency : 0;
    }

    bool IsAudible( UInt64 answerId ) const
    {
        for ( size_t i=0; i<pieces.size(); ++i )
            if ( pieces[ i ].answerId == answerId && ring.GetReadPosition() > pieces[ i ].startPosition )
                return true;
        return false;
    }

    CORE::CString HeardText( UInt64 answerId, bool everything ) const
    {
        const UInt64 limit = ReadPositionHeard();
        CORE::CString heard;
        for ( size_t i=0; i<pieces.size(); ++i )
            if ( pieces[ i ].answerId == answerId && ( everything || pieces[ i ].startPosition < limit ) )
                heard = JoinText( heard, pieces[ i ].text );
        return heard;
    }

    bool IsEcho( const CORE::CString& text ) const
    {
        std::vector< std::string > said;
        FoldedWords( text, said );
        if ( said.empty() )
            return false;
        std::set< std::string > spoken;
        for ( size_t i=0; i<pieces.size(); ++i )
        {
            std::vector< std::string > words;
            FoldedWords( pieces[ i ].text, words );
            spoken.insert( words.begin(), words.end() );
        }
        size_t found = 0;
        for ( size_t i=0; i<said.size(); ++i )
            if ( spoken.end() != spoken.find( said[ i ] ) )
                ++found;
        return (Float32) found >= EchoShare * (Float32) said.size();
    }

    /** Drops all speech that waits and plays */
    void FlushSpeech( void )
    {
        ++speechGeneration;
        speech.clear();
        if ( !speechCancel.IsNULL() )
            speechCancel->Cancel();
        flushUpTo.Store( ring.GetWritePosition() );
        paused.Store( false );
    }

    void QueueSpeech( UInt64 answerId, const CORE::CString& text, const CORE::CString& language )
    {
        if ( synthesizer.IsNULL() || !CSpeakableText::HasWords( text ) )
            return;
        SSpeechItem item;
        item.answerId = answerId;
        item.text = text;
        item.language = language;
        item.voice = currentVoice;
        item.synthesizer = currentSynthesizer;
        item.chosenVoice = voiceChosen;
        speech.push_back( item );
    }

    /** The language to speak: the heard one, in the regional variant of the configured language when it is that language */
    CORE::CString LanguageFor( const CORE::CString& heard ) const
    {
        if ( heard.IsNULLOrEmpty() )
            return settings.language;
        const std::string variant = settings.language.STL_String();
        const std::string primary = heard.STL_String();
        if ( variant.size() > primary.size() && '-' == variant[ primary.size() ] && 0 == variant.compare( 0, primary.size(), primary ) )
            return settings.language;
        return heard;
    }

    /** Not under the lock */
    void StartSynthesisIfNeeded( void )
    {
        {
            MT::CScopeMutex scope( lock );
            if ( !running || synthesizing || speech.empty() )
                return;
            synthesizing = true;
            ++tasks;
        }
        CORE::CASync async( poolName );
        async.QueueMemberCallback( this, &SImpl::SynthesisTask, (UInt32) 0 );
        async.Submit();
    }

    //---- tasks

    bool RecognitionTask( UInt32 )
    {GUCEF_TRACE;

        CSpeechRecognitionRequest request;
        SHearing* current = GUCEF_NULL;
        TSpeechCancelTokenPtr cancel;
        CORE::CString previous;
        {
            MT::CScopeMutex scope( lock );
            current = hearing;
            if ( GUCEF_NULL != current )
            {
                request.audio = current->utterance.wav;
                cancel = current->cancel;
                previous = current->previousLanguage;
            }
        }
        if ( GUCEF_NULL != current )
        {
            request.fileName = "utterance.wav";
            request.mimeType = "audio/wav";
            request.language = settings.recognitionLanguage;
            request.expectedLanguages = settings.expectedLanguages;

            CSpeechRecognitionResult result;
            const bool ok = CSpeechLanguage::TranscribeExpecting( *recognizer, request, previous, cancel, result );

            // the owner keeps the hearing until it is done
            MT::CScopeMutex scope( lock );
            current->result = result;
            current->ok = ok;
            current->doneAtMs = NowInMs();
            current->done = true;
        }
        MT::CScopeMutex scope( lock );
        --tasks;
        return true;
    }

    /** The speaker embedding of the utterance being recognised, made at the same time as the recognition */
    bool EmbeddingTask( UInt32 )
    {GUCEF_TRACE;

        CSpeakerEmbeddingRequest request;
        SHearing* current = GUCEF_NULL;
        TSpeechCancelTokenPtr cancel;
        {
            MT::CScopeMutex scope( lock );
            current = hearing;
            if ( GUCEF_NULL != current )
            {
                request.audio = current->utterance.wav;
                cancel = current->cancel;
            }
        }
        if ( GUCEF_NULL != current )
        {
            request.fileName = "utterance.wav";
            request.mimeType = "audio/wav";
            CSpeakerEmbeddingResult result;
            if ( settings.speakerEmbedder.IsNULL() )
                result.Fail( SPEECHERROR_UNSUPPORTED, "no speaker embedder" );
            else
            if ( !settings.speakerEmbedder->Embed( request, cancel, result ) && SPEECHERROR_NONE == result.errorKind )
                result.Fail( SPEECHERROR_ENGINE, "the speaker embedder failed" );

            MT::CScopeMutex scope( lock );
            current->embedding = result;
            current->embedPending = false;
        }
        MT::CScopeMutex scope( lock );
        --tasks;
        return true;
    }

    /** Hands the answer of one turn from the responder to the splitter and the speech queue */
    class CAnswerSink : public ISpokenAnswerSink
    {
        public:

        CAnswerSink( SImpl& impl, SAnswer& target ) : m_impl( impl ), m_answer( target ) {}

        virtual bool OnAnswerText( const CORE::CString& piece ) GUCEF_VIRTUAL_OVERRIDE
        {
            {
                MT::CScopeMutex scope( m_impl.lock );
                if ( m_answer.cancel->IsCancelled() || !m_impl.running )
                    return false;
                if ( 0 == m_answer.metrics.firstTokenMs )
                    m_answer.metrics.firstTokenMs = (UInt32) ( NowInMs() - m_answer.startedAtMs );
                m_answer.written += piece;
                CORE::CString::StringVector ready;
                m_answer.splitter.Push( piece, ready );
                m_impl.Speak( m_answer, ready );
            }
            m_impl.StartSynthesisIfNeeded();
            return true;
        }

        private:

        SImpl& m_impl;
        SAnswer& m_answer;
    };

    void Speak( SAnswer& target, const CORE::CString::StringVector& ready )
    {
        for ( size_t i=0; i<ready.size(); ++i )
        {
            if ( target.synthesisFailed || target.spokenChars >= settings.maxAnswerChars )
                return;
            if ( 0 == target.metrics.firstSentenceMs )
                target.metrics.firstSentenceMs = (UInt32) ( NowInMs() - target.startedAtMs );
            target.spokenChars += ready[ i ].Length();
            QueueSpeech( target.turn.id, ready[ i ], LanguageFor( target.turn.language ) );
        }
    }

    bool ResponseTask( UInt32 turnId )
    {GUCEF_TRACE;

        SAnswer* current = GUCEF_NULL;
        CSpokenTurn turn;
        TSpeechCancelTokenPtr cancel;
        {
            MT::CScopeMutex scope( lock );
            TAnswerMap::iterator i = answers.find( turnId );
            if ( i != answers.end() )
            {
                current = (*i).second;
                turn = current->turn;
                cancel = current->cancel;
            }
        }
        if ( GUCEF_NULL != current )
        {
            // the answer is deleted only once it says its responder returned
            CORE::CString error;
            bool ok = false;
            if ( !cancel->IsCancelled() )
            {
                CAnswerSink sink( *this, *current );
                ok = responder->Respond( turn, sink, cancel, error );
            }
            {
                MT::CScopeMutex scope( lock );
                if ( !cancel->IsCancelled() )
                {
                    CORE::CString::StringVector ready;
                    current->splitter.Flush( ready );
                    Speak( *current, ready );
                }
                current->respondOk = ok;
                current->error = error;
                current->responded = true;
            }
            StartSynthesisIfNeeded();
        }
        MT::CScopeMutex scope( lock );
        --tasks;
        return true;
    }

    /** Takes the speech of one piece into the output ring, waiting for room */
    class CRingSink : public ISpeechPcmSink
    {
        public:

        CRingSink( SImpl& impl, const SSpeechItem& item, UInt64 generation )
            : m_impl( impl ), m_item( item ), m_generation( generation ), m_converter(), m_converted(), m_started( false ) {}

        virtual bool OnSpeechFormat( const CSpeechPcmFormat& format ) GUCEF_VIRTUAL_OVERRIDE
        {
            return format.IsValid() && m_converter.Configure( AUDIO::CAudioFormat( format.sampleRate, format.channels, format.sampleType ), m_impl.settings.outputRate );
        }

        virtual bool OnSpeechPcm( const void* interleaved, UInt32 frameCount ) GUCEF_VIRTUAL_OVERRIDE
        {
            m_converted.clear();
            if ( !m_converter.Process( interleaved, frameCount, m_converted ) )
                return false;
            return Store();
        }

        /** Whether anything of the piece went to the output */
        bool HasStarted( void ) const { return m_started; }

        /** The piece is complete: the resampler's tail */
        bool Finish( void )
        {
            if ( !m_converter.IsConfigured() )
                return true;
            m_converted.clear();
            m_converter.Flush( m_converted );
            return Store();
        }

        private:

        bool Store( void )
        {
            UInt32 done = 0;
            while ( done < m_converted.size() )
            {
                {
                    MT::CScopeMutex scope( m_impl.lock );
                    if ( m_generation != m_impl.speechGeneration || !m_impl.running )
                        return false;
                    const UInt32 room = m_impl.ring.GetFree();
                    const UInt32 left = (UInt32) m_converted.size() - done;
                    const UInt32 count = room < left ? room : left;
                    if ( count > 0 )
                    {
                        if ( !m_started )
                        {
                            m_started = true;
                            m_impl.PieceStarts( m_item, m_impl.ring.GetWritePosition() );
                        }
                        done += m_impl.ring.Write( &m_converted[ done ], count );
                    }
                }
                if ( done < m_converted.size() )
                    MT::ThreadDelay( RingWaitInMs );
            }
            return true;
        }

        SImpl& m_impl;
        SSpeechItem m_item;
        UInt64 m_generation;
        AUDIO::CPcmStreamConverter m_converter;
        GUCEF::vector< Float32 > m_converted;
        bool m_started;
    };

    void PieceStarts( const SSpeechItem& item, UInt64 position )
    {
        SSpokenPiece piece;
        piece.answerId = item.answerId;
        piece.text = item.text;
        piece.startPosition = position;
        pieces.push_back( piece );
        // the pieces of the current answer are all needed for what was heard of it
        while ( pieces.size() > RecentPiecesKept && ( GUCEF_NULL == answer || pieces.front().answerId != answer->turn.id ) )
            pieces.pop_front();

        if ( GUCEF_NULL != answer && item.answerId == answer->turn.id && 0 == answer->metrics.firstSpeechByteMs )
            answer->metrics.firstSpeechByteMs = (UInt32) ( NowInMs() - answer->startedAtMs );
    }

    /** Under the lock. A chosen voice failed: it and what waits to be spoken with it get the voice of the constructor */
    void FallBack( const SSpeechItem& failed, const CORE::CString& detail, bool sayAgain )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefSPEECH: The voice \"" + failed.voice + "\" failed, using the default voice: " + detail );
        currentVoice = settings.voice;
        currentSynthesizer = synthesizer;
        voiceChosen = false;
        failedVoice = failed.voice;
        failedVoiceDetail = detail;
        fallbackPending = true;

        for ( size_t n=0; n<speech.size(); ++n )
        {
            if ( speech[ n ].chosenVoice )
            {
                speech[ n ].voice = settings.voice;
                speech[ n ].synthesizer = synthesizer;
                speech[ n ].chosenVoice = false;
            }
        }
        if ( sayAgain )
        {
            SSpeechItem again( failed );
            again.voice = settings.voice;
            again.synthesizer = synthesizer;
            again.chosenVoice = false;
            speech.push_front( again );
        }
    }

    bool SynthesisTask( UInt32 )
    {GUCEF_TRACE;

        for ( ;; )
        {
            SSpeechItem item;
            UInt64 generation = 0;
            TSpeechCancelTokenPtr cancel;
            {
                MT::CScopeMutex scope( lock );
                if ( !running || speech.empty() )
                {
                    synthesizing = false;
                    --tasks;
                    return true;
                }
                item = speech.front();
                speech.pop_front();
                generation = speechGeneration;
                cancel = MakeSpeechCancelToken();
                speechCancel = cancel;
                synthesisBusy = true;
                synthesizingAnswer = item.answerId;
            }

            CSpeechSynthesisRequest request;
            request.text = item.text;
            request.voice = item.voice;
            request.language = item.language;

            CRingSink sink( *this, item, generation );
            CSpeechSynthesisResult result;
            const bool ok = item.synthesizer->Synthesize( request, sink, cancel, result ) && sink.Finish();

            MT::CScopeMutex scope( lock );
            synthesisBusy = false;
            synthesizingAnswer = 0;
            if ( !ok && generation == speechGeneration && running && SPEECHERROR_CANCELLED != result.errorKind && item.chosenVoice )
            {
                FallBack( item, result.error, !sink.HasStarted() );
            }
            else
            if ( !ok && generation == speechGeneration && running && SPEECHERROR_CANCELLED != result.errorKind )
            {
                TAnswerMap::iterator i = answers.find( item.answerId );
                if ( i != answers.end() )
                {
                    // the rest of this answer is not spoken
                    (*i).second->synthesisFailed = true;
                    (*i).second->synthesisError = result.error;
                    std::deque< SSpeechItem > others;
                    for ( size_t n=0; n<speech.size(); ++n )
                        if ( speech[ n ].answerId != item.answerId )
                            others.push_back( speech[ n ] );
                    speech.swap( others );
                }
                else
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefSPEECH: Synthesis of speech outside a turn failed: " + result.error );
                }
            }
        }
    }

    //---- owner thread

    /** A callback of the application, collected under the lock and made without it */
    struct SEvent
    {
        enum EType { HEARD, WRITTEN, ANSWER_HEARD, DROPPED, FAILED, METRICS, STATE, VOICE_FALLBACK, SPEAKER };

        EType type;
        UInt64 turnId;
        CORE::CString text;
        CORE::CString language;
        bool flag;
        ISpokenConversationListener::EStage stage;
        ISpokenConversationListener::EState state;
        CSpokenTurnMetrics metrics;
        CSpeakerEmbeddingResult embedding;

        SEvent( EType t, UInt64 id ) : type( t ), turnId( id ), text(), language(), flag( false ),
            stage( ISpokenConversationListener::STAGE_RECOGNITION ), state( ISpokenConversationListener::STATE_LISTENING ), metrics(), embedding() {}
    };
    typedef std::vector< SEvent > TEventVector;

    void AddFailure( TEventVector& events, UInt64 turnId, ISpokenConversationListener::EStage stage, const CORE::CString& detail, bool notice )
    {
        SEvent event( SEvent::FAILED, turnId );
        event.stage = stage;
        event.text = detail;
        event.flag = notice;
        events.push_back( event );
    }

    void EndMetrics( TEventVector& events, SAnswer& ended, bool interrupted )
    {
        SEvent event( SEvent::METRICS, ended.turn.id );
        event.metrics = ended.metrics;
        event.metrics.doneMs = (UInt32) ( NowInMs() - ended.startedAtMs );
        event.metrics.interrupted = interrupted;
        events.push_back( event );
    }

    /** Ends the current answer before it is complete */
    void CancelAnswer( TEventVector& events, bool carryOver )
    {
        if ( GUCEF_NULL == answer )
            return;
        SAnswer& current = *answer;
        const bool audible = IsAudible( current.turn.id );
        if ( !audible && carryOver )
        {
            carriedOver = JoinText( current.turn.carriedOver, current.turn.heardText );
            events.push_back( SEvent( SEvent::DROPPED, current.turn.id ) );
        }
        else
        {
            SEvent event( SEvent::ANSWER_HEARD, current.turn.id );
            event.text = audible ? HeardText( current.turn.id, false ) : CORE::CString();
            event.flag = true;
            events.push_back( event );
        }
        current.cancel->Cancel();
        EndMetrics( events, current, true );
        answer = GUCEF_NULL;
    }

    void StartAnswer( TEventVector& events, const SHearing& heard, UInt32& startResponse )
    {
        SAnswer* next = GUCEF_NEW SAnswer();
        next->turn.id = nextTurnId++;
        next->turn.heardText = heard.result.text;
        next->turn.language = heard.result.language;
        next->turn.carriedOver = carriedOver;
        carriedOver = CORE::CString();
        next->cancel = MakeSpeechCancelToken();
        next->startedAtMs = heard.utterance.endedAtMs;
        next->metrics.turnId = next->turn.id;
        next->metrics.utteranceMs = heard.utterance.durationInMs;
        next->metrics.transcriptMs = (UInt32) ( heard.doneAtMs - heard.utterance.endedAtMs );
        answers[ next->turn.id ] = next;
        answer = next;

        if ( !settings.speakerEmbedder.IsNULL() )
        {
            // before the words of the turn, so the application knows whose voice it is when it hears what was said
            SEvent speaker( SEvent::SPEAKER, next->turn.id );
            speaker.embedding = heard.embedding;
            events.push_back( speaker );
        }
        SEvent event( SEvent::HEARD, next->turn.id );
        event.text = heard.result.text;
        event.language = heard.result.language;
        events.push_back( event );
        startResponse = (UInt32) next->turn.id;
    }

    void HandleHearing( TEventVector& events, UInt32& startResponse )
    {
        if ( GUCEF_NULL == hearing || !hearing->done || hearing->embedPending )
            return;
        SHearing& heard = *hearing;
        const bool moreWaiting = !utterances.empty();
        if ( !heard.ok )
        {
            if ( SPEECHERROR_CANCELLED != heard.result.errorKind )
            {
                const bool notice = !synthesizer.IsNULL() && !settings.notHeardNotice.IsNULLOrEmpty() && GUCEF_NULL == answer;
                if ( notice )
                    QueueSpeech( 0, settings.notHeardNotice, LanguageFor( lastLanguage ) );
                AddFailure( events, 0, ISpokenConversationListener::STAGE_RECOGNITION, heard.result.error, notice );
            }
            if ( !moreWaiting )
                paused.Store( false );
        }
        else
        if ( !CSpeakableText::HasWords( heard.result.text ) ||
             ( settings.echoGuard && heard.utterance.whileSpeaking && IsEcho( heard.result.text ) ) )
        {
            // noise, or the speech coming back: it goes on where it paused
            if ( !moreWaiting )
                paused.Store( false );
        }
        else
        {
            if ( !heard.result.language.IsNULLOrEmpty() )
                lastLanguage = heard.result.language;
            CancelAnswer( events, true );
            FlushSpeech();
            StartAnswer( events, heard, startResponse );
        }
        GUCEF_DELETE hearing;
        hearing = GUCEF_NULL;
        openUtterances.FetchSub( 1 );
    }

    void HandleAnswer( TEventVector& events )
    {
        if ( GUCEF_NULL == answer )
            return;
        SAnswer& current = *answer;
        if ( current.synthesisFailed && !current.synthesisReported )
        {
            current.synthesisReported = true;
            AddFailure( events, current.turn.id, ISpokenConversationListener::STAGE_SYNTHESIS, current.synthesisError, false );
        }
        if ( !current.responded )
            return;
        if ( !current.reported )
        {
            current.reported = true;
            if ( current.respondOk )
            {
                SEvent event( SEvent::WRITTEN, current.turn.id );
                event.text = current.written;
                events.push_back( event );
            }
            else
            {
                const bool notice = !synthesizer.IsNULL() && !current.synthesisFailed && !settings.noAnswerNotice.IsNULLOrEmpty();
                if ( notice )
                    QueueSpeech( 0, settings.noAnswerNotice, LanguageFor( current.turn.language ) );
                AddFailure( events, current.turn.id, ISpokenConversationListener::STAGE_ANSWER, current.error, notice );
            }
        }

        // done once all of its speech has been played
        if ( synthesisBusy && synthesizingAnswer == current.turn.id )
            return;
        for ( size_t i=0; i<speech.size(); ++i )
            if ( speech[ i ].answerId == current.turn.id )
                return;
        if ( IsAnyOfAnswerWaiting( current.turn.id ) )
            return;

        SEvent event( SEvent::ANSWER_HEARD, current.turn.id );
        event.text = synthesizer.IsNULL() ? current.written : HeardText( current.turn.id, true );
        events.push_back( event );
        EndMetrics( events, current, false );
        answer = GUCEF_NULL;
    }

    /** Whether speech of the answer is still in the output buffer */
    bool IsAnyOfAnswerWaiting( UInt64 answerId ) const
    {
        const UInt64 read = ring.GetReadPosition();
        for ( size_t i=0; i<pieces.size(); ++i )
        {
            if ( pieces[ i ].answerId != answerId )
                continue;
            const UInt64 end = i + 1 < pieces.size() ? pieces[ i + 1 ].startPosition : ring.GetWritePosition();
            if ( read < end )
                return true;
        }
        return false;
    }

    void CleanUpAnswers( void )
    {
        TAnswerMap::iterator i = answers.begin();
        while ( i != answers.end() )
        {
            if ( (*i).second != answer && (*i).second->responded )
            {
                GUCEF_DELETE (*i).second;
                answers.erase( i++ );
            }
            else
                ++i;
        }
    }

    void Pulse( void )
    {GUCEF_TRACE;

        TEventVector events;
        UInt32 startResponse = 0;
        bool startRecognition = false;
        bool startEmbedding = false;
        {
            MT::CScopeMutex scope( lock );
            if ( !running )
                return;

            if ( interruptRequested || bargeStop.Load() )
            {
                const bool asked = interruptRequested;
                interruptRequested = false;
                bargeStop.Store( false );
                if ( asked || ( GUCEF_NULL != answer && IsAudible( answer->turn.id ) ) )
                {
                    CancelAnswer( events, false );
                    FlushSpeech();
                }
            }

            if ( fallbackPending )
            {
                fallbackPending = false;
                SEvent event( SEvent::VOICE_FALLBACK, 0 );
                event.text = failedVoiceDetail;
                event.language = failedVoice;
                events.push_back( event );
            }

            HandleHearing( events, startResponse );
            HandleAnswer( events );

            const bool speaking = ring.GetReadPosition() < ring.GetWritePosition() && ring.GetWritePosition() > flushUpTo.Load();
            const bool waitForQuiet = CSpokenConversationSettings::BARGEIN_OFF == settings.bargeInMode &&
                                      ( speaking || ( GUCEF_NULL != answer && !answer->responded ) );
            if ( GUCEF_NULL == hearing && !utterances.empty() && !waitForQuiet && 0 == startResponse )
            {
                hearing = GUCEF_NEW SHearing();
                hearing->utterance = utterances.front();
                utterances.pop_front();
                hearing->cancel = MakeSpeechCancelToken();
                hearing->previousLanguage = lastLanguage;
                startRecognition = true;
                ++tasks;
                if ( !settings.speakerEmbedder.IsNULL() )
                {
                    hearing->embedPending = true;
                    startEmbedding = true;
                    ++tasks;
                }
            }
            if ( 0 != startResponse )
                ++tasks;

            ISpokenConversationListener::EState now = ISpokenConversationListener::STATE_LISTENING;
            if ( GUCEF_NULL != answer )
                now = IsAudible( answer->turn.id ) ? ISpokenConversationListener::STATE_SPEAKING : ISpokenConversationListener::STATE_THINKING;
            else
            if ( speaking )
                now = ISpokenConversationListener::STATE_SPEAKING;
            if ( now != state )
            {
                state = now;
                SEvent event( SEvent::STATE, 0 );
                event.state = now;
                events.push_back( event );
            }
            CleanUpAnswers();
        }

        // the application hears of what happened before the next response starts, so it has it in its memory
        for ( size_t i=0; i<events.size(); ++i )
        {
            const SEvent& event = events[ i ];
            switch ( event.type )
            {
                case SEvent::HEARD:         listener->OnHeard( event.turnId, event.text, event.language ); break;
                case SEvent::WRITTEN:       listener->OnAnswerWritten( event.turnId, event.text ); break;
                case SEvent::ANSWER_HEARD:  responder->OnAnswerHeard( event.turnId, event.text, event.flag ); break;
                case SEvent::DROPPED:       responder->OnTurnDropped( event.turnId ); break;
                case SEvent::FAILED:        listener->OnConversationError( event.turnId, event.stage, event.text, event.flag ); break;
                case SEvent::METRICS:       listener->OnTurnMetrics( event.metrics ); break;
                case SEvent::STATE:         listener->OnConversationState( event.state ); break;
                case SEvent::VOICE_FALLBACK: listener->OnVoiceFallback( event.language, event.text ); break;
                case SEvent::SPEAKER:       listener->OnSpeakerEmbedded( event.turnId, event.embedding ); break;
            }
        }

        if ( startRecognition )
        {
            CORE::CASync async( poolName );
            async.QueueMemberCallback( this, &SImpl::RecognitionTask, (UInt32) 0 );
            async.Submit();
        }
        if ( startEmbedding )
        {
            CORE::CASync async( poolName );
            async.QueueMemberCallback( this, &SImpl::EmbeddingTask, (UInt32) 0 );
            async.Submit();
        }
        if ( 0 != startResponse )
        {
            CORE::CASync async( poolName );
            async.QueueMemberCallback( this, &SImpl::ResponseTask, startResponse );
            async.Submit();
        }
        StartSynthesisIfNeeded();
    }
};

/*-------------------------------------------------------------------------*/

CSpokenTurn::CSpokenTurn( void )
    : id( 0 ), heardText(), language(), carriedOver()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSpokenTurnMetrics::CSpokenTurnMetrics( void )
    : turnId( 0 ), utteranceMs( 0 ), transcriptMs( 0 ), firstTokenMs( 0 ), firstSentenceMs( 0 ), firstSpeechByteMs( 0 )
    , doneMs( 0 ), interrupted( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSpokenConversationSettings::CSpokenConversationSettings( void )
    : inputRate( 16000 ), outputRate( 48000 ), vad(), endOfTurnSilenceInMs( 700 ), minUtteranceInMs( 300 )
    , maxUtteranceInMs( 30000 ), preRollInMs( 200 ), bargeInMode( BARGEIN_PAUSE ), bargeInInMs( 300 ), echoGuard( true )
    , outputLatencyInMs( 120 ), maxAnswerChars( 2000 ), outputBufferInMs( 20000 ), speakerEmbedder(), threadPoolName(), voice(), language()
    , recognitionLanguage(), expectedLanguages(), greeting(), notHeardNotice(), noAnswerNotice()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

ISpokenAnswerSink::~ISpokenAnswerSink()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

ISpokenConversationResponder::~ISpokenConversationResponder()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

ISpokenConversationListener::~ISpokenConversationListener()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
ISpokenConversationListener::OnSpeakerEmbedded( UInt64 turnId, const CSpeakerEmbeddingResult& embedding )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
ISpokenConversationListener::OnVoiceFallback( const CORE::CString& failedVoice, const CORE::CString& detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpokenConversation::CSpokenConversation( const CSpokenConversationSettings& settings    ,
                                          const CISpeechRecognizerBackendPtr& recognizer   ,
                                          const CISpeechSynthesizerBackendPtr& synthesizer ,
                                          ISpokenConversationResponder* responder          ,
                                          ISpokenConversationListener* listener            )
    : m_impl( GUCEF_NEW SImpl( settings, recognizer, synthesizer, responder, listener ) )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSpokenConversation::~CSpokenConversation()
{GUCEF_TRACE;

    Stop();
    GUCEF_DELETE m_impl;
}

/*-------------------------------------------------------------------------*/

bool
CSpokenConversation::Start( CORE::CString& error )
{GUCEF_TRACE;

    SImpl& impl = *m_impl;
    if ( impl.active.Load() )
        return true;
    if ( impl.recognizer.IsNULL() || GUCEF_NULL == impl.responder || GUCEF_NULL == impl.listener )
    {
        error = "a conversation needs a recognizer, a responder and a listener";
        return false;
    }
    AUDIO::CVoiceActivitySettings vad = impl.settings.vad;
    vad.SetHangoverInMs( (Float32) impl.settings.endOfTurnSilenceInMs );
    if ( !impl.collector.Initialize( impl.settings.inputRate, vad, impl.settings.maxUtteranceInMs, impl.settings.minUtteranceInMs, impl.settings.preRollInMs ) )
    {
        error = "the voice cannot be analyzed at " + CORE::ToString( impl.settings.inputRate ) + " Hz";
        return false;
    }
    if ( 0 == impl.settings.outputRate || !impl.ring.Prepare( (UInt32) ( ( (UInt64) impl.settings.outputRate * impl.settings.outputBufferInMs ) / 1000 ) ) )
    {
        error = "cannot prepare the speech output buffer";
        return false;
    }
    impl.bargeInFrames = (UInt32) ( ( (UInt64) impl.settings.inputRate * impl.settings.bargeInInMs ) / 1000 );
    impl.poolName = impl.settings.threadPoolName;
    if ( impl.poolName.IsNULLOrEmpty() )
    {
        impl.poolName = OwnThreadPoolName;
        impl.ownsPoolShare = true;
        SizeOwnThreadPool( g_pooledConversations.FetchAdd( 1 ) + 1 );
    }
    {
        MT::CScopeMutex scope( impl.lock );
        impl.running = true;
        if ( !impl.settings.greeting.IsNULLOrEmpty() )
            impl.QueueSpeech( 0, impl.settings.greeting, impl.settings.language );
    }
    impl.active.Store( true );
    impl.StartSynthesisIfNeeded();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::Stop( void )
{GUCEF_TRACE;

    SImpl& impl = *m_impl;
    impl.active.Store( false );
    {
        MT::CScopeMutex scope( impl.lock );
        if ( !impl.running && 0 == impl.tasks )
            return;
        impl.running = false;
        if ( GUCEF_NULL != impl.hearing && !impl.hearing->cancel.IsNULL() )
            impl.hearing->cancel->Cancel();
        SImpl::TAnswerMap::iterator i = impl.answers.begin();
        while ( i != impl.answers.end() )
        {
            (*i).second->cancel->Cancel();
            ++i;
        }
        impl.FlushSpeech();
        impl.answer = GUCEF_NULL;
        impl.utterances.clear();
    }
    for ( ;; )
    {
        {
            MT::CScopeMutex scope( impl.lock );
            if ( 0 == impl.tasks )
                break;
        }
        MT::ThreadDelay( 5 );
    }
    if ( impl.ownsPoolShare )
    {
        impl.ownsPoolShare = false;
        SizeOwnThreadPool( g_pooledConversations.FetchSub( 1 ) - 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::ProcessInput( const Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    SImpl& impl = *m_impl;
    if ( !impl.active.Load() || GUCEF_NULL == mono || 0 == frameCount )
        return;

    const bool outputWaiting = impl.ring.GetAvailable() > 0;
    if ( !impl.collector.IsSpeaking() )
        impl.heardWhileSpeaking = false;
    impl.collector.Process( mono, frameCount );

    if ( !impl.collector.IsSpeaking() )
    {
        // voice that came to nothing (too short for an utterance): the speech goes on
        if ( impl.paused.Load() && 0 == impl.openUtterances.Load() )
            impl.paused.Store( false );
        return;
    }
    if ( outputWaiting && !impl.paused.Load() &&
         CSpokenConversationSettings::BARGEIN_OFF != impl.settings.bargeInMode &&
         impl.collector.GetVoicedFrames() >= impl.bargeInFrames )
    {
        impl.pausedAt.Store( impl.ring.GetReadPosition() );
        impl.paused.Store( true );
        if ( CSpokenConversationSettings::BARGEIN_STOP == impl.settings.bargeInMode )
            impl.bargeStop.Store( true );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CSpokenConversation::ReadOutput( Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    SImpl& impl = *m_impl;
    if ( GUCEF_NULL == mono || 0 == frameCount )
        return 0;
    UInt32 taken = 0;
    if ( impl.active.Load() )
    {
        const UInt64 flush = impl.flushUpTo.Load();
        const UInt64 read = impl.ring.GetReadPosition();
        if ( read < flush )
            impl.ring.Skip( (UInt32) ( flush - read ) );
        if ( !impl.paused.Load() )
            taken = impl.ring.Read( mono, frameCount );
    }
    for ( UInt32 i=taken; i<frameCount; ++i )
        mono[ i ] = 0.0f;
    if ( taken > 0 )
        impl.heardWhileSpeaking = true;
    return taken;
}

/*-------------------------------------------------------------------------*/

bool
CSpokenConversation::IsSpeaking( void ) const
{GUCEF_TRACE;

    const SImpl& impl = *m_impl;
    if ( !impl.active.Load() || impl.paused.Load() )
        return false;
    const UInt64 read = impl.ring.GetReadPosition();
    const UInt64 flush = impl.flushUpTo.Load();
    return impl.ring.GetWritePosition() > ( read > flush ? read : flush );
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::Pulse( void )
{GUCEF_TRACE;

    m_impl->Pulse();
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::Interrupt( void )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_impl->lock );
    m_impl->interruptRequested = true;
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::SetVoice( const CORE::CString& voice, const CISpeechSynthesizerBackendPtr& synthesizer )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_impl->lock );
    m_impl->currentVoice = voice;
    m_impl->currentSynthesizer = synthesizer.IsNULL() ? m_impl->synthesizer : synthesizer;
    // a conversation that was made without a synthesizer stays silent
    m_impl->voiceChosen = !m_impl->synthesizer.IsNULL() &&
                          ( !( voice == m_impl->settings.voice ) || !( m_impl->currentSynthesizer == m_impl->synthesizer ) );
}

/*-------------------------------------------------------------------------*/

void
CSpokenConversation::Say( const CORE::CString& text )
{GUCEF_TRACE;

    {
        MT::CScopeMutex scope( m_impl->lock );
        if ( !m_impl->running )
            return;
        CSentenceSplitter splitter;
        CORE::CString::StringVector ready;
        splitter.Push( text, ready );
        splitter.Flush( ready );
        for ( size_t i=0; i<ready.size(); ++i )
            m_impl->QueueSpeech( 0, ready[ i ], m_impl->LanguageFor( m_impl->lastLanguage ) );
    }
    m_impl->StartSynthesisIfNeeded();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
