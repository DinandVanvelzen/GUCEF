/*
 *  AssetConverterLib: automatic skin weights for target bones inside a region of a submesh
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CSkinWeightSolver.h"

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

/** Orders vertex indices by x, then by index (the sweep of the weld) */
struct SVertexByX
{
    const Float32* positions;

    bool operator()( UInt32 a, UInt32 b ) const
    {
        const Float32 xa = positions[ (size_t) a * 3 ], xb = positions[ (size_t) b * 3 ];
        return xa < xb || ( xa == xb && a < b );
    }
};

UInt32
FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 v )
{
    while ( parent[ v ] != v )
    {
        parent[ v ] = parent[ parent[ v ] ];
        v = parent[ v ];
    }
    return v;
}

Float64
Distance( const Float64* a, const Float64* b )
{
    return sqrt( ( a[ 0 ] - b[ 0 ] )*( a[ 0 ] - b[ 0 ] ) + ( a[ 1 ] - b[ 1 ] )*( a[ 1 ] - b[ 1 ] ) + ( a[ 2 ] - b[ 2 ] )*( a[ 2 ] - b[ 2 ] ) );
}

const UInt32 PollInterval = 4096;

}

/*-------------------------------------------------------------------------*/

CSkinWeightSolver::CSkinWeightSolver( void )
    : m_cancellationCheck( GUCEF_NULL )
    , m_progressReport( GUCEF_NULL )
    , m_controlContext( GUCEF_NULL )
    , m_method()
    , m_mesh()
    , m_bvh()
    , m_geodesic()
    , m_normals()
    , m_weldOf()
    , m_order()
    , m_targets()
    , m_raw()
    , m_scratch()
    , m_boneWeights()
    , m_bone()
    , m_blend()
    , m_coreDistance()
    , m_inRegion()
    , m_fixed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkinWeightSolver::~CSkinWeightSolver()
{GUCEF_TRACE;

    m_bvh.Clear();
    m_geodesic.Clear();
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::SetControl( TCancellationCheck check, TProgressReport progress, void* context )
{GUCEF_TRACE;

    m_cancellationCheck = check;
    m_progressReport = progress;
    m_controlContext = context;
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::SetMethod( TSkinWeightMethodPtr method )
{GUCEF_TRACE;

    m_method = method;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightSolver::IsCancelled( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_cancellationCheck && m_cancellationCheck( m_controlContext );
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::ReportProgress( Float32 fraction ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_progressReport )
        m_progressReport( m_controlContext, fraction );
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightSolver::Weld( const SSkinWeightProblem& problem )
{GUCEF_TRACE;

    const CAssetSubMesh& subMesh = *problem.subMesh;
    const UInt32 count = subMesh.GetVertexCount();
    const Float64 tolerance = problem.parameters.weldTolerance > 0.0 ? problem.parameters.weldTolerance : 0.0;
    const Float32* positions = &subMesh.m_positions[ 0 ];

    // sweep along x: every pair within the tolerance is linked; a group welds into its vertex of lowest index
    m_order.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        m_order[ i ] = i;
    m_weldOf.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        m_weldOf[ i ] = i;
    SVertexByX byX;
    byX.positions = positions;
    std::sort( m_order.begin(), m_order.end(), byX );
    const Float64 squaredTolerance = tolerance * tolerance;
    for ( UInt32 k=1; k<count; ++k )
    {
        const UInt32 v = m_order[ k ];
        const Float32* p = positions + (size_t) v * 3;
        for ( UInt32 j=k; j>0; --j )
        {
            const UInt32 u = m_order[ j - 1 ];
            const Float32* q = positions + (size_t) u * 3;
            if ( tolerance < (Float64) p[ 0 ] - (Float64) q[ 0 ] )
                break;
            const Float64 dx = (Float64) p[ 0 ] - q[ 0 ], dy = (Float64) p[ 1 ] - q[ 1 ], dz = (Float64) p[ 2 ] - q[ 2 ];
            if ( squaredTolerance < dx*dx + dy*dy + dz*dz )
                continue;
            const UInt32 ru = FindRoot( m_weldOf, u );
            const UInt32 rv = FindRoot( m_weldOf, v );
            if ( ru < rv )
                m_weldOf[ rv ] = ru;
            else if ( rv < ru )
                m_weldOf[ ru ] = rv;
        }
    }

    // roots in index order become the welded vertices
    m_mesh.vertices.clear();
    m_mesh.indices.clear();
    for ( UInt32 v=0; v<count; ++v )
    {
        const UInt32 root = FindRoot( m_weldOf, v );
        if ( root == v )
        {
            m_order[ v ] = (UInt32) m_mesh.vertices.size();
            m_mesh.vertices.push_back( TPoint( positions[ (size_t) v * 3 ], positions[ (size_t) v * 3 + 1 ], positions[ (size_t) v * 3 + 2 ] ) );
        }
        m_weldOf[ v ] = root;
    }
    for ( UInt32 v=0; v<count; ++v )
        m_weldOf[ v ] = m_order[ m_weldOf[ v ] ];

    const UInt32 indexCount = (UInt32) subMesh.m_indices.size();
    m_mesh.indices.reserve( indexCount );
    for ( UInt32 t=0; t+2<indexCount; t+=3 )
    {
        if ( subMesh.m_indices[ t ] >= count || subMesh.m_indices[ t + 1 ] >= count || subMesh.m_indices[ t + 2 ] >= count )
            return false;
        const UInt32 a = m_weldOf[ subMesh.m_indices[ t ] ];
        const UInt32 b = m_weldOf[ subMesh.m_indices[ t + 1 ] ];
        const UInt32 c = m_weldOf[ subMesh.m_indices[ t + 2 ] ];
        if ( a == b || b == c || c == a )
            continue;
        m_mesh.indices.push_back( a );
        m_mesh.indices.push_back( b );
        m_mesh.indices.push_back( c );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::NormaliseTargets( UInt32 weldedVertex )
{GUCEF_TRACE;

    const size_t targetCount = m_targets.size();
    Float64* w = &m_raw[ (size_t) weldedVertex * targetCount ];
    Float64 sum = 0.0;
    for ( size_t t=0; t<targetCount; ++t )
        sum += w[ t ];
    if ( sum > 0.0 )
    {
        for ( size_t t=0; t<targetCount; ++t )
            w[ t ] /= sum;
    }
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::ComputeBlend( const SSkinWeightProblem& problem, bool skinned )
{GUCEF_TRACE;

    const UInt32 count = m_mesh.GetVertexCount();
    m_blend.assign( count, 0.0 );
    m_inRegion.assign( count, 0 );

    if ( !problem.region.empty() )
    {
        const UInt32 vertexCount = (UInt32) m_weldOf.size();
        for ( size_t i=0; i<problem.region.size(); ++i )
        {
            if ( problem.region[ i ] >= vertexCount )
                continue;
            const UInt32 w = m_weldOf[ problem.region[ i ] ];
            m_inRegion[ w ] = 1;
            m_blend[ w ] = 1.0;
        }
        return;
    }
    if ( !skinned )
    {
        m_inRegion.assign( count, 1 );
        m_blend.assign( count, 1.0 );
        return;
    }

    // the core: vertices whose bone is a target
    UInt32 coreCount = 0;
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( m_bone[ v ] >= 0 && problem.bones[ m_bone[ v ] ].target )
        {
            m_inRegion[ v ] = 1;
            m_blend[ v ] = 1.0;
            ++coreCount;
        }
    }
    if ( 0 == coreCount || !problem.hasAttach || problem.parameters.blendBand <= 0.0 )
        return;

    // the width of the band: blendBand mean target bone lengths
    Float64 length = 0.0;
    UInt32 lengthCount = 0;
    for ( size_t t=0; t<m_targets.size(); ++t )
    {
        const SSkinWeightProblem::SBone& bone = problem.bones[ m_targets[ t ] ];
        const Float64 l = Distance( bone.head, bone.tail );
        if ( l > 0.0 )
        {
            length += l;
            ++lengthCount;
        }
    }
    if ( 0 == lengthCount )
        return;
    const Float64 width = problem.parameters.blendBand * length / lengthCount;

    // g_c: the surface distance to the core
    m_geodesic.BeginQuery();
    for ( UInt32 v=0; v<count; ++v )
        if ( 0 != m_inRegion[ v ] )
            m_geodesic.AddSeed( v, 0.0 );
    m_geodesic.Run( width, 0.0 );
    m_coreDistance.resize( count );
    for ( UInt32 v=0; v<count; ++v )
        m_coreDistance[ v ] = m_geodesic.GetDistance( v );

    // g_a: from the attach joint straight to the surface vertices it sees, then along the surface
    m_geodesic.BeginQuery();
    UInt32 seeds = 0;
    Int32 nearest = -1;
    Float64 nearestDistance = 0.0;
    for ( UInt32 v=0; v<count; ++v )
    {
        const Float64 p[ 3 ] = { m_mesh.vertices[ v ].x, m_mesh.vertices[ v ].y, m_mesh.vertices[ v ].z };
        const Float64 d = Distance( p, problem.attach );
        if ( nearest < 0 || d < nearestDistance )
        {
            nearest = (Int32) v;
            nearestDistance = d;
        }
        if ( d > width )
            continue;
        bool visible = true;
        if ( problem.parameters.visibility && d > 0.0 )
        {
            const TPoint from( problem.attach[ 0 ], problem.attach[ 1 ], problem.attach[ 2 ] );
            MATH::CTDirectionVector3D< Float64 > direction;
            const Float64 shortened = d * ( 1.0 - 1e-3 );
            if ( MATH::CTDirectionVector3D< Float64 >::TryCreate( TVector( p[ 0 ] - from.x, p[ 1 ] - from.y, p[ 2 ] - from.z ), direction ) )
                visible = !m_bvh.RayTest( GEOMETRY::CTRay3D< Float64 >( from, direction ), shortened );
        }
        if ( visible )
        {
            m_geodesic.AddSeed( v, d );
            ++seeds;
        }
    }
    if ( 0 == seeds && nearest >= 0 && nearestDistance < width )
        m_geodesic.AddSeed( (UInt32) nearest, nearestDistance );
    m_geodesic.Run( width, 0.0 );

    for ( UInt32 v=0; v<count; ++v )
    {
        if ( 0 != m_inRegion[ v ] || !m_geodesic.IsReached( v ) || m_coreDistance[ v ] >= TGeodesic::GetUnreachedDistance() )
            continue;
        const Float64 ga = m_geodesic.GetDistance( v );
        if ( ga >= width )
            continue;
        const Float64 gc = m_coreDistance[ v ];
        const Float64 t = gc / ( gc + ( width - ga ) );
        const Float64 s = 1.0 - t * t * ( 3.0 - 2.0 * t );
        if ( s <= 0.0 )
            continue;
        m_inRegion[ v ] = 1;
        m_blend[ v ] = s;
    }
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::Smooth( const SSkinWeightProblem& problem )
{GUCEF_TRACE;

    const UInt32 count = m_mesh.GetVertexCount();
    const size_t targetCount = m_targets.size();
    m_fixed.assign( count, 0 );
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( 0 == m_inRegion[ v ] )
            continue;
        const UInt32* neighbours = m_geodesic.GetNeighbours( v );
        const UInt32 n = m_geodesic.GetNeighbourCount( v );
        for ( UInt32 k=0; k<n; ++k )
        {
            if ( 0 == m_inRegion[ neighbours[ k ] ] )
            {
                m_fixed[ v ] = 1;
                break;
            }
        }
    }

    for ( UInt32 pass=0; pass<problem.parameters.smoothPasses; ++pass )
    {
        m_scratch = m_raw;
        for ( UInt32 v=0; v<count; ++v )
        {
            if ( 0 == m_inRegion[ v ] || 0 != m_fixed[ v ] )
                continue;
            const UInt32* neighbours = m_geodesic.GetNeighbours( v );
            const UInt32 n = m_geodesic.GetNeighbourCount( v );
            if ( 0 == n )
                continue;
            Float64* w = &m_raw[ (size_t) v * targetCount ];
            const Float64* own = &m_scratch[ (size_t) v * targetCount ];
            for ( size_t t=0; t<targetCount; ++t )
            {
                Float64 mean = 0.0;
                for ( UInt32 k=0; k<n; ++k )
                    mean += m_scratch[ (size_t) neighbours[ k ] * targetCount + t ];
                w[ t ] = 0.5 * own[ t ] + 0.5 * ( mean / n );
            }
            NormaliseTargets( v );
        }
        if ( IsCancelled() )
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightSolver::WriteWeights( const SSkinWeightProblem& problem, SSkinWeightResult& result )
{GUCEF_TRACE;

    const CAssetSubMesh& subMesh = *problem.subMesh;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    const UInt32 boneCount = (UInt32) problem.bones.size();
    const size_t targetCount = m_targets.size();
    const UInt32 influences = subMesh.IsSkinned() ? subMesh.m_influencesPerVertex : 0;
    const UInt32 maxInfluences = problem.parameters.maxInfluences;

    // joints of the skin to bones of the problem
    Int32 maxJoint = -1;
    for ( UInt32 b=0; b<boneCount; ++b )
        if ( problem.bones[ b ].joint > maxJoint )
            maxJoint = problem.bones[ b ].joint;
    GUCEF::vector< Int32 > boneOfJoint( (size_t) ( maxJoint + 1 ), -1 );
    for ( UInt32 b=0; b<boneCount; ++b )
        if ( problem.bones[ b ].joint >= 0 && boneOfJoint[ problem.bones[ b ].joint ] < 0 )
            boneOfJoint[ problem.bones[ b ].joint ] = (Int32) b;

    // the picks per listed vertex: bone indices of the problem (-1 for none) and weights
    TUInt32Vector listed;
    GUCEF::vector< Int32 > pickedBone;
    TFloat64Vector pickedWeight;
    GUCEF::vector< UInt8 > used( boneCount, 0 );
    m_boneWeights.resize( boneCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const UInt32 w = m_weldOf[ v ];
        if ( 0 == m_inRegion[ w ] )
            continue;
        const Float64 s = m_blend[ w ];
        for ( UInt32 b=0; b<boneCount; ++b )
            m_boneWeights[ b ] = 0.0;
        if ( s < 1.0 )
        {
            for ( UInt32 k=0; k<influences; ++k )
            {
                const Float32 weight = subMesh.m_weights[ (size_t) v * influences + k ];
                if ( weight <= 0.0f )
                    continue;
                const UInt32 joint = subMesh.m_joints[ (size_t) v * influences + k ];
                const Int32 bone = joint < boneOfJoint.size() ? boneOfJoint[ joint ] : -1;
                if ( bone < 0 )
                {
                    ++result.droppedInfluenceCount;
                    continue;
                }
                if ( problem.bones[ bone ].target )
                    continue;
                m_boneWeights[ bone ] += ( 1.0 - s ) * weight;
            }
        }
        for ( size_t t=0; t<targetCount; ++t )
            m_boneWeights[ m_targets[ t ] ] += s * m_raw[ (size_t) w * targetCount + t ];

        // the strongest maxInfluences (ties: the lower bone index), normalised, small ones dropped, normalised again
        const size_t first = pickedBone.size();
        Float64 sum = 0.0;
        for ( UInt32 k=0; k<maxInfluences; ++k )
        {
            Int32 best = -1;
            for ( UInt32 b=0; b<boneCount; ++b )
                if ( m_boneWeights[ b ] > 0.0 && ( best < 0 || m_boneWeights[ b ] > m_boneWeights[ best ] ) )
                    best = (Int32) b;
            if ( best < 0 )
                break;
            pickedBone.push_back( best );
            pickedWeight.push_back( m_boneWeights[ best ] );
            sum += m_boneWeights[ best ];
            m_boneWeights[ best ] = 0.0;
        }
        Float64 kept = 0.0;
        for ( size_t k=first; k<pickedBone.size(); ++k )
        {
            pickedWeight[ k ] = sum > 0.0 ? pickedWeight[ k ] / sum : 0.0;
            if ( pickedWeight[ k ] < problem.parameters.minWeight )
                pickedWeight[ k ] = 0.0;
            kept += pickedWeight[ k ];
        }
        if ( kept <= 0.0 )
        {
            pickedBone.resize( first );
            pickedWeight.resize( first );
            pickedBone.push_back( m_bone[ w ] >= 0 ? m_bone[ w ] : (Int32) m_targets[ 0 ] );
            pickedWeight.push_back( 1.0 );
            kept = 1.0;
        }
        for ( size_t k=first; k<pickedBone.size(); ++k )
        {
            pickedWeight[ k ] /= kept;
            if ( pickedWeight[ k ] > 0.0 )
                used[ pickedBone[ k ] ] = 1;
        }
        while ( pickedBone.size() < first + maxInfluences )
        {
            pickedBone.push_back( -1 );
            pickedWeight.push_back( 0.0 );
        }
        listed.push_back( v );
        result.blend.push_back( (Float32) s );
        if ( s >= 1.0 )
            ++result.coreVertexCount;
        else
            ++result.bandVertexCount;
    }

    // the bone table: the used bones in the order of the problem
    GUCEF::vector< Int32 > tableIndex( boneCount, -1 );
    CRigEditWeightSet& set = result.weightSet;
    set.mesh = problem.mesh;
    set.subMesh = problem.subMeshIndex;
    set.influences = maxInfluences;
    set.boneTable.clear();
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( 0 != used[ b ] )
        {
            tableIndex[ b ] = (Int32) set.boneTable.size();
            set.boneTable.push_back( problem.bones[ b ].name );
        }
    }
    set.vertices = listed;
    set.joints.resize( pickedBone.size() );
    set.weights.resize( pickedBone.size() );
    for ( size_t i=0; i<pickedBone.size(); ++i )
    {
        const bool present = pickedBone[ i ] >= 0 && pickedWeight[ i ] > 0.0;
        set.joints[ i ] = present ? (UInt16) tableIndex[ pickedBone[ i ] ] : 0;
        set.weights[ i ] = present ? (Float32) pickedWeight[ i ] : 0.0f;
    }
    // the positions let the set survive a changed source (closest-point transfer of the applier)
    set.CapturePositions( subMesh );
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightSolver::Solve( const SSkinWeightProblem& problem, SSkinWeightResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( GUCEF_NULL == problem.subMesh || problem.subMesh->m_positions.empty() || 0 != problem.subMesh->m_positions.size() % 3 )
    {
        result.problem = "the problem has no submesh with positions";
        return false;
    }
    if ( problem.bones.empty() || problem.bones.size() > 0xFFFF )
    {
        result.problem = "the problem needs between 1 and 65535 bones";
        return false;
    }
    if ( 0 == problem.parameters.maxInfluences )
    {
        result.problem = "maxInfluences must be at least 1";
        return false;
    }
    m_targets.clear();
    for ( size_t b=0; b<problem.bones.size(); ++b )
        if ( problem.bones[ b ].target )
            m_targets.push_back( (UInt32) b );
    if ( m_targets.empty() )
    {
        result.problem = "the problem has no target bones";
        return false;
    }

    TSkinWeightMethodPtr method = m_method;
    if ( method.IsNULL() )
    {
        CAssetConverterGlobal* global = CAssetConverterGlobal::Instance();
        if ( GUCEF_NULL != global )
            method = global->GetSkinWeightMethodFactory().Create( problem.parameters.method );
        if ( method.IsNULL() )
        {
            result.problem = "no skin weight method of type \"" + problem.parameters.method + "\" is registered";
            return false;
        }
    }

    // 1. the welded mesh, its normals, the hierarchy and the edge graph
    ReportProgress( 0.0f );
    if ( !Weld( problem ) || 0 == m_mesh.GetTriangleCount() )
    {
        result.problem = "the submesh has no usable triangles";
        return false;
    }
    m_mesh.ComputeVertexNormals( m_normals );
    if ( m_mesh.GetVolume() < 0.0 )
    {
        // inward triangles: the methods step inside the surface against the normals, so turn them outward
        for ( size_t v=0; v<m_normals.size(); ++v )
            m_normals[ v ] = -m_normals[ v ];
    }
    m_bvh.Clear();
    m_geodesic.Clear();
    if ( !m_bvh.Build( m_mesh ) || !m_geodesic.Build( m_mesh ) )
    {
        result.problem = "the welded submesh is not a valid triangle mesh";
        return false;
    }
    const UInt32 count = m_mesh.GetVertexCount();
    result.weldedVertexCount = count;
    if ( IsCancelled() )
    {
        result.problem = "cancelled";
        return false;
    }
    ReportProgress( 0.1f );

    // 2. the bone of every welded vertex, when the default region is decided by it
    if ( !method->Prepare( problem, m_mesh, m_normals, m_bvh, result.problem ) )
        return false;
    const bool skinned = problem.subMesh->IsSkinned();
    const bool everyBone = problem.region.empty() && skinned;
    m_bone.assign( count, -1 );
    if ( everyBone )
    {
        for ( UInt32 v=0; v<count; ++v )
        {
            Int32 bone = -1;
            method->ComputeBone( v, bone );
            m_bone[ v ] = bone;
            if ( 0 == ( ( v + 1 ) % PollInterval ) )
            {
                if ( IsCancelled() )
                {
                    result.problem = "cancelled";
                    return false;
                }
                ReportProgress( 0.1f + 0.3f * (Float32) ( v + 1 ) / (Float32) count );
            }
        }
    }
    ReportProgress( 0.4f );

    // 3. region and blend
    ComputeBlend( problem, skinned );
    if ( IsCancelled() )
    {
        result.problem = "cancelled";
        return false;
    }

    // raw target weights of the region only: nothing outside it reads them
    if ( !method->PrepareRegion( m_inRegion, result.problem ) )
        return false;
    const size_t targetCount = m_targets.size();
    m_raw.assign( (size_t) count * targetCount, 0.0 );
    m_boneWeights.resize( problem.bones.size() );
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( 0 != m_inRegion[ v ] )
        {
            Int32 bone = -1;
            if ( !method->ComputeVertex( v, &m_boneWeights[ 0 ], bone ) )
                ++result.hiddenVertexCount;
            m_bone[ v ] = bone;
            for ( size_t t=0; t<targetCount; ++t )
                m_raw[ (size_t) v * targetCount + t ] = m_boneWeights[ m_targets[ t ] ];
            NormaliseTargets( v );
        }
        if ( 0 == ( ( v + 1 ) % PollInterval ) )
        {
            if ( IsCancelled() )
            {
                result.problem = "cancelled";
                return false;
            }
            ReportProgress( 0.4f + 0.4f * (Float32) ( v + 1 ) / (Float32) count );
        }
    }
    ReportProgress( 0.8f );

    // 4. smoothing, 5. combine, cap and write
    Smooth( problem );
    if ( IsCancelled() )
    {
        result.problem = "cancelled";
        return false;
    }
    ReportProgress( 0.9f );
    WriteWeights( problem, result );
    ReportProgress( 1.0f );

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CSkinWeightSolver: " ) << result.weightSet.GetVertexCount() << " vertices weighted ("
        << result.coreVertexCount << " core, " << result.bandVertexCount << " band, " << result.hiddenVertexCount
        << " welded vertices of the region saw no bone, " << count << " welded vertices in all)" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightSolver::BuildProblem( const CAssetScene& scene, Int32 skinIndex, UInt32 mesh, UInt32 subMesh,
                                 const CORE::CString::StringVector& targetBones, const CORE::CString& attachBone,
                                 SSkinWeightProblem& problem, CORE::CString& problemText )
{GUCEF_TRACE;

    if ( skinIndex < 0 || (size_t) skinIndex >= scene.m_skins.size() )
    {
        problemText = "the scene has no skin " + CORE::Int32ToString( skinIndex );
        return false;
    }
    if ( mesh >= scene.m_meshes.size() || subMesh >= scene.m_meshes[ mesh ].subMeshes.size() )
    {
        problemText = "the scene has no submesh " + CORE::UInt32ToString( mesh ) + "/" + CORE::UInt32ToString( subMesh );
        return false;
    }
    const CAssetSkin& skin = scene.m_skins[ skinIndex ];
    const size_t jointCount = skin.joints.size();
    problem.subMesh = &scene.m_meshes[ mesh ].subMeshes[ subMesh ];
    problem.mesh = mesh;
    problem.subMeshIndex = subMesh;
    problem.bones.clear();
    problem.region.clear();
    problem.hasAttach = false;

    // joint of every node, bind position of every joint
    GUCEF::vector< Int32 > jointOfNode( scene.m_nodes.size(), -1 );
    for ( size_t j=0; j<jointCount; ++j )
        if ( skin.joints[ j ] < scene.m_nodes.size() && jointOfNode[ skin.joints[ j ] ] < 0 )
            jointOfNode[ skin.joints[ j ] ] = (Int32) j;
    TFloat64Vector bind( jointCount * 3 );
    for ( size_t j=0; j<jointCount; ++j )
    {
        const MATH::TFloat32Matrix4D m = j < skin.inverseBindMatrices.size() ? skin.inverseBindMatrices[ j ].Inverse() : scene.GetWorldMatrix( skin.joints[ j ] );
        const MATH::TFloat32Vector3D t = m.GetTranslation();
        bind[ j * 3 ] = t.x;
        bind[ j * 3 + 1 ] = t.y;
        bind[ j * 3 + 2 ] = t.z;
    }

    CORE::CString::StringSet targets;
    for ( size_t t=0; t<targetBones.size(); ++t )
        targets.insert( targetBones[ t ] );

    for ( size_t j=0; j<jointCount; ++j )
    {
        SSkinWeightProblem::SBone bone;
        const UInt32 node = skin.joints[ j ];
        bone.name = node < scene.m_nodes.size() ? scene.m_nodes[ node ].name : CORE::CString::Empty;
        bone.joint = (Int32) j;
        bone.target = targets.find( bone.name ) != targets.end();
        for ( UInt32 i=0; i<3; ++i )
            bone.head[ i ] = bind[ j * 3 + i ];

        // the tail: the child joint that is a target, else the only child joint, else the mean of the child joints
        Int32 targetChild = -1;
        UInt32 childCount = 0;
        Float64 mean[ 3 ] = { 0.0, 0.0, 0.0 };
        if ( node < scene.m_nodes.size() )
        {
            const CAssetNode::TUInt32Vector& children = scene.m_nodes[ node ].children;
            for ( size_t c=0; c<children.size(); ++c )
            {
                const Int32 child = children[ c ] < jointOfNode.size() ? jointOfNode[ children[ c ] ] : -1;
                if ( child < 0 )
                    continue;
                ++childCount;
                for ( UInt32 i=0; i<3; ++i )
                    mean[ i ] += bind[ (size_t) child * 3 + i ];
                if ( targetChild < 0 && targets.find( scene.m_nodes[ children[ c ] ].name ) != targets.end() )
                    targetChild = child;
            }
        }
        if ( targetChild >= 0 )
        {
            for ( UInt32 i=0; i<3; ++i )
                bone.tail[ i ] = bind[ (size_t) targetChild * 3 + i ];
        }
        else if ( childCount > 0 )
        {
            for ( UInt32 i=0; i<3; ++i )
                bone.tail[ i ] = mean[ i ] / childCount;
        }
        else
        {
            // a leaf: extended along its parent bone by the length of that bone
            const Int32 parentNode = node < scene.m_nodes.size() ? scene.m_nodes[ node ].parent : -1;
            const Int32 parent = parentNode >= 0 && (size_t) parentNode < jointOfNode.size() ? jointOfNode[ parentNode ] : -1;
            for ( UInt32 i=0; i<3; ++i )
                bone.tail[ i ] = parent >= 0 ? 2.0 * bone.head[ i ] - bind[ (size_t) parent * 3 + i ] : bone.head[ i ];
        }
        problem.bones.push_back( bone );
    }

    for ( size_t t=0; t<targetBones.size(); ++t )
    {
        if ( problem.FindBone( targetBones[ t ] ) < 0 )
        {
            problemText = "the skin has no joint \"" + targetBones[ t ] + "\"";
            return false;
        }
    }
    if ( !attachBone.IsNULLOrEmpty() )
    {
        const Int32 attach = problem.FindBone( attachBone );
        if ( attach < 0 )
        {
            problemText = "the skin has no joint \"" + attachBone + "\" to attach to";
            return false;
        }
        problem.hasAttach = true;
        for ( UInt32 i=0; i<3; ++i )
            problem.attach[ i ] = problem.bones[ attach ].head[ i ];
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
