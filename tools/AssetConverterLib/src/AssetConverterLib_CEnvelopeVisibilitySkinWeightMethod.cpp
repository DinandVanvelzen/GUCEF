/*
 *  AssetConverterLib: the envelope + visibility method of the skin weight solver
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

#include "AssetConverterLib_CEnvelopeVisibilitySkinWeightMethod.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CEnvelopeVisibilitySkinWeightMethod::TypeName = "envelopeVisibility";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A visible bone further than this times the distance of the nearest bone is not one the vertex sees */
const Float64 FarthestSeenRatio = 8.0;

/** The closest point of the segment a-b to p */
void
ClosestOnSegment( const Float64* p, const Float64* a, const Float64* b, Float64* out )
{
    const Float64 ab[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
    const Float64 length2 = ab[ 0 ]*ab[ 0 ] + ab[ 1 ]*ab[ 1 ] + ab[ 2 ]*ab[ 2 ];
    Float64 t = 0.0;
    if ( length2 > 0.0 )
    {
        t = ( ( p[ 0 ] - a[ 0 ] )*ab[ 0 ] + ( p[ 1 ] - a[ 1 ] )*ab[ 1 ] + ( p[ 2 ] - a[ 2 ] )*ab[ 2 ] ) / length2;
        if ( t < 0.0 ) t = 0.0;
        if ( t > 1.0 ) t = 1.0;
    }
    for ( UInt32 i=0; i<3; ++i )
        out[ i ] = a[ i ] + t * ab[ i ];
}

}

/*-------------------------------------------------------------------------*/

CEnvelopeVisibilitySkinWeightMethod::CEnvelopeVisibilitySkinWeightMethod( void )
    : CISkinWeightMethod()
    , m_problem( GUCEF_NULL )
    , m_mesh( GUCEF_NULL )
    , m_normals( GUCEF_NULL )
    , m_bvh( GUCEF_NULL )
    , m_offset( 0.0 )
    , m_minDistance( 0.0 )
    , m_closest()
    , m_distance()
    , m_order()
    , m_visible()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvelopeVisibilitySkinWeightMethod::~CEnvelopeVisibilitySkinWeightMethod()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CEnvelopeVisibilitySkinWeightMethod::GetType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

bool
CEnvelopeVisibilitySkinWeightMethod::Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText )
{GUCEF_TRACE;

    if ( problem.bones.empty() )
    {
        problemText = "the problem has no bones";
        return false;
    }
    if ( problem.parameters.power <= 0.0 )
    {
        problemText = "the envelope power must be above 0";
        return false;
    }
    m_problem = &problem;
    m_mesh = &weldedMesh;
    m_normals = &normals;
    m_bvh = &bvh;

    // the size of the mesh sets the step inside the surface and the smallest distance
    Float64 lo[ 3 ] = { 0.0, 0.0, 0.0 }, hi[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( size_t v=0; v<weldedMesh.vertices.size(); ++v )
    {
        const Float64 p[ 3 ] = { weldedMesh.vertices[ v ].x, weldedMesh.vertices[ v ].y, weldedMesh.vertices[ v ].z };
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( 0 == v || p[ i ] < lo[ i ] ) lo[ i ] = p[ i ];
            if ( 0 == v || p[ i ] > hi[ i ] ) hi[ i ] = p[ i ];
        }
    }
    const Float64 size = sqrt( ( hi[ 0 ] - lo[ 0 ] )*( hi[ 0 ] - lo[ 0 ] ) + ( hi[ 1 ] - lo[ 1 ] )*( hi[ 1 ] - lo[ 1 ] ) + ( hi[ 2 ] - lo[ 2 ] )*( hi[ 2 ] - lo[ 2 ] ) );
    m_offset = size > 0.0 ? size * 1e-4 : 1e-6;
    m_minDistance = size > 0.0 ? size * 1e-6 : 1e-9;

    const size_t count = problem.bones.size();
    m_closest.resize( count );
    m_distance.resize( count );
    m_order.resize( count );
    m_visible.resize( count );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvelopeVisibilitySkinWeightMethod::IsVisible( const TPoint& vertex, const TVector& normal, const TPoint& point ) const
{GUCEF_TRACE;

    if ( !m_problem->parameters.visibility )
        return true;

    // start a small step inside the surface, so the triangles around the vertex are not hit
    const Float64 normalLength2 = normal.x*normal.x + normal.y*normal.y + normal.z*normal.z;
    Float64 origin[ 3 ] = { vertex.x, vertex.y, vertex.z };
    const Float64 toPoint[ 3 ] = { point.x - vertex.x, point.y - vertex.y, point.z - vertex.z };
    const Float64 distance = sqrt( toPoint[ 0 ]*toPoint[ 0 ] + toPoint[ 1 ]*toPoint[ 1 ] + toPoint[ 2 ]*toPoint[ 2 ] );
    if ( distance <= m_offset )
        return true;
    const Float64 step = m_offset < 0.25 * distance ? m_offset : 0.25 * distance;
    if ( normalLength2 > 0.0 )
    {
        const Float64 scale = step / sqrt( normalLength2 );
        origin[ 0 ] -= normal.x * scale;
        origin[ 1 ] -= normal.y * scale;
        origin[ 2 ] -= normal.z * scale;
    }
    else
    {
        for ( UInt32 i=0; i<3; ++i )
            origin[ i ] += toPoint[ i ] * ( step / distance );
    }
    const TPoint from( origin[ 0 ], origin[ 1 ], origin[ 2 ] );
    const TVector along( point.x - origin[ 0 ], point.y - origin[ 1 ], point.z - origin[ 2 ] );
    const Float64 length = sqrt( along.x*along.x + along.y*along.y + along.z*along.z );
    if ( length <= step )
        return true;
    MATH::CTDirectionVector3D< Float64 > direction;
    if ( !MATH::CTDirectionVector3D< Float64 >::TryCreate( along, direction ) )
        return true;
    // stop a step short of the point: a bone point on the surface itself (a joint in a cap) is not hidden by it
    return !m_bvh->RayTest( GEOMETRY::CTRay3D< Float64 >( from, direction ), length - step );
}

/*-------------------------------------------------------------------------*/

bool
CEnvelopeVisibilitySkinWeightMethod::FindNearestBone( UInt32 weldedVertex, Int32& nearestBone )
{GUCEF_TRACE;

    const SSkinWeightProblem& problem = *m_problem;
    const UInt32 count = (UInt32) problem.bones.size();
    const TPoint& vertex = m_mesh->vertices[ weldedVertex ];
    const TVector& normal = (*m_normals)[ weldedVertex ];
    const Float64 p[ 3 ] = { vertex.x, vertex.y, vertex.z };

    // distances to every bone, then the bones in order of distance (insertion sort: stable, few bones)
    for ( UInt32 b=0; b<count; ++b )
    {
        Float64 q[ 3 ];
        ClosestOnSegment( p, problem.bones[ b ].head, problem.bones[ b ].tail, q );
        m_closest[ b ] = TPoint( q[ 0 ], q[ 1 ], q[ 2 ] );
        m_distance[ b ] = sqrt( ( p[ 0 ] - q[ 0 ] )*( p[ 0 ] - q[ 0 ] ) + ( p[ 1 ] - q[ 1 ] )*( p[ 1 ] - q[ 1 ] ) + ( p[ 2 ] - q[ 2 ] )*( p[ 2 ] - q[ 2 ] ) );
        m_visible[ b ] = -1;
        UInt32 k = b;
        while ( k > 0 && m_distance[ m_order[ k - 1 ] ] > m_distance[ b ] )
        {
            m_order[ k ] = m_order[ k - 1 ];
            --k;
        }
        m_order[ k ] = b;
    }

    // the nearest visible bone
    nearestBone = -1;
    for ( UInt32 k=0; k<count && nearestBone < 0; ++k )
    {
        const UInt32 b = m_order[ k ];
        m_visible[ b ] = IsVisible( vertex, normal, m_closest[ b ] ) ? 1 : 0;
        if ( 1 == m_visible[ b ] )
            nearestBone = (Int32) b;
    }
    // a vertex whose near bones are all hidden (a spike, a fold, a turned triangle) can still see a bone far across open
    // space: such a bone is not the one it lies at, the vertex counts as one that saw no bone
    const Float64 nearest = m_distance[ m_order[ 0 ] ] > m_minDistance ? m_distance[ m_order[ 0 ] ] : m_minDistance;
    const bool sawBone = nearestBone >= 0 && m_distance[ nearestBone ] <= nearest * FarthestSeenRatio;
    if ( !sawBone )
        nearestBone = (Int32) m_order[ 0 ];
    return sawBone;
}

/*-------------------------------------------------------------------------*/

bool
CEnvelopeVisibilitySkinWeightMethod::ComputeBone( UInt32 weldedVertex, Int32& nearestBone )
{GUCEF_TRACE;

    return FindNearestBone( weldedVertex, nearestBone );
}

/*-------------------------------------------------------------------------*/

bool
CEnvelopeVisibilitySkinWeightMethod::ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone )
{GUCEF_TRACE;

    const SSkinWeightProblem& problem = *m_problem;
    const UInt32 count = (UInt32) problem.bones.size();
    const TPoint& vertex = m_mesh->vertices[ weldedVertex ];
    const TVector& normal = (*m_normals)[ weldedVertex ];
    for ( UInt32 b=0; b<count; ++b )
        weights[ b ] = 0.0;
    const bool sawBone = FindNearestBone( weldedVertex, nearestBone );

    // envelope weights on the visible target bones near enough
    Int32 nearestTarget = -1;
    for ( UInt32 k=0; k<count; ++k )
    {
        if ( problem.bones[ m_order[ k ] ].target )
        {
            nearestTarget = (Int32) m_order[ k ];
            break;
        }
    }
    if ( nearestTarget < 0 )
        return sawBone;
    const Float64 reach = m_distance[ nearestTarget ] * problem.parameters.candidateRatio;
    bool anyTarget = false;
    for ( UInt32 k=0; k<count; ++k )
    {
        const UInt32 b = m_order[ k ];
        if ( m_distance[ b ] > reach && (Int32) b != nearestTarget )
            break;
        if ( !problem.bones[ b ].target )
            continue;
        if ( m_visible[ b ] < 0 )
            m_visible[ b ] = IsVisible( vertex, normal, m_closest[ b ] ) ? 1 : 0;
        if ( 0 == m_visible[ b ] )
            continue;
        const Float64 d = m_distance[ b ] > m_minDistance ? m_distance[ b ] : m_minDistance;
        weights[ b ] = 1.0 / pow( d, problem.parameters.power );
        anyTarget = true;
    }
    if ( !anyTarget )
        weights[ nearestTarget ] = 1.0;
    return sawBone;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
