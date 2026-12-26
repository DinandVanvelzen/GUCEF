/*
 *  AssetConverterLib_TestApp: tests of the size of textures from the surface and the view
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

#include "gucef_test_framework.h"

#include "TestAssetConverterSupport.h"
#include "TestTextureSizeRule.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The size of a pixel of the examples, in metres */
const Float32 ExamplePixel = 0.0084f;

/*-------------------------------------------------------------------------*/

/** A mesh of one square of the given area that covers the part of the texture in both of its UV sets */
CAssetMesh
MakeSquare( Float32 area, Float32 cover, Int32 material )
{GUCEF_TRACE;

    const Float32 side = sqrtf( area );
    const Float32 uvSide = sqrtf( cover );
    CAssetSubMesh subMesh;
    subMesh.m_materialIndex = material;
    for ( UInt32 v=0; v<4; ++v )
    {
        const Float32 x = 1 == v || 2 == v ? 1.0f : 0.0f;
        const Float32 y = v > 1 ? 1.0f : 0.0f;
        subMesh.m_positions.push_back( x * side );
        subMesh.m_positions.push_back( 0.0f );
        subMesh.m_positions.push_back( y * side );
        subMesh.m_uvSets[ 0 ].push_back( x * uvSide );
        subMesh.m_uvSets[ 0 ].push_back( y * uvSide );
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.m_indices.assign( indices, indices + 6 );
    CAssetMesh mesh;
    mesh.subMeshes.push_back( subMesh );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** Adds a texture and a material that has it as its colour; the index of both */
Int32
AddMaterial( CAssetScene& scene, const CORE::CString& name )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.m_name = name;
    scene.m_textures.push_back( texture );
    CAssetMaterial material;
    material.m_name = name;
    material.m_baseColorTexture = CAssetTextureReference( (Int32) scene.m_textures.size() - 1 );
    scene.m_materials.push_back( material );
    return (Int32) scene.m_materials.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
AddShownMesh( CAssetScene& scene, const CAssetMesh& mesh, Float32 scale )
{GUCEF_TRACE;

    scene.m_meshes.push_back( mesh );
    CAssetNode node;
    node.mesh = (Int32) scene.m_meshes.size() - 1;
    node.transform.scale = MATH::TFloat32Vector3D( scale, scale, scale );
    scene.m_nodes.push_back( node );
}

/*-------------------------------------------------------------------------*/

CCookProfile
MakeProfile( Float32 texelsPerPixel )
{GUCEF_TRACE;

    CCookProfile profile;
    profile.m_pixelSizeAtNearest = ExamplePixel;
    profile.m_texelsPerPixel = texelsPerPixel;
    return profile;
}

/*-------------------------------------------------------------------------*/

/** The sizes that the textures of the scene get */
UInt32
Apply( CAssetScene& scene, const CCookProfile& profile, CConversionReport& report )
{GUCEF_TRACE;

    report.SelectAsset( "asset" );
    return CTextureSizeRule::Apply( scene, profile, "test", "asset", report );
}

/*-------------------------------------------------------------------------*/

/** The largest side of a picture that a cooker wrote, 0 without one */
UInt32
GetSideOf( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return 0;
    return picture->GetWidthInPixels() > picture->GetHeightInPixels() ? picture->GetWidthInPixels() : picture->GetHeightInPixels();
}

} // namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTextureSizeRuleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture size rule: the side follows from the surface, the cover and the view, to the nearest power of two" )
    try
    {
        const Float64 cover = CTextureSizeRule::CoverOfNewLayout;
        ASSERT_TRUE( fabs( CTextureSizeRule::GetExactSide( 3.0, cover, 0.0084, 1.0 ) - 246.0 ) < 3.0 );
        ASSERT_TRUE( fabs( CTextureSizeRule::GetExactSide( 3.0, cover, 0.0084, 1.5 ) - 369.0 ) < 4.0 );
        ASSERT_TRUE( 256 == CTextureSizeRule::GetSide( 3.0, cover, 0.0084, 1.0 ) && 512 == CTextureSizeRule::GetSide( 3.0, cover, 0.0084, 1.5 ) );
        ASSERT_TRUE( 512 == CTextureSizeRule::ToPowerOfTwo( 366.0 ) && 256 == CTextureSizeRule::ToPowerOfTwo( 360.0 ) && 256 == CTextureSizeRule::ToPowerOfTwo( 256.0 ) );
        ASSERT_TRUE( CTextureSizeRule::LeastSide == CTextureSizeRule::ToPowerOfTwo( 0.5 ) );
        ASSERT_TRUE( 0 == CTextureSizeRule::GetSide( 0.0, cover, 0.0084, 1.0 ) && 0 == CTextureSizeRule::GetSide( 3.0, 0.0, 0.0084, 1.0 ) && 0 == CTextureSizeRule::GetSide( 3.0, cover, 0.0, 1.0 ) );
        ASSERT_TRUE( fabs( CTextureSizeRule::GetTexelsPerMetre( 512, 4.0, 1.0 ) - 256.0 ) < 1e-6 && 0.0 == CTextureSizeRule::GetTexelsPerMetre( 512, 0.0, 1.0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture size rule: the scale of a profile makes a texture smaller that is below the limit already, and no texture gets larger" )
    try
    {
        CCookProfile profile;
        profile.m_maxTextureSize = 2048;
        ASSERT_TRUE( 1024 == CTextureSizeRule::FitSide( 1024, 0, profile ) && 2048 == CTextureSizeRule::FitSide( 4096, 0, profile ) );
        ASSERT_TRUE( 512 == CTextureSizeRule::FitSide( 1024, 512, profile ) && 256 == CTextureSizeRule::FitSide( 256, 512, profile ) && 2048 == CTextureSizeRule::FitSide( 4096, 4096, profile ) );
        profile.m_textureScale = 0.5f;
        ASSERT_TRUE( 512 == CTextureSizeRule::FitSide( 1024, 0, profile ) && 1024 == CTextureSizeRule::FitSide( 4096, 0, profile ) );
        ASSERT_TRUE( 256 == CTextureSizeRule::FitSide( 1024, 512, profile ) && 256 == CTextureSizeRule::FitSide( 256, 512, profile ) && 2048 == CTextureSizeRule::FitSide( 4096, 4096, profile ) );
        // few texels have a meaning each
        ASSERT_TRUE( 64 == CTextureSizeRule::FitSide( 100, 0, profile ) && 64 == CTextureSizeRule::FitSide( 64, 0, profile ) && 16 == CTextureSizeRule::FitSide( 16, 0, profile ) );
        profile.m_maxTextureSize = 0;
        ASSERT_TRUE( 2048 == CTextureSizeRule::FitSide( 4096, 0, profile ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture size rule: a texture gets the size of the place that needs the most, and the report has its texels per metre" )
    try
    {
        CAssetScene scene;
        const Int32 shared = AddMaterial( scene, "shared" );
        const Int32 small = AddMaterial( scene, "small" );
        AddShownMesh( scene, MakeSquare( 0.1f, 0.7f, shared ), 1.0f );
        AddShownMesh( scene, MakeSquare( 3.0f, 0.7f, shared ), 1.0f );
        AddShownMesh( scene, MakeSquare( 0.1f, 0.7f, small ), 1.0f );
        CAssetScene plain( scene );
        CConversionReport report;
        ASSERT_TRUE( 2 == Apply( scene, MakeProfile( 1.5f ), report ) );
        ASSERT_TRUE( 512 == scene.m_textures[ shared ].m_maxSize && 64 == scene.m_textures[ small ].m_maxSize );
        ASSERT_TRUE( 1 == report.GetEntries().size() && 1 == report.GetEntries()[ 0 ].items.size() );
        const CORE::CString text = report.GetEntries()[ 0 ].items[ 0 ].message;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TextureSizeRuleTests: " << text );
        ASSERT_TRUE( text.HasSubstr( "512 texels a side", true ) >= 0 && text.HasSubstr( "247 texels per metre: shared", true ) >= 0 );

        // a size that is there stays, and without a view nothing changes
        ASSERT_TRUE( 0 == Apply( scene, MakeProfile( 4.0f ), report ) && 512 == scene.m_textures[ shared ].m_maxSize );
        ASSERT_TRUE( 0 == Apply( plain, CCookProfile(), report ) && 0 == plain.m_textures[ shared ].m_maxSize );

        // the size that a node gives, a layout that repeats and the tiling of a slot
        CAssetScene tiled;
        const Int32 scaled = AddMaterial( tiled, "scaled" );
        const Int32 repeated = AddMaterial( tiled, "repeated" );
        const Int32 tiling = AddMaterial( tiled, "tiling" );
        tiled.m_materials[ tiling ].m_baseColorTexture.hasTransform = true;
        tiled.m_materials[ tiling ].m_baseColorTexture.tiling[ 0 ] = tiled.m_materials[ tiling ].m_baseColorTexture.tiling[ 1 ] = 2.0f;
        AddShownMesh( tiled, MakeSquare( 3.0f, 0.7f, scaled ), 2.0f );
        AddShownMesh( tiled, MakeSquare( 3.0f, 2.8f, repeated ), 1.0f );
        AddShownMesh( tiled, MakeSquare( 3.0f, 0.7f, tiling ), 1.0f );
        ASSERT_TRUE( 3 == Apply( tiled, MakeProfile( 1.0f ), report ) );
        ASSERT_TRUE( 512 == tiled.m_textures[ scaled ].m_maxSize && 128 == tiled.m_textures[ repeated ].m_maxSize && 128 == tiled.m_textures[ tiling ].m_maxSize );

        // of the copies of a mesh the largest counts
        CAssetScene copies;
        const Int32 copied = AddMaterial( copies, "copied" );
        copies.m_meshes.push_back( MakeSquare( 3.0f, 0.7f, copied ) );
        copies.m_nodes.push_back( CAssetNode() );
        CAssetInstanceBatch batch;
        batch.node = 0;
        batch.mesh = 0;
        const Float32 place[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const Float32 scales[ 2 ][ 3 ] = { { 1.0f, 1.0f, 1.0f }, { 2.0f, 2.0f, 2.0f } };
        batch.AddInstance( place, rotation, scales[ 0 ] );
        batch.AddInstance( place, rotation, scales[ 1 ] );
        copies.m_instanceBatches.push_back( batch );
        ASSERT_TRUE( 1 == Apply( copies, MakeProfile( 1.0f ), report ) && 512 == copies.m_textures[ copied ].m_maxSize );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture size rule: a texture whose use the meshes do not tell keeps its size" )
    try
    {
        CAssetScene scene;
        const Int32 palette = AddMaterial( scene, "palette" );
        const Int32 onDecal = AddMaterial( scene, "decal" );
        const Int32 unshown = AddMaterial( scene, "unshown" );
        const Int32 otherSet = AddMaterial( scene, "other set" );
        const Int32 detail = AddMaterial( scene, "detail" );
        const Int32 usual = AddMaterial( scene, "usual" );
        scene.m_materials[ otherSet ].m_baseColorTexture.texCoord = 1;
        AddShownMesh( scene, MakeSquare( 3.0f, 0.0f, palette ), 1.0f );
        AddShownMesh( scene, MakeSquare( 3.0f, 0.7f, onDecal ), 1.0f );
        AddShownMesh( scene, MakeSquare( 3.0f, 0.7f, otherSet ), 1.0f );
        AddShownMesh( scene, MakeSquare( 3.0f, 0.7f, detail ), 1.0f );
        AddShownMesh( scene, MakeSquare( 3.0f, 0.7f, usual ), 1.0f );
        CAssetDecal decal;
        decal.material = onDecal;
        scene.m_decals.push_back( decal );
        CORE::CDataNode extension( "TEST_detail", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode slot( "detailTexture", GUCEF_DATATYPE_OBJECT );
        slot.SetAttribute( "index", detail );
        extension.AddChild( slot );
        scene.m_materials[ usual ].m_extensions.AddChild( extension );
        CConversionReport report;
        ASSERT_TRUE( 1 == Apply( scene, MakeProfile( 1.0f ), report ) );
        ASSERT_TRUE( 0 == scene.m_textures[ palette ].m_maxSize && 0 == scene.m_textures[ onDecal ].m_maxSize && 0 == scene.m_textures[ unshown ].m_maxSize );
        ASSERT_TRUE( 0 == scene.m_textures[ otherSet ].m_maxSize && 0 == scene.m_textures[ detail ].m_maxSize && 256 == scene.m_textures[ usual ].m_maxSize );
        ASSERT_TRUE( report.GetEntries()[ 0 ].items[ 0 ].message.HasSubstr( "5 texture(s) keep", true ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture size rule: the settings are in the document of a cook profile, and values without a meaning are left out" )
    try
    {
        CCookProfile profile( MakeProfile( 1.5f ) );
        profile.m_textureScale = 0.5f;
        CORE::CDataNode node( "profile", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( profile.Serialize( node ) );
        CCookProfile read;
        ASSERT_TRUE( read.Deserialize( node ) );
        ASSERT_TRUE( Near( 0.5f, read.m_textureScale ) && Near( ExamplePixel, read.m_pixelSizeAtNearest ) && Near( 1.5f, read.m_texelsPerPixel ) );
        CORE::CDataNode standard( "profile", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CCookProfile().Serialize( standard ) );
        ASSERT_FALSE( standard.IsAttribute( "textureScale" ) || standard.IsAttribute( "pixelSizeAtNearest" ) || standard.IsAttribute( "texelsPerPixel" ) );
        CORE::CDataNode odd;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"name\": \"odd\", \"textureScale\": -2, \"pixelSizeAtNearest\": -1, \"texelsPerPixel\": 0 }", odd ) );
        CCookProfile kept;
        ASSERT_TRUE( kept.Deserialize( odd ) && 1.0f == kept.m_textureScale && 0.0f == kept.m_pixelSizeAtNearest && 1.0f == kept.m_texelsPerPixel );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture size rule: the profile of a handheld has a scale" )
    try
    {
        CPlatformProfileRegistry registry;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( registry.LoadShipped( problems ) > 0 );
        CPlatformProfile handheld;
        CORE::CString digest;
        CORE::CVariant scale;
        ASSERT_TRUE( CPlatformProfileResolver( registry ).Resolve( "steam-deck-2022", handheld, digest, problems ) );
        ASSERT_TRUE( CPlatformProfileResolver::FindValue( handheld.GetDefaults(), "cook.textureScale", scale ) && Near( 0.5f, scale.AsFloat32() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a texture has the size that it needs, and two sizes of one source are two files" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/texturesizerule" );
        MakeWorkFolder( "texturesizerule" );
        ASSERT_TRUE( WriteTestPng( folder + "/src/wall.png", 256, 128, 200, 100, 50, 255 ) );
        CTextureCooker cooker( folder + "/out", "pack", folder + "/inter", folder + "/src", CCookProfile(), "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CAssetTexture texture;
        texture.m_name = "wall";
        texture.m_usage = TEXTUREUSAGE_COLOUR;
        texture.m_sources.push_back( folder + "/src/wall.png" );
        const UInt32 needed[ 5 ] = { 0, 64, 128, 512, 64 };
        const UInt32 sides[ 5 ] = { 256, 64, 128, 256, 64 };
        CORE::CString names[ 5 ];
        for ( UInt32 n=0; n<5; ++n )
        {
            texture.m_maxSize = needed[ n ];
            ASSERT_TRUE( cooker.Cook( texture, names[ n ], report ) && sides[ n ] == GetSideOf( cooker.ToVfsPath( names[ n ] ) ) );
        }
        ASSERT_TRUE( names[ 0 ] == names[ 3 ] && names[ 1 ] == names[ 4 ] && names[ 0 ] != names[ 1 ] && names[ 1 ] != names[ 2 ] );
        ASSERT_TRUE( names[ 1 ].HasSubstr( ".s64.", true ) >= 0 && names[ 0 ].HasSubstr( ".s", true ) < 0 );

        // a derived texture, first in the size that it needs and then in full
        CAssetTexture derived( texture );
        derived.m_operations.push_back( CTextureOperation::Invert( 7 ) );
        CORE::CString derivedNames[ 2 ];
        derived.m_maxSize = 64;
        ASSERT_TRUE( cooker.CookDerived( derived, derivedNames[ 0 ], report ) && 64 == GetSideOf( cooker.ToVfsPath( derivedNames[ 0 ] ) ) );
        derived.m_maxSize = 0;
        ASSERT_TRUE( cooker.CookDerived( derived, derivedNames[ 1 ], report ) && 256 == GetSideOf( cooker.ToVfsPath( derivedNames[ 1 ] ) ) );
        ASSERT_TRUE( derivedNames[ 0 ] != derivedNames[ 1 ] );

        // the scale of the profile
        CCookProfile half;
        half.m_textureScale = 0.5f;
        half.m_maxTextureSize = 2048;
        CTextureCooker scaling( folder + "/half", "pack", folder + "/inter", folder + "/src", half, "test" );
        CORE::CString name;
        texture.m_maxSize = 0;
        ASSERT_TRUE( scaling.Cook( texture, name, report ) && 128 == GetSideOf( scaling.ToVfsPath( name ) ) );
        ASSERT_FALSE( report.HasFailures() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
