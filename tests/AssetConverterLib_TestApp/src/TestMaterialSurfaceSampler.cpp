/*
 *  AssetConverterLib_TestApp: what the materials of a mesh show at points of its surface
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "TestAssetConverterSupport.h"
#include "TestMaterialSurfaceSampler.h"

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

typedef CMaterialSurfaceSampler TSampler;
typedef MATH::TFloat32Vector3D TVector3;

/** Adds a square from 0 to 1 in the plane z = 0 that faces +Z: u runs along +x and v against +y; mirrored, u runs against +x */
void
AddSquare( CAssetMesh& mesh, bool isMirrored = false )
{GUCEF_TRACE;

    static const Float32 corners[ 4 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    static const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    CAssetSubMesh subMesh;
    for ( UInt32 c=0; c<4; ++c )
    {
        subMesh.m_positions.push_back( corners[ c ][ 0 ] );
        subMesh.m_positions.push_back( corners[ c ][ 1 ] );
        subMesh.m_positions.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 0.0f );
        subMesh.m_normals.push_back( 1.0f );
        subMesh.m_uvSets[ 0 ].push_back( isMirrored ? 1.0f - corners[ c ][ 0 ] : corners[ c ][ 0 ] );
        subMesh.m_uvSets[ 0 ].push_back( 1.0f - corners[ c ][ 1 ] );
    }
    subMesh.m_indices.assign( indices, indices + 6 );
    mesh.subMeshes.push_back( subMesh );
}

/** The point (x, y) of the square of a submesh */
TSampler::CHit
HitAt( Float32 x, Float32 y, UInt32 subMesh = 0, Float32 footprint = 0.0f )
{GUCEF_TRACE;

    TSampler::CHit hit;
    hit.subMesh = subMesh;
    hit.footprint = footprint;
    // the triangles are ( 0, 0 ) ( 1, 0 ) ( 1, 1 ) and ( 0, 0 ) ( 1, 1 ) ( 0, 1 )
    hit.triangle = x >= y ? 0 : 1;
    hit.u = x >= y ? x - y : x;
    hit.v = x >= y ? y : y - x;
    return hit;
}

IMAGE::TPixelMapPtr
MakeTexels( UInt32 width, UInt32 height, const UInt8* texels, IMAGE::TPixelStorageFormat format = IMAGE::PSF_RGBA )
{GUCEF_TRACE;

    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( texels, width, height, format, GUCEF::DATATYPE_UINT8 ) );
}

/** Four texels beside each other whose red is 0, 51, 102 and 153: in data 0, 0.2, 0.4 and 0.6 */
IMAGE::TPixelMapPtr
MakeSteps( void )
{GUCEF_TRACE;

    static const UInt8 grey[ 4 ] = { 0, 51, 102, 153 };
    return MakeTexels( 4, 1, grey, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE );
}

/** The occlusion at x of a square whose occlusion picture is MakeSteps() */
Float32
ReadSteps( const CAssetMesh& mesh, const TSampler::CMap& lookup, Float32 x, Float32 y = 0.5f )
{GUCEF_TRACE;

    TSampler sampler;
    TSampler::CSurface surface;
    surface.occlusion = lookup;
    surface.occlusion.picture = sampler.AddPicture( MakeSteps() );
    sampler.AddSurface( surface );
    TSampler::CSample sample;
    return sampler.SetGeometry( mesh ) && sampler.Sample( HitAt( x, y ), sample ) ? sample.occlusion : -1.0f;
}

bool
IsNear( const TVector3& a, const TVector3& b, Float32 tolerance = 0.01f )
{GUCEF_TRACE;

    return Near( a.x, b.x, tolerance ) && Near( a.y, b.y, tolerance ) && Near( a.z, b.z, tolerance );
}

/** A scene with a material and a texture of one source for its base colour, and a square that uses them */
void
MakeScene( CAssetScene& scene, const CORE::CString& source )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.m_name = "picture";
    texture.m_sources.push_back( source );
    scene.m_textures.push_back( texture );
    CAssetMaterial material;
    material.m_name = "paint";
    material.m_baseColorTexture = CAssetTextureReference( 0 );
    scene.m_materials.push_back( material );
    CAssetMesh mesh;
    AddSquare( mesh );
    mesh.subMeshes[ 0 ].m_materialIndex = 0;
    scene.m_meshes.push_back( mesh );
}

/** Whether the sampler refuses the first mesh of the scene with a reason that holds the text */
bool
IsRefused( const CAssetScene& scene, const char* text )
{GUCEF_TRACE;

    TSampler sampler;
    CConversionReport report;
    CORE::CString problem;
    return !sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) && problem.HasSubstr( text ) >= 0 && GUCEF_NULL == sampler.GetMesh() && 0 == sampler.GetSurfaceCount();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMaterialSurfaceSamplerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.MaterialSurfaceSampler" );

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: factors multiply the pictures, each of its own channels and in linear values" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        TSampler sampler;
        TSampler::CSurface surface;
        static const UInt8 colour[ 4 ] = { 128, 255, 0, 128 };
        static const UInt8 packed[ 3 ] = { 51, 102, 204 };
        surface.baseColour.picture = surface.emission.picture = sampler.AddPicture( MakeTexels( 1, 1, colour ) );
        surface.metallicRoughness.picture = surface.occlusion.picture = sampler.AddPicture( MakeTexels( 1, 1, packed, IMAGE::PSF_RGB ) );
        surface.alphaMode = ALPHAMODE_BLEND;
        surface.baseColourFactor[ 0 ] = 0.5f;
        surface.baseColourFactor[ 1 ] = 0.25f;
        surface.baseColourFactor[ 3 ] = 0.5f;
        surface.roughnessFactor = 0.5f;
        surface.metalnessFactor = 0.25f;
        surface.occlusionStrength = 0.5f;
        surface.emissionFactor[ 0 ] = 4.0f;
        surface.emissionFactor[ 1 ] = 3.0f;
        surface.emissionFactor[ 2 ] = 1.0f;
        sampler.AddSurface( surface );
        ASSERT_TRUE( sampler.SetGeometry( mesh ) && &mesh == sampler.GetMesh() );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.Sample( HitAt( 0.3f, 0.6f ), sample ) );
        // sRGB 128 is 0.21586 in linear light
        ASSERT_TRUE( Near( 0.5f * 0.21586f, sample.colour[ 0 ] ) && Near( 0.25f, sample.colour[ 1 ] ) && Near( 0.0f, sample.colour[ 2 ] ) );
        ASSERT_TRUE( Near( 0.5f * 128.0f / 255.0f, sample.opacity ) );
        ASSERT_TRUE( Near( 0.5f * 0.4f, sample.roughness ) && Near( 0.25f * 0.8f, sample.metalness ) );
        ASSERT_TRUE( Near( 1.0f - 0.5f * 0.8f, sample.occlusion ) );
        ASSERT_TRUE( Near( 4.0f * 0.21586f, sample.emission[ 0 ] ) && Near( 3.0f, sample.emission[ 1 ] ) && Near( 0.0f, sample.emission[ 2 ] ) );
        ASSERT_TRUE( IsNear( TVector3( 0.0f, 0.0f, 1.0f ), sample.normal ) );
        Float32 only[ 4 ];
        TVector3 normal;
        ASSERT_TRUE( sampler.SampleColour( HitAt( 0.3f, 0.6f ), only ) && sampler.SampleNormal( HitAt( 0.3f, 0.6f ), normal ) );
        ASSERT_TRUE( only[ 0 ] == sample.colour[ 0 ] && only[ 1 ] == sample.colour[ 1 ] && only[ 3 ] == sample.opacity && normal == sample.normal );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: the opacity is 1 for an opaque surface and not cut for a masked one; a submesh without a surface has the default one" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        AddSquare( mesh );
        AddSquare( mesh );
        TSampler sampler;
        TSampler::CSurface surface;
        surface.baseColourFactor[ 3 ] = 0.25f;
        sampler.AddSurface( surface );
        surface.alphaMode = ALPHAMODE_MASK;
        sampler.AddSurface( surface );
        ASSERT_TRUE( 2 == sampler.GetSurfaceCount() && sampler.SetGeometry( mesh ) );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.Sample( HitAt( 0.5f, 0.25f, 0 ), sample ) && 1.0f == sample.opacity );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.5f, 0.25f, 1 ), sample ) && Near( 0.25f, sample.opacity ) );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.5f, 0.25f, 2 ), sample ) );
        ASSERT_TRUE( 1.0f == sample.opacity && 1.0f == sample.colour[ 0 ] && 1.0f == sample.roughness && 1.0f == sample.metalness && 1.0f == sample.occlusion && 0.0f == sample.emission[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: texture transforms: offset, tiling, rotation and a tiling of 0, for each map its own" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        TSampler::CMap map;
        ASSERT_TRUE( Near( 0.2f, ReadSteps( mesh, map, 0.375f ) ) && Near( 0.4f, ReadSteps( mesh, map, 0.625f ) ) );
        // values without hasTransform do not apply
        map.offset[ 0 ] = 0.25f;
        ASSERT_TRUE( Near( 0.2f, ReadSteps( mesh, map, 0.375f ) ) );
        map.hasTransform = true;
        ASSERT_TRUE( Near( 0.4f, ReadSteps( mesh, map, 0.375f ) ) );
        map.offset[ 0 ] = 0.0f;
        map.tiling[ 0 ] = 2.0f;
        ASSERT_TRUE( Near( 0.6f, ReadSteps( mesh, map, 0.4375f ) ) && Near( 0.0f, ReadSteps( mesh, map, 0.5625f ) ) );
        map.tiling[ 0 ] = 0.0f;
        ASSERT_TRUE( Near( 0.2f, ReadSteps( mesh, map, 0.375f ) ) );
        // a quarter turn: u' = v, which runs against y
        map.rotation = 1.57079633f;
        ASSERT_TRUE( Near( 0.4f, ReadSteps( mesh, map, 0.9f, 0.375f ), 1e-3f ) && Near( 0.2f, ReadSteps( mesh, map, 0.1f, 0.625f ), 1e-3f ) );
        // T * R * S: the tiling comes first, the offset last
        map.tiling[ 0 ] = 1.0f;
        map.tiling[ 1 ] = 0.5f;
        map.offset[ 0 ] = 0.25f;
        ASSERT_TRUE( Near( 0.4f, ReadSteps( mesh, map, 0.1f, 0.25f ), 1e-3f ) );

        TSampler sampler;
        TSampler::CSurface surface;
        surface.occlusion.picture = surface.metallicRoughness.picture = sampler.AddPicture( MakeSteps() );
        surface.occlusion.hasTransform = true;
        surface.occlusion.offset[ 0 ] = 0.5f;
        sampler.AddSurface( surface );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.SetGeometry( mesh ) && sampler.Sample( HitAt( 0.125f, 0.5f ), sample ) );
        ASSERT_TRUE( Near( 0.4f, sample.occlusion ) && Near( 0.0f, sample.roughness ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: wrap modes: repeat, mirror and clamp on both sides, and across the border between two texels" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        TSampler::CMap map;
        map.hasTransform = true;
        static const IMAGE::TWrapMode modes[ 3 ] = { IMAGE::WRAPMODE_REPEAT, IMAGE::WRAPMODE_MIRROR, IMAGE::WRAPMODE_CLAMP };
        // the texel before the first one, the texel behind the last one, and the border before the first one
        static const Float32 before[ 3 ] = { 0.6f, 0.0f, 0.0f }, behind[ 3 ] = { 0.0f, 0.6f, 0.6f }, border[ 3 ] = { 0.3f, 0.0f, 0.0f };
        for ( UInt32 m=0; m<3; ++m )
        {
            map.wrapS = modes[ m ];
            map.offset[ 0 ] = -1.0f;
            ASSERT_TRUE( Near( before[ m ], ReadSteps( mesh, map, 0.875f ) ) );
            map.offset[ 0 ] = 1.0f;
            ASSERT_TRUE( Near( behind[ m ], ReadSteps( mesh, map, 0.125f ) ) );
            map.offset[ 0 ] = 0.0f;
            ASSERT_TRUE( Near( border[ m ], ReadSteps( mesh, map, 0.0f ) ) );
        }
        // a second period of the mirror runs forward again
        map.wrapS = IMAGE::WRAPMODE_MIRROR;
        map.offset[ 0 ] = 2.0f;
        ASSERT_TRUE( Near( 0.2f, ReadSteps( mesh, map, 0.375f ) ) );
        // the two directions have their own mode: turned by a quarter the picture runs along v
        static const UInt8 column[ 2 ] = { 0, 255 };
        TSampler sampler;
        TSampler::CSurface surface;
        surface.occlusion.picture = sampler.AddPicture( MakeTexels( 1, 2, column, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE ) );
        surface.occlusion.hasTransform = true;
        surface.occlusion.offset[ 1 ] = 1.0f;
        surface.occlusion.wrapT = IMAGE::WRAPMODE_CLAMP;
        sampler.AddSurface( surface );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.SetGeometry( mesh ) && sampler.Sample( HitAt( 0.5f, 0.75f ), sample ) && Near( 1.0f, sample.occlusion ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: sets of texture coordinates: each map reads its own, and a map whose set the submesh lacks leaves the factor" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        for ( UInt32 v=0; v<4; ++v )
        {
            mesh.subMeshes[ 0 ].m_uvSets[ 2 ].push_back( 1.0f - mesh.subMeshes[ 0 ].m_uvSets[ 0 ][ v * 2 ] );
            mesh.subMeshes[ 0 ].m_uvSets[ 2 ].push_back( mesh.subMeshes[ 0 ].m_uvSets[ 0 ][ v * 2 + 1 ] );
        }
        TSampler::CMap map;
        ASSERT_TRUE( Near( 0.2f, ReadSteps( mesh, map, 0.375f ) ) );
        map.uvSet = 2;
        ASSERT_TRUE( Near( 0.4f, ReadSteps( mesh, map, 0.375f ) ) );
        map.uvSet = 1;
        ASSERT_TRUE( Near( 1.0f, ReadSteps( mesh, map, 0.375f ) ) );
        map.uvSet = 9;
        ASSERT_TRUE( Near( 1.0f, ReadSteps( mesh, map, 0.375f ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: vertex colours of three and four components multiply colour and opacity when the surface asks for it" )
    try
    {
        for ( UInt32 components=3; components<5; ++components )
        {
            CAssetMesh mesh;
            AddSquare( mesh );
            // the red follows x, the alpha is a half
            for ( UInt32 v=0; v<4; ++v )
                for ( UInt32 c=0; c<components; ++c )
                    mesh.subMeshes[ 0 ].m_colours.push_back( 0 == c ? mesh.subMeshes[ 0 ].m_positions[ v * 3 ] : ( 3 == c ? 0.5f : 1.0f ) );
            TSampler sampler;
            TSampler::CSurface surface;
            surface.alphaMode = ALPHAMODE_BLEND;
            surface.baseColourFactor[ 0 ] = 0.5f;
            sampler.AddSurface( surface );
            ASSERT_TRUE( sampler.SetGeometry( mesh ) );
            TSampler::CSample sample;
            ASSERT_TRUE( sampler.Sample( HitAt( 0.25f, 0.75f ), sample ) && Near( 0.5f, sample.colour[ 0 ] ) && Near( 1.0f, sample.opacity ) );
            sampler.Clear();
            surface.useVertexColours = true;
            sampler.AddSurface( surface );
            ASSERT_TRUE( sampler.SetGeometry( mesh ) && sampler.Sample( HitAt( 0.25f, 0.75f ), sample ) );
            ASSERT_TRUE( Near( 0.125f, sample.colour[ 0 ] ) && Near( 1.0f, sample.colour[ 1 ] ) && Near( 4 == components ? 0.5f : 1.0f, sample.opacity ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: normal pictures: the frame of the island counts, also a mirrored and a turned one, with and without tangents" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        AddSquare( mesh, true );
        AddSquare( mesh );
        // the third island is turned by a quarter: u runs along +y and v along +x
        for ( UInt32 v=0; v<4; ++v )
        {
            mesh.subMeshes[ 2 ].m_uvSets[ 0 ][ v * 2 ] = mesh.subMeshes[ 2 ].m_positions[ v * 3 + 1 ];
            mesh.subMeshes[ 2 ].m_uvSets[ 0 ][ v * 2 + 1 ] = mesh.subMeshes[ 2 ].m_positions[ v * 3 ];
        }
        // x 0.6 along u, y 0 and z 0.8; and y 0.6 against v
        static const UInt8 alongU[ 4 ] = { 204, 128, 230, 255 }, againstV[ 4 ] = { 128, 204, 230, 255 };
        const TVector3 expected[ 2 ][ 3 ] = { { TVector3( 0.6f, 0.0f, 0.8f ), TVector3( -0.6f, 0.0f, 0.8f ), TVector3( 0.0f, 0.6f, 0.8f ) },
                                              { TVector3( 0.0f, 0.6f, 0.8f ), TVector3( 0.0f, 0.6f, 0.8f ), TVector3( -0.6f, 0.0f, 0.8f ) } };
        for ( UInt32 withTangents=0; withTangents<2; ++withTangents )
        {
            if ( 1 == withTangents )
            {
                for ( UInt32 s=0; s<3; ++s )
                    ASSERT_TRUE( CMeshPreparation::GenerateTangents( mesh.subMeshes[ s ], 0 ) );
                ASSERT_TRUE( mesh.subMeshes[ 0 ].m_tangents[ 3 ] == -mesh.subMeshes[ 1 ].m_tangents[ 3 ] );
            }
            for ( UInt32 p=0; p<2; ++p )
            {
                TSampler sampler;
                TSampler::CSurface surface;
                surface.normal.picture = sampler.AddPicture( MakeTexels( 1, 1, 0 == p ? alongU : againstV ) );
                for ( UInt32 s=0; s<3; ++s )
                    sampler.AddSurface( surface );
                ASSERT_TRUE( sampler.SetGeometry( mesh ) );
                for ( UInt32 s=0; s<3; ++s )
                {
                    TSampler::CSample sample;
                    ASSERT_TRUE( sampler.Sample( HitAt( 0.3f, 0.6f, s ), sample ) );
                    ASSERT_TRUE( IsNear( expected[ p ][ s ], sample.normal ) );
                    ASSERT_TRUE( Near( 1.0f, sample.normal.GetLength(), 1e-5f ) );
                }
            }
        }
        // the scale works on x and y: atan( 0.5 * 0.6 / 0.8 )
        TSampler sampler;
        TSampler::CSurface surface;
        surface.normal.picture = sampler.AddPicture( MakeTexels( 1, 1, alongU ) );
        surface.normalScale = 0.5f;
        sampler.AddSurface( surface );
        TVector3 normal;
        ASSERT_TRUE( sampler.SetGeometry( mesh ) && sampler.SampleNormal( HitAt( 0.3f, 0.6f ), normal ) );
        ASSERT_TRUE( IsNear( TVector3( 0.3511f, 0.0f, 0.9363f ), normal ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: a normal picture without a blue channel gets its z from x and y" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        static const UInt8 twoChannels[ 8 ] = { 204, 128, 0, 255, 204, 128, 0, 255 };
        for ( UInt32 footprint=0; footprint<3; ++footprint )
        {
            TSampler sampler;
            TSampler::CSurface surface;
            surface.normal.picture = sampler.AddPicture( MakeTexels( 2, 1, twoChannels ) );
            sampler.AddSurface( surface );
            TVector3 normal;
            ASSERT_TRUE( sampler.SetGeometry( mesh ) && sampler.SampleNormal( HitAt( 0.3f, 0.6f, 0, 0.7f * (Float32) footprint ), normal ) );
            ASSERT_TRUE( IsNear( TVector3( 0.6f, 0.0f, 0.8f ), normal ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: vertex normals are blended and brought to unit length; without them the normal is that of the triangle" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        CAssetSubMesh::TFloatVector& normals = mesh.subMeshes[ 0 ].m_normals;
        // the corners at x = 1 look along +X
        normals[ 3 ] = normals[ 6 ] = 1.0f;
        normals[ 5 ] = normals[ 8 ] = 0.0f;
        TSampler sampler;
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        TVector3 normal;
        ASSERT_TRUE( sampler.SampleNormal( HitAt( 0.5f, 0.25f ), normal ) && IsNear( TVector3( 0.70711f, 0.0f, 0.70711f ), normal, 1e-4f ) );
        ASSERT_TRUE( sampler.GetFaceNormal( 0, 0, normal ) && IsNear( TVector3( 0.0f, 0.0f, 1.0f ), normal, 1e-6f ) );
        normals.clear();
        ASSERT_TRUE( sampler.SampleNormal( HitAt( 0.5f, 0.25f ), normal ) && IsNear( TVector3( 0.0f, 0.0f, 1.0f ), normal, 1e-6f ) );
        mesh.subMeshes[ 0 ].ReverseWinding();
        ASSERT_TRUE( sampler.SampleNormal( HitAt( 0.5f, 0.25f ), normal ) && IsNear( TVector3( 0.0f, 0.0f, -1.0f ), normal, 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: the footprint chooses the mipmap by the texels per unit of the triangle and the tiling" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        // columns of 0 and 1 in 16 x 16 texels: every mipmap is a half
        GUCEF::vector< UInt8 > stripes( 256 );
        for ( size_t i=0; i<stripes.size(); ++i )
            stripes[ i ] = 0 == i % 2 ? 0 : 255;
        TSampler sampler;
        TSampler::CSurface surface;
        surface.occlusion.picture = sampler.AddPicture( MakeTexels( 16, 16, &stripes[ 0 ], IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE ) );
        sampler.AddSurface( surface );
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        const Float32 white = 3.5f / 16.0f, texel = 1.0f / 16.0f;
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f ), sample ) && Near( 1.0f, sample.occlusion ) );
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, texel ), sample ) && Near( 1.0f, sample.occlusion, 1e-3f ) );
        // half way between two levels, by the logarithm
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, texel * 1.41421356f ), sample ) && Near( 0.75f, sample.occlusion, 5e-3f ) );
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, texel * 2.0f ), sample ) && Near( 0.5f, sample.occlusion, 5e-3f ) );
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, 1000.0f ), sample ) && Near( 0.5f, sample.occlusion, 5e-3f ) );
        // a mesh of twice the size has half the texels per unit
        CAssetMesh large( mesh );
        for ( size_t i=0; i<large.subMeshes[ 0 ].m_positions.size(); ++i )
            large.subMeshes[ 0 ].m_positions[ i ] *= 2.0f;
        ASSERT_TRUE( sampler.SetGeometry( large ) );
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, texel * 2.0f ), sample ) && Near( 1.0f, sample.occlusion, 1e-3f ) );
        ASSERT_TRUE( sampler.Sample( HitAt( white, 0.5f, 0, texel * 4.0f ), sample ) && Near( 0.5f, sample.occlusion, 5e-3f ) );

        // tiled three times a footprint of a texel covers three
        TSampler tiled;
        ASSERT_TRUE( tiled.GetUsesMipmaps() );
        surface.occlusion.hasTransform = true;
        surface.occlusion.tiling[ 0 ] = surface.occlusion.tiling[ 1 ] = 3.0f;
        ASSERT_TRUE( 0 == tiled.AddPicture( MakeTexels( 16, 16, &stripes[ 0 ], IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE ) ) );
        tiled.AddSurface( surface );
        ASSERT_TRUE( tiled.SetGeometry( mesh ) && tiled.Sample( HitAt( white / 3.0f, 0.5f, 0, texel ), sample ) && Near( 0.5f, sample.occlusion, 5e-3f ) );
        // without mipmaps the largest picture is read
        TSampler plain;
        plain.SetUsesMipmaps( false );
        plain.AddPicture( MakeTexels( 16, 16, &stripes[ 0 ], IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE ) );
        plain.AddSurface( surface );
        ASSERT_TRUE( plain.SetGeometry( mesh ) && plain.Sample( HitAt( white / 3.0f, 0.5f, 0, 1000.0f ), sample ) && Near( 1.0f, sample.occlusion, 1e-3f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: mipmaps: colour in linear light and weighted by the opacity where that counts, normals of unit length" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        static const UInt8 blackWhite[ 6 ] = { 0, 0, 0, 255, 255, 255 };
        static const UInt8 redHole[ 8 ] = { 255, 0, 0, 0, 0, 255, 0, 255 };
        static const UInt8 ridge[ 6 ] = { 204, 128, 230, 51, 128, 230 };
        TSampler sampler;
        TSampler::CSurface surface;
        surface.baseColour.picture = sampler.AddPicture( MakeTexels( 2, 1, blackWhite, IMAGE::PSF_RGB ) );
        surface.normal.picture = sampler.AddPicture( MakeTexels( 2, 1, ridge, IMAGE::PSF_RGB ) );
        sampler.AddSurface( surface );
        AddSquare( mesh );
        AddSquare( mesh );
        surface = TSampler::CSurface();
        surface.baseColour.picture = sampler.AddPicture( MakeTexels( 2, 1, redHole ) );
        surface.alphaMode = ALPHAMODE_MASK;
        sampler.AddSurface( surface );
        surface.alphaMode = ALPHAMODE_OPAQUE;
        sampler.AddSurface( surface );
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.Sample( HitAt( 0.2f, 0.5f, 0, 100.0f ), sample ) );
        ASSERT_TRUE( Near( 0.5f, sample.colour[ 0 ], 0.01f ) && IsNear( TVector3( 0.0f, 0.0f, 1.0f ), sample.normal ) );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.2f, 0.5f, 1, 100.0f ), sample ) );
        ASSERT_TRUE( Near( 0.0f, sample.colour[ 0 ], 0.01f ) && Near( 1.0f, sample.colour[ 1 ], 0.01f ) && Near( 0.5f, sample.opacity, 0.01f ) );
        // the opacity of an opaque surface means nothing, so it weighs nothing
        ASSERT_TRUE( sampler.Sample( HitAt( 0.2f, 0.5f, 2, 100.0f ), sample ) );
        ASSERT_TRUE( Near( 0.5f, sample.colour[ 0 ], 0.01f ) && Near( 0.5f, sample.colour[ 1 ], 0.01f ) && 1.0f == sample.opacity );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: hits outside the mesh, triangles with a missing vertex and unsupported pictures are refused; odd coordinates are not" )
    try
    {
        CAssetMesh mesh;
        AddSquare( mesh );
        TSampler sampler;
        TSampler::CSample sample;
        sample.roughness = 7.0f;
        ASSERT_FALSE( sampler.Sample( TSampler::CHit(), sample ) );
        ASSERT_FALSE( sampler.SetGeometry( CAssetMesh() ) );
        ASSERT_TRUE( GUCEF_NULL == sampler.GetMesh() );
        mesh.subMeshes[ 0 ].m_indices[ 5 ] = 99;
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        TSampler::CHit hit;
        ASSERT_TRUE( sampler.Sample( hit, sample ) && 1.0f == sample.roughness );
        sample.roughness = 7.0f;
        hit.triangle = 1;
        ASSERT_FALSE( sampler.Sample( hit, sample ) );
        hit.triangle = 2;
        ASSERT_FALSE( sampler.Sample( hit, sample ) );
        hit.triangle = 0;
        hit.subMesh = 1;
        ASSERT_FALSE( sampler.Sample( hit, sample ) );
        ASSERT_TRUE( 7.0f == sample.roughness );

        static const UInt8 bytes[ 16 ] = { 0, 0, 255, 0 };
        ASSERT_TRUE( -1 == sampler.AddPicture( IMAGE::TPixelMapPtr() ) );
        ASSERT_TRUE( -1 == sampler.AddPicture( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( bytes, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 ) ) ) );
        // blue first: read in the order red green blue
        TSampler::CSurface surface;
        surface.baseColour.picture = sampler.AddPicture( MakeTexels( 1, 1, bytes, IMAGE::PSF_BGR ) );
        surface.baseColour.hasTransform = true;
        surface.baseColour.tiling[ 0 ] = 1.0e30f;
        ASSERT_TRUE( 0 == surface.baseColour.picture );
        sampler.AddSurface( surface );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.5f, 0.25f ), sample ) && Near( 1.0f, sample.colour[ 0 ] ) && Near( 0.0f, sample.colour[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: a mesh of a scene: factors and pictures of its material, the operations of a texture, pictures kept for the next mesh" )
    try
    {
        const CORE::CString folder = MakeWorkFolder( "surfacesampler" );
        ASSERT_TRUE( WriteTestPng( "work/surfacesampler/colour.png", 2, 2, 255, 0, 0, 255 ) && WriteTestPng( "work/surfacesampler/normal.png", 2, 2, 128, 51, 230, 255 ) );
        CAssetScene scene;
        MakeScene( scene, "work/surfacesampler/colour.png" );
        CAssetTexture normalTexture;
        normalTexture.m_name = "relief";
        normalTexture.m_sources.push_back( "work/surfacesampler/normal.png" );
        normalTexture.AddGreenFlip();
        scene.m_textures.push_back( normalTexture );
        CAssetMaterial& material = scene.m_materials[ 0 ];
        material.m_normalTexture = CAssetTextureReference( 1 );
        material.m_baseColorFactor[ 0 ] = 0.5f;
        material.m_roughnessFactor = 0.25f;
        material.m_metallicFactor = 0.75f;
        material.m_emissiveFactor[ 1 ] = 0.5f;
        material.m_emissiveStrength = 4.0f;
        material.m_doubleSided = true;

        TSampler sampler;
        CConversionReport report;
        CORE::CString problem;
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) );
        ASSERT_TRUE( 1 == sampler.GetSurfaceCount() && sampler.GetSurface( 0 ).doubleSided && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.Sample( HitAt( 0.4f, 0.2f ), sample ) );
        ASSERT_TRUE( Near( 0.5f, sample.colour[ 0 ] ) && Near( 0.0f, sample.colour[ 1 ] ) && Near( 0.25f, sample.roughness ) && Near( 0.75f, sample.metalness ) );
        ASSERT_TRUE( Near( 2.0f, sample.emission[ 1 ] ) && Near( 0.0f, sample.emission[ 0 ] ) );
        // the green of the file points down, the operation turns it up
        ASSERT_TRUE( IsNear( TVector3( 0.0f, 0.6f, 0.8f ), sample.normal ) );

        // the pictures stay while the files go
        ASSERT_TRUE( CORE::DeleteFile( WorkDiskPath( "surfacesampler/colour.png" ) ) && CORE::DeleteFile( WorkDiskPath( "surfacesampler/normal.png" ) ) );
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.4f, 0.2f ), sample ) && Near( 0.0f, sample.colour[ 1 ] ) );
        // only the maps that are asked for: the missing picture is not looked for
        sampler.Clear();
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem, TSampler::MAP_OCCLUSION ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem, TSampler::MAP_COLOUR ) && 1 == report.GetItemCount( REPORTITEM_WARNING ) );
        ASSERT_TRUE( sampler.Sample( HitAt( 0.4f, 0.2f ), sample ) && Near( 1.0f, sample.colour[ 1 ] ) );
        // a texture that is known to be missing gives no second message
        scene.m_textures[ 0 ].m_missing = true;
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem, TSampler::MAP_COLOUR ) && 1 == report.GetItemCount( REPORTITEM_WARNING ) );
        // an unlit material has its colour only
        material.m_unlit = true;
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) && sampler.Sample( HitAt( 0.4f, 0.2f ), sample ) );
        ASSERT_TRUE( Near( 0.5f, sample.colour[ 0 ] ) && 0.0f == sample.emission[ 1 ] && 0.0f == sample.metalness && IsNear( TVector3( 0.0f, 0.0f, 1.0f ), sample.normal ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: a picture with channels of 16 bits is read as one of 8 bits" )
    try
    {
        // a TIFF of one texel: red 65535, green 51 * 257, blue 0
        static const UInt8 file[ 134 ] = { 73, 73, 42, 0, 8, 0, 0, 0, 9, 0, 0, 1, 3, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1,
                                          3, 0, 1, 0, 0, 0, 1, 0, 0, 0, 2, 1, 3, 0, 3, 0, 0, 0, 122, 0, 0, 0, 3, 1,
                                          3, 0, 1, 0, 0, 0, 1, 0, 0, 0, 6, 1, 3, 0, 1, 0, 0, 0, 2, 0, 0, 0, 17, 1,
                                          4, 0, 1, 0, 0, 0, 128, 0, 0, 0, 21, 1, 3, 0, 1, 0, 0, 0, 3, 0, 0, 0, 22, 1,
                                          3, 0, 1, 0, 0, 0, 1, 0, 0, 0, 23, 1, 4, 0, 1, 0, 0, 0, 6, 0, 0, 0, 0, 0,
                                          0, 0, 16, 0, 16, 0, 16, 0, 255, 255, 51, 51, 0, 0 };
        MakeWorkFolder( "surfacesampler16" );
        CORE::CDynamicBuffer bytes;
        bytes.CopyFrom( sizeof( file ), file );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/surfacesampler16/colour.tif", bytes, 0, true ) );
        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( CTextureBaker::LoadPicture( "work/surfacesampler16/colour.tif", picture ) && GUCEF_DATATYPE_UINT16 == picture->GetPixelComponentDataType() );
        CAssetScene scene;
        MakeScene( scene, "work/surfacesampler16/colour.tif" );
        TSampler sampler;
        CConversionReport report;
        CORE::CString problem;
        TSampler::CSample sample;
        ASSERT_TRUE( sampler.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        // sRGB 51 is 0.033105 in linear light
        ASSERT_TRUE( sampler.Sample( HitAt( 0.4f, 0.2f ), sample ) && Near( 1.0f, sample.colour[ 0 ] ) && Near( 0.033105f, sample.colour[ 1 ] ) && Near( 0.0f, sample.colour[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSurfaceSampler: materials without a fixed surface are refused with the reason" )
    try
    {
        CAssetScene scene;
        MakeScene( scene, "work/surfacesampler/none.png" );
        const CAssetMaterial plain( scene.m_materials[ 0 ] );
        scene.m_materials[ 0 ].m_domain = CAssetMaterial::DOMAIN_DECAL;
        ASSERT_TRUE( IsRefused( scene, "paint" ) );
        scene.m_materials[ 0 ] = plain;
        scene.m_materials[ 0 ].m_extensions.AddChild( "GUCEF_material_graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( IsRefused( scene, "material graph" ) );
        scene.m_materials[ 0 ] = plain;
        scene.m_materials[ 0 ].m_baseColorTexture.texCoord = 4;
        ASSERT_TRUE( IsRefused( scene, "UV set 4" ) );
        scene.m_materials[ 0 ] = plain;
        scene.m_textures[ 0 ].m_shape = TEXTURESHAPE_CUBE;
        for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
            scene.m_textures[ 0 ].m_faceFiles.push_back( "work/surfacesampler/face.png" );
        ASSERT_TRUE( IsRefused( scene, "cube texture" ) );
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices.clear();
        ASSERT_TRUE( IsRefused( scene, "no triangles" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
