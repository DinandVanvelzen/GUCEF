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

#include <vector>
#include <string>
#include <stdexcept>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_SPEECH_CSPEAKABLETEXT_H
#include "gucefSPEECH_CSpeakableText.h"
#define GUCEF_SPEECH_CSPEAKABLETEXT_H
#endif /* GUCEF_SPEECH_CSPEAKABLETEXT_H ? */

#ifndef GUCEF_SPEECH_CSENTENCESPLITTER_H
#include "gucefSPEECH_CSentenceSplitter.h"
#define GUCEF_SPEECH_CSENTENCESPLITTER_H
#endif /* GUCEF_SPEECH_CSENTENCESPLITTER_H ? */

#ifndef GUCEF_SPEECH_CSPEECHLANGUAGE_H
#include "gucefSPEECH_CSpeechLanguage.h"
#define GUCEF_SPEECH_CSPEECHLANGUAGE_H
#endif /* GUCEF_SPEECH_CSPEECHLANGUAGE_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "TestSpeech.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A recognizer that answers from a script: what it says, in what language it says it, and when it gives up */
class CStubRecognizer : public SPEECH::CISpeechRecognizerBackend
{
    public:

    struct SAnswer
    {
        CORE::CString language;           /**< what the stub reports it detected */
        CORE::CString text;
        Float32 confidence;

        SAnswer( void )
            : language()
            , text( "een tekst" )
            , confidence( 0.5f )
        {}
    };

    typedef std::vector< SAnswer > TAnswerVector;

    CStubRecognizer( void )
        : SPEECH::CISpeechRecognizerBackend()
        , answers()
        , askedLanguages()
        , transcribeCount( 0 )
        , configureCount( 0 )
        , probeCount( 0 )
        , failOnCall( 0 )         /**< the call on which the stub cannot be reached: 0: never */
        , cancelAfterCall( 0 )    /**< the call on which the stub cancels the token: 0: never */
        , configuredBackend()
        , configuredModel()
        , takeSettings( true )
        , m_backendName( "test-stub" )
    {GUCEF_TRACE;

    }

    virtual ~CStubRecognizer()
    {GUCEF_TRACE;

    }

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_backendName;
    }

    virtual bool Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++configureCount;
        configuredBackend = settings.backend;
        configuredModel = settings.model;

        if ( !takeSettings )
        {
            error = "the stub rejects every model";
            return false;
        }
        return true;
    }

    virtual void GetCapabilities( SPEECH::CSpeechRecognizerCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        capabilities.maxAudioBytes = 1048576;
        capabilities.segments = true;
        capabilities.prompt = true;
        capabilities.languageDetection = true;
    }

    virtual bool Probe( SPEECH::CSpeechEngineStatus& status ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++probeCount;
        status.reachable = true;
        status.models.push_back( "stub-model" );
        return true;
    }

    virtual bool Transcribe( const SPEECH::CSpeechRecognitionRequest& request        ,
                             const SPEECH::TSpeechCancelTokenPtr& cancel             ,
                             SPEECH::CSpeechRecognitionResult& result                ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        result.Clear();
        ++transcribeCount;
        askedLanguages.push_back( request.language );

        if ( 0 != failOnCall && failOnCall == transcribeCount )
            return result.Fail( SPEECH::SPEECHERROR_UNREACHABLE, "the stub is not there" );

        SAnswer answer;
        if ( !answers.empty() )
        {
            size_t index = transcribeCount - 1;
            if ( index >= answers.size() )
                index = answers.size() - 1;
            answer = answers[ index ];
        }

        result.text = answer.text;
        result.language = answer.language;
        result.confidence = answer.confidence;
        result.durationInMs = 1000;

        if ( 0 != cancelAfterCall && cancelAfterCall == transcribeCount && !cancel.IsNULL() )
        {
            SPEECH::TSpeechCancelTokenPtr cancelToken = cancel;
            cancelToken.GetPointerAlways()->Cancel();
        }

        return true;
    }

    public:

    TAnswerVector answers;
    CORE::CString::StringVector askedLanguages;
    UInt32 transcribeCount;
    UInt32 configureCount;
    UInt32 probeCount;
    UInt32 failOnCall;
    UInt32 cancelAfterCall;
    CORE::CString configuredBackend;
    CORE::CString configuredModel;
    bool takeSettings;

    private:

    CORE::CString m_backendName;
};

/*-------------------------------------------------------------------------*/

/** A recognizer that will not take the settings it is given */
class CRejectingStubRecognizer : public CStubRecognizer
{
    public:

    CRejectingStubRecognizer( void )
        : CStubRecognizer()
    {GUCEF_TRACE;

        takeSettings = false;
    }

    virtual ~CRejectingStubRecognizer()
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** A synthesizer that delivers a short stretch of silence: enough to reach a sink the way an engine does */
class CStubSynthesizer : public SPEECH::CISpeechSynthesizerBackend
{
    public:

    CStubSynthesizer( void )
        : SPEECH::CISpeechSynthesizerBackend()
        , configureCount( 0 )
        , synthesizeCount( 0 )
        , listVoicesCount( 0 )
        , configuredBackend()
        , configuredModel()
        , spokenText()
        , askedLanguage()
        , takeSettings( true )
        , m_backendName( "test-stub" )
    {GUCEF_TRACE;

    }

    virtual ~CStubSynthesizer()
    {GUCEF_TRACE;

    }

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_backendName;
    }

    virtual bool Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++configureCount;
        configuredBackend = settings.backend;
        configuredModel = settings.model;

        if ( !takeSettings )
        {
            error = "the stub has no voice for that";
            return false;
        }
        return true;
    }

    virtual void GetCapabilities( SPEECH::CSpeechSynthesizerCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        capabilities.streaming = true;
        capabilities.clonedVoices = false;
        capabilities.maxTextBytes = 4096;
    }

    virtual bool Probe( SPEECH::CSpeechEngineStatus& status ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        status.reachable = true;
        return true;
    }

    virtual bool ListVoices( const CORE::CString& language, SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++listVoicesCount;

        SPEECH::CSpeechVoiceInfo voice;
        voice.name = "stub-stem";
        voice.id = "stub-stem-1";
        voice.kind = "builtin";
        voice.languages.push_back( language.IsNULLOrEmpty() ? CORE::CString( "nl" ) : language );
        voice.isDefault = true;
        voices.push_back( voice );
        return true;
    }

    virtual bool Synthesize( const SPEECH::CSpeechSynthesisRequest& request      ,
                             SPEECH::ISpeechPcmSink& sink                        ,
                             const SPEECH::TSpeechCancelTokenPtr& cancel         ,
                             SPEECH::CSpeechSynthesisResult& result              ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        static const UInt16 gSilence[ 480 ] = { 0 };

        result.Clear();
        ++synthesizeCount;
        spokenText = request.text;
        askedLanguage = request.language;

        result.format.sampleRate = 24000;
        result.format.channels = 1;
        result.format.sampleType = AUDIO::SAMPLETYPE_INT16;
        if ( !sink.OnSpeechFormat( result.format ) )
            return result.Fail( SPEECH::SPEECHERROR_UNSUPPORTED, "the sink does not take 24 kHz mono" );

        if ( !sink.OnSpeechPcm( gSilence, 480 ) )
            return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "the sink stopped" );

        result.frames = 480;
        result.voiceUsed = "stub-stem";
        result.firstBlockInMs = 5;
        return true;
    }

    public:

    UInt32 configureCount;
    UInt32 synthesizeCount;
    UInt32 listVoicesCount;
    CORE::CString configuredBackend;
    CORE::CString configuredModel;
    CORE::CString spokenText;
    CORE::CString askedLanguage;
    bool takeSettings;

    private:

    CORE::CString m_backendName;
};

/*-------------------------------------------------------------------------*/

/** Takes the PCM a synthesizer delivers, counting what arrives */
class CCountingPcmSink : public SPEECH::ISpeechPcmSink
{
    public:

    CCountingPcmSink( void )
        : SPEECH::ISpeechPcmSink()
        , formatCount( 0 )
        , blockCount( 0 )
        , frameCount( 0 )
        , takeFormat( true )
    {GUCEF_TRACE;

    }

    virtual ~CCountingPcmSink()
    {GUCEF_TRACE;

    }

    virtual bool OnSpeechFormat( const SPEECH::CSpeechPcmFormat& format ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++formatCount;
        return takeFormat && format.IsValid();
    }

    virtual bool OnSpeechPcm( const void* interleaved, UInt32 frameCount ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == interleaved )
            return false;

        ++blockCount;
        this->frameCount += frameCount;
        return true;
    }

    public:

    UInt32 formatCount;
    UInt32 blockCount;
    UInt32 frameCount;
    bool takeFormat;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CTFactory< SPEECH::CISpeechRecognizerBackend, CStubRecognizer, MT::CMutex > g_stubRecognizerFactory;
static CORE::CTFactory< SPEECH::CISpeechRecognizerBackend, CRejectingStubRecognizer, MT::CMutex > g_rejectingStubRecognizerFactory;
static CORE::CTFactory< SPEECH::CISpeechSynthesizerBackend, CStubSynthesizer, MT::CMutex > g_stubSynthesizerFactory;

/*-------------------------------------------------------------------------*/

/** The pieces of 'text' as the splitter of the given sizes gives them when it gets the whole text at once */
static CORE::CString::StringVector
AllAtOnce( const CORE::CString& text ,
           const UInt32 firstClauseChars ,
           const UInt32 maximumChars )
{GUCEF_TRACE;

    SPEECH::CSentenceSplitter splitter( firstClauseChars, maximumChars );
    CORE::CString::StringVector pieces;
    splitter.Push( text, pieces );
    splitter.Flush( pieces );
    return pieces;
}

/*-------------------------------------------------------------------------*/

/** The pieces of 'text' when it is pushed in parts of 'partBytes' bytes, which may cut a UTF-8 character in two */
static CORE::CString::StringVector
InParts( const CORE::CString& text ,
         const UInt32 firstClauseChars ,
         const UInt32 maximumChars ,
         const size_t partBytes )
{GUCEF_TRACE;

    const std::string bytes = text.STL_String();

    SPEECH::CSentenceSplitter splitter( firstClauseChars, maximumChars );
    CORE::CString::StringVector pieces;
    for ( size_t offset = 0; offset < bytes.size(); offset += partBytes )
        splitter.Push( CORE::CString( bytes.substr( offset, partBytes ) ), pieces );

    splitter.Flush( pieces );
    return pieces;
}

/*-------------------------------------------------------------------------*/

/** One string of all the pieces, to compare with the text they came from */
static CORE::CString
Join( const CORE::CString::StringVector& pieces )
{GUCEF_TRACE;

    CORE::CString joined;
    for ( size_t i = 0; i < pieces.size(); ++i )
    {
        if ( i > 0 )
            joined += " ";
        joined += pieces[ i ];
    }
    return joined;
}

/*-------------------------------------------------------------------------*/

/** One answer of a stub backend, in the language it reports with the confidence it reports */
static CStubRecognizer::SAnswer
Answer( const char* language ,
        const char* text ,
        const Float32 confidence )
{GUCEF_TRACE;

    CStubRecognizer::SAnswer answer;
    answer.language = language;
    answer.text = text;
    answer.confidence = confidence;
    return answer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpeechTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SpeechText" );

    GUCEF_TESTFW_TESTCASE( "Test: Clean drops code, link targets, heading marks, list marks and quotes, and keeps the text of a link" )
        try
        {
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Voor ```\ncode\n``` erna" ) == "Voor erna" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Voor ```\ncode die nooit eindigt" ) == "Voor" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "`inline code` blijft woord" ) == "inline code blijft woord" );

            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Zie [de GUCEF website](https://gucef.org) voor meer" )
                         == "Zie de GUCEF website voor meer" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "![logo](logo.png) tekst erna" ) == "logo tekst erna" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Losse [haken] blijven" ) == "Losse [haken] blijven" );

            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "# Titel\n## Subtitel\ntekst" ) == "Titel Subtitel tekst" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "####### zeven haken" ) == "zeven haken" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "#Geen kop" ) == "Geen kop" );

            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "- eerste\n- tweede\n* derde\n+ vierde" )
                         == "eerste tweede derde vierde" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "> een citaat" ) == "een citaat" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Clean drops emphasis marks, table bars and emoji, folds white space, and leaves plain Dutch text as it is" )
        try
        {
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Dit is **vet** en _schuin_ en ~deur~ hier" )
                         == "Dit is vet en schuin en deur hier" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "| a | b |\n| 1 | 2 |" ) == "a b 1 2" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Kop\n---\nTekst" ) == "Kop --- Tekst" );

            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "Goed \xF0\x9F\x9A\x80 gedaan" ) == "Goed gedaan" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "\xE2\x9C\x93 klaar \xE2\x9C\x93" ) == "klaar" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "vliegtuig \xF0\x9F\x91\x8B\xF0\x9F\x8F\xBC einde" ) == "vliegtuig einde" );

            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "  veel   witruimte\n\there  " ) == "veel witruimte here" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( "tabs\ten\n\n\n\nnewlines" ) == "tabs en newlines" );

            const CORE::CString dutch( "Het is een gezellig caf\xC3\xA9 met een Nederlands stuk tekst, h\xC3\xA9?" );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( dutch ) == dutch );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( SPEECH::CSpeakableText::Clean( dutch ) ) == SPEECH::CSpeakableText::Clean( dutch ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: HasWords is true for letters, digits and accented letters, and false for punctuation, white space and emoji only" )
        try
        {
            ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( "hallo" ) );
            ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( "42" ) );
            ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( "a" ) );
            ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( "\xC3\xA9" ) );
            ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( "!? \xC3\xA9" ) );

            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "" ) );
            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "   \n\t " ) );
            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "...!? " ) );
            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "\xE2\x80\xA6" ) );
            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "\xF0\x9F\x9A\x80" ) );
            ASSERT_FALSE( SPEECH::CSpeakableText::HasWords( "\xE2\x9C\x93" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the splitter does not end a sentence at an abbreviation or at an initial" )
        try
        {
            const CORE::CString text( "Dhr. Van Dijk zei bijv. dat dr. Pien komt. Zij belt later terug." );
            CORE::CString::StringVector pieces = AllAtOnce( text, 30, 280 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
            {
                ASSERT_TRUE( pieces[ 0 ] == "Dhr. Van Dijk zei bijv. dat dr. Pien komt." );
                ASSERT_TRUE( pieces[ 1 ] == "Zij belt later terug." );
            }

            // the comma is too early for a clause of a first piece, so the sentence stays one piece
            pieces = AllAtOnce( "We spreken e.g. Engels en nl, of zoiets.", 30, 280 );
            ASSERT_TRUE( 1 == pieces.size() );
            if ( 1 == pieces.size() )
                ASSERT_TRUE( pieces[ 0 ] == "We spreken e.g. Engels en nl, of zoiets." );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the splitter does not end a sentence inside a decimal number or at the number of a list item" )
        try
        {
            CORE::CString::StringVector pieces = AllAtOnce( "Het is 3.5 uur geleden en 4,2 km ver. Daarna naar huis.", 30, 280 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
            {
                ASSERT_TRUE( pieces[ 0 ] == "Het is 3.5 uur geleden en 4,2 km ver." );
                ASSERT_TRUE( pieces[ 1 ] == "Daarna naar huis." );
            }

            pieces = AllAtOnce( "2. het tweede punt van het gesprek. Daarna meer.", 30, 280 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
                ASSERT_TRUE( pieces[ 0 ] == "2. het tweede punt van het gesprek." );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: only the first piece may end at a comma, and only once it is long enough" )
        try
        {
            CORE::CString::StringVector pieces = AllAtOnce( "Ik ben de assistent van dit huis, wat kan ik voor je doen?", 30, 280 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
            {
                ASSERT_TRUE( pieces[ 0 ] == "Ik ben de assistent van dit huis," );
                ASSERT_TRUE( pieces[ 1 ] == "wat kan ik voor je doen?" );
            }

            // a comma before the first piece is long enough does not cut
            pieces = AllAtOnce( "Hallo daar, hoe gaat het met je vandaag?", 30, 280 );
            ASSERT_TRUE( 1 == pieces.size() );

            // a later piece is not cut at a comma, however long it is
            const CORE::CString text( "Eerste zin. Tweede regel met veel woorden erin, waar geen knip in hoort." );
            pieces = AllAtOnce( text, 30, 280 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
                ASSERT_TRUE( pieces[ 1 ] == "Tweede regel met veel woorden erin, waar geen knip in hoort." );

            // a first piece may also end at a semicolon and at a colon
            pieces = AllAtOnce( "Dit is het eerste deel van het antwoord; de rest komt daarna. Einde.", 30, 280 );
            ASSERT_TRUE( pieces.size() >= 2 );
            if ( pieces.size() >= 2 )
                ASSERT_TRUE( pieces[ 0 ] == "Dit is het eerste deel van het antwoord;" );

            pieces = AllAtOnce( "Hier komt een lang genoeg stuk tekst: nu mag er bij de dubbele punt geknepen worden.", 30, 280 );
            ASSERT_TRUE( pieces.size() >= 2 );
            if ( pieces.size() >= 2 )
                ASSERT_TRUE( pieces[ 0 ] == "Hier komt een lang genoeg stuk tekst:" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: text without an end of a sentence is cut at the last space before the maximum length, never inside a UTF-8 character" )
        try
        {
            CORE::CString::StringVector pieces = AllAtOnce( "alpha beta gamma delta epsilon", 30, 20 );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
            {
                ASSERT_TRUE( pieces[ 0 ] == "alpha beta gamma" );
                ASSERT_TRUE( pieces[ 1 ] == "delta epsilon" );
            }

            // an end of a sentence that comes first wins, even when the piece stays short
            pieces = AllAtOnce( "korte zin. daarna veel meer woorden die samen te lang zijn voor een stuk", 30, 20 );
            ASSERT_TRUE( pieces.size() >= 2 );
            if ( pieces.size() >= 2 )
            {
                ASSERT_TRUE( pieces[ 0 ] == "korte zin." );
                ASSERT_TRUE( SPEECH::CSpeakableText::Clean( Join( pieces ) )
                         == SPEECH::CSpeakableText::Clean( "korte zin. daarna veel meer woorden die samen te lang zijn voor een stuk" ) );
            }

            // 6 two byte characters at 9 bytes: a cut at a byte that is half a character moves back a byte
            CORE::CString accented;
            for ( int i = 0; i < 6; ++i )
                accented += "\xC3\xA9";

            pieces.clear();
            SPEECH::CSentenceSplitter tight( 30, 9 );
            tight.Push( accented, pieces );
            tight.Flush( pieces );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
            {
                // Length() counts characters, ByteSize() the bytes and the terminator
                ASSERT_TRUE( 4 == pieces[ 0 ].Length() && 2 == pieces[ 1 ].Length() );
                ASSERT_TRUE( 9 == pieces[ 0 ].ByteSize() && 5 == pieces[ 1 ].ByteSize() );
                ASSERT_TRUE( pieces[ 0 ] + pieces[ 1 ] == accented );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the same text gives the same pieces however it is pushed in, and nothing is lost on the way" )
        try
        {
            const CORE::CString text( "Goedemorgen, ik ben de stem van dit huis. Dr. Van Dijk zei bijv. dat het 3.5 uur is, "
                                      "en er staat \xC3\xA9\xC3\xA9n kop koffie op tafel\xE2\x80\xA6 daarna \xE2\x80\x94 meer tekst!" );

            const CORE::CString::StringVector whole = AllAtOnce( text, 30, 280 );
            ASSERT_TRUE( whole.size() >= 3 );

            // byte by byte, so every push that lands in the middle of a character is its own piece too
            const CORE::CString::StringVector bytewise = InParts( text, 30, 280, 1 );
            ASSERT_TRUE( whole == bytewise );

            // in parts of 7 bytes, which cut characters in two as well
            const CORE::CString::StringVector chunked = InParts( text, 30, 280, 7 );
            ASSERT_TRUE( whole == chunked );

            // with a maximum length that is reached before the first end of a sentence
            const CORE::CString::StringVector shortWhole = AllAtOnce( text, 30, 24 );
            const CORE::CString::StringVector shortParts = InParts( text, 30, 24, 1 );
            ASSERT_TRUE( shortWhole == shortParts );

            for ( size_t i = 0; i < whole.size(); ++i )
            {
                ASSERT_TRUE( SPEECH::CSpeakableText::HasWords( whole[ i ] ) );
                ASSERT_TRUE( SPEECH::CSpeakableText::Clean( whole[ i ] ) == whole[ i ] );
            }

            // the pieces together are the text that was put in
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( Join( whole ) ) == SPEECH::CSpeakableText::Clean( text ) );
            ASSERT_TRUE( SPEECH::CSpeakableText::Clean( Join( bytewise ) ) == SPEECH::CSpeakableText::Clean( text ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Reset starts again with a first piece, which is the only one that may end at a comma" )
        try
        {
            SPEECH::CSentenceSplitter splitter( 30, 280 );

            CORE::CString::StringVector pieces;
            splitter.Push( "Eerst een hele lange eerste zin, daarna de rest van dat antwoord.", pieces );
            splitter.Flush( pieces );
            ASSERT_TRUE( 2 == pieces.size() );

            pieces.clear();
            splitter.Push( "Daarna nog een lange tweede zin, maar die knipt niet meer.", pieces );
            splitter.Flush( pieces );
            ASSERT_TRUE( 1 == pieces.size() );
            if ( 1 == pieces.size() )
                ASSERT_TRUE( pieces[ 0 ] == "Daarna nog een lange tweede zin, maar die knipt niet meer." );

            pieces.clear();
            splitter.Reset();
            splitter.Push( "Na een reset is het weer een eerste zin, die opnieuw mag knippen.", pieces );
            splitter.Flush( pieces );
            ASSERT_TRUE( 2 == pieces.size() );
            if ( 2 == pieces.size() )
                ASSERT_TRUE( pieces[ 0 ] == "Na een reset is het weer een eerste zin," );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Normalise turns the names a transcription reports into an ISO 639-1 code, and empty on what it does not know" )
        try
        {
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "English" ) == "en" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "english" ) == "en" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "  EN  " ) == "en" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "en" ) == "en" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "EN-gb" ) == "en" );

            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "Dutch" ) == "nl" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "Nederlands" ) == "nl" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "nl_NL" ) == "nl" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "nl-BE" ) == "nl" );

            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "german" ) == "de" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "DE" ) == "de" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "french" ) == "fr" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "spanish" ) == "es" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "italian" ) == "it" );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "portuguese" ) == "pt" );

            // two letters nobody knows are taken as the code they look like
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "zz" ) == "zz" );

            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "Nippon" ).IsNULLOrEmpty() );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "xyz" ).IsNULLOrEmpty() );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "22" ).IsNULLOrEmpty() );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "" ).IsNULLOrEmpty() );
            ASSERT_TRUE( SPEECH::CSpeechLanguage::Normalise( "   " ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: TranscribeExpecting asks the engine once when what it detects is expected, or when a language is fixed" )
        try
        {
            CStubRecognizer stub;
            stub.answers.push_back( Answer( "Dutch", "hallo daar", 0.9f ) );

            SPEECH::CSpeechRecognitionRequest request;
            request.expectedLanguages.push_back( "Nederlands" );
            request.expectedLanguages.push_back( "English" );

            SPEECH::CSpeechRecognitionResult result;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( stub, request, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( 1 == stub.transcribeCount );
            ASSERT_TRUE( result.text == "hallo daar" );
            ASSERT_TRUE( result.language == "nl" );
            ASSERT_TRUE( 1 == stub.askedLanguages.size() && stub.askedLanguages[ 0 ].IsNULLOrEmpty() );

            // without expected languages the detection stands, whatever language that is
            CStubRecognizer any;
            any.answers.push_back( Answer( "de", "ein text", 0.4f ) );
            SPEECH::CSpeechRecognitionRequest anyRequest;
            SPEECH::CSpeechRecognitionResult anyResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( any, anyRequest, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), anyResult ) );
            ASSERT_TRUE( 1 == any.transcribeCount );
            ASSERT_TRUE( anyResult.language == "de" );

            // a language the engine does not report is no problem either
            CStubRecognizer silent;
            silent.answers.push_back( Answer( "", "leeg", 0.2f ) );
            SPEECH::CSpeechRecognitionRequest silentRequest;
            silentRequest.expectedLanguages.push_back( "nl" );
            SPEECH::CSpeechRecognitionResult silentResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( silent, silentRequest, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), silentResult ) );
            ASSERT_TRUE( 1 == silent.transcribeCount );
            ASSERT_TRUE( silentResult.language.IsNULLOrEmpty() );

            // a fixed language needs no detection and is the language of the answer
            CStubRecognizer fixed;
            fixed.answers.push_back( Answer( "en", "hello there", 0.8f ) );
            SPEECH::CSpeechRecognitionRequest fixedRequest;
            fixedRequest.language = "Nederlands";
            fixedRequest.expectedLanguages.push_back( "en" );
            SPEECH::CSpeechRecognitionResult fixedResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( fixed, fixedRequest, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), fixedResult ) );
            ASSERT_TRUE( 1 == fixed.transcribeCount );
            ASSERT_TRUE( fixedResult.language == "nl" );
            ASSERT_TRUE( 1 == fixed.askedLanguages.size() && fixed.askedLanguages[ 0 ] == "Nederlands" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: TranscribeExpecting recognises in each expected language when the detection is another one, and takes the surest" )
        try
        {
            CStubRecognizer stub;
            stub.answers.push_back( Answer( "de", "ein text", 0.95f ) );            // detected: nobody here speaks German
            stub.answers.push_back( Answer( "nl", "hallo daar", 0.2f ) );
            stub.answers.push_back( Answer( "en", "hello there", 0.8f ) );

            SPEECH::CSpeechRecognitionRequest request;
            request.expectedLanguages.push_back( "Nederlands" );
            request.expectedLanguages.push_back( "English" );

            SPEECH::CSpeechRecognitionResult result;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( stub, request, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( 3 == stub.transcribeCount );
            ASSERT_TRUE( 3 == stub.askedLanguages.size() );
            if ( 3 == stub.askedLanguages.size() )
            {
                ASSERT_TRUE( stub.askedLanguages[ 0 ].IsNULLOrEmpty() );
                ASSERT_TRUE( stub.askedLanguages[ 1 ] == "nl" );
                ASSERT_TRUE( stub.askedLanguages[ 2 ] == "en" );
            }
            ASSERT_TRUE( result.text == "hello there" );
            ASSERT_TRUE( result.language == "en" );
            ASSERT_TRUE( result.confidence == 0.8f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: TranscribeExpecting gives a tie between the expected languages to the language of the turn before" )
        try
        {
            CStubRecognizer previousEnglish;
            previousEnglish.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            previousEnglish.answers.push_back( Answer( "nl", "hallo daar", 0.5f ) );
            previousEnglish.answers.push_back( Answer( "en", "hello there", 0.5f ) );

            SPEECH::CSpeechRecognitionRequest request;
            request.expectedLanguages.push_back( "nl" );
            request.expectedLanguages.push_back( "en" );

            SPEECH::CSpeechRecognitionResult result;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( previousEnglish, request, "English", SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( result.language == "en" );
            ASSERT_TRUE( result.text == "hello there" );

            CStubRecognizer previousDutch;
            previousDutch.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            previousDutch.answers.push_back( Answer( "nl", "hallo daar", 0.5f ) );
            previousDutch.answers.push_back( Answer( "en", "hello there", 0.5f ) );

            SPEECH::CSpeechRecognitionResult dutchResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( previousDutch, request, "Nederlands", SPEECH::TSpeechCancelTokenPtr(), dutchResult ) );
            ASSERT_TRUE( dutchResult.language == "nl" );
            ASSERT_TRUE( dutchResult.text == "hallo daar" );

            // without a turn before the first expected language keeps the tie
            CStubRecognizer noPrevious;
            noPrevious.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            noPrevious.answers.push_back( Answer( "nl", "hallo daar", 0.5f ) );
            noPrevious.answers.push_back( Answer( "en", "hello there", 0.5f ) );

            SPEECH::CSpeechRecognitionResult noPreviousResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( noPrevious, request, CORE::CString(), SPEECH::TSpeechCancelTokenPtr(), noPreviousResult ) );
            ASSERT_TRUE( noPreviousResult.language == "nl" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: TranscribeExpecting says it was cancelled when the token is, and passes on what a backend reports when it fails" )
        try
        {
            const SPEECH::CString previous;

            SPEECH::CSpeechRecognitionRequest request;
            request.expectedLanguages.push_back( "nl" );
            request.expectedLanguages.push_back( "en" );

            // a token cancelled during the recognition itself: without expected languages there is nothing to retry
            CStubRecognizer plain;
            plain.answers.push_back( Answer( "nl", "hallo daar", 0.9f ) );
            plain.cancelAfterCall = 1;

            SPEECH::CSpeechRecognitionRequest plainRequest;
            plainRequest.expectedLanguages.push_back( "nl" );
            SPEECH::CSpeechRecognitionResult plainResult;
            ASSERT_TRUE( SPEECH::CSpeechLanguage::TranscribeExpecting( plain, plainRequest, previous,
                                                                      SPEECH::MakeSpeechCancelToken(), plainResult ) );
            ASSERT_TRUE( 1 == plain.transcribeCount && plainResult.text == "hallo daar" );

            // cancelled halfway through the expected languages
            CStubRecognizer halfway;
            halfway.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            halfway.answers.push_back( Answer( "nl", "hallo daar", 0.2f ) );
            halfway.answers.push_back( Answer( "en", "hello there", 0.8f ) );
            halfway.cancelAfterCall = 2;

            SPEECH::CSpeechRecognitionResult halfwayResult;
            ASSERT_FALSE( SPEECH::CSpeechLanguage::TranscribeExpecting( halfway, request, previous, SPEECH::MakeSpeechCancelToken(), halfwayResult ) );
            ASSERT_TRUE( 2 == halfway.transcribeCount );
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == halfwayResult.errorKind );
            ASSERT_FALSE( halfwayResult.error.IsNULLOrEmpty() );

            // a token that was already cancelled: the detection still happens, the languages do not
            CStubRecognizer gone;
            gone.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            SPEECH::TSpeechCancelTokenPtr token = SPEECH::MakeSpeechCancelToken();
            token.GetPointerAlways()->Cancel();

            SPEECH::CSpeechRecognitionResult goneResult;
            ASSERT_FALSE( SPEECH::CSpeechLanguage::TranscribeExpecting( gone, request, previous, token, goneResult ) );
            ASSERT_TRUE( 1 == gone.transcribeCount );
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == goneResult.errorKind );

            // a backend that cannot be reached for the detection: the error stands, no language is tried
            CStubRecognizer unreachable;
            unreachable.answers.push_back( Answer( "nl", "hallo daar", 0.5f ) );
            unreachable.failOnCall = 1;

            SPEECH::CSpeechRecognitionRequest anyRequest;
            SPEECH::CSpeechRecognitionResult unreachableResult;
            ASSERT_FALSE( SPEECH::CSpeechLanguage::TranscribeExpecting( unreachable, anyRequest, previous, SPEECH::TSpeechCancelTokenPtr(), unreachableResult ) );
            ASSERT_TRUE( 1 == unreachable.transcribeCount );
            ASSERT_TRUE( SPEECH::SPEECHERROR_UNREACHABLE == unreachableResult.errorKind );

            // a backend that fails halfway through the expected languages: what it said is the answer of the call
            CStubRecognizer halfwayFails;
            halfwayFails.answers.push_back( Answer( "de", "ein text", 0.9f ) );
            halfwayFails.failOnCall = 2;

            SPEECH::CSpeechRecognitionResult failsResult;
            ASSERT_FALSE( SPEECH::CSpeechLanguage::TranscribeExpecting( halfwayFails, request, previous, SPEECH::TSpeechCancelTokenPtr(), failsResult ) );
            ASSERT_TRUE( 2 == halfwayFails.transcribeCount );
            ASSERT_TRUE( SPEECH::SPEECHERROR_UNREACHABLE == failsResult.errorKind );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CSpeechGlobal makes the backends that a plugin registered and reports the ones that are not there" )
        try
        {
            SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
            ASSERT_TRUE( GUCEF_NULL != speech );
            if ( GUCEF_NULL == speech )
                throw std::runtime_error( "no CSpeechGlobal" );

            speech->GetRecognizerBackendFactory().RegisterConcreteFactory( "test-stub", &g_stubRecognizerFactory );
            speech->GetSynthesizerBackendFactory().RegisterConcreteFactory( "test-stub", &g_stubSynthesizerFactory );

            try
            {
                ASSERT_TRUE( speech->GetRecognizerBackendFactory().IsConstructible( "test-stub" ) );
                ASSERT_TRUE( speech->GetSynthesizerBackendFactory().IsConstructible( "test-stub" ) );

                SPEECH::CSpeechEngineSettings settings;
                settings.backend = "test-stub";
                settings.baseUrl = "http://127.0.0.1:1";
                settings.model = "stub-model";

                SPEECH::CISpeechRecognizerBackendPtr recognizer;
                CORE::CString error;
                ASSERT_TRUE( speech->CreateRecognizer( settings, recognizer, error ) );
                ASSERT_TRUE( error.IsNULLOrEmpty() );
                ASSERT_FALSE( recognizer.IsNULL() );

                CStubRecognizer* recognizerStub = dynamic_cast< CStubRecognizer* >( recognizer.GetPointerAlways() );
                ASSERT_TRUE( GUCEF_NULL != recognizerStub );
                if ( GUCEF_NULL != recognizerStub )
                {
                    ASSERT_TRUE( 1 == recognizerStub->configureCount );
                    ASSERT_TRUE( recognizerStub->configuredBackend == "test-stub" );
                    ASSERT_TRUE( recognizerStub->configuredModel == "stub-model" );

                    SPEECH::CSpeechRecognizerCapabilities capabilities;
                    recognizerStub->GetCapabilities( capabilities );
                    ASSERT_TRUE( capabilities.languageDetection && 1048576 == capabilities.maxAudioBytes );

                    SPEECH::CSpeechEngineStatus status;
                    ASSERT_TRUE( recognizerStub->Probe( status ) && status.reachable );

                    SPEECH::CSpeechRecognitionRequest request;
                    SPEECH::CSpeechRecognitionResult result;
                    ASSERT_TRUE( recognizerStub->Transcribe( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
                    ASSERT_TRUE( !result.text.IsNULLOrEmpty() );
                }

                SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
                error.Clear();
                ASSERT_TRUE( speech->CreateSynthesizer( settings, synthesizer, error ) );
                ASSERT_TRUE( error.IsNULLOrEmpty() );
                ASSERT_FALSE( synthesizer.IsNULL() );

                CStubSynthesizer* synthesizerStub = dynamic_cast< CStubSynthesizer* >( synthesizer.GetPointerAlways() );
                ASSERT_TRUE( GUCEF_NULL != synthesizerStub );
                if ( GUCEF_NULL != synthesizerStub )
                {
                    ASSERT_TRUE( 1 == synthesizerStub->configureCount );
                    ASSERT_TRUE( synthesizerStub->configuredBackend == "test-stub" );
                }

                if ( !synthesizer.IsNULL() )
                {
                    SPEECH::TSpeechVoiceInfoVector voices;
                    CORE::CString voiceError;
                    ASSERT_TRUE( synthesizer->ListVoices( "nl", voices, voiceError ) );
                    ASSERT_TRUE( 1 == voices.size() && voices[ 0 ].isDefault );

                    SPEECH::CSpeechSynthesisRequest speak;
                    speak.text = "hallo";
                    CCountingPcmSink sink;
                    SPEECH::CSpeechSynthesisResult spoken;
                    ASSERT_TRUE( synthesizer->Synthesize( speak, sink, SPEECH::TSpeechCancelTokenPtr(), spoken ) );
                    ASSERT_TRUE( 1 == sink.formatCount && 480 == sink.frameCount );
                    ASSERT_TRUE( 480 == spoken.frames && spoken.voiceUsed == "stub-stem" );

                    // a sink that does not take the format ends the synthesis as unsupported
                    CCountingPcmSink refusingSink;
                    refusingSink.takeFormat = false;
                    SPEECH::CSpeechSynthesisResult refused;
                    ASSERT_FALSE( synthesizer->Synthesize( speak, refusingSink, SPEECH::TSpeechCancelTokenPtr(), refused ) );
                    ASSERT_TRUE( SPEECH::SPEECHERROR_UNSUPPORTED == refused.errorKind );
                }

                // a name no plugin registered: nothing is made, and the error says which name it was
                SPEECH::CSpeechEngineSettings unknown;
                unknown.backend = "test-stub-zonder-plugin";

                SPEECH::CISpeechRecognizerBackendPtr missingRecognizer;
                error = "nog niet gezet";
                ASSERT_FALSE( speech->CreateRecognizer( unknown, missingRecognizer, error ) );
                ASSERT_TRUE( missingRecognizer.IsNULL() );
                ASSERT_TRUE( error.HasSubstr( "test-stub-zonder-plugin" ) >= 0 );
                ASSERT_TRUE( error.HasSubstr( "no speech recognizer backend named" ) >= 0 );

                SPEECH::CISpeechSynthesizerBackendPtr missingSynthesizer;
                error = "nog niet gezet";
                ASSERT_FALSE( speech->CreateSynthesizer( unknown, missingSynthesizer, error ) );
                ASSERT_TRUE( missingSynthesizer.IsNULL() );
                ASSERT_TRUE( error.HasSubstr( "no speech synthesizer backend named" ) >= 0 );

                // without a name in the settings there is nothing to look for
                SPEECH::CSpeechEngineSettings nameless;
                SPEECH::CISpeechRecognizerBackendPtr namelessBackend;
                error = "nog niet gezet";
                ASSERT_FALSE( speech->CreateRecognizer( nameless, namelessBackend, error ) );
                ASSERT_TRUE( namelessBackend.IsNULL() && !error.IsNULLOrEmpty() );
            }
            catch ( ... )
            {
                speech->GetRecognizerBackendFactory().UnregisterConcreteFactory( "test-stub" );
                speech->GetSynthesizerBackendFactory().UnregisterConcreteFactory( "test-stub" );
                throw;
            }

            speech->GetRecognizerBackendFactory().UnregisterConcreteFactory( "test-stub" );
            speech->GetSynthesizerBackendFactory().UnregisterConcreteFactory( "test-stub" );
            ASSERT_FALSE( speech->GetRecognizerBackendFactory().IsConstructible( "test-stub" ) );
            ASSERT_FALSE( speech->GetSynthesizerBackendFactory().IsConstructible( "test-stub" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: CSpeechGlobal reports a backend that does not take the settings, and keeps the backend away" )
        try
        {
            SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
            ASSERT_TRUE( GUCEF_NULL != speech );
            if ( GUCEF_NULL == speech )
                throw std::runtime_error( "no CSpeechGlobal" );

            speech->GetRecognizerBackendFactory().RegisterConcreteFactory( "test-stub-weigert", &g_rejectingStubRecognizerFactory );

            try
            {
                SPEECH::CSpeechEngineSettings settings;
                settings.backend = "test-stub-weigert";
                settings.model = "stub-model";

                SPEECH::CISpeechRecognizerBackendPtr backend;
                CORE::CString error;
                ASSERT_FALSE( speech->CreateRecognizer( settings, backend, error ) );
                ASSERT_TRUE( backend.IsNULL() );
                ASSERT_TRUE( error.HasSubstr( "does not take these settings" ) >= 0 );
                ASSERT_TRUE( error.HasSubstr( "the stub rejects every model" ) >= 0 );
            }
            catch ( ... )
            {
                speech->GetRecognizerBackendFactory().UnregisterConcreteFactory( "test-stub-weigert" );
                throw;
            }

            speech->GetRecognizerBackendFactory().UnregisterConcreteFactory( "test-stub-weigert" );
            ASSERT_FALSE( speech->GetRecognizerBackendFactory().IsConstructible( "test-stub-weigert" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: engine settings save to and load from a data node, the timeouts in seconds and the key only from the environment" )
        try
        {
            SPEECH::CSpeechEngineSettings settings;
            settings.backend = "openai";
            settings.baseUrl = "https://api.openai.com/v1";
            settings.model = "gpt-4o-mini-transcribe";
            settings.apiKeyEnv = "GUCEF_SPEECH_TESTAPP_KEY";
            settings.apiKey = "een-sleutel-die-ergens-anders-staat";
            settings.connectTimeoutInMs = 7000;
            settings.timeoutInMs = 30000;
            settings.maxAudioBytes = 1048576;
            settings.extra.Set( "language_hint", "nl" );
            settings.extra.Set( "prompt_words", "GUCEF" );

            CORE::CDataNode node( "recognizer" );
            ASSERT_TRUE( settings.SaveConfig( node ) );
            ASSERT_TRUE( node.IsAttribute( "backend" ) && node.IsAttribute( "baseUrl" ) && node.IsAttribute( "model" ) );
            ASSERT_TRUE( node.IsAttribute( "connectTimeoutSecs" ) && node.IsAttribute( "timeoutSecs" ) );
            ASSERT_TRUE( node.IsAttribute( "maxAudioBytes" ) );

            // the seconds are what stands in the tree, not the milliseconds
            ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "connectTimeoutSecs" ).AsString() == "7" );
            ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "timeoutSecs" ).AsString() == "30" );

            // the key itself never stands in a settings file
            ASSERT_FALSE( node.IsAttribute( "apiKey" ) );

            SPEECH::CSpeechEngineSettings loaded;
            ASSERT_TRUE( loaded.LoadConfig( node ) );
            ASSERT_TRUE( loaded.backend == "openai" );
            ASSERT_TRUE( loaded.baseUrl == "https://api.openai.com/v1" );
            ASSERT_TRUE( loaded.model == "gpt-4o-mini-transcribe" );
            ASSERT_TRUE( loaded.apiKeyEnv == "GUCEF_SPEECH_TESTAPP_KEY" );
            ASSERT_TRUE( 7000 == loaded.connectTimeoutInMs );
            ASSERT_TRUE( 30000 == loaded.timeoutInMs );
            ASSERT_TRUE( 1048576 == loaded.maxAudioBytes );
            ASSERT_TRUE( loaded.extra.HasKey( "language_hint" ) && loaded.extra[ "language_hint" ].AsString() == "nl" );
            ASSERT_TRUE( loaded.extra.HasKey( "prompt_words" ) && loaded.extra[ "prompt_words" ].AsString() == "GUCEF" );

            // what a second save writes is the same as the first: nothing is lost on the way through a tree
            SPEECH::CSpeechEngineSettings again;
            ASSERT_TRUE( loaded.SaveConfig( node ) && again.LoadConfig( node ) );
            ASSERT_TRUE( again.backend == loaded.backend && again.baseUrl == loaded.baseUrl );
            ASSERT_TRUE( again.model == loaded.model && again.apiKeyEnv == loaded.apiKeyEnv );
            ASSERT_TRUE( again.connectTimeoutInMs == loaded.connectTimeoutInMs );
            ASSERT_TRUE( again.timeoutInMs == loaded.timeoutInMs );
            ASSERT_TRUE( again.maxAudioBytes == loaded.maxAudioBytes );

            // the key comes from the environment the settings name, and from nowhere else
            CORE::UnsetEnv( "GUCEF_SPEECH_TESTAPP_KEY" );
            SPEECH::CSpeechEngineSettings withoutKey;
            ASSERT_TRUE( withoutKey.LoadConfig( node ) );
            ASSERT_TRUE( withoutKey.apiKey.IsNULLOrEmpty() );

            CORE::SetEnv( "GUCEF_SPEECH_TESTAPP_KEY", "een-sleutel-uit-de-omgeving" );
            SPEECH::CSpeechEngineSettings withKey;
            ASSERT_TRUE( withKey.LoadConfig( node ) );
            ASSERT_TRUE( withKey.apiKey == "een-sleutel-uit-de-omgeving" );
            CORE::UnsetEnv( "GUCEF_SPEECH_TESTAPP_KEY" );

            SPEECH::CSpeechEngineSettings noKeyEnv;
            ASSERT_TRUE( noKeyEnv.apiKey.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            CORE::UnsetEnv( "GUCEF_SPEECH_TESTAPP_KEY" );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an engine setting that is not in the data node keeps its value, the timeouts are whole seconds" )
        try
        {
            SPEECH::CSpeechEngineSettings settings;
            ASSERT_TRUE( 5000 == settings.connectTimeoutInMs );
            ASSERT_TRUE( 120000 == settings.timeoutInMs );
            ASSERT_TRUE( 26214400 == settings.maxAudioBytes );
            ASSERT_TRUE( settings.baseUrl.IsNULLOrEmpty() && settings.model.IsNULLOrEmpty() );
            ASSERT_TRUE( settings.apiKeyEnv.IsNULLOrEmpty() && settings.apiKey.IsNULLOrEmpty() );

            CORE::CDataNode oneAttribute( "recognizer" );
            oneAttribute.SetAttribute( "backend", "zonos" );
            ASSERT_TRUE( settings.LoadConfig( oneAttribute ) );
            ASSERT_TRUE( settings.backend == "zonos" );
            ASSERT_TRUE( 5000 == settings.connectTimeoutInMs );
            ASSERT_TRUE( 120000 == settings.timeoutInMs );
            ASSERT_TRUE( 26214400 == settings.maxAudioBytes );

            CORE::CDataNode timeouts( "recognizer" );
            timeouts.SetAttribute( "connectTimeoutSecs", (UInt32) 3 );
            timeouts.SetAttribute( "timeoutSecs", (UInt32) 45 );
            timeouts.SetAttribute( "maxAudioBytes", (UInt32) 2097152 );
            ASSERT_TRUE( settings.LoadConfig( timeouts ) );
            ASSERT_TRUE( 3000 == settings.connectTimeoutInMs );
            ASSERT_TRUE( 45000 == settings.timeoutInMs );
            ASSERT_TRUE( 2097152 == settings.maxAudioBytes );
            ASSERT_TRUE( settings.backend == "zonos" );

            // the fields a backend adds come from the child node the settings name
            CORE::CDataNode withExtra( "recognizer" );
            CORE::CDataNode* extra = withExtra.FindOrAddChild( "extra" );
            ASSERT_TRUE( GUCEF_NULL != extra );
            if ( GUCEF_NULL != extra )
            {
                extra->SetAttribute( "speed", (Float32) 1.5f );
                ASSERT_TRUE( settings.LoadConfig( withExtra ) );
                ASSERT_TRUE( settings.extra.HasKey( "speed" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
