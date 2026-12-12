/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#include "gucefChatHub_CSpeakerGate.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const EnrolSentences[] =
{
    "The quick brown fox jumps over the lazy dog near the old harbour.",
    "Please remind me to call the dentist on Thursday morning before lunch.",
    "Seven large boxes of ripe oranges were shipped across the quiet lake yesterday.",
    "Whenever it rains in the evening, we usually cook soup and listen to music.",
    "Could you turn down the lights in the kitchen and play something relaxing?",
    "My favourite season is autumn, when the leaves turn yellow and the air is crisp."
};
static const UInt32 EnrolSentenceCount = (UInt32) ( sizeof( EnrolSentences ) / sizeof( EnrolSentences[ 0 ] ) );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
SpeakerKeyOf( const CORE::CString& accountId )
{GUCEF_TRACE;

    std::string result = accountId.STL_String();
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return CORE::CString( result );
}

/*-------------------------------------------------------------------------*/

bool
CMemoryEnrolmentWindows::Open( const CORE::CString& accountId, UInt64 untilUnixSecs )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    m_until[ SpeakerKeyOf( accountId ) ] = untilUnixSecs;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryEnrolmentWindows::IsOpen( const CORE::CString& accountId, UInt64 nowUnixSecs )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    std::map< CORE::CString, UInt64 >::const_iterator i = m_until.find( SpeakerKeyOf( accountId ) );
    return i != m_until.end() && (*i).second > nowUnixSecs;
}

/*-------------------------------------------------------------------------*/

bool
CMemoryEnrolmentWindows::Close( const CORE::CString& accountId )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    m_until.erase( SpeakerKeyOf( accountId ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CSpeakerGate::CSpeakerGate( const SPEECH::CISpeakerEmbedderBackendPtr& embedder     ,
                            const SPEECH::CSpeakerVerifierSettings& verifierSettings ,
                            const SPEECH::TVoiceprintStorePtr& store                 ,
                            const TEnrolmentWindowsPtr& windows                      ,
                            UInt32 enrolSamples                                      )
    : m_embedder( embedder )
    , m_verifier( verifierSettings )
    , m_store( store )
    , m_windows( windows )
    , m_volatile()
    , m_enrolSamples( enrolSamples < verifierSettings.enrolMinSamples ? verifierSettings.enrolMinSamples : enrolSamples )
    , m_lock()
    , m_enrolling()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const SPEECH::CISpeakerEmbedderBackendPtr&
CSpeakerGate::GetEmbedder( void ) const
{GUCEF_TRACE;

    return m_embedder;
}

/*-------------------------------------------------------------------------*/

const SPEECH::CSpeakerVerifierSettings&
CSpeakerGate::GetVerifierSettings( void ) const
{GUCEF_TRACE;

    return m_verifier.GetSettings();
}

/*-------------------------------------------------------------------------*/

SPEECH::CIVoiceprintStore&
CSpeakerGate::GetStore( void )
{GUCEF_TRACE;

    return *m_store;
}

/*-------------------------------------------------------------------------*/

CIEnrolmentWindows&
CSpeakerGate::GetWindows( void )
{GUCEF_TRACE;

    return *m_windows;
}

/*-------------------------------------------------------------------------*/

SPEECH::CSpeakerSession*
CSpeakerGate::NewSession( const CORE::CString& accountId )
{GUCEF_TRACE;

    SPEECH::CVoiceprint voiceprint;
    const bool has = !m_store.IsNULL() && m_store->Load( SpeakerKeyOf( accountId ), voiceprint );
    return GUCEF_NEW SPEECH::CSpeakerSession( m_verifier.GetSettings(), has ? &voiceprint : GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

SPEECH::CSpeakerCheck
CSpeakerGate::CheckRecording( const CORE::CString& accountId                 ,
                              const CORE::CDynamicBuffer& audio              ,
                              const CORE::CString& fileName                  ,
                              const CORE::CString& mimeType                  ,
                              const SPEECH::TSpeechCancelTokenPtr& cancel    ,
                              UInt64 nowMs                                   )
{GUCEF_TRACE;

    SPEECH::CVoiceprint voiceprint;
    const bool has = !m_store.IsNULL() && m_store->Load( SpeakerKeyOf( accountId ), voiceprint );
    SPEECH::CSpeakerEmbeddingResult embedding;
    if ( m_embedder.IsNULL() )
        embedding.Fail( SPEECH::SPEECHERROR_UNSUPPORTED, "no speaker embedder" );
    else
    if ( has )
    {
        SPEECH::CSpeakerEmbeddingRequest request;
        request.audio = audio;
        request.fileName = fileName;
        request.mimeType = mimeType;
        if ( !m_embedder->Embed( request, cancel, embedding ) && SPEECH::SPEECHERROR_NONE == embedding.errorKind )
            embedding.Fail( SPEECH::SPEECHERROR_ENGINE, "the speaker embedder failed" );
    }
    // without a voiceprint there is nothing to compare with: the engine is not asked to embed what it cannot be used for
    return m_verifier.Verify( has ? &voiceprint : GUCEF_NULL, embedding, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CSpeakerGate::SetVolatileAccounts( const TVolatileAccountsPtr& accounts )
{GUCEF_TRACE;

    MT::CScopeMutex scope( m_lock );
    m_volatile = accounts;
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerGate::IsEnrolmentOpen( const CORE::CString& accountId )
{GUCEF_TRACE;

    if ( m_windows.IsNULL() )
        return false;
    return m_windows->IsOpen( accountId, (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch() );
}

/*-------------------------------------------------------------------------*/

const char*
CSpeakerGate::EnrolmentSentence( UInt32 index )
{GUCEF_TRACE;

    return EnrolSentences[ index % EnrolSentenceCount ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSpeakerGate::EnrolmentTurn( const CORE::CString& accountId, const SPEECH::CSpeakerEmbeddingResult& turn )
{GUCEF_TRACE;

    const CORE::CString key = SpeakerKeyOf( accountId );
    if ( !IsEnrolmentOpen( accountId ) )
    {
        MT::CScopeMutex scope( m_lock );
        m_enrolling.erase( key );
        return CORE::CString();
    }

    if ( !m_volatile.IsNULL() && m_volatile->IsVolatile( accountId ) )
    {
        MT::CScopeMutex scope( m_lock );
        m_enrolling.erase( key );
        return "Your account is in volatile mode, so I do not keep anything of you on disk, and that includes a voiceprint. Send !volatile off first if you want to enrol your voice.";
    }

    MT::CScopeMutex scope( m_lock );
    std::map< CORE::CString, std::vector< SPEECH::CSpeakerEmbeddingResult > >::iterator found = m_enrolling.find( key );
    if ( found == m_enrolling.end() )
    {
        // the first turn of the window only starts it: it is not known what was said
        m_enrolling[ key ] = std::vector< SPEECH::CSpeakerEmbeddingResult >();
        return CORE::CString( "I am ready to learn your voice. I will ask for " ) + CORE::ToString( m_enrolSamples ) +
               " short sentences. Please read the first one: " + EnrolmentSentence( 0 );
    }

    std::vector< SPEECH::CSpeakerEmbeddingResult >& samples = (*found).second;
    if ( SPEECH::SPEECHERROR_NONE != turn.errorKind || turn.embedding.empty() )
        return CORE::CString( "I could not use that. Please read the sentence again: " ) + EnrolmentSentence( (UInt32) samples.size() );
    if ( turn.speechMs < m_verifier.GetSettings().enrolMinSampleSpeechMs )
        return CORE::CString( "That was a little short. Please read the whole sentence: " ) + EnrolmentSentence( (UInt32) samples.size() );
    samples.push_back( turn );
    if ( samples.size() < m_enrolSamples )
        return CORE::CString( "Thank you. " ) + CORE::ToString( (UInt32) samples.size() ) + " of " + CORE::ToString( m_enrolSamples ) +
               ". Please read: " + EnrolmentSentence( (UInt32) samples.size() );

    SPEECH::CVoiceprint voiceprint;
    CORE::CString reason;
    const bool made = m_verifier.Enrol( key, samples, (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch(), voiceprint, reason );
    m_enrolling.erase( key );
    if ( !made )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: The enrolment of a voice did not work: " + reason );
        return CORE::CString( "I could not make a voiceprint of that: " ) + reason + ". Let us start again. Please read: " + EnrolmentSentence( 0 );
    }
    if ( m_store.IsNULL() || !m_store->Store( voiceprint ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: A voiceprint could not be stored" );
        return "I could not keep your voiceprint. Please tell whoever runs me.";
    }
    m_windows->Close( accountId );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: A voice was enrolled" );
    return "Your voice is enrolled. I will recognise you from now on.";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
