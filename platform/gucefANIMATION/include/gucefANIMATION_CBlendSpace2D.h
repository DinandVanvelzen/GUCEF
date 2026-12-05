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
 *  Build() allocates; ComputeWeights() is realtime-safe.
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

    void Clear( void );

    UInt32 GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    TBlendSpace2DMode GetMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'sample' must be below GetSampleCount() */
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
