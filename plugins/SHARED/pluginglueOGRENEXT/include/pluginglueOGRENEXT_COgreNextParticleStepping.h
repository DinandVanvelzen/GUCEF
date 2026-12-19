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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Told after every fixed step of a particle system, to see the particles of each step (births, deaths) */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CIOgreNextParticleStepObserver
{
    public:

    virtual ~CIOgreNextParticleStepObserver();

    virtual void OnParticleStep( Ogre::ParticleSystem& system, Float32 stepSeconds ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Runs OgreNext particle systems on an application's clock instead of the frame time of OgreNext: a time line that
 *  scrubs, an effect player that steps its effects. A system taken over has speed factor 0 and no non-visible update
 *  timeout, so the frame update of the scene manager leaves it alone and _update always runs.
 *
 *  Determinism: a system advances in exact steps of StepInSeconds on its own time grid; the remainder is kept in its
 *  SState, so live play at any frame rate and a replay to the same age integrate the same steps. ParticleFX draws its
 *  randomness from the global Math::UnitRandom of OgreNext: Advance() installs a provider driven by the seeded generator
 *  of the SState around the steps through Math::SetRandomValueProvider, so a system replayed from the same seed emits
 *  the same particles. The system must be attached to a scene node (ParticleSystem::_update does nothing otherwise).
 *
 *  The cooker writes the prewarm of a system as the user data "particlePrewarm" (float seconds) of its scene node;
 *  GetPrewarm() reads it. Use on the thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextParticleStepping
{
    public:

    /**
     *  The stepping state of one system. A value record that the owner of the system keeps and passes by reference, with
     *  public members as the state of the Ogre 1.x line has.
     */
    struct GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP SState
    {
        UInt64 rngState;                        /**< seeded generator state (PCG32) */
        UInt64 rngStream;
        Float32 remainder;                      /**< time not yet stepped, < StepInSeconds */
        Float32 age;                            /**< time stepped since the last Restart() */

        SState( void );
        explicit SState( UInt32 seed );
    };

    static const Float32 StepInSeconds;         /**< 1/60 */
    static const Float32 MaxLengthInSeconds;    /**< 60: the cap of GetLength() */
    static const char* const PrewarmUserDataKey;/**< "particlePrewarm" */

    /** Sets speed factor 0 and non-visible update timeout 0, so only Advance() moves the system */
    static void TakeOver( Ogre::ParticleSystem& system );

    /** Advances by 'seconds' in whole steps, keeping the rest in 'state' */
    static void Advance( Ogre::ParticleSystem& system, SState& state, Float32 seconds, CIOgreNextParticleStepObserver* observer = GUCEF_NULL );

    /** Clears the particles, turns the emitters on, reseeds 'state' with 'seed' and advances by 'prewarmSeconds' */
    static void Restart( Ogre::ParticleSystem& system, SState& state, UInt32 seed, Float32 prewarmSeconds, CIOgreNextParticleStepObserver* observer = GUCEF_NULL );

    /** The prewarm in the user data of a node; 0 without one */
    static Float32 GetPrewarm( const Ogre::SceneNode* node );

    /** The time one emission cycle of the system takes to play out: the longest emitter's duration, repeat delay and particle life, capped at MaxLengthInSeconds */
    static Float32 GetLength( const Ogre::ParticleSystem& system );

    /** Turns the emitters off, so the particles that are there live out their lives */
    static void StopEmitting( Ogre::ParticleSystem& system );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H ? */
