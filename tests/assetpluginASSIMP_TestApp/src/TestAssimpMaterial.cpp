/*
 *  assetpluginASSIMP_TestApp: tests of the conversion of the materials of assimp: scenes built by hand, read by the material reader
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

#include "assimp/scene.h"
#include "assimp/material.h"
#include "assimp/texture.h"

#include "gucefVFS_CVfsGlobal.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetpluginASSIMP_CAssimpMaterialReader.h"
#include "TestAssimpSupport.h"
#include "TestAssimpMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::ASSIMP;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

static const char* const ModelPath = "work/mat/model.fbx";

/*-------------------------------------------------------------------------*/

/** A scene with a root node and the given number of empty materials; it owns them all */
static aiScene*
MakeScene( UInt32 materials )
{
    aiScene* scene = new aiScene();
    scene->mRootNode = new aiNode( "root" );
    scene->mNumMaterials = materials;
    scene->mMaterials = new aiMaterial*[ materials ];
    for ( UInt32 m=0; m<materials; ++m )
        scene->mMaterials[ m ] = new aiMaterial();
    return scene;
}

/*-------------------------------------------------------------------------*/

static void
SetName( aiMaterial& material, const char* name )
{
    aiString text( name );
    material.AddProperty( &text, AI_MATKEY_NAME );
}

/*-------------------------------------------------------------------------*/

static void
SetTexture( aiMaterial& material, aiTextureType type, const char* file, UInt32 index = 0 )
{
    aiString text( file );
    material.AddProperty( &text, AI_MATKEY_TEXTURE( type, index ) );
}

/*-------------------------------------------------------------------------*/

static void
SetColour( aiMaterial& material, const char* key, UInt32 type, UInt32 index, Float32 r, Float32 g, Float32 b, Float32 a = 1.0f )
{
    aiColor4D colour( r, g, b, a );
    material.AddProperty( &colour, 1, key, type, index );
}

/*-------------------------------------------------------------------------*/

static void
SetFloat( aiMaterial& material, const char* key, UInt32 type, UInt32 index, Float32 value )
{
    material.AddProperty( &value, 1, key, type, index );
}

/*-------------------------------------------------------------------------*/

static void
SetInt( aiMaterial& material, const char* key, UInt32 type, UInt32 index, int value )
{
    material.AddProperty( &value, 1, key, type, index );
}

/*-------------------------------------------------------------------------*/

/** Reads the materials of the scene in a pack context on the work folder "mat" */
static bool
ReadMaterials( const aiScene& source, CAssetScene& scene, CConversionReport& report )
{
    CAssetPackContext context;
    if ( !OpenPackContext( context, "work/mat", "work/mat_inter" ) )
        return false;
    CAssimpMaterialReader reader( source, ModelPath, context, scene, report );
    reader.ReadMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestLegacyMaterial( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: a Phong material becomes a PBR material: colour, roughness from the shininess, emission, opacity, sidedness, the shading model" )
    try
    {
        MakeWorkFolder( "mat" );
        aiScene* source = MakeScene( 4 );
        {
            aiMaterial& m = *source->mMaterials[ 0 ];
            SetName( m, "phong" );
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 0.2f, 0.4f, 0.6f, 1.0f );
            SetColour( m, AI_MATKEY_COLOR_SPECULAR, 1.0f, 1.0f, 1.0f );
            SetColour( m, AI_MATKEY_COLOR_EMISSIVE, 0.1f, 0.0f, 0.0f );
            SetFloat( m, AI_MATKEY_SHININESS, 30.0f );
            SetFloat( m, AI_MATKEY_OPACITY, 0.5f );
            SetInt( m, AI_MATKEY_TWOSIDED, 1 );
            SetInt( m, AI_MATKEY_SHADING_MODEL, aiShadingMode_Phong );
        }
        {
            // no specular colour: no highlight, so no gloss to derive a roughness from
            aiMaterial& m = *source->mMaterials[ 1 ];
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 1.0f, 1.0f, 1.0f, 1.0f );
            SetColour( m, AI_MATKEY_COLOR_SPECULAR, 0.0f, 0.0f, 0.0f );
            SetFloat( m, AI_MATKEY_SHININESS, 50.0f );
            SetInt( m, AI_MATKEY_SHADING_MODEL, aiShadingMode_Unlit );
        }
        {
            // an emission above 1 is a colour with a strength
            aiMaterial& m = *source->mMaterials[ 2 ];
            SetColour( m, AI_MATKEY_COLOR_EMISSIVE, 3.0f, 1.5f, 0.0f );
            SetFloat( m, AI_MATKEY_EMISSIVE_INTENSITY, 2.0f );
        }
        {
            // colours beyond 1 are clamped
            aiMaterial& m = *source->mMaterials[ 3 ];
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 2.0f, -1.0f, 0.5f, 1.0f );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        REQUIRE( 4 == scene.materials.size() );

        const CAssetMaterial& phong = scene.materials[ 0 ];
        ASSERT_TRUE( "phong" == phong.name );
        ASSERT_TRUE( Near( phong.baseColorFactor[ 0 ], 0.2f ) && Near( phong.baseColorFactor[ 1 ], 0.4f ) && Near( phong.baseColorFactor[ 2 ], 0.6f ) && Near( phong.baseColorFactor[ 3 ], 0.5f ) );
        ASSERT_TRUE( Near( phong.metallicFactor, 0.0f ) && Near( phong.roughnessFactor, 0.25f, 1e-5f ) );
        ASSERT_TRUE( Near( phong.emissiveFactor[ 0 ], 0.1f ) && Near( phong.emissiveStrength, 1.0f ) );
        ASSERT_TRUE( ALPHAMODE_BLEND == phong.alphaMode && phong.doubleSided && !phong.unlit );
        ASSERT_TRUE( "assimp/Phong" == phong.source.shaderName );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "roughness from the shininess" ) == 1 );

        const CAssetMaterial& dull = scene.materials[ 1 ];
        ASSERT_TRUE( "material1" == dull.name );
        ASSERT_TRUE( Near( dull.roughnessFactor, 1.0f ) && dull.unlit && ALPHAMODE_OPAQUE == dull.alphaMode );
        ASSERT_TRUE( "assimp/Unlit" == dull.source.shaderName );

        const CAssetMaterial& glow = scene.materials[ 2 ];
        ASSERT_TRUE( Near( glow.emissiveStrength, 6.0f ) && Near( glow.emissiveFactor[ 0 ], 1.0f ) && Near( glow.emissiveFactor[ 1 ], 0.5f ) && Near( glow.emissiveFactor[ 2 ], 0.0f ) );
        ASSERT_TRUE( "assimp/unknown" == glow.source.shaderName );

        const CAssetMaterial& clamped = scene.materials[ 3 ];
        ASSERT_TRUE( Near( clamped.baseColorFactor[ 0 ], 1.0f ) && Near( clamped.baseColorFactor[ 1 ], 0.0f ) && Near( clamped.baseColorFactor[ 2 ], 0.5f ) );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPbrMaterial( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: a material with PBR keys keeps its metallic and roughness factors, and a metal or rough texture without factor means 1" )
    try
    {
        MakeWorkFolder( "mat" );
        REQUIRE( WriteWorkText( "mat/metal.png", "m" ) );
        REQUIRE( WriteWorkText( "mat/rough.png", "r" ) );
        aiScene* source = MakeScene( 4 );
        {
            aiMaterial& m = *source->mMaterials[ 0 ];
            SetColour( m, AI_MATKEY_BASE_COLOR, 0.5f, 0.25f, 0.125f, 1.0f );
            SetFloat( m, AI_MATKEY_METALLIC_FACTOR, 0.9f );
            SetFloat( m, AI_MATKEY_ROUGHNESS_FACTOR, 0.3f );
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 0.9f, 0.9f, 0.9f );
        }
        {
            // only the base colour: a dielectric that is fully rough
            aiMaterial& m = *source->mMaterials[ 1 ];
            SetColour( m, AI_MATKEY_BASE_COLOR, 1.0f, 1.0f, 1.0f, 1.0f );
        }
        {
            aiMaterial& m = *source->mMaterials[ 2 ];
            SetTexture( m, aiTextureType_METALNESS, "metal.png" );
            SetTexture( m, aiTextureType_DIFFUSE_ROUGHNESS, "rough.png" );
        }
        {
            aiMaterial& m = *source->mMaterials[ 3 ];
            SetTexture( m, aiTextureType_DIFFUSE_ROUGHNESS, "rough.png" );
            SetFloat( m, AI_MATKEY_ROUGHNESS_FACTOR, 0.4f );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        REQUIRE( 4 == scene.materials.size() );
        const CAssetMaterial& explicitValues = scene.materials[ 0 ];
        ASSERT_TRUE( Near( explicitValues.baseColorFactor[ 0 ], 0.5f ) && Near( explicitValues.baseColorFactor[ 1 ], 0.25f ) && Near( explicitValues.baseColorFactor[ 2 ], 0.125f ) );
        ASSERT_TRUE( Near( explicitValues.metallicFactor, 0.9f ) && Near( explicitValues.roughnessFactor, 0.3f ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "roughness from the shininess" ) );

        const CAssetMaterial& plain = scene.materials[ 1 ];
        ASSERT_TRUE( Near( plain.metallicFactor, 0.0f ) && Near( plain.roughnessFactor, 1.0f ) );

        // both textures: one derived texture with the roughness in G and the metal in B
        const CAssetMaterial& both = scene.materials[ 2 ];
        ASSERT_TRUE( Near( both.metallicFactor, 1.0f ) && Near( both.roughnessFactor, 1.0f ) );
        REQUIRE( both.metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& packed = scene.textures[ both.metallicRoughnessTexture.textureIndex ];
        REQUIRE( 2 == packed.sources.size() && 1 == packed.operations.size() );
        ASSERT_TRUE( "work/mat/rough.png" == packed.sources[ 0 ] && "work/mat/metal.png" == packed.sources[ 1 ] );
        ASSERT_TRUE( TEXTUREUSAGE_MASK == packed.usage );

        // one texture: a swizzle of it
        const CAssetMaterial& rough = scene.materials[ 3 ];
        ASSERT_TRUE( Near( rough.roughnessFactor, 0.4f ) && Near( rough.metallicFactor, 0.0f ) );
        REQUIRE( rough.metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& swizzled = scene.textures[ rough.metallicRoughnessTexture.textureIndex ];
        REQUIRE( 1 == swizzled.sources.size() && 1 == swizzled.operations.size() );
        ASSERT_TRUE( "work/mat/rough.png" == swizzled.sources[ 0 ] );
        ASSERT_TRUE( swizzled.operations[ 0 ].ToKeyText() != packed.operations[ 0 ].ToKeyText() );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTextureSlots( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: the texture slots of assimp land in the slots of the model with their usage, the textures that the model has no slot for are reported" )
    try
    {
        MakeWorkFolder( "mat" );
        const char* const files[] = { "albedo.png", "normal.png", "occlusion.png", "emissive.png", "specular.png", "bump.png" };
        for ( UInt32 f=0; f<sizeof( files ) / sizeof( files[ 0 ] ); ++f )
            REQUIRE( WriteWorkText( CORE::CString( "mat/" ) + files[ f ], "x" ) );
        aiScene* source = MakeScene( 2 );
        {
            aiMaterial& m = *source->mMaterials[ 0 ];
            SetName( m, "slots" );
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
            SetTexture( m, aiTextureType_DIFFUSE, "albedo.png" );
            SetTexture( m, aiTextureType_NORMALS, "normal.png" );
            SetTexture( m, aiTextureType_AMBIENT_OCCLUSION, "occlusion.png" );
            SetTexture( m, aiTextureType_EMISSIVE, "emissive.png" );
            SetTexture( m, aiTextureType_SPECULAR, "specular.png" );
            SetInt( m, AI_MATKEY_MAPPINGMODE_U( aiTextureType_DIFFUSE, 0 ), aiTextureMapMode_Mirror );
            SetInt( m, AI_MATKEY_MAPPINGMODE_V( aiTextureType_DIFFUSE, 0 ), aiTextureMapMode_Clamp );
            SetInt( m, AI_MATKEY_UVWSRC( aiTextureType_DIFFUSE, 0 ), 1 );
        }
        {
            // a bump map is a height map: it is no normal map. With a normal map next to it the bump map is not reported.
            aiMaterial& m = *source->mMaterials[ 1 ];
            SetName( m, "bumpy" );
            SetColour( m, AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
            SetTexture( m, aiTextureType_HEIGHT, "bump.png" );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        const CAssetMaterial& m = scene.materials[ 0 ];
        REQUIRE( m.baseColorTexture.IsUsed() && m.normalTexture.IsUsed() && m.occlusionTexture.IsUsed() && m.emissiveTexture.IsUsed() );
        ASSERT_TRUE( "work/mat/albedo.png" == scene.textures[ m.baseColorTexture.textureIndex ].sources[ 0 ] );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == scene.textures[ m.baseColorTexture.textureIndex ].usage );
        ASSERT_TRUE( IMAGE::WRAPMODE_MIRROR == scene.textures[ m.baseColorTexture.textureIndex ].wrapS && IMAGE::WRAPMODE_CLAMP == scene.textures[ m.baseColorTexture.textureIndex ].wrapT );
        ASSERT_TRUE( 1 == m.baseColorTexture.texCoord );
        ASSERT_TRUE( TEXTUREUSAGE_NORMAL == scene.textures[ m.normalTexture.textureIndex ].usage );
        ASSERT_TRUE( TEXTUREUSAGE_MASK == scene.textures[ m.occlusionTexture.textureIndex ].usage );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == scene.textures[ m.emissiveTexture.textureIndex ].usage );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "specular texture has no slot" ) == 1 );

        // the textures are dependencies of the model, once each
        const char* const used[] = { "albedo.png", "normal.png", "occlusion.png", "emissive.png" };
        for ( UInt32 u=0; u<sizeof( used ) / sizeof( used[ 0 ] ); ++u )
        {
            UInt32 count = 0;
            for ( size_t d=0; d<scene.dependencies.size(); ++d )
                if ( scene.dependencies[ d ] == CORE::CString( "work/mat/" ) + used[ u ] )
                    ++count;
            ASSERT_TRUE( 1 == count );
        }

        const CAssetMaterial& bumpy = scene.materials[ 1 ];
        ASSERT_FALSE( bumpy.normalTexture.IsUsed() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "height map" ) == 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUvTransform( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: the UV transform of a texture is a tiling and offset in the V down space, a rotation is an approximation that is not carried" )
    try
    {
        MakeWorkFolder( "mat" );
        REQUIRE( WriteWorkText( "mat/albedo.png", "x" ) );
        aiScene* source = MakeScene( 3 );
        for ( UInt32 m=0; m<3; ++m )
        {
            SetName( *source->mMaterials[ m ], m == 0 ? "tiled" : ( m == 1 ? "turned" : "plain" ) );
            SetColour( *source->mMaterials[ m ], AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
            SetTexture( *source->mMaterials[ m ], aiTextureType_DIFFUSE, "albedo.png" );
        }
        {
            aiUVTransform transform;
            transform.mScaling = aiVector2D( 2.0f, 3.0f );
            transform.mTranslation = aiVector2D( 0.25f, 0.5f );
            transform.mRotation = 0.0f;
            source->mMaterials[ 0 ]->AddProperty( &transform, 1, AI_MATKEY_UVTRANSFORM( aiTextureType_DIFFUSE, 0 ) );
        }
        {
            aiUVTransform transform;
            transform.mScaling = aiVector2D( 1.0f, 1.0f );
            transform.mTranslation = aiVector2D( 0.0f, 0.0f );
            transform.mRotation = 0.5f;
            source->mMaterials[ 1 ]->AddProperty( &transform, 1, AI_MATKEY_UVTRANSFORM( aiTextureType_DIFFUSE, 0 ) );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        const CAssetTextureReference& tiled = scene.materials[ 0 ].baseColorTexture;
        ASSERT_TRUE( tiled.hasTransform );
        ASSERT_TRUE( Near( tiled.tiling[ 0 ], 2.0f ) && Near( tiled.tiling[ 1 ], 3.0f ) );
        // a point at v up 'v' is at 1 - v down: the scaled and moved v' = 3 v + 0.5 reads as 1 - v' = 1 - 3 ( 1 - v down ) - 0.5 = 3 v down - 2.5
        ASSERT_TRUE( Near( tiled.offset[ 0 ], 0.25f ) && Near( tiled.offset[ 1 ], -2.5f ) );
        ASSERT_FALSE( scene.materials[ 1 ].baseColorTexture.hasTransform );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "rotated UV transform" ) == 1 );
        ASSERT_FALSE( scene.materials[ 2 ].baseColorTexture.hasTransform );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static bool
FileStartsWith( const CORE::CString& vfsPath, const void* bytes, UInt32 size )
{
    VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( vfsPath, "rb", false );
    if ( file.IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( access.IsNULL() || access->GetSize() < (Int64) size )
        return false;
    GUCEF::vector< UInt8 > read( size );
    return size == access->Read( &read[ 0 ], 1, size ) && 0 == memcmp( &read[ 0 ], bytes, size );
}

/*-------------------------------------------------------------------------*/

static void
TestEmbeddedTextures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: pictures inside the model are extracted below the intermediate folder: compressed ones as they are, raw texels as PNG; a missing one is a warning" )
    try
    {
        MakeWorkFolder( "mat" );
        aiScene* source = MakeScene( 3 );
        source->mNumTextures = 2;
        source->mTextures = new aiTexture*[ 2 ];

        // a compressed texture: the bytes of a file, with the kind in the format hint
        const UInt8 jpegHead[ 8 ] = { 0xFF, 0xD8, 0xFF, 0xE0, 1, 2, 3, 4 };
        source->mTextures[ 0 ] = new aiTexture();
        source->mTextures[ 0 ]->mHeight = 0;
        source->mTextures[ 0 ]->mWidth = 8;
        source->mTextures[ 0 ]->pcData = new aiTexel[ 2 ];
        memcpy( source->mTextures[ 0 ]->pcData, jpegHead, 8 );
        strcpy( source->mTextures[ 0 ]->achFormatHint, "jpg" );

        // raw texels: 2 by 2
        source->mTextures[ 1 ] = new aiTexture();
        source->mTextures[ 1 ]->mHeight = 2;
        source->mTextures[ 1 ]->mWidth = 2;
        source->mTextures[ 1 ]->pcData = new aiTexel[ 4 ];
        for ( UInt32 t=0; t<4; ++t )
        {
            source->mTextures[ 1 ]->pcData[ t ].r = (UInt8) ( 10 * t );
            source->mTextures[ 1 ]->pcData[ t ].g = 100;
            source->mTextures[ 1 ]->pcData[ t ].b = 200;
            source->mTextures[ 1 ]->pcData[ t ].a = 255;
        }

        SetName( *source->mMaterials[ 0 ], "compressed" );
        SetColour( *source->mMaterials[ 0 ], AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
        SetTexture( *source->mMaterials[ 0 ], aiTextureType_DIFFUSE, "*0" );
        SetName( *source->mMaterials[ 1 ], "raw" );
        SetColour( *source->mMaterials[ 1 ], AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
        SetTexture( *source->mMaterials[ 1 ], aiTextureType_DIFFUSE, "*1" );
        SetName( *source->mMaterials[ 2 ], "missing" );
        SetColour( *source->mMaterials[ 2 ], AI_MATKEY_COLOR_DIFFUSE, 1, 1, 1 );
        SetTexture( *source->mMaterials[ 2 ], aiTextureType_DIFFUSE, "*7" );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        REQUIRE( scene.materials[ 0 ].baseColorTexture.IsUsed() && scene.materials[ 1 ].baseColorTexture.IsUsed() );
        const CORE::CString first = scene.textures[ scene.materials[ 0 ].baseColorTexture.textureIndex ].sources[ 0 ];
        const CORE::CString second = scene.textures[ scene.materials[ 1 ].baseColorTexture.textureIndex ].sources[ 0 ];
        ASSERT_TRUE( 0 == first.HasSubstr( "work/mat_inter/embedded/" ) && 0 == second.HasSubstr( "work/mat_inter/embedded/" ) );
        ASSERT_TRUE( first.HasSubstr( "texture0.jpg" ) > 0 && second.HasSubstr( "texture1.png" ) > 0 );
        ASSERT_TRUE( FileStartsWith( first, jpegHead, 8 ) );
        const UInt8 pngSignature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
        ASSERT_TRUE( FileStartsWith( second, pngSignature, 8 ) );

        // what was extracted is no file of the pack: not a dependency
        for ( size_t d=0; d<scene.dependencies.size(); ++d )
            ASSERT_TRUE( scene.dependencies[ d ].HasSubstr( "mat_inter" ) < 0 );
        ASSERT_FALSE( scene.materials[ 2 ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "*7 is not inside the model" ) >= 1 );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMissingTextureFile( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material: a texture file that is not in the pack is a warning with the file name and an unresolved reference, the slot stays empty" )
    try
    {
        MakeWorkFolder( "mat" );
        aiScene* source = MakeScene( 1 );
        SetName( *source->mMaterials[ 0 ], "lost" );
        SetColour( *source->mMaterials[ 0 ], AI_MATKEY_COLOR_DIFFUSE, 0.3f, 0.3f, 0.3f );
        // the name as the computer of an artist stores it: a drive and backslashes
        SetTexture( *source->mMaterials[ 0 ], aiTextureType_DIFFUSE, ( CORE::CString( "C:" ) + "\\art\\gone\\Lost.TGA" ).C_String() );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ReadMaterials( *source, scene, report ) );
        ASSERT_FALSE( scene.materials[ 0 ].baseColorTexture.IsUsed() );
        ASSERT_TRUE( Near( scene.materials[ 0 ].baseColorFactor[ 0 ], 0.3f ) );
        ASSERT_TRUE( scene.textures.empty() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "Lost.TGA" ) >= 1 );
        bool unresolved = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
            unresolved = unresolved || scene.references[ r ].via.HasSubstr( "Lost.TGA" ) >= 0;
        ASSERT_TRUE( unresolved );
        delete source;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssimpMaterialTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginASSIMP.Material" );
    TestLegacyMaterial();
    TestPbrMaterial();
    TestTextureSlots();
    TestUvTransform();
    TestEmbeddedTextures();
    TestMissingTextureFile();
}

/*-------------------------------------------------------------------------*/
