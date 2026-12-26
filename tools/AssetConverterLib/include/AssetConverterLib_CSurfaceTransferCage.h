/*
 *  AssetConverterLib: from where the rays of a surface transfer start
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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H
#define ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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

class CSurfaceTransferShape;

/**
 *  In which direction, and how far, the surface of a source is searched from every point of the mesh that is left of it.
 *
 *  The directions are the averaged normals of the triangles at a place, weighted by angle, so they are continuous over hard edges and the
 *  rays of neighbouring triangles neither cross nor leave gaps. Where the triangles of opposite sides meet, as at the rim of a sheet, a
 *  corner has the average of the triangles on its own side.
 *
 *  The distances are 1.5 times the largest one that was measured between the two surfaces over the triangles around a place: at points
 *  inside the triangles and in both directions, because a flat triangle under a bulge has no distance at its corners. They are smoothed over
 *  the neighbouring places without falling below that, and are the same outwards and inwards.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CSurfaceTransferCage
{
    public:

    typedef MATH::TFloat32Vector3D TVector3;
    typedef GUCEF::vector< TVector3 > TVector3Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< bool > TBoolVector;

    /** The least distance as a part of the largest side of the mesh */
    static const Float32 LeastDistance;

    CSurfaceTransferCage( void );

    ~CSurfaceTransferCage();

    /**
     *  @param target the reduced mesh
     *  @param source the mesh it was made from
     *  @param isLeftOut per triangle of the source whether the target has none for it on purpose: its distance does not count. Empty for none
     *  @param maxDistance the largest distance as a part of the largest side of the mesh
     *  @param threadCount as of CPieceWork::Run()
     *  @return false when the distances could not be measured
     */
    bool Build( const CSurfaceTransferShape& target, const CSurfaceTransferShape& source, const TBoolVector& isLeftOut, Float32 maxDistance, UInt32 threadCount );

    /** The direction, of unit length, and the distance for the point with the weights 1 - u - v, u and v of the corners of a triangle of the target */
    void Get( UInt32 triangle, Float32 u, Float32 v, TVector3& direction, Float32& distance ) const;

    /** The largest distance that was measured, in units of the mesh; no more than the largest one that is searched */
    Float32 GetLargestDeviation( void ) const           { return m_largestDeviation; }

    /** The part of the surface of the target, 0 to 1, whose triangles are somewhere farther from the source than the largest distance */
    Float32 GetPartBeyond( void ) const                 { return m_partBeyond; }

    private:

    TVector3Vector m_directions;    /**< per corner of the triangles */
    TFloatVector m_distances;       /**< per corner of the triangles */
    Float32 m_largestDeviation;
    Float32 m_partBeyond;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H ? */
