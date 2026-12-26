/*
 *  scenebridgePHYSICS: GUCEF scene bridge plugin for gucefPHYSICS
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

#include "gucefCORE_GenericPluginAPI.h"
#include "scenebridgePHYSICS_CScenePhysicsBridge.h"

namespace GUCEF {
namespace SCENEBRIDGE {

static UInt64
PackPhysicsId( const PHYSICS::SPhysicsObjectId& id )
{
    return ( static_cast< UInt64 >( id.generation ) << 32 ) | static_cast< UInt64 >( id.index );
}

CScenePhysicsBridge::CScenePhysicsBridge( SCENE::CSceneWorld& world,
                                          const PHYSICS::CTPhysicsSceneSettings< Float32, Float64 >& settings )
    : m_world( world )
    , m_backend()
    , m_scene( &m_backend, settings )
    , m_contactAudio()
    , m_lodManager()
    , m_bindings()
    , m_pendingSnapshots()
    , m_lastContactAudioEvents()
    , m_simTime( 0.0 )
{
}

CScenePhysicsBridge::~CScenePhysicsBridge()
{
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
        m_scene.DestroyBody( m_bindings[ i ].bodyId );
    m_bindings.clear();
}

bool
CScenePhysicsBridge::AttachDynamicBoxBody( SCENE::SEntityId entity,
                                           Float32 halfX, Float32 halfY, Float32 halfZ,
                                           Float32 massKg )
{
    if ( !m_world.IsAlive( entity ) )
        return false;

    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( entity.index );
    PHYSICS::CTPhysicsBodyDesc< Float32, Float64 > bdesc;
    bdesc.m_bodyType = PHYSICS::PHYSICSBODYTYPE_DYNAMIC;
    bdesc.m_initialTransform = MATH::CTTransform3D< Float32, Float64 >(
        MATH::CTVector3D< Float64 >( td.worldPos.x, td.worldPos.y, td.worldPos.z ),
        MATH::CTQuaternion< Float32 >::FromXYZW( td.worldRot.x, td.worldRot.y, td.worldRot.z, td.worldRot.w ),
        MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
    bdesc.m_overrideMassProperties = true;
    bdesc.m_massProperties.SetUnitSphereFallback();
    bdesc.m_massProperties.m_mass = massKg;

    PHYSICS::SPhysicsObjectId bodyId = PHYSICS::SPhysicsObjectId::Invalid();
    if ( PHYSICS::PHYSICSRESULT_SUCCESS != m_scene.CreateBody( bdesc, GUCEF_NULL, bodyId ) )
        return false;

    const PHYSICS::CTPhysicsShapeDesc< Float32 > sdesc =
        PHYSICS::CTPhysicsShapeDesc< Float32 >::Box( MATH::CTVector3D< Float32 >( halfX, halfY, halfZ ) );
    PHYSICS::TPhysicsShapeHandle shapeHandle;
    if ( PHYSICS::PHYSICSRESULT_SUCCESS != m_scene.CreateShape( sdesc, shapeHandle ) )
    {
        m_scene.DestroyBody( bodyId );
        return false;
    }

    PHYSICS::CTPhysicsColliderDesc< Float32 > cdesc;
    m_scene.AddCollider( bodyId, shapeHandle, cdesc );
    m_scene.ReleaseShape( shapeHandle );

    SCENE::SPhysicsBodyRefComponent* ref = m_world.AddOrGetComponent< SCENE::SPhysicsBodyRefComponent >( entity, "PhysicsBodyRef" );
    if ( GUCEF_NULL != ref )
    {
        ref->backendBodyHandle = PackPhysicsId( bodyId );
        ref->motionMode = 2U;
        ref->syncTransformOut = true;
    }

    SBinding b;
    b.entity = entity;
    b.bodyId = bodyId;
    b.bodyType = PHYSICS::PHYSICSBODYTYPE_DYNAMIC;
    m_bindings.push_back( b );
    return true;
}

bool
CScenePhysicsBridge::AttachStaticGroundBox( SCENE::SEntityId entity,
                                            Float32 halfX, Float32 halfY, Float32 halfZ )
{
    if ( !m_world.IsAlive( entity ) )
        return false;

    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( entity.index );
    PHYSICS::CTPhysicsBodyDesc< Float32, Float64 > bdesc;
    bdesc.m_bodyType = PHYSICS::PHYSICSBODYTYPE_STATIC;
    bdesc.m_initialTransform = MATH::CTTransform3D< Float32, Float64 >(
        MATH::CTVector3D< Float64 >( td.worldPos.x, td.worldPos.y, td.worldPos.z ),
        MATH::CTQuaternion< Float32 >::FromXYZW( td.worldRot.x, td.worldRot.y, td.worldRot.z, td.worldRot.w ),
        MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );

    PHYSICS::SPhysicsObjectId bodyId = PHYSICS::SPhysicsObjectId::Invalid();
    if ( PHYSICS::PHYSICSRESULT_SUCCESS != m_scene.CreateBody( bdesc, GUCEF_NULL, bodyId ) )
        return false;

    const PHYSICS::CTPhysicsShapeDesc< Float32 > sdesc =
        PHYSICS::CTPhysicsShapeDesc< Float32 >::Box( MATH::CTVector3D< Float32 >( halfX, halfY, halfZ ) );
    PHYSICS::TPhysicsShapeHandle shapeHandle;
    if ( PHYSICS::PHYSICSRESULT_SUCCESS != m_scene.CreateShape( sdesc, shapeHandle ) )
    {
        m_scene.DestroyBody( bodyId );
        return false;
    }

    PHYSICS::CTPhysicsColliderDesc< Float32 > cdesc;
    m_scene.AddCollider( bodyId, shapeHandle, cdesc );
    m_scene.ReleaseShape( shapeHandle );

    SCENE::SPhysicsBodyRefComponent* ref = m_world.AddOrGetComponent< SCENE::SPhysicsBodyRefComponent >( entity, "PhysicsBodyRef" );
    if ( GUCEF_NULL != ref )
    {
        ref->backendBodyHandle = PackPhysicsId( bodyId );
        ref->motionMode = 0U;
        ref->syncTransformOut = false;
    }

    SBinding b;
    b.entity = entity;
    b.bodyId = bodyId;
    b.bodyType = PHYSICS::PHYSICSBODYTYPE_STATIC;
    m_bindings.push_back( b );
    return true;
}

void
CScenePhysicsBridge::FeedContactSnapshot( const PHYSICS::SContactAudioSnapshot& snap )
{
    m_pendingSnapshots.push_back( snap );
}

void
CScenePhysicsBridge::SyncToPhysics( Float64 fixedDt )
{
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        SBinding& b = m_bindings[ i ];
        if ( !m_world.IsAlive( b.entity ) )
            continue;
        if ( PHYSICS::PHYSICSBODYTYPE_KINEMATIC == b.bodyType )
        {
            const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( b.entity.index );
            MATH::CTTransform3D< Float32, Float64 > xf(
                MATH::CTVector3D< Float64 >( td.worldPos.x, td.worldPos.y, td.worldPos.z ),
                MATH::CTQuaternion< Float32 >::FromXYZW( td.worldRot.x, td.worldRot.y, td.worldRot.z, td.worldRot.w ),
                MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
            m_scene.SetKinematicTarget( b.bodyId, xf, static_cast< Float32 >( fixedDt ) );
        }
    }
}

void
CScenePhysicsBridge::StepPhysics( Float64 fixedDt )
{
    m_scene.Step( static_cast< Float32 >( fixedDt ) );
    m_simTime += fixedDt;
}

void
CScenePhysicsBridge::SyncFromPhysics( Float64 )
{
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        const SBinding& b = m_bindings[ i ];
        if ( !m_world.IsAlive( b.entity ) || PHYSICS::PHYSICSBODYTYPE_DYNAMIC != b.bodyType )
            continue;

        MATH::CTTransform3D< Float32, Float64 > xf;
        if ( PHYSICS::PHYSICSRESULT_SUCCESS == m_scene.GetTransform( b.bodyId, xf ) )
        {
            m_world.SetLocalPosition( b.entity, SCENE::CSceneWorld::TPos3( xf.position.x, xf.position.y, xf.position.z ) );
            m_world.SetLocalRotation( b.entity, SCENE::CSceneWorld::TQuat::FromXYZW( xf.rotation.x, xf.rotation.y, xf.rotation.z, xf.rotation.w ) );
        }

        MATH::CTVector3D< Float32 > linVel, angVel;
        if ( PHYSICS::PHYSICSRESULT_SUCCESS == m_scene.GetVelocities( b.bodyId, linVel, angVel ) )
        {
            SCENE::SVelocityComponent* vc = m_world.AddOrGetComponent< SCENE::SVelocityComponent >( b.entity, "Velocity" );
            if ( GUCEF_NULL != vc )
            {
                vc->linear[ 0 ] = linVel.x;
                vc->linear[ 1 ] = linVel.y;
                vc->linear[ 2 ] = linVel.z;
                vc->angular[ 0 ] = angVel.x;
                vc->angular[ 1 ] = angVel.y;
                vc->angular[ 2 ] = angVel.z;
            }
        }
    }

    m_lastContactAudioEvents.clear();
    if ( !m_pendingSnapshots.empty() )
    {
        m_contactAudio.ProcessFrame( m_simTime, m_pendingSnapshots, m_lastContactAudioEvents );
        m_pendingSnapshots.clear();
    }
}

void
CScenePhysicsBridge::OnEntityDestroyed( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        if ( m_bindings[ i ].entity == entity )
        {
            m_scene.DestroyBody( m_bindings[ i ].bodyId );
            m_bindings.erase( m_bindings.begin() + static_cast< ptrdiff_t >( i ) );
            return;
        }
    }
}

bool
SceneBridgePhysicsModuleProbe( void )
{
    return true;
}

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

extern "C" {

SCENEBRIDGEPHYSICS_PUBLIC_CPP GUCEF::CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( GUCEF::CORE::UInt32, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return 1;
}

SCENEBRIDGEPHYSICS_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
}

SCENEBRIDGEPHYSICS_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( GUCEF::CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    if ( GUCEF_NULL != versionInfo )
    {
        versionInfo->major = 0;
        versionInfo->minor = 1;
        versionInfo->patch = 0;
        versionInfo->release = 0;
    }
}

SCENEBRIDGEPHYSICS_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

SCENEBRIDGEPHYSICS_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefSCENE bridge plugin binding scene entities to gucefPHYSICS";
}

} /* extern "C" */
