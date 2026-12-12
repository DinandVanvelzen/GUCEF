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

#ifndef GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H
#define GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_AUDIO_ETYPES_H
#include "gucefAUDIO_ETypes.h"
#define GUCEF_AUDIO_ETYPES_H
#endif /* GUCEF_AUDIO_ETYPES_H ? */

#ifndef GUCEF_AUDIO_CAUDIOEFFECT_H
#include "gucefAUDIO_CAudioEffect.h"
#define GUCEF_AUDIO_CAUDIOEFFECT_H
#endif /* GUCEF_AUDIO_CAUDIOEFFECT_H ? */

#ifndef GUCEF_AUDIO_CDELAYLINE_H
#include "gucefAUDIO_CDelayLine.h"
#define GUCEF_AUDIO_CDELAYLINE_H
#endif /* GUCEF_AUDIO_CDELAYLINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SAudioFxLimiter;

/**
 *  Peak limiter with a one pole peak detector per channel, as the limiter node of a node graph audio engine has it.
 *  Registered as effect type "dynamicsLimiter".
 *
 *  Per sample and channel: x = in * preGain * inputGain; the detector follows |x| with the attack time when |x| rises
 *  above it and with the release time when it falls (coefficient exp( -TimeConstant / ( time * rate ) ), 0 follows at
 *  once); the gain is the threshold over the detector level where that is above the threshold (a soft knee blends the
 *  reduction in over the knee width); the output is the audio delayed by the lookahead times that gain times the output
 *  gain. Every channel is detected and limited on its own. The audio is delayed by GetLatencyInFrames().
 *
 *  The pre gain is a linear gain applied before the input gain, ramped over the block in which it changes: the player
 *  uses it for the gains of the nodes that sit between the limiter and the clip.
 *
 *  Process() does not allocate, lock or log. The lookahead is limited to the frames reserved in Prepare() for the
 *  value set at that time.
 */
class GUCEF_AUDIO_PUBLIC_CPP CDynamicsLimiterEffect : public CAudioEffect
{
    public:

    enum EParameter
    {
        PARAMETER_INPUT_GAIN = 0,   /**< dB, -144 .. 144 */
        PARAMETER_THRESHOLD     ,   /**< dBFS, -144 .. 48 */
        PARAMETER_ATTACK        ,   /**< ms, 0 .. 60000 */
        PARAMETER_RELEASE       ,   /**< ms, 0 .. 60000 */
        PARAMETER_KNEE          ,   /**< dB, 0 .. 96 */
        PARAMETER_OUTPUT_GAIN   ,   /**< dB, -144 .. 144 */
        PARAMETER_LOOKAHEAD     ,   /**< ms, 0 .. 1000; frames reserved in OnPrepare() for the value set then */
        PARAMETER_PRE_GAIN      ,   /**< linear, 0 .. 1e6, ramped over the block in which it changes */

        PARAMETER_COUNT
    };

    /** 1.00239343: a step is followed for 63.3 % after the attack or release time */
    static const Float64 TimeConstant;

    static const CString& GetStaticEffectTypeName( void );

    static UInt32 GetStaticParameterCount( void );

    static const CAudioEffectParameterInfo* GetStaticParameterInfos( void );

    explicit CDynamicsLimiterEffect( const CORE::CValueList& options = CORE::CValueList() );

    virtual ~CDynamicsLimiterEffect() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetEffectTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The lookahead in frames */
    virtual UInt32 GetLatencyInFrames( void ) const GUCEF_VIRTUAL_OVERRIDE;

    void SetInputGainInDecibels( Float32 decibels );
    void SetThresholdInDecibels( Float32 decibels );
    void SetAttackInMs( Float32 milliseconds );
    void SetReleaseInMs( Float32 milliseconds );
    void SetKneeInDecibels( Float32 decibels );
    void SetOutputGainInDecibels( Float32 decibels );
    void SetLookaheadInMs( Float32 milliseconds );
    void SetPreGain( Float32 linear );

    /** Sets all settings of a graph limiter node (times in seconds) */
    void Configure( const SAudioFxLimiter& settings );

    protected:

    virtual bool OnPrepare( const CAudioFormat& format, UInt32 maxBlockFrames ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnProcess( Float32* inOut, UInt32 frames ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDynamicsLimiterEffect( const CDynamicsLimiterEffect& src );                /**< not implemented */
    CDynamicsLimiterEffect& operator=( const CDynamicsLimiterEffect& src );     /**< not implemented */

    UInt32 LookaheadFramesFor( Float32 milliseconds ) const;
    Float64 CoefficientFor( Float32 milliseconds ) const;

    private:

    UInt32 m_channels;
    Float64 m_sampleRate;
    UInt32 m_maxLookahead;                      /**< frames reserved in OnPrepare() */
    UInt32 m_lookahead;                         /**< frames in use */
    GUCEF::vector< Float64 > m_envelopes;       /**< the detector level per channel */
    CDelayLine m_delay;
    Float32 m_preGain;                          /**< where the ramp of the pre gain is */
    Float32 m_preGainTarget;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H ? */
