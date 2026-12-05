/*
 *  AssetConverterLib: surface geodesic skin weights, a method of the skin weight solver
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

#include "AssetConverterLib_CGeodesicSkinWeightMethod.h"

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

const CORE::CString CGeodesicSkinWeightMethod::TypeName = "geodesic";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The distance of p to the segment a-b */
Float64
SegmentDistance( const Float64* p, const Float64* a, const Float64* b )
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
    Float64 d2 = 0.0;
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float64 d = p[ i ] - ( a[ i ] + t * ab[ i ] );
        d2 += d * d;
    }
    return sqrt( d2 );
}

}

/*-------------------------------------------------------------------------*/

CGeodesicSkinWeightMethod::CGeodesicSkinWeightMethod( void )
    : CISkinWeightMethod()
    , m_problem( GUCEF_NULL )
    , m_envelope()
    , m_geodesic()
    , m_minDistance( 0.0 )
    , m_targets()
    , m_bone()
    , m_sawBone()
    , m_distance()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CGeodesicSkinWeightMethod::~CGeodesicSkinWeightMethod()
{GUCEF_TRACE;

    m_geodesic.Clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGeodesicSkinWeightMethod::GetType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

bool
CGeodesicSkinWeightMethod::Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText )
{GUCEF_TRACE;

    if ( !m_envelope.Prepare( problem, weldedMesh, normals, bvh, problemText ) )
        return false;
    m_problem = &problem;
    m_geodesic.Clear();
    if ( !m_geodesic.Build( weldedMesh ) )
    {
        problemText = "the welded mesh is not a valid triangle mesh for surface distances";
        return false;
    }

    const UInt32 count = weldedMesh.GetVertexCount();
    const UInt32 boneCount = (UInt32) problem.bones.size();
    m_targets.clear();
    for ( UInt32 b=0; b<boneCount; ++b )
        if ( problem.bones[ b ].target )
            m_targets.push_back( b );

    // the size of the mesh sets the smallest distance, as in the envelope method
    Float64 lo[ 3 ] = { 0.0, 0.0, 0.0 }, hi[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 v=0; v<count; ++v )
    {
        const Float64 p[ 3 ] = { weldedMesh.vertices[ v ].x, weldedMesh.vertices[ v ].y, weldedMesh.vertices[ v ].z };
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( 0 == v || p[ i ] < lo[ i ] ) lo[ i ] = p[ i ];
            if ( 0 == v || p[ i ] > hi[ i ] ) hi[ i ] = p[ i ];
        }
    }
    const Float64 size = sqrt( ( hi[ 0 ] - lo[ 0 ] )*( hi[ 0 ] - lo[ 0 ] ) + ( hi[ 1 ] - lo[ 1 ] )*( hi[ 1 ] - lo[ 1 ] ) + ( hi[ 2 ] - lo[ 2 ] )*( hi[ 2 ] - lo[ 2 ] ) );
    m_minDistance = size > 0.0 ? size * 1e-6 : 1e-9;

    // the bone of every vertex: the nearest bone it sees
    m_bone.resize( count );
    m_sawBone.resize( count );
    for ( UInt32 v=0; v<count; ++v )
    {
        Int32 bone = -1;
        m_sawBone[ v ] = m_envelope.ComputeBone( v, bone ) ? 1 : 0;
        m_bone[ v ] = bone;
    }
    m_distance.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGeodesicSkinWeightMethod::ComputeBone( UInt32 weldedVertex, Int32& nearestBone )
{GUCEF_TRACE;

    nearestBone = m_bone[ weldedVertex ];
    return 0 != m_sawBone[ weldedVertex ];
}

/*-------------------------------------------------------------------------*/

bool
CGeodesicSkinWeightMethod::PrepareRegion( const GUCEF::vector< UInt8 >& inRegion, CORE::CString& problemText )
{GUCEF_TRACE;

    const SSkinWeightProblem& problem = *m_problem;
    const TMesh& weldedMesh = *m_geodesic.GetMesh();
    const UInt32 count = weldedMesh.GetVertexCount();
    if ( inRegion.size() != count )
    {
        problemText = "the region does not match the welded mesh";
        return false;
    }
    const size_t targetCount = m_targets.size();

    // per target: seeds on its own vertices at their straight distance, then along the surface until the region is final
    m_distance.assign( (size_t) count * targetCount, TGeodesic::GetUnreachedDistance() );
    for ( size_t t=0; t<targetCount; ++t )
    {
        const UInt32 b = m_targets[ t ];
        const SSkinWeightProblem::SBone& bone = problem.bones[ b ];
        m_geodesic.BeginQuery();
        UInt32 seeds = 0;
        Int32 nearest = -1;
        Float64 nearestDistance = 0.0;
        for ( UInt32 v=0; v<count; ++v )
        {
            const Float64 p[ 3 ] = { weldedMesh.vertices[ v ].x, weldedMesh.vertices[ v ].y, weldedMesh.vertices[ v ].z };
            if ( m_bone[ v ] == (Int32) b )
            {
                m_geodesic.AddSeed( v, SegmentDistance( p, bone.head, bone.tail ) );
                ++seeds;
            }
            else if ( 0 == seeds )
            {
                const Float64 d = SegmentDistance( p, bone.head, bone.tail );
                if ( nearest < 0 || d < nearestDistance )
                {
                    nearest = (Int32) v;
                    nearestDistance = d;
                }
            }
            if ( 0 != inRegion[ v ] )
                m_geodesic.AddTarget( v );
        }
        if ( 0 == seeds && nearest >= 0 )
            m_geodesic.AddSeed( (UInt32) nearest, nearestDistance );
        // distances are final in Dijkstra order: stopping once the region is final leaves its distances as they are
        m_geodesic.Run( TGeodesic::GetUnreachedDistance(), 0.0 );
        for ( UInt32 v=0; v<count; ++v )
            if ( 0 != inRegion[ v ] )
                m_distance[ (size_t) v * targetCount + t ] = m_geodesic.GetDistance( v );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGeodesicSkinWeightMethod::ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone )
{GUCEF_TRACE;

    const SSkinWeightProblem& problem = *m_problem;
    const UInt32 boneCount = (UInt32) problem.bones.size();
    const size_t targetCount = m_targets.size();
    for ( UInt32 b=0; b<boneCount; ++b )
        weights[ b ] = 0.0;
    nearestBone = m_bone[ weldedVertex ];
    const bool sawBone = 0 != m_sawBone[ weldedVertex ];
    if ( 0 == targetCount )
        return sawBone;

    if ( m_distance.size() <= (size_t) weldedVertex * targetCount )
    {
        // PrepareRegion has not run: no surface distances, the envelope weights
        Int32 ignored = -1;
        m_envelope.ComputeVertex( weldedVertex, weights, ignored );
        return sawBone;
    }
    const Float64* distance = &m_distance[ (size_t) weldedVertex * targetCount ];
    Int32 nearestTarget = -1;
    for ( size_t t=0; t<targetCount; ++t )
        if ( distance[ t ] < TGeodesic::GetUnreachedDistance() && ( nearestTarget < 0 || distance[ t ] < distance[ nearestTarget ] ) )
            nearestTarget = (Int32) t;
    if ( nearestTarget < 0 )
    {
        // no target reaches this part of the surface: the envelope weights
        Int32 ignored = -1;
        m_envelope.ComputeVertex( weldedVertex, weights, ignored );
        return sawBone;
    }
    const Float64 reach = distance[ nearestTarget ] * problem.parameters.candidateRatio;
    for ( size_t t=0; t<targetCount; ++t )
    {
        if ( distance[ t ] >= TGeodesic::GetUnreachedDistance() || ( distance[ t ] > reach && (Int32) t != nearestTarget ) )
            continue;
        const Float64 d = distance[ t ] > m_minDistance ? distance[ t ] : m_minDistance;
        weights[ m_targets[ t ] ] = 1.0 / pow( d, problem.parameters.power );
    }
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
