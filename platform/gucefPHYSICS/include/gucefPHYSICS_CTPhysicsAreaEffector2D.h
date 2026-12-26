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

#ifndef GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H
#define GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR2D_H
#include "gucefMATH_CTVector2D.h"
#define GUCEF_MATH_CTVECTOR2D_H
#endif /* GUCEF_MATH_CTVECTOR2D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H
#include "gucefPHYSICS_CTPhysicsForceField.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H ? */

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

enum EPhysicsAreaEffector2DChannels
{
    PHYSICSEFFECTOR2D_NONE             = 0 ,
    PHYSICSEFFECTOR2D_GRAVITY_OVERRIDE = 1 << 0 ,
    PHYSICSEFFECTOR2D_BUOYANCY         = 1 << 1 ,
    PHYSICSEFFECTOR2D_POINT_ATTRACTOR  = 1 << 2 ,
    PHYSICSEFFECTOR2D_DAMPING_OVERRIDE = 1 << 3 ,
    PHYSICSEFFECTOR2D_WIND_CONVEYOR    = 1 << 4
};
typedef UInt32 TPhysicsAreaEffector2DChannels;

// GUCEF_STRUCT_JUSTIFIED: 2D area effector enter/exit notification record
struct SPhysicsAreaEvent2DRecord
{
    UInt32 m_effectorId;
    SPhysicsObjectId m_bodyId;
    TPhysicsAreaEventType m_eventType;

    SPhysicsAreaEvent2DRecord( void )
        : m_effectorId( 0U )
        , m_bodyId( SPhysicsObjectId::Invalid() )
        , m_eventType( PHYSICSAREA_ENTER )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  2D spatial area effector supporting gravity override, buoyancy surface line,
 *  point attractor/repulsor, damping override, and wind/conveyor velocity
 *  with layer-filtered enter/exit tracking (design §26.2).
 */
template < typename T, typename TPosition = T >
class CTPhysicsAreaEffector2D
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector2D< T > TVector2;
    typedef MATH::CTVector2D< TPosition > TPosVector2;

    UInt32 m_effectorId;
    bool m_enabled;
    bool m_isCircle;
    TPosVector2 m_center;
    TVector2 m_halfExtents;
    T m_radius;
    TPhysicsAreaEffector2DChannels m_channels;
    UInt64 m_layerMask;

    TVector2 m_gravityOverride;
    T m_surfaceY;
    T m_fluidDensity;
    T m_linearDrag;
    T m_angularDrag;
    TVector2 m_flowVelocity;
    T m_attractorStrength;
    T m_linearDampingOverride;
    T m_angularDampingOverride;
    TVector2 m_windVelocity;

    CTPhysicsAreaEffector2D( void )
        : m_effectorId( 0U )
        , m_enabled( true )
        , m_isCircle( false )
        , m_center()
        , m_halfExtents( TMathTraits::One(), TMathTraits::One() )
        , m_radius( TMathTraits::FromInt32( 2 ) )
        , m_channels( PHYSICSEFFECTOR2D_NONE )
        , m_layerMask( 0xFFFFFFFFFFFFFFFFULL )
        , m_gravityOverride()
        , m_surfaceY( TMathTraits::Zero() )
        , m_fluidDensity( TKind::FromFloat64( 2.0 ) )
        , m_linearDrag( TKind::FromFloat64( 1.5 ) )
        , m_angularDrag( TKind::FromFloat64( 1.0 ) )
        , m_flowVelocity()
        , m_attractorStrength( TMathTraits::Zero() )
        , m_linearDampingOverride( TMathTraits::Zero() )
        , m_angularDampingOverride( TMathTraits::Zero() )
        , m_windVelocity()
    {
    }

    bool ContainsPoint( const TPosVector2& p ) const
    {
        if ( !m_enabled )
            return false;
        const T dx = static_cast< T >( p.x - m_center.x );
        const T dy = static_cast< T >( p.y - m_center.y );
        if ( m_isCircle )
            return ( dx * dx + dy * dy ) <= ( m_radius * m_radius );
        const T adx = ( dx < TMathTraits::Zero() ) ? -dx : dx;
        const T ady = ( dy < TMathTraits::Zero() ) ? -dy : dy;
        return adx <= m_halfExtents.x && ady <= m_halfExtents.y;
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

#endif /* GUCEF_PHYSICS_CTPHYSICSAREAEFFECTOR2D_H ? */
