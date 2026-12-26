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

#ifndef GUCEF_SCENEBRIDGEDRN_CSCENEDRNBRIDGE_H
#define GUCEF_SCENEBRIDGEDRN_CSCENEDRNBRIDGE_H

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#ifndef GUCEF_GEOMETRY_CTSPATIALHASH_H
#include "gucefGEOMETRY_CTSpatialHash.h"
#define GUCEF_GEOMETRY_CTSPATIALHASH_H
#endif /* GUCEF_GEOMETRY_CTSPATIALHASH_H ? */

#ifndef GUCEF_DRN_CIDRNRELEVANCEPOLICY_H
#include "gucefDRN_CIDRNRelevancePolicy.h"
#define GUCEF_DRN_CIDRNRELEVANCEPOLICY_H
#endif /* GUCEF_DRN_CIDRNRELEVANCEPOLICY_H ? */

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#include "gucefDRN_CIDRNLockstepClient.h"
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#include "gucefDRN_CIDRNLeadershipUser.h"
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */

#ifndef GUCEF_SCENEBRIDGEDRN_MACROS_H
#include "scenebridgeDRN_macros.h"
#define GUCEF_SCENEBRIDGEDRN_MACROS_H
#endif /* GUCEF_SCENEBRIDGEDRN_MACROS_H ? */

namespace GUCEF {
namespace SCENEBRIDGE {

/**
 *  Pure gucefDRN replication bridge for gucefSCENE.
 *  Integrates:
 *    - SCENE::ISceneReplicationBridge (delta packing/unpacking over CBinaryWireWriter/Reader)
 *    - DRN::CIDRNRelevancePolicy (spatial-hash interest management via GEOMETRY::CTSpatialHash)
 *    - DRN::CIDRNLockstepClient (deterministic tick/hash/snapshot over CSceneWorldFixed)
 *    - DRN::CIDRNLeadershipUser (authority/leader migration state transfer)
 */
class SCENEBRIDGEDRN_PUBLIC_CPP CSceneDrnBridge :
    public SCENE::ISceneReplicationBridge,
    public DRN::CIDRNRelevancePolicy,
    public DRN::CIDRNLockstepClient,
    public DRN::CIDRNLeadershipUser
{
    public:

    explicit CSceneDrnBridge( SCENE::CSceneWorld& world,
                              SCENE::CSceneWorldFixed* fixedWorld = GUCEF_NULL );
    virtual ~CSceneDrnBridge() GUCEF_VIRTUAL_OVERRIDE;

    /* Interest-management configuration */
    void SetInterestRadius( Float64 radiusMeters ) { m_interestRadius = radiusMeters; }
    void SetPeerObserverPosition( UInt32 peerId, Float64 x, Float64 y, Float64 z );
    void RebuildSpatialIndex( void );

    /* Delta packing/unpacking */
    bool PackDirtyDeltas( CORE::CDynamicBuffer& outBuffer );
    bool ApplyDeltas( const CORE::CDynamicBuffer& inBuffer );

    /* SCENE::ISceneReplicationBridge */
    virtual void ReceiveReplication( Float64 dt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendReplication( Float64 dt ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEntityDestroyed( SCENE::SEntityId entity ) GUCEF_VIRTUAL_OVERRIDE;

    /* DRN::CIDRNRelevancePolicy */
    virtual void GetRelevance( UInt32 peerId,
                               const GUCEF::vector< UInt32 >& keys,
                               DRN::TDRNRelevanceVector& relevance ) GUCEF_VIRTUAL_OVERRIDE;

    /* DRN::CIDRNLockstepClient */
    virtual bool BeginLockstepRun( const DRN::CDRNLockstepRunInfo& runInfo ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SimulateLockstepTick( const DRN::CDRNLockstepTurn& turn, UInt32 tickInTurn ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetLockstepStateHash( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SaveLockstepState( CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadLockstepState( const CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;

    /* DRN::CIDRNLeadershipUser */
    virtual CORE::CString GetLeadershipUserName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnLeadershipSuspended( DRN::CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteContribution( DRN::CDRNSession& session, DRN::CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipTaken( DRN::CDRNSession& session, const DRN::TDRNContributionVector& contributions ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReadyToLead( const DRN::CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteResume( DRN::CDRNSession& session, DRN::CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipResumed( DRN::CDRNSession& session, DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;

    bool IsLeaderSuspended( void ) const { return m_leaderSuspended; }
    bool IsLeaderReady( void ) const { return m_leaderReady; }
    UInt32 GetSendCount( void ) const { return m_sendCount; }
    UInt32 GetReceiveCount( void ) const { return m_receiveCount; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: observer coordinates per peer id for spatial relevance filtering
    struct SPeerObserver
    {
        UInt32 peerId;
        Float64 x;
        Float64 y;
        Float64 z;
    };

    SCENE::CSceneWorld& m_world;
    SCENE::CSceneWorldFixed* m_fixedWorld;
    GEOMETRY::CTSpatialHash< Float64, UInt32 > m_spatialHash;
    GUCEF::vector< SPeerObserver > m_observers;
    Float64 m_interestRadius;
    bool m_leaderSuspended;
    bool m_leaderReady;
    UInt32 m_sendCount;
    UInt32 m_receiveCount;
    CORE::CDynamicBuffer m_lastOutboundDelta;
};

SCENEBRIDGEDRN_PUBLIC_CPP bool SceneBridgeDrnModuleProbe( void );

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

#endif /* GUCEF_SCENEBRIDGEDRN_CSCENEDRNBRIDGE_H ? */
