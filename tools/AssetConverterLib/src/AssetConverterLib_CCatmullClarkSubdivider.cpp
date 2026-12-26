/*
 *  AssetConverterLib: Catmull-Clark subdivision of a submesh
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <string.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "AssetConverterLib_CCatmullClarkSubdivider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Float32 > TFloatVector;
typedef CCatmullClarkSubdivider::TUInt32Vector TUInt32Vector;

/** Working data of a polygon mesh: the vertices, and per face the corner vertices and the corner attributes (UV sets and colours, 'stride' floats per corner) */
class CPolygonMesh
{
    public:

    TFloatVector positions;
    TUInt32Vector faceStart;
    TUInt32Vector corners;
    TFloatVector attributes;
    UInt32 stride;

    CPolygonMesh( void ) : positions(), faceStart(), corners(), attributes(), stride( 0 ) { faceStart.push_back( 0 ); }

    UInt32 GetFaceCount( void ) const { return (UInt32) faceStart.size() - 1; }
};

/** Orders vertex numbers by their position */
class CPositionLess
{
    public:

    explicit CPositionLess( const TFloatVector& positions ) : m_positions( positions ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 x = m_positions[ (size_t) a * 3 + c ];
            const Float32 y = m_positions[ (size_t) b * 3 + c ];
            if ( x < y ) return true;
            if ( y < x ) return false;
        }
        return false;
    }

    private:

    const TFloatVector& m_positions;
};

MATH::TFloat32Vector3D
PositionOf( const TFloatVector& positions, UInt32 vertex )
{
    return MATH::TFloat32Vector3D( positions[ (size_t) vertex * 3 ], positions[ (size_t) vertex * 3 + 1 ], positions[ (size_t) vertex * 3 + 2 ] );
}

void
PushPosition( TFloatVector& positions, const MATH::TFloat32Vector3D& p )
{
    positions.push_back( p.x );
    positions.push_back( p.y );
    positions.push_back( p.z );
}

UInt64
EdgeKey( UInt32 a, UInt32 b )
{
    return a < b ? ( (UInt64) a << 32 ) | b : ( (UInt64) b << 32 ) | a;
}

/** The unnormalised normal of a polygon: its direction is the normal and its length twice the area (Newell) */
MATH::TFloat32Vector3D
PolygonNormal( const CPolygonMesh& mesh, UInt32 face )
{
    MATH::TFloat32Vector3D sum;
    const UInt32 first = mesh.faceStart[ face ];
    const UInt32 count = mesh.faceStart[ face + 1 ] - first;
    for ( UInt32 i=0; i<count; ++i )
    {
        const MATH::TFloat32Vector3D a = PositionOf( mesh.positions, mesh.corners[ first + i ] );
        const MATH::TFloat32Vector3D b = PositionOf( mesh.positions, mesh.corners[ first + ( i + 1 ) % count ] );
        sum += MATH::TFloat32Vector3D( ( a.y - b.y ) * ( a.z + b.z ), ( a.z - b.z ) * ( a.x + b.x ), ( a.x - b.x ) * ( a.y + b.y ) );
    }
    return sum;
}

/** One Catmull-Clark level */
void
SubdivideOnce( const CPolygonMesh& in, CPolygonMesh& out )
{GUCEF_TRACE;

    const UInt32 vertexCount = (UInt32) in.positions.size() / 3;
    const UInt32 faceCount = in.GetFaceCount();
    out = CPolygonMesh();
    out.stride = in.stride;

    // the face points
    GUCEF::vector< MATH::TFloat32Vector3D > facePoints( faceCount );
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        MATH::TFloat32Vector3D sum;
        const UInt32 count = in.faceStart[ f + 1 ] - in.faceStart[ f ];
        for ( UInt32 i=0; i<count; ++i )
            sum += PositionOf( in.positions, in.corners[ in.faceStart[ f ] + i ] );
        facePoints[ f ] = sum * ( 1.0f / (Float32) count );
    }

    // the edges: their end vertices and the faces on both sides
    typedef GUCEF::map< UInt64, UInt32 > TEdgeMap;
    TEdgeMap edgeMap;
    TUInt32Vector edgeA, edgeB, edgeFaces, edgeFace0, edgeFace1;
    TUInt32Vector cornerEdge( in.corners.size(), 0 );               // the edge from a corner to the next corner of its face
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        const UInt32 first = in.faceStart[ f ];
        const UInt32 count = in.faceStart[ f + 1 ] - first;
        for ( UInt32 i=0; i<count; ++i )
        {
            const UInt32 a = in.corners[ first + i ];
            const UInt32 b = in.corners[ first + ( i + 1 ) % count ];
            const UInt64 key = EdgeKey( a, b );
            TEdgeMap::const_iterator found = edgeMap.find( key );
            UInt32 edge = 0;
            if ( found == edgeMap.end() )
            {
                edge = (UInt32) edgeA.size();
                edgeMap[ key ] = edge;
                edgeA.push_back( a ); edgeB.push_back( b ); edgeFaces.push_back( 0 ); edgeFace0.push_back( f ); edgeFace1.push_back( f );
            }
            else
                edge = (*found).second;
            if ( 1 == edgeFaces[ edge ] )
                edgeFace1[ edge ] = f;
            ++edgeFaces[ edge ];
            cornerEdge[ first + i ] = edge;
        }
    }

    // the edge points and the sums that the new positions of the original vertices need
    const UInt32 edgeCount = (UInt32) edgeA.size();
    GUCEF::vector< MATH::TFloat32Vector3D > edgePoints( edgeCount );
    GUCEF::vector< MATH::TFloat32Vector3D > faceSums( vertexCount ), midSums( vertexCount ), boundarySums( vertexCount );
    TUInt32Vector faceValence( vertexCount, 0 ), edgeValence( vertexCount, 0 ), boundaryValence( vertexCount, 0 );
    for ( UInt32 e=0; e<edgeCount; ++e )
    {
        const MATH::TFloat32Vector3D pa = PositionOf( in.positions, edgeA[ e ] );
        const MATH::TFloat32Vector3D pb = PositionOf( in.positions, edgeB[ e ] );
        const MATH::TFloat32Vector3D mid = ( pa + pb ) * 0.5f;
        edgePoints[ e ] = 2 == edgeFaces[ e ] ? ( pa + pb + facePoints[ edgeFace0[ e ] ] + facePoints[ edgeFace1[ e ] ] ) * 0.25f : mid;
        const UInt32 ends[ 2 ] = { edgeA[ e ], edgeB[ e ] };
        const MATH::TFloat32Vector3D others[ 2 ] = { pb, pa };
        for ( UInt32 s=0; s<2; ++s )
        {
            ++edgeValence[ ends[ s ] ];
            midSums[ ends[ s ] ] += mid;
            if ( 2 != edgeFaces[ e ] )
            {
                ++boundaryValence[ ends[ s ] ];
                boundarySums[ ends[ s ] ] += others[ s ];
            }
        }
    }
    for ( UInt32 f=0; f<faceCount; ++f )
        for ( UInt32 c=in.faceStart[ f ]; c<in.faceStart[ f + 1 ]; ++c )
        {
            ++faceValence[ in.corners[ c ] ];
            faceSums[ in.corners[ c ] ] += facePoints[ f ];
        }

    // the vertices of the result: the moved original vertices, the edge points, the face points
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const MATH::TFloat32Vector3D p = PositionOf( in.positions, v );
        const UInt32 n = edgeValence[ v ];
        if ( 0 == boundaryValence[ v ] && n >= 3 && faceValence[ v ] > 0 )
        {
            const MATH::TFloat32Vector3D average = faceSums[ v ] * ( 1.0f / (Float32) faceValence[ v ] );
            const MATH::TFloat32Vector3D ring = midSums[ v ] * ( 1.0f / (Float32) n );
            PushPosition( out.positions, ( average + ring * 2.0f + p * (Float32) ( n - 3 ) ) * ( 1.0f / (Float32) n ) );
        }
        else
        if ( 2 == boundaryValence[ v ] )
            PushPosition( out.positions, ( p * 6.0f + boundarySums[ v ] ) * 0.125f );
        else
            PushPosition( out.positions, p );
    }
    for ( UInt32 e=0; e<edgeCount; ++e )
        PushPosition( out.positions, edgePoints[ e ] );
    for ( UInt32 f=0; f<faceCount; ++f )
        PushPosition( out.positions, facePoints[ f ] );

    // the quads: one per corner of every face, with the attributes of the corners interpolated linearly
    const UInt32 stride = in.stride;
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        const UInt32 first = in.faceStart[ f ];
        const UInt32 count = in.faceStart[ f + 1 ] - first;
        TFloatVector centre( stride, 0.0f );
        for ( UInt32 i=0; i<count; ++i )
            for ( UInt32 s=0; s<stride; ++s )
                centre[ s ] += in.attributes[ (size_t) ( first + i ) * stride + s ] / (Float32) count;
        for ( UInt32 i=0; i<count; ++i )
        {
            const UInt32 next = first + ( i + 1 ) % count;
            const UInt32 previous = first + ( i + count - 1 ) % count;
            const UInt32 here = first + i;
            out.corners.push_back( in.corners[ here ] );
            out.corners.push_back( vertexCount + cornerEdge[ here ] );
            out.corners.push_back( vertexCount + edgeCount + f );
            out.corners.push_back( vertexCount + cornerEdge[ previous ] );
            for ( UInt32 s=0; s<stride; ++s )
                out.attributes.push_back( in.attributes[ (size_t) here * stride + s ] );
            for ( UInt32 s=0; s<stride; ++s )
                out.attributes.push_back( 0.5f * ( in.attributes[ (size_t) here * stride + s ] + in.attributes[ (size_t) next * stride + s ] ) );
            for ( UInt32 s=0; s<stride; ++s )
                out.attributes.push_back( centre[ s ] );
            for ( UInt32 s=0; s<stride; ++s )
                out.attributes.push_back( 0.5f * ( in.attributes[ (size_t) here * stride + s ] + in.attributes[ (size_t) previous * stride + s ] ) );
            out.faceStart.push_back( (UInt32) out.corners.size() );
        }
    }
}

/** The polygons of the triangles: the triangles with the same face number are joined along their shared edges; false when a face is not one simple loop */
bool
BuildPolygons( const CAssetSubMesh& source, const TUInt32Vector& faceOfTriangle, const TUInt32Vector& welded, CPolygonMesh& mesh, UInt32 uvCount, bool hasColours, UInt32 weldedCount )
{GUCEF_TRACE;

    const UInt32 triangleCount = (UInt32) source.m_indices.size() / 3;
    mesh.stride = uvCount * 2 + ( hasColours ? 4 : 0 );
    mesh.positions.assign( (size_t) weldedCount * 3, 0.0f );
    for ( UInt32 v=0; v<(UInt32) welded.size(); ++v )
        for ( UInt32 c=0; c<3; ++c )
            mesh.positions[ (size_t) welded[ v ] * 3 + c ] = source.m_positions[ (size_t) v * 3 + c ];

    UInt32 t = 0;
    while ( t < triangleCount )
    {
        UInt32 end = t + 1;
        if ( !faceOfTriangle.empty() )
            while ( end < triangleCount && faceOfTriangle[ end ] == faceOfTriangle[ t ] )
                ++end;

        // the directed edges of the group; an edge that is used in both directions is inside the polygon
        typedef GUCEF::map< UInt64, UInt32 > TDirectedMap;
        TDirectedMap directed;                                  // (from, to) -> the source vertex at 'from' in the group
        for ( UInt32 g=t; g<end; ++g )
        {
            UInt32 sv[ 3 ], w[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                sv[ c ] = source.m_indices[ (size_t) g * 3 + c ];
                w[ c ] = welded[ sv[ c ] ];
            }
            if ( w[ 0 ] == w[ 1 ] || w[ 1 ] == w[ 2 ] || w[ 0 ] == w[ 2 ] )
                continue;
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt64 reverse = ( (UInt64) w[ ( c + 1 ) % 3 ] << 32 ) | w[ c ];
                TDirectedMap::iterator opposite = directed.find( reverse );
                if ( opposite != directed.end() )
                    directed.erase( opposite );
                else
                    directed[ ( (UInt64) w[ c ] << 32 ) | w[ ( c + 1 ) % 3 ] ] = sv[ c ];
            }
        }
        if ( directed.empty() )
        {
            t = end;
            continue;
        }

        // walk the loop
        GUCEF::map< UInt32, UInt32 > nextOf, sourceOf;
        for ( TDirectedMap::const_iterator d = directed.begin(); d != directed.end(); ++d )
        {
            const UInt32 from = (UInt32) ( (*d).first >> 32 );
            if ( nextOf.find( from ) != nextOf.end() )
                return false;                                   // a vertex that is left twice: not a simple loop
            nextOf[ from ] = (UInt32) ( (*d).first & 0xFFFFFFFFu );
            sourceOf[ from ] = (*d).second;
        }
        const UInt32 start = (*nextOf.begin()).first;
        UInt32 current = start;
        TUInt32Vector loop;
        do
        {
            loop.push_back( current );
            GUCEF::map< UInt32, UInt32 >::const_iterator n = nextOf.find( current );
            if ( n == nextOf.end() || loop.size() > nextOf.size() )
                return false;
            current = (*n).second;
        }
        while ( current != start );
        if ( loop.size() != nextOf.size() || loop.size() < 3 )
            return false;

        for ( size_t c=0; c<loop.size(); ++c )
        {
            const UInt32 sv = sourceOf[ loop[ c ] ];
            mesh.corners.push_back( loop[ c ] );
            for ( UInt32 s=0; s<uvCount; ++s )
            {
                mesh.attributes.push_back( source.m_uvSets[ s ][ (size_t) sv * 2 ] );
                mesh.attributes.push_back( source.m_uvSets[ s ][ (size_t) sv * 2 + 1 ] );
            }
            if ( hasColours )
                for ( UInt32 k=0; k<4; ++k )
                    mesh.attributes.push_back( source.m_colours[ (size_t) sv * 4 + k ] );
        }
        mesh.faceStart.push_back( (UInt32) mesh.corners.size() );
        t = end;
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

CCatmullClarkSubdivider::CCatmullClarkSubdivider( void )
    : m_maxTriangles( 4000000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CCatmullClarkSubdivider::SetMaxTriangles( UInt32 maxTriangles )
{GUCEF_TRACE;

    m_maxTriangles = maxTriangles;
}

/*-------------------------------------------------------------------------*/

UInt32
CCatmullClarkSubdivider::GetMaxTriangles( void ) const
{GUCEF_TRACE;

    return m_maxTriangles;
}

/*-------------------------------------------------------------------------*/

UInt32
CCatmullClarkSubdivider::Subdivide( const CAssetSubMesh& source, const TUInt32Vector& faceOfTriangle, UInt32 levels, CAssetSubMesh& result, TUInt32Vector& resultFaceOfTriangle ) const
{GUCEF_TRACE;

    const UInt32 vertexCount = source.GetVertexCount();
    const UInt32 triangleCount = (UInt32) source.m_indices.size() / 3;
    if ( 0 == levels || 0 == triangleCount || 0 == vertexCount || ( !faceOfTriangle.empty() && faceOfTriangle.size() != triangleCount ) )
        return 0;
    for ( size_t i=0; i<source.m_indices.size(); ++i )
        if ( source.m_indices[ i ] >= vertexCount )
            return 0;
    for ( size_t i=0; i<(size_t) vertexCount * 3; ++i )
        if ( !( source.m_positions[ i ] == source.m_positions[ i ] ) )
            return 0;                                           // not a number: the order of the positions is not defined

    // weld the vertices that share a position
    TUInt32Vector order( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
        order[ v ] = v;
    std::sort( order.begin(), order.end(), CPositionLess( source.m_positions ) );
    TUInt32Vector welded( vertexCount, 0 );
    UInt32 weldedCount = 0;
    for ( UInt32 o=0; o<vertexCount; ++o )
    {
        if ( o > 0 && !CPositionLess( source.m_positions )( order[ o - 1 ], order[ o ] ) )
            welded[ order[ o ] ] = weldedCount - 1;
        else
            welded[ order[ o ] ] = weldedCount++;
    }

    // smooth when the vertices at one position share their normal
    bool isSmooth = true;
    if ( source.HasNormals() )
    {
        TUInt32Vector firstOf( weldedCount, 0xFFFFFFFFu );
        TUInt32Vector isUniform( weldedCount, 1 );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            UInt32& first = firstOf[ welded[ v ] ];
            if ( 0xFFFFFFFFu == first )
                first = v;
            else
            if ( 0 != memcmp( &source.m_normals[ (size_t) first * 3 ], &source.m_normals[ (size_t) v * 3 ], 12 ) )
                isUniform[ welded[ v ] ] = 0;
        }
        UInt32 uniform = 0;
        for ( UInt32 w=0; w<weldedCount; ++w )
            uniform += isUniform[ w ];
        isSmooth = uniform * 2 >= weldedCount;
    }

    const UInt32 uvCount = source.GetUvSetCount();
    const bool hasColours = source.m_colours.size() == (size_t) vertexCount * 4;
    CPolygonMesh current;
    TUInt32Vector singles;
    if ( !BuildPolygons( source, faceOfTriangle, welded, current, uvCount, hasColours, weldedCount ) )
    {
        // a face that is not one simple loop: every triangle is a face
        current = CPolygonMesh();
        if ( !BuildPolygons( source, singles, welded, current, uvCount, hasColours, weldedCount ) )
            return 0;
    }

    UInt32 applied = 0;
    while ( applied < levels )
    {
        // a quad becomes four quads of two triangles: every corner of the faces makes a quad
        if ( (UInt64) current.corners.size() * 2 > m_maxTriangles )
            break;
        CPolygonMesh next;
        SubdivideOnce( current, next );
        current = next;
        ++applied;
    }
    if ( 0 == applied )
        return 0;

    // the result: a vertex per corner attribute set and normal
    result = CAssetSubMesh();
    result.m_materialIndex = source.m_materialIndex;
    result.m_coloursAreBaseColour = source.m_coloursAreBaseColour;
    result.m_hiddenBy = source.m_hiddenBy;
    const UInt32 faceCount = current.GetFaceCount();
    const UInt32 resultVertices = (UInt32) current.positions.size() / 3;
    TFloatVector vertexNormals;
    if ( isSmooth )
    {
        GUCEF::vector< MATH::TFloat32Vector3D > sums( resultVertices );
        for ( UInt32 f=0; f<faceCount; ++f )
        {
            const MATH::TFloat32Vector3D n = PolygonNormal( current, f );
            for ( UInt32 c=current.faceStart[ f ]; c<current.faceStart[ f + 1 ]; ++c )
                sums[ current.corners[ c ] ] += n;
        }
        for ( UInt32 v=0; v<resultVertices; ++v )
        {
            const Float32 length = sums[ v ].GetLength();
            const MATH::TFloat32Vector3D n = length > 0.0f ? sums[ v ] * ( 1.0f / length ) : MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
            vertexNormals.push_back( n.x ); vertexNormals.push_back( n.y ); vertexNormals.push_back( n.z );
        }
    }

    const UInt32 stride = current.stride;
    GUCEF::vector< Int32 > firstVariant( resultVertices, -1 );
    GUCEF::vector< Int32 > nextVariant;
    TUInt32Vector variantCorner, variantFace;
    resultFaceOfTriangle.clear();
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        MATH::TFloat32Vector3D faceNormal = PolygonNormal( current, f );
        const Float32 length = faceNormal.GetLength();
        faceNormal = length > 0.0f ? faceNormal * ( 1.0f / length ) : MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
        UInt32 quad[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 i=0; i<4; ++i )
        {
            const UInt32 corner = current.faceStart[ f ] + i;
            const UInt32 vertex = current.corners[ corner ];
            Float32 normal[ 3 ];
            if ( isSmooth )
            {
                normal[ 0 ] = vertexNormals[ (size_t) vertex * 3 ]; normal[ 1 ] = vertexNormals[ (size_t) vertex * 3 + 1 ]; normal[ 2 ] = vertexNormals[ (size_t) vertex * 3 + 2 ];
            }
            else
            {
                normal[ 0 ] = faceNormal.x; normal[ 1 ] = faceNormal.y; normal[ 2 ] = faceNormal.z;
            }
            Int32 found = -1;
            for ( Int32 variant = firstVariant[ vertex ]; variant >= 0 && found < 0; variant = nextVariant[ variant ] )
            {
                const UInt32 other = variantCorner[ variant ];
                bool isSame = isSmooth || variantFace[ variant ] == f;
                if ( isSame && stride > 0 )
                    isSame = 0 == memcmp( &current.attributes[ (size_t) corner * stride ], &current.attributes[ (size_t) other * stride ], stride * sizeof( Float32 ) );
                if ( isSame )
                    found = variant;
            }
            if ( found < 0 )
            {
                found = (Int32) variantCorner.size();
                nextVariant.push_back( firstVariant[ vertex ] );
                firstVariant[ vertex ] = found;
                variantCorner.push_back( corner );
                variantFace.push_back( f );
                result.m_positions.push_back( current.positions[ (size_t) vertex * 3 ] );
                result.m_positions.push_back( current.positions[ (size_t) vertex * 3 + 1 ] );
                result.m_positions.push_back( current.positions[ (size_t) vertex * 3 + 2 ] );
                result.m_normals.push_back( normal[ 0 ] ); result.m_normals.push_back( normal[ 1 ] ); result.m_normals.push_back( normal[ 2 ] );
                for ( UInt32 s=0; s<uvCount; ++s )
                {
                    result.m_uvSets[ s ].push_back( current.attributes[ (size_t) corner * stride + s * 2 ] );
                    result.m_uvSets[ s ].push_back( current.attributes[ (size_t) corner * stride + s * 2 + 1 ] );
                }
                if ( hasColours )
                    for ( UInt32 k=0; k<4; ++k )
                        result.m_colours.push_back( current.attributes[ (size_t) corner * stride + uvCount * 2 + k ] );
            }
            quad[ i ] = (UInt32) found;
        }
        result.m_indices.push_back( quad[ 0 ] ); result.m_indices.push_back( quad[ 1 ] ); result.m_indices.push_back( quad[ 2 ] );
        result.m_indices.push_back( quad[ 0 ] ); result.m_indices.push_back( quad[ 2 ] ); result.m_indices.push_back( quad[ 3 ] );
        resultFaceOfTriangle.push_back( f );
        resultFaceOfTriangle.push_back( f );
    }
    return applied;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
