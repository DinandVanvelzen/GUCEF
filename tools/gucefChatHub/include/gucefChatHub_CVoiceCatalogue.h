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

#ifndef GUCEF_CHATHUB_CVOICECATALOGUE_H
#define GUCEF_CHATHUB_CVOICECATALOGUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_CHATHUB_BOTSETTINGS_H
#include "gucefChatHub_BotSettings.h"
#define GUCEF_CHATHUB_BOTSETTINGS_H
#endif /* GUCEF_CHATHUB_BOTSETTINGS_H ? */

#ifndef GUCEF_CHATHUB_LLMVENDORCLIENT_H
#include "gucefAGENTIC_CIChatModel.h"
#define GUCEF_CHATHUB_LLMVENDORCLIENT_H
#endif /* GUCEF_CHATHUB_LLMVENDORCLIENT_H ? */

#ifndef GUCEF_SPEECH_CSPOKENCONVERSATION_H
#include "gucefSPEECH_CSpokenConversation.h"
#define GUCEF_SPEECH_CSPOKENCONVERSATION_H
#endif /* GUCEF_SPEECH_CSPOKENCONVERSATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A voice a bot can speak with */
struct SVoiceChoice
{
    GUCEF::CORE::CString name;                  /**< what people call it, and what its engine is asked for; with "engine/" in front when two engines have the name */
    GUCEF::CORE::CString voice;                 /**< the name the engine knows */
    GUCEF::CORE::CString engine;                /**< the name of the engine in the settings of the hub */
    GUCEF::SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
    GUCEF::CORE::CString::StringVector languages;   /**< empty: not limited */
};
typedef std::vector< SVoiceChoice > TVoiceChoiceVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The speech engines of the hub and the voices they have. Used from one thread */
class CVoiceCatalogue
{
    public:

    CVoiceCatalogue( void );

    /** Makes a synthesizer for every engine; one that cannot be made is left out. False, with why, when none is left */
    bool Configure( const TTtsEngineSettingsVector& engines, GUCEF::CORE::CString& error );

    /** The synthesizer of the named engine, else of the first one; NULL when there is none */
    GUCEF::SPEECH::CISpeechSynthesizerBackendPtr GetSynthesizer( const GUCEF::CORE::CString& engine ) const;

    /** Asks the engines for their voices, when that was longer than maxAgeInMs ago. Blocks while they answer */
    void Refresh( GUCEF::UInt64 maxAgeInMs );

    const TVoiceChoiceVector& GetVoices( void ) const;

    /** The voice a person means by the name: case, "-", "_" and spaces make no difference. NULL: none */
    static const SVoiceChoice* Find( const TVoiceChoiceVector& voices, const GUCEF::CORE::CString& name );

    /** What a model is told, so it can change its voice when asked. Empty when there is nothing to choose */
    static GUCEF::CORE::CString DescribeForPrompt( const TVoiceChoiceVector& voices, const GUCEF::CORE::CString& current );

    /** The list a person is shown */
    static GUCEF::CORE::CString DescribeForChat( const TVoiceChoiceVector& voices, const GUCEF::CORE::CString& current );

    private:

    struct SEngine
    {
        GUCEF::CORE::CString name;
        GUCEF::SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
    };

    std::vector< SEngine > m_engines;
    TVoiceChoiceVector m_voices;
    GUCEF::UInt64 m_listedAtTicks;              /**< 0: never */
};

/*-------------------------------------------------------------------------*/

/** What hears that a model asked for another voice */
class IVoiceRequestSink
{
    public:

    virtual ~IVoiceRequestSink() {}

    virtual void OnVoiceRequested( const GUCEF::CORE::CString& name ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Takes the marks "[voice: NAME]" out of the text of a model while it is written. A mark in front of any other text
 *  asks for that voice; later ones are only removed. Text is held back only from a "[" until it can be told apart.
 */
class CVoiceMarkFilter : public GUCEF::AGENTIC::CIChatDeltaSink
{
    public:

    /** @param requests  NULL: marks are only removed */
    CVoiceMarkFilter( GUCEF::AGENTIC::CIChatDeltaSink& next, IVoiceRequestSink* requests );

    virtual bool OnChatDelta( const GUCEF::CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE;

    /** The text is complete: passes on what was held back */
    bool Finish( void );

    /** The text without its marks; 'requested' gets the voice a leading one asks for, else it is empty */
    static GUCEF::CORE::CString Remove( const GUCEF::CORE::CString& text, GUCEF::CORE::CString& requested );

    private:

    CVoiceMarkFilter( const CVoiceMarkFilter& src );
    CVoiceMarkFilter& operator=( const CVoiceMarkFilter& src );

    GUCEF::AGENTIC::CIChatDeltaSink& m_next;
    IVoiceRequestSink* m_requests;
    std::string m_held;                         /**< starts with "[" when not empty */
    bool m_textPassed;                          /**< something other than space went on */
    bool m_skipSpace;                           /**< after a mark */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CVOICECATALOGUE_H ? */
