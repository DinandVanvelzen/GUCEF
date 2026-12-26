/*
 *  AssetConverterLib: closest-point transfer of skin weights from one surface or point set onto a submesh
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#include "AssetConverterLib_CSkinWeightTransfer.h"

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

const UInt32 PollInterval = 8192;

/** p' = m * p in Float64 (column vectors) */
void
TransformPoint( const MATH::TFloat32Matrix4D& m, const Float32* p, Float64* out )
{
    for ( UInt32 r=0; r<3; ++r )
        out[ r ] = (Float64) m( r, 0 ) * p[ 0 ] + (Float64) m( r, 1 ) * p[ 1 ] + (Float64) m( r, 2 ) * p[ 2 ] + (Float64) m( r, 3 );
}

}

/*-------------------------------------------------------------------------*/

CSkinWeightTransfer::SSettings::SSettings( void )
    : maxDistance( 0.0 )
    , pointRadius( 0.0 )
    , pointRadiusFactor( 0.6 )
    , maxInfluences( 4 )
    , minWeight( 0.01 )
    , capturePositions( true )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSkinWeightTransfer::SStatistics::SStatistics( void )
    : targetVertexCount( 0 )
    , listedCount( 0 )
    , unmatchedCount( 0 )
    , meanDistance( 0.0 )
    , maxDistance( 0.0 )
    , radius( 0.0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSkinWeightTransfer::CSkinWeightTransfer( void )
    : m_cancellationCheck( GUCEF_NULL )
    , m_progressReport( GUCEF_NULL )
    , m_controlContext( GUCEF_NULL )
    , m_mesh()
    , m_bvh()
    , m_kdTree()
    , m_surfaces( false )
    , m_points( false )
    , m_built( false )
    , m_spacing( 0.0 )
    , m_width( 0 )
    , m_bones()
    , m_weights()
    , m_boneTable()
    , m_boneIndex()
    , m_accumulated()
    , m_touched()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSkinWeightTransfer::~CSkinWeightTransfer()
{GUCEF_TRACE;

    m_bvh.Clear();
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightTransfer::Clear( void )
{GUCEF_TRACE;

    m_bvh.Clear();
    m_kdTree = TKdTree();
    m_mesh.vertices.clear();
    m_mesh.indices.clear();
    m_surfaces = false;
    m_points = false;
    m_built = false;
    m_spacing = 0.0;
    m_width = 0;
    m_bones.clear();
    m_weights.clear();
    m_boneTable.clear();
    m_boneIndex.clear();
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightTransfer::SetControl( TCancellationCheck check, TProgressReport progress, void* context )
{GUCEF_TRACE;

    m_cancellationCheck = check;
    m_progressReport = progress;
    m_controlContext = context;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::IsCancelled( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_cancellationCheck && m_cancellationCheck( m_controlContext );
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightTransfer::ReportProgress( Float32 fraction ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_progressReport )
        m_progressReport( m_controlContext, fraction );
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinWeightTransfer::BoneIndex( const CORE::CString& name )
{GUCEF_TRACE;

    TBoneIndexMap::iterator i = m_boneIndex.find( name );
    if ( i != m_boneIndex.end() )
        return (*i).second;
    const UInt32 index = (UInt32) m_boneTable.size();
    m_boneTable.push_back( name );
    m_boneIndex[ name ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightTransfer::Widen( UInt32 width )
{GUCEF_TRACE;

    if ( width <= m_width )
        return;
    const size_t count = m_width > 0 ? m_bones.size() / m_width : 0;
    TUInt32Vector bones( count * width, 0 );
    TFloatVector weights( count * width, 0.0f );
    for ( size_t v=0; v<count; ++v )
    {
        for ( UInt32 k=0; k<m_width; ++k )
        {
            bones[ v * width + k ] = m_bones[ v * m_width + k ];
            weights[ v * width + k ] = m_weights[ v * m_width + k ];
        }
    }
    m_bones.swap( bones );
    m_weights.swap( weights );
    m_width = width;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::AddSourceSubMesh( const CAssetSubMesh& subMesh, const CORE::CString::StringVector& jointNames, const TMatrix& toSource, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_points )
    {
        problem = "the transfer already has source points; surfaces and points do not mix";
        return false;
    }
    const UInt32 count = subMesh.GetVertexCount();
    const UInt32 influences = subMesh.m_influencesPerVertex;
    if ( !subMesh.IsSkinned() || 0 == influences || subMesh.m_joints.size() < (size_t) count * influences || subMesh.m_weights.size() < (size_t) count * influences )
    {
        problem = "the source submesh has no influences";
        return false;
    }
    if ( subMesh.m_indices.size() < 3 )
    {
        problem = "the source submesh has no triangles";
        return false;
    }
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
    {
        if ( subMesh.m_indices[ i ] >= count )
        {
            problem = "the source submesh has a triangle index past its vertices";
            return false;
        }
    }
    for ( size_t i=0; i<(size_t) count * influences; ++i )
    {
        if ( subMesh.m_weights[ i ] > 0.0f && subMesh.m_joints[ i ] >= jointNames.size() )
        {
            problem = "joint " + CORE::ToString( subMesh.m_joints[ i ] ) + " of the source submesh has no name";
            return false;
        }
    }

    m_built = false;
    m_surfaces = true;
    Widen( influences );
    const UInt32 base = (UInt32) m_mesh.vertices.size();
    m_mesh.vertices.reserve( base + count );
    m_bones.resize( (size_t) ( base + count ) * m_width, 0 );
    m_weights.resize( (size_t) ( base + count ) * m_width, 0.0f );
    for ( UInt32 v=0; v<count; ++v )
    {
        Float64 p[ 3 ];
        TransformPoint( toSource, &subMesh.m_positions[ (size_t) v * 3 ], p );
        m_mesh.vertices.push_back( TPoint( p[ 0 ], p[ 1 ], p[ 2 ] ) );
        for ( UInt32 k=0; k<influences; ++k )
        {
            const Float32 weight = subMesh.m_weights[ (size_t) v * influences + k ];
            if ( weight <= 0.0f )
                continue;
            m_bones[ (size_t) ( base + v ) * m_width + k ] = BoneIndex( jointNames[ subMesh.m_joints[ (size_t) v * influences + k ] ] );
            m_weights[ (size_t) ( base + v ) * m_width + k ] = weight;
        }
    }
    for ( size_t t=0; t+2<subMesh.m_indices.size(); t+=3 )
    {
        m_mesh.indices.push_back( base + subMesh.m_indices[ t ] );
        m_mesh.indices.push_back( base + subMesh.m_indices[ t + 1 ] );
        m_mesh.indices.push_back( base + subMesh.m_indices[ t + 2 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::AddSourceWeightSet( const CRigEditWeightSet& set, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_surfaces )
    {
        problem = "the transfer already has source surfaces; surfaces and points do not mix";
        return false;
    }
    if ( !set.IsValid( problem ) )
        return false;
    if ( !set.HasPositions() )
    {
        problem = "the weight set has no positions (positionsOf) to transfer from";
        return false;
    }
    m_built = false;
    m_points = true;
    Widen( set.influences );
    const UInt32 count = set.GetVertexCount();
    const UInt32 base = (UInt32) m_mesh.vertices.size();
    m_bones.resize( (size_t) ( base + count ) * m_width, 0 );
    m_weights.resize( (size_t) ( base + count ) * m_width, 0.0f );
    for ( UInt32 i=0; i<count; ++i )
    {
        m_mesh.vertices.push_back( TPoint( set.positions[ (size_t) i * 3 ], set.positions[ (size_t) i * 3 + 1 ], set.positions[ (size_t) i * 3 + 2 ] ) );
        for ( UInt32 k=0; k<set.influences; ++k )
        {
            const Float32 weight = set.weights[ (size_t) i * set.influences + k ];
            if ( weight <= 0.0f )
                continue;
            m_bones[ (size_t) ( base + i ) * m_width + k ] = BoneIndex( set.boneTable[ set.joints[ (size_t) i * set.influences + k ] ] );
            m_weights[ (size_t) ( base + i ) * m_width + k ] = weight;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::Build( CORE::CString& problem )
{GUCEF_TRACE;

    m_built = false;
    m_bvh.Clear();
    m_kdTree = TKdTree();
    m_spacing = 0.0;
    if ( m_mesh.vertices.empty() )
    {
        problem = "the transfer has no source";
        return false;
    }
    if ( m_surfaces )
    {
        if ( !m_bvh.Build( m_mesh ) )
        {
            problem = "the source surfaces are not a valid triangle mesh";
            return false;
        }
    }
    else
    {
        const UInt32 count = (UInt32) m_mesh.vertices.size();
        m_kdTree.Build( &m_mesh.vertices[ 0 ], count );
        // the mean spacing: the distance of every point to its nearest other point (duplicates do not count)
        Float64 sum = 0.0;
        UInt32 counted = 0;
        UInt32 indices[ 4 ];
        Float64 squared[ 4 ];
        for ( UInt32 i=0; i<count; ++i )
        {
            const UInt32 found = m_kdTree.FindKNearest( m_mesh.vertices[ i ], 4, indices, squared );
            for ( UInt32 k=0; k<found; ++k )
            {
                if ( squared[ k ] > 0.0 )
                {
                    sum += sqrt( squared[ k ] );
                    ++counted;
                    break;
                }
            }
        }
        m_spacing = counted > 0 ? sum / counted : 0.0;
    }
    m_accumulated.assign( m_boneTable.size(), 0.0 );
    m_touched.clear();
    m_touched.reserve( m_boneTable.size() );
    m_built = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::IsBuilt( void ) const
{GUCEF_TRACE;

    return m_built;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::HasSurfaces( void ) const
{GUCEF_TRACE;

    return m_surfaces;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinWeightTransfer::GetSourceVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mesh.vertices.size();
}

/*-------------------------------------------------------------------------*/

Float64
CSkinWeightTransfer::GetMeanPointSpacing( void ) const
{GUCEF_TRACE;

    return m_spacing;
}

/*-------------------------------------------------------------------------*/

void
CSkinWeightTransfer::Accumulate( UInt32 sourceVertex, Float64 share )
{GUCEF_TRACE;

    if ( share <= 0.0 )
        return;
    const size_t first = (size_t) sourceVertex * m_width;
    for ( UInt32 k=0; k<m_width; ++k )
    {
        const Float32 weight = m_weights[ first + k ];
        if ( weight <= 0.0f )
            continue;
        const UInt32 bone = m_bones[ first + k ];
        if ( 0.0 == m_accumulated[ bone ] )
            m_touched.push_back( bone );
        m_accumulated[ bone ] += share * weight;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::Transfer( const CAssetSubMesh& target, UInt32 mesh, UInt32 subMesh, const TMatrix& targetToSource,
                               const SSettings& settings, CRigEditWeightSet& result, SStatistics& statistics, CORE::CString& problem )
{GUCEF_TRACE;

    statistics = SStatistics();
    result = CRigEditWeightSet();
    result.mesh = mesh;
    result.subMesh = subMesh;
    if ( !m_built )
    {
        problem = "the transfer was not built";
        return false;
    }
    if ( 0 == settings.maxInfluences )
    {
        problem = "maxInfluences must be at least 1";
        return false;
    }
    const UInt32 count = target.GetVertexCount();
    if ( 0 == count )
    {
        problem = "the target submesh has no positions";
        return false;
    }
    statistics.targetVertexCount = count;

    const UInt32 maxInfluences = settings.maxInfluences;
    const Float64 limit = settings.maxDistance > 0.0 ? settings.maxDistance : MATH::CTNumericTraits< Float64 >::Max();
    Float64 radius = settings.pointRadius;
    if ( radius <= 0.0 )
        radius = settings.pointRadiusFactor * m_spacing;
    if ( m_points )
        statistics.radius = radius;
    const Float64 radius2 = radius * radius;

    TUInt32Vector picked;                       // per listed vertex x maxInfluences: index in m_boneTable
    TFloatVector pickedWeight;
    GUCEF::vector< UInt8 > used( m_boneTable.size(), 0 );
    picked.reserve( (size_t) count * maxInfluences );
    pickedWeight.reserve( (size_t) count * maxInfluences );
    result.vertices.reserve( count );
    Float64 distanceSum = 0.0;

    ReportProgress( 0.0f );
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( 0 == ( ( v + 1 ) % PollInterval ) )
        {
            if ( IsCancelled() )
            {
                problem = "cancelled";
                result = CRigEditWeightSet();
                return false;
            }
            ReportProgress( (Float32) v / (Float32) count );
        }

        Float64 p[ 3 ];
        TransformPoint( targetToSource, &target.m_positions[ (size_t) v * 3 ], p );
        const TPoint point( p[ 0 ], p[ 1 ], p[ 2 ] );
        Float64 distance = 0.0;
        bool matched = false;
        if ( m_surfaces )
        {
            TBvh::TClosestPoint closest;
            if ( m_bvh.GetClosestPoint( point, limit, closest ) )
            {
                matched = true;
                distance = sqrt( closest.squaredDistance );
                const UInt32* corner = &m_mesh.indices[ (size_t) closest.triangle * 3 ];
                const GEOMETRY::CTTriangle3D< Float64 > triangle = m_mesh.GetTriangle( closest.triangle );
                MATH::CTVector3D< Float64 > bary;
                Float64 share[ 3 ] = { 0.0, 0.0, 0.0 };
                if ( triangle.TryGetBarycentric( closest.point, bary ) )
                {
                    // the closest point lies on the triangle: clamp the rounding outside it
                    share[ 0 ] = bary.x > 0.0 ? bary.x : 0.0;
                    share[ 1 ] = bary.y > 0.0 ? bary.y : 0.0;
                    share[ 2 ] = bary.z > 0.0 ? bary.z : 0.0;
                }
                const Float64 total = share[ 0 ] + share[ 1 ] + share[ 2 ];
                if ( total > 0.0 )
                {
                    for ( UInt32 c=0; c<3; ++c )
                        Accumulate( corner[ c ], share[ c ] / total );
                }
                else
                {
                    // degenerate: the nearest corner
                    UInt32 best = 0;
                    Float64 bestDistance = 0.0;
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const Float64 d = ( m_mesh.vertices[ corner[ c ] ] - point ).GetSquaredLength();
                        if ( 0 == c || d < bestDistance )
                        {
                            best = c;
                            bestDistance = d;
                        }
                    }
                    Accumulate( corner[ best ], 1.0 );
                }
            }
        }
        else
        {
            UInt32 nearest = 0;
            Float64 squared = 0.0;
            if ( m_kdTree.FindNearest( point, nearest, squared ) && squared <= radius2 )
            {
                matched = true;
                distance = sqrt( squared );
                Accumulate( nearest, 1.0 );
            }
        }
        if ( !matched || m_touched.empty() )
        {
            for ( size_t t=0; t<m_touched.size(); ++t )
                m_accumulated[ m_touched[ t ] ] = 0.0;
            m_touched.clear();
            ++statistics.unmatchedCount;
            continue;
        }

        // the strongest maxInfluences (ties: the lower bone index), normalised, small ones dropped, normalised again
        const size_t first = picked.size();
        Float64 sum = 0.0;
        for ( UInt32 k=0; k<maxInfluences; ++k )
        {
            Int32 best = -1;
            for ( size_t t=0; t<m_touched.size(); ++t )
            {
                const UInt32 bone = m_touched[ t ];
                const Float64 w = m_accumulated[ bone ];
                if ( w > 0.0 && ( best < 0 || w > m_accumulated[ best ] || ( w == m_accumulated[ best ] && bone < (UInt32) best ) ) )
                    best = (Int32) bone;
            }
            if ( best < 0 )
                break;
            picked.push_back( (UInt32) best );
            pickedWeight.push_back( (Float32) m_accumulated[ best ] );
            sum += m_accumulated[ best ];
            m_accumulated[ best ] = -1.0;   // taken; reset below
        }
        for ( size_t t=0; t<m_touched.size(); ++t )
            m_accumulated[ m_touched[ t ] ] = 0.0;
        m_touched.clear();

        Float64 kept = 0.0;
        UInt32 strongest = 0;
        for ( size_t k=first; k<picked.size(); ++k )
        {
            Float64 w = sum > 0.0 ? pickedWeight[ k ] / sum : 0.0;
            if ( k == first )
                strongest = picked[ k ];
            if ( w < settings.minWeight )
                w = 0.0;
            pickedWeight[ k ] = (Float32) w;
            kept += w;
        }
        if ( kept <= 0.0 )
        {
            picked.resize( first );
            pickedWeight.resize( first );
            picked.push_back( strongest );
            pickedWeight.push_back( 1.0f );
            kept = 1.0;
        }
        for ( size_t k=first; k<picked.size(); ++k )
        {
            pickedWeight[ k ] = (Float32) ( pickedWeight[ k ] / kept );
            if ( pickedWeight[ k ] > 0.0f )
                used[ picked[ k ] ] = 1;
        }
        while ( picked.size() < first + maxInfluences )
        {
            picked.push_back( 0 );
            pickedWeight.push_back( 0.0f );
        }
        result.vertices.push_back( v );
        ++statistics.listedCount;
        distanceSum += distance;
        if ( distance > statistics.maxDistance )
            statistics.maxDistance = distance;
    }

    // the bone table of the result: the used bones in the order of the sources
    TUInt32Vector tableIndex( m_boneTable.size(), 0 );
    for ( size_t b=0; b<m_boneTable.size(); ++b )
    {
        if ( 0 == used[ b ] )
            continue;
        tableIndex[ b ] = (UInt32) result.boneTable.size();
        result.boneTable.push_back( m_boneTable[ b ] );
    }
    if ( result.boneTable.size() > 0xFFFF )
    {
        problem = "the transfer uses more than 65535 bones";
        result = CRigEditWeightSet();
        return false;
    }
    result.influences = maxInfluences;
    result.joints.resize( picked.size() );
    result.weights.resize( picked.size() );
    for ( size_t i=0; i<picked.size(); ++i )
    {
        const bool present = pickedWeight[ i ] > 0.0f;
        result.joints[ i ] = present ? (UInt16) tableIndex[ picked[ i ] ] : 0;
        result.weights[ i ] = present ? pickedWeight[ i ] : 0.0f;
    }
    if ( settings.capturePositions )
        result.CapturePositions( target );
    statistics.meanDistance = statistics.listedCount > 0 ? distanceSum / statistics.listedCount : 0.0;
    ReportProgress( 1.0f );

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CSkinWeightTransfer: " ) << statistics.listedCount << " of " << count
        << " target vertices took weights by closest " << ( m_surfaces ? "surface point" : "stored point" ) << ", mean distance "
        << statistics.meanDistance << ", largest " << statistics.maxDistance );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinWeightTransfer::GetBounds( const CAssetSubMesh& subMesh, const TMatrix& transform, Float64* lo, Float64* hi )
{GUCEF_TRACE;

    const UInt32 count = subMesh.GetVertexCount();
    if ( 0 == count )
        return false;
    for ( UInt32 v=0; v<count; ++v )
    {
        Float64 p[ 3 ];
        TransformPoint( transform, &subMesh.m_positions[ (size_t) v * 3 ], p );
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( 0 == v || p[ i ] < lo[ i ] ) lo[ i ] = p[ i ];
            if ( 0 == v || p[ i ] > hi[ i ] ) hi[ i ] = p[ i ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSkinWeightTransfer::TMatrix
CSkinWeightTransfer::FitBounds( const Float64* fromLo, const Float64* fromHi, const Float64* toLo, const Float64* toHi )
{GUCEF_TRACE;

    Float64 fromDiagonal = 0.0, toDiagonal = 0.0;
    for ( UInt32 i=0; i<3; ++i )
    {
        fromDiagonal += ( fromHi[ i ] - fromLo[ i ] ) * ( fromHi[ i ] - fromLo[ i ] );
        toDiagonal += ( toHi[ i ] - toLo[ i ] ) * ( toHi[ i ] - toLo[ i ] );
    }
    TMatrix m = TMatrix::Identity();
    if ( fromDiagonal <= 0.0 || toDiagonal <= 0.0 )
        return m;
    const Float64 scale = sqrt( toDiagonal / fromDiagonal );
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float64 fromCentre = 0.5 * ( fromLo[ i ] + fromHi[ i ] );
        const Float64 toCentre = 0.5 * ( toLo[ i ] + toHi[ i ] );
        m( i, i ) = (Float32) scale;
        m( i, 3 ) = (Float32) ( toCentre - scale * fromCentre );
    }
    return m;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
