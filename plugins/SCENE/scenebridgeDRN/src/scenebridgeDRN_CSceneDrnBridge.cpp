/*
 *  scenebridgeDRN: GUCEF scene replication bridge plugin using pure gucefDRN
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

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#include "gucefCORE_GenericPluginAPI.h"
#include "scenebridgeDRN_CSceneDrnBridge.h"

namespace GUCEF {
namespace SCENEBRIDGE {

class CCollectKeysVisitor
{
    public:

    explicit CCollectKeysVisitor( GUCEF::vector< UInt32 >& outKeys ) : m_outKeys( outKeys ) {}

    bool Visit( UInt32, const UInt32& item )
    {
        m_outKeys.push_back( item );
        return true;
    }

    private:

    GUCEF::vector< UInt32 >& m_outKeys;
};

CSceneDrnBridge::CSceneDrnBridge( SCENE::CSceneWorld& world,
                                  SCENE::CSceneWorldFixed* fixedWorld )
    : m_world( world )
    , m_fixedWorld( fixedWorld )
    , m_spatialHash()
    , m_observers()
    , m_interestRadius( 100.0 )
    , m_leaderSuspended( false )
    , m_leaderReady( true )
    , m_sendCount( 0U )
    , m_receiveCount( 0U )
    , m_lastOutboundDelta()
{
    m_spatialHash.Initialize( MATH::CTPoint3D< Float64 >( 0.0, 0.0, 0.0 ),
                              MATH::CTVector3D< Float64 >( 32.0, 32.0, 32.0 ) );
}

CSceneDrnBridge::~CSceneDrnBridge()
{
}

void
CSceneDrnBridge::SetPeerObserverPosition( UInt32 peerId, Float64 x, Float64 y, Float64 z )
{
    for ( size_t i = 0U; i < m_observers.size(); ++i )
    {
        if ( m_observers[ i ].peerId == peerId )
        {
            m_observers[ i ].x = x;
            m_observers[ i ].y = y;
            m_observers[ i ].z = z;
            return;
        }
    }
    SPeerObserver obs;
    obs.peerId = peerId;
    obs.x = x;
    obs.y = y;
    obs.z = z;
    m_observers.push_back( obs );
}

void
CSceneDrnBridge::RebuildSpatialIndex( void )
{
    m_spatialHash.Clear();
    GUCEF::vector< SCENE::SEntityId > alive;
    m_world.GetAliveEntities( alive );
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SCENE::SEntityId id = alive[ i ];
        const SCENE::SReplicationComponent* rep = m_world.GetComponent< SCENE::SReplicationComponent >( id, "Replication" );
        if ( GUCEF_NULL == rep )
            continue;
        const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( id.index );
        const Float64 eps = 0.5;
        const GEOMETRY::CTAxisAlignedBox3D< Float64 > box(
            MATH::CTPoint3D< Float64 >( td.worldPos.x - eps, td.worldPos.y - eps, td.worldPos.z - eps ),
            MATH::CTPoint3D< Float64 >( td.worldPos.x + eps, td.worldPos.y + eps, td.worldPos.z + eps ) );
        m_spatialHash.Insert( rep->netEntityId, box );
    }
}

bool
CSceneDrnBridge::PackDirtyDeltas( CORE::CDynamicBuffer& outBuffer )
{
    outBuffer.Clear();
    CORE::CBinaryWireWriter w( outBuffer );
    GUCEF::vector< SCENE::SEntityId > alive;
    m_world.GetAliveEntities( alive );

    UInt32 dirtyCount = 0U;
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SCENE::SReplicationComponent* rep = m_world.GetComponent< SCENE::SReplicationComponent >( alive[ i ], "Replication" );
        if ( GUCEF_NULL != rep && rep->dirty )
            ++dirtyCount;
    }

    w.WriteFixed32( 0x44524E31U ); /* 'DRN1' */
    w.WriteVarUInt32( dirtyCount );
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SCENE::SEntityId id = alive[ i ];
        SCENE::SReplicationComponent* rep = m_world.GetComponent< SCENE::SReplicationComponent >( id, "Replication" );
        if ( GUCEF_NULL == rep || !rep->dirty )
            continue;

        const SCENE::SEntityGuid guid = m_world.GetEntityGuid( id );
        const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( id.index );
        w.WriteVarUInt32( rep->netEntityId );
        w.WriteFixed64( guid.high );
        w.WriteFixed64( guid.low );
        w.WriteFloat64( td.localPos.x );
        w.WriteFloat64( td.localPos.y );
        w.WriteFloat64( td.localPos.z );
        w.WriteFloat32( td.localRot.x );
        w.WriteFloat32( td.localRot.y );
        w.WriteFloat32( td.localRot.z );
        w.WriteFloat32( td.localRot.w );
        rep->dirty = false;
    }
    return !w.HasFailed();
}

bool
CSceneDrnBridge::ApplyDeltas( const CORE::CDynamicBuffer& inBuffer )
{
    CORE::CBinaryWireReader r( inBuffer );
    UInt32 magic = 0U;
    UInt32 count = 0U;
    if ( !r.ReadFixed32( magic ) || magic != 0x44524E31U )
        return false;
    if ( !r.ReadVarUInt32( count ) )
        return false;

    for ( UInt32 i = 0U; i < count; ++i )
    {
        UInt32 netId = 0U;
        SCENE::SEntityGuid guid;
        Float64 px = 0.0, py = 0.0, pz = 0.0;
        Float32 rx = 0.0f, ry = 0.0f, rz = 0.0f, rw = 1.0f;
        if ( !r.ReadVarUInt32( netId ) || !r.ReadFixed64( guid.high ) || !r.ReadFixed64( guid.low ) ||
             !r.ReadFloat64( px ) || !r.ReadFloat64( py ) || !r.ReadFloat64( pz ) ||
             !r.ReadFloat32( rx ) || !r.ReadFloat32( ry ) || !r.ReadFloat32( rz ) || !r.ReadFloat32( rw ) )
            return false;

        SCENE::SEntityId id = m_world.FindEntityByGuid( guid );
        if ( !id.IsValid() )
        {
            id = m_world.CreateEntity( guid );
            m_world.ActivateEntity( id );
            SCENE::SReplicationComponent* rep = m_world.AddOrGetComponent< SCENE::SReplicationComponent >( id, "Replication" );
            if ( GUCEF_NULL != rep )
            {
                rep->netEntityId = netId;
                rep->dirty = false;
            }
        }
        m_world.SetLocalPosition( id, SCENE::CSceneWorld::TPos3( px, py, pz ) );
        m_world.SetLocalRotation( id, SCENE::CSceneWorld::TQuat::FromXYZW( rx, ry, rz, rw ) );
    }
    m_world.PropagateTransforms();
    return !r.HasFailed();
}

void
CSceneDrnBridge::ReceiveReplication( Float64 )
{
    ++m_receiveCount;
}

void
CSceneDrnBridge::SendReplication( Float64 )
{
    ++m_sendCount;
    PackDirtyDeltas( m_lastOutboundDelta );
}

void
CSceneDrnBridge::OnEntityDestroyed( SCENE::SEntityId )
{
    RebuildSpatialIndex();
}

void
CSceneDrnBridge::GetRelevance( UInt32 peerId,
                               const GUCEF::vector< UInt32 >& keys,
                               DRN::TDRNRelevanceVector& relevance )
{
    relevance.assign( keys.size(), static_cast< UInt8 >( 0U ) );

    bool foundObs = false;
    Float64 ox = 0.0, oy = 0.0, oz = 0.0;
    for ( size_t i = 0U; i < m_observers.size(); ++i )
    {
        if ( m_observers[ i ].peerId == peerId )
        {
            foundObs = true;
            ox = m_observers[ i ].x;
            oy = m_observers[ i ].y;
            oz = m_observers[ i ].z;
            break;
        }
    }
    if ( !foundObs )
        return;

    GUCEF::vector< UInt32 > inRange;
    CCollectKeysVisitor visitor( inRange );
    const GEOMETRY::CTSphere< Float64 > sphere( MATH::CTPoint3D< Float64 >( ox, oy, oz ), m_interestRadius );
    m_spatialHash.Query( sphere, visitor );

    for ( size_t ki = 0U; ki < keys.size(); ++ki )
    {
        for ( size_t ri = 0U; ri < inRange.size(); ++ri )
        {
            if ( keys[ ki ] == inRange[ ri ] )
            {
                relevance[ ki ] = 1U;
                break;
            }
        }
    }
}

bool
CSceneDrnBridge::BeginLockstepRun( const DRN::CDRNLockstepRunInfo& )
{
    if ( GUCEF_NULL == m_fixedWorld )
        return false;
    m_fixedWorld->ClearAllEntities();
    return true;
}

void
CSceneDrnBridge::SimulateLockstepTick( const DRN::CDRNLockstepTurn&, UInt32 )
{
    if ( GUCEF_NULL != m_fixedWorld )
        m_fixedWorld->StepFixedOnce();
}

UInt64
CSceneDrnBridge::GetLockstepStateHash( void )
{
    if ( GUCEF_NULL != m_fixedWorld )
        return m_fixedWorld->ComputeStateHash();
    return m_world.ComputeStateHash();
}

bool
CSceneDrnBridge::SaveLockstepState( CORE::CDynamicBuffer& state )
{
    if ( GUCEF_NULL != m_fixedWorld )
        return SCENE::CSceneSerializer::SaveFixedWorldToBinary( *m_fixedWorld, state );
    return SCENE::CSceneSerializer::SaveWorldToBinary( m_world, state );
}

bool
CSceneDrnBridge::LoadLockstepState( const CORE::CDynamicBuffer& state )
{
    if ( GUCEF_NULL != m_fixedWorld )
        return SCENE::CSceneSerializer::LoadFixedWorldFromBinary( *m_fixedWorld, state );
    return SCENE::CSceneSerializer::LoadWorldFromBinary( m_world, state );
}

CORE::CString
CSceneDrnBridge::GetLeadershipUserName( void ) const
{
    return "gucefSCENE.replication";
}

void
CSceneDrnBridge::OnLeadershipSuspended( DRN::CDRNSession& )
{
    m_leaderSuspended = true;
    m_leaderReady = false;
}

void
CSceneDrnBridge::WriteContribution( DRN::CDRNSession&, DRN::CDRNWireWriter& writer )
{
    writer.WriteUInt64( m_world.GetTickCount() );
    writer.WriteUInt64( m_world.ComputeStateHash() );
}

bool
CSceneDrnBridge::OnLeadershipTaken( DRN::CDRNSession&, const DRN::TDRNContributionVector& )
{
    m_leaderSuspended = false;
    m_leaderReady = true;
    return true;
}

bool
CSceneDrnBridge::IsReadyToLead( const DRN::CDRNSession& ) const
{
    return m_leaderReady;
}

void
CSceneDrnBridge::WriteResume( DRN::CDRNSession&, DRN::CDRNWireWriter& writer )
{
    writer.WriteUInt64( m_world.GetTickCount() );
}

bool
CSceneDrnBridge::OnLeadershipResumed( DRN::CDRNSession&, DRN::CDRNWireReader& reader )
{
    UInt64 leaderTick = 0ULL;
    if ( !reader.ReadUInt64( leaderTick ) )
        return false;
    m_world.SetTickCount( leaderTick );
    m_leaderSuspended = false;
    m_leaderReady = true;
    return true;
}

bool
SceneBridgeDrnModuleProbe( void )
{
    return true;
}

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

extern "C" {

SCENEBRIDGEDRN_PUBLIC_CPP GUCEF::CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( GUCEF::CORE::UInt32, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return 1;
}

SCENEBRIDGEDRN_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
}

SCENEBRIDGEDRN_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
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

SCENEBRIDGEDRN_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

SCENEBRIDGEDRN_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefSCENE replication bridge plugin using pure gucefDRN";
}

} /* extern "C" */
