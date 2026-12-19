/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestRigSupport.h"

#include "TestClothSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef CClothDefinition::SContent TContent;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

static void
AddParameter( TContent& content, const char* name, Float32 low, Float32 high = 0.0f, const char* weightMap = "" )
{
    CClothDefinition::SParameter parameter;
    parameter.name = name;
    parameter.low = low;
    parameter.high = high;
    parameter.weightMap = weightMap;
    content.parameters.push_back( parameter );
}

/*-------------------------------------------------------------------------*/

/**
 *  A sheet of 'n' x 'n' vertices at 'spacing', all skinned to the bone "root". Row j, column i is vertex j * n + i at
 *  ( i spacing, y, j spacing ) with y 'height': horizontal, in the XZ plane. Row 0 is pinned (maximum distance 0)
 *  when 'pinned'; the pinned rows hold tethers of the other vertices to the vertex of their column in row 0.
 */
static TContent
MakeSheet( UInt32 n, Float32 spacing, Float32 height, bool pinned )
{
    TContent c;
    c.name = "sheet";
    c.boneNames.push_back( "root" );
    c.influences = 1;
    for ( UInt32 j=0; j<n; ++j )
        for ( UInt32 i=0; i<n; ++i )
        {
            c.simPositions.push_back( i * spacing );
            c.simPositions.push_back( height );
            c.simPositions.push_back( j * spacing );
            c.simBones.push_back( 0 );
            c.simWeights.push_back( 1.0f );
        }
    for ( UInt32 j=0; j+1<n; ++j )
        for ( UInt32 i=0; i+1<n; ++i )
        {
            const UInt32 a = j * n + i;
            c.simTriangles.push_back( a ); c.simTriangles.push_back( a + n ); c.simTriangles.push_back( a + 1 );
            c.simTriangles.push_back( a + 1 ); c.simTriangles.push_back( a + n ); c.simTriangles.push_back( a + n + 1 );
        }
    if ( pinned )
    {
        CClothDefinition::SWeightMap pin;
        pin.name = "pin";
        for ( UInt32 v=0; v<n*n; ++v )
            pin.values.push_back( v < n ? 0.0f : 1.0f );
        c.weightMaps.push_back( pin );
        AddParameter( c, "maxDistance", 0.0f, 100.0f, "pin" );
        for ( UInt32 v=0; v<n*n; ++v )
        {
            c.tetherStarts.push_back( static_cast< UInt32 >( c.tetherAnchors.size() ) );
            if ( v >= n )
            {
                c.tetherAnchors.push_back( v % n );
                c.tetherLengths.push_back( ( v / n ) * spacing );
            }
        }
        c.tetherStarts.push_back( static_cast< UInt32 >( c.tetherAnchors.size() ) );
    }
    for ( UInt32 v=0; v<n*n; ++v )
        c.renderToSim.push_back( v );
    return c;
}

/*-------------------------------------------------------------------------*/

static bool
MakeRootSkeleton( CSkeletonDefinition& skeleton )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 0.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "hand", "root", TVector( 0.0f, 0.0f, 0.0f ), TQuaternion() );
    return rig.Build( skeleton, "test/cloth" );
}

/*-------------------------------------------------------------------------*/

static void
MakePose( const CSkeletonDefinition& skeleton, const TVector& rootTranslation, CModelSpacePose& pose )
{
    CPose local;
    skeleton.GetBindPose( local );
    local.SetTranslation( 0, rootTranslation );
    pose.Reserve( skeleton.GetBoneCount() );
    CTransformHierarchySolver::LocalToModel( skeleton, local, pose );
}

/*-------------------------------------------------------------------------*/

static Float32
DistanceToSegment( const TVector& p, const TVector& a, const TVector& b )
{
    const TVector axis = b - a;
    Float32 t = ( p - a ).Dot( axis ) / axis.Dot( axis );
    t = t < 0.0f ? 0.0f : ( t > 1.0f ? 1.0f : t );
    return ( p - ( a + axis * t ) ).GetLength();
}

/*-------------------------------------------------------------------------*/

static bool
BitEqual( const CClothSolver::TVectorVector& a, const CClothSolver::TVectorVector& b )
{
    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        if ( a[ i ].x != b[ i ].x || a[ i ].y != b[ i ].y || a[ i ].z != b[ i ].z )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
Run( CClothSolver& solver, const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world, Float32 seconds, Float32 frame = 1.0f / 60.0f )
{
    const UInt32 frames = static_cast< UInt32 >( seconds / frame + 0.5f );
    for ( UInt32 f=0; f<frames; ++f )
        solver.Step( frame, pose, world );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformClothSolverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Cloth: A definition is valid and the checks refuse broken ones" )
    try
    {
        CClothDefinition definition;
        CORE::CString problem;
        definition.SetContent( MakeSheet( 4, 0.1f, 1.0f, true ) );
        ASSERT_TRUE( definition.IsValid( problem ) && 16 == definition.GetSimVertexCount() && 16 == definition.GetRenderVertexCount() );
        ASSERT_TRUE( 0 == definition.FindParameter( "maxDistance" ) && CClothDefinition::InvalidIndex == definition.FindParameter( "none" ) && 0 == definition.FindWeightMap( "pin" ) );

        TContent broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.simTriangles[ 0 ] = 16;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.weightMaps[ 0 ].values.pop_back();
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.parameters[ 0 ].weightMap = "missing";
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.tetherStarts[ 16 ] = 2;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.renderToSim[ 3 ] = 99;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );
        broken = MakeSheet( 4, 0.1f, 1.0f, true );
        broken.simBones[ 5 ] = 3;
        definition.SetContent( broken );
        ASSERT_FALSE( definition.IsValid( problem ) );

        CSkeletonDefinition skeleton;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CClothSolver solver;
        ASSERT_FALSE( solver.Bind( definition, skeleton, problem ) );
        TContent otherBone = MakeSheet( 4, 0.1f, 1.0f, true );
        otherBone.boneNames[ 0 ] = "missing";
        definition.SetContent( otherBone );
        ASSERT_FALSE( solver.Bind( definition, skeleton, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: A sheet pinned on one edge settles to a hanging sheet with its edge lengths within 1 percent, the pinned row on its targets" )
    try
    {
        const UInt32 n = 10;
        const Float32 spacing = 0.1f;
        TContent content = MakeSheet( n, spacing, 2.0f, true );
        AddParameter( content, "solverFrequency", 240.0f );
        AddParameter( content, "solverIterations", 16.0f );
        AddParameter( content, "damping", 2.0f );
        CClothDefinition definition;
        definition.SetContent( content );
        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CClothSolver solver;
        ASSERT_TRUE( solver.Bind( definition, skeleton, problem ) );

        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;
        solver.Reset( pose, world );
        Run( solver, pose, world, 6.0f );
        ASSERT_TRUE( 4 == solver.GetLastSubstepCount() );

        const CClothSolver::TVectorVector& p = solver.GetSimPositions();
        Float32 worstStretch = 0.0f;
        for ( UInt32 j=0; j<n; ++j )
            for ( UInt32 i=0; i<n; ++i )
            {
                if ( i + 1 < n )
                    worstStretch = fmaxf( worstStretch, fabsf( ( p[ j * n + i + 1 ] - p[ j * n + i ] ).GetLength() / spacing - 1.0f ) );
                if ( j + 1 < n )
                    worstStretch = fmaxf( worstStretch, fabsf( ( p[ ( j + 1 ) * n + i ] - p[ j * n + i ] ).GetLength() / spacing - 1.0f ) );
            }
        ASSERT_TRUE( worstStretch < 0.01f );

        // hanging: row j at 2 - j spacing, in the plane of the sheet before it swung down (z = 0 for the pinned row, the sheet hangs from it)
        for ( UInt32 j=0; j<n; ++j )
            for ( UInt32 i=0; i<n; ++i )
            {
                const TVector& v = p[ j * n + i ];
                ASSERT_TRUE( fabsf( v.x - i * spacing ) < 0.03f && fabsf( v.y - ( 2.0f - j * spacing ) ) < 0.06f && fabsf( v.z ) < 0.06f );
            }
        // the pinned row sits on its targets
        for ( UInt32 i=0; i<n; ++i )
            ASSERT_TRUE( ( p[ i ] - solver.GetTargets()[ i ] ).GetLength() < 1.0e-6f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: Kinematic vertices stay on the skinned target when the pose and the world move, free ones follow" )
    try
    {
        TContent content = MakeSheet( 4, 0.1f, 1.0f, true );
        AddParameter( content, "gravity", 0.0f );
        CClothDefinition definition;
        definition.SetContent( content );
        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CClothSolver solver;
        ASSERT_TRUE( solver.Bind( definition, skeleton, problem ) );

        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;
        solver.Reset( pose, world );

        // the root bone moves by ( 1, 0.5, 0 ) over a second and the world by ( 0, 0, 2 ); no gravity: everything ends up on the targets
        for ( UInt32 f=1; f<=60; ++f )
        {
            const Float32 t = f / 60.0f;
            MakePose( skeleton, TVector( t, 0.5f * t, 0.0f ), pose );
            world.position = TVector( 0.0f, 0.0f, 2.0f * t );
            solver.Step( 1.0f / 60.0f, pose, world );
            for ( UInt32 i=0; i<4; ++i )
                ASSERT_TRUE( ( solver.GetSimPositions()[ i ] - solver.GetTargets()[ i ] ).GetLength() < 1.0e-5f );
        }
        const CClothSolver::TVectorVector& p = solver.GetSimPositions();
        ASSERT_TRUE( ( p[ 0 ] - TVector( 1.0f, 1.5f, 2.0f ) ).GetLength() < 1.0e-5f );
        ASSERT_TRUE( ( p[ 3 ] - TVector( 1.3f, 1.5f, 2.0f ) ).GetLength() < 1.0e-5f );
        // the free vertices were dragged along by the tethers and edges: within a tether length of their anchors
        ASSERT_TRUE( ( p[ 15 ] - p[ 3 ] ).GetLength() < 0.3f * 1.5f );

        // with no inertia scale the whole garment moves rigidly with the world: a shift of the world moves a free vertex as much
        TContent carried = MakeSheet( 4, 0.1f, 1.0f, false );
        AddParameter( carried, "gravity", 0.0f );
        AddParameter( carried, "linearVelocityScale", 0.0f );
        CClothDefinition carriedDefinition;
        carriedDefinition.SetContent( carried );
        CClothSolver carriedSolver;
        ASSERT_TRUE( carriedSolver.Bind( carriedDefinition, skeleton, problem ) );
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D origin;
        carriedSolver.Reset( pose, origin );
        MATH::TFloat32Transform3D moved;
        moved.position = TVector( 5.0f, 0.0f, 0.0f );
        carriedSolver.Step( 1.0f / 60.0f, pose, moved );
        ASSERT_TRUE( ( carriedSolver.GetSimPositions()[ 0 ] - TVector( 5.0f, 1.0f, 0.0f ) ).GetLength() < 1.0e-4f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: A capsule pushes the vertices of a falling sheet out, none ends up inside its radius plus thickness" )
    try
    {
        const UInt32 n = 9;
        TContent content = MakeSheet( n, 0.15f, 1.0f, false );
        AddParameter( content, "collisionThickness", 0.02f );
        AddParameter( content, "solverFrequency", 240.0f );
        AddParameter( content, "solverIterations", 8.0f );
        AddParameter( content, "damping", 1.0f );
        CClothDefinition definition;
        definition.SetContent( content );
        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CClothSolver solver;
        ASSERT_TRUE( solver.Bind( definition, skeleton, problem ) );

        // the capsule lies along X below the middle of the sheet ( x 0 .. 1.2, z 0 .. 1.2 ): axis from ( -0.5, 0, 0.6 ) to ( 1.7, 0, 0.6 )
        const Float32 radius = 0.3f;
        const TVector start( -0.5f, 0.0f, 0.6f );
        const TVector end( 1.7f, 0.0f, 0.6f );
        TQuaternion alongX;
        alongX.x = 0.0f; alongX.y = 0.0f; alongX.z = -0.70710678f; alongX.w = 0.70710678f;     // Y turned onto X
        solver.GetColliders().AddCapsule( TVector( 0.6f, 0.0f, 0.6f ), alongX, radius, 1.1f );
        ASSERT_TRUE( 1 == solver.GetColliders().GetColliderCount() );

        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;
        solver.Reset( pose, world );
        Run( solver, pose, world, 3.0f );

        const CClothSolver::TVectorVector& p = solver.GetSimPositions();
        Float32 closest = 1.0e9f;
        UInt32 resting = 0;
        for ( size_t v=0; v<p.size(); ++v )
        {
            closest = fminf( closest, DistanceToSegment( p[ v ], start, end ) );
            if ( fabsf( p[ v ].z - 0.6f ) < 0.05f && fabsf( p[ v ].x - 0.6f ) < 0.5f && p[ v ].y > 0.0f )
                ++resting;
        }
        ASSERT_TRUE( closest >= radius + 0.02f - 1.0e-3f );
        // the sheet lies on top of the capsule: the vertices above its axis rest on it
        ASSERT_TRUE( resting >= 3 );
        // and the corners hang down beside it
        ASSERT_TRUE( p[ 0 ].y < 0.25f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: Spheres and boxes push a point out to the thickness and leave a point outside alone" )
    try
    {
        CClothColliderSet set;
        set.AddSphere( TVector( 0.0f, 0.0f, 0.0f ), 1.0f );
        TVector normal;
        TVector inside( 0.5f, 0.0f, 0.0f );
        ASSERT_TRUE( set.PushOut( inside, 0.1f, normal ) );
        ASSERT_TRUE( ( inside - TVector( 1.1f, 0.0f, 0.0f ) ).GetLength() < 1.0e-5f && ( normal - TVector( 1.0f, 0.0f, 0.0f ) ).GetLength() < 1.0e-5f );
        TVector outside( 0.0f, 2.0f, 0.0f );
        ASSERT_FALSE( set.PushOut( outside, 0.1f, normal ) );
        ASSERT_TRUE( ( outside - TVector( 0.0f, 2.0f, 0.0f ) ).GetLength() == 0.0f );

        CClothColliderSet boxes;
        TQuaternion turned;     // 90 degrees about Z: the box x extent runs along the world Y axis
        turned.x = 0.0f; turned.y = 0.0f; turned.z = 0.70710678f; turned.w = 0.70710678f;
        boxes.AddBox( TVector( 0.0f, 0.0f, 0.0f ), turned, TVector( 2.0f, 1.0f, 1.0f ) );
        // the box covers x in -1..1, y in -2..2, z in -1..1; a point at ( 0.9, 0, 0 ) is inside, the nearest face is x = 1
        TVector in( 0.9f, 0.0f, 0.0f );
        ASSERT_TRUE( boxes.PushOut( in, 0.0f, normal ) && ( in - TVector( 1.0f, 0.0f, 0.0f ) ).GetLength() < 1.0e-5f );
        // near a face but outside, within the thickness
        TVector near( 1.05f, 0.5f, 0.0f );
        ASSERT_TRUE( boxes.PushOut( near, 0.1f, normal ) && ( near - TVector( 1.1f, 0.5f, 0.0f ) ).GetLength() < 1.0e-5f );
        TVector far( 1.3f, 0.5f, 0.0f );
        ASSERT_FALSE( boxes.PushOut( far, 0.1f, normal ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: Tethers limit the stretch, the maximum distance limits the distance to the target and gravity scale 0 holds a vertex" )
    try
    {
        // three vertices below a pinned one: v1 tethered at 1, v2 tethered at 2, v3 free but held within 0.1 of its target, v4 without gravity
        TContent content;
        content.name = "tethers";
        content.boneNames.push_back( "root" );
        content.influences = 1;
        const Float32 rest[ 5 ][ 3 ] = { { 0.0f, 5.0f, 0.0f }, { 0.0f, 4.0f, 0.0f }, { 1.0f, 3.0f, 0.0f }, { 2.0f, 4.0f, 0.0f }, { 3.0f, 4.0f, 0.0f } };
        for ( UInt32 v=0; v<5; ++v )
        {
            content.simPositions.push_back( rest[ v ][ 0 ] ); content.simPositions.push_back( rest[ v ][ 1 ] ); content.simPositions.push_back( rest[ v ][ 2 ] );
            content.simBones.push_back( 0 );
            content.simWeights.push_back( 1.0f );
        }
        const UInt32 starts[ 6 ] = { 0, 0, 1, 2, 2, 2 };
        content.tetherStarts.assign( starts, starts + 6 );
        content.tetherAnchors.push_back( 0 );
        content.tetherAnchors.push_back( 0 );
        content.tetherLengths.push_back( 1.0f );
        content.tetherLengths.push_back( 3.0f );
        CClothDefinition::SWeightMap pin;
        pin.name = "pin";
        pin.values.push_back( 0.0f );
        pin.values.push_back( 100.0f );
        pin.values.push_back( 100.0f );
        pin.values.push_back( 0.1f );
        pin.values.push_back( 100.0f );
        content.weightMaps.push_back( pin );
        AddParameter( content, "maxDistance", 0.0f, 1.0f, "pin" );
        CClothDefinition::SWeightMap gravity;
        gravity.name = "gravityMap";
        for ( UInt32 v=0; v<5; ++v )
            gravity.values.push_back( 4 == v ? 0.0f : 1.0f );
        content.weightMaps.push_back( gravity );
        AddParameter( content, "gravityScale", 0.0f, 1.0f, "gravityMap" );
        AddParameter( content, "solverIterations", 8.0f );
        CClothDefinition definition;
        definition.SetContent( content );

        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CClothSolver solver;
        ASSERT_TRUE( solver.Bind( definition, skeleton, problem ) );
        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;
        solver.Reset( pose, world );
        Run( solver, pose, world, 3.0f );

        const CClothSolver::TVectorVector& p = solver.GetSimPositions();
        // v1 and v2 fell until their tethers held them: at the tether lengths from the anchor, below it
        ASSERT_TRUE( fabsf( ( p[ 1 ] - p[ 0 ] ).GetLength() - 1.0f ) < 2.0e-3f && p[ 1 ].y < p[ 0 ].y );
        ASSERT_TRUE( fabsf( ( p[ 2 ] - p[ 0 ] ).GetLength() - 3.0f ) < 2.0e-3f && p[ 2 ].y < p[ 0 ].y );
        // v3 has the maximum distance 0.1 * 1: it stays within it of its target (the rest position)
        ASSERT_TRUE( ( p[ 3 ] - solver.GetTargets()[ 3 ] ).GetLength() <= 0.1f + 1.0e-4f && p[ 3 ].y < solver.GetTargets()[ 3 ].y - 0.05f );
        // v4 has no gravity and stays
        ASSERT_TRUE( ( p[ 4 ] - TVector( 3.0f, 4.0f, 0.0f ) ).GetLength() < 1.0e-4f );

        // without tethers the same vertex keeps falling
        TContent loose = content;
        loose.tetherStarts.clear();
        loose.tetherAnchors.clear();
        loose.tetherLengths.clear();
        CClothDefinition looseDefinition;
        looseDefinition.SetContent( loose );
        CClothSolver looseSolver;
        ASSERT_TRUE( looseSolver.Bind( looseDefinition, skeleton, problem ) );
        looseSolver.Reset( pose, world );
        Run( looseSolver, pose, world, 3.0f );
        ASSERT_TRUE( looseSolver.GetSimPositions()[ 1 ].y < 4.0f - 20.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: Equal inputs give equal results, the substep count follows the solver frequency and a still garment goes to sleep and wakes when the pose moves" )
    try
    {
        TContent content = MakeSheet( 6, 0.1f, 2.0f, true );
        AddParameter( content, "solverFrequency", 120.0f );
        AddParameter( content, "damping", 3.0f );
        AddParameter( content, "sleepThreshold", 0.01f );
        CClothDefinition definition;
        definition.SetContent( content );
        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;

        CClothSolver a;
        CClothSolver b;
        ASSERT_TRUE( a.Bind( definition, skeleton, problem ) && b.Bind( definition, skeleton, problem ) );
        a.Reset( pose, world );
        b.Reset( pose, world );
        Run( a, pose, world, 1.0f );
        Run( b, pose, world, 1.0f );
        ASSERT_TRUE( BitEqual( a.GetSimPositions(), b.GetSimPositions() ) && BitEqual( a.GetSimNormals(), b.GetSimNormals() ) );
        ASSERT_TRUE( 2 == a.GetLastSubstepCount() );
        a.Step( 0.05f, pose, world );
        ASSERT_TRUE( 6 == a.GetLastSubstepCount() );

        // a hanging sheet comes to rest and sleeps; asleep it does not change; a moving pose wakes it
        Run( a, pose, world, 8.0f );
        ASSERT_TRUE( a.IsAsleep() );
        const CClothSolver::TVectorVector frozen = a.GetSimPositions();
        Run( a, pose, world, 0.5f );
        ASSERT_TRUE( BitEqual( frozen, a.GetSimPositions() ) );
        MakePose( skeleton, TVector( 0.5f, 0.0f, 0.0f ), pose );
        a.Step( 1.0f / 60.0f, pose, world );
        ASSERT_FALSE( a.IsAsleep() );
        ASSERT_TRUE( ( a.GetSimPositions()[ 0 ] - a.GetTargets()[ 0 ] ).GetLength() < 1.0e-5f && a.GetTargets()[ 0 ].x > 0.4f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: The direct and the proxy mapping give the render vertices, and a kinematic vertex keeps the skinned mesh" )
    try
    {
        TContent content;
        content.name = "triangle";
        content.boneNames.push_back( "root" );
        content.influences = 1;
        const Float32 rest[ 3 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };
        for ( UInt32 v=0; v<3; ++v )
        {
            content.simPositions.push_back( rest[ v ][ 0 ] ); content.simPositions.push_back( rest[ v ][ 1 ] ); content.simPositions.push_back( rest[ v ][ 2 ] );
            content.simBones.push_back( 0 );
            content.simWeights.push_back( 1.0f );
        }
        content.simTriangles.push_back( 0 ); content.simTriangles.push_back( 1 ); content.simTriangles.push_back( 2 );
        AddParameter( content, "maxDistance", 0.0f, 100.0f, "all" );
        CClothDefinition::SWeightMap all;
        all.name = "all";
        all.values.assign( 3, 1.0f );
        content.weightMaps.push_back( all );
        AddParameter( content, "gravity", 0.0f );
        content.renderToSim.push_back( 1 );
        content.renderToSim.push_back( CClothDefinition::RenderKinematic );
        content.renderToSim.push_back( 2 );

        CClothDefinition direct;
        direct.SetContent( content );
        CSkeletonDefinition skeleton;
        CORE::CString problem;
        ASSERT_TRUE( MakeRootSkeleton( skeleton ) );
        CModelSpacePose pose;
        MakePose( skeleton, TVector( 0.0f, 0.0f, 0.0f ), pose );
        MATH::TFloat32Transform3D world;
        CClothSolver solver;
        ASSERT_TRUE( solver.Bind( direct, skeleton, problem ) );
        solver.Reset( pose, world );
        solver.Step( 1.0f / 60.0f, pose, world );

        CClothSolver::TFloatVector skinned;
        const Float32 skin[ 9 ] = { 7.0f, 7.0f, 7.0f, 8.0f, 8.0f, 8.0f, 9.0f, 9.0f, 9.0f };
        skinned.assign( skin, skin + 9 );
        CClothSolver::TFloatVector positions;
        CClothSolver::TFloatVector normals;
        ASSERT_TRUE( solver.ResolveRender( skinned, positions, normals ) && 9 == positions.size() && 9 == normals.size() );
        ASSERT_TRUE( fabsf( positions[ 0 ] - 1.0f ) < 1.0e-5f && fabsf( positions[ 1 ] ) < 1.0e-5f && fabsf( positions[ 2 ] ) < 1.0e-5f );
        ASSERT_TRUE( positions[ 3 ] == 8.0f && positions[ 4 ] == 8.0f && positions[ 5 ] == 8.0f );
        ASSERT_TRUE( fabsf( positions[ 7 ] - 1.0f ) < 1.0e-5f );
        // the triangle ( 0, 0, 0 ) ( 1, 0, 0 ) ( 0, 1, 0 ) faces +Z
        ASSERT_TRUE( fabsf( normals[ 2 ] - 1.0f ) < 1.0e-5f );

        // proxy: a render vertex at the centre of the triangle, 0.1 along the normal, with weight 1 and with weight 0.5
        TContent proxy = content;
        proxy.isProxyMapping = true;
        proxy.renderToSim.clear();
        proxy.proxyInfluences = 1;
        proxy.proxyTriangles.push_back( 0 );
        proxy.proxyTriangles.push_back( 0 );
        const Float32 data[ 10 ] = { 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f, 0.1f, 1.0f,   1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f, 0.1f, 0.5f };
        proxy.proxyData.assign( data, data + 10 );
        CClothDefinition proxyDefinition;
        proxyDefinition.SetContent( proxy );
        CClothSolver proxySolver;
        ASSERT_TRUE( proxyDefinition.IsValid( problem ) && 2 == proxyDefinition.GetRenderVertexCount() );
        ASSERT_TRUE( proxySolver.Bind( proxyDefinition, skeleton, problem ) );
        proxySolver.Reset( pose, world );
        proxySolver.Step( 1.0f / 60.0f, pose, world );
        skinned.assign( 6, 0.0f );
        ASSERT_TRUE( proxySolver.ResolveRender( skinned, positions, normals ) );
        ASSERT_TRUE( fabsf( positions[ 0 ] - 1.0f / 3.0f ) < 1.0e-5f && fabsf( positions[ 1 ] - 1.0f / 3.0f ) < 1.0e-5f && fabsf( positions[ 2 ] - 0.1f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( positions[ 3 ] - 1.0f / 6.0f ) < 1.0e-5f && fabsf( positions[ 4 ] - 1.0f / 6.0f ) < 1.0e-5f && fabsf( positions[ 5 ] - 0.05f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( normals[ 2 ] - 1.0f ) < 1.0e-5f );
        // a mapping covering more than the skinned mesh is refused
        skinned.assign( 3, 0.0f );
        ASSERT_FALSE( proxySolver.ResolveRender( skinned, positions, normals ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloth: The .gupcloth document form round trips, direct and proxy, and every damage is refused" )
    try
    {
        TContent content = MakeSheet( 4, 0.1f, 1.0f, true );
        AddParameter( content, "damping", 0.5f );
        CClothDefinition::SCollider collider;
        collider.boneName = "hand";
        collider.shape = CClothDefinition::COLLIDERSHAPE_CAPSULE;
        collider.position[ 1 ] = 0.2f;
        collider.rotation[ 0 ] = 0.25f;
        collider.rotation[ 3 ] = 0.75f;
        collider.radius = 0.05f;
        collider.halfHeight = 0.1f;
        collider.halfExtents[ 2 ] = 0.4f;
        content.colliders.push_back( collider );
        content.simPatternPositions.assign( 32, 0.0f );
        content.simPatternToSim.assign( 16, 0 );
        for ( UInt32 v=0; v<16; ++v )
        {
            content.simPatternPositions[ v * 2 ] = ( v % 4 ) * 0.1f;
            content.simPatternPositions[ v * 2 + 1 ] = ( v / 4 ) * 0.1f;
            content.simPatternToSim[ v ] = v;
        }
        content.simPatternTriangles = content.simTriangles;

        content.renderMesh = "skirt";
        content.renderSubMeshes.push_back( 2 );
        content.renderSubMeshes.push_back( 0 );
        CClothDefinition definition;
        definition.SetContent( content );
        CORE::CString problem;
        CORE::CDataNode tree;
        ASSERT_TRUE( definition.Serialize( tree ) );
        ASSERT_TRUE( GUCEF_DATATYPE_OBJECT == tree.GetNodeType() && "cloth" == tree.GetAttributeValueOrChildValueByName( "format" ).AsString() && "base64-le" == tree.GetAttributeValueOrChildValueByName( "encoding" ).AsString() );
        ASSERT_TRUE( 1 == tree.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );

        // the arrays are base64 text of little-endian values: the first triangle lists 3 vertex indices of 4 bytes each
        CORE::CString tris = tree.GetAttributeValueOrChildValueByName( "simTriangles" ).AsString();
        ASSERT_TRUE( !tris.IsNULLOrEmpty() );
        CClothDefinition::TUInt32Vector decodedTriangles;
        ASSERT_TRUE( CDataNodeArrays::DecodeUInt32s( tris, decodedTriangles ) && decodedTriangles == content.simTriangles );

        CClothDefinition read;
        ASSERT_TRUE( read.Deserialize( tree, problem ) );
        CORE::CDataNode again;
        ASSERT_TRUE( read.Serialize( again ) && again == tree );
        const CClothDefinition::SContent& r = read.GetContent();
        ASSERT_TRUE( 1 == r.colliders.size() && "hand" == r.colliders[ 0 ].boneName && CClothDefinition::COLLIDERSHAPE_CAPSULE == r.colliders[ 0 ].shape );
        ASSERT_TRUE( 0.2f == r.colliders[ 0 ].position[ 1 ] && 0.25f == r.colliders[ 0 ].rotation[ 0 ] && 0.75f == r.colliders[ 0 ].rotation[ 3 ] && 0.4f == r.colliders[ 0 ].halfExtents[ 2 ] );
        ASSERT_TRUE( 0.05f == r.colliders[ 0 ].radius && 0.1f == r.colliders[ 0 ].halfHeight );
        ASSERT_TRUE( "skirt" == r.renderMesh && r.renderSubMeshes == content.renderSubMeshes );
        ASSERT_TRUE( 2 == r.parameters.size() && "pin" == r.weightMaps[ 0 ].name && 16 == r.simPatternToSim.size() );
        ASSERT_TRUE( r.simPositions == content.simPositions && r.simNormals == content.simNormals && r.simWeights == content.simWeights && r.simBones == content.simBones );
        ASSERT_TRUE( r.tetherStarts == content.tetherStarts && r.tetherLengths == content.tetherLengths && r.renderToSim == content.renderToSim && r.boneNames == content.boneNames );

        // the document survives a binary codec of the data node tree: the node copy keeps every attribute
        {
            CORE::CDataNode copy( tree );
            CClothDefinition fromCopy;
            ASSERT_TRUE( fromCopy.Deserialize( copy, problem ) && fromCopy.GetContent().simPositions == content.simPositions );
        }

        // the proxy form
        TContent proxy = MakeSheet( 3, 0.1f, 1.0f, false );
        proxy.isProxyMapping = true;
        proxy.renderToSim.clear();
        proxy.proxyInfluences = 2;
        for ( UInt32 rv=0; rv<5; ++rv )
            for ( UInt32 e=0; e<2; ++e )
            {
                proxy.proxyTriangles.push_back( ( rv + e ) % 8 );
                const Float32 entry[ 5 ] = { 0.2f, 0.3f, 0.5f, 0.01f * rv, 0.5f };
                proxy.proxyData.insert( proxy.proxyData.end(), entry, entry + 5 );
            }
        CClothDefinition proxyDefinition;
        proxyDefinition.SetContent( proxy );
        CORE::CDataNode proxyTree;
        ASSERT_TRUE( proxyDefinition.Serialize( proxyTree ) );
        CClothDefinition proxyRead;
        ASSERT_TRUE( proxyRead.Deserialize( proxyTree, problem ) && 5 == proxyRead.GetRenderVertexCount() );
        ASSERT_TRUE( proxyRead.GetContent().proxyData == proxy.proxyData && proxyRead.GetContent().proxyTriangles == proxy.proxyTriangles );

        // an array that is not base64 of whole little-endian values, a document of another format, an unknown encoding
        {
            CORE::CDataNode damaged( tree );
            CClothDefinition target;
            damaged.SetAttribute( "simPositions", CORE::CString( "AACAPwAAAD8AACBBAA==" ) );          // 14 bytes: no whole floats
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "simPositions" ) >= 0 );
            damaged.SetAttribute( "simPositions", CORE::CString( "not base64 !!" ) );
            ASSERT_FALSE( target.Deserialize( damaged, problem ) );
            ASSERT_TRUE( target.GetContent().simPositions.empty() );                                   // unchanged when it fails
            CORE::CDataNode other( tree );
            other.SetAttribute( "format", CORE::CString( "hair" ) );
            ASSERT_FALSE( target.Deserialize( other, problem ) );
            CORE::CDataNode encoding( tree );
            encoding.SetAttribute( "encoding", CORE::CString( "base64-be" ) );
            ASSERT_FALSE( target.Deserialize( encoding, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "base64-be" ) >= 0 );
        }
        // an array that is cut short leaves the sizes inconsistent: refused by IsValid() with the reason
        {
            CORE::CDataNode cut( tree );
            cut.SetAttribute( "simWeights", CORE::CString( "AACAPw==" ) );
            CClothDefinition target;
            ASSERT_FALSE( target.Deserialize( cut, problem ) );
            ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        }
        // a collider with an unknown shape or a wrong number of floats
        {
            CORE::CDataNode shape( tree );
            shape.FindChild( "colliders" )->GetFirstChild()->SetAttribute( "shape", (UInt32) 9 );
            CClothDefinition target;
            ASSERT_FALSE( target.Deserialize( shape, problem ) );
            CORE::CDataNode count( tree );
            count.FindChild( "colliders" )->GetFirstChild()->SetAttribute( "position", CORE::CString( "AACAPw==" ) );
            ASSERT_FALSE( target.Deserialize( count, problem ) );
        }

        // a definition that is not valid is read back as not valid, never accepted
        TContent broken = content;
        broken.simWeights.pop_back();
        CClothDefinition invalid;
        invalid.SetContent( broken );
        CORE::CDataNode brokenTree;
        ASSERT_TRUE( invalid.Serialize( brokenTree ) );
        CClothDefinition target;
        ASSERT_FALSE( target.Deserialize( brokenTree, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
