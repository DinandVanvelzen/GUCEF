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

#include <math.h>

#include "gucefSPEECH_CSpeakerVerifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpeakerVerifierSettings::CSpeakerVerifierSettings( void )
    : acceptScore( 0.60f )
    , continueScore( 0.45f )
    , rejectScore( 0.30f )
    , minSpeechMs( 6000 )
    , minTurnSpeechMs( 1200 )
    , windowSecs( 120 )
    , windowSpeechMs( 10000 )
    , replayScore( 0.985f )
    , enrolMinSamples( 4 )
    , enrolMinSampleSpeechMs( 3000 )
    , enrolConsistencyScore( 0.50f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpeakerVerifierSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    acceptScore = config.GetAttributeValueOrChildValueByName( "acceptScore" ).AsFloat32( acceptScore );
    continueScore = config.GetAttributeValueOrChildValueByName( "continueScore" ).AsFloat32( continueScore );
    rejectScore = config.GetAttributeValueOrChildValueByName( "rejectScore" ).AsFloat32( rejectScore );
    minSpeechMs = config.GetAttributeValueOrChildValueByName( "minSpeechMs" ).AsUInt32( minSpeechMs );
    minTurnSpeechMs = config.GetAttributeValueOrChildValueByName( "minTurnSpeechMs" ).AsUInt32( minTurnSpeechMs );
    windowSecs = config.GetAttributeValueOrChildValueByName( "windowSecs" ).AsUInt32( windowSecs );
    windowSpeechMs = config.GetAttributeValueOrChildValueByName( "windowSpeechMs" ).AsUInt32( windowSpeechMs );
    replayScore = config.GetAttributeValueOrChildValueByName( "replayScore" ).AsFloat32( replayScore );
    enrolMinSamples = config.GetAttributeValueOrChildValueByName( "enrolMinSamples" ).AsUInt32( enrolMinSamples );
    enrolMinSampleSpeechMs = config.GetAttributeValueOrChildValueByName( "enrolMinSampleSpeechMs" ).AsUInt32( enrolMinSampleSpeechMs );
    enrolConsistencyScore = config.GetAttributeValueOrChildValueByName( "enrolConsistencyScore" ).AsFloat32( enrolConsistencyScore );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerVerifierSettings::Validate( CString& error ) const
{GUCEF_TRACE;

    if ( !( rejectScore < continueScore && continueScore <= acceptScore && acceptScore <= 1.0f && rejectScore > -1.0f ) )
    {
        error = "the scores must satisfy -1 < rejectScore < continueScore <= acceptScore <= 1";
        return false;
    }
    if ( 0 == minSpeechMs || 0 == windowSecs || windowSpeechMs < minSpeechMs )
    {
        error = "minSpeechMs and windowSecs must be more than 0 and windowSpeechMs at least minSpeechMs";
        return false;
    }
    if ( enrolMinSamples < 2 || !( replayScore > acceptScore && replayScore <= 1.0f ) )
    {
        error = "enrolMinSamples must be at least 2 and replayScore above acceptScore and at most 1";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSpeakerVerifier::CSpeakerVerifier( const CSpeakerVerifierSettings& settings )
    : m_settings( settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CSpeakerVerifierSettings&
CSpeakerVerifier::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

Float32
CSpeakerVerifier::Cosine( const TSpeakerEmbedding& a, const TSpeakerEmbedding& b )
{GUCEF_TRACE;

    if ( a.empty() || a.size() != b.size() )
        return -2.0f;
    double dot = 0.0;
    double na = 0.0;
    double nb = 0.0;
    for ( size_t i=0; i<a.size(); ++i )
    {
        const double x = a[ i ];
        const double y = b[ i ];
        dot += x * y;
        na += x * x;
        nb += y * y;
    }
    if ( !( na > 0.0 ) || !( nb > 0.0 ) || !( dot == dot ) )
        return -2.0f;
    double cosine = dot / ( sqrt( na ) * sqrt( nb ) );
    if ( cosine > 1.0 )
        cosine = 1.0;
    if ( cosine < -1.0 )
        cosine = -1.0;
    return (Float32) cosine;
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerVerifier::Normalise( TSpeakerEmbedding& v )
{GUCEF_TRACE;

    double sum = 0.0;
    for ( size_t i=0; i<v.size(); ++i )
    {
        const double x = v[ i ];
        if ( !( x == x ) || x > 1e12 || x < -1e12 )
            return false;
        sum += x * x;
    }
    if ( !( sum > 0.0 ) )
        return false;
    const double length = sqrt( sum );
    for ( size_t i=0; i<v.size(); ++i )
        v[ i ] = (Float32) ( v[ i ] / length );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CSpeakerVerifier::Score( const CVoiceprint& voiceprint, const TSpeakerEmbedding& embedding )
{GUCEF_TRACE;

    return Cosine( voiceprint.mean, embedding );
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerVerifier::Enrol( const CString& speakerId                            ,
                         const std::vector< CSpeakerEmbeddingResult >& samples ,
                         UInt64 createdAtUnixSecs                            ,
                         CVoiceprint& voiceprint                             ,
                         CString& reason                                     ) const
{GUCEF_TRACE;

    voiceprint = CVoiceprint();
    if ( speakerId.IsNULLOrEmpty() )
    {
        reason = "no speaker id";
        return false;
    }
    if ( samples.size() < m_settings.enrolMinSamples )
    {
        reason = "too few samples: " + CORE::ToString( (UInt32) samples.size() ) + " of " + CORE::ToString( m_settings.enrolMinSamples );
        return false;
    }
    std::vector< TSpeakerEmbedding > unit;
    UInt64 totalSpeech = 0;
    for ( size_t i=0; i<samples.size(); ++i )
    {
        const CSpeakerEmbeddingResult& sample = samples[ i ];
        if ( SPEECHERROR_NONE != sample.errorKind || sample.embedding.empty() )
        {
            reason = "sample " + CORE::ToString( (UInt32) ( i + 1 ) ) + " has no embedding";
            return false;
        }
        if ( sample.modelId != samples[ 0 ].modelId || sample.embedding.size() != samples[ 0 ].embedding.size() || sample.modelId.IsNULLOrEmpty() )
        {
            reason = "the samples were not made by one model";
            return false;
        }
        if ( sample.speechMs < m_settings.enrolMinSampleSpeechMs )
        {
            reason = "sample " + CORE::ToString( (UInt32) ( i + 1 ) ) + " has too little speech";
            return false;
        }
        TSpeakerEmbedding copy = sample.embedding;
        if ( !Normalise( copy ) )
        {
            reason = "sample " + CORE::ToString( (UInt32) ( i + 1 ) ) + " has an invalid embedding";
            return false;
        }
        unit.push_back( copy );
        totalSpeech += sample.speechMs;
    }

    const size_t dimension = unit[ 0 ].size();
    std::vector< double > sum( dimension, 0.0 );
    for ( size_t i=0; i<unit.size(); ++i )
        for ( size_t d=0; d<dimension; ++d )
            sum[ d ] += unit[ i ][ d ];

    // each sample against the mean of the others: a sample of another voice stands out
    Float32 lowest = 2.0f;
    for ( size_t i=0; i<unit.size(); ++i )
    {
        TSpeakerEmbedding others( dimension );
        for ( size_t d=0; d<dimension; ++d )
            others[ d ] = (Float32) ( sum[ d ] - unit[ i ][ d ] );
        const Float32 score = Cosine( unit[ i ], others );
        if ( score < lowest )
            lowest = score;
    }
    if ( lowest < m_settings.enrolConsistencyScore )
    {
        reason = "the samples are not consistent: they may be of more than one voice";
        return false;
    }

    TSpeakerEmbedding mean( dimension );
    for ( size_t d=0; d<dimension; ++d )
        mean[ d ] = (Float32) sum[ d ];
    if ( !Normalise( mean ) )
    {
        reason = "the samples cancel each other out";
        return false;
    }
    voiceprint.speakerId = speakerId;
    voiceprint.modelId = samples[ 0 ].modelId;
    voiceprint.mean = mean;
    voiceprint.enrolmentCount = (UInt32) samples.size();
    voiceprint.totalSpeechMs = totalSpeech > 0xFFFFFFFFULL ? 0xFFFFFFFFU : (UInt32) totalSpeech;
    voiceprint.consistency = lowest;
    voiceprint.createdAtUnixSecs = createdAtUnixSecs;
    if ( !voiceprint.IsValid() )
    {
        voiceprint = CVoiceprint();
        reason = "the voiceprint is not valid (an id or model with a line break?)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpeakerVerifier::CanCompare( const CVoiceprint* voiceprint, const CSpeakerEmbeddingResult& embedding, CSpeakerCheck& check )
{GUCEF_TRACE;

    check.decision = SPEAKERDECISION_INCONCLUSIVE;
    check.speechMs = embedding.speechMs;
    if ( GUCEF_NULL == voiceprint || !voiceprint->IsValid() )
    {
        check.reason = SPEAKERREASON_NOT_ENROLLED;
        return false;
    }
    if ( SPEECHERROR_NONE != embedding.errorKind || embedding.embedding.empty() )
    {
        check.reason = SPEAKERREASON_ENGINE_ERROR;
        return false;
    }
    if ( embedding.modelId != voiceprint->modelId || embedding.embedding.size() != voiceprint->mean.size() )
    {
        check.reason = SPEAKERREASON_MODEL_MISMATCH;
        return false;
    }
    check.score = Score( *voiceprint, embedding.embedding );
    if ( check.score < -1.5f )
    {
        check.reason = SPEAKERREASON_ENGINE_ERROR;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSpeakerCheck
CSpeakerVerifier::Verify( const CVoiceprint* voiceprint, const CSpeakerEmbeddingResult& embedding, UInt64 atMs ) const
{GUCEF_TRACE;

    CSpeakerCheck check;
    check.atMs = atMs;
    if ( !CanCompare( voiceprint, embedding, check ) )
        return check;
    if ( embedding.speechMs < m_settings.minTurnSpeechMs )
    {
        check.reason = SPEAKERREASON_TOO_SHORT;
        return check;
    }
    if ( check.score < m_settings.rejectScore )
    {
        check.decision = SPEAKERDECISION_FAIL;
        check.reason = SPEAKERREASON_OTHER_VOICE;
        return check;
    }
    if ( embedding.speechMs < m_settings.minSpeechMs )
    {
        check.reason = SPEAKERREASON_TOO_SHORT;
        return check;
    }
    if ( check.score < m_settings.acceptScore )
    {
        check.reason = SPEAKERREASON_BELOW_ACCEPT;
        return check;
    }
    check.decision = SPEAKERDECISION_PASS;
    check.reason = SPEAKERREASON_NONE;
    return check;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
