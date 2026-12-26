/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVESTEERING_H
#define GUCEF_BEHAVETREE_CBEHAVESTEERING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: circle obstacle passed to CBehaveSteering::AvoidCircleObstacles
struct SBehaveSteeringCircleObstacle
{
    MATH::TFloat32Vector3D center;
    Float32 radius;

    SBehaveSteeringCircleObstacle( void )
        : center( 0.0f, 0.0f, 0.0f )
        , radius( 0.5f )
    {
    }

    SBehaveSteeringCircleObstacle( const MATH::TFloat32Vector3D& c, Float32 r )
        : center( c )
        , radius( r )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Stateless steering-behavior utilities (Reynolds / flocking / obstacle avoidance).
 *  Operates on TFloat32Vector3D (XZ plane for ground agents unless 3D components are supplied).
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveSteering
{
    public:

    static MATH::TFloat32Vector3D ClampMagnitude( const MATH::TFloat32Vector3D& vec, Float32 maxMagnitude );

    static MATH::TFloat32Vector3D Seek( const MATH::TFloat32Vector3D& currentPos,
                                        const MATH::TFloat32Vector3D& targetPos,
                                        Float32 maxSpeed );

    static MATH::TFloat32Vector3D Flee( const MATH::TFloat32Vector3D& currentPos,
                                        const MATH::TFloat32Vector3D& threatPos,
                                        Float32 maxSpeed,
                                        Float32 panicDistance = 0.0f );

    static MATH::TFloat32Vector3D Arrive( const MATH::TFloat32Vector3D& currentPos,
                                          const MATH::TFloat32Vector3D& targetPos,
                                          Float32 maxSpeed,
                                          Float32 slowingRadius,
                                          Float32 stopRadius = 0.05f );

    static MATH::TFloat32Vector3D Pursue( const MATH::TFloat32Vector3D& currentPos,
                                          const MATH::TFloat32Vector3D& targetPos,
                                          const MATH::TFloat32Vector3D& targetVel,
                                          Float32 maxSpeed,
                                          Float32 maxPredictionSeconds = 1.5f );

    static MATH::TFloat32Vector3D Evade( const MATH::TFloat32Vector3D& currentPos,
                                         const MATH::TFloat32Vector3D& threatPos,
                                         const MATH::TFloat32Vector3D& threatVel,
                                         Float32 maxSpeed,
                                         Float32 maxPredictionSeconds = 1.5f );

    static MATH::TFloat32Vector3D Wander( const MATH::TFloat32Vector3D& currentPos,
                                          const MATH::TFloat32Vector3D& currentVel,
                                          Float32 wanderRadius,
                                          Float32 wanderDistance,
                                          Float32 wanderJitter,
                                          Float32& wanderAngleInOut,
                                          MATH::CRandomStream& randomStream,
                                          Float32 maxSpeed );

    static MATH::TFloat32Vector3D Separation( const MATH::TFloat32Vector3D& currentPos,
                                              const GUCEF::vector< MATH::TFloat32Vector3D >& neighborPositions,
                                              Float32 desiredSeparation,
                                              Float32 maxSpeed );

    static MATH::TFloat32Vector3D Alignment( const GUCEF::vector< MATH::TFloat32Vector3D >& neighborVelocities,
                                             Float32 maxSpeed );

    static MATH::TFloat32Vector3D Cohesion( const MATH::TFloat32Vector3D& currentPos,
                                            const GUCEF::vector< MATH::TFloat32Vector3D >& neighborPositions,
                                            Float32 maxSpeed );

    static MATH::TFloat32Vector3D AvoidCircleObstacles( const MATH::TFloat32Vector3D& currentPos,
                                                        const MATH::TFloat32Vector3D& currentVel,
                                                        Float32 agentRadius,
                                                        Float32 lookAheadDistance,
                                                        const GUCEF::vector< SBehaveSteeringCircleObstacle >& obstacles,
                                                        Float32 maxForce );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVESTEERING_H ? */
