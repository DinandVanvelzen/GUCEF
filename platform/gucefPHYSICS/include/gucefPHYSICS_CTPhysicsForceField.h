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

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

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

enum EPhysicsForceFieldShape
{
    PHYSICSFIELD_GLOBAL   = 0 ,
    PHYSICSFIELD_BOX          ,
    PHYSICSFIELD_SPHERE       ,
    PHYSICSFIELD_CYLINDER     ,
    PHYSICSFIELD_CONE
};
typedef enum EPhysicsForceFieldShape TPhysicsForceFieldShape;

enum EPhysicsForceFieldFalloff
{
    PHYSICSFALLOFF_CONSTANT       = 0 ,
    PHYSICSFALLOFF_LINEAR             ,
    PHYSICSFALLOFF_QUADRATIC          ,
    PHYSICSFALLOFF_INVERSE_SQUARE     ,
    PHYSICSFALLOFF_CURVE8
};
typedef enum EPhysicsForceFieldFalloff TPhysicsForceFieldFalloff;

enum EPhysicsForceFieldChannel
{
    PHYSICSFIELDCHANNEL_NONE             = 0       ,
    PHYSICSFIELDCHANNEL_LINEAR_FORCE     = 1 << 0  ,
    PHYSICSFIELDCHANNEL_RADIAL_FORCE     = 1 << 1  ,
    PHYSICSFIELDCHANNEL_VORTEX           = 1 << 2  ,
    PHYSICSFIELDCHANNEL_WIND             = 1 << 3  ,
    PHYSICSFIELDCHANNEL_ANGULAR_TORQUE   = 1 << 4  ,
    PHYSICSFIELDCHANNEL_GRAVITY_OVERRIDE = 1 << 5  ,
    PHYSICSFIELDCHANNEL_DAMPING_OVERRIDE = 1 << 6  ,
    PHYSICSFIELDCHANNEL_FORCE_WAKE       = 1 << 7  ,
    PHYSICSFIELDCHANNEL_FORCE_SLEEP      = 1 << 8  ,
    PHYSICSFIELDCHANNEL_STRAIN_DAMAGE    = 1 << 9
};
typedef UInt32 TPhysicsForceFieldChannels;

enum EPhysicsAreaEventType
{
    PHYSICSAREA_ENTER = 0 ,
    PHYSICSAREA_EXIT
};
typedef enum EPhysicsAreaEventType TPhysicsAreaEventType;

// GUCEF_STRUCT_JUSTIFIED: area enter/exit notification record
struct SPhysicsAreaEventRecord
{
    UInt32 fieldId;
    SPhysicsObjectId bodyId;
    TPhysicsAreaEventType eventType;
};

// GUCEF_STRUCT_JUSTIFIED: descriptor for one spatial force field / area override (design §22.1)
template < typename T, typename TPosition = T >
struct SPhysicsForceFieldDesc
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;

    TPhysicsForceFieldShape m_shape;
    TPhysicsForceFieldFalloff m_falloff;
    TPhysicsForceFieldChannels m_channels;
    Int32 m_priority;
    UInt64 m_layerMask;
    bool m_enabled;
    bool m_isOverride;

    TTransform m_transform;
    TVector3 m_halfExtents;
    T m_radius;
    T m_innerRadius;
    T m_height;
    T m_falloffCurve[ 8 ];

    TVector3 m_linearForce;
    T m_radialMagnitude;
    TVector3 m_vortexAxis;
    T m_vortexMagnitude;
    TVector3 m_windVelocity;
    T m_turbulenceStrength;
    TVector3 m_angularTorque;
    TVector3 m_gravityOverride;
    T m_linearDampingOverride;
    T m_angularDampingOverride;
    T m_strainMagnitude;

    SPhysicsForceFieldDesc( void )
        : m_shape( PHYSICSFIELD_SPHERE )
        , m_falloff( PHYSICSFALLOFF_CONSTANT )
        , m_channels( PHYSICSFIELDCHANNEL_NONE )
        , m_priority( 0 )
        , m_layerMask( 0xFFFFFFFFFFFFFFFFULL )
        , m_enabled( true )
        , m_isOverride( false )
        , m_transform()
        , m_halfExtents( TMathTraits::One(), TMathTraits::One(), TMathTraits::One() )
        , m_radius( TMathTraits::FromInt32( 5 ) )
        , m_innerRadius( TMathTraits::Zero() )
        , m_height( TMathTraits::FromInt32( 4 ) )
        , m_linearForce()
        , m_radialMagnitude( TMathTraits::Zero() )
        , m_vortexAxis( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
        , m_vortexMagnitude( TMathTraits::Zero() )
        , m_windVelocity()
        , m_turbulenceStrength( TMathTraits::Zero() )
        , m_angularTorque()
        , m_gravityOverride()
        , m_linearDampingOverride( TMathTraits::Zero() )
        , m_angularDampingOverride( TMathTraits::Zero() )
        , m_strainMagnitude( TMathTraits::Zero() )
    {
        for ( UInt32 i = 0; i < 8U; ++i )
            m_falloffCurve[ i ] = TMathTraits::One() - ( TMathTraits::FromInt32( static_cast< Int32 >( i ) ) / TMathTraits::FromInt32( 7 ) );
    }
};

// GUCEF_STRUCT_JUSTIFIED: accumulated result of evaluating force field(s) at a world point
template < typename T >
struct SPhysicsForceFieldSample
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 force;
    TVector3 torque;
    TVector3 windVelocity;
    TVector3 gravityOverride;
    T linearDampingOverride;
    T angularDampingOverride;
    T strain;
    bool hasGravityOverride;
    bool hasDampingOverride;
    bool forceWake;
    bool forceSleep;

    SPhysicsForceFieldSample( void )
        : force()
        , torque()
        , windVelocity()
        , gravityOverride()
        , linearDampingOverride( TMathTraits::Zero() )
        , angularDampingOverride( TMathTraits::Zero() )
        , strain( TMathTraits::Zero() )
        , hasGravityOverride( false )
        , hasDampingOverride( false )
        , forceWake( false )
        , forceSleep( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Spatial force field / area override evaluator (design §22.1) */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsForceField
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef SPhysicsForceFieldDesc< T, TPosition > TDesc;
    typedef SPhysicsForceFieldSample< T > TSample;

    CTPhysicsForceField( void );
    explicit CTPhysicsForceField( UInt32 fieldId, const TDesc& desc );

    UInt32 GetFieldId( void ) const { return m_fieldId; }
    void SetDesc( const TDesc& desc ) { m_desc = desc; }
    const TDesc& GetDesc( void ) const { return m_desc; }
    TDesc& GetDescMutable( void ) { return m_desc; }

    /** Returns true if worldPos lies inside the field volume and writes normalized distance [0..1] */
    bool ContainsPoint( const TPosVector3& worldPos, T& outNormalizedDist ) const;

    /** Computes falloff multiplier in [0..1] for normalized distance u in [0..1] */
    T ComputeFalloff( const T& normalizedDist ) const;

    /** Evaluates this field at worldPos; returns true if point was inside the field */
    bool EvaluatePoint( const TPosVector3& worldPos, const TVector3& bodyVelocity, TSample& inOutSample ) const;

    private:

    static T DeterministicNoiseComponent( Int32 ix, Int32 iy, Int32 iz, UInt32 salt );

    UInt32 m_fieldId;
    TDesc m_desc;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceField< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H ? */
