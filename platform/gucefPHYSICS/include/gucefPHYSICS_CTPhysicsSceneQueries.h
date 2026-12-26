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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H
#define GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#include "gucefPHYSICS_PhysicsQueryTypes.h"
#define GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#endif /* GUCEF_PHYSICS_PHYSICSQUERYTYPES_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#include "gucefPHYSICS_CTPhysicsShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Read-only deterministic scene query facade over a CTPhysicsWorld's broadphase
 *  trees (design §12.1). Safe for concurrent const calls while no step or mutation runs.
 *  Results are ordered deterministically by distance then colliderId.index (ties by subShapeIndex).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsSceneQueries
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef MATH::CTPoint3D< TPosition > TPosPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef GEOMETRY::CTRay3D< TPosition > TRay;
    typedef GEOMETRY::CTAxisAlignedBox3D< TPosition > TAabbPos;
    typedef SPhysicsRayHit< T, TPosition > TRayHit;
    typedef SPhysicsShapeCastHit< T, TPosition > TShapeCastHit;
    typedef SPhysicsCollideShapeHit< T, TPosition > TCollideShapeHit;

    explicit CTPhysicsSceneQueries( const TWorld* world = GUCEF_NULL );
    CTPhysicsSceneQueries( const CTPhysicsSceneQueries& src );
    ~CTPhysicsSceneQueries();

    CTPhysicsSceneQueries& operator=( const CTPhysicsSceneQueries& src );

    bool IsValid( void ) const { return GUCEF_NULL != m_world; }

    /** Nearest ray hit within maxDistance */
    bool RayCast( const TRay& ray,
                  const T& maxDistance,
                  const SPhysicsQueryFilter& filter,
                  TRayHit& hit ) const;

    /** True if any eligible collider is intersected within maxDistance */
    bool RayCastAny( const TRay& ray,
                     const T& maxDistance,
                     const SPhysicsQueryFilter& filter ) const;

    /** All ray hits sorted by (distance, colliderId.index, subShapeIndex) */
    UInt32 RayCastAll( const TRay& ray,
                       const T& maxDistance,
                       const SPhysicsQueryFilter& filter,
                       GUCEF::vector< TRayHit >& hits ) const;

    /** Nearest swept-shape cast hit along translation */
    bool ShapeCast( const CTPhysicsShape< T >& shape,
                    const TTransform& start,
                    const TVector3& translation,
                    const SPhysicsQueryFilter& filter,
                    TShapeCastHit& hit ) const;

    /** All colliders overlapping shape at pose, sorted by colliderId.index */
    UInt32 Overlap( const CTPhysicsShape< T >& shape,
                    const TTransform& pose,
                    const SPhysicsQueryFilter& filter,
                    GUCEF::vector< SPhysicsOverlapHit >& hits ) const;

    /** All colliders whose fat bounds overlap bounds, sorted by colliderId.index */
    UInt32 OverlapBounds( const TAabbPos& bounds,
                          const SPhysicsQueryFilter& filter,
                          GUCEF::vector< SPhysicsOverlapHit >& hits ) const;

    /** Contact query returning manifold hits within maxSeparation (used by character controller & placement checks) */
    UInt32 CollideShape( const CTPhysicsShape< T >& shape,
                         const TTransform& pose,
                         const T& maxSeparation,
                         const SPhysicsQueryFilter& filter,
                         GUCEF::vector< TCollideShapeHit >& hits ) const;

    /** Nearest point across all eligible colliders within maxDistance */
    bool ClosestPoint( const TPosPoint3& point,
                       const T& maxDistance,
                       const SPhysicsQueryFilter& filter,
                       TRayHit& hit ) const;

    /** Parallel-capable batch ray cast through the world's executor */
    void RayCastBatch( const TRay* rays,
                       UInt32 count,
                       const T& maxDistance,
                       const SPhysicsQueryFilter& filter,
                       TRayHit* hits,
                       bool* hitFlags ) const;

    /** Zero-allocation bounds visitor over filtered colliders */
    template < typename TVisitor >
    void QueryBounds( const TAabbPos& bounds,
                      const SPhysicsQueryFilter& filter,
                      TVisitor& visitor ) const
    {
        GUCEF::vector< SPhysicsOverlapHit > matches;
        const UInt32 count = OverlapBounds( bounds, filter, matches );
        for ( UInt32 i = 0; i < count; ++i )
        {
            if ( !visitor( matches[ i ] ) )
                break;
        }
    }

    private:

    class CRayBatchChunkBody : public CIPhysicsParallelExecutor::CBody
    {
        public:

        CRayBatchChunkBody( const CTPhysicsSceneQueries& queries,
                            const TRay* rays,
                            UInt32 count,
                            const T& maxDistance,
                            const SPhysicsQueryFilter& filter,
                            TRayHit* hits,
                            bool* hitFlags,
                            UInt32 blockSize );
        virtual ~CRayBatchChunkBody() GUCEF_VIRTUAL_OVERRIDE;
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        const CTPhysicsSceneQueries& m_queries;
        const TRay* m_rays;
        UInt32 m_count;
        T m_maxDistance;
        const SPhysicsQueryFilter& m_filter;
        TRayHit* m_hits;
        bool* m_hitFlags;
        UInt32 m_blockSize;
    };

    UInt32 ComputeTreeMask( const SPhysicsQueryFilter& filter ) const;
    bool ResolveProxyData( UInt32 proxyKey,
                           const SPhysicsQueryFilter& filter,
                           const CTPhysicsShape< T >*& outShape,
                           TTransform& outWorldTransform,
                           SPhysicsObjectId& outBodyId,
                           SPhysicsObjectId& outColliderId,
                           UInt64& outUserId,
                           UInt32& outMaterialId ) const;

    static void SortRayHits( GUCEF::vector< TRayHit >& hits );
    static void SortOverlapHits( GUCEF::vector< SPhysicsOverlapHit >& hits );
    static void SortCollideHits( GUCEF::vector< TCollideShapeHit >& hits );
    static TAabbPos ComputeWorldBoundsForShape( const CTPhysicsShape< T >& shape, const TTransform& pose );

    const TWorld* m_world;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneQueries< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSCENEQUERIES_H ? */
