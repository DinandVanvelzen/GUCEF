/*
 *  scenebridgeAUDIO: GUCEF scene bridge plugin for gucefAUDIO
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

#ifndef GUCEF_SCENEBRIDGEAUDIO_CSCENEAUDIOBRIDGE_H
#define GUCEF_SCENEBRIDGEAUDIO_CSCENEAUDIOBRIDGE_H

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOLISTENER_H
#include "gucefAUDIO_CAudioListener.h"
#define GUCEF_AUDIO_CAUDIOLISTENER_H
#endif /* GUCEF_AUDIO_CAUDIOLISTENER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOEMITTER_H
#include "gucefAUDIO_CAudioEmitter.h"
#define GUCEF_AUDIO_CAUDIOEMITTER_H
#endif /* GUCEF_AUDIO_CAUDIOEMITTER_H ? */

#ifndef GUCEF_GEOMETRY_CTAUDIOOCCLUSIONESTIMATOR_H
#include "gucefGEOMETRY_CTAudioOcclusionEstimator.h"
#define GUCEF_GEOMETRY_CTAUDIOOCCLUSIONESTIMATOR_H
#endif /* GUCEF_GEOMETRY_CTAUDIOOCCLUSIONESTIMATOR_H ? */

#ifndef GUCEF_SCENEBRIDGEAUDIO_MACROS_H
#include "scenebridgeAUDIO_macros.h"
#define GUCEF_SCENEBRIDGEAUDIO_MACROS_H
#endif /* GUCEF_SCENEBRIDGEAUDIO_MACROS_H ? */

namespace GUCEF {
namespace SCENEBRIDGE {

// GUCEF_STRUCT_JUSTIFIED: lightweight contact-audio trigger payload forwarded to audio bridge
struct SSceneContactAudioTrigger
{
    Float32 posX;
    Float32 posY;
    Float32 posZ;
    Float32 intensity01;
    UInt32 eventType;

    SSceneContactAudioTrigger( void )
        : posX( 0.0f ), posY( 0.0f ), posZ( 0.0f ), intensity01( 0.0f ), eventType( 0U ) {}
};

/**
 *  Implements SCENE::ISceneAudioBridge synchronizing listener pose (position, velocity, orientation),
 *  emitter placement (position, velocity, cone direction), AUDIO::CAudioSpatialMath Doppler ratios,
 *  budgeted/distance-culled/self-excluding geometry occlusion & obstruction, and contact triggers.
 */
class SCENEBRIDGEAUDIO_PUBLIC_CPP CSceneAudioBridge : public SCENE::ISceneAudioBridge
{
    public:

    explicit CSceneAudioBridge( SCENE::CSceneWorld& world );
    virtual ~CSceneAudioBridge() GUCEF_VIRTUAL_OVERRIDE;

    AUDIO::CAudioListener& GetListener( void ) { return m_listener; }
    const AUDIO::CAudioListener& GetListener( void ) const { return m_listener; }

    void SetActiveListenerEntity( SCENE::SEntityId entity ) { m_listenerEntity = entity; }
    UInt64 RegisterEmitter( SCENE::SEntityId entity );

    AUDIO::CAudioEmitter* GetEmitter( SCENE::SEntityId entity );
    const AUDIO::CAudioEmitter* GetEmitter( SCENE::SEntityId entity ) const;

    /** Attaches an optional geometry ray caster for automatic occlusion/obstruction estimation */
    void SetOcclusionRayCaster( const GEOMETRY::CTRayCaster< Float32 >* rayCaster );
    GEOMETRY::CAudioOcclusionEstimator& GetOcclusionEstimator( void ) { return m_occlusionEstimator; }
    const GEOMETRY::CAudioOcclusionEstimator& GetOcclusionEstimator( void ) const { return m_occlusionEstimator; }

    /** Exponential smoothing rate (1/sec); 0 applies estimates instantaneously */
    void SetOcclusionSmoothingRate( Float32 ratePerSecond ) { m_occlusionSmoothingRate = ratePerSecond >= 0.0f ? ratePerSecond : 0.0f; }
    Float32 GetOcclusionSmoothingRate( void ) const { return m_occlusionSmoothingRate; }

    /** Staggered occlusion check interval in seconds (0 = evaluate every SyncAudio call) */
    void SetOcclusionCheckInterval( Float32 intervalSeconds );
    Float32 GetOcclusionCheckInterval( void ) const { return m_occlusionCheckInterval; }

    /** Distance cull threshold for occlusion raycasts (0 = unlimited) */
    void SetOcclusionMaxDistance( Float32 maxDistance ) { m_occlusionMaxDistance = maxDistance >= 0.0f ? maxDistance : 0.0f; }
    Float32 GetOcclusionMaxDistance( void ) const { return m_occlusionMaxDistance; }

    bool SetEmitterOcclusionEnabled( SCENE::SEntityId entity, bool enabled );
    bool SetEmitterOcclusionResponse( SCENE::SEntityId entity, Float32 gainInDecibels, Float32 cutoffInHz );
    bool SetEmitterIgnoredGeoObject( SCENE::SEntityId entity, const GEOMETRY::CTGeoObjectBase< Float32 >* ignoredObj );
    bool SetEmitterIgnoredGeoUserId( SCENE::SEntityId entity, UInt64 ignoredUserId );

    UInt32 GetOcclusionEvalCount( void ) const { return m_occlusionEvalCount; }

    bool GetLastEmitterOcclusionEstimate( SCENE::SEntityId entity, GEOMETRY::TFloat32AudioOcclusionEstimate& outEstimate ) const;

    void EnqueueContactAudioTrigger( const SSceneContactAudioTrigger& trigger );
    UInt32 GetProcessedContactTriggerCount( void ) const { return m_processedContactTriggers; }

    Float32 GetLastEmitterDopplerRatio( SCENE::SEntityId entity ) const;
    bool GetEmitterState( SCENE::SEntityId entity, AUDIO::SEmitterState& outState ) const;

    virtual void SyncAudio( Float64 dt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEntityDestroyed( SCENE::SEntityId entity ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetEmitterCount( void ) const { return static_cast< UInt32 >( m_emitters.size() ); }

    private:

    // GUCEF_STRUCT_JUSTIFIED: per-entity audio emitter binding
    struct SEmitterEntry
    {
        UInt64 handle;
        SCENE::SEntityId entity;
        AUDIO::CAudioEmitter* emitter;
        Float32 lastDopplerRatio;
        Float32 lastOcclusion;
        Float32 lastObstruction;
        Float32 occlusionTimer;
        bool occlusionEnabled;
        bool hasOcclusionSample;
        const GEOMETRY::CTGeoObjectBase< Float32 >* ignoredGeoObject;
        UInt64 ignoredGeoUserId;
        GEOMETRY::TFloat32AudioOcclusionEstimate lastEstimate;
    };

    SCENE::CSceneWorld& m_world;
    AUDIO::CAudioListener m_listener;
    SCENE::SEntityId m_listenerEntity;
    GEOMETRY::CAudioOcclusionEstimator m_occlusionEstimator;
    Float32 m_occlusionSmoothingRate;
    Float32 m_occlusionCheckInterval;
    Float32 m_occlusionMaxDistance;
    UInt32 m_occlusionSampleFrame;
    UInt32 m_occlusionEvalCount;
    GUCEF::vector< SEmitterEntry > m_emitters;
    GUCEF::vector< SSceneContactAudioTrigger > m_pendingTriggers;
    UInt64 m_nextHandle;
    UInt32 m_processedContactTriggers;
};

SCENEBRIDGEAUDIO_PUBLIC_CPP bool SceneBridgeAudioModuleProbe( void );

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

#endif /* GUCEF_SCENEBRIDGEAUDIO_CSCENEAUDIOBRIDGE_H ? */
