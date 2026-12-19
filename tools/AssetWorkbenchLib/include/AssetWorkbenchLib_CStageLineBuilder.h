/*
 *  AssetWorkbenchLib: the vertices of the grid, the axes and the boxes that a stage draws as line sets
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

#ifndef ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#define ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#include "AssetWorkbenchLib_SStageLineVertex.h"
#define ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#endif /* ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the line segments (pairs of vertices) of what a stage draws with line sets: the grid in the ground plane, the axes and the
 *  twelve edges of a box. The vertices do not depend on an engine; the line set of a backend draws them.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageLineBuilder
{
    public:

    enum EDefaults
    {
        DefaultGridHalfCells = 8    /**< the grid has this many cells from the middle to its edge */
    };

    /** Adds the segment from (x1, y1, z1) to (x2, y2, z2) in one colour */
    static void AddLine( TStageLineVertexVector& lines, Float32 x1, Float32 y1, Float32 z1, Float32 x2, Float32 y2, Float32 z2,
                         Float32 red, Float32 green, Float32 blue );

    /** Adds the twelve edges of a box; nothing for an empty box or one with a position that is not finite */
    static void AddBoxLines( TStageLineVertexVector& lines, const GEOMETRY::CTAxisAlignedBox3D< Float32 >& box,
                             Float32 red, Float32 green, Float32 blue );

    /**
     *  Adds the lines of the grid in the plane y = 0: 'halfCells' cells of the size 'unit' on either side of the middle. The two
     *  middle lines are left out (the axes are drawn there); every fifth line is lighter
     */
    static void AddGridLines( TStageLineVertexVector& lines, Float32 unit, UInt32 halfCells );

    /** Adds the axes: x red and z blue as long as the grid is wide in both directions, y green half as long upwards */
    static void AddAxesLines( TStageLineVertexVector& lines, Float32 unit, UInt32 halfCells );

    private:

    CStageLineBuilder( void );
    CStageLineBuilder( const CStageLineBuilder& src );
    CStageLineBuilder& operator=( const CStageLineBuilder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H ? */
