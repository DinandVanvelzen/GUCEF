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

#ifndef GUCEF_SPEECH_CSPEAKERSESSION_H
#include "gucefSPEECH_CSpeakerSession.h"
#define GUCEF_SPEECH_CSPEAKERSESSION_H
#endif /* GUCEF_SPEECH_CSPEAKERSESSION_H ? */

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
using namespace GUCEF::SPEECH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 Dimension = 192;
static const char* const ModelId = "synthetic-192";

/** Seeded numbers: the same seed gives the same embedding on every machine */
class CNumbers
{
    public:

    explicit CNumbers( UInt32 seed ) : m_state( seed * 2654435761u + 12345u ) {}

    Float64 Uniform( void )
    {
        m_state = m_state * 1664525u + 1013904223u;
        return ( (Float64) ( m_state >> 8 ) / 16777216.0 ) - 0.5;
    }

    /** About normal: the sum of four uniforms */
    Float64 Gauss( void ) { return ( Uniform() + Uniform() + Uniform() + Uniform() ) * 1.7320508; }

    private:

    UInt32 m_state;
};

static TSpeakerEmbedding
RandomUnit( UInt32 seed )
{
    CNumbers numbers( seed );
    TSpeakerEmbedding v( Dimension );
    for ( UInt32 i=0; i<Dimension; ++i )
        v[ i ] = (Float32) numbers.Gauss();
    CSpeakerVerifier::Normalise( v );
    return v;
}

/** A unit vector whose cosine with 'centre' is 'score', in a direction of its own that 'seed' picks */
static TSpeakerEmbedding
AtScore( const TSpeakerEmbedding& centre, Float32 score, UInt32 seed )
{
    TSpeakerEmbedding other = RandomUnit( seed );
    // the part of 'other' that is not along the centre
    const Float32 along = CSpeakerVerifier::Cosine( other, centre );
    for ( UInt32 i=0; i<Dimension; ++i )
        other[ i ] -= along * centre[ i ];
    CSpeakerVerifier::Normalise( other );
    const Float32 side = (Float32) sqrt( 1.0 - (Float64) score * score );
    TSpeakerEmbedding v( Dimension );
    for ( UInt32 i=0; i<Dimension; ++i )
        v[ i ] = score * centre[ i ] + side * other[ i ];
    CSpeakerVerifier::Normalise( v );
    return v;
}

static CSpeakerEmbeddingResult
Turn( const TSpeakerEmbedding& embedding, UInt32 speechMs, const char* model = ModelId )
{
    CSpeakerEmbeddingResult result;
    result.embedding = embedding;
    result.modelId = model;
    result.speechMs = speechMs;
    return result;
}

static CSpeakerEmbeddingResult
EngineDown( void )
{
    CSpeakerEmbeddingResult result;
    result.Fail( SPEECHERROR_UNREACHABLE, "the engine is away" );
    return result;
}

/** Enrolment samples of a speaker: each a little different, 4 s of speech */
static std::vector< CSpeakerEmbeddingResult >
Samples( const TSpeakerEmbedding& centre, UInt32 count, UInt32 seed, Float32 score = 0.85f )
{
    std::vector< CSpeakerEmbeddingResult > samples;
    for ( UInt32 i=0; i<count; ++i )
        samples.push_back( Turn( AtScore( centre, score, seed + i ), 4000 ) );
    return samples;
}

static bool
Near( Float32 a, Float32 b, Float32 margin = 0.01f )
{
    return a > b - margin && a < b + margin;
}

/** The voiceprint of a synthetic speaker */
static CVoiceprint
Enrolled( const CSpeakerVerifier& verifier, const TSpeakerEmbedding& centre, const char* id = "alice" )
{
    CVoiceprint voiceprint;
    CString reason;
    verifier.Enrol( id, Samples( centre, 5, 100 ), 1700000000, voiceprint, reason );
    return voiceprint;
}

/*-------------------------------------------------------------------------*/

/** An embedder that answers what the test scripted, in order, after an optional wait: no engine, no network */
class CFakeEmbedder : public CISpeakerEmbedderBackend
{
    public:

    struct SScript
    {
        CSpeakerEmbeddingResult result;
        UInt32 delayInMs;
    };

    CFakeEmbedder( void ) : lock(), scripts(), requests( 0 ), lastAudioBytes( 0 ), name( "fake" ) {}

    void Expect( const CSpeakerEmbeddingResult& result, UInt32 delayInMs = 0 )
    {
        MT::CScopeMutex scope( lock );
        SScript script;
        script.result = result;
        script.delayInMs = delayInMs;
        scripts.push_back( script );
    }

    UInt32 Requests( void ) const { MT::CScopeMutex scope( lock ); return requests; }

    virtual const CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return name; }
    virtual bool Configure( const CSpeechEngineSettings&, CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void GetCapabilities( CSpeakerEmbedderCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE { capabilities.dimension = Dimension; capabilities.modelId = ModelId; }
    virtual bool Probe( CSpeechEngineStatus& ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool Embed( const CSpeakerEmbeddingRequest& request, const TSpeechCancelTokenPtr& cancel, CSpeakerEmbeddingResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        SScript script;
        script.delayInMs = 0;
        {
            MT::CScopeMutex scope( lock );
            ++requests;
            lastAudioBytes = request.audio.GetDataSize();
            if ( !scripts.empty() )
            {
                script = scripts.front();
                scripts.pop_front();
            }
            else
                script.result.Fail( SPEECHERROR_ENGINE, "nothing scripted" );
        }
        for ( UInt32 waited=0; waited<script.delayInMs && !IsSpeechCancelled( cancel ); waited+=5 )
            MT::ThreadDelay( 5 );
        result = script.result;
        return SPEECHERROR_NONE == result.errorKind;
    }

    mutable MT::CMutex lock;
    std::deque< SScript > scripts;
    UInt32 requests;
    UInt32 lastAudioBytes;
    CString name;
};

/*-------------------------------------------------------------------------*/

class CFakeRecognizer : public CISpeechRecognizerBackend
{
    public:

    CFakeRecognizer( void ) : delayInMs( 0 ), name( "fake" ) {}

    virtual const CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return name; }
    virtual bool Configure( const CSpeechEngineSettings&, CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void GetCapabilities( CSpeechRecognizerCapabilities& ) const GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Probe( CSpeechEngineStatus& ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool Transcribe( const CSpeechRecognitionRequest&, const TSpeechCancelTokenPtr&, CSpeechRecognitionResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( delayInMs > 0 )
            MT::ThreadDelay( delayInMs );
        result.Clear();
        result.text = "show me the numbers";
        result.language = "en";
        return true;
    }

    UInt32 delayInMs;
    CString name;
};

/*-------------------------------------------------------------------------*/

/** Answers every turn with a short text and records the order of what the conversation tells */
class CRecordingApplication : public ISpokenConversationResponder
                            , public ISpokenConversationListener
{
    public:

    CRecordingApplication( void ) : lock(), events(), embeddings() {}

    virtual bool Respond( const CSpokenTurn&, ISpokenAnswerSink& sink, const TSpeechCancelTokenPtr&, CString& ) GUCEF_VIRTUAL_OVERRIDE
    {
        sink.OnAnswerText( "Here they are." );
        return true;
    }
    virtual void OnAnswerHeard( UInt64, const CString&, bool ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnTurnDropped( UInt64 ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void OnConversationState( EState ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnHeard( UInt64 turnId, const CString&, const CString& ) GUCEF_VIRTUAL_OVERRIDE
    {
        events.push_back( "heard:" + CORE::ToString( (UInt32) turnId ) );
    }
    virtual void OnAnswerWritten( UInt64, const CString& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnConversationError( UInt64, EStage, const CString&, bool ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnTurnMetrics( const CSpokenTurnMetrics& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnSpeakerEmbedded( UInt64 turnId, const CSpeakerEmbeddingResult& embedding ) GUCEF_VIRTUAL_OVERRIDE
    {
        events.push_back( "speaker:" + CORE::ToString( (UInt32) turnId ) );
        embeddings.push_back( embedding );
    }

    mutable MT::CMutex lock;
    std::vector< CString > events;
    std::vector< CSpeakerEmbeddingResult > embeddings;
};

/*-------------------------------------------------------------------------*/

/** A conversation with fakes around it. The test is the audio device and the owner thread: one step is 20 ms of audio */
class CRig
{
    public:

    CRig( void )
        : settings(), recognizer( GUCEF_NEW CFakeRecognizer() ), embedder( GUCEF_NEW CFakeEmbedder() ), application()
        , recognizerPtr( CORE::CTSharedPtr< CISpeechRecognizerBackend, MT::CMutex >( recognizer ) )
        , embedderPtr( CORE::CTSharedPtr< CISpeakerEmbedderBackend, MT::CMutex >( embedder ) )
        , conversation( GUCEF_NULL ), m_phase( 0.0 ), m_noise( 4321 )
    {
        settings.language = "en";
    }

    ~CRig() { GUCEF_DELETE conversation; }

    bool Start( bool withEmbedder )
    {
        if ( withEmbedder )
            settings.speakerEmbedder = embedderPtr;
        conversation = GUCEF_NEW CSpokenConversation( settings, recognizerPtr, CISpeechSynthesizerBackendPtr(), &application, &application );
        CString error;
        return conversation->Start( error );
    }

    void Step( bool voice )
    {
        std::vector< Float32 > input( 16000 * 20 / 1000 );
        for ( size_t i=0; i<input.size(); ++i )
        {
            m_noise = m_noise * 1103515245u + 12345u;
            const Float32 noise = ( (Float32) ( ( m_noise >> 16 ) & 0x7FFF ) / 32768.0f - 0.5f ) * 0.0002f;
            m_phase += 6.283185307179586 * 220.0 / 16000;
            input[ i ] = ( voice ? 0.3f * (Float32) sin( m_phase ) : 0.0f ) + noise;
        }
        conversation->ProcessInput( &input[ 0 ], (UInt32) input.size() );
        conversation->Pulse();
        MT::ThreadDelay( 2 );
    }

    void Run( UInt32 milliseconds, bool voice = false )
    {
        for ( UInt32 t=0; t<milliseconds; t+=20 )
            Step( voice );
    }

    void Utter( void )
    {
        Run( 300 );
        Run( 800, true );
        Run( 900 );
    }

    /** Runs silence until the application heard 'count' turns, ten seconds of wall clock at most */
    bool UntilHeard( size_t count )
    {
        for ( UInt32 i=0; i<4000; ++i )
        {
            size_t heard = 0;
            for ( size_t e=0; e<application.events.size(); ++e )
                if ( 0 == strncmp( application.events[ e ].C_String(), "heard:", 6 ) )
                    ++heard;
            if ( heard >= count )
                return true;
            Step( false );
        }
        return false;
    }

    CSpokenConversationSettings settings;
    CFakeRecognizer* recognizer;
    CFakeEmbedder* embedder;
    CRecordingApplication application;
    CISpeechRecognizerBackendPtr recognizerPtr;
    CISpeakerEmbedderBackendPtr embedderPtr;
    CSpokenConversation* conversation;

    private:

    double m_phase;
    UInt32 m_noise;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpeakerVerifierTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING SpeakerVerifier TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefSPEECH.SpeakerVerifier" );

    const TSpeakerEmbedding alice = RandomUnit( 1 );
    const TSpeakerEmbedding bob = RandomUnit( 2 );
    const CSpeakerVerifierSettings defaults;

    GUCEF_TESTFW_TESTCASE( "SpeakerVerifier: The synthetic speakers behave as the tests assume" )
        try
        {
            ASSERT_TRUE( Near( CSpeakerVerifier::Cosine( alice, alice ), 1.0f, 0.0001f ) );
            ASSERT_TRUE( CSpeakerVerifier::Cosine( alice, bob ) < 0.25f && CSpeakerVerifier::Cosine( alice, bob ) > -0.25f );
            ASSERT_TRUE( Near( CSpeakerVerifier::Cosine( alice, AtScore( alice, 0.7f, 5 ) ), 0.7f, 0.001f ) );
            // two different vectors at the same score are not the same recording
            ASSERT_TRUE( CSpeakerVerifier::Cosine( AtScore( alice, 0.7f, 5 ), AtScore( alice, 0.7f, 6 ) ) < 0.8f );
            // vectors of different sizes or without length do not compare
            ASSERT_TRUE( CSpeakerVerifier::Cosine( alice, TSpeakerEmbedding( 3, 1.0f ) ) < -1.5f );
            ASSERT_TRUE( CSpeakerVerifier::Cosine( TSpeakerEmbedding( Dimension, 0.0f ), alice ) < -1.5f );
            TSpeakerEmbedding bad( Dimension, 0.0f );
            ASSERT_FALSE( CSpeakerVerifier::Normalise( bad ) );
            CString error;
            ASSERT_TRUE( defaults.Validate( error ) );
            CSpeakerVerifierSettings upside;
            upside.rejectScore = 0.7f;
            ASSERT_FALSE( upside.Validate( error ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerVerifier: A voiceprint is text and back, holds no audio, and a damaged text is not a voiceprint" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );
            ASSERT_TRUE( voiceprint.IsValid() && Dimension == voiceprint.GetDimension() && 5 == voiceprint.enrolmentCount && 20000 == voiceprint.totalSpeechMs );
            const CString text = voiceprint.Serialize();
            CVoiceprint back;
            ASSERT_TRUE( CVoiceprint::Parse( text, back ) );
            ASSERT_TRUE( back.speakerId == "alice" && back.modelId == ModelId && 1700000000 == back.createdAtUnixSecs && 5 == back.enrolmentCount );
            ASSERT_TRUE( CSpeakerVerifier::Cosine( back.mean, voiceprint.mean ) > 0.9999f );
            ASSERT_TRUE( Near( back.consistency, voiceprint.consistency, 0.001f ) );

            CVoiceprint junk;
            ASSERT_FALSE( CVoiceprint::Parse( "", junk ) );
            ASSERT_FALSE( CVoiceprint::Parse( "not a voiceprint", junk ) );
            ASSERT_FALSE( CVoiceprint::Parse( "gucef-voiceprint-2\n" + CString( text.STL_String().substr( text.STL_String().find( '\n' ) + 1 ).c_str() ), junk ) );
            // cut short, or with another size than it says
            ASSERT_FALSE( CVoiceprint::Parse( CString( text.STL_String().substr( 0, text.Length() - 60 ).c_str() ), junk ) );
            std::string wrongDim = text.STL_String();
            wrongDim.replace( wrongDim.find( "dim=192" ), 7, "dim=191" );
            ASSERT_FALSE( CVoiceprint::Parse( CString( wrongDim.c_str() ), junk ) );
            // not of unit length
            std::string scaled = text.STL_String();
            const size_t meanAt = scaled.find( "mean=" );
            scaled.insert( meanAt + 5, "7" );
            ASSERT_FALSE( CVoiceprint::Parse( CString( scaled.c_str() ), junk ) );
            ASSERT_FALSE( junk.IsValid() );

            CMemoryVoiceprintStore store;
            CVoiceprint loaded;
            ASSERT_FALSE( store.Load( "alice", loaded ) );
            ASSERT_TRUE( store.Store( voiceprint ) );
            ASSERT_FALSE( store.Store( CVoiceprint() ) );
            ASSERT_TRUE( store.Load( "alice", loaded ) && loaded.speakerId == "alice" );
            CORE::CString::StringVector ids;
            ASSERT_TRUE( store.List( ids ) && 1 == ids.size() );
            ASSERT_TRUE( store.Remove( "alice" ) && store.Remove( "alice" ) && !store.Load( "alice", loaded ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerVerifier: Enrolment needs enough consistent speech of one voice and one model" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            CVoiceprint voiceprint;
            CString reason;
            ASSERT_TRUE( verifier.Enrol( "alice", Samples( alice, 4, 100 ), 1, voiceprint, reason ) );
            ASSERT_TRUE( CSpeakerVerifier::Score( voiceprint, alice ) > 0.9f && CSpeakerVerifier::Score( voiceprint, bob ) < 0.3f );
            ASSERT_TRUE( voiceprint.consistency > 0.5f );

            ASSERT_FALSE( verifier.Enrol( "alice", Samples( alice, 3, 100 ), 1, voiceprint, reason ) );
            ASSERT_FALSE( voiceprint.IsValid() && !reason.IsNULLOrEmpty() );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            ASSERT_FALSE( verifier.Enrol( "", Samples( alice, 4, 100 ), 1, voiceprint, reason ) );

            // a sample with too little speech, or with an error, or of another model
            std::vector< CSpeakerEmbeddingResult > samples = Samples( alice, 4, 100 );
            samples[ 2 ].speechMs = 2000;
            ASSERT_FALSE( verifier.Enrol( "alice", samples, 1, voiceprint, reason ) );
            samples = Samples( alice, 4, 100 );
            samples[ 1 ] = EngineDown();
            ASSERT_FALSE( verifier.Enrol( "alice", samples, 1, voiceprint, reason ) );
            samples = Samples( alice, 4, 100 );
            samples[ 3 ].modelId = "another-model";
            ASSERT_FALSE( verifier.Enrol( "alice", samples, 1, voiceprint, reason ) );

            // two voices: the samples of the second stand out, also when they are as many as the first
            samples = Samples( alice, 4, 100 );
            std::vector< CSpeakerEmbeddingResult > others = Samples( bob, 2, 200 );
            samples.push_back( others[ 0 ] );
            samples.push_back( others[ 1 ] );
            ASSERT_FALSE( verifier.Enrol( "alice", samples, 1, voiceprint, reason ) );
            samples = Samples( alice, 3, 100 );
            others = Samples( bob, 3, 200 );
            samples.insert( samples.end(), others.begin(), others.end() );
            ASSERT_FALSE( verifier.Enrol( "alice", samples, 1, voiceprint, reason ) );
            ASSERT_FALSE( voiceprint.IsValid() );
            // the reason says nothing of scores
            ASSERT_TRUE( std::string::npos == reason.STL_String().find( "0." ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerVerifier: One embedding passes only with enough speech and a high score; anything unclear is inconclusive" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );

            CSpeakerCheck check = verifier.Verify( &voiceprint, Turn( AtScore( alice, 0.80f, 11 ), 7000 ), 5 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == check.decision && check.score > 0.65f && check.score < 0.95f && 7000 == check.speechMs && 5 == check.atMs );

            // the edges of the accept score and the speech
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.62f, 12 ), 6000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == check.decision );
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.58f, 13 ), 7000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_BELOW_ACCEPT == check.reason );
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.9f, 14 ), 5900 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_TOO_SHORT == check.reason );

            // another voice with enough speech to say so fails; with too little speech it says nothing
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.1f, 15 ), 3000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_FAIL == check.decision && SPEAKERREASON_OTHER_VOICE == check.reason );
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.1f, 15 ), 600 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_TOO_SHORT == check.reason );
            check = verifier.Verify( &voiceprint, Turn( AtScore( voiceprint.mean, 0.4f, 16 ), 7000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision );

            // nothing to compare with, nothing known, another model, another size: never a pass
            check = verifier.Verify( GUCEF_NULL, Turn( alice, 7000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_NOT_ENROLLED == check.reason );
            check = verifier.Verify( &voiceprint, EngineDown(), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_ENGINE_ERROR == check.reason );
            check = verifier.Verify( &voiceprint, Turn( alice, 7000, "another-model" ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_MODEL_MISMATCH == check.reason );
            check = verifier.Verify( &voiceprint, Turn( TSpeakerEmbedding( 64, 0.125f ), 7000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_MODEL_MISMATCH == check.reason );
            check = verifier.Verify( &voiceprint, Turn( TSpeakerEmbedding(), 7000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: Speech accumulates over turns until it is enough, then the session is verified" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );
            CSpeakerSession session( defaults, &voiceprint );
            ASSERT_TRUE( CSpeakerSession::STATE_UNVERIFIED == session.GetState( 0 ) );

            CSpeakerCheck check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.70f, 21 ), 2500 ), 1000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_TOO_SHORT == check.reason && 2500 == check.speechMs );
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.70f, 22 ), 2500 ), 6000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && 5000 == check.speechMs );
            ASSERT_FALSE( session.IsVerified( 6000 ) );
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.70f, 23 ), 2500 ), 11000 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == check.decision && 7500 == check.speechMs );
            ASSERT_TRUE( check.score >= defaults.acceptScore );
            ASSERT_TRUE( session.IsVerified( 11000 ) && 11000 == session.GetVerifiedAtMs() );

            // one long turn is enough on its own
            CSpeakerSession single( defaults, &voiceprint );
            ASSERT_TRUE( SPEAKERDECISION_PASS == single.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 24 ), 7000 ), 0 ).decision && single.IsVerified( 0 ) );

            // turns that resemble the voice too little do not add up to anything
            CSpeakerSession weak( defaults, &voiceprint );
            for ( UInt32 i=0; i<6; ++i )
                weak.AddTurn( Turn( AtScore( voiceprint.mean, 0.40f, 30 + i ), 3000 ), 1000 + i * 3000 );
            ASSERT_FALSE( weak.IsVerified( 20000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: A verified session holds while later turns match, and short turns neither hold nor drop it" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );
            CSpeakerSession session( defaults, &voiceprint );
            ASSERT_TRUE( SPEAKERDECISION_PASS == session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 41 ), 7000 ), 0 ).decision );

            // a later turn that matches enough: held, and the time is renewed
            CSpeakerCheck check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.55f, 42 ), 2000 ), 60000 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == check.decision && session.IsVerified( 60000 ) && 60000 == session.GetVerifiedAtMs() );
            // 60 s after that is still within the window of the renewed turn, 130 s is not
            ASSERT_TRUE( session.IsVerified( 119000 ) );
            ASSERT_FALSE( session.IsVerified( 190000 ) );

            // a turn with too little speech says nothing: not a pass, not a drop, no renewal
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.55f, 43 ), 400 ), 100000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_TOO_SHORT == check.reason );
            ASSERT_TRUE( session.IsVerified( 100000 ) && 60000 == session.GetVerifiedAtMs() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: Another voice drops the session at once and what was accumulated is thrown away" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );
            CSpeakerSession session( defaults, &voiceprint );
            ASSERT_TRUE( SPEAKERDECISION_PASS == session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 51 ), 7000 ), 0 ).decision );

            CSpeakerCheck check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.1f, 52 ), 2500 ), 10000 );
            ASSERT_TRUE( SPEAKERDECISION_FAIL == check.decision && SPEAKERREASON_OTHER_VOICE == check.reason );
            ASSERT_FALSE( session.IsVerified( 10000 ) );
            ASSERT_TRUE( CSpeakerSession::STATE_UNVERIFIED == session.GetState( 10000 ) );

            // the owner takes the phone back: 2.5 s is not enough, what came before the other voice does not count
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 53 ), 2500 ), 15000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && 2500 == check.speechMs );
            ASSERT_FALSE( session.IsVerified( 15000 ) );
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 54 ), 4000 ), 20000 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == check.decision && session.IsVerified( 20000 ) );

            // a turn that resembles the voice only a little (not another voice, not the owner) ends the hold too
            check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.38f, 55 ), 3000 ), 30000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_BELOW_CONTINUE == check.reason );
            ASSERT_FALSE( session.IsVerified( 30000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: The window lapses, also for speech that is waiting to be enough" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );
            CSpeakerSession session( defaults, &voiceprint );
            ASSERT_TRUE( SPEAKERDECISION_PASS == session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 61 ), 7000 ), 1000 ).decision );
            ASSERT_TRUE( session.IsVerified( 121000 ) );
            ASSERT_FALSE( session.IsVerified( 121001 ) );
            ASSERT_TRUE( CSpeakerSession::STATE_UNVERIFIED == session.GetState( 200000 ) && 0 != session.GetVerifiedAtMs() );
            // the next turn after the lapse starts again: 2.5 s of speech is not enough
            const CSpeakerCheck check = session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 62 ), 2500 ), 200000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && 2500 == check.speechMs && 0 == session.GetVerifiedAtMs() );

            // speech older than the window does not add to speech that comes now
            CSpeakerSession slow( defaults, &voiceprint );
            slow.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 63 ), 3500 ), 0 );
            const CSpeakerCheck later = slow.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 64 ), 3500 ), 200000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == later.decision && 3500 == later.speechMs );
            const CSpeakerCheck soon = slow.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 65 ), 3500 ), 205000 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == soon.decision && 7000 == soon.speechMs );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: No voiceprint, an engine error, another model or a replayed recording never verify and drop what was verified" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint voiceprint = Enrolled( verifier, alice );

            CSpeakerSession none( defaults, GUCEF_NULL );
            ASSERT_TRUE( CSpeakerSession::STATE_UNKNOWN == none.GetState( 0 ) );
            CSpeakerCheck check = none.AddTurn( Turn( alice, 9000 ), 0 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_NOT_ENROLLED == check.reason );
            ASSERT_FALSE( none.IsVerified( 0 ) );
            CVoiceprint invalid;
            CSpeakerSession bad( defaults, &invalid );
            ASSERT_FALSE( bad.AddTurn( Turn( alice, 9000 ), 0 ).decision == SPEAKERDECISION_PASS );

            CSpeakerSession session( defaults, &voiceprint );
            ASSERT_TRUE( SPEAKERDECISION_PASS == session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 71 ), 7000 ), 0 ).decision );
            check = session.AddTurn( EngineDown(), 5000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_ENGINE_ERROR == check.reason );
            ASSERT_FALSE( session.IsVerified( 5000 ) );
            ASSERT_TRUE( CSpeakerSession::STATE_UNKNOWN == session.GetState( 5000 ) );
            // it recovers by speech, not by time
            ASSERT_TRUE( SPEAKERDECISION_PASS == session.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 72 ), 7000 ), 9000 ).decision );

            check = session.AddTurn( Turn( alice, 3000, "another-model" ), 12000 );
            ASSERT_TRUE( SPEAKERREASON_MODEL_MISMATCH == check.reason && !session.IsVerified( 12000 ) );

            // the same recording twice: embeddings of two real utterances are never the same
            CSpeakerSession replay( defaults, &voiceprint );
            const TSpeakerEmbedding recording = AtScore( voiceprint.mean, 0.8f, 73 );
            ASSERT_TRUE( SPEAKERDECISION_PASS == replay.AddTurn( Turn( recording, 7000 ), 0 ).decision );
            check = replay.AddTurn( Turn( recording, 7000 ), 20000 );
            ASSERT_TRUE( SPEAKERDECISION_INCONCLUSIVE == check.decision && SPEAKERREASON_REPLAY_SUSPECT == check.reason );
            ASSERT_FALSE( replay.IsVerified( 20000 ) );
            // a different utterance of the same voice is no replay
            replay.Reset();
            ASSERT_TRUE( SPEAKERDECISION_PASS == replay.AddTurn( Turn( AtScore( voiceprint.mean, 0.8f, 74 ), 7000 ), 30000 ).decision );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeakerSession: Two voiceprints of the household do not verify each other" )
        try
        {
            CSpeakerVerifier verifier( defaults );
            const CVoiceprint forAlice = Enrolled( verifier, alice, "alice" );
            const CVoiceprint forBob = Enrolled( verifier, bob, "bob" );
            CSpeakerSession session( defaults, &forAlice );
            // bob speaks a lot in alice's call
            for ( UInt32 i=0; i<5; ++i )
                ASSERT_FALSE( session.AddTurn( Turn( AtScore( forBob.mean, 0.8f, 80 + i ), 4000 ), i * 4000 ).decision == SPEAKERDECISION_PASS );
            ASSERT_FALSE( session.IsVerified( 20000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: The speaker embedding of a turn arrives before its words, from the WAV of the utterance, in parallel with recognition" )
        try
        {
            CRig rig;
            rig.embedder->Expect( Turn( alice, 2100 ), 400 );
            rig.embedder->Expect( EngineDown() );
            ASSERT_TRUE( rig.Start( true ) );
            // the embedder is the slower one: the turn waits for it
            rig.Utter();
            ASSERT_TRUE( rig.UntilHeard( 1 ) );
            ASSERT_TRUE( 1 == rig.embedder->Requests() && rig.embedder->lastAudioBytes > 1000 );
            ASSERT_TRUE( rig.application.events.size() >= 2 && rig.application.events[ 0 ] == "speaker:1" && rig.application.events[ 1 ] == "heard:1" );
            ASSERT_TRUE( 1 == rig.application.embeddings.size() );
            if ( 1 == rig.application.embeddings.size() )
                ASSERT_TRUE( 2100 == rig.application.embeddings[ 0 ].speechMs && Dimension == rig.application.embeddings[ 0 ].embedding.size() && rig.application.embeddings[ 0 ].modelId == ModelId );

            // an engine that fails still lets the turn through: the application sees the failure and treats the voice as unknown
            rig.Utter();
            ASSERT_TRUE( rig.UntilHeard( 2 ) );
            ASSERT_TRUE( 2 == rig.application.embeddings.size() );
            if ( 2 == rig.application.embeddings.size() )
                ASSERT_TRUE( SPEECHERROR_UNREACHABLE == rig.application.embeddings[ 1 ].errorKind && rig.application.embeddings[ 1 ].embedding.empty() );
            ASSERT_TRUE( rig.application.events.size() >= 4 && rig.application.events[ 2 ] == "speaker:2" && rig.application.events[ 3 ] == "heard:2" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpokenConversation: Without an embedder nothing is embedded and no speaker event is made" )
        try
        {
            CRig rig;
            ASSERT_TRUE( rig.Start( false ) );
            rig.Utter();
            ASSERT_TRUE( rig.UntilHeard( 1 ) );
            ASSERT_TRUE( 0 == rig.embedder->Requests() && rig.application.embeddings.empty() );
            ASSERT_TRUE( 1 == rig.application.events.size() && rig.application.events[ 0 ] == "heard:1" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/
