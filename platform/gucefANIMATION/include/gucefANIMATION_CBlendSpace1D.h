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

#ifndef GUCEF_ANIMATION_CBLENDSPACE1D_H
#define GUCEF_ANIMATION_CBLENDSPACE1D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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
 *  The weights of samples at positions on a line: at a position between two neighbouring
 *  samples the two share the weight linearly, outside the samples the nearest one at the end takes it all. Samples at
 *  the same position: the first of them in the input order takes the weight. The class knows positions only, so it
 *  weighs clips of a blend space as well as anything else that is blended along one axis.
 *  A grid (BuildGrid()) replaces the neighbour rule: the weights come from grid points that each hold up to three
 *  samples with a weight, as the grid of a UE4 blend space does.
 *  Build() and BuildGrid() allocate; ComputeWeights() is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBlendSpace1D
{
    public:

    CBlendSpace1D( void );

    /**
     *  Sets the positions of the samples, in the order the weights are given in. Allocates.
     *
     *  @return false, with no samples, for a count of 0 or a position that is not finite
     */
    bool Build( const Float32* positions, UInt32 count );

    /**
     *  Grid weighing: 'pointCount' grid points evenly over [minimum, maximum], each with up to 3 (sample, weight) pairs
     *  in 'elementSamples' and 'elementWeights' (3 * pointCount entries, sample -1 = unused); a position weighs
     *  linearly between its two grid points, outside the range the end point alone. Allocates.
     *
     *  @return false, with no samples, for fewer than 2 points, a range that is empty or not finite, a sample index
     *          at or above 'sampleCount' or a weight that is negative or not finite
     */
    bool BuildGrid( UInt32 sampleCount, Float32 minimum, Float32 maximum, UInt32 pointCount, const Int32* elementSamples, const Float32* elementWeights );

    /** Whether the weights come from a grid (BuildGrid()) */
    bool IsGrid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void Clear( void );

    UInt32 GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'sample' must be below GetSampleCount(); a grid has no positions of samples: the minimum of the range */
    Float32 GetPosition( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The lowest and the highest position; 0 without samples */
    Float32 GetMinimum( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 GetMaximum( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Writes the weight of every sample at position 'x' to 'weights' (GetSampleCount() values), summing to 1. A
     *  position that is not a number counts as the lowest.
     *
     *  @return the number of samples with a weight above 0: 1 or 2, 0 without samples
     */
    UInt32 ComputeWeights( Float32 x, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TFloat32Vector m_positions;     /**< in the input order */
    TFloat32Vector m_sorted;        /**< ascending */
    TUInt32Vector m_order;          /**< the input index of every sorted position */

    typedef GUCEF::vector< Int32 > TInt32Vector;

    bool m_grid;
    UInt32 m_gridSampleCount;
    UInt32 m_gridPointCount;
    Float32 m_gridMinimum;
    Float32 m_gridMaximum;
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

#endif /* GUCEF_ANIMATION_CBLENDSPACE1D_H ? */
