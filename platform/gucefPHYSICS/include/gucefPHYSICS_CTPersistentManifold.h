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

#ifndef GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H
#define GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H
#include "gucefGEOMETRY_CTContactManifold.h"
#define GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H
#endif /* GUCEF_GEOMETRY_CTCONTACTMANIFOLD_H ? */

#ifndef GUCEF_GEOMETRY_CTGJK_H
#include "gucefGEOMETRY_CTGjk.h"
#define GUCEF_GEOMETRY_CTGJK_H
#endif /* GUCEF_GEOMETRY_CTGJK_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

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
 *  Persistent contact manifold between two colliders A and B (design §6.6).
 *  Retains up to 4 points with collider-local anchors, feature ids, signed separation
 *  (negative = overlap, positive = speculative gap), cached solver impulses, and
 *  a GJK warm-start cache.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPersistentManifold
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTPoint3D< T > TPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef GEOMETRY::CTContactManifold< T > TSingleShotManifold;
    typedef GEOMETRY::SGjkCache< T > TGjkCache;

    enum { MaxPoints = 4 };

    // GUCEF_STRUCT_JUSTIFIED: fixed-size persistent manifold point POD holding local anchors, separation, feature id, and warm-start impulses
    struct SManifoldPoint
    {
        TPoint3 localAnchorA;
        TPoint3 localAnchorB;
        T separation;
        UInt32 featureId;
        T normalImpulse;
        T tangentImpulse1;
        T tangentImpulse2;
        T rollingImpulse;
        bool persisted;

        SManifoldPoint( void )
            : localAnchorA()
            , localAnchorB()
            , separation( TMathTraits::Zero() )
            , featureId( 0 )
            , normalImpulse( TMathTraits::Zero() )
            , tangentImpulse1( TMathTraits::Zero() )
            , tangentImpulse2( TMathTraits::Zero() )
            , rollingImpulse( TMathTraits::Zero() )
            , persisted( false )
        {
        }
    };

    TVector3 m_normal;
    TVector3 m_localNormalA;
    UInt32 m_pointCount;
    SManifoldPoint m_points[ MaxPoints ];
    TGjkCache m_gjkCache;

    CTPersistentManifold( void );
    CTPersistentManifold( const CTPersistentManifold& src );
    ~CTPersistentManifold();

    CTPersistentManifold& operator=( const CTPersistentManifold& src );

    void Clear( void );
    void ResetPoints( void );

    UInt32 GetPointCount( void ) const { return m_pointCount; }
    bool IsTouching( void ) const;
    T GetMaxPenetration( void ) const;

    /**
     *  Replaces the manifold with a freshly computed single-shot manifold expressed in collider A's
     *  local frame, matching prior points by exact non-zero featureId first and then by anchor
     *  proximity within linearSlop on both colliders to carry warm-start impulses forward.
     *  Points whose separation exceeds speculativeDistance are discarded.
     */
    void UpdateFromSingleShot( const TSingleShotManifold& freshInAFrame,
                               const TTransform3& transformBInA,
                               const TQuat& rotAWorld,
                               const T& linearSlop,
                               const T& speculativeDistance );

    void HashState( CPhysicsStateHasher& hasher ) const;
    void WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const;
    bool ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset );
    static UInt32 GetSerializedByteSize( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPersistentManifold< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPersistentManifold< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPersistentManifold< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H ? */
