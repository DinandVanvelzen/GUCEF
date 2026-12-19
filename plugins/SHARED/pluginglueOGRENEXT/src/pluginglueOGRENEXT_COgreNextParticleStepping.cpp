/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreMath.h"
#include "OgreSceneNode.h"
#include "OgreParticleSystem.h"
#include "OgreParticleEmitter.h"
#include "OgreUserObjectBindings.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#include "pluginglueOGRENEXT_COgreNextParticleStepping.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

CIOgreNextParticleStepObserver::~CIOgreNextParticleStepObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Float32 COgreNextParticleStepping::StepInSeconds = 1.0f / 60.0f;
const Float32 COgreNextParticleStepping::MaxLengthInSeconds = 60.0f;
const char* const COgreNextParticleStepping::PrewarmUserDataKey = "particlePrewarm";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The longest time one Advance() steps: a seek further than this steps this much */
const Float32 MaxAdvanceInSeconds = 600.0f;

/** A step is taken when the time is within this fraction of a step of it, so that the rounding of a sum of uneven frame times does not move a step */
const Float64 StepTolerance = 1.0e-3;

/** The stream of the generator of every system: systems differ by their seed */
const UInt64 RngStream = 54;

/** Ogre's random values from a seeded generator */
class CPcgRandomProvider : public Ogre::Math::RandomValueProvider
{
    public:

    CPcgRandomProvider( void ) : m_rng() {}

    void SetState( const UInt64* words ) { m_rng.SetState( words ); }
    void GetState( UInt64* words ) const { m_rng.GetState( words ); }

    /** [0, 1) with 24 random bits */
    virtual Ogre::Real getRandomUnit( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        return (Ogre::Real) ( m_rng.NextUInt32() >> 8 ) * ( 1.0f / 16777216.0f );
    }

    private:

    MATH::CPcg32 m_rng;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextParticleStepping::SState::SState( void )
    : rngState( 0 )
    , rngStream( 0 )
    , remainder( 0.0f )
    , age( 0.0f )
{GUCEF_TRACE;

    UInt64 words[ MATH::CPcg32::STATE_WORD_COUNT ];
    MATH::CPcg32( 0, RngStream ).GetState( words );
    rngState = words[ 0 ];
    rngStream = words[ 1 ];
}

/*-------------------------------------------------------------------------*/

COgreNextParticleStepping::SState::SState( UInt32 seed )
    : rngState( 0 )
    , rngStream( 0 )
    , remainder( 0.0f )
    , age( 0.0f )
{GUCEF_TRACE;

    UInt64 words[ MATH::CPcg32::STATE_WORD_COUNT ];
    MATH::CPcg32( seed, RngStream ).GetState( words );
    rngState = words[ 0 ];
    rngStream = words[ 1 ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextParticleStepping::TakeOver( Ogre::ParticleSystem& system )
{GUCEF_TRACE;

    system.setSpeedFactor( 0.0f );
    system.setNonVisibleUpdateTimeout( 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextParticleStepping::Advance( Ogre::ParticleSystem& system, SState& state, Float32 seconds, CIOgreNextParticleStepObserver* observer )
{GUCEF_TRACE;

    // _update does nothing for a system without a node: no time passes for it then
    if ( !( seconds > 0.0f ) || GUCEF_NULL == system.getParentSceneNode() )
        return;
    if ( seconds > MaxAdvanceInSeconds )
        seconds = MaxAdvanceInSeconds;

    const Float64 step = (Float64) StepInSeconds;
    const Float64 total = (Float64) state.remainder + (Float64) seconds;
    const UInt32 steps = (UInt32) floor( total / step + StepTolerance );
    Float64 rest = total - (Float64) steps * step;
    if ( rest < 0.0 )
        rest = 0.0;

    if ( steps > 0 )
    {
        CPcgRandomProvider provider;
        UInt64 words[ MATH::CPcg32::STATE_WORD_COUNT ];
        words[ 0 ] = state.rngState;
        words[ 1 ] = state.rngStream;
        provider.SetState( words );

        // the speed factor is what keeps Ogre's own frame update from moving the system: it is lifted for the steps only
        Ogre::Math::SetRandomValueProvider( &provider );
        system.setSpeedFactor( 1.0f );
        for ( UInt32 s=0; s<steps; ++s )
        {
            system._update( StepInSeconds );
            if ( GUCEF_NULL != observer )
                observer->OnParticleStep( system, StepInSeconds );
        }
        system.setSpeedFactor( 0.0f );
        // Ogre offers no way to read the provider that was installed: the default one (no provider) is what comes back
        Ogre::Math::SetRandomValueProvider( GUCEF_NULL );

        provider.GetState( words );
        state.rngState = words[ 0 ];
        state.rngStream = words[ 1 ];
        state.age += (Float32) ( (Float64) steps * step );
    }
    state.remainder = (Float32) rest;
}

/*-------------------------------------------------------------------------*/

void
COgreNextParticleStepping::Restart( Ogre::ParticleSystem& system, SState& state, UInt32 seed, Float32 prewarmSeconds, CIOgreNextParticleStepObserver* observer )
{GUCEF_TRACE;

    system.clear();
    for ( unsigned short e=0; e<system.getNumEmitters(); ++e )
        system.getEmitter( e )->setEnabled( true );
    state = SState( seed );
    if ( prewarmSeconds > 0.0f )
        Advance( system, state, prewarmSeconds, observer );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextParticleStepping::GetPrewarm( const Ogre::SceneNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return 0.0f;
    const Ogre::Any value = node->getUserObjectBindings().getUserAny( PrewarmUserDataKey );
    if ( !value.has_value() )
        return 0.0f;
    try
    {
        return (Float32) Ogre::any_cast< Ogre::Real >( value );
    }
    catch ( ... )
    {
        return 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextParticleStepping::GetLength( const Ogre::ParticleSystem& system )
{GUCEF_TRACE;

    Float32 longest = 1.0f;
    for ( unsigned short e=0; e<system.getNumEmitters(); ++e )
    {
        const Ogre::ParticleEmitter* emitter = system.getEmitter( e );
        Float32 length = (Float32) emitter->getMaxTimeToLive();
        if ( emitter->getMaxDuration() > 0.0f )
            length += (Float32) emitter->getMaxDuration();
        if ( emitter->getMaxRepeatDelay() > 0.0f )
            length += (Float32) emitter->getMaxRepeatDelay();
        longest = length > longest ? length : longest;
    }
    return longest > MaxLengthInSeconds ? MaxLengthInSeconds : longest;
}

/*-------------------------------------------------------------------------*/

void
COgreNextParticleStepping::StopEmitting( Ogre::ParticleSystem& system )
{GUCEF_TRACE;

    for ( unsigned short e=0; e<system.getNumEmitters(); ++e )
        system.getEmitter( e )->setEnabled( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
