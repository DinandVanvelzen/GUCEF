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

#ifndef GUCEF_PHYSICS_CPHYSICS2DEXTENSIONS_H
#define GUCEF_PHYSICS_CPHYSICS2DEXTENSIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: POD 2D double-precision vector for 2D physics extensions
struct SPhysicsVec2
{
    Float64 x;
    Float64 y;

    SPhysicsVec2( void )
        : x( 0.0 )
        , y( 0.0 )
    {}

    SPhysicsVec2( Float64 inX, Float64 inY )
        : x( inX )
        , y( inY )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD 2D axis-aligned bounding box
struct SPhysicsAABB2D
{
    Float64 minX;
    Float64 minY;
    Float64 maxX;
    Float64 maxY;

    SPhysicsAABB2D( void )
        : minX( 0.0 )
        , minY( 0.0 )
        , maxX( 0.0 )
        , maxY( 0.0 )
    {}

    SPhysicsAABB2D( Float64 inMinX, Float64 inMinY, Float64 inMaxX, Float64 inMaxY )
        : minX( inMinX )
        , minY( inMinY )
        , maxX( inMaxX )
        , maxY( inMaxY )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD 2D line segment collider primitive
struct SPhysicsSegment2D
{
    Float64 ax;
    Float64 ay;
    Float64 bx;
    Float64 by;

    SPhysicsSegment2D( void )
        : ax( 0.0 )
        , ay( 0.0 )
        , bx( 0.0 )
        , by( 0.0 )
    {}

    SPhysicsSegment2D( Float64 inAx, Float64 inAy, Float64 inBx, Float64 inBy )
        : ax( inAx )
        , ay( inAy )
        , bx( inBx )
        , by( inBy )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD configuration bundle for CCharacterController2D
struct SCharacterController2DConfig
{
    Float64 halfWidth;
    Float64 halfHeight;
    bool useCapsule;
    Float64 maxSlopeAngleDeg;
    Float64 stepUpHeight;
    Float64 snapDownDistance;
    Float64 skinWidth;
    Float64 wallSlideMinNormalDot;
    UInt32 maxMoveIterations;

    SCharacterController2DConfig( void )
        : halfWidth( 0.4 )
        , halfHeight( 0.9 )
        , useCapsule( false )
        , maxSlopeAngleDeg( 45.0 )
        , stepUpHeight( 0.35 )
        , snapDownDistance( 0.25 )
        , skinWidth( 0.005 )
        , wallSlideMinNormalDot( 0.1 )
        , maxMoveIterations( 4U )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD runtime state reported by CCharacterController2D
struct SCharacterController2DState
{
    SPhysicsVec2 position;
    SPhysicsVec2 velocity;
    bool onGround;
    bool onWall;
    bool onCeiling;
    SPhysicsVec2 groundNormal;
    SPhysicsVec2 wallNormal;
    UInt32 groundPlatformId;
    Float64 slopeAngleDeg;

    SCharacterController2DState( void )
        : position()
        , velocity()
        , onGround( false )
        , onWall( false )
        , onCeiling( false )
        , groundNormal( 0.0, 1.0 )
        , wallNormal()
        , groundPlatformId( 0U )
        , slopeAngleDeg( 0.0 )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD moving platform definition for CCharacterController2D
struct SMovingPlatform2D
{
    UInt32 platformId;
    SPhysicsAABB2D bounds;
    SPhysicsVec2 deltaMove;

    SMovingPlatform2D( void )
        : platformId( 0U )
        , bounds()
        , deltaMove()
    {}

    SMovingPlatform2D( UInt32 inPlatformId, const SPhysicsAABB2D& inBounds, const SPhysicsVec2& inDeltaMove )
        : platformId( inPlatformId )
        , bounds( inBounds )
        , deltaMove( inDeltaMove )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD result of a 2D swept shape query
struct SSweepHit2D
{
    bool hit;
    Float64 toi;
    SPhysicsVec2 point;
    SPhysicsVec2 normal;

    SSweepHit2D( void )
        : hit( false )
        , toi( 1.0 )
        , point()
        , normal()
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD output container for tile-grid composite collider extraction
struct SCompositeCollider2DResult
{
    GUCEF::vector< SPhysicsAABB2D > boxes;
    GUCEF::vector< SPhysicsSegment2D > boundarySegments;
    UInt32 occupiedCellCount;

    SCompositeCollider2DResult( void )
        : boxes()
        , boundarySegments()
        , occupiedCellCount( 0U )
    {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Kinematic 2D character controller supporting box or vertical capsule
 *  footprints, moving platform carry, step-up over low ledges, slope
 *  walking and snapping, wall sliding, and ceiling detection.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CCharacterController2D
{
    public:

    CCharacterController2D( void );
    ~CCharacterController2D( void );

    void Reset( void );

    void SetConfig( const SCharacterController2DConfig& config );
    const SCharacterController2DConfig& GetConfig( void ) const;

    void SetPosition( const SPhysicsVec2& pos );
    const SCharacterController2DState& GetState( void ) const;

    void ClearObstacles( void );
    void AddStaticAABB( const SPhysicsAABB2D& box );
    void AddStaticSegment( const SPhysicsSegment2D& seg );

    void ClearMovingPlatforms( void );
    void AddMovingPlatform( const SMovingPlatform2D& platform );

    void MoveAndSlide( const SPhysicsVec2& desiredVelocity, Float64 dt );

    private:

    SCharacterController2DConfig m_config;
    SCharacterController2DState m_state;
    GUCEF::vector< SPhysicsAABB2D > m_staticBoxes;
    GUCEF::vector< SPhysicsSegment2D > m_staticSegments;
    GUCEF::vector< SMovingPlatform2D > m_movingPlatforms;
};

/*-------------------------------------------------------------------------*/

/**
 *  Exact 2D continuous collision detection (sweep) queries for circles and AABBs.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsSweep2D
{
    public:

    static SSweepHit2D SweepCircleVsCircle(
        const SPhysicsVec2& centerA,
        Float64 radiusA,
        const SPhysicsVec2& deltaA,
        const SPhysicsVec2& centerB,
        Float64 radiusB );

    static SSweepHit2D SweepCircleVsAABB(
        const SPhysicsVec2& center,
        Float64 radius,
        const SPhysicsVec2& delta,
        const SPhysicsAABB2D& box );

    static SSweepHit2D SweepAABBVsAABB(
        const SPhysicsAABB2D& a,
        const SPhysicsVec2& deltaA,
        const SPhysicsAABB2D& b );
};

/*-------------------------------------------------------------------------*/

/**
 *  Builds merged AABB boxes and collinear-merged outer boundary segments
 *  from a 2D occupancy tile grid.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsCompositeCollider2D
{
    public:

    static void BuildFromTileGrid(
        UInt32 width,
        UInt32 height,
        Float64 cellSize,
        const GUCEF::vector< UInt8 >& occupancy,
        SCompositeCollider2DResult& outResult,
        Float64 originX = 0.0,
        Float64 originY = 0.0 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PHYSICS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICS2DEXTENSIONS_H ? */
