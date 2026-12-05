/*
 *  gucefChatHub: GUCEF tool providing LLM bots for chat servers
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "gucefChatHub_CVoiceCatalogue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** what a mark starts with, in lower case and without spaces */
static const char* const MarkStart = "[voice:";

/** a "[" that is not closed within this many bytes is not a mark */
static const size_t MaxMarkBytes = 80;

/** the voices a model and a person are told about at most: an engine can have hundreds */
static const size_t MaxVoicesListed = 40;

/*-------------------------------------------------------------------------*/

/** The name as it is compared: lower case, with "-", "_" and runs of spaces as one space */
static std::string
FoldName( const std::string& name )
{
    std::string result;
    bool space = false;
    for ( size_t i=0; i<name.size(); ++i )
    {
        char c = name[ i ];
        if ( ' ' == c || '-' == c || '_' == c || '\t' == c )
        {
            space = !result.empty();
            continue;
        }
        if ( c >= 'A' && c <= 'Z' )
            c = (char) ( c - 'A' + 'a' );
        if ( space )
            result += ' ';
        space = false;
        result += c;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** Whether the text can still become a mark */
static bool
CanBeMark( const std::string& text )
{
    size_t n = 0;
    for ( size_t i=0; i<text.size() && '\0' != MarkStart[ n ]; ++i )
    {
        char c = text[ i ];
        if ( ' ' == c )
            continue;
        if ( c >= 'A' && c <= 'Z' )
            c = (char) ( c - 'A' + 'a' );
        if ( c != MarkStart[ n ] )
            return false;
        ++n;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The name in a complete "[...]"; false when it is not a mark */
static bool
ReadMark( const std::string& text, std::string& name )
{
    const size_t colon = text.find( ':' );
    if ( std::string::npos == colon || !CanBeMark( text ) || "[voice" != FoldName( text.substr( 0, colon ) ) )
        return false;
    size_t first = colon + 1;
    size_t last = text.size() - 1;          // the "]"
    while ( first < last && ' ' == text[ first ] )
        ++first;
    while ( last > first && ' ' == text[ last - 1 ] )
        --last;
    name = text.substr( first, last - first );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVoiceCatalogue::CVoiceCatalogue( void )
    : m_engines()
    , m_voices()
    , m_listedAtTicks( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CVoiceCatalogue::Configure( const TTtsEngineSettingsVector& engines, CORE::CString& error )
{GUCEF_TRACE;

    m_engines.clear();
    m_voices.clear();
    m_listedAtTicks = 0;
    for ( size_t i=0; i<engines.size(); ++i )
    {
        if ( engines[ i ].engine.baseUrl.IsNULLOrEmpty() )
            continue;
        SEngine engine;
        engine.name = engines[ i ].name;
        CORE::CString problem;
        if ( !SPEECH::CSpeechGlobal::Instance()->CreateSynthesizer( engines[ i ].engine, engine.synthesizer, problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: The speech engine " + engine.name + " cannot be used: " + problem );
            error = problem;
            continue;
        }
        m_engines.push_back( engine );
    }
    if ( m_engines.empty() && error.IsNULLOrEmpty() )
        error = "no speech engine is set up";
    return !m_engines.empty();
}

/*-------------------------------------------------------------------------*/

SPEECH::CISpeechSynthesizerBackendPtr
CVoiceCatalogue::GetSynthesizer( const CORE::CString& engine ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_engines.size(); ++i )
        if ( m_engines[ i ].name == engine )
            return m_engines[ i ].synthesizer;
    return m_engines.empty() ? SPEECH::CISpeechSynthesizerBackendPtr() : m_engines[ 0 ].synthesizer;
}

/*-------------------------------------------------------------------------*/

void
CVoiceCatalogue::Refresh( UInt64 maxAgeInMs )
{GUCEF_TRACE;

    const UInt64 now = MT::PrecisionTickCount();
    if ( 0 != m_listedAtTicks && MT::PrecisionTimerTicksToMs( now - m_listedAtTicks ) < maxAgeInMs )
        return;
    m_listedAtTicks = now;

    TVoiceChoiceVector voices;
    for ( size_t e=0; e<m_engines.size(); ++e )
    {
        SPEECH::TSpeechVoiceInfoVector listed;
        CORE::CString error;
        if ( !m_engines[ e ].synthesizer->ListVoices( CORE::CString::Empty, listed, error ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The speech engine " + m_engines[ e ].name + " does not list its voices: " + error );
            // what it had before is still the best guess
            for ( size_t i=0; i<m_voices.size(); ++i )
                if ( m_voices[ i ].engine == m_engines[ e ].name )
                    voices.push_back( m_voices[ i ] );
            continue;
        }
        for ( size_t i=0; i<listed.size(); ++i )
        {
            SVoiceChoice choice;
            choice.voice = listed[ i ].name;
            choice.name = listed[ i ].name;
            choice.engine = m_engines[ e ].name;
            choice.synthesizer = m_engines[ e ].synthesizer;
            choice.languages = listed[ i ].languages;
            if ( GUCEF_NULL != Find( voices, choice.name ) )
                choice.name = choice.engine + "/" + choice.name;
            voices.push_back( choice );
        }
    }
    m_voices.swap( voices );
}

/*-------------------------------------------------------------------------*/

const TVoiceChoiceVector&
CVoiceCatalogue::GetVoices( void ) const
{GUCEF_TRACE;

    return m_voices;
}

/*-------------------------------------------------------------------------*/

const SVoiceChoice*
CVoiceCatalogue::Find( const TVoiceChoiceVector& voices, const CORE::CString& name )
{GUCEF_TRACE;

    const std::string wanted = FoldName( name.STL_String() );
    if ( wanted.empty() )
        return GUCEF_NULL;
    for ( size_t i=0; i<voices.size(); ++i )
        if ( FoldName( voices[ i ].name.STL_String() ) == wanted )
            return &voices[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** "Rupert, Imogen, jarvis (en only)" */
static CORE::CString
ListNames( const TVoiceChoiceVector& voices, const CORE::CString& current, const char* mark )
{
    CORE::CString list;
    for ( size_t i=0; i<voices.size() && i<MaxVoicesListed; ++i )
    {
        if ( i > 0 )
            list += ", ";
        list += voices[ i ].name;
        if ( 1 == voices[ i ].languages.size() )
            list += " (" + voices[ i ].languages[ 0 ] + " only)";
        if ( !current.IsNULLOrEmpty() && FoldName( voices[ i ].name.STL_String() ) == FoldName( current.STL_String() ) )
            list += mark;
    }
    return list;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVoiceCatalogue::DescribeForPrompt( const TVoiceChoiceVector& voices, const CORE::CString& current )
{GUCEF_TRACE;

    if ( voices.size() < 2 )
        return CORE::CString::Empty;
    CORE::CString text = "You can change the voice you speak with. Your voices: " + ListNames( voices, CORE::CString::Empty, "" ) + ".";
    if ( !current.IsNULLOrEmpty() )
        text += " You speak as " + current + " now.";
    text += " Only when the person asks for another voice, start your answer with [voice: NAME], with a name of that list, "
            "followed by a short sentence in the new voice. Never write that otherwise.";
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVoiceCatalogue::DescribeForChat( const TVoiceChoiceVector& voices, const CORE::CString& current )
{GUCEF_TRACE;

    if ( voices.empty() )
        return "The speech engines list no voices at the moment.";
    return "Voices: " + ListNames( voices, current, " <- now" ) + ". \"!voice NAME\" picks one, \"!voice default\" goes back.";
}

/*-------------------------------------------------------------------------*/

CVoiceMarkFilter::CVoiceMarkFilter( AGENTIC::CIChatDeltaSink& next, IVoiceRequestSink* requests )
    : AGENTIC::CIChatDeltaSink()
    , m_next( next )
    , m_requests( requests )
    , m_held()
    , m_textPassed( false )
    , m_skipSpace( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CVoiceMarkFilter::OnChatDelta( const CORE::CString& text )
{GUCEF_TRACE;

    const std::string piece = text.STL_String();
    std::string pass;
    for ( size_t i=0; i<piece.size(); ++i )
    {
        const char c = piece[ i ];
        if ( !m_held.empty() )
        {
            m_held += c;
            if ( ']' == c )
            {
                std::string name;
                if ( ReadMark( m_held, name ) )
                {
                    if ( !m_textPassed && GUCEF_NULL != m_requests && !name.empty() )
                        m_requests->OnVoiceRequested( CORE::CString( name ) );
                    m_skipSpace = true;
                }
                else
                {
                    pass += m_held;
                    m_textPassed = true;
                }
                m_held.clear();
            }
            else
            if ( !CanBeMark( m_held ) || m_held.size() > MaxMarkBytes )
            {
                pass += m_held;
                m_textPassed = true;
                m_held.clear();
            }
            continue;
        }
        if ( '[' == c )
        {
            m_held = c;
            continue;
        }
        const bool space = ' ' == c || '\n' == c || '\r' == c || '\t' == c;
        if ( space && m_skipSpace )
            continue;
        m_skipSpace = false;
        if ( !space )
            m_textPassed = true;
        pass += c;
    }
    if ( pass.empty() )
        return true;
    return m_next.OnChatDelta( CORE::CString( pass ) );
}

/*-------------------------------------------------------------------------*/

bool
CVoiceMarkFilter::Finish( void )
{GUCEF_TRACE;

    if ( m_held.empty() )
        return true;
    const CORE::CString rest( m_held );
    m_held.clear();
    return m_next.OnChatDelta( rest );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVoiceMarkFilter::Remove( const CORE::CString& text, CORE::CString& requested )
{GUCEF_TRACE;

    class CCollect : public AGENTIC::CIChatDeltaSink, public IVoiceRequestSink
    {
        public:

        virtual bool OnChatDelta( const CORE::CString& piece ) GUCEF_VIRTUAL_OVERRIDE { kept += piece.STL_String(); return true; }
        virtual void OnVoiceRequested( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE { voice = name; }

        std::string kept;
        CORE::CString voice;
    };

    CCollect collect;
    CVoiceMarkFilter filter( collect, &collect );
    filter.OnChatDelta( text );
    filter.Finish();
    requested = collect.voice;
    return CORE::CString( collect.kept );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
