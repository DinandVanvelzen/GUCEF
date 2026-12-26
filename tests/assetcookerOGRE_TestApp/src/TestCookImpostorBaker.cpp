/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the light profiles of a scene: the .gupies files and the light user data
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "assetcookerOGRECOMMON_CImpostorBaker.h"
#include "assetcookerOGRE_CImpostorCook.h"
#include "gucefSFX_CImpostorMath.h"

#include "TestCookerSupport.h"
#include "TestCookImpostorBaker.h"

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

typedef GUCEF::ASSETCOOKER::OGRECOMMON::CImpostorBaker TBaker;
typedef SFX::CImpostorMath TMath;
typedef CMaterialSurfaceSampler TSampler;
typedef GUCEF::vector< TSampler::CSurface > TSurfaceVector;
typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPictureVector;

/** Adds a picture of RGBA texels and gives the map its index */
void
SetPicture( TPictureVector& pictures, TSampler::CMap& map, UInt32 width, UInt32 height, const UInt8* texels )
{
    map.picture = (Int32) pictures.size();
    pictures.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( texels, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ) );
}

/** Bakes a mesh with one surface per sub mesh */
bool
Bake( const CAssetMesh& mesh, const TSurfaceVector& surfaces, const TPictureVector& pictures, const TBaker::SSettings& settings, TBaker::SResult& result, CORE::CString& problem )
{
    TSampler sampler;
    sampler.SetUsesMipmaps( false );
    for ( size_t i=0; i<pictures.size(); ++i )
        sampler.AddPicture( pictures[ i ] );
    for ( size_t i=0; i<surfaces.size(); ++i )
        sampler.AddSurface( surfaces[ i ] );
    sampler.SetGeometry( mesh );
    TBaker baker;
    return baker.Bake( sampler, settings, result, problem );
}

/** A quad in the plane z = 'z' facing +Z with the corners at +-half, uv 0..1 (v down) */
void
AddQuad( CAssetMesh& mesh, Float32 z, Float32 half )
{
    CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
    for ( UInt32 c=0; c<4; ++c )
    {
        subMesh.positions.push_back( corners[ c ][ 0 ] * half ); subMesh.positions.push_back( corners[ c ][ 1 ] * half ); subMesh.positions.push_back( z );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        subMesh.uvSets[ 0 ].push_back( 0.5f + 0.5f * corners[ c ][ 0 ] ); subMesh.uvSets[ 0 ].push_back( 0.5f - 0.5f * corners[ c ][ 1 ] );
    }
    const UInt32 indices[ 6 ] = { 0, 3, 2, 0, 2, 1 };
    for ( UInt32 i=0; i<6; ++i )
        subMesh.indices.push_back( indices[ i ] );
    mesh.subMeshes.push_back( subMesh );
}

/** A cube of side 1 around the origin with a normal per face, counter clockwise seen from outside */
void
AddCube( CAssetMesh& mesh )
{
    CAssetSubMesh subMesh;
    const Float32 normals[ 6 ][ 3 ] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    const Float32 sa[ 4 ] = { -1, 1, 1, -1 }, sb[ 4 ] = { -1, -1, 1, 1 };
    for ( UInt32 f=0; f<6; ++f )
    {
        const Float32* n = normals[ f ];
        // two axes spanning the face: a = normalised( helper x n ), b = n x a, so that a x b = n
        const Float32 helper[ 3 ] = { fabsf( n[ 1 ] ) < 0.9f ? 0.0f : 1.0f, fabsf( n[ 1 ] ) < 0.9f ? 1.0f : 0.0f, 0.0f };
        Float32 a[ 3 ] = { helper[ 1 ] * n[ 2 ] - helper[ 2 ] * n[ 1 ], helper[ 2 ] * n[ 0 ] - helper[ 0 ] * n[ 2 ], helper[ 0 ] * n[ 1 ] - helper[ 1 ] * n[ 0 ] };
        const Float32 length = sqrtf( a[ 0 ] * a[ 0 ] + a[ 1 ] * a[ 1 ] + a[ 2 ] * a[ 2 ] );
        for ( UInt32 k=0; k<3; ++k )
            a[ k ] /= length;
        const Float32 b[ 3 ] = { n[ 1 ] * a[ 2 ] - n[ 2 ] * a[ 1 ], n[ 2 ] * a[ 0 ] - n[ 0 ] * a[ 2 ], n[ 0 ] * a[ 1 ] - n[ 1 ] * a[ 0 ] };
        const UInt32 base = (UInt32) ( subMesh.positions.size() / 3 );
        for ( UInt32 c=0; c<4; ++c )
            for ( UInt32 k=0; k<3; ++k )
            {
                subMesh.positions.push_back( 0.5f * n[ k ] + 0.5f * sa[ c ] * a[ k ] + 0.5f * sb[ c ] * b[ k ] );
                subMesh.normals.push_back( n[ k ] );
            }
        const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        for ( UInt32 i=0; i<6; ++i )
            subMesh.indices.push_back( base + indices[ i ] );
    }
    mesh.subMeshes.push_back( subMesh );
}

/** A sphere of the given radius around the origin */
void
AddSphere( CAssetMesh& mesh, Float32 radius, UInt32 rings, UInt32 segments )
{
    CAssetSubMesh subMesh;
    for ( UInt32 r=0; r<=rings; ++r )
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 theta = 3.14159265f * (Float32) r / (Float32) rings, phi = 6.28318531f * (Float32) s / (Float32) segments;
            const Float32 x = sinf( theta ) * cosf( phi ), y = cosf( theta ), z = sinf( theta ) * sinf( phi );
            subMesh.positions.push_back( x * radius ); subMesh.positions.push_back( y * radius ); subMesh.positions.push_back( z * radius );
            subMesh.normals.push_back( x ); subMesh.normals.push_back( y ); subMesh.normals.push_back( z );
        }
    for ( UInt32 r=0; r<rings; ++r )
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt32 a = r * ( segments + 1 ) + s, b = a + segments + 1;
            if ( r > 0 ) { subMesh.indices.push_back( a ); subMesh.indices.push_back( a + 1 ); subMesh.indices.push_back( b ); }
            if ( r + 1 < rings ) { subMesh.indices.push_back( a + 1 ); subMesh.indices.push_back( b + 1 ); subMesh.indices.push_back( b ); }
        }
    mesh.subMeshes.push_back( subMesh );
}

/** The texel (px, py) of frame (fx, fy) of an atlas */
const UInt8*
Texel( const GUCEF::vector< UInt8 >& atlas, UInt32 size, UInt32 frames, UInt32 fx, UInt32 fy, UInt32 px, UInt32 py )
{
    const UInt32 frameSize = size / frames;
    return &atlas[ ( ( (size_t) fy * frameSize + py ) * size + (size_t) fx * frameSize + px ) * 4 ];
}

UInt32
CountCovered( const TBaker::SResult& result, UInt32 fx, UInt32 fy )
{
    const UInt32 frameSize = result.atlasSize / result.framesPerSide;
    UInt32 covered = 0;
    for ( UInt32 py=0; py<frameSize; ++py )
        for ( UInt32 px=0; px<frameSize; ++px )
            if ( 255 == Texel( result.albedoAlpha, result.atlasSize, result.framesPerSide, fx, fy, px, py )[ 3 ] )
                ++covered;
    return covered;
}

bool
NearByte( UInt8 value, Float32 expected, Float32 tolerance = 1.5f )
{
    return fabsf( (Float32) value - expected ) <= tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookImpostorBakerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.ImpostorBaker" );

    GUCEF_TESTFW_TESTCASE( "Bake of a cube, centre frame (looking down): silhouette area, depth, normal and colour follow from the geometry" )
    try
    {
        TPictureVector pictures;
        CAssetMesh mesh;
        AddCube( mesh );
        TSurfaceVector surfaces( 1 );
        surfaces[ 0 ].baseColourFactor[ 1 ] = 0.0f;
        surfaces[ 0 ].baseColourFactor[ 2 ] = 0.0f;
        TBaker::SSettings settings;
        settings.framesPerSide = 3;
        settings.atlasSize = 96;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
        ASSERT_TRUE( 96 == result.atlasSize && 3 == result.framesPerSide );
        // the bounding sphere of the box [-0.5, 0.5]^3
        ASSERT_TRUE( Near( 0.8660254f, result.radius, 1e-5f ) && Near( 0.0f, result.centre.x, 1e-6f ) && Near( 0.0f, result.centre.y, 1e-6f ) );
        // frame (1,1) of 3 x 3 looks from (0,1,0): the top face, a square of side 1 in a frame of side 1.732: texels with |x| < 0.5
        const TMath::TVector3 centreDirection = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, 1, 1, 3 );
        ASSERT_TRUE( Near( 1.0f, centreDirection.y, 1e-5f ) );
        ASSERT_TRUE( 18 * 18 == CountCovered( result, 1, 1 ) );
        const UInt8* middle = Texel( result.albedoAlpha, 96, 3, 1, 1, 16, 16 );
        ASSERT_TRUE( 255 == middle[ 0 ] && 0 == middle[ 1 ] && 0 == middle[ 2 ] && 255 == middle[ 3 ] );
        const UInt8* packed = Texel( result.normalDepth, 96, 3, 1, 1, 16, 16 );
        ASSERT_TRUE( NearByte( packed[ 0 ], 127.5f ) && NearByte( packed[ 1 ], 255.0f ) && NearByte( packed[ 2 ], 127.5f ) );
        // the top face lies 0.5 above the centre: 0.5 + 0.5 * 0.5 / 0.8660254
        ASSERT_TRUE( NearByte( packed[ 3 ], 255.0f * ( 0.5f + 0.5f * 0.5f / 0.8660254f ) ) );
        // the corner of the frame is empty, its depth 0; the texel next to the silhouette has the colour of the border (dilation) and no coverage
        const UInt8* corner = Texel( result.albedoAlpha, 96, 3, 1, 1, 0, 0 );
        ASSERT_TRUE( 0 == corner[ 3 ] && 0 == Texel( result.normalDepth, 96, 3, 1, 1, 0, 0 )[ 3 ] );
        const UInt8* beside = Texel( result.albedoAlpha, 96, 3, 1, 1, 6, 16 );
        ASSERT_TRUE( 0 == beside[ 3 ] && 255 == beside[ 0 ] && 0 == beside[ 1 ] );
        const UInt8* far = Texel( result.albedoAlpha, 96, 3, 1, 1, 2, 16 );
        ASSERT_TRUE( 0 == far[ 3 ] && 0 == far[ 0 ] );

        // frame (0,0) looks along +X from (-1,0,0): the face x = -0.5 faces it
        const TMath::TVector3 side = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, 0, 0, 3 );
        ASSERT_TRUE( Near( -1.0f, side.x, 1e-5f ) && Near( 0.0f, side.y, 1e-5f ) );
        const UInt8* sideNormal = Texel( result.normalDepth, 96, 3, 0, 0, 16, 16 );
        ASSERT_TRUE( NearByte( sideNormal[ 0 ], 0.0f ) && NearByte( sideNormal[ 1 ], 127.5f ) && NearByte( sideNormal[ 2 ], 127.5f ) );
        ASSERT_TRUE( NearByte( sideNormal[ 3 ], 255.0f * ( 0.5f + 0.5f * 0.5f / 0.8660254f ) ) );
        ASSERT_TRUE( 18 * 18 == CountCovered( result, 0, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bake of a sphere: the covered part of every frame is the area of the silhouette circle, the depth at its middle the near side" )
    try
    {
        TPictureVector pictures;
        CAssetMesh mesh;
        AddSphere( mesh, 0.5f, 32, 64 );
        TBaker::SSettings settings;
        settings.framesPerSide = 2;
        settings.atlasSize = 256;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, TSurfaceVector(), pictures, settings, result, problem ) );
        // the bounding sphere of the box of the mesh: radius 0.5 * sqrt( 3 ) apart from the tessellation
        ASSERT_TRUE( result.radius > 0.86f && result.radius < 0.8661f );
        const Float32 frameTexels = 128.0f * 128.0f;
        const Float32 expected = 3.14159265f * 0.5f * 0.5f / ( 2.0f * result.radius * 2.0f * result.radius );
        for ( UInt32 f=0; f<4; ++f )
        {
            const Float32 covered = (Float32) CountCovered( result, f % 2, f / 2 ) / frameTexels;
            ASSERT_TRUE( fabsf( covered - expected ) <= 0.04f * expected );
            const UInt8* packed = Texel( result.normalDepth, 256, 2, f % 2, f / 2, 64, 64 );
            // the middle of the frame looks at the near side of the sphere: depth 0.5 + 0.5 * 0.5 / R, the normal towards the viewer
            const TMath::TVector3 direction = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, f % 2, f / 2, 2 );
            ASSERT_TRUE( packed[ 3 ] > 255.0f * ( 0.5f + 0.5f * 0.49f / result.radius ) - 3.0f && packed[ 3 ] <= 255.0f * ( 0.5f + 0.5f * 0.5f / result.radius ) + 1.5f );
            const Float32 dot = ( ( packed[ 0 ] / 255.0f ) * 2.0f - 1.0f ) * direction.x + ( ( packed[ 1 ] / 255.0f ) * 2.0f - 1.0f ) * direction.y + ( ( packed[ 2 ] / 255.0f ) * 2.0f - 1.0f ) * direction.z;
            ASSERT_TRUE( dot > 0.995f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Masked surfaces: the ray goes through texels below the cutoff to the surface behind; single sided back faces are skipped, double sided ones turn the normal" )
    try
    {
        TPictureVector pictures;
        // a back quad (red) at z = -0.2 and a front quad (green, left half opaque, right half transparent) at z = 0
        CAssetMesh mesh;
        AddQuad( mesh, -0.2f, 0.5f );
        AddQuad( mesh, 0.0f, 0.5f );
        TSurfaceVector surfaces( 2 );
        surfaces[ 0 ].baseColourFactor[ 1 ] = 0.0f;
        surfaces[ 0 ].baseColourFactor[ 2 ] = 0.0f;
        surfaces[ 1 ].baseColourFactor[ 0 ] = 0.0f;
        surfaces[ 1 ].baseColourFactor[ 2 ] = 0.0f;
        surfaces[ 1 ].alphaMode = ALPHAMODE_MASK;
        surfaces[ 1 ].alphaCutoff = 0.5f;
        const UInt8 pixels[ 8 ] = { 255, 255, 255, 255, 255, 255, 255, 0 };
        SetPicture( pictures, surfaces[ 1 ].baseColour, 2, 1, pixels );
        TBaker::SSettings settings;
        settings.framesPerSide = 3;
        settings.atlasSize = 96;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
        // frame (2,0) looks along -Z from (0,0,1): u runs along +x
        const TMath::TVector3 front = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, 2, 0, 3 );
        ASSERT_TRUE( Near( 1.0f, front.z, 1e-5f ) );
        const Float32 radius = result.radius;
        const UInt32 left = (UInt32) ( ( 0.5f + ( -0.25f ) / ( 2.0f * radius ) ) * 32.0f ), right = (UInt32) ( ( 0.5f + 0.25f / ( 2.0f * radius ) ) * 32.0f );
        const UInt8* leftTexel = Texel( result.albedoAlpha, 96, 3, 2, 0, left, 16 );
        const UInt8* rightTexel = Texel( result.albedoAlpha, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( 0 == leftTexel[ 0 ] && 255 == leftTexel[ 1 ] && 0 == leftTexel[ 2 ] && 255 == leftTexel[ 3 ] );
        ASSERT_TRUE( 255 == rightTexel[ 0 ] && 0 == rightTexel[ 1 ] && 255 == rightTexel[ 3 ] );
        // the depth of the right texel is that of the back quad
        const UInt8* leftDepth = Texel( result.normalDepth, 96, 3, 2, 0, left, 16 );
        const UInt8* rightDepth = Texel( result.normalDepth, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( leftDepth[ 3 ] > rightDepth[ 3 ] );
        ASSERT_TRUE( fabsf( ( (Float32) rightDepth[ 3 ] - (Float32) leftDepth[ 3 ] ) + 255.0f * 0.5f * 0.2f / radius ) <= 2.5f );

        // frame (0,2) looks along +Z from (0,0,-1): a single sided quad facing +Z shows its back
        CAssetMesh single;
        AddQuad( single, 0.0f, 0.5f );
        TSurfaceVector singleSurface( 1 );
        ASSERT_TRUE( Bake( single, singleSurface, pictures, settings, result, problem ) );
        ASSERT_TRUE( 0 == Texel( result.albedoAlpha, 96, 3, 0, 2, 16, 16 )[ 3 ] );
        ASSERT_TRUE( 255 == Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 )[ 3 ] );
        singleSurface[ 0 ].doubleSided = true;
        ASSERT_TRUE( Bake( single, singleSurface, pictures, settings, result, problem ) );
        ASSERT_TRUE( 255 == Texel( result.albedoAlpha, 96, 3, 0, 2, 16, 16 )[ 3 ] );
        const UInt8* turned = Texel( result.normalDepth, 96, 3, 0, 2, 16, 16 );
        ASSERT_TRUE( NearByte( turned[ 0 ], 127.5f ) && NearByte( turned[ 1 ], 127.5f ) && NearByte( turned[ 2 ], 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour: a grey base colour texture of 128 comes back as sRGB 128, alpha blended surfaces mark the result, the sizes are checked" )
    try
    {
        TPictureVector pictures;
        CAssetMesh mesh;
        AddQuad( mesh, 0.0f, 0.5f );
        TSurfaceVector surfaces( 1 );
        const UInt8 grey[ 4 ] = { 128, 128, 128, 255 };
        SetPicture( pictures, surfaces[ 0 ].baseColour, 1, 1, grey );
        surfaces[ 0 ].alphaMode = ALPHAMODE_BLEND;
        TBaker::SSettings settings;
        settings.framesPerSide = 3;
        settings.atlasSize = 96;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
        const UInt8* texel = Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 );
        ASSERT_TRUE( NearByte( texel[ 0 ], 128.0f ) && NearByte( texel[ 1 ], 128.0f ) && NearByte( texel[ 2 ], 128.0f ) && 255 == texel[ 3 ] );
        ASSERT_TRUE( result.blended );

        settings.atlasSize = 100;
        ASSERT_FALSE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "multiple" ) >= 0 );
        settings.atlasSize = 96;
        CAssetMesh empty;
        ASSERT_FALSE( Bake( empty, surfaces, pictures, settings, result, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material features: UV set, texture transform, wrap mode, vertex colours, alpha blending composited front to back, emission refused" )
    try
    {
        TPictureVector pictures;
        // frame (2,0) of 3 looks along -Z from +Z: texel columns 'left' (x = -0.25) and 'right' (x = +0.25) of the quad of half size 0.5
        TBaker::SSettings settings;
        settings.framesPerSide = 3;
        settings.atlasSize = 96;
        TBaker::SResult result;
        CORE::CString problem;
        const UInt8 redGreen[ 8 ] = { 255, 0, 0, 255, 0, 255, 0, 255 };

        CAssetMesh quad;
        AddQuad( quad, 0.0f, 0.5f );
        // the second UV set runs the other way round: u = 1 - u0
        for ( size_t i=0; i<quad.subMeshes[ 0 ].uvSets[ 0 ].size(); i+=2 )
        {
            quad.subMeshes[ 0 ].uvSets[ 1 ].push_back( 1.0f - quad.subMeshes[ 0 ].uvSets[ 0 ][ i ] );
            quad.subMeshes[ 0 ].uvSets[ 1 ].push_back( quad.subMeshes[ 0 ].uvSets[ 0 ][ i + 1 ] );
        }
        TSurfaceVector surfaces( 1 );
        SetPicture( pictures, surfaces[ 0 ].baseColour, 2, 1, redGreen );
        ASSERT_TRUE( Bake( quad, surfaces, pictures, settings, result, problem ) );
        const Float32 radius = result.radius;
        const UInt32 left = (UInt32) ( ( 0.5f - 0.25f / ( 2.0f * radius ) ) * 32.0f ), right = (UInt32) ( ( 0.5f + 0.25f / ( 2.0f * radius ) ) * 32.0f );
        const UInt8* l = Texel( result.albedoAlpha, 96, 3, 2, 0, left, 16 );
        const UInt8* r = Texel( result.albedoAlpha, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( l[ 0 ] > 200 && l[ 1 ] < 40 && r[ 1 ] > 200 && r[ 0 ] < 40 );

        // UV set 1: the colours swap sides
        surfaces[ 0 ].baseColour.uvSet = 1;
        ASSERT_TRUE( Bake( quad, surfaces, pictures, settings, result, problem ) );
        l = Texel( result.albedoAlpha, 96, 3, 2, 0, left, 16 );
        r = Texel( result.albedoAlpha, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( l[ 1 ] > 200 && l[ 0 ] < 40 && r[ 0 ] > 200 && r[ 1 ] < 40 );

        // a texture transform with an offset of half a texture: set 0 again, shifted so that the colours swap; repeat wraps, clamp holds the last texel
        surfaces[ 0 ].baseColour.uvSet = 0;
        surfaces[ 0 ].baseColour.hasTransform = true;
        surfaces[ 0 ].baseColour.offset[ 0 ] = 0.5f;
        ASSERT_TRUE( Bake( quad, surfaces, pictures, settings, result, problem ) );
        l = Texel( result.albedoAlpha, 96, 3, 2, 0, left, 16 );
        r = Texel( result.albedoAlpha, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( l[ 1 ] > 200 && l[ 0 ] < 40 && r[ 0 ] > 200 && r[ 1 ] < 40 );
        surfaces[ 0 ].baseColour.wrapS = IMAGE::WRAPMODE_CLAMP;
        ASSERT_TRUE( Bake( quad, surfaces, pictures, settings, result, problem ) );
        r = Texel( result.albedoAlpha, 96, 3, 2, 0, right, 16 );
        ASSERT_TRUE( r[ 1 ] > 200 && r[ 0 ] < 40 );

        // KHR_texture_transform: T * R * S, rotation by a quarter turn takes (u, v) to (v, -u)
        TSampler::CMap map;
        map.hasTransform = true;
        map.rotation = 1.57079633f;
        Float32 u = 0.25f, v = 0.5f;
        map.Transform( u, v );
        ASSERT_TRUE( Near( 0.5f, u, 1e-5f ) && Near( -0.25f, v, 1e-5f ) );
        map.rotation = 0.0f;
        map.tiling[ 0 ] = 2.0f;
        map.offset[ 1 ] = 0.125f;
        u = 0.25f; v = 0.5f;
        map.Transform( u, v );
        ASSERT_TRUE( Near( 0.5f, u, 1e-5f ) && Near( 0.625f, v, 1e-5f ) );

        // vertex colours multiply the base colour when the surface asks for it: a linear 0.5 grey is sRGB 188
        TSurfaceVector plain( 1 );
        for ( size_t i=0; i<4; ++i )
        {
            quad.subMeshes[ 0 ].colours.push_back( 0.5f ); quad.subMeshes[ 0 ].colours.push_back( 0.5f );
            quad.subMeshes[ 0 ].colours.push_back( 0.5f ); quad.subMeshes[ 0 ].colours.push_back( 1.0f );
        }
        ASSERT_TRUE( Bake( quad, plain, pictures, settings, result, problem ) );
        ASSERT_TRUE( NearByte( Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 )[ 0 ], 255.0f ) );
        plain[ 0 ].useVertexColours = true;
        quad.subMeshes[ 0 ].coloursAreBaseColour = true;
        ASSERT_TRUE( Bake( quad, plain, pictures, settings, result, problem ) );
        ASSERT_TRUE( NearByte( Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 )[ 0 ], 188.0f ) );

        // alpha blending: a red layer of alpha 0.5 in front of an opaque green quad composites to linear ( 0.5, 0.5, 0 ), coverage 1
        CAssetMesh stack;
        AddQuad( stack, -0.2f, 0.5f );
        AddQuad( stack, 0.0f, 0.5f );
        TSurfaceVector layers( 2 );
        layers[ 0 ].baseColourFactor[ 0 ] = 0.0f;
        layers[ 0 ].baseColourFactor[ 2 ] = 0.0f;
        layers[ 1 ].baseColourFactor[ 1 ] = 0.0f;
        layers[ 1 ].baseColourFactor[ 2 ] = 0.0f;
        layers[ 1 ].baseColourFactor[ 3 ] = 0.5f;
        layers[ 1 ].alphaMode = ALPHAMODE_BLEND;
        ASSERT_TRUE( Bake( stack, layers, pictures, settings, result, problem ) );
        ASSERT_TRUE( result.blended );
        const UInt8* mixed = Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 );
        ASSERT_TRUE( NearByte( mixed[ 0 ], 188.0f ) && NearByte( mixed[ 1 ], 188.0f ) && NearByte( mixed[ 2 ], 0.0f ) && 255 == mixed[ 3 ] );
        // alone, the translucent layer has the coverage of its alpha and the pure colour of its surface
        CAssetMesh alone;
        AddQuad( alone, 0.0f, 0.5f );
        TSurfaceVector lonely( 1 );
        lonely[ 0 ].baseColourFactor[ 1 ] = 0.0f;
        lonely[ 0 ].baseColourFactor[ 2 ] = 0.0f;
        lonely[ 0 ].baseColourFactor[ 3 ] = 0.25f;
        lonely[ 0 ].alphaMode = ALPHAMODE_BLEND;
        ASSERT_TRUE( Bake( alone, lonely, pictures, settings, result, problem ) );
        const UInt8* faint = Texel( result.albedoAlpha, 96, 3, 2, 0, 16, 16 );
        ASSERT_TRUE( 255 == faint[ 0 ] && 0 == faint[ 1 ] && NearByte( faint[ 3 ], 64.0f ) );
        const SFX::CImpostorDefinition blendedDefinition = TBaker::MakeDefinition( result, "Quad", "a.dds", "b.dds" );
        ASSERT_TRUE( Near( 0.0f, blendedDefinition.GetAlphaCutoff(), 1e-6f ) );
        const CORE::CString blendedScript = GUCEF::ASSETCOOKER::OGRE::CImpostorCook::MakeMaterialScript( "Quad/impostor", "Quad.gupimpostor.json", true, true );
        ASSERT_TRUE( blendedScript.HasSubstr( "scene_blend alpha_blend" ) >= 0 && blendedScript.HasSubstr( "depth_write off" ) >= 0 && blendedScript.HasSubstr( "cull_hardware none" ) >= 0 );
        ASSERT_TRUE( GUCEF::ASSETCOOKER::OGRE::CImpostorCook::MakeMaterialScript( "Quad/impostor", "Quad.gupimpostor.json", true ).HasSubstr( "alpha_blend" ) < 0 );

        // emission cannot be carried: the surface is refused by sub mesh
        lonely[ 0 ].emissionFactor[ 1 ] = 0.5f;
        ASSERT_FALSE( Bake( alone, lonely, pictures, settings, result, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "sub mesh 0" ) >= 0 && problem.HasSubstr( "emission" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reference: the atlases of a mesh with every feature keep the sums of their channels" )
    try
    {
        // a cube in front of quads: masked with a mirrored and turned picture, blended with vertex colours, both with a normal picture
        TPictureVector pictures;
        CAssetMesh mesh;
        AddCube( mesh );
        AddQuad( mesh, 0.8f, 0.7f );
        AddQuad( mesh, 0.6f, 0.9f );
        for ( UInt32 v=0; v<4; ++v )
            for ( UInt32 c=0; c<4; ++c )
                mesh.subMeshes[ 2 ].colours.push_back( 0.25f + 0.125f * (Float32) ( ( v + c ) % 5 ) );
        UInt8 colours[ 64 ], normals[ 64 ];
        for ( UInt32 i=0; i<64; ++i )
        {
            colours[ i ] = (UInt8) ( ( i * 73 + 41 ) % 256 );
            normals[ i ] = (UInt8) ( 2 == i % 4 ? 220 : 80 + ( i * 37 ) % 96 );
        }
        TSurfaceVector surfaces( 3 );
        surfaces[ 0 ].baseColourFactor[ 1 ] = 0.3f;
        surfaces[ 1 ].alphaMode = ALPHAMODE_MASK;
        surfaces[ 1 ].doubleSided = true;
        SetPicture( pictures, surfaces[ 1 ].baseColour, 4, 4, colours );
        surfaces[ 1 ].baseColour.hasTransform = true;
        surfaces[ 1 ].baseColour.rotation = 0.5f;
        surfaces[ 1 ].baseColour.tiling[ 0 ] = 1.7f;
        surfaces[ 1 ].baseColour.offset[ 1 ] = -0.3f;
        surfaces[ 1 ].baseColour.wrapS = IMAGE::WRAPMODE_MIRROR;
        surfaces[ 1 ].baseColour.wrapT = IMAGE::WRAPMODE_CLAMP;
        SetPicture( pictures, surfaces[ 1 ].normal, 4, 4, normals );
        surfaces[ 2 ].alphaMode = ALPHAMODE_BLEND;
        surfaces[ 2 ].doubleSided = true;
        surfaces[ 2 ].useVertexColours = true;
        surfaces[ 2 ].baseColour.picture = surfaces[ 1 ].baseColour.picture;
        surfaces[ 2 ].normal = surfaces[ 1 ].normal;
        surfaces[ 2 ].normalScale = 0.6f;
        TBaker::SSettings settings;
        settings.framesPerSide = 4;
        settings.atlasSize = 256;
        settings.mapping = TMath::MAPPING_OCTAHEDRAL;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
        static const Float64 expected[ 8 ] = { 4761846.0, 3286253.0, 4979996.0, 3094791.0, 8372397.0, 5636761.0, 8303986.0, 2433219.0 };
        Float64 sums[ 8 ] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
        for ( size_t i=0; i<result.albedoAlpha.size(); ++i )
        {
            sums[ i % 4 ] += result.albedoAlpha[ i ];
            sums[ 4 + i % 4 ] += result.normalDepth[ i ];
        }
        // the last bit of a texel may differ between processors and compilers
        for ( UInt32 c=0; c<8; ++c )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor reference: channel " << c << " has the sum " << sums[ c ] );
            ASSERT_TRUE( fabs( sums[ c ] - expected[ c ] ) <= 0.0005 * expected[ c ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Levels: the frames halve down to 16 texels, no frame runs into the next, thin parts keep their share, the normals stay unit vectors" )
    try
    {
        ASSERT_TRUE( 5 == TBaker::GetLevelCount( 2048, 8 ) && 1 == TBaker::GetLevelCount( 64, 4 ) && 2 == TBaker::GetLevelCount( 96, 2 ) && 1 == TBaker::GetLevelCount( 64, 0 ) );
        TBaker::SResult result;
        result.framesPerSide = 2;
        result.atlasSize = 128;
        result.albedoAlpha.assign( 128 * 128 * 4, 0 );
        result.normalDepth.assign( 128 * 128 * 4, 0 );
        // the left frames: red bars, one texel in four, facing +X; the right frames: full, green, facing +Z
        for ( UInt32 y=0; y<128; ++y )
            for ( UInt32 x=0; x<128; ++x )
            {
                UInt8* colour = &result.albedoAlpha[ ( y * 128 + x ) * 4 ];
                UInt8* normal = &result.normalDepth[ ( y * 128 + x ) * 4 ];
                if ( x < 64 && 0 != x % 4 )
                    continue;
                colour[ x < 64 ? 0 : 1 ] = 200;
                colour[ 3 ] = 255;
                normal[ 0 ] = x < 64 ? 255 : 128;
                normal[ 1 ] = 128;
                normal[ 2 ] = x < 64 ? 128 : 255;
                normal[ 3 ] = 90;
            }
        TBaker::TPixelMapPtrVector albedo, normals;
        ASSERT_TRUE( TBaker::MakeLevels( result, 99, albedo, normals ) && 3 == albedo.size() && 3 == normals.size() );
        for ( size_t l=1; l<albedo.size(); ++l )
        {
            const UInt32 size = 128 >> l;
            ASSERT_TRUE( size == albedo[ l ]->GetWidthInPixels() && size == normals[ l ]->GetHeightInPixels() );
            const UInt8* colours = static_cast< const UInt8* >( albedo[ l ]->GetDataPtr() );
            const UInt8* vectors = static_cast< const UInt8* >( normals[ l ]->GetDataPtr() );
            UInt32 drawn = 0, wrong = 0;
            for ( UInt32 y=0; y<size; ++y )
                for ( UInt32 x=0; x<size; ++x )
                {
                    const UInt8* c = colours + ( y * size + x ) * 4;
                    const UInt8* n = vectors + ( y * size + x ) * 4;
                    const bool isLeft = x < size / 2;
                    drawn += isLeft && c[ 3 ] >= 128 ? 1 : 0;
                    if ( 0 == c[ 3 ] )
                        continue;
                    wrong += abs( (Int32) c[ isLeft ? 0 : 1 ] - 200 ) <= 1 && 0 == c[ isLeft ? 1 : 0 ] ? 0 : 1;
                    wrong += n[ isLeft ? 0 : 2 ] >= 254 && abs( (Int32) n[ 1 ] - 128 ) <= 1 && 90 == n[ 3 ] ? 0 : 1;
                }
            ASSERT_TRUE( 0 == wrong );
            // the first level has every other column of the bars; in the second all of the left half is the same, and none of it
            // is nearer to the quarter that the atlas has than all of it
            ASSERT_TRUE( ( 1 == l ? 64 * 16 : 0 ) == drawn );
        }
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( TBaker::WriteLevels( albedo, true, file ) );
        UInt32 size = 0;
        GUCEF::vector< UInt8 > texels;
        ASSERT_TRUE( TBaker::ReadAtlas( file, size, texels ) && 128 == size && texels == result.albedoAlpha );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Body: the box that stands for a mesh has its place, its proportions, the area that the frames see and its mean linear colour" )
    try
    {
        TPictureVector pictures;
        // a cube, and a slab of 2 x 0.5 x 1 beside the origin, from half of the directions and from all
        for ( UInt32 i=0; i<4; ++i )
        {
            CAssetMesh mesh;
            AddCube( mesh );
            const Float32 size[ 3 ] = { i < 2 ? 1.0f : 2.0f, i < 2 ? 1.0f : 0.5f, 1.0f };
            const Float32 offset[ 3 ] = { i < 2 ? 0.0f : 3.0f, i < 2 ? 0.0f : 1.0f, 0.0f };
            GUCEF::vector< Float32 >& positions = mesh.subMeshes[ 0 ].positions;
            for ( size_t p=0; p<positions.size(); ++p )
                positions[ p ] = positions[ p ] * size[ p % 3 ] + offset[ p % 3 ];
            TSurfaceVector surfaces( 1 );
            surfaces[ 0 ].baseColourFactor[ 0 ] = 0.5f;
            surfaces[ 0 ].baseColourFactor[ 1 ] = 0.25f;
            surfaces[ 0 ].baseColourFactor[ 2 ] = 0.0f;
            TBaker::SSettings settings;
            settings.framesPerSide = 8;
            settings.atlasSize = 512;
            settings.mapping = 0 == i % 2 ? TMath::MAPPING_HEMI_OCTAHEDRAL : TMath::MAPPING_OCTAHEDRAL;
            TBaker::SResult result;
            CORE::CString problem;
            ASSERT_TRUE( Bake( mesh, surfaces, pictures, settings, result, problem ) );
            TMath::TVector3 centre, half, colour;
            ASSERT_TRUE( TBaker::MeasureBody( result, centre, half, colour ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor body: centre " << centre.x << " " << centre.y << " " << centre.z << ", half size " << half.x << " " << half.y << " " << half.z );
            ASSERT_TRUE( Near( offset[ 0 ], centre.x, 0.05f ) && Near( offset[ 1 ], centre.y, 0.05f ) && Near( offset[ 2 ], centre.z, 0.05f ) );
            ASSERT_TRUE( Near( 0.5f * size[ 0 ], half.x, 0.25f * 0.5f * size[ 0 ] ) && Near( 0.5f * size[ 1 ], half.y, 0.25f * 0.5f * size[ 1 ] ) && Near( 0.5f * size[ 2 ], half.z, 0.25f * 0.5f * size[ 2 ] ) );
            ASSERT_TRUE( Near( 0.5f, colour.x, 0.01f ) && Near( 0.25f, colour.y, 0.01f ) && Near( 0.0f, colour.z, 0.001f ) );
        }
        TBaker::SResult nothing;
        TMath::TVector3 centre, half, colour;
        ASSERT_FALSE( TBaker::MeasureBody( nothing, centre, half, colour ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Atlas files and definition: the DDS atlases read back equal, the definition is valid and round trips, the material script names the definition" )
    try
    {
        TPictureVector pictures;
        CAssetMesh mesh;
        AddCube( mesh );
        TBaker::SSettings settings;
        settings.framesPerSide = 2;
        settings.atlasSize = 32;
        TBaker::SResult result;
        CORE::CString problem;
        ASSERT_TRUE( Bake( mesh, TSurfaceVector(), pictures, settings, result, problem ) );
        CORE::CDynamicBuffer albedoFile, normalFile;
        ASSERT_TRUE( TBaker::WriteAtlases( result, albedoFile, normalFile ) );
        UInt32 size = 0;
        GUCEF::vector< UInt8 > albedo, normal;
        ASSERT_TRUE( TBaker::ReadAtlas( albedoFile, size, albedo ) && 32 == size && albedo == result.albedoAlpha );
        ASSERT_TRUE( TBaker::ReadAtlas( normalFile, size, normal ) && 32 == size && normal == result.normalDepth );

        SFX::CImpostorDefinition definition = TBaker::MakeDefinition( result, "Cube", "Cube_impostor_albedo.dds", "Cube_impostor_normal.dds" );
        CORE::CString reason;
        ASSERT_TRUE( definition.IsValid( reason ) );
        CORE::CDataNode document;
        ASSERT_TRUE( definition.Serialize( document ) );
        SFX::CImpostorDefinition read;
        ASSERT_TRUE( read.Deserialize( document, reason ) );
        ASSERT_TRUE( definition.HasBody() && read.HasBody() );
        for ( UInt32 i=0; i<2; ++i )
        {
            const SFX::CImpostorMath::TVector3& a = 0 == i ? definition.GetBodyHalfSize() : definition.GetBodyCentre();
            const SFX::CImpostorMath::TVector3& b = 0 == i ? read.GetBodyHalfSize() : read.GetBodyCentre();
            ASSERT_TRUE( Near( a.x, b.x ) && Near( a.y, b.y ) && Near( a.z, b.z ) );
        }
        ASSERT_TRUE( Near( definition.GetBodyColour().y, read.GetBodyColour().y ) );
        ASSERT_TRUE( 2 == read.GetFramesPerSide() && 32 == read.GetAtlasSize() && Near( result.radius, read.GetRadius() ) && "Cube_impostor_albedo.dds" == read.GetAlbedoAlphaTexture() );
        const CORE::CString script = GUCEF::ASSETCOOKER::OGRE::CImpostorCook::MakeMaterialScript( "Cube/impostor", "Cube.gupimpostor.json", true );
        ASSERT_TRUE( script.HasSubstr( "material \"Cube/impostor\"" ) >= 0 && script.HasSubstr( "gucef_impostor definition \"Cube.gupimpostor.json\"" ) >= 0 && script.HasSubstr( "lighting_stage per_pixel" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
