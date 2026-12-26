/*
 *  AssetConverterLib: texture coordinates of the reduced levels of a mesh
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

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#include "AssetConverterLib_CLevelTextureFitter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CLevelTextureFitter::NoIndex;

/** Texture coordinates of two vertices at one place that differ less than this are the same: a tenth of a texel of a texture of 1024 */
static const Float32 SameUv = 1.0e-4f;

/** The full detail around a triangle: this many times the distance from its middle to its farthest corner */
static const Float64 RegionSize = 1.25;

/** And for corners that are in one island but not connected in that region */
static const Float64 WideRegionSize = 3.0;

/** A connected triangle that shows places this part of its size away, on average, is compared with what the islands offer */
static const Float64 DoubtfulPart = 0.25;

/** More than any distance */
static const Float64 Farthest = 1.0e+300;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLevelTextureFitter::CLevelTextureFitter( CAssetSubMesh& subMesh )
    : m_subMesh( subMesh )
    , m_mesh()
    , m_bvh()
    , m_isUsable( false )
    , m_uvSet( 0 )
    , m_places()
    , m_nextAtPlace()
    , m_points()
    , m_islands()
    , m_region()
    , m_groups()
    , m_pointTriangle()
    , m_patch()
    , m_patchScale( 0.0 )
    , m_sources()
    , m_addedUvs( CAssetSubMesh::MaxUvSets )
    , m_addedTangents()
    , m_copies()
{GUCEF_TRACE;

    while ( m_uvSet < CAssetSubMesh::MaxUvSets && subMesh.m_uvSets[ m_uvSet ].empty() )
        ++m_uvSet;
    if ( CAssetSubMesh::MaxUvSets == m_uvSet || !CIndexOrderOptimiser::IsComplete( subMesh ) )
        return;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    m_mesh.Reserve( vertexCount, subMesh.GetTriangleCount() );
    for ( size_t v=0; v<vertexCount; ++v )
        m_mesh.AddVertex( TPoint( subMesh.m_positions[ v*3 ], subMesh.m_positions[ v*3+1 ], subMesh.m_positions[ v*3+2 ] ) );
    m_mesh.indices = subMesh.m_indices;
    m_isUsable = m_bvh.Build( m_mesh );
    if ( m_isUsable )
        FindPoints();
}

/*-------------------------------------------------------------------------*/

CLevelTextureFitter::~CLevelTextureFitter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLevelTextureFitter::IsSamePoint( UInt32 a, UInt32 b ) const
{GUCEF_TRACE;

    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
    {
        const CAssetSubMesh::TFloatVector& uvs = m_subMesh.m_uvSets[ u ];
        if ( !uvs.empty() && ( fabsf( uvs[ (size_t) a*2 ] - uvs[ (size_t) b*2 ] ) > SameUv || fabsf( uvs[ (size_t) a*2+1 ] - uvs[ (size_t) b*2+1 ] ) > SameUv ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelTextureFitter::FindRoot( TUInt32Vector& parents, UInt32 index )
{GUCEF_TRACE;

    while ( parents[ index ] != index )
    {
        parents[ index ] = parents[ parents[ index ] ];
        index = parents[ index ];
    }
    return index;
}

/*-------------------------------------------------------------------------*/

void
CLevelTextureFitter::FindPoints( void )
{GUCEF_TRACE;

    const UInt32 vertexCount = m_mesh.GetVertexCount();
    m_places.resize( vertexCount );
    m_nextAtPlace.assign( vertexCount, NoIndex );
    m_points.resize( vertexCount );
    m_pointTriangle.assign( vertexCount, NoIndex );

    typedef GUCEF::map< Float64, UInt32 > TAlongZ;
    typedef GUCEF::map< Float64, TAlongZ > TAlongY;
    typedef GUCEF::map< Float64, TAlongY > TAlongX;
    TAlongX firstAt;
    TUInt32Vector lastAtPlace( vertexCount, NoIndex );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const TPoint& at = m_mesh.vertices[ v ];
        TAlongZ& line = firstAt[ at.x ][ at.y ];
        TAlongZ::const_iterator found = line.find( at.z );
        const UInt32 first = found == line.end() ? v : (*found).second;
        m_places[ v ] = first;
        m_points[ v ] = v;
        if ( first == v )
            line[ at.z ] = v;
        else
        {
            for ( UInt32 other=first; NoIndex != other; other=m_nextAtPlace[ other ] )
                if ( m_points[ other ] == other && IsSamePoint( other, v ) )
                {
                    m_points[ v ] = other;
                    break;
                }
            m_nextAtPlace[ lastAtPlace[ first ] ] = v;
        }
        lastAtPlace[ first ] = v;
    }

    m_islands.resize( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
        m_islands[ v ] = v;
    for ( size_t i=0; i+2<m_mesh.indices.size(); i+=3 )
    {
        const UInt32 root = FindRoot( m_islands, m_points[ m_mesh.indices[ i ] ] );
        m_islands[ FindRoot( m_islands, m_points[ m_mesh.indices[ i+1 ] ] ) ] = root;
        m_islands[ FindRoot( m_islands, m_points[ m_mesh.indices[ i+2 ] ] ) ] = root;
    }
}

/*-------------------------------------------------------------------------*/

void
CLevelTextureFitter::CollectRegion( const TPoint& centre, Float64 radius, const TVector* normal )
{GUCEF_TRACE;

    const TVector reach( radius, radius, radius );
    m_region.clear();
    CTriangleCollector collector( m_region );
    m_bvh.QueryBox( TBvh::TBox( centre - reach, centre + reach ), collector );
    size_t kept = 0;
    for ( size_t r=0; r<m_region.size(); ++r )
        if ( ( GUCEF_NULL == normal || m_bvh.GetFaceNormal( m_region[ r ] ).Dot( *normal ) > 0.0 ) &&
             m_mesh.GetTriangle( m_region[ r ] ).GetSquaredDistance( centre ) <= radius * radius )
            m_region[ kept++ ] = m_region[ r ];
    m_region.resize( kept );
    ConnectRegion();
}

/*-------------------------------------------------------------------------*/

void
CLevelTextureFitter::ConnectRegion( void )
{GUCEF_TRACE;

    m_groups.resize( m_region.size() );
    for ( size_t r=0; r<m_region.size(); ++r )
    {
        m_groups[ r ] = (UInt32) r;
        for ( UInt32 c=0; c<3; ++c )
            m_pointTriangle[ m_points[ m_mesh.indices[ (size_t) m_region[ r ]*3+c ] ] ] = NoIndex;
    }
    for ( size_t r=0; r<m_region.size(); ++r )
        for ( UInt32 c=0; c<3; ++c )
        {
            UInt32& first = m_pointTriangle[ m_points[ m_mesh.indices[ (size_t) m_region[ r ]*3+c ] ] ];
            if ( NoIndex == first )
                first = (UInt32) r;
            else
                m_groups[ FindRoot( m_groups, (UInt32) r ) ] = FindRoot( m_groups, first );
        }
    for ( size_t r=0; r<m_region.size(); ++r )
        m_groups[ r ] = FindRoot( m_groups, (UInt32) r );
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelTextureFitter::FindConnection( const UInt32* corners ) const
{GUCEF_TRACE;

    UInt32 members[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        // what the point has can be of an earlier region
        const UInt32 point = m_points[ corners[ c ] ], member = m_pointTriangle[ point ];
        if ( member >= m_region.size() )
            return NoIndex;
        const UInt32* found = &m_mesh.indices[ (size_t) m_region[ member ]*3 ];
        if ( m_points[ found[ 0 ] ] != point && m_points[ found[ 1 ] ] != point && m_points[ found[ 2 ] ] != point )
            return NoIndex;
        members[ c ] = member;
    }
    return m_groups[ members[ 0 ] ] == m_groups[ members[ 1 ] ] && m_groups[ members[ 0 ] ] == m_groups[ members[ 2 ] ] ? members[ 0 ] : NoIndex;
}

/*-------------------------------------------------------------------------*/

void
CLevelTextureFitter::SelectPatch( UInt32 member )
{GUCEF_TRACE;

    m_patch.clear();
    Float64 area = 0.0, uvArea = 0.0;
    for ( size_t r=0; r<m_region.size(); ++r )
    {
        if ( m_groups[ r ] != m_groups[ member ] )
            continue;
        m_patch.push_back( m_region[ r ] );
        area += m_mesh.GetTriangle( m_region[ r ] ).GetArea();
        uvArea += GetUvTriangle( m_region[ r ] ).GetArea();
    }
    m_patchScale = uvArea > 0.0 ? sqrt( area / uvArea ) : 0.0;
}

/*-------------------------------------------------------------------------*/

CLevelTextureFitter::TPoint
CLevelTextureFitter::GetUv( UInt32 vertex ) const
{GUCEF_TRACE;

    const CAssetSubMesh::TFloatVector& uvs = m_subMesh.m_uvSets[ m_uvSet ];
    return TPoint( uvs[ (size_t) vertex*2 ], uvs[ (size_t) vertex*2+1 ], 0.0 );
}

/*-------------------------------------------------------------------------*/

CLevelTextureFitter::TTriangle
CLevelTextureFitter::GetUvTriangle( UInt32 triangle ) const
{GUCEF_TRACE;

    const UInt32* corners = &m_mesh.indices[ (size_t) triangle*3 ];
    return TTriangle( GetUv( corners[ 0 ] ), GetUv( corners[ 1 ] ), GetUv( corners[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

Float64
CLevelTextureFitter::GetDistanceToShown( const TPoint& uv, const TPoint& point ) const
{GUCEF_TRACE;

    // a texture can show the same part at several places (mirrored halves): the nearest counts
    Float64 least = Farthest;
    for ( size_t p=0; p<m_patch.size(); ++p )
    {
        const TTriangle shown = GetUvTriangle( m_patch[ p ] );
        const TTriangle surface = m_mesh.GetTriangle( m_patch[ p ] );
        const TPoint nearest = shown.ClosestPoint( uv );
        TVector weights;
        // without an area in the texture the whole triangle can show the same
        const TPoint place = shown.TryGetBarycentric( nearest, weights ) ? surface.a + ( surface.b - surface.a ) * weights.y + ( surface.c - surface.a ) * weights.z : surface.ClosestPoint( point );
        // what is outside of the island counts as far as it is outside, on the surface
        least = std::min( least, ( place - point ).GetLength() + ( uv - nearest ).GetLength() * m_patchScale );
    }
    return least;
}

/*-------------------------------------------------------------------------*/

Float64
CLevelTextureFitter::Measure( const TPoint* corners, const TPoint* uvs ) const
{GUCEF_TRACE;

    static const UInt32 SampleCount = 10;
    static const Float64 Samples[ SampleCount ][ 2 ] = { { 0.0, 0.0 }, { 1.0, 0.0 }, { 0.0, 1.0 }, { 0.5, 0.0 }, { 0.0, 0.5 }, { 0.5, 0.5 },
                                                         { 1.0/3.0, 1.0/3.0 }, { 1.0/6.0, 1.0/6.0 }, { 2.0/3.0, 1.0/6.0 }, { 1.0/6.0, 2.0/3.0 } };
    Float64 sum = 0.0;
    for ( UInt32 s=0; s<SampleCount; ++s )
    {
        const TPoint point = corners[ 0 ] + ( corners[ 1 ] - corners[ 0 ] ) * Samples[ s ][ 0 ] + ( corners[ 2 ] - corners[ 0 ] ) * Samples[ s ][ 1 ];
        const TPoint uv = uvs[ 0 ] + ( uvs[ 1 ] - uvs[ 0 ] ) * Samples[ s ][ 0 ] + ( uvs[ 2 ] - uvs[ 0 ] ) * Samples[ s ][ 1 ];
        const Float64 distance = GetDistanceToShown( uv, point );
        sum += distance * distance;
    }
    return sqrt( sum / SampleCount );
}

/*-------------------------------------------------------------------------*/

void
CLevelTextureFitter::Project( const TPoint& point, const TPoint* uvNear, CPlace& place ) const
{GUCEF_TRACE;

    Float64 least = Farthest;
    for ( size_t p=0; p<m_patch.size(); ++p )
        least = std::min( least, m_mesh.GetTriangle( m_patch[ p ] ).GetSquaredDistance( point ) );
    // the triangles around an edge or a vertex have the same nearest point but for rounding
    const Float64 limit = least * 1.000001;
    Float64 leastUv = Farthest;
    place.triangle = NoIndex;
    for ( size_t p=0; p<m_patch.size(); ++p )
    {
        const TTriangle surface = m_mesh.GetTriangle( m_patch[ p ] );
        const TPoint nearest = surface.ClosestPoint( point );
        TVector weights( 1.0, 0.0, 0.0 );
        if ( ( nearest - point ).GetSquaredLength() > limit || ( !surface.TryGetBarycentric( nearest, weights ) && NoIndex != place.triangle ) )
            continue;
        UInt32 vertex = NoIndex;
        const UInt32* corners = &m_mesh.indices[ (size_t) m_patch[ p ]*3 ];
        for ( UInt32 c=0; c<3; ++c )
            if ( nearest == surface.GetVertex( c ) )
            {
                weights = TVector( 0 == c ? 1.0 : 0.0, 1 == c ? 1.0 : 0.0, 2 == c ? 1.0 : 0.0 );
                if ( point == nearest )
                    vertex = corners[ c ];
            }
        const TTriangle shown = GetUvTriangle( m_patch[ p ] );
        const TPoint uv = shown.a + ( shown.b - shown.a ) * weights.y + ( shown.c - shown.a ) * weights.z;
        const Float64 away = GUCEF_NULL == uvNear ? 0.0 : ( uv - *uvNear ).GetSquaredLength();
        if ( NoIndex != place.triangle && away >= leastUv )
            continue;
        leastUv = away;
        place.triangle = m_patch[ p ];
        place.weights = weights;
        place.vertex = vertex;
        place.uv = uv;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelTextureFitter::GetVertex( UInt32 corner, const CPlace& place )
{GUCEF_TRACE;

    if ( NoIndex != place.vertex )
        return place.vertex;

    const UInt32* shown = &m_mesh.indices[ (size_t) place.triangle*3 ];
    const Float64 weights[ 3 ] = { place.weights.x, place.weights.y, place.weights.z };

    // of the vertices at the place of the corner the one whose normal is that of the island
    UInt32 source = corner;
    TVector normal;
    if ( m_subMesh.HasNormals() )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32* n = &m_subMesh.m_normals[ (size_t) shown[ c ]*3 ];
            normal = normal + TVector( n[ 0 ], n[ 1 ], n[ 2 ] ) * weights[ c ];
        }
        const Float32* own = &m_subMesh.m_normals[ (size_t) corner*3 ];
        Float64 most = normal.Dot( TVector( own[ 0 ], own[ 1 ], own[ 2 ] ) );
        for ( UInt32 other=m_places[ corner ]; NoIndex != other; other=m_nextAtPlace[ other ] )
        {
            const Float32* n = &m_subMesh.m_normals[ (size_t) other*3 ];
            const Float64 facing = normal.Dot( TVector( n[ 0 ], n[ 1 ], n[ 2 ] ) );
            if ( facing > most + 1.0e-4 )
            {
                most = facing;
                source = other;
            }
        }
        const Float32* n = &m_subMesh.m_normals[ (size_t) source*3 ];
        normal = TVector( n[ 0 ], n[ 1 ], n[ 2 ] );
    }

    Float32 uvs[ CAssetSubMesh::MaxUvSets ][ 2 ];
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        for ( UInt32 k=0; k<2 && !m_subMesh.m_uvSets[ u ].empty(); ++k )
        {
            Float64 value = 0.0;
            for ( UInt32 c=0; c<3; ++c )
                value += weights[ c ] * m_subMesh.m_uvSets[ u ][ (size_t) shown[ c ]*2+k ];
            uvs[ u ][ k ] = (Float32) value;
        }

    Float32 tangent[ 4 ] = { 1.0f, 0.0f, 0.0f, 1.0f };
    if ( m_subMesh.HasTangents() )
    {
        TVector sum;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32* t = &m_subMesh.m_tangents[ (size_t) shown[ c ]*4 ];
            sum = sum + TVector( t[ 0 ], t[ 1 ], t[ 2 ] ) * weights[ c ];
        }
        TVector direction = sum - normal * normal.Dot( sum );
        const Float32* own = &m_subMesh.m_tangents[ (size_t) source*4 ];
        if ( !direction.TryNormalize( direction, 1.0e-6 ) )
            direction = TVector( own[ 0 ], own[ 1 ], own[ 2 ] );
        tangent[ 0 ] = (Float32) direction.x;
        tangent[ 1 ] = (Float32) direction.y;
        tangent[ 2 ] = (Float32) direction.z;
        // the sides of a triangle of the full detail are not mirrored against each other
        tangent[ 3 ] = m_subMesh.m_tangents[ (size_t) shown[ 0 ]*4+3 ];
    }

    const UInt32 vertexCount = m_mesh.GetVertexCount();
    TUInt32Vector& copies = m_copies[ source ];
    for ( size_t i=0; i<copies.size(); ++i )
    {
        bool isSame = true;
        for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
            for ( UInt32 k=0; k<2 && isSame && !m_subMesh.m_uvSets[ u ].empty(); ++k )
                isSame = fabsf( m_addedUvs[ u ][ (size_t) copies[ i ]*2+k ] - uvs[ u ][ k ] ) < 1.0e-6f;
        const Float32* other = &m_addedTangents[ (size_t) copies[ i ]*4 ];
        if ( isSame && other[ 3 ] == tangent[ 3 ] && other[ 0 ] * tangent[ 0 ] + other[ 1 ] * tangent[ 1 ] + other[ 2 ] * tangent[ 2 ] > 0.999f )
            return vertexCount + copies[ i ];
    }
    const UInt32 added = (UInt32) m_sources.size();
    copies.push_back( added );
    m_sources.push_back( source );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        if ( !m_subMesh.m_uvSets[ u ].empty() )
            m_addedUvs[ u ].insert( m_addedUvs[ u ].end(), uvs[ u ], uvs[ u ] + 2 );
    m_addedTangents.insert( m_addedTangents.end(), tangent, tangent + 4 );
    return vertexCount + added;
}

/*-------------------------------------------------------------------------*/

bool
CLevelTextureFitter::FitTriangle( UInt32* corners )
{GUCEF_TRACE;

    const TTriangle triangle( m_mesh.vertices[ corners[ 0 ] ], m_mesh.vertices[ corners[ 1 ] ], m_mesh.vertices[ corners[ 2 ] ] );
    if ( triangle.IsDegenerate() )
        return false;
    const TPoint at[ 3 ] = { triangle.a, triangle.b, triangle.c };
    const TPoint own[ 3 ] = { GetUv( corners[ 0 ] ), GetUv( corners[ 1 ] ), GetUv( corners[ 2 ] ) };
    const TPoint centre = triangle.a + ( ( triangle.b - triangle.a ) + ( triangle.c - triangle.a ) ) / 3.0;
    const TVector normal = triangle.GetNormalVector();
    const Float64 size = sqrt( std::max( std::max( ( at[ 0 ] - centre ).GetSquaredLength(), ( at[ 1 ] - centre ).GetSquaredLength() ), ( at[ 2 ] - centre ).GetSquaredLength() ) );

    // corners that are connected in the texture around the triangle belong together
    Float64 least = Farthest;
    const UInt32 island = FindRoot( m_islands, m_points[ corners[ 0 ] ] );
    if ( island == FindRoot( m_islands, m_points[ corners[ 1 ] ] ) && island == FindRoot( m_islands, m_points[ corners[ 2 ] ] ) )
    {
        CollectRegion( centre, size * RegionSize, GUCEF_NULL );
        UInt32 connection = FindConnection( corners );
        if ( NoIndex == connection )
        {
            CollectRegion( centre, size * WideRegionSize, GUCEF_NULL );
            connection = FindConnection( corners );
        }
        if ( NoIndex != connection )
        {
            SelectPatch( connection );
            least = Measure( at, own );
            if ( least <= DoubtfulPart * size )
                return false;
            // another island has to be clearly better
            least *= 0.5;
        }
    }

    CollectRegion( centre, size * RegionSize, &normal );
    if ( m_region.empty() )
        CollectRegion( centre, size * RegionSize, GUCEF_NULL );
    bool isFitted = false;
    CPlace best[ 3 ];
    for ( UInt32 r=0; r<m_region.size(); ++r )
    {
        if ( m_groups[ r ] != r )
            continue;
        SelectPatch( r );
        // coordinates that differ from those of the island by less than its error are as good and need no vertices
        const Float64 kept = Measure( at, own );
        CPlace middle, places[ 3 ];
        Project( centre, GUCEF_NULL, middle );
        TPoint uvs[ 3 ];
        UInt32 added = 0;
        for ( UInt32 c=0; c<3; ++c )
        {
            Project( at[ c ], &middle.uv, places[ c ] );
            uvs[ c ] = places[ c ].uv;
            added += NoIndex == places[ c ].vertex ? 1 : 0;
        }
        const Float64 fitted = Measure( at, uvs );
        if ( kept <= fitted && kept < least )
        {
            least = kept;
            isFitted = false;
        }
        else
        // a corner more to store has to be worth it
        if ( fitted * ( 1.0 + 0.05 * added ) < least )
        {
            least = fitted * ( 1.0 + 0.05 * added );
            isFitted = true;
            for ( UInt32 c=0; c<3; ++c )
                best[ c ] = places[ c ];
        }
    }
    if ( !isFitted )
        return false;
    bool isChanged = false;
    for ( UInt32 c=0; c<3; ++c )
    {
        const UInt32 vertex = GetVertex( corners[ c ], best[ c ] );
        isChanged = isChanged || vertex != corners[ c ];
        corners[ c ] = vertex;
    }
    return isChanged;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelTextureFitter::FitLevel( TUInt32Vector& indices )
{GUCEF_TRACE;

    if ( !m_isUsable )
        return 0;
    const UInt32 vertexCount = m_mesh.GetVertexCount();
    UInt32 changed = 0;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
        if ( indices[ i ] < vertexCount && indices[ i+1 ] < vertexCount && indices[ i+2 ] < vertexCount && FitTriangle( &indices[ i ] ) )
            ++changed;
    return changed;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelTextureFitter::Apply( void )
{GUCEF_TRACE;

    const UInt32 added = (UInt32) m_sources.size();
    m_isUsable = false;
    if ( 0 == added )
        return 0;
    const bool hasTangents = m_subMesh.HasTangents();
    const size_t vertexCount = m_subMesh.GetVertexCount();
    CMeshPreparation::AppendVertexCopies( m_subMesh, m_sources );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        std::copy( m_addedUvs[ u ].begin(), m_addedUvs[ u ].end(), m_subMesh.m_uvSets[ u ].begin() + ( m_addedUvs[ u ].empty() ? 0 : vertexCount * 2 ) );
    if ( hasTangents )
        std::copy( m_addedTangents.begin(), m_addedTangents.end(), m_subMesh.m_tangents.begin() + vertexCount * 4 );
    return added;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
