/*
 *  scenebridgeANIMATION: GUCEF scene bridge plugin for gucefANIMATION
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
#include "scenebridgeANIMATION_CSceneAnimationBridge.h"

namespace GUCEF {
namespace SCENEBRIDGE {

CSceneAnimationBridge::CSceneAnimationBridge( SCENE::CSceneWorld& world )
    : m_world( world )
    , m_rigs()
    , m_nextRigHandle( 1ULL )
    , m_updateCount( 0U )
{
}

CSceneAnimationBridge::~CSceneAnimationBridge()
{
    m_rigs.clear();
}

UInt64
CSceneAnimationBridge::RegisterRig( SCENE::SEntityId entity, const ANIMATION::CModelSpacePose& initialPose )
{
    if ( !m_world.IsAlive( entity ) )
        return 0ULL;

    SRigEntry entry;
    entry.rigHandle = m_nextRigHandle++;
    entry.entity = entity;
    entry.pose = initialPose;
    entry.rootVel[ 0 ] = entry.rootVel[ 1 ] = entry.rootVel[ 2 ] = 0.0;
    m_rigs.push_back( entry );

    SCENE::SAnimationRefComponent* ref = m_world.AddOrGetComponent< SCENE::SAnimationRefComponent >( entity, "AnimationRef" );
    if ( GUCEF_NULL != ref )
        ref->rigHandle = entry.rigHandle;

    return entry.rigHandle;
}

void
CSceneAnimationBridge::SetSocketTransform( SCENE::SEntityId entity,
                                           const CORE::CString& socketName,
                                           Float64 px, Float64 py, Float64 pz,
                                           Float64 qx, Float64 qy, Float64 qz, Float64 qw )
{
    for ( size_t i = 0U; i < m_rigs.size(); ++i )
    {
        if ( m_rigs[ i ].entity == entity )
        {
            for ( size_t si = 0U; si < m_rigs[ i ].sockets.size(); ++si )
            {
                if ( m_rigs[ i ].sockets[ si ].name == socketName )
                {
                    m_rigs[ i ].sockets[ si ].pos[ 0 ] = px;
                    m_rigs[ i ].sockets[ si ].pos[ 1 ] = py;
                    m_rigs[ i ].sockets[ si ].pos[ 2 ] = pz;
                    m_rigs[ i ].sockets[ si ].quatXYZW[ 0 ] = qx;
                    m_rigs[ i ].sockets[ si ].quatXYZW[ 1 ] = qy;
                    m_rigs[ i ].sockets[ si ].quatXYZW[ 2 ] = qz;
                    m_rigs[ i ].sockets[ si ].quatXYZW[ 3 ] = qw;
                    return;
                }
            }
            SSocketEntry se;
            se.name = socketName;
            se.pos[ 0 ] = px; se.pos[ 1 ] = py; se.pos[ 2 ] = pz;
            se.quatXYZW[ 0 ] = qx; se.quatXYZW[ 1 ] = qy; se.quatXYZW[ 2 ] = qz; se.quatXYZW[ 3 ] = qw;
            m_rigs[ i ].sockets.push_back( se );
            return;
        }
    }
}

void
CSceneAnimationBridge::SetPendingRootMotionVelocity( SCENE::SEntityId entity, Float64 vx, Float64 vy, Float64 vz )
{
    for ( size_t i = 0U; i < m_rigs.size(); ++i )
    {
        if ( m_rigs[ i ].entity == entity )
        {
            m_rigs[ i ].rootVel[ 0 ] = vx;
            m_rigs[ i ].rootVel[ 1 ] = vy;
            m_rigs[ i ].rootVel[ 2 ] = vz;
            return;
        }
    }
}

void
CSceneAnimationBridge::UpdateAnimation( Float64 dt )
{
    ++m_updateCount;
    for ( size_t i = 0U; i < m_rigs.size(); ++i )
    {
        SRigEntry& r = m_rigs[ i ];
        if ( !m_world.IsAlive( r.entity ) )
            continue;

        const SCENE::SAnimationRefComponent* ref = m_world.GetComponent< SCENE::SAnimationRefComponent >( r.entity, "AnimationRef" );
        if ( GUCEF_NULL != ref && ref->applyRootMotion )
        {
            const Float64 scaledDt = dt * static_cast< Float64 >( ref->playbackRate );
            SCENE::CSceneWorld::TPos3 p = m_world.GetTransforms().GetTransform( r.entity.index ).localPos;
            p.x += r.rootVel[ 0 ] * scaledDt;
            p.y += r.rootVel[ 1 ] * scaledDt;
            p.z += r.rootVel[ 2 ] * scaledDt;
            m_world.SetLocalPosition( r.entity, p );
        }
        /* Mark attached socket children dirty so TRANSFORM_PROPAGATE updates them */
        m_world.GetTransforms().MarkDirtyRecursive( r.entity.index );
    }
}

void
CSceneAnimationBridge::OnEntityDestroyed( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_rigs.size(); ++i )
    {
        if ( m_rigs[ i ].entity == entity )
        {
            m_rigs.erase( m_rigs.begin() + static_cast< ptrdiff_t >( i ) );
            return;
        }
    }
}

bool
CSceneAnimationBridge::TryGetSocketLocalTransform(
    SCENE::SEntityId parentEntity,
    const CORE::CString& socketName,
    Float64 outPos[ 3 ],
    Float64 outQuatXYZW[ 4 ] ) const
{
    for ( size_t i = 0U; i < m_rigs.size(); ++i )
    {
        if ( m_rigs[ i ].entity == parentEntity )
        {
            for ( size_t si = 0U; si < m_rigs[ i ].sockets.size(); ++si )
            {
                if ( m_rigs[ i ].sockets[ si ].name == socketName )
                {
                    outPos[ 0 ] = m_rigs[ i ].sockets[ si ].pos[ 0 ];
                    outPos[ 1 ] = m_rigs[ i ].sockets[ si ].pos[ 1 ];
                    outPos[ 2 ] = m_rigs[ i ].sockets[ si ].pos[ 2 ];
                    outQuatXYZW[ 0 ] = m_rigs[ i ].sockets[ si ].quatXYZW[ 0 ];
                    outQuatXYZW[ 1 ] = m_rigs[ i ].sockets[ si ].quatXYZW[ 1 ];
                    outQuatXYZW[ 2 ] = m_rigs[ i ].sockets[ si ].quatXYZW[ 2 ];
                    outQuatXYZW[ 3 ] = m_rigs[ i ].sockets[ si ].quatXYZW[ 3 ];
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

bool
SceneBridgeAnimationModuleProbe( void )
{
    return true;
}

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

extern "C" {

SCENEBRIDGEANIMATION_PUBLIC_CPP GUCEF::CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( GUCEF::CORE::UInt32, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return 1;
}

SCENEBRIDGEANIMATION_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
}

SCENEBRIDGEANIMATION_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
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

SCENEBRIDGEANIMATION_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

SCENEBRIDGEANIMATION_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefSCENE bridge plugin binding scene entities to gucefANIMATION";
}

} /* extern "C" */
