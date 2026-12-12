/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CBLENDSPACE2D_H
#define GUCEF_ANIMATION_CBLENDSPACE2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CBLENDSPACE1D_H
#include "gucefANIMATION_CBlendSpace1D.h"
#define GUCEF_ANIMATION_CBLENDSPACE1D_H
#endif /* GUCEF_ANIMATION_CBLENDSPACE1D_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The weights of samples at points in a plane, in one of two modes:
 *  - BLENDSPACE2DMODE_TRIANGULATED: the samples are triangulated once by Build() with the Delaunay triangulation of
 *    gucefGEOMETRY (CTConstrainedDelaunay2D, deterministic on every platform). A position inside the hull gets the
 *    barycentric weights of the triangle that holds it, so at most three samples weigh and the weights are continuous
 *    across triangle edges; a position outside the hull gets the weights of the closest point on the hull (two samples
 *    along a hull edge, or one at a corner). Samples that all lie on one line (or fewer than three distinct points) are
 *    weighed along that line as a 1D blend space; equal points: the first of them weighs.
 *  - BLENDSPACE2DMODE_DIRECTIONAL: gradient band interpolation in polar space (Johansen 2009, the "freeform
 *    directional" blend of Unity), for samples on rings around the origin such as strafing sets: the influence of a
 *    sample falls off by the distance in magnitude and in angle from it towards every other sample, so directions
 *    blend by angle rather than through the inside of a triangle. Any number of samples can weigh.
 *  In both modes the weights are not negative, sum to 1 and are exactly 1 for a sample at its own position.
 *  Two more ways to set up the weights:
 *  - BuildWithTriangles(): the triangulated mode with the triangles given instead of computed (the triangulation of a
 *    set of cocircular points, such as a square grid of samples, is ambiguous; an authoring tool fixes it).
 *  - BuildGrid(): a grid of points over a range of both axes, each point holding up to three samples with a weight; a
 *    position weighs bilinearly over the four points of its cell.
 *  Build(), BuildWithTriangles() and BuildGrid() allocate; ComputeWeights() is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBlendSpace2D
{
    public:

    CBlendSpace2D( void );

    /**
     *  Sets the sample points and prepares the mode. Allocates.
     *
     *  @param coordinates  x then y of every sample, 2 * count values, in the order the weights are given in
     *  @return false, with no samples, for a count of 0, a coordinate that is not finite or a failed triangulation
     */
    bool Build( const Float32* coordinates, UInt32 count, TBlendSpace2DMode mode = BLENDSPACE2DMODE_TRIANGULATED );

    /**
     *  Sets the sample points and the triangles (triangulated mode). The triangles are counter-clockwise afterwards
     *  (a clockwise one is turned), the hull edges are the edges that one triangle uses. Allocates.
     *
     *  @param triangles  three sample indices per triangle, 'triangleCount' triangles
     *  @return false, with no samples, for a count or triangle count of 0, a coordinate that is not finite, an index at
     *          or above 'count' or a triangle with an area of 1e-9 or less
     */
    bool BuildWithTriangles( const Float32* coordinates, UInt32 count, const UInt32* triangles, UInt32 triangleCount );

    /**
     *  Grid of (divisions[ 0 ] + 1) * (divisions[ 1 ] + 1) points over [minimum[ 0 ], maximum[ 0 ]] x [minimum[ 1 ],
     *  maximum[ 1 ]], x-major: the point ( x, y ) is element x + y * ( divisions[ 0 ] + 1 ). Each element has 3 entries
     *  in 'elementSamples' and 'elementWeights' (sample -1 = unused). A position is clamped into the range and weighs
     *  bilinearly over the 4 points of its cell; the weights of a sample are merged and normalised to 1. Allocates.
     *
     *  @return false, with no samples, for a division of 0, a range that is empty or not finite, a sample index at or
     *          above 'sampleCount' or a weight that is negative or not finite
     */
    bool BuildGrid( UInt32 sampleCount, const Float32 minimum[ 2 ], const Float32 maximum[ 2 ], const UInt32 divisions[ 2 ], const Int32* elementSamples, const Float32* elementWeights );

    /** Whether the weights come from a grid (BuildGrid()) */
    bool IsGrid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void Clear( void );

    UInt32 GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    TBlendSpace2DMode GetMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'sample' must be below GetSampleCount(); a grid has no positions of samples: the minimum of the range */
    Float32 GetX( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 GetY( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Triangulated mode: whether the samples lie on one line (or are fewer than three distinct points) */
    bool IsDegenerate( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Triangulated mode: the triangles, three sample indices each, counter-clockwise */
    UInt32 GetTriangleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    const UInt32* GetTriangles( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The most samples one ComputeWeights() can give a weight above 0 */
    UInt32 GetMaximumActiveSamples( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Writes the weight of every sample at the position ( x, y ) to 'weights' (GetSampleCount() values). A coordinate
     *  that is not a number counts as 0.
     *
     *  @return the number of samples with a weight above 0, 0 without samples
     */
    UInt32 ComputeWeights( Float32 x, Float32 y, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    UInt32 ComputeTriangulatedWeights( Float64 x, Float64 y, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    UInt32 ComputeGridWeights( Float64 x, Float64 y, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void BuildHullEdges( void );
    UInt32 ComputeDirectionalWeights( Float64 x, Float64 y, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    TFloat32Vector m_coordinates;   /**< x, y per sample */
    TUInt32Vector m_triangles;      /**< three samples each */
    TUInt32Vector m_hullEdges;      /**< two samples each, counter-clockwise around the hull */
    CBlendSpace1D m_line;           /**< degenerate sets: the samples by their place along the line */
    Float64 m_lineOrigin[ 2 ];
    Float64 m_lineAxis[ 2 ];        /**< the direction of the line divided by its squared length */
    TBlendSpace2DMode m_mode;
    bool m_degenerate;

    typedef GUCEF::vector< Int32 > TInt32Vector;

    bool m_grid;
    UInt32 m_gridSampleCount;
    UInt32 m_gridDivisions[ 2 ];
    Float32 m_gridMinimum[ 2 ];
    Float32 m_gridMaximum[ 2 ];
    TInt32Vector m_gridSamples;     /**< 3 per grid point, -1 = unused */
    TFloat32Vector m_gridWeights;   /**< 3 per grid point */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBLENDSPACE2D_H ? */
