/*
 *  speechpluginZONOS: ZONOS speech synthesizer backend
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

#include <string>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "speechpluginZONOS_CZonosSpeechSynthesizer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECHPLUGIN {
namespace ZONOS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CZonosSpeechSynthesizer::BackendName = "zonos";
const UInt32 CZonosSpeechSynthesizer::DefaultSampleRate;

static const char* const DefaultModel = "zonos3";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static std::string
LowerCase( const CORE::CString& text )
{
    std::string result = text.STL_String();
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return result;
}

/*-------------------------------------------------------------------------*/

/** A voice name as it is compared: the service writes the '-' of a name as a space */
static std::string
PlainVoiceName( const CORE::CString& name )
{
    std::string result = LowerCase( name );
    for ( size_t i=0; i<result.size(); ++i )
        if ( '-' == result[ i ] )
            result[ i ] = ' ';
    return result;
}

/*-------------------------------------------------------------------------*/

/** The voice with the asked name, else the first whose name starts with it; GUCEF_NULL for none */
static const SPEECH::CSpeechVoiceInfo*
FindVoice( const SPEECH::TSpeechVoiceInfoVector& voices, const std::string& wanted )
{
    for ( size_t i=0; i<voices.size(); ++i )
        if ( PlainVoiceName( voices[ i ].name ) == wanted )
            return &voices[ i ];
    for ( size_t i=0; i<voices.size(); ++i )
        if ( 0 == PlainVoiceName( voices[ i ].name ).compare( 0, wanted.size(), wanted ) )
            return &voices[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CZonosSpeechSynthesizer::CZonosSpeechSynthesizer( void )
    : OPENAIGLUE::COpenAiSpeechSynthesizer()
    , m_voicesLock()
    , m_voices()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CZonosSpeechSynthesizer::~CZonosSpeechSynthesizer()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CZonosSpeechSynthesizer::GetBackendName( void ) const
{GUCEF_TRACE;

    return BackendName;
}

/*-------------------------------------------------------------------------*/

void
CZonosSpeechSynthesizer::GetCapabilities( SPEECH::CSpeechSynthesizerCapabilities& capabilities ) const
{GUCEF_TRACE;

    OPENAIGLUE::COpenAiSpeechSynthesizer::GetCapabilities( capabilities );
    capabilities.clonedVoices = true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CZonosSpeechSynthesizer::ToEngineLanguage( const CORE::CString& language )
{GUCEF_TRACE;

    std::string code = LowerCase( language );
    for ( size_t i=0; i<code.size(); ++i )
        if ( '_' == code[ i ] )
            code[ i ] = '-';
    const size_t dash = code.find( '-' );
    const std::string primary = code.substr( 0, dash );
    if ( "en" != primary )
        return CORE::CString( primary.c_str() );
    return CORE::CString( "en-gb" == code ? "en_gb" : "en_us" );
}

/*-------------------------------------------------------------------------*/

void
CZonosSpeechSynthesizer::BuildRequest( const SPEECH::CSpeechSynthesisRequest& request, CORE::CDataNode& body ) const
{GUCEF_TRACE;

    OPENAIGLUE::COpenAiSpeechSynthesizer::BuildRequest( request, body );
    if ( GetSettings().model.IsNULLOrEmpty() && !GetSettings().extra.HasKey( "model" ) )
        body.SetAttribute( "model", CORE::CString( DefaultModel ) );
    if ( !request.language.IsNULLOrEmpty() )
        body.SetAttribute( "language", ToEngineLanguage( request.language ) );
}

/*-------------------------------------------------------------------------*/

bool
CZonosSpeechSynthesizer::ReadStreamFormat( const WEB::CHttpResponseData& response, SPEECH::CSpeechPcmFormat& format ) const
{GUCEF_TRACE;

    format.sampleRate = DefaultSampleRate;
    format.channels = 1;
    format.sampleType = AUDIO::SAMPLETYPE_FLOAT32;
    WEB::CHttpResponseData::TStringMap::const_iterator i = response.otherHeaders.begin();
    while ( i != response.otherHeaders.end() )
    {
        const std::string name = LowerCase( (*i).first );
        if ( "x-audio-sample-rate" == name )
            format.sampleRate = CORE::StringToUInt32( (*i).second );
        else
        if ( "x-audio-format" == name && std::string::npos != LowerCase( (*i).second ).find( "int16" ) )
            format.sampleType = AUDIO::SAMPLETYPE_INT16;
        ++i;
    }
    return format.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CZonosSpeechSynthesizer::ReadSpeakers( SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error ) const
{GUCEF_TRACE;

    voices.clear();
    const std::string base = GetSettings().baseUrl.STL_String();
    const size_t slash = base.rfind( '/' );
    const size_t authority = base.find( "://" );
    const bool hasPath = std::string::npos != slash && std::string::npos != authority && slash > authority + 2;
    CORE::CDataNode answer;
    if ( !GetJson( CORE::CString( ( hasPath ? base.substr( 0, slash ) : base ).c_str() ) + "/v2/speakers", answer, error ) )
        return false;
    const CORE::CDataNode* speakers = answer.FindChild( "speakers" );
    if ( GUCEF_NULL == speakers )
    {
        error = "the voice list of the speech engine holds no speakers";
        return false;
    }
    CORE::CDataNode::const_iterator i = speakers->ConstBegin();
    while ( i != speakers->ConstEnd() )
    {
        const CORE::CDataNode& speaker = *(*i);
        ++i;
        SPEECH::CSpeechVoiceInfo voice;
        voice.name = speaker.GetAttributeValueOrChildValueByName( "label" ).AsString();
        voice.id = speaker.GetAttributeValueOrChildValueByName( "id" ).AsString();
        if ( voice.id.IsNULLOrEmpty() )
            voice.id = voice.name;
        if ( voice.name.IsNULLOrEmpty() )
            voice.name = voice.id;
        if ( voice.name.IsNULLOrEmpty() )
            continue;
        const CORE::CString scope = speaker.GetAttributeValueOrChildValueByName( "scope" ).AsString();
        voice.kind = scope == "piper" ? CORE::CString( "trained" ) : ( scope == "builtin" || scope.IsNULLOrEmpty() ? scope : CORE::CString( "cloned" ) );
        voice.isDefault = speaker.GetAttributeValueOrChildValueByName( "is_default" ).AsBool();
        const CORE::CDataNode* languages = speaker.FindChild( "languages" );
        if ( GUCEF_NULL != languages )
        {
            CORE::CDataNode::const_iterator n = languages->ConstBegin();
            while ( n != languages->ConstEnd() )
            {
                const CORE::CString language = (*n)->GetValue().AsString();
                if ( !language.IsNULLOrEmpty() )
                    voice.languages.push_back( language );
                ++n;
            }
        }
        voices.push_back( voice );
    }
    MT::CScopeMutex scope( m_voicesLock );
    m_voices = voices;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CZonosSpeechSynthesizer::FetchVoices( SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error )
{GUCEF_TRACE;

    return ReadSpeakers( voices, error );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CZonosSpeechSynthesizer::ResolveVoice( const CORE::CString& asked ) const
{GUCEF_TRACE;

    const std::string wanted = PlainVoiceName( asked );
    SPEECH::TSpeechVoiceInfoVector voices;
    {
        MT::CScopeMutex scope( m_voicesLock );
        voices = m_voices;
    }
    // the list as read before serves while it has the voice; a voice made since then is found by reading it again
    for ( int attempt=0; attempt<2; ++attempt )
    {
        if ( wanted.empty() )
        {
            for ( size_t i=0; i<voices.size(); ++i )
                if ( voices[ i ].isDefault )
                    return voices[ i ].id;
        }
        else
        {
            const SPEECH::CSpeechVoiceInfo* voice = FindVoice( voices, wanted );
            if ( GUCEF_NULL != voice )
                return voice->id;
        }
        if ( attempt > 0 || ( wanted.empty() && !voices.empty() ) )
            break;
        CORE::CString error;
        if ( !ReadSpeakers( voices, error ) )
            break;
    }
    // as asked: the engine says whether it has it
    return asked;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ZONOS */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
