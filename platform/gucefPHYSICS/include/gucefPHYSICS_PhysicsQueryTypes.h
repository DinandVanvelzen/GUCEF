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

#ifndef GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#define GUCEF_PHYSICS_PHYSICSQUERYTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTPOINT3D_H
#include "gucefMATH_CTPoint3D.h"
#define GUCEF_MATH_CTPOINT3D_H
#endif /* GUCEF_MATH_CTPOINT3D_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Flags controlling physics scene query behavior (design §12.1) */
enum EPhysicsQueryFlags
{
    PHYSICSQUERY_NONE                  = 0      ,
    PHYSICSQUERY_INCLUDE_SENSORS       = 1 << 0 ,
    PHYSICSQUERY_STATIC_ONLY           = 1 << 1 ,
    PHYSICSQUERY_DYNAMIC_ONLY          = 1 << 2 ,
    PHYSICSQUERY_BACKFACES             = 1 << 3 ,
    PHYSICSQUERY_IGNORE_STARTED_INSIDE = 1 << 4
};
typedef enum EPhysicsQueryFlags TPhysicsQueryFlags;

/*-------------------------------------------------------------------------*/

/** Optional per-candidate virtual filter callback for scene queries */
class GUCEF_PHYSICS_PUBLIC_CPP CTPhysicsQueryFilterCallback
{
    public:

    virtual ~CTPhysicsQueryFilterCallback() {}

    virtual bool ShouldAcceptCollider( const SPhysicsObjectId& bodyId,
                                       const SPhysicsObjectId& colliderId,
                                       UInt64 userId,
                                       UInt8 layer,
                                       bool isSensor ) const = 0;
};

/*-------------------------------------------------------------------------*/

/** Filter criteria passed to CTPhysicsSceneQueries operations (design §12.1) */
// GUCEF_STRUCT_JUSTIFIED: lightweight query filter POD passed by const reference
struct SPhysicsQueryFilter
{
    UInt64 layerMask;
    UInt32 group;
    SPhysicsObjectId excludeBody;
    UInt32 flags;
    const CTPhysicsQueryFilterCallback* callback;

    SPhysicsQueryFilter( void )
        : layerMask( ~static_cast< UInt64 >( 0 ) )
        , group( 0U )
        , excludeBody( SPhysicsObjectId::Invalid() )
        , flags( PHYSICSQUERY_NONE )
        , callback( GUCEF_NULL )
    {
    }

    static GUCEF_PHYSICS_FORCE_INLINE SPhysicsQueryFilter Default( void )
    {
        return SPhysicsQueryFilter();
    }
};

/*-------------------------------------------------------------------------*/

/** Result of a ray cast or closest-point scene query (design §12.1) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain value-type query hit record POD
struct SPhysicsRayHit
{
    SPhysicsObjectId bodyId;
    SPhysicsObjectId colliderId;
    UInt64 userId;
    T distance;
    MATH::CTPoint3D< TPosition > point;
    MATH::CTVector3D< T > normal;
    UInt32 subShapeIndex;
    UInt32 materialId;
    bool startedInside;

    SPhysicsRayHit( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , colliderId( SPhysicsObjectId::Invalid() )
        , userId( 0ULL )
        , distance( MATH::CTNumericTraits< T >::Zero() )
        , point()
        , normal()
        , subShapeIndex( 0U )
        , materialId( 0U )
        , startedInside( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Result of a swept shape cast query (design §12.1) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain value-type shape-cast hit record POD
struct SPhysicsShapeCastHit
{
    SPhysicsObjectId bodyId;
    SPhysicsObjectId colliderId;
    UInt64 userId;
    T fraction;
    T distance;
    MATH::CTPoint3D< TPosition > point;
    MATH::CTVector3D< T > normal;
    UInt32 subShapeIndex;
    UInt32 materialId;
    bool startedInside;

    SPhysicsShapeCastHit( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , colliderId( SPhysicsObjectId::Invalid() )
        , userId( 0ULL )
        , fraction( MATH::CTNumericTraits< T >::One() )
        , distance( MATH::CTNumericTraits< T >::Zero() )
        , point()
        , normal()
        , subShapeIndex( 0U )
        , materialId( 0U )
        , startedInside( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Result of a boolean overlap or bounds overlap query (design §12.1) */
// GUCEF_STRUCT_JUSTIFIED: plain value-type overlap hit record POD
struct SPhysicsOverlapHit
{
    SPhysicsObjectId bodyId;
    SPhysicsObjectId colliderId;
    UInt64 userId;
    UInt32 subShapeIndex;

    SPhysicsOverlapHit( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , colliderId( SPhysicsObjectId::Invalid() )
        , userId( 0ULL )
        , subShapeIndex( 0U )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Result of a CollideShape contact query (design §12.1, §13.3) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain value-type collide-shape contact record POD
struct SPhysicsCollideShapeHit
{
    SPhysicsObjectId bodyId;
    SPhysicsObjectId colliderId;
    UInt64 userId;
    MATH::CTPoint3D< TPosition > pointOnQuery;
    MATH::CTPoint3D< TPosition > pointOnTarget;
    MATH::CTVector3D< T > normal;       /**< points from target toward query shape */
    T penetrationDepth;                 /**< positive when overlapping, negative when separated */
    UInt32 subShapeIndex;
    UInt32 materialId;

    SPhysicsCollideShapeHit( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , colliderId( SPhysicsObjectId::Invalid() )
        , userId( 0ULL )
        , pointOnQuery()
        , pointOnTarget()
        , normal()
        , penetrationDepth( MATH::CTNumericTraits< T >::Zero() )
        , subShapeIndex( 0U )
        , materialId( 0U )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_PHYSICSQUERYTYPES_H ? */
