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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_GEOMETRY_CTTRIANGLE3D_H
#include "gucefGEOMETRY_CTTriangle3D.h"
#define GUCEF_GEOMETRY_CTTRIANGLE3D_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLE3D_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H
#include "gucefGEOMETRY_CSteppedSurfaceQuery.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A triangle of a part */
CTTriangle3D< Float32 >
GetTriangle( const CSteppedSurfaceMeshPart& part, UInt32 firstIndex )
{GUCEF_TRACE;

    const Float32* a = part.GetVertex( part.GetIndex( firstIndex ) ).position;
    const Float32* b = part.GetVertex( part.GetIndex( firstIndex + 1 ) ).position;
    const Float32* c = part.GetVertex( part.GetIndex( firstIndex + 2 ) ).position;
    return CTTriangle3D< Float32 >( MATH::CTPoint3D< Float32 >( a[ 0 ], a[ 1 ], a[ 2 ] ), MATH::CTPoint3D< Float32 >( b[ 0 ], b[ 1 ], b[ 2 ] ), MATH::CTPoint3D< Float32 >( c[ 0 ], c[ 1 ], c[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

/** Twice the signed area of ( p, q, r ) seen from above, positive for the front side */
GUCEF_GEOMETRY_FORCE_INLINE Float32
GetArea( Float32 px, Float32 pz, Float32 qx, Float32 qz, Float32 rx, Float32 rz )
{
    return ( qz - pz ) * ( rx - px ) - ( qx - px ) * ( rz - pz );
}

/*-------------------------------------------------------------------------*/

/**
 *  Finds the triangle that has the place in it when seen from above, trying the one at 'start' first and going round.
 *  @param corners   nine numbers per triangle
 *  @param height    receives the height there
 *  @return the triangle, or 'count' when there is none
 */
GUCEF_GEOMETRY_FORCE_INLINE UInt32
FindTriangle( const Float32* corners, UInt32 count, UInt32 start, Float32 x, Float32 z, Float32 tolerance, Float32& height )
{
    for ( UInt32 tried=0, n=start; tried<count; ++tried, n = n+1 < count ? n+1 : 0 )
    {
        const Float32* a = corners + (size_t) n * 9;
        const Float32* b = a + 3;
        const Float32* c = b + 3;
        const Float32 weightA = GetArea( b[ 0 ], b[ 2 ], c[ 0 ], c[ 2 ], x, z );
        if ( weightA < -tolerance )
            continue;
        const Float32 weightB = GetArea( c[ 0 ], c[ 2 ], a[ 0 ], a[ 2 ], x, z );
        if ( weightB < -tolerance )
            continue;
        const Float32 weightC = GetArea( a[ 0 ], a[ 2 ], b[ 0 ], b[ 2 ], x, z );
        const Float32 sum = weightA + weightB + weightC;
        if ( weightC < -tolerance || !( sum > 0.0f ) )
            continue;
        height = ( a[ 1 ] * weightA + b[ 1 ] * weightB + c[ 1 ] * weightC ) / sum;
        return n;
    }
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteppedSurfaceQuery::CBox::CBox( void )
{GUCEF_TRACE;

    for ( UInt32 axis=0; axis<3; ++axis )
    {
        m_low[ axis ] = 0.0f;
        m_high[ axis ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceQuery::CBox::SetEmpty( void )
{GUCEF_TRACE;

    for ( UInt32 axis=0; axis<3; ++axis )
    {
        m_low[ axis ] = 1.0f;
        m_high[ axis ] = -1.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceQuery::CBox::Extend( const Float32* low, const Float32* high, bool isFirst )
{GUCEF_TRACE;

    for ( UInt32 axis=0; axis<3; ++axis )
    {
        if ( isFirst || low[ axis ] < m_low[ axis ] )
            m_low[ axis ] = low[ axis ];
        if ( isFirst || high[ axis ] > m_high[ axis ] )
            m_high[ axis ] = high[ axis ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::CBox::IsMetByRay( const Float32* origin, const Float32* direction, Float32 maxDistance ) const
{GUCEF_TRACE;

    Float32 enter = 0.0f;
    Float32 leave = maxDistance;
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        // a little larger than the box, so that rounding does not lose a triangle that lies in one of its sides
        const Float32 margin = 1.0e-3f;
        const Float32 low = m_low[ axis ] - margin;
        const Float32 high = m_high[ axis ] + margin;
        if ( m_low[ axis ] > m_high[ axis ] )
            return false;
        if ( 0.0f == direction[ axis ] )
        {
            if ( origin[ axis ] < low || origin[ axis ] > high )
                return false;
            continue;
        }
        const Float32 inverse = 1.0f / direction[ axis ];
        const Float32 first = ( low - origin[ axis ] ) * inverse;
        const Float32 second = ( high - origin[ axis ] ) * inverse;
        const Float32 nearest = first < second ? first : second;
        const Float32 farthest = first < second ? second : first;
        if ( nearest > enter )
            enter = nearest;
        if ( farthest < leave )
            leave = farthest;
        if ( enter > leave )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSteppedSurfaceQuery::CSteppedSurfaceQuery( void )
    : m_chunks()
    , m_groundTriangles()
    , m_firstTriangles()
    , m_chunkBoxes()
    , m_blockBoxes()
    , m_firstCellX( 0 )
    , m_firstCellZ( 0 )
    , m_chunksX( 0 )
    , m_chunksZ( 0 )
    , m_cellsPerChunk( 1 )
    , m_blocksPerSide( 1 )
    , m_cellSize( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::SetChunks( Int32 firstCellX, Int32 firstCellZ, UInt32 chunksX, UInt32 chunksZ, UInt32 cellsPerChunk, Float32 cellSize )
{GUCEF_TRACE;

    if ( 0 == chunksX || 0 == chunksZ || 0 == cellsPerChunk || !( cellSize > 0.0f ) )
        return false;
    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_chunksX = chunksX;
    m_chunksZ = chunksZ;
    m_cellsPerChunk = cellsPerChunk;
    m_blocksPerSide = ( cellsPerChunk + BlockSize - 1 ) / BlockSize;
    m_cellSize = cellSize;
    const size_t count = (size_t) chunksX * chunksZ;
    m_chunks.assign( count, static_cast< const CSteppedSurfaceMesh* >( GUCEF_NULL ) );
    m_groundTriangles.assign( count, TFloatVector() );
    m_firstTriangles.assign( count * cellsPerChunk * cellsPerChunk * StartsPerCell, 0 );
    m_chunkBoxes.assign( count, CBox() );
    m_blockBoxes.assign( count * m_blocksPerSide * m_blocksPerSide, CBox() );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CSteppedSurfaceQuery::GetTolerance( void ) const
{GUCEF_TRACE;

    // a point on the line between two triangles belongs to both
    return 1.0e-5f * m_cellSize * m_cellSize;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::SetChunk( UInt32 chunkX, UInt32 chunkZ, const CSteppedSurfaceMesh* mesh )
{GUCEF_TRACE;

    if ( chunkX >= m_chunksX || chunkZ >= m_chunksZ )
        return false;
    const size_t chunk = (size_t) chunkZ * m_chunksX + chunkX;
    if ( GUCEF_NULL == mesh )
    {
        m_chunks[ chunk ] = GUCEF_NULL;
        return true;
    }
    if ( mesh->GetCellCount() != m_cellsPerChunk || mesh->GetCellSize() != m_cellSize ||
         mesh->GetFirstCellX() != m_firstCellX + (Int32) ( chunkX * m_cellsPerChunk ) ||
         mesh->GetFirstCellZ() != m_firstCellZ + (Int32) ( chunkZ * m_cellsPerChunk ) )
        return false;
    m_chunks[ chunk ] = mesh;

    bool isFirst = true;
    CBox* blocks = &m_blockBoxes[ chunk * m_blocksPerSide * m_blocksPerSide ];
    for ( UInt32 block=0; block<m_blocksPerSide*m_blocksPerSide; ++block )
    {
        CBox& box = blocks[ block ];
        box.SetEmpty();
        bool isFirstOfBlock = true;
        const UInt32 firstI = ( block % m_blocksPerSide ) * BlockSize;
        const UInt32 firstJ = ( block / m_blocksPerSide ) * BlockSize;
        for ( UInt32 j=firstJ; j<firstJ+BlockSize && j<m_cellsPerChunk; ++j )
        {
            for ( UInt32 i=firstI; i<firstI+BlockSize && i<m_cellsPerChunk; ++i )
            {
                const CSteppedSurfaceCellRange& range = mesh->GetCellRange( i, j );
                if ( 0 == range.GetGroundIndexCount() )
                    continue;
                box.Extend( range.GetLow(), range.GetHigh(), isFirstOfBlock );
                m_chunkBoxes[ chunk ].Extend( range.GetLow(), range.GetHigh(), isFirst );
                isFirstOfBlock = false;
                isFirst = false;
            }
        }
    }
    const CSteppedSurfaceMeshPart& decks = mesh->GetDeckMesh();
    for ( UInt32 n=0; n<decks.GetVertexCount(); ++n )
    {
        m_chunkBoxes[ chunk ].Extend( decks.GetVertex( n ).position, decks.GetVertex( n ).position, isFirst );
        isFirst = false;
    }
    const CSteppedSurfaceMeshPart& ground = mesh->GetGround( 0 );
    TFloatVector& triangles = m_groundTriangles[ chunk ];
    triangles.resize( (size_t) ground.GetIndexCount() / 3 * FloatsPerTriangle );
    for ( size_t n=0; n<triangles.size()/3; ++n )
    {
        const Float32* corner = ground.GetVertex( ground.GetIndex( (UInt32) n ) ).position;
        for ( UInt32 axis=0; axis<3; ++axis )
            triangles[ n * 3 + axis ] = corner[ axis ];
    }
    // where to start looking in each part of a cell; the triangles of a square follow each other, so the first of the two
    const Float32 tolerance = GetTolerance();
    const Float32 step = m_cellSize / (Float32) StartsPerSide;
    UInt8* start = &m_firstTriangles[ chunk * m_cellsPerChunk * m_cellsPerChunk * StartsPerCell ];
    for ( UInt32 j=0; j<m_cellsPerChunk; ++j )
    {
        for ( UInt32 i=0; i<m_cellsPerChunk; ++i )
        {
            const CSteppedSurfaceCellRange& range = mesh->GetCellRange( i, j );
            const UInt32 count = range.GetGroundIndexCount() / 3;
            UInt32 last = 0;
            for ( UInt32 part=0; part<StartsPerCell; ++part, ++start )
            {
                *start = 0;
                if ( 0 == count )
                    continue;
                const Float32 x = (Float32) i * m_cellSize + ( (Float32) ( part % StartsPerSide ) + 0.5f ) * step;
                const Float32 z = (Float32) j * m_cellSize + ( (Float32) ( part / StartsPerSide ) + 0.5f ) * step;
                Float32 height = 0.0f;
                const UInt32 found = FindTriangle( &triangles[ (size_t) range.GetGroundFirstIndex() * 3 ], count, last, x, z, tolerance, height );
                if ( found >= count )
                    continue;
                last = found & ~1u;
                *start = (UInt8) ( last < 256 ? last : 0 );
            }
        }
    }
    if ( isFirst )
        m_chunks[ chunk ] = GUCEF_NULL;    // nothing to hit
    return true;
}

/*-------------------------------------------------------------------------*/

const CSteppedSurfaceMesh*
CSteppedSurfaceQuery::FindChunk( Int32 cellX, Int32 cellZ, UInt32& i, UInt32& j, UInt32* chunk ) const
{GUCEF_TRACE;

    const Int32 x = cellX - m_firstCellX;
    const Int32 z = cellZ - m_firstCellZ;
    if ( x < 0 || z < 0 )
        return GUCEF_NULL;
    const UInt32 chunkX = (UInt32) x / m_cellsPerChunk;
    const UInt32 chunkZ = (UInt32) z / m_cellsPerChunk;
    if ( chunkX >= m_chunksX || chunkZ >= m_chunksZ )
        return GUCEF_NULL;
    i = (UInt32) x % m_cellsPerChunk;
    j = (UInt32) z % m_cellsPerChunk;
    if ( GUCEF_NULL != chunk )
        *chunk = chunkZ * m_chunksX + chunkX;
    return m_chunks[ (size_t) chunkZ * m_chunksX + chunkX ];
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::TryGetCellHeight( Int32 cellX, Int32 cellZ, Float32 x, Float32 z, Float32& height, TVector* normal, CSteppedSurfaceHit* hit ) const
{GUCEF_TRACE;

    UInt32 i = 0;
    UInt32 j = 0;
    UInt32 chunk = 0;
    const CSteppedSurfaceMesh* mesh = FindChunk( cellX, cellZ, i, j, &chunk );
    if ( GUCEF_NULL == mesh )
        return false;
    const CSteppedSurfaceCellRange& range = mesh->GetCellRange( i, j );
    if ( 0 == range.GetGroundIndexCount() )
        return false;
    const Float32 localX = x - (Float32) mesh->GetFirstCellX() * m_cellSize;
    const Float32 localZ = z - (Float32) mesh->GetFirstCellZ() * m_cellSize;
    const Float32* const corners = &m_groundTriangles[ chunk ][ (size_t) range.GetGroundFirstIndex() * 3 ];
    const Float32 toPart = (Float32) StartsPerSide / m_cellSize;
    const Int32 partX = (Int32) ( ( localX - (Float32) i * m_cellSize ) * toPart );
    const Int32 partZ = (Int32) ( ( localZ - (Float32) j * m_cellSize ) * toPart );
    const UInt32 count = range.GetGroundIndexCount() / 3;
    UInt32 start = 0;
    if ( partX >= 0 && partX < StartsPerSide && partZ >= 0 && partZ < StartsPerSide )
        start = m_firstTriangles[ ( ( (size_t) chunk * m_cellsPerChunk + j ) * m_cellsPerChunk + i ) * StartsPerCell + (size_t) ( partZ * StartsPerSide + partX ) ];
    const UInt32 n = FindTriangle( corners, count, start < count ? start : 0, localX, localZ, GetTolerance(), height );
    if ( n >= count )
        return false;
    if ( GUCEF_NULL != normal )
        *normal = GetTriangle( mesh->GetGround( 0 ), range.GetGroundFirstIndex() + n * 3 ).GetNormal().AsVector();
    if ( GUCEF_NULL != hit )
    {
        hit->SetCellX( cellX );
        hit->SetCellZ( cellZ );
        hit->SetSurfaceType( range.GetSurfaceType() );
        hit->SetSurfaceKind( SURFACEKIND_GROUND );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::TryGetGroundHeight( Float32 x, Float32 z, Float32& height, TVector* normal, CSteppedSurfaceHit* hit ) const
{GUCEF_TRACE;

    const Float32 cellX = floorf( x / m_cellSize );
    const Float32 cellZ = floorf( z / m_cellSize );
    if ( !( cellX > -1.0e6f && cellX < 1.0e6f && cellZ > -1.0e6f && cellZ < 1.0e6f ) )
        return false;
    if ( TryGetCellHeight( (Int32) cellX, (Int32) cellZ, x, z, height, normal, hit ) )
        return true;
    // the movement of the edges is less than half a cell, so only the neighbours towards the nearest corner can cover it
    const Int32 stepX = x / m_cellSize - cellX < 0.5f ? -1 : 1;
    const Int32 stepZ = z / m_cellSize - cellZ < 0.5f ? -1 : 1;
    return TryGetCellHeight( (Int32) cellX + stepX, (Int32) cellZ, x, z, height, normal, hit ) ||
           TryGetCellHeight( (Int32) cellX, (Int32) cellZ + stepZ, x, z, height, normal, hit ) ||
           TryGetCellHeight( (Int32) cellX + stepX, (Int32) cellZ + stepZ, x, z, height, normal, hit );
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::TryGetDeckHeight( Float32 x, Float32 z, Float32& height ) const
{GUCEF_TRACE;

    const Float32 cellX = floorf( x / m_cellSize );
    const Float32 cellZ = floorf( z / m_cellSize );
    if ( !( cellX > -1.0e6f && cellX < 1.0e6f && cellZ > -1.0e6f && cellZ < 1.0e6f ) )
        return false;
    UInt32 i = 0;
    UInt32 j = 0;
    const CSteppedSurfaceMesh* mesh = FindChunk( (Int32) cellX, (Int32) cellZ, i, j );
    if ( GUCEF_NULL == mesh )
        return false;
    const Float32 u = x / m_cellSize - cellX;
    const Float32 v = z / m_cellSize - cellZ;
    bool found = false;
    const GUCEF::vector< CSteppedSurfaceDeck >& decks = mesh->GetDecks();
    for ( size_t n=0; n<decks.size(); ++n )
    {
        const CSteppedSurfaceDeck& deck = decks[ n ];
        if ( deck.GetI() != i || deck.GetJ() != j )
            continue;
        // the two triangles that are drawn: ( 0, 2, 3 ) and ( 0, 3, 1 )
        const Float32* h = deck.GetHeights();
        const Float32 candidate = v > u ? h[ 0 ] + ( h[ 2 ] - h[ 0 ] ) * v + ( h[ 3 ] - h[ 2 ] ) * u : h[ 0 ] + ( h[ 1 ] - h[ 0 ] ) * u + ( h[ 3 ] - h[ 1 ] ) * v;
        if ( !found || candidate > height )
            height = candidate;
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceQuery::RayCastChunk( UInt32 chunk, const CTRay3D< Float32 >& ray, Float32 maxDistance, bool& found, SRayCastResult< Float32 >& result, CSteppedSurfaceHit& hit ) const
{GUCEF_TRACE;

    const CSteppedSurfaceMesh& mesh = *m_chunks[ chunk ];
    const Float32 offsetX = (Float32) mesh.GetFirstCellX() * m_cellSize;
    const Float32 offsetZ = (Float32) mesh.GetFirstCellZ() * m_cellSize;
    const CTRay3D< Float32 > local( TPoint( ray.origin.x - offsetX, ray.origin.y, ray.origin.z - offsetZ ), ray.direction );
    const Float32 origin[ 3 ] = { local.origin.x, local.origin.y, local.origin.z };
    const Float32 direction[ 3 ] = { ray.direction.AsVector().x, ray.direction.AsVector().y, ray.direction.AsVector().z };
    Float32 distance = found ? result.distance : maxDistance;
    if ( !m_chunkBoxes[ chunk ].IsMetByRay( origin, direction, distance ) )
        return;

    SRayCastResult< Float32 > candidate;
    bool foundHere = false;
    const CBox* blocks = &m_blockBoxes[ (size_t) chunk * m_blocksPerSide * m_blocksPerSide ];
    for ( UInt32 block=0; block<m_blocksPerSide*m_blocksPerSide; ++block )
    {
        if ( !blocks[ block ].IsMetByRay( origin, direction, distance ) )
            continue;
        const UInt32 firstI = ( block % m_blocksPerSide ) * BlockSize;
        const UInt32 firstJ = ( block / m_blocksPerSide ) * BlockSize;
        for ( UInt32 j=firstJ; j<firstJ+BlockSize && j<m_cellsPerChunk; ++j )
        {
            for ( UInt32 i=firstI; i<firstI+BlockSize && i<m_cellsPerChunk; ++i )
            {
                const CSteppedSurfaceCellRange& range = mesh.GetCellRange( i, j );
                if ( 0 == range.GetGroundIndexCount() )
                    continue;
                CBox box;
                box.Extend( range.GetLow(), range.GetHigh(), true );
                if ( !box.IsMetByRay( origin, direction, distance ) )
                    continue;
                for ( UInt32 kind=0; kind<2; ++kind )
                {
                    const CSteppedSurfaceMeshPart& part = 0 == kind ? mesh.GetGround( 0 ) : mesh.GetWalls( 0 );
                    const UInt32 firstIndex = 0 == kind ? range.GetGroundFirstIndex() : range.GetWallFirstIndex();
                    const UInt32 indexCount = 0 == kind ? range.GetGroundIndexCount() : range.GetWallIndexCount();
                    for ( UInt32 n=0; n<indexCount; n+=3 )
                    {
                        if ( !GetTriangle( part, firstIndex + n ).RayCast( local, distance, candidate ) || ( ( found || foundHere ) && candidate.distance >= distance ) )
                            continue;
                        result = candidate;
                        distance = candidate.distance;
                        foundHere = true;
                        hit.SetCellX( mesh.GetFirstCellX() + (Int32) i );
                        hit.SetCellZ( mesh.GetFirstCellZ() + (Int32) j );
                        hit.SetSurfaceType( range.GetSurfaceType() );
                        hit.SetSurfaceKind( (UInt8) ( 0 == kind ? SURFACEKIND_GROUND : SURFACEKIND_WALL ) );
                    }
                }
            }
        }
    }

    const CSteppedSurfaceMeshPart& decks = mesh.GetDeckMesh();
    for ( UInt32 n=0; n<decks.GetIndexCount(); n+=3 )
    {
        const CTTriangle3D< Float32 > triangle = GetTriangle( decks, n );
        if ( !triangle.RayCast( local, distance, candidate ) || ( ( found || foundHere ) && candidate.distance >= distance ) )
            continue;
        result = candidate;
        distance = candidate.distance;
        foundHere = true;
        const TPoint centre = triangle.GetCentroid();
        hit.SetCellX( mesh.GetFirstCellX() + (Int32) floorf( centre.x / m_cellSize ) );
        hit.SetCellZ( mesh.GetFirstCellZ() + (Int32) floorf( centre.z / m_cellSize ) );
        hit.SetSurfaceType( 0 );
        hit.SetSurfaceKind( (UInt8) SURFACEKIND_DECK );
    }

    if ( foundHere )
    {
        found = true;
        result.point.x += offsetX;
        result.point.z += offsetZ;
        result.featureIndex = -1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceQuery::RayCast( const CTRay3D< Float32 >& ray, Float32 maxDistance, SRayCastResult< Float32 >& result, CSteppedSurfaceHit* hit ) const
{GUCEF_TRACE;

    if ( !ray.origin.IsFinite() || !ray.direction.AsVector().IsFinite() || !( maxDistance >= 0.0f ) )
        return false;
    bool found = false;
    SRayCastResult< Float32 > nearest;
    CSteppedSurfaceHit nearestHit;
    for ( size_t n=0; n<m_chunks.size(); ++n )
    {
        if ( GUCEF_NULL != m_chunks[ n ] )
            RayCastChunk( (UInt32) n, ray, maxDistance, found, nearest, nearestHit );
    }
    if ( !found )
        return false;
    result = nearest;
    if ( GUCEF_NULL != hit )
        *hit = nearestHit;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
