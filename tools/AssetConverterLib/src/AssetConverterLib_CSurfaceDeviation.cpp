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

Float32
CSurfaceDeviation::Compute( const Float32* referencePositions, UInt32 referenceVertexCount,
                            const Float32* surfacePositions, UInt32 surfaceVertexCount, const UInt32* surfaceIndices, UInt32 surfaceIndexCount )
{GUCEF_TRACE;

    if ( GUCEF_NULL == referencePositions || 0 == referenceVertexCount || GUCEF_NULL == surfacePositions || GUCEF_NULL == surfaceIndices )
        return -1.0f;
    GEOMETRY::TFloat32TriangleMesh mesh;
    mesh.Reserve( surfaceVertexCount, surfaceIndexCount / 3 );
    for ( UInt32 v=0; v<surfaceVertexCount; ++v )
        mesh.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( surfacePositions[ v*3 ], surfacePositions[ v*3+1 ], surfacePositions[ v*3+2 ] ) );
    for ( UInt32 i=0; i+2<surfaceIndexCount; i+=3 )
        if ( surfaceIndices[ i ] < surfaceVertexCount && surfaceIndices[ i+1 ] < surfaceVertexCount && surfaceIndices[ i+2 ] < surfaceVertexCount )
            mesh.AddTriangle( surfaceIndices[ i ], surfaceIndices[ i+1 ], surfaceIndices[ i+2 ] );
    if ( mesh.IsEmpty() )
        return -1.0f;
    GEOMETRY::TFloat32MeshBvh bvh;
    if ( !bvh.Build( mesh ) )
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
