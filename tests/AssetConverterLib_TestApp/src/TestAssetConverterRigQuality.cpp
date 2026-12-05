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

#include <math.h>

#ifndef GUCEF_TESTFW_H
#include "gucef_test_framework.h"
#define GUCEF_TESTFW_H
#endif /* GUCEF_TESTFW_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#include "AssetConverterLib_CRigQualityAnalyzer.h"
#include "AssetConverterLib_CAssetNormaliser.h"

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterRigQuality.h"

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

typedef CRigQualityAnalyzer TAnalyzer;

/**
 *  A closed tube along 'axis' (0: x, 1: y) from 'from' to 'to': 'rings' rings of 16 vertices of radius 'radius' and a cap
 *  centre at each end, every vertex with 'influences' influences of weight 0 on joint 0
 */
void
BuildTube( CAssetSubMesh& subMesh, UInt32 axis, Float32 from, Float32 to, UInt32 rings, Float32 radius, UInt32 influences )
{
    const UInt32 sides = 16;
    for ( UInt32 r=0; r<rings; ++r )
    {
        const Float32 along = from + ( to - from ) * (Float32) r / (Float32) ( rings - 1 );
        for ( UInt32 s=0; s<sides; ++s )
        {
            const Float32 a = 6.2831853f * (Float32) s / (Float32) sides;
            const Float32 u = radius * cosf( a ), w = radius * sinf( a );
            subMesh.positions.push_back( 0 == axis ? along : u );
            subMesh.positions.push_back( 0 == axis ? u : along );
            subMesh.positions.push_back( w );
        }
    }
    const UInt32 first = rings * sides, last = first + 1;
    for ( UInt32 c=0; c<2; ++c )
    {
        const Float32 along = 0 == c ? from : to;
        subMesh.positions.push_back( 0 == axis ? along : 0.0f );
        subMesh.positions.push_back( 0 == axis ? 0.0f : along );
        subMesh.positions.push_back( 0.0f );
    }
    for ( UInt32 r=0; r+1<rings; ++r )
    {
        for ( UInt32 s=0; s<sides; ++s )
        {
            const UInt32 a = r * sides + s, b = r * sides + ( s + 1 ) % sides, c = a + sides, d = b + sides;
            subMesh.indices.push_back( a ); subMesh.indices.push_back( c ); subMesh.indices.push_back( b );
            subMesh.indices.push_back( b ); subMesh.indices.push_back( c ); subMesh.indices.push_back( d );
        }
    }
    for ( UInt32 s=0; s<sides; ++s )
    {
        subMesh.indices.push_back( first ); subMesh.indices.push_back( s ); subMesh.indices.push_back( ( s + 1 ) % sides );
        subMesh.indices.push_back( last ); subMesh.indices.push_back( ( rings - 1 ) * sides + ( s + 1 ) % sides ); subMesh.indices.push_back( ( rings - 1 ) * sides + s );
    }
    subMesh.influencesPerVertex = influences;
    subMesh.joints.assign( (size_t) subMesh.GetVertexCount() * influences, 0 );
    subMesh.weights.assign( (size_t) subMesh.GetVertexCount() * influences, 0.0f );
}

/** Sets one influence of a vertex */
void
SetInfluence( CAssetSubMesh& subMesh, UInt32 vertex, UInt32 slot, UInt32 joint, Float32 weight )
{
    subMesh.joints[ (size_t) vertex * subMesh.influencesPerVertex + slot ] = joint;
    subMesh.weights[ (size_t) vertex * subMesh.influencesPerVertex + slot ] = weight;
}

Float32
Coordinate( const CAssetSubMesh& subMesh, UInt32 vertex, UInt32 axis )
{
    return subMesh.positions[ (size_t) vertex * 3 + axis ];
}

/** Adds joints (name, parent index into the joints or -1, position relative to the parent) and a skin of them for the mesh node */
void
AddSkeleton( CAssetScene& scene, const char* const* names, const Int32* parents, const Float32* positions, UInt32 count )
{
    CAssetNode meshNode;
    meshNode.name = "Body";
    meshNode.mesh = 0;
    meshNode.skin = 0;
    scene.nodes.push_back( meshNode );
    scene.rootNodes.push_back( 0 );
    CAssetSkin skin;
    skin.name = "Armature";
    for ( UInt32 j=0; j<count; ++j )
    {
        CAssetNode node;
        node.name = names[ j ];
        node.parent = parents[ j ] < 0 ? -1 : parents[ j ] + 1;
        node.transform = MATH::TFloat32Transform3D( MATH::TFloat32Transform3D::TPositionVector( positions[ j * 3 ], positions[ j * 3 + 1 ], positions[ j * 3 + 2 ] ),
                                                    MATH::CTQuaternion< Float32 >(), MATH::TFloat32Transform3D::TVector::One() );
        scene.nodes.push_back( node );
        if ( parents[ j ] < 0 )
            scene.rootNodes.push_back( j + 1 );
        else
            scene.nodes[ parents[ j ] + 1 ].children.push_back( j + 1 );
        skin.joints.push_back( j + 1 );
    }
    skin.skeletonRoot = 1;
    for ( UInt32 j=0; j<count; ++j )
        skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( skin.joints[ j ] ).Inverse() );
    scene.skins.push_back( skin );
}

/**
 *  A worm along +Y from 0 to 4: joints Root (y 0) and Mid (y 1), its vertices below y 1 on Root, from 1 to 2 on Mid and the
 *  rest without weight: a tail that no bone moves
 */
void
BuildWorm( CAssetScene& scene )
{
    scene = CAssetScene();
    CAssetMesh mesh;
    CAssetSubMesh subMesh;
    BuildTube( subMesh, 1, 0.0f, 4.0f, 41, 0.2f, 4 );
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        const Float32 y = Coordinate( subMesh, v, 1 );
        if ( y < 0.95f )
            SetInfluence( subMesh, v, 0, 0, 1.0f );
        else if ( y < 1.95f )
            SetInfluence( subMesh, v, 0, 1, 1.0f );
    }
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const char* const names[] = { "Root", "Mid" };
    const Int32 parents[] = { -1, 0 };
    const Float32 positions[] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    AddSkeleton( scene, names, parents, positions, 2 );
}

/**
 *  A body across X from -2 to 2 with arms: joints Center (x 0), Arm_L (x 1), Arm_R (x -1); x above 0.5 on Arm_L, below -0.5 on
 *  Arm_R, the rest on Center. With 'broken' the end of the left arm (x above 1.5) is on Center: the sides differ there
 */
void
BuildArms( CAssetScene& scene, bool broken )
{
    scene = CAssetScene();
    CAssetMesh mesh;
    CAssetSubMesh subMesh;
    BuildTube( subMesh, 0, -2.0f, 2.0f, 41, 0.2f, 4 );
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        const Float32 x = Coordinate( subMesh, v, 0 );
        UInt32 joint = 0;
        if ( x > 0.5f )
            joint = broken && x > 1.55f ? 0 : 1;
        else if ( x < -0.5f )
            joint = 2;
        SetInfluence( subMesh, v, 0, joint, 1.0f );
    }
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const char* const names[] = { "Center", "Arm_L", "Arm_R" };
    const Int32 parents[] = { -1, 0, 0 };
    const Float32 positions[] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f };
    AddSkeleton( scene, names, parents, positions, 3 );
}

void
LogResult( const char* what, const TAnalyzer::SResult& result )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRigQuality: " << what << ": " << result.vertexCount << " vertices, diagonal " << result.diagonal <<
               ", " << (UInt32) result.joints.size() << " joints, histogram 0:" << result.influenceHistogram[ 0 ] << " 1:" << result.influenceHistogram[ 1 ] <<
               " 2:" << result.influenceHistogram[ 2 ] << " 3:" << result.influenceHistogram[ 3 ] << " 4:" << result.influenceHistogram[ 4 ] << " >4:" << result.influenceHistogram[ 5 ] <<
               ", mirror matched " << result.mirrorMatchedFraction );
    for ( size_t f=0; f<result.findings.size(); ++f )
    {
        const TAnalyzer::SFinding& finding = result.findings[ f ];
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRigQuality:   " << finding.code << " (" << finding.severity << "): " << finding.vertexCount << " vertices in " <<
                   finding.regionCount << " regions, worst " << finding.worstValue << ", " << (UInt32) finding.bones.size() << " bones" );
        for ( size_t r=0; r<finding.regions.size() && r<5; ++r )
        {
            const TAnalyzer::SRegion& region = finding.regions[ r ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestRigQuality:     region of " << region.vertexCount << " vertices (mesh " << region.mesh << "/" << region.subMesh << "): " <<
                       region.relative << ", nearest bone " << region.nearestBone << " at " << region.distanceToNearestBone );
        }
    }
}

}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityWorm( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: a worm whose tail no bone weights: the tail is one unweighted region at the top end along +Y, half the length, nearest the bone Mid; "
                           "its tip is further than 0.06 of the bounds diagonal from every bone; the histogram counts the vertices without influence; a scene without skin is refused" )
    try
    {
        CAssetScene scene;
        BuildWorm( scene );
        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
        LogResult( "worm", result );
        ASSERT_TRUE( 1 == result.skinnedMeshCount && 2 == result.joints.size() && "Mid" == result.joints[ 1 ].name && "Root" == result.joints[ 1 ].parent );
        ASSERT_TRUE( result.joints[ 0 ].weightedVertices > 0 && result.joints[ 1 ].weightedVertices > 0 );

        const TAnalyzer::SFinding* unweighted = result.FindFinding( TAnalyzer::CHECK_UNWEIGHTED );
        ASSERT_TRUE( GUCEF_NULL != unweighted && "unweighted" == unweighted->code && "error" == unweighted->severity );
        ASSERT_TRUE( 1 == unweighted->regionCount && 1 == unweighted->regions.size() );
        const TAnalyzer::SRegion& tail = unweighted->regions[ 0 ];
        ASSERT_TRUE( tail.vertexCount == unweighted->vertexCount && tail.vertexCount == result.influenceHistogram[ 0 ] );
        ASSERT_TRUE( "Mid" == tail.nearestBone );
        ASSERT_TRUE( 0 == tail.relative.HasSubstr( "top end along +Y", true ) );
        ASSERT_TRUE( tail.relative.HasSubstr( "50 %", true ) > 0 || tail.relative.HasSubstr( "51 %", true ) > 0 );
        ASSERT_TRUE( tail.boundsMax[ 1 ] > 3.99 && tail.boundsMin[ 1 ] > 1.9 && tail.farPoint[ 1 ] > 3.99 );

        const TAnalyzer::SFinding* far = result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
        ASSERT_TRUE( GUCEF_NULL != far && 1 == far->regionCount && far->vertexCount < tail.vertexCount );
        ASSERT_TRUE( far->regions[ 0 ].boundsMin[ 1 ] > 2.05 && far->worstValue > 1.9 && far->worstValue < 2.1 );
        ASSERT_TRUE( GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_INFLUENCES ) && GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_NOT_NORMALISED ) );
        ASSERT_TRUE( GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_ZERO_LENGTH_BONE ) );

        // only the checks asked for
        TAnalyzer::SSettings onlyFar;
        onlyFar.checks = TAnalyzer::CHECK_FAR_FROM_BONE;
        ASSERT_TRUE( analyzer.Analyze( scene, onlyFar, result ) && 1 == result.findings.size() && TAnalyzer::CHECK_FAR_FROM_BONE == result.findings[ 0 ].check );
        // a larger limit: the tip is close enough
        onlyFar.farFromBoneRelative = 0.6;
        ASSERT_TRUE( analyzer.Analyze( scene, onlyFar, result ) && result.findings.empty() );

        TAnalyzer::ECheck check;
        ASSERT_TRUE( TAnalyzer::ParseCheckCode( "far-from-bone", check ) && TAnalyzer::CHECK_FAR_FROM_BONE == check );
        ASSERT_FALSE( TAnalyzer::ParseCheckCode( "invented", check ) );

        CAssetScene empty;
        ASSERT_FALSE( analyzer.Analyze( empty, TAnalyzer::SSettings(), result ) );
        ASSERT_TRUE( !result.problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityWeights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: six influences on the bottom ring are over the limit of 4 (not with a limit of 6), weights that sum to 0.8 are not normalised, "
                           "a joint at the place of its parent is a zero-length bone; each finding has its own region" )
    try
    {
        CAssetScene scene;
        BuildWorm( scene );
        CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        // more influences: six per vertex, the bottom ring spread over them
        CAssetSubMesh wide = subMesh;
        wide.influencesPerVertex = 6;
        wide.joints.assign( (size_t) wide.GetVertexCount() * 6, 0 );
        wide.weights.assign( (size_t) wide.GetVertexCount() * 6, 0.0f );
        for ( UInt32 v=0; v<wide.GetVertexCount(); ++v )
        {
            for ( UInt32 i=0; i<4; ++i )
            {
                wide.joints[ (size_t) v * 6 + i ] = subMesh.joints[ (size_t) v * 4 + i ];
                wide.weights[ (size_t) v * 6 + i ] = subMesh.weights[ (size_t) v * 4 + i ];
            }
            const Float32 y = Coordinate( wide, v, 1 );
            if ( y < 0.05f )
            {
                for ( UInt32 i=0; i<6; ++i )
                    SetInfluence( wide, v, i, i % 2, 1.0f / 6.0f );
            }
            else if ( y > 1.45f && y < 1.55f )
            {
                SetInfluence( wide, v, 0, 1, 0.8f );
            }
        }
        subMesh = wide;
        // a joint at the place of Mid
        const char* const extra = "Twin";
        CAssetNode twin;
        twin.name = extra;
        twin.parent = 2;
        scene.nodes.push_back( twin );
        scene.nodes[ 2 ].children.push_back( (UInt32) scene.nodes.size() - 1 );
        scene.skins[ 0 ].joints.push_back( (UInt32) scene.nodes.size() - 1 );
        scene.skins[ 0 ].inverseBindMatrices.push_back( scene.GetWorldMatrix( (UInt32) scene.nodes.size() - 1 ).Inverse() );

        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
        LogResult( "weights", result );
        const TAnalyzer::SFinding* over = result.FindFinding( TAnalyzer::CHECK_INFLUENCES );
        ASSERT_TRUE( GUCEF_NULL != over && 1 == over->regionCount && 17 == over->vertexCount && 6.0 == over->worstValue );
        ASSERT_TRUE( 0 == over->regions[ 0 ].relative.HasSubstr( "bottom end along -Y", true ) );
        ASSERT_TRUE( 17 == result.influenceHistogram[ 5 ] );
        const TAnalyzer::SFinding* normalised = result.FindFinding( TAnalyzer::CHECK_NOT_NORMALISED );
        ASSERT_TRUE( GUCEF_NULL != normalised && 16 == normalised->vertexCount && 1 == normalised->regionCount && fabs( normalised->worstValue - 0.2 ) < 1e-3 );
        const TAnalyzer::SFinding* zero = result.FindFinding( TAnalyzer::CHECK_ZERO_LENGTH_BONE );
        ASSERT_TRUE( GUCEF_NULL != zero && 1 == zero->bones.size() && "Twin" == zero->bones[ 0 ] && zero->regions.empty() );

        TAnalyzer::SSettings six;
        six.maxInfluences = 6;
        ASSERT_TRUE( analyzer.Analyze( scene, six, result ) && GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_INFLUENCES ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityMirror( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: weights that mirror Arm_L onto Arm_R are symmetric; the end of the left arm on Center is an asymmetry region at the left end along +X; "
                           "another axis checks about that axis; a model that is not symmetric about the plane is not checked" )
    try
    {
        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        CAssetScene scene;
        BuildArms( scene, false );
        ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
        LogResult( "arms", result );
        ASSERT_TRUE( result.mirrorMatchedFraction > 0.99 && GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_ASYMMETRY ) );

        BuildArms( scene, true );
        ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
        LogResult( "broken arms", result );
        const TAnalyzer::SFinding* asymmetry = result.FindFinding( TAnalyzer::CHECK_ASYMMETRY );
        ASSERT_TRUE( GUCEF_NULL != asymmetry && 1 == asymmetry->regionCount && asymmetry->worstValue > 0.99 );
        ASSERT_TRUE( 0 == asymmetry->regions[ 0 ].relative.HasSubstr( "left end along +X", true ) );
        ASSERT_TRUE( asymmetry->regions[ 0 ].boundsMin[ 0 ] > 1.5 );

        // about y the tube is symmetric too, but its weights are: nothing differs
        TAnalyzer::SSettings aboutY;
        aboutY.mirrorAxis = 1;
        aboutY.checks = TAnalyzer::CHECK_ASYMMETRY;
        BuildArms( scene, false );
        ASSERT_TRUE( analyzer.Analyze( scene, aboutY, result ) && result.findings.empty() );
        // the worm is symmetric in shape about the middle of y, not in its weights: the top half differs from the bottom half
        BuildWorm( scene );
        ASSERT_TRUE( analyzer.Analyze( scene, aboutY, result ) && 1 == result.findings.size() );
        ASSERT_TRUE( 0 == result.findings[ 0 ].regions[ 0 ].relative.HasSubstr( "top end along +Y", true ) );
        // a sheared worm is not symmetric about x: not checked
        CAssetSubMesh& sheared = scene.meshes[ 0 ].subMeshes[ 0 ];
        for ( UInt32 v=0; v<sheared.GetVertexCount(); ++v )
            sheared.positions[ (size_t) v * 3 ] += 0.3f * sheared.positions[ (size_t) v * 3 + 1 ];
        TAnalyzer::SSettings aboutX;
        aboutX.checks = TAnalyzer::CHECK_ASYMMETRY;
        ASSERT_TRUE( analyzer.Analyze( scene, aboutX, result ) && result.findings.empty() && result.mirrorMatchedFraction < 0.5 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityDeformation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: bending Mid of the worm by 45 degrees leaves the unweighted tail where it was while its bone moves: a static region at the top end, "
                           "nearest Mid, and the edges at its border stretch; bending a weighted bone of the arms finds no static region; an unknown joint is refused" )
    try
    {
        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        CAssetScene scene;
        BuildWorm( scene );
        TAnalyzer::TJointTurnVector turns( 1 );
        turns[ 0 ].joint = "Mid";
        turns[ 0 ].axis[ 0 ] = 0.0;
        turns[ 0 ].axis[ 2 ] = 1.0;
        turns[ 0 ].degrees = 45.0;
        Float64 maxMovement = 0.0;
        ASSERT_TRUE( analyzer.AnalyzeDeformation( scene, turns, TAnalyzer::SDeformationSettings(), result, maxMovement ) );
        LogResult( "worm bent", result );
        ASSERT_TRUE( maxMovement > 0.5 );
        const TAnalyzer::SFinding* still = result.FindFinding( TAnalyzer::CHECK_STATIC_UNDER_MOTION );
        ASSERT_TRUE( GUCEF_NULL != still && still->regionCount >= 1 && "Mid" == still->regions[ 0 ].nearestBone );
        ASSERT_TRUE( 0 == still->regions[ 0 ].relative.HasSubstr( "top end along +Y", true ) );
        ASSERT_TRUE( GUCEF_NULL != result.FindFinding( TAnalyzer::CHECK_STRETCH ) );

        BuildArms( scene, false );
        turns[ 0 ].joint = "Arm_L";
        ASSERT_TRUE( analyzer.AnalyzeDeformation( scene, turns, TAnalyzer::SDeformationSettings(), result, maxMovement ) );
        ASSERT_TRUE( GUCEF_NULL == result.FindFinding( TAnalyzer::CHECK_STATIC_UNDER_MOTION ) );

        turns[ 0 ].joint = "NoSuchJoint";
        ASSERT_FALSE( analyzer.AnalyzeDeformation( scene, turns, TAnalyzer::SDeformationSettings(), result, maxMovement ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  A thick body along +Y from 0 to 2 of radius 0.6 with bones Hips (y 0), Chest (y 1) and Neck (y 2), all of it on Chest,
 *  with a plate of armour on the front that stands 0.25 further out. With 'appendage' a thin feeler of radius 0.05 sticks
 *  out along +X at y 1, from the surface to x 2, without a bone of its own
 */
void
BuildArmouredBody( CAssetScene& scene, bool appendage )
{
    scene = CAssetScene();
    CAssetMesh mesh;
    CAssetSubMesh body;
    BuildTube( body, 1, 0.0f, 2.0f, 41, 0.6f, 4 );
    for ( UInt32 v=0; v<body.GetVertexCount(); ++v )
    {
        SetInfluence( body, v, 0, 1, 1.0f );
        const Float32 y = Coordinate( body, v, 1 ), z = Coordinate( body, v, 2 );
        if ( z > 0.4f && y > 0.7f && y < 1.3f )
        {
            const Float32 x = Coordinate( body, v, 0 );
            const Float32 scale = 0.85f / sqrtf( x * x + z * z );
            body.positions[ (size_t) v * 3 ] = x * scale;
            body.positions[ (size_t) v * 3 + 2 ] = z * scale;
        }
    }
    mesh.subMeshes.push_back( body );
    if ( appendage )
    {
        CAssetSubMesh feeler;
        BuildTube( feeler, 0, 0.6f, 2.0f, 29, 0.05f, 4 );
        for ( UInt32 v=0; v<feeler.GetVertexCount(); ++v )
        {
            feeler.positions[ (size_t) v * 3 + 1 ] += 1.0f;
            SetInfluence( feeler, v, 0, 1, 1.0f );
        }
        mesh.subMeshes.push_back( feeler );
    }
    scene.meshes.push_back( mesh );
    const char* const names[] = { "Hips", "Chest", "Neck" };
    const Int32 parents[] = { -1, 0, 1 };
    const Float32 positions[] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    AddSkeleton( scene, names, parents, positions, 3 );
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityFarFromBoneThickness( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: far-from-bone is judged by the thickness of the body around a bone: a thick body with an armour plate has no finding, "
                           "although the plate is further from the bones than the fraction of the bounds diagonal; a thin appendage without a bone is found; the finding is a notice" )
    try
    {
        CAssetScene scene;
        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        TAnalyzer::SSettings settings;
        settings.checks = TAnalyzer::CHECK_FAR_FROM_BONE;
        settings.farFromBoneRelative = 0.2;     // of a diagonal near 3: less than the radius of the body

        BuildArmouredBody( scene, false );
        TAnalyzer::SSettings distanceOnly = settings;
        distanceOnly.farFromBoneThickness = 0.0;
        ASSERT_TRUE( analyzer.Analyze( scene, distanceOnly, result ) );
        LogResult( "armoured body, distance alone", result );
        ASSERT_TRUE( GUCEF_NULL != result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE ) );
        ASSERT_TRUE( analyzer.Analyze( scene, settings, result ) );
        LogResult( "armoured body", result );
        ASSERT_TRUE( result.findings.empty() );

        BuildArmouredBody( scene, true );
        ASSERT_TRUE( analyzer.Analyze( scene, settings, result ) );
        LogResult( "armoured body with a feeler", result );
        const TAnalyzer::SFinding* far = result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
        ASSERT_TRUE( GUCEF_NULL != far && "info" == far->severity && 1 == far->regionCount );
        const TAnalyzer::SRegion& feeler = far->regions[ 0 ];
        ASSERT_TRUE( 1 == feeler.subMesh && feeler.boundsMin[ 0 ] > 1.0 && feeler.boundsMax[ 0 ] > 1.99 );
        ASSERT_TRUE( feeler.thickness > 0.5 && feeler.thickness < 0.7 );

        // with the default floor too: the body is within reach, the end of the feeler is not
        TAnalyzer::SSettings defaults;
        defaults.checks = TAnalyzer::CHECK_FAR_FROM_BONE;
        ASSERT_TRUE( analyzer.Analyze( scene, defaults, result ) );
        far = result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
        ASSERT_TRUE( GUCEF_NULL != far && 1 == far->regionCount && 1 == far->regions[ 0 ].subMesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualitySurfacePoints( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: surface points of the skinned meshes: the extremities name the end of an appendage first and the ends of the body, "
                           "the furthest point in a direction and the nearest point of a place" )
    try
    {
        CAssetScene scene;
        BuildArmouredBody( scene, true );
        TAnalyzer analyzer;
        TAnalyzer::TSurfacePointVector points;
        Float64 boundsMin[ 3 ], boundsMax[ 3 ];
        CORE::CString problem;
        ASSERT_TRUE( analyzer.FindExtremities( scene, 6, points, boundsMin, boundsMax, problem ) && 6 == points.size() );
        ASSERT_TRUE( boundsMax[ 0 ] > 1.99 && boundsMin[ 0 ] < -0.59 && boundsMax[ 1 ] > 1.99 && boundsMin[ 1 ] < 0.01 );
        // the feeler leaves the body where the bones Hips and Chest meet
        ASSERT_TRUE( points[ 0 ].point[ 0 ] > 1.99 && ( "Chest" == points[ 0 ].nearestBone || "Hips" == points[ 0 ].nearestBone ) && points[ 0 ].distanceToNearestBone > 1.9 );
        ASSERT_TRUE( 0 == points[ 0 ].relative.HasSubstr( "left end along +X", true ) && points[ 0 ].relative.HasChar( '%' ) < 0 );
        bool top = false, bottom = false;
        for ( size_t i=1; i<points.size(); ++i )
        {
            top = top || points[ i ].point[ 1 ] > 1.99;
            bottom = bottom || points[ i ].point[ 1 ] < 0.01;
        }
        ASSERT_TRUE( top && bottom );

        TAnalyzer::SSurfacePoint point;
        const Float64 right[ 3 ] = { -1.0, 0.0, 0.0 };
        ASSERT_TRUE( analyzer.FindFurthest( scene, right, point, problem ) && fabs( point.point[ 0 ] + 0.6 ) < 0.01 );
        const Float64 near[ 3 ] = { 3.0, 1.0, 0.0 };
        ASSERT_TRUE( analyzer.FindNearest( scene, near, point, problem ) && point.point[ 0 ] > 1.99 );
        const Float64 none[ 3 ] = { 0.0, 0.0, 0.0 };
        ASSERT_FALSE( analyzer.FindFurthest( scene, none, point, problem ) );

        CAssetScene empty;
        ASSERT_FALSE( analyzer.FindExtremities( empty, 6, points, boundsMin, boundsMax, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Takes the named joints out of the first skin: their weights go to the nearest joint above them that stays */
bool
RemoveJoints( CAssetScene& scene, const CORE::CString::StringVector& names )
{
    if ( scene.skins.empty() )
        return false;
    CAssetSkin& skin = scene.skins[ 0 ];
    CORE::CString::StringSet removed;
    for ( size_t i=0; i<names.size(); ++i )
        removed.insert( names[ i ] );
    GUCEF::vector< Int32 > newIndex( skin.joints.size(), -1 );
    CAssetSkin kept = skin;
    kept.joints.clear();
    kept.inverseBindMatrices.clear();
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        if ( removed.end() != removed.find( scene.nodes[ skin.joints[ j ] ].name ) )
            continue;
        newIndex[ j ] = (Int32) kept.joints.size();
        kept.joints.push_back( skin.joints[ j ] );
        kept.inverseBindMatrices.push_back( skin.inverseBindMatrices[ j ] );
    }
    if ( kept.joints.size() + names.size() != skin.joints.size() )
        return false;
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        Int32 node = (Int32) skin.joints[ j ];
        while ( newIndex[ j ] < 0 && node >= 0 )
        {
            node = scene.nodes[ node ].parent;
            for ( size_t k=0; k<skin.joints.size(); ++k )
                if ( (Int32) skin.joints[ k ] == node && newIndex[ k ] >= 0 )
                    newIndex[ j ] = newIndex[ k ];
        }
        if ( newIndex[ j ] < 0 )
            newIndex[ j ] = 0;
    }
    for ( size_t m=0; m<scene.meshes.size(); ++m )
        for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
        {
            CAssetSubMesh& subMesh = scene.meshes[ m ].subMeshes[ s ];
            for ( size_t i=0; i<subMesh.joints.size(); ++i )
                if ( subMesh.joints[ i ] < newIndex.size() )
                    subMesh.joints[ i ] = newIndex[ subMesh.joints[ i ] ];
        }
    skin = kept;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestRigQualityRealModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigQuality: a real rigged model of the disk (GUCEF_TEST_RIGQUALITY_MODEL), imported with the glTF importer plugin (GUCEF_TEST_RIGQUALITY_PLUGIN) and normalised, "
                           "is analysed; its findings are logged. By the distance alone vertices of a thick body are far from every bone, by the thickness of the body fewer are; "
                           "with GUCEF_TEST_RIGQUALITY_NOFAR set none are. With the joints of GUCEF_TEST_RIGQUALITY_UNCOVER (comma separated) taken out of the skin the uncovered part is found" )
    const CORE::CString modelPath = CORE::GetEnv( "GUCEF_TEST_RIGQUALITY_MODEL" );
    const CORE::CString pluginPath = CORE::GetEnv( "GUCEF_TEST_RIGQUALITY_PLUGIN" );
    const char* const pluginGroup = "RigQualityRealModel";
    bool pluginLoaded = false;
    bool exporterRemoved = false;
    CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    try
    {
        if ( modelPath.IsNULLOrEmpty() || pluginPath.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_RIGQUALITY_MODEL and GUCEF_TEST_RIGQUALITY_PLUGIN are not set" );
        ASSERT_TRUE( CORE::FileExists( modelPath ) );
        // the exporter of the tests has the name of the one of the plugin
        plugins.UnregisterExporter( "gltf" );
        exporterRemoved = true;
        pluginLoaded = CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( pluginPath, pluginGroup, true );
        ASSERT_TRUE( pluginLoaded );
        TAssetImporterPtr importer;
        ASSERT_TRUE( plugins.TryGetImporter( "gltf", importer ) );

        const CORE::CString folder = CORE::StripFilename( modelPath );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( "RigQualityModel", folder, VFS::CVFS::FileSystemArchiveTypeName, "rigqualitymodel", false, false, folder ) );
        const CORE::CString vfsPath = "rigqualitymodel/" + CORE::ExtractFilename( modelPath );
        CAssetPackContext context;
        CAssetScene scene;
        CConversionReport report;
        const bool imported = importer->Import( vfsPath, context, scene, report );
        vfs.UnmountArchiveByName( "RigQualityModel" );
        ASSERT_TRUE( imported );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        TAnalyzer analyzer;
        TAnalyzer::SResult result;
        ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
        LogResult( CORE::ExtractFilename( modelPath ).C_String(), result );
        TAnalyzer::SSettings absolute;
        absolute.checks = TAnalyzer::CHECK_FAR_FROM_BONE;
        absolute.farFromBoneRelative = 0.15 / result.diagonal;
        TAnalyzer::SResult absoluteResult;
        ASSERT_TRUE( analyzer.Analyze( scene, absolute, absoluteResult ) );
        LogResult( "far from every bone by more than 0.15", absoluteResult );
        const TAnalyzer::SFinding* far = result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
        const UInt32 farCount = GUCEF_NULL == far ? 0 : far->vertexCount;
        TAnalyzer::SSettings distanceOnly;
        distanceOnly.checks = TAnalyzer::CHECK_FAR_FROM_BONE;
        distanceOnly.farFromBoneThickness = 0.0;
        TAnalyzer::SResult distanceResult;
        ASSERT_TRUE( analyzer.Analyze( scene, distanceOnly, distanceResult ) );
        const TAnalyzer::SFinding* byDistance = distanceResult.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
        const UInt32 distanceCount = GUCEF_NULL == byDistance ? 0 : byDistance->vertexCount;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAssetConverterRigQuality: far-from-bone vertices by the distance alone " << distanceCount << ", with the thickness of the body " << farCount );
        ASSERT_TRUE( distanceCount > 0 && farCount <= distanceCount );
        if ( !CORE::GetEnv( "GUCEF_TEST_RIGQUALITY_NOFAR" ).IsNULLOrEmpty() )
            ASSERT_TRUE( 0 == farCount );

        const CORE::CString uncover = CORE::GetEnv( "GUCEF_TEST_RIGQUALITY_UNCOVER" );
        if ( !uncover.IsNULLOrEmpty() )
        {
            ASSERT_TRUE( RemoveJoints( scene, uncover.ParseElements( ',', false ) ) );
            ASSERT_TRUE( analyzer.Analyze( scene, TAnalyzer::SSettings(), result ) );
            LogResult( "joints taken out", result );
            const TAnalyzer::SFinding* uncovered = result.FindFinding( TAnalyzer::CHECK_FAR_FROM_BONE );
            ASSERT_TRUE( GUCEF_NULL != uncovered && uncovered->vertexCount > farCount );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( pluginLoaded )
        CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( pluginGroup );
    if ( exporterRemoved )
    {
        plugins.UnregisterExporter( "gltf" );
        plugins.RegisterExporter( TAssetExporterPtr( GUCEF_NEW CStubExporter() ) );
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetConverterRigQualityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RigQuality" );

    TestRigQualityWorm();
    TestRigQualityWeights();
    TestRigQualityMirror();
    TestRigQualityDeformation();
    TestRigQualityFarFromBoneThickness();
    TestRigQualitySurfacePoints();
    TestRigQualityRealModel();
}

/*-------------------------------------------------------------------------*/
