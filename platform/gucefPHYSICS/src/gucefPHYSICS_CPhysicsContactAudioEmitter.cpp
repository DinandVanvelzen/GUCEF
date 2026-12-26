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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPHYSICS_CPhysicsContactAudioEmitter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
AudioClampF64( Float64 v, Float64 lo, Float64 hi )
{
    if ( v < lo )
        return lo;
    if ( v > hi )
        return hi;
    return v;
}

static Float64
AudioMaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static Float64
NormalizeAudioIntensity( Float64 value, Float64 threshold, Float64 saturation )
{
    if ( value < threshold )
    {
        return 0.0;
    }

    if ( saturation <= threshold )
    {
        return 1.0;
    }

    return AudioClampF64( ( value - threshold ) / ( saturation - threshold ), 0.0, 1.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsContactAudioEmitter::CPhysicsContactAudioEmitter( void )
    : m_config()
    , m_pairs()
{
}

CPhysicsContactAudioEmitter::~CPhysicsContactAudioEmitter()
{
}

void
CPhysicsContactAudioEmitter::Reset( void )
{
    m_pairs.clear();
}

void
CPhysicsContactAudioEmitter::SetConfig( const SContactAudioEmitterConfig& config )
{
    m_config = config;
}

const SContactAudioEmitterConfig&
CPhysicsContactAudioEmitter::GetConfig( void ) const
{
    return m_config;
}

void
CPhysicsContactAudioEmitter::ProcessFrame( Float64 simTime,
                                           const GUCEF::vector< SContactAudioSnapshot >& snapshots,
                                           GUCEF::vector< SContactAudioEvent >& outEvents )
{
    outEvents.clear();

    for ( size_t i = 0; i < m_pairs.size(); ++i )
    {
        m_pairs[ i ].seenThisFrame = false;
    }

    for ( size_t i = 0; i < snapshots.size(); ++i )
    {
        const SContactAudioSnapshot& snap = snapshots[ i ];

        UInt32 idA = snap.bodyIdA;
        UInt32 idB = snap.bodyIdB;
        UInt32 matA = snap.materialIdA;
        UInt32 matB = snap.materialIdB;
        if ( idA > idB )
        {
            const UInt32 tmpId = idA;
            idA = idB;
            idB = tmpId;

            const UInt32 tmpMat = matA;
            matA = matB;
            matB = tmpMat;
        }

        Int32 pairIdx = FindPairIndex( idA, idB );
        if ( pairIdx < 0 )
        {
            SPairAudioState newState;
            newState.bodyIdA = idA;
            newState.bodyIdB = idB;
            newState.materialIdA = matA;
            newState.materialIdB = matB;
            newState.lastContactTime = simTime;
            newState.lastSlideTime = simTime;
            pairIdx = static_cast< Int32 >( m_pairs.size() );
            m_pairs.push_back( newState );
        }

        SPairAudioState& state = m_pairs[ static_cast< size_t >( pairIdx ) ];
        state.seenThisFrame = true;
        state.materialIdA = matA;
        state.materialIdB = matB;
        state.lastContactTime = simTime;
        state.lastContactArea = snap.contactArea;
        state.lastPosX = snap.posX;
        state.lastPosY = snap.posY;
        state.lastPosZ = snap.posZ;

        if ( snap.normalImpulse >= m_config.impactImpulseThreshold )
        {
            const bool cooldownReady = !state.hasImpacted ||
                                       ( ( simTime - state.lastImpactTime ) >= m_config.impactCooldownSeconds );
            if ( cooldownReady )
            {
                SContactAudioEvent evt;
                evt.type = CONTACT_AUDIO_IMPACT;
                evt.bodyIdA = idA;
                evt.bodyIdB = idB;
                evt.materialIdA = matA;
                evt.materialIdB = matB;
                evt.normalImpulse = snap.normalImpulse;
                evt.tangentialSpeed = snap.tangentialSpeed;
                evt.angularSpeed = snap.angularSpeed;
                evt.contactArea = snap.contactArea;
                evt.intensity01 = NormalizeAudioIntensity( snap.normalImpulse,
                                                           m_config.impactImpulseThreshold,
                                                           m_config.impactImpulseSaturation );
                evt.simTime = simTime;
                evt.posX = snap.posX;
                evt.posY = snap.posY;
                evt.posZ = snap.posZ;
                outEvents.push_back( evt );

                state.hasImpacted = true;
                state.lastImpactTime = simTime;
            }
        }

        if ( snap.tangentialSpeed >= m_config.slideSpeedThreshold )
        {
            const Float64 slideIntensity = NormalizeAudioIntensity( snap.tangentialSpeed,
                                                                    m_config.slideSpeedThreshold,
                                                                    m_config.slideSpeedSaturation );
            SContactAudioEvent evt;
            evt.type = state.sliding ? CONTACT_AUDIO_SLIDE_UPDATE : CONTACT_AUDIO_SLIDE_START;
            evt.bodyIdA = idA;
            evt.bodyIdB = idB;
            evt.materialIdA = matA;
            evt.materialIdB = matB;
            evt.normalImpulse = snap.normalImpulse;
            evt.tangentialSpeed = snap.tangentialSpeed;
            evt.angularSpeed = snap.angularSpeed;
            evt.contactArea = snap.contactArea;
            evt.intensity01 = slideIntensity;
            evt.simTime = simTime;
            evt.posX = snap.posX;
            evt.posY = snap.posY;
            evt.posZ = snap.posZ;
            outEvents.push_back( evt );

            state.sliding = true;
            state.lastSlideTime = simTime;
        }
        else if ( state.sliding && ( simTime - state.lastSlideTime ) >= m_config.slideEndGraceSeconds )
        {
            SContactAudioEvent evt;
            evt.type = CONTACT_AUDIO_SLIDE_END;
            evt.bodyIdA = idA;
            evt.bodyIdB = idB;
            evt.materialIdA = matA;
            evt.materialIdB = matB;
            evt.normalImpulse = snap.normalImpulse;
            evt.tangentialSpeed = snap.tangentialSpeed;
            evt.angularSpeed = snap.angularSpeed;
            evt.contactArea = snap.contactArea;
            evt.intensity01 = 0.0;
            evt.simTime = simTime;
            evt.posX = snap.posX;
            evt.posY = snap.posY;
            evt.posZ = snap.posZ;
            outEvents.push_back( evt );

            state.sliding = false;
        }

        if ( snap.angularSpeed >= m_config.rollAngularSpeedThreshold )
        {
            SContactAudioEvent evt;
            evt.type = CONTACT_AUDIO_ROLL_UPDATE;
            evt.bodyIdA = idA;
            evt.bodyIdB = idB;
            evt.materialIdA = matA;
            evt.materialIdB = matB;
            evt.normalImpulse = snap.normalImpulse;
            evt.tangentialSpeed = snap.tangentialSpeed;
            evt.angularSpeed = snap.angularSpeed;
            evt.contactArea = snap.contactArea;
            evt.intensity01 = NormalizeAudioIntensity( snap.angularSpeed,
                                                       m_config.rollAngularSpeedThreshold,
                                                       m_config.rollAngularSpeedSaturation );
            evt.simTime = simTime;
            evt.posX = snap.posX;
            evt.posY = snap.posY;
            evt.posZ = snap.posZ;
            outEvents.push_back( evt );
        }
    }

    const Float64 pruneDuration = AudioMaxF64( m_config.slideEndGraceSeconds, m_config.impactCooldownSeconds );

    size_t writeIdx = 0;
    for ( size_t readIdx = 0; readIdx < m_pairs.size(); ++readIdx )
    {
        SPairAudioState& state = m_pairs[ readIdx ];
        bool keepPair = true;

        if ( !state.seenThisFrame )
        {
            if ( state.sliding && ( simTime - state.lastSlideTime ) >= m_config.slideEndGraceSeconds )
            {
                SContactAudioEvent evt;
                evt.type = CONTACT_AUDIO_SLIDE_END;
                evt.bodyIdA = state.bodyIdA;
                evt.bodyIdB = state.bodyIdB;
                evt.materialIdA = state.materialIdA;
                evt.materialIdB = state.materialIdB;
                evt.contactArea = state.lastContactArea;
                evt.intensity01 = 0.0;
                evt.simTime = simTime;
                evt.posX = state.lastPosX;
                evt.posY = state.lastPosY;
                evt.posZ = state.lastPosZ;
                outEvents.push_back( evt );

                state.sliding = false;
            }

            if ( !state.sliding && ( simTime - state.lastContactTime ) >= pruneDuration )
            {
                keepPair = false;
            }
        }

        if ( keepPair )
        {
            if ( writeIdx != readIdx )
            {
                m_pairs[ writeIdx ] = state;
            }
            ++writeIdx;
        }
    }

    if ( writeIdx < m_pairs.size() )
    {
        m_pairs.resize( writeIdx );
    }
}

UInt32
CPhysicsContactAudioEmitter::GetTrackedPairCount( void ) const
{
    return static_cast< UInt32 >( m_pairs.size() );
}

Int32
CPhysicsContactAudioEmitter::FindPairIndex( UInt32 bodyIdA, UInt32 bodyIdB ) const
{
    for ( size_t i = 0; i < m_pairs.size(); ++i )
    {
        if ( m_pairs[ i ].bodyIdA == bodyIdA && m_pairs[ i ].bodyIdB == bodyIdB )
        {
            return static_cast< Int32 >( i );
        }
    }
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
