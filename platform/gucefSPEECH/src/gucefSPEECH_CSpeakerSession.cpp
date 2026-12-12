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

#include "gucefSPEECH_CSpeakerSession.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const size_t MaxRecentTurns = 16;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpeakerSession::CSpeakerSession( const CSpeakerVerifierSettings& settings, const CVoiceprint* voiceprint )
    : m_settings( settings )
    , m_voiceprint()
    , m_hasVoiceprint( false )
    , m_state( STATE_UNKNOWN )
    , m_verifiedAtMs( 0 )
    , m_window()
    , m_recent()
{GUCEF_TRACE;

    if ( GUCEF_NULL != voiceprint && voiceprint->IsValid() )
    {
        m_voiceprint = *voiceprint;
        m_hasVoiceprint = true;
        m_state = STATE_UNVERIFIED;
    }
}

/*-------------------------------------------------------------------------*/

void
CSpeakerSession::Drop( EState state )
{GUCEF_TRACE;

    m_state = state;
    m_verifiedAtMs = 0;
    m_window.clear();
}

/*-------------------------------------------------------------------------*/

void
CSpeakerSession::Expire( UInt64 nowMs )
{GUCEF_TRACE;

    if ( STATE_VERIFIED == m_state && nowMs > m_verifiedAtMs && nowMs - m_verifiedAtMs > (UInt64) m_settings.windowSecs * 1000 )
        Drop( STATE_UNVERIFIED );
    // speech that is older than the window does not count towards accepting a voice
    while ( !m_window.empty() && nowMs > m_window.front().atMs && nowMs - m_window.front().atMs > (UInt64) m_settings.windowSecs * 1000 )
        m_window.pop_front();
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerSession::Accumulated( TSpeakerEmbedding& mean, UInt32& speechMs ) const
{GUCEF_TRACE;

    speechMs = 0;
    if ( m_window.empty() )
        return false;
    std::vector< double > sum( m_window.front().embedding.size(), 0.0 );
    UInt64 total = 0;
    for ( size_t i=0; i<m_window.size(); ++i )
    {
        const SEntry& entry = m_window[ i ];
        for ( size_t d=0; d<sum.size(); ++d )
            sum[ d ] += (double) entry.embedding[ d ] * entry.speechMs;
        total += entry.speechMs;
    }
    mean.resize( sum.size() );
    for ( size_t d=0; d<sum.size(); ++d )
        mean[ d ] = (Float32) sum[ d ];
    if ( !CSpeakerVerifier::Normalise( mean ) )
        return false;
    speechMs = total > 0xFFFFFFFFULL ? 0xFFFFFFFFU : (UInt32) total;
    return true;
}

/*-------------------------------------------------------------------------*/

CSpeakerCheck
CSpeakerSession::AddTurn( const CSpeakerEmbeddingResult& turn, UInt64 atMs )
{GUCEF_TRACE;

    Expire( atMs );
    CSpeakerCheck check;
    check.atMs = atMs;

    if ( !CSpeakerVerifier::CanCompare( m_hasVoiceprint ? &m_voiceprint : GUCEF_NULL, turn, check ) )
    {
        // nothing is known of this voice: what was verified before does not carry over
        Drop( STATE_UNKNOWN );
        return check;
    }
    if ( STATE_UNKNOWN == m_state )
        m_state = STATE_UNVERIFIED;

    if ( turn.speechMs < m_settings.minTurnSpeechMs )
    {
        check.reason = SPEAKERREASON_TOO_SHORT;
        return check;
    }

    TSpeakerEmbedding unit = turn.embedding;
    if ( !CSpeakerVerifier::Normalise( unit ) )
    {
        check.reason = SPEAKERREASON_ENGINE_ERROR;
        Drop( STATE_UNKNOWN );
        return check;
    }

    // the same recording again: embeddings of two real utterances are never this close
    bool replay = false;
    for ( size_t i=0; i<m_recent.size() && !replay; ++i )
        replay = CSpeakerVerifier::Cosine( m_recent[ i ], unit ) >= m_settings.replayScore;
    m_recent.push_back( unit );
    if ( m_recent.size() > MaxRecentTurns )
        m_recent.pop_front();
    if ( replay )
    {
        Drop( STATE_UNVERIFIED );
        check.reason = SPEAKERREASON_REPLAY_SUSPECT;
        return check;
    }

    if ( check.score < m_settings.rejectScore )
    {
        Drop( STATE_UNVERIFIED );
        check.decision = SPEAKERDECISION_FAIL;
        check.reason = SPEAKERREASON_OTHER_VOICE;
        return check;
    }
    if ( check.score < m_settings.continueScore )
    {
        Drop( STATE_UNVERIFIED );
        check.reason = SPEAKERREASON_BELOW_CONTINUE;
        return check;
    }

    SEntry entry;
    entry.embedding = unit;
    entry.speechMs = turn.speechMs;
    entry.atMs = atMs;
    m_window.push_back( entry );
    UInt64 total = 0;
    for ( size_t i=0; i<m_window.size(); ++i )
        total += m_window[ i ].speechMs;
    while ( m_window.size() > 1 && total - m_window.front().speechMs >= m_settings.windowSpeechMs )
    {
        total -= m_window.front().speechMs;
        m_window.pop_front();
    }

    TSpeakerEmbedding mean;
    UInt32 speechMs = 0;
    const bool haveMean = Accumulated( mean, speechMs );
    const Float32 windowScore = haveMean ? CSpeakerVerifier::Score( m_voiceprint, mean ) : -2.0f;
    if ( haveMean && speechMs >= m_settings.minSpeechMs && windowScore >= m_settings.acceptScore )
    {
        m_state = STATE_VERIFIED;
        m_verifiedAtMs = atMs;
        check.decision = SPEAKERDECISION_PASS;
        check.score = windowScore;
        check.speechMs = speechMs;
        return check;
    }
    if ( STATE_VERIFIED == m_state )
    {
        // this turn resembles the voice enough to go on
        m_verifiedAtMs = atMs;
        check.decision = SPEAKERDECISION_PASS;
        return check;
    }
    check.reason = speechMs < m_settings.minSpeechMs ? SPEAKERREASON_TOO_SHORT : SPEAKERREASON_BELOW_ACCEPT;
    check.score = haveMean ? windowScore : check.score;
    check.speechMs = speechMs;
    return check;
}

/*-------------------------------------------------------------------------*/

CSpeakerSession::EState
CSpeakerSession::GetState( UInt64 nowMs ) const
{GUCEF_TRACE;

    if ( STATE_VERIFIED == m_state && nowMs > m_verifiedAtMs && nowMs - m_verifiedAtMs > (UInt64) m_settings.windowSecs * 1000 )
        return STATE_UNVERIFIED;
    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerSession::IsVerified( UInt64 nowMs ) const
{GUCEF_TRACE;

    return STATE_VERIFIED == GetState( nowMs );
}

/*-------------------------------------------------------------------------*/

UInt64
CSpeakerSession::GetVerifiedAtMs( void ) const
{GUCEF_TRACE;

    return STATE_VERIFIED == m_state ? m_verifiedAtMs : 0;
}

/*-------------------------------------------------------------------------*/

void
CSpeakerSession::Reset( void )
{GUCEF_TRACE;

    Drop( m_hasVoiceprint ? STATE_UNVERIFIED : STATE_UNKNOWN );
    m_recent.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
