/*
 *  AssetConverterLib: the geometric deviation of one surface from another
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

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The geometric deviation of a level of detail from the level it is made from: the largest distance from a vertex of the
 *  reference surface to the nearest point of the triangles of the other surface, in the units of the positions. The nearest
 *  triangle comes from the bounding volume hierarchy of gucefGEOMETRY.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceDeviation
{
    public:

    /**
     *  The deviation of the surface 'surfaceIndices' over 'surfacePositions' from the vertices of the reference.
     *  @param referencePositions 3 floats per vertex
     *  @param surfacePositions 3 floats per vertex
     *  @param surfaceIndices triangles, three vertex indices each
     *  @return the largest distance, -1 when the surface has no valid triangle or the reference no vertex
     */
    static Float32 Compute( const Float32* referencePositions, UInt32 referenceVertexCount,
                            const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount );

    /**
     *  The part of the area of the reference, from 0 to 1, that is farther than 'distance' from the surface. A hole in a large face
     *  counts with its area, where Compute() only knows the vertices around it.
     *  @return -1 when one of them has no valid triangle
     */
    static Float32 ComputeMissingPart( const Float32* referencePositions, UInt32 referenceVertexCount, const UInt32* referenceIndices, UInt32 referenceIndexCount,
                                       const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount, Float32 distance );

    /**
     *  Adds the triangles of a part of a surface, with only the vertices that they use, in the order of first use. It stops at an
     *  index beyond the vertices.
     *  @param partPositions 3 floats per vertex
     *  @param partIndices triangles, three vertex indices each
     */
    static void AppendPart( const GUCEF::vector< Float32 >& partPositions, const GUCEF::vector< UInt32 >& partIndices,
                            GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices );

    private:

    CSurfaceDeviation( void );
    ~CSurfaceDeviation();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */
