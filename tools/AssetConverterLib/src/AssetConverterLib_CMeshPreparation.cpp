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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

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

/** The least cosine between the normal of a corner and that of its triangle: a normal map cannot show what is behind the surface */
const Float32 LeastFacing = 0.0f;

/** The least height of a triangle, as a part of its longest side, that gives it a direction of its own */
const Float32 LeastHeight = 1.0e-3f;

/** The height of a triangle as a part of its longest side below which it counts less for the normals of its corners */
const Float32 ThinHeight = 0.1f;

/** Points that are no farther apart than about this part of the largest side of the mesh are one place */
const Float32 SamePlace = 1.0e-5f;

/** Whether two submeshes have the same streams, so they can be one */
bool
HaveSameStreams( const CAssetSubMesh& a, const CAssetSubMesh& b )
{GUCEF_TRACE;

    if ( 0 == a.GetVertexCount() || 0 == b.GetVertexCount() )
        return false;
    if ( a.HasNormals() != b.HasNormals() || a.HasTangents() != b.HasTangents() || a.GetUvSetCount() != b.GetUvSetCount() ||
         a.m_colours.empty() != b.m_colours.empty() || a.m_masks.empty() != b.m_masks.empty() || a.IsSkinned() != b.IsSkinned() || a.m_morphTargets.size() != b.m_morphTargets.size() )
        return false;
    if ( !a.m_colours.empty() && ( a.m_coloursAreBaseColour != b.m_coloursAreBaseColour || a.m_colours.size() / a.GetVertexCount() != b.m_colours.size() / b.GetVertexCount() ) )
        return false;
    if ( a.IsSkinned() && a.m_influencesPerVertex != b.m_influencesPerVertex )
        return false;
    for ( size_t t=0; t<a.m_morphTargets.size(); ++t )
        if ( a.m_morphTargets[ t ].name != b.m_morphTargets[ t ].name || a.m_morphTargets[ t ].normalDeltas.empty() != b.m_morphTargets[ t ].normalDeltas.empty() )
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
        int order = Compare( m_subMesh->m_positions, 3, a, b );
        if ( 0 == order )
            order = Compare( m_subMesh->m_normals, 3, a, b );
        return 0 != order ? order : Compare( m_subMesh->m_uvSets[ m_uvSet ], 2, a, b );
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

/** A side of a triangle between two places, with the corners that the triangle has there */
class CCornerEdge
{
    public:

    UInt32 lowPlace;
    UInt32 highPlace;
    UInt32 lowCorner;
    UInt32 highCorner;
    UInt32 triangle;
    bool isUpwards;     /**< whether the triangle goes from the low place to the high one */

    CCornerEdge( UInt32 theTriangle, UInt32 placeA, UInt32 cornerA, UInt32 placeB, UInt32 cornerB )
        : lowPlace( std::min( placeA, placeB ) )
        , highPlace( std::max( placeA, placeB ) )
        , lowCorner( placeA < placeB ? cornerA : cornerB )
        , highCorner( placeA < placeB ? cornerB : cornerA )
        , triangle( theTriangle )
        , isUpwards( placeA < placeB )
    {GUCEF_TRACE;
    }

    bool operator<( const CCornerEdge& other ) const
    {
        if ( lowPlace != other.lowPlace )
            return lowPlace < other.lowPlace;
        return highPlace != other.highPlace ? highPlace < other.highPlace : triangle < other.triangle;
    }
};

/*-------------------------------------------------------------------------*/

/** The corner that stands for the set of a corner; the sets get flatter on the way */
UInt32
FindSet( CMeshPreparation::TUInt32Vector& sets, UInt32 corner )
{GUCEF_TRACE;

    while ( sets[ corner ] != corner )
    {
        sets[ corner ] = sets[ sets[ corner ] ];
        corner = sets[ corner ];
    }
    return corner;
}

/*-------------------------------------------------------------------------*/

bool
HasSameNormal( const CAssetSubMesh::TFloatVector& normals, UInt32 a, UInt32 b )
{GUCEF_TRACE;

    return normals[ (size_t) a*3 ] * normals[ (size_t) b*3 ] + normals[ (size_t) a*3+1 ] * normals[ (size_t) b*3+1 ] + normals[ (size_t) a*3+2 ] * normals[ (size_t) b*3+2 ] > 0.9999f;
}

/*-------------------------------------------------------------------------*/

void
UniteSets( CMeshPreparation::TUInt32Vector& sets, UInt32 a, UInt32 b )
{GUCEF_TRACE;

    a = FindSet( sets, a );
    b = FindSet( sets, b );
    sets[ std::max( a, b ) ] = std::min( a, b );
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
    AppendCopies( subMesh.m_positions, vertexCount, sources );
    AppendCopies( subMesh.m_normals, vertexCount, sources );
    AppendCopies( subMesh.m_tangents, vertexCount, sources );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        AppendCopies( subMesh.m_uvSets[ u ], vertexCount, sources );
    AppendCopies( subMesh.m_colours, vertexCount, sources );
    AppendCopies( subMesh.m_masks, vertexCount, sources );
    AppendCopies( subMesh.m_joints, vertexCount, sources );
    AppendCopies( subMesh.m_weights, vertexCount, sources );
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
    {
        AppendCopies( subMesh.m_morphTargets[ t ].positionDeltas, vertexCount, sources );
        AppendCopies( subMesh.m_morphTargets[ t ].normalDeltas, vertexCount, sources );
        AppendCopies( subMesh.m_morphTargets[ t ].tangentDeltas, vertexCount, sources );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshPreparation::AppendSubMesh( CAssetSubMesh& target, const CAssetSubMesh& source )
{GUCEF_TRACE;

    const UInt32 offset = target.GetVertexCount();
    AppendAll( target.m_positions, source.m_positions );
    AppendAll( target.m_normals, source.m_normals );
    AppendAll( target.m_tangents, source.m_tangents );
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        AppendAll( target.m_uvSets[ u ], source.m_uvSets[ u ] );
    AppendAll( target.m_colours, source.m_colours );
    AppendAll( target.m_masks, source.m_masks );
    AppendAll( target.m_joints, source.m_joints );
    AppendAll( target.m_weights, source.m_weights );
    for ( size_t i=0; i<source.m_indices.size(); ++i )
        target.m_indices.push_back( source.m_indices[ i ] + offset );
    for ( size_t t=0; t<source.m_morphTargets.size() && t<target.m_morphTargets.size(); ++t )
    {
        AppendAll( target.m_morphTargets[ t ].positionDeltas, source.m_morphTargets[ t ].positionDeltas );
        AppendAll( target.m_morphTargets[ t ].normalDeltas, source.m_morphTargets[ t ].normalDeltas );
        AppendAll( target.m_morphTargets[ t ].tangentDeltas, source.m_morphTargets[ t ].tangentDeltas );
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
            if ( merged.subMeshes[ m ].m_materialIndex == source.m_materialIndex && merged.subMeshes[ m ].m_hiddenBy == source.m_hiddenBy && HaveSameStreams( merged.subMeshes[ m ], source ) )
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
    const UInt32 n = subMesh.m_influencesPerVertex;
    Float32 total = 0.0f;
    for ( UInt32 i=0; i<n; ++i )
    {
        const size_t at = (size_t) vertex * n + i;
        if ( at >= subMesh.m_weights.size() || at >= subMesh.m_joints.size() || subMesh.m_weights[ at ] <= 0.0f )
            continue;
        influences.push_back( CSkinInfluence( subMesh.m_joints[ at ], subMesh.m_weights[ at ] ) );
        total += subMesh.m_weights[ at ];
    }
    std::sort( influences.begin(), influences.end(), CSkinInfluence::IsStronger );
    return total;
}

/*-------------------------------------------------------------------------*/

void
CMeshPreparation::ReduceInfluences( CAssetSubMesh& subMesh, UInt32 maxInfluences, CInfluenceReduction& reduction )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( 0 == maxInfluences || subMesh.m_influencesPerVertex <= maxInfluences || !subMesh.IsSkinned() )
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
    subMesh.m_joints.swap( joints );
    subMesh.m_weights.swap( weights );
    subMesh.m_influencesPerVertex = maxInfluences;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::NeedsTangents( const CAssetScene& scene, const CAssetSubMesh& subMesh, UInt32& uvSet )
{GUCEF_TRACE;

    if ( subMesh.HasTangents() || subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() )
        return false;
    const CAssetMaterial& material = scene.m_materials[ subMesh.m_materialIndex ];
    if ( !material.m_normalTexture.IsUsed() || material.m_unlit )
        return false;
    uvSet = material.m_normalTexture.texCoord;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshPreparation::CanGenerateTangents( const CAssetSubMesh& subMesh, UInt32 uvSet )
{GUCEF_TRACE;

    return subMesh.HasNormals() && uvSet < CAssetSubMesh::MaxUvSets && subMesh.m_uvSets[ uvSet ].size() >= (size_t) subMesh.GetVertexCount() * 2;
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
    const CAssetSubMesh::TFloatVector& uv = subMesh.m_uvSets[ uvSet ];
    const UInt32 cornerCount = (UInt32) ( ( subMesh.m_indices.size() / 3 ) * 3 );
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
        const UInt32* const corner = &subMesh.m_indices[ i ];
        if ( corner[ 0 ] >= vertexCount || corner[ 1 ] >= vertexCount || corner[ 2 ] >= vertexCount )
            continue;
        const TVector3 p[ 3 ] = { VectorAt( subMesh.m_positions, corner[ 0 ] ), VectorAt( subMesh.m_positions, corner[ 1 ] ), VectorAt( subMesh.m_positions, corner[ 2 ] ) };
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
            const TVector3 n = VectorAt( subMesh.m_normals, corner[ c ] );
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
        const UInt32 to = canSplit ? groups.Find( c ) : subMesh.m_indices[ c ];
        uSums[ to ] += uDirections[ c ];
        vSums[ to ] += vDirections[ c ];
    }

    subMesh.m_tangents.assign( (size_t) vertexCount * 4, 0.0f );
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
            const UInt32 vertex = subMesh.m_indices[ c ], group = groups.Find( c );
            Float32 w = 1.0f;
            const TVector3 t = ToTangent( VectorAt( subMesh.m_normals, vertex ), uSums[ group ], vSums[ group ], w );
            const Float32 values[ 4 ] = { t.x, t.y, t.z, w };
            if ( !isSet[ vertex ] )
            {
                std::copy( values, values + 4, subMesh.m_tangents.begin() + (size_t) vertex * 4 );
                isSet[ vertex ] = true;
                if ( noVertex == tangentOfPoint[ pointOf[ vertex ] ] )
                    tangentOfPoint[ pointOf[ vertex ] ] = vertex;
                continue;
            }
            // the vertex, or one of its copies, with this tangent; else another copy
            UInt32 candidate = vertex, last = vertex;
            while ( noVertex != candidate )
            {
                const Float32* const has = candidate < vertexCount ? &subMesh.m_tangents[ (size_t) candidate * 4 ] : &added[ (size_t) ( candidate - vertexCount ) * 4 ];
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
            subMesh.m_indices[ c ] = candidate;
        }
    }

    // what is left has no UV direction of its own: the tangent of its point, else any in the plane
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        if ( isSet[ v ] )
            continue;
        const UInt32 same = tangentOfPoint[ pointOf[ v ] ];
        Float32* const tangent = &subMesh.m_tangents[ (size_t) v * 4 ];
        if ( noVertex != same )
        {
            std::copy( subMesh.m_tangents.begin() + (size_t) same * 4, subMesh.m_tangents.begin() + (size_t) same * 4 + 4, tangent );
            continue;
        }
        const TVector3 none( 0.0f, 0.0f, 0.0f );
        const TVector3 t = ToTangent( VectorAt( subMesh.m_normals, v ), canSplit ? none : uSums[ v ], canSplit ? none : vSums[ v ], tangent[ 3 ] );
        tangent[ 0 ] = t.x;
        tangent[ 1 ] = t.y;
        tangent[ 2 ] = t.z;
    }
    if ( sources.empty() )
        return true;

    CAssetSubMesh::TFloatVector tangents;
    tangents.swap( subMesh.m_tangents );
    tangents.insert( tangents.end(), added.begin(), added.end() );
    AppendVertexCopies( subMesh, sources );
    subMesh.m_tangents.swap( tangents );
    if ( GUCEF_NULL != addedVertices )
        *addedVertices = (UInt32) sources.size();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshPreparation::GenerateNormals( CAssetMesh& mesh, Float32 creaseAngle, const TBoolVector& keepsNormals )
{GUCEF_TRACE;

    // the corners of all triangles behind each other, with the places of all submeshes together
    CAssetSubMesh::TFloatVector positions;
    TUInt32Vector starts;
    size_t cornerCount = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        starts.push_back( (UInt32) ( positions.size() / 3 ) );
        positions.insert( positions.end(), mesh.subMeshes[ s ].m_positions.begin(), mesh.subMeshes[ s ].m_positions.end() );
        cornerCount += mesh.subMeshes[ s ].m_indices.size() / 3 * 3;
    }
    if ( 0 == cornerCount )
        return;
    // points that only the rounding of the source keeps apart are one place
    Float32 largest = 0.0f;
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        Float32 low = GUCEF_FLOAT32MAX, high = -GUCEF_FLOAT32MAX;
        for ( size_t p=axis; p<positions.size(); p+=3 )
        {
            low = std::min( low, positions[ p ] );
            high = std::max( high, positions[ p ] );
        }
        largest = std::max( largest, high - low );
    }
    CAssetSubMesh::TFloatVector rounded( positions );
    const Float32 cell = largest * SamePlace;
    // the sum makes one of both zeros
    for ( size_t p=0; p<rounded.size(); ++p )
        rounded[ p ] = ( cell > 0.0f && cell < GUCEF_FLOAT32MAX ? floorf( rounded[ p ] / cell + 0.5f ) : rounded[ p ] ) + 0.0f;
    TUInt32Vector places;
    CMeshSimplifier::FindPlaces( rounded, places );

    const TVector3 none( 0.0f, 0.0f, 0.0f );
    GUCEF::vector< TVector3 > normals( cornerCount / 3, none );
    CAssetSubMesh::TFloatVector angles( cornerCount, 0.0f );
    GUCEF::vector< CCornerEdge > edges;
    edges.reserve( cornerCount );
    TUInt32Vector needles;
    TBoolVector isThin( cornerCount / 3, false );
    UInt32 corner = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3, corner+=3 )
        {
            UInt32 at[ 3 ];
            TVector3 points[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                at[ c ] = places[ starts[ s ] + subMesh.m_indices[ i+c ] ];
                points[ c ] = TVector3( positions[ (size_t) at[ c ]*3 ], positions[ (size_t) at[ c ]*3+1 ], positions[ (size_t) at[ c ]*3+2 ] );
            }
            TVector3 normal = ( points[ 1 ] - points[ 0 ] ).Cross( points[ 2 ] - points[ 0 ] );
            const Float32 longest = std::max( ( points[ 1 ] - points[ 0 ] ).GetLength(), std::max( ( points[ 2 ] - points[ 1 ] ).GetLength(), ( points[ 0 ] - points[ 2 ] ).GetLength() ) );
            if ( !normal.IsFinite() || !( longest > 0.0f ) )
                continue;
            // a thin triangle has little to say: the wide corner of a sliver would count more than all others at its place
            const Float32 shape = std::min( 1.0f, normal.GetLength() / ( ThinHeight * longest * longest ) );
            isThin[ corner / 3 ] = shape < 1.0f;
            const bool isNeedle = normal.GetLength() < LeastHeight * longest * longest || !normal.TryNormalize( normal, 1.0e-20f );
            if ( isNeedle )
                needles.push_back( corner / 3 );
            else
                normals[ corner / 3 ] = normal;
            for ( UInt32 c=0; c<3; ++c )
            {
                const TVector3 u = points[ ( c + 1 ) % 3 ] - points[ c ], v = points[ ( c + 2 ) % 3 ] - points[ c ];
                angles[ corner + c ] = isNeedle ? 0.0f : shape * atan2f( u.Cross( v ).GetLength(), u.Dot( v ) );
                edges.push_back( CCornerEdge( corner / 3, at[ c ], corner + c, at[ ( c + 1 ) % 3 ], corner + ( c + 1 ) % 3 ) );
            }
        }
    }
    std::sort( edges.begin(), edges.end() );

    // a needle has the direction of a triangle next to it, by way of other needles as well: its own is that of the rounding
    for ( bool isChanged=!needles.empty(); isChanged; )
    {
        isChanged = false;
        for ( size_t first=0; first+1<edges.size(); ++first )
        {
            const CCornerEdge& a = edges[ first ];
            const CCornerEdge& b = edges[ first + 1 ];
            if ( a.lowPlace != b.lowPlace || a.highPlace != b.highPlace || a.isUpwards == b.isUpwards || ( normals[ a.triangle ] == none ) == ( normals[ b.triangle ] == none ) )
                continue;
            if ( normals[ a.triangle ] == none )
                normals[ a.triangle ] = normals[ b.triangle ];
            else
                normals[ b.triangle ] = normals[ a.triangle ];
            isChanged = true;
        }
    }

    // corners that belong to one surface around their place: a surface that the mesh has smooth stays that where the reduction folds it
    CAssetSubMesh::TFloatVector had( cornerCount * 3, 0.0f );
    corner = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const size_t count = subMesh.m_indices.size() / 3 * 3;
        for ( size_t c=0; c<count && subMesh.HasNormals(); ++c )
            std::copy( subMesh.m_normals.begin() + (size_t) subMesh.m_indices[ c ]*3, subMesh.m_normals.begin() + (size_t) subMesh.m_indices[ c ]*3 + 3, had.begin() + ( corner + c )*3 );
        corner += (UInt32) count;
    }
    TUInt32Vector sets( cornerCount );
    for ( UInt32 c=0; c<(UInt32) cornerCount; ++c )
        sets[ c ] = c;
    const Float32 creaseCosine = cosf( creaseAngle * MATH::CTMathConstants< Float32 >::RadiansPerDegree() ) - 1.0e-5f;
    for ( size_t first=0; first<edges.size(); ++first )
        for ( size_t second=first+1; second<edges.size() && edges[ second ].lowPlace == edges[ first ].lowPlace && edges[ second ].highPlace == edges[ first ].highPlace; ++second )
        {
            if ( edges[ first ].isUpwards == edges[ second ].isUpwards )
                continue;
            const bool isFlat = normals[ edges[ first ].triangle ].Dot( normals[ edges[ second ].triangle ] ) >= creaseCosine;
            if ( isFlat || HasSameNormal( had, edges[ first ].lowCorner, edges[ second ].lowCorner ) )
                UniteSets( sets, edges[ first ].lowCorner, edges[ second ].lowCorner );
            if ( isFlat || HasSameNormal( had, edges[ first ].highCorner, edges[ second ].highCorner ) )
                UniteSets( sets, edges[ first ].highCorner, edges[ second ].highCorner );
        }
    GUCEF::vector< TVector3 > sums( cornerCount, none );
    for ( UInt32 c=0; c<(UInt32) cornerCount; ++c )
        sums[ FindSet( sets, c ) ] += normals[ c / 3 ] * angles[ c ];

    corner = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount(), first = corner;
        const UInt32 count = (UInt32) ( subMesh.m_indices.size() / 3 * 3 );
        corner += count;
        if ( s < keepsNormals.size() && keepsNormals[ s ] )
            continue;
        const bool hadNormals = subMesh.HasNormals();
        if ( !hadNormals )
            subMesh.m_normals.assign( (size_t) vertexCount * 3, 0.0f );
        subMesh.m_tangents.clear();
        for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
            subMesh.m_morphTargets[ t ].tangentDeltas.clear();

        // per vertex a list of what its corners have: the set, or for a corner that faces away from the mean of its set the triangle
        TUInt32Vector keys, next, sources;
        TUInt32Vector heads( vertexCount, GUCEF_UINT32MAX );
        CAssetSubMesh::TFloatVector made;
        TUInt32Vector vertices;     // of the entries of the lists
        for ( UInt32 c=0; c<count; ++c )
        {
            const UInt32 vertex = subMesh.m_indices[ c ], triangle = ( first + c ) / 3;
            if ( normals[ triangle ] == none )
                continue;
            UInt32 key = FindSet( sets, first + c );
            TVector3 normal = sums[ key ];
            // a thin one takes the normal of its place whichever way it faces: with one of its own it would be an island that is all border
            if ( !normal.TryNormalize( normal, 1.0e-6f ) || ( !isThin[ triangle ] && normal.Dot( normals[ triangle ] ) < LeastFacing ) )
            {
                normal = normals[ triangle ];
                key = (UInt32) cornerCount + triangle;
            }
            UInt32 entry = heads[ vertex ];
            while ( GUCEF_UINT32MAX != entry && keys[ entry ] != key )
                entry = next[ entry ];
            if ( GUCEF_UINT32MAX == entry )
            {
                entry = (UInt32) keys.size();
                keys.push_back( key );
                next.push_back( heads[ vertex ] );
                if ( GUCEF_UINT32MAX == heads[ vertex ] )
                    vertices.push_back( vertex );
                else
                {
                    vertices.push_back( vertexCount + (UInt32) sources.size() );
                    sources.push_back( vertex );
                }
                heads[ vertex ] = entry;
                made.push_back( normal.x );
                made.push_back( normal.y );
                made.push_back( normal.z );
            }
            subMesh.m_indices[ c ] = vertices[ entry ];
        }
        AppendVertexCopies( subMesh, sources );
        for ( size_t e=0; e<vertices.size(); ++e )
            for ( UInt32 c=0; c<3; ++c )
                subMesh.m_normals[ (size_t) vertices[ e ]*3+c ] = made[ e*3+c ];
        // a vertex that no triangle with an area uses has to have one as well
        for ( UInt32 v=0; v<vertexCount && !hadNormals; ++v )
            if ( GUCEF_UINT32MAX == heads[ v ] )
                subMesh.m_normals[ (size_t) v*3+1 ] = 1.0f;
    }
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
        targetCount = std::max( targetCount, mesh.subMeshes[ s ].m_morphTargets.size() );
    if ( 0 == targetCount )
        return RESTWEIGHTS_NONE;
    const CAssetSubMesh::TMorphTargetVector* targets = GUCEF_NULL;
    for ( size_t s=0; s<mesh.subMeshes.size() && GUCEF_NULL == targets; ++s )
        if ( mesh.subMeshes[ s ].m_morphTargets.size() == targetCount )
            targets = &mesh.subMeshes[ s ].m_morphTargets;

    GUCEF::vector< Float32 > rest( targetCount, 0.0f );
    bool agree = true;
    const size_t users = nodes.empty() ? 1 : nodes.size();
    for ( size_t u=0; u<users; ++u )
    {
        const CAssetNode* node = nodes.empty() || nodes[ u ] >= scene.m_nodes.size() ? GUCEF_NULL : &scene.m_nodes[ nodes[ u ] ];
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
    for ( size_t a=0; a<scene.m_animations.size() && !animated; ++a )
        animated = GUCEF_NULL != FindWeightsChannel( scene.m_animations[ a ], nodes );
    if ( animated || !agree )
        return RESTWEIGHTS_NOT_BAKED;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        const bool normals = subMesh.HasNormals();
        for ( size_t t=0; t<subMesh.m_morphTargets.size() && t<targetCount; ++t )
        {
            const CAssetMorphTarget& target = subMesh.m_morphTargets[ t ];
            if ( 0.0f == rest[ t ] )
                continue;
            for ( size_t i=0; i<(size_t) vertexCount * 3 && i<target.positionDeltas.size(); ++i )
                subMesh.m_positions[ i ] += rest[ t ] * target.positionDeltas[ i ];
            if ( normals )
                for ( size_t i=0; i<(size_t) vertexCount * 3 && i<target.normalDeltas.size(); ++i )
                    subMesh.m_normals[ i ] += rest[ t ] * target.normalDeltas[ i ];
        }
        if ( normals )
        {
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                Float32* n = &subMesh.m_normals[ (size_t) v * 3 ];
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
        const CAssetSubMesh::TMorphTargetVector& targets = mesh.subMeshes[ s ].m_morphTargets;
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
