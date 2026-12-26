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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsBuoyancyBody.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBuoyancyBody< T, TPosition >::CTPhysicsBuoyancyBody( void )
    : m_fluidDensity( CTPhysicsKindTraits< T >::FromFloat64( 1000.0 ) )
    , m_airDensity( CTPhysicsKindTraits< T >::FromFloat64( 1.225 ) )
    , m_linearHydroDrag( CTPhysicsKindTraits< T >::FromFloat64( 2.0 ) )
    , m_angularHydroDrag( CTPhysicsKindTraits< T >::FromFloat64( 1.0 ) )
    , m_pontoons()
    , m_triangles()
    , m_aeroSurfaces()
{
}

template < typename T, typename TPosition >
CTPhysicsBuoyancyBody< T, TPosition >::~CTPhysicsBuoyancyBody()
{
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::Clear( void )
{
    m_pontoons.clear();
    m_triangles.clear();
    m_aeroSurfaces.clear();
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::SetHydroDrag( const T& linearDrag, const T& angularDrag )
{
    m_linearHydroDrag = linearDrag;
    m_angularHydroDrag = angularDrag;
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::AddPontoon( const SPhysicsPontoonDesc< T >& pontoon )
{
    m_pontoons.push_back( pontoon );
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::AddMeshTriangle( const TVector3& v0, const TVector3& v1, const TVector3& v2 )
{
    SPhysicsBuoyancyTriangle< T > tri;
    tri.v0 = v0;
    tri.v1 = v1;
    tri.v2 = v2;
    m_triangles.push_back( tri );
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::SetBoxMesh( const TVector3& h )
{
    m_triangles.clear();
    const TVector3 v[ 8 ] =
    {
        TVector3( -h.x, -h.y, -h.z ), TVector3(  h.x, -h.y, -h.z ),
        TVector3(  h.x,  h.y, -h.z ), TVector3( -h.x,  h.y, -h.z ),
        TVector3( -h.x, -h.y,  h.z ), TVector3(  h.x, -h.y,  h.z ),
        TVector3(  h.x,  h.y,  h.z ), TVector3( -h.x,  h.y,  h.z )
    };
    /* 12 CCW outward-wound triangles */
    const UInt32 idx[ 36 ] =
    {
        0, 2, 1,  0, 3, 2, /* -Z */
        4, 5, 6,  4, 6, 7, /* +Z */
        0, 1, 5,  0, 5, 4, /* -Y */
        3, 6, 2,  3, 7, 6, /* +Y */
        0, 4, 7,  0, 7, 3, /* -X */
        1, 2, 6,  1, 6, 5  /* +X */
    };
    for ( UInt32 i = 0; i < 36U; i += 3U )
        AddMeshTriangle( v[ idx[ i ] ], v[ idx[ i + 1U ] ], v[ idx[ i + 2U ] ] );
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::AddAeroSurface( const SPhysicsAeroSurfaceDesc< T >& surface )
{
    m_aeroSurfaces.push_back( surface );
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::IntegrateSubmergedTriangle( const TVector3& a,
                                                                   const TVector3& b,
                                                                   const TVector3& c,
                                                                   const T& waterHeight,
                                                                   const TVector3& comWorld,
                                                                   const T& rhoG,
                                                                   TVector3& inOutForce,
                                                                   TVector3& inOutTorque,
                                                                   T& inOutSubmergedArea )
{
    const T zero = TMathTraits::Zero();
    const T half = TMathTraits::One() / TMathTraits::FromInt32( 2 );
    const T third = TMathTraits::One() / TMathTraits::FromInt32( 3 );

    const TVector3 cross = ( b - a ).Cross( c - a );
    const T twiceArea = cross.GetLength();
    if ( twiceArea <= CTPhysicsKindTraits< T >::FromFloat64( 1e-9 ) )
        return;

    const T area = twiceArea * half;
    const TVector3 nOut = cross * ( TMathTraits::One() / twiceArea );
    const TVector3 centroid = ( a + b + c ) * third;
    const T depth = waterHeight - centroid.y;
    if ( depth <= zero )
        return;

    /* Exact hydrostatic pressure force: F = -rho * g * depth_c * area * n_out */
    const TVector3 force = nOut * ( -rhoG * depth * area );
    inOutForce += force;
    inOutTorque += ( centroid - comWorld ).Cross( force );
    inOutSubmergedArea += area;
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::ComputeBuoyancyWrench( const TTransform& bodyTransform,
                                                              const TVector3& linVel,
                                                              const TVector3& angVel,
                                                              const TWaterQuery& waterQuery,
                                                              const TVector3& gravity,
                                                              TVector3& outForce,
                                                              TVector3& outTorque,
                                                              T& outSubmergedVolume ) const
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T three = TMathTraits::FromInt32( 3 );
    const T pi = CTPhysicsKindTraits< T >::FromFloat64( 3.14159265358979323846 );
    outForce = TVector3();
    outTorque = TVector3();
    outSubmergedVolume = zero;

    const TVector3 comWorld(
        static_cast< T >( bodyTransform.position.x ),
        static_cast< T >( bodyTransform.position.y ),
        static_cast< T >( bodyTransform.position.z ) );

    if ( !m_pontoons.empty() )
    {
        const UInt32 count = static_cast< UInt32 >( m_pontoons.size() );
        GUCEF::vector< TPosVector3 > samplePts( static_cast< size_t >( count ) );
        GUCEF::vector< TPosition > heights( static_cast< size_t >( count ) );
        GUCEF::vector< TVector3 > normals( static_cast< size_t >( count ) );
        GUCEF::vector< TVector3 > flows( static_cast< size_t >( count ) );

        for ( UInt32 i = 0; i < count; ++i )
        {
            const TVector3 r = bodyTransform.rotation.Rotate( m_pontoons[ i ].m_localOffset );
            samplePts[ i ] = bodyTransform.position + TPosVector3( static_cast< TPosition >( r.x ), static_cast< TPosition >( r.y ), static_cast< TPosition >( r.z ) );
        }
        waterQuery.SampleBatch( &samplePts[ 0 ], count, &heights[ 0 ], &normals[ 0 ], &flows[ 0 ] );

        for ( UInt32 i = 0; i < count; ++i )
        {
            const SPhysicsPontoonDesc< T >& pt = m_pontoons[ i ];
            const TVector3 r = bodyTransform.rotation.Rotate( pt.m_localOffset );
            const T pY = static_cast< T >( samplePts[ i ].y );
            const T wY = static_cast< T >( heights[ i ] );
            const T R = pt.m_radius;
            T h = ( wY - pY ) + R;
            if ( h <= zero )
                continue;
            const T twoR = R + R;
            if ( h > twoR ) h = twoR;

            /* Exact spherical cap volume: pi * h^2 * (3R - h) / 3 */
            const T vSub = ( pi * h * h * ( three * R - h ) / three ) * pt.m_volumeWeight;
            outSubmergedVolume += vSub;

            const TVector3 buoyForce = gravity * ( -m_fluidDensity * vSub );
            const TVector3 ptVel = linVel + angVel.Cross( r );
            const TVector3 relVel = flows[ i ] - ptVel;
            const T subRatio = h / twoR;
            const T relSpeed = relVel.GetLength();
            const TVector3 dragForce = relVel * ( ( pt.m_linearDrag + pt.m_quadraticDrag * relSpeed ) * subRatio );
            const TVector3 totalF = buoyForce + dragForce;
            outForce += totalF;
            outTorque += r.Cross( totalF );
        }
        return;
    }

    if ( !m_triangles.empty() )
    {
        const T gravMag = gravity.GetLength();
        const T rhoG = m_fluidDensity * gravMag;
        const UInt32 triCount = static_cast< UInt32 >( m_triangles.size() );
        const UInt32 vCount = triCount * 3U;

        GUCEF::vector< TPosVector3 > worldPts( static_cast< size_t >( vCount ) );
        GUCEF::vector< TPosition > heights( static_cast< size_t >( vCount ) );
        GUCEF::vector< TVector3 > flows( static_cast< size_t >( vCount ) );

        for ( UInt32 t = 0; t < triCount; ++t )
        {
            const SPhysicsBuoyancyTriangle< T >& tri = m_triangles[ t ];
            const TVector3 rv[ 3 ] = {
                bodyTransform.rotation.Rotate( tri.v0 ),
                bodyTransform.rotation.Rotate( tri.v1 ),
                bodyTransform.rotation.Rotate( tri.v2 )
            };
            for ( UInt32 k = 0; k < 3U; ++k )
                worldPts[ t * 3U + k ] = bodyTransform.position + TPosVector3( static_cast< TPosition >( rv[ k ].x ), static_cast< TPosition >( rv[ k ].y ), static_cast< TPosition >( rv[ k ].z ) );
        }
        waterQuery.SampleBatch( &worldPts[ 0 ], vCount, &heights[ 0 ], GUCEF_NULL, &flows[ 0 ] );

        T submergedArea = zero;
        T totalArea = zero;
        TVector3 avgFlow;
        UInt32 flowSamples = 0U;

        for ( UInt32 t = 0; t < triCount; ++t )
        {
            TVector3 v[ 3 ];
            T d[ 3 ];
            for ( UInt32 k = 0; k < 3U; ++k )
            {
                const TPosVector3& wp = worldPts[ t * 3U + k ];
                v[ k ] = TVector3( static_cast< T >( wp.x ), static_cast< T >( wp.y ), static_cast< T >( wp.z ) );
                d[ k ] = v[ k ].y - static_cast< T >( heights[ t * 3U + k ] ); /* >0 above water */
            }
            const T wY = static_cast< T >( ( heights[ t * 3U ] + heights[ t * 3U + 1U ] + heights[ t * 3U + 2U ] ) ) / three;
            totalArea += ( ( v[ 1 ] - v[ 0 ] ).Cross( v[ 2 ] - v[ 0 ] ).GetLength() ) * ( one / TMathTraits::FromInt32( 2 ) );

            /* Sort vertices by signed distance so clipping handles all 8 sign cases cleanly */
            bool under[ 3 ] = { d[ 0 ] <= zero, d[ 1 ] <= zero, d[ 2 ] <= zero };
            const UInt32 underCount = ( under[ 0 ] ? 1U : 0U ) + ( under[ 1 ] ? 1U : 0U ) + ( under[ 2 ] ? 1U : 0U );

            if ( underCount == 0U )
                continue;
            avgFlow += flows[ t * 3U ];
            ++flowSamples;

            if ( underCount == 3U )
            {
                IntegrateSubmergedTriangle( v[ 0 ], v[ 1 ], v[ 2 ], wY, comWorld, rhoG, outForce, outTorque, submergedArea );
            }
            else if ( underCount == 1U )
            {
                /* Rotate indices so i0 is underwater, maintaining CCW winding */
                const UInt32 i0 = under[ 0 ] ? 0U : ( under[ 1 ] ? 1U : 2U );
                const UInt32 i1 = ( i0 + 1U ) % 3U;
                const UInt32 i2 = ( i0 + 2U ) % 3U;
                const T t01 = ( -d[ i0 ] ) / ( d[ i1 ] - d[ i0 ] );
                const T t02 = ( -d[ i0 ] ) / ( d[ i2 ] - d[ i0 ] );
                const TVector3 p01 = v[ i0 ] + ( v[ i1 ] - v[ i0 ] ) * t01;
                const TVector3 p02 = v[ i0 ] + ( v[ i2 ] - v[ i0 ] ) * t02;
                IntegrateSubmergedTriangle( v[ i0 ], p01, p02, wY, comWorld, rhoG, outForce, outTorque, submergedArea );
            }
            else /* underCount == 2U */
            {
                /* Rotate indices so i0 is above water, maintaining CCW winding */
                const UInt32 i0 = ( !under[ 0 ] ) ? 0U : ( ( !under[ 1 ] ) ? 1U : 2U );
                const UInt32 i1 = ( i0 + 1U ) % 3U;
                const UInt32 i2 = ( i0 + 2U ) % 3U;
                const T t01 = d[ i0 ] / ( d[ i0 ] - d[ i1 ] );
                const T t02 = d[ i0 ] / ( d[ i0 ] - d[ i2 ] );
                const TVector3 p01 = v[ i0 ] + ( v[ i1 ] - v[ i0 ] ) * t01;
                const TVector3 p02 = v[ i0 ] + ( v[ i2 ] - v[ i0 ] ) * t02;
                IntegrateSubmergedTriangle( p01, v[ i1 ], v[ i2 ], wY, comWorld, rhoG, outForce, outTorque, submergedArea );
                IntegrateSubmergedTriangle( p01, v[ i2 ], p02, wY, comWorld, rhoG, outForce, outTorque, submergedArea );
            }
        }

        if ( submergedArea > zero && totalArea > zero )
        {
            const T frac = submergedArea / totalArea;
            const TVector3 flow = ( flowSamples > 0U ) ? ( avgFlow * ( one / TMathTraits::FromInt32( static_cast< Int32 >( flowSamples ) ) ) ) : TVector3();
            outForce += ( flow - linVel ) * ( m_linearHydroDrag * frac );
            outTorque += ( -angVel ) * ( m_angularHydroDrag * frac );
            /* Approximate displaced volume ratio from signed Archimedes upward component */
            if ( gravMag > CTPhysicsKindTraits< T >::FromFloat64( 1e-6 ) )
                outSubmergedVolume = outForce.Dot( -gravity / gravMag ) / rhoG;
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::ComputeAeroWrench( const TTransform& bodyTransform,
                                                         const TVector3& linVel,
                                                         const TVector3& angVel,
                                                         const TVector3& windVelocity,
                                                         TVector3& outForce,
                                                         TVector3& outTorque ) const
{
    const T zero = TMathTraits::Zero();
    const T half = TMathTraits::One() / TMathTraits::FromInt32( 2 );
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-6 );
    outForce = TVector3();
    outTorque = TVector3();

    for ( size_t i = 0; i < m_aeroSurfaces.size(); ++i )
    {
        const SPhysicsAeroSurfaceDesc< T >& s = m_aeroSurfaces[ i ];
        const TVector3 r = bodyTransform.rotation.Rotate( s.m_localOffset );
        const TVector3 n = bodyTransform.rotation.Rotate( s.m_localNormal ).Normalized();
        const TVector3 surfVel = linVel + angVel.Cross( r );
        const TVector3 vAir = windVelocity - surfVel;
        const T vSq = vAir.GetSquaredLength();
        if ( vSq <= eps )
            continue;
        const T vLen = TMathTraits::Sqrt( vSq );
        const TVector3 vDir = vAir * ( TMathTraits::One() / vLen );

        /* Angle of attack sin(alpha) = -vDir . n */
        const T sinAlpha = -( vDir.Dot( n ) );
        const T cosAlpha = TMathTraits::Sqrt( ( TMathTraits::One() - sinAlpha * sinAlpha > zero ) ? ( TMathTraits::One() - sinAlpha * sinAlpha ) : zero );
        const T alpha = TMathTraits::Atan2( sinAlpha, cosAlpha );
        const T absAlpha = ( alpha < zero ) ? -alpha : alpha;

        T cl = s.m_liftSlope * alpha;
        if ( absAlpha > s.m_stallAngleRad )
        {
            const T excess = absAlpha - s.m_stallAngleRad;
            T decay = TMathTraits::One() - excess * TMathTraits::FromInt32( 2 );
            if ( decay < zero ) decay = zero;
            cl = cl * decay;
        }
        const T cd = s.m_parasiticDrag + s.m_inducedDragFactor * cl * cl;
        const T qDyn = half * m_airDensity * vSq * s.m_area;

        /* Lift direction perpendicular to airflow in (vDir, n) plane */
        TVector3 liftDir = n - vDir * vDir.Dot( n );
        const T lLen = liftDir.GetLength();
        if ( lLen > eps )
            liftDir = liftDir * ( TMathTraits::One() / lLen );
        else
            liftDir = TVector3();

        const TVector3 force = vDir * ( qDyn * cd ) + liftDir * ( qDyn * cl );
        outForce += force;
        outTorque += r.Cross( force );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsBuoyancyBody< T, TPosition >::ApplyToBody( TWorld& world,
                                                    const SPhysicsObjectId& bodyId,
                                                    const TWaterQuery& waterQuery,
                                                    const TVector3& windVelocity,
                                                    const TVector3& gravity ) const
{
    if ( !bodyId.IsValid() )
        return;
    const TTransform xf = world.GetBodyTransform( bodyId );
    const TVector3 linVel = world.GetBodyLinearVelocity( bodyId );
    const TVector3 angVel = world.GetBodyAngularVelocity( bodyId );

    TVector3 bF, bT, aF, aT;
    T subVol = TMathTraits::Zero();
    ComputeBuoyancyWrench( xf, linVel, angVel, waterQuery, gravity, bF, bT, subVol );
    ComputeAeroWrench( xf, linVel, angVel, windVelocity, aF, aT );

    world.AddBodyForce( bodyId, bF + aF );
    world.AddBodyTorque( bodyId, bT + aT );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
