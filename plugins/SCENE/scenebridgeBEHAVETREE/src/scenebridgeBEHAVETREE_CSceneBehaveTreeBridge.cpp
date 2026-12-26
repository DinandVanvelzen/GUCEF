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

#include <math.h>

#include "gucefCORE_GenericPluginAPI.h"
#include "scenebridgeBEHAVETREE_CSceneBehaveTreeBridge.h"

namespace GUCEF {
namespace SCENEBRIDGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CGeometryPathfinderAdapter                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

CGeometryPathfinderAdapter::CGeometryPathfinderAdapter( void )
    : BEHAVETREE::CIPathfinder()
    , m_walkableMesh( GUCEF_NULL )
    , m_pathGrid( GUCEF_NULL )
    , m_filterConfigs()
{
}

CGeometryPathfinderAdapter::~CGeometryPathfinderAdapter()
{
}

void
CGeometryPathfinderAdapter::SetAreaMaskForFilter( const CORE::CString& filterClass, UInt32 areaMask )
{
    SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
    cfg.includeAreaMask = areaMask;
    m_filterConfigs[ filterClass ] = cfg;
}

UInt32
CGeometryPathfinderAdapter::ResolveAreaMask( const CORE::CString& filterClass ) const
{
    return ResolveFilterConfig( filterClass ).includeAreaMask;
}

void
CGeometryPathfinderAdapter::SetFilterConfig( const CORE::CString& filterClass, const SPathfinderFilterConfig& config )
{
    m_filterConfigs[ filterClass ] = config;
}

bool
CGeometryPathfinderAdapter::GetFilterConfig( const CORE::CString& filterClass, SPathfinderFilterConfig& outConfig ) const
{
    TFilterConfigMap::const_iterator it = m_filterConfigs.find( filterClass );
    if ( it != m_filterConfigs.end() )
    {
        outConfig = it->second;
        return true;
    }
    return false;
}

SPathfinderFilterConfig
CGeometryPathfinderAdapter::ResolveFilterConfig( const CORE::CString& filterClass ) const
{
    if ( !filterClass.IsNULLOrEmpty() )
    {
        TFilterConfigMap::const_iterator it = m_filterConfigs.find( filterClass );
        if ( it != m_filterConfigs.end() )
            return it->second;
    }
    return SPathfinderFilterConfig();
}

GEOMETRY::SWalkableQueryFilter
CGeometryPathfinderAdapter::ToWalkableFilter( const SPathfinderFilterConfig& cfg, bool allowPartial ) const
{
    GEOMETRY::SWalkableQueryFilter f;
    f.includeAreaMask = cfg.includeAreaMask;
    f.excludeAreaMask = cfg.excludeAreaMask;
    for ( UInt32 i = 0U; i < 32U; ++i )
        f.areaCostOverrides[ i ] = cfg.areaCostOverrides[ i ];
    f.nearestSearchRadius = cfg.nearestSearchRadius;
    f.verticalTolerance = cfg.verticalTolerance;
    f.maxExpandedPolys = cfg.maxExpandedNodes;
    f.allowPartialPath = allowPartial;
    return f;
}

GEOMETRY::SPathGridQuerySettings
CGeometryPathfinderAdapter::ToGridSettings( const SPathfinderFilterConfig& cfg, bool allowPartial ) const
{
    GEOMETRY::SPathGridQuerySettings qs;
    qs.allowedAreaMask = cfg.includeAreaMask;
    qs.excludedAreaMask = cfg.excludeAreaMask;
    for ( UInt32 i = 0U; i < 32U; ++i )
        qs.areaCostOverrides[ i ] = cfg.areaCostOverrides[ i ];
    qs.minClearanceCells = cfg.minClearanceCells;
    qs.maxExpansions = cfg.maxExpandedNodes;
    qs.allowPartialPath = allowPartial;
    return qs;
}

bool
CGeometryPathfinderAdapter::FindPath( const MATH::TFloat32Vector3D& from,
                                      const MATH::TFloat32Vector3D& to,
                                      const CORE::CString& filterClass,
                                      bool allowPartialPath,
                                      GUCEF::vector< MATH::TFloat32Vector3D >& outWaypoints,
                                      bool& outIsPartial ) const
{
    outWaypoints.clear();
    outIsPartial = false;
    const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );

    if ( GUCEF_NULL != m_walkableMesh )
    {
        GEOMETRY::SWalkablePathResult res;
        if ( !m_walkableMesh->FindPath( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                        MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                        res,
                                        ToWalkableFilter( cfg, allowPartialPath ) ) )
            return false;
        outWaypoints.reserve( res.waypoints.size() );
        for ( size_t i = 0U; i < res.waypoints.size(); ++i )
            outWaypoints.push_back( MATH::TFloat32Vector3D( res.waypoints[ i ].x, res.waypoints[ i ].y, res.waypoints[ i ].z ) );
        outIsPartial = res.isPartial;
        return !outWaypoints.empty();
    }

    if ( GUCEF_NULL != m_pathGrid )
    {
        GEOMETRY::SPathGridResult res;
        if ( !m_pathGrid->FindPathThetaStar( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                             MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                             res,
                                             ToGridSettings( cfg, allowPartialPath ) ) )
            return false;
        outWaypoints.reserve( res.waypoints.size() );
        for ( size_t i = 0U; i < res.waypoints.size(); ++i )
            outWaypoints.push_back( MATH::TFloat32Vector3D( res.waypoints[ i ].x, res.waypoints[ i ].y, res.waypoints[ i ].z ) );
        outIsPartial = res.isPartial;
        return !outWaypoints.empty();
    }

    return false;
}

bool
CGeometryPathfinderAdapter::FindDetailedPath( const MATH::TFloat32Vector3D& from,
                                              const MATH::TFloat32Vector3D& to,
                                              const CORE::CString& filterClass,
                                              bool allowPartialPath,
                                              GUCEF::vector< BEHAVETREE::SBehavePathWaypoint >& outWaypoints,
                                              bool& outIsPartial ) const
{
    outWaypoints.clear();
    outIsPartial = false;
    const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );

    if ( GUCEF_NULL != m_walkableMesh )
    {
        GEOMETRY::SWalkablePathResult res;
        if ( !m_walkableMesh->FindPath( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                        MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                        res,
                                        ToWalkableFilter( cfg, allowPartialPath ) ) )
            return false;
        outWaypoints.reserve( res.detailedWaypoints.size() );
        for ( size_t i = 0U; i < res.detailedWaypoints.size(); ++i )
        {
            const GEOMETRY::SWalkablePathWaypoint& src = res.detailedWaypoints[ i ];
            BEHAVETREE::SBehavePathWaypoint dst;
            dst.position = MATH::TFloat32Vector3D( src.position.x, src.position.y, src.position.z );
            dst.isOffMeshLinkStart = src.isOffMeshLinkStart;
            dst.isOffMeshLinkEnd = src.isOffMeshLinkEnd;
            dst.offMeshLinkId = src.offMeshLinkId;
            dst.offMeshUserTag = src.offMeshUserTag;
            dst.areaFlags = src.areaFlags;
            outWaypoints.push_back( dst );
        }
        outIsPartial = res.isPartial;
        return !outWaypoints.empty();
    }

    return BEHAVETREE::CIPathfinder::FindDetailedPath( from, to, filterClass, allowPartialPath, outWaypoints, outIsPartial );
}

bool
CGeometryPathfinderAdapter::ProjectPoint( const MATH::TFloat32Vector3D& point,
                                          const CORE::CString& filterClass,
                                          MATH::TFloat32Vector3D& outProjected ) const
{
    const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
    if ( GUCEF_NULL != m_walkableMesh )
    {
        MATH::TFloat32Point3D nearest;
        UInt32 polyIdx = 0U;
        if ( !m_walkableMesh->FindNearestPoint( MATH::TFloat32Point3D( point.x, point.y, point.z ),
                                                ToWalkableFilter( cfg, false ),
                                                nearest,
                                                polyIdx ) )
            return false;
        outProjected = MATH::TFloat32Vector3D( nearest.x, nearest.y, nearest.z );
        return true;
    }

    if ( GUCEF_NULL != m_pathGrid )
    {
        Int32 cx = 0, cz = 0;
        if ( !m_pathGrid->WorldToCell( point.x, point.z, cx, cz ) )
            return false;
        if ( !m_pathGrid->IsCellWalkable( cx, cz, cfg.includeAreaMask, cfg.excludeAreaMask ) )
            return false;
        const MATH::TFloat32Point3D center = m_pathGrid->CellToWorldCenter( cx, cz );
        outProjected = MATH::TFloat32Vector3D( center.x, center.y, center.z );
        return true;
    }

    return false;
}

bool
CGeometryPathfinderAdapter::PathExists( const MATH::TFloat32Vector3D& from,
                                        const MATH::TFloat32Vector3D& to,
                                        const CORE::CString& filterClass ) const
{
    Float32 len = 0.0f;
    return PathLength( from, to, filterClass, len );
}

bool
CGeometryPathfinderAdapter::PathLength( const MATH::TFloat32Vector3D& from,
                                        const MATH::TFloat32Vector3D& to,
                                        const CORE::CString& filterClass,
                                        Float32& outLength ) const
{
    outLength = 0.0f;
    const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
    if ( GUCEF_NULL != m_walkableMesh )
    {
        GEOMETRY::SWalkablePathResult res;
        if ( !m_walkableMesh->FindPath( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                        MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                        res,
                                        ToWalkableFilter( cfg, false ) ) )
            return false;
        outLength = res.totalLength;
        return true;
    }

    if ( GUCEF_NULL != m_pathGrid )
    {
        GEOMETRY::SPathGridResult res;
        if ( !m_pathGrid->FindPathAStar( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                         MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                         res,
                                         ToGridSettings( cfg, false ) ) )
            return false;
        outLength = res.totalCost * m_pathGrid->GetCellSize();
        return true;
    }

    return false;
}

bool
CGeometryPathfinderAdapter::HasLineOfSight( const MATH::TFloat32Vector3D& from,
                                            const MATH::TFloat32Vector3D& to,
                                            const CORE::CString& filterClass ) const
{
    const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
    if ( GUCEF_NULL != m_walkableMesh )
    {
        Float32 hitFrac = 0.0f;
        MATH::TFloat32Point3D hitPos;
        UInt32 hitPoly = 0U;
        return !m_walkableMesh->Raycast2D( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                           MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                           hitFrac,
                                           hitPos,
                                           hitPoly,
                                           ToWalkableFilter( cfg, false ) );
    }

    if ( GUCEF_NULL != m_pathGrid )
    {
        Int32 x0 = 0, z0 = 0, x1 = 0, z1 = 0;
        if ( !m_pathGrid->WorldToCell( from.x, from.z, x0, z0 ) ||
             !m_pathGrid->WorldToCell( to.x, to.z, x1, z1 ) )
            return false;
        return m_pathGrid->HasGridLineOfSight( x0, z0, x1, z1, cfg.includeAreaMask );
    }

    return true;
}

bool
CGeometryPathfinderAdapter::FindRandomReachablePoint( const MATH::TFloat32Vector3D& origin,
                                                      Float32 radius,
                                                      const CORE::CString& filterClass,
                                                      MATH::CRandomStream& rng,
                                                      MATH::TFloat32Vector3D& outPoint ) const
{
    if ( GUCEF_NULL != m_walkableMesh )
    {
        const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
        MATH::TFloat32Point3D pt;
        UInt32 polyIdx = 0U;
        if ( !m_walkableMesh->FindRandomReachablePointInRadius(
                MATH::TFloat32Point3D( origin.x, origin.y, origin.z ),
                radius,
                rng,
                pt,
                polyIdx,
                ToWalkableFilter( cfg, false ) ) )
            return false;
        outPoint = MATH::TFloat32Vector3D( pt.x, pt.y, pt.z );
        return true;
    }
    return false;
}

bool
CGeometryPathfinderAdapter::GetDistanceToWall( const MATH::TFloat32Vector3D& point,
                                               Float32 maxRadius,
                                               const CORE::CString& filterClass,
                                               Float32& outDistance,
                                               MATH::TFloat32Vector3D& outHitPos ) const
{
    if ( GUCEF_NULL != m_walkableMesh )
    {
        const SPathfinderFilterConfig cfg = ResolveFilterConfig( filterClass );
        MATH::TFloat32Point3D hp, hn;
        if ( !m_walkableMesh->GetDistanceToWall(
                MATH::TFloat32Point3D( point.x, point.y, point.z ),
                maxRadius,
                outDistance,
                hp,
                hn,
                ToWalkableFilter( cfg, false ) ) )
            return false;
        outHitPos = MATH::TFloat32Vector3D( hp.x, hp.y, hp.z );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSceneEnvQueryWorld                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneEnvQueryWorld::CSceneEnvQueryWorld( const SCENE::CSceneWorld& world,
                                          const BEHAVETREE::CIPathfinder* pathfinder,
                                          const GEOMETRY::CTRayCaster< Float32 >* rayCaster )
    : BEHAVETREE::CIEnvQueryWorld()
    , m_world( world )
    , m_pathfinder( pathfinder )
    , m_rayCaster( rayCaster )
{
}

CSceneEnvQueryWorld::~CSceneEnvQueryWorld()
{
}

bool
CSceneEnvQueryWorld::Trace( const MATH::TFloat32Vector3D& from,
                            const MATH::TFloat32Vector3D& to,
                            const CORE::CDataNode& ) const
{
    if ( GUCEF_NULL != m_rayCaster )
    {
        return m_rayCaster->HasLineOfSight( MATH::TFloat32Point3D( from.x, from.y, from.z ),
                                            MATH::TFloat32Point3D( to.x, to.y, to.z ),
                                            0xFFFFFFFFU,
                                            GUCEF_NULL );
    }
    if ( GUCEF_NULL != m_pathfinder )
        return m_pathfinder->HasLineOfSight( from, to, CORE::CString::Empty );
    return true;
}

bool
CSceneEnvQueryWorld::PathExists( const MATH::TFloat32Vector3D& from,
                                 const MATH::TFloat32Vector3D& to ) const
{
    if ( GUCEF_NULL == m_pathfinder )
        return false;
    return m_pathfinder->PathExists( from, to, CORE::CString::Empty );
}

bool
CSceneEnvQueryWorld::PathLength( const MATH::TFloat32Vector3D& from,
                                 const MATH::TFloat32Vector3D& to,
                                 Float32& length ) const
{
    if ( GUCEF_NULL == m_pathfinder )
        return false;
    return m_pathfinder->PathLength( from, to, CORE::CString::Empty, length );
}

bool
CSceneEnvQueryWorld::GetObjectsOfClass( const CORE::CString& className,
                                        BEHAVETREE::TEnvQueryItemVector& items ) const
{
    GUCEF::vector< SCENE::SEntityId > alive;
    m_world.GetAliveEntities( alive );
    for ( size_t i = 0U; i < alive.size(); ++i )
    {
        const SCENE::SEntityId id = alive[ i ];
        const SCENE::SNameTagComponent* nt = m_world.GetComponent< SCENE::SNameTagComponent >( id, "NameTag" );
        if ( GUCEF_NULL == nt )
            continue;

        if ( nt->tag == className || nt->name == className )
        {
            const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( id.index );
            BEHAVETREE::CEnvQueryItem item;
            item.SetLocation( MATH::TFloat32Vector3D(
                static_cast< Float32 >( td.worldPos.x ),
                static_cast< Float32 >( td.worldPos.y ),
                static_cast< Float32 >( td.worldPos.z ) ) );
            item.SetObjectId( CSceneBehaveTreeBridge::PackEntityId( id ) );
            items.push_back( item );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSceneBehaveTreeBridge                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneBehaveTreeBridge::CSceneBehaveTreeBridge( SCENE::CSceneWorld& world )
    : SCENE::ISceneSystem()
    , BEHAVETREE::CIObjectLocationProvider()
    , m_world( world )
    , m_pathfinder()
    , m_mutableWalkableMesh( GUCEF_NULL )
    , m_mutablePathGrid( GUCEF_NULL )
    , m_eqsWorld( world, &m_pathfinder, GUCEF_NULL )
    , m_crowd()
    , m_bindings()
    , m_obstacleBindings()
    , m_modifierBindings()
{
    m_crowd.SetObjectLocationProvider( this );
}

CSceneBehaveTreeBridge::~CSceneBehaveTreeBridge()
{
    while ( !m_bindings.empty() )
        DestroyBindingAt( m_bindings.size() - 1U );
    for ( size_t i = 0U; i < m_obstacleBindings.size(); ++i )
        RemoveObstacleCarve( m_obstacleBindings[ i ] );
    m_obstacleBindings.clear();
    for ( size_t i = 0U; i < m_modifierBindings.size(); ++i )
        RemoveModifierVolume( m_modifierBindings[ i ] );
    m_modifierBindings.clear();
}

UInt64
CSceneBehaveTreeBridge::PackEntityId( SCENE::SEntityId id )
{
    return ( static_cast< UInt64 >( id.generation ) << 32 ) | static_cast< UInt64 >( id.index );
}

SCENE::SEntityId
CSceneBehaveTreeBridge::UnpackEntityId( UInt64 packed )
{
    SCENE::SEntityId id;
    id.index = static_cast< UInt32 >( packed & 0xFFFFFFFFULL );
    id.generation = static_cast< UInt32 >( ( packed >> 32 ) & 0xFFFFFFFFULL );
    return id;
}

void
CSceneBehaveTreeBridge::SetWalkableMesh( const GEOMETRY::CWalkableMesh* mesh )
{
    m_pathfinder.SetWalkableMesh( mesh );
}

void
CSceneBehaveTreeBridge::SetMutableWalkableMesh( GEOMETRY::CWalkableMesh* mesh )
{
    m_mutableWalkableMesh = mesh;
    m_pathfinder.SetWalkableMesh( mesh );
}

void
CSceneBehaveTreeBridge::SetPathGrid( const GEOMETRY::CPathGrid2D* grid )
{
    m_pathfinder.SetPathGrid( grid );
}

void
CSceneBehaveTreeBridge::SetMutablePathGrid( GEOMETRY::CPathGrid2D* grid )
{
    m_mutablePathGrid = grid;
    m_pathfinder.SetPathGrid( grid );
}

void
CSceneBehaveTreeBridge::SetRayCaster( const GEOMETRY::CTRayCaster< Float32 >* rayCaster )
{
    m_eqsWorld.SetRayCaster( rayCaster );
}

Int32
CSceneBehaveTreeBridge::FindBindingIndex( SCENE::SEntityId entity ) const
{
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        if ( m_bindings[ i ].entity == entity )
            return static_cast< Int32 >( i );
    }
    return -1;
}

void
CSceneBehaveTreeBridge::DestroyBindingAt( size_t index )
{
    SAgentBinding& b = m_bindings[ index ];
    if ( GUCEF_NULL != b.tree )
    {
        GUCEF_DELETE b.tree;
        b.tree = GUCEF_NULL;
    }
    if ( GUCEF_NULL != b.adapter )
    {
        GUCEF_DELETE b.adapter;
        b.adapter = GUCEF_NULL;
    }
    if ( b.crowdAgentId != 0U )
    {
        m_crowd.RemoveAgent( b.crowdAgentId );
        b.crowdAgentId = 0U;
    }
    m_bindings.erase( m_bindings.begin() + static_cast< ptrdiff_t >( index ) );
}

void
CSceneBehaveTreeBridge::ApplyObstacleCarve( SObstacleBinding& ob, const MATH::TFloat32Vector3D& pos )
{
    RemoveObstacleCarve( ob );
    if ( ob.carveWalkableMesh && GUCEF_NULL != m_mutableWalkableMesh )
        ob.meshObstacleId = m_mutableWalkableMesh->AddObstacleCylinder( MATH::TFloat32Point3D( pos.x, pos.y, pos.z ), ob.radius, ob.halfHeight );
    if ( ob.carveWalkableMesh && GUCEF_NULL != m_mutablePathGrid )
        ob.gridObstacleId = m_mutablePathGrid->AddDynamicObstacleCircle( pos.x, pos.z, ob.radius );
    if ( ob.addCrowdObstacle )
        ob.crowdObstacleId = m_crowd.AddCircleObstacle( pos, ob.radius );
    ob.lastSyncedPos = pos;
}

void
CSceneBehaveTreeBridge::RemoveObstacleCarve( SObstacleBinding& ob )
{
    if ( ob.meshObstacleId != 0U && GUCEF_NULL != m_mutableWalkableMesh )
    {
        m_mutableWalkableMesh->RemoveObstacle( ob.meshObstacleId );
        ob.meshObstacleId = 0U;
    }
    if ( ob.gridObstacleId != 0U && GUCEF_NULL != m_mutablePathGrid )
    {
        m_mutablePathGrid->RemoveDynamicObstacle( ob.gridObstacleId );
        ob.gridObstacleId = 0U;
    }
    if ( ob.crowdObstacleId != 0U )
    {
        m_crowd.RemoveObstacle( ob.crowdObstacleId );
        ob.crowdObstacleId = 0U;
    }
}

void
CSceneBehaveTreeBridge::ApplyModifierVolume( SModifierBinding& mb, const MATH::TFloat32Vector3D& pos )
{
    RemoveModifierVolume( mb );
    if ( GUCEF_NULL != m_mutableWalkableMesh )
    {
        const MATH::TFloat32Point3D minPt( pos.x - mb.halfExtents.x, pos.y - mb.halfExtents.y, pos.z - mb.halfExtents.z );
        const MATH::TFloat32Point3D maxPt( pos.x + mb.halfExtents.x, pos.y + mb.halfExtents.y, pos.z + mb.halfExtents.z );
        mb.modifierId = m_mutableWalkableMesh->AddAreaModifierBox( minPt, maxPt, mb.areaFlagsOverride, mb.costMultiplierOverride );
    }
    mb.lastSyncedPos = pos;
}

void
CSceneBehaveTreeBridge::RemoveModifierVolume( SModifierBinding& mb )
{
    if ( mb.modifierId != 0U && GUCEF_NULL != m_mutableWalkableMesh )
    {
        m_mutableWalkableMesh->RemoveAreaModifier( mb.modifierId );
        mb.modifierId = 0U;
    }
}

bool
CSceneBehaveTreeBridge::RegisterDynamicObstacleEntity( SCENE::SEntityId entity,
                                                       Float32 radius,
                                                       Float32 halfHeight,
                                                       bool carveWalkableMesh,
                                                       bool addCrowdObstacle )
{
    if ( !m_world.IsAlive( entity ) || !( radius > 0.0f ) )
        return false;
    UnregisterDynamicObstacleEntity( entity );

    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( entity.index );
    const MATH::TFloat32Vector3D pos(
        static_cast< Float32 >( td.worldPos.x ),
        static_cast< Float32 >( td.worldPos.y ),
        static_cast< Float32 >( td.worldPos.z ) );

    SObstacleBinding ob;
    ob.entity = entity;
    ob.radius = radius;
    ob.halfHeight = halfHeight;
    ob.carveWalkableMesh = carveWalkableMesh;
    ob.addCrowdObstacle = addCrowdObstacle;
    ob.meshObstacleId = 0U;
    ob.gridObstacleId = 0U;
    ob.crowdObstacleId = 0U;
    ApplyObstacleCarve( ob, pos );
    m_obstacleBindings.push_back( ob );
    return true;
}

bool
CSceneBehaveTreeBridge::UnregisterDynamicObstacleEntity( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_obstacleBindings.size(); ++i )
    {
        if ( m_obstacleBindings[ i ].entity == entity )
        {
            RemoveObstacleCarve( m_obstacleBindings[ i ] );
            m_obstacleBindings.erase( m_obstacleBindings.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

bool
CSceneBehaveTreeBridge::RegisterAreaModifierEntity( SCENE::SEntityId entity,
                                                    const MATH::TFloat32Point3D& halfExtents,
                                                    UInt32 areaFlagsOverride,
                                                    Float32 costMultiplierOverride )
{
    if ( !m_world.IsAlive( entity ) )
        return false;
    UnregisterAreaModifierEntity( entity );

    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( entity.index );
    const MATH::TFloat32Vector3D pos(
        static_cast< Float32 >( td.worldPos.x ),
        static_cast< Float32 >( td.worldPos.y ),
        static_cast< Float32 >( td.worldPos.z ) );

    SModifierBinding mb;
    mb.entity = entity;
    mb.halfExtents = halfExtents;
    mb.areaFlagsOverride = areaFlagsOverride;
    mb.costMultiplierOverride = costMultiplierOverride;
    mb.modifierId = 0U;
    ApplyModifierVolume( mb, pos );
    m_modifierBindings.push_back( mb );
    return true;
}

bool
CSceneBehaveTreeBridge::UnregisterAreaModifierEntity( SCENE::SEntityId entity )
{
    for ( size_t i = 0U; i < m_modifierBindings.size(); ++i )
    {
        if ( m_modifierBindings[ i ].entity == entity )
        {
            RemoveModifierVolume( m_modifierBindings[ i ] );
            m_modifierBindings.erase( m_modifierBindings.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

UInt32
CSceneBehaveTreeBridge::RegisterCrowdAgent( SCENE::SEntityId entity,
                                            const BEHAVETREE::SBehaveCrowdAgentConfig& config )
{
    if ( !m_world.IsAlive( entity ) )
        return 0U;

    const Int32 existing = FindBindingIndex( entity );
    if ( existing >= 0 )
    {
        m_crowd.SetAgentConfig( m_bindings[ existing ].crowdAgentId, config );
        return m_bindings[ existing ].crowdAgentId;
    }

    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( entity.index );
    const MATH::TFloat32Vector3D pos(
        static_cast< Float32 >( td.worldPos.x ),
        static_cast< Float32 >( td.worldPos.y ),
        static_cast< Float32 >( td.worldPos.z ) );

    SAgentBinding binding;
    binding.entity = entity;
    binding.crowdAgentId = m_crowd.AddAgent( pos, config );
    binding.adapter = GUCEF_NEW BEHAVETREE::CBehaveCrowdAgentAdapter( &m_crowd, binding.crowdAgentId, &m_pathfinder, this );
    binding.tree = GUCEF_NULL;
    m_bindings.push_back( binding );
    return binding.crowdAgentId;
}

bool
CSceneBehaveTreeBridge::AttachBehaviorTree( SCENE::SEntityId entity,
                                            const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr& definition,
                                            BEHAVETREE::CBlackboard& blackboard,
                                            BEHAVETREE::CBehaveTaskRegistry& taskRegistry,
                                            const BEHAVETREE::CBehaviorTreeRegistry* treeRegistry,
                                            UInt64 randomSeed,
                                            const BEHAVETREE::SBehaveCrowdAgentConfig& config )
{
    if ( !m_world.IsAlive( entity ) || definition.IsNULL() )
        return false;

    if ( FindBindingIndex( entity ) < 0 )
    {
        if ( 0U == RegisterCrowdAgent( entity, config ) )
            return false;
    }

    const Int32 idx = FindBindingIndex( entity );
    if ( idx < 0 )
        return false;

    SAgentBinding& b = m_bindings[ idx ];
    if ( GUCEF_NULL != b.tree )
    {
        GUCEF_DELETE b.tree;
        b.tree = GUCEF_NULL;
    }
    b.tree = GUCEF_NEW BEHAVETREE::CBehaviorTreeInstance( definition, blackboard, *b.adapter, taskRegistry, treeRegistry, randomSeed );
    return true;
}

bool
CSceneBehaveTreeBridge::StartEntityMove( SCENE::SEntityId entity,
                                         const BEHAVETREE::CBehaveMoveRequest& request,
                                         BEHAVETREE::CBehaveMoveHandle& outHandle )
{
    const Int32 idx = FindBindingIndex( entity );
    if ( idx < 0 )
        return false;
    return m_crowd.StartMove( m_bindings[ idx ].crowdAgentId, request, &m_pathfinder, outHandle );
}

BEHAVETREE::TBehaveMoveStatus
CSceneBehaveTreeBridge::GetEntityMoveStatus( SCENE::SEntityId entity,
                                             const BEHAVETREE::CBehaveMoveHandle& handle ) const
{
    const Int32 idx = FindBindingIndex( entity );
    if ( idx < 0 )
        return BEHAVETREE::BEHAVEMOVESTATUS_FAILED;
    return m_crowd.GetMoveStatus( m_bindings[ idx ].crowdAgentId, handle );
}

void
CSceneBehaveTreeBridge::AbortEntityMove( SCENE::SEntityId entity, const BEHAVETREE::CBehaveMoveHandle& handle )
{
    const Int32 idx = FindBindingIndex( entity );
    if ( idx >= 0 )
        m_crowd.AbortMove( m_bindings[ idx ].crowdAgentId, handle );
}

void
CSceneBehaveTreeBridge::OnEntityDestroyed( SCENE::SEntityId entity )
{
    const Int32 idx = FindBindingIndex( entity );
    if ( idx >= 0 )
        DestroyBindingAt( static_cast< size_t >( idx ) );
    UnregisterDynamicObstacleEntity( entity );
    UnregisterAreaModifierEntity( entity );
}

bool
CSceneBehaveTreeBridge::GetLocationOf( UInt64 objectId, MATH::TFloat32Vector3D& location ) const
{
    const SCENE::SEntityId id = UnpackEntityId( objectId );
    if ( !id.IsValid() || !m_world.IsAlive( id ) )
        return false;
    const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( id.index );
    location = MATH::TFloat32Vector3D(
        static_cast< Float32 >( td.worldPos.x ),
        static_cast< Float32 >( td.worldPos.y ),
        static_cast< Float32 >( td.worldPos.z ) );
    return true;
}

bool
CSceneBehaveTreeBridge::GetRadiusOf( UInt64 objectId, Float32& outRadius ) const
{
    const SCENE::SEntityId id = UnpackEntityId( objectId );
    if ( !id.IsValid() || !m_world.IsAlive( id ) )
        return false;

    const Int32 idx = FindBindingIndex( id );
    if ( idx >= 0 )
    {
        BEHAVETREE::SBehaveCrowdAgentConfig cfg;
        if ( m_crowd.GetAgentConfig( m_bindings[ idx ].crowdAgentId, cfg ) )
        {
            outRadius = cfg.radius;
            return true;
        }
    }
    for ( size_t i = 0U; i < m_obstacleBindings.size(); ++i )
    {
        if ( m_obstacleBindings[ i ].entity == id )
        {
            outRadius = m_obstacleBindings[ i ].radius;
            return true;
        }
    }
    return false;
}

void
CSceneBehaveTreeBridge::Execute( Float64 dt )
{
    const Float32 fdt = static_cast< Float32 >( dt );

    /* Sync scene-tracked dynamic obstacle entities */
    for ( size_t i = m_obstacleBindings.size(); i > 0U; --i )
    {
        const size_t idx = i - 1U;
        SObstacleBinding& ob = m_obstacleBindings[ idx ];
        if ( !m_world.IsAlive( ob.entity ) )
        {
            RemoveObstacleCarve( ob );
            m_obstacleBindings.erase( m_obstacleBindings.begin() + static_cast< ptrdiff_t >( idx ) );
            continue;
        }
        const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( ob.entity.index );
        const MATH::TFloat32Vector3D pos(
            static_cast< Float32 >( td.worldPos.x ),
            static_cast< Float32 >( td.worldPos.y ),
            static_cast< Float32 >( td.worldPos.z ) );
        const Float32 dx = pos.x - ob.lastSyncedPos.x;
        const Float32 dy = pos.y - ob.lastSyncedPos.y;
        const Float32 dz = pos.z - ob.lastSyncedPos.z;
        if ( dx * dx + dy * dy + dz * dz > 0.0025f )
        {
            if ( ob.carveWalkableMesh )
                ApplyObstacleCarve( ob, pos );
            else if ( ob.addCrowdObstacle && ob.crowdObstacleId != 0U )
            {
                m_crowd.UpdateCircleObstacle( ob.crowdObstacleId, pos, ob.radius );
                ob.lastSyncedPos = pos;
            }
        }
    }

    /* Sync scene-tracked dynamic area modifier entities */
    for ( size_t i = m_modifierBindings.size(); i > 0U; --i )
    {
        const size_t idx = i - 1U;
        SModifierBinding& mb = m_modifierBindings[ idx ];
        if ( !m_world.IsAlive( mb.entity ) )
        {
            RemoveModifierVolume( mb );
            m_modifierBindings.erase( m_modifierBindings.begin() + static_cast< ptrdiff_t >( idx ) );
            continue;
        }
        const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( mb.entity.index );
        const MATH::TFloat32Vector3D pos(
            static_cast< Float32 >( td.worldPos.x ),
            static_cast< Float32 >( td.worldPos.y ),
            static_cast< Float32 >( td.worldPos.z ) );
        const Float32 dx = pos.x - mb.lastSyncedPos.x;
        const Float32 dy = pos.y - mb.lastSyncedPos.y;
        const Float32 dz = pos.z - mb.lastSyncedPos.z;
        if ( dx * dx + dy * dy + dz * dz > 0.0025f )
            ApplyModifierVolume( mb, pos );
    }

    /* Prune destroyed entities and sync scene positions into crowd */
    for ( size_t i = m_bindings.size(); i > 0U; --i )
    {
        const size_t idx = i - 1U;
        if ( !m_world.IsAlive( m_bindings[ idx ].entity ) )
        {
            DestroyBindingAt( idx );
            continue;
        }
        const SCENE::CSceneWorld::TTransformData& td = m_world.GetTransforms().GetTransform( m_bindings[ idx ].entity.index );
        m_crowd.SetAgentPosition( m_bindings[ idx ].crowdAgentId,
                                  MATH::TFloat32Vector3D( static_cast< Float32 >( td.worldPos.x ),
                                                          static_cast< Float32 >( td.worldPos.y ),
                                                          static_cast< Float32 >( td.worldPos.z ) ) );
    }

    /* Tick attached Behavior Trees */
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        if ( GUCEF_NULL != m_bindings[ i ].tree )
            m_bindings[ i ].tree->Update( fdt );
    }

    /* Step ORCA crowd simulation & path followers */
    m_crowd.Step( fdt, &m_pathfinder );

    /* Write updated positions, facing rotations, & velocities back into scene world */
    for ( size_t i = 0U; i < m_bindings.size(); ++i )
    {
        const SAgentBinding& b = m_bindings[ i ];
        MATH::TFloat32Vector3D pos;
        MATH::TFloat32Vector3D vel;
        if ( m_crowd.GetAgentPosition( b.crowdAgentId, pos ) )
            m_world.SetLocalPosition( b.entity, SCENE::CSceneWorld::TPos3( pos.x, pos.y, pos.z ) );

        BEHAVETREE::SBehaveCrowdAgentConfig cfg;
        if ( m_crowd.GetAgentConfig( b.crowdAgentId, cfg ) && cfg.updateRotation )
        {
            Float32 yaw = 0.0f;
            if ( m_crowd.GetAgentYawRadians( b.crowdAgentId, yaw ) )
            {
                const MATH::CTQuaternion< Float32 > q = MATH::CTQuaternion< Float32 >::FromAxisAngle(
                    MATH::CTDirectionVector3D< Float32 >::UnitY(),
                    MATH::CTRadian< Float32 >( yaw ) );
                m_world.SetLocalRotation( b.entity, q );
            }
        }

        if ( m_crowd.GetAgentVelocity( b.crowdAgentId, vel ) )
        {
            SCENE::SVelocityComponent* vc = m_world.AddOrGetComponent< SCENE::SVelocityComponent >( b.entity, "Velocity" );
            if ( GUCEF_NULL != vc )
            {
                vc->linear[ 0 ] = vel.x;
                vc->linear[ 1 ] = vel.y;
                vc->linear[ 2 ] = vel.z;
            }
        }
    }

    m_world.PropagateTransforms();
}

bool
SceneBridgeBehaveTreeModuleProbe( void )
{
    return true;
}

} /* namespace SCENEBRIDGE */
} /* namespace GUCEF */

extern "C" {

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP GUCEF::CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( GUCEF::CORE::UInt32, const char** ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return 1;
}

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
}

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP void GUCEF_PLUGIN_CALLSPEC_PREFIX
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

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

SCENEBRIDGEBEHAVETREE_PUBLIC_CPP const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{
    return "gucefSCENE bridge plugin binding scene entities to gucefBEHAVETREE and gucefGEOMETRY pathfinding";
}

} /* extern "C" */
