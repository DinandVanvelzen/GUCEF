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

#ifndef GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H
#define GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#include "gucefPHYSICS_PhysicsQueryTypes.h"
#define GUCEF_PHYSICS_PHYSICSQUERYTYPES_H
#endif /* GUCEF_PHYSICS_PHYSICSQUERYTYPES_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODY_H
#include "gucefPHYSICS_CTPhysicsBody.h"
#define GUCEF_PHYSICS_CTPHYSICSBODY_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODY_H ? */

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

/** Ground classification reported by CTCharacterController::Update (design §13.3) */
enum ECharacterGroundState
{
    CHARACTERGROUND_AIRBORNE = 0    ,
    CHARACTERGROUND_GROUNDED        ,
    CHARACTERGROUND_ON_STEEP_SLOPE
};
typedef enum ECharacterGroundState TCharacterGroundState;

/*-------------------------------------------------------------------------*/

/** Configuration settings for CTCharacterController (design §13.2) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTCharacterControllerSettings
{
    public:

    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef CORE::CTSharedPtr< CTPhysicsShape< T >, MT::CMutex > TShapePtr;

    TShapePtr m_shape;               /**< if null, defaults to capsule radius 0.3 m, halfHeight 0.6 m (1.8 m total) */
    TVector3 m_up;
    T m_maxSlopeAngle;               /**< radians; default 50 degrees */
    T m_stepHeight;                  /**< default 0.35 m */
    T m_stepDownHeight;              /**< default 0.5 m */
    T m_skinWidth;                   /**< default 0.02 m */
    UInt32 m_maxIterations;          /**< default 4 */
    T m_mass;                        /**< default 80 kg */
    T m_pushStrength;                /**< default 1 */
    SPhysicsQueryFilter m_filter;
    bool m_inheritPlatformVelocity;
    bool m_slideOnSteepSlopes;

    CTCharacterControllerSettings( void );
    CTCharacterControllerSettings( const CTCharacterControllerSettings& src );
    ~CTCharacterControllerSettings();

    CTCharacterControllerSettings& operator=( const CTCharacterControllerSettings& src );
};

/*-------------------------------------------------------------------------*/

/** Single contact recorded during CTCharacterController::Update */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain value-type character contact record POD
struct SCharacterContact
{
    SPhysicsObjectId bodyId;
    SPhysicsObjectId colliderId;
    UInt64 userId;
    MATH::CTPoint3D< TPosition > point;
    MATH::CTVector3D< T > normal;
    bool isWalkable;

    SCharacterContact( void )
        : bodyId( SPhysicsObjectId::Invalid() )
        , colliderId( SPhysicsObjectId::Invalid() )
        , userId( 0ULL )
        , point()
        , normal()
        , isWalkable( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Output summary returned by CTCharacterController::Update (design §13.3) */
template < typename T, typename TPosition = T >
// GUCEF_STRUCT_JUSTIFIED: plain value-type character move result record POD
struct SCharacterMoveResult
{
    TCharacterGroundState groundState;
    MATH::CTVector3D< T > groundNormal;
    SPhysicsObjectId groundBodyId;
    MATH::CTVector3D< T > groundVelocity;
    MATH::CTVector3D< TPosition > position;
    MATH::CTVector3D< T > actualDisplacement;
    GUCEF::vector< SCharacterContact< T, TPosition > > contacts;

    SCharacterMoveResult( void )
        : groundState( CHARACTERGROUND_AIRBORNE )
        , groundNormal()
        , groundBodyId( SPhysicsObjectId::Invalid() )
        , groundVelocity()
        , position()
        , actualDisplacement()
        , contacts()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Virtual kinematic character controller (design §13).
 *  Owns a kinematic CTPhysicsBody and performs deterministic collide-and-slide,
 *  slope limiting, step-up, ledge ground snapping, penetration recovery,
 *  moving/rotating platform riding, and dynamic body pushing.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTCharacterController
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTCharacterControllerSettings< T > TSettings;
    typedef SCharacterMoveResult< T, TPosition > TMoveResult;
    typedef SCharacterContact< T, TPosition > TContact;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;
    typedef CORE::CTSharedPtr< CTPhysicsShape< T >, MT::CMutex > TShapePtr;

    CTCharacterController( void );
    ~CTCharacterController();

    TPhysicsResult Init( TWorld& world,
                         const TSettings& settings,
                         const TPosVector3& initialPosition,
                         UInt64 userId = 0ULL );

    void Shutdown( void );
    bool IsInitialized( void ) const { return GUCEF_NULL != m_world && m_body.IsInWorld(); }

    TPhysicsResult Update( const TVector3& desiredVelocity,
                           const T& dt,
                           TMoveResult& outResult );

    void SetPosition( const TPosVector3& position );
    TPosVector3 GetPosition( void ) const { return m_position; }

    TCharacterGroundState GetGroundState( void ) const { return m_groundState; }
    const TVector3& GetGroundNormal( void ) const { return m_groundNormal; }
    SPhysicsObjectId GetGroundBodyId( void ) const { return m_groundBodyId; }

    TBody& GetBody( void ) { return m_body; }
    const TBody& GetBody( void ) const { return m_body; }
    const TSettings& GetSettings( void ) const { return m_settings; }

    private:

    static TVector3 ClipVelocityAgainstPlanes( const TVector3& vel,
                                               const TVector3* planes,
                                               UInt32 planeCount );

    CTCharacterController( const CTCharacterController& src );
    CTCharacterController& operator=( const CTCharacterController& src );

    TWorld* m_world;
    TSettings m_settings;
    TShapePtr m_activeShape;
    SPhysicsQueryFilter m_activeFilter;
    TBody m_body;
    TPosVector3 m_position;
    TCharacterGroundState m_groundState;
    TVector3 m_groundNormal;
    SPhysicsObjectId m_groundBodyId;
    TVector3 m_groundVelocity;
    T m_cosMaxSlope;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCharacterControllerSettings< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCharacterControllerSettings< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTCharacterControllerSettings< MATH::TFixed32_32 > )

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTCharacterController< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTCharacterController< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTCharacterController< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTCharacterController< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTCHARACTERCONTROLLER_H ? */
