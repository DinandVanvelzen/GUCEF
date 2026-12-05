/*
 *  gucefSPEECH_TestApp: tests of gucefSPEECH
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

#include <math.h>
#include <string.h>
#include <deque>
#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SPEECH_CSPOKENCONVERSATION_H
#include "gucefSPEECH_CSpokenConversation.h"
#define GUCEF_SPEECH_CSPOKENCONVERSATION_H
#endif /* GUCEF_SPEECH_CSPOKENCONVERSATION_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestSpeech.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 InputRate = 16000;
static const UInt32 OutputRate = 48000;
static const UInt32 StepInMs = 20;
static const UInt32 SynthRate = 24000;

/*-------------------------------------------------------------------------*/

/** Hands out the scripted recognitions in order; a recognition without a script hears nothing */
class CStubRecognizer : public SPEECH::CISpeechRecognizerBackend
{
    public:

    struct SScript
    {
        CORE::CString text;
        CORE::CString language;
        bool fail;
    };

    CStubRecognizer( void ) : lock(), scripts(), requests( 0 ), name( "stub" ) {}

    void Expect( const CORE::CString& text, const CORE::CString& language = "en", bool fail = false )
    {
        MT::CScopeMutex scope( lock );
        SScript script;
        script.text = text;
        script.language = language;
        script.fail = fail;
        scripts.push_back( script );
    }

    UInt32 Requests( void ) const { MT::CScopeMutex scope( lock ); return requests; }

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return name; }
    virtual bool Configure( const SPEECH::CSpeechEngineSettings&, CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void GetCapabilities( SPEECH::CSpeechRecognizerCapabilities& ) const GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Probe( SPEECH::CSpeechEngineStatus& ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool Transcribe( const SPEECH::CSpeechRecognitionRequest&, const SPEECH::TSpeechCancelTokenPtr&, SPEECH::CSpeechRecognitionResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( lock );
        ++requests;
        result.Clear();
        if ( scripts.empty() )
            return true;
        const SScript script = scripts.front();
        scripts.pop_front();
        if ( script.fail )
            return result.Fail( SPEECH::SPEECHERROR_UNREACHABLE, "the stub is away" );
        result.text = script.text;
        result.language = script.language;
        return true;
    }

    mutable MT::CMutex lock;
    std::deque< SScript > scripts;
    UInt32 requests;
    CORE::CString name;
};

/*-------------------------------------------------------------------------*/

/** Speaks every piece as 'pieceInMs' of a constant signal */
class CStubSynthesizer : public SPEECH::CISpeechSynthesizerBackend
{
    public:

    CStubSynthesizer( void ) : lock(), texts(), languages(), voices(), failVoice(), pieceInMs( 500 ), fail( false ), hang( false ), hanging( false ), name( "stub" ) {}

    std::vector< CORE::CString > Texts( void ) const { MT::CScopeMutex scope( lock ); return texts; }

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return name; }
    virtual bool Configure( const SPEECH::CSpeechEngineSettings&, CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void GetCapabilities( SPEECH::CSpeechSynthesizerCapabilities& ) const GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Probe( SPEECH::CSpeechEngineStatus& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool ListVoices( const CORE::CString&, SPEECH::TSpeechVoiceInfoVector&, CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool Synthesize( const SPEECH::CSpeechSynthesisRequest& request, SPEECH::ISpeechPcmSink& sink,
                             const SPEECH::TSpeechCancelTokenPtr& cancel, SPEECH::CSpeechSynthesisResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt32 duration = 0;
        bool shouldFail = false;
        bool shouldHang = false;
        {
            MT::CScopeMutex scope( lock );
            texts.push_back( request.text );
            languages.push_back( request.language );
            voices.push_back( request.voice );
            duration = pieceInMs;
            shouldFail = fail || ( !failVoice.IsNULLOrEmpty() && failVoice == request.voice );
            shouldHang = hang;
            hanging = shouldHang;
        }
        result.Clear();
        if ( shouldFail )
            return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the stub lost its voice" );
        if ( shouldHang )
        {
            while ( !SPEECH::IsSpeechCancelled( cancel ) )
                MT::ThreadDelay( 5 );
            return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "cancelled" );
        }
        SPEECH::CSpeechPcmFormat format;
        format.sampleRate = SynthRate;
        format.channels = 1;
        format.sampleType = AUDIO::SAMPLETYPE_INT16;
        if ( !sink.OnSpeechFormat( format ) )
            return result.Fail( SPEECH::SPEECHERROR_UNSUPPORTED, "format" );
        const std::vector< Int16 > block( SynthRate / 10, (Int16) 8000 );
        for ( UInt32 done=0; done<duration; done+=100 )
            if ( SPEECH::IsSpeechCancelled( cancel ) || !sink.OnSpeechPcm( &block[ 0 ], (UInt32) block.size() ) )
                return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "stopped" );
        return true;
    }

    mutable MT::CMutex lock;
    std::vector< CORE::CString > texts;
    std::vector< CORE::CString > languages;
    std::vector< CORE::CString > voices;
    CORE::CString failVoice;                        /**< requests for this voice fail */
    UInt32 pieceInMs;
    bool fail;
    bool hang;
    bool hanging;
    CORE::CString name;
};

/*-------------------------------------------------------------------------*/

/** Writes the scripted answers and records what the conversation reports. One object plays both application roles */
class CStubApplication : public SPEECH::ISpokenConversationResponder
                       , public SPEECH::ISpokenConversationListener
{
    public:

    struct SHeardAnswer
    {
        UInt64 turnId;
        CORE::CString text;
        bool interrupted;
    };

    struct SError
    {
        EStage stage;
        bool notice;
    };

    CStubApplication( void )
        : lock(), answers(), hold( 0 ), fail( false ), turns(), cancelled( 0 )
        , heardAnswers(), dropped(), states(), heard(), written(), errors(), metrics(), fallbacks() {}

    //---- responder, on a worker thread

    virtual bool Respond( const SPEECH::CSpokenTurn& turn, SPEECH::ISpokenAnswerSink& sink, const SPEECH::TSpeechCancelTokenPtr& cancel, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString::StringVector pieces;
        bool wait = false;
        bool shouldFail = false;
        {
            MT::CScopeMutex scope( lock );
            turns.push_back( turn );
            shouldFail = fail;
            if ( hold > 0 )
            {
                --hold;
                wait = true;
            }
            if ( !answers.empty() )
            {
                pieces = answers.front();
                answers.pop_front();
            }
        }
        if ( wait )
        {
            while ( !SPEECH::IsSpeechCancelled( cancel ) )
                MT::ThreadDelay( 5 );
            MT::CScopeMutex scope( lock );
            ++cancelled;
            error = "cancelled";
            return false;
        }
        if ( shouldFail )
        {
            error = "the model is away";
            return false;
        }
        for ( size_t i=0; i<pieces.size(); ++i )
            if ( !sink.OnAnswerText( pieces[ i ] ) )
                break;
        return true;
    }

    virtual void OnAnswerHeard( UInt64 turnId, const CORE::CString& heardText, bool interrupted ) GUCEF_VIRTUAL_OVERRIDE
    {
        SHeardAnswer answer;
        answer.turnId = turnId;
        answer.text = heardText;
        answer.interrupted = interrupted;
        heardAnswers.push_back( answer );
    }

    virtual void OnTurnDropped( UInt64 turnId ) GUCEF_VIRTUAL_OVERRIDE { dropped.push_back( turnId ); }

    //---- listener, on the owner thread

    virtual void OnConversationState( EState state ) GUCEF_VIRTUAL_OVERRIDE { states.push_back( state ); }
    virtual void OnHeard( UInt64, const CORE::CString& text, const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { heard.push_back( text ); }
    virtual void OnAnswerWritten( UInt64, const CORE::CString& fullText ) GUCEF_VIRTUAL_OVERRIDE { written.push_back( fullText ); }
    virtual void OnConversationError( UInt64, EStage stage, const CORE::CString&, bool spokenNotice ) GUCEF_VIRTUAL_OVERRIDE
    {
        SError error;
        error.stage = stage;
        error.notice = spokenNotice;
        errors.push_back( error );
    }
    virtual void OnTurnMetrics( const SPEECH::CSpokenTurnMetrics& m ) GUCEF_VIRTUAL_OVERRIDE { metrics.push_back( m ); }
    virtual void OnVoiceFallback( const CORE::CString& failedVoice, const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { fallbacks.push_back( failedVoice ); }

    //---- script

    void Answer( const char* first, const char* second = GUCEF_NULL, const char* third = GUCEF_NULL )
    {
        MT::CScopeMutex scope( lock );
        CORE::CString::StringVector pieces;
        pieces.push_back( first );
        if ( GUCEF_NULL != second )
            pieces.push_back( second );
        if ( GUCEF_NULL != third )
            pieces.push_back( third );
        answers.push_back( pieces );
    }

    size_t Turns( void ) const { MT::CScopeMutex scope( lock ); return turns.size(); }
    UInt32 Cancelled( void ) const { MT::CScopeMutex scope( lock ); return cancelled; }

    mutable MT::CMutex lock;
    std::deque< CORE::CString::StringVector > answers;
    UInt32 hold;                                    /**< that many responses wait until they are cancelled */
    bool fail;
    std::vector< SPEECH::CSpokenTurn > turns;
    UInt32 cancelled;
    std::vector< SHeardAnswer > heardAnswers;
    std::vector< UInt64 > dropped;
    std::vector< EState > states;
    std::vector< CORE::CString > heard;
    std::vector< CORE::CString > written;
    std::vector< SError > errors;
    std::vector< SPEECH::CSpokenTurnMetrics > metrics;
    std::vector< CORE::CString > fallbacks;
};

/*-------------------------------------------------------------------------*/

/** A conversation with stubs around it. The test is the audio device and the owner thread: one step is 20 ms of audio */
class CRig
{
    public:

    CRig( void )
        : settings(), recognizer( GUCEF_NEW CStubRecognizer() ), synthesizer( GUCEF_NEW CStubSynthesizer() ), application()
        , recognizerPtr( CORE::CTSharedPtr< SPEECH::CISpeechRecognizerBackend, MT::CMutex >( recognizer ) )
        , synthesizerPtr( CORE::CTSharedPtr< SPEECH::CISpeechSynthesizerBackend, MT::CMutex >( synthesizer ) ), conversation( GUCEF_NULL ), spokenFrames( 0 ), m_phase( 0.0 ), m_noise( 12345 )
    {
        settings.language = "en";
    }

    ~CRig()
    {
        GUCEF_DELETE conversation;
    }

    bool Start( bool withVoice = true )
    {
        conversation = GUCEF_NEW SPEECH::CSpokenConversation( settings, recognizerPtr,
                                                              withVoice ? synthesizerPtr : SPEECH::CISpeechSynthesizerBackendPtr(),
                                                              &application, &application );
        CORE::CString error;
        return conversation->Start( error );
    }

    /** Returns the speech frames of the step */
    UInt32 Step( bool voice )
    {
        std::vector< Float32 > input( ( InputRate * StepInMs ) / 1000 );
        for ( size_t i=0; i<input.size(); ++i )
        {
            m_noise = m_noise * 1103515245u + 12345u;
            const Float32 noise = ( (Float32) ( ( m_noise >> 16 ) & 0x7FFF ) / 32768.0f - 0.5f ) * 0.0002f;
            m_phase += 6.283185307179586 * 220.0 / InputRate;
            input[ i ] = ( voice ? 0.3f * (Float32) sin( m_phase ) : 0.0f ) + noise;
        }
        std::vector< Float32 > output( ( OutputRate * StepInMs ) / 1000 );
        conversation->ProcessInput( &input[ 0 ], (UInt32) input.size() );
        const UInt32 taken = conversation->ReadOutput( &output[ 0 ], (UInt32) output.size() );
        spokenFrames += taken;
        conversation->Pulse();
        MT::ThreadDelay( 2 );
        return taken;
    }

    void Run( UInt32 milliseconds, bool voice = false )
    {
        for ( UInt32 t=0; t<milliseconds; t+=StepInMs )
            Step( voice );
    }

    /** One phrase followed by the pause that ends it */
    void Utter( UInt32 milliseconds = 800 )
    {
        Run( 300 );
        Run( milliseconds, true );
        Run( 900 );
    }

    /** Runs silence until the condition holds, ten seconds of wall clock at most */
    template < typename TCondition >
    bool Until( TCondition condition )
    {
        for ( UInt32 i=0; i<4000; ++i )
        {
            if ( condition( *this ) )
                return true;
            Step( false );
        }
        return condition( *this );
    }

    SPEECH::CSpokenConversationSettings settings;
    CStubRecognizer* recognizer;
    CStubSynthesizer* synthesizer;
    CStubApplication application;
    SPEECH::CISpeechRecognizerBackendPtr recognizerPtr;
    SPEECH::CISpeechSynthesizerBackendPtr synthesizerPtr;
    SPEECH::CSpokenConversation* conversation;
    UInt64 spokenFrames;

    private:

    double m_phase;
    UInt32 m_noise;
};

/*-------------------------------------------------------------------------*/

static bool OneAnswerHeard( CRig& rig ) { return rig.application.heardAnswers.size() >= 1; }
static bool TwoAnswersHeard( CRig& rig ) { return rig.application.heardAnswers.size() >= 2; }
static bool AnError( CRig& rig ) { return !rig.application.errors.empty(); }
static bool Quiet( CRig& rig ) { return !rig.conversation->IsSpeaking() && !rig.application.states.empty() && SPEECH::ISpokenConversationListener::STATE_LISTENING == rig.application.states.back(); }
static bool Responding( CRig& rig ) { return rig.application.Turns() >= 1; }
static bool PlayedOneSecond( CRig& rig ) { return rig.spokenFrames >= OutputRate; }
static bool SynthesisHangs( CRig& rig ) { MT::CScopeMutex scope( rig.synthesizer->lock ); return rig.synthesizer->hanging; }

/** About 'pieces' stub pieces of 'pieceInMs' were played: resampling may shift a few frames */
static bool PlayedAbout( const CRig& rig, UInt32 pieces, UInt32 pieceInMs )
{
    const UInt64 expected = ( (UInt64) pieces * pieceInMs * OutputRate ) / 1000;
    return rig.spokenFrames + 200 >= expected && rig.spokenFrames <= expected + 200;
}

static const char* const Weather = "The weather in the harbour is sunny today.";
static const char* const Wind = "A strong wind is expected from the north tonight.";
static const char* const Advice = "Take a warm coat with you when you leave.";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpeechConversationTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING SpokenConversation TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefSPEECH.SpokenConversation" );

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: The greeting and texts to say are spoken without a turn" )
        try
        {
            CRig rig;
            rig.settings.greeting = "Hello there.";
            ASSERT_TRUE( rig.Start() );
            rig.conversation->Say( "One more thing." );
            rig.Run( 2000 );
            ASSERT_TRUE( rig.Until( &Quiet ) );
            const std::vector< CORE::CString > texts = rig.synthesizer->Texts();
            ASSERT_TRUE( 2 == texts.size() );
            if ( 2 == texts.size() )
                ASSERT_TRUE( texts[ 0 ] == "Hello there." && texts[ 1 ] == "One more thing." );
            ASSERT_TRUE( PlayedAbout( rig, 2, 500 ) );
            ASSERT_TRUE( 0 == rig.application.Turns() && rig.application.heardAnswers.empty() && rig.application.errors.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: What is said is answered, the answer is spoken sentence by sentence and reported as heard" )
        try
        {
            CRig rig;
            ASSERT_TRUE( rig.Start() );
            rig.recognizer->Expect( "what is the weather like", "en" );
            rig.application.Answer( "The weather in the harbour ", "is sunny today. A strong wind is expected ", "from the north tonight." );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
            ASSERT_TRUE( rig.Until( &Quiet ) );

            ASSERT_TRUE( 1 == rig.application.Turns() && 1 == rig.application.heard.size() && 1 == rig.application.written.size() );
            ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && 1 == rig.application.metrics.size() );
            if ( 1 == rig.application.Turns() && 1 == rig.application.heardAnswers.size() && 1 == rig.application.metrics.size() && 1 == rig.application.written.size() )
            {
                ASSERT_TRUE( 1 == rig.application.turns[ 0 ].id && rig.application.turns[ 0 ].heardText == "what is the weather like" );
                ASSERT_TRUE( rig.application.turns[ 0 ].language == "en" && rig.application.turns[ 0 ].carriedOver.IsNULLOrEmpty() );
                const CORE::CString full = CORE::CString( Weather ) + " " + Wind;
                ASSERT_TRUE( rig.application.written[ 0 ] == full );
                ASSERT_TRUE( rig.application.heardAnswers[ 0 ].text == full && !rig.application.heardAnswers[ 0 ].interrupted );
                const SPEECH::CSpokenTurnMetrics& metrics = rig.application.metrics[ 0 ];
                ASSERT_TRUE( 1 == metrics.turnId && !metrics.interrupted );
                ASSERT_TRUE( metrics.utteranceMs >= 800 && metrics.utteranceMs < 2200 );
                ASSERT_TRUE( metrics.transcriptMs <= metrics.doneMs && metrics.firstSpeechByteMs <= metrics.doneMs );
            }
            const std::vector< CORE::CString > texts = rig.synthesizer->Texts();
            ASSERT_TRUE( 2 == texts.size() );
            if ( 2 == texts.size() )
                ASSERT_TRUE( texts[ 0 ] == Weather && texts[ 1 ] == Wind );
            ASSERT_TRUE( 2 == rig.synthesizer->languages.size() && rig.synthesizer->languages[ 0 ] == "en" );
            ASSERT_TRUE( PlayedAbout( rig, 2, 500 ) );
            ASSERT_TRUE( rig.application.errors.empty() && rig.application.dropped.empty() );
            // speaking was reported between the listening
            bool spoke = false;
            for ( size_t i=0; i<rig.application.states.size(); ++i )
                spoke = spoke || SPEECH::ISpokenConversationListener::STATE_SPEAKING == rig.application.states[ i ];
            ASSERT_TRUE( spoke );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: A language that is heard is spoken in the regional variant of the configured one" )
        try
        {
            CRig rig;
            rig.settings.language = "en-GB";
            ASSERT_TRUE( rig.Start() );
            rig.recognizer->Expect( "what is the weather like", "en" );
            rig.application.Answer( "It is sunny in the harbour." );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
            ASSERT_TRUE( rig.Until( &Quiet ) );
            rig.recognizer->Expect( "hoe is het weer", "nl" );
            rig.application.Answer( "Het is zonnig in de haven." );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &TwoAnswersHeard ) );
            ASSERT_TRUE( 2 == rig.synthesizer->languages.size() );
            if ( 2 == rig.synthesizer->languages.size() )
                ASSERT_TRUE( rig.synthesizer->languages[ 0 ] == "en-GB" && rig.synthesizer->languages[ 1 ] == "nl" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: Noise without words starts no turn; a failed recognition and a failed answer speak their notices" )
        try
        {
            CRig rig;
            rig.settings.notHeardNotice = "I did not catch that.";
            rig.settings.noAnswerNotice = "I have no answer.";
            ASSERT_TRUE( rig.Start() );

            rig.recognizer->Expect( "" );
            rig.Utter();
            rig.Run( 400 );
            ASSERT_TRUE( 1 == rig.recognizer->Requests() && 0 == rig.application.Turns() && rig.synthesizer->Texts().empty() );

            rig.recognizer->Expect( "", "", true );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &AnError ) );
            rig.Run( 800 );
            ASSERT_TRUE( 1 == rig.application.errors.size() && 0 == rig.application.Turns() );
            if ( 1 == rig.application.errors.size() )
                ASSERT_TRUE( SPEECH::ISpokenConversationListener::STAGE_RECOGNITION == rig.application.errors[ 0 ].stage && rig.application.errors[ 0 ].notice );
            ASSERT_TRUE( 1 == rig.synthesizer->Texts().size() && rig.synthesizer->Texts().back() == "I did not catch that." );

            rig.application.errors.clear();
            rig.application.fail = true;
            rig.recognizer->Expect( "are you there" );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &AnError ) );
            ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
            ASSERT_TRUE( 1 == rig.application.errors.size() );
            if ( 1 == rig.application.errors.size() )
                ASSERT_TRUE( SPEECH::ISpokenConversationListener::STAGE_ANSWER == rig.application.errors[ 0 ].stage && rig.application.errors[ 0 ].notice );
            rig.Run( 800 );
            ASSERT_TRUE( 2 == rig.synthesizer->Texts().size() && rig.synthesizer->Texts().back() == "I have no answer." );
            ASSERT_TRUE( rig.application.written.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: A failed synthesis is reported once and the answer is still written; without a synthesizer answers are only written" )
        try
        {
            {
                CRig rig;
                rig.synthesizer->fail = true;
                ASSERT_TRUE( rig.Start() );
                rig.recognizer->Expect( "tell me the weather" );
                rig.application.Answer( "The weather in the harbour is sunny today. ", "A strong wind is expected from the north tonight." );
                rig.Utter();
                ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
                rig.Run( 200 );
                ASSERT_TRUE( 1 == rig.application.errors.size() && 1 == rig.application.written.size() );
                if ( 1 == rig.application.errors.size() )
                    ASSERT_TRUE( SPEECH::ISpokenConversationListener::STAGE_SYNTHESIS == rig.application.errors[ 0 ].stage && !rig.application.errors[ 0 ].notice );
                ASSERT_TRUE( 1 == rig.synthesizer->Texts().size() && 0 == rig.spokenFrames );
                if ( 1 == rig.application.heardAnswers.size() )
                    ASSERT_TRUE( rig.application.heardAnswers[ 0 ].text.IsNULLOrEmpty() );
            }
            {
                CRig rig;
                ASSERT_TRUE( rig.Start( false ) );
                rig.recognizer->Expect( "tell me the weather" );
                rig.application.Answer( Weather );
                rig.Utter();
                ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
                ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && rig.application.heardAnswers[ 0 ].text == Weather );
                ASSERT_TRUE( 0 == rig.spokenFrames && rig.application.errors.empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: SetVoice() changes the voice and synthesizer of what is spoken next; a chosen voice that fails gives way to the default one" )
        try
        {
            CRig rig;
            rig.settings.voice = "home";
            ASSERT_TRUE( rig.Start() );

            CStubSynthesizer* other = GUCEF_NEW CStubSynthesizer();
            const CORE::CTSharedPtr< SPEECH::CISpeechSynthesizerBackend, MT::CMutex > otherShared( other );
            const SPEECH::CISpeechSynthesizerBackendPtr otherPtr( otherShared );

            rig.conversation->Say( "This is the first voice." );
            rig.Run( 800 );
            rig.conversation->SetVoice( "visitor", otherPtr );
            rig.conversation->Say( "This is another voice." );
            rig.Run( 800 );
            ASSERT_TRUE( 1 == rig.synthesizer->Texts().size() && 1 == other->Texts().size() );
            ASSERT_TRUE( 1 == other->voices.size() && "visitor" == other->voices[ 0 ] );
            ASSERT_TRUE( rig.application.fallbacks.empty() );

            other->failVoice = "visitor";
            const UInt64 spokenBefore = rig.spokenFrames;
            rig.conversation->Say( "This one cannot be said." );
            rig.Run( 1200 );
            ASSERT_TRUE( 2 == rig.synthesizer->Texts().size() && rig.spokenFrames > spokenBefore );
            ASSERT_TRUE( 2 == rig.synthesizer->voices.size() && "home" == rig.synthesizer->voices[ 1 ] );
            ASSERT_TRUE( 1 == rig.application.fallbacks.size() && "visitor" == rig.application.fallbacks[ 0 ] );

            // the conversation stays with its own voice
            rig.conversation->Say( "Back to normal." );
            rig.Run( 800 );
            ASSERT_TRUE( 3 == rig.synthesizer->Texts().size() && 2 == other->Texts().size() );
            ASSERT_TRUE( 1 == rig.application.fallbacks.size() && rig.application.errors.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: Going on talking while nothing is audible drops the turn and carries its words into the next" )
        try
        {
            CRig rig;
            ASSERT_TRUE( rig.Start() );
            rig.recognizer->Expect( "please book a table" );
            rig.recognizer->Expect( "for four people" );
            rig.application.hold = 1;
            rig.application.Answer( "" );
            rig.application.Answer( "A table for four it is." );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &Responding ) );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
            ASSERT_TRUE( 1 == rig.application.dropped.size() && 1 == rig.application.dropped[ 0 ] );
            ASSERT_TRUE( 2 == rig.application.Turns() && 1 == rig.application.Cancelled() );
            if ( 2 == rig.application.Turns() )
            {
                ASSERT_TRUE( rig.application.turns[ 1 ].heardText == "for four people" );
                ASSERT_TRUE( rig.application.turns[ 1 ].carriedOver == "please book a table" );
            }
            ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && 2 == rig.application.heardAnswers[ 0 ].turnId && !rig.application.heardAnswers[ 0 ].interrupted );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: Words spoken over the answer stop it, the application hears how far it got and the words are the next turn" )
        try
        {
            CRig rig;
            rig.synthesizer->pieceInMs = 3000;
            ASSERT_TRUE( rig.Start() );
            rig.recognizer->Expect( "what is the weather like" );
            rig.application.Answer( Weather, " A strong wind is expected from the north tonight.", " Take a warm coat with you when you leave." );
            rig.Utter();
            rig.spokenFrames = 0;
            ASSERT_TRUE( rig.Until( &PlayedOneSecond ) );

            rig.recognizer->Expect( "stop please, play some music instead" );
            rig.application.Answer( "Music it is." );
            rig.Run( 500, true );
            // the voice has paused the speech
            ASSERT_FALSE( rig.conversation->IsSpeaking() );
            UInt32 whileTalking = 0;
            for ( int i=0; i<10; ++i )
                whileTalking += rig.Step( true );
            ASSERT_TRUE( 0 == whileTalking );
            rig.Run( 900 );
            ASSERT_TRUE( rig.Until( &TwoAnswersHeard ) );
            ASSERT_TRUE( 2 == rig.application.heardAnswers.size() && 2 == rig.application.Turns() );
            if ( 2 == rig.application.heardAnswers.size() && 2 == rig.application.Turns() )
            {
                ASSERT_TRUE( 1 == rig.application.heardAnswers[ 0 ].turnId && rig.application.heardAnswers[ 0 ].interrupted );
                ASSERT_TRUE( rig.application.heardAnswers[ 0 ].text == Weather );
                ASSERT_TRUE( rig.application.turns[ 1 ].heardText == "stop please, play some music instead" );
                ASSERT_TRUE( 2 == rig.application.heardAnswers[ 1 ].turnId && rig.application.heardAnswers[ 1 ].text == "Music it is." );
            }
            ASSERT_TRUE( rig.application.dropped.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: An echo of the answer and voice that comes to nothing only pause it" )
        try
        {
            CRig rig;
            rig.synthesizer->pieceInMs = 3000;
            rig.settings.bargeInInMs = 100;
            rig.settings.minUtteranceInMs = 600;
            ASSERT_TRUE( rig.Start() );
            rig.recognizer->Expect( "what is the weather like" );
            rig.application.Answer( Weather );
            rig.Utter();
            ASSERT_TRUE( rig.Until( &PlayedOneSecond ) );

            // a cough: long enough to pause, too short to be an utterance
            rig.Run( 200, true );
            ASSERT_FALSE( rig.conversation->IsSpeaking() );
            rig.Run( 900 );
            ASSERT_TRUE( rig.conversation->IsSpeaking() );
            ASSERT_TRUE( 1 == rig.recognizer->Requests() );

            // the speaker's own words coming back through the microphone
            rig.recognizer->Expect( "weather in the harbour" );
            rig.Run( 800, true );
            rig.Run( 900 );
            ASSERT_TRUE( rig.Until( &OneAnswerHeard ) );
            ASSERT_TRUE( 2 == rig.recognizer->Requests() && 1 == rig.application.Turns() );
            ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && !rig.application.heardAnswers[ 0 ].interrupted );
            ASSERT_TRUE( PlayedAbout( rig, 1, 3000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: BARGEIN_STOP and Interrupt() end the answer; with BARGEIN_OFF what is said waits for it to end" )
        try
        {
            {
                CRig rig;
                rig.synthesizer->pieceInMs = 3000;
                rig.settings.bargeInMode = SPEECH::CSpokenConversationSettings::BARGEIN_STOP;
                ASSERT_TRUE( rig.Start() );
                rig.recognizer->Expect( "what is the weather like" );
                rig.application.Answer( Weather );
                rig.Utter();
                rig.spokenFrames = 0;
                ASSERT_TRUE( rig.Until( &PlayedOneSecond ) );
                rig.Run( 500, true );
                ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && rig.application.heardAnswers[ 0 ].interrupted );
                rig.Run( 900 );
                ASSERT_FALSE( rig.conversation->IsSpeaking() );
                ASSERT_TRUE( rig.spokenFrames < 2 * OutputRate );
            }
            {
                CRig rig;
                rig.synthesizer->pieceInMs = 3000;
                ASSERT_TRUE( rig.Start() );
                rig.recognizer->Expect( "what is the weather like" );
                rig.application.Answer( Weather );
                rig.Utter();
                rig.spokenFrames = 0;
                ASSERT_TRUE( rig.Until( &PlayedOneSecond ) );
                rig.conversation->Interrupt();
                rig.Run( 100 );
                ASSERT_TRUE( 1 == rig.application.heardAnswers.size() && rig.application.heardAnswers[ 0 ].interrupted );
                ASSERT_TRUE( rig.application.heardAnswers[ 0 ].text == Weather );
                ASSERT_FALSE( rig.conversation->IsSpeaking() );
            }
            {
                CRig rig;
                rig.synthesizer->pieceInMs = 3000;
                rig.settings.bargeInMode = SPEECH::CSpokenConversationSettings::BARGEIN_OFF;
                ASSERT_TRUE( rig.Start() );
                rig.recognizer->Expect( "what is the weather like" );
                rig.application.Answer( Weather );
                rig.Utter();
                rig.spokenFrames = 0;
                ASSERT_TRUE( rig.Until( &PlayedOneSecond ) );
                rig.recognizer->Expect( "and what about tomorrow" );
                rig.application.Answer( "Tomorrow it rains." );
                rig.Run( 500, true );
                rig.Run( 900 );
                ASSERT_TRUE( rig.conversation->IsSpeaking() );
                ASSERT_TRUE( 1 == rig.recognizer->Requests() );
                ASSERT_TRUE( rig.Until( &TwoAnswersHeard ) );
                ASSERT_TRUE( 2 == rig.application.heardAnswers.size() && !rig.application.heardAnswers[ 0 ].interrupted && !rig.application.heardAnswers[ 1 ].interrupted );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: Stop() cancels a responder and a synthesis that block, and speech that waits for room" )
        try
        {
            {
                CRig rig;
                ASSERT_TRUE( rig.Start() );
                rig.recognizer->Expect( "think about this" );
                rig.application.hold = 1;
                rig.Utter();
                ASSERT_TRUE( rig.Until( &Responding ) );
                rig.conversation->Stop();
                ASSERT_TRUE( 1 == rig.application.Cancelled() );
                ASSERT_TRUE( rig.application.heardAnswers.empty() );
                // stopped: audio goes nowhere and nothing is called anymore
                rig.Run( 200, true );
                ASSERT_TRUE( 0 == rig.spokenFrames && 1 == rig.recognizer->Requests() );
            }
            {
                CRig rig;
                rig.synthesizer->hang = true;
                rig.settings.greeting = "Hello there.";
                ASSERT_TRUE( rig.Start() );
                ASSERT_TRUE( rig.Until( &SynthesisHangs ) );
                rig.conversation->Stop();
                ASSERT_TRUE( 0 == rig.spokenFrames );
            }
            {
                CRig rig;
                rig.synthesizer->pieceInMs = 5000;
                rig.settings.outputBufferInMs = 500;
                rig.settings.greeting = "Hello there.";
                ASSERT_TRUE( rig.Start() );
                rig.Run( 200 );
                rig.conversation->Stop();
                ASSERT_FALSE( rig.conversation->IsSpeaking() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
