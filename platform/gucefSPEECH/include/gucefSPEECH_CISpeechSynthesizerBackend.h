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

#ifndef GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#define GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H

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
 *  A text to speech engine. Backends are made by name through CSpeechGlobal; plugins register them. After Configure() a
 *  backend does not change, so one instance serves calls of several threads at once. A backend makes no threads.
 */
class GUCEF_SPEECH_EXPORT_CPP CISpeechSynthesizerBackend
{
    public:

    CISpeechSynthesizerBackend( void );
    virtual ~CISpeechSynthesizerBackend();

    virtual const CString& GetBackendName( void ) const = 0;

    /** Once, before any other call. False with the reason in error when the settings cannot be used */
    virtual bool Configure( const CSpeechEngineSettings& settings, CString& error ) = 0;

    /** What the backend can do. No IO */
    virtual void GetCapabilities( CSpeechSynthesizerCapabilities& capabilities ) const = 0;

    /** Asks the engine whether it is there and what it has. Blocks */
    virtual bool Probe( CSpeechEngineStatus& status ) = 0;

    /** The voices of the engine, of one language when 'language' (ISO 639-1) is given. Blocks */
    virtual bool ListVoices( const CString& language, TSpeechVoiceInfoVector& voices, CString& error ) = 0;

    /**
     *  Speaks one piece of text. Blocks until the speech is delivered to the sink, the sink says stop or the token is
     *  cancelled. A streaming engine's blocks reach the sink as they arrive, so a stop takes effect within one block.
     *  @param cancel  may be NULL
     *  @return false with result.errorKind and result.error
     */
    virtual bool Synthesize( const CSpeechSynthesisRequest& request ,
                             ISpeechPcmSink& sink                   ,
                             const TSpeechCancelTokenPtr& cancel    ,
                             CSpeechSynthesisResult& result         ) = 0;

    private:

    CISpeechSynthesizerBackend( const CISpeechSynthesizerBackend& src );              /**< not implemented */
    CISpeechSynthesizerBackend& operator=( const CISpeechSynthesizerBackend& src );   /**< not implemented */
};

typedef CORE::CTAbstractFactory< CORE::CString, CISpeechSynthesizerBackend, MT::CMutex > CSpeechSynthesizerBackendFactory;
typedef CSpeechSynthesizerBackendFactory::TProductPtr                                    CISpeechSynthesizerBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H ? */
