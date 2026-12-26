/*
 *  scenebridgeBEHAVETREE: GUCEF scene bridge plugin for gucefBEHAVETREE & gucefGEOMETRY pathfinding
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

#ifndef GUCEF_SCENEBRIDGEBEHAVETREE_CSCENEBEHAVETREEBRIDGE_H
#define GUCEF_SCENEBRIDGEBEHAVETREE_CSCENEBEHAVETREEBRIDGE_H

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#ifndef GUCEF_GEOMETRY_H
#include "gucefGEOMETRY.h"
#define GUCEF_GEOMETRY_H
#endif /* GUCEF_GEOMETRY_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H
#include "scenebridgeBEHAVETREE_macros.h"
#define GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H
#endif /* GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H ? */

namespace GUCEF {
namespace SCENEBRIDGE {

// GUCEF_STRUCT_JUSTIFIED: rich navigation filter config mapping filterClass names to GEOMETRY query filters
struct SPathfinderFilterConfig
{
    UInt32 includeAreaMask;
    UInt32 excludeAreaMask;
    Float32 areaCostOverrides[ 32 ];
    UInt32 minClearanceCells;
    Float32 nearestSearchRadius;
    Float32 verticalTolerance;
    UInt32 maxExpandedNodes;

    SPathfinderFilterConfig( void )
        : includeAreaMask( 0xFFFFFFFFU )
        , excludeAreaMask( 0U )
        , minClearanceCells( 0U )
        , nearestSearchRadius( 50.0f )
        , verticalTolerance( 2.5f )
        , maxExpandedNodes( 0U )
    {
        for ( UInt32 i = 0U; i < 32U; ++i )
            areaCostOverrides[ i ] = 1.0f;
    }

    void SetAreaCost( UInt32 areaBitIndex, Float32 cost )
    {
        if ( areaBitIndex < 32U )
            areaCostOverrides[ areaBitIndex ] = cost > 0.001f ? cost : 0.001f;
    }
};

/**
 *  Adapts GEOMETRY::CWalkableMesh (preferred) or GEOMETRY::CPathGrid2D to BEHAVETREE::CIPathfinder.
 */
class SCENEBRIDGEBEHAVETREE_PUBLIC_CPP CGeometryPathfinderAdapter : public BEHAVETREE::CIPathfinder
{
    public:

    CGeometryPathfinderAdapter( void );
    virtual ~CGeometryPathfinderAdapter() GUCEF_VIRTUAL_OVERRIDE;

    void SetWalkableMesh( const GEOMETRY::CWalkableMesh* mesh ) { m_walkableMesh = mesh; }
    const GEOMETRY::CWalkableMesh* GetWalkableMesh( void ) const { return m_walkableMesh; }

    void SetPathGrid( const GEOMETRY::CPathGrid2D* grid ) { m_pathGrid = grid; }
    const GEOMETRY::CPathGrid2D* GetPathGrid( void ) const { return m_pathGrid; }

    void SetAreaMaskForFilter( const CORE::CString& filterClass, UInt32 areaMask );
    UInt32 ResolveAreaMask( const CORE::CString& filterClass ) const;

    void SetFilterConfig( const CORE::CString& filterClass, const SPathfinderFilterConfig& config );
    bool GetFilterConfig( const CORE::CString& filterClass, SPathfinderFilterConfig& outConfig ) const;
    SPathfinderFilterConfig ResolveFilterConfig( const CORE::CString& filterClass ) const;

    virtual bool FindPath( const MATH::TFloat32Vector3D& from,
                           const MATH::TFloat32Vector3D& to,
                           const CORE::CString& filterClass,
                           bool allowPartialPath,
                           GUCEF::vector< MATH::TFloat32Vector3D >& outWaypoints,
                           bool& outIsPartial ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindDetailedPath( const MATH::TFloat32Vector3D& from,
                                   const MATH::TFloat32Vector3D& to,
                                   const CORE::CString& filterClass,
                                   bool allowPartialPath,
                                   GUCEF::vector< BEHAVETREE::SBehavePathWaypoint >& outWaypoints,
                                   bool& outIsPartial ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ProjectPoint( const MATH::TFloat32Vector3D& point,
                               const CORE::CString& filterClass,
                               MATH::TFloat32Vector3D& outProjected ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PathExists( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to,
                             const CORE::CString& filterClass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PathLength( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to,
                             const CORE::CString& filterClass,
                             Float32& outLength ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasLineOfSight( const MATH::TFloat32Vector3D& from,
                                 const MATH::TFloat32Vector3D& to,
                                 const CORE::CString& filterClass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindRandomReachablePoint( const MATH::TFloat32Vector3D& origin,
                                           Float32 radius,
                                           const CORE::CString& filterClass,
                                           MATH::CRandomStream& rng,
                                           MATH::TFloat32Vector3D& outPoint ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetDistanceToWall( const MATH::TFloat32Vector3D& point,
                                    Float32 maxRadius,
                                    const CORE::CString& filterClass,
                                    Float32& outDistance,
                                    MATH::TFloat32Vector3D& outHitPos ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    GEOMETRY::SWalkableQueryFilter ToWalkableFilter( const SPathfinderFilterConfig& cfg, bool allowPartial ) const;
    GEOMETRY::SPathGridQuerySettings ToGridSettings( const SPathfinderFilterConfig& cfg, bool allowPartial ) const;

    typedef GUCEF::map< CORE::CString, SPathfinderFilterConfig > TFilterConfigMap;

    const GEOMETRY::CWalkableMesh* m_walkableMesh;
    const GEOMETRY::CPathGrid2D* m_pathGrid;
    TFilterConfigMap m_filterConfigs;
};

/*-------------------------------------------------------------------------*/

/**
 *  Implements BEHAVETREE::CIEnvQueryWorld over a SCENE::CSceneWorld,
 *  an optional BEHAVETREE::CIPathfinder, and an optional GEOMETRY::CTRayCaster.
 */
class SCENEBRIDGEBEHAVETREE_PUBLIC_CPP CSceneEnvQueryWorld : public BEHAVETREE::CIEnvQueryWorld
{
    public:

    CSceneEnvQueryWorld( const SCENE::CSceneWorld& world,
                         const BEHAVETREE::CIPathfinder* pathfinder = GUCEF_NULL,
                         const GEOMETRY::CTRayCaster< Float32 >* rayCaster = GUCEF_NULL );
    virtual ~CSceneEnvQueryWorld() GUCEF_VIRTUAL_OVERRIDE;

    void SetPathfinder( const BEHAVETREE::CIPathfinder* pathfinder ) { m_pathfinder = pathfinder; }
    void SetRayCaster( const GEOMETRY::CTRayCaster< Float32 >* rayCaster ) { m_rayCaster = rayCaster; }

    virtual bool Trace( const MATH::TFloat32Vector3D& from,
                        const MATH::TFloat32Vector3D& to,
                        const CORE::CDataNode& parameters ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PathExists( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PathLength( const MATH::TFloat32Vector3D& from,
                             const MATH::TFloat32Vector3D& to,
                             Float32& length ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetObjectsOfClass( const CORE::CString& className,
                                    BEHAVETREE::TEnvQueryItemVector& items ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    const SCENE::CSceneWorld& m_world;
    const BEHAVETREE::CIPathfinder* m_pathfinder;
    const GEOMETRY::CTRayCaster< Float32 >* m_rayCaster;
};

/*-------------------------------------------------------------------------*/

/**
 *  Leaf SCENE::ISceneSystem running in SCENEPHASE_FIXED_GAMEPLAY that binds
 *  gucefSCENE entities to gucefBEHAVETREE Behavior Trees, EQS, ORCA crowd avoidance,
 *  facing-yaw rotation sync, scene-tracked dynamic obstacles & area modifier volumes,
 *  and gucefGEOMETRY CWalkableMesh / CPathGrid2D pathfinding.
 */
class SCENEBRIDGEBEHAVETREE_PUBLIC_CPP CSceneBehaveTreeBridge
    : public SCENE::ISceneSystem
    , public BEHAVETREE::CIObjectLocationProvider
{
    public:

    explicit CSceneBehaveTreeBridge( SCENE::CSceneWorld& world );
    virtual ~CSceneBehaveTreeBridge() GUCEF_VIRTUAL_OVERRIDE;

    static UInt64 PackEntityId( SCENE::SEntityId id );
    static SCENE::SEntityId UnpackEntityId( UInt64 packed );

    void SetWalkableMesh( const GEOMETRY::CWalkableMesh* mesh );
    void SetMutableWalkableMesh( GEOMETRY::CWalkableMesh* mesh );
    void SetPathGrid( const GEOMETRY::CPathGrid2D* grid );
    void SetMutablePathGrid( GEOMETRY::CPathGrid2D* grid );
    void SetRayCaster( const GEOMETRY::CTRayCaster< Float32 >* rayCaster );

    BEHAVETREE::CBehaveCrowdManager& GetCrowdManager( void ) { return m_crowd; }
    const BEHAVETREE::CBehaveCrowdManager& GetCrowdManager( void ) const { return m_crowd; }

    CGeometryPathfinderAdapter& GetPathfinder( void ) { return m_pathfinder; }
    const CGeometryPathfinderAdapter& GetPathfinder( void ) const { return m_pathfinder; }

    CSceneEnvQueryWorld& GetEnvQueryWorld( void ) { return m_eqsWorld; }
    const CSceneEnvQueryWorld& GetEnvQueryWorld( void ) const { return m_eqsWorld; }

    UInt32 RegisterCrowdAgent( SCENE::SEntityId entity,
                               const BEHAVETREE::SBehaveCrowdAgentConfig& config = BEHAVETREE::SBehaveCrowdAgentConfig() );

    bool AttachBehaviorTree( SCENE::SEntityId entity,
                             const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr& definition,
                             BEHAVETREE::CBlackboard& blackboard,
                             BEHAVETREE::CBehaveTaskRegistry& taskRegistry,
                             const BEHAVETREE::CBehaviorTreeRegistry* treeRegistry = GUCEF_NULL,
                             UInt64 randomSeed = 1ULL,
                             const BEHAVETREE::SBehaveCrowdAgentConfig& config = BEHAVETREE::SBehaveCrowdAgentConfig() );

    /** Scene-tracked dynamic obstacle binding (NavMeshObstacle equivalent) */
    bool RegisterDynamicObstacleEntity( SCENE::SEntityId entity,
                                        Float32 radius,
                                        Float32 halfHeight = 1.0f,
                                        bool carveWalkableMesh = true,
                                        bool addCrowdObstacle = true );
    bool UnregisterDynamicObstacleEntity( SCENE::SEntityId entity );
    UInt32 GetDynamicObstacleEntityCount( void ) const { return static_cast< UInt32 >( m_obstacleBindings.size() ); }

    /** Scene-tracked dynamic area/cost modifier volume (NavMeshModifierVolume / ANavModifierVolume equivalent) */
    bool RegisterAreaModifierEntity( SCENE::SEntityId entity,
                                     const MATH::TFloat32Point3D& halfExtents,
                                     UInt32 areaFlagsOverride,
                                     Float32 costMultiplierOverride );
    bool UnregisterAreaModifierEntity( SCENE::SEntityId entity );
    UInt32 GetAreaModifierEntityCount( void ) const { return static_cast< UInt32 >( m_modifierBindings.size() ); }

    bool StartEntityMove( SCENE::SEntityId entity,
                          const BEHAVETREE::CBehaveMoveRequest& request,
                          BEHAVETREE::CBehaveMoveHandle& outHandle );
    BEHAVETREE::TBehaveMoveStatus GetEntityMoveStatus( SCENE::SEntityId entity,
                                                       const BEHAVETREE::CBehaveMoveHandle& handle ) const;
    void AbortEntityMove( SCENE::SEntityId entity, const BEHAVETREE::CBehaveMoveHandle& handle );

    void OnEntityDestroyed( SCENE::SEntityId entity );

    UInt32 GetAgentBindingCount( void ) const { return static_cast< UInt32 >( m_bindings.size() ); }

    virtual bool GetLocationOf( UInt64 objectId, MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetRadiusOf( UInt64 objectId, Float32& outRadius ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetSystemName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "scenebridgeBEHAVETREE"; }
    virtual SCENE::TSceneTickPhase GetPhase( void ) const GUCEF_VIRTUAL_OVERRIDE { return SCENE::SCENEPHASE_FIXED_GAMEPLAY; }
    virtual void Execute( Float64 dt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    // GUCEF_STRUCT_JUSTIFIED: binds one scene entity to its crowd slot and optional BT instance
    struct SAgentBinding
    {
        SCENE::SEntityId entity;
        UInt32 crowdAgentId;
        BEHAVETREE::CBehaveCrowdAgentAdapter* adapter;
        BEHAVETREE::CBehaviorTreeInstance* tree;

        SAgentBinding( void )
            : entity( SCENE::SEntityId::Invalid() )
            , crowdAgentId( 0U )
            , adapter( GUCEF_NULL )
            , tree( GUCEF_NULL )
        {
        }
    };

    // GUCEF_STRUCT_JUSTIFIED: tracks a scene entity carving NavMesh / PathGrid / ORCA obstacle
    struct SObstacleBinding
    {
        SCENE::SEntityId entity;
        Float32 radius;
        Float32 halfHeight;
        bool carveWalkableMesh;
        bool addCrowdObstacle;
        MATH::TFloat32Vector3D lastSyncedPos;
        UInt32 meshObstacleId;
        UInt32 gridObstacleId;
        UInt32 crowdObstacleId;
    };

    // GUCEF_STRUCT_JUSTIFIED: tracks a scene entity driving a dynamic area/cost modifier volume
    struct SModifierBinding
    {
        SCENE::SEntityId entity;
        MATH::TFloat32Point3D halfExtents;
        UInt32 areaFlagsOverride;
        Float32 costMultiplierOverride;
        MATH::TFloat32Vector3D lastSyncedPos;
        UInt32 modifierId;
    };

    CSceneBehaveTreeBridge( const CSceneBehaveTreeBridge& src );
    CSceneBehaveTreeBridge& operator=( const CSceneBehaveTreeBridge& src );

    Int32 FindBindingIndex( SCENE::SEntityId entity ) const;
    void DestroyBindingAt( size_t index );
    void ApplyObstacleCarve( SObstacleBinding& ob, const MATH::TFloat32Vector3D& pos );
    void RemoveObstacleCarve( SObstacleBinding& ob );
    void ApplyModifierVolume( SModifierBinding& mb, const MATH::TFloat32Vector3D& pos );
    void RemoveModifierVolume( SModifierBinding& mb );

    SCENE::CSceneWorld& m_world;
    CGeometryPathfinderAdapter m_pathfinder;
    GEOMETRY::CWalkableMesh* m_mutableWalkableMesh;
    GEOMETRY::CPathGrid2D* m_mutablePathGrid;
    CSceneEnvQueryWorld m_eqsWorld;
    BEHAVETREE::CBehaveCrowdManager m_crowd;
    GUCEF::vector< SAgentBinding > m_bindings;
    GUCEF::vector< SObstacleBinding > m_obstacleBindings;
    GUCEF::vector< SModifierBinding > m_modifierBindings;
};

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP bool SceneBridgeBehaveTreeModuleProbe( void );

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

#endif /* GUCEF_SCENEBRIDGEBEHAVETREE_CSCENEBEHAVETREEBRIDGE_H ? */
