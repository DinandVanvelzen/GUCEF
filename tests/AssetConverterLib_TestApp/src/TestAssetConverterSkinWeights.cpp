/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#include <string.h>
#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterSkinWeights.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const Float64 Pi = 3.14159265358979323846;

/**
 *  Appends a closed tube around the axis x = cx, y = cy from z = zTop down to z = zBottom: 'rings' rings of 'segments'
 *  vertices, radius 'radius', and a cap centre at each end. Triangles face outward. With 'splitSeam' the first column
 *  is duplicated as an extra column (a UV seam, as exporters write it). Every vertex gets weight 1 on 'joint' when
 *  the submesh has influences.
 */
void
AddTube( CAssetSubMesh& subMesh, Float32 cx, Float32 cy, Float32 zTop, Float32 zBottom, Float32 radius, UInt32 rings, UInt32 segments, bool splitSeam, UInt32 joint )
{
    const UInt32 base = subMesh.GetVertexCount();
    const UInt32 columns = splitSeam ? segments + 1 : segments;
    for ( UInt32 k=0; k<rings; ++k )
    {
        const Float32 z = zTop + ( zBottom - zTop ) * (Float32) k / (Float32) ( rings - 1 );
        for ( UInt32 j=0; j<columns; ++j )
        {
            const Float64 a = 2.0 * Pi * (Float64) ( j % segments ) / (Float64) segments;
            subMesh.m_positions.push_back( cx + radius * (Float32) cos( a ) );
            subMesh.m_positions.push_back( cy + radius * (Float32) sin( a ) );
            subMesh.m_positions.push_back( z );
        }
    }
    const UInt32 top = base + rings * columns;
    subMesh.m_positions.push_back( cx ); subMesh.m_positions.push_back( cy ); subMesh.m_positions.push_back( zTop );
    const UInt32 bottom = top + 1;
    subMesh.m_positions.push_back( cx ); subMesh.m_positions.push_back( cy ); subMesh.m_positions.push_back( zBottom );

    for ( UInt32 k=0; k+1<rings; ++k )
    {
        for ( UInt32 j=0; j<segments; ++j )
        {
            const UInt32 jn = splitSeam ? j + 1 : ( j + 1 ) % segments;
            const UInt32 a = base + k * columns + j, b = base + ( k + 1 ) * columns + j;
            const UInt32 c = base + k * columns + jn, d = base + ( k + 1 ) * columns + jn;
            subMesh.m_indices.push_back( a ); subMesh.m_indices.push_back( b ); subMesh.m_indices.push_back( c );
            subMesh.m_indices.push_back( c ); subMesh.m_indices.push_back( b ); subMesh.m_indices.push_back( d );
        }
    }
    for ( UInt32 j=0; j<segments; ++j )
    {
        const UInt32 jn = splitSeam ? j + 1 : ( j + 1 ) % segments;
        subMesh.m_indices.push_back( top ); subMesh.m_indices.push_back( base + j ); subMesh.m_indices.push_back( base + jn );
        const UInt32 last = base + ( rings - 1 ) * columns;
        subMesh.m_indices.push_back( bottom ); subMesh.m_indices.push_back( last + jn ); subMesh.m_indices.push_back( last + j );
    }

    if ( subMesh.m_influencesPerVertex > 0 )
    {
        const UInt32 added = subMesh.GetVertexCount() - base;
        for ( UInt32 v=0; v<added; ++v )
        {
            for ( UInt32 k=0; k<subMesh.m_influencesPerVertex; ++k )
            {
                subMesh.m_joints.push_back( 0 == k ? joint : 0 );
                subMesh.m_weights.push_back( 0 == k ? 1.0f : 0.0f );
            }
        }
    }
}

SSkinWeightProblem::SBone
Bone( const char* name, Int32 joint, Float64 z0, Float64 z1, bool target, Float64 x = 0.0 )
{
    SSkinWeightProblem::SBone bone;
    bone.name = name;
    bone.joint = joint;
    bone.head[ 0 ] = x; bone.head[ 1 ] = 0.0; bone.head[ 2 ] = z0;
    bone.tail[ 0 ] = x; bone.tail[ 1 ] = 0.0; bone.tail[ 2 ] = z1;
    bone.target = target;
    return bone;
}

/**
 *  A body and tail tube from z 1 down to z -2 (radius 0.1), every vertex on joint 0 "Body"; bones Body (1 to 0),
 *  T1 (0 to -1) and T2 (-1 to -2), T1 and T2 the targets, attached at the origin
 */
void
BuildTailProblem( CAssetSubMesh& subMesh, SSkinWeightProblem& problem, Float64 blendBand )
{
    subMesh = CAssetSubMesh();
    subMesh.m_influencesPerVertex = 2;
    AddTube( subMesh, 0.0f, 0.0f, 1.0f, -2.0f, 0.1f, 31, 12, true, 0 );
    problem = SSkinWeightProblem();
    problem.subMesh = &subMesh;
    problem.bones.push_back( Bone( "Body", 0, 1.0, 0.0, false ) );
    problem.bones.push_back( Bone( "T1", -1, 0.0, -1.0, true ) );
    problem.bones.push_back( Bone( "T2", -1, -1.0, -2.0, true ) );
    problem.hasAttach = true;
    problem.parameters.blendBand = blendBand;
}

/** The weight of listed vertex i on the bone of the table with the name (0 when it has none) */
Float32
WeightOf( const CRigEditWeightSet& set, UInt32 i, const char* name )
{
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<set.influences; ++k )
    {
        const Float32 w = set.weights[ i * set.influences + k ];
        if ( w > 0.0f && set.boneTable[ set.joints[ i * set.influences + k ] ] == name )
            sum += w;
    }
    return sum;
}

/** The index of the vertex in the set, -1 when it is not listed */
Int32
ListedIndex( const CRigEditWeightSet& set, UInt32 vertex )
{
    for ( UInt32 i=0; i<set.GetVertexCount(); ++i )
        if ( set.vertices[ i ] == vertex )
            return (Int32) i;
    return -1;
}

bool
WeightsAreSound( const CRigEditWeightSet& set, UInt32 maxInfluences )
{
    CORE::CString problem;
    if ( !set.IsValid( problem ) || set.influences != maxInfluences )
        return false;
    for ( UInt32 i=0; i<set.GetVertexCount(); ++i )
    {
        Float32 sum = 0.0f;
        UInt32 used = 0;
        for ( UInt32 k=0; k<set.influences; ++k )
        {
            const Float32 w = set.weights[ i * set.influences + k ];
            if ( w < 0.0f || ( w > 0.0f && w < 0.0099f ) )
                return false;
            if ( w > 0.0f )
                ++used;
            sum += w;
        }
        if ( used > maxInfluences || !Near( 1.0f, sum, 1e-5f ) )
            return false;
    }
    return true;
}

bool
SameSets( const SSkinWeightResult& a, const SSkinWeightResult& b )
{
    const CRigEditWeightSet& x = a.weightSet;
    const CRigEditWeightSet& y = b.weightSet;
    if ( x.vertices != y.vertices || x.joints != y.joints || x.boneTable != y.boneTable || x.weights.size() != y.weights.size() || a.blend.size() != b.blend.size() )
        return false;
    if ( !x.weights.empty() && 0 != memcmp( &x.weights[ 0 ], &y.weights[ 0 ], x.weights.size() * sizeof( Float32 ) ) )
        return false;
    return a.blend.empty() || 0 == memcmp( &a.blend[ 0 ], &b.blend[ 0 ], a.blend.size() * sizeof( Float32 ) );
}

Float32
ZOf( const CAssetSubMesh& subMesh, UInt32 v )
{
    return subMesh.m_positions[ (size_t) v * 3 + 2 ];
}

/**
 *  A tube from z 0 down to z -2 (radius 0.1) with two influences per vertex: joint 0 "A" with weight 1 + z / 2 and
 *  joint 1 "B" with weight -z / 2, so the weight on B rises linearly from 0 at the top to 1 at the bottom
 */
void
BuildGradientTube( CAssetSubMesh& subMesh, UInt32 rings, UInt32 segments )
{
    subMesh = CAssetSubMesh();
    AddTube( subMesh, 0.0f, 0.0f, 0.0f, -2.0f, 0.1f, rings, segments, false, 0 );
    subMesh.m_influencesPerVertex = 2;
    subMesh.m_joints.clear();
    subMesh.m_weights.clear();
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        const Float32 b = -ZOf( subMesh, v ) / 2.0f;
        subMesh.m_joints.push_back( 0 );
        subMesh.m_weights.push_back( 1.0f - b );
        subMesh.m_joints.push_back( 1 );
        subMesh.m_weights.push_back( b );
    }
}

/** Scales the positions of a submesh by 's' and moves them by ( dx, dy, dz ) */
void
MoveSubMesh( CAssetSubMesh& subMesh, Float32 s, Float32 dx, Float32 dy, Float32 dz )
{
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        subMesh.m_positions[ v * 3 ] = subMesh.m_positions[ v * 3 ] * s + dx;
        subMesh.m_positions[ v * 3 + 1 ] = subMesh.m_positions[ v * 3 + 1 ] * s + dy;
        subMesh.m_positions[ v * 3 + 2 ] = subMesh.m_positions[ v * 3 + 2 ] * s + dz;
    }
}

CORE::CString::StringVector
AbNames( void )
{
    CORE::CString::StringVector names;
    names.push_back( "A" );
    names.push_back( "B" );
    return names;
}

bool
CancelAlways( void* /* context */ )
{
    return true;
}

void
CountProgress( void* context, Float32 fraction )
{
    Float32* last = static_cast< Float32* >( context );
    if ( fraction >= *last )
        *last = fraction;
    else
        *last = -1.0f;
}

/**
 *  The reference for a solve limited to the region: the inner method readied for the whole mesh and asked for every
 *  welded vertex in index order, as the solver did before it weighed the region only. The solver is served from those
 *  answers.
 */
template < class TMethod >
class CTWholeMeshMethod : public CISkinWeightMethod
{
    public:

    CTWholeMeshMethod( void ) : CISkinWeightMethod(), m_inner(), m_boneCount( 0 ), m_weights(), m_bone(), m_sawBone() {}

    virtual ~CTWholeMeshMethod() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner.GetType(); }

    virtual bool Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_inner.Prepare( problem, weldedMesh, normals, bvh, problemText ) )
            return false;
        const UInt32 count = weldedMesh.GetVertexCount();
        const GUCEF::vector< UInt8 > everything( count, 1 );
        if ( !m_inner.PrepareRegion( everything, problemText ) )
            return false;
        m_boneCount = (UInt32) problem.bones.size();
        m_weights.assign( (size_t) count * m_boneCount, 0.0 );
        m_bone.assign( count, -1 );
        m_sawBone.assign( count, 0 );
        for ( UInt32 v=0; v<count; ++v )
            m_sawBone[ v ] = m_inner.ComputeVertex( v, &m_weights[ (size_t) v * m_boneCount ], m_bone[ v ] ) ? 1 : 0;
        return true;
    }

    virtual bool ComputeBone( UInt32 weldedVertex, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE
    {
        nearestBone = m_bone[ weldedVertex ];
        return 0 != m_sawBone[ weldedVertex ];
    }

    virtual bool PrepareRegion( const GUCEF::vector< UInt8 >& /* inRegion */, CORE::CString& /* problemText */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }

    virtual bool ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( UInt32 b=0; b<m_boneCount; ++b )
            weights[ b ] = m_weights[ (size_t) weldedVertex * m_boneCount + b ];
        return ComputeBone( weldedVertex, nearestBone );
    }

    private:

    TMethod m_inner;
    UInt32 m_boneCount;
    GUCEF::vector< Float64 > m_weights;
    GUCEF::vector< Int32 > m_bone;
    GUCEF::vector< UInt8 > m_sawBone;
};

/** The inner method as it is, with a count of the calls the solver makes */
template < class TMethod >
class CTCountingMethod : public CISkinWeightMethod
{
    public:

    static UInt32 boneCalls;
    static UInt32 vertexCalls;

    CTCountingMethod( void ) : CISkinWeightMethod(), m_inner() {}

    virtual ~CTCountingMethod() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner.GetType(); }

    virtual bool Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE
    {
        boneCalls = vertexCalls = 0;
        return m_inner.Prepare( problem, weldedMesh, normals, bvh, problemText );
    }

    virtual bool ComputeBone( UInt32 weldedVertex, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++boneCalls;
        return m_inner.ComputeBone( weldedVertex, nearestBone );
    }

    virtual bool PrepareRegion( const GUCEF::vector< UInt8 >& inRegion, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE
    {
        return m_inner.PrepareRegion( inRegion, problemText );
    }

    virtual bool ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++vertexCalls;
        return m_inner.ComputeVertex( weldedVertex, weights, nearestBone );
    }

    private:

    TMethod m_inner;
};

template < class TMethod > UInt32 CTCountingMethod< TMethod >::boneCalls = 0;
template < class TMethod > UInt32 CTCountingMethod< TMethod >::vertexCalls = 0;

/**
 *  Solves 'problem' limited to the region and as the whole-mesh reference; true when both give the same weight set,
 *  blend and counts, and the limited solve weighed only the vertices of the region ('expectEveryBone': the bone of
 *  every vertex was asked for, as the default region needs)
 */
template < class TMethod >
bool
SameAsWholeMesh( const SSkinWeightProblem& problem, bool expectEveryBone )
{
    CORE::CTFactory< CISkinWeightMethod, CTWholeMeshMethod< TMethod >, MT::CMutex > wholeFactory;
    CORE::CTFactory< CISkinWeightMethod, CTCountingMethod< TMethod >, MT::CMutex > countingFactory;
    CSkinWeightSolver whole, limited;
    whole.SetMethod( wholeFactory.Create() );
    limited.SetMethod( countingFactory.Create() );
    SSkinWeightResult expected, result;
    const bool solved = whole.Solve( problem, expected ) && limited.Solve( problem, result );
    whole.SetMethod( TSkinWeightMethodPtr() );
    limited.SetMethod( TSkinWeightMethodPtr() );
    if ( !solved || !SameSets( expected, result ) || 0 == result.weightSet.GetVertexCount() )
        return false;
    if ( expected.coreVertexCount != result.coreVertexCount || expected.bandVertexCount != result.bandVertexCount
         || expected.hiddenVertexCount != result.hiddenVertexCount || expected.weldedVertexCount != result.weldedVertexCount )
        return false;
    const UInt32 boneCalls = CTCountingMethod< TMethod >::boneCalls;
    const UInt32 vertexCalls = CTCountingMethod< TMethod >::vertexCalls;
    if ( boneCalls != ( expectEveryBone ? result.weldedVertexCount : 0 ) )
        return false;
    // every listed vertex is in the region; the welded region is smaller than the listed one only by the welded seam
    return vertexCalls > 0 && vertexCalls < result.weldedVertexCount && vertexCalls <= result.weightSet.GetVertexCount();
}

}

/*-------------------------------------------------------------------------*/

void
PerformAssetConverterSkinWeightTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SkinWeights" );

    GUCEF_TESTFW_TESTCASE( "Solver: the weights of every listed vertex sum to 1, hold at most maxInfluences and none below minWeight" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.3 );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        ASSERT_TRUE( result.weightSet.GetVertexCount() > 0 && WeightsAreSound( result.weightSet, 4 ) );
        // 12 x 31 ring vertices plus 2 caps welded: the duplicated seam column is gone
        ASSERT_TRUE( 31 * 12 + 2 == result.weldedVertexCount );

        problem.parameters.maxInfluences = 1;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        ASSERT_TRUE( WeightsAreSound( result.weightSet, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: the core follows the target bones, the band stops a bone length fraction past the attach joint, vertices beyond are not listed" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.3 );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        const CRigEditWeightSet& set = result.weightSet;
        ASSERT_TRUE( result.coreVertexCount > 0 && result.bandVertexCount > 0 );
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            const Float32 z = ZOf( subMesh, v );
            const Int32 i = ListedIndex( set, v );
            if ( z > 0.35f )
                ASSERT_TRUE( i < 0 );                                       // past the band: untouched
            if ( z < -0.05f )
                ASSERT_TRUE( i >= 0 && 1.0f == result.blend[ i ] );          // the core
            if ( z < -1.6f )
                ASSERT_TRUE( i >= 0 && WeightOf( set, (UInt32) i, "T2" ) > 0.9f );
            if ( z < -0.2f && z > -0.8f )
                ASSERT_TRUE( i >= 0 && WeightOf( set, (UInt32) i, "T1" ) > 0.5f && WeightOf( set, (UInt32) i, "Body" ) == 0.0f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: the blend falls monotonically over the band, and the kept body weight rises with it" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.5 );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        const CRigEditWeightSet& set = result.weightSet;
        UInt32 between = 0;
        for ( UInt32 i=0; i<set.GetVertexCount(); ++i )
        {
            ASSERT_TRUE( result.blend[ i ] > 0.0f && result.blend[ i ] <= 1.0f );
            if ( result.blend[ i ] < 1.0f && result.blend[ i ] > 0.0f )
                ++between;
            ASSERT_TRUE( Near( 1.0f - result.blend[ i ], WeightOf( set, i, "Body" ), 0.02f ) || WeightOf( set, i, "Body" ) == 0.0f );
            for ( UInt32 j=0; j<set.GetVertexCount(); ++j )
            {
                const Float32 zi = ZOf( subMesh, set.vertices[ i ] ), zj = ZOf( subMesh, set.vertices[ j ] );
                if ( zi < zj - 1e-4f )
                    ASSERT_TRUE( result.blend[ i ] >= result.blend[ j ] - 1e-6f );
            }
        }
        ASSERT_TRUE( between >= 12 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: the same problem gives the same bytes, with the same solver and with a new one" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.5 );
        CSkinWeightSolver solver;
        SSkinWeightResult a, b, c;
        ASSERT_TRUE( solver.Solve( problem, a ) );
        ASSERT_TRUE( solver.Solve( problem, b ) );
        CSkinWeightSolver other;
        ASSERT_TRUE( other.Solve( problem, c ) );
        ASSERT_TRUE( SameSets( a, b ) && SameSets( a, c ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: split seam vertices get the same weights as their partners" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.5 );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        const CRigEditWeightSet& set = result.weightSet;
        UInt32 compared = 0;
        for ( UInt32 k=0; k<31; ++k )
        {
            const Int32 first = ListedIndex( set, k * 13 ), seam = ListedIndex( set, k * 13 + 12 );
            ASSERT_TRUE( ( first < 0 ) == ( seam < 0 ) );
            if ( first < 0 )
                continue;
            ASSERT_TRUE( 0 == memcmp( &set.weights[ first * 4 ], &set.weights[ seam * 4 ], 4 * sizeof( Float32 ) ) );
            ASSERT_TRUE( 0 == memcmp( &set.joints[ first * 4 ], &set.joints[ seam * 4 ], 4 * sizeof( UInt16 ) ) );
            ++compared;
        }
        ASSERT_TRUE( compared > 20 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: smoothing spreads the joint between two target bones, and keeps the region boundary" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.0 );
        problem.parameters.power = 16.0;
        problem.parameters.smoothPasses = 0;
        CSkinWeightSolver solver;
        SSkinWeightResult sharp, smooth;
        ASSERT_TRUE( solver.Solve( problem, sharp ) );
        problem.parameters.smoothPasses = 6;
        ASSERT_TRUE( solver.Solve( problem, smooth ) );
        ASSERT_TRUE( sharp.weightSet.vertices == smooth.weightSet.vertices );
        // a ring 0.2 above the T1/T2 joint: almost all T1 when sharp, more T2 when smoothed
        UInt32 checked = 0;
        for ( UInt32 i=0; i<sharp.weightSet.GetVertexCount(); ++i )
        {
            if ( !Near( -0.8f, ZOf( subMesh, sharp.weightSet.vertices[ i ] ), 1e-3f ) )
                continue;
            ASSERT_TRUE( WeightOf( smooth.weightSet, i, "T2" ) > WeightOf( sharp.weightSet, i, "T2" ) + 0.01f );
            ++checked;
        }
        ASSERT_TRUE( checked > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: visibility keeps a tube off the bone of a touching parallel tube; without it the weights bleed" )
    try
    {
        CAssetSubMesh subMesh;
        AddTube( subMesh, 0.0f, 0.0f, 0.0f, -2.0f, 0.1f, 21, 16, false, 0 );
        const UInt32 firstB = subMesh.GetVertexCount();
        AddTube( subMesh, 0.205f, 0.0f, 0.0f, -2.0f, 0.1f, 21, 16, false, 0 );
        SSkinWeightProblem problem;
        problem.subMesh = &subMesh;
        problem.bones.push_back( Bone( "A", -1, 0.0, -2.0, true ) );
        problem.bones.push_back( Bone( "B", -1, 0.0, -2.0, true, 0.205 ) );
        problem.parameters.smoothPasses = 0;
        CSkinWeightSolver solver;
        SSkinWeightResult seen, blind;
        ASSERT_TRUE( solver.Solve( problem, seen ) );
        problem.parameters.visibility = false;
        ASSERT_TRUE( solver.Solve( problem, blind ) );
        // the submesh has no influences: every vertex is in the region
        ASSERT_TRUE( subMesh.GetVertexCount() == seen.weightSet.GetVertexCount() && 0 == seen.hiddenVertexCount );
        Float32 worstSeen = 0.0f, worstBlind = 0.0f;
        for ( UInt32 i=0; i<seen.weightSet.GetVertexCount(); ++i )
        {
            const bool onA = seen.weightSet.vertices[ i ] < firstB;
            const Float32 wrongSeen = WeightOf( seen.weightSet, i, onA ? "B" : "A" );
            const Float32 wrongBlind = WeightOf( blind.weightSet, i, onA ? "B" : "A" );
            if ( wrongSeen > worstSeen ) worstSeen = wrongSeen;
            if ( wrongBlind > worstBlind ) worstBlind = wrongBlind;
        }
        ASSERT_TRUE( 0.0f == worstSeen );
        ASSERT_TRUE( worstBlind > 0.2f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: a vertex whose near bones are hidden is not given to a target bone it sees far across open space" )
    try
    {
        // a body tube with a bone along its axis, the lower end of it a target; a loose patch just outside the tube, turned
        // to face it, and a second target far out on the other side of the patch
        CAssetSubMesh subMesh;
        subMesh.m_influencesPerVertex = 2;
        AddTube( subMesh, 0.0f, 0.0f, 1.0f, -2.0f, 0.1f, 31, 16, false, 0 );
        const UInt32 patch = subMesh.GetVertexCount();
        const Float32 corners[ 3 ][ 3 ] = { { 0.15f, -0.01f, 0.5f }, { 0.15f, 0.01f, 0.5f }, { 0.15f, 0.0f, 0.52f } };
        for ( UInt32 v=0; v<3; ++v )
        {
            for ( UInt32 i=0; i<3; ++i )
                subMesh.m_positions.push_back( corners[ v ][ i ] );
            subMesh.m_indices.push_back( patch + ( 0 == v ? 0 : 3 - v ) );
            subMesh.m_joints.push_back( 0 ); subMesh.m_joints.push_back( 0 );
            subMesh.m_weights.push_back( 1.0f ); subMesh.m_weights.push_back( 0.0f );
        }
        SSkinWeightProblem problem;
        problem.subMesh = &subMesh;
        problem.bones.push_back( Bone( "Body", 0, 1.0, -1.5, false ) );
        problem.bones.push_back( Bone( "Tip", -1, -1.5, -2.0, true ) );
        problem.bones.push_back( Bone( "Far", -1, 0.5, 0.4, true, 4.0 ) );
        problem.parameters.smoothPasses = 0;
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        ASSERT_TRUE( result.weightSet.GetVertexCount() > 0 );
        for ( UInt32 v=0; v<3; ++v )
            ASSERT_TRUE( ListedIndex( result.weightSet, patch + v ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: only the region and its band are weighed, and they get the weights of a solve over every vertex" )
    try
    {
        // a long body above a two-bone tail: most of the mesh lies outside the region and its band
        CAssetSubMesh subMesh;
        subMesh.m_influencesPerVertex = 2;
        AddTube( subMesh, 0.0f, 0.0f, 3.0f, -2.0f, 0.1f, 51, 12, true, 0 );
        SSkinWeightProblem problem;
        problem.subMesh = &subMesh;
        problem.bones.push_back( Bone( "Body", 0, 3.0, 0.0, false ) );
        problem.bones.push_back( Bone( "T1", -1, 0.0, -1.0, true ) );
        problem.bones.push_back( Bone( "T2", -1, -1.0, -2.0, true ) );
        problem.hasAttach = true;
        problem.parameters.blendBand = 0.5;

        // the default region with its blend band, for both methods
        problem.parameters.method = CEnvelopeVisibilitySkinWeightMethod::TypeName;
        ASSERT_TRUE( SameAsWholeMesh< CEnvelopeVisibilitySkinWeightMethod >( problem, true ) );
        ASSERT_TRUE( SameAsWholeMesh< CGeodesicSkinWeightMethod >( problem, true ) );
        problem.parameters.visibility = false;
        ASSERT_TRUE( SameAsWholeMesh< CEnvelopeVisibilitySkinWeightMethod >( problem, true ) );
        ASSERT_TRUE( SameAsWholeMesh< CGeodesicSkinWeightMethod >( problem, true ) );
        problem.parameters.visibility = true;

        // a user region: no bones are asked for outside it
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            if ( ZOf( subMesh, v ) < -0.5f )
                problem.region.push_back( v );
        ASSERT_TRUE( SameAsWholeMesh< CEnvelopeVisibilitySkinWeightMethod >( problem, false ) );
        ASSERT_TRUE( SameAsWholeMesh< CGeodesicSkinWeightMethod >( problem, false ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: a user region lists only its vertices; inward triangles give the same weights as outward ones" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.5 );
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            if ( ZOf( subMesh, v ) < -1.5f )
                problem.region.push_back( v );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );
        ASSERT_TRUE( result.weightSet.vertices == problem.region );

        problem.region.clear();
        SSkinWeightResult outward, inward;
        ASSERT_TRUE( solver.Solve( problem, outward ) );
        subMesh.ReverseWinding();
        ASSERT_TRUE( solver.Solve( problem, inward ) );
        ASSERT_TRUE( SameSets( outward, inward ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver: bad problems, an unknown method and a cancelled solve fail with a reason; progress only rises" )
    try
    {
        CAssetSubMesh subMesh;
        SSkinWeightProblem problem;
        BuildTailProblem( subMesh, problem, 0.5 );
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        Float32 progress = 0.0f;
        solver.SetControl( GUCEF_NULL, CountProgress, &progress );
        ASSERT_TRUE( solver.Solve( problem, result ) && 1.0f == progress );

        solver.SetControl( CancelAlways, GUCEF_NULL, GUCEF_NULL );
        ASSERT_FALSE( solver.Solve( problem, result ) );
        ASSERT_TRUE( result.problem == "cancelled" );
        solver.SetControl( GUCEF_NULL, GUCEF_NULL, GUCEF_NULL );

        problem.parameters.method = "noSuchMethod";
        ASSERT_FALSE( solver.Solve( problem, result ) );
        ASSERT_FALSE( result.problem.IsNULLOrEmpty() );
        problem.parameters.method = CEnvelopeVisibilitySkinWeightMethod::TypeName;

        SSkinWeightProblem noTargets = problem;
        noTargets.bones[ 1 ].target = noTargets.bones[ 2 ].target = false;
        ASSERT_FALSE( solver.Solve( noTargets, result ) );
        SSkinWeightProblem noMesh = problem;
        noMesh.subMesh = GUCEF_NULL;
        ASSERT_FALSE( solver.Solve( noMesh, result ) );

        // a method given to the solver replaces the factory
        TEnvelopeVisibilitySkinWeightMethodFactory factory;
        solver.SetMethod( factory.Create() );
        problem.parameters.method = "noSuchMethod";
        ASSERT_TRUE( solver.Solve( problem, result ) );
        solver.SetMethod( TSkinWeightMethodPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Solver and applier: a problem built from a scene solves into a weight set the rig edit applier writes; other vertices keep their weights" )
    try
    {
        CAssetScene scene;
        scene.m_name = "tail";
        const UInt32 body = scene.AddNode( "Body", -1 );
        const UInt32 hips = scene.AddNode( "Hips", -1 );
        const UInt32 t1 = scene.AddNode( "T1", (Int32) hips );
        const UInt32 t2 = scene.AddNode( "T2", (Int32) t1 );
        scene.m_nodes[ hips ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, 1.0f );
        scene.m_nodes[ t1 ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -1.0f );
        scene.m_nodes[ t2 ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -1.0f );
        CAssetSkin skin;
        skin.name = "Skeleton";
        skin.skeletonRoot = (Int32) hips;
        const UInt32 joints[ 3 ] = { hips, t1, t2 };
        for ( UInt32 j=0; j<3; ++j )
        {
            skin.joints.push_back( joints[ j ] );
            skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( joints[ j ] ).Inverse() );
        }
        scene.m_skins.push_back( skin );
        CAssetSubMesh subMesh;
        subMesh.m_influencesPerVertex = 2;
        AddTube( subMesh, 0.0f, 0.0f, 1.0f, -2.0f, 0.1f, 31, 12, true, 0 );
        CAssetMesh mesh;
        mesh.name = "Body";
        mesh.subMeshes.push_back( subMesh );
        scene.m_meshes.push_back( mesh );
        scene.m_nodes[ body ].mesh = 0;
        scene.m_nodes[ body ].skin = 0;
        const CAssetScene original = scene;

        CORE::CString::StringVector targets;
        targets.push_back( "T1" );
        targets.push_back( "T2" );
        SSkinWeightProblem problem;
        CORE::CString problemText;
        ASSERT_FALSE( CSkinWeightSolver::BuildProblem( scene, 0, 0, 0, targets, "NoSuchBone", problem, problemText ) );
        ASSERT_TRUE( CSkinWeightSolver::BuildProblem( scene, 0, 0, 0, targets, "T1", problem, problemText ) );
        ASSERT_TRUE( 3 == problem.bones.size() && 2 == problem.GetTargetCount() && problem.hasAttach );
        // Hips runs to T1, the leaf T2 is extended by the length of T1
        ASSERT_TRUE( Near( 0.0f, (Float32) problem.bones[ 0 ].tail[ 2 ] ) && Near( -1.0f, (Float32) problem.bones[ 2 ].head[ 2 ] ) && Near( -2.0f, (Float32) problem.bones[ 2 ].tail[ 2 ] ) );
        problem.parameters.blendBand = 0.3;
        CSkinWeightSolver solver;
        SSkinWeightResult result;
        ASSERT_TRUE( solver.Solve( problem, result ) );

        CRigEditDocument document;
        document.SetBase( scene, "sha", 0 );
        document.SetWeightSet( "w1", result.weightSet );
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAutoWeights );
        op->SetAttribute( "method", problem.parameters.method );
        op->SetAttribute( "result", "w1" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( applier.Apply( document, scene, report, "sha" ) );
        ASSERT_TRUE( 1 == applier.GetAppliedCount() && 0 == applier.GetSkippedCount() );

        const CAssetSubMesh& applied = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh& before = original.m_meshes[ 0 ].subMeshes[ 0 ];
        UInt32 untouched = 0;
        for ( UInt32 v=0; v<applied.GetVertexCount(); ++v )
        {
            const Int32 i = ListedIndex( result.weightSet, v );
            if ( i < 0 )
            {
                for ( UInt32 k=0; k<before.m_influencesPerVertex; ++k )
                    ASSERT_TRUE( applied.m_weights[ v * applied.m_influencesPerVertex + k ] == before.m_weights[ v * before.m_influencesPerVertex + k ] &&
                                 applied.m_joints[ v * applied.m_influencesPerVertex + k ] == before.m_joints[ v * before.m_influencesPerVertex + k ] );
                ++untouched;
                continue;
            }
            // the applier holds the weights of the set, by joint
            for ( UInt32 b=0; b<3; ++b )
            {
                Float32 onJoint = 0.0f;
                for ( UInt32 k=0; k<applied.m_influencesPerVertex; ++k )
                    if ( applied.m_joints[ v * applied.m_influencesPerVertex + k ] == b )
                        onJoint += applied.m_weights[ v * applied.m_influencesPerVertex + k ];
                ASSERT_TRUE( Near( WeightOf( result.weightSet, (UInt32) i, scene.m_nodes[ joints[ b ] ].name.C_String() ), onJoint, 1e-5f ) );
            }
        }
        ASSERT_TRUE( untouched > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer: a re-meshed, scaled and moved copy takes the weights of the closest surface point, aligned by the bounds" )
    try
    {
        CAssetSubMesh source;
        BuildGradientTube( source, 21, 12 );
        CAssetSubMesh target;
        BuildGradientTube( target, 33, 24 );
        target.m_influencesPerVertex = 0;
        target.m_joints.clear();
        target.m_weights.clear();
        MoveSubMesh( target, 0.5f, 3.0f, -1.0f, 2.0f );

        CSkinWeightTransfer transfer;
        CORE::CString problem;
        const CSkinWeightTransfer::TMatrix identity = CSkinWeightTransfer::TMatrix::Identity();
        ASSERT_TRUE( transfer.AddSourceSubMesh( source, AbNames(), identity, problem ) );
        ASSERT_TRUE( transfer.Build( problem ) && transfer.HasSurfaces() && source.GetVertexCount() == transfer.GetSourceVertexCount() );

        Float64 sourceLo[ 3 ], sourceHi[ 3 ], targetLo[ 3 ], targetHi[ 3 ];
        ASSERT_TRUE( CSkinWeightTransfer::GetBounds( source, identity, sourceLo, sourceHi ) && CSkinWeightTransfer::GetBounds( target, identity, targetLo, targetHi ) );
        const CSkinWeightTransfer::TMatrix targetToSource = CSkinWeightTransfer::FitBounds( targetLo, targetHi, sourceLo, sourceHi );
        ASSERT_TRUE( Near( 2.0f, targetToSource( 0, 0 ), 1e-4f ) && Near( -6.0f, targetToSource( 0, 3 ), 1e-3f ) && Near( -4.0f, targetToSource( 2, 3 ), 1e-3f ) );

        CSkinWeightTransfer::SSettings settings;
        CSkinWeightTransfer::SStatistics statistics;
        CRigEditWeightSet set;
        ASSERT_TRUE( transfer.Transfer( target, 0, 0, targetToSource, settings, set, statistics, problem ) );
        ASSERT_TRUE( target.GetVertexCount() == set.GetVertexCount() && 0 == statistics.unmatchedCount && WeightsAreSound( set, 4 ) );
        ASSERT_TRUE( set.HasPositions() && statistics.maxDistance < 0.01 );
        // the side of the tube: the weight on B follows the height (the facets keep z), ends below minWeight are cut
        UInt32 checked = 0;
        for ( UInt32 i=0; i<set.GetVertexCount(); ++i )
        {
            const UInt32 v = set.vertices[ i ];
            const Float32 z = ( ZOf( target, v ) - 2.0f ) * 2.0f;
            const Float32 b = -z / 2.0f;
            if ( b < 0.02f || b > 0.98f || 33 * 24 <= v )
                continue;
            ASSERT_TRUE( Near( b, WeightOf( set, i, "B" ), 1e-3f ) && Near( 1.0f - b, WeightOf( set, i, "A" ), 1e-3f ) );
            ++checked;
        }
        ASSERT_TRUE( checked > 600 );

        // an identical mesh takes the weights unchanged; the same input gives the same bytes
        CRigEditWeightSet same, again;
        ASSERT_TRUE( transfer.Transfer( source, 0, 0, identity, settings, same, statistics, problem ) );
        ASSERT_TRUE( transfer.Transfer( source, 0, 0, identity, settings, again, statistics, problem ) );
        ASSERT_TRUE( same.weights == again.weights && same.joints == again.joints && same.vertices == again.vertices );
        for ( UInt32 i=0; i<same.GetVertexCount(); ++i )
        {
            const UInt32 v = same.vertices[ i ];
            const Float32 b = source.m_weights[ v * 2 + 1 ];
            if ( b >= 0.01f && b <= 0.99f )
                ASSERT_TRUE( Near( b, WeightOf( same, i, "B" ), 1e-5f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer: maxDistance leaves far vertices unlisted; mixing sources, unskinned sources and an unbuilt transfer fail; a cancelled transfer fails" )
    try
    {
        CAssetSubMesh source;
        BuildGradientTube( source, 11, 8 );
        CAssetSubMesh target;
        BuildGradientTube( target, 11, 8 );
        // the second half of the target moved 1 away from the tube
        for ( UInt32 v=0; v<target.GetVertexCount(); ++v )
            if ( v % 2 == 1 )
                target.m_positions[ v * 3 ] += 1.0f;
        CSkinWeightTransfer transfer;
        CORE::CString problem;
        const CSkinWeightTransfer::TMatrix identity = CSkinWeightTransfer::TMatrix::Identity();
        CSkinWeightTransfer::SSettings settings;
        CSkinWeightTransfer::SStatistics statistics;
        CRigEditWeightSet set;
        ASSERT_FALSE( transfer.Transfer( target, 0, 0, identity, settings, set, statistics, problem ) );
        ASSERT_FALSE( transfer.Build( problem ) );
        CAssetSubMesh bare = source;
        bare.m_influencesPerVertex = 0;
        bare.m_joints.clear();
        bare.m_weights.clear();
        ASSERT_FALSE( transfer.AddSourceSubMesh( bare, AbNames(), identity, problem ) );
        CORE::CString::StringVector oneName;
        oneName.push_back( "A" );
        ASSERT_FALSE( transfer.AddSourceSubMesh( source, oneName, identity, problem ) );
        ASSERT_TRUE( transfer.AddSourceSubMesh( source, AbNames(), identity, problem ) );
        CRigEditWeightSet points;
        points.influences = 1;
        points.boneTable.push_back( "A" );
        points.vertices.push_back( 0 );
        points.joints.push_back( 0 );
        points.weights.push_back( 1.0f );
        points.positions.push_back( 0.0f ); points.positions.push_back( 0.0f ); points.positions.push_back( 0.0f );
        ASSERT_FALSE( transfer.AddSourceWeightSet( points, problem ) );
        ASSERT_TRUE( transfer.Build( problem ) );

        settings.maxDistance = 0.5;
        ASSERT_TRUE( transfer.Transfer( target, 0, 0, identity, settings, set, statistics, problem ) );
        ASSERT_TRUE( statistics.listedCount + statistics.unmatchedCount == target.GetVertexCount() && statistics.unmatchedCount > 0 );
        for ( UInt32 i=0; i<set.GetVertexCount(); ++i )
            ASSERT_TRUE( 0 == set.vertices[ i ] % 2 || target.m_positions[ set.vertices[ i ] * 3 ] < 0.6f );

        transfer.SetControl( CancelAlways, GUCEF_NULL, GUCEF_NULL );
        CAssetSubMesh large;
        BuildGradientTube( large, 200, 64 );
        ASSERT_FALSE( transfer.Transfer( large, 0, 0, identity, settings, set, statistics, problem ) );
        ASSERT_TRUE( problem == "cancelled" && 0 == set.GetVertexCount() );

        // FitBounds of an empty box is the identity
        const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 }, one[ 3 ] = { 1.0, 1.0, 1.0 };
        ASSERT_TRUE( CSkinWeightTransfer::FitBounds( zero, zero, zero, one ).IsIdentity() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transfer: stored points match within 0.6 spacings: a re-ordered region matches exactly, the ring around it does not" )
    try
    {
        CAssetSubMesh mesh;
        BuildGradientTube( mesh, 21, 12 );
        // a set over the lower half of the side rings
        CRigEditWeightSet set;
        set.influences = 2;
        set.boneTable = AbNames();
        for ( UInt32 v=0; v<21 * 12; ++v )
        {
            if ( ZOf( mesh, v ) >= -1.0f + 1e-4f )
                continue;
            set.vertices.push_back( v );
            set.joints.push_back( 0 ); set.weights.push_back( 0.25f );
            set.joints.push_back( 1 ); set.weights.push_back( 0.75f );
        }
        ASSERT_TRUE( set.CapturePositions( mesh ) );
        CSkinWeightTransfer transfer;
        CORE::CString problem;
        ASSERT_TRUE( transfer.AddSourceWeightSet( set, problem ) && transfer.Build( problem ) && !transfer.HasSurfaces() );
        ASSERT_TRUE( transfer.GetMeanPointSpacing() > 0.05 && transfer.GetMeanPointSpacing() < 0.1 );

        CSkinWeightTransfer::SSettings settings;
        CSkinWeightTransfer::SStatistics statistics;
        CRigEditWeightSet result;
        ASSERT_TRUE( transfer.Transfer( mesh, 0, 0, CSkinWeightTransfer::TMatrix::Identity(), settings, result, statistics, problem ) );
        ASSERT_TRUE( result.vertices == set.vertices && Near( (Float32) ( 0.6 * transfer.GetMeanPointSpacing() ), (Float32) statistics.radius ) );
        for ( UInt32 i=0; i<result.GetVertexCount(); ++i )
            ASSERT_TRUE( Near( 0.75f, WeightOf( result, i, "B" ), 1e-6f ) && Near( 0.25f, WeightOf( result, i, "A" ), 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rig transfer: an unrigged scaled variant gets the skeleton (binds carried, locals kept) and the weights; the applier builds the rig" )
    try
    {
        // source: the gradient tube skinned to A (bind at the top) and B (bind halfway)
        CAssetScene source;
        source.m_name = "rigged";
        const UInt32 body = source.AddNode( "Body", -1 );
        const UInt32 a = source.AddNode( "A", -1 );
        const UInt32 b = source.AddNode( "B", (Int32) a );
        source.m_nodes[ b ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -1.0f );
        CAssetSkin skin;
        skin.name = "Skeleton";
        skin.skeletonRoot = (Int32) a;
        skin.joints.push_back( a );
        skin.joints.push_back( b );
        skin.inverseBindMatrices.push_back( source.GetWorldMatrix( a ).Inverse() );
        skin.inverseBindMatrices.push_back( source.GetWorldMatrix( b ).Inverse() );
        source.m_skins.push_back( skin );
        CAssetMesh mesh;
        mesh.name = "Body";
        CAssetSubMesh subMesh;
        BuildGradientTube( subMesh, 21, 12 );
        mesh.subMeshes.push_back( subMesh );
        source.m_meshes.push_back( mesh );
        source.m_nodes[ body ].mesh = 0;
        source.m_nodes[ body ].skin = 0;

        // target: the same shape, twice the size, moved, unrigged
        CAssetScene target;
        target.m_name = "variant";
        const UInt32 targetBody = target.AddNode( "Body", -1 );
        CAssetMesh targetMesh;
        targetMesh.name = "Body";
        CAssetSubMesh targetSubMesh;
        BuildGradientTube( targetSubMesh, 41, 16 );
        targetSubMesh.m_influencesPerVertex = 0;
        targetSubMesh.m_joints.clear();
        targetSubMesh.m_weights.clear();
        MoveSubMesh( targetSubMesh, 2.0f, 0.0f, 1.0f, 0.0f );
        targetMesh.subMeshes.push_back( targetSubMesh );
        target.m_meshes.push_back( targetMesh );
        target.m_nodes[ targetBody ].mesh = 0;
        const CAssetScene pristine = target;

        CRigEditTransfer rigTransfer;
        CRigEditTransfer::SSettings settings;
        settings.sourceAsset = "pack/rigged.glb";
        CRigEditTransfer::SResult result;
        CRigEditDocument document;
        ASSERT_FALSE( rigTransfer.Build( source, 3, target, settings, document, result ) );
        ASSERT_TRUE( rigTransfer.Build( source, 0, target, settings, document, result ) );
        ASSERT_TRUE( 2 == result.bonesAdded && 0 == result.bonesExisting && 1 == result.weightSetCount && result.listedVertexCount == targetSubMesh.GetVertexCount() );
        ASSERT_TRUE( 3 == document.GetOperationCount() && Near( 0.5f, result.targetToSource( 0, 0 ) ) );

        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( applier.Apply( document, target, report ) );
        ASSERT_TRUE( 3 == applier.GetAppliedCount() && 0 == applier.GetSkippedCount() && 0 == applier.GetDegradedCount() );
        const Int32 targetA = target.FindNode( "A" ), targetB = target.FindNode( "B" );
        ASSERT_TRUE( targetA >= 0 && targetB >= 0 && 1 == target.m_skins.size() );
        // binds in target space: A at the top of the scaled tube, B 2 below it; the local of B keeps the source length
        const MATH::TFloat32Vector3D bindA = target.GetWorldMatrix( (UInt32) targetA ).GetTranslation();
        const MATH::TFloat32Vector3D bindB = target.GetWorldMatrix( (UInt32) targetB ).GetTranslation();
        ASSERT_TRUE( Near( 0.0f, bindA.x, 1e-4f ) && Near( 1.0f, bindA.y, 1e-4f ) && Near( 0.0f, bindA.z, 1e-4f ) && Near( -2.0f, bindB.z, 1e-4f ) );
        ASSERT_TRUE( Near( -1.0f, target.m_nodes[ targetB ].transform.position.z, 1e-4f ) );
        // the weights follow the height of the scaled tube
        const CAssetSubMesh& applied = target.m_meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSkin& targetSkin = target.m_skins[ 0 ];
        UInt32 checked = 0;
        for ( UInt32 v=0; v<41 * 16; ++v )
        {
            const Float32 expected = -ZOf( applied, v ) / 4.0f;
            if ( expected < 0.02f || expected > 0.98f )
                continue;
            Float32 onB = 0.0f;
            for ( UInt32 k=0; k<applied.m_influencesPerVertex; ++k )
                if ( targetSkin.joints[ applied.m_joints[ v * applied.m_influencesPerVertex + k ] ] == (UInt32) targetB )
                    onB += applied.m_weights[ v * applied.m_influencesPerVertex + k ];
            ASSERT_TRUE( Near( expected, onB, 1e-3f ) );
            ++checked;
        }
        ASSERT_TRUE( checked > 500 );

        // a target that has the bones already only gets the weights
        CRigEditDocument second;
        ASSERT_TRUE( rigTransfer.Build( source, 0, target, settings, second, result ) );
        ASSERT_TRUE( 0 == result.bonesAdded && 2 == result.bonesExisting && 1 == second.GetOperationCount() );

        // a bind a little off orthogonal (a Float32 inverse of a small bone) still becomes a bone
        source.m_skins[ 0 ].inverseBindMatrices[ 1 ]( 0, 1 ) += 0.005f;
        CRigEditDocument third;
        ASSERT_TRUE( rigTransfer.Build( source, 0, pristine, settings, third, result ) && 2 == result.bonesAdded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Geodesic method: registered; sound weights on the tail; touching tubes do not bleed even without visibility, where the envelope does" )
    try
    {
        TSkinWeightMethodPtr method = CAssetConverterGlobal::Instance()->GetSkinWeightMethodFactory().Create( CGeodesicSkinWeightMethod::TypeName );
        ASSERT_TRUE( !method.IsNULL() && method->GetType() == "geodesic" );

        CAssetSubMesh tail;
        SSkinWeightProblem problem;
        BuildTailProblem( tail, problem, 0.3 );
        problem.parameters.method = CGeodesicSkinWeightMethod::TypeName;
        CSkinWeightSolver solver;
        SSkinWeightResult result, again;
        ASSERT_TRUE( solver.Solve( problem, result ) && WeightsAreSound( result.weightSet, 4 ) );
        ASSERT_TRUE( solver.Solve( problem, again ) && SameSets( result, again ) );
        for ( UInt32 i=0; i<result.weightSet.GetVertexCount(); ++i )
        {
            const Float32 z = ZOf( tail, result.weightSet.vertices[ i ] );
            if ( z < -1.6f )
                ASSERT_TRUE( WeightOf( result.weightSet, i, "T2" ) > 0.9f );
            if ( z < -0.2f && z > -0.8f )
                ASSERT_TRUE( WeightOf( result.weightSet, i, "T1" ) > 0.5f );
        }

        CAssetSubMesh subMesh;
        AddTube( subMesh, 0.0f, 0.0f, 0.0f, -2.0f, 0.1f, 21, 16, false, 0 );
        const UInt32 firstB = subMesh.GetVertexCount();
        AddTube( subMesh, 0.205f, 0.0f, 0.0f, -2.0f, 0.1f, 21, 16, false, 0 );
        SSkinWeightProblem tubes;
        tubes.subMesh = &subMesh;
        tubes.bones.push_back( Bone( "A", -1, 0.0, -2.0, true ) );
        tubes.bones.push_back( Bone( "B", -1, 0.0, -2.0, true, 0.205 ) );
        tubes.parameters.smoothPasses = 0;
        tubes.parameters.visibility = false;
        SSkinWeightResult geodesic, envelope;
        tubes.parameters.method = CGeodesicSkinWeightMethod::TypeName;
        ASSERT_TRUE( solver.Solve( tubes, geodesic ) );
        tubes.parameters.method = CEnvelopeVisibilitySkinWeightMethod::TypeName;
        ASSERT_TRUE( solver.Solve( tubes, envelope ) );
        Float32 worstGeodesic = 0.0f, worstEnvelope = 0.0f;
        for ( UInt32 i=0; i<geodesic.weightSet.GetVertexCount(); ++i )
        {
            const bool onA = geodesic.weightSet.vertices[ i ] < firstB;
            const Float32 wrong = WeightOf( geodesic.weightSet, i, onA ? "B" : "A" );
            const Float32 wrongEnvelope = WeightOf( envelope.weightSet, i, onA ? "B" : "A" );
            if ( wrong > worstGeodesic ) worstGeodesic = wrong;
            if ( wrongEnvelope > worstEnvelope ) worstEnvelope = wrongEnvelope;
        }
        ASSERT_TRUE( 0.0f == worstGeodesic && worstEnvelope > 0.2f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
