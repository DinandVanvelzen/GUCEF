/*
 *  assetpluginBLEND: Split normals of a Blender mesh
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

#include "assetpluginBLEND_CBlendNormalCalculator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVector;

/** An edge as the two vertices that it joins, ordered, with a corner that has it as the edge to its next corner */
class CEdgeEntry
{
    public:

    UInt64 key;
    UInt32 corner;

    bool operator<( const CEdgeEntry& other ) const
    {
        return key != other.key ? key < other.key : corner < other.corner;
    }
};

UInt64
EdgeKey( UInt32 a, UInt32 b )
{
    return a < b ? ( ( (UInt64) a << 32 ) | b ) : ( ( (UInt64) b << 32 ) | a );
}

class CMesh
{
    public:

    CMesh( const GUCEF::vector< Float32 >& positions, const GUCEF::vector< UInt32 >& faceOffsets, const GUCEF::vector< UInt32 >& cornerVerts )
        : m_positions( positions ), m_faceOffsets( faceOffsets ), m_cornerVerts( cornerVerts ) {}

    UInt32 FaceCount( void ) const { return (UInt32) m_faceOffsets.size() - 1; }
    UInt32 FaceStart( UInt32 f ) const { return m_faceOffsets[ f ]; }
    UInt32 FaceSize( UInt32 f ) const { return m_faceOffsets[ f + 1 ] - m_faceOffsets[ f ]; }
    UInt32 Vertex( UInt32 corner ) const { return m_cornerVerts[ corner ]; }

    TVector Position( UInt32 vertex ) const
    {
        return TVector( m_positions[ vertex * 3 ], m_positions[ vertex * 3 + 1 ], m_positions[ vertex * 3 + 2 ] );
    }

    UInt32 NextCorner( UInt32 face, UInt32 corner ) const
    {
        return corner + 1 < m_faceOffsets[ face + 1 ] ? corner + 1 : m_faceOffsets[ face ];
    }

    UInt32 PrevCorner( UInt32 face, UInt32 corner ) const
    {
        return corner > m_faceOffsets[ face ] ? corner - 1 : m_faceOffsets[ face + 1 ] - 1;
    }

    private:

    const GUCEF::vector< Float32 >& m_positions;
    const GUCEF::vector< UInt32 >& m_faceOffsets;
    const GUCEF::vector< UInt32 >& m_cornerVerts;
};

/** The unit normal of a face by Newell's method; the zero vector for a face without area */
TVector
FaceNormal( const CMesh& mesh, UInt32 face )
{
    Float32 x = 0, y = 0, z = 0;
    const UInt32 start = mesh.FaceStart( face );
    const UInt32 size = mesh.FaceSize( face );
    for ( UInt32 i=0; i<size; ++i )
    {
        const TVector a = mesh.Position( mesh.Vertex( start + i ) );
        const TVector b = mesh.Position( mesh.Vertex( start + ( i + 1 ) % size ) );
        x += ( a.y - b.y ) * ( a.z + b.z );
        y += ( a.z - b.z ) * ( a.x + b.x );
        z += ( a.x - b.x ) * ( a.y + b.y );
    }
    TVector unit;
    return TVector( x, y, z ).TryNormalize( unit, 1.0e-20f ) ? unit : TVector( 0.0f, 0.0f, 0.0f );
}

/** The unit direction from a vertex to another; the zero vector for the same position */
TVector
Direction( const CMesh& mesh, UInt32 from, UInt32 to )
{
    TVector unit;
    return ( mesh.Position( to ) - mesh.Position( from ) ).TryNormalize( unit, 1.0e-20f ) ? unit : TVector( 0.0f, 0.0f, 0.0f );
}

Float32
AngleBetween( const TVector& a, const TVector& b )
{
    const Float32 d = a.Dot( b );
    return d <= -1.0f ? 3.14159265358979323846f : ( d >= 1.0f ? 0.0f : acosf( d ) );
}

}

/*-------------------------------------------------------------------------*/

CBlendNormalCalculator::CBlendNormalCalculator( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendNormalCalculator::Calculate( const TFloatVector& positions, const TUInt32Vector& faceOffsets, const TUInt32Vector& cornerVerts, const TUInt8Vector& faceIsSmooth, const TUInt32Vector& sharpEdges, Float32 smoothAngle, const TInt16Vector& customNormals, TFloatVector& cornerNormals ) const
{GUCEF_TRACE;

    cornerNormals.assign( cornerVerts.size() * 3, 0.0f );
    if ( faceOffsets.size() < 2 )
        return;
    const CMesh mesh( positions, faceOffsets, cornerVerts );
    const UInt32 faceCount = mesh.FaceCount();
    const UInt32 cornerCount = (UInt32) cornerVerts.size();
    const bool hasCustom = customNormals.size() >= (size_t) cornerCount * 2;

    // face normals and the face of every corner
    GUCEF::vector< TVector > faceNormals;
    faceNormals.reserve( faceCount );
    TUInt32Vector faceOfCorner( cornerCount, 0 );
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        faceNormals.push_back( FaceNormal( mesh, f ) );
        for ( UInt32 c=mesh.FaceStart( f ); c<mesh.FaceStart( f ) + mesh.FaceSize( f ); ++c )
            faceOfCorner[ c ] = f;
    }

    // the edges: sorted, so the corners of an edge are a range
    GUCEF::vector< CEdgeEntry > edges;
    edges.reserve( cornerCount );
    for ( UInt32 f=0; f<faceCount; ++f )
        for ( UInt32 c=mesh.FaceStart( f ); c<mesh.FaceStart( f ) + mesh.FaceSize( f ); ++c )
        {
            CEdgeEntry entry;
            entry.key = EdgeKey( mesh.Vertex( c ), mesh.Vertex( mesh.NextCorner( f, c ) ) );
            entry.corner = c;
            edges.push_back( entry );
        }
    std::sort( edges.begin(), edges.end() );

    GUCEF::vector< UInt64 > sharpKeys;
    for ( size_t i=0; i+1<sharpEdges.size(); i+=2 )
        sharpKeys.push_back( EdgeKey( sharpEdges[ i ], sharpEdges[ i + 1 ] ) );
    std::sort( sharpKeys.begin(), sharpKeys.end() );
    const Float32 cosSmooth = smoothAngle >= 3.14159f ? -2.0f : cosf( smoothAngle );

    // for every corner: the corner on the other side of its edge to the next corner (the edge to the previous corner is
    // the edge of the previous corner), or none when the edge is sharp or a boundary
    const UInt32 none = 0xFFFFFFFFu;
    TUInt32Vector across( cornerCount, none );              // across[c]: the corner of the other face at the vertex of the loop c, over the edge c -> next
    for ( size_t e=0; e<edges.size(); )
    {
        size_t end = e + 1;
        while ( end < edges.size() && edges[ end ].key == edges[ e ].key )
            ++end;
        if ( 2 == end - e )
        {
            const UInt32 a = edges[ e ].corner, b = edges[ e + 1 ].corner;
            const UInt32 fa = faceOfCorner[ a ], fb = faceOfCorner[ b ];
            bool isSharp = 0 == faceIsSmooth[ fa ] || 0 == faceIsSmooth[ fb ] || fa == fb;
            if ( !isSharp && std::binary_search( sharpKeys.begin(), sharpKeys.end(), edges[ e ].key ) )
                isSharp = true;
            if ( !isSharp && cosSmooth > -1.5f && faceNormals[ fa ].Dot( faceNormals[ fb ] ) < cosSmooth )
                isSharp = true;
            if ( !isSharp )
            {
                // the loops a and b are the loops that have the edge as their edge to the next corner; the other
                // loop of the edge is looked up by the loop that is the start of the edge in that face
                across[ a ] = b;
                across[ b ] = a;
            }
        }
        e = end;
    }

    TUInt8Vector done( cornerCount, 0 );
    for ( UInt32 start=0; start<cornerCount; ++start )
    {
        if ( 0 != done[ start ] )
            continue;

        // the fan of the corner: walk over the edges that are not sharp, in both directions around the vertex
        const UInt32 pivot = mesh.Vertex( start );
        TUInt32Vector forward, backward;                    // corners reached over the previous edge, and over the next edge
        GUCEF::vector< UInt32 > forwardFar, backwardFar;    // the far vertex of the edge crossed to reach each
        bool isClosed = false;
        const UInt32 maxSteps = cornerCount;

        for ( UInt32 direction=0; direction<2 && !isClosed; ++direction )
        {
            UInt32 corner = start;
            bool leaveByPrev = 0 == direction;
            for ( UInt32 step=0; step<maxSteps; ++step )
            {
                const UInt32 face = faceOfCorner[ corner ];
                UInt32 shared;                          // the loop whose edge to its next corner is the edge that is crossed
                UInt32 farVertex;
                if ( leaveByPrev )
                {
                    shared = mesh.PrevCorner( face, corner );
                    farVertex = mesh.Vertex( shared );
                }
                else
                {
                    shared = corner;
                    farVertex = mesh.Vertex( mesh.NextCorner( face, corner ) );
                }
                const UInt32 otherLoop = across[ shared ];
                if ( none == otherLoop )
                    break;
                // the corner of the other face at the pivot
                const UInt32 otherFace = faceOfCorner[ otherLoop ];
                UInt32 entered;
                bool enteredByNext;
                if ( mesh.Vertex( otherLoop ) == pivot )
                {
                    entered = otherLoop;                // its edge to the next corner is the shared edge
                    enteredByNext = true;
                }
                else
                {
                    entered = mesh.NextCorner( otherFace, otherLoop );
                    enteredByNext = false;
                }
                if ( entered == start )
                {
                    isClosed = true;
                    ( 0 == direction ? forwardFar : backwardFar ).push_back( farVertex );
                    break;
                }
                ( 0 == direction ? forward : backward ).push_back( entered );
                ( 0 == direction ? forwardFar : backwardFar ).push_back( farVertex );
                corner = entered;
                leaveByPrev = enteredByNext;            // leave over the other edge of the corner than the one entered by
            }
        }

        // the corners of the fan in order, and the vertices of the edges between them
        TUInt32Vector fan;
        GUCEF::vector< UInt32 > crossings;
        for ( size_t i=backward.size(); i>0; --i )
            fan.push_back( backward[ i - 1 ] );
        for ( size_t i=backwardFar.size(); i>0 && !isClosed; --i )
            crossings.push_back( backwardFar[ i - 1 ] );
        fan.push_back( start );
        for ( size_t i=0; i<forward.size(); ++i )
            fan.push_back( forward[ i ] );
        for ( size_t i=0; i<forwardFar.size(); ++i )
            crossings.push_back( forwardFar[ i ] );
        if ( isClosed )
        {
            // a closed fan starts at its lowest corner and runs the way of the previous edges
            fan.assign( 1, start );
            for ( size_t i=0; i<forward.size(); ++i )
                fan.push_back( forward[ i ] );
            crossings = forwardFar;
            UInt32 lowest = 0;
            for ( size_t i=1; i<fan.size(); ++i )
                if ( fan[ i ] < fan[ lowest ] )
                    lowest = (UInt32) i;
            if ( lowest > 0 )
            {
                TUInt32Vector rotatedFan;
                GUCEF::vector< UInt32 > rotatedCrossings;
                for ( size_t i=0; i<fan.size(); ++i )
                {
                    rotatedFan.push_back( fan[ ( lowest + i ) % fan.size() ] );
                    rotatedCrossings.push_back( crossings[ ( lowest + i ) % crossings.size() ] );
                }
                fan = rotatedFan;
                crossings = rotatedCrossings;
            }
        }

        // the smooth normal of the fan: the face normals weighted by the angle of the corners
        TVector sum( 0.0f, 0.0f, 0.0f );
        for ( size_t i=0; i<fan.size(); ++i )
        {
            const UInt32 face = faceOfCorner[ fan[ i ] ];
            const TVector toNext = Direction( mesh, pivot, mesh.Vertex( mesh.NextCorner( face, fan[ i ] ) ) );
            const TVector toPrev = Direction( mesh, pivot, mesh.Vertex( mesh.PrevCorner( face, fan[ i ] ) ) );
            sum += faceNormals[ face ] * AngleBetween( toNext, toPrev );
        }
        TVector normal;
        if ( !sum.TryNormalize( normal, 1.0e-20f ) )
            normal = faceNormals[ faceOfCorner[ start ] ];

        // the edges that bound the fan: the edge of the first corner that is not crossed, and that of the last
        const UInt32 firstFace = faceOfCorner[ fan.front() ];
        const UInt32 lastFace = faceOfCorner[ fan.back() ];
        const UInt32 firstNext = mesh.Vertex( mesh.NextCorner( firstFace, fan.front() ) );
        const UInt32 firstPrev = mesh.Vertex( mesh.PrevCorner( firstFace, fan.front() ) );
        const UInt32 lastNext = mesh.Vertex( mesh.NextCorner( lastFace, fan.back() ) );
        const UInt32 lastPrev = mesh.Vertex( mesh.PrevCorner( lastFace, fan.back() ) );
        UInt32 orgVertex = firstNext, lastVertex = lastPrev;
        if ( fan.size() > 1 )
        {
            orgVertex = firstNext == crossings.front() ? firstPrev : firstNext;
            lastVertex = lastNext == crossings.back() ? lastPrev : lastNext;
            if ( isClosed )
                lastVertex = orgVertex;
        }

        if ( hasCustom )
        {
            GUCEF::vector< TVector > edgeVectors;
            for ( size_t i=0; i<crossings.size(); ++i )
                edgeVectors.push_back( Direction( mesh, pivot, crossings[ i ] ) );
            edgeVectors.push_back( Direction( mesh, pivot, lastVertex ) );
            CBlendLoopNormalSpace space;
            space.Define( normal, Direction( mesh, pivot, orgVertex ), Direction( mesh, pivot, lastVertex ), fan.size() > 1 ? &edgeVectors : GUCEF_NULL );
            for ( size_t i=0; i<fan.size(); ++i )
            {
                const TVector custom = space.Decode( &customNormals[ (size_t) fan[ i ] * 2 ] );
                cornerNormals[ (size_t) fan[ i ] * 3 ] = custom.x;
                cornerNormals[ (size_t) fan[ i ] * 3 + 1 ] = custom.y;
                cornerNormals[ (size_t) fan[ i ] * 3 + 2 ] = custom.z;
                done[ fan[ i ] ] = 1;
            }
        }
        else
            for ( size_t i=0; i<fan.size(); ++i )
            {
                cornerNormals[ (size_t) fan[ i ] * 3 ] = normal.x;
                cornerNormals[ (size_t) fan[ i ] * 3 + 1 ] = normal.y;
                cornerNormals[ (size_t) fan[ i ] * 3 + 2 ] = normal.z;
                done[ fan[ i ] ] = 1;
            }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
