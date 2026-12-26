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

#ifndef GUCEF_PHYSICS_CTPHYSICSBUOYANCYBODY_H
#define GUCEF_PHYSICS_CTPHYSICSBUOYANCYBODY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H
#include "gucefPHYSICS_CTPhysicsWaterQueryInterface.h"
#define GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWATERQUERYINTERFACE_H ? */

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

template < typename T, typename TPosition > class CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: sphere-cap buoyancy pontoon descriptor
template < typename T >
struct SPhysicsPontoonDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_localOffset;
    T m_radius;
    T m_volumeWeight;
    T m_linearDrag;
    T m_quadraticDrag;

    SPhysicsPontoonDesc( void )
        : m_localOffset()
        , m_radius( TMathTraits::One() / TMathTraits::FromInt32( 2 ) )
        , m_volumeWeight( TMathTraits::One() )
        , m_linearDrag( TMathTraits::FromInt32( 2 ) )
        , m_quadraticDrag( TMathTraits::FromInt32( 5 ) )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: local-space outward-normal triangle for submerged-mesh buoyancy integration
template < typename T >
struct SPhysicsBuoyancyTriangle
{
    typedef MATH::CTVector3D< T > TVector3;
    TVector3 v0;
    TVector3 v1;
    TVector3 v2;
};

// GUCEF_STRUCT_JUSTIFIED: aerodynamic foil surface descriptor
template < typename T >
struct SPhysicsAeroSurfaceDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_localOffset;
    TVector3 m_localNormal;
    T m_area;
    T m_liftSlope;
    T m_stallAngleRad;
    T m_parasiticDrag;
    T m_inducedDragFactor;

    SPhysicsAeroSurfaceDesc( void )
        : m_localOffset()
        , m_localNormal( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
        , m_area( TMathTraits::One() )
        , m_liftSlope( TMathTraits::FromInt32( 5 ) )
        , m_stallAngleRad( TMathTraits::One() / TMathTraits::FromInt32( 3 ) )
        , m_parasiticDrag( TMathTraits::One() / TMathTraits::FromInt32( 20 ) )
        , m_inducedDragFactor( TMathTraits::One() / TMathTraits::FromInt32( 10 ) )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Buoyancy & aerodynamics integrator supporting both fast spherical-cap pontoons
 *  and exact submerged-triangle hydrostatic pressure clipping (design §22.2).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsBuoyancyBody
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CTPhysicsWaterQueryInterface< T, TPosition > TWaterQuery;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTPhysicsBuoyancyBody( void );
    ~CTPhysicsBuoyancyBody();

    void Clear( void );

    void SetFluidDensity( const T& densityKgPerM3 ) { m_fluidDensity = densityKgPerM3; }
    const T& GetFluidDensity( void ) const { return m_fluidDensity; }

    void SetAirDensity( const T& densityKgPerM3 ) { m_airDensity = densityKgPerM3; }
    const T& GetAirDensity( void ) const { return m_airDensity; }

    void SetHydroDrag( const T& linearDrag, const T& angularDrag );

    void AddPontoon( const SPhysicsPontoonDesc< T >& pontoon );
    void AddMeshTriangle( const TVector3& v0, const TVector3& v1, const TVector3& v2 );
    /** Convenience helper adding the 12 outward-wound triangles of a box */
    void SetBoxMesh( const TVector3& halfExtents );
    void AddAeroSurface( const SPhysicsAeroSurfaceDesc< T >& surface );

    /** Computes net buoyancy + hydrodynamic drag wrench using pontoons (if any) or clipped mesh triangles */
    void ComputeBuoyancyWrench( const TTransform& bodyTransform,
                                const TVector3& linVel,
                                const TVector3& angVel,
                                const TWaterQuery& waterQuery,
                                const TVector3& gravity,
                                TVector3& outForce,
                                TVector3& outTorque,
                                T& outSubmergedVolume ) const;

    /** Computes net aerodynamic lift and drag wrench across all registered foil surfaces */
    void ComputeAeroWrench( const TTransform& bodyTransform,
                            const TVector3& linVel,
                            const TVector3& angVel,
                            const TVector3& windVelocity,
                            TVector3& outForce,
                            TVector3& outTorque ) const;

    /** Evaluates buoyancy + aerodynamics and applies net force & torque to the rigid body */
    void ApplyToBody( TWorld& world,
                      const SPhysicsObjectId& bodyId,
                      const TWaterQuery& waterQuery,
                      const TVector3& windVelocity,
                      const TVector3& gravity ) const;

    private:

    static void IntegrateSubmergedTriangle( const TVector3& a,
                                            const TVector3& b,
                                            const TVector3& c,
                                            const T& waterHeight,
                                            const TVector3& comWorld,
                                            const T& rhoG,
                                            TVector3& inOutForce,
                                            TVector3& inOutTorque,
                                            T& inOutSubmergedArea );

    T m_fluidDensity;
    T m_airDensity;
    T m_linearHydroDrag;
    T m_angularHydroDrag;
    GUCEF::vector< SPhysicsPontoonDesc< T > > m_pontoons;
    GUCEF::vector< SPhysicsBuoyancyTriangle< T > > m_triangles;
    GUCEF::vector< SPhysicsAeroSurfaceDesc< T > > m_aeroSurfaces;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsBuoyancyBody< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSBUOYANCYBODY_H ? */
