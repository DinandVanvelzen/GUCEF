/*
 *  binding of hair roots (and other points) to the surface of a skinned submesh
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

#include "AssetConverterLib_CHairRootBinder.h"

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

typedef MATH::CTPoint3D< Float64 > TPoint;
typedef MATH::CTVector3D< Float64 > TVector;

/** Corner 'corner' (0..2) of triangle 'triangle' of a submesh */
TPoint
CornerOf( const CAssetSubMesh& mesh, UInt32 triangle, UInt32 corner )
{GUCEF_TRACE;

    const Float32* p = &mesh.m_positions[ (size_t) mesh.m_indices[ (size_t) triangle * 3 + corner ] * 3 ];
    return TPoint( p[ 0 ], p[ 1 ], p[ 2 ] );
}

/*-------------------------------------------------------------------------*/

/** The frame of a triangle at a barycentric point: origin, first edge, second axis, normal; false when degenerate */
bool
FrameOf( const CAssetSubMesh& mesh, UInt32 triangle, const Float32* barycentric, TPoint& origin, TVector* axes )
{GUCEF_TRACE;

    const TPoint a = CornerOf( mesh, triangle, 0 );
    const TPoint b = CornerOf( mesh, triangle, 1 );
    const TPoint c = CornerOf( mesh, triangle, 2 );
    origin = TPoint( a.x * barycentric[ 0 ] + b.x * barycentric[ 1 ] + c.x * barycentric[ 2 ],
                     a.y * barycentric[ 0 ] + b.y * barycentric[ 1 ] + c.y * barycentric[ 2 ],
                     a.z * barycentric[ 0 ] + b.z * barycentric[ 1 ] + c.z * barycentric[ 2 ] );
    const TVector edge = b - a;
    const TVector normal = edge.Cross( c - a );
    if ( !edge.TryNormalize( axes[ 0 ], 0.0 ) || !normal.TryNormalize( axes[ 2 ], 0.0 ) )
        return false;
    axes[ 1 ] = axes[ 2 ].Cross( axes[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The deformation frame of a triangle: its first edge, its second edge and its unit normal. The linear map between the
 *  frames of two triangles takes the edges to the edges and the normal to the normal, so it is the deformation gradient
 *  of the surface with no stretch along the normal. False when the triangle is degenerate.
 */
bool
DeformationFrameOf( const CAssetSubMesh& mesh, UInt32 triangle, TVector* axes )
{GUCEF_TRACE;

    const TPoint a = CornerOf( mesh, triangle, 0 );
    axes[ 0 ] = CornerOf( mesh, triangle, 1 ) - a;
    axes[ 1 ] = CornerOf( mesh, triangle, 2 ) - a;
    return axes[ 0 ].Cross( axes[ 1 ] ).TryNormalize( axes[ 2 ], 0.0 );
}

/*-------------------------------------------------------------------------*/

/** The dual basis of 3 independent axes: dual[ i ] . axes[ j ] is 1 for i == j, else 0. False for dependent axes. */
bool
DualBasisOf( const TVector* axes, TVector* dual )
{GUCEF_TRACE;

    const Float64 det = axes[ 0 ].Dot( axes[ 1 ].Cross( axes[ 2 ] ) );
    if ( !( fabs( det ) > 0.0 ) )
        return false;
    const Float64 scale = 1.0 / det;
    dual[ 0 ] = axes[ 1 ].Cross( axes[ 2 ] ) * scale;
    dual[ 1 ] = axes[ 2 ].Cross( axes[ 0 ] ) * scale;
    dual[ 2 ] = axes[ 0 ].Cross( axes[ 1 ] ) * scale;
    return true;
}

/*-------------------------------------------------------------------------*/

TVector
Combine( const TVector* axes, Float64 c0, Float64 c1, Float64 c2 )
{
    return axes[ 0 ] * c0 + axes[ 1 ] * c1 + axes[ 2 ] * c2;
}

/*-------------------------------------------------------------------------*/

/** An influence of a blend: the joint and its summed weight */
class CInfluence
{
    public:
    CInfluence( UInt32 j, Float64 w ) : joint( j ), weight( w ) {}
    UInt32 joint;
    Float64 weight;
};

/** Stronger first, then the lower joint */
bool
IsStronger( const CInfluence& a, const CInfluence& b )
{
    if ( a.weight != b.weight )
        return a.weight > b.weight;
    return a.joint < b.joint;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHairRootBinder::CHairRootBinder( void )
    : m_target( GUCEF_NULL )
    , m_source( GUCEF_NULL )
    , m_mesh()
    , m_bvh()
    , m_degenerateTriangles( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CHairRootBinder::IsSameTopology( const CAssetSubMesh& a, const CAssetSubMesh& b )
{GUCEF_TRACE;

    return a.m_positions.size() == b.m_positions.size() && a.m_indices == b.m_indices;
}

/*-------------------------------------------------------------------------*/

bool
CHairRootBinder::SetTarget( const CAssetSubMesh& target, const CAssetSubMesh* source, CORE::CString& problem )
{GUCEF_TRACE;

    m_target = GUCEF_NULL;
    m_source = GUCEF_NULL;
    m_bvh.Clear();
    m_mesh.Clear();
    m_degenerateTriangles = 0;
    const size_t vertexCount = target.m_positions.size() / 3;
    if ( target.m_indices.size() < 3 || 0 != target.m_indices.size() % 3 )
    {
        problem = "The target has no triangles";
        return false;
    }
    if ( 0 == target.m_influencesPerVertex || target.m_joints.size() != vertexCount * target.m_influencesPerVertex || target.m_weights.size() != target.m_joints.size() )
    {
        problem = "The target has no skin influences";
        return false;
    }
    for ( size_t i=0; i<target.m_indices.size(); ++i )
    {
        if ( target.m_indices[ i ] >= vertexCount )
        {
            problem = "Triangle corner " + CORE::UInt64ToString( i ) + " of the target names vertex " + CORE::UInt32ToString( target.m_indices[ i ] ) + " of " + CORE::UInt64ToString( vertexCount );
            return false;
        }
    }
    if ( GUCEF_NULL != source && !IsSameTopology( target, *source ) )
    {
        problem = "The source (" + CORE::UInt64ToString( source->m_positions.size() / 3 ) + " vertices, " + CORE::UInt64ToString( source->m_indices.size() / 3 ) +
                  " triangles) does not have the topology of the target (" + CORE::UInt64ToString( vertexCount ) + " vertices, " + CORE::UInt64ToString( target.m_indices.size() / 3 ) + " triangles)";
        return false;
    }

    const CAssetSubMesh& searched = GUCEF_NULL != source ? *source : target;
    m_mesh.Reserve( (UInt32) vertexCount, (UInt32) ( searched.m_indices.size() / 3 ) );
    for ( size_t v=0; v<vertexCount; ++v )
        m_mesh.AddVertex( TPoint( searched.m_positions[ v * 3 ], searched.m_positions[ v * 3 + 1 ], searched.m_positions[ v * 3 + 2 ] ) );
    const Float32 centre[ 3 ] = { 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f };
    for ( size_t t=0; t<searched.m_indices.size() / 3; ++t )
    {
        m_mesh.AddTriangle( searched.m_indices[ t * 3 ], searched.m_indices[ t * 3 + 1 ], searched.m_indices[ t * 3 + 2 ] );
        TPoint origin;
        TVector axes[ 3 ];
        if ( !FrameOf( target, (UInt32) t, centre, origin, axes ) )
            ++m_degenerateTriangles;
    }
    if ( !m_bvh.Build( m_mesh ) )
    {
        problem = "The search structure over the triangles of the target cannot be built";
        return false;
    }
    m_target = &target;
    m_source = source;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CHairRootBinder::GetDegenerateTriangleCount( void ) const
{GUCEF_TRACE;

    return m_degenerateTriangles;
}

/*-------------------------------------------------------------------------*/

void
CHairRootBinder::BlendInfluences( UInt32 triangle, const Float64* barycentric, UInt32 maxInfluences, UInt32* joints, Float32* weights ) const
{GUCEF_TRACE;

    const CAssetSubMesh& target = *m_target;
    const UInt32 perVertex = target.m_influencesPerVertex;
    GUCEF::vector< CInfluence > blend;
    blend.reserve( (size_t) perVertex * 3 );
    for ( UInt32 c=0; c<3; ++c )
    {
        const size_t vertex = target.m_indices[ (size_t) triangle * 3 + c ];
        for ( UInt32 i=0; i<perVertex; ++i )
        {
            const Float64 w = barycentric[ c ] * (Float64) target.m_weights[ vertex * perVertex + i ];
            if ( w <= 0.0 )
                continue;
            const UInt32 joint = target.m_joints[ vertex * perVertex + i ];
            size_t k = 0;
            while ( k < blend.size() && blend[ k ].joint != joint )
                ++k;
            if ( k < blend.size() )
                blend[ k ].weight += w;
            else
                blend.push_back( CInfluence( joint, w ) );
        }
    }
    std::sort( blend.begin(), blend.end(), IsStronger );
    const size_t kept = blend.size() < maxInfluences ? blend.size() : maxInfluences;
    Float64 total = 0.0;
    for ( size_t k=0; k<kept; ++k )
        total += blend[ k ].weight;
    for ( UInt32 k=0; k<maxInfluences; ++k )
    {
        joints[ k ] = k < kept ? blend[ k ].joint : 0;
        weights[ k ] = k < kept && total > 0.0 ? (Float32) ( blend[ k ].weight / total ) : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CHairRootBinder::TransferPoint( const CAssetSubMesh& source, const CAssetSubMesh& target, UInt32 triangle, const Float32* barycentric, const Float32* in, Float32* out )
{GUCEF_TRACE;

    TPoint sourceOrigin;
    TPoint targetOrigin;
    TVector sourceAxes[ 3 ];
    TVector targetAxes[ 3 ];
    const bool sourceFrame = FrameOf( source, triangle, barycentric, sourceOrigin, sourceAxes );
    const bool targetFrame = FrameOf( target, triangle, barycentric, targetOrigin, targetAxes );
    const TVector offset = TPoint( in[ 0 ], in[ 1 ], in[ 2 ] ) - sourceOrigin;
    if ( !sourceFrame || !targetFrame )
    {
        const TPoint moved = targetOrigin + offset;
        out[ 0 ] = (Float32) moved.x;
        out[ 1 ] = (Float32) moved.y;
        out[ 2 ] = (Float32) moved.z;
        return false;
    }
    TPoint moved = targetOrigin;
    for ( UInt32 a=0; a<3; ++a )
        moved += targetAxes[ a ] * offset.Dot( sourceAxes[ a ] );
    out[ 0 ] = (Float32) moved.x;
    out[ 1 ] = (Float32) moved.y;
    out[ 2 ] = (Float32) moved.z;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairRootBinder::TransferDirections( const CAssetSubMesh& source, const CAssetSubMesh& target, UInt32 triangle, Float32* normal, Float32* tangent )
{GUCEF_TRACE;

    TVector sourceAxes[ 3 ];
    TVector targetAxes[ 3 ];
    TVector sourceDual[ 3 ];
    TVector targetDual[ 3 ];
    if ( !DeformationFrameOf( source, triangle, sourceAxes ) || !DeformationFrameOf( target, triangle, targetAxes ) ||
         !DualBasisOf( sourceAxes, sourceDual ) || !DualBasisOf( targetAxes, targetDual ) )
        return false;

    // the deformation gradient M takes the source axes to the target axes: M x = sum( ( sourceDual[ i ] . x ) targetAxes[ i ] );
    // a normal goes by the inverse transpose: n' = sum( ( sourceAxes[ i ] . n ) targetDual[ i ] ). Both preserve the
    // orthogonality of a normal and a tangent, and as the determinant of M is positive the handedness of the tangent is kept.
    TVector carriedNormal;
    TVector carriedTangent;
    bool hasNormal = false;
    if ( GUCEF_NULL != normal )
    {
        const TVector n( normal[ 0 ], normal[ 1 ], normal[ 2 ] );
        const TVector moved = Combine( targetDual, sourceAxes[ 0 ].Dot( n ), sourceAxes[ 1 ].Dot( n ), sourceAxes[ 2 ].Dot( n ) );
        hasNormal = moved.TryNormalize( carriedNormal, 0.0 );
    }
    if ( GUCEF_NULL != tangent )
    {
        const TVector t( tangent[ 0 ], tangent[ 1 ], tangent[ 2 ] );
        TVector moved = Combine( targetAxes, sourceDual[ 0 ].Dot( t ), sourceDual[ 1 ].Dot( t ), sourceDual[ 2 ].Dot( t ) );
        if ( hasNormal )
            moved = moved - carriedNormal * moved.Dot( carriedNormal );     // Gram-Schmidt: unit tangent in the plane of the unit normal
        if ( moved.TryNormalize( carriedTangent, 0.0 ) )
        {
            tangent[ 0 ] = (Float32) carriedTangent.x;
            tangent[ 1 ] = (Float32) carriedTangent.y;
            tangent[ 2 ] = (Float32) carriedTangent.z;
        }
    }
    if ( hasNormal )
    {
        normal[ 0 ] = (Float32) carriedNormal.x;
        normal[ 1 ] = (Float32) carriedNormal.y;
        normal[ 2 ] = (Float32) carriedNormal.z;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairRootBinder::Bind( const TFloatVector& points             ,
                       UInt32 maxInfluences                   ,
                       TUInt32Vector& triangles               ,
                       TFloatVector& barycentrics             ,
                       TUInt32Vector& joints                  ,
                       TFloatVector& weights                  ,
                       TFloatVector& movedPoints              ,
                       TFloatVector& distances                ,
                       CORE::CString& problem                 ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_target )
    {
        problem = "No target is set";
        return false;
    }
    if ( 0 == maxInfluences )
    {
        problem = "The number of influences per point is 0";
        return false;
    }
    const size_t count = points.size() / 3;
    triangles.assign( count, 0 );
    barycentrics.assign( count * 3, 0.0f );
    joints.assign( count * maxInfluences, 0 );
    weights.assign( count * maxInfluences, 0.0f );
    movedPoints.assign( points.begin(), points.begin() + count * 3 );
    distances.assign( count, 0.0f );
    const Float64 noLimit = MATH::CTNumericTraits< Float64 >::Max();
    for ( size_t p=0; p<count; ++p )
    {
        const TPoint point( points[ p * 3 ], points[ p * 3 + 1 ], points[ p * 3 + 2 ] );
        TBvh::TClosestPoint closest;
        if ( !m_bvh.GetClosestPoint( point, noLimit, closest ) )
        {
            problem = "Point " + CORE::UInt64ToString( p ) + " has no closest triangle";
            return false;
        }
        const GEOMETRY::CTTriangle3D< Float64 > triangle = m_mesh.GetTriangle( closest.triangle );
        TVector bary;
        Float64 share[ 3 ] = { 0.0, 0.0, 0.0 };
        if ( triangle.TryGetBarycentric( closest.point, bary ) )
        {
            // the closest point lies on the triangle: rounding outside it is clamped
            share[ 0 ] = bary.x > 0.0 ? bary.x : 0.0;
            share[ 1 ] = bary.y > 0.0 ? bary.y : 0.0;
            share[ 2 ] = bary.z > 0.0 ? bary.z : 0.0;
        }
        Float64 total = share[ 0 ] + share[ 1 ] + share[ 2 ];
        if ( total <= 0.0 )
        {
            // a degenerate triangle: the nearest corner
            UInt32 nearest = 0;
            Float64 best = noLimit;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 d = ( point - triangle.GetVertex( c ) ).GetSquaredLength();
                if ( d < best )
                {
                    best = d;
                    nearest = c;
                }
            }
            share[ nearest ] = 1.0;
            total = 1.0;
        }
        for ( UInt32 c=0; c<3; ++c )
        {
            share[ c ] /= total;
            barycentrics[ p * 3 + c ] = (Float32) share[ c ];
        }
        triangles[ p ] = closest.triangle;
        distances[ p ] = (Float32) sqrt( closest.squaredDistance );
        BlendInfluences( closest.triangle, share, maxInfluences, &joints[ p * maxInfluences ], &weights[ p * maxInfluences ] );
        if ( GUCEF_NULL != m_source )
            TransferPoint( *m_source, *m_target, closest.triangle, &barycentrics[ p * 3 ], &points[ p * 3 ], &movedPoints[ p * 3 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
