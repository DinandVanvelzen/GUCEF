/*
 *  AssetConverterLib: the order of the triangles and vertices of meshes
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

#include <algorithm>
#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CIndexOrderOptimiser.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAssetSubMesh::TFloatVector TFloatVector;
typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

static const UInt32 NoPosition = GUCEF_UINT32MAX;

/** Compares vertices by the bytes of their streams, equal ones by their numbers */
class CVertexOrder
{
    public:

    CVertexOrder( const TUInt32Vector& values, size_t width )
        : m_values( &values[ 0 ] )
        , m_width( width )
    {GUCEF_TRACE;

    }

    int Compare( UInt32 a, UInt32 b ) const
    {
        return memcmp( m_values + a * m_width, m_values + b * m_width, m_width * sizeof( UInt32 ) );
    }

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const int order = Compare( a, b );
        return 0 != order ? order < 0 : a < b;
    }

    private:

    const UInt32* m_values;
    size_t m_width;
};

/*-------------------------------------------------------------------------*/

/** Writes a stream into the columns of the table from 'column' on; returns the column after them */
size_t
AddColumns( const TFloatVector& stream, size_t vertexCount, TUInt32Vector& table, size_t tableWidth, size_t column )
{GUCEF_TRACE;

    const size_t width = stream.size() / vertexCount;
    for ( size_t v=0; v<vertexCount; ++v )
        for ( size_t c=0; c<width; ++c )
        {
            // 0 and -0 are one value
            const Float32 value = 0.0f == stream[ v * width + c ] ? 0.0f : stream[ v * width + c ];
            memcpy( &table[ v * tableWidth + column + c ], &value, sizeof( value ) );
        }
    return column + width;
}

/*-------------------------------------------------------------------------*/

/** What a vertex is worth: 'position' in the cache, NoPosition when it is not there, and the triangles it has left */
Float32
GetScore( UInt32 position, UInt32 trianglesLeft )
{GUCEF_TRACE;

    if ( 0 == trianglesLeft )
        return -1.0f;
    Float32 score = 0.0f;
    if ( position < 3 )
    {
        // the corners of the last triangle: less than the best, for the order not to run around in strips
        score = 0.75f;
    }
    else
    if ( position < CIndexOrderOptimiser::CacheSize )
    {
        const Float32 age = (Float32) ( position - 3 ) / (Float32) ( CIndexOrderOptimiser::CacheSize - 3 );
        score = (Float32) pow( 1.0f - age, 1.5f );
    }
    return score + 2.0f / (Float32) sqrt( (Float32) trianglesLeft );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ToRatio( Float64 misses, Float64 triangles )
{GUCEF_TRACE;

    const UInt32 hundredths = triangles > 0.0 ? (UInt32) ( 100.0 * misses / triangles + 0.5 ) : 0;
    const UInt32 rest = hundredths % 100;
    return CORE::UInt32ToString( hundredths / 100 ) + ( rest < 10 ? ".0" : "." ) + CORE::UInt32ToString( rest );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CIndexOrderOptimiser::GetCacheMisses( const TUInt32Vector& indices, UInt32 vertexCount, UInt32 cacheSize )
{GUCEF_TRACE;

    // a vertex is in the cache while fewer than 'cacheSize' vertices came in after it
    TUInt32Vector cameInAt( vertexCount, 0 );
    UInt32 misses = 0;
    for ( size_t i=0; i<indices.size(); ++i )
    {
        const UInt32 vertex = indices[ i ];
        if ( vertex >= vertexCount || ( 0 != cameInAt[ vertex ] && misses - cameInAt[ vertex ] < cacheSize ) )
            continue;
        ++misses;
        cameInAt[ vertex ] = misses;
    }
    return misses;
}

/*-------------------------------------------------------------------------*/

bool
CIndexOrderOptimiser::OrderTriangles( TUInt32Vector& indices, UInt32 vertexCount )
{GUCEF_TRACE;

    const UInt32 triangleCount = (UInt32) ( indices.size() / 3 );
    if ( triangleCount < 2 || 0 != indices.size() % 3 )
        return false;
    for ( size_t i=0; i<indices.size(); ++i )
        if ( indices[ i ] >= vertexCount )
            return false;

    // the triangles of each vertex; those that are drawn move behind the ones that are left
    TUInt32Vector trianglesLeft( vertexCount, 0 );
    for ( size_t i=0; i<indices.size(); ++i )
        ++trianglesLeft[ indices[ i ] ];
    TUInt32Vector firstTriangle( vertexCount, 0 );
    UInt32 total = 0;
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        firstTriangle[ v ] = total;
        total += trianglesLeft[ v ];
    }
    TUInt32Vector trianglesOf( indices.size(), 0 );
    TUInt32Vector filled( vertexCount, 0 );
    for ( size_t i=0; i<indices.size(); ++i )
    {
        const UInt32 vertex = indices[ i ];
        trianglesOf[ firstTriangle[ vertex ] + filled[ vertex ] ] = (UInt32) ( i / 3 );
        ++filled[ vertex ];
    }

    TFloatVector vertexScore( vertexCount, 0.0f );
    for ( UInt32 v=0; v<vertexCount; ++v )
        vertexScore[ v ] = GetScore( NoPosition, trianglesLeft[ v ] );
    GUCEF::vector< bool > drawn( triangleCount, false );

    TUInt32Vector ordered;
    ordered.reserve( indices.size() );
    TUInt32Vector cache, nextCache;
    cache.reserve( CacheSize + 3 );
    nextCache.reserve( CacheSize + 3 );
    UInt32 nextUndrawn = 0;
    UInt32 best = 0;
    for ( UInt32 n=0; n<triangleCount; ++n )
    {
        drawn[ best ] = true;
        nextCache.clear();
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = indices[ (size_t) best * 3 + c ];
            ordered.push_back( vertex );
            if ( std::find( nextCache.begin(), nextCache.end(), vertex ) == nextCache.end() )
                nextCache.push_back( vertex );
            UInt32* const first = &trianglesOf[ firstTriangle[ vertex ] ];
            UInt32* const last = first + trianglesLeft[ vertex ] - 1;
            std::swap( *std::find( first, last, best ), *last );
            --trianglesLeft[ vertex ];
        }
        const size_t corners = nextCache.size();
        for ( size_t i=0; i<cache.size(); ++i )
            if ( std::find( nextCache.begin(), nextCache.begin() + corners, cache[ i ] ) == nextCache.begin() + corners )
                nextCache.push_back( cache[ i ] );
        for ( size_t i=0; i<nextCache.size(); ++i )
            vertexScore[ nextCache[ i ] ] = GetScore( i < CacheSize ? (UInt32) i : NoPosition, trianglesLeft[ nextCache[ i ] ] );
        if ( nextCache.size() > CacheSize )
            nextCache.resize( CacheSize );
        cache.swap( nextCache );

        // the best triangle of the vertices in the cache, else the first one that is left
        Float32 bestScore = -1.0f;
        bool found = false;
        for ( size_t i=0; i<cache.size(); ++i )
        {
            const UInt32* const first = trianglesLeft[ cache[ i ] ] > 0 ? &trianglesOf[ firstTriangle[ cache[ i ] ] ] : GUCEF_NULL;
            for ( UInt32 t=0; t<trianglesLeft[ cache[ i ] ]; ++t )
            {
                const UInt32* const corner = &indices[ (size_t) first[ t ] * 3 ];
                const Float32 score = vertexScore[ corner[ 0 ] ] + vertexScore[ corner[ 1 ] ] + vertexScore[ corner[ 2 ] ];
                if ( !found || score > bestScore || ( score == bestScore && first[ t ] < best ) )
                {
                    found = true;
                    bestScore = score;
                    best = first[ t ];
                }
            }
        }
        if ( !found )
        {
            while ( nextUndrawn < triangleCount && drawn[ nextUndrawn ] )
                ++nextUndrawn;
            best = nextUndrawn;
        }
    }

    if ( GetCacheMisses( ordered, vertexCount ) >= GetCacheMisses( indices, vertexCount ) )
        return false;
    indices.swap( ordered );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIndexOrderOptimiser::IsComplete( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const size_t n = subMesh.GetVertexCount();
    if ( 0 == n || subMesh.m_indices.empty() || 0 != subMesh.m_indices.size() % 3 || subMesh.m_positions.size() != n * 3 ||
         ( !subMesh.m_normals.empty() && subMesh.m_normals.size() != n * 3 ) || ( !subMesh.m_tangents.empty() && subMesh.m_tangents.size() != n * 4 ) ||
         0 != subMesh.m_colours.size() % n || ( !subMesh.m_masks.empty() && subMesh.m_masks.size() != n * 4 ) ||
         subMesh.m_joints.size() != n * subMesh.m_influencesPerVertex || subMesh.m_weights.size() != subMesh.m_joints.size() )
        return false;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        if ( !subMesh.m_uvSets[ u ].empty() && subMesh.m_uvSets[ u ].size() != n * 2 )
            return false;
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
    {
        const CAssetMorphTarget& target = subMesh.m_morphTargets[ t ];
        if ( ( !target.positionDeltas.empty() && target.positionDeltas.size() != n * 3 ) || ( !target.normalDeltas.empty() && target.normalDeltas.size() != n * 3 ) ||
             ( !target.tangentDeltas.empty() && target.tangentDeltas.size() != n * 3 ) )
            return false;
    }
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
        if ( subMesh.m_indices[ i ] >= n )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CIndexOrderOptimiser::WeldVertices( CAssetSubMesh& subMesh, Int32 uvSet )
{GUCEF_TRACE;

    if ( !IsComplete( subMesh ) )
        return 0;
    const size_t n = subMesh.GetVertexCount();

    // the values of each vertex in a row of a table, compared as bytes
    size_t width = 1 + ( subMesh.m_positions.size() + subMesh.m_normals.size() + subMesh.m_tangents.size() + subMesh.m_colours.size() + subMesh.m_masks.size() + subMesh.m_weights.size() + subMesh.m_joints.size() ) / n;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        width += subMesh.m_uvSets[ u ].size() / n;
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
        width += ( subMesh.m_morphTargets[ t ].positionDeltas.size() + subMesh.m_morphTargets[ t ].normalDeltas.size() + subMesh.m_morphTargets[ t ].tangentDeltas.size() ) / n;
    TUInt32Vector table( n * width, 0 );
    size_t column = 1;
    column = AddColumns( subMesh.m_positions, n, table, width, column );
    column = AddColumns( subMesh.m_normals, n, table, width, column );
    column = AddColumns( subMesh.m_tangents, n, table, width, column );
    column = AddColumns( subMesh.m_colours, n, table, width, column );
    column = AddColumns( subMesh.m_masks, n, table, width, column );
    column = AddColumns( subMesh.m_weights, n, table, width, column );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        column = AddColumns( subMesh.m_uvSets[ u ], n, table, width, column );
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
    {
        column = AddColumns( subMesh.m_morphTargets[ t ].positionDeltas, n, table, width, column );
        column = AddColumns( subMesh.m_morphTargets[ t ].normalDeltas, n, table, width, column );
        column = AddColumns( subMesh.m_morphTargets[ t ].tangentDeltas, n, table, width, column );
    }
    for ( size_t v=0; v<n; ++v )
        for ( size_t k=0; k<subMesh.m_influencesPerVertex; ++k )
            table[ v * width + column + k ] = subMesh.m_joints[ v * subMesh.m_influencesPerVertex + k ];

    // column 0: the ways around in the texture coordinates of the triangles of the vertex, 1 and 2 as bits
    if ( uvSet >= 0 && uvSet < (Int32) CAssetSubMesh::MaxUvSets && !subMesh.m_uvSets[ uvSet ].empty() )
    {
        const TFloatVector& uv = subMesh.m_uvSets[ uvSet ];
        for ( size_t i=0; i<subMesh.m_indices.size(); i+=3 )
        {
            const size_t a = subMesh.m_indices[ i ], b = subMesh.m_indices[ i+1 ], c = subMesh.m_indices[ i+2 ];
            const Float32 area = ( uv[ b*2 ] - uv[ a*2 ] ) * ( uv[ c*2+1 ] - uv[ a*2+1 ] ) - ( uv[ c*2 ] - uv[ a*2 ] ) * ( uv[ b*2+1 ] - uv[ a*2+1 ] );
            const UInt32 way = area > 0.0f ? 1 : ( area < 0.0f ? 2 : 0 );
            table[ a * width ] |= way;
            table[ b * width ] |= way;
            table[ c * width ] |= way;
        }
    }

    TUInt32Vector byValue( n );
    for ( size_t v=0; v<n; ++v )
        byValue[ v ] = (UInt32) v;
    const CVertexOrder order( table, width );
    std::sort( byValue.begin(), byValue.end(), order );
    TUInt32Vector replacement( n );
    UInt32 first = byValue[ 0 ];
    for ( size_t i=0; i<n; ++i )
    {
        if ( 0 != order.Compare( first, byValue[ i ] ) )
            first = byValue[ i ];
        replacement[ byValue[ i ] ] = first;
    }

    GUCEF::vector< bool > lost( n, false );
    UInt32 welded = 0;
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
    {
        const UInt32 vertex = subMesh.m_indices[ i ];
        if ( replacement[ vertex ] != vertex && !lost[ vertex ] )
        {
            lost[ vertex ] = true;
            ++welded;
        }
        subMesh.m_indices[ i ] = replacement[ vertex ];
    }
    return welded;
}

/*-------------------------------------------------------------------------*/

bool
CIndexOrderOptimiser::OrderVertices( CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    if ( !IsComplete( subMesh ) )
        return false;
    TUInt32Vector triangles( subMesh.GetTriangleCount() );
    for ( size_t t=0; t<triangles.size(); ++t )
        triangles[ t ] = (UInt32) t;
    CAssetSubMesh ordered;
    subMesh.ExtractTriangles( triangles, ordered );
    subMesh = ordered;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIndexOrderOptimiser::CanRenumber( const CAssetScene& scene, UInt32 meshIndex )
{GUCEF_TRACE;

    for ( size_t c=0; c<scene.m_cloths.size(); ++c )
        if ( scene.m_cloths[ c ].mesh == (Int32) meshIndex )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIndexOrderOptimiser::OptimiseMesh( const CAssetScene& scene, UInt32 meshIndex, CAssetMesh& mesh, const CORE::CString& target, CConversionReport& report )
{GUCEF_TRACE;

    if ( !CanRenumber( scene, meshIndex ) )
    {
        report.AddInfo( target, mesh.name, "the triangles and vertices keep their order: a cloth addresses the vertices by their number" );
        return;
    }
    UInt32 welded = 0;
    Float64 triangles = 0.0, before = 0.0, after = 0.0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( !IsComplete( subMesh ) )
            continue;
        triangles += subMesh.GetTriangleCount();
        before += GetCacheMisses( subMesh.m_indices, subMesh.GetVertexCount() );
        welded += WeldVertices( subMesh );
        const bool blended = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size() && ALPHAMODE_BLEND == scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_alphaMode;
        if ( !blended )
            OrderTriangles( subMesh.m_indices, subMesh.GetVertexCount() );
        OrderVertices( subMesh );
        after += GetCacheMisses( subMesh.m_indices, subMesh.GetVertexCount() );
    }
    if ( welded > 0 || after < before )
        report.AddInfo( target, mesh.name, "triangles and vertices ordered for the vertex cache: " + ToRatio( after, triangles ) + " vertices transformed per triangle in place of " + ToRatio( before, triangles ) +
                                           ( welded > 0 ? ", " + CORE::UInt32ToString( welded ) + " equal vertices welded" : CORE::CString::Empty ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
