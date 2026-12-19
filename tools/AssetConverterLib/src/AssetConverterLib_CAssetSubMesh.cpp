/*
 *  AssetConverterLib: a submesh of the intermediate model: vertex streams, indices and morph targets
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

#include "AssetConverterLib_CAssetSubMesh.h"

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

CAssetSubMesh::CAssetSubMesh( void )
    : positions()
    , normals()
    , tangents()
    , colours()
    , masks()
    , joints()
    , weights()
    , influencesPerVertex( 0 )
    , indices()
    , materialIndex( -1 )
    , morphTargets()
    , coloursAreBaseColour( false )
    , hiddenBy( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( indices.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetUvSetCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<MaxUvSets; ++i )
        if ( !uvSets[ i ].empty() )
            count = i+1;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasNormals( void ) const
{GUCEF_TRACE;

    return !normals.empty() && normals.size() == positions.size();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasTangents( void ) const
{GUCEF_TRACE;

    return !tangents.empty() && tangents.size() / 4 == positions.size() / 3;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasBaseColourTint( void ) const
{GUCEF_TRACE;

    if ( !coloursAreBaseColour )
        return false;
    for ( size_t c=0; c<colours.size(); ++c )
        if ( colours[ c ] < 1.0f )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::IsSkinned( void ) const
{GUCEF_TRACE;

    return influencesPerVertex > 0 && !joints.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetUsedJointCount( void ) const
{GUCEF_TRACE;

    GUCEF::set< UInt32 > used;
    for ( size_t i=0; i<joints.size() && i<weights.size(); ++i )
        if ( weights[ i ] > 0.0f )
            used.insert( joints[ i ] );
    return (UInt32) used.size();
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::ReverseWinding( void )
{GUCEF_TRACE;

    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const UInt32 swap = indices[ i+1 ];
        indices[ i+1 ] = indices[ i+2 ];
        indices[ i+2 ] = swap;
    }
}

/** Appends the values of one vertex of a stream with 'width' values per vertex, when the stream is there */
static void
CopyVertex( const CAssetSubMesh::TFloatVector& source, CAssetSubMesh::TFloatVector& target, UInt32 vertex, UInt32 width, UInt32 vertexCount )
{GUCEF_TRACE;

    if ( 0 == width || source.size() != (size_t) vertexCount * width )
        return;
    for ( UInt32 c=0; c<width; ++c )
        target.push_back( source[ (size_t) vertex * width + c ] );
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::ExtractTriangles( const TUInt32Vector& triangles, CAssetSubMesh& out ) const
{GUCEF_TRACE;

    out = CAssetSubMesh();
    out.materialIndex = materialIndex;
    out.coloursAreBaseColour = coloursAreBaseColour;
    out.hiddenBy = hiddenBy;
    out.influencesPerVertex = influencesPerVertex;
    const UInt32 vertexCount = GetVertexCount();
    const UInt32 colourWidth = 0 == vertexCount ? 0 : (UInt32) ( colours.size() / vertexCount );
    const UInt32 influences = influencesPerVertex;
    for ( size_t t=0; t<morphTargets.size(); ++t )
    {
        CAssetMorphTarget target;
        target.name = morphTargets[ t ].name;
        target.defaultWeight = morphTargets[ t ].defaultWeight;
        out.morphTargets.push_back( target );
    }

    GUCEF::map< UInt32, UInt32 > newIndex;
    for ( size_t i=0; i<triangles.size(); ++i )
    {
        const size_t first = (size_t) triangles[ i ] * 3;
        if ( first + 2 >= indices.size() )
            continue;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = indices[ first + c ];
            GUCEF::map< UInt32, UInt32 >::iterator found = newIndex.find( vertex );
            if ( found != newIndex.end() )
            {
                out.indices.push_back( (*found).second );
                continue;
            }
            const UInt32 index = out.GetVertexCount();
            newIndex[ vertex ] = index;
            out.indices.push_back( index );
            CopyVertex( positions, out.positions, vertex, 3, vertexCount );
            CopyVertex( normals, out.normals, vertex, 3, vertexCount );
            CopyVertex( tangents, out.tangents, vertex, 4, vertexCount );
            for ( UInt32 u=0; u<MaxUvSets; ++u )
                CopyVertex( uvSets[ u ], out.uvSets[ u ], vertex, 2, vertexCount );
            CopyVertex( colours, out.colours, vertex, colourWidth, vertexCount );
            CopyVertex( masks, out.masks, vertex, 4, vertexCount );
            if ( influences > 0 && joints.size() == (size_t) vertexCount * influences && weights.size() == (size_t) vertexCount * influences )
            {
                for ( UInt32 k=0; k<influences; ++k )
                {
                    out.joints.push_back( joints[ (size_t) vertex * influences + k ] );
                    out.weights.push_back( weights[ (size_t) vertex * influences + k ] );
                }
            }
            for ( size_t t=0; t<morphTargets.size(); ++t )
            {
                CopyVertex( morphTargets[ t ].positionDeltas, out.morphTargets[ t ].positionDeltas, vertex, 3, vertexCount );
                CopyVertex( morphTargets[ t ].normalDeltas, out.morphTargets[ t ].normalDeltas, vertex, 3, vertexCount );
                CopyVertex( morphTargets[ t ].tangentDeltas, out.morphTargets[ t ].tangentDeltas, vertex, 3, vertexCount );
            }
        }
    }
    if ( out.joints.empty() )
        out.influencesPerVertex = 0;
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::GenerateFlatNormals( void )
{GUCEF_TRACE;

    const UInt32 vertexCount = GetVertexCount();
    if ( 0 == vertexCount || indices.size() < 3 )
        return;
    for ( size_t i=0; i<indices.size(); ++i )
        if ( indices[ i ] >= vertexCount )
            return;

    const CAssetSubMesh source( *this );
    const UInt32 colourWidth = (UInt32) ( source.colours.size() / vertexCount );
    const UInt32 influences = source.influencesPerVertex;
    const bool skinned = influences > 0 && source.joints.size() == (size_t) vertexCount * influences &&
                         source.weights.size() == (size_t) vertexCount * influences;
    positions.clear();
    normals.clear();
    tangents.clear();
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        uvSets[ u ].clear();
    colours.clear();
    masks.clear();
    joints.clear();
    weights.clear();
    indices.clear();
    for ( size_t t=0; t<morphTargets.size(); ++t )
    {
        morphTargets[ t ].positionDeltas.clear();
        morphTargets[ t ].normalDeltas.clear();
        morphTargets[ t ].tangentDeltas.clear();
    }

    // the vertices made of a vertex of the source, one per normal
    GUCEF::map< UInt32, TUInt32Vector > made;
    const size_t cornerCount = ( source.indices.size() / 3 ) * 3;
    for ( size_t i=0; i<cornerCount; i+=3 )
    {
        const Float32* a = &source.positions[ (size_t) source.indices[ i ] * 3 ];
        const Float32* b = &source.positions[ (size_t) source.indices[ i+1 ] * 3 ];
        const Float32* c = &source.positions[ (size_t) source.indices[ i+2 ] * 3 ];
        const Float64 ab[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
        const Float64 ac[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
        const Float64 n[ 3 ] = { ab[ 1 ] * ac[ 2 ] - ab[ 2 ] * ac[ 1 ], ab[ 2 ] * ac[ 0 ] - ab[ 0 ] * ac[ 2 ], ab[ 0 ] * ac[ 1 ] - ab[ 1 ] * ac[ 0 ] };
        const Float64 length = sqrt( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        // a triangle without an area has no face to take a normal from
        const Float32 normal[ 3 ] = { length > 0.0 ? (Float32) ( n[ 0 ] / length ) : 0.0f ,
                                      length > 0.0 ? (Float32) ( n[ 1 ] / length ) : 0.0f ,
                                      length > 0.0 ? (Float32) ( n[ 2 ] / length ) : 1.0f };
        for ( UInt32 corner=0; corner<3; ++corner )
        {
            const UInt32 vertex = source.indices[ i + corner ];
            TUInt32Vector& candidates = made[ vertex ];
            UInt32 index = GetVertexCount();
            for ( size_t k=0; k<candidates.size(); ++k )
            {
                const Float32* other = &normals[ (size_t) candidates[ k ] * 3 ];
                if ( other[ 0 ] * normal[ 0 ] + other[ 1 ] * normal[ 1 ] + other[ 2 ] * normal[ 2 ] > 0.99999f )
                {
                    index = candidates[ k ];
                    break;
                }
            }
            indices.push_back( index );
            if ( index < GetVertexCount() )
                continue;
            candidates.push_back( index );
            CopyVertex( source.positions, positions, vertex, 3, vertexCount );
            normals.push_back( normal[ 0 ] );
            normals.push_back( normal[ 1 ] );
            normals.push_back( normal[ 2 ] );
            for ( UInt32 u=0; u<MaxUvSets; ++u )
                CopyVertex( source.uvSets[ u ], uvSets[ u ], vertex, 2, vertexCount );
            CopyVertex( source.colours, colours, vertex, colourWidth, vertexCount );
            CopyVertex( source.masks, masks, vertex, 4, vertexCount );
            if ( skinned )
            {
                for ( UInt32 k=0; k<influences; ++k )
                {
                    joints.push_back( source.joints[ (size_t) vertex * influences + k ] );
                    weights.push_back( source.weights[ (size_t) vertex * influences + k ] );
                }
            }
            for ( size_t t=0; t<morphTargets.size(); ++t )
                CopyVertex( source.morphTargets[ t ].positionDeltas, morphTargets[ t ].positionDeltas, vertex, 3, vertexCount );
        }
    }
    if ( joints.empty() )
        influencesPerVertex = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
