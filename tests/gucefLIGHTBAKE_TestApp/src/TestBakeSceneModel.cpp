/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#include "TestSceneBuilders.h"
#include "TestBakeSceneModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;
using namespace SceneBuilders;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBakeSceneModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "BakeSceneModel" );

    GUCEF_TESTFW_TESTCASE( "BakeSceneModel: a material samples its albedo texture bilinearly with repeat addressing and reports the alpha mask" )
    try
    {
        // 2x1 texture: left texel opaque red, right texel transparent green
        const Float32 texels[ 8 ] = { 1.0f, 0.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f, 0.0f };
        CBakeMaterial material;
        material.SetAlbedoFactor( TVector3( 0.5f, 0.5f, 0.5f ) );
        ASSERT_FALSE( material.HasAlbedoTexture() );
        ASSERT_TRUE( IsNear( material.EvaluateAlbedo( 0.3f, 0.3f ).x, 0.5, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( material.EvaluateOpacity( 0.3f, 0.3f ), 1.0, 1.0e-6, 1.0e-6 ) );

        material.SetAlbedoTexture( 2, 1, texels );
        ASSERT_TRUE( material.HasAlbedoTexture() );
        ASSERT_TRUE( 2 == material.GetAlbedoTextureWidth() );
        ASSERT_TRUE( 1 == material.GetAlbedoTextureHeight() );

        // texel centres are at u = 0.25 and 0.75
        const TVector3 left = material.EvaluateAlbedo( 0.25f, 0.5f );
        ASSERT_TRUE( IsNear( left.x, 0.5, 1.0e-5, 1.0e-5 ) && IsNear( left.y, 0.0, 1.0e-5, 1.0e-5 ) );
        const TVector3 right = material.EvaluateAlbedo( 0.75f, 0.5f );
        ASSERT_TRUE( IsNear( right.x, 0.0, 1.0e-5, 1.0e-5 ) && IsNear( right.y, 0.5, 1.0e-5, 1.0e-5 ) );
        // halfway between the centres: the mean
        const TVector3 mid = material.EvaluateAlbedo( 0.5f, 0.5f );
        ASSERT_TRUE( IsNear( mid.x, 0.25, 1.0e-5, 1.0e-5 ) && IsNear( mid.y, 0.25, 1.0e-5, 1.0e-5 ) );
        // repeat addressing: u and u + 1 sample the same value
        ASSERT_TRUE( IsNear( material.EvaluateAlbedo( 1.25f, 0.5f ).x, left.x, 1.0e-5, 1.0e-5 ) );
        ASSERT_TRUE( IsNear( material.EvaluateAlbedo( -0.75f, 0.5f ).x, left.x, 1.0e-5, 1.0e-5 ) );

        ASSERT_TRUE( IsNear( material.EvaluateOpacity( 0.25f, 0.5f ), 1.0, 1.0e-5, 1.0e-5 ) );
        ASSERT_TRUE( IsNear( material.EvaluateOpacity( 0.75f, 0.5f ), 0.0, 1.0e-5, 1.0e-5 ) );

        // without the mask every point is opaque, with it the cutoff decides
        ASSERT_TRUE( material.IsOpaqueAt( 0.75f, 0.5f ) );
        material.SetIsAlphaMasked( true );
        material.SetAlphaCutoff( 0.5f );
        ASSERT_TRUE( material.IsOpaqueAt( 0.25f, 0.5f ) );
        ASSERT_FALSE( material.IsOpaqueAt( 0.75f, 0.5f ) );

        ASSERT_FALSE( material.IsEmissive() );
        material.SetEmission( TVector3( 0.0f, 2.0f, 0.0f ) );
        ASSERT_TRUE( material.IsEmissive() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakeSceneModel: lights deliver the analytic irradiance for directional, point, ranged and spot lights" )
    try
    {
        const TVector3 origin( 0.0f, 0.0f, 0.0f );
        TVector3 toLight;
        Float32 distance = 0.0f;
        TVector3 irradiance;

        CBakeLight directional;
        directional.SetType( LIGHTTYPE_DIRECTIONAL );
        directional.SetDirection( TVector3( 0.0f, -2.0f, 0.0f ) );
        directional.SetColour( TVector3( 1.0f, 0.5f, 0.25f ) );
        directional.SetIntensity( 4.0f );
        ASSERT_TRUE( directional.EvaluateIncident( origin, toLight, distance, irradiance ) );
        ASSERT_TRUE( IsNear( toLight.y, 1.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( irradiance.x, 4.0, 1.0e-6, 1.0e-6 ) && IsNear( irradiance.y, 2.0, 1.0e-6, 1.0e-6 ) && IsNear( irradiance.z, 1.0, 1.0e-6, 1.0e-6 ) );

        // a point light: intensity / d^2
        CBakeLight point;
        point.SetType( LIGHTTYPE_POINT );
        point.SetPosition( TVector3( 0.0f, 3.0f, 0.0f ) );
        point.SetIntensity( 18.0f );
        ASSERT_TRUE( point.EvaluateIncident( origin, toLight, distance, irradiance ) );
        ASSERT_TRUE( IsNear( distance, 3.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( toLight.y, 1.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( irradiance.x, 2.0, 1.0e-5, 1.0e-5 ) );

        // beyond the range nothing arrives, inside it the window attenuates
        point.SetRange( 3.0f );
        ASSERT_FALSE( point.EvaluateIncident( origin, toLight, distance, irradiance ) );
        point.SetRange( 6.0f );
        ASSERT_TRUE( point.EvaluateIncident( origin, toLight, distance, irradiance ) );
        const Float64 ratio = 3.0 / 6.0;
        const Float64 window = 1.0 - ratio * ratio * ratio * ratio;
        ASSERT_TRUE( IsNear( irradiance.x, 2.0 * window * window, 1.0e-5, 1.0e-5 ) );

        // a spot: full inside the inner cone, nothing outside the outer cone, a smooth blend between
        CBakeLight spot;
        spot.SetType( LIGHTTYPE_SPOT );
        spot.SetPosition( TVector3( 0.0f, 3.0f, 0.0f ) );
        spot.SetDirection( TVector3( 0.0f, -1.0f, 0.0f ) );
        spot.SetIntensity( 18.0f );
        spot.SetSpotAngles( 0.3f, 0.6f );
        ASSERT_TRUE( spot.EvaluateIncident( origin, toLight, distance, irradiance ) );
        ASSERT_TRUE( IsNear( irradiance.x, 2.0, 1.0e-5, 1.0e-5 ) );
        // 45 degrees off axis: outside the outer cone of 0.6 rad (34 degrees)
        ASSERT_FALSE( spot.EvaluateIncident( TVector3( 3.0f, 0.0f, 0.0f ), toLight, distance, irradiance ) );
        // between the cones the value is between 0 and the full value
        const Float32 angle = 0.45f;
        const TVector3 between( 3.0f * tanf( angle ), 0.0f, 0.0f );
        ASSERT_TRUE( spot.EvaluateIncident( between, toLight, distance, irradiance ) );
        const Float64 full = 18.0 / ( (Float64) distance * distance );
        ASSERT_TRUE( irradiance.x > 0.0f && irradiance.x < (Float32) full );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakeSceneModel: the sky evaluates the constant, the spherical harmonics and the cube face of a direction" )
    try
    {
        CBakeSky sky;
        sky.SetConstant( TVector3( 0.2f, 0.4f, 0.6f ) );
        sky.SetIntensity( 2.0f );
        ASSERT_TRUE( SKYKIND_CONSTANT == sky.GetKind() );
        const TVector3 constant = sky.Evaluate( TVector3( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsNear( constant.x, 0.4, 1.0e-6, 1.0e-6 ) && IsNear( constant.z, 1.2, 1.0e-6, 1.0e-6 ) );

        // harmonics of a constant radiance evaluate to that radiance in every direction
        MATH::CSphericalHarmonicsL2 harmonics;
        harmonics.SetZero();
        const UInt32 count = 4000;
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float32 y = 1.0f - 2.0f * ( (Float32) i + 0.5f ) / (Float32) count;
            const Float32 r = sqrtf( 1.0f - y * y );
            const Float32 phi = 2.399963f * (Float32) i;
            harmonics.AddRadiance( r * cosf( phi ), y, r * sinf( phi ), 0.5f, 1.0f, 1.5f, 4.0f * 3.14159265f / (Float32) count );
        }
        CBakeSky shSky;
        shSky.SetSphericalHarmonics( harmonics );
        ASSERT_TRUE( SKYKIND_SH == shSky.GetKind() );
        const TVector3 shValue = shSky.Evaluate( TVector3( 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( IsNear( shValue.x, 0.5, 2.0e-2, 1.0e-3 ) && IsNear( shValue.y, 1.0, 2.0e-2, 1.0e-3 ) && IsNear( shValue.z, 1.5, 2.0e-2, 1.0e-3 ) );

        // a cube with one colour per face: the face of the dominant axis is read
        const UInt32 size = 4;
        GUCEF::vector< Float32 > faces( (size_t) 6 * size * size * 4, 0.0f );
        for ( UInt32 face=0; face<6; ++face )
        {
            for ( UInt32 t=0; t<size*size; ++t )
            {
                Float32* texel = &faces[ ( (size_t) face * size * size + t ) * 4 ];
                texel[ 0 ] = (Float32) face;
                texel[ 1 ] = 0.5f;
                texel[ 2 ] = 0.25f;
                texel[ 3 ] = 1.0f;
            }
        }
        CBakeSky cubeSky;
        ASSERT_FALSE( cubeSky.SetCube( 0, faces.data() ) );
        ASSERT_TRUE( cubeSky.SetCube( size, faces.data() ) );
        ASSERT_TRUE( SKYKIND_CUBE == cubeSky.GetKind() );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( 1.0f, 0.1f, 0.1f ) ).x, 0.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( -1.0f, 0.1f, 0.1f ) ).x, 1.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( 0.1f, 1.0f, 0.1f ) ).x, 2.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( 0.1f, -1.0f, 0.1f ) ).x, 3.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( 0.1f, 0.1f, 1.0f ) ).x, 4.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( cubeSky.Evaluate( TVector3( 0.1f, 0.1f, -1.0f ) ).x, 5.0, 1.0e-6, 1.0e-6 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakeSceneModel: the scene validates its meshes and materials and reports the bounds" )
    try
    {
        CBakeScene scene;
        TVector3 minCorner, maxCorner;
        ASSERT_FALSE( scene.GetBounds( minCorner, maxCorner ) );
        ASSERT_TRUE( scene.IsValid() );

        const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        ASSERT_TRUE( 0 == material );
        scene.AddMesh( MakeFloor( 2.0f, material, true ) );
        ASSERT_TRUE( 1 == scene.GetMeshCount() );
        ASSERT_TRUE( scene.IsValid() );
        ASSERT_TRUE( scene.GetBounds( minCorner, maxCorner ) );
        ASSERT_TRUE( IsNear( minCorner.x, -2.0, 1.0e-6, 1.0e-6 ) && IsNear( maxCorner.z, 2.0, 1.0e-6, 1.0e-6 ) );
        ASSERT_TRUE( IsNear( maxCorner.y, 0.0, 1.0e-6, 1.0e-6 ) );

        // a triangle that names a material that does not exist
        scene.AddMesh( MakeFarTriangle( 7 ) );
        ASSERT_FALSE( scene.IsValid() );

        // a triangle that names a vertex that does not exist
        CBakeMesh broken;
        broken.AddVertex( TVector3( 0.0f, 0.0f, 0.0f ) );
        broken.AddTriangle( 0, 1, 2, 0 );
        ASSERT_FALSE( broken.IsValid() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
