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

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefSPEECH_CSpeechLanguage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The language names a transcription may report, with the ISO 639-1 code behind each of them */
static const char* gLanguageNames[] =
{
    "english", "en", "dutch", "nl", "nederlands", "nl",
    "german", "de", "french", "fr", "spanish", "es",
    "italian", "it", "portuguese", "pt", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

static char
ToLowerAscii( const char c )
{GUCEF_TRACE;

    return ( c >= 'A' && c <= 'Z' ) ? char( c - 'A' + 'a' ) : c;
}

/*-------------------------------------------------------------------------*/

static bool
IsAsciiLetter( const char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' );
}

/*-------------------------------------------------------------------------*/

/** The name lower case, with the white space at both ends gone */
static std::string
LowerAndTrim( const CORE::CString& reported )
{GUCEF_TRACE;

    const std::string bytes = reported.STL_String();

    size_t begin = 0;
    while ( begin < bytes.size() && (unsigned char) bytes[ begin ] <= 0x20 )
        ++begin;

    size_t end = bytes.size();
    while ( end > begin && (unsigned char) bytes[ end - 1 ] <= 0x20 )
        --end;

    std::string name;
    name.reserve( end - begin );
    for ( size_t i = begin; i < end; ++i )
        name += ToLowerAscii( bytes[ i ] );

    return name;
}

/*-------------------------------------------------------------------------*/

/** What stands before the region of a language: "nl" of "nl-BE" and of "nl_BEL" */
static std::string
WithoutRegion( const std::string& name )
{GUCEF_TRACE;

    const size_t separator = name.find_first_of( "-_" );
    if ( std::string::npos == separator )
        return name;

    return name.substr( 0, separator );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CSpeechLanguage::Normalise( const CORE::CString& reported )
{GUCEF_TRACE;

    const std::string language = WithoutRegion( LowerAndTrim( reported ) );
    if ( language.empty() )
        return CORE::CString();

    for ( UInt32 i = 0; GUCEF_NULL != gLanguageNames[ i ]; i += 2 )
    {
        if ( language == gLanguageNames[ i ] )
            return CORE::CString( gLanguageNames[ i + 1 ] );
    }

    if ( 2 == language.size() &&
         IsAsciiLetter( language[ 0 ] ) && IsAsciiLetter( language[ 1 ] ) )
    {
        return CORE::CString( language );
    }

    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
CSpeechLanguage::TranscribeExpecting( CISpeechRecognizerBackend& backend           ,
                                      const CSpeechRecognitionRequest& request     ,
                                      const CORE::CString& previous                ,
                                      const TSpeechCancelTokenPtr& cancel          ,
                                      CSpeechRecognitionResult& result             )
{GUCEF_TRACE;

    if ( !backend.Transcribe( request, cancel, result ) )
        return false;

    // the language a fixed request asks for is the language of the answer, whatever the engine detected
    if ( !request.language.IsNULLOrEmpty() )
    {
        result.language = Normalise( request.language );
        return true;
    }

    result.language = Normalise( result.language );
    if ( 0 == request.expectedLanguages.size() || result.language.IsNULLOrEmpty() )
        return true;

    const CORE::CString previousLanguage = Normalise( previous );
    for ( size_t i = 0; i < request.expectedLanguages.size(); ++i )
    {
        if ( Normalise( request.expectedLanguages[ i ] ) == result.language )
            return true;
    }

    // what was detected is a language nobody here speaks: recognise in each of the expected ones and take the surest
    if ( IsSpeechCancelled( cancel ) )
        return result.Fail( SPEECHERROR_CANCELLED, "the recognition was cancelled before it was tried in the expected languages" );

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CSpeechLanguage: detected language \"" + result.language +
                                                   "\" is not one that is expected, recognising in each that is" );

    CSpeechRecognitionRequest expectedRequest = request;
    CSpeechRecognitionResult best;
    bool haveBest = false;

    for ( size_t i = 0; i < request.expectedLanguages.size(); ++i )
    {
        const CORE::CString language = Normalise( request.expectedLanguages[ i ] );
        if ( language.IsNULLOrEmpty() )
            continue;

        expectedRequest.language = language;

        CSpeechRecognitionResult attempt;
        if ( !backend.Transcribe( expectedRequest, cancel, attempt ) )
        {
            result = attempt;
            return false;
        }
        attempt.language = language;

        const bool better = !haveBest ||
                            attempt.confidence > best.confidence ||
                            ( attempt.confidence == best.confidence && language == previousLanguage );
        if ( better )
        {
            best = attempt;
            haveBest = true;
        }

        if ( IsSpeechCancelled( cancel ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSpeechLanguage: the recognition in the expected languages was cancelled after \"" + language + "\"" );
            return result.Fail( SPEECHERROR_CANCELLED, "the recognition was cancelled while it was tried in the expected languages" );
        }
    }

    if ( !haveBest )
        return true;

    result = best;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
