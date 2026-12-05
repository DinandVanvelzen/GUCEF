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

#ifndef GUCEF_SPEECH_CSPEECHLANGUAGE_H
#define GUCEF_SPEECH_CSPEECHLANGUAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#include "gucefSPEECH_CISpeechRecognizerBackend.h"
#define GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H ? */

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

/** Language names and codes, and recognition among the languages a person is expected to speak */
class GUCEF_SPEECH_EXPORT_CPP CSpeechLanguage
{
    public:

    /** "English", "english", "en", "EN-gb", "nl_NL" give the ISO 639-1 code ("en", "nl"); empty when unknown */
    static CORE::CString Normalise( const CORE::CString& reported );

    /**
     *  A recognition among request.expectedLanguages. With a fixed request.language, or without expected languages, it
     *  is a plain recognition. Otherwise the engine detects the language; when what it detected is not one of the
     *  expected ones, the audio is recognised once in each expected language and the most confident result counts, a
     *  tie going to 'previous' (the language of the turn before). Blocks.
     */
    static bool TranscribeExpecting( CISpeechRecognizerBackend& backend      ,
                                     const CSpeechRecognitionRequest& request ,
                                     const CORE::CString& previous           ,
                                     const TSpeechCancelTokenPtr& cancel     ,
                                     CSpeechRecognitionResult& result        );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSPEECHLANGUAGE_H ? */
