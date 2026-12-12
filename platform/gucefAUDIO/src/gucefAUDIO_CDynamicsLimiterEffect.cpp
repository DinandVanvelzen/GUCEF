/*
 *  gucefAUDIO: GUCEF module providing audio playback, mixing and decoding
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

#include "gucefAUDIO_CDynamicsLimiterEffect.h"

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float64 CDynamicsLimiterEffect::TimeConstant = 1.00239343;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Detector levels below this are not audio */
const Float64 EnvelopeFloor = 1.0e-8;

/** Detector values below this are set to 0 at the end of a block (denormals) */
const Float64 DenormalLimit = 1.0e-30;

/** The reduction in dB for a detector level in dB: threshold, knee width and the level */
inline Float64
GainDbFor( Float64 envDb, Float64 thresholdDb, Float64 halfKnee )
{
    Float64 slope = 1.0;
    if ( halfKnee > 0.0 && envDb > thresholdDb - halfKnee && envDb < thresholdDb + halfKnee )
    {
        const Float64 lower = thresholdDb - halfKnee;
        Float64 upper = thresholdDb + halfKnee;
        if ( upper > 0.0 )
            upper = 0.0;
        slope = upper > lower ? ( envDb - lower ) / ( upper - lower ) : 1.0;
    }
    const Float64 gainDb = slope * ( thresholdDb - envDb );
    return gainDb < 0.0 ? gainDb : 0.0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString&
CDynamicsLimiterEffect::GetStaticEffectTypeName( void )
{GUCEF_TRACE;

    static const CString typeName( "dynamicsLimiter" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CDynamicsLimiterEffect::GetStaticParameterCount( void )
{GUCEF_TRACE;

    return PARAMETER_COUNT;
}

/*-------------------------------------------------------------------------*/

const CAudioEffectParameterInfo*
CDynamicsLimiterEffect::GetStaticParameterInfos( void )
{GUCEF_TRACE;

    static const CAudioEffectParameterInfo infos[ PARAMETER_COUNT ] =
    {
        CAudioEffectParameterInfo( PARAMETER_INPUT_GAIN, "inputGain", AUDIOPARAMUNIT_DECIBEL, AUDIOPARAMSCALE_LINEAR, -144.0f, 144.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_THRESHOLD, "threshold", AUDIOPARAMUNIT_DECIBEL, AUDIOPARAMSCALE_LINEAR, -144.0f, 48.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_ATTACK, "attack", AUDIOPARAMUNIT_MILLISECONDS, AUDIOPARAMSCALE_LINEAR, 0.0f, 60000.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_RELEASE, "release", AUDIOPARAMUNIT_MILLISECONDS, AUDIOPARAMSCALE_LINEAR, 0.0f, 60000.0f, 100.0f ),
        CAudioEffectParameterInfo( PARAMETER_KNEE, "knee", AUDIOPARAMUNIT_DECIBEL, AUDIOPARAMSCALE_LINEAR, 0.0f, 96.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_OUTPUT_GAIN, "outputGain", AUDIOPARAMUNIT_DECIBEL, AUDIOPARAMSCALE_LINEAR, -144.0f, 144.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_LOOKAHEAD, "lookahead", AUDIOPARAMUNIT_MILLISECONDS, AUDIOPARAMSCALE_LINEAR, 0.0f, 1000.0f, 0.0f ),
        CAudioEffectParameterInfo( PARAMETER_PRE_GAIN, "preGain", AUDIOPARAMUNIT_LINEAR_GAIN, AUDIOPARAMSCALE_LINEAR, 0.0f, 1000000.0f, 1.0f )
    };
    return infos;
}

/*-------------------------------------------------------------------------*/

CDynamicsLimiterEffect::CDynamicsLimiterEffect( const CORE::CValueList& /*options*/ )
    : CAudioEffect( GetStaticParameterInfos(), PARAMETER_COUNT )
    , m_channels( 0 )
    , m_sampleRate( 48000.0 )
    , m_maxLookahead( 0 )
    , m_lookahead( 0 )
    , m_envelopes()
    , m_delay()
    , m_preGain( 1.0f )
    , m_preGainTarget( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDynamicsLimiterEffect::~CDynamicsLimiterEffect()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CDynamicsLimiterEffect::GetEffectTypeName( void ) const
{GUCEF_TRACE;

    return GetStaticEffectTypeName();
}

/*-------------------------------------------------------------------------*/

UInt32
CDynamicsLimiterEffect::LookaheadFramesFor( Float32 milliseconds ) const
{
    const Float64 frames = floor( (Float64) milliseconds * m_sampleRate / 1000.0 + 0.5 );
    if ( !( frames > 0.0 ) )
        return 0;
    return frames > (Float64) m_maxLookahead ? m_maxLookahead : (UInt32) frames;
}

/*-------------------------------------------------------------------------*/

Float64
CDynamicsLimiterEffect::CoefficientFor( Float32 milliseconds ) const
{
    const Float64 seconds = (Float64) milliseconds / 1000.0;
    return seconds > 0.0 ? exp( -TimeConstant / ( seconds * m_sampleRate ) ) : 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDynamicsLimiterEffect::GetLatencyInFrames( void ) const
{GUCEF_TRACE;

    return LookaheadFramesFor( GetParameter( PARAMETER_LOOKAHEAD ) );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetInputGainInDecibels( Float32 decibels )
{GUCEF_TRACE;

    SetParameter( PARAMETER_INPUT_GAIN, decibels );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetThresholdInDecibels( Float32 decibels )
{GUCEF_TRACE;

    SetParameter( PARAMETER_THRESHOLD, decibels );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetAttackInMs( Float32 milliseconds )
{GUCEF_TRACE;

    SetParameter( PARAMETER_ATTACK, milliseconds );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetReleaseInMs( Float32 milliseconds )
{GUCEF_TRACE;

    SetParameter( PARAMETER_RELEASE, milliseconds );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetKneeInDecibels( Float32 decibels )
{GUCEF_TRACE;

    SetParameter( PARAMETER_KNEE, decibels );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetOutputGainInDecibels( Float32 decibels )
{GUCEF_TRACE;

    SetParameter( PARAMETER_OUTPUT_GAIN, decibels );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetLookaheadInMs( Float32 milliseconds )
{GUCEF_TRACE;

    SetParameter( PARAMETER_LOOKAHEAD, milliseconds );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::SetPreGain( Float32 linear )
{GUCEF_TRACE;

    SetParameter( PARAMETER_PRE_GAIN, linear );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::Configure( const SAudioFxLimiter& settings )
{GUCEF_TRACE;

    SetInputGainInDecibels( settings.inputGainDb );
    SetThresholdInDecibels( settings.thresholdDb );
    SetAttackInMs( settings.attackTime * 1000.0f );
    SetReleaseInMs( settings.releaseTime * 1000.0f );
    SetKneeInDecibels( settings.kneeWidthDb );
    SetOutputGainInDecibels( settings.outputGainDb );
    SetLookaheadInMs( settings.lookAheadTime * 1000.0f );
}

/*-------------------------------------------------------------------------*/

bool
CDynamicsLimiterEffect::OnPrepare( const CAudioFormat& format, UInt32 /*maxBlockFrames*/ )
{GUCEF_TRACE;

    m_channels = format.GetChannelCount();
    m_sampleRate = (Float64) format.GetSampleRate();

    // the lookahead of the value set now is the longest one this effect offers
    const Float64 reserved = floor( (Float64) ReadParameter( PARAMETER_LOOKAHEAD ) * m_sampleRate / 1000.0 + 0.5 );
    m_maxLookahead = reserved > 0.0 ? (UInt32) reserved : 0;
    m_lookahead = m_maxLookahead;

    if ( !m_delay.Prepare( m_channels, m_maxLookahead > 0 ? m_maxLookahead : 1 ) )
        return false;
    m_envelopes.assign( (size_t) m_channels, 0.0 );
    m_preGainTarget = ReadParameter( PARAMETER_PRE_GAIN );
    m_preGain = m_preGainTarget;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::OnReset( void )
{
    HaveParametersChanged();
    for ( size_t c=0; c<m_envelopes.size(); ++c )
        m_envelopes[ c ] = 0.0;
    m_delay.Reset();
    m_preGainTarget = ReadParameter( PARAMETER_PRE_GAIN );
    m_preGain = m_preGainTarget;
    m_lookahead = LookaheadFramesFor( ReadParameter( PARAMETER_LOOKAHEAD ) );
}

/*-------------------------------------------------------------------------*/

void
CDynamicsLimiterEffect::OnProcess( Float32* inOut, UInt32 frames )
{
    HaveParametersChanged();
    if ( 0 == frames || 0 == m_channels )
        return;

    const Float64 inputLinear = pow( 10.0, (Float64) ReadParameter( PARAMETER_INPUT_GAIN ) / 20.0 );
    const Float64 outputLinear = pow( 10.0, (Float64) ReadParameter( PARAMETER_OUTPUT_GAIN ) / 20.0 );
    const Float64 thresholdDb = (Float64) ReadParameter( PARAMETER_THRESHOLD );
    const Float64 thresholdLinear = pow( 10.0, thresholdDb / 20.0 );
    const Float64 halfKnee = (Float64) ReadParameter( PARAMETER_KNEE ) / 2.0;
    const Float64 kneeStartLinear = pow( 10.0, ( thresholdDb - halfKnee ) / 20.0 );
    const Float64 attack = CoefficientFor( ReadParameter( PARAMETER_ATTACK ) );
    const Float64 release = CoefficientFor( ReadParameter( PARAMETER_RELEASE ) );
    m_lookahead = LookaheadFramesFor( ReadParameter( PARAMETER_LOOKAHEAD ) );
    const UInt32 lookahead = m_lookahead;
    m_preGainTarget = ReadParameter( PARAMETER_PRE_GAIN );

    const UInt32 channels = m_channels;
    const Float32 preFrom = m_preGain;
    const Float32 preStep = preFrom != m_preGainTarget ? ( m_preGainTarget - preFrom ) / (Float32) frames : 0.0f;
    Float32 pre = preFrom;

    for ( UInt32 f=0; f<frames; ++f )
    {
        pre = f + 1 == frames ? m_preGainTarget : pre + preStep;
        const Float64 scale = (Float64) pre * inputLinear;
        Float32* frame = inOut + (size_t) f * channels;

        for ( UInt32 c=0; c<channels; ++c )
        {
            const Float64 x = (Float64) frame[ c ] * scale;
            const Float64 magnitude = x < 0.0 ? -x : x;
            Float64& env = m_envelopes[ c ];
            const Float64 coefficient = magnitude > env ? attack : release;
            env = magnitude + coefficient * ( env - magnitude );

            Float64 gain = 1.0;
            if ( 0.0 == halfKnee )
            {
                if ( env > thresholdLinear )
                    gain = thresholdLinear / env;
            }
            else if ( env > kneeStartLinear )
            {
                const Float64 level = env > EnvelopeFloor ? env : EnvelopeFloor;
                gain = pow( 10.0, GainDbFor( 20.0 * log10( level ), thresholdDb, halfKnee ) / 20.0 );
            }

            Float64 delayed = x;
            if ( lookahead > 0 )
            {
                m_delay.Push( c, (Float32) x );
                delayed = (Float64) m_delay.Read( c, lookahead );
            }
            frame[ c ] = (Float32) ( delayed * gain * outputLinear );
        }
    }

    m_preGain = m_preGainTarget;
    for ( UInt32 c=0; c<channels; ++c )
        if ( m_envelopes[ c ] < DenormalLimit )
            m_envelopes[ c ] = 0.0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */
