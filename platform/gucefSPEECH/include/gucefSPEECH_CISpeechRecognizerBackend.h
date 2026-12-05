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

#ifndef GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#define GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_SPEECH_SPEECHTYPES_H
#include "gucefSPEECH_SpeechTypes.h"
#define GUCEF_SPEECH_SPEECHTYPES_H
#endif /* GUCEF_SPEECH_SPEECHTYPES_H ? */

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

/**
 *  A speech to text engine. Backends are made by name through CSpeechGlobal; plugins register them. After Configure() a
 *  backend does not change, so one instance serves calls of several threads at once. A backend makes no threads.
 */
class GUCEF_SPEECH_EXPORT_CPP CISpeechRecognizerBackend
{
    public:

    CISpeechRecognizerBackend( void );
    virtual ~CISpeechRecognizerBackend();

    virtual const CString& GetBackendName( void ) const = 0;

    /** Once, before any other call. False with the reason in error when the settings cannot be used */
    virtual bool Configure( const CSpeechEngineSettings& settings, CString& error ) = 0;

    /** What the backend accepts. No IO */
    virtual void GetCapabilities( CSpeechRecognizerCapabilities& capabilities ) const = 0;

    /** Asks the engine whether it is there and what it has. Blocks */
    virtual bool Probe( CSpeechEngineStatus& status ) = 0;

    /**
     *  The text of a recording. Blocks for as long as the engine takes.
     *  @param cancel  may be NULL
     *  @return false with result.errorKind and result.error. Silence is success with an empty text
     */
    virtual bool Transcribe( const CSpeechRecognitionRequest& request ,
                             const TSpeechCancelTokenPtr& cancel      ,
                             CSpeechRecognitionResult& result         ) = 0;

    private:

    CISpeechRecognizerBackend( const CISpeechRecognizerBackend& src );              /**< not implemented */
    CISpeechRecognizerBackend& operator=( const CISpeechRecognizerBackend& src );   /**< not implemented */
};

typedef CORE::CTAbstractFactory< CORE::CString, CISpeechRecognizerBackend, MT::CMutex > CSpeechRecognizerBackendFactory;
typedef CSpeechRecognizerBackendFactory::TProductPtr                                    CISpeechRecognizerBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H ? */
