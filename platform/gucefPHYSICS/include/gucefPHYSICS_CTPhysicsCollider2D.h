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

#ifndef GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H
#define GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_CTVECTOR2D_H
#include "gucefMATH_CTVector2D.h"
#define GUCEF_MATH_CTVECTOR2D_H
#endif /* GUCEF_MATH_CTVECTOR2D_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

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

enum EPhysicsShape2DType
{
    PHYSICSSHAPE2D_CIRCLE = 0 ,
    PHYSICSSHAPE2D_CAPSULE    ,
    PHYSICSSHAPE2D_BOX        ,
    PHYSICSSHAPE2D_POLYGON    ,
    PHYSICSSHAPE2D_SEGMENT    ,
    PHYSICSSHAPE2D_CHAIN
};
typedef enum EPhysicsShape2DType TPhysicsShape2DType;

enum EPhysicsCollider2DFlags
{
    PHYSICSCOLLIDER2D_NONE               = 0 ,
    PHYSICSCOLLIDER2D_SENSOR             = 1 << 0 ,
    PHYSICSCOLLIDER2D_ONE_WAY            = 1 << 1 ,
    PHYSICSCOLLIDER2D_USE_GHOST_VERTICES = 1 << 2
};
typedef UInt32 TPhysicsCollider2DFlags;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  2D collider descriptor supporting circle, capsule, box, convex polygon
 *  (inline up to 8 vertices), segment (with optional ghost vertices), chain
 *  (smooth active-edge sliding), sensors, and one-way platforms (design §26.1).
 */
template < typename T >
class CTPhysicsCollider2D
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector2D< T > TVector2;

    static const UInt32 MaxInlinePolygonVertices = 8U;

    TPhysicsShape2DType m_type;
    T m_radius;
    TVector2 m_halfExtents;
    T m_capsuleHalfHeight;
    TVector2 m_vertices[ MaxInlinePolygonVertices ];
    UInt32 m_vertexCount;
    TVector2 m_p0;
    TVector2 m_p1;
    TVector2 m_ghostPrev;
    TVector2 m_ghostNext;
    GUCEF::vector< TVector2 > m_chainVertices;
    bool m_chainClosed;

    TVector2 m_localOffset;
    T m_localAngle;
    TVector2 m_oneWayNormal;
    TPhysicsCollider2DFlags m_flags;
    T m_friction;
    T m_restitution;
    T m_density;
    UInt64 m_layerMask;

    CTPhysicsCollider2D( void )
        : m_type( PHYSICSSHAPE2D_CIRCLE )
        , m_radius( TKind::FromFloat64( 0.5 ) )
        , m_halfExtents( TKind::FromFloat64( 0.5 ), TKind::FromFloat64( 0.5 ) )
        , m_capsuleHalfHeight( TKind::FromFloat64( 0.5 ) )
        , m_vertexCount( 0U )
        , m_p0( TKind::FromFloat64( -1.0 ), TMathTraits::Zero() )
        , m_p1( TKind::FromFloat64( 1.0 ), TMathTraits::Zero() )
        , m_ghostPrev()
        , m_ghostNext()
        , m_chainVertices()
        , m_chainClosed( false )
        , m_localOffset()
        , m_localAngle( TMathTraits::Zero() )
        , m_oneWayNormal( TMathTraits::Zero(), TMathTraits::One() )
        , m_flags( PHYSICSCOLLIDER2D_NONE )
        , m_friction( TKind::FromFloat64( 0.3 ) )
        , m_restitution( TMathTraits::Zero() )
        , m_density( TMathTraits::One() )
        , m_layerMask( 0xFFFFFFFFFFFFFFFFULL )
    {
    }

    static CTPhysicsCollider2D Circle( const T& radius )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_CIRCLE;
        c.m_radius = radius;
        return c;
    }

    static CTPhysicsCollider2D Capsule( const T& radius, const T& halfHeight )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_CAPSULE;
        c.m_radius = radius;
        c.m_capsuleHalfHeight = halfHeight;
        return c;
    }

    static CTPhysicsCollider2D Box( const T& hx, const T& hy )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_BOX;
        c.m_halfExtents = TVector2( hx, hy );
        c.m_vertexCount = 4U;
        c.m_vertices[ 0 ] = TVector2( -hx, -hy );
        c.m_vertices[ 1 ] = TVector2(  hx, -hy );
        c.m_vertices[ 2 ] = TVector2(  hx,  hy );
        c.m_vertices[ 3 ] = TVector2( -hx,  hy );
        return c;
    }

    static CTPhysicsCollider2D Polygon( const TVector2* verts, UInt32 count )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_POLYGON;
        const UInt32 n = ( count > MaxInlinePolygonVertices ) ? MaxInlinePolygonVertices : count;
        c.m_vertexCount = n;
        for ( UInt32 i = 0U; i < n; ++i )
            c.m_vertices[ i ] = verts[ i ];
        return c;
    }

    static CTPhysicsCollider2D Segment( const TVector2& p0, const TVector2& p1 )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_SEGMENT;
        c.m_p0 = p0;
        c.m_p1 = p1;
        return c;
    }

    static CTPhysicsCollider2D Chain( const GUCEF::vector< TVector2 >& verts, bool closed )
    {
        CTPhysicsCollider2D c;
        c.m_type = PHYSICSSHAPE2D_CHAIN;
        c.m_chainVertices = verts;
        c.m_chainClosed = closed;
        return c;
    }

    T GetBoundingRadius( void ) const
    {
        if ( PHYSICSSHAPE2D_CIRCLE == m_type )
            return m_radius;
        if ( PHYSICSSHAPE2D_CAPSULE == m_type )
            return m_radius + m_capsuleHalfHeight;
        if ( PHYSICSSHAPE2D_BOX == m_type )
            return m_halfExtents.GetLength();
        if ( PHYSICSSHAPE2D_POLYGON == m_type )
        {
            T maxSq = TMathTraits::Zero();
            for ( UInt32 i = 0U; i < m_vertexCount; ++i )
            {
                const T sq = m_vertices[ i ].GetSquaredLength();
                if ( sq > maxSq )
                    maxSq = sq;
            }
            return TMathTraits::Sqrt( maxSq );
        }
        return TKind::FromFloat64( 0.5 );
    }

    void ComputeMassAndInertia( const T& density, T& outMass, T& outInertia ) const
    {
        const T zero = TMathTraits::Zero();
        const T one = TMathTraits::One();
        const T two = TMathTraits::FromInt32( 2 );
        const T pi = TKind::FromFloat64( 3.14159265358979323846 );
        const T d = ( density > zero ) ? density : one;
        if ( PHYSICSSHAPE2D_CIRCLE == m_type )
        {
            const T r2 = m_radius * m_radius;
            outMass = d * pi * r2;
            outInertia = outMass * r2 / two;
        }
        else if ( PHYSICSSHAPE2D_CAPSULE == m_type )
        {
            const T r2 = m_radius * m_radius;
            const T h = m_capsuleHalfHeight * two;
            outMass = d * ( pi * r2 + two * m_radius * h );
            outInertia = outMass * ( r2 + h * h / TMathTraits::FromInt32( 6 ) ) / two;
        }
        else if ( PHYSICSSHAPE2D_BOX == m_type )
        {
            const T w = m_halfExtents.x * two;
            const T h = m_halfExtents.y * two;
            outMass = d * w * h;
            outInertia = outMass * ( w * w + h * h ) / TMathTraits::FromInt32( 12 );
        }
        else if ( PHYSICSSHAPE2D_POLYGON == m_type && m_vertexCount >= 3U )
        {
            T area2 = zero;
            for ( UInt32 i = 0U; i < m_vertexCount; ++i )
            {
                const TVector2& a = m_vertices[ i ];
                const TVector2& b = m_vertices[ ( i + 1U ) % m_vertexCount ];
                area2 += a.x * b.y - b.x * a.y;
            }
            const T area = ( area2 < zero ? -area2 : area2 ) / two;
            const T rad = GetBoundingRadius();
            outMass = d * ( ( area > TKind::FromFloat64( 1e-4 ) ) ? area : one );
            outInertia = outMass * rad * rad / two;
        }
        else
        {
            outMass = zero;
            outInertia = zero;
        }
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

#endif /* GUCEF_PHYSICS_CTPHYSICSCOLLIDER2D_H ? */
