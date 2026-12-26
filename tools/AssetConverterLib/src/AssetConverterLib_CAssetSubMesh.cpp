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

/*-------------------------------------------------------------------------*/

/** Multiplies the vectors of a stream of 'stride' values each with the upper three rows of a matrix (its translation when 'isPoint'); at unit length when 'isUnit' */
static void
TransformStream( const MATH::TFloat32Matrix4D& matrix, GUCEF::vector< Float32 >& stream, UInt32 stride, bool isPoint, bool isUnit )
{GUCEF_TRACE;

    for ( size_t v=0; v+2<stream.size(); v+=stride )
    {
        const Float32 x = stream[ v ], y = stream[ v + 1 ], z = stream[ v + 2 ];
        Float32 moved[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            moved[ r ] = ( ( matrix( r, 0 ) * x + matrix( r, 1 ) * y ) + matrix( r, 2 ) * z ) + ( isPoint ? matrix( r, 3 ) : 0.0f );
        const Float32 length = isUnit ? sqrtf( ( moved[ 0 ] * moved[ 0 ] + moved[ 1 ] * moved[ 1 ] ) + moved[ 2 ] * moved[ 2 ] ) : 1.0f;
        for ( UInt32 r=0; r<3; ++r )
            stream[ v + r ] = length > 0.0f ? moved[ r ] / length : moved[ r ];
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::Transform( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    // the normals go with the transposed inverse: the cofactors with the sign of the determinant
    MATH::TFloat32Matrix4D normalMatrix = matrix;
    Float32 determinant = 0.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 r1 = ( r + 1 ) % 3, r2 = ( r + 2 ) % 3, c1 = ( c + 1 ) % 3, c2 = ( c + 2 ) % 3;
            normalMatrix( r, c ) = matrix( r1, c1 ) * matrix( r2, c2 ) - matrix( r1, c2 ) * matrix( r2, c1 );
            if ( 0 == r )
                determinant += matrix( r, c ) * normalMatrix( r, c );
        }
    const bool isMirrored = determinant < 0.0f;
    // the deltas of the normals keep their size next to a normal of unit length: the scale of the matrix goes out
    const Float32 scale = 0.0f != determinant ? powf( fabsf( determinant ), -2.0f / 3.0f ) * ( isMirrored ? -1.0f : 1.0f ) : 1.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            normalMatrix( r, c ) *= scale;

    TransformStream( matrix, positions, 3, true, false );
    TransformStream( normalMatrix, normals, 3, false, true );
    TransformStream( matrix, tangents, 4, false, true );
    for ( size_t m=0; m<morphTargets.size(); ++m )
    {
        TransformStream( matrix, morphTargets[ m ].positionDeltas, 3, false, false );
        TransformStream( normalMatrix, morphTargets[ m ].normalDeltas, 3, false, false );
        TransformStream( matrix, morphTargets[ m ].tangentDeltas, 3, false, false );
    }
    if ( isMirrored )
    {
        for ( size_t v=3; v<tangents.size(); v+=4 )
            tangents[ v ] = -tangents[ v ];
        ReverseWinding();
    }
}

/*-------------------------------------------------------------------------*/

/** Whether two streams of a vertex have the same number of values, or are both not there */
static bool
IsSameWidth( const CAssetSubMesh::TFloatVector& a, UInt32 verticesOfA, const CAssetSubMesh::TFloatVector& b, UInt32 verticesOfB )
{GUCEF_TRACE;

    return a.size() % verticesOfA == 0 && b.size() % verticesOfB == 0 && a.size() / verticesOfA == b.size() / verticesOfB;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::Append( const CAssetSubMesh& other )
{GUCEF_TRACE;

    const UInt32 vertices = GetVertexCount();
    const UInt32 added = other.GetVertexCount();
    if ( this == &other || materialIndex != other.materialIndex || coloursAreBaseColour != other.coloursAreBaseColour || hiddenBy != other.hiddenBy ||
         influencesPerVertex != other.influencesPerVertex || !morphTargets.empty() || !other.morphTargets.empty() || 0 == vertices || 0 == added )
        return false;
    bool isSame = IsSameWidth( normals, vertices, other.normals, added ) && IsSameWidth( tangents, vertices, other.tangents, added ) &&
                  IsSameWidth( colours, vertices, other.colours, added ) && IsSameWidth( masks, vertices, other.masks, added ) &&
                  joints.size() == (size_t) vertices * influencesPerVertex && other.joints.size() == (size_t) added * influencesPerVertex &&
                  weights.size() == joints.size() && other.weights.size() == other.joints.size();
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        isSame = isSame && IsSameWidth( uvSets[ u ], vertices, other.uvSets[ u ], added );
    if ( !isSame )
        return false;

    positions.insert( positions.end(), other.positions.begin(), other.positions.end() );
    normals.insert( normals.end(), other.normals.begin(), other.normals.end() );
    tangents.insert( tangents.end(), other.tangents.begin(), other.tangents.end() );
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        uvSets[ u ].insert( uvSets[ u ].end(), other.uvSets[ u ].begin(), other.uvSets[ u ].end() );
    colours.insert( colours.end(), other.colours.begin(), other.colours.end() );
    masks.insert( masks.end(), other.masks.begin(), other.masks.end() );
    joints.insert( joints.end(), other.joints.begin(), other.joints.end() );
    weights.insert( weights.end(), other.weights.begin(), other.weights.end() );
    indices.reserve( indices.size() + other.indices.size() );
    for ( size_t i=0; i<other.indices.size(); ++i )
        indices.push_back( vertices + other.indices[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::Clip( const Float32 low[ 3 ], const Float32 high[ 3 ] )
{GUCEF_TRACE;

    joints.clear();
    weights.clear();
    influencesPerVertex = 0;
    morphTargets.clear();
    const UInt32 vertices = GetVertexCount();
    if ( 0 == vertices )
        return;

    // the streams of the vertices, with what one vertex has of each
    TFloatVector* streams[ 5 + MaxUvSets ] = { &positions, &normals, &tangents, &colours, &masks };
    size_t widths[ 5 + MaxUvSets ];
    size_t width = 0;
    for ( UInt32 s=0; s<5+MaxUvSets; ++s )
    {
        if ( s >= 5 )
            streams[ s ] = &uvSets[ s-5 ];
        widths[ s ] = streams[ s ]->size() / vertices;
        width += widths[ s ];
    }

    TFloatVector corners( vertices * width );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        size_t at = v * width;
        for ( UInt32 s=0; s<5+MaxUvSets; ++s )
            for ( size_t c=0; c<widths[ s ]; ++c )
                corners[ at++ ] = ( *streams[ s ] )[ v * widths[ s ] + c ];
    }

    // a corner that a cut makes is known by the plane and the ends of the edge: both triangles of the edge get the same
    TUInt32Vector newIndices;
    TUInt32Vector polygon;
    TUInt32Vector rest;
    typedef GUCEF::map< UInt32, UInt32 > TCornerMap;
    typedef GUCEF::map< UInt32, TCornerMap > TEdgeMap;
    TEdgeMap cuts[ 6 ];
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        if ( indices[ t ] >= vertices || indices[ t+1 ] >= vertices || indices[ t+2 ] >= vertices )
            continue;
        polygon.assign( indices.begin() + t, indices.begin() + t + 3 );
        for ( UInt32 p=0; p<6 && !polygon.empty(); ++p )
        {
            const UInt32 axis = p / 2;
            const Float32 side = 0 == p % 2 ? 1.0f : -1.0f;
            const Float32 border = 0 == p % 2 ? low[ axis ] : high[ axis ];
            rest.clear();
            for ( size_t i=0; i<polygon.size(); ++i )
            {
                const UInt32 a = polygon[ i ];
                const UInt32 b = polygon[ ( i + 1 ) % polygon.size() ];
                const Float32 before = side * ( corners[ a * width + axis ] - border );
                const Float32 after = side * ( corners[ b * width + axis ] - border );
                if ( before >= 0.0f )
                    rest.push_back( a );
                if ( !( before > 0.0f && after < 0.0f ) && !( before < 0.0f && after > 0.0f ) )
                    continue;
                TCornerMap& ofEdge = cuts[ p ][ a < b ? a : b ];
                const UInt32 otherEnd = a < b ? b : a;
                TCornerMap::const_iterator made = ofEdge.find( otherEnd );
                if ( made == ofEdge.end() )
                {
                    const UInt32 corner = (UInt32) ( corners.size() / width );
                    const Float32 share = before / ( before - after );
                    corners.resize( corners.size() + width );
                    for ( size_t c=0; c<width; ++c )
                        corners[ corner * width + c ] = corners[ a * width + c ] + share * ( corners[ b * width + c ] - corners[ a * width + c ] );
                    corners[ corner * width + axis ] = border;
                    made = ofEdge.insert( TCornerMap::value_type( otherEnd, corner ) ).first;
                }
                rest.push_back( (*made).second );
            }
            polygon.swap( rest );
        }
        for ( size_t i=2; i<polygon.size(); ++i )
        {
            newIndices.push_back( polygon[ 0 ] );
            newIndices.push_back( polygon[ i-1 ] );
            newIndices.push_back( polygon[ i ] );
        }
    }

    for ( UInt32 s=0; s<5+MaxUvSets; ++s )
        streams[ s ]->clear();
    indices.clear();
    const UInt32 unused = (UInt32) -1;
    TUInt32Vector numbers( corners.size() / width, unused );
    UInt32 count = 0;
    for ( size_t i=0; i<newIndices.size(); ++i )
    {
        const UInt32 corner = newIndices[ i ];
        if ( unused == numbers[ corner ] )
        {
            numbers[ corner ] = count++;
            size_t at = corner * width;
            for ( UInt32 s=0; s<5+MaxUvSets; ++s )
                for ( size_t c=0; c<widths[ s ]; ++c )
                    streams[ s ]->push_back( corners[ at++ ] );
        }
        indices.push_back( numbers[ corner ] );
    }

    // the blend of two directions is shorter than they are
    for ( size_t n=0; n+2<normals.size(); n+=3 )
    {
        const Float32 length = sqrtf( normals[ n ] * normals[ n ] + normals[ n+1 ] * normals[ n+1 ] + normals[ n+2 ] * normals[ n+2 ] );
        for ( UInt32 c=0; c<3 && length > 0.0f; ++c )
            normals[ n+c ] /= length;
    }
    for ( size_t n=0; n+3<tangents.size(); n+=4 )
    {
        const Float32 length = sqrtf( tangents[ n ] * tangents[ n ] + tangents[ n+1 ] * tangents[ n+1 ] + tangents[ n+2 ] * tangents[ n+2 ] );
        for ( UInt32 c=0; c<3 && length > 0.0f; ++c )
            tangents[ n+c ] /= length;
        tangents[ n+3 ] = tangents[ n+3 ] < 0.0f ? -1.0f : 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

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
