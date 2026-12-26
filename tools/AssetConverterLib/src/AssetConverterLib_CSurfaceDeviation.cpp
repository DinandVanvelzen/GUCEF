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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <algorithm>

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#include "AssetConverterLib_CSurfaceDeviation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The most parts that a side of a triangle is divided in to measure its area */
static const UInt32 MostSideParts = 32;

/*-------------------------------------------------------------------------*/

/** The triangles of a surface to look for the closest point on; false when it has none that is valid */
static bool
BuildBvh( const Float32* positions, UInt32 vertexCount, const UInt32* indices, UInt32 indexCount, GEOMETRY::TFloat32TriangleMesh& mesh, GEOMETRY::TFloat32MeshBvh& bvh )
{GUCEF_TRACE;

    mesh.Reserve( vertexCount, indexCount / 3 );
    for ( UInt32 v=0; v<vertexCount; ++v )
        mesh.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( positions[ v*3 ], positions[ v*3+1 ], positions[ v*3+2 ] ) );
    for ( UInt32 i=0; i+2<indexCount; i+=3 )
        if ( indices[ i ] < vertexCount && indices[ i+1 ] < vertexCount && indices[ i+2 ] < vertexCount )
            mesh.AddTriangle( indices[ i ], indices[ i+1 ], indices[ i+2 ] );
    return !mesh.IsEmpty() && bvh.Build( mesh );
}

/*-------------------------------------------------------------------------*/

Float32
CSurfaceDeviation::Compute( const Float32* referencePositions, UInt32 referenceVertexCount,
                            const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount )
{GUCEF_TRACE;

    if ( GUCEF_NULL == referencePositions || 0 == referenceVertexCount || GUCEF_NULL == surfacePositions || GUCEF_NULL == surfaceIndices )
        return -1.0f;
    GEOMETRY::TFloat32TriangleMesh mesh;
    GEOMETRY::TFloat32MeshBvh bvh;
    if ( !BuildBvh( surfacePositions, surfaceVertexCount, surfaceIndices, surfaceIndexCount, mesh, bvh ) )
        return -1.0f;
    Float64 largest = 0.0;
    for ( UInt32 v=0; v<referenceVertexCount; ++v )
    {
        GEOMETRY::TFloat32MeshBvh::TClosestPoint closest;
        if ( !bvh.GetClosestPoint( GEOMETRY::TFloat32TriangleMesh::TPoint( referencePositions[ v*3 ], referencePositions[ v*3+1 ], referencePositions[ v*3+2 ] ), GUCEFCORE_FLOAT32MAX, closest ) )
            continue;
        const Float64 distance = sqrt( (Float64) closest.squaredDistance );
        if ( distance > largest )
            largest = distance;
    }
    return (Float32) largest;
}

/*-------------------------------------------------------------------------*/

Float32
CSurfaceDeviation::ComputeMissingPart( const Float32* referencePositions, UInt32 referenceVertexCount, const UInt32* referenceIndices, UInt32 referenceIndexCount,
                                       const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount, Float32 distance )
{GUCEF_TRACE;

    if ( GUCEF_NULL == referencePositions || GUCEF_NULL == referenceIndices || GUCEF_NULL == surfacePositions || GUCEF_NULL == surfaceIndices || !( distance > 0.0f ) )
        return -1.0f;
    GEOMETRY::TFloat32TriangleMesh mesh;
    GEOMETRY::TFloat32MeshBvh bvh;
    if ( !BuildBvh( surfacePositions, surfaceVertexCount, surfaceIndices, surfaceIndexCount, mesh, bvh ) )
        return -1.0f;
    Float64 whole = 0.0, missing = 0.0;
    for ( UInt32 i=0; i+2<referenceIndexCount; i+=3 )
    {
        if ( referenceIndices[ i ] >= referenceVertexCount || referenceIndices[ i+1 ] >= referenceVertexCount || referenceIndices[ i+2 ] >= referenceVertexCount )
            continue;
        const Float32* const a = &referencePositions[ referenceIndices[ i ] * 3 ];
        const Float32* const b = &referencePositions[ referenceIndices[ i+1 ] * 3 ];
        const Float32* const c = &referencePositions[ referenceIndices[ i+2 ] * 3 ];
        const MATH::TFloat32Vector3D corner( a[ 0 ], a[ 1 ], a[ 2 ] ), toB( b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] ), toC( c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] );
        const Float64 area = 0.5 * toB.Cross( toC ).GetLength();
        const Float32 longest = std::max( ( toC - toB ).GetLength(), std::max( toB.GetLength(), toC.GetLength() ) );
        if ( !( area > 0.0 ) || !( longest < GUCEFCORE_FLOAT32MAX ) )
            continue;
        // the triangle in equal ones, each with its area at its middle
        const UInt32 parts = longest < distance * MostSideParts ? (UInt32) ( longest / distance ) + 1 : MostSideParts;
        UInt32 outside = 0;
        for ( UInt32 u=0; u<parts; ++u )
            for ( UInt32 v=0; u+v<parts; ++v )
                for ( UInt32 half=0; half<2; ++half )
                {
                    if ( 1 == half && u + v + 2 > parts )
                        continue;
                    const Float32 middle = 0 == half ? 1.0f / 3.0f : 2.0f / 3.0f;
                    const MATH::TFloat32Vector3D point = corner + toB * ( ( u + middle ) / parts ) + toC * ( ( v + middle ) / parts );
                    GEOMETRY::TFloat32MeshBvh::TClosestPoint closest;
                    if ( !bvh.GetClosestPoint( GEOMETRY::TFloat32TriangleMesh::TPoint( point.x, point.y, point.z ), distance, closest ) )
                        ++outside;
                }
        whole += area;
        missing += area * outside / ( (Float64) parts * parts );
    }
    return whole > 0.0 ? (Float32) ( missing / whole ) : -1.0f;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceDeviation::AppendPart( const GUCEF::vector< Float32 >& partPositions, const GUCEF::vector< UInt32 >& partIndices,
                               GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    GUCEF::map< UInt32, UInt32 > renumber;
    for ( size_t i=0; i<partIndices.size(); ++i )
    {
        const UInt32 old = partIndices[ i ];
        if ( (size_t) old * 3 + 2 >= partPositions.size() )
            return;
        GUCEF::map< UInt32, UInt32 >::const_iterator found = renumber.find( old );
        UInt32 index;
        if ( found == renumber.end() )
        {
            index = (UInt32) ( positions.size() / 3 );
            renumber[ old ] = index;
            positions.push_back( partPositions[ (size_t) old * 3 ] );
            positions.push_back( partPositions[ (size_t) old * 3 + 1 ] );
            positions.push_back( partPositions[ (size_t) old * 3 + 2 ] );
        }
        else
            index = (*found).second;
        indices.push_back( index );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
