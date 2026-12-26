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

#ifndef GUCEF_PHYSICS_CPHYSICSCONVEXDECOMPOSER_H
#define GUCEF_PHYSICS_CPHYSICSCONVEXDECOMPOSER_H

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

// GUCEF_STRUCT_JUSTIFIED: POD 3D double-precision vector for convex hull and decomposition math
struct SDecomposerVec3
{
    Float64 x;
    Float64 y;
    Float64 z;

    SDecomposerVec3( void )
        : x( 0.0 )
        , y( 0.0 )
        , z( 0.0 )
    {}

    SDecomposerVec3( Float64 inX, Float64 inY, Float64 inZ )
        : x( inX )
        , y( inY )
        , z( inZ )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD output convex hull mesh part with outward CCW triangle indices
struct SConvexHullPart
{
    GUCEF::vector< SDecomposerVec3 > vertices;
    GUCEF::vector< UInt32 > indices;
    Float64 volume;
    Float64 concavity;

    SConvexHullPart( void )
        : vertices()
        , indices()
        , volume( 0.0 )
        , concavity( 0.0 )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD configuration parameters for approximate convex decomposition
struct SConvexDecomposerConfig
{
    UInt32 maxHulls;
    UInt32 maxVerticesPerHull;
    Float64 concavityThreshold;
    UInt32 maxRecursionDepth;
    Float64 minVolume;
    bool shrinkToMaxVertices;

    SConvexDecomposerConfig( void )
        : maxHulls( 16U )
        , maxVerticesPerHull( 64U )
        , concavityThreshold( 0.02 )
        , maxRecursionDepth( 6U )
        , minVolume( 1.0e-6 )
        , shrinkToMaxVertices( true )
    {}
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD diagnostic summary reported by convex decomposition
struct SConvexDecomposerStats
{
    UInt32 inputTriangleCount;
    UInt32 outputHullCount;
    Float64 inputVolume;
    Float64 totalHullVolume;
    Float64 maxConcavity;

    SConvexDecomposerStats( void )
        : inputTriangleCount( 0U )
        , outputHullCount( 0U )
        , inputVolume( 0.0 )
        , totalHullVolume( 0.0 )
        , maxConcavity( 0.0 )
    {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deterministic 3D convex hull builder and VHACD-style recursive spatial
 *  convex decomposer for closed and open triangle meshes.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsConvexDecomposer
{
    public:

    static bool ComputeConvexHull(
        const GUCEF::vector< SDecomposerVec3 >& points,
        SConvexHullPart& outHull,
        UInt32 maxVertices = 64U );

    static Float64 ComputeMeshSignedVolume(
        const GUCEF::vector< SDecomposerVec3 >& vertices,
        const GUCEF::vector< UInt32 >& indices );

    static Float64 ComputeMeshVolume(
        const GUCEF::vector< SDecomposerVec3 >& vertices,
        const GUCEF::vector< UInt32 >& indices );

    static Float64 ComputeConcavity( Float64 meshVolume, Float64 hullVolume );

    static bool Decompose(
        const GUCEF::vector< SDecomposerVec3 >& vertices,
        const GUCEF::vector< UInt32 >& indices,
        const SConvexDecomposerConfig& config,
        GUCEF::vector< SConvexHullPart >& outHulls,
        SConvexDecomposerStats* outStats = GUCEF_NULL );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PHYSICS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSCONVEXDECOMPOSER_H ? */
