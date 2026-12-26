/*
 *  AssetConverterLib tests: the tuning of baked colours, and masks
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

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

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#include "AssetConverterLib_CSurfaceTransferBaker.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETUNER_H
#include "AssetConverterLib_CSurfaceTuner.h"
#define ASSETCONVERTERLIB_CSURFACETUNER_H
#endif /* ASSETCONVERTERLIB_CSURFACETUNER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "TestAssetConverterSupport.h"
#include "TestSurfaceTuner.h"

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

typedef MATH::TFloat32Vector3D TVector3;

/** Adds a square of one quad with its texture coordinates in a column of the texture */
void
AddSquare( CAssetSubMesh& subMesh, const TVector3& corner, const TVector3& along, const TVector3& up, Float32 left, Float32 right )
{GUCEF_TRACE;

    TVector3 n = along.Cross( up );
    n.TryNormalize( n, 1.0e-6f );
    const UInt32 first = subMesh.GetVertexCount();
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 u = 1 == c || 2 == c ? 1.0f : 0.0f, v = c >= 2 ? 1.0f : 0.0f;
        const TVector3 p = corner + along * u + up * v;
        const Float32 values[ 6 ] = { p.x, p.y, p.z, n.x, n.y, n.z };
        subMesh.m_positions.insert( subMesh.m_positions.end(), values, values + 3 );
        subMesh.m_normals.insert( subMesh.m_normals.end(), values + 3, values + 6 );
        subMesh.m_uvSets[ 0 ].push_back( left + ( right - left ) * u );
        subMesh.m_uvSets[ 0 ].push_back( v );
    }
    static const UInt32 corners[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    for ( UInt32 c=0; c<6; ++c )
        subMesh.m_indices.push_back( first + corners[ c ] );
}

/** Two walls of 1 x 1 that meet in a right angle: at an edge, or in a crease */
CAssetMesh
MakeCorner( bool isCrease )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    const Float32 back = isCrease ? 1.0f : -1.0f;
    AddSquare( subMesh, TVector3( -1.0f, 0.0f, 0.0f ), TVector3( 1.0f, 0.0f, 0.0f ), TVector3( 0.0f, 1.0f, 0.0f ), 0.0f, 0.5f );
    AddSquare( subMesh, TVector3( 0.0f, 0.0f, 0.0f ), TVector3( 0.0f, 0.0f, back ), TVector3( 0.0f, 1.0f, 0.0f ), 0.5f, 1.0f );
    CAssetMesh mesh;
    mesh.subMeshes.push_back( subMesh );
    CMeshPreparation::GenerateTangents( mesh.subMeshes[ 0 ], 0 );
    return mesh;
}

/** Bakes a mesh of an even grey onto itself */
bool
BakeGrey( const CAssetMesh& mesh, const CSurfaceTransferSettings& settings, CSurfaceTransferBaker::CResult& result, UInt32 threadCount = 0 )
{GUCEF_TRACE;

    CMaterialSurfaceSampler source;
    CMaterialSurfaceSampler::CSurface surface;
    surface.baseColourFactor[ 0 ] = surface.baseColourFactor[ 1 ] = surface.baseColourFactor[ 2 ] = 0.5f;
    source.AddSurface( surface );
    if ( !source.SetGeometry( mesh ) )
        return false;
    CSurfaceTransferBaker::CInput input;
    input.source = &source;
    input.target = &mesh;
    input.side = 128;
    input.threadCount = threadCount;
    CORE::CString problem;
    return CSurfaceTransferBaker::Bake( input, settings, result, problem );
}

/** The linear red of a texel against the 0.5 of the source */
Float32
GetFactorAt( const CSurfaceTransferBaker::CResult& result, Float32 u, Float32 v )
{GUCEF_TRACE;

    if ( result.colour.IsNULL() )
        return result.colourFactor[ 0 ] / 0.5f;
    const UInt32 x = (UInt32) ( u * 128.0f ), y = (UInt32) ( v * 128.0f );
    return MATH::SrgbToLinear( (Float32) Texels( *result.colour )[ ( (size_t) y * 128 + x ) * result.colour->GetNumberOfChannelsPerPixel() ] / 255.0f ) / 0.5f;
}

CSurfaceTransferSettings
MakeSettings( Float32 occlusion, Float32 height, Float32 curvature )
{GUCEF_TRACE;

    CSurfaceTransferSettings settings;
    settings.m_colourOcclusion = occlusion;
    settings.m_heightGradient = height;
    settings.m_curvature = curvature;
    settings.m_compares = false;
    return settings;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformSurfaceTunerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SurfaceTuner" );

    GUCEF_TESTFW_TESTCASE( "SurfaceTuner: strengths of 0 change nothing, and each strength does its part" )
    try
    {
        const CSurfaceTuner none( MakeSettings( 0.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( !none.IsActive() && 1.0f == none.GetFactor( 0.0f, 0.0f, -1.0f ) && none.ToString().IsNULLOrEmpty() );
        const CSurfaceTuner all( ( CSurfaceTransferSettings() ) );
        ASSERT_TRUE( all.IsActive() && all.UsesOcclusion() && all.UsesCurvature() );
        const CSurfaceTuner occlusion( MakeSettings( 0.35f, 0.0f, 0.0f ) ), height( MakeSettings( 0.0f, 0.1f, 0.0f ) ), curvature( MakeSettings( 0.0f, 0.0f, 0.1f ) );
        ASSERT_TRUE( Near( 0.65f, occlusion.GetFactor( 0.0f, 0.0f, 1.0f ) ) && Near( 1.0f, occlusion.GetFactor( 1.0f, 0.0f, 1.0f ) ) );
        ASSERT_TRUE( Near( 0.9f, height.GetFactor( 0.0f, 0.0f, 1.0f ) ) && Near( 1.05f, height.GetFactor( 0.0f, 1.0f, 1.0f ) ) );
        ASSERT_TRUE( Near( 1.1f, curvature.GetFactor( 0.0f, 0.0f, 1.0f ) ) && Near( 0.9f, curvature.GetFactor( 0.0f, 0.0f, -2.0f ) ) );
        ASSERT_TRUE( height.ToString().HasSubstr( "height" ) >= 0 && height.ToString().HasSubstr( "occlusion" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: an edge gets lighter, a crease darker, and the colour follows the height; without strengths it stays even" )
    try
    {
        CSurfaceTransferBaker::CResult plain, edge, crease, low, shade;
        const CAssetMesh convex = MakeCorner( false ), concave = MakeCorner( true );
        ASSERT_TRUE( BakeGrey( concave, MakeSettings( 0.0f, 0.0f, 0.0f ), plain ) );
        ASSERT_TRUE( plain.colour.IsNULL() && Near( 0.5f, plain.colourFactor[ 0 ], 0.005f ) );
        // the walls meet at the middle of the texture; the points of the squares of texels are farther from it on the left
        ASSERT_TRUE( BakeGrey( convex, MakeSettings( 0.0f, 0.0f, 1.0f ), edge ) && BakeGrey( concave, MakeSettings( 0.0f, 0.0f, 1.0f ), crease ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTunerTests: factor " << GetFactorAt( edge, 0.497f, 0.5f ) << " at an edge, " << GetFactorAt( crease, 0.497f, 0.5f ) << " in a crease" );
        ASSERT_TRUE( GetFactorAt( edge, 0.497f, 0.5f ) > 1.1f && GetFactorAt( edge, 0.503f, 0.5f ) > 1.2f && Near( 1.0f, GetFactorAt( edge, 0.25f, 0.5f ), 0.02f ) );
        ASSERT_TRUE( GetFactorAt( crease, 0.497f, 0.5f ) < 0.9f && GetFactorAt( crease, 0.503f, 0.5f ) < 0.8f && Near( 1.0f, GetFactorAt( crease, 0.25f, 0.5f ), 0.02f ) );

        ASSERT_TRUE( BakeGrey( convex, MakeSettings( 0.0f, 0.1f, 0.0f ), low ) );
        ASSERT_TRUE( Near( 0.9f, GetFactorAt( low, 0.25f, 0.005f ), 0.02f ) && Near( 1.05f, GetFactorAt( low, 0.25f, 0.995f ), 0.02f ) && Near( 0.975f, GetFactorAt( low, 0.75f, 0.5f ), 0.02f ) );
        ASSERT_TRUE( BakeGrey( concave, MakeSettings( 0.35f, 0.0f, 0.0f ), shade ) );
        ASSERT_TRUE( GetFactorAt( shade, 0.49f, 0.5f ) < 0.9f && Near( 1.0f, GetFactorAt( shade, 0.1f, 0.5f ), 0.02f ) );

        // the same bytes with one thread
        CSurfaceTransferBaker::CResult one, many;
        ASSERT_TRUE( BakeGrey( concave, CSurfaceTransferSettings(), one, 1 ) && BakeGrey( concave, CSurfaceTransferSettings(), many, 4 ) );
        ASSERT_TRUE( !one.colour.IsNULL() && !many.colour.IsNULL() && std::equal( Texels( *one.colour ), Texels( *one.colour ) + 128 * 128 * 3, Texels( *many.colour ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material: masks are written and read again, count for its appearance and keep their texture" )
    try
    {
        CAssetScene scene;
        scene.m_textures.resize( 3 );
        CAssetMaterial material;
        material.m_name = "painted";
        material.m_masks.push_back( CAssetMaterialMask( "team", CAssetTextureReference( 2, 1 ) ) );
        CORE::CDataNode node( "material", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( material.Serialize( node ) );
        CAssetMaterial read;
        ASSERT_TRUE( read.Deserialize( node ) && 1 == read.m_masks.size() && read.HasSameAppearance( material ) );
        ASSERT_TRUE( GUCEF_NULL != read.FindMask( "team" ) && GUCEF_NULL == read.FindMask( "other" ) && 1 == read.FindMask( "team" )->m_texture.texCoord );
        read.m_masks[ 0 ].m_name = "other";
        ASSERT_FALSE( read.HasSameAppearance( material ) );
        scene.m_materials.push_back( material );
        ASSERT_TRUE( 2 == scene.RemoveUnusedTextures() && 0 == scene.m_materials[ 0 ].m_masks[ 0 ].m_texture.textureIndex );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: masks go along as data, from the material or from what its source names, and unlit colours are not tuned" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "masks" );
        // the left half of the mask is 64, which is another value as a colour
        GUCEF::vector< UInt8 > texels;
        for ( UInt32 i=0; i<32*32; ++i )
            texels.insert( texels.end(), 3, i % 32 < 16 ? 64 : 200 );
        const IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( &texels[ 0 ], 32, 32, IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
        ASSERT_TRUE( CTextureBaker::SavePng( "work/masks/team.png", *picture ) );
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene;
            CAssetMaterial material;
            material.m_unlit = 1 == r;
            if ( 0 == r )
            {
                CAssetTexture texture;
                texture.m_sources.push_back( "work/masks/team.png" );
                texture.m_usage = TEXTUREUSAGE_MASK;
                scene.m_textures.push_back( texture );
                material.m_masks.push_back( CAssetMaterialMask( "team", CAssetTextureReference( 0 ) ) );
            }
            else
                material.m_source.textures.SetAttribute( "team", "work/masks/team.png" );
            scene.m_materials.push_back( material );
            CAssetMesh mesh = MakeCorner( true );
            mesh.name = "Corner";
            mesh.subMeshes[ 0 ].m_tangents.clear();
            mesh.subMeshes[ 0 ].m_materialIndex = 0;
            scene.m_meshes.push_back( mesh );
            scene.m_nodes[ scene.AddNode( "Corner" ) ].mesh = 0;

            CSurfaceTransferSettings settings;
            settings.m_method = CSurfaceTransferSettings::METHOD_REBAKE;
            settings.m_textureSize = 64;
            settings.m_compares = false;
            settings.m_masks.push_back( "team" );
            settings.m_masks.push_back( "unknown" );
            CConversionReport report;
            ASSERT_TRUE( 1 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/masks/out", "corner" + CORE::UInt32ToString( r ), report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_WARNING ) && 1 == scene.m_materials.size() && 1 == scene.m_materials[ 0 ].m_masks.size() && "team" == scene.m_materials[ 0 ].m_masks[ 0 ].m_name );
            const CAssetTexture& made = scene.m_textures[ scene.m_materials[ 0 ].m_masks[ 0 ].m_texture.textureIndex ];
            IMAGE::TPixelMapPtr mask;
            ASSERT_TRUE( TEXTUREUSAGE_MASK == made.m_usage && CTextureBaker::LoadPicture( made.m_sources[ 0 ], mask ) && 64 == mask->GetWidthInPixels() );
            const UInt32 channels = mask->GetNumberOfChannelsPerPixel();
            ASSERT_TRUE( 64 == Texels( *mask )[ ( 32 * 64 + 10 ) * channels ] && 200 == Texels( *mask )[ ( 32 * 64 + 50 ) * channels ] );
            const CORE::CString extras = CCanonicalJson::ToJson( scene.m_extras );
            ASSERT_TRUE( ( 0 == r ) == ( extras.HasSubstr( "tuning" ) >= 0 ) && ( 0 == r ) == scene.m_materials[ 0 ].m_baseColorTexture.IsUsed() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
