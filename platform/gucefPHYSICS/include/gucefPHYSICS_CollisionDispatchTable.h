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

#ifndef GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H
#define GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H
#include "gucefGEOMETRY_CTContactManifold.h"
#define GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H
#endif /* GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H ? */

#ifndef GUCEF_GEOMETRY_CTEPA_H
#include "gucefGEOMETRY_CTEpa.h"
#define GUCEF_GEOMETRY_CTEPA_H
#endif /* GUCEF_GEOMETRY_CTEPA_H ? */

#ifndef GUCEF_GEOMETRY_TIMEOFIMPACT_H
#include "gucefGEOMETRY_TimeOfImpact.h"
#define GUCEF_GEOMETRY_TIMEOFIMPACT_H
#endif /* GUCEF_GEOMETRY_TIMEOFIMPACT_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#include "gucefPHYSICS_CTPhysicsShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Constant-initialised [shapeTypeA][shapeTypeB] narrowphase dispatch table
 *  per numeric kind (design §6.6). No RTTI, no dynamic initialisation.
 *
 *  All output manifolds are expressed in collider A's local frame with normal
 *  pointing from A towards B (moving B along normal * depth separates them).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTCollisionDispatchTable
{
    public:

    typedef T TValue;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef GEOMETRY::CTContactManifold< T > TManifold;
    typedef GEOMETRY::SGjkCache< T > TGjkCache;
    typedef GEOMETRY::CTEpa< T > TEpa;

    typedef bool ( *TCollideFn )( const CTPhysicsShape< T >& shapeA,
                                  const CTPhysicsShape< T >& shapeB,
                                  const TTransform3& transformBInA,
                                  const T& speculativeDistance,
                                  TGjkCache* gjkCache,
                                  TEpa& epaWorkspace,
                                  bool sensorOnly,
                                  TManifold& outManifold,
                                  UInt32 recursionDepth );

    enum { MaxRecursionDepth = 8 };

    /** False for UNKNOWN and unsupported concave-concave pairs (filtered at pair creation) */
    static bool CanCollideShapeTypes( TPhysicsShapeType a, TPhysicsShapeType b );

    /**
     *  Computes the contact manifold (or overlap test when sensorOnly is true) between
     *  shapeA at the origin and shapeB at transformBInA. Returns true when touching/overlapping.
     */
    static bool Collide( const CTPhysicsShape< T >& shapeA,
                         const CTPhysicsShape< T >& shapeB,
                         const TTransform3& transformBInA,
                         const T& speculativeDistance,
                         TGjkCache* gjkCache,
                         TEpa& epaWorkspace,
                         bool sensorOnly,
                         TManifold& outManifold,
                         UInt32 recursionDepth = 0 );

    /**
     *  Computes time of impact in [0, 1] for shapeA moving by motionA against shapeB
     *  moving by motionB (both expressed in a shared local frame, design §6.10).
     *  outOutwardNormalA always points FROM shapeB TOWARD shapeA.
     *  Returns true for TOISTATE_HIT, TOISTATE_OVERLAPPING, and TOISTATE_NOT_CONVERGED.
     */
    static bool ComputeTimeOfImpact( const CTPhysicsShape< T >& shapeA,
                                     const GEOMETRY::CTMotion3D< T >& motionA,
                                     const T& uniformScaleA,
                                     const CTPhysicsShape< T >& shapeB,
                                     const GEOMETRY::CTMotion3D< T >& motionB,
                                     const T& uniformScaleB,
                                     const T& targetDistance,
                                     GEOMETRY::TTimeOfImpactState& outState,
                                     T& outToi,
                                     MATH::CTVector3D< T >& outOutwardNormalA,
                                     MATH::CTPoint3D< T >& outPointOnB,
                                     UInt32 recursionDepth = 0 );

    /**
     *  Casts a ray in shape-local space (unit direction, length <= maxDistance).
     *  Supports all 12 shape types for Float32, Float64 and TFixed32_32.
     */
    static bool RayCastShape( const CTPhysicsShape< T >& shape,
                              const MATH::CTPoint3D< T >& localOrigin,
                              const MATH::CTVector3D< T >& localUnitDir,
                              const T& maxDistance,
                              bool hitBackfaces,
                              bool ignoreStartedInside,
                              T& outDistance,
                              MATH::CTPoint3D< T >& outPoint,
                              MATH::CTVector3D< T >& outNormal,
                              UInt32& outSubShapeIndex,
                              bool& outStartedInside,
                              UInt32 recursionDepth = 0 );

    /**
     *  Finds the closest point on shape to localPoint in shape-local space.
     *  Returns distance 0 when localPoint lies inside a solid shape.
     */
    static bool ClosestPointOnShape( const CTPhysicsShape< T >& shape,
                                     const MATH::CTPoint3D< T >& localPoint,
                                     MATH::CTPoint3D< T >& outClosestPoint,
                                     MATH::CTVector3D< T >& outNormal,
                                     T& outDistance,
                                     UInt32& outSubShapeIndex,
                                     UInt32 recursionDepth = 0 );

    private:

    static bool RayHitsAabbSlab( const GEOMETRY::CTAxisAlignedBox3D< T >& box,
                                 const MATH::CTPoint3D< T >& origin,
                                 const MATH::CTVector3D< T >& dir,
                                 const T& maxDistance );
    static bool RayCastTriangleLocal( const MATH::CTPoint3D< T >& a,
                                      const MATH::CTPoint3D< T >& b,
                                      const MATH::CTPoint3D< T >& c,
                                      const MATH::CTPoint3D< T >& origin,
                                      const MATH::CTVector3D< T >& dir,
                                      const T& maxDistance,
                                      bool hitBackfaces,
                                      T& outDistance,
                                      MATH::CTPoint3D< T >& outPoint,
                                      MATH::CTVector3D< T >& outNormal );
    static MATH::CTPoint3D< T > ClosestPointOnTriangleLocal( const MATH::CTPoint3D< T >& p,
                                                             const MATH::CTPoint3D< T >& a,
                                                             const MATH::CTPoint3D< T >& b,
                                                             const MATH::CTPoint3D< T >& c );
    static T PointAabbSqDist( const MATH::CTPoint3D< T >& p, const GEOMETRY::CTAxisAlignedBox3D< T >& box );

    static bool IsConvexShapeType( TPhysicsShapeType type );

    static const TCollideFn s_table[ PHYSICSSHAPE_COUNT ][ PHYSICSSHAPE_COUNT ];

    static bool CollideUnsupported( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideSwapped( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideSphereSphere( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideSphereCapsule( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideCapsuleCapsule( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideSphereBox( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideBoxBox( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideConvexConvex( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideConvexPlane( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideMeshConvex( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideHeightFieldConvex( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideCompoundAny( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideMutableCompoundAny( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
    static bool CollideDecoratedAny( const CTPhysicsShape< T >& a, const CTPhysicsShape< T >& b, const TTransform3& bInA, const T& spec, TGjkCache* cache, TEpa& epa, bool sensorOnly, TManifold& out, UInt32 depth );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCollisionDispatchTable< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCollisionDispatchTable< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCollisionDispatchTable< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_COLLISIONDISPATCHTABLE_H ? */
