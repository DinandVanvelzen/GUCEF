/*
 *  AssetConverterLib: what the cookers do with a mesh before they write it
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#include "AssetConverterLib_CMeshPreparation.h"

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

typedef MATH::CTVector3D< Float32 > TVector3;

/** Whether two submeshes have the same streams, so they can be one */
bool
HaveSameStreams( const CAssetSubMesh& a, const CAssetSubMesh& b )
{GUCEF_TRACE;

    if ( 0 == a.GetVertexCount() || 0 == b.GetVertexCount() )
        return false;
    if ( a.HasNormals() != b.HasNormals() || a.HasTangents() != b.HasTangents() || a.GetUvSetCount() != b.GetUvSetCount() ||
         a.colours.empty() != b.colours.empty() || a.masks.empty() != b.masks.empty() || a.IsSkinned() != b.IsSkinned() || a.morphTargets.size() != b.morphTargets.size() )
        return false;
    if ( !a.colours.empty() && ( a.coloursAreBaseColour != b.coloursAreBaseColour || a.colours.size() / a.GetVertexCount() != b.colours.size() / b.GetVertexCount() ) )
        return false;
    if ( a.IsSkinned() && a.influencesPerVertex != b.influencesPerVertex )
        return false;
    for ( size_t t=0; t<a.morphTargets.size(); ++t )
        if ( a.morphTargets[ t ].name != b.morphTargets[ t ].name || a.morphTargets[ t ].normalDeltas.empty() != b.morphTargets[ t ].normalDeltas.empty() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether two weights channels play the same: same keys, values and interpolation */
bool
PlaysSame( const CAssetAnimationChannel& a, const CAssetAnimationChannel& b )
{GUCEF_TRACE;

    return a.interpolation == b.interpolation && a.times == b.times && a.values == b.values && a.targetNames == b.targetNames;
}

/*-------------------------------------------------------------------------*/

template< typename T >
void
AppendAll( GUCEF::vector< T >& to, const GUCEF::vector< T >& from )
{
    to.insert( to.end(), from.begin(), from.end() );
}

/*-------------------------------------------------------------------------*/

/** The dot product whose sum starts at +0: a sum of negative zeros is +0 */
Float32
DotOf( const TVector3& a, const TVector3& b )
{GUCEF_TRACE;

    return 0.0f + a.x * b.x + a.y * b.y + a.z * b.z;
}

/*-------------------------------------------------------------------------*/

/** The vector times the inverse of its length; unchanged when the length is 0 */
TVector3
ScaledToUnit( const TVector3& v )
{GUCEF_TRACE;

    const Float32 length = sqrtf( DotOf( v, v ) );
    return length > 0.0f ? v * ( 1.0f / length ) : v;
}

/*-------------------------------------------------------------------------*/

/** A unit vector perpendicular to v, by the larger of its x and z */
TVector3
UnitPerpendicular( const TVector3& v )
{GUCEF_TRACE;

    return ScaledToUnit( fabsf( v.x ) > fabsf( v.z ) ? TVector3( -v.y, v.x, 0.0f ) : TVector3( 0.0f, -v.z, v.y ) );
}

/*-------------------------------------------------------------------------*/

TVector3
VectorAt( const CAssetSubMesh::TFloatVector& stream, UInt32 vertex )
{GUCEF_TRACE;

    const size_t at = (size_t) vertex * 3;
    return TVector3( stream[ at ], stream[ at + 1 ], stream[ at + 2 ] );
}

/*-------------------------------------------------------------------------*/

/** The part of the vector in the plane of the unit normal, of unit length; 0 when there is none */
TVector3
UnitInPlane( const TVector3& v, const TVector3& normal )
{GUCEF_TRACE;

    const TVector3 inPlane = v - normal * DotOf( normal, v );
    return DotOf( inPlane, inPlane ) > 1e-20f ? ScaledToUnit( inPlane ) : TVector3( 0.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

/** The order of vertices by position, normal and texture coordinates */
class CSurfaceOrder
{
    public:

    CSurfaceOrder( const CAssetSubMesh& subMesh, UInt32 uvSet )
        : m_subMesh( &subMesh )
        , m_uvSet( uvSet )
    {GUCEF_TRACE;

    }

    int Compare( UInt32 a, UInt32 b ) const
    {
        int order = Compare( m_subMesh->positions, 3, a, b );
        if ( 0 == order )
            order = Compare( m_subMesh->normals, 3, a, b );
        return 0 != order ? order : Compare( m_subMesh->uvSets[ m_uvSet ], 2, a, b );
    }

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const int order = Compare( a, b );
        return 0 != order ? order < 0 : a < b;
    }

    private:

    /** By value where both are numbers; a value that is none is behind every number */
    static int Compare( const CAssetSubMesh::TFloatVector& stream, size_t width, UInt32 a, UInt32 b )
    {
        for ( size_t c=0; c<width; ++c )
        {
            const Float32 left = stream[ a * width + c ], right = stream[ b * width + c ];
            if ( left < right )
                return -1;
            if ( left > right )
                return 1;
            const bool isLeftNumber = left == left, isRightNumber = right == right;
            if ( isLeftNumber != isRightNumber )
                return isLeftNumber ? -1 : 1;
        }
        return 0;
    }

    const CAssetSubMesh* m_subMesh;
    UInt32 m_uvSet;
};

/*-------------------------------------------------------------------------*/

/** An edge of a triangle with its two corners, sorted by the points it joins */
class CTangentEdge
{
    public:

    UInt32 low;             /**< the lower of the two points */
    UInt32 high;
    bool isPositive;        /**< the way around of the texture coordinates of the triangle */
    bool isForward;         /**< whether the triangle runs from the low to the high point */
    UInt32 lowCorner;
    UInt32 highCorner;

    CTangentEdge( UInt32 fromPoint, UInt32 toPoint, UInt32 fromCorner, UInt32 toCorner, bool positive )
        : low( std::min( fromPoint, toPoint ) )
        , high( std::max( fromPoint, toPoint ) )
        , isPositive( positive )
        , isForward( fromPoint < toPoint )
        , lowCorner( fromPoint < toPoint ? fromCorner : toCorner )
        , highCorner( fromPoint < toPoint ? toCorner : fromCorner )
    {GUCEF_TRACE;

    }

    bool HasSamePlace( const CTangentEdge& other ) const
    {
        return low == other.low && high == other.high && isPositive == other.isPositive;
    }

    bool operator<( const CTangentEdge& other ) const
    {
        if ( low != other.low )
            return low < other.low;
        if ( high != other.high )
            return high < other.high;
        if ( isPositive != other.isPositive )
            return isPositive;
        if ( isForward != other.isForward )
            return isForward;
        return lowCorner < other.lowCorner;
    }
};

/*-------------------------------------------------------------------------*/

/** Groups of corners, each found by the lowest corner of it */
class CCornerGroups
{
    public:

    explicit CCornerGroups( size_t cornerCount )
        : m_parents( cornerCount )
    {GUCEF_TRACE;

        for ( size_t c=0; c<cornerCount; ++c )
            m_parents[ c ] = (UInt32) c;
    }

    UInt32 Find( UInt32 corner )
    {
        while ( m_parents[ corner ] != corner )
        {
            m_parents[ corner ] = m_parents[ m_parents[ corner ] ];
            corner = m_parents[ corner ];
        }
        return corner;
    }

    void Join( UInt32 a, UInt32 b )
    {
        a = Find( a );
        b = Find( b );
        m_parents[ std::max( a, b ) ] = std::min( a, b );
    }

    private:

    CMeshPreparation::TUInt32Vector m_parents;
};

/*-------------------------------------------------------------------------*/

/** The tangent of a vertex from the sums of the directions of U and V around it, with its handedness in 'w' */
TVector3
ToTangent( const TVector3& normal, const TVector3& uDirection, const TVector3& vDirection, Float32& w )
{GUCEF_TRACE;

    TVector3 t = uDirection - normal * DotOf( normal, uDirection );
    t = ScaledToUnit( DotOf( t, t ) < 1e-12f ? UnitPerpendicular( normal ) : t );
    // the UVs are those of glTF (v = 0 is the top of the texture) and the normal maps +Y (the green channel towards
    // the top): the bitangent of the shaders, cross( normal, tangent ) * w, points against dP/dv
    w = DotOf( normal.Cross( t ), vDirection ) > 0.0f ? -1.0f : 1.0f;
    return t;
}

/*-------------------------------------------------------------------------*/

/** Adds copies of the vertices of 'sources' to a stream */
template< typename T >
void
AppendCopies( GUCEF::vector< T >& stream, size_t vertexCount, const CMeshPreparation::TUInt32Vector& sources )
{
    const size_t width = stream.size() / vertexCount;
    stream.reserve( stream.size() + sources.size() * width );
    for ( size_t v=0; v<sources.size(); ++v )
        for ( size_t c=0; c<width; ++c )
        {
            const T value = stream[ sources[ v ] * width + c ];
            stream.push_back( value );
        }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CMeshPreparation::AppendVertexCopies( CAssetSubMesh& subMesh, const TUInt32Vector& sources )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( 0 == vertexCount )
        return;
    AppendCopies( subMesh.positions, vertexCount, sources );
    AppendCopies( subMesh.normals, vertexCount, sources );
    AppendCopies( subMesh.tangents, vertexCount, sources );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        AppendCopies( subMesh.uvSets[ u ], vertexCount, sources );
    AppendCopies( subMesh.colours, vertexCount, sources );
    AppendCopies( subMesh.masks, vertexCount, sources );
    AppendCopies( subMesh.joints, vertexCount, sources );
    AppendCopies( subMesh.weights, vertexCount, sources );
    for ( size_t t=0; t<subMesh.morphTargets.size(); ++t )
    {
        AppendCopies( subMesh.morphTargets[ t ].positionDeltas, vertexCount, sources );
        AppendCopies( subMesh.morphTargets[ t ].normalDeltas, vertexCount, sources );
        AppendCopies( subMesh.morphTargets[ t ].tangentDeltas, vertexCount, sources );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshPreparation::AppendSubMesh( CAssetSubMesh& target, const CAssetSubMesh& source )
{GUCEF_TRACE;

    const UInt32 offset = target.GetVertexCount();
    AppendAll( target.positions, source.positions );
    AppendAll( target.normals, source.normals );
    AppendAll( target.tangents, source.tangents );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        AppendAll( target.uvSets[ u ], source.uvSets[ u ] );
    AppendAll( target.colours, source.colours );
    AppendAll( target.masks, source.masks );
    AppendAll( target.joints, source.joints );
    AppendAll( target.weights, source.weights );
    for ( size_t i=0; i<source.indices.size(); ++i )
        target.indices.push_back( source.indices[ i ] + offset );
    for ( size_t t=0; t<source.morphTargets.size() && t<target.morphTargets.size(); ++t )
    {
        AppendAll( target.morphTargets[ t ].positionDeltas, source.morphTargets[ t ].positionDeltas );
        AppendAll( target.morphTargets[ t ].normalDeltas, source.morphTargets[ t ].normalDeltas );
        AppendAll( target.morphTargets[ t ].tangentDeltas, source.morphTargets[ t ].tangentDeltas );
    }
    return offset;
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshPreparation::MergeSubMeshesByMaterial( const CAssetMesh& mesh, CAssetMesh& merged )
{GUCEF_TRACE;

    merged = mesh;
    merged.subMeshes.clear();
    UInt32 mergedAway = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& source = mesh.subMeshes[ s ];
        CAssetSubMesh* target = GUCEF_NULL;
        for ( size_t m=0; m<merged.subMeshes.size() && GUCEF_NULL == target; ++m )
            if ( merged.subMeshes[ m ].materialIndex == source.materialIndex && merged.subMeshes[ m ].hiddenBy == source.hiddenBy && HaveSameStreams( merged.subMeshes[ m ], source ) )
                target = &merged.subMeshes[ m ];
        if ( GUCEF_NULL == target )
        {
            merged.subMeshes.push_back( source );
            continue;
        }

        AppendSubMesh( *target, source );
        ++mergedAway;
    }
    return mergedAway;
}

/*-------------------------------------------------------------------------*/

Float32
CMeshPreparation::GatherInfluences( const CAssetSubMesh& subMesh, UInt32 vertex, TSkinInfluenceVector& influences )
{GUCEF_TRACE;

    influences.clear();
    const UInt32 n = subMesh.influencesPerVertex;
    Float32 total = 0.0f;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at >= subMesh.weights.size() || at >= subMesh.joints.size() || subMesh.weights[ at ] <= 0.0f )
            continue;
        influences.push_back( CSkinInfluence( subMesh.joints[ at ], subMesh.weights[ at ] ) );
        total += subMesh.weights[ at ];
    }
    std::sort( influences.begin(), influences.end(), CSkinInfluence::IsStronger );
    return total;
}

/*-------------------------------------------------------------------------*/

void
CMeshPreparation::ReduceInfluences( CAssetSubMesh& subMesh, UInt32 maxInfluences, CInfluenceReduction& reduction )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( 0 == maxInfluences || subMesh.influencesPerVertex <= maxInfluences || !subMesh.IsSkinned() )
        return;

    CAssetSubMesh::TUInt32Vector joints( (size_t) vertexCount * maxInfluences, 0 );
    CAssetSubMesh::TFloatVector weights( (size_t) vertexCount * maxInfluences, 0.0f );
    TSkinInfluenceVector influences;
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const Float32 all = GatherInfluences( subMesh, v, influences );
        if ( influences.size() > maxInfluences )
        {
            reduction.AddReducedVertex( (UInt32) influences.size() );
            influences.resize( maxInfluences );
        }
        Float32 kept = 0.0f;
        for ( size_t i=0; i<influences.size(); ++i )
            kept += influences[ i ].GetWeight();
        if ( all > 0.0f && kept < all )
            reduction.AddLostWeight( ( all - kept ) / all );
        for ( size_t i=0; i<influences.size(); ++i )
        {
            joints[ (size_t) v * maxInfluences + i ] = influences[ i ].GetJoint();
            weights[ (size_t) v * maxInfluences + i ] = kept > 0.0f ? influences[ i ].GetWeight() / kept : 0.0f;
        }
    }
    subMesh.joints.swap( joints );
    subMesh.weights.swap( weights );
    subMesh.influencesPerVertex = maxInfluences;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::NeedsTangents( const CAssetScene& scene, const CAssetSubMesh& subMesh, UInt32& uvSet )
{GUCEF_TRACE;

    if ( subMesh.HasTangents() || subMesh.materialIndex < 0 || (size_t) subMesh.materialIndex >= scene.materials.size() )
        return false;
    const CAssetMaterial& material = scene.materials[ subMesh.materialIndex ];
    if ( !material.normalTexture.IsUsed() || material.unlit )
        return false;
    uvSet = material.normalTexture.texCoord;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::CanGenerateTangents( const CAssetSubMesh& subMesh, UInt32 uvSet )
{GUCEF_TRACE;

    return subMesh.HasNormals() && uvSet < CAssetSubMesh::MaxUvSets && subMesh.uvSets[ uvSet ].size() >= (size_t) subMesh.GetVertexCount() * 2;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::GenerateTangents( CAssetSubMesh& subMesh, UInt32 uvSet, bool canSplit, UInt32* addedVertices )
{GUCEF_TRACE;

    if ( GUCEF_NULL != addedVertices )
        *addedVertices = 0;
    if ( !CanGenerateTangents( subMesh, uvSet ) )
        return false;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    const CAssetSubMesh::TFloatVector& uv = subMesh.uvSets[ uvSet ];
    const UInt32 cornerCount = (UInt32) ( ( subMesh.indices.size() / 3 ) * 3 );
    canSplit = canSplit && CIndexOrderOptimiser::IsComplete( subMesh );

    // the points: vertices with the same position, normal and texture coordinates are one
    const CSurfaceOrder order( subMesh, uvSet );
    TUInt32Vector sorted( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
        sorted[ v ] = v;
    std::sort( sorted.begin(), sorted.end(), order );
    TUInt32Vector pointOf( vertexCount );
    for ( UInt32 i=0; i<vertexCount; ++i )
        pointOf[ sorted[ i ] ] = i > 0 && 0 == order.Compare( sorted[ i-1 ], sorted[ i ] ) ? pointOf[ sorted[ i-1 ] ] : sorted[ i ];

    // per corner what its triangle adds, and the edges that join the corners of a point
    GUCEF::vector< TVector3 > uDirections( cornerCount ), vDirections( cornerCount );
    GUCEF::vector< bool > hasDirection( cornerCount, false );
    GUCEF::vector< CTangentEdge > edges;
    edges.reserve( cornerCount );
    for ( UInt32 i=0; i<cornerCount; i+=3 )
    {
        const UInt32* const corner = &subMesh.indices[ i ];
        if ( corner[ 0 ] >= vertexCount || corner[ 1 ] >= vertexCount || corner[ 2 ] >= vertexCount )
            continue;
        const TVector3 p[ 3 ] = { VectorAt( subMesh.positions, corner[ 0 ] ), VectorAt( subMesh.positions, corner[ 1 ] ), VectorAt( subMesh.positions, corner[ 2 ] ) };
        const TVector3 e1 = p[ 1 ] - p[ 0 ], e2 = p[ 2 ] - p[ 0 ];
        const Float32 du1 = uv[ (size_t) corner[ 1 ]*2 ] - uv[ (size_t) corner[ 0 ]*2 ], dv1 = uv[ (size_t) corner[ 1 ]*2+1 ] - uv[ (size_t) corner[ 0 ]*2+1 ];
        const Float32 du2 = uv[ (size_t) corner[ 2 ]*2 ] - uv[ (size_t) corner[ 0 ]*2 ], dv2 = uv[ (size_t) corner[ 2 ]*2+1 ] - uv[ (size_t) corner[ 0 ]*2+1 ];
        const Float32 area = du1 * dv2 - du2 * dv1;
        if ( !( fabsf( area ) > 1e-20f ) )
            continue;
        const Float32 way = area > 0.0f ? 1.0f : -1.0f;
        const TVector3 alongU = ( e1 * dv2 - e2 * dv1 ) * way;
        const TVector3 alongV = ( e2 * du1 - e1 * du2 ) * way;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 next = ( c + 1 ) % 3, previous = ( c + 2 ) % 3;
            const TVector3 n = VectorAt( subMesh.normals, corner[ c ] );
            const TVector3 toNext = UnitInPlane( p[ next ] - p[ c ], n ), toPrevious = UnitInPlane( p[ previous ] - p[ c ], n );
            const Float32 angle = acosf( std::max( -1.0f, std::min( 1.0f, DotOf( toNext, toPrevious ) ) ) );
            uDirections[ i + c ] = UnitInPlane( alongU, n ) * angle;
            vDirections[ i + c ] = UnitInPlane( alongV, n ) * angle;
            hasDirection[ i + c ] = true;
            if ( pointOf[ corner[ c ] ] != pointOf[ corner[ next ] ] )
                edges.push_back( CTangentEdge( pointOf[ corner[ c ] ], pointOf[ corner[ next ] ], i + c, i + next, area > 0.0f ) );
        }
    }

    // two triangles on the two sides of an edge share the tangents at both of its ends
    CCornerGroups groups( cornerCount );
    std::sort( edges.begin(), edges.end() );
    for ( size_t e=0; e<edges.size(); )
    {
        size_t backward = e;
        while ( backward < edges.size() && edges[ e ].HasSamePlace( edges[ backward ] ) && edges[ backward ].isForward )
            ++backward;
        size_t end = backward;
        while ( end < edges.size() && edges[ e ].HasSamePlace( edges[ end ] ) )
            ++end;
        for ( size_t f=e, b=backward; f<backward && b<end; ++f, ++b )
        {
            groups.Join( edges[ f ].lowCorner, edges[ b ].lowCorner );
            groups.Join( edges[ f ].highCorner, edges[ b ].highCorner );
        }
        e = end;
    }

    // the sums of the groups, or of the vertices when they cannot be split
    GUCEF::vector< TVector3 > uSums( canSplit ? cornerCount : vertexCount ), vSums( canSplit ? cornerCount : vertexCount );
    for ( UInt32 c=0; c<cornerCount; ++c )
    {
        if ( !hasDirection[ c ] )
            continue;
        const UInt32 to = canSplit ? groups.Find( c ) : subMesh.indices[ c ];
        uSums[ to ] += uDirections[ c ];
        vSums[ to ] += vDirections[ c ];
    }

    subMesh.tangents.assign( (size_t) vertexCount * 4, 0.0f );
    GUCEF::vector< bool > isSet( vertexCount, false );
    TUInt32Vector sources;
    const UInt32 noVertex = GUCEF_UINT32MAX;
    TUInt32Vector nextOf( vertexCount, noVertex );
    CAssetSubMesh::TFloatVector added;
    TUInt32Vector tangentOfPoint( vertexCount, noVertex );
    if ( canSplit )
    {
        for ( UInt32 c=0; c<cornerCount; ++c )
        {
            if ( !hasDirection[ c ] )
                continue;
            const UInt32 vertex = subMesh.indices[ c ], group = groups.Find( c );
            Float32 w = 1.0f;
            const TVector3 t = ToTangent( VectorAt( subMesh.normals, vertex ), uSums[ group ], vSums[ group ], w );
            const Float32 values[ 4 ] = { t.x, t.y, t.z, w };
            if ( !isSet[ vertex ] )
            {
                std::copy( values, values + 4, subMesh.tangents.begin() + (size_t) vertex * 4 );
                isSet[ vertex ] = true;
                if ( noVertex == tangentOfPoint[ pointOf[ vertex ] ] )
                    tangentOfPoint[ pointOf[ vertex ] ] = vertex;
                continue;
            }
            // the vertex, or one of its copies, with this tangent; else another copy
            UInt32 candidate = vertex, last = vertex;
            while ( noVertex != candidate )
            {
                const Float32* const has = candidate < vertexCount ? &subMesh.tangents[ (size_t) candidate * 4 ] : &added[ (size_t) ( candidate - vertexCount ) * 4 ];
                if ( has[ 3 ] == w && has[ 0 ] * t.x + has[ 1 ] * t.y + has[ 2 ] * t.z > 0.99999f )
                    break;
                last = candidate;
                candidate = nextOf[ candidate ];
            }
            if ( noVertex == candidate )
            {
                candidate = vertexCount + (UInt32) sources.size();
                sources.push_back( vertex );
                added.insert( added.end(), values, values + 4 );
                nextOf[ last ] = candidate;
                nextOf.push_back( noVertex );
            }
            subMesh.indices[ c ] = candidate;
        }
    }

    // what is left has no UV direction of its own: the tangent of its point, else any in the plane
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        if ( isSet[ v ] )
            continue;
        const UInt32 same = tangentOfPoint[ pointOf[ v ] ];
        Float32* const tangent = &subMesh.tangents[ (size_t) v * 4 ];
        if ( noVertex != same )
        {
            std::copy( subMesh.tangents.begin() + (size_t) same * 4, subMesh.tangents.begin() + (size_t) same * 4 + 4, tangent );
            continue;
        }
        const TVector3 none( 0.0f, 0.0f, 0.0f );
        const TVector3 t = ToTangent( VectorAt( subMesh.normals, v ), canSplit ? none : uSums[ v ], canSplit ? none : vSums[ v ], tangent[ 3 ] );
        tangent[ 0 ] = t.x;
        tangent[ 1 ] = t.y;
        tangent[ 2 ] = t.z;
    }
    if ( sources.empty() )
        return true;

    CAssetSubMesh::TFloatVector tangents;
    tangents.swap( subMesh.tangents );
    tangents.insert( tangents.end(), added.begin(), added.end() );
    AppendVertexCopies( subMesh, sources );
    subMesh.tangents.swap( tangents );
    if ( GUCEF_NULL != addedVertices )
        *addedVertices = (UInt32) sources.size();
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetAnimationChannel*
CMeshPreparation::FindWeightsChannel( const CAssetAnimation& clip, const TUInt32Vector& nodes )
{GUCEF_TRACE;

    for ( size_t c=0; c<clip.channels.size(); ++c )
    {
        if ( ANIMATIONPATH_WEIGHTS != clip.channels[ c ].path || clip.channels[ c ].times.empty() )
            continue;
        if ( std::find( nodes.begin(), nodes.end(), clip.channels[ c ].targetNode ) != nodes.end() )
            return &clip.channels[ c ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::HasDifferentWeightsChannel( const CAssetAnimation& clip, const TUInt32Vector& nodes, const CAssetAnimationChannel& channel )
{GUCEF_TRACE;

    for ( size_t c=0; c<clip.channels.size(); ++c )
    {
        const CAssetAnimationChannel& other = clip.channels[ c ];
        if ( &other != &channel && ANIMATIONPATH_WEIGHTS == other.path && !other.times.empty() &&
             std::find( nodes.begin(), nodes.end(), other.targetNode ) != nodes.end() && !PlaysSame( channel, other ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CMeshPreparation::TRestWeights
CMeshPreparation::BakeRestWeights( const CAssetScene& scene, const TUInt32Vector& nodes, CAssetMesh& mesh )
{GUCEF_TRACE;

    // the rest weights of every user of the mesh: those of the node, else the defaults of the targets
    size_t targetCount = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        targetCount = std::max( targetCount, mesh.subMeshes[ s ].morphTargets.size() );
    if ( 0 == targetCount )
        return RESTWEIGHTS_NONE;
    const CAssetSubMesh::TMorphTargetVector* targets = GUCEF_NULL;
    for ( size_t s=0; s<mesh.subMeshes.size() && GUCEF_NULL == targets; ++s )
        if ( mesh.subMeshes[ s ].morphTargets.size() == targetCount )
            targets = &mesh.subMeshes[ s ].morphTargets;

    GUCEF::vector< Float32 > rest( targetCount, 0.0f );
    bool agree = true;
    const size_t users = nodes.empty() ? 1 : nodes.size();
    for ( size_t u=0; u<users; ++u )
    {
        const CAssetNode* node = nodes.empty() || nodes[ u ] >= scene.nodes.size() ? GUCEF_NULL : &scene.nodes[ nodes[ u ] ];
        for ( size_t t=0; t<targetCount; ++t )
        {
            const Float32 weight = GetRestWeight( node, (*targets)[ t ], t );
            if ( 0 == u )
                rest[ t ] = weight;
            else
            if ( rest[ t ] != weight )
                agree = false;
        }
    }
    bool nonZero = false;
    for ( size_t t=0; t<targetCount; ++t )
        nonZero = nonZero || 0.0f != rest[ t ];
    if ( !nonZero )
        return RESTWEIGHTS_NONE;

    // weights that a clip animates, or that the users do not share, cannot be a base shape
    bool animated = false;
    for ( size_t a=0; a<scene.animations.size() && !animated; ++a )
        animated = GUCEF_NULL != FindWeightsChannel( scene.animations[ a ], nodes );
    if ( animated || !agree )
        return RESTWEIGHTS_NOT_BAKED;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        const bool normals = subMesh.HasNormals();
        for ( size_t t=0; t<subMesh.morphTargets.size() && t<targetCount; ++t )
        {
            const CAssetMorphTarget& target = subMesh.morphTargets[ t ];
            if ( 0.0f == rest[ t ] )
                continue;
            for ( size_t i=0; i<(size_t) vertexCount * 3 && i<target.positionDeltas.size(); ++i )
                subMesh.positions[ i ] += rest[ t ] * target.positionDeltas[ i ];
            if ( normals )
                for ( size_t i=0; i<(size_t) vertexCount * 3 && i<target.normalDeltas.size(); ++i )
                    subMesh.normals[ i ] += rest[ t ] * target.normalDeltas[ i ];
        }
        if ( normals )
        {
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                Float32* n = &subMesh.normals[ (size_t) v * 3 ];
                const Float32 length = sqrtf( n[ 0 ]*n[ 0 ] + n[ 1 ]*n[ 1 ] + n[ 2 ]*n[ 2 ] );
                if ( length > 1e-6f )
                {
                    n[ 0 ] /= length; n[ 1 ] /= length; n[ 2 ] /= length;
                }
            }
        }
    }
    return RESTWEIGHTS_BAKED;
}

/*-------------------------------------------------------------------------*/

Float32
CMeshPreparation::GetRestWeight( const CAssetNode* node, const CAssetMorphTarget& target, size_t targetIndex )
{GUCEF_TRACE;

    if ( GUCEF_NULL != node && targetIndex < node->morphWeights.size() )
        return node->morphWeights[ targetIndex ];
    return target.defaultWeight;
}

/*-------------------------------------------------------------------------*/

void
CMeshPreparation::GetMorphTargetNames( const CAssetMesh& mesh, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh::TMorphTargetVector& targets = mesh.subMeshes[ s ].morphTargets;
        if ( targets.size() > names.size() )
            names.resize( targets.size() );
        for ( size_t t=0; t<targets.size(); ++t )
            if ( names[ t ].IsNULLOrEmpty() )
                names[ t ] = targets[ t ].name;
    }
    CORE::CString::StringSet used;
    for ( size_t t=0; t<names.size(); ++t )
    {
        const CORE::CString base = names[ t ].IsNULLOrEmpty() ? "target" + CORE::UInt32ToString( (UInt32) t ) : names[ t ];
        names[ t ] = base;
        for ( UInt32 number=2; !used.insert( names[ t ] ).second; ++number )
            names[ t ] = base + "_" + CORE::UInt32ToString( number );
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
