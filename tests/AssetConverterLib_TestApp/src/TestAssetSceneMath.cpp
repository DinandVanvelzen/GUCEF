/*
 *  AssetConverterLib_TestApp: tests of the scene math and the animation samplers that the cookers use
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#include "AssetConverterLib_CWeightChannelSampler.h"
#define ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#endif /* ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H ? */

#include "TestAssetSceneMath.h"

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

bool
IsClose( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{GUCEF_TRACE;

    return fabsf( a - b ) <= tolerance;
}

bool
IsClose( const MATH::TFloat32Vector3D& a, Float32 x, Float32 y, Float32 z, Float32 tolerance = 1.0e-5f )
{GUCEF_TRACE;

    return IsClose( a.x, x, tolerance ) && IsClose( a.y, y, tolerance ) && IsClose( a.z, z, tolerance );
}

/** A turn about the Z axis */
MATH::TFloat32Quaternion
TurnZ( Float32 degrees )
{GUCEF_TRACE;

    const Float32 half = degrees * 3.14159265f / 360.0f;
    return MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, sinf( half ), cosf( half ) );
}

MATH::TFloat32Transform3D
MakeTransform( Float32 x, Float32 y, Float32 z, const MATH::TFloat32Quaternion& rotation, Float32 sx, Float32 sy, Float32 sz )
{GUCEF_TRACE;

    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Vector3D( x, y, z );
    transform.rotation = rotation;
    transform.scale = MATH::TFloat32Vector3D( sx, sy, sz );
    return transform;
}

/** The largest difference of two matrices */
Float32
GetDifference( const MATH::TFloat32Matrix4D& a, const MATH::TFloat32Matrix4D& b )
{GUCEF_TRACE;

    Float32 difference = 0.0f;
    for ( UInt32 r=0; r<4; ++r )
        for ( UInt32 c=0; c<4; ++c )
            difference = std::max( difference, fabsf( a( r, c ) - b( r, c ) ) );
    return difference;
}

/** Whether the rotation is a proper one of unit length */
bool
IsUnit( const MATH::TFloat32Quaternion& q )
{GUCEF_TRACE;

    return IsClose( q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w, 1.0f );
}

void
AddKey( CAssetAnimationChannel& channel, Float32 time, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    channel.times.push_back( time );
    channel.values.insert( channel.values.end(), values, values + count );
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformAssetSceneMathTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SceneMath" );

    GUCEF_TESTFW_TESTCASE( "CSceneMath: a transform and the parts of its matrix are the same, also when it mirrors" )
    try
    {
        const MATH::TFloat32Transform3D transform = MakeTransform( 1.0f, -2.0f, 3.0f, TurnZ( 50.0f ), 2.0f, 0.5f, 3.0f );
        const MATH::TFloat32Transform3D parts = CSceneMath::Decompose( CSceneMath::ToMatrix( transform ) );
        ASSERT_TRUE( CSceneMath::IsNear( transform, parts ) );

        const MATH::TFloat32Transform3D mirror = MakeTransform( 0.0f, 0.0f, 0.0f, TurnZ( 50.0f ), -2.0f, 0.5f, 3.0f );
        const MATH::TFloat32Matrix4D matrix = CSceneMath::ToMatrix( mirror );
        const MATH::TFloat32Transform3D mirrored = CSceneMath::Decompose( matrix );
        ASSERT_TRUE( mirrored.scale.x < 0.0f && mirrored.scale.y < 0.0f && mirrored.scale.z < 0.0f );
        ASSERT_TRUE( GetDifference( matrix, CSceneMath::ToMatrix( mirrored ) ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: the rotation of a sheared matrix keeps the direction of its first axis and the plane of its first two" )
    try
    {
        // the X axis is turned by 30 degrees, the Y axis leans towards it and the Z axis towards both
        const Float32 c = cosf( 3.14159265f / 6.0f );
        const Float32 s = sinf( 3.14159265f / 6.0f );
        MATH::TFloat32Matrix4D matrix;
        matrix( 0, 0 ) = c;    matrix( 0, 1 ) = -s + 0.4f * c;    matrix( 0, 2 ) = 0.3f;
        matrix( 1, 0 ) = s;    matrix( 1, 1 ) = c + 0.4f * s;     matrix( 1, 2 ) = 0.2f;
        matrix( 2, 0 ) = 0.0f; matrix( 2, 1 ) = 0.0f;             matrix( 2, 2 ) = 1.0f;
        const MATH::TFloat32Transform3D parts = CSceneMath::Decompose( matrix );
        ASSERT_TRUE( IsUnit( parts.rotation ) );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( parts.rotation, TurnZ( 30.0f ) ) < 0.01f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: an axis without extent gets the scale 0 and a valid rotation" )
    try
    {
        for ( UInt32 axis=0; axis<3; ++axis )
        {
            const MATH::TFloat32Transform3D flat = MakeTransform( 1.0f, 2.0f, 3.0f, TurnZ( 25.0f ), 0 == axis ? 0.0f : 2.0f, 1 == axis ? 0.0f : 2.0f, 2 == axis ? 0.0f : 2.0f );
            const MATH::TFloat32Transform3D parts = CSceneMath::Decompose( CSceneMath::ToMatrix( flat ) );
            ASSERT_TRUE( IsClose( parts.scale, flat.scale.x, flat.scale.y, flat.scale.z ) );
            ASSERT_TRUE( IsUnit( parts.rotation ) && CSceneMath::GetDegreesApart( parts.rotation, flat.rotation ) < 0.05f );
        }
        const MATH::TFloat32Transform3D point = CSceneMath::Decompose( CSceneMath::ToMatrix( MakeTransform( 1.0f, 2.0f, 3.0f, TurnZ( 25.0f ), 0.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( IsUnit( point.rotation ) && IsClose( point.scale, 0.0f, 0.0f, 0.0f ) && IsClose( point.position, 1.0f, 2.0f, 3.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: a matrix times its inverse is the identity and the product applies the second matrix first" )
    try
    {
        const MATH::TFloat32Matrix4D a = CSceneMath::ToMatrix( MakeTransform( 1.0f, 2.0f, 3.0f, TurnZ( 90.0f ), 1.0f, 1.0f, 1.0f ) );
        const MATH::TFloat32Matrix4D b = CSceneMath::ToMatrix( MakeTransform( 5.0f, 0.0f, 0.0f, TurnZ( 0.0f ), 2.0f, 2.0f, 2.0f ) );
        const MATH::TFloat32Matrix4D product = CSceneMath::Multiply( a, b );
        ASSERT_TRUE( IsClose( product( 0, 3 ), 1.0f ) && IsClose( product( 1, 3 ), 7.0f ) && IsClose( product( 2, 3 ), 3.0f ) );
        ASSERT_TRUE( GetDifference( CSceneMath::Multiply( product, CSceneMath::Inverse( product ) ), MATH::TFloat32Matrix4D() ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: the world transform of a node holds those of its parents" )
    try
    {
        CAssetScene scene;
        const UInt32 parent = scene.AddNode( "Parent" );
        const UInt32 child = scene.AddNode( "Child", (Int32) parent );
        scene.m_nodes[ parent ].transform = MakeTransform( 0.0f, 1.0f, 0.0f, TurnZ( 90.0f ), 2.0f, 2.0f, 2.0f );
        scene.m_nodes[ child ].transform = MakeTransform( 1.0f, 0.0f, 0.0f, TurnZ( 0.0f ), 1.0f, 1.0f, 1.0f );
        const MATH::TFloat32Transform3D world = CSceneMath::Decompose( CSceneMath::GetWorld( scene, (Int32) child ) );
        ASSERT_TRUE( IsClose( world.position, 0.0f, 3.0f, 0.0f ) && IsClose( world.scale, 2.0f, 2.0f, 2.0f ) );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( world.rotation, TurnZ( 90.0f ) ) < 0.01f );
        ASSERT_TRUE( 0.0f == GetDifference( CSceneMath::GetWorld( scene, -1 ), MATH::TFloat32Matrix4D() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: the offset of a pose applies on top of the rest transform" )
    try
    {
        const MATH::TFloat32Transform3D rest = MakeTransform( 1.0f, 1.0f, 1.0f, TurnZ( 20.0f ), 2.0f, 0.0f, 1.0f );
        const MATH::TFloat32Transform3D pose = MakeTransform( 2.0f, 0.0f, 1.0f, TurnZ( 65.0f ), 3.0f, 5.0f, 1.0f );
        const MATH::TFloat32Transform3D offset = CSceneMath::GetOffset( rest, pose );
        ASSERT_TRUE( IsClose( offset.position, 1.0f, -1.0f, 0.0f ) );
        ASSERT_TRUE( IsClose( offset.scale, 1.5f, 1.0f, 1.0f ) );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( CSceneMath::MultiplyRotations( rest.rotation, offset.rotation ), pose.rotation ) < 0.01f );
        ASSERT_TRUE( CSceneMath::IsIdentity( CSceneMath::GetOffset( pose, pose ) ) );
        ASSERT_FALSE( CSceneMath::IsIdentity( offset ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSceneMath: rotations interpolate at a constant speed along the shorter arc" )
    try
    {
        const MATH::TFloat32Quaternion from = TurnZ( 10.0f );
        const MATH::TFloat32Quaternion to = TurnZ( 110.0f );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( CSceneMath::Slerp( from, to, 0.25f ), TurnZ( 35.0f ) ) < 0.01f );
        const MATH::TFloat32Quaternion negated = MATH::TFloat32Quaternion::FromXYZW( -to.x, -to.y, -to.z, -to.w );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( CSceneMath::Slerp( from, negated, 0.25f ), TurnZ( 35.0f ) ) < 0.01f );
        ASSERT_TRUE( IsClose( CSceneMath::GetDegreesApart( from, to ), 100.0f, 0.01f ) && CSceneMath::GetDegreesApart( to, negated ) < 0.01f );
        ASSERT_TRUE( IsUnit( CSceneMath::Slerp( from, TurnZ( 10.01f ), 0.5f ) ) );
        const MATH::TFloat32Quaternion zero = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f );
        ASSERT_TRUE( IsUnit( CSceneMath::NormalizeRotation( zero ) ) && 0.0f == CSceneMath::InverseRotation( zero ).w );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CNodeAnimationSampler: linear keys interpolate, step keys hold and a path without a channel keeps the rest value" )
    try
    {
        CAssetScene scene;
        const UInt32 node = scene.AddNode( "Node" );
        scene.m_nodes[ node ].transform = MakeTransform( 0.0f, 0.0f, 0.0f, TurnZ( 0.0f ), 1.0f, 2.0f, 3.0f );
        CAssetAnimation clip;
        CAssetAnimationChannel move;
        move.targetNode = node;
        move.path = ANIMATIONPATH_TRANSLATION;
        const Float32 positions[ 2 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 4.0f, 2.0f, 0.0f } };
        AddKey( move, 0.0f, positions[ 0 ], 3 );
        AddKey( move, 2.0f, positions[ 1 ], 3 );
        CAssetAnimationChannel turn;
        turn.targetNode = node;
        turn.path = ANIMATIONPATH_ROTATION;
        turn.interpolation = ANIMATIONINTERPOLATION_STEP;
        const MATH::TFloat32Quaternion quarter = TurnZ( 90.0f );
        const Float32 rotations[ 2 ][ 4 ] = { { 0.0f, 0.0f, 0.0f, 1.0f }, { quarter.x, quarter.y, quarter.z, quarter.w } };
        AddKey( turn, 0.5f, rotations[ 0 ], 4 );
        AddKey( turn, 1.5f, rotations[ 1 ], 4 );
        clip.channels.push_back( move );
        clip.channels.push_back( turn );

        const CNodeAnimationSampler sampler( scene, clip, node );
        ASSERT_TRUE( sampler.IsAnimated() && sampler.HasStepKeys() );
        CNodeAnimationSampler::TFloatVector times;
        sampler.GetKeyTimes( times );
        ASSERT_TRUE( 4 == times.size() && IsClose( times[ 0 ], 0.0f ) && IsClose( times[ 1 ], 0.5f ) && IsClose( times[ 2 ], 1.5f ) && IsClose( times[ 3 ], 2.0f ) );
        ASSERT_TRUE( 0 == sampler.AddCurveTimes( times ) );
        const MATH::TFloat32Transform3D middle = sampler.Sample( 1.0f );
        ASSERT_TRUE( IsClose( middle.position, 2.0f, 1.0f, 0.0f ) && IsClose( middle.scale, 1.0f, 2.0f, 3.0f ) );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( middle.rotation, TurnZ( 0.0f ) ) < 0.01f );
        ASSERT_TRUE( CSceneMath::GetDegreesApart( sampler.Sample( 1.6f ).rotation, quarter ) < 0.01f );
        ASSERT_TRUE( IsClose( sampler.Sample( 9.0f ).position, 4.0f, 2.0f, 0.0f ) );

        const UInt32 still = scene.AddNode( "Still" );
        ASSERT_FALSE( CNodeAnimationSampler( scene, clip, still ).IsAnimated() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CNodeAnimationSampler: a cubic spline channel gets the times that linear playback needs" )
    try
    {
        CAssetScene scene;
        const UInt32 node = scene.AddNode( "Node" );
        CAssetAnimation clip;
        CAssetAnimationChannel move;
        move.targetNode = node;
        move.path = ANIMATIONPATH_TRANSLATION;
        move.interpolation = ANIMATIONINTERPOLATION_CUBICSPLINE;
        // flat tangents at both ends: the curve 3 t^2 - 2 t^3
        const Float32 first[ 9 ] = { 0, 0, 0,  0, 0, 0,  0, 0, 0 };
        const Float32 last[ 9 ] = { 0, 0, 0,  1, 0, 0,  0, 0, 0 };
        AddKey( move, 0.0f, first, 9 );
        AddKey( move, 1.0f, last, 9 );
        clip.channels.push_back( move );
        const CNodeAnimationSampler sampler( scene, clip, node );
        ASSERT_TRUE( IsClose( sampler.Sample( 0.25f ).position.x, 0.15625f ) );
        CNodeAnimationSampler::TFloatVector times;
        sampler.GetKeyTimes( times );
        ASSERT_TRUE( 2 == times.size() );
        const UInt32 added = sampler.AddCurveTimes( times );
        ASSERT_TRUE( added > 4 && times.size() == added + 2 );
        Float32 worst = 0.0f;
        for ( size_t t=1; t<times.size(); ++t )
        {
            ASSERT_TRUE( times[ t ] > times[ t-1 ] );
            const Float32 between = 0.5f * ( times[ t ] + times[ t-1 ] );
            worst = std::max( worst, fabsf( sampler.Sample( between ).position.x - 0.5f * ( sampler.Sample( times[ t ] ).position.x + sampler.Sample( times[ t-1 ] ).position.x ) ) );
        }
        ASSERT_TRUE( worst < 2.0e-4f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CWeightChannelSampler: weights interpolate, and step keys get a time that holds the value before the next key" )
    try
    {
        CAssetAnimationChannel channel;
        channel.path = ANIMATIONPATH_WEIGHTS;
        const Float32 keys[ 2 ][ 2 ] = { { 0.0f, 1.0f }, { 1.0f, 0.0f } };
        AddKey( channel, 0.0f, keys[ 0 ], 2 );
        AddKey( channel, 1.0f, keys[ 1 ], 2 );
        Float32 weights[ 2 ] = { -1.0f, -1.0f };
        CWeightChannelSampler::TFloatVector times;
        {
            const CWeightChannelSampler sampler( channel, 2 );
            sampler.Sample( 0.25f, weights );
            ASSERT_TRUE( IsClose( weights[ 0 ], 0.25f ) && IsClose( weights[ 1 ], 0.75f ) );
            sampler.GetPlaybackTimes( times );
            ASSERT_TRUE( 2 == times.size() );
        }
        channel.interpolation = ANIMATIONINTERPOLATION_STEP;
        const CWeightChannelSampler held( channel, 2 );
        held.GetPlaybackTimes( times );
        ASSERT_TRUE( 3 == times.size() && times[ 1 ] > 0.99f && times[ 1 ] < 1.0f );
        held.Sample( times[ 1 ], weights );
        ASSERT_TRUE( IsClose( weights[ 0 ], 0.0f ) && IsClose( weights[ 1 ], 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSurfaceDeviation: the distance of a surface from the vertices of another" )
    try
    {
        const Float32 quad[ 12 ] = { 0, 0, 0,  1, 0, 0,  1, 1, 0,  0, 1, 0 };
        const Float32 moved[ 12 ] = { 0, 0, 0.1f,  1, 0, 0.1f,  1, 1, 0.1f,  0, 1, 0.1f };
        const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        ASSERT_TRUE( IsClose( CSurfaceDeviation::Compute( quad, 4, quad, 4, indices, 6 ), 0.0f ) );
        ASSERT_TRUE( IsClose( CSurfaceDeviation::Compute( quad, 4, moved, 4, indices, 6 ), 0.1f ) );
        ASSERT_TRUE( CSurfaceDeviation::Compute( quad, 4, moved, 4, indices, 0 ) < 0.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSurfaceDeviation: a hole in a large face counts with its area, also when every vertex around it is still there" )
    try
    {
        // a square and a frame along its sides, a twentieth of a side wide: the frame has all vertices of the square
        const Float32 square[ 12 ] = { 0, 0, 0,  1, 0, 0,  1, 1, 0,  0, 1, 0 };
        const UInt32 squareIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        const Float32 frame[ 24 ] = { 0, 0, 0,  1, 0, 0,  1, 1, 0,  0, 1, 0,  0.05f, 0.05f, 0,  0.95f, 0.05f, 0,  0.95f, 0.95f, 0,  0.05f, 0.95f, 0 };
        const UInt32 frameIndices[ 24 ] = { 0, 1, 5, 0, 5, 4,  1, 2, 6, 1, 6, 5,  2, 3, 7, 2, 7, 6,  3, 0, 4, 3, 4, 7 };
        ASSERT_TRUE( IsClose( CSurfaceDeviation::Compute( square, 4, frame, 8, frameIndices, 24 ), 0.0f ) );

        // what is farther than 0.05 from the frame is a square of 0.8
        const Float32 missing = CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 6, frame, 8, frameIndices, 24, 0.05f );
        ASSERT_TRUE( missing > 0.60f && missing < 0.68f );
        const Float32 half = CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 6, square, 4, squareIndices, 3, 0.001f );
        ASSERT_TRUE( half > 0.45f && half < 0.51f );

        ASSERT_TRUE( 0.0f == CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 6, square, 4, squareIndices, 6, 0.01f ) );
        ASSERT_TRUE( CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 6, frame, 8, frameIndices, 0, 0.05f ) < 0.0f );
        ASSERT_TRUE( CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 0, frame, 8, frameIndices, 24, 0.05f ) < 0.0f );
        ASSERT_TRUE( CSurfaceDeviation::ComputeMissingPart( square, 4, squareIndices, 6, frame, 8, frameIndices, 24, 0.0f ) < 0.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
