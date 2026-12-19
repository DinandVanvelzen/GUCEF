/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#include "TestBlendHelpers.h"
#include "TestBlendNodes.h"
#include "TestBlendMaterials.h"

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
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

/** The node numbers of Blender that the tests set: the mix blend type of the multiply, and the vector types of the mapping node */
static const Int64 BlendTypeMultiply = 2;
static const Int64 MathOperationMultiply = 2;

/** A file with materials: every material is on a cube object of the same name, the images are PNG files next to the file */
class CMaterialFile
{
    public:

    CMaterialFile( const CORE::CString& folder, UInt32 version = 402 )
        : m_folder( folder )
        , m_options()
        , m_builder( MakeOptions( version ) )
        , m_objects()
    {
        MakeWorkFolder( folder );
    }

    CTestBlendBuilder& Builder( void ) { return m_builder; }

    /** An image that is a file next to the .blend file */
    UInt64 AddImage( const CORE::CString& name, Int32 alphaMode = 0 )
    {
        const CORE::CString file = "tex/" + name + ".png";
        WriteTestPng( "work/" + m_folder + "/" + file, 4, 4, 10, 200, 30, 255 );
        return m_builder.AddImage( name, "//" + file, GUCEF_NULL, alphaMode );
    }

    /** The VFS path of the file of an image of AddImage() */
    CORE::CString ImagePath( const CORE::CString& name ) const { return "work/" + m_folder + "/tex/" + name + ".png"; }

    /** The object of the material, named like the material */
    void AddObject( const CORE::CString& name, UInt64 material )
    {
        GUCEF::vector< UInt64 > slot;
        slot.push_back( material );
        m_objects.push_back( m_builder.AddObject( name, 1, m_builder.AddMesh( name + "Mesh", CTestMeshData::Cube(), slot ), 0 ) );
    }

    UInt64 AddTreeMaterial( const CORE::CString& name, CTestNodeTree& tree, Int32 blendMethod = 0, Float32 alphaThreshold = 0.5f, Int32 blendFlag = 0, Int32 surfaceRenderMethod = 1 )
    {
        const UInt64 material = m_builder.AddNodeMaterial( name, 0.8f, 0.8f, 0.8f, tree.Write(), blendMethod, alphaThreshold, blendFlag, surfaceRenderMethod );
        AddObject( name, material );
        return material;
    }

    bool Import( CAssetScene& scene, CConversionReport& report )
    {
        CORE::CDynamicBuffer bytes;
        FinishScene( m_builder, m_objects, bytes );
        return WriteAndImport( m_folder, bytes, scene, report );
    }

    private:

    static CTestBlendOptions MakeOptions( UInt32 version )
    {
        CTestBlendOptions options;
        options.version = version;
        return options;
    }

    private:

    CORE::CString m_folder;
    CTestBlendOptions m_options;
    CTestBlendBuilder m_builder;
    TAddressVector m_objects;
};

/** A node tree with a Principled BSDF that is linked to the active Material Output */
class CSurfaceTree
{
    public:

    CSurfaceTree( CTestBlendBuilder& builder, bool isVersion2 = true, bool isLinked = true )
        : nodes( builder )
        , shader( nodes.AddPrincipled( isVersion2 ) )
        , output( nodes.AddMaterialOutput() )
    {
        if ( isLinked )
            nodes.Link( shader, "BSDF", output, "Surface" );
    }

    CTestNodeTree nodes;
    UInt32 shader;
    UInt32 output;
};

const CAssetMaterial*
FindMaterial( const CAssetScene& scene, const CORE::CString& name )
{
    const Int32 index = MaterialOfNode( scene, scene.FindNode( name ) );
    return index < 0 ? GUCEF_NULL : &scene.materials[ (size_t) index ];
}

/** A number of the extension of the material, or -999 when the extension is not there */
Float32
ExtensionNumber( const CAssetMaterial& material, const char* extension, const char* attribute )
{
    const CORE::CDataNode* node = material.extensions.FindChild( extension );
    return GUCEF_NULL == node ? -999.0f : node->GetAttributeValueOrChildValueByName( attribute ).AsFloat32();
}

Float32
ExtensionArrayNumber( const CAssetMaterial& material, const char* extension, const char* attribute, UInt32 index )
{
    const CORE::CDataNode* node = material.extensions.FindChild( extension );
    const CORE::CDataNode* array = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( attribute );
    if ( GUCEF_NULL == array )
        return -999.0f;
    const CORE::CDataNode::TVariantVector values = array->GetChildrenValues();
    return index < values.size() ? values[ index ].AsFloat32() : -999.0f;
}

const CAssetTexture&
TextureOf( const CAssetScene& scene, const CAssetTextureReference& reference )
{
    return scene.textures[ (size_t) reference.textureIndex ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestBlendPrincipledSockets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Principled: the sockets of the generation before 4.0 and of 4.0 and later give the factors and the KHR extensions" )
    try
    {
        CMaterialFile file( "principled" );
        for ( UInt32 generation=0; generation<2; ++generation )
        {
            const bool isVersion2 = 1 == generation;
            CSurfaceTree surface( file.Builder(), isVersion2 );
            CTestNodeTree& n = surface.nodes;
            const UInt32 s = surface.shader;
            n.SetInputValue( s, "Base Color", 0.2f, 0.4f, 0.6f );
            n.SetInputValue( s, "Metallic", 0.7f );
            n.SetInputValue( s, "Roughness", 0.3f );
            n.SetInputValue( s, "IOR", 1.45f );
            n.SetInputValue( s, isVersion2 ? "Specular IOR Level" : "Specular", 0.8f );
            n.SetInputValue( s, isVersion2 ? "Transmission Weight" : "Transmission", 0.5f );
            n.SetInputValue( s, isVersion2 ? "Coat Weight" : "Clearcoat", 0.4f );
            n.SetInputValue( s, isVersion2 ? "Coat Roughness" : "Clearcoat Roughness", 0.1f );
            n.SetInputValue( s, isVersion2 ? "Sheen Weight" : "Sheen", 0.6f );
            if ( isVersion2 )
                n.SetInputValue( s, "Sheen Tint", 0.2f, 0.4f, 0.6f );
            else
                n.SetInputValue( s, "Sheen Tint", 1.0f );
            n.SetInputValue( s, "Anisotropic", 0.3f );
            n.SetInputValue( s, isVersion2 ? "Emission Color" : "Emission", 1.0f, 0.5f, 0.0f );
            n.SetInputValue( s, "Emission Strength", 2.0f );
            file.AddTreeMaterial( isVersion2 ? "V2" : "V1", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 2 == scene.materials.size() );
        for ( UInt32 generation=0; generation<2; ++generation )
        {
            const CAssetMaterial* material = FindMaterial( scene, 0 == generation ? "V1" : "V2" );
            REQUIRE( GUCEF_NULL != material );
            ASSERT_TRUE( Near( material->baseColorFactor[ 0 ], 0.2f ) && Near( material->baseColorFactor[ 1 ], 0.4f ) && Near( material->baseColorFactor[ 2 ], 0.6f ) && Near( material->baseColorFactor[ 3 ], 1.0f ) );
            ASSERT_TRUE( Near( material->metallicFactor, 0.7f ) && Near( material->roughnessFactor, 0.3f ) );
            ASSERT_TRUE( Near( ExtensionNumber( *material, "KHR_materials_ior", "ior" ), 1.45f ) );
            // the specular level of Blender has its neutral value at 0.5, glTF at 1
            ASSERT_TRUE( Near( ExtensionNumber( *material, "KHR_materials_specular", "specularFactor" ), 1.6f ) );
            ASSERT_TRUE( Near( ExtensionNumber( *material, "KHR_materials_transmission", "transmissionFactor" ), 0.5f ) );
            ASSERT_TRUE( Near( ExtensionNumber( *material, "KHR_materials_clearcoat", "clearcoatFactor" ), 0.4f ) && Near( ExtensionNumber( *material, "KHR_materials_clearcoat", "clearcoatRoughnessFactor" ), 0.1f ) );
            ASSERT_TRUE( Near( ExtensionArrayNumber( *material, "KHR_materials_sheen", "sheenColorFactor", 0 ), 0.12f ) && Near( ExtensionArrayNumber( *material, "KHR_materials_sheen", "sheenColorFactor", 2 ), 0.36f ) );
            ASSERT_TRUE( Near( ExtensionNumber( *material, "KHR_materials_anisotropy", "anisotropyStrength" ), 0.3f ) );
            ASSERT_TRUE( Near( material->emissiveFactor[ 0 ], 1.0f ) && Near( material->emissiveFactor[ 1 ], 0.5f ) && Near( material->emissiveFactor[ 2 ], 0.0f ) && Near( material->emissiveStrength, 2.0f ) );
            ASSERT_TRUE( ALPHAMODE_OPAQUE == material->alphaMode && material->doubleSided );
            ASSERT_TRUE( "Blender/ShaderNodeBsdfPrincipled" == material->source.shaderName );
            ASSERT_TRUE( 1.0f == material->emissiveStrength || material->emissiveStrength > 1.0f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeImages( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Images: an Image Texture node gives the texture, its wrap mode and the transform of the Mapping node, and the image that sets the base colour leaves the factor at white" )
    try
    {
        CMaterialFile file( "images" );
        const UInt64 colourImage = file.AddImage( "colour" );

        // the base colour from an image that is placed by a Mapping node of the vector inputs
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( colourImage, 1 );
            const UInt32 mapping = n.AddNode( "ShaderNodeMapping", 0, 0 );
            n.AddInput( mapping, "Vector" );
            n.AddInputVector( mapping, "Location", 0.25f, 0.5f, 0.0f );
            n.AddInputVector( mapping, "Rotation", 0.0f, 0.0f, 0.0f );
            n.AddInputVector( mapping, "Scale", 2.0f, 3.0f, 1.0f );
            n.AddOutput( mapping, "Vector" );
            const UInt32 coordinates = n.AddNode( "ShaderNodeTexCoord" );
            n.AddOutput( coordinates, "UV" );
            n.Link( coordinates, "UV", mapping, "Vector" );
            n.Link( mapping, "Vector", image, "Vector" );
            n.Link( image, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "Mapped", n );
        }
        // a rotation of the mapping around Z
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( colourImage );
            const UInt32 mapping = n.AddNode( "ShaderNodeMapping", 0, 0 );
            n.AddInput( mapping, "Vector" );
            n.AddInputVector( mapping, "Location", 0.0f, 0.0f, 0.0f );
            n.AddInputVector( mapping, "Rotation", 0.0f, 0.0f, 0.5f );
            n.AddInputVector( mapping, "Scale", 1.0f, 1.0f, 1.0f );
            n.AddOutput( mapping, "Vector" );
            n.Link( mapping, "Vector", image, "Vector" );
            n.Link( image, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "Rotated", n );
        }
        // the Mapping node of the files before 2.81 keeps its values in a struct
        {
            CSurfaceTree surface( file.Builder(), false );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( colourImage );
            const UInt32 mapping = n.AddNode( "ShaderNodeMapping" );
            CTestStruct storage( file.Builder().File().GetSdna(), "TexMapping", file.Builder().File().IsLittleEndian() );
            const Float32 location[ 3 ] = { 0.1f, 0.2f, 0.0f };
            const Float32 size[ 3 ] = { 2.0f, 2.0f, 1.0f };
            storage.Floats( "loc", location, 3 ).Floats( "size", size, 3 ).Int( "type", 0 );
            n.SetStorage( mapping, storage );
            n.AddInput( mapping, "Vector" );
            n.AddOutput( mapping, "Vector" );
            n.Link( mapping, "Vector", image, "Vector" );
            n.Link( image, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "OldMapping", n );
        }
        // a mapping of the type texture is not a transform of the UV map
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( colourImage );
            const UInt32 mapping = n.AddNode( "ShaderNodeMapping", 0, 1 );
            n.AddInput( mapping, "Vector" );
            n.AddInputVector( mapping, "Location", 0.5f, 0.0f, 0.0f );
            n.AddInputVector( mapping, "Rotation", 0.0f, 0.0f, 0.0f );
            n.AddInputVector( mapping, "Scale", 1.0f, 1.0f, 1.0f );
            n.AddOutput( mapping, "Vector" );
            n.Link( mapping, "Vector", image, "Vector" );
            n.Link( image, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "TextureMapping", n );
        }
        // a plain image, a reroute in between, and the image alpha of a premultiplied image
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( file.AddImage( "premul", 1 ) );
            const UInt32 reroute = n.AddNode( "NodeReroute" );
            n.AddInput( reroute, "Input" );
            n.AddOutput( reroute, "Output" );
            n.Link( image, "Color", reroute, "Input" );
            n.Link( reroute, "Output", surface.shader, "Base Color" );
            file.AddTreeMaterial( "Premultiplied", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* mapped = FindMaterial( scene, "Mapped" );
        REQUIRE( GUCEF_NULL != mapped && mapped->baseColorTexture.IsUsed() );
        const CAssetTexture& texture = TextureOf( scene, mapped->baseColorTexture );
        ASSERT_TRUE( 1 == texture.sources.size() && file.ImagePath( "colour" ) == texture.sources[ 0 ] );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == texture.usage && IMAGE::WRAPMODE_CLAMP == texture.wrapS );
        ASSERT_TRUE( Near( mapped->baseColorFactor[ 0 ], 1.0f ) && Near( mapped->baseColorFactor[ 1 ], 1.0f ) && Near( mapped->baseColorFactor[ 2 ], 1.0f ) );
        // the model has V down: the offset is turned over, offset = ( Lx - sin(a) Sy, 1 - Ly - cos(a) Sy )
        ASSERT_TRUE( mapped->baseColorTexture.hasTransform );
        ASSERT_TRUE( Near( mapped->baseColorTexture.offset[ 0 ], 0.25f ) && Near( mapped->baseColorTexture.offset[ 1 ], -2.5f ) );
        ASSERT_TRUE( Near( mapped->baseColorTexture.tiling[ 0 ], 2.0f ) && Near( mapped->baseColorTexture.tiling[ 1 ], 3.0f ) && Near( mapped->baseColorTexture.rotation, 0.0f ) );

        const CAssetMaterial* rotated = FindMaterial( scene, "Rotated" );
        REQUIRE( GUCEF_NULL != rotated && rotated->baseColorTexture.hasTransform );
        ASSERT_TRUE( Near( rotated->baseColorTexture.offset[ 0 ], -(Float32) sin( 0.5 ), 1e-4f ) && Near( rotated->baseColorTexture.offset[ 1 ], 1.0f - (Float32) cos( 0.5 ), 1e-4f ) );
        ASSERT_TRUE( Near( rotated->baseColorTexture.rotation, 0.5f ) && Near( rotated->baseColorTexture.tiling[ 0 ], 1.0f ) );
        ASSERT_TRUE( IMAGE::WRAPMODE_REPEAT == TextureOf( scene, rotated->baseColorTexture ).wrapS );
        // both use the same file with the same operations: one texture
        ASSERT_TRUE( rotated->baseColorTexture.textureIndex != mapped->baseColorTexture.textureIndex );

        const CAssetMaterial* old = FindMaterial( scene, "OldMapping" );
        REQUIRE( GUCEF_NULL != old && old->baseColorTexture.hasTransform );
        ASSERT_TRUE( Near( old->baseColorTexture.offset[ 0 ], 0.1f ) && Near( old->baseColorTexture.offset[ 1 ], 1.0f - 0.2f - 2.0f ) && Near( old->baseColorTexture.tiling[ 0 ], 2.0f ) );

        const CAssetMaterial* textureMapping = FindMaterial( scene, "TextureMapping" );
        REQUIRE( GUCEF_NULL != textureMapping && textureMapping->baseColorTexture.IsUsed() );
        ASSERT_TRUE( !textureMapping->baseColorTexture.hasTransform && ReportHasItem( report, REPORTITEM_APPROXIMATION, "Mapping node of the type texture" ) );

        const CAssetMaterial* premultiplied = FindMaterial( scene, "Premultiplied" );
        REQUIRE( GUCEF_NULL != premultiplied && premultiplied->baseColorTexture.IsUsed() );
        const CAssetTexture& premultipliedTexture = TextureOf( scene, premultiplied->baseColorTexture );
        REQUIRE( 1 == premultipliedTexture.operations.size() );
        ASSERT_TRUE( TEXTUREOPERATION_UNPREMULTIPLYALPHA == premultipliedTexture.operations[ 0 ].type );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeChannels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Channels: roughness in G and metallic in B of one image is the metallic roughness texture, other channels and images are packed, math and invert nodes are scale and bias" )
    try
    {
        CMaterialFile file( "channels" );
        const UInt64 packedImage = file.AddImage( "mr" );
        const UInt64 otherImage = file.AddImage( "other" );

        // one image: G is roughness, B is metallic
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( packedImage );
            const UInt32 separate = n.AddNode( "ShaderNodeSeparateColor", 0, 0 );
            n.AddInputColor( separate, "Color", 0, 0, 0 );
            n.AddOutput( separate, "Red" );
            n.AddOutput( separate, "Green" );
            n.AddOutput( separate, "Blue" );
            n.Link( image, "Color", separate, "Color" );
            n.Link( separate, "Green", surface.shader, "Roughness" );
            n.Link( separate, "Blue", surface.shader, "Metallic" );
            file.AddTreeMaterial( "Packed", n );
        }
        // two images: the red channel of both
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 first = n.AddImageTexture( packedImage );
            const UInt32 second = n.AddImageTexture( otherImage );
            const UInt32 separateFirst = n.AddNode( "ShaderNodeSeparateColor", 0, 0 );
            n.AddInputColor( separateFirst, "Color", 0, 0, 0 );
            n.AddOutput( separateFirst, "Red" );
            const UInt32 separateSecond = n.AddNode( "ShaderNodeSeparateColor", 0, 0 );
            n.AddInputColor( separateSecond, "Color", 0, 0, 0 );
            n.AddOutput( separateSecond, "Red" );
            n.Link( first, "Color", separateFirst, "Color" );
            n.Link( second, "Color", separateSecond, "Color" );
            n.Link( separateFirst, "Red", surface.shader, "Roughness" );
            n.Link( separateSecond, "Red", surface.shader, "Metallic" );
            file.AddTreeMaterial( "TwoImages", n );
        }
        // roughness from a colour image times 0.5: red channel, scaled
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( packedImage );
            const UInt32 math = n.AddNode( "ShaderNodeMath", 0, MathOperationMultiply );
            n.AddInputFloat( math, "Value", 0.0f );
            n.AddInputFloat( math, "Value_001", 0.5f );
            n.AddOutput( math, "Value" );
            n.Link( image, "Color", math, "Value" );
            n.Link( math, "Value", surface.shader, "Roughness" );
            file.AddTreeMaterial( "Scaled", n );
        }
        // roughness from the inverse of the image: 1 - x
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( packedImage );
            const UInt32 invert = n.AddNode( "ShaderNodeInvert" );
            n.AddInputFloat( invert, "Fac", 1.0f );
            n.AddInputColor( invert, "Color", 0, 0, 0 );
            n.AddOutput( invert, "Color" );
            n.Link( image, "Color", invert, "Color" );
            n.Link( invert, "Color", surface.shader, "Roughness" );
            file.AddTreeMaterial( "Inverted", n );
        }
        // the base colour is the image times a colour: the colour is the factor
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( packedImage );
            const UInt32 mix = n.AddNode( "ShaderNodeMixRGB", 0, BlendTypeMultiply );
            n.AddInputFloat( mix, "Fac", 1.0f );
            n.AddInputColor( mix, "Color1", 0, 0, 0 );
            n.AddInputColor( mix, "Color2", 0.5f, 1.0f, 0.25f );
            n.AddOutput( mix, "Color" );
            n.Link( image, "Color", mix, "Color1" );
            n.Link( mix, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "Tinted", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* packed = FindMaterial( scene, "Packed" );
        REQUIRE( GUCEF_NULL != packed && packed->metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& packedTexture = TextureOf( scene, packed->metallicRoughnessTexture );
        ASSERT_TRUE( TEXTUREUSAGE_MASK == packedTexture.usage && 1 == packedTexture.sources.size() && packedTexture.operations.empty() );
        ASSERT_TRUE( Near( packed->metallicFactor, 1.0f ) && Near( packed->roughnessFactor, 1.0f ) );

        const CAssetMaterial* two = FindMaterial( scene, "TwoImages" );
        REQUIRE( GUCEF_NULL != two && two->metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& twoTexture = TextureOf( scene, two->metallicRoughnessTexture );
        REQUIRE( 2 == twoTexture.sources.size() && 1 == twoTexture.operations.size() );
        ASSERT_TRUE( TEXTUREOPERATION_PACK == twoTexture.operations[ 0 ].type );
        ASSERT_TRUE( 0 == twoTexture.operations[ 0 ].packSources[ 1 ] && 0 == twoTexture.operations[ 0 ].packChannels[ 1 ] );
        ASSERT_TRUE( 1 == twoTexture.operations[ 0 ].packSources[ 2 ] && 0 == twoTexture.operations[ 0 ].packChannels[ 2 ] );
        ASSERT_TRUE( twoTexture.sources[ 0 ] == file.ImagePath( "mr" ) && twoTexture.sources[ 1 ] == file.ImagePath( "other" ) );

        const CAssetMaterial* scaled = FindMaterial( scene, "Scaled" );
        REQUIRE( GUCEF_NULL != scaled && scaled->metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& scaledTexture = TextureOf( scene, scaled->metallicRoughnessTexture );
        bool hasScale = false;
        for ( size_t o=0; o<scaledTexture.operations.size(); ++o )
            hasScale = hasScale || ( TEXTUREOPERATION_SCALEBIAS == scaledTexture.operations[ o ].type && 2 == scaledTexture.operations[ o ].channelMask && Near( scaledTexture.operations[ o ].scale, 0.5f ) && Near( scaledTexture.operations[ o ].bias, 0.0f ) );
        ASSERT_TRUE( hasScale && TEXTUREOPERATION_PACK == scaledTexture.operations[ 0 ].type );
        ASSERT_TRUE( Near( scaled->metallicFactor, 0.0f ) && Near( scaled->roughnessFactor, 1.0f ) );

        const CAssetMaterial* inverted = FindMaterial( scene, "Inverted" );
        REQUIRE( GUCEF_NULL != inverted && inverted->metallicRoughnessTexture.IsUsed() );
        const CAssetTexture& invertedTexture = TextureOf( scene, inverted->metallicRoughnessTexture );
        bool hasInvert = false;
        for ( size_t o=0; o<invertedTexture.operations.size(); ++o )
            hasInvert = hasInvert || ( TEXTUREOPERATION_SCALEBIAS == invertedTexture.operations[ o ].type && 2 == invertedTexture.operations[ o ].channelMask && Near( invertedTexture.operations[ o ].scale, -1.0f ) && Near( invertedTexture.operations[ o ].bias, 1.0f ) );
        ASSERT_TRUE( hasInvert );

        const CAssetMaterial* tinted = FindMaterial( scene, "Tinted" );
        REQUIRE( GUCEF_NULL != tinted && tinted->baseColorTexture.IsUsed() );
        ASSERT_TRUE( Near( tinted->baseColorFactor[ 0 ], 0.5f ) && Near( tinted->baseColorFactor[ 1 ], 1.0f ) && Near( tinted->baseColorFactor[ 2 ], 0.25f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeNormalsAndEmission( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Normals, emission and displacement: the normal map with its strength, a bump that is reported, the emission texture and the displacement of the output" )
    try
    {
        CMaterialFile file( "normals" );
        const UInt64 normalImage = file.AddImage( "normal" );
        const UInt64 heightImage = file.AddImage( "height" );
        const UInt64 emissionImage = file.AddImage( "emission" );

        for ( UInt32 space=0; space<2; ++space )
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( normalImage );
            const UInt32 normalMap = n.AddNode( "ShaderNodeNormalMap" );
            CTestStruct storage( file.Builder().File().GetSdna(), "NodeShaderNormalMap", file.Builder().File().IsLittleEndian() );
            storage.Int( "space", space ).Text( "uv_map", "UVMap" );
            n.SetStorage( normalMap, storage );
            n.AddInputFloat( normalMap, "Strength", 0.5f );
            n.AddInputColor( normalMap, "Color", 0.5f, 0.5f, 1.0f );
            n.AddOutput( normalMap, "Normal" );
            n.Link( image, "Color", normalMap, "Color" );
            n.Link( normalMap, "Normal", surface.shader, "Normal" );
            file.AddTreeMaterial( 0 == space ? "TangentNormal" : "ObjectNormal", n );
        }
        // a bump node: no baker turns heights into a normal map
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 bump = n.AddNode( "ShaderNodeBump" );
            n.AddInputFloat( bump, "Height", 1.0f );
            n.AddOutput( bump, "Normal" );
            n.Link( bump, "Normal", surface.shader, "Normal" );
            file.AddTreeMaterial( "Bumped", n );
        }
        // emission from an image with a strength below 1
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( emissionImage );
            n.Link( image, "Color", surface.shader, "Emission Color" );
            n.SetInputValue( surface.shader, "Emission Strength", 0.5f );
            file.AddTreeMaterial( "Glowing", n );
        }
        // displacement of the output from a height image
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( heightImage );
            const UInt32 displacement = n.AddNode( "ShaderNodeDisplacement" );
            n.AddInputFloat( displacement, "Height", 0.0f );
            n.AddInputFloat( displacement, "Midlevel", 0.25f );
            n.AddInputFloat( displacement, "Scale", 3.0f );
            n.AddOutput( displacement, "Displacement" );
            n.Link( image, "Color", displacement, "Height" );
            n.Link( displacement, "Displacement", surface.output, "Displacement" );
            file.AddTreeMaterial( "Displaced", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* tangent = FindMaterial( scene, "TangentNormal" );
        REQUIRE( GUCEF_NULL != tangent && tangent->normalTexture.IsUsed() );
        ASSERT_TRUE( Near( tangent->normalTexture.scale, 0.5f ) && TEXTUREUSAGE_NORMAL == TextureOf( scene, tangent->normalTexture ).usage );

        const CAssetMaterial* object = FindMaterial( scene, "ObjectNormal" );
        REQUIRE( GUCEF_NULL != object );
        ASSERT_TRUE( !object->normalTexture.IsUsed() && ReportHasItem( report, REPORTITEM_SKIPPED, "not in tangent space" ) );

        const CAssetMaterial* bumped = FindMaterial( scene, "Bumped" );
        REQUIRE( GUCEF_NULL != bumped );
        ASSERT_TRUE( !bumped->normalTexture.IsUsed() && ReportHasItem( report, REPORTITEM_SKIPPED, "ShaderNodeBump" ) );
        ASSERT_TRUE( GUCEF_NULL != bumped->source.properties.FindChild( "unsupportedNodes" ) );

        const CAssetMaterial* glowing = FindMaterial( scene, "Glowing" );
        REQUIRE( GUCEF_NULL != glowing && glowing->emissiveTexture.IsUsed() );
        ASSERT_TRUE( Near( glowing->emissiveFactor[ 0 ], 0.5f ) && Near( glowing->emissiveFactor[ 2 ], 0.5f ) && Near( glowing->emissiveStrength, 1.0f ) );

        const CAssetMaterial* displaced = FindMaterial( scene, "Displaced" );
        REQUIRE( GUCEF_NULL != displaced );
        ASSERT_TRUE( Near( ExtensionNumber( *displaced, "GUCEF_displacement", "scale" ), 3.0f ) && Near( ExtensionNumber( *displaced, "GUCEF_displacement", "midlevel" ), 0.25f ) );
        ASSERT_TRUE( ExtensionNumber( *displaced, "GUCEF_displacement", "texture" ) >= 0.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeAlpha( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Alpha: the blend settings of the generations, an alpha that is an image or a constant, and a Mix Shader with a Transparent BSDF" )
    try
    {
        CMaterialFile file( "alpha" );
        const UInt64 image = file.AddImage( "alpha" );

        // 4.2 and later: the surface render method; 1 is blended, 0 dithered
        for ( UInt32 variant=0; variant<4; ++variant )
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            if ( variant < 2 )
                n.SetInputValue( surface.shader, "Alpha", 0.5f );
            else
            if ( 2 == variant )
            {
                const UInt32 texture = n.AddImageTexture( image );
                n.Link( texture, "Color", surface.shader, "Base Color" );
                n.Link( texture, "Alpha", surface.shader, "Alpha" );
            }
            else
                n.SetInputValue( surface.shader, "Alpha", 1.0f );
            const char* const names[ 4 ] = { "Blended", "Dithered", "ImageAlpha", "OpaqueAlpha" };
            file.AddTreeMaterial( names[ variant ], n, 0, 0.5f, 0, 1 == variant ? 0 : 1 );
        }
        // the generation before 4.2: clip, hashed and blend are the blend method
        CMaterialFile older( "alphaOlder", 300 );
        const UInt32 methods[ 3 ] = { 1, 2, 0 };
        const char* const methodNames[ 3 ] = { "Clip", "Hashed", "Opaque" };
        for ( UInt32 m=0; m<3; ++m )
        {
            CSurfaceTree surface( older.Builder(), false );
            surface.nodes.SetInputValue( surface.shader, "Alpha", 0.5f );
            older.AddTreeMaterial( methodNames[ m ], surface.nodes, (Int32) methods[ m ], 0.3f, 4, 1 );
        }
        // a Mix Shader of the surface and a transparent shader: the factor is how much of the other shows
        {
            CSurfaceTree surface( file.Builder(), true, false );
            CTestNodeTree& n = surface.nodes;
            const UInt32 transparent = n.AddNode( "ShaderNodeBsdfTransparent" );
            n.AddInputColor( transparent, "Color", 1, 1, 1 );
            n.AddOutput( transparent, "BSDF" );
            const UInt32 mix = n.AddNode( "ShaderNodeMixShader" );
            n.AddInputFloat( mix, "Fac", 0.25f );
            n.AddInput( mix, "Shader" );
            n.AddInput( mix, "Shader_001" );
            n.AddOutput( mix, "Shader" );
            n.Link( surface.shader, "BSDF", mix, "Shader" );
            n.Link( transparent, "BSDF", mix, "Shader_001" );
            n.Link( mix, "Shader", surface.output, "Surface" );
            file.AddTreeMaterial( "MixedTransparent", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        CAssetScene olderScene;
        CConversionReport olderReport;
        REQUIRE( older.Import( olderScene, olderReport ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == olderReport.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* blended = FindMaterial( scene, "Blended" );
        REQUIRE( GUCEF_NULL != blended );
        ASSERT_TRUE( ALPHAMODE_BLEND == blended->alphaMode && Near( blended->baseColorFactor[ 3 ], 0.5f ) );
        const CAssetMaterial* dithered = FindMaterial( scene, "Dithered" );
        REQUIRE( GUCEF_NULL != dithered );
        ASSERT_TRUE( ALPHAMODE_BLEND == dithered->alphaMode && ReportHasItem( report, REPORTITEM_APPROXIMATION, "dithered" ) );
        const CAssetMaterial* imageAlpha = FindMaterial( scene, "ImageAlpha" );
        REQUIRE( GUCEF_NULL != imageAlpha && imageAlpha->baseColorTexture.IsUsed() );
        ASSERT_TRUE( ALPHAMODE_BLEND == imageAlpha->alphaMode && 1 == TextureOf( scene, imageAlpha->baseColorTexture ).sources.size() && TextureOf( scene, imageAlpha->baseColorTexture ).operations.empty() );
        const CAssetMaterial* opaqueAlpha = FindMaterial( scene, "OpaqueAlpha" );
        REQUIRE( GUCEF_NULL != opaqueAlpha );
        ASSERT_TRUE( ALPHAMODE_OPAQUE == opaqueAlpha->alphaMode );
        const CAssetMaterial* mixed = FindMaterial( scene, "MixedTransparent" );
        REQUIRE( GUCEF_NULL != mixed );
        ASSERT_TRUE( ALPHAMODE_BLEND == mixed->alphaMode );
        ASSERT_TRUE( Near( mixed->baseColorFactor[ 3 ], 0.75f ) );

        const CAssetMaterial* clip = FindMaterial( olderScene, "Clip" );
        REQUIRE( GUCEF_NULL != clip );
        ASSERT_TRUE( ALPHAMODE_MASK == clip->alphaMode && Near( clip->alphaCutoff, 0.3f ) && !clip->doubleSided );
        const CAssetMaterial* hashed = FindMaterial( olderScene, "Hashed" );
        REQUIRE( GUCEF_NULL != hashed );
        ASSERT_TRUE( ALPHAMODE_BLEND == hashed->alphaMode && ReportHasItem( olderReport, REPORTITEM_APPROXIMATION, "hashed" ) );
        const CAssetMaterial* opaque = FindMaterial( olderScene, "Opaque" );
        REQUIRE( GUCEF_NULL != opaque );
        ASSERT_TRUE( ALPHAMODE_OPAQUE == opaque->alphaMode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeGroupsAndUnknownNodes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Groups: a node group is entered and left through its interface, and a node that is not known gives the value of its socket and a report item" )
    try
    {
        CMaterialFile file( "groups" );
        const UInt64 insideImage = file.AddImage( "inside" );
        const UInt64 outsideImage = file.AddImage( "outside" );

        // a group that holds an Image Texture and gives its colour
        UInt64 producer = 0;
        {
            CTestNodeTree group( file.Builder() );
            const UInt32 image = group.AddImageTexture( insideImage );
            const UInt32 groupOutput = group.AddNode( "NodeGroupOutput", 64 );
            group.AddInput( groupOutput, "Color" );
            group.Link( image, "Color", groupOutput, "Color" );
            producer = group.Write( "Producer" );
        }
        // a group that passes its input on
        UInt64 passer = 0;
        {
            CTestNodeTree group( file.Builder() );
            const UInt32 groupInput = group.AddNode( "NodeGroupInput" );
            group.AddOutput( groupInput, "Color" );
            const UInt32 groupOutput = group.AddNode( "NodeGroupOutput", 64 );
            group.AddInput( groupOutput, "Color" );
            group.Link( groupInput, "Color", groupOutput, "Color" );
            passer = group.Write( "Passer" );
        }
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 groupNode = n.AddNode( "ShaderNodeGroup" );
            n.SetId( groupNode, producer );
            n.AddOutput( groupNode, "Color" );
            n.Link( groupNode, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "FromGroup", n );
        }
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            const UInt32 image = n.AddImageTexture( outsideImage );
            const UInt32 groupNode = n.AddNode( "ShaderNodeGroup" );
            n.SetId( groupNode, passer );
            n.AddInputColor( groupNode, "Color", 0, 0, 0 );
            n.AddOutput( groupNode, "Color" );
            n.Link( image, "Color", groupNode, "Color" );
            n.Link( groupNode, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "ThroughGroup", n );
        }
        // a procedural texture: the value of the socket stands in for it
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            n.SetInputValue( surface.shader, "Base Color", 0.1f, 0.2f, 0.3f );
            const UInt32 noise = n.AddNode( "ShaderNodeTexNoise" );
            n.AddOutput( noise, "Color" );
            n.Link( noise, "Color", surface.shader, "Base Color" );
            file.AddTreeMaterial( "Noisy", n );
        }
        // a tree without an output node: the Principled BSDF is the surface
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 shader = n.AddPrincipled( true );
            n.SetInputValue( shader, "Metallic", 0.9f );
            file.AddTreeMaterial( "NoOutput", n );
        }
        // two outputs: the active one counts
        {
            CSurfaceTree surface( file.Builder() );
            CTestNodeTree& n = surface.nodes;
            n.SetInputValue( surface.shader, "Metallic", 0.4f );
            const UInt32 other = n.AddPrincipled( true );
            n.SetInputValue( other, "Metallic", 0.8f );
            const UInt32 inactive = n.AddNode( "ShaderNodeOutputMaterial", 0 );
            n.AddInput( inactive, "Surface" );
            n.Link( other, "BSDF", inactive, "Surface" );
            file.AddTreeMaterial( "TwoOutputs", n );
        }
        // a material without a node tree keeps the colour of the viewport, and the face culling of the material
        {
            const UInt64 material = file.Builder().AddMaterial( "Viewport", 0.1f, 0.2f, 0.3f );
            file.AddObject( "Viewport", material );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* fromGroup = FindMaterial( scene, "FromGroup" );
        REQUIRE( GUCEF_NULL != fromGroup && fromGroup->baseColorTexture.IsUsed() );
        ASSERT_TRUE( file.ImagePath( "inside" ) == TextureOf( scene, fromGroup->baseColorTexture ).sources[ 0 ] );
        const CAssetMaterial* throughGroup = FindMaterial( scene, "ThroughGroup" );
        REQUIRE( GUCEF_NULL != throughGroup && throughGroup->baseColorTexture.IsUsed() );
        ASSERT_TRUE( file.ImagePath( "outside" ) == TextureOf( scene, throughGroup->baseColorTexture ).sources[ 0 ] );

        const CAssetMaterial* noisy = FindMaterial( scene, "Noisy" );
        REQUIRE( GUCEF_NULL != noisy );
        ASSERT_TRUE( !noisy->baseColorTexture.IsUsed() && Near( noisy->baseColorFactor[ 0 ], 0.1f ) && Near( noisy->baseColorFactor[ 2 ], 0.3f ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "ShaderNodeTexNoise" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "driven by ShaderNodeTexNoise" ) );
        const CORE::CDataNode* list = noisy->source.properties.FindChild( "unsupportedNodes" );
        REQUIRE( GUCEF_NULL != list );
        ASSERT_TRUE( 1 == list->GetChildrenValues().size() && "ShaderNodeTexNoise" == list->GetChildrenValues()[ 0 ].AsString() );

        const CAssetMaterial* noOutput = FindMaterial( scene, "NoOutput" );
        REQUIRE( GUCEF_NULL != noOutput );
        ASSERT_TRUE( Near( noOutput->metallicFactor, 0.9f ) );
        const CAssetMaterial* twoOutputs = FindMaterial( scene, "TwoOutputs" );
        REQUIRE( GUCEF_NULL != twoOutputs );
        ASSERT_TRUE( Near( twoOutputs->metallicFactor, 0.4f ) );

        const CAssetMaterial* viewport = FindMaterial( scene, "Viewport" );
        REQUIRE( GUCEF_NULL != viewport );
        ASSERT_TRUE( Near( viewport->baseColorFactor[ 0 ], 0.1f ) && Near( viewport->baseColorFactor[ 2 ], 0.3f ) && Near( viewport->metallicFactor, 0.0f ) && Near( viewport->roughnessFactor, 0.5f ) );
        ASSERT_TRUE( "Blender/viewport" == viewport->source.shaderName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendNodeLegacyShaders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Legacy shaders: Diffuse, Glossy, Emission and Glass BSDFs map to the metal-roughness model, a Mix Shader takes the shader with most weight" )
    try
    {
        CMaterialFile file( "legacy", 279 );

        {
            CTestNodeTree n( file.Builder() );
            const UInt32 diffuse = n.AddNode( "ShaderNodeBsdfDiffuse" );
            n.AddInputColor( diffuse, "Color", 0.1f, 0.2f, 0.3f );
            n.AddOutput( diffuse, "BSDF" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( diffuse, "BSDF", output, "Surface" );
            file.AddTreeMaterial( "Diffuse", n );
        }
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 glossy = n.AddNode( "ShaderNodeBsdfGlossy" );
            n.AddInputColor( glossy, "Color", 0.9f, 0.8f, 0.7f );
            n.AddInputFloat( glossy, "Roughness", 0.2f );
            n.AddOutput( glossy, "BSDF" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( glossy, "BSDF", output, "Surface" );
            file.AddTreeMaterial( "Glossy", n );
        }
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 emission = n.AddNode( "ShaderNodeEmission" );
            n.AddInputColor( emission, "Color", 1.0f, 0.5f, 0.25f );
            n.AddInputFloat( emission, "Strength", 3.0f );
            n.AddOutput( emission, "Emission" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( emission, "Emission", output, "Surface" );
            file.AddTreeMaterial( "Emitting", n );
        }
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 glass = n.AddNode( "ShaderNodeBsdfGlass" );
            n.AddInputColor( glass, "Color", 1.0f, 1.0f, 1.0f );
            n.AddInputFloat( glass, "Roughness", 0.1f );
            n.AddInputFloat( glass, "IOR", 1.33f );
            n.AddOutput( glass, "BSDF" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( glass, "BSDF", output, "Surface" );
            file.AddTreeMaterial( "Glass", n );
        }
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 diffuse = n.AddNode( "ShaderNodeBsdfDiffuse" );
            n.AddInputColor( diffuse, "Color", 0.1f, 0.2f, 0.3f );
            n.AddOutput( diffuse, "BSDF" );
            const UInt32 glossy = n.AddNode( "ShaderNodeBsdfGlossy" );
            n.AddInputColor( glossy, "Color", 0.9f, 0.8f, 0.7f );
            n.AddInputFloat( glossy, "Roughness", 0.2f );
            n.AddOutput( glossy, "BSDF" );
            const UInt32 mix = n.AddNode( "ShaderNodeMixShader" );
            n.AddInputFloat( mix, "Fac", 0.7f );
            n.AddInput( mix, "Shader" );
            n.AddInput( mix, "Shader_001" );
            n.AddOutput( mix, "Shader" );
            n.Link( diffuse, "BSDF", mix, "Shader" );
            n.Link( glossy, "BSDF", mix, "Shader_001" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( mix, "Shader", output, "Surface" );
            file.AddTreeMaterial( "Mixed", n );
        }
        {
            CTestNodeTree n( file.Builder() );
            const UInt32 volume = n.AddNode( "ShaderNodeVolumeScatter" );
            n.AddInputColor( volume, "Color", 0.5f, 0.5f, 0.5f );
            n.AddOutput( volume, "Volume" );
            const UInt32 diffuse = n.AddNode( "ShaderNodeBsdfDiffuse" );
            n.AddInputColor( diffuse, "Color", 0.4f, 0.4f, 0.4f );
            n.AddOutput( diffuse, "BSDF" );
            const UInt32 output = n.AddMaterialOutput();
            n.Link( diffuse, "BSDF", output, "Surface" );
            n.Link( volume, "Volume", output, "Volume" );
            file.AddTreeMaterial( "Foggy", n );
        }

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( file.Import( scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        const CAssetMaterial* diffuse = FindMaterial( scene, "Diffuse" );
        REQUIRE( GUCEF_NULL != diffuse );
        ASSERT_TRUE( Near( diffuse->baseColorFactor[ 0 ], 0.1f ) && Near( diffuse->baseColorFactor[ 2 ], 0.3f ) && Near( diffuse->metallicFactor, 0.0f ) && Near( diffuse->roughnessFactor, 1.0f ) );
        const CAssetMaterial* glossy = FindMaterial( scene, "Glossy" );
        REQUIRE( GUCEF_NULL != glossy );
        ASSERT_TRUE( Near( glossy->baseColorFactor[ 1 ], 0.8f ) && Near( glossy->metallicFactor, 1.0f ) && Near( glossy->roughnessFactor, 0.2f ) );
        const CAssetMaterial* emitting = FindMaterial( scene, "Emitting" );
        REQUIRE( GUCEF_NULL != emitting );
        ASSERT_TRUE( Near( emitting->emissiveFactor[ 0 ], 1.0f ) && Near( emitting->emissiveFactor[ 1 ], 0.5f ) && Near( emitting->emissiveStrength, 3.0f ) );
        ASSERT_TRUE( Near( emitting->baseColorFactor[ 0 ], 0.0f ) );
        const CAssetMaterial* glass = FindMaterial( scene, "Glass" );
        REQUIRE( GUCEF_NULL != glass );
        ASSERT_TRUE( Near( ExtensionNumber( *glass, "KHR_materials_transmission", "transmissionFactor" ), 1.0f ) && Near( ExtensionNumber( *glass, "KHR_materials_ior", "ior" ), 1.33f ) && Near( glass->roughnessFactor, 0.1f ) );
        const CAssetMaterial* mixed = FindMaterial( scene, "Mixed" );
        REQUIRE( GUCEF_NULL != mixed );
        // the constants of two surfaces are mixed by the factor
        ASSERT_TRUE( Near( mixed->metallicFactor, 0.7f ) );
        ASSERT_TRUE( Near( mixed->roughnessFactor, 0.44f ) );
        ASSERT_TRUE( Near( mixed->baseColorFactor[ 0 ], 0.1f + ( 0.9f - 0.1f ) * 0.7f ) );
        const CAssetMaterial* foggy = FindMaterial( scene, "Foggy" );
        REQUIRE( GUCEF_NULL != foggy );
        ASSERT_TRUE( Near( foggy->baseColorFactor[ 0 ], 0.4f ) && ReportHasItem( report, REPORTITEM_SKIPPED, "volume shader" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformBlendMaterialTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Materials" );

    TestBlendPrincipledSockets();
    TestBlendNodeImages();
    TestBlendNodeChannels();
    TestBlendNodeNormalsAndEmission();
    TestBlendNodeAlpha();
    TestBlendNodeGroupsAndUnknownNodes();
    TestBlendNodeLegacyShaders();
}

/*-------------------------------------------------------------------------*/
