/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#define GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The exact Euclidean distance from every cell of a grid to the nearest marked cell, measured between cell centres in
 *  cells, up to a maximum distance.
 *
 *  - Integer arithmetic (squared distances), so equal marks give equal results on every platform. Two grids that overlap
 *    agree on every cell whose surroundings within the maximum distance are in both.
 *  - Time is linear in the number of cells and independent of the maximum distance.
 *  - The arrays are kept between calls: a second call for a grid that is not larger does not allocate.
 *  - One object per thread.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CCellDistanceField
{
    public:

    enum { MaxDistance = 4096 };    /**< the largest maximum distance and the largest width and depth */

    CCellDistanceField( void );

    /**
     *  @param marks one byte per cell, not 0 for a marked cell; rows of 'width' cells that start 'rowStride' bytes apart
     *  @param maxDistance distances above it are reported as this value; 1 to MaxDistance
     *  @return false, with the field empty, for a grid without cells, one that is too large or a maximum out of range
     */
    bool Compute( const UInt8* marks, UInt32 width, UInt32 depth, UInt32 rowStride, UInt32 maxDistance );

    UInt32 GetWidth( void ) const;

    UInt32 GetDepth( void ) const;

    /** The squared distance of cell ( x, z ), both in range, at most the square of the maximum distance */
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSquaredDistance( UInt32 x, UInt32 z ) const { return m_squared[ (size_t) z * m_width + x ]; }

    /** The distance of cell ( x, z ), both in range */
    Float32 GetDistance( UInt32 x, UInt32 z ) const;

    private:

    GUCEF::vector< UInt32 > m_squared;
    GUCEF::vector< UInt32 > m_columnDistance;   /**< distance to the nearest mark in the same column */
    GUCEF::vector< Int32 > m_apex;              /**< the columns whose parabolas form the lower envelope of a row */
    GUCEF::vector< Int32 > m_from;              /**< the first cell of the row for which that parabola is the lowest */
    UInt32 m_width;
    UInt32 m_depth;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H ? */
