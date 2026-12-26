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

#include <math.h>
#include <stdlib.h>
#include <new>

#include "gucefCORE_GenericPluginAPI.h"
#include "scenebridgeAUDIO_CSceneAudioBridge.h"

namespace GUCEF {
namespace SCENEBRIDGE {

namespace AudioBridgeInternal {

class CExcludeGeoFilter : public GEOMETRY::CTGeoRayFilter< Float32 >
{
    public:

    CExcludeGeoFilter( const GEOMETRY::CTGeoRayFilter< Float32 >* previous,
                       const GEOMETRY::CTGeoObjectBase< Float32 >* ignoredObj,
                       UInt64 ignoredUserId )
        : m_previous( previous )
        , m_ignoredObj( ignoredObj )
        , m_ignoredUserId( ignoredUserId )
    {
    }

    virtual ~CExcludeGeoFilter() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Accept( const GEOMETRY::CTGeoObjectBase< Float32 >& object ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != m_ignoredObj && &object == m_ignoredObj )
            return false;
        if ( m_ignoredUserId != 0ULL && object.GetUserId() == m_ignoredUserId )
            return false;
        if ( GUCEF_NULL != m_previous )
            return m_previous->Accept( object );
        return true;
    }

    private:

    const GEOMETRY::CTGeoRayFilter< Float32 >* m_previous;
    const GEOMETRY::CTGeoObjectBase< Float32 >* m_ignoredObj;
    UInt64 m_ignoredUserId;
};

} /* namespace AudioBridgeInternal */

CSceneAudioBridge::CSceneAudioBridge( SCENE::CSceneWorld& world )
    : m_world( world )
    , m_listener()
    , m_listenerEntity( SCENE::SEntityId::Invalid() )
    , m_occlusionEstimator( GUCEF_NULL )
    , m_occlusionSmoothingRate( 0.0f )
    , m_occlusionCheckInterval( 0.0f )
    , m_occlusionMaxDistance( 0.0f )
    , m_occlusionSampleFrame( 0U )
    , m_occlusionEvalCount( 0U )
    , m_emitters()
    , m_pendingTriggers()
    , m_nextHandle( 1ULL )
    , m_processedContactTriggers( 0U )
{
}

CSceneAudioBridge::~CSceneAudioBridge()
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( GUCEF_NULL != m_emitters[ i ].emitter )
        {
            m_emitters[ i ].emitter->~CAudioEmitter();
            free( m_emitters[ i ].emitter );
        }
    }
    m_emitters.clear();
}

UInt64
CSceneAudioBridge::RegisterEmitter( SCENE::SEntityId entity )
{
    if ( !m_world.IsAlive( entity ) )
        return 0ULL;

    void* mem = malloc( sizeof( AUDIO::CAudioEmitter ) );
    if ( GUCEF_NULL == mem )
        return 0ULL;

    SEmitterEntry entry;
    entry.handle = m_nextHandle++;
    entry.entity = entity;
    entry.emitter = new ( mem ) AUDIO::CAudioEmitter();
    entry.lastDopplerRatio = 1.0f;
    entry.lastOcclusion = 0.0f;
    entry.lastObstruction = 0.0f;
    entry.occlusionTimer = 0.0f;
    entry.occlusionEnabled = true;
    entry.hasOcclusionSample = false;
    entry.ignoredGeoObject = GUCEF_NULL;
    entry.ignoredGeoUserId = 0ULL;
    m_emitters.push_back( entry );

    SCENE::SAudioEmitterRefComponent* ref = m_world.AddOrGetComponent< SCENE::SAudioEmitterRefComponent >( entity, "AudioEmitterRef" );
    if ( GUCEF_NULL != ref )
        ref->emitterHandle = entry.handle;

    return entry.handle;
}

AUDIO::CAudioEmitter*
CSceneAudioBridge::GetEmitter( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
            return m_emitters[ i ].emitter;
    }
    return GUCEF_NULL;
}

const AUDIO::CAudioEmitter*
CSceneAudioBridge::GetEmitter( SCENE::SEntityId entity ) const
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
            return m_emitters[ i ].emitter;
    }
    return GUCEF_NULL;
}

void
CSceneAudioBridge::SetOcclusionRayCaster( const GEOMETRY::CTRayCaster< Float32 >* rayCaster )
{
    m_occlusionEstimator.SetRayCaster( rayCaster );
}

void
CSceneAudioBridge::SetOcclusionCheckInterval( Float32 intervalSeconds )
{
    m_occlusionCheckInterval = intervalSeconds >= 0.0f ? intervalSeconds : 0.0f;
    if ( m_occlusionCheckInterval > 0.0f && !m_emitters.empty() )
    {
        const Float32 step = m_occlusionCheckInterval / static_cast< Float32 >( m_emitters.size() );
        for ( size_t i = 0U; i < m_emitters.size(); ++i )
            m_emitters[ i ].occlusionTimer = step * static_cast< Float32 >( i );
    }
}

bool
CSceneAudioBridge::SetEmitterOcclusionEnabled( SCENE::SEntityId entity, bool enabled )
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
        {
            m_emitters[ i ].occlusionEnabled = enabled;
            if ( !enabled && GUCEF_NULL != m_emitters[ i ].emitter )
            {
                m_emitters[ i ].lastOcclusion = 0.0f;
                m_emitters[ i ].lastObstruction = 0.0f;
                m_emitters[ i ].emitter->SetOcclusionAndObstruction( 0.0f, 0.0f );
            }
            return true;
        }
    }
    return false;
}

bool
CSceneAudioBridge::SetEmitterOcclusionResponse( SCENE::SEntityId entity, Float32 gainInDecibels, Float32 cutoffInHz )
{
    AUDIO::CAudioEmitter* emitter = GetEmitter( entity );
    if ( GUCEF_NULL == emitter )
        return false;
    return emitter->SetOcclusionResponse( gainInDecibels, cutoffInHz );
}

bool
CSceneAudioBridge::SetEmitterIgnoredGeoObject( SCENE::SEntityId entity, const GEOMETRY::CTGeoObjectBase< Float32 >* ignoredObj )
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
        {
            m_emitters[ i ].ignoredGeoObject = ignoredObj;
            return true;
        }
    }
    return false;
}

bool
CSceneAudioBridge::SetEmitterIgnoredGeoUserId( SCENE::SEntityId entity, UInt64 ignoredUserId )
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
        {
            m_emitters[ i ].ignoredGeoUserId = ignoredUserId;
            return true;
        }
    }
    return false;
}

bool
CSceneAudioBridge::GetLastEmitterOcclusionEstimate( SCENE::SEntityId entity,
                                                    GEOMETRY::TFloat32AudioOcclusionEstimate& outEstimate ) const
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity && m_emitters[ i ].hasOcclusionSample )
        {
            outEstimate = m_emitters[ i ].lastEstimate;
            return true;
        }
    }
    return false;
}

void
CSceneAudioBridge::EnqueueContactAudioTrigger( const SSceneContactAudioTrigger& trigger )
{
    m_pendingTriggers.push_back( trigger );
}

Float32
CSceneAudioBridge::GetLastEmitterDopplerRatio( SCENE::SEntityId entity ) const
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
            return m_emitters[ i ].lastDopplerRatio;
    }
    return 1.0f;
}

bool
CSceneAudioBridge::GetEmitterState( SCENE::SEntityId entity, AUDIO::SEmitterState& outState ) const
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity && GUCEF_NULL != m_emitters[ i ].emitter )
        {
            m_emitters[ i ].emitter->GetState( outState );
            return true;
        }
    }
    return false;
}

void
CSceneAudioBridge::SyncAudio( Float64 dt )
{
    AUDIO::CAudioSpatialMath::TPoint3 listenerPos( 0.0f, 0.0f, 0.0f );
    AUDIO::CAudioSpatialMath::TVector3 listenerVel( 0.0f, 0.0f, 0.0f );

    if ( m_listenerEntity.IsValid() && m_world.IsAlive( m_listenerEntity ) )
    {
        const SCENE::CSceneWorld::TTransformData& ltd = m_world.GetTransforms().GetTransform( m_listenerEntity.index );
        listenerPos = AUDIO::CAudioSpatialMath::TPoint3(
            static_cast< Float32 >( ltd.worldPos.x ),
            static_cast< Float32 >( ltd.worldPos.y ),
            static_cast< Float32 >( ltd.worldPos.z ) );

        const SCENE::SVelocityComponent* lvc = m_world.GetComponent< SCENE::SVelocityComponent >( m_listenerEntity, "Velocity" );
        if ( GUCEF_NULL != lvc )
            listenerVel = AUDIO::CAudioSpatialMath::TVector3( lvc->linear[ 0 ], lvc->linear[ 1 ], lvc->linear[ 2 ] );

        const AUDIO::CAudioSpatialMath::TVector3 listenerFwd = ltd.worldRot.Rotate( AUDIO::CAudioSpatialMath::TVector3( 0.0f, 0.0f, -1.0f ) );
        const AUDIO::CAudioSpatialMath::TVector3 listenerUp = ltd.worldRot.Rotate( AUDIO::CAudioSpatialMath::TVector3( 0.0f, 1.0f, 0.0f ) );

        AUDIO::SListenerState lState;
        m_listener.GetState( lState );
        lState.position = listenerPos;
        lState.velocity = listenerVel;
        lState.forward = listenerFwd;
        lState.up = listenerUp;
        m_listener.SetState( lState );
    }

    const Float32 maxDistSq = m_occlusionMaxDistance * m_occlusionMaxDistance;
    const GEOMETRY::CTGeoRayFilter< Float32 >* prevFilter = m_occlusionEstimator.GetFilter();

    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        SEmitterEntry& e = m_emitters[ i ];
        if ( !m_world.IsAlive( e.entity ) || GUCEF_NULL == e.emitter )
            continue;

        const SCENE::CSceneWorld::TTransformData& etd = m_world.GetTransforms().GetTransform( e.entity.index );
        const AUDIO::CAudioSpatialMath::TPoint3 srcPos(
            static_cast< Float32 >( etd.worldPos.x ),
            static_cast< Float32 >( etd.worldPos.y ),
            static_cast< Float32 >( etd.worldPos.z ) );

        AUDIO::CAudioSpatialMath::TVector3 srcVel( 0.0f, 0.0f, 0.0f );
        const SCENE::SVelocityComponent* evc = m_world.GetComponent< SCENE::SVelocityComponent >( e.entity, "Velocity" );
        if ( GUCEF_NULL != evc )
            srcVel = AUDIO::CAudioSpatialMath::TVector3( evc->linear[ 0 ], evc->linear[ 1 ], evc->linear[ 2 ] );

        const AUDIO::CAudioSpatialMath::TVector3 srcFwd = etd.worldRot.Rotate( AUDIO::CAudioSpatialMath::TVector3( 0.0f, 0.0f, -1.0f ) );
        e.emitter->SetPlacement( srcPos, srcVel, srcFwd );

        const SCENE::SAudioEmitterRefComponent* ref = m_world.GetComponent< SCENE::SAudioEmitterRefComponent >( e.entity, "AudioEmitterRef" );
        const Float32 dopplerFactor = ( GUCEF_NULL != ref && ref->enableDoppler ) ? 1.0f : 0.0f;
        e.lastDopplerRatio = AUDIO::CAudioSpatialMath::GetDopplerRatio(
            listenerPos, listenerVel, srcPos, srcVel, 343.0f, dopplerFactor, 0.5f, 2.0f );

        if ( GUCEF_NULL != m_occlusionEstimator.GetRayCaster() && e.occlusionEnabled )
        {
            const Float32 dx = srcPos.x - listenerPos.x;
            const Float32 dy = srcPos.y - listenerPos.y;
            const Float32 dz = srcPos.z - listenerPos.z;
            const Float32 distSq = dx * dx + dy * dy + dz * dz;

            Float32 targetOcc = e.lastEstimate.occlusion;
            Float32 targetObs = e.lastEstimate.obstruction;

            if ( m_occlusionMaxDistance > 0.0f && distSq > maxDistSq )
            {
                targetOcc = 0.0f;
                targetObs = 0.0f;
                e.lastEstimate = GEOMETRY::TFloat32AudioOcclusionEstimate();
            }
            else
            {
                bool shouldEval = !e.hasOcclusionSample;
                if ( m_occlusionCheckInterval > 0.0f )
                {
                    e.occlusionTimer += static_cast< Float32 >( dt > 0.0 ? dt : 0.0 );
                    if ( e.occlusionTimer >= m_occlusionCheckInterval )
                    {
                        e.occlusionTimer = 0.0f;
                        shouldEval = true;
                    }
                }
                else
                {
                    shouldEval = true;
                }

                if ( shouldEval )
                {
                    const GEOMETRY::CAudioOcclusionEstimator::TPoint geoSrc( srcPos.x, srcPos.y, srcPos.z );
                    const GEOMETRY::CAudioOcclusionEstimator::TPoint geoDst( listenerPos.x, listenerPos.y, listenerPos.z );
                    GEOMETRY::TFloat32AudioOcclusionEstimate estimate;

                    if ( GUCEF_NULL != e.ignoredGeoObject || e.ignoredGeoUserId != 0ULL )
                    {
                        AudioBridgeInternal::CExcludeGeoFilter excludeFilter( prevFilter, e.ignoredGeoObject, e.ignoredGeoUserId );
                        m_occlusionEstimator.SetFilter( &excludeFilter );
                        m_occlusionEstimator.Estimate( geoSrc, geoDst, estimate, m_occlusionSampleFrame );
                        m_occlusionEstimator.SetFilter( prevFilter );
                    }
                    else
                    {
                        m_occlusionEstimator.Estimate( geoSrc, geoDst, estimate, m_occlusionSampleFrame );
                    }
                    e.lastEstimate = estimate;
                    ++m_occlusionEvalCount;
                }
                targetOcc = e.lastEstimate.occlusion;
                targetObs = e.lastEstimate.obstruction;
            }

            if ( m_occlusionSmoothingRate > 0.0f && dt > 0.0 && e.hasOcclusionSample )
            {
                const Float32 alpha = static_cast< Float32 >( 1.0 - exp( -static_cast< Float64 >( m_occlusionSmoothingRate ) * dt ) );
                e.lastOcclusion = e.lastOcclusion + ( targetOcc - e.lastOcclusion ) * alpha;
                e.lastObstruction = e.lastObstruction + ( targetObs - e.lastObstruction ) * alpha;
            }
            else
            {
                e.lastOcclusion = targetOcc;
                e.lastObstruction = targetObs;
            }
            e.hasOcclusionSample = true;
            e.emitter->SetOcclusionAndObstruction( e.lastOcclusion, e.lastObstruction );
        }
    }

    if ( GUCEF_NULL != m_occlusionEstimator.GetRayCaster() )
        ++m_occlusionSampleFrame;

    m_processedContactTriggers += static_cast< UInt32 >( m_pendingTriggers.size() );
    m_pendingTriggers.clear();
}

void
CSceneAudioBridge::OnEntityDestroyed( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_emitters.size(); ++i )
    {
        if ( m_emitters[ i ].entity == entity )
        {
            if ( GUCEF_NULL != m_emitters[ i ].emitter )
            {
                m_emitters[ i ].emitter->~CAudioEmitter();
                free( m_emitters[ i ].emitter );
            }
            m_emitters.erase( m_emitters.begin() + static_cast< ptrdiff_t >( i ) );
            break;
        }
    }
    if ( m_listenerEntity == entity )
        m_listenerEntity = SCENE::SEntityId::Invalid();
}

bool
SceneBridgeAudioModuleProbe( void )
{
    return true;
}

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

extern "C" {

SCENEBRIDGEAUDIO_PUBLIC_CPP GUCEF::CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( GUCEF::CORE::UInt32, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return 1;
}

SCENEBRIDGEAUDIO_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
}

SCENEBRIDGEAUDIO_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( GUCEF::CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL != versionInfo )
    {
        versionInfo->major = 0;
        versionInfo->minor = 2;
        versionInfo->patch = 0;
        versionInfo->release = 0;
    }
}

SCENEBRIDGEAUDIO_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

SCENEBRIDGEAUDIO_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefSCENE bridge plugin binding scene entities to gucefAUDIO";
}

} /* extern "C" */
