/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H
#define GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EContactAudioEventType
{
    CONTACT_AUDIO_IMPACT       = 0 ,
    CONTACT_AUDIO_SLIDE_START  = 1 ,
    CONTACT_AUDIO_SLIDE_UPDATE = 2 ,
    CONTACT_AUDIO_SLIDE_END    = 3 ,
    CONTACT_AUDIO_ROLL_UPDATE  = 4
};

// GUCEF_STRUCT_JUSTIFIED: POD per-frame contact state input fed into the audio emitter
struct SContactAudioSnapshot
{
    UInt32 bodyIdA;
    UInt32 bodyIdB;
    UInt32 materialIdA;
    UInt32 materialIdB;
    Float64 normalImpulse;
    Float64 tangentialSpeed;
    Float64 angularSpeed;
    Float64 contactArea;
    Float64 posX;
    Float64 posY;
    Float64 posZ;

    SContactAudioSnapshot( void )
        : bodyIdA( 0U )
        , bodyIdB( 0U )
        , materialIdA( 0U )
        , materialIdB( 0U )
        , normalImpulse( 0.0 )
        , tangentialSpeed( 0.0 )
        , angularSpeed( 0.0 )
        , contactArea( 0.0 )
        , posX( 0.0 )
        , posY( 0.0 )
        , posZ( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD synthesized contact audio event emitted for a physics frame
struct SContactAudioEvent
{
    EContactAudioEventType type;
    UInt32 bodyIdA;
    UInt32 bodyIdB;
    UInt32 materialIdA;
    UInt32 materialIdB;
    Float64 normalImpulse;
    Float64 tangentialSpeed;
    Float64 angularSpeed;
    Float64 contactArea;
    Float64 intensity01;
    Float64 simTime;
    Float64 posX;
    Float64 posY;
    Float64 posZ;

    SContactAudioEvent( void )
        : type( CONTACT_AUDIO_IMPACT )
        , bodyIdA( 0U )
        , bodyIdB( 0U )
        , materialIdA( 0U )
        , materialIdB( 0U )
        , normalImpulse( 0.0 )
        , tangentialSpeed( 0.0 )
        , angularSpeed( 0.0 )
        , contactArea( 0.0 )
        , intensity01( 0.0 )
        , simTime( 0.0 )
        , posX( 0.0 )
        , posY( 0.0 )
        , posZ( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD threshold and hysteresis configuration for contact audio event synthesis
struct SContactAudioEmitterConfig
{
    Float64 impactImpulseThreshold;
    Float64 impactImpulseSaturation;
    Float64 impactCooldownSeconds;
    Float64 slideSpeedThreshold;
    Float64 slideSpeedSaturation;
    Float64 rollAngularSpeedThreshold;
    Float64 rollAngularSpeedSaturation;
    Float64 slideEndGraceSeconds;

    SContactAudioEmitterConfig( void )
        : impactImpulseThreshold( 0.5 )
        , impactImpulseSaturation( 25.0 )
        , impactCooldownSeconds( 0.05 )
        , slideSpeedThreshold( 0.1 )
        , slideSpeedSaturation( 5.0 )
        , rollAngularSpeedThreshold( 0.5 )
        , rollAngularSpeedSaturation( 20.0 )
        , slideEndGraceSeconds( 0.1 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts per-frame contact manifolds into normalized impact, slide, and
 *  roll audio events with canonical body-pair ordering, cooldown gating,
 *  and persistent slide grace tracking.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsContactAudioEmitter
{
    public:

    CPhysicsContactAudioEmitter( void );
    ~CPhysicsContactAudioEmitter();

    void Reset( void );
    void SetConfig( const SContactAudioEmitterConfig& config );
    const SContactAudioEmitterConfig& GetConfig( void ) const;

    void ProcessFrame( Float64 simTime,
                       const GUCEF::vector< SContactAudioSnapshot >& snapshots,
                       GUCEF::vector< SContactAudioEvent >& outEvents );

    UInt32 GetTrackedPairCount( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: internal persistent state record per canonical body pair
    struct SPairAudioState
    {
        UInt32 bodyIdA;
        UInt32 bodyIdB;
        UInt32 materialIdA;
        UInt32 materialIdB;
        bool seenThisFrame;
        bool hasImpacted;
        bool sliding;
        Float64 lastImpactTime;
        Float64 lastContactTime;
        Float64 lastSlideTime;
        Float64 lastContactArea;
        Float64 lastPosX;
        Float64 lastPosY;
        Float64 lastPosZ;

        SPairAudioState( void )
            : bodyIdA( 0U )
            , bodyIdB( 0U )
            , materialIdA( 0U )
            , materialIdB( 0U )
            , seenThisFrame( false )
            , hasImpacted( false )
            , sliding( false )
            , lastImpactTime( 0.0 )
            , lastContactTime( 0.0 )
            , lastSlideTime( 0.0 )
            , lastContactArea( 0.0 )
            , lastPosX( 0.0 )
            , lastPosY( 0.0 )
            , lastPosZ( 0.0 )
        {
        }
    };

    Int32 FindPairIndex( UInt32 bodyIdA, UInt32 bodyIdB ) const;

    SContactAudioEmitterConfig m_config;
    GUCEF::vector< SPairAudioState > m_pairs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSCONTACTAUDIOEMITTER_H ? */
